// ==WindhawkMod==
// @id              wave-desktop-clock
// @name            Wave Desktop Clock
// @description     Minimalist layered wave analog desktop clock for Windows 11 with Frosted Acrylic, Wallpaper-Adaptive Colors, Animations, Multi-Monitor/DPI, and 3D shadows.
// @version         3.4.0
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lole32 -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Wave Desktop Clock

A customizable Windows 11 desktop clock widget with layered topographic waves, Frosted Acrylic glass, wallpaper-adaptive colors, animated weather, and interactive cartoon scenes.

![Wave Desktop Clock](https://i.imgur.com/8ozG2iJ.jpeg)
![Wave Desktop Clock](https://i.imgur.com/pab7A3L.jpeg)
![Wave Desktop Clock](https://i.imgur.com/oZOOkEO.jpeg)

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
- **Shoreline Prop 2:** **City Skyline**, **Twin-Tower Bridge** (day traffic/cyclists vs. night headlights & fireworks), or **Coastal Forest** (daytime wood-chopping cabin man & forest animals vs. nighttime bonfire & perched owl; reacts to rain/storm/snow).
- **Coastal Lighthouse:** Anchored behind Wave 1 (left or right cliff) with a 6 PM–6 AM rotating beam.
- **Sky & Water Props:** Clouds, Kite, Flock of Birds, Propeller Airplane, Hot Air Balloon, Flying Seagull, Sailboat, Cruise Ship, Paper Boat, Surfer, Message Bottle, Jumping Fish, Pirate Ship, Whale, Underwater Submarine, Buoy, Rubber Duck, and Swimmer.
- **Day / Night Sky Atmosphere:** Auto, Always Day, Always Night, or Off (Sun, Crescent Moon, Stars, Golden Hour). Props, shoreline scenes, waves, and reflections follow this setting.
- **Atmospheric Weather:** **Sunny / Moonlit**, **Rain** (with wave splashes), **Snow**, **Storm** (rain + lightning), and **Random** (`10–3600s` or randomized duration), with optional weather-prop interaction.
- **Reflections & Layer Controls:** Shoreline Reflections on Wave 1, Sun/Moon Reflection on Wave 2, independent layer opacities, per-prop directions, **Keep Clock Face Clear**, and visual tap feedback (no sound).

## Quick Controls
- **Right-Click Menu:** Access every setting directly from the widget.
- **Drag / Double-Click:** Move anywhere (unless **Lock Position** is on) or trigger **Peek Clock**.
- **Mouse Wheel:** `Ctrl + Scroll` (Width), `Shift + Scroll` (Opacity), `Alt + Scroll` (Acrylic Blur).
- **Display & Utility:** Multi-monitor & per-DPI scaling, Click-Through Ghost Mode, Pin to Desktop, and Fullscreen Auto-Pause.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- styleMode: acrylic
  $name: Visual Style
  $description: Choose how the clock integrates with your desktop wallpaper.
  $options:
    - acrylic: Frosted Acrylic (Win11 Glass)
    - translucent_dial: Translucent Dial + Solid Waves
    - solid: Solid Matte (Classic)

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

- blueWaves: false
  $name: Blue Waves (Day / Night Shades)
  $description: Locks the waves to ocean blue shades by day and deep moonlit sapphire/navy by night, overriding other color palettes.

- contrastBezel: true
  $name: Dual-Tone Contrast Bezel
  $description: Adds a crisp inner/outer rim so the clock stays distinct on any bright or dark wallpaper.

- blurStrength: 65
  $name: Acrylic Blur & Frost (%)
  $description: Controls frosted glass blur and tint strength in Acrylic and Translucent Dial modes (0 to 100).
#!   $min: 0
#!   $max: 100

- clockWidth: 250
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

- peekDurationMs: 3500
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

- propScalePct: 100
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

- propsOverText: true
  $name: Show Props Over Clock & Texts
  $description: Draw props in front of clock and date texts (uncheck to place props behind clock & texts).

- propsAvoidClock: false
  $name: Keep Clock Face Clear of Props
  $description: Masks out props over the clock dial area so flying/shoreline props never obscure clock hands or digits.

- shorelineInCleanDate: false
  $name: Keep Shoreline Props in Clean Date Mode
  $description: Show City, Beach, and Lighthouse in Clean Frosted Day & Date mode with a grounded horizon line (default off to keep Clean Date minimalist).

- propWaveOcclusion: false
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

- propSailboat: false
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

- propPirateShip: true
  $name: "Water Prop: Pirate Ship"
- propPirateShipWave: 2
  $name: "Pirate Ship Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propWhale: true
  $name: "Water Prop: Whale"
- propWhaleWave: 3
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

- shorelineProp1: off
  $name: "Shoreline Prop 1"
  $description: Foreground shoreline scene above Wave 1.
  $options:
    - off: Off
    - beach: Animated Beach & People

- shorelineProp2: off
  $name: "Shoreline Prop 2"
  $description: Background shoreline scene behind Wave 1 (City Skyline, Twin-Tower Bridge, or Coastal Forest).
  $options:
    - off: Off
    - city: Animated City Skyline
    - bridge: Animated Twin-Tower Bridge
    - forest: Animated Coastal Forest

- propSubmarine: true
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

- propBirds: false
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
- propBalloonHeight: 10
  $name: "Hot Air Balloon Sky Height (%)"
#!   $min: 8
#!   $max: 52

- propClouds: true
  $name: "Sky Prop: Drifting Clouds"
- propCloudsHeight: 15
  $name: "Clouds Sky Height (%)"
#!   $min: 8
#!   $max: 52

- weatherMode: random
  $name: "Atmospheric Weather Layer"
  $description: Adds Sunny / Moonlit beams (adapts to Day / Night Sky Atmosphere), Rain with wave splashes, Snow, Storm lightning, or Random cycling weather.
  $options:
    - off: Off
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
  $description: Optional — clouds darken/reshape in rain & storm, boats rock in storm wind, and city lights glow.

- propWaterReflections: false
  $name: "Shoreline Reflections on Wave 1"
  $description: Animated water reflections on Wave 1 for enabled shoreline props (City, Beach coconut tree, Lighthouse).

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
  $description: Opacity for city skyline, beach, and coastal lighthouse (40-100).
#!   $min: 40
#!   $max: 100

- waterPropOpacityPct: 90
  $name: "Water Props Opacity (%)"
  $description: Opacity for boats, surfer, swimmer, fish, whale, submarine, buoy, duck, and seagull (40-100).
#!   $min: 40
#!   $max: 100

- weatherOpacityPct: 100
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
- propWhaleDir: auto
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

- lockPosition: true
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
#include <gdiplus.h>
#include <shellapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <atomic>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>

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
constexpr UINT kMsgReload = WM_USER + 1;
constexpr UINT kMsgRebuildWindows = WM_USER + 2;
constexpr UINT kMsgSettingsChanged = WM_USER + 3;
constexpr UINT kMsgShutdown = WM_USER + 4;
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
    Solid = 2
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
    Night = 3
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
    IDM_DIR_BASE          = 400, // 400..415 for 16 individual prop directions
};

enum class ShorelineProp1 {
    Off = 0,
    Beach = 1
};

enum class ShorelineProp2 {
    Off = 0,
    City = 1,
    Bridge = 2,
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
    bool timeFormat24 = false;
    StyleMode styleMode = StyleMode::Acrylic;
    BottomContent bottomContent = BottomContent::WaveDate;
    WaveAnimation waveAnimation = WaveAnimation::Ambient;
    ThemeSetting theme = ThemeSetting::Auto;
    ColorPalette colorPalette = ColorPalette::Adaptive;
    std::wstring customAccentHex = L"#4A90E2";
    bool contrastBezel = true;
    int blurStrength = 65;
    int clockWidth = 250;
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
    int peekDurationMs = 3500;
    int aspectRatioPct = 192;
    int cornerRadiusPct = 11;
    int waveAmplitudePct = 100;
    int waveSpeedPct = 100;
    int propScalePct = 100;
    int propSpeedPct = 100;
    bool interactiveProps = true;
    bool propsOverText = true;
    bool propsAvoidClock = false;
    bool shorelineInCleanDate = false;
    bool propWaveOcclusion = false;
    bool propFlipWater = false;
    bool propFlipSky = false;
    int propWaterCount = 1;
    int propFishCount = 3;
    int propBirdsCount = 3;
    int propCloudsCount = 3;
    SkyAtmosphere skyAtmosphere = SkyAtmosphere::Auto;
    bool propSailboat = false;   int propSailboatWave = 2;
    bool propCruise = false;     int propCruiseWave = 2;
    bool propPaperBoat = false;  int propPaperBoatWave = 1;
    bool propSurfer = true;      int propSurferWave = 1;
    bool propBottle = false;     int propBottleWave = 2;
    bool propFish = false;       int propFishWave = 1;
    bool propPirateShip = true;  int propPirateShipWave = 2;
    bool propWhale = true;       int propWhaleWave = 3;
    bool propLighthouse = false; bool propLighthouseLeft = false;
    bool propSubmarine = true;   int propSubmarineWave = 3;
    bool propBuoy = false;       int propBuoyWave = 1;
    bool propDuck = false;       int propDuckWave = 1;
    bool propSeagull = false;    int propSeagullWave = 1;
    bool propSwimmer = false;    int propSwimmerWave = 1;
    ShorelineProp1 shorelineProp1 = ShorelineProp1::Off;
    ShorelineProp2 shorelineProp2 = ShorelineProp2::Off;
    bool propKite = false;       int propKiteHeight = 22;
    bool propBirds = false;      int propBirdsHeight = 16;
    bool propPlane = false;      int propPlaneHeight = 14;
    bool propBalloon = true;     int propBalloonHeight = 10;
    bool propClouds = true;      int propCloudsHeight = 15;
    WeatherMode weatherMode = WeatherMode::Random;
    int weatherDurationSec = 60;
    bool weatherRandomTime = true;
    bool weatherAffectsProps = true;
    bool propWaterReflections = false;
    bool propSunMoonReflections = false;
    bool blueWaves = false;
    int skyPropOpacityPct = 90;
    int skyAtmosOpacityPct = 100;
    int shorePropOpacityPct = 90;
    int waterPropOpacityPct = 90;
    int weatherOpacityPct = 100;
    int propDir[16] = {0,0,0,0,0,0,2,0,0,0,2,0,0,0,0,0}; // 0 = auto, 1 = L->R, 2 = R->L
    MonitorMode monitorMode = MonitorMode::Primary;
    int monitorNumber = 1;
    int posX = 120;
    int posY = 100;
    bool lockPosition = true;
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
    HGDIOBJ oldDibBmp = nullptr;
    int dibW = 0;
    int dibH = 0;
    std::unique_ptr<Bitmap> scratchLayerBmp;
    std::unique_ptr<Bitmap> shadowCacheBmp;
    REAL shadowCacheW = 0.0f;
    REAL shadowCacheH = 0.0f;
    REAL shadowCacheR = -1.0f;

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
    int lastVal = Wh_GetIntValue(lastKey, sVal);
    if (lastVal != sVal) {
        Wh_SetIntValue(lastKey, sVal);
        Wh_SetIntValue(overrideKey, sVal);
        return sVal;
    }
    Wh_SetIntValue(lastKey, sVal);
    return ClampInt(Wh_GetIntValue(overrideKey, sVal), minV, maxV);
}

void SaveIntOverride(PCWSTR overrideKey, int val) {
    Wh_SetIntValue(overrideKey, val);
}

int LoadEnumWithOverride(PCWSTR settingName, PCWSTR overrideKey, PCWSTR lastKey,
                         const std::vector<PCWSTR>& names, int defIdx) {
    PCWSTR sStr = Wh_GetStringSetting(settingName);
    int sIdx = defIdx;
    if (sStr) {
        for (size_t i = 0; i < names.size(); ++i) {
            if (wcscmp(sStr, names[i]) == 0) {
                sIdx = static_cast<int>(i);
                break;
            }
        }
        Wh_FreeStringSetting(sStr);
    }
    int lastIdx = Wh_GetIntValue(lastKey, sIdx);
    if (lastIdx != sIdx) {
        Wh_SetIntValue(lastKey, sIdx);
        Wh_SetIntValue(overrideKey, sIdx);
        return sIdx;
    }
    Wh_SetIntValue(lastKey, sIdx);
    int ov = Wh_GetIntValue(overrideKey, sIdx);
    return (ov >= 0 && ov < static_cast<int>(names.size())) ? ov : sIdx;
}

void ResetAllOverrides() {
    const wchar_t* keys[] = {
        L"ov_styleMode", L"ov_bottomContent", L"ov_waveAnimation", L"ov_theme",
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
        Wh_SetIntValue(k, -999999);
    }
    const wchar_t* lastKeys[] = {
        L"ls_styleMode", L"ls_bottomContent", L"ls_waveAnimation", L"ls_theme",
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
        Wh_SetIntValue(lk, -999999);
    }
    const wchar_t* propKeys[] = {
        L"ov_propSailboat", L"ov_propCruise", L"ov_propPaperBoat", L"ov_propSurfer",
        L"ov_propBottle", L"ov_propFish", L"ov_propPirateShip", L"ov_propWhale",
        L"ov_propLighthouse", L"ov_propSubmarine", L"ov_propBuoy", L"ov_propDuck", L"ov_propSeagull", L"ov_propSwimmer", L"ov_shorelineProp1", L"ov_shorelineProp2",
        L"ov_propKite", L"ov_propBirds", L"ov_propPlane", L"ov_propBalloon", L"ov_propClouds",
        L"ov_skyAtmosphere", L"ov_interactiveProps", L"ov_propsOverText", L"ov_propsAvoidClock", L"ov_shorelineInCleanDate", L"ov_propWaveOcclusion", L"ov_propFlipWater", L"ov_propFlipSky",
        L"ov_weatherMode", L"ov_weatherDurationSec", L"ov_weatherRandomTime", L"ov_weatherAffectsProps",
        L"ov_propWaterReflections", L"ov_propSunMoonReflections", L"ov_blueWaves", L"ov_skyPropOpacityPct", L"ov_skyAtmosOpacityPct", L"ov_shorePropOpacityPct", L"ov_waterPropOpacityPct", L"ov_weatherOpacityPct",
        L"ls_propSailboat", L"ls_propCruise", L"ls_propPaperBoat", L"ls_propSurfer",
        L"ls_propBottle", L"ls_propFish", L"ls_propPirateShip", L"ls_propWhale",
        L"ls_propLighthouse", L"ls_propSubmarine", L"ls_propBuoy", L"ls_propDuck", L"ls_propSeagull", L"ls_propSwimmer", L"ls_shorelineProp1", L"ls_shorelineProp2",
        L"ls_propKite", L"ls_propBirds", L"ls_propPlane", L"ls_propBalloon", L"ls_propClouds",
        L"ls_skyAtmosphere", L"ls_interactiveProps", L"ls_propsOverText", L"ls_propsAvoidClock", L"ls_shorelineInCleanDate", L"ls_propWaveOcclusion", L"ls_propFlipWater", L"ls_propFlipSky",
        L"ls_weatherMode", L"ls_weatherDurationSec", L"ls_weatherRandomTime", L"ls_weatherAffectsProps",
        L"ls_propWaterReflections", L"ls_propSunMoonReflections", L"ls_blueWaves", L"ls_skyPropOpacityPct", L"ls_skyAtmosOpacityPct", L"ls_shorePropOpacityPct", L"ls_waterPropOpacityPct", L"ls_weatherOpacityPct"
    };
    for (const wchar_t* pk : propKeys) {
        Wh_SetIntValue(pk, -999999);
    }
    for (int i = 0; i < 8; ++i) {
        wchar_t ovk[32], lsk[32];
        swprintf_s(ovk, L"ov_clockHeight%d", i);
        swprintf_s(lsk, L"ls_clockHeight%d", i);
        Wh_SetIntValue(ovk, -999999);
        Wh_SetIntValue(lsk, -999999);
    }
    for (int i = 0; i < 16; ++i) {
        wchar_t ovk[32], lsk[32];
        swprintf_s(ovk, L"ov_propDir%d", i);
        swprintf_s(lsk, L"ls_propDir%d", i);
        Wh_SetIntValue(ovk, -999999);
        Wh_SetIntValue(lsk, -999999);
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
    QUERY_USER_NOTIFICATION_STATE qns = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&qns))) {
        if (qns == QUNS_BUSY || qns == QUNS_RUNNING_D3D_FULL_SCREEN || qns == QUNS_PRESENTATION_MODE) {
            return true;
        }
    }
    return false;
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
    g_settings.mainClock = static_cast<MainClockMode>(LoadEnumWithOverride(
        L"mainClock", L"ov_mainClock", L"ls_mainClock",
        {L"analog", L"digital", L"flip", L"orbital", L"dot_matrix", L"roman", L"word", L"horizon"}, 0));

    g_settings.peekClockIdx = LoadEnumWithOverride(
        L"peekClock", L"ov_peekClock", L"ls_peekClock",
        {L"off", L"analog", L"digital", L"flip", L"orbital", L"dot_matrix", L"roman", L"word", L"horizon"}, 0);

    {
        const wchar_t* hNames[8] = {
            L"clockHeightAnalogPct", L"clockHeightDigitalPct", L"clockHeightFlipPct", L"clockHeightOrbitalPct",
            L"clockHeightDotMatrixPct", L"clockHeightRomanPct", L"clockHeightWordPct", L"clockHeightHorizonPct"
        };
        for (int i = 0; i < 8; ++i) {
            wchar_t ovk[32], lsk[32];
            swprintf_s(ovk, L"ov_clockHeight%d", i);
            swprintf_s(lsk, L"ls_clockHeight%d", i);
            g_settings.clockHeightPct[i] = LoadIntWithOverride(hNames[i], ovk, lsk, -25, 25);
        }
    }
    g_settings.timeFormat24 = LoadIntWithOverride(L"timeFormat24", L"ov_timeFormat24", L"ls_timeFormat24", 0, 1) != 0;

    g_settings.styleMode = static_cast<StyleMode>(LoadEnumWithOverride(
        L"styleMode", L"ov_styleMode", L"ls_styleMode",
        {L"acrylic", L"translucent_dial", L"solid"}, 0));

    g_settings.bottomContent = static_cast<BottomContent>(LoadEnumWithOverride(
        L"bottomContent", L"ov_bottomContent", L"ls_bottomContent",
        {L"wave_date", L"date_clean", L"waves_only"}, 0));

    g_settings.waveAnimation = static_cast<WaveAnimation>(LoadEnumWithOverride(
        L"waveAnimation", L"ov_waveAnimation", L"ls_waveAnimation",
        {L"static", L"ambient", L"audio", L"hover", L"time_tide"}, 1));

    g_settings.theme = static_cast<ThemeSetting>(LoadEnumWithOverride(
        L"theme", L"ov_theme", L"ls_theme",
        {L"auto", L"light", L"dark"}, 0));

    g_settings.colorPalette = static_cast<ColorPalette>(LoadEnumWithOverride(
        L"colorPalette", L"ov_colorPalette", L"ls_colorPalette",
        {L"adaptive", L"monochrome", L"nordic_slate", L"matcha_sage", L"terracotta", L"obsidian_gold", L"custom"}, 0));

    PCWSTR hexStr = Wh_GetStringSetting(L"customAccentHex");
    g_settings.customAccentHex = hexStr ? hexStr : L"#4A90E2";
    Wh_FreeStringSetting(hexStr);

    g_settings.contrastBezel = LoadIntWithOverride(L"contrastBezel", L"ov_contrastBezel", L"ls_contrastBezel", 0, 1) != 0;
    g_settings.blurStrength = LoadIntWithOverride(L"blurStrength", L"ov_blurStrength", L"ls_blurStrength", 0, 100);
    g_settings.clockWidth = LoadIntWithOverride(L"clockWidth", L"ov_clockWidth", L"ls_clockWidth", 140, 600);
    g_settings.opacity = LoadIntWithOverride(L"opacity", L"ov_opacity", L"ls_opacity", 50, 255);
    g_settings.shadowIntensity = LoadIntWithOverride(L"shadowIntensity", L"ov_shadowIntensity", L"ls_shadowIntensity", 0, 150);

    g_settings.secondHand = static_cast<SecondHandMode>(LoadEnumWithOverride(
        L"secondHandMode", L"ov_secondHand", L"ls_secondHand",
        {L"off", L"tick", L"sweep"}, 0));

    PCWSTR labelStr = Wh_GetStringSetting(L"labelText");
    g_settings.labelText = labelStr ? labelStr : L"";
    Wh_FreeStringSetting(labelStr);

    PCWSTR fontStr = Wh_GetStringSetting(L"fontFamily");
    std::wstring settingFont = (fontStr && fontStr[0] != L'\0') ? fontStr : L"Segoe UI";
    Wh_FreeStringSetting(fontStr);
    static const wchar_t* kMenuFonts[6] = {
        L"Segoe UI", L"Segoe UI Variable Display", L"Calibri", L"Consolas", L"Georgia", L"Impact"
    };
    int ovFontIdx = Wh_GetIntValue(L"ov_fontFamilyIdx", -1);
    if (ovFontIdx >= 0 && ovFontIdx < 6) {
        g_settings.fontFamily = kMenuFonts[ovFontIdx];
    } else {
        g_settings.fontFamily = settingFont;
    }

    g_settings.textScale = LoadIntWithOverride(L"textScale", L"ov_textScale", L"ls_textScale", 70, 140);

    g_settings.textColorMode = static_cast<TextColorMode>(LoadEnumWithOverride(
        L"textColorMode", L"ov_textColorMode", L"ls_textColorMode",
        {L"auto", L"palette", L"custom"}, 0));

    PCWSTR txtHexStr = Wh_GetStringSetting(L"customTextHex");
    g_settings.customTextHex = (txtHexStr && txtHexStr[0] != L'\0') ? txtHexStr : L"#FFFFFF";
    Wh_FreeStringSetting(txtHexStr);

    g_settings.textOpacity = LoadIntWithOverride(L"textOpacity", L"ov_textOpacity", L"ls_textOpacity", 0, 100);
    g_settings.textBorderWidth = LoadIntWithOverride(L"textBorderWidth", L"ov_textBorderWidth", L"ls_textBorderWidth", 0, 6);

    g_settings.textBorderColorMode = static_cast<TextColorMode>(LoadEnumWithOverride(
        L"textBorderColorMode", L"ov_textBorderColorMode", L"ls_textBorderColorMode",
        {L"auto", L"palette", L"custom"}, 0));

    PCWSTR brdHexStr = Wh_GetStringSetting(L"customTextBorderHex");
    g_settings.customTextBorderHex = (brdHexStr && brdHexStr[0] != L'\0') ? brdHexStr : L"#FFFFFF";
    Wh_FreeStringSetting(brdHexStr);

    PCWSTR faceHexStr = Wh_GetStringSetting(L"customFaceHex");
    g_settings.customFaceHex = faceHexStr ? faceHexStr : L"";
    Wh_FreeStringSetting(faceHexStr);

    PCWSTR handsHexStr = Wh_GetStringSetting(L"customHandsHex");
    g_settings.customHandsHex = handsHexStr ? handsHexStr : L"";
    Wh_FreeStringSetting(handsHexStr);

    PCWSTR secHexStr = Wh_GetStringSetting(L"customSecondHandHex");
    g_settings.customSecondHandHex = secHexStr ? secHexStr : L"";
    Wh_FreeStringSetting(secHexStr);

    bool isBold = (LoadEnumWithOverride(L"fontWeight", L"ov_fontWeight", L"ls_fontWeight", {L"regular", L"bold"}, 1) == 1);
    g_settings.fontItalic = LoadIntWithOverride(L"fontItalic", L"ov_fontItalic", L"ls_fontItalic", 0, 1) != 0;
    g_settings.fontStyle = (isBold ? FontStyleBold : FontStyleRegular) |
                           (g_settings.fontItalic ? FontStyleItalic : 0);

    g_settings.textCase = static_cast<TextCaseMode>(LoadEnumWithOverride(
        L"textCase", L"ov_textCase", L"ls_textCase", {L"upper", L"title", L"lower"}, 0));

    g_settings.textStyleEffect = static_cast<TextStyleEffect>(LoadEnumWithOverride(
        L"textStyleEffect", L"ov_textStyleEffect", L"ls_textStyleEffect",
        {L"classic", L"gradient", L"neon", L"extruded", L"engraved", L"frosted"}, 0));

    g_settings.clockTextStyleEffect = static_cast<TextStyleEffect>(LoadEnumWithOverride(
        L"clockTextStyleEffect", L"ov_clockTextStyleEffect", L"ls_clockTextStyleEffect",
        {L"classic", L"gradient", L"neon", L"extruded", L"engraved", L"frosted"}, 0));

    PCWSTR gradHexStr = Wh_GetStringSetting(L"customGradientHex2");
    g_settings.customGradientHex2 = gradHexStr ? gradHexStr : L"";
    Wh_FreeStringSetting(gradHexStr);

    g_settings.digitalLayout = static_cast<DigitalLayout>(LoadEnumWithOverride(
        L"digitalLayout", L"ov_digitalLayout", L"ls_digitalLayout", {L"stacked", L"inline"}, 0));

    g_settings.weekdayFormat = static_cast<WeekdayFormat>(LoadEnumWithOverride(
        L"weekdayFormat", L"ov_weekdayFormat", L"ls_weekdayFormat", {L"full", L"short", L"hidden"}, 0));

    g_settings.monthFormat = static_cast<MonthFormat>(LoadEnumWithOverride(
        L"monthFormat", L"ov_monthFormat", L"ls_monthFormat", {L"full", L"short", L"numeric", L"hidden"}, 0));

    g_settings.yearFormat = static_cast<YearFormat>(LoadEnumWithOverride(
        L"yearFormat", L"ov_yearFormat", L"ls_yearFormat", {L"full", L"short", L"hidden"}, 0));

    g_settings.peekDurationMs = LoadIntWithOverride(L"peekDurationMs", L"ov_peekDurationMs", L"ls_peekDurationMs", 1000, 10000);
    g_settings.aspectRatioPct = LoadIntWithOverride(L"aspectRatioPct", L"ov_aspectRatioPct", L"ls_aspectRatioPct", 100, 240);
    g_settings.cornerRadiusPct = LoadIntWithOverride(L"cornerRadiusPct", L"ov_cornerRadiusPct", L"ls_cornerRadiusPct", 0, 50);
    g_settings.waveAmplitudePct = LoadIntWithOverride(L"waveAmplitudePct", L"ov_waveAmplitudePct", L"ls_waveAmplitudePct", 0, 200);
    g_settings.waveSpeedPct = LoadIntWithOverride(L"waveSpeedPct", L"ov_waveSpeedPct", L"ls_waveSpeedPct", 25, 300);
    g_settings.propScalePct = LoadIntWithOverride(L"propScalePct", L"ov_propScalePct", L"ls_propScalePct", 60, 160);
    g_settings.propSpeedPct = LoadIntWithOverride(L"propSpeedPct", L"ov_propSpeedPct", L"ls_propSpeedPct", 25, 250);
    g_settings.interactiveProps = LoadIntWithOverride(L"interactiveProps", L"ov_interactiveProps", L"ls_interactiveProps", 0, 1) != 0;
    g_settings.propsOverText = LoadIntWithOverride(L"propsOverText", L"ov_propsOverText", L"ls_propsOverText", 0, 1) != 0;
    g_settings.propsAvoidClock = LoadIntWithOverride(L"propsAvoidClock", L"ov_propsAvoidClock", L"ls_propsAvoidClock", 0, 1) != 0;
    g_settings.shorelineInCleanDate = LoadIntWithOverride(L"shorelineInCleanDate", L"ov_shorelineInCleanDate", L"ls_shorelineInCleanDate", 0, 1) != 0;
    g_settings.propWaveOcclusion = LoadIntWithOverride(L"propWaveOcclusion", L"ov_propWaveOcclusion", L"ls_propWaveOcclusion", 0, 1) != 0;
    g_settings.propFlipWater = LoadIntWithOverride(L"propFlipWater", L"ov_propFlipWater", L"ls_propFlipWater", 0, 1) != 0;
    g_settings.propFlipSky = LoadIntWithOverride(L"propFlipSky", L"ov_propFlipSky", L"ls_propFlipSky", 0, 1) != 0;
    g_settings.propWaterCount = LoadIntWithOverride(L"propWaterCount", L"ov_propWaterCount", L"ls_propWaterCount", 1, 3);
    g_settings.propFishCount = LoadIntWithOverride(L"propFishCount", L"ov_propFishCount", L"ls_propFishCount", 1, 4);
    g_settings.propBirdsCount = LoadIntWithOverride(L"propBirdsCount", L"ov_propBirdsCount", L"ls_propBirdsCount", 1, 6);
    g_settings.propCloudsCount = LoadIntWithOverride(L"propCloudsCount", L"ov_propCloudsCount", L"ls_propCloudsCount", 1, 4);
    g_settings.skyAtmosphere = static_cast<SkyAtmosphere>(LoadEnumWithOverride(
        L"skyAtmosphere", L"ov_skyAtmosphere", L"ls_skyAtmosphere",
        {L"off", L"auto", L"day", L"night"}, 0));

    g_settings.propSailboat = LoadIntWithOverride(L"propSailboat", L"ov_propSailboat", L"ls_propSailboat", 0, 1) != 0;
    g_settings.propSailboatWave = ClampInt(Wh_GetIntSetting(L"propSailboatWave"), 1, 6);
    g_settings.propCruise = LoadIntWithOverride(L"propCruise", L"ov_propCruise", L"ls_propCruise", 0, 1) != 0;
    g_settings.propCruiseWave = ClampInt(Wh_GetIntSetting(L"propCruiseWave"), 1, 6);
    g_settings.propPaperBoat = LoadIntWithOverride(L"propPaperBoat", L"ov_propPaperBoat", L"ls_propPaperBoat", 0, 1) != 0;
    g_settings.propPaperBoatWave = ClampInt(Wh_GetIntSetting(L"propPaperBoatWave"), 1, 6);
    g_settings.propSurfer = LoadIntWithOverride(L"propSurfer", L"ov_propSurfer", L"ls_propSurfer", 0, 1) != 0;
    g_settings.propSurferWave = ClampInt(Wh_GetIntSetting(L"propSurferWave"), 1, 6);
    g_settings.propBottle = LoadIntWithOverride(L"propBottle", L"ov_propBottle", L"ls_propBottle", 0, 1) != 0;
    g_settings.propBottleWave = ClampInt(Wh_GetIntSetting(L"propBottleWave"), 1, 6);
    g_settings.propFish = LoadIntWithOverride(L"propFish", L"ov_propFish", L"ls_propFish", 0, 1) != 0;
    g_settings.propFishWave = ClampInt(Wh_GetIntSetting(L"propFishWave"), 1, 6);
    g_settings.propPirateShip = LoadIntWithOverride(L"propPirateShip", L"ov_propPirateShip", L"ls_propPirateShip", 0, 1) != 0;
    g_settings.propPirateShipWave = ClampInt(Wh_GetIntSetting(L"propPirateShipWave"), 1, 6);
    g_settings.propWhale = LoadIntWithOverride(L"propWhale", L"ov_propWhale", L"ls_propWhale", 0, 1) != 0;
    g_settings.propWhaleWave = ClampInt(Wh_GetIntSetting(L"propWhaleWave"), 1, 6);
    g_settings.propLighthouse = LoadIntWithOverride(L"propLighthouse", L"ov_propLighthouse", L"ls_propLighthouse", 0, 1) != 0;
    g_settings.propLighthouseLeft = (LoadEnumWithOverride(L"propLighthouseSide", L"ov_propLighthouseLeft", L"ls_propLighthouseLeft", {L"right", L"left"}, 0) == 1);
    g_settings.propSubmarine = LoadIntWithOverride(L"propSubmarine", L"ov_propSubmarine", L"ls_propSubmarine", 0, 1) != 0;
    g_settings.propSubmarineWave = ClampInt(Wh_GetIntSetting(L"propSubmarineWave"), 1, 6);
    g_settings.propBuoy = LoadIntWithOverride(L"propBuoy", L"ov_propBuoy", L"ls_propBuoy", 0, 1) != 0;
    g_settings.propBuoyWave = ClampInt(Wh_GetIntSetting(L"propBuoyWave"), 1, 6);
    g_settings.propDuck = LoadIntWithOverride(L"propDuck", L"ov_propDuck", L"ls_propDuck", 0, 1) != 0;
    g_settings.propDuckWave = ClampInt(Wh_GetIntSetting(L"propDuckWave"), 1, 6);
    g_settings.propSeagull = LoadIntWithOverride(L"propSeagull", L"ov_propSeagull", L"ls_propSeagull", 0, 1) != 0;
    g_settings.propSeagullWave = ClampInt(Wh_GetIntSetting(L"propSeagullWave"), 1, 6);
    g_settings.propSwimmer = LoadIntWithOverride(L"propSwimmer", L"ov_propSwimmer", L"ls_propSwimmer", 0, 1) != 0;
    g_settings.propSwimmerWave = ClampInt(Wh_GetIntSetting(L"propSwimmerWave"), 1, 6);
    g_settings.shorelineProp1 = static_cast<ShorelineProp1>(LoadEnumWithOverride(
        L"shorelineProp1", L"ov_shorelineProp1", L"ls_shorelineProp1", {L"off", L"beach"}, 0));
    g_settings.shorelineProp2 = static_cast<ShorelineProp2>(LoadEnumWithOverride(
        L"shorelineProp2", L"ov_shorelineProp2", L"ls_shorelineProp2", {L"off", L"city", L"bridge", L"forest"}, 0));
    g_settings.propKite = LoadIntWithOverride(L"propKite", L"ov_propKite", L"ls_propKite", 0, 1) != 0;
    g_settings.propKiteHeight = ClampInt(Wh_GetIntSetting(L"propKiteHeight"), 8, 52);
    g_settings.propBirds = LoadIntWithOverride(L"propBirds", L"ov_propBirds", L"ls_propBirds", 0, 1) != 0;
    g_settings.propBirdsHeight = ClampInt(Wh_GetIntSetting(L"propBirdsHeight"), 8, 52);
    g_settings.propPlane = LoadIntWithOverride(L"propPlane", L"ov_propPlane", L"ls_propPlane", 0, 1) != 0;
    g_settings.propPlaneHeight = ClampInt(Wh_GetIntSetting(L"propPlaneHeight"), 8, 52);
    g_settings.propBalloon = LoadIntWithOverride(L"propBalloon", L"ov_propBalloon", L"ls_propBalloon", 0, 1) != 0;
    g_settings.propBalloonHeight = ClampInt(Wh_GetIntSetting(L"propBalloonHeight"), 8, 52);
    g_settings.propClouds = LoadIntWithOverride(L"propClouds", L"ov_propClouds", L"ls_propClouds", 0, 1) != 0;
    g_settings.propCloudsHeight = ClampInt(Wh_GetIntSetting(L"propCloudsHeight"), 8, 52);
    g_settings.weatherMode = static_cast<WeatherMode>(LoadEnumWithOverride(
        L"weatherMode", L"ov_weatherMode", L"ls_weatherMode", {L"off", L"rain", L"snow", L"storm", L"sunny", L"random"}, 0));
    g_settings.weatherDurationSec = LoadIntWithOverride(L"weatherDurationSec", L"ov_weatherDurationSec", L"ls_weatherDurationSec", 10, 3600);
    g_settings.weatherRandomTime = LoadIntWithOverride(L"weatherRandomTime", L"ov_weatherRandomTime", L"ls_weatherRandomTime", 0, 1) != 0;
    g_settings.weatherAffectsProps = LoadIntWithOverride(L"weatherAffectsProps", L"ov_weatherAffectsProps", L"ls_weatherAffectsProps", 0, 1) != 0;
    g_settings.propWaterReflections = LoadIntWithOverride(L"propWaterReflections", L"ov_propWaterReflections", L"ls_propWaterReflections", 0, 1) != 0;
    g_settings.propSunMoonReflections = LoadIntWithOverride(L"propSunMoonReflections", L"ov_propSunMoonReflections", L"ls_propSunMoonReflections", 0, 1) != 0;
    g_settings.blueWaves = LoadIntWithOverride(L"blueWaves", L"ov_blueWaves", L"ls_blueWaves", 0, 1) != 0;
    g_settings.skyPropOpacityPct = LoadIntWithOverride(L"skyPropOpacityPct", L"ov_skyPropOpacityPct", L"ls_skyPropOpacityPct", 40, 100);
    g_settings.skyAtmosOpacityPct = LoadIntWithOverride(L"skyAtmosOpacityPct", L"ov_skyAtmosOpacityPct", L"ls_skyAtmosOpacityPct", 20, 100);
    g_settings.shorePropOpacityPct = LoadIntWithOverride(L"shorePropOpacityPct", L"ov_shorePropOpacityPct", L"ls_shorePropOpacityPct", 40, 100);
    g_settings.waterPropOpacityPct = LoadIntWithOverride(L"waterPropOpacityPct", L"ov_waterPropOpacityPct", L"ls_waterPropOpacityPct", 40, 100);
    g_settings.weatherOpacityPct = LoadIntWithOverride(L"weatherOpacityPct", L"ov_weatherOpacityPct", L"ls_weatherOpacityPct", 40, 100);
    {
        const wchar_t* dirNames[16] = {
            L"propSailboatDir", L"propCruiseDir", L"propPaperBoatDir", L"propSurferDir",
            L"propBottleDir", L"propFishDir", L"propPirateShipDir", L"propWhaleDir",
            L"propSubmarineDir", L"propDuckDir", L"propSwimmerDir", L"propSeagullDir",
            L"propBirdsDir", L"propPlaneDir", L"propBalloonDir", L"propCloudsDir"
        };
    for (int i = 0; i < 16; ++i) {
            wchar_t ovk[32], lsk[32];
            swprintf_s(ovk, L"ov_propDir%d", i);
            swprintf_s(lsk, L"ls_propDir%d", i);
            g_settings.propDir[i] = LoadEnumWithOverride(dirNames[i], ovk, lsk, {L"auto", L"ltr", L"rtl"}, 0);
        }
    }

    g_settings.monitorMode = static_cast<MonitorMode>(LoadEnumWithOverride(
        L"monitorMode", L"ov_monitorMode", L"ls_monitorMode", {L"primary", L"all", L"specific"}, 0));
    g_settings.monitorNumber = LoadIntWithOverride(L"monitorNumber", L"ov_monitorNumber", L"ls_monitorNumber", 1, 16);
    g_settings.posX = Wh_GetIntSetting(L"posX");
    g_settings.posY = Wh_GetIntSetting(L"posY");

    g_settings.lockPosition = LoadIntWithOverride(L"lockPosition", L"ov_lockPosition", L"ls_lockPosition", 0, 1) != 0;
    g_settings.clickThrough = LoadIntWithOverride(L"clickThrough", L"ov_clickThrough", L"ls_clickThrough", 0, 1) != 0;
    g_settings.pinToDesktop = LoadIntWithOverride(L"pinToDesktop", L"ov_pinToDesktop", L"ls_pinToDesktop", 0, 1) != 0;
    g_settings.pauseInFullscreen = LoadIntWithOverride(L"pauseInFullscreen", L"ov_pauseFullscreen", L"ls_pauseFullscreen", 0, 1) != 0;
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
    SolidBrush hubBrush(ScaleC(handColor));
    g.FillEllipse(&hubBrush, center.X - hubR, center.Y - hubR, hubR * 2.0f, hubR * 2.0f);

    REAL pinR = hubR * 0.36f;
    SolidBrush pinBrush(ScaleC(pinColor));
    g.FillEllipse(&pinBrush, center.X - pinR, center.Y - pinR, pinR * 2.0f, pinR * 2.0f);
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
            GraphicsPath sp;
            AddRoundedRectPath(sp, x0 + W * 0.010f, cy + W * 0.016f, cardW, cardH, r);
            SolidBrush sb(Color(ScaleAlpha(static_cast<int>(55 * alphaScale)), 0, 0, 0));
            g.FillPath(&sb, &sp);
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

        Pen hp(ScaleC(hingeCol), std::max(1.2f, W * 0.006f));
        g.DrawLine(&hp, PointF(x0 + 2.0f, midY), PointF(x0 + cardW - 2.0f, midY));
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
        SolidBrush haloB(ScaleC(Color(60, col.GetR(), col.GetG(), col.GetB())));
        g.FillEllipse(&haloB, dx - dotR * 1.55f, dy - dotR * 1.55f, dotR * 3.1f, dotR * 3.1f);
        if (g_settings.shadowIntensity > 0) {
            SolidBrush shB(Color(ScaleAlpha(static_cast<int>(65 * alphaScale)), 0, 0, 0));
            g.FillEllipse(&shB, dx - dotR + W * 0.005f, dy - dotR + W * 0.008f, dotR * 2.0f, dotR * 2.0f);
        }
        SolidBrush db(ScaleC(col));
        g.FillEllipse(&db, dx - dotR, dy - dotR, dotR * 2.0f, dotR * 2.0f);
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
                        SolidBrush shB(Color(ScaleAlpha(static_cast<int>(65 * alphaScale)), 0, 0, 0));
                        g.FillEllipse(&shB, cx - dotR + W * 0.004f, cy - dotR + W * 0.006f, dotR * 2.0f, dotR * 2.0f);
                    }
                    if (g_settings.textOpacity > 0) {
                        SolidBrush lb(ScaleC(litCol));
                        g.FillEllipse(&lb, cx - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
                    }
                    if (g_settings.textBorderWidth > 0) {
                        Pen bp(ScaleC(litBorder), std::max(0.8f, static_cast<REAL>(g_settings.textBorderWidth) * 0.6f));
                        g.DrawEllipse(&bp, cx - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
                    }
                } else {
                    SolidBrush db(ScaleC(dimCol));
                    g.FillEllipse(&db, cx - dotR * 0.72f, cy - dotR * 0.72f, dotR * 1.44f, dotR * 1.44f);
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
                SolidBrush shB(Color(ScaleAlpha(static_cast<int>(55 * alphaScale)), 0, 0, 0));
                g.FillEllipse(&shB, nx - dotR + W * 0.004f, ny - dotR + W * 0.006f, dotR * 2.0f, dotR * 2.0f);
            }
            SolidBrush db(ScaleC(handCol));
            g.FillEllipse(&db, nx - dotR, ny - dotR, dotR * 2.0f, dotR * 2.0f);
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
    SolidBrush hubBrush(ScaleC(handCol));
    g.FillEllipse(&hubBrush, center.X - hubR, center.Y - hubR, hubR * 2.0f, hubR * 2.0f);
    REAL pinR = hubR * 0.36f;
    SolidBrush pinBrush(ScaleC(pinCol));
    g.FillEllipse(&pinBrush, center.X - pinR, center.Y - pinR, pinR * 2.0f, pinR * 2.0f);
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
    Pen arcPen(ScaleC(baseArcCol), std::max(1.4f, W * 0.007f));
    arcPen.SetStartCap(LineCapRound); arcPen.SetEndCap(LineCapRound);
    g.DrawArc(&arcPen, center.X - arcR, arcCY - arcR, arcR * 2.0f, arcR * 2.0f, 180.0f, 180.0f);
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
        SolidBrush sunB(ScaleC(Color(255, 255, 202, 68)));
        g.FillEllipse(&sunB, bx - bodyR, by - bodyR, bodyR * 2.0f, bodyR * 2.0f);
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

    const WeatherMode pool[4] = { WeatherMode::Sunny, WeatherMode::Rain, WeatherMode::Snow, WeatherMode::Storm };
    auto NextDurationMs = [&]() -> ULONGLONG {
        if (g_settings.weatherRandomTime) {
            return static_cast<ULONGLONG>(10 + (NextWeatherRand() % 3591)) * 1000ULL;
        }
        return static_cast<ULONGLONG>(ClampInt(g_settings.weatherDurationSec, 10, 3600)) * 1000ULL;
    };

    if (g_randWeatherNextTick == 0) {
        g_weatherRngState ^= static_cast<unsigned int>(nowTick & 0xFFFFFFFFu);
        g_randWeatherCur = pool[NextWeatherRand() % 4];
        g_randWeatherPrev = g_randWeatherCur;
        g_randWeatherMix = 1.0f;
        g_randWeatherNextTick = nowTick + NextDurationMs();
        g_randWeatherLastTick = nowTick;
        return;
    }

    float dt = (g_randWeatherLastTick != 0) ? ClampFloat(static_cast<float>(nowTick - g_randWeatherLastTick) / 1000.0f, 0.0f, 0.2f) : 0.033f;
    g_randWeatherLastTick = nowTick;

    if (nowTick >= g_randWeatherNextTick) {
        WeatherMode nextW = pool[NextWeatherRand() % 4];
        if (nextW == g_randWeatherCur) {
            nextW = pool[(static_cast<int>(nextW) + 1) % 4];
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
    if (g_settings.skyAtmosphere == SkyAtmosphere::Day) return false;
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
        if (g_settings.shorelineProp2 == ShorelineProp2::Bridge) {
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
           g_settings.propKite || g_settings.propBirds || g_settings.propPlane ||
           g_settings.propBalloon || g_settings.propClouds ||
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
    Pen mastPen(Color(255, 92, 68, 48), 1.6f * s);
    g.DrawLine(&mastPen, PointF(0.0f, -2.0f * s), PointF(0.0f, -23.0f * s));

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
        Pen hornP(Color(ha, 255, 224, 110), 1.4f * s);
        g.DrawArc(&hornP, -hr, -20.0f * s - hr * 0.5f, hr * 2.0f, hr, 210.0f, 120.0f);
    }

    // Smokestacks + animated smoke puffs (ship sails right-to-left)
    for (int f = 0; f < 2; ++f) {
        REAL fx = (-4.0f + f * 7.5f) * s;
        SolidBrush stackB(Color(255, 220, 68, 56));
        g.FillRectangle(&stackB, fx, -16.0f * s, 3.8f * s, 5.5f * s);
        g.DrawRectangle(&outline, fx, -16.0f * s, 3.8f * s, 5.5f * s);

        for (int p = 0; p < (IsPropBurst() ? 4 : 3); ++p) {
            double age = std::fmod(pTime * (IsPropHover() ? 1.5 : 0.9) + f * 0.45 + p * 0.28, 1.0);
            REAL px = fx + 2.0f * s + static_cast<REAL>(age) * 14.0f * s;
            REAL py = -17.5f * s - static_cast<REAL>(age) * (IsPropBurst() ? 15.0f : 10.0f) * s;
            REAL pr = (1.8f + static_cast<REAL>(age) * (IsPropBurst() ? 3.2f : 2.4f)) * s;
            BYTE pa = static_cast<BYTE>((1.0 - age) * 150.0);
            SolidBrush puff(Color(pa, 238, 240, 244));
            g.FillEllipse(&puff, px - pr, py - pr, pr * 2.0f, pr * 2.0f);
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
        SolidBrush dropB(Color(static_cast<BYTE>((1.0 - age) * 225), 245, 250, 255));
        g.FillEllipse(&dropB, dx - dr * 0.5f, dy - dr * 0.5f, dr, dr);
    }

    // Pointed surfboard with tail fin & racing stripe
    PointF board[5] = {
        PointF(-12.5f * s, -0.8f * s), PointF(8.0f * s, -1.6f * s),
        PointF(14.0f * s, -0.2f * s), PointF(8.0f * s, 1.6f * s),
        PointF(-12.0f * s, 1.6f * s)
    };
    SolidBrush boardB(Color(255, 255, 198, 52));
    g.FillPolygon(&boardB, board, 5);
    Pen stripeP(Color(255, 232, 74, 62), 1.5f * s);
    g.DrawLine(&stripeP, PointF(-9.0f * s, 0.2f * s), PointF(10.0f * s, 0.0f));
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
    SolidBrush headB(Color(255, 242, 188, 148));
    g.FillEllipse(&headB, -1.2f * s, -18.2f * s, 5.0f * s, 5.0f * s);
    g.DrawEllipse(&outline, -1.2f * s, -18.2f * s, 5.0f * s, 5.0f * s);
    SolidBrush hairB(Color(255, 62, 42, 28));
    g.FillPie(&hairB, -1.4f * s, -18.5f * s, 5.2f * s, 4.2f * s, 175.0f, 195.0f);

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
    SolidBrush ribbonB(Color(255, 214, 62, 54));
    g.FillRectangle(&ribbonB, -2.2f * s, -0.8f * s, 4.4f * s, 1.6f * s);
    g.Restore(scrollSt);

    // Re-stroke glass outline & white specular shine
    g.DrawPolygon(&outline, bottlePts, 10);
    Pen shineP(Color(200, 255, 255, 255), 1.3f * s);
    shineP.SetStartCap(LineCapRound); shineP.SetEndCap(LineCapRound);
    g.DrawLine(&shineP, PointF(-3.6f * s, -2.5f * s), PointF(-3.6f * s, 2.8f * s));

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
    Pen goldTrim(Color(255, 224, 178, 64), 1.4f * s);
    g.DrawLine(&goldTrim, PointF(-13.5f * s, -1.0f * s), PointF(13.2f * s, -1.0f * s));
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
        SolidBrush puffB(Color(pa, 245, 245, 242));
        g.FillEllipse(&puffB, 14.0f * s - pr * 0.5f, -3.5f * s - pr * 0.5f, pr, pr);

        REAL cbx = (15.0f + bu * 26.0f) * s;
        REAL cby = (-2.0f - 4.0f * 10.0f * bu * (1.0f - bu) + bu * 5.0f) * s;
        SolidBrush ballB(Color(static_cast<BYTE>((1.0f - bu * 0.3f) * 245.0f), 30, 32, 36));
        g.FillEllipse(&ballB, cbx - 1.8f * s, cby - 1.8f * s, 3.6f * s, 3.6f * s);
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
    SolidBrush bellyB(Color(255, 224, 236, 244));
    g.FillRectangle(&bellyB, -8.0f * s, -0.5f * s, 20.5f * s, 4.3f * s);
    g.DrawPath(&outline, &bodyP);

    // Friendly eye & pectoral fin
    SolidBrush eyeB(Color(255, 22, 26, 34));
    g.FillEllipse(&eyeB, 6.8f * s, -4.5f * s, 2.2f * s, 2.2f * s);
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
    SolidBrush bodyB(Color(255, 255, 118, 64));
    g.FillEllipse(&bodyB, -6.5f * s, -4.0f * s, 13.5f * s, 8.0f * s);
    g.DrawEllipse(&outline, -6.5f * s, -4.0f * s, 13.5f * s, 8.0f * s);

    // Eye
    SolidBrush eyeB(Color(255, 25, 25, 28));
    g.FillEllipse(&eyeB, 3.0f * s, -1.8f * s, 1.8f * s, 1.8f * s);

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
        PointF(edgeX, baseY + 26.0f * s),
        PointF(edgeX, baseY - 22.0f * s),
        PointF(edgeX + dir * 23.0f * s, baseY - 19.0f * s),
        PointF(edgeX + dir * 35.0f * s, baseY - 4.0f * s),
        PointF(edgeX + dir * 40.0f * s, baseY + 26.0f * s)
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
    SolidBrush lampB(isNightLight ? Color(255, 255, 224, 102) : Color(255, 168, 214, 238));
    g.FillRectangle(&lampB, -3.2f * s, -24.5f * s, 6.4f * s, 4.5f * s);
    if (!isNightLight) {
        Pen glassGlint(Color(200, 255, 255, 255), 1.0f * s);
        g.DrawLine(&glassGlint, PointF(-1.8f * s, -23.8f * s), PointF(-0.5f * s, -20.8f * s));
    }
    g.DrawRectangle(&outline, -3.2f * s, -24.5f * s, 6.4f * s, 4.5f * s);
    PointF roof[3] = { PointF(-4.2f * s, -24.5f * s), PointF(0.0f, -28.5f * s), PointF(4.2f * s, -24.5f * s) };
    g.FillPolygon(&redB, roof, 3);
    g.DrawPolygon(&outline, roof, 3);

    if (!isNightLight) {
        // Daytime coastal wind-sock / pennant fluttering on lighthouse roof
        REAL fw = std::sin(static_cast<REAL>(pTime * 7.0)) * 1.4f * s;
        Pen poleP(Color(235, 50, 52, 58), 1.0f * s);
        g.DrawLine(&poleP, PointF(0.0f, -28.5f * s), PointF(0.0f, -34.0f * s));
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

void DrawCartoonCity(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                     REAL shoreY, const SYSTEMTIME& sysTime, double pTime, REAL s) {
    bool isNight = IsEasterEggNight(sysTime);
    if (g_settings.weatherAffectsProps) {
        float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
        GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
        if (wStorm + wRain > 0.45f) isNight = true;
    }
    float bu = GetPropBurstU(PropBurstZone::Shoreline);
    bool hover = IsPropHover();
    REAL beachLift = (g_settings.shorelineProp1 != ShorelineProp1::Off) ? 11.0f * s : 0.0f;
    REAL baseY = oy + shoreY + 8.0f * s - beachLift;

    Pen outline(Color(isNight ? 215 : 225, 24, 28, 40), 1.0f * s);
    outline.SetLineJoin(LineJoinRound);

    // 0. Distant background skyline silhouettes for depth
    struct BgTower { REAL xFrac; REAL w; REAL h; };
    const BgTower bgTowers[] = {
        { 0.09f, 16.0f, 44.0f },
        { 0.22f, 20.0f, 56.0f },
        { 0.41f, 18.0f, 66.0f },
        { 0.54f, 22.0f, 52.0f },
        { 0.72f, 18.0f, 60.0f },
        { 0.86f, 16.0f, 42.0f }
    };
    SolidBrush bgSilB(isNight ? Color(210, 22, 28, 46) : Color(195, 148, 168, 190));
    for (const auto& bt : bgTowers) {
        REAL bx = ox + W * bt.xFrac;
        REAL bw = bt.w * s;
        REAL bh = bt.h * s;
        g.FillRectangle(&bgSilB, bx, baseY - bh, bw, bh + 18.0f * s);
    }

    // 1. Foreground waterfront buildings (architectural variety + 3D side bevels)
    struct BuildingSpec {
        REAL xFrac;
        REAL w;
        REAL h;
        int style; // 0: gable/turbine, 1: stepped art-deco, 2: curved glass, 3: tall spire, 4: water-tank/neon, 5: sloped/flags, 6: crane tower
        int cols;
        int rows;
    };
    const BuildingSpec bldgs[] = {
        { 0.03f, 24.0f, 34.0f, 0, 3, 4 },
        { 0.14f, 27.0f, 49.0f, 1, 3, 6 },
        { 0.26f, 25.0f, 44.0f, 2, 3, 5 },
        { 0.37f, 30.0f, 66.0f, 3, 4, 8 },
        { 0.51f, 26.0f, 42.0f, 4, 3, 5 },
        { 0.63f, 25.0f, 38.0f, 5, 3, 4 },
        { 0.76f, 28.0f, 54.0f, 6, 4, 7 }
    };

    const Color dayBody[4]   = {
        Color(255, 214, 208, 198), // warm limestone
        Color(255, 178, 198, 218), // coastal slate
        Color(255, 142, 188, 218), // glass tower blue
        Color(255, 222, 186, 168)  // warm terracotta-sand
    };
    const Color nightBody[4] = {
        Color(255,  36,  44,  68),
        Color(255,  30,  38,  58),
        Color(255,  26,  36,  56),
        Color(255,  44,  52,  76)
    };

    for (int idx = 0; idx < 7; ++idx) {
        const auto& b = bldgs[idx];
        REAL bx = ox + W * b.xFrac;
        REAL bw = b.w * s;
        REAL bh = b.h * s;
        REAL topY = baseY - bh;

        Color baseCol = isNight ? nightBody[idx % 4] : dayBody[idx % 4];
        SolidBrush bodyB(baseCol);
        SolidBrush shadeB(Color(90, 12, 16, 28));

        if (b.style == 2) {
            // Curved-top modern glass tower
            GraphicsPath gp;
            gp.AddArc(bx, topY - 4.0f * s, bw, 12.0f * s, 180.0f, 180.0f);
            gp.AddLine(bx + bw, topY + 2.0f * s, bx + bw, baseY + 18.0f * s);
            gp.AddLine(bx + bw, baseY + 18.0f * s, bx, baseY + 18.0f * s);
            gp.CloseFigure();
            g.FillPath(&bodyB, &gp);
            // Diagonal sunlit glass sheen
            if (!isNight) {
                GraphicsState gs = g.Save();
                g.SetClip(&gp, CombineModeIntersect);
                SolidBrush sheenB(Color(65, 255, 255, 255));
                PointF sheen[4] = {
                    PointF(bx + 2.0f * s, baseY),
                    PointF(bx + 9.0f * s, baseY),
                    PointF(bx + bw, topY + 6.0f * s),
                    PointF(bx + bw - 7.0f * s, topY + 6.0f * s)
                };
                g.FillPolygon(&sheenB, sheen, 4);
                g.Restore(gs);
            }
            g.DrawPath(&outline, &gp);
        } else {
            g.FillRectangle(&bodyB, bx, topY, bw, bh + 18.0f * s);
            g.FillRectangle(&shadeB, bx + bw * 0.76f, topY, bw * 0.24f, bh + 18.0f * s);
            g.DrawRectangle(&outline, bx, topY, bw, bh + 18.0f * s);
        }

        // Rooftop architectural details
        if (b.style == 1 || b.style == 3) {
            REAL capW = bw * 0.62f;
            REAL capH = (b.style == 3 ? 8.5f : 6.5f) * s;
            g.FillRectangle(&bodyB, bx + (bw - capW) * 0.5f, topY - capH, capW, capH);
            g.DrawRectangle(&outline, bx + (bw - capW) * 0.5f, topY - capH, capW, capH);
            if (b.style == 3) {
                REAL c2W = bw * 0.34f;
                REAL c2H = 5.5f * s;
                g.FillRectangle(&bodyB, bx + (bw - c2W) * 0.5f, topY - capH - c2H, c2W, c2H);
                g.DrawRectangle(&outline, bx + (bw - c2W) * 0.5f, topY - capH - c2H, c2W, c2H);
                REAL spireX = bx + bw * 0.5f;
                REAL spireBase = topY - capH - c2H;
                Pen spireP(Color(235, isNight ? 185 : 65, isNight ? 200 : 75, isNight ? 225 : 90), 1.35f * s);
                g.DrawLine(&spireP, PointF(spireX, spireBase), PointF(spireX, spireBase - 11.0f * s));
                if (isNight) {
                    float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(pTime * 3.8));
                    BYTE ba = static_cast<BYTE>(80 + pulse * 175.0f);
                    SolidBrush glowB(Color(static_cast<BYTE>(ba / 3), 255, 72, 64));
                    g.FillEllipse(&glowB, spireX - 3.6f * s, spireBase - 14.6f * s, 7.2f * s, 7.2f * s);
                    SolidBrush dotB(Color(ba, 255, 84, 72));
                    g.FillEllipse(&dotB, spireX - 1.6f * s, spireBase - 12.6f * s, 3.2f * s, 3.2f * s);
                }
            }
        } else if (b.style == 5) {
            PointF roof[3] = {
                PointF(bx, topY),
                PointF(bx + bw, topY - 7.5f * s),
                PointF(bx + bw, topY)
            };
            g.FillPolygon(&bodyB, roof, 3);
            g.DrawPolygon(&outline, roof, 3);
        } else if (b.style == 4) {
            // Classic rooftop water tower
            REAL wx = bx + bw * 0.65f;
            Pen legP(Color(220, isNight ? 110 : 75, isNight ? 120 : 80, isNight ? 140 : 90), 1.0f * s);
            g.DrawLine(&legP, PointF(wx - 2.5f * s, topY), PointF(wx - 1.8f * s, topY - 4.0f * s));
            g.DrawLine(&legP, PointF(wx + 2.5f * s, topY), PointF(wx + 1.8f * s, topY - 4.0f * s));
            SolidBrush tankB(Color(255, isNight ? 72 : 168, isNight ? 58 : 118, isNight ? 56 : 82));
            g.FillRectangle(&tankB, wx - 3.2f * s, topY - 9.0f * s, 6.4f * s, 5.2f * s);
            g.DrawRectangle(&outline, wx - 3.2f * s, topY - 9.0f * s, 6.4f * s, 5.2f * s);
        } else if (b.style == 6 && isNight) {
            REAL spireX = bx + bw * 0.5f;
            Pen antP(Color(220, 175, 190, 215), 1.1f * s);
            g.DrawLine(&antP, PointF(spireX, topY), PointF(spireX, topY - 8.5f * s));
            float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(pTime * 3.8 + 2.1));
            BYTE ba = static_cast<BYTE>(80 + pulse * 175.0f);
            SolidBrush dotB(Color(ba, 255, 84, 72));
            g.FillEllipse(&dotB, spireX - 1.4f * s, topY - 9.8f * s, 2.8f * s, 2.8f * s);
        }

        // Windows grid
        REAL padX = 3.2f * s;
        REAL padY = 4.5f * s;
        REAL cellW = (bw - padX * 2.0f) / b.cols;
        REAL cellH = (bh - 20.0f * s) / b.rows;
        REAL winW = std::max(1.8f * s, cellW * 0.56f);
        REAL winH = std::max(2.0f * s, cellH * 0.54f);

        for (int r = 0; r < b.rows; ++r) {
            for (int c = 0; c < b.cols; ++c) {
                REAL wx = bx + padX + c * cellW + (cellW - winW) * 0.5f;
                REAL wy = topY + padY + r * cellH;
                if (isNight) {
                    int hash = (idx * 31 + r * 17 + c * 13);
                    double phase = pTime * (0.45 + (hash % 5) * 0.12) + hash * 0.7;
                    bool lit = (std::sin(phase) > -0.12) || ((hash % 4) == 0);
                    if (lit) {
                        Color wc = ((hash % 5) == 0) ? Color(240, 126, 224, 248) : Color(245, 255, 214, 112);
                        SolidBrush wb(wc);
                        g.FillRectangle(&wb, wx, wy, winW, winH);
                    } else {
                        SolidBrush darkW(Color(180, 18, 24, 38));
                        g.FillRectangle(&darkW, wx, wy, winW, winH);
                    }
                } else {
                    REAL shimmer = 0.0f;
                    if (bu >= 0.0f) {
                        REAL normX = (wx - ox) / std::max(1.0f, W);
                        REAL dist = std::abs(normX - bu);
                        if (dist < 0.14f) shimmer = 1.0f - (dist / 0.14f);
                    }
                    BYTE rC = static_cast<BYTE>(136 + shimmer * 116.0f);
                    BYTE gC = static_cast<BYTE>(194 + shimmer * 58.0f);
                    BYTE bC = static_cast<BYTE>(234 + shimmer * 21.0f);
                    SolidBrush wb(Color(235, rC, gC, bC));
                    g.FillRectangle(&wb, wx, wy, winW, winH);
                }
            }
        }
    }

    // 2. Waterfront promenade / boulevard + seawall + streetlamps
    REAL roadY = baseY - 12.5f * s;
    SolidBrush roadB(Color(245, isNight ? 28 : 78, isNight ? 32 : 84, isNight ? 44 : 96));
    g.FillRectangle(&roadB, ox, roadY, W, 16.0f * s);
    Pen curbP(Color(210, isNight ? 88 : 196, isNight ? 100 : 204, isNight ? 126 : 214), 1.1f * s);
    g.DrawLine(&curbP, PointF(ox, roadY), PointF(ox + W, roadY));

    // Promenade streetlamps
    for (int lp = 1; lp <= 4; ++lp) {
        REAL lx = ox + W * (lp * 0.20f);
        Pen postP(Color(220, isNight ? 90 : 62, isNight ? 100 : 68, isNight ? 120 : 78), 1.0f * s);
        g.DrawLine(&postP, PointF(lx, roadY), PointF(lx, roadY - 7.0f * s));
        if (isNight) {
            SolidBrush lampGlow(Color(75, 255, 224, 132));
            g.FillEllipse(&lampGlow, lx - 3.6f * s, roadY - 10.6f * s, 7.2f * s, 7.2f * s);
            SolidBrush lampBulb(Color(245, 255, 236, 168));
            g.FillEllipse(&lampBulb, lx - 1.3f * s, roadY - 8.3f * s, 2.6f * s, 2.6f * s);
        } else {
            SolidBrush lampBulb(Color(225, 220, 232, 242));
            g.FillEllipse(&lampBulb, lx - 1.2f * s, roadY - 8.2f * s, 2.4f * s, 2.4f * s);
        }
    }

    if (!isNight) {
        // === 6 AM - 6 PM DAYTIME ANIMATIONS ===
        // A. Spinning rooftop wind turbine on building 0
        {
            REAL tx = ox + W * bldgs[0].xFrac + bldgs[0].w * s * 0.5f;
            REAL ty = baseY - bldgs[0].h * s;
            Pen mastP(Color(230, 72, 80, 94), 1.3f * s);
            g.DrawLine(&mastP, PointF(tx, ty), PointF(tx, ty - 11.0f * s));
            REAL hubY = ty - 11.0f * s;
            double rotSpeed = (hover || bu >= 0.0f) ? 6.5 : 2.6;
            REAL baseAng = static_cast<REAL>(pTime * rotSpeed);
            Pen bladeP(Color(245, 248, 250, 252), 1.5f * s);
            bladeP.SetStartCap(LineCapRound); bladeP.SetEndCap(LineCapRound);
            for (int k = 0; k < 3; ++k) {
                REAL a = baseAng + k * (2.0f * static_cast<float>(kPi) / 3.0f);
                g.DrawLine(&bladeP, PointF(tx, hubY), PointF(tx + std::cos(a) * 6.5f * s, hubY + std::sin(a) * 6.5f * s));
            }
        }

        // B. Swinging rooftop crane on building 6
        {
            const auto& cb = bldgs[6];
            REAL cx = ox + W * cb.xFrac + cb.w * s * 0.45f;
            REAL cy = baseY - cb.h * s;
            Pen craneP(Color(235, 228, 152, 42), 1.5f * s);
            craneP.SetLineJoin(LineJoinRound);
            g.DrawLine(&craneP, PointF(cx, cy), PointF(cx, cy - 10.0f * s));
            REAL swing = std::sin(static_cast<REAL>(pTime * 0.9)) * 2.5f * s;
            g.DrawLine(&craneP, PointF(cx - 5.0f * s, cy - 9.0f * s), PointF(cx + 10.0f * s, cy - 10.0f * s + swing * 0.3f));
            Pen cableP(Color(200, 60, 64, 72), 0.9f * s);
            g.DrawLine(&cableP, PointF(cx + 8.5f * s, cy - 9.8f * s + swing * 0.3f), PointF(cx + 8.5f * s + swing * 0.25f, cy - 3.5f * s));
        }

        // C. Fluttering rooftop flag on building 5
        {
            const auto& fb = bldgs[5];
            REAL fx = ox + W * fb.xFrac + fb.w * s * 0.72f;
            REAL fy = baseY - fb.h * s - 5.5f * s;
            Pen poleP(Color(230, 62, 68, 80), 1.0f * s);
            g.DrawLine(&poleP, PointF(fx, fy), PointF(fx, fy - 9.0f * s));
            REAL waveAmp = (bu >= 0.0f || hover) ? 2.2f * s : 1.1f * s;
            REAL fw = std::sin(static_cast<REAL>(pTime * 7.5)) * waveAmp;
            PointF flagPts[3] = {
                PointF(fx, fy - 9.0f * s),
                PointF(fx + 7.5f * s, fy - 7.3f * s + fw),
                PointF(fx, fy - 5.6f * s)
            };
            SolidBrush flB(Color(255, 236, 78, 72));
            g.FillPolygon(&flB, flagPts, 3);
        }

        // D. Daytime waterfront tram & colorful city cars
        double carSpeed = (bu >= 0.0f) ? 36.0 : 21.0;
        for (int c = 0; c < 3; ++c) {
            bool rev = (c == 1);
            REAL cx = ox + WrapPropX(W, pTime + c * 9.0, carSpeed + c * 4.0, 18.0f * s, rev);
            REAL cy = roadY + (rev ? 1.8f : 3.6f) * s;
            if (c == 0) {
                // Cute red & cream coastal tram
                SolidBrush tramB(Color(255, 224, 72, 62));
                GraphicsPath tp;
                AddRoundedRectPath(tp, cx - 8.0f * s, cy - 4.2f * s, 16.0f * s, 4.6f * s, 1.4f * s);
                g.FillPath(&tramB, &tp);
                SolidBrush winB(Color(235, 236, 246, 255));
                g.FillRectangle(&winB, cx - 5.8f * s, cy - 3.3f * s, 11.6f * s, 1.8f * s);
                g.DrawPath(&outline, &tp);
            } else {
                Color carCol = (c == 1) ? Color(255, 246, 194, 58) : Color(255, 62, 164, 224);
                SolidBrush carB(carCol);
                GraphicsPath cp;
                AddRoundedRectPath(cp, cx - 5.0f * s, cy - 3.0f * s, 10.0f * s, 3.2f * s, 1.2f * s);
                g.FillPath(&carB, &cp);
                g.DrawPath(&outline, &cp);
            }
        }

        // E. Daytime interactive burst: celebratory floating balloons rising from rooftops
        if (bu >= 0.0f) {
            const Color bCols[3] = { Color(240, 244, 86, 94), Color(240, 250, 198, 62), Color(240, 74, 186, 236) };
            for (int bi = 0; bi < 3; ++bi) {
                REAL bx = ox + W * (0.22f + bi * 0.28f) + std::sin(bu * 6.0f + bi) * 4.0f * s;
                REAL by = baseY - (38.0f + bi * 10.0f) * s - bu * 26.0f * s;
                BYTE ba = static_cast<BYTE>(std::sin(bu * static_cast<float>(kPi)) * 235.0f);
                SolidBrush bb(Color(ba, bCols[bi].GetR(), bCols[bi].GetG(), bCols[bi].GetB()));
                g.FillEllipse(&bb, bx - 2.6f * s, by - 3.2f * s, 5.2f * s, 6.4f * s);
            }
        }
    } else {
        // === 6 PM - 6 AM NIGHTTIME ANIMATIONS ===
        // A. Pulsing neon rooftop sign on building 4
        {
            const auto& nb = bldgs[4];
            REAL nx = ox + W * nb.xFrac + 3.0f * s;
            REAL ny = baseY - nb.h * s - 5.2f * s;
            float neonPulse = 0.65f + 0.35f * std::sin(static_cast<float>(pTime * 4.2)) + g_propAudioLevel * 0.35f;
            BYTE na = static_cast<BYTE>(ClampFloat(neonPulse * 240.0f, 0.0f, 255.0f));
            SolidBrush neonB(Color(na, 58, 224, 245));
            g.FillRectangle(&neonB, nx, ny, (nb.w * 0.48f) * s, 3.2f * s);
        }

        // B. Nighttime headlight & taillight streaks gliding along the boulevard
        for (int c = 0; c < 4; ++c) {
            bool rev = (c % 2 == 1);
            REAL cx = ox + WrapPropX(W, pTime + c * 7.2, 26.0 + c * 5.0, 18.0f * s, rev);
            REAL cy = roadY + (rev ? 1.8f : 3.6f) * s;
            REAL dir = rev ? -1.0f : 1.0f;
            SolidBrush headB(Color(235, 255, 240, 152));
            SolidBrush tailB(Color(225, 255, 68, 62));
            g.FillEllipse(&headB, cx + dir * 4.2f * s - 1.5f * s, cy - 1.2f * s, 3.0f * s, 2.2f * s);
            g.FillEllipse(&tailB, cx - dir * 4.2f * s - 1.3f * s, cy - 1.1f * s, 2.6f * s, 2.0f * s);
        }

        // C. Nighttime interactive burst: colorful city fireworks blooming above the skyline
        if (bu >= 0.0f) {
            const REAL fwX[2] = { 0.28f, 0.72f };
            const REAL fwY[2] = { 70.0f, 64.0f };
            const Color fwCol[2] = { Color(255, 255, 198, 72), Color(255, 118, 226, 255) };
            for (int f = 0; f < 2; ++f) {
                float localU = std::clamp((bu - f * 0.22f) / 0.78f, 0.0f, 1.0f);
                if (localU <= 0.0f || localU >= 1.0f) continue;
                REAL cx = ox + W * fwX[f];
                REAL cy = baseY - fwY[f] * s;
                REAL rad = localU * 16.0f * s;
                BYTE fa = static_cast<BYTE>((1.0f - localU) * 245.0f);
                Pen sparkP(Color(fa, fwCol[f].GetR(), fwCol[f].GetG(), fwCol[f].GetB()), 1.3f * s);
                sparkP.SetStartCap(LineCapRound); sparkP.SetEndCap(LineCapRound);
                for (int r = 0; r < 8; ++r) {
                    REAL ang = r * (static_cast<float>(kPi) / 4.0f) + f * 0.4f;
                    g.DrawLine(&sparkP,
                               PointF(cx + std::cos(ang) * rad * 0.35f, cy + std::sin(ang) * rad * 0.35f),
                               PointF(cx + std::cos(ang) * rad, cy + std::sin(ang) * rad));
                }
            }
        }
    }
    (void)H;
}

void DrawCartoonTowerBridge(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                            REAL shoreY, const SYSTEMTIME& sysTime, double pTime, REAL s) {
    bool isNight = IsEasterEggNight(sysTime);
    if (g_settings.weatherAffectsProps) {
        float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
        GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
        if (wStorm + wRain > 0.45f) isNight = true;
    }
    float bu = GetPropBurstU(PropBurstZone::Shoreline);
    bool hover = IsPropHover();
    REAL beachLift = (g_settings.shorelineProp1 != ShorelineProp1::Off) ? 11.0f * s : 0.0f;
    REAL baseY = oy + shoreY + 8.0f * s - beachLift;

    Pen outline(Color(isNight ? 215 : 225, 22, 26, 38), 1.0f * s);
    outline.SetLineJoin(LineJoinRound);

    // Richer warm golden-sandstone & cerulean steel scheme (Day) / moonlit slate & sapphire (Night)
    Color stoneCol   = isNight ? Color(255,  64,  70,  94) : Color(255, 240, 214, 174);
    Color stoneShade = isNight ? Color(255,  44,  48,  68) : Color(255, 206, 174, 132);
    Color pierCol    = isNight ? Color(255,  50,  54,  74) : Color(255, 212, 184, 146);
    Color roofCol    = isNight ? Color(255,  28,  38,  60) : Color(255,  52,  66,  92);
    Color steelCol   = isNight ? Color(255,  36,  76, 138) : Color(255,  42, 118, 204);
    Color steelHi    = isNight ? Color(210,  92, 152, 220) : Color(220, 176, 224, 255);
    Color roadCol    = isNight ? Color(255,  26,  30,  44) : Color(255,  54,  60,  72);

    // Wide twin-tower spacing (0.17*W and 0.83*W -> 66% span!)
    REAL towerX[2] = { ox + W * 0.17f, ox + W * 0.83f };
    REAL tw = 17.5f * s;
    REAL th = 58.0f * s;
    REAL pierH = 14.5f * s;
    REAL deckY = baseY - pierH;
    REAL skywalkY = baseY - th * 0.78f;

    // 1. Curved catenary suspension cables + vertical suspender rods (outer & inner)
    {
        Pen cableOut(Color(215, 22, 26, 38), 2.4f * s);
        Pen cableIn(steelCol, 1.35f * s);
        cableOut.SetLineJoin(LineJoinRound); cableIn.SetLineJoin(LineJoinRound);

        // Left & right outer catenary curves
        REAL l0x = ox - 2.0f, l0y = deckY - 1.0f * s;
        REAL l1x = towerX[0] - tw * 0.45f, l1y = skywalkY + 2.0f * s;
        PointF lCtrl1(LerpFloat(l0x, l1x, 0.45f), LerpFloat(l0y, l1y, 0.18f));
        PointF lCtrl2(LerpFloat(l0x, l1x, 0.78f), LerpFloat(l0y, l1y, 0.55f));
        g.DrawBezier(&cableOut, PointF(l0x, l0y), lCtrl1, lCtrl2, PointF(l1x, l1y));
        g.DrawBezier(&cableIn,  PointF(l0x, l0y), lCtrl1, lCtrl2, PointF(l1x, l1y));

        REAL r0x = towerX[1] + tw * 0.45f, r0y = skywalkY + 2.0f * s;
        REAL r1x = ox + W + 2.0f, r1y = deckY - 1.0f * s;
        PointF rCtrl1(LerpFloat(r0x, r1x, 0.22f), LerpFloat(r0y, r1y, 0.45f));
        PointF rCtrl2(LerpFloat(r0x, r1x, 0.55f), LerpFloat(r0y, r1y, 0.82f));
        g.DrawBezier(&cableOut, PointF(r0x, r0y), rCtrl1, rCtrl2, PointF(r1x, r1y));
        g.DrawBezier(&cableIn,  PointF(r0x, r0y), rCtrl1, rCtrl2, PointF(r1x, r1y));

        // Vertical suspender rods on outer spans
        Pen rodP(Color(185, steelCol.GetR(), steelCol.GetG(), steelCol.GetB()), 0.85f * s);
        for (int k = 1; k <= 3; ++k) {
            float t = k * 0.25f;
            REAL lx = LerpFloat(l0x, l1x, t);
            REAL ly = LerpFloat(l0y, l1y, t * t);
            g.DrawLine(&rodP, PointF(lx, ly), PointF(lx, deckY));
            REAL rx = LerpFloat(r0x, r1x, t);
            REAL ry = LerpFloat(r0y, r1y, 1.0f - (1.0f - t) * (1.0f - t));
            g.DrawLine(&rodP, PointF(rx, ry), PointF(rx, deckY));
        }
    }

    // 2. Upper Blue Truss Skywalk connecting the wide twin towers
    {
        REAL swX = towerX[0] + tw * 0.42f;
        REAL swW = (towerX[1] - tw * 0.42f) - swX;
        REAL swH = 6.0f * s;
        SolidBrush steelB(steelCol);
        g.FillRectangle(&steelB, swX, skywalkY, swW, swH);
        g.DrawRectangle(&outline, swX, skywalkY, swW, swH);
        Pen latP(steelHi, 0.85f * s);
        int segs = 12;
        REAL segW = swW / segs;
        for (int i = 0; i < segs; ++i) {
            REAL x0 = swX + i * segW;
            g.DrawLine(&latP, PointF(x0, skywalkY), PointF(x0 + segW, skywalkY + swH));
            g.DrawLine(&latP, PointF(x0 + segW, skywalkY), PointF(x0, skywalkY + swH));
        }
        // Central gold crest emblem
        REAL midX = ox + W * 0.50f;
        SolidBrush crestB(Color(255, 248, 202, 72));
        g.FillEllipse(&crestB, midX - 3.6f * s, skywalkY - 1.2f * s, 7.2f * s, 8.2f * s);
        g.DrawEllipse(&outline, midX - 3.6f * s, skywalkY - 1.2f * s, 7.2f * s, 8.2f * s);

        if (!isNight) {
            for (int f = 0; f < 2; ++f) {
                REAL fx = swX + swW * (f == 0 ? 0.25f : 0.75f);
                Pen poleP(Color(230, 58, 64, 76), 1.0f * s);
                g.DrawLine(&poleP, PointF(fx, skywalkY), PointF(fx, skywalkY - 8.5f * s));
                REAL waveAmp = 1.1f * s + ((bu >= 0.0f) ? std::sin(bu * static_cast<float>(kPi)) * 1.1f * s : (hover ? 0.8f * s : 0.0f));
                REAL fw = std::sin(static_cast<REAL>(g_cloudAnimTime * 7.2 + f * 1.8)) * waveAmp;
                PointF fl[3] = {
                    PointF(fx, skywalkY - 8.5f * s),
                    PointF(fx + 7.0f * s, skywalkY - 7.0f * s + fw),
                    PointF(fx, skywalkY - 5.5f * s)
                };
                SolidBrush flB(f == 0 ? Color(255, 224, 62, 68) : Color(255, 42, 118, 204));
                g.FillPolygon(&flB, fl, 3);
            }
        }
    }

    // 3. Lower Blue Arch Truss Road Deck spanning the full width (with 3-click Bascule Drawbridge Secret!)
    float bridgeU = GetEggProgress(g_eggBridgeStartTick, kEggBridgeDurationMs);
    float bridgeLift = (bridgeU >= 0.0f) ? ClampFloat(std::sin(bridgeU * static_cast<float>(kPi)) * 1.45f, 0.0f, 1.0f) : 0.0f;
    {
        SolidBrush steelB(steelCol);
        SolidBrush roadB(roadCol);
        REAL inL = towerX[0] + tw * 0.42f;
        REAL inR = towerX[1] - tw * 0.42f;
        REAL spanW = inR - inL;
        if (bridgeLift <= 0.02f) {
            g.FillRectangle(&roadB, ox, deckY - 3.8f * s, W, 3.8f * s);
            g.FillRectangle(&steelB, ox, deckY, W, 4.0f * s);
            g.DrawRectangle(&outline, ox, deckY, W, 4.0f * s);
        } else {
            // Outer spans stay flat
            g.FillRectangle(&roadB, ox, deckY - 3.8f * s, inL - ox, 3.8f * s);
            g.FillRectangle(&steelB, ox, deckY, inL - ox, 4.0f * s);
            g.DrawRectangle(&outline, ox, deckY, inL - ox, 4.0f * s);
            g.FillRectangle(&roadB, inR, deckY - 3.8f * s, (ox + W) - inR, 3.8f * s);
            g.FillRectangle(&steelB, inR, deckY, (ox + W) - inR, 4.0f * s);
            g.DrawRectangle(&outline, inR, deckY, (ox + W) - inR, 4.0f * s);

            // Tall-masted ship sailing smoothly through the raised drawbridge!
            REAL sx = ox + W * (0.24f + bridgeU * 0.52f);
            REAL sy = baseY - 2.5f * s;
            BYTE sa = static_cast<BYTE>(ClampFloat(std::sin(bridgeU * static_cast<float>(kPi)) * 255.0f, 0.0f, 255.0f));
            SolidBrush hullB(Color(sa, 118, 66, 42));
            PointF hull[4] = { PointF(sx - 11.0f * s, sy - 4.0f * s), PointF(sx + 11.0f * s, sy - 4.0f * s), PointF(sx + 7.5f * s, sy + 2.0f * s), PointF(sx - 7.5f * s, sy + 2.0f * s) };
            g.FillPolygon(&hullB, hull, 4);
            Pen mastP(Color(sa, 92, 58, 36), 1.4f * s);
            g.DrawLine(&mastP, PointF(sx, sy - 4.0f * s), PointF(sx, sy - 24.0f * s));
            SolidBrush sailB(Color(sa, 246, 242, 230));
            PointF sail[3] = { PointF(sx + 0.5f * s, sy - 23.0f * s), PointF(sx + 10.5f * s, sy - 8.5f * s), PointF(sx + 0.5f * s, sy - 7.5f * s) };
            g.FillPolygon(&sailB, sail, 3);

            // Raised twin bascule leaves hinged at inL and inR
            REAL leafW = spanW * 0.50f;
            REAL ang = bridgeLift * 42.0f;
            {
                GraphicsState bs = g.Save();
                g.TranslateTransform(inL, deckY);
                g.RotateTransform(-ang);
                g.FillRectangle(&roadB, 0.0f, -3.5f * s, leafW, 3.5f * s);
                g.FillRectangle(&steelB, 0.0f, 0.0f, leafW, 3.8f * s);
                g.DrawRectangle(&outline, 0.0f, 0.0f, leafW, 3.8f * s);
                g.Restore(bs);
            }
            {
                GraphicsState bs = g.Save();
                g.TranslateTransform(inR, deckY);
                g.RotateTransform(ang);
                g.FillRectangle(&roadB, -leafW, -3.5f * s, leafW, 3.5f * s);
                g.FillRectangle(&steelB, -leafW, 0.0f, leafW, 3.8f * s);
                g.DrawRectangle(&outline, -leafW, 0.0f, leafW, 3.8f * s);
                g.Restore(bs);
            }
        }

        // Twin-chord arched steel truss between the wide towers
        REAL archX = towerX[0] + tw * 0.42f;
        REAL archW = (towerX[1] - tw * 0.42f) - archX;
        Pen archP(steelCol, 1.9f * s);
        g.DrawArc(&archP, archX, deckY + 0.8f * s, archW, 12.0f * s, 180.0f, 180.0f);
        Pen archHiP(steelHi, 0.85f * s);
        g.DrawArc(&archHiP, archX, deckY + 1.2f * s, archW, 11.2f * s, 180.0f, 180.0f);

        if (isNight) {
            for (int lp = 1; lp <= 9; ++lp) {
                REAL lx = ox + W * (lp * 0.10f);
                float twL = 0.7f + 0.3f * std::sin(static_cast<float>(pTime * 3.0 + lp * 1.1));
                SolidBrush glowB(Color(static_cast<BYTE>(twL * 90.0f), 255, 224, 128));
                g.FillEllipse(&glowB, lx - 3.0f * s, deckY - 6.6f * s, 6.0f * s, 6.0f * s);
                SolidBrush bulbB(Color(245, 255, 238, 174));
                g.FillEllipse(&bulbB, lx - 1.0f * s, deckY - 4.6f * s, 2.0f * s, 2.0f * s);
            }
        }
    }

    // 4. Twin Gothic Bridge Towers with Arched Roadway Portals & Stone Piers
    for (int t = 0; t < 2; ++t) {
        REAL cx = towerX[t];
        REAL bx = cx - tw * 0.5f;
        REAL topY = baseY - th;

        // Beveled stone pier anchored behind Wave 1
        SolidBrush pierB(pierCol);
        PointF pier[4] = {
            PointF(bx - 3.2f * s, baseY + 18.0f * s),
            PointF(bx - 1.8f * s, deckY - 1.5f * s),
            PointF(bx + tw + 1.8f * s, deckY - 1.5f * s),
            PointF(bx + tw + 3.2f * s, baseY + 18.0f * s)
        };
        g.FillPolygon(&pierB, pier, 4);
        g.DrawPolygon(&outline, pier, 4);

        // Sandstone tower shaft + 3D right-edge shading
        SolidBrush bodyB(stoneCol);
        SolidBrush shB(stoneShade);
        g.FillRectangle(&bodyB, bx, topY, tw, th - pierH);
        g.FillRectangle(&shB, bx + tw * 0.72f, topY, tw * 0.28f, th - pierH);
        g.DrawRectangle(&outline, bx, topY, tw, th - pierH);

        // Arched portal opening at road deck level
        SolidBrush portalB(Color(235, isNight ? 18 : 42, isNight ? 22 : 48, isNight ? 34 : 62));
        GraphicsPath portP;
        portP.AddArc(cx - 4.0f * s, deckY - 8.0f * s, 8.0f * s, 7.0f * s, 180.0f, 180.0f);
        portP.AddLine(cx + 4.0f * s, deckY - 4.5f * s, cx + 4.0f * s, deckY - 1.5f * s);
        portP.AddLine(cx - 4.0f * s, deckY - 1.5f * s, cx - 4.0f * s, deckY - 4.5f * s);
        portP.CloseFigure();
        g.FillPath(&portalB, &portP);
        g.DrawPath(&outline, &portP);

        // Horizontal stone stringcourses & corbelled gallery
        g.DrawLine(&outline, PointF(bx - 1.2f * s, topY + th * 0.34f), PointF(bx + tw + 1.2f * s, topY + th * 0.34f));
        g.DrawLine(&outline, PointF(bx - 1.2f * s, topY + th * 0.56f), PointF(bx + tw + 1.2f * s, topY + th * 0.56f));

        // Steep dark-slate hipped roof + corner turrets + gold spire
        SolidBrush roofB(roofCol);
        PointF mainRoof[3] = {
            PointF(bx + 1.5f * s, topY),
            PointF(cx, topY - 15.0f * s),
            PointF(bx + tw - 1.5f * s, topY)
        };
        g.FillPolygon(&roofB, mainRoof, 3);
        g.DrawPolygon(&outline, mainRoof, 3);

        for (int side = 0; side < 2; ++side) {
            REAL tx = (side == 0) ? (bx + 1.5f * s) : (bx + tw - 1.5f * s);
            PointF tur[3] = { PointF(tx - 2.1f * s, topY), PointF(tx, topY - 7.8f * s), PointF(tx + 2.1f * s, topY) };
            g.FillPolygon(&bodyB, tur, 3);
            g.DrawPolygon(&outline, tur, 3);
        }

        Pen finP(Color(245, 248, 202, 72), 1.4f * s);
        g.DrawLine(&finP, PointF(cx, topY - 15.0f * s), PointF(cx, topY - 19.5f * s));
        if (isNight) {
            float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(pTime * 3.8 + t * 1.6));
            BYTE ba = static_cast<BYTE>(80 + pulse * 175.0f);
            SolidBrush glowB(Color(static_cast<BYTE>(ba / 3), 255, 72, 64));
            g.FillEllipse(&glowB, cx - 3.6f * s, topY - 23.0f * s, 7.2f * s, 7.2f * s);
            SolidBrush dotB(Color(ba, 255, 84, 72));
            g.FillEllipse(&dotB, cx - 1.5f * s, topY - 21.0f * s, 3.0f * s, 3.0f * s);
        }

        // Arched gothic windows on 2 upper tiers
        for (int r = 0; r < 2; ++r) {
            for (int c = 0; c < 2; ++c) {
                REAL wx = bx + 3.8f * s + c * 6.6f * s;
                REAL wy = topY + 5.0f * s + r * 11.0f * s;
                if (isNight) {
                    int h = (t * 17 + r * 11 + c * 7);
                    bool lit = (std::sin(pTime * 0.6 + h) > -0.35);
                    SolidBrush wb(lit ? Color(245, 255, 214, 114) : Color(190, 22, 28, 42));
                    g.FillRectangle(&wb, wx, wy, 3.0f * s, 5.0f * s);
                } else {
                    REAL shimmer = 0.0f;
                    if (bu >= 0.0f) {
                        REAL normX = (wx - ox) / std::max(1.0f, W);
                        REAL dist = std::abs(normX - bu);
                        if (dist < 0.14f) shimmer = 1.0f - (dist / 0.14f);
                    }
                    SolidBrush wb(Color(235,
                                        static_cast<BYTE>(136 + shimmer * 115.0f),
                                        static_cast<BYTE>(194 + shimmer * 58.0f),
                                        static_cast<BYTE>(234 + shimmer * 21.0f)));
                    g.FillRectangle(&wb, wx, wy, 3.0f * s, 5.0f * s);
                }
            }
        }
    }

    // 5. Redesigned Traffic on the Bridge Deck: Stepped Sedans, Yellow Taxi, Double-Decker Bus & Cyclists!
    if (!isNight) {
        for (int c = 0; c < 3; ++c) {
            bool rev = (c == 1);
            REAL cx = ox + WrapPropX(W, g_cloudAnimTime + c * 8.5, 20.0 + c * 4.5, 18.0f * s, rev);
            REAL cy = deckY - (rev ? 2.2f : 1.0f) * s;
            REAL dir = rev ? -1.0f : 1.0f;

            if (c == 2) {
                // Iconic Red Double-Decker Bus with upper & lower windows
                SolidBrush busB(Color(255, 218, 52, 52));
                GraphicsPath bp;
                AddRoundedRectPath(bp, cx - 7.5f * s, cy - 6.6f * s, 15.0f * s, 5.8f * s, 1.3f * s);
                g.FillPath(&busB, &bp);
                SolidBrush winB(Color(235, 214, 240, 255));
                g.FillRectangle(&winB, cx - 5.8f * s, cy - 5.8f * s, 11.6f * s, 1.6f * s);
                g.FillRectangle(&winB, cx - 5.8f * s, cy - 3.4f * s, 11.6f * s, 1.5f * s);
                g.DrawPath(&outline, &bp);
                SolidBrush wheelB(Color(255, 28, 30, 36));
                SolidBrush hubB(Color(255, 200, 206, 214));
                for (int w = -1; w <= 1; w += 2) {
                    REAL wx = cx + w * 4.4f * s;
                    g.FillEllipse(&wheelB, wx - 1.3f * s, cy - 1.3f * s, 2.6f * s, 2.6f * s);
                    g.FillEllipse(&hubB, wx - 0.55f * s, cy - 0.55f * s, 1.1f * s, 1.1f * s);
                }
            } else {
                // Detailed Stepped Sedan (0 = Teal Coupe, 1 = Yellow Taxi Cab with roof sign)
                Color carCol = (c == 0) ? Color(255, 42, 168, 178) : Color(255, 246, 194, 52);
                SolidBrush carB(carCol);
                GraphicsPath bodyP;
                AddRoundedRectPath(bodyP, cx - 5.8f * s, cy - 3.0f * s, 11.6f * s, 2.3f * s, 0.9f * s);
                g.FillPath(&carB, &bodyP);
                // Upper cabin + sloped windshield
                PointF cab[4] = {
                    PointF(cx - 3.4f * s * dir, cy - 3.0f * s),
                    PointF(cx - 2.0f * s * dir, cy - 5.0f * s),
                    PointF(cx + 1.8f * s * dir, cy - 5.0f * s),
                    PointF(cx + 3.4f * s * dir, cy - 3.0f * s)
                };
                g.FillPolygon(&carB, cab, 4);
                g.DrawPolygon(&outline, cab, 4);
                g.DrawPath(&outline, &bodyP);
                // Tinted cabin windows
                SolidBrush glassB(Color(235, 198, 232, 250));
                PointF win[4] = {
                    PointF(cx - 2.6f * s * dir, cy - 3.2f * s),
                    PointF(cx - 1.6f * s * dir, cy - 4.5f * s),
                    PointF(cx + 1.4f * s * dir, cy - 4.5f * s),
                    PointF(cx + 2.6f * s * dir, cy - 3.2f * s)
                };
                g.FillPolygon(&glassB, win, 4);
                if (c == 1) {
                    // Taxi roof sign
                    SolidBrush signB(Color(255, 250, 248, 224));
                    g.FillRectangle(&signB, cx - 1.0f * s, cy - 5.9f * s, 2.0f * s, 0.9f * s);
                }
                // Headlight & taillight accents
                SolidBrush hlB(Color(235, 255, 246, 180));
                SolidBrush tlB(Color(235, 232, 56, 52));
                g.FillEllipse(&hlB, cx + 5.0f * s * dir - 0.7f * s, cy - 2.3f * s, 1.4f * s, 1.2f * s);
                g.FillEllipse(&tlB, cx - 5.2f * s * dir - 0.6f * s, cy - 2.3f * s, 1.2f * s, 1.2f * s);
                // Outlined wheels with hubcaps
                SolidBrush wheelB(Color(255, 28, 30, 36));
                SolidBrush hubB(Color(255, 200, 206, 214));
                for (int w = -1; w <= 1; w += 2) {
                    REAL wx = cx + w * 3.3f * s;
                    g.FillEllipse(&wheelB, wx - 1.2f * s, cy - 1.2f * s, 2.4f * s, 2.4f * s);
                    g.FillEllipse(&hubB, wx - 0.5f * s, cy - 0.5f * s, 1.0f * s, 1.0f * s);
                }
            }
        }

        // Cyclists on bicycles
        for (int b = 0; b < 2; ++b) {
            bool rev = (b == 1);
            REAL bx = ox + WrapPropX(W, g_cloudAnimTime + b * 11.0, 16.0 + b * 3.0, 14.0f * s, rev);
            REAL by = deckY - 1.2f * s;
            REAL dir = rev ? -1.0f : 1.0f;
            Pen wheelP(Color(235, 34, 38, 46), 1.0f * s);
            g.DrawEllipse(&wheelP, bx - 4.2f * s, by - 2.6f * s, 2.6f * s, 2.6f * s);
            g.DrawEllipse(&wheelP, bx + 1.6f * s, by - 2.6f * s, 2.6f * s, 2.6f * s);
            Pen frameP(Color(255, b == 0 ? 52 : 232, b == 0 ? 168 : 96, b == 0 ? 224 : 74), 1.1f * s);
            g.DrawLine(&frameP, PointF(bx - 2.9f * s, by - 1.3f * s), PointF(bx + 0.2f * s, by - 3.6f * s));
            g.DrawLine(&frameP, PointF(bx + 2.9f * s, by - 1.3f * s), PointF(bx + 1.2f * s, by - 4.2f * s));
            SolidBrush riderB(Color(255, 240, 186, 146));
            g.FillEllipse(&riderB, bx - 1.2f * s + dir * 0.5f * s, by - 7.8f * s, 2.4f * s, 2.4f * s);
            Pen bodyP(Color(255, b == 0 ? 236 : 58, b == 0 ? 92 : 178, b == 0 ? 74 : 214), 1.6f * s);
            bodyP.SetStartCap(LineCapRound); bodyP.SetEndCap(LineCapRound);
            g.DrawLine(&bodyP, PointF(bx - dir * 0.5f * s, by - 3.5f * s), PointF(bx + dir * 0.5f * s, by - 5.6f * s));
        }

        if (bu >= 0.0f) {
            const Color bCols[3] = { Color(240, 244, 86, 94), Color(240, 250, 198, 62), Color(240, 74, 186, 236) };
            for (int bi = 0; bi < 3; ++bi) {
                REAL bx = ox + W * (0.28f + bi * 0.22f) + std::sin(bu * 6.0f + bi) * 4.0f * s;
                REAL by = baseY - (48.0f + bi * 8.0f) * s - bu * 24.0f * s;
                BYTE ba = static_cast<BYTE>(std::sin(bu * static_cast<float>(kPi)) * 235.0f);
                SolidBrush bb(Color(ba, bCols[bi].GetR(), bCols[bi].GetG(), bCols[bi].GetB()));
                g.FillEllipse(&bb, bx - 2.6f * s, by - 3.2f * s, 5.2f * s, 6.4f * s);
            }
        }
    } else {
        for (int c = 0; c < 4; ++c) {
            bool rev = (c % 2 == 1);
            REAL cx = ox + WrapPropX(W, g_cloudAnimTime + c * 6.8, 22.0 + c * 4.5, 18.0f * s, rev);
            REAL cy = deckY - (rev ? 2.2f : 1.2f) * s;
            REAL dir = rev ? -1.0f : 1.0f;
            // Subtle headlight beam cone + warm headlight + red taillight
            PointF beam[3] = {
                PointF(cx + dir * 4.2f * s, cy - 0.3f * s),
                PointF(cx + dir * 13.0f * s, cy - 2.2f * s),
                PointF(cx + dir * 13.0f * s, cy + 1.4f * s)
            };
            SolidBrush beamB(Color(55, 255, 240, 152));
            g.FillPolygon(&beamB, beam, 3);
            SolidBrush headB(Color(235, 255, 240, 152));
            SolidBrush tailB(Color(225, 255, 68, 62));
            g.FillEllipse(&headB, cx + dir * 4.0f * s - 1.4f * s, cy - 1.1f * s, 2.8f * s, 2.0f * s);
            g.FillEllipse(&tailB, cx - dir * 4.0f * s - 1.2f * s, cy - 1.0f * s, 2.4f * s, 1.8f * s);
        }
        for (int b = 0; b < 2; ++b) {
            bool rev = (b == 1);
            REAL bx = ox + WrapPropX(W, g_cloudAnimTime + b * 11.0, 16.0 + b * 3.0, 14.0f * s, rev);
            REAL by = deckY - 1.8f * s;
            REAL dir = rev ? -1.0f : 1.0f;
            SolidBrush bikeHead(Color(235, 220, 246, 255));
            SolidBrush bikeTail(Color(225, 255, 76, 68));
            g.FillEllipse(&bikeHead, bx + dir * 2.5f * s - 0.9f * s, by - 0.9f * s, 1.8f * s, 1.8f * s);
            g.FillEllipse(&bikeTail, bx - dir * 2.5f * s - 0.8f * s, by - 0.8f * s, 1.6f * s, 1.6f * s);
        }
        if (bu >= 0.0f) {
            const REAL fwX[2] = { 0.35f, 0.65f };
            const REAL fwY[2] = { 76.0f, 72.0f };
            const Color fwCol[2] = { Color(255, 255, 198, 72), Color(255, 118, 226, 255) };
            for (int f = 0; f < 2; ++f) {
                float localU = std::clamp((bu - f * 0.22f) / 0.78f, 0.0f, 1.0f);
                if (localU <= 0.0f || localU >= 1.0f) continue;
                REAL cx = ox + W * fwX[f];
                REAL cy = baseY - fwY[f] * s;
                REAL rad = localU * 15.0f * s;
                BYTE fa = static_cast<BYTE>((1.0f - localU) * 245.0f);
                Pen sparkP(Color(fa, fwCol[f].GetR(), fwCol[f].GetG(), fwCol[f].GetB()), 1.3f * s);
                sparkP.SetStartCap(LineCapRound); sparkP.SetEndCap(LineCapRound);
                for (int r = 0; r < 8; ++r) {
                    REAL ang = r * (static_cast<float>(kPi) / 4.0f) + f * 0.4f;
                    g.DrawLine(&sparkP,
                               PointF(cx + std::cos(ang) * rad * 0.35f, cy + std::sin(ang) * rad * 0.35f),
                               PointF(cx + std::cos(ang) * rad, cy + std::sin(ang) * rad));
                }
            }
        }
    }
    (void)H;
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
    REAL beachLift = (g_settings.shorelineProp1 != ShorelineProp1::Off) ? 14.0f * s : 0.0f;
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

        // Sunlit top-left highlight puffs
        g.FillEllipse(&hB, tx - crownR * 0.68f + sway, cy - crownR * 1.08f, crownR * 0.92f, crownR * 0.72f);
        g.FillEllipse(&hB, tx - crownR * 0.92f + sway * 0.9f, cy - crownR * 0.44f, crownR * 0.65f, crownR * 0.52f);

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
        g.DrawEllipse(&outline, bx - bw * 0.35f, by - bh * 0.95f, bw * 0.95f, bh * 1.15f);
        if (snowy) {
            SolidBrush snB(Color(235, 236, 246, 255));
            g.FillEllipse(&snB, bx - bw * 0.24f, by - bh * 0.96f, bw * 0.62f, bh * 0.32f);
        }
    };

    // 1. Even Panoramic Forest Background (Rolling Horizon + 16 Dense Misty Background Trees)
    {
        Color farHillCol = isNight ? Color(205, 20, 44, 54) : Color(210, 56, 128, 96);
        Color midHillCol = isNight ? Color(225, 22, 52, 54) : Color(225, 44, 116, 78);
        if (snowy) {
            farHillCol = isNight ? Color(205, 56, 78, 98) : Color(210, 158, 192, 206);
            midHillCol = isNight ? Color(225, 48, 70, 88) : Color(225, 142, 176, 190);
        }
        SolidBrush fhB(farHillCol), mhB(midHillCol);

        GraphicsPath farHill;
        farHill.AddBezier(
            PointF(ox - 4.0f, baseY - 22.0f * s),
            PointF(ox + W * 0.28f, baseY - 34.0f * s),
            PointF(ox + W * 0.72f, baseY - 32.0f * s),
            PointF(ox + W + 4.0f, baseY - 22.0f * s));
        farHill.AddLine(ox + W + 4.0f, baseY + 36.0f * s, ox - 4.0f, baseY + 36.0f * s);
        farHill.CloseFigure();
        g.FillPath(&fhB, &farHill);

        // 16 Dense misty background conifers & broadleaf crowns across the entire horizon
        for (int i = 0; i < 16; ++i) {
            float xf = 0.03f + i * 0.062f;
            REAL tx = ox + W * xf;
            REAL ty = baseY - 20.0f * s;
            REAL th = (20.0f + (i % 4) * 5.5f) * s;
            REAL sway = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.25 + i * 0.75)) * 1.0f * s;
            if (i % 3 == 1) {
                g.FillEllipse(&mhB, tx - 9.5f * s + sway, ty - th * 0.85f, 19.0f * s, 16.0f * s);
            } else {
                PointF tri[3] = { PointF(tx - 7.5f * s, ty + 8.0f * s), PointF(tx + sway, ty - th), PointF(tx + 7.5f * s, ty + 8.0f * s) };
                g.FillPolygon(&mhB, tri, 3);
            }
        }
    }

    // 2. Warm Sandy Beach Strip + Sunlit Grassy Clearing
    {
        Color grassCol = isNight ? Color(255, 28, 72, 56) : Color(255, 114, 188, 68);
        Color sandCol  = isNight ? Color(255, 104, 102, 108) : Color(255, 238, 212, 158);
        if (snowy) {
            grassCol = isNight ? Color(255, 58, 80, 98) : Color(255, 196, 220, 234);
            sandCol  = isNight ? Color(255, 86, 102, 120) : Color(255, 224, 236, 244);
        }

        GraphicsPath grassP;
        grassP.AddBezier(
            PointF(ox - 4.0f, baseY - 4.0f * s),
            PointF(ox + W * 0.30f, baseY - 12.0f * s),
            PointF(ox + W * 0.70f, baseY - 12.0f * s),
            PointF(ox + W + 4.0f, baseY - 5.0f * s));
        grassP.AddLine(ox + W + 4.0f, baseY + 36.0f * s, ox - 4.0f, baseY + 36.0f * s);
        grassP.CloseFigure();
        SolidBrush gB(grassCol);
        g.FillPath(&gB, &grassP);

        GraphicsPath sandP;
        sandP.AddBezier(
            PointF(ox - 4.0f, baseY + 4.0f * s),
            PointF(ox + W * 0.35f, baseY + 1.5f * s),
            PointF(ox + W * 0.72f, baseY + 1.5f * s),
            PointF(ox + W + 4.0f, baseY + 4.0f * s));
        sandP.AddLine(ox + W + 4.0f, baseY + 36.0f * s, ox - 4.0f, baseY + 36.0f * s);
        sandP.CloseFigure();
        SolidBrush sB(sandCol);
        g.FillPath(&sB, &sandP);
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
        SolidBrush chimB(isNight ? Color(255, 76, 80, 96) : Color(255, 152, 144, 136));
        g.FillRectangle(&chimB, chimX, chimTop, 4.4f * s, 11.0f * s);
        g.DrawRectangle(&outline, chimX, chimTop, 4.4f * s, 11.0f * s);

        for (int sm = 0; sm < 4; ++sm) {
            float ph = std::fmod(static_cast<float>(g_cloudAnimTime * 0.52 + sm * 0.25), 1.0f);
            REAL sx = chimX + 2.2f * s + ph * 4.5f * s + std::sin(ph * 5.0f + sm) * 2.2f * s + (stormDark ? ph * 6.0f * s : 0.0f);
            REAL sy = chimTop - 2.0f * s - ph * 17.0f * s;
            REAL sr = (2.1f + ph * 2.9f) * s;
            BYTE sa = static_cast<BYTE>(std::sin(ph * static_cast<float>(kPi)) * (isNight ? 115.0f : 175.0f));
            SolidBrush smB(Color(sa, 238, 244, 250));
            g.FillEllipse(&smB, sx - sr, sy - sr * 0.8f, sr * 2.0f, sr * 1.6f);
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

    // 7. Granite Boulders along the Shore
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

            Pen legP(Color(255, 48, 78, 126), 1.8f * s);
            legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
            g.DrawLine(&legP, PointF(mx - 1.2f * s, my - 4.2f * s), PointF(mx - 2.0f * s, my + 0.5f * s));
            g.DrawLine(&legP, PointF(mx + 1.0f * s, my - 4.2f * s), PointF(mx + 1.6f * s, my + 0.5f * s));
            SolidBrush shirtB(Color(255, 212, 56, 52));
            g.FillRectangle(&shirtB, mx - 2.0f * s, my - 8.6f * s, 4.0f * s, 4.8f * s);
            g.DrawRectangle(&outline, mx - 2.0f * s, my - 8.6f * s, 4.0f * s, 4.8f * s);
            SolidBrush skinB(Color(255, 244, 198, 158));
            g.FillEllipse(&skinB, mx - 1.6f * s, my - 11.8f * s, 3.2f * s, 3.2f * s);
            SolidBrush capB(Color(255, 58, 72, 92));
            g.FillPie(&capB, mx - 1.8f * s, my - 12.2f * s, 3.6f * s, 2.4f * s, 180.0f, 180.0f);

            REAL shX = mx + 0.8f * s, shY = my - 7.8f * s;
            REAL hx = shX + std::cos(axeAng) * 5.6f * s;
            REAL hy = shY + std::sin(axeAng) * 5.6f * s;
            Pen handleP(Color(255, 168, 118, 68), 1.2f * s);
            g.DrawLine(&handleP, PointF(shX, shY), PointF(hx, hy));
            SolidBrush bladeB(Color(255, 206, 218, 228));
            g.FillEllipse(&bladeB, hx - 1.4f * s, hy - 1.0f * s, 2.8f * s, 2.0f * s);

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
                SolidBrush lfB(snowy ? Color(ba, 240, 248, 255) : leafCols[lf % 3]);
                g.FillEllipse(&lfB, lx - 1.8f * s, ly - 1.1f * s, 3.6f * s, 2.2f * s);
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
            SolidBrush logB(Color(255, 92, 56, 36));
            g.FillRectangle(&logB, bfX - 3.4f * s, bfY - 1.7f * s, 6.8f * s, 1.5f * s);

            // Warm bonfire glow + flickering multi-tongue flames
            float flk = 0.86f + 0.22f * std::sin(static_cast<float>(g_cloudAnimTime * 9.2));
            SolidBrush fireGlow(Color(80, 255, 162, 52));
            g.FillEllipse(&fireGlow, bfX - 9.0f * s, bfY - 11.0f * s, 18.0f * s, 12.5f * s);
            PointF outF[3] = {
                PointF(bfX - 3.2f * s, bfY - 1.0f * s),
                PointF(bfX + std::sin(static_cast<REAL>(g_cloudAnimTime * 6.8)) * 1.0f * s, bfY - 8.2f * s * flk),
                PointF(bfX + 3.2f * s, bfY - 1.0f * s)
            };
            SolidBrush fOutB(Color(242, 248, 110, 36));
            g.FillPolygon(&fOutB, outF, 3);
            PointF inF[3] = {
                PointF(bfX - 1.7f * s, bfY - 1.0f * s),
                PointF(bfX, bfY - 5.4f * s * flk),
                PointF(bfX + 1.7f * s, bfY - 1.0f * s)
            };
            SolidBrush fInB(Color(248, 255, 224, 96));
            g.FillPolygon(&fInB, inF, 3);

            // Cabin Man sitting on a log seat to the left of the bonfire, sipping hot chocolate
            REAL mx = ox + W * 0.665f;
            REAL my = baseY - 2.6f * s;
            SolidBrush seatLog(Color(255, 108, 70, 44));
            g.FillEllipse(&seatLog, mx - 2.6f * s, my - 2.8f * s, 5.2f * s, 3.0f * s);
            g.DrawEllipse(&outline, mx - 2.6f * s, my - 2.8f * s, 5.2f * s, 3.0f * s);

            // Seated legs (facing right toward bonfire)
            Pen legP(Color(255, 44, 72, 118), 1.8f * s);
            legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
            g.DrawLine(&legP, PointF(mx + 0.5f * s, my - 2.6f * s), PointF(mx + 3.2f * s, my - 2.2f * s));
            g.DrawLine(&legP, PointF(mx + 3.2f * s, my - 2.2f * s), PointF(mx + 3.6f * s, my + 0.4f * s));
            // Flannel torso & head
            SolidBrush shirtB(Color(255, 198, 56, 52));
            g.FillRectangle(&shirtB, mx - 1.8f * s, my - 6.8f * s, 3.6f * s, 4.4f * s);
            g.DrawRectangle(&outline, mx - 1.8f * s, my - 6.8f * s, 3.6f * s, 4.4f * s);
            SolidBrush skinB(Color(255, 236, 188, 148));
            g.FillEllipse(&skinB, mx - 1.4f * s, my - 9.8f * s, 3.0f * s, 3.0f * s);
            SolidBrush capB(Color(255, 52, 66, 86));
            g.FillPie(&capB, mx - 1.6f * s, my - 10.2f * s, 3.4f * s, 2.2f * s, 180.0f, 180.0f);

            // Smooth periodic hot-chocolate sipping cycle (raise mug to mouth -> sip -> lower)
            float sipCycle = std::fmod(static_cast<float>(g_cloudAnimTime * 0.35), 1.0f);
            float sipLift = 0.0f;
            if (sipCycle > 0.35f && sipCycle < 0.75f) {
                sipLift = std::sin(((sipCycle - 0.35f) / 0.40f) * static_cast<float>(kPi));
            }
            REAL mugX = mx + (2.8f - sipLift * 0.8f) * s;
            REAL mugY = my - (4.8f + sipLift * 3.0f) * s;
            Pen armP(Color(255, 198, 56, 52), 1.3f * s);
            armP.SetStartCap(LineCapRound); armP.SetEndCap(LineCapRound);
            g.DrawLine(&armP, PointF(mx + 0.8f * s, my - 5.8f * s), PointF(mugX, mugY + 0.5f * s));
            SolidBrush mugB(Color(255, 236, 232, 224));
            g.FillRectangle(&mugB, mugX - 0.9f * s, mugY - 1.1f * s, 1.8f * s, 2.0f * s);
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
                SolidBrush emB(Color(ea, 255, static_cast<BYTE>(176 + (em % 3) * 26), 72));
                g.FillEllipse(&emB, ex - 1.3f * s, ey - 1.3f * s, 2.6f * s, 2.6f * s);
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

void GetBeachKiteFlyerHand(REAL ox, REAL oy, REAL W, REAL H, double pTime, REAL s,
                           REAL& outHandX, REAL& outHandY) {
    REAL fwY = (g_settings.bottomContent == BottomContent::WavesOnly) ? 0.555f : 0.545f;
    REAL fx = W * 0.36f;
    REAL fy = GetBeachSandY(fx, W, H * fwY, s) + 1.5f * s;
    bool burst = (GetPropBurstU(PropBurstZone::Shoreline) >= 0.0f);
    REAL tug = std::sin(static_cast<REAL>(pTime * (burst ? 6.5 : 2.6))) * 1.4f * s;
    outHandX = ox + fx - 3.8f * s;
    outHandY = oy + fy - 11.0f * s + tug;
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

    Pen outline(Color(215, isNight ? 28 : 62, isNight ? 34 : 48, isNight ? 48 : 32), 1.0f * s);
    outline.SetLineJoin(LineJoinRound);

    // Helper: stationary land sand surface Y (independent of Wave 1's vertical bobbing)
    auto SandY = [&](REAL lx) -> REAL {
        return GetBeachSandY(lx, W, w0Y, s);
    };

    // 1. Day (Golden Sand & Crisp Foam) vs Night (Moonlit Silver-Blue Sand & Bioluminescent Cyan Foam)
    {
        const int steps = 64;
        std::vector<PointF> sandPts, wetPts, foamPts;
        sandPts.reserve(steps + 3);
        wetPts.reserve(steps + 3);
        foamPts.reserve(steps + 1);

        for (int i = 0; i <= steps; ++i) {
            REAL lx = (W * i) / steps;
            REAL sy = SandY(lx);
            sandPts.emplace_back(ox + lx, oy + sy);
            REAL wy = EvaluateWaveY(lx, W, w0Y, w0A, w0P, 1.00f, 0);
            wetPts.emplace_back(ox + lx, oy + std::min(sy + 4.5f * s, wy - 3.5f * s));
            foamPts.emplace_back(ox + lx, oy + wy - 1.0f * s);
        }
        sandPts.emplace_back(ox + W + 2.0f, oy + w0Y + 34.0f * s);
        sandPts.emplace_back(ox - 2.0f, oy + w0Y + 34.0f * s);
        wetPts.emplace_back(ox + W + 2.0f, oy + w0Y + 34.0f * s);
        wetPts.emplace_back(ox - 2.0f, oy + w0Y + 34.0f * s);

        GraphicsPath sandP;
        sandP.AddPolygon(sandPts.data(), static_cast<INT>(sandPts.size()));
        Color sandCol = isNight ? Color(250, 118, 128, 152) : (sunnyBright ? Color(250, 250, 224, 158) : Color(250, 242, 212, 148));
        if (snowy) sandCol = isNight ? Color(250, 156, 174, 198) : Color(250, 232, 242, 250);
        SolidBrush sandB(sandCol);
        g.FillPath(&sandB, &sandP);

        if (snowy) {
            // Soft snow frosting along the upper sand ridge
            Pen snowEdge(Color(235, 242, 248, 255), 3.0f * s);
            snowEdge.SetLineJoin(LineJoinRound);
            g.DrawCurve(&snowEdge, sandPts.data(), steps + 1, 0.5f);
        }

        if (g_settings.bottomContent != BottomContent::DateClean) {
            GraphicsPath wetP;
            wetP.AddPolygon(wetPts.data(), static_cast<INT>(wetPts.size()));
            SolidBrush wetB(isNight ? Color(240, 82, 92, 116) : Color(240, 212, 178, 114));
            g.FillPath(&wetB, &wetP);

            Color foamCol = isNight ? Color(burst ? 245 : 210, 118, 224, 255) : Color(burst ? 240 : 195, 250, 252, 255);
            Pen foamP(foamCol, (burst || stormy ? 2.7f : 1.8f) * s);
            foamP.SetLineJoin(LineJoinRound);
            g.DrawCurve(&foamP, foamPts.data(), static_cast<INT>(foamPts.size()), 0.5f);

            if (isNight) {
                // Twinkling bioluminescent shoreline sparkles (brighter in Moonlit weather!)
                for (int sp = 0; sp < 9; ++sp) {
                    REAL sx = W * (0.08f + sp * 0.105f);
                    REAL wy = EvaluateWaveY(sx, W, w0Y, w0A, w0P, 1.00f, 0);
                    float tw = 0.35f + 0.65f * std::abs(std::sin(static_cast<float>(g_cloudAnimTime * 3.2 + sp * 1.5)));
                    if (sunnyBright) tw = ClampFloat(tw + 0.28f, 0.0f, 1.0f);
                    if (burst) tw = ClampFloat(tw + std::sin(bu * static_cast<float>(kPi)) * 0.6f, 0.0f, 1.0f);
                    SolidBrush bioB(Color(static_cast<BYTE>(tw * 235.0f), 132, 244, 255));
                    g.FillEllipse(&bioB, ox + sx - 1.3f * s, oy + wy - 2.3f * s, 2.6f * s, 2.6f * s);
                }
            } else if (sunnyBright) {
                // Tiny sun-glint sparkles on wet sand in Sunny weather
                for (int sp = 0; sp < 5; ++sp) {
                    REAL sx = ox + W * (0.18f + sp * 0.16f);
                    REAL sy = oy + SandY(W * (0.18f + sp * 0.16f)) + 3.0f * s;
                    float tw = std::abs(std::sin(static_cast<float>(g_cloudAnimTime * 2.8 + sp * 1.7)));
                    SolidBrush glB(Color(static_cast<BYTE>(tw * 215.0f), 255, 248, 198));
                    g.FillEllipse(&glB, sx - 1.1f * s, sy - 1.1f * s, 2.2f * s, 2.2f * s);
                }
            }
        }
    }

    // 2. Swaying Coconut Palm Tree (bends sharply in Storm wind, snow-dusted in Snow!)
    {
        REAL px = W * 0.13f;
        REAL py = SandY(px) + 2.0f * s;
        REAL windBend = stormy ? 7.5f * s : 0.0f;
        REAL sway = windBend + std::sin(static_cast<REAL>(g_cloudAnimTime * (stormy ? 3.2 : 1.6))) * (burst || stormy ? 4.5f : 2.6f) * s;

        REAL topX = ox + px - 4.0f * s + sway;
        REAL topY = oy + py - 28.0f * s;

        Pen trunkP(isNight ? Color(255, 76, 54, 46) : Color(255, 134, 88, 52), 3.4f * s);
        trunkP.SetStartCap(LineCapRound); trunkP.SetEndCap(LineCapRound);
        g.DrawBezier(&trunkP,
                     PointF(ox + px, oy + py),
                     PointF(ox + px - 5.0f * s, oy + py - 10.0f * s),
                     PointF(ox + px - 6.0f * s + sway * 0.5f, oy + py - 20.0f * s),
                     PointF(topX, topY));

        SolidBrush cocoB(isNight ? Color(255, 58, 40, 32) : Color(255, 92, 58, 32));
        g.FillEllipse(&cocoB, topX - 2.8f * s, topY + 0.5f * s, 3.0f * s, 3.0f * s);
        g.FillEllipse(&cocoB, topX + 0.4f * s, topY + 0.8f * s, 3.0f * s, 3.0f * s);

        const REAL frondAngles[5] = {-155.0f, -118.0f, -62.0f, -22.0f, 18.0f};
        for (int f = 0; f < 5; ++f) {
            REAL ang = (frondAngles[f] + std::sin(static_cast<REAL>(g_cloudAnimTime * 2.1 + f)) * 6.0f) *
                       static_cast<REAL>(kPi) / 180.0f;
            REAL fx = topX + std::cos(ang) * 14.0f * s;
            REAL fy = topY + std::sin(ang) * 11.0f * s + 3.0f * s;
            Pen frondP(isNight ? Color(255, 32, 94, 72) : Color(255, 68, 156, 76), 2.3f * s);
            frondP.SetStartCap(LineCapRound); frondP.SetEndCap(LineCapRound);
            g.DrawBezier(&frondP,
                         PointF(topX, topY),
                         PointF(topX + std::cos(ang) * 6.0f * s, topY + std::sin(ang) * 4.0f * s - 2.5f * s),
                         PointF(topX + std::cos(ang) * 11.0f * s, topY + std::sin(ang) * 7.0f * s),
                         PointF(fx, fy));
            if (snowy) {
                Pen snowF(Color(230, 240, 248, 255), 1.1f * s);
                g.DrawLine(&snowF, PointF(topX, topY - 1.0f * s), PointF(fx, fy - 1.0f * s));
            }
        }
    }

    if (isNight) {
        // === NIGHTTIME BEACH (6 PM - 6 AM): Weather-Reactive Tiki Torches, Bonfire, Friends & Lanterns ===
        if (wetStorm) {
            // Rain/Storm at night: open striped umbrella sheltering friends with a warm hanging lantern + steaming extinguished fire
            REAL ux = ox + W * 0.48f, uy = oy + SandY(W * 0.48f) + 1.5f * s;
            Pen poleP(Color(255, 195, 190, 182), 1.4f * s);
            g.DrawLine(&poleP, PointF(ux, uy), PointF(ux, uy - 16.0f * s));
            SolidBrush redB(Color(255, 178, 56, 54)), creamB(Color(255, 206, 204, 198));
            g.FillPie(&redB, ux - 12.0f * s, uy - 21.0f * s, 24.0f * s, 11.5f * s, 180.0f, 180.0f);
            g.FillPie(&creamB, ux - 5.5f * s, uy - 21.0f * s, 11.0f * s, 11.5f * s, 180.0f, 180.0f);
            g.DrawPie(&outline, ux - 12.0f * s, uy - 21.0f * s, 24.0f * s, 11.5f * s, 180.0f, 180.0f);
            SolidBrush lantG(Color(90, 255, 212, 102)), lantB(Color(250, 255, 232, 148));
            g.FillEllipse(&lantG, ux - 4.0f * s, uy - 15.5f * s, 8.0f * s, 8.0f * s);
            g.FillEllipse(&lantB, ux - 1.4f * s, uy - 12.8f * s, 2.8f * s, 2.8f * s);
            for (int f = 0; f < 2; ++f) {
                REAL fx = ux + (f == 0 ? -4.2f : 4.2f) * s;
                SolidBrush bodyB(f == 0 ? Color(255, 212, 82, 74) : Color(255, 74, 152, 206));
                g.FillEllipse(&bodyB, fx - 2.2f * s, uy - 5.5f * s, 4.4f * s, 5.2f * s);
                SolidBrush hdB(Color(255, 228, 178, 142));
                g.FillEllipse(&hdB, fx - 1.7f * s, uy - 8.6f * s, 3.4f * s, 3.4f * s);
            }
            // Extinguished bonfire steam wisps
            REAL sx = ox + W * 0.64f, sy = oy + SandY(W * 0.64f) + 1.5f * s;
            SolidBrush logB(Color(255, 58, 48, 44));
            g.FillRectangle(&logB, sx - 3.0f * s, sy - 1.5f * s, 6.0f * s, 1.5f * s);
            for (int w = 0; w < 2; ++w) {
                float sph = std::fmod(static_cast<float>(g_cloudAnimTime * 0.7 + w * 0.5), 1.0f);
                BYTE sa = static_cast<BYTE>(std::sin(sph * static_cast<float>(kPi)) * 135.0f);
                SolidBrush smB(Color(sa, 214, 224, 238));
                g.FillEllipse(&smB, sx + std::sin(sph * 5.0f + w) * 2.0f * s - 1.2f * s, sy - 2.0f * s - sph * 10.0f * s, 2.4f * s, 2.0f * s);
            }
            return;
        }

        // A. Closed/folded beach umbrella resting on the left
        {
            REAL ux = W * 0.25f, uy = SandY(ux) + 1.5f * s;
            Pen poleP(Color(230, 128, 126, 138), 1.3f * s);
            g.DrawLine(&poleP, PointF(ox + ux, oy + uy), PointF(ox + ux - 2.0f * s, oy + uy - 14.5f * s));
            PointF fold[3] = { PointF(ox + ux - 2.0f * s, oy + uy - 15.5f * s), PointF(ox + ux - 4.2f * s, oy + uy - 6.0f * s), PointF(ox + ux + 0.5f * s, oy + uy - 6.0f * s) };
            SolidBrush foldB(Color(240, 136, 52, 54));
            g.FillPolygon(&foldB, fold, 3);
        }

        // B. Two Glowing Tiki Torches with flickering flames
        const REAL torchX[2] = { 0.33f, 0.82f };
        for (int t = 0; t < 2; ++t) {
            REAL tx = ox + W * torchX[t];
            REAL ty = oy + SandY(W * torchX[t]) + 1.5f * s;
            Pen postP(Color(245, 108, 72, 44), 1.5f * s);
            g.DrawLine(&postP, PointF(tx, ty), PointF(tx, ty - 12.0f * s));
            SolidBrush cupB(Color(245, 76, 52, 34));
            g.FillRectangle(&cupB, tx - 1.5f * s, ty - 13.5f * s, 3.0f * s, 2.2f * s);
            float flk = 0.85f + 0.25f * std::sin(static_cast<float>(g_cloudAnimTime * 9.0 + t * 2.1));
            SolidBrush tGlow(Color(75, 255, 178, 64));
            g.FillEllipse(&tGlow, tx - 5.5f * s, ty - 19.0f * s, 11.0f * s, 9.0f * s);
            PointF tf[3] = { PointF(tx - 1.6f * s, ty - 13.5f * s), PointF(tx + std::sin(static_cast<REAL>(g_cloudAnimTime * 7.0 + t)) * 0.6f * s, ty - 18.2f * s * flk), PointF(tx + 1.6f * s, ty - 13.5f * s) };
            SolidBrush tfB(Color(245, 255, 186, 68));
            g.FillPolygon(&tfB, tf, 3);
        }

        // C. Cozy Beach Bonfire & Stargazing Friends Toasting Marshmallows (0.55*W)
        {
            REAL bx = ox + W * 0.55f;
            REAL by = oy + SandY(W * 0.55f) + 2.0f * s;
            if (snowy) {
                // Warm melted-sand circle around the bonfire in snow
                SolidBrush meltB(Color(235, 104, 108, 128));
                g.FillEllipse(&meltB, bx - 14.0f * s, by - 2.5f * s, 28.0f * s, 5.5f * s);
            }

            // Beach blanket + stone fire ring
            SolidBrush blB(Color(235, 62, 104, 152));
            g.FillRectangle(&blB, bx - 18.0f * s, by - 1.2f * s, 36.0f * s, 2.6f * s);
            SolidBrush stB(Color(255, 78, 84, 98));
            for (int r = -2; r <= 2; ++r) {
                g.FillEllipse(&stB, bx + r * 2.0f * s - 1.1f * s, by - 0.6f * s, 2.2f * s, 1.5f * s);
            }
            float flk = 0.86f + 0.24f * std::sin(static_cast<float>(g_cloudAnimTime * 9.5));
            SolidBrush bGlow(Color(85, 255, 162, 54));
            g.FillEllipse(&bGlow, bx - 12.0f * s, by - 14.0f * s, 24.0f * s, 16.0f * s);
            PointF outF[3] = { PointF(bx - 4.0f * s, by - 1.0f * s), PointF(bx + std::sin(static_cast<REAL>(g_cloudAnimTime * 7.2)) * 1.1f * s, by - 10.5f * s * flk), PointF(bx + 4.0f * s, by - 1.0f * s) };
            SolidBrush fOut(Color(245, 248, 114, 38));
            g.FillPolygon(&fOut, outF, 3);
            PointF inF[3] = { PointF(bx - 2.0f * s, by - 1.0f * s), PointF(bx, by - 6.8f * s * flk), PointF(bx + 2.0f * s, by - 1.0f * s) };
            SolidBrush fIn(Color(248, 255, 224, 98));
            g.FillPolygon(&fIn, inF, 3);

            // 2 Friends sitting on either side, gently bobbing sticks with marshmallows over the fire
            for (int f = 0; f < 2; ++f) {
                REAL dir = (f == 0) ? 1.0f : -1.0f;
                REAL fx = bx - dir * 11.5f * s;
                REAL swayF = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.8 + f * 1.9)) * 0.9f * s;
                SolidBrush bodyB(f == 0 ? Color(255, 212, 82, 74) : Color(255, 74, 152, 206));
                g.FillEllipse(&bodyB, fx - 2.3f * s, by - 6.5f * s, 4.6f * s, 5.8f * s);
                SolidBrush hdB(Color(255, 228, 178, 142));
                g.FillEllipse(&hdB, fx - 1.8f * s, by - 9.8f * s, 3.6f * s, 3.6f * s);
                Pen stickP(Color(235, 168, 124, 78), 0.9f * s);
                g.DrawLine(&stickP, PointF(fx + dir * 1.5f * s, by - 4.5f * s), PointF(bx - dir * 2.5f * s, by - 5.2f * s + swayF));
                SolidBrush marshB(Color(255, 252, 248, 240));
                g.FillEllipse(&marshB, bx - dir * 2.5f * s - 0.9f * s, by - 6.1f * s + swayF, 1.8f * s, 1.8f * s);
            }

            if (sunnyBright) {
                // Moonlit weather: 2 warm sky lanterns drifting gently upward from the beach
                for (int l = 0; l < 2; ++l) {
                    float lph = std::fmod(static_cast<float>(g_cloudAnimTime * 0.14 + l * 0.5), 1.0f);
                    BYTE la = static_cast<BYTE>(std::sin(lph * static_cast<float>(kPi)) * 225.0f);
                    REAL lx = ox + W * (0.38f + l * 0.28f) + std::sin(lph * 5.0f + l) * 5.0f * s;
                    REAL ly = by - 10.0f * s - lph * 36.0f * s;
                    SolidBrush lGlow(Color(static_cast<BYTE>(la * 0.35f), 255, 198, 92));
                    g.FillEllipse(&lGlow, lx - 4.5f * s, ly - 4.5f * s, 9.0f * s, 9.0f * s);
                    SolidBrush lBody(Color(la, 255, 212, 118));
                    g.FillRectangle(&lBody, lx - 1.8f * s, ly - 2.4f * s, 3.6f * s, 4.4f * s);
                }
            }

            // Nighttime click burst: rising golden bonfire ember shower!
            if (burst) {
                BYTE ea = static_cast<BYTE>(std::sin(bu * static_cast<float>(kPi)) * 245.0f);
                for (int em = 0; em < 8; ++em) {
                    REAL ex = bx + (em - 3.5f) * bu * 7.5f * s + std::sin(bu * 10.0f + em) * 2.2f * s;
                    REAL ey = by - 5.0f * s - bu * (26.0f + (em % 3) * 8.0f) * s;
                    SolidBrush emB(Color(ea, 255, static_cast<BYTE>(168 + (em % 3) * 28), 64));
                    g.FillEllipse(&emB, ex - 1.2f * s, ey - 1.2f * s, 2.4f * s, 2.4f * s);
                }
            }
        }

        // D. Pale Moonlit Ghost Crab scuttling gently along the wet sand
        {
            REAL crabX = W * 0.70f + std::sin(static_cast<REAL>(g_cloudAnimTime * 1.1)) * (W * 0.04f);
            REAL crabY = SandY(crabX) + 5.5f * s;
            SolidBrush gCrab(Color(235, 212, 224, 238));
            g.FillEllipse(&gCrab, ox + crabX - 2.3f * s, oy + crabY - 1.5f * s, 4.6f * s, 3.0f * s);
        }
        return;
    }

    // === DAYTIME BEACH (6 AM - 6 PM): Weather-Reactive Umbrella, Volleyball, Sandcastle/Snowman & Kite ===
    // 3. Striped Beach Umbrella (+ Raincoat Person in Rain/Storm, or Sunbather in Fair Weather)
    {
        REAL ux = W * 0.29f;
        REAL uy = SandY(ux) + 1.5f * s;
        REAL tilt = std::sin(static_cast<REAL>(pTime * 1.4 * breeze)) * (stormy ? 7.0f : 3.5f) - 10.0f;

        if (!wetStorm) {
            SolidBrush towelB(Color(255, 74, 178, 218));
            g.FillRectangle(&towelB, ox + ux - 9.0f * s, oy + uy - 2.0f * s, 16.0f * s, 3.5f * s);

            SolidBrush skinB(Color(255, 240, 184, 144));
            SolidBrush suitB(Color(255, 232, 82, 74));
            g.FillRectangle(&suitB, ox + ux - 6.0f * s, oy + uy - 4.2f * s, 9.0f * s, 2.5f * s);
            g.FillEllipse(&skinB, ox + ux + 2.5f * s, oy + uy - 6.0f * s, 3.8f * s, 3.8f * s);
            if (sunnyBright) {
                SolidBrush shadeB(Color(255, 26, 30, 42));
                g.FillRectangle(&shadeB, ox + ux + 3.8f * s, oy + uy - 5.0f * s, 2.2f * s, 0.9f * s);
            }
            REAL waveArm = std::sin(static_cast<REAL>(pTime * (burst ? 8.0 : 2.2))) * 2.0f * s;
            Pen armP(Color(255, 240, 184, 144), 1.4f * s);
            armP.SetStartCap(LineCapRound); armP.SetEndCap(LineCapRound);
            g.DrawLine(&armP, PointF(ox + ux + 1.0f * s, oy + uy - 4.0f * s),
                       PointF(ox + ux - 1.5f * s, oy + uy - 7.0f * s + waveArm));
        } else {
            // Person in yellow raincoat standing under the umbrella watching the rain
            REAL rx = ox + ux - 2.5f * s, ry = oy + uy;
            SolidBrush coatB(Color(255, 246, 198, 48));
            g.FillPolygon(&coatB, std::vector<PointF>{ PointF(rx - 2.6f * s, ry), PointF(rx - 1.6f * s, ry - 7.5f * s), PointF(rx + 1.6f * s, ry - 7.5f * s), PointF(rx + 2.6f * s, ry) }.data(), 4);
            SolidBrush hdB(Color(255, 240, 184, 144));
            g.FillEllipse(&hdB, rx - 1.6f * s, ry - 10.6f * s, 3.2f * s, 3.2f * s);
            g.FillPie(&coatB, rx - 1.8f * s, ry - 11.0f * s, 3.6f * s, 2.6f * s, 180.0f, 180.0f);
        }

        GraphicsState ust = g.Save();
        g.TranslateTransform(ox + ux - 5.0f * s, oy + uy);
        g.RotateTransform(tilt);
        Pen poleP(Color(255, 195, 190, 182), 1.4f * s);
        g.DrawLine(&poleP, PointF(0.0f, 0.0f), PointF(0.0f, -15.5f * s));
        SolidBrush redB(Color(255, 224, 68, 58));
        SolidBrush creamB(Color(255, 250, 246, 236));
        g.FillPie(&redB, -10.5f * s, -20.5f * s, 21.0f * s, 11.0f * s, 180.0f, 180.0f);
        g.FillPie(&creamB, -5.0f * s, -20.5f * s, 10.0f * s, 11.0f * s, 180.0f, 180.0f);
        if (snowy) {
            SolidBrush snowU(Color(235, 242, 248, 255));
            g.FillPie(&snowU, -9.2f * s, -20.8f * s, 18.4f * s, 5.5f * s, 180.0f, 180.0f);
        }
        if (wetStorm) {
            // Tiny raindrop splashes bouncing off the umbrella canopy
            Pen spP(Color(210, 212, 236, 255), 0.9f * s);
            for (int r = -1; r <= 1; r += 2) {
                float rph = std::fmod(static_cast<float>(g_cloudAnimTime * 3.5 + r), 1.0f);
                g.DrawLine(&spP, PointF(r * 4.5f * s, -19.5f * s), PointF(r * (5.5f + rph * 2.0f) * s, -21.5f * s - rph * 2.0f * s));
            }
        }
        g.DrawPie(&outline, -10.5f * s, -20.5f * s, 21.0f * s, 11.0f * s, 180.0f, 180.0f);
        g.Restore(ust);
    }

    if (wetStorm) return; // Rain/Storm: volleyball, sandcastle, crab, jogger & kite flyer pack up!

    // 4. Animated Beach Volleyball Rally (2 jumping players + net + arcing ball)
    {
        REAL x1 = W * 0.45f;
        REAL x2 = W * 0.59f;
        REAL xm = (x1 + x2) * 0.5f;
        REAL y1 = SandY(x1) + 1.5f * s;
        REAL y2 = SandY(x2) + 1.5f * s;
        REAL ym = SandY(xm) + 1.5f * s;

        // Mini net
        Pen netPost(Color(255, 110, 96, 82), 1.2f * s);
        g.DrawLine(&netPost, PointF(ox + xm, oy + ym), PointF(ox + xm, oy + ym - 12.5f * s));
        Pen netTop(Color(230, 248, 248, 246), 1.8f * s);
        g.DrawLine(&netTop, PointF(ox + xm - 3.5f * s, oy + ym - 11.5f * s), PointF(ox + xm + 3.5f * s, oy + ym - 11.5f * s));

        // Ball rally cycle (0..1 left-to-right, 1..2 right-to-left)
        double rallySpeed = burst ? 1.8 : 1.0;
        double cyc = std::fmod(pTime * rallySpeed, 2.0);
        REAL u = (cyc <= 1.0) ? static_cast<REAL>(cyc) : static_cast<REAL>(2.0 - cyc);
        REAL bx = ox + x1 + u * (x2 - x1);
        REAL arc = 4.0f * (burst ? 18.0f : 13.5f) * s * u * (1.0f - u);
        REAL by = oy + (y1 * (1.0f - u) + y2 * u) - 10.0f * s - arc;

        // Player jump synced with ball arrival
        REAL jump1 = (cyc < 0.25 || cyc > 1.75) ? std::max(0.0f, std::cos(static_cast<REAL>(cyc * kPi * 2.0))) * 4.0f * s : 0.0f;
        REAL jump2 = (cyc > 0.75 && cyc < 1.25) ? std::max(0.0f, std::cos(static_cast<REAL>((cyc - 1.0) * kPi * 2.0))) * 4.0f * s : 0.0f;

        auto DrawPlayer = [&](REAL px, REAL py, REAL jump, Color shirtCol, REAL dirSign) {
            REAL footY = oy + py - jump;
            Pen legP(Color(255, 232, 178, 138), 1.4f * s);
            legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
            g.DrawLine(&legP, PointF(ox + px - 1.5f * s, footY), PointF(ox + px, footY - 4.5f * s));
            g.DrawLine(&legP, PointF(ox + px + 1.5f * s, footY), PointF(ox + px, footY - 4.5f * s));
            SolidBrush sb(shirtCol);
            g.FillRectangle(&sb, ox + px - 1.8f * s, footY - 9.0f * s, 3.6f * s, 4.8f * s);
            // Raised arm hitting ball
            REAL hitLift = (jump > 0.5f * s) ? 3.5f * s : 0.0f;
            g.DrawLine(&legP, PointF(ox + px, footY - 8.2f * s),
                       PointF(ox + px + dirSign * 4.2f * s, footY - 10.5f * s - hitLift));
            SolidBrush hb(Color(255, 240, 186, 146));
            g.FillEllipse(&hb, ox + px - 1.8f * s, footY - 12.6f * s, 3.6f * s, 3.6f * s);
        };
        DrawPlayer(x1, y1, jump1, Color(255, 236, 92, 74), 1.0f);
        DrawPlayer(x2, y2, jump2, Color(255, 62, 152, 224), -1.0f);

        // Volleyball
        SolidBrush ballB(Color(255, 255, 244, 158));
        g.FillEllipse(&ballB, bx - 2.1f * s, by - 2.1f * s, 4.2f * s, 4.2f * s);
        g.DrawEllipse(&outline, bx - 2.1f * s, by - 2.1f * s, 4.2f * s, 4.2f * s);
    }

    // 5. Sandcastle (or Cute Snowman when Snowing!) + Kneeling Builder
    {
        REAL cx = W * 0.72f;
        REAL cy = SandY(cx) + 1.5f * s;
        if (snowy) {
            // Cute beach snowman with scarf & carrot nose
            SolidBrush snB(Color(255, 244, 248, 255));
            g.FillEllipse(&snB, ox + cx - 3.6f * s, oy + cy - 6.2f * s, 7.2f * s, 6.4f * s);
            g.FillEllipse(&snB, ox + cx - 2.6f * s, oy + cy - 10.5f * s, 5.2f * s, 4.8f * s);
            g.DrawEllipse(&outline, ox + cx - 3.6f * s, oy + cy - 6.2f * s, 7.2f * s, 6.4f * s);
            g.DrawEllipse(&outline, ox + cx - 2.6f * s, oy + cy - 10.5f * s, 5.2f * s, 4.8f * s);
            SolidBrush scarfB(Color(255, 226, 68, 60));
            g.FillRectangle(&scarfB, ox + cx - 2.5f * s, oy + cy - 6.5f * s, 5.0f * s, 1.4f * s);
            SolidBrush noseB(Color(255, 244, 134, 42));
            g.FillEllipse(&noseB, ox + cx + 0.5f * s, oy + cy - 8.5f * s, 2.2f * s, 1.1f * s);
        } else {
            SolidBrush castleB(Color(255, 224, 186, 118));
            g.FillRectangle(&castleB, ox + cx - 5.5f * s, oy + cy - 5.5f * s, 11.0f * s, 5.5f * s);
            g.FillRectangle(&castleB, ox + cx - 5.5f * s, oy + cy - 8.5f * s, 3.5f * s, 3.0f * s);
            g.FillRectangle(&castleB, ox + cx + 2.0f * s, oy + cy - 8.5f * s, 3.5f * s, 3.0f * s);
            g.DrawRectangle(&outline, ox + cx - 5.5f * s, oy + cy - 5.5f * s, 11.0f * s, 5.5f * s);

            REAL fw = std::sin(static_cast<REAL>(pTime * 6.5)) * 1.0f * s;
            Pen poleP(Color(255, 92, 68, 48), 0.9f * s);
            g.DrawLine(&poleP, PointF(ox + cx + 3.7f * s, oy + cy - 8.5f * s), PointF(ox + cx + 3.7f * s, oy + cy - 13.5f * s));
            PointF fl[3] = {
                PointF(ox + cx + 3.7f * s, oy + cy - 13.5f * s),
                PointF(ox + cx + 7.5f * s, oy + cy - 12.2f * s + fw),
                PointF(ox + cx + 3.7f * s, oy + cy - 11.0f * s)
            };
            SolidBrush flB(Color(255, 226, 68, 60));
            g.FillPolygon(&flB, fl, 3);
        }

        // Kneeling kid (with cozy beanie in snow)
        REAL kx = ox + cx - 9.0f * s;
        REAL ky = oy + cy;
        SolidBrush kidShirt(Color(255, 116, 198, 102));
        g.FillEllipse(&kidShirt, kx - 2.2f * s, ky - 5.5f * s, 4.4f * s, 4.8f * s);
        SolidBrush kidHead(Color(255, 240, 186, 146));
        g.FillEllipse(&kidHead, kx - 1.7f * s, ky - 8.8f * s, 3.5f * s, 3.5f * s);
        if (snowy) {
            SolidBrush beanie(Color(255, 226, 68, 60));
            g.FillPie(&beanie, kx - 1.9f * s, ky - 9.4f * s, 3.8f * s, 2.6f * s, 180.0f, 180.0f);
        }
        REAL scoop = std::sin(static_cast<REAL>(pTime * (burst ? 9.0 : 4.2))) * 2.0f * s;
        Pen kArm(Color(255, 240, 186, 146), 1.3f * s);
        kArm.SetStartCap(LineCapRound); kArm.SetEndCap(LineCapRound);
        g.DrawLine(&kArm, PointF(kx + 1.0f * s, ky - 4.2f * s), PointF(kx + 4.2f * s, ky - 2.0f * s + scoop));
    }

    // 6. Scuttling Red Crab & Shoreline Jogger (firmly on the stationary sand!)
    {
        REAL crabX = W * 0.37f + std::sin(static_cast<REAL>(pTime * (hover ? 2.8 : 1.3))) * (W * 0.045f);
        REAL crabJump = burst ? (std::abs(std::sin(static_cast<REAL>(pTime * 7.0))) * 4.0f * s) : 0.0f;
        REAL crabY = SandY(crabX) + 5.5f * s - crabJump;
        SolidBrush crabB(Color(255, 226, 62, 48));
        g.FillEllipse(&crabB, ox + crabX - 2.6f * s, oy + crabY - 1.8f * s, 5.2f * s, 3.4f * s);
        REAL pinch = std::sin(static_cast<REAL>(pTime * 9.0)) * 1.0f * s;
        Pen clawP(Color(255, 226, 62, 48), 1.1f * s);
        g.DrawLine(&clawP, PointF(ox + crabX - 2.2f * s, oy + crabY - 1.0f * s), PointF(ox + crabX - 3.6f * s, oy + crabY - 3.0f * s + pinch));
        g.DrawLine(&clawP, PointF(ox + crabX + 2.2f * s, oy + crabY - 1.0f * s), PointF(ox + crabX + 3.6f * s, oy + crabY - 3.0f * s - pinch));

        // Jogger running along the sand
        REAL jx = WrapPropX(W, pTime + 5.0, 19.0, 14.0f * s, g_settings.propFlipWater);
        REAL jy = SandY(jx) + 2.5f * s;
        REAL stride = std::sin(static_cast<REAL>(pTime * (hover ? 14.0 : 9.0))) * 3.0f * s;
        Pen jLeg(Color(255, 44, 52, 68), 1.4f * s);
        jLeg.SetStartCap(LineCapRound); jLeg.SetEndCap(LineCapRound);
        g.DrawLine(&jLeg, PointF(ox + jx, oy + jy - 4.5f * s), PointF(ox + jx + stride, oy + jy));
        g.DrawLine(&jLeg, PointF(ox + jx, oy + jy - 4.5f * s), PointF(ox + jx - stride, oy + jy));
        SolidBrush jShirt(Color(255, 255, 168, 52));
        g.FillRectangle(&jShirt, ox + jx - 1.8f * s, oy + jy - 9.2f * s, 3.6f * s, 4.8f * s);
        SolidBrush jHead(Color(255, 240, 186, 146));
        g.FillEllipse(&jHead, ox + jx - 1.7f * s, oy + jy - 12.6f * s, 3.4f * s, 3.4f * s);
    }

    // 7. Kite Flyer on the Beach (connects seamlessly to Sky Kite prop when propKite is enabled)
    {
        REAL fx = W * 0.36f;
        REAL fy = SandY(fx) + 1.5f * s;
        REAL tug = std::sin(static_cast<REAL>(pTime * (burst ? 6.5 : 2.6))) * 1.4f * s;
        REAL handX = ox + fx - 3.8f * s;
        REAL handY = oy + fy - 11.0f * s + tug;

        // Legs planted in sand
        Pen fLeg(Color(255, 46, 132, 186), 1.5f * s);
        fLeg.SetStartCap(LineCapRound); fLeg.SetEndCap(LineCapRound);
        g.DrawLine(&fLeg, PointF(ox + fx - 1.3f * s, oy + fy), PointF(ox + fx - 0.4f * s, oy + fy - 4.8f * s));
        g.DrawLine(&fLeg, PointF(ox + fx + 1.4f * s, oy + fy), PointF(ox + fx + 0.4f * s, oy + fy - 4.8f * s));

        // Torso (sunny yellow-white shirt)
        SolidBrush fShirt(Color(255, 250, 238, 138));
        g.FillRectangle(&fShirt, ox + fx - 2.0f * s, oy + fy - 9.5f * s, 4.0f * s, 5.0f * s);
        g.DrawRectangle(&outline, ox + fx - 2.0f * s, oy + fy - 9.5f * s, 4.0f * s, 5.0f * s);

        // Head tilted slightly up looking at the kite
        SolidBrush fHead(Color(255, 240, 186, 146));
        g.FillEllipse(&fHead, ox + fx - 1.8f * s, oy + fy - 13.0f * s, 3.6f * s, 3.6f * s);
        SolidBrush fCap(Color(255, 232, 78, 72));
        g.FillPie(&fCap, ox + fx - 1.9f * s, oy + fy - 13.2f * s, 3.8f * s, 2.8f * s, 180.0f, 180.0f);

        // Raised arm holding kite spool
        Pen fArm(Color(255, 240, 186, 146), 1.4f * s);
        fArm.SetStartCap(LineCapRound); fArm.SetEndCap(LineCapRound);
        g.DrawLine(&fArm, PointF(ox + fx - 1.0f * s, oy + fy - 8.2f * s), PointF(handX, handY));
        SolidBrush spoolB(Color(255, 224, 152, 62));
        g.FillEllipse(&spoolB, handX - 1.3f * s, handY - 1.3f * s, 2.6f * s, 2.6f * s);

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
        Pen armP(Color(255, 242, 188, 148), 1.4f * ss);
        armP.SetStartCap(LineCapRound); armP.SetEndCap(LineCapRound);
        g.DrawLine(&armP, PointF(1.5f * ss, -5.5f * ss), PointF(5.5f * ss, -3.0f * ss + paddle));

        SolidBrush headB(Color(255, 242, 188, 148));
        g.FillEllipse(&headB, -2.0f * ss, -10.8f * ss, 4.2f * ss, 4.2f * ss);
        g.DrawEllipse(&outline, -2.0f * ss, -10.8f * ss, 4.2f * ss, 4.2f * ss);
        SolidBrush hairB(Color(255, 62, 42, 28));
        g.FillPie(&hairB, -2.2f * ss, -11.0f * ss, 4.5f * ss, 3.2f * ss, 175.0f, 195.0f);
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
    Pen legP(Color(255, 34, 48, 68), 1.6f * ss);
    legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
    g.DrawLine(&legP, PointF(sx - 1.2f * ss, py), PointF(sx - 0.5f * ss + sway * 0.4f, py - 5.0f * ss));
    g.DrawLine(&legP, PointF(sx + 1.4f * ss, py), PointF(sx + 0.6f * ss + sway * 0.4f, py - 5.0f * ss));

    SolidBrush rashB(Color(255, 58, 178, 214));
    g.FillRectangle(&rashB, sx - 2.2f * ss + sway, py - 10.2f * ss, 4.4f * ss, 5.4f * ss);
    g.DrawRectangle(&outline, sx - 2.2f * ss + sway, py - 10.2f * ss, 4.4f * ss, 5.4f * ss);

    // Left hand resting on surfboard, right hand periodically shading eyes watching the storm
    Pen armP(Color(255, 242, 188, 148), 1.4f * ss);
    armP.SetStartCap(LineCapRound); armP.SetEndCap(LineCapRound);
    g.DrawLine(&armP, PointF(sx - 1.8f * ss + sway, py - 9.0f * ss), PointF(sx - 4.8f * ss + sway * 0.3f, py - 8.5f * ss));
    g.DrawLine(&armP, PointF(sx + 1.8f * ss + sway, py - 9.0f * ss), PointF(sx + 4.0f * ss + sway, py - 10.2f * ss - lookLift));

    SolidBrush headB(Color(255, 242, 188, 148));
    g.FillEllipse(&headB, sx - 2.0f * ss + sway, py - 14.5f * ss, 4.2f * ss, 4.2f * ss);
    g.DrawEllipse(&outline, sx - 2.0f * ss + sway, py - 14.5f * ss, 4.2f * ss, 4.2f * ss);
    SolidBrush hairB(Color(255, 62, 42, 28));
    g.FillPie(&hairB, sx - 2.2f * ss + sway, py - 14.8f * ss, 4.5f * ss, 3.2f * ss, 175.0f, 195.0f);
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

        // Floating life-ring
        Pen ringOut(Color(235, 34, 34, 40), 4.6f * ss);
        Pen ringOrange(Color(255, 242, 108, 52), 3.0f * ss);
        g.DrawEllipse(&ringOut, -6.5f * ss, -3.0f * ss, 13.0f * ss, 5.2f * ss);
        g.DrawEllipse(&ringOrange, -6.5f * ss, -3.0f * ss, 13.0f * ss, 5.2f * ss);
        SolidBrush whiteStripe(Color(255, 248, 248, 246));
        g.FillRectangle(&whiteStripe, -1.2f * ss, 0.8f * ss, 2.4f * ss, 2.6f * ss);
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
    Pen legP(Color(255, 244, 192, 152), 1.5f * ss);
    legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
    g.DrawLine(&legP, PointF(sx - 1.1f * ss, py), PointF(sx - 0.5f * ss + shift * 0.4f, py - 4.8f * ss));
    g.DrawLine(&legP, PointF(sx + 1.2f * ss, py), PointF(sx + 0.5f * ss + shift * 0.4f, py - 4.8f * ss));

    // Swim trunks + torso
    SolidBrush trunksB(Color(255, 232, 84, 68));
    g.FillRectangle(&trunksB, sx - 2.0f * ss + shift, py - 6.6f * ss, 4.0f * ss, 2.2f * ss);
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

    int bubCnt = (bu >= 0.0f) ? 5 : 2;
    for (int b = 0; b < bubCnt; ++b) {
        double age = std::fmod(pTime * 1.4 + b * (1.0 / bubCnt), 1.0);
        REAL bx = (11.0f + static_cast<REAL>(age) * 6.0f) * s;
        REAL by = (-2.0f - static_cast<REAL>(age) * 14.0f) * s;
        REAL br = (1.6f + static_cast<REAL>(age) * 1.4f) * s;
        SolidBrush bubB(Color(static_cast<BYTE>((1.0 - age) * 190), 210, 240, 255));
        g.FillEllipse(&bubB, bx, by, br, br);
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
        Pen sonarP(Color(ra, 255, 224, 96), 1.3f * s);
        g.DrawEllipse(&sonarP, -rr, -14.6f * s - rr, rr * 2.0f, rr * 2.0f);
    }
    if (blinkOn) {
        SolidBrush glowB(Color(95, 255, 214, 72));
        g.FillEllipse(&glowB, -5.0f * s, -19.5f * s, 10.0f * s, 10.0f * s);
    }
    SolidBrush lampB(blinkOn ? Color(255, 255, 214, 72) : Color(255, 168, 132, 62));
    g.FillEllipse(&lampB, -2.2f * s, -16.8f * s, 4.4f * s, 4.4f * s);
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
        Pen qP(Color(static_cast<BYTE>((1.0f - bu) * 200.0f), 255, 236, 128), 1.1f * s);
        g.DrawEllipse(&qP, -qr, 1.5f * s - qr * 0.35f, qr * 2.0f, qr * 0.7f);
    }

    Pen outline(Color(235, 42, 34, 24), 1.15f * s);
    outline.SetLineJoin(LineJoinRound);

    SolidBrush duckB(Color(255, 255, 214, 52));
    PointF tail[3] = { PointF(-5.5f * s, -1.5f * s), PointF(-9.0f * s, -6.5f * s), PointF(-2.5f * s, -4.5f * s) };
    g.FillPolygon(&duckB, tail, 3);
    g.DrawPolygon(&outline, tail, 3);

    g.FillEllipse(&duckB, -7.0f * s, -5.5f * s, 13.5f * s, 8.5f * s);
    g.DrawEllipse(&outline, -7.0f * s, -5.5f * s, 13.5f * s, 8.5f * s);

    SolidBrush wingB(Color(255, 245, 192, 34));
    g.FillEllipse(&wingB, -3.5f * s, -3.0f * s, 6.5f * s, 4.2f * s);
    g.DrawEllipse(&outline, -3.5f * s, -3.0f * s, 6.5f * s, 4.2f * s);

    PointF beak[3] = { PointF(5.5f * s, -9.2f * s), PointF(10.0f * s, -7.8f * s), PointF(5.5f * s, -6.5f * s) };
    SolidBrush beakB(Color(255, 242, 118, 42));
    g.FillPolygon(&beakB, beak, 3);
    g.DrawPolygon(&outline, beak, 3);

    g.FillEllipse(&duckB, 0.5f * s, -12.0f * s, 7.0f * s, 7.0f * s);
    g.DrawEllipse(&outline, 0.5f * s, -12.0f * s, 7.0f * s, 7.0f * s);
    SolidBrush eyeB(Color(255, 24, 24, 28));
    g.FillEllipse(&eyeB, 4.2f * s, -9.8f * s, 1.7f * s, 1.7f * s);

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
        SolidBrush flameB(Color(220, 255, 166, 48));
        g.FillEllipse(&flameB, -2.2f * s, 4.0f * s, 4.4f * s, 5.0f * s);
    }

    SolidBrush baskB(Color(255, 178, 124, 68));
    g.FillRectangle(&baskB, -3.5f * s, 9.5f * s, 7.0f * s, 5.2f * s);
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
            SolidBrush shB(shadeCol);
            g.FillRectangle(&shB, cx - 22.0f * cs, yOff + 2.2f * cs, 46.0f * cs, 8.0f * cs);
            Pen topRim(rimCol, 1.4f * cs);
            g.DrawArc(&topRim, cx - 0.5f * cs, yOff - 14.2f * cs, 16.0f * cs, 14.0f * cs, 210.0f, 120.0f);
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
        SolidBrush dropB(Color(static_cast<BYTE>((1.0 - age) * 210), 235, 248, 255));
        g.FillEllipse(&dropB, dx, dy, 2.0f * s, 2.0f * s);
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
    SolidBrush capB(Color(255, 36, 156, 224));
    g.FillPie(&capB, 2.7f * s, -6.4f * s, 5.6f * s, 4.6f * s, 165.0f, 205.0f);
    Pen stripeP(Color(235, 245, 252, 255), 1.1f * s);
    g.DrawArc(&stripeP, 3.3f * s, -5.8f * s, 4.4f * s, 3.6f * s, 195.0f, 130.0f);
    g.DrawArc(&outline, 2.7f * s, -6.4f * s, 5.6f * s, 4.6f * s, 165.0f, 205.0f);

    SolidBrush gogB(Color(255, 30, 38, 52));
    g.FillRectangle(&gogB, 5.9f * s, -4.1f * s, 2.4f * s, 1.4f * s);
    SolidBrush lensB(Color(255, 110, 220, 245));
    g.FillRectangle(&lensB, 6.2f * s, -3.8f * s, 1.8f * s, 0.8f * s);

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
    SolidBrush eyeB(Color(255, 26, 28, 34));
    g.FillEllipse(&eyeB, 5.0f * s, -2.2f * s, 1.5f * s, 1.5f * s);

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

        SolidBrush glowB(Color(glowA, sunCol.GetR(), sunCol.GetG(), sunCol.GetB()));
        g.FillEllipse(&glowB, sx - 16.0f * s * pulse, sy - 16.0f * s * pulse, 32.0f * s * pulse, 32.0f * s * pulse);
        SolidBrush sunB(Color(sunA, sunCol.GetR(), sunCol.GetG(), sunCol.GetB()));
        g.FillEllipse(&sunB, sx - 9.0f * s, sy - 9.0f * s, 18.0f * s, 18.0f * s);
        if (darkMix < 0.5f) {
            Pen sunRim(Color(static_cast<BYTE>((1.0f - darkMix * 2.0f) * 90.0f * daylightMix), 160, 100, 20), 1.0f * s);
            g.DrawEllipse(&sunRim, sx - 9.0f * s, sy - 9.0f * s, 18.0f * s, 18.0f * s);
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
            SolidBrush starB(Color(sa, starCol.GetR(), starCol.GetG(), starCol.GetB()));
            g.FillEllipse(&starB, ox + W * starX[i] - sr, oy + H * starY[i] - sr, sr * 2.0f, sr * 2.0f);
        }

        double shootCycle = std::fmod(pTime, 7.0);
        if (shootCycle < 0.8) {
            REAL u = static_cast<REAL>(shootCycle / 0.8);
            REAL hx = ox + W * (0.20f + u * 0.55f);
            REAL hy = oy + H * (0.05f + u * 0.14f);
            BYTE a = static_cast<BYTE>(std::sin(u * static_cast<REAL>(kPi)) * 210.0f * nightMix);
            Pen shootP(Color(a, starCol.GetR(), starCol.GetG(), starCol.GetB()), 1.6f * s);
            shootP.SetStartCap(LineCapRound); shootP.SetEndCap(LineCapRound);
            g.DrawLine(&shootP, PointF(hx, hy), PointF(hx - 18.0f * s, hy - 7.0f * s));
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

void DrawCartoonKite(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, const SYSTEMTIME& sysTime, double pTime, REAL s) {
    bool hasKiteFlyer = IsBeachKiteFlyerPresent(sysTime);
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

    if (hasKiteFlyer) {
        REAL handX = 0.0f, handY = 0.0f;
        GetBeachKiteFlyerHand(ox, oy, W, H, pTime, s, handX, handY);
        Pen stringPen(Color(175, 235, 238, 244), 1.05f * s);
        REAL midX = (kx + handX) * 0.5f - 8.0f * s;
        REAL midY = (ky + handY) * 0.5f + 12.0f * s;
        g.DrawBezier(&stringPen,
                     PointF(kx, ky + 6.0f * s),
                     PointF(kx - 4.0f * s, ky + (handY - ky) * 0.35f),
                     PointF(midX, midY),
                     PointF(handX, handY));
    }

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
        SolidBrush puff(Color(static_cast<BYTE>(160 - i * 40), 245, 247, 250));
        g.FillEllipse(&puff, cx - r, cy - r, r * 2.0f, r * 2.0f);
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
    SolidBrush cockB(Color(255, 118, 198, 238));
    g.FillEllipse(&cockB, -1.0f * s, -2.5f * s, 6.5f * s, 3.8f * s);
    g.DrawEllipse(&outline, -1.0f * s, -2.5f * s, 6.5f * s, 3.8f * s);

    // Wing
    GraphicsPath wingP;
    AddRoundedRectPath(wingP, -4.0f * s, 1.0f * s, 8.5f * s, 3.2f * s, 1.5f * s);
    g.FillPath(&accentB, &wingP);
    g.DrawPath(&outline, &wingP);

    // Spinning propeller blades
    REAL propH = std::abs(std::sin(static_cast<REAL>(pTime * 38.0))) * 7.5f * s + 1.2f * s;
    Pen propPen(Color(230, 50, 54, 62), 1.8f * s);
    propPen.SetStartCap(LineCapRound);
    propPen.SetEndCap(LineCapRound);
    g.DrawLine(&propPen, PointF(11.0f * s, -propH), PointF(11.0f * s, propH));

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
                Pen trailP(Color(ra, 255, 224, 132), 1.5f * s);
                g.DrawLine(&trailP, PointF(rx, ry), PointF(rx, ry + 10.0f * s));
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
            SolidBrush auraB(Color(static_cast<BYTE>(ha * 0.24f), 255, 224, 132));
            g.FillEllipse(&auraB, sx - 18.0f * s, sy - 13.0f * s, 54.0f * s, 20.0f * s);
            for (int t = 1; t <= 6; ++t) {
                BYTE ta = static_cast<BYTE>(ha * (1.0f - t / 7.0f));
                SolidBrush spB(Color(ta, 255, 234, 148));
                REAL tx = sx - (12.0f + t * 5.2f) * s;
                REAL ty = sy - 1.5f * s + std::sin(holU * 20.0f + t) * 2.2f * s;
                g.FillEllipse(&spB, tx - 1.3f * s, ty - 1.3f * s, 2.6f * s, 2.6f * s);
            }
            Pen runP(Color(ha, 255, 212, 82), 1.4f * s);
            g.DrawLine(&runP, PointF(sx - 13.0f * s, sy + 1.5f * s), PointF(sx - 1.0f * s, sy + 1.5f * s));
            SolidBrush redB(Color(ha, 228, 48, 52));
            PointF sleigh[4] = { PointF(sx - 12.0f * s, sy), PointF(sx - 1.5f * s, sy), PointF(sx - 3.0f * s, sy - 5.5f * s), PointF(sx - 13.0f * s, sy - 4.8f * s) };
            g.FillPolygon(&redB, sleigh, 4);
            g.FillEllipse(&redB, sx - 9.5f * s, sy - 9.8f * s, 4.8f * s, 5.2f * s);
            SolidBrush hatPom(Color(ha, 250, 250, 255));
            g.FillEllipse(&hatPom, sx - 10.2f * s, sy - 10.6f * s, 2.0f * s, 2.0f * s);
            Pen reinP(Color(ha, 255, 224, 138), 1.0f * s);
            g.DrawLine(&reinP, PointF(sx - 1.5f * s, sy - 2.8f * s), PointF(sx + 21.0f * s, sy - 3.2f * s));
            SolidBrush deerB(Color(ha, 178, 122, 74));
            for (int r = 0; r < 3; ++r) {
                REAL rx = sx + (6.5f + r * 7.2f) * s;
                REAL ry = sy - 2.4f * s + std::sin(holU * 28.0f + r * 1.2f) * 1.4f * s;
                g.FillEllipse(&deerB, rx - 2.8f * s, ry - 1.8f * s, 5.6f * s, 2.8f * s);
                g.FillEllipse(&deerB, rx + 1.8f * s, ry - 4.2f * s, 2.4f * s, 2.0f * s);
            }
            SolidBrush noseB(Color(ha, 255, 62, 62));
            g.FillEllipse(&noseB, sx + 24.4f * s, sy - 5.2f * s, 2.0f * s, 2.0f * s);
        } else if (st.wMonth == 10 && st.wDay == 31) {
            REAL wx = ox + W * (0.96f - holU * 0.92f);
            REAL wy = oy + H * 0.14f + std::sin(holU * 11.0f) * 5.0f * s;
            SolidBrush haloB(Color(static_cast<BYTE>(ha * 0.28f), 196, 148, 255));
            g.FillEllipse(&haloB, wx - 16.0f * s, wy - 14.0f * s, 32.0f * s, 24.0f * s);
            for (int t = 1; t <= 5; ++t) {
                BYTE ta = static_cast<BYTE>(ha * (1.0f - t / 6.0f));
                SolidBrush spB(Color(ta, t % 2 == 0 ? 212 : 255, t % 2 == 0 ? 132 : 168, t % 2 == 0 ? 255 : 72));
                g.FillEllipse(&spB, wx + (10.0f + t * 5.0f) * s, wy + std::sin(holU * 18.0f + t) * 2.0f * s, 2.4f * s, 2.4f * s);
            }
            Pen brP(Color(ha, 198, 146, 78), 1.7f * s);
            g.DrawLine(&brP, PointF(wx - 11.0f * s, wy + 1.5f * s), PointF(wx + 12.0f * s, wy - 1.5f * s));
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

void DrawSkyProps(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, const SYSTEMTIME& st,
                  double pTime, REAL s, bool isDark, float darkMix, float hue, float adaptSat, bool useColor) {
    (void)darkMix; (void)hue; (void)adaptSat; (void)useColor;
    if (g_settings.propClouds) {
        DrawCartoonClouds(g, ox, oy, W, H, pTime, s, isDark);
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

    // 1. Shoreline Prop 2 reflection (Wave 1) — City Skyline or Twin-Tower Bridge
    if (g_settings.shorelineProp2 == ShorelineProp2::City) {
        const REAL xFracs[5] = { 0.17f, 0.30f, 0.42f, 0.56f, 0.80f };
        const REAL widths[5] = { 16.0f, 13.0f, 20.0f, 15.0f, 17.0f };
        const REAL depths[5] = { 26.0f, 22.0f, 34.0f, 24.0f, 28.0f };
        for (int i = 0; i < 5; ++i) {
            REAL cx = ox + W * xFracs[i];
            if (isNight || nightMix > 0.25f) {
                Color topC = (i == 3) ? Color(175, 72, 226, 248) : Color(175, 255, 214, 112);
                Color botC = Color(60, 42, 62, 118);
                DrawRippledSlices(cx, widths[i] * s, widths[i] * 0.55f * s, depths[i], 7, topC, botC, nightMix * audioBoost);
            } else {
                Color topC = Color(115, 168, 204, 232);
                Color botC = Color(45, 128, 166, 204);
                DrawRippledSlices(cx, widths[i] * s, widths[i] * 0.5f * s, depths[i], 6, topC, botC, daylightMix * audioBoost);
            }
        }
    } else if (g_settings.shorelineProp2 == ShorelineProp2::Bridge) {
        const REAL tX[2] = { 0.17f, 0.83f };
        for (int t = 0; t < 2; ++t) {
            REAL cx = ox + W * tX[t];
            if (isNight || nightMix > 0.25f) {
                DrawRippledSlices(cx, 20.0f * s, 11.0f * s, 32.0f, 7, Color(175, 255, 214, 114), Color(60, 56, 70, 108), nightMix * audioBoost);
            } else {
                DrawRippledSlices(cx, 20.0f * s, 11.0f * s, 32.0f, 7, Color(135, 216, 186, 146), Color(55, 74, 128, 186), daylightMix * audioBoost);
            }
        }
        DrawRippledSlices(ox + W * 0.50f, 34.0f * s, 22.0f * s, 18.0f, 5,
                          isNight ? Color(145, 255, 224, 128) : Color(110, 62, 142, 212),
                          Color(40, 42, 72, 128), audioBoost);
    } else if (g_settings.shorelineProp2 == ShorelineProp2::Forest) {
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
            // Warm cabin porch & bonfire shimmer on Wave 1
            DrawRippledSlices(ox + W * 0.65f, 18.0f * s, 10.0f * s, 18.0f, 5,
                              Color(165, 255, 198, 86), Color(55, 228, 112, 48), nightMix * audioBoost);
        }
    }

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
                SolidBrush spB(Color(ga, glintCol.GetR(), glintCol.GetG(), glintCol.GetB()));
                g.FillEllipse(&spB, spX - spR, ry - spR * 0.6f, spR * 2.0f, spR * 1.2f);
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
            SolidBrush coreB(col);
            g.FillEllipse(&coreB, sx - rad * 0.26f, sy - rad * 0.26f, rad * 0.52f, rad * 0.52f);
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
                SolidBrush headB(Color(ma, 250, 252, 255));
                g.FillEllipse(&headB, hx - 1.2f * s, hy - 1.2f * s, 2.4f * s, 2.4f * s);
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
        SolidBrush stormVeil(Color(static_cast<BYTE>((isDark ? 48.0f : 34.0f) * wStorm), 16, 22, 38));
        g.FillRectangle(&stormVeil, ox, oy, W, H);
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
        int count = 24;
        for (int i = 0; i < count; ++i) {
            double u = std::fmod(pTime * 0.24 + i * 0.173, 1.0);
            float baseFrac = std::fmod(i * 0.413f + 0.05f, 1.0f);
            REAL sx = ox + W * baseFrac + std::sin(static_cast<REAL>(pTime * 1.6 + i * 1.3)) * 8.0f * s;
            REAL sy = oy + static_cast<REAL>(u) * (H * 0.92f);
            REAL sr = (1.3f + (i % 3) * 0.65f) * s;
            BYTE alpha = static_cast<BYTE>(ClampFloat(std::sin(static_cast<REAL>(u * kPi)) * 215.0f * wSnow, 0.0f, 230.0f));
            SolidBrush snowB(Color(alpha, 246, 250, 255));
            g.FillEllipse(&snowB, sx - sr, sy - sr, sr * 2.0f, sr * 2.0f);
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
    Pen ringP(col, 1.4f * s);
    g.DrawEllipse(&ringP, cx - rad, cy - rad, rad * 2.0f, rad * 2.0f);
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
        inst.oldDibBmp = (inst.memDC && inst.dibBmp) ? SelectObject(inst.memDC, inst.dibBmp) : nullptr;
        inst.dibW = winW;
        inst.dibH = winH;
    }
    HDC memDC = inst.memDC;

    {
        Graphics g(memDC);
        g.SetSmoothingMode(SmoothingModeHighQuality);
        g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.Clear(Color(0, 0, 0, 0));

        if (!inst.shadowCacheBmp ||
            inst.shadowCacheBmp->GetWidth() != static_cast<UINT>(winW) ||
            inst.shadowCacheBmp->GetHeight() != static_cast<UINT>(winH) ||
            std::abs(inst.shadowCacheW - W) > 0.5f ||
            std::abs(inst.shadowCacheH - H) > 0.5f ||
            std::abs(inst.shadowCacheR - cornerR) > 0.5f) {
            inst.shadowCacheBmp = std::make_unique<Bitmap>(winW, winH, PixelFormat32bppPARGB);
            Graphics sg(inst.shadowCacheBmp.get());
            sg.SetSmoothingMode(SmoothingModeHighQuality);
            sg.SetPixelOffsetMode(PixelOffsetModeHighQuality);
            sg.Clear(Color(0, 0, 0, 0));
            DrawSoftOuterShadow(sg, ox, oy, W, H, cornerR);
            inst.shadowCacheW = W;
            inst.shadowCacheH = H;
            inst.shadowCacheR = cornerR;
        }
        g.SetInterpolationMode(InterpolationModeNearestNeighbor);
        g.DrawImage(inst.shadowCacheBmp.get(), 0, 0, winW, winH);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);

        GraphicsPath bodyPath;
        AddRoundedRectPath(bodyPath, ox, oy, W, H, cornerR);

        GraphicsState savedState = g.Save();
        g.SetClip(&bodyPath);

        if (g_settings.styleMode == StyleMode::Solid) {
            Color faceColor = HslToColor(255, hue,
                adaptSat * LerpFloat(0.28f, 0.45f, darkMix),
                LerpFloat(0.91f, 0.11f, darkMix));
            BYTE fr = 0, fg = 0, fb = 0;
            if (!g_settings.customFaceHex.empty() && ParseHexRgb(g_settings.customFaceHex, fr, fg, fb)) {
                faceColor = Color(255, fr, fg, fb);
            }
            SolidBrush faceBrush(faceColor);
            g.FillRectangle(&faceBrush, ox - 2.0f, oy - 2.0f, W + 4.0f, H + 4.0f);
        } else {
            if (inst.regionCache.blurredBackdrop) {
                g.DrawImage(inst.regionCache.blurredBackdrop.get(), ox - 1.0f, oy - 1.0f, W + 2.0f, H + 2.0f);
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
                REAL firstWaveY = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.545f : 0.555f;
                REAL firstWaveAmp = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.026f : 0.032f;
                REAL firstWavePhase = 0.35f;
                ApplyWaveAnim(0, firstWaveY, firstWaveAmp, firstWavePhase);
                BuildWavePath(upperFace, ox, oy, W, H, H * firstWaveY, W * firstWaveAmp, firstWavePhase, 1.00f, false);
                g.FillPath(&frostBrush, &upperFace);
            } else {
                g.FillRectangle(&frostBrush, ox - 2.0f, oy - 2.0f, W + 4.0f, H + 4.0f);
            }

            // Real Windows 11 Acrylic micro-noise grain over the frosted glass
            EnsureNoiseTile();
            if (g_noiseTile) {
                TextureBrush noiseBrush(g_noiseTile.get(), WrapModeTile);
                g.FillRectangle(&noiseBrush, ox - 1.0f, oy - 1.0f, W + 2.0f, H + 2.0f);
            }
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

        REAL baseCenterYFrac = (g_settings.shorelineProp2 != ShorelineProp2::Off) ? 0.245f : 0.285f;
        float hOffCur = static_cast<float>(g_settings.clockHeightPct[static_cast<int>(inst.curFace)]) / 100.0f;
        float hOffPrev = static_cast<float>(g_settings.clockHeightPct[static_cast<int>(inst.prevFace)]) / 100.0f;
        REAL clockCenterYFrac = ClampFloat(baseCenterYFrac + LerpFloat(hOffPrev, hOffCur, inst.faceMix), 0.10f, 0.44f);
        auto ApplyClockAvoidClip = [&](Graphics& tg) {
            if (!g_settings.propsAvoidClock) return;
            REAL cx = ox + W * 0.50f;
            REAL cy = oy + H * clockCenterYFrac;
            REAL cr = W * 0.365f;
            GraphicsPath dialHole;
            dialHole.AddEllipse(cx - cr, cy - cr, cr * 2.0f, cr * 2.0f);
            tg.SetClip(&dialHole, CombineModeExclude);
        };

        auto DrawLighthouseClipped = [&](Graphics& tg) {
            bool shelterOnBeach = IsStormSheltering() && (g_settings.propSurfer || g_settings.propSwimmer);
            bool hasShore1 = (g_settings.shorelineProp1 != ShorelineProp1::Off);
            bool hasShore2 = (g_settings.shorelineProp2 != ShorelineProp2::Off);
            if (!g_settings.propLighthouse && !hasShore1 && !hasShore2 && !shelterOnBeach) return;
            if (g_settings.bottomContent == BottomContent::DateClean && !g_settings.shorelineInCleanDate) return;
            REAL fwY = (g_settings.bottomContent == BottomContent::WavesOnly) ? 0.555f : 0.545f;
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
            if (hasShore2) {
                if (g_settings.shorelineProp2 == ShorelineProp2::City) {
                    DrawCartoonCity(tg, ox, oy, W, H, shoreY, st, propTime, propScale);
                } else if (g_settings.shorelineProp2 == ShorelineProp2::Bridge) {
                    DrawCartoonTowerBridge(tg, ox, oy, W, H, shoreY, st, propTime, propScale);
                } else if (g_settings.shorelineProp2 == ShorelineProp2::Forest) {
                    DrawCartoonForest(tg, ox, oy, W, H, shoreY, st, propTime, propScale);
                }
                if (hasShore1 || g_settings.propLighthouse) {
                    REAL hazeTop = oy + shoreY - 82.0f * propScale;
                    REAL hazeBot = oy + shoreY + 14.0f * propScale;
                    Color hazeCol = isDark ? Color(68, 24, 30, 48) : Color(76, 212, 226, 242);
                    LinearGradientBrush hazeB(
                        PointF(ox, hazeTop), PointF(ox, hazeBot),
                        Color(0, hazeCol.GetR(), hazeCol.GetG(), hazeCol.GetB()), hazeCol);
                    tg.FillRectangle(&hazeB, ox, hazeTop, W, hazeBot - hazeTop);
                }
            }
            if (g_settings.shorelineProp1 == ShorelineProp1::Beach) {
                DrawCartoonBeach(tg, ox, oy, W, H * fwY, W * fwA, fwP, st, propTime, propScale);
                if (g_settings.propLighthouse) {
                    REAL shW = 46.0f * propScale;
                    REAL shX = g_settings.propLighthouseLeft ? ox : (ox + W - shW);
                    REAL shTop = oy + shoreY - 26.0f * propScale;
                    LinearGradientBrush cliffSh(
                        PointF(g_settings.propLighthouseLeft ? shX : (shX + shW), shTop),
                        PointF(g_settings.propLighthouseLeft ? (shX + shW) : shX, shTop),
                        Color(85, 16, 20, 30), Color(0, 16, 20, 30));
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
                REAL fwY = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.545f : 0.555f;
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
                REAL fwY = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.545f : 0.555f;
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
            lg.SetSmoothingMode(SmoothingModeHighQuality);
            lg.SetPixelOffsetMode(PixelOffsetModeHighQuality);
            lg.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            lg.SetInterpolationMode(InterpolationModeHighQualityBicubic);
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
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        };

        bool hasSkyAtmos = (g_settings.skyAtmosphere != SkyAtmosphere::Off);
        bool hasSkyProps = g_settings.propKite || g_settings.propBirds || g_settings.propPlane ||
                           g_settings.propBalloon || g_settings.propClouds || g_settings.propSeagull ||
                           (g_eggSkyStartTick != 0 || AnySkyHolidayActive(st));
        bool hasShoreProps = g_settings.propLighthouse ||
                             (g_settings.shorelineProp1 != ShorelineProp1::Off) ||
                             (g_settings.shorelineProp2 != ShorelineProp2::Off) ||
                             (IsStormSheltering() && (g_settings.propSurfer || g_settings.propSwimmer));

        if (!g_settings.propsOverText && hasShoreProps) {
            CompositeWithOpacity(g_settings.shorePropOpacityPct, [&](Graphics& tg) {
                DrawLighthouseClipped(tg);
            });
        }

        auto ComputeWaveColor = [&](int idx, int count, float lDefault, BYTE waveAlpha) -> Color {
            if (g_settings.blueWaves) {
                float dayMix = 1.0f, goldenMix = 0.0f;
                if (g_settings.skyAtmosphere == SkyAtmosphere::Night) {
                    dayMix = 0.0f;
                } else if (g_settings.skyAtmosphere == SkyAtmosphere::Day) {
                    dayMix = 1.0f;
                } else {
                    GetDaylightAndGoldenMix(st, dayMix, goldenMix);
                }
                float t = (count > 1) ? static_cast<float>(idx) / static_cast<float>(count - 1) : 0.0f;
                float bHue = LerpFloat(LerpFloat(214.0f, 226.0f, t), LerpFloat(200.0f, 212.0f, t), dayMix) / 360.0f;
                float bSat = LerpFloat(LerpFloat(0.62f, 0.56f, t), LerpFloat(0.78f, 0.68f, t), dayMix);
                float bLit = LerpFloat(LerpFloat(0.42f, 0.11f, t), LerpFloat(0.72f, 0.24f, t), dayMix);
                return HslToColor(waveAlpha, bHue, bSat, bLit);
            }
            float sVal = adaptSat * (count > 3 ? (0.85f + 0.15f * (1.0f - idx / 5.0f)) : (0.90f - idx * 0.12f));
            return useColor ? HslToColor(waveAlpha, hue, sVal, lDefault)
                            : HslToColor(waveAlpha, 0.0f, 0.0f, lDefault);
        };

        std::vector<WaveDef> activeWaves;
        if (g_settings.bottomContent == BottomContent::WavesOnly) {
            const REAL yFracs[6]     = {0.555f, 0.625f, 0.695f, 0.765f, 0.835f, 0.905f};
            const REAL ampFracs[6]   = {0.032f, 0.034f, 0.035f, 0.033f, 0.031f, 0.028f};
            const REAL phases[6]     = {0.35f,  0.65f,  0.95f,  1.25f,  1.55f,  1.85f};
            const REAL freqScales[6] = {1.00f,  1.03f,  0.97f,  1.02f,  0.98f,  1.01f};
            const float lightL[6]    = {0.78f,  0.63f,  0.47f,  0.32f,  0.20f,  0.10f};
            const float darkL[6]     = {0.82f,  0.67f,  0.51f,  0.35f,  0.22f,  0.11f};

            for (int i = 0; i < 6; ++i) {
                float lVal = LerpFloat(lightL[i], darkL[i], darkMix);
                BYTE waveAlpha = 255;
                if (isAcrylic) {
                    int baseA = 95 + i * 11 + (g_settings.blurStrength * 55) / 100;
                    waveAlpha = static_cast<BYTE>(ClampInt(baseA, 75, 220));
                }
                Color wc = ComputeWaveColor(i, 6, lVal, waveAlpha);
                REAL yF = yFracs[i], aF = ampFracs[i], ph = phases[i];
                ApplyWaveAnim(i, yF, aF, ph);
                activeWaves.push_back({yF, aF, ph, freqScales[i], wc});
            }

            REAL shadowDepth = W * 0.034f;
            for (size_t i = 0; i < activeWaves.size(); ++i) {
                const auto& w = activeWaves[i];
                REAL baseY = H * w.yFrac;
                REAL amp = W * w.ampFrac;

                bool hasNext = (i + 1 < activeWaves.size());
                REAL nextBaseY = hasNext ? H * activeWaves[i + 1].yFrac : 0.0f;
                REAL nextAmp = hasNext ? W * activeWaves[i + 1].ampFrac : 0.0f;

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
                BuildWaveBandPath(bandPath, ox, oy, W, H,
                                  baseY, amp, w.phase, w.freqScale,
                                  hasNext, nextBaseY, nextAmp,
                                  hasNext ? activeWaves[i + 1].phase : 0.0f,
                                  hasNext ? activeWaves[i + 1].freqScale : 1.0f,
                                  static_cast<int>(i), static_cast<int>(i + 1));
                SolidBrush wb(w.color);
                g.FillPath(&wb, &bandPath);

                if (!isDark || i > 0) {
                    GraphicsState st = g.Save();
                    g.SetClip(&bandPath, CombineModeIntersect);
                    DrawWaveLayerShadow(g, ox, oy, W, H, baseY, amp, w.phase, w.freqScale, false, shadowDepth, static_cast<int>(i));
                    g.Restore(st);
                }
                if (i == 0 && g_settings.propWaterReflections) {
                    GraphicsState refSt = g.Save();
                    g.SetClip(&bandPath, CombineModeIntersect);
                    DrawWaterReflections(g, ox, oy, W, baseY, amp, w.phase, w.freqScale, st, propTime, propScale);
                    g.Restore(refSt);
                }
                if (i == 1 && g_settings.propSunMoonReflections) {
                    GraphicsState refSt = g.Save();
                    g.SetClip(&bandPath, CombineModeIntersect);
                    DrawSunMoonReflection(g, ox, oy, W, baseY, amp, w.phase, w.freqScale, 1, st, propTime, propScale);
                    g.Restore(refSt);
                }
                if (isAcrylic) {
                    DrawWaveSpecularEdge(g, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                         Color(isDark ? 65 : 130, 255, 255, 255), 1.1f, static_cast<int>(i));
                }
                if (!g_settings.propsOverText) {
                    DrawUnderwaterPropsForWave(g, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                               static_cast<int>(i), static_cast<int>(activeWaves.size()), propTime, propScale);
                }
            }
        } else if (g_settings.bottomContent == BottomContent::WaveDate) {
            const REAL yFracs[3]     = {0.545f, 0.720f, 0.865f};
            const REAL ampFracs[3]   = {0.026f, 0.024f, 0.020f};
            const REAL phases[3]     = {0.35f,  1.10f,  1.85f};
            const REAL freqScales[3] = {1.00f,  0.96f,  1.04f};
            const float lightL[3]    = {0.82f,  0.62f,  0.34f};
            const float darkL[3]     = {0.22f,  0.16f,  0.10f};

            for (int i = 0; i < 3; ++i) {
                float lVal = LerpFloat(lightL[i], darkL[i], darkMix);
                BYTE waveAlpha = 255;
                if (isAcrylic) {
                    int baseA = 100 + i * 24 + (g_settings.blurStrength * 45) / 100;
                    waveAlpha = static_cast<BYTE>(ClampInt(baseA, 85, 215));
                }
                Color wc = ComputeWaveColor(i, 3, lVal, waveAlpha);
                REAL yF = yFracs[i], aF = ampFracs[i], ph = phases[i];
                ApplyWaveAnim(i, yF, aF, ph);
                activeWaves.push_back({yF, aF, ph, freqScales[i], wc});
            }

            REAL shadowDepth = W * 0.032f;
            for (size_t i = 0; i < activeWaves.size(); ++i) {
                const auto& w = activeWaves[i];
                REAL baseY = H * w.yFrac;
                REAL amp = W * w.ampFrac;

                bool hasNext = (i + 1 < activeWaves.size());
                REAL nextBaseY = hasNext ? H * activeWaves[i + 1].yFrac : 0.0f;
                REAL nextAmp = hasNext ? W * activeWaves[i + 1].ampFrac : 0.0f;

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
                BuildWaveBandPath(bandPath, ox, oy, W, H,
                                  baseY, amp, w.phase, w.freqScale,
                                  hasNext, nextBaseY, nextAmp,
                                  hasNext ? activeWaves[i + 1].phase : 0.0f,
                                  hasNext ? activeWaves[i + 1].freqScale : 1.0f,
                                  static_cast<int>(i), static_cast<int>(i + 1));
                SolidBrush wb(w.color);
                g.FillPath(&wb, &bandPath);

                GraphicsState shSt = g.Save();
                g.SetClip(&bandPath, CombineModeIntersect);
                DrawWaveLayerShadow(g, ox, oy, W, H, baseY, amp, w.phase, w.freqScale, false, shadowDepth, static_cast<int>(i));
                g.Restore(shSt);

                if (i == 0 && g_settings.propWaterReflections) {
                    GraphicsState refSt = g.Save();
                    g.SetClip(&bandPath, CombineModeIntersect);
                    DrawWaterReflections(g, ox, oy, W, baseY, amp, w.phase, w.freqScale, st, propTime, propScale);
                    g.Restore(refSt);
                }
                if (i == 1 && g_settings.propSunMoonReflections) {
                    GraphicsState refSt = g.Save();
                    g.SetClip(&bandPath, CombineModeIntersect);
                    DrawSunMoonReflection(g, ox, oy, W, baseY, amp, w.phase, w.freqScale, 1, st, propTime, propScale);
                    g.Restore(refSt);
                }

                DrawWaveSpecularEdge(g, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                     Color(isDark ? 75 : 150, 255, 255, 255), 1.2f, static_cast<int>(i));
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
            REAL firstWaveY = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.545f : 0.555f;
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

        if (inst.faceMix < 0.99f && inst.prevFace != inst.curFace) {
            DrawClockFaceByMode(g, inst.prevFace, ox, oy, W, H, center, dialRadius, st,
                                darkMix, hue, adaptSat, useColor, 1.0f - inst.faceMix, ff, inst);
        }
        DrawClockFaceByMode(g, inst.curFace, ox, oy, W, H, center, dialRadius, st,
                            darkMix, hue, adaptSat, useColor, inst.faceMix, ff, inst);

        g.Restore(dialClipState);

        if (g_settings.bottomContent != BottomContent::WavesOnly) {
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

            // In WaveDate mode, tuck weekday/pill inside Wave Band 0 and Day Number above Wave 2
            // so enlarged text is cleanly occluded by the wave below rather than overlapping it.
            GraphicsPath band0Clip, aboveWave2Clip, band2Clip;
            REAL monthCenterY = oy + H * 0.930f;
            if (g_settings.bottomContent == BottomContent::WaveDate) {
                REAL w0Y = 0.545f, w0A = 0.026f, w0P = 0.35f;
                REAL w1Y = 0.720f, w1A = 0.024f, w1P = 1.10f;
                REAL w2Y = 0.865f, w2A = 0.020f, w2P = 1.85f;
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
                GraphicsState st0 = g.Save();
                if (g_settings.bottomContent == BottomContent::WaveDate) {
                    g.SetClip(&band0Clip, CombineModeIntersect);
                }
                DrawWideTrackedText(g, weekdayStr, ff, wdFontSize,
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
                g.FillPath(&pillBrush, &pillPath);
                g.Restore(st0);
            }

            {
                GraphicsState st1 = g.Save();
                if (g_settings.bottomContent == BottomContent::WaveDate) {
                    g.SetClip(&aboveWave2Clip, CombineModeIntersect);
                }
                REAL numFontSize = std::max(22.0f, W * 0.255f * tScale);
                RectF numRect(ox, oy + H * 0.715f, W, numFontSize * 1.15f);
                DrawStyledTextRect(g, dayBuf, ff, numFontSize, numRect, sfCenter,
                                   dayNumCol, dayBorder, Color(ScaleAlpha(80), 0, 0, 0),
                                   W * 0.008f, W * 0.014f, 1.0f, false);
                g.Restore(st1);
            }

            {
                GraphicsState st2 = g.Save();
                if (g_settings.bottomContent == BottomContent::WaveDate) {
                    g.SetClip(&band2Clip, CombineModeIntersect);
                }
                REAL moFontSize = std::max(7.5f, W * 0.042f * tScale);
                DrawWideTrackedText(g, monthYearStr, ff, moFontSize,
                                    PointF(ox + W * 0.50f, monthCenterY),
                                    W * 0.012f, monthCol, subTextBorder, textShadowCol,
                                    W * 0.003f, W * 0.006f, 1.0f, false);
                g.Restore(st2);
            }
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
            REAL fwY = (g_settings.bottomContent == BottomContent::WavesOnly) ? 0.555f : 0.545f;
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

    POINT ptSrc = {0, 0};
    POINT ptDst = {inst.posX - pad, inst.posY - pad};
    SIZE szWnd = {winW, winH};
    BLENDFUNCTION bf = {};
    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = static_cast<BYTE>(g_settings.opacity);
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
    if (g_settings.waveAnimation == WaveAnimation::Hover && !g_fullscreenPaused) {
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

    ULONGLONG nowTick = GetTickCount64();
    double cDt = (g_lastCloudTick != 0) ? ClampFloat((nowTick - g_lastCloudTick) / 1000.0f, 0.0f, 0.1f) : 0.033f;
    g_lastCloudTick = nowTick;
    double cSpeed = (static_cast<double>(g_settings.propSpeedPct) / 100.0) * (IsPropHover() ? 1.45 : 1.0);
    g_cloudAnimTime += cDt * cSpeed;

    for (auto& inst : g_instances) {
        RenderInstance(*inst, st, nowSec, audioLvl);
    }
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
    KillTimer(hostWnd, kTimerId);

    if (g_fullscreenPaused) {
        SetTimer(hostWnd, kTimerId, 1000, nullptr);
        return;
    }

    SYSTEMTIME curSt;
    GetLocalTime(&curSt);
    bool needsFast = (g_settings.secondHand == SecondHandMode::Sweep) || AnyInstanceTransitioning() ||
                     AnyPropEnabled() || AnyEasterEggActive(curSt) || g_propBurstRunning || (g_tapFeedbackTick != 0);
    if (!needsFast && g_settings.bottomContent != BottomContent::DateClean) {
        if (g_settings.waveAnimation == WaveAnimation::Ambient ||
            g_settings.waveAnimation == WaveAnimation::Audio ||
            g_settings.waveAnimation == WaveAnimation::TimeTide ||
            g_settings.waveAnimation == WaveAnimation::Hover) {
            needsFast = (g_settings.waveAnimation != WaveAnimation::Hover) ||
                        g_hoverActive || (g_hoverEnergy > 0.005f) || !g_ripples.empty();
        }
    }
    UINT interval = needsFast ? 33 : ((g_settings.waveAnimation == WaveAnimation::Hover) ? 120 : 1000);
    SetTimer(hostWnd, kTimerId, interval, nullptr);
}

void ShowContextMenu(HWND hwnd, POINT pt) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;

    HMENU faceSub = CreatePopupMenu();
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::Analog ? MF_CHECKED : 0),
                IDM_CLOCK_ANALOG, L"Analog (Minimalist Pills)");
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::Digital ? MF_CHECKED : 0),
                IDM_CLOCK_DIGITAL, L"Digital (Stacked / Inline)");
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::Flip ? MF_CHECKED : 0),
                IDM_CLOCK_FLIP, L"Retro Flip Clock");
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::Orbital ? MF_CHECKED : 0),
                IDM_CLOCK_ORBITAL, L"Orbital Ring (Bauhaus)");
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::DotMatrix ? MF_CHECKED : 0),
                IDM_CLOCK_DOTMATRIX, L"Dot-Matrix LED");
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::Roman ? MF_CHECKED : 0),
                IDM_CLOCK_ROMAN, L"Roman Numeral Analog");
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::Word ? MF_CHECKED : 0),
                IDM_CLOCK_WORD, L"Minimalist Word Clock");
    AppendMenuW(faceSub, MF_STRING | (g_settings.mainClock == MainClockMode::Horizon ? MF_CHECKED : 0),
                IDM_CLOCK_HORIZON, L"24h Horizon Sun/Moon Arc");
    AppendMenuW(faceSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(faceSub, MF_STRING | (g_settings.timeFormat24 ? MF_CHECKED : 0), IDM_TIME_24H, L"24-Hour Digital Format");
    AppendMenuW(faceSub, MF_STRING | (g_settings.digitalLayout == DigitalLayout::Stacked ? MF_CHECKED : 0), IDM_DLAYOUT_STACKED, L"Digital Layout: Stacked (HH / MM)");
    AppendMenuW(faceSub, MF_STRING | (g_settings.digitalLayout == DigitalLayout::Inline ? MF_CHECKED : 0), IDM_DLAYOUT_INLINE, L"Digital Layout: Inline (HH:MM)");
    AppendMenuW(faceSub, MF_SEPARATOR, 0, nullptr);
    HMENU peekSub = CreatePopupMenu();
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 0 ? MF_CHECKED : 0), IDM_PEEK_OFF, L"Off (Disabled)");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 1 ? MF_CHECKED : 0), IDM_PEEK_ANALOG, L"Analog (Minimalist Pills)");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 2 ? MF_CHECKED : 0), IDM_PEEK_DIGITAL, L"Digital (Stacked / Inline)");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 3 ? MF_CHECKED : 0), IDM_PEEK_FLIP, L"Retro Flip Clock");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 4 ? MF_CHECKED : 0), IDM_PEEK_ORBITAL, L"Orbital Ring (Bauhaus)");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 5 ? MF_CHECKED : 0), IDM_PEEK_DOTMATRIX, L"Dot-Matrix LED");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 6 ? MF_CHECKED : 0), IDM_PEEK_ROMAN, L"Roman Numeral Analog");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 7 ? MF_CHECKED : 0), IDM_PEEK_WORD, L"Minimalist Word Clock");
    AppendMenuW(peekSub, MF_STRING | (g_settings.peekClockIdx == 8 ? MF_CHECKED : 0), IDM_PEEK_HORIZON, L"24h Horizon Sun/Moon Arc");
    AppendMenuW(faceSub, MF_POPUP, reinterpret_cast<UINT_PTR>(peekSub), L"Double-Click Peek Face");
    AppendMenuW(faceSub, MF_STRING | (g_settings.peekDurationMs <= 2200 ? MF_CHECKED : 0), IDM_PEEK_2S, L"Peek Duration: 2s");
    AppendMenuW(faceSub, MF_STRING | (g_settings.peekDurationMs > 2200 && g_settings.peekDurationMs <= 4000 ? MF_CHECKED : 0), IDM_PEEK_35S, L"Peek Duration: 3.5s");
    AppendMenuW(faceSub, MF_STRING | (g_settings.peekDurationMs > 4000 && g_settings.peekDurationMs <= 6000 ? MF_CHECKED : 0), IDM_PEEK_5S, L"Peek Duration: 5s");
    AppendMenuW(faceSub, MF_STRING | (g_settings.peekDurationMs > 6000 ? MF_CHECKED : 0), IDM_PEEK_8S, L"Peek Duration: 8s");
    HMENU hSub = CreatePopupMenu();
    const int hVals[7] = { -15, -10, -5, 0, 5, 10, 15 };
    const wchar_t* hLabels[7] = { L"-15% (Higher)", L"-10%", L"-5%", L"0% (Default)", L"+5%", L"+10%", L"+15% (Lower)" };
    int curH = g_settings.clockHeightPct[static_cast<int>(g_settings.mainClock)];
    for (int i = 0; i < 7; ++i) {
        AppendMenuW(hSub, MF_STRING | (curH == hVals[i] ? MF_CHECKED : 0), IDM_CHEIGHT_BASE + i, hLabels[i]);
    }
    AppendMenuW(faceSub, MF_POPUP, reinterpret_cast<UINT_PTR>(hSub), L"Active Clock Height Offset (%)");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(faceSub), L"Clock Face");

    HMENU styleSub = CreatePopupMenu();
    AppendMenuW(styleSub, MF_STRING | (g_settings.styleMode == StyleMode::Acrylic ? MF_CHECKED : 0), IDM_STYLE_ACRYLIC, L"Frosted Acrylic (Win11)");
    AppendMenuW(styleSub, MF_STRING | (g_settings.styleMode == StyleMode::TranslucentDial ? MF_CHECKED : 0), IDM_STYLE_TRANSLUCENT, L"Translucent Dial + Solid Waves");
    AppendMenuW(styleSub, MF_STRING | (g_settings.styleMode == StyleMode::Solid ? MF_CHECKED : 0), IDM_STYLE_SOLID, L"Solid Matte (Classic)");
    AppendMenuW(styleSub, MF_SEPARATOR, 0, nullptr);

    HMENU blurSub = CreatePopupMenu();
    AppendMenuW(blurSub, MF_STRING | (g_settings.blurStrength == 0 ? MF_CHECKED : 0), IDM_BLUR_0, L"0%");
    AppendMenuW(blurSub, MF_STRING | (g_settings.blurStrength == 25 ? MF_CHECKED : 0), IDM_BLUR_25, L"25%");
    AppendMenuW(blurSub, MF_STRING | (g_settings.blurStrength == 50 ? MF_CHECKED : 0), IDM_BLUR_50, L"50%");
    AppendMenuW(blurSub, MF_STRING | (g_settings.blurStrength == 65 ? MF_CHECKED : 0), IDM_BLUR_65, L"65% (Default)");
    AppendMenuW(blurSub, MF_STRING | (g_settings.blurStrength == 85 ? MF_CHECKED : 0), IDM_BLUR_85, L"85%");
    AppendMenuW(blurSub, MF_STRING | (g_settings.blurStrength == 100 ? MF_CHECKED : 0), IDM_BLUR_100, L"100%");
    AppendMenuW(styleSub, MF_POPUP, reinterpret_cast<UINT_PTR>(blurSub), L"Acrylic Blur & Frost");

    HMENU widthSub = CreatePopupMenu();
    AppendMenuW(widthSub, MF_STRING | (g_settings.clockWidth == 180 ? MF_CHECKED : 0), IDM_WIDTH_180, L"180 px (Compact)");
    AppendMenuW(widthSub, MF_STRING | (g_settings.clockWidth == 220 ? MF_CHECKED : 0), IDM_WIDTH_220, L"220 px");
    AppendMenuW(widthSub, MF_STRING | (g_settings.clockWidth == 250 ? MF_CHECKED : 0), IDM_WIDTH_250, L"250 px (Default)");
    AppendMenuW(widthSub, MF_STRING | (g_settings.clockWidth == 300 ? MF_CHECKED : 0), IDM_WIDTH_300, L"300 px");
    AppendMenuW(widthSub, MF_STRING | (g_settings.clockWidth == 360 ? MF_CHECKED : 0), IDM_WIDTH_360, L"360 px (Large)");
    AppendMenuW(widthSub, MF_STRING | (g_settings.clockWidth == 450 ? MF_CHECKED : 0), IDM_WIDTH_450, L"450 px (XL)");
    AppendMenuW(styleSub, MF_POPUP, reinterpret_cast<UINT_PTR>(widthSub), L"Clock Width (Ctrl+Scroll)");

    HMENU opacSub = CreatePopupMenu();
    AppendMenuW(opacSub, MF_STRING | (g_settings.opacity == 100 ? MF_CHECKED : 0), IDM_OPAC_100, L"100 (40%)");
    AppendMenuW(opacSub, MF_STRING | (g_settings.opacity == 150 ? MF_CHECKED : 0), IDM_OPAC_150, L"150 (60%)");
    AppendMenuW(opacSub, MF_STRING | (g_settings.opacity == 200 ? MF_CHECKED : 0), IDM_OPAC_200, L"200 (78%)");
    AppendMenuW(opacSub, MF_STRING | (g_settings.opacity == 255 ? MF_CHECKED : 0), IDM_OPAC_255, L"255 (100% Opaque)");
    AppendMenuW(styleSub, MF_POPUP, reinterpret_cast<UINT_PTR>(opacSub), L"Overall Opacity (Shift+Scroll)");

    HMENU shadSub = CreatePopupMenu();
    AppendMenuW(shadSub, MF_STRING | (g_settings.shadowIntensity == 0 ? MF_CHECKED : 0), IDM_SHAD_0, L"0% (Flat)");
    AppendMenuW(shadSub, MF_STRING | (g_settings.shadowIntensity == 50 ? MF_CHECKED : 0), IDM_SHAD_50, L"50% (Soft)");
    AppendMenuW(shadSub, MF_STRING | (g_settings.shadowIntensity == 100 ? MF_CHECKED : 0), IDM_SHAD_100, L"100% (Default)");
    AppendMenuW(shadSub, MF_STRING | (g_settings.shadowIntensity == 135 ? MF_CHECKED : 0), IDM_SHAD_135, L"135% (Deep)");
    AppendMenuW(styleSub, MF_POPUP, reinterpret_cast<UINT_PTR>(shadSub), L"Shadow Intensity");

    HMENU arSub = CreatePopupMenu();
    AppendMenuW(arSub, MF_STRING | (g_settings.aspectRatioPct == 100 ? MF_CHECKED : 0), IDM_AR_100, L"100% (Square)");
    AppendMenuW(arSub, MF_STRING | (g_settings.aspectRatioPct == 150 ? MF_CHECKED : 0), IDM_AR_150, L"150% (Medium)");
    AppendMenuW(arSub, MF_STRING | (g_settings.aspectRatioPct == 192 ? MF_CHECKED : 0), IDM_AR_192, L"192% (Classic Slab)");
    AppendMenuW(arSub, MF_STRING | (g_settings.aspectRatioPct == 220 ? MF_CHECKED : 0), IDM_AR_220, L"220% (Extra Tall)");
    AppendMenuW(styleSub, MF_POPUP, reinterpret_cast<UINT_PTR>(arSub), L"Card Aspect Ratio");

    HMENU crSub = CreatePopupMenu();
    AppendMenuW(crSub, MF_STRING | (g_settings.cornerRadiusPct == 0 ? MF_CHECKED : 0), IDM_CR_0, L"0% (Sharp)");
    AppendMenuW(crSub, MF_STRING | (g_settings.cornerRadiusPct == 6 ? MF_CHECKED : 0), IDM_CR_6, L"6% (Subtle)");
    AppendMenuW(crSub, MF_STRING | (g_settings.cornerRadiusPct == 11 ? MF_CHECKED : 0), IDM_CR_11, L"11% (Classic)");
    AppendMenuW(crSub, MF_STRING | (g_settings.cornerRadiusPct == 25 ? MF_CHECKED : 0), IDM_CR_25, L"25% (Rounded)");
    AppendMenuW(crSub, MF_STRING | (g_settings.cornerRadiusPct == 50 ? MF_CHECKED : 0), IDM_CR_50, L"50% (Pill / Circle)");
    AppendMenuW(styleSub, MF_POPUP, reinterpret_cast<UINT_PTR>(crSub), L"Corner Radius");

    AppendMenuW(styleSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(styleSub, MF_STRING | (g_settings.contrastBezel ? MF_CHECKED : 0), IDM_CONTRAST_BEZEL, L"Dual-Tone Contrast Bezel");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(styleSub), L"Visual Style & Geometry");

    HMENU lowerSub = CreatePopupMenu();
    AppendMenuW(lowerSub, MF_STRING | (g_settings.bottomContent == BottomContent::WaveDate ? MF_CHECKED : 0), IDM_BOTTOM_WAVE_DATE, L"Artistic Waves + Day & Date");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.bottomContent == BottomContent::DateClean ? MF_CHECKED : 0), IDM_BOTTOM_DATE_CLEAN, L"Clean Frosted Day & Date");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.bottomContent == BottomContent::WavesOnly ? MF_CHECKED : 0), IDM_BOTTOM_WAVES_ONLY, L"Sculptural Waves Only");
    AppendMenuW(lowerSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(lowerSub, MF_STRING | (g_settings.weekdayFormat == WeekdayFormat::Full ? MF_CHECKED : 0), IDM_WD_FULL, L"Weekday: Full (TUESDAY)");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.weekdayFormat == WeekdayFormat::Short ? MF_CHECKED : 0), IDM_WD_SHORT, L"Weekday: Short (TUE)");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.weekdayFormat == WeekdayFormat::Hidden ? MF_CHECKED : 0), IDM_WD_HIDDEN, L"Weekday: Hidden");
    AppendMenuW(lowerSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(lowerSub, MF_STRING | (g_settings.monthFormat == MonthFormat::Full ? MF_CHECKED : 0), IDM_MO_FULL, L"Month: Full (DECEMBER)");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.monthFormat == MonthFormat::Short ? MF_CHECKED : 0), IDM_MO_SHORT, L"Month: Short (DEC)");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.monthFormat == MonthFormat::Numeric ? MF_CHECKED : 0), IDM_MO_NUM, L"Month: Numeric (12)");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.monthFormat == MonthFormat::Hidden ? MF_CHECKED : 0), IDM_MO_HIDDEN, L"Month: Hidden");
    AppendMenuW(lowerSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(lowerSub, MF_STRING | (g_settings.yearFormat == YearFormat::Full ? MF_CHECKED : 0), IDM_YR_FULL, L"Year: 4-Digit (2026)");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.yearFormat == YearFormat::Short ? MF_CHECKED : 0), IDM_YR_SHORT, L"Year: 2-Digit (26)");
    AppendMenuW(lowerSub, MF_STRING | (g_settings.yearFormat == YearFormat::Hidden ? MF_CHECKED : 0), IDM_YR_HIDDEN, L"Year: Hidden");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(lowerSub), L"Lower Section & Date");

    HMENU animSub = CreatePopupMenu();
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAnimation == WaveAnimation::Static ? MF_CHECKED : 0),
                IDM_ANIM_STATIC, L"Static (Classic / Low CPU)");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAnimation == WaveAnimation::Ambient ? MF_CHECKED : 0),
                IDM_ANIM_AMBIENT, L"Slow Parallax Ocean Drift");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAnimation == WaveAnimation::Audio ? MF_CHECKED : 0),
                IDM_ANIM_AUDIO, L"Audio-Reactive (Music)");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAnimation == WaveAnimation::Hover ? MF_CHECKED : 0),
                IDM_ANIM_HOVER, L"Cursor Hover Ripple");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAnimation == WaveAnimation::TimeTide ? MF_CHECKED : 0),
                IDM_ANIM_TIME_TIDE, L"Time-Synced Second Tide");
    AppendMenuW(animSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAmplitudePct == 0 ? MF_CHECKED : 0), IDM_WAMP_0, L"Wave Height: 0% (Flat)");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAmplitudePct == 50 ? MF_CHECKED : 0), IDM_WAMP_50, L"Wave Height: 50%");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAmplitudePct == 100 ? MF_CHECKED : 0), IDM_WAMP_100, L"Wave Height: 100% (Default)");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAmplitudePct == 150 ? MF_CHECKED : 0), IDM_WAMP_150, L"Wave Height: 150%");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveAmplitudePct == 200 ? MF_CHECKED : 0), IDM_WAMP_200, L"Wave Height: 200%");
    AppendMenuW(animSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(animSub, MF_STRING | (g_settings.waveSpeedPct == 50 ? MF_CHECKED : 0), IDM_WSPD_50, L"Wave Speed: 50% (Slow)");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveSpeedPct == 100 ? MF_CHECKED : 0), IDM_WSPD_100, L"Wave Speed: 100% (Default)");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveSpeedPct == 150 ? MF_CHECKED : 0), IDM_WSPD_150, L"Wave Speed: 150%");
    AppendMenuW(animSub, MF_STRING | (g_settings.waveSpeedPct == 250 ? MF_CHECKED : 0), IDM_WSPD_250, L"Wave Speed: 250% (Fast)");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(animSub), L"Waves & Animation");

    HMENU palSub = CreatePopupMenu();
    AppendMenuW(palSub, MF_STRING | (g_settings.colorPalette == ColorPalette::Adaptive ? MF_CHECKED : 0),
                IDM_PAL_ADAPTIVE, L"Wallpaper-Adaptive (Auto)");
    AppendMenuW(palSub, MF_STRING | (g_settings.colorPalette == ColorPalette::Monochrome ? MF_CHECKED : 0),
                IDM_PAL_MONOCHROME, L"Classic Monochrome");
    AppendMenuW(palSub, MF_STRING | (g_settings.colorPalette == ColorPalette::NordicSlate ? MF_CHECKED : 0),
                IDM_PAL_NORDIC, L"Nordic Slate");
    AppendMenuW(palSub, MF_STRING | (g_settings.colorPalette == ColorPalette::MatchaSage ? MF_CHECKED : 0),
                IDM_PAL_MATCHA, L"Matcha Sage");
    AppendMenuW(palSub, MF_STRING | (g_settings.colorPalette == ColorPalette::Terracotta ? MF_CHECKED : 0),
                IDM_PAL_TERRACOTTA, L"Warm Terracotta");
    AppendMenuW(palSub, MF_STRING | (g_settings.colorPalette == ColorPalette::ObsidianGold ? MF_CHECKED : 0),
                IDM_PAL_GOLD, L"Obsidian Gold");
    AppendMenuW(palSub, MF_STRING | (g_settings.colorPalette == ColorPalette::Custom ? MF_CHECKED : 0),
                IDM_PAL_CUSTOM, L"Custom Hex Color");
    AppendMenuW(palSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(palSub, MF_STRING | (g_settings.blueWaves ? MF_CHECKED : 0),
                IDM_BLUE_WAVES, L"Blue Waves (Day / Night)");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(palSub), L"Color Palette");

    HMENU contrastSub = CreatePopupMenu();
    AppendMenuW(contrastSub, MF_STRING | (g_settings.theme == ThemeSetting::Auto ? MF_CHECKED : 0),
                IDM_THEME_AUTO, L"Auto (Match Wallpaper)");
    AppendMenuW(contrastSub, MF_STRING | (g_settings.theme == ThemeSetting::Light ? MF_CHECKED : 0),
                IDM_THEME_LIGHT, L"Light Wave");
    AppendMenuW(contrastSub, MF_STRING | (g_settings.theme == ThemeSetting::Dark ? MF_CHECKED : 0),
                IDM_THEME_DARK, L"Dark Wave");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(contrastSub), L"Contrast Theme");

    HMENU txtSub = CreatePopupMenu();
    AppendMenuW(txtSub, MF_STRING | (g_settings.textColorMode == TextColorMode::Auto ? MF_CHECKED : 0),
                IDM_TEXT_AUTO, L"Color: Auto High-Contrast");
    AppendMenuW(txtSub, MF_STRING | (g_settings.textColorMode == TextColorMode::Palette ? MF_CHECKED : 0),
                IDM_TEXT_PALETTE, L"Color: Match Active Palette");
    AppendMenuW(txtSub, MF_STRING | (g_settings.textColorMode == TextColorMode::Custom ? MF_CHECKED : 0),
                IDM_TEXT_CUSTOM, L"Color: Custom Hex");
    AppendMenuW(txtSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(txtSub, MF_STRING | (g_settings.textStyleEffect == TextStyleEffect::Classic ? MF_CHECKED : 0),
                IDM_TSTYLE_CLASSIC, L"Date Style: Classic Solid");
    AppendMenuW(txtSub, MF_STRING | (g_settings.textStyleEffect == TextStyleEffect::Gradient ? MF_CHECKED : 0),
                IDM_TSTYLE_GRADIENT, L"Date Style: Gradient Fill");
    AppendMenuW(txtSub, MF_STRING | (g_settings.textStyleEffect == TextStyleEffect::Neon ? MF_CHECKED : 0),
                IDM_TSTYLE_NEON, L"Date Style: Luminous Neon Glow");
    AppendMenuW(txtSub, MF_STRING | (g_settings.textStyleEffect == TextStyleEffect::Extruded ? MF_CHECKED : 0),
                IDM_TSTYLE_EXTRUDED, L"Date Style: 3D Extruded Block");
    AppendMenuW(txtSub, MF_STRING | (g_settings.textStyleEffect == TextStyleEffect::Engraved ? MF_CHECKED : 0),
                IDM_TSTYLE_ENGRAVED, L"Date Style: Letterpress / Engraved");
    AppendMenuW(txtSub, MF_STRING | (g_settings.textStyleEffect == TextStyleEffect::Frosted ? MF_CHECKED : 0),
                IDM_TSTYLE_FROSTED, L"Date Style: Frosted Glass Letters");
    AppendMenuW(txtSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(txtSub, MF_STRING | (g_settings.clockTextStyleEffect == TextStyleEffect::Classic ? MF_CHECKED : 0),
                IDM_CSTYLE_CLASSIC, L"Clock Style: Classic Solid");
    AppendMenuW(txtSub, MF_STRING | (g_settings.clockTextStyleEffect == TextStyleEffect::Gradient ? MF_CHECKED : 0),
                IDM_CSTYLE_GRADIENT, L"Clock Style: Gradient Fill");
    AppendMenuW(txtSub, MF_STRING | (g_settings.clockTextStyleEffect == TextStyleEffect::Neon ? MF_CHECKED : 0),
                IDM_CSTYLE_NEON, L"Clock Style: Luminous Neon Glow");
    AppendMenuW(txtSub, MF_STRING | (g_settings.clockTextStyleEffect == TextStyleEffect::Extruded ? MF_CHECKED : 0),
                IDM_CSTYLE_EXTRUDED, L"Clock Style: 3D Extruded Block");
    AppendMenuW(txtSub, MF_STRING | (g_settings.clockTextStyleEffect == TextStyleEffect::Engraved ? MF_CHECKED : 0),
                IDM_CSTYLE_ENGRAVED, L"Clock Style: Letterpress / Engraved");
    AppendMenuW(txtSub, MF_STRING | (g_settings.clockTextStyleEffect == TextStyleEffect::Frosted ? MF_CHECKED : 0),
                IDM_CSTYLE_FROSTED, L"Clock Style: Frosted Glass Letters");
    AppendMenuW(txtSub, MF_SEPARATOR, 0, nullptr);
    HMENU topacSub = CreatePopupMenu();
    AppendMenuW(topacSub, MF_STRING | (g_settings.textOpacity == 0 ? MF_CHECKED : 0), IDM_TOPAC_0, L"0% (Hollow Outline Only)");
    AppendMenuW(topacSub, MF_STRING | (g_settings.textOpacity == 35 ? MF_CHECKED : 0), IDM_TOPAC_35, L"35%");
    AppendMenuW(topacSub, MF_STRING | (g_settings.textOpacity == 70 ? MF_CHECKED : 0), IDM_TOPAC_70, L"70%");
    AppendMenuW(topacSub, MF_STRING | (g_settings.textOpacity == 100 ? MF_CHECKED : 0), IDM_TOPAC_100, L"100% (Solid)");
    AppendMenuW(txtSub, MF_POPUP, reinterpret_cast<UINT_PTR>(topacSub), L"Text Fill Opacity");

    HMENU tbrdSub = CreatePopupMenu();
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderWidth == 0 ? MF_CHECKED : 0), IDM_TBRD_0, L"0 px (None)");
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderWidth == 1 ? MF_CHECKED : 0), IDM_TBRD_1, L"1 px (Thin)");
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderWidth == 2 ? MF_CHECKED : 0), IDM_TBRD_2, L"2 px");
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderWidth == 3 ? MF_CHECKED : 0), IDM_TBRD_3, L"3 px");
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderWidth == 4 ? MF_CHECKED : 0), IDM_TBRD_4, L"4 px (Bold Outline)");
    AppendMenuW(tbrdSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderColorMode == TextColorMode::Auto ? MF_CHECKED : 0), IDM_TBRDC_AUTO, L"Border Color: Auto");
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderColorMode == TextColorMode::Palette ? MF_CHECKED : 0), IDM_TBRDC_PAL, L"Border Color: Palette");
    AppendMenuW(tbrdSub, MF_STRING | (g_settings.textBorderColorMode == TextColorMode::Custom ? MF_CHECKED : 0), IDM_TBRDC_CUST, L"Border Color: Custom Hex");
    AppendMenuW(txtSub, MF_POPUP, reinterpret_cast<UINT_PTR>(tbrdSub), L"Text Border / Outline");

    HMENU fontSub = CreatePopupMenu();
    AppendMenuW(fontSub, MF_STRING | (g_settings.fontFamily == L"Segoe UI" ? MF_CHECKED : 0), IDM_FONT_SEGOE, L"Segoe UI");
    AppendMenuW(fontSub, MF_STRING | (g_settings.fontFamily == L"Segoe UI Variable Display" ? MF_CHECKED : 0), IDM_FONT_VAR, L"Segoe UI Variable Display");
    AppendMenuW(fontSub, MF_STRING | (g_settings.fontFamily == L"Calibri" ? MF_CHECKED : 0), IDM_FONT_CALIBRI, L"Calibri");
    AppendMenuW(fontSub, MF_STRING | (g_settings.fontFamily == L"Consolas" ? MF_CHECKED : 0), IDM_FONT_CONSOLAS, L"Consolas");
    AppendMenuW(fontSub, MF_STRING | (g_settings.fontFamily == L"Georgia" ? MF_CHECKED : 0), IDM_FONT_GEORGIA, L"Georgia");
    AppendMenuW(fontSub, MF_STRING | (g_settings.fontFamily == L"Impact" ? MF_CHECKED : 0), IDM_FONT_IMPACT, L"Impact");
    AppendMenuW(fontSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(fontSub, MF_STRING | ((g_settings.fontStyle & FontStyleBold) ? MF_CHECKED : 0), IDM_FWEIGHT_BOLD, L"Weight: Bold");
    AppendMenuW(fontSub, MF_STRING | (!(g_settings.fontStyle & FontStyleBold) ? MF_CHECKED : 0), IDM_FWEIGHT_REG, L"Weight: Regular");
    AppendMenuW(fontSub, MF_STRING | (g_settings.fontItalic ? MF_CHECKED : 0), IDM_FONT_ITALIC, L"Italic Font");
    AppendMenuW(fontSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(fontSub, MF_STRING | (g_settings.textCase == TextCaseMode::Upper ? MF_CHECKED : 0), IDM_TCASE_UPPER, L"Case: UPPERCASE");
    AppendMenuW(fontSub, MF_STRING | (g_settings.textCase == TextCaseMode::Title ? MF_CHECKED : 0), IDM_TCASE_TITLE, L"Case: Title Case");
    AppendMenuW(fontSub, MF_STRING | (g_settings.textCase == TextCaseMode::Lower ? MF_CHECKED : 0), IDM_TCASE_LOWER, L"Case: lowercase");
    AppendMenuW(fontSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(fontSub, MF_STRING | (g_settings.textScale == 75 ? MF_CHECKED : 0), IDM_TSCALE_75, L"Text Scale: 75%");
    AppendMenuW(fontSub, MF_STRING | (g_settings.textScale == 90 ? MF_CHECKED : 0), IDM_TSCALE_90, L"Text Scale: 90%");
    AppendMenuW(fontSub, MF_STRING | (g_settings.textScale == 100 ? MF_CHECKED : 0), IDM_TSCALE_100, L"Text Scale: 100%");
    AppendMenuW(fontSub, MF_STRING | (g_settings.textScale == 115 ? MF_CHECKED : 0), IDM_TSCALE_115, L"Text Scale: 115%");
    AppendMenuW(fontSub, MF_STRING | (g_settings.textScale == 130 ? MF_CHECKED : 0), IDM_TSCALE_130, L"Text Scale: 130%");
    AppendMenuW(txtSub, MF_POPUP, reinterpret_cast<UINT_PTR>(fontSub), L"Font, Case & Scale");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(txtSub), L"Text Style & Color");

    HMENU secSub = CreatePopupMenu();
    AppendMenuW(secSub, MF_STRING | (g_settings.secondHand == SecondHandMode::Off ? MF_CHECKED : 0),
                IDM_SEC_OFF, L"Off");
    AppendMenuW(secSub, MF_STRING | (g_settings.secondHand == SecondHandMode::Tick ? MF_CHECKED : 0),
                IDM_SEC_TICK, L"Ticking");
    AppendMenuW(secSub, MF_STRING | (g_settings.secondHand == SecondHandMode::Sweep ? MF_CHECKED : 0),
                IDM_SEC_SWEEP, L"Smooth Sweep");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(secSub), L"Second Hand");

    HMENU propSub = CreatePopupMenu();
    AppendMenuW(propSub, MF_STRING | (g_settings.propSailboat ? MF_CHECKED : 0), IDM_PROP_SAILBOAT, L"Water: Sailboat");
    AppendMenuW(propSub, MF_STRING | (g_settings.propCruise ? MF_CHECKED : 0), IDM_PROP_CRUISE, L"Water: Cruise Ship");
    AppendMenuW(propSub, MF_STRING | (g_settings.propPaperBoat ? MF_CHECKED : 0), IDM_PROP_PAPERBOAT, L"Water: Paper Boat");
    AppendMenuW(propSub, MF_STRING | (g_settings.propSurfer ? MF_CHECKED : 0), IDM_PROP_SURFER, L"Water: Surfer");
    AppendMenuW(propSub, MF_STRING | (g_settings.propBottle ? MF_CHECKED : 0), IDM_PROP_BOTTLE, L"Water: Drift Message Bottle");
    AppendMenuW(propSub, MF_STRING | (g_settings.propFish ? MF_CHECKED : 0), IDM_PROP_FISH, L"Water: Jumping Fish");
    AppendMenuW(propSub, MF_STRING | (g_settings.propPirateShip ? MF_CHECKED : 0), IDM_PROP_PIRATE, L"Water: Pirate Ship");
    AppendMenuW(propSub, MF_STRING | (g_settings.propWhale ? MF_CHECKED : 0), IDM_PROP_WHALE, L"Water: Whale");
    AppendMenuW(propSub, MF_STRING | (g_settings.propSubmarine ? MF_CHECKED : 0), IDM_PROP_SUBMARINE, L"Water: Submarine");
    AppendMenuW(propSub, MF_STRING | (g_settings.propBuoy ? MF_CHECKED : 0), IDM_PROP_BUOY, L"Water: Buoy");
    AppendMenuW(propSub, MF_STRING | (g_settings.propDuck ? MF_CHECKED : 0), IDM_PROP_DUCK, L"Water: Rubber Duck");
    AppendMenuW(propSub, MF_STRING | (g_settings.propSwimmer ? MF_CHECKED : 0), IDM_PROP_SWIMMER, L"Water: Swimmer");
    AppendMenuW(propSub, MF_STRING | (g_settings.propSeagull ? MF_CHECKED : 0), IDM_PROP_SEAGULL, L"Wave/Sky: Flying Seagull");
    AppendMenuW(propSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(propSub, MF_STRING | (g_settings.propLighthouse ? MF_CHECKED : 0), IDM_PROP_LIGHTHOUSE, L"Shoreline: Coastal Lighthouse");
    HMENU shore1Sub = CreatePopupMenu();
    AppendMenuW(shore1Sub, MF_STRING | (g_settings.shorelineProp1 == ShorelineProp1::Off ? MF_CHECKED : 0), IDM_SHORE1_OFF, L"Off");
    AppendMenuW(shore1Sub, MF_STRING | (g_settings.shorelineProp1 == ShorelineProp1::Beach ? MF_CHECKED : 0), IDM_SHORE1_BEACH, L"Animated Beach & People");
    AppendMenuW(propSub, MF_POPUP, reinterpret_cast<UINT_PTR>(shore1Sub), L"Shoreline Prop 1");
    HMENU shore2Sub = CreatePopupMenu();
    AppendMenuW(shore2Sub, MF_STRING | (g_settings.shorelineProp2 == ShorelineProp2::Off ? MF_CHECKED : 0), IDM_SHORE2_OFF, L"Off");
    AppendMenuW(shore2Sub, MF_STRING | (g_settings.shorelineProp2 == ShorelineProp2::City ? MF_CHECKED : 0), IDM_SHORE2_CITY, L"Animated City Skyline");
    AppendMenuW(shore2Sub, MF_STRING | (g_settings.shorelineProp2 == ShorelineProp2::Bridge ? MF_CHECKED : 0), IDM_SHORE2_BRIDGE, L"Animated Twin-Tower Bridge");
    AppendMenuW(shore2Sub, MF_STRING | (g_settings.shorelineProp2 == ShorelineProp2::Forest ? MF_CHECKED : 0), IDM_SHORE2_FOREST, L"Animated Coastal Forest");
    AppendMenuW(propSub, MF_POPUP, reinterpret_cast<UINT_PTR>(shore2Sub), L"Shoreline Prop 2");
    AppendMenuW(propSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(propSub, MF_STRING | (g_settings.propKite ? MF_CHECKED : 0), IDM_PROP_KITE, L"Sky: Kite");
    AppendMenuW(propSub, MF_STRING | (g_settings.propBirds ? MF_CHECKED : 0), IDM_PROP_BIRDS, L"Sky: Flock of Birds");
    AppendMenuW(propSub, MF_STRING | (g_settings.propPlane ? MF_CHECKED : 0), IDM_PROP_PLANE, L"Sky: Propeller Airplane");
    AppendMenuW(propSub, MF_STRING | (g_settings.propBalloon ? MF_CHECKED : 0), IDM_PROP_BALLOON, L"Sky: Hot Air Balloon");
    AppendMenuW(propSub, MF_STRING | (g_settings.propClouds ? MF_CHECKED : 0), IDM_PROP_CLOUDS, L"Sky: Drifting Clouds");
    AppendMenuW(propSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(propSub, MF_STRING | (g_settings.skyAtmosphere == SkyAtmosphere::Off ? MF_CHECKED : 0), IDM_ATMOS_OFF, L"Sky Atmosphere: Off");
    AppendMenuW(propSub, MF_STRING | (g_settings.skyAtmosphere == SkyAtmosphere::Auto ? MF_CHECKED : 0), IDM_ATMOS_AUTO, L"Sky Atmosphere: Auto (Day/Night)");
    AppendMenuW(propSub, MF_STRING | (g_settings.skyAtmosphere == SkyAtmosphere::Day ? MF_CHECKED : 0), IDM_ATMOS_DAY, L"Sky Atmosphere: Always Day (Sun)");
    AppendMenuW(propSub, MF_STRING | (g_settings.skyAtmosphere == SkyAtmosphere::Night ? MF_CHECKED : 0), IDM_ATMOS_NIGHT, L"Sky Atmosphere: Always Night (Moon & Stars)");
    AppendMenuW(propSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(propSub, MF_STRING | (g_settings.interactiveProps ? MF_CHECKED : 0), IDM_INTERACTIVE_PROPS, L"Interactive Props (Click & Hover)");
    AppendMenuW(propSub, MF_STRING | (g_settings.propsOverText ? MF_CHECKED : 0), IDM_PROPS_OVER_TEXT, L"Show Props Over Clock & Texts");
    AppendMenuW(propSub, MF_STRING | (g_settings.propsAvoidClock ? MF_CHECKED : 0), IDM_PROPS_AVOID_CLOCK, L"Keep Clock Face Clear of Props");
    AppendMenuW(propSub, MF_STRING | (g_settings.shorelineInCleanDate ? MF_CHECKED : 0), IDM_SHORELINE_CLEANDATE, L"Keep Shoreline Props in Clean Date Mode");
    AppendMenuW(propSub, MF_STRING | (g_settings.propWaveOcclusion ? MF_CHECKED : 0), IDM_PROP_OCCLUSION, L"Water Prop Wave Occlusion");
    AppendMenuW(propSub, MF_STRING | (g_settings.propFlipWater ? MF_CHECKED : 0), IDM_PROP_FLIP_WATER, L"Flip Water Props Direction");
    AppendMenuW(propSub, MF_STRING | (g_settings.propFlipSky ? MF_CHECKED : 0), IDM_PROP_FLIP_SKY, L"Flip Sky Props Direction");
    AppendMenuW(propSub, MF_STRING | (g_settings.propWaterReflections ? MF_CHECKED : 0), IDM_PROP_REFLECTIONS, L"Shoreline Reflections on Wave 1");
    AppendMenuW(propSub, MF_STRING | (g_settings.propSunMoonReflections ? MF_CHECKED : 0), IDM_PROP_SUNMOON_REF, L"Sun/Moon Reflection on Wave 2");
    HMENU weatherSub = CreatePopupMenu();
    AppendMenuW(weatherSub, MF_STRING | (g_settings.weatherMode == WeatherMode::Off ? MF_CHECKED : 0), IDM_WEATHER_OFF, L"Weather: Off");
    AppendMenuW(weatherSub, MF_STRING | (g_settings.weatherMode == WeatherMode::Sunny ? MF_CHECKED : 0), IDM_WEATHER_SUNNY, L"Weather: Sunny / Moonlit");
    AppendMenuW(weatherSub, MF_STRING | (g_settings.weatherMode == WeatherMode::Rain ? MF_CHECKED : 0), IDM_WEATHER_RAIN, L"Weather: Rain");
    AppendMenuW(weatherSub, MF_STRING | (g_settings.weatherMode == WeatherMode::Snow ? MF_CHECKED : 0), IDM_WEATHER_SNOW, L"Weather: Snow");
    AppendMenuW(weatherSub, MF_STRING | (g_settings.weatherMode == WeatherMode::Storm ? MF_CHECKED : 0), IDM_WEATHER_STORM, L"Weather: Storm (Rain + Lightning)");
    AppendMenuW(weatherSub, MF_STRING | (g_settings.weatherMode == WeatherMode::Random ? MF_CHECKED : 0), IDM_WEATHER_RANDOM, L"Weather: Random (Auto Cycle)");
    AppendMenuW(weatherSub, MF_SEPARATOR, 0, nullptr);
    UINT rndFlag = (g_settings.weatherMode == WeatherMode::Random) ? 0 : MF_GRAYED;
    AppendMenuW(weatherSub, MF_STRING | rndFlag | (g_settings.weatherDurationSec == 10 ? MF_CHECKED : 0), IDM_WDUR_10, L"Random Mode Duration: 10s");
    AppendMenuW(weatherSub, MF_STRING | rndFlag | (g_settings.weatherDurationSec == 30 ? MF_CHECKED : 0), IDM_WDUR_30, L"Random Mode Duration: 30s");
    AppendMenuW(weatherSub, MF_STRING | rndFlag | (g_settings.weatherDurationSec == 60 ? MF_CHECKED : 0), IDM_WDUR_60, L"Random Mode Duration: 1 min (60s)");
    AppendMenuW(weatherSub, MF_STRING | rndFlag | (g_settings.weatherDurationSec == 300 ? MF_CHECKED : 0), IDM_WDUR_300, L"Random Mode Duration: 5 min (300s)");
    AppendMenuW(weatherSub, MF_STRING | rndFlag | (g_settings.weatherDurationSec == 1800 ? MF_CHECKED : 0), IDM_WDUR_1800, L"Random Mode Duration: 30 min (1800s)");
    AppendMenuW(weatherSub, MF_STRING | rndFlag | (g_settings.weatherRandomTime ? MF_CHECKED : 0), IDM_WEATHER_RND_TIME, L"Randomize Duration (10s - 3600s, Random Mode Only)");
    AppendMenuW(weatherSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(weatherSub, MF_STRING | (g_settings.weatherAffectsProps ? MF_CHECKED : 0), IDM_WEATHER_AFFECTS, L"Weather Interacts with Props");
    AppendMenuW(propSub, MF_POPUP, reinterpret_cast<UINT_PTR>(weatherSub), L"Atmospheric Weather");
    HMENU dirSub = CreatePopupMenu();
    {
        const wchar_t* dirLabels[16] = {
            L"Sailboat", L"Cruise Ship", L"Paper Boat", L"Surfer",
            L"Message Bottle", L"Jumping Fish", L"Pirate Ship", L"Whale",
            L"Submarine", L"Rubber Duck", L"Swimmer", L"Seagull",
            L"Birds Flock", L"Airplane", L"Hot Air Balloon", L"Clouds"
        };
        const wchar_t* dirState[3] = { L"Auto", L"L -> R", L"R -> L" };
        for (int i = 0; i < 16; ++i) {
            wchar_t itemTxt[64];
            int d = ClampInt(g_settings.propDir[i], 0, 2);
            swprintf_s(itemTxt, L"%s: %s", dirLabels[i], dirState[d]);
            AppendMenuW(dirSub, MF_STRING | (d != 0 ? MF_CHECKED : 0), IDM_DIR_BASE + i, itemTxt);
        }
    }
    AppendMenuW(propSub, MF_POPUP, reinterpret_cast<UINT_PTR>(dirSub), L"Individual Prop Directions (Click to Cycle)");
    HMENU layerOpacSub = CreatePopupMenu();
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.skyPropOpacityPct <= 55 ? MF_CHECKED : 0), IDM_SKYOPAC_50, L"Sky Props: 50%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.skyPropOpacityPct > 55 && g_settings.skyPropOpacityPct <= 85 ? MF_CHECKED : 0), IDM_SKYOPAC_75, L"Sky Props: 75%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.skyPropOpacityPct > 85 ? MF_CHECKED : 0), IDM_SKYOPAC_100, L"Sky Props: 100%");
    AppendMenuW(layerOpacSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.skyAtmosOpacityPct <= 55 ? MF_CHECKED : 0), IDM_ATMOSOPAC_50, L"Sky Atmosphere (Sun/Moon): 50%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.skyAtmosOpacityPct > 55 && g_settings.skyAtmosOpacityPct <= 85 ? MF_CHECKED : 0), IDM_ATMOSOPAC_75, L"Sky Atmosphere (Sun/Moon): 75%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.skyAtmosOpacityPct > 85 ? MF_CHECKED : 0), IDM_ATMOSOPAC_100, L"Sky Atmosphere (Sun/Moon): 100%");
    AppendMenuW(layerOpacSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.shorePropOpacityPct <= 55 ? MF_CHECKED : 0), IDM_SHOREOPAC_50, L"Shoreline Props: 50%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.shorePropOpacityPct > 55 && g_settings.shorePropOpacityPct <= 85 ? MF_CHECKED : 0), IDM_SHOREOPAC_75, L"Shoreline Props: 75%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.shorePropOpacityPct > 85 ? MF_CHECKED : 0), IDM_SHOREOPAC_100, L"Shoreline Props: 100%");
    AppendMenuW(layerOpacSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.waterPropOpacityPct <= 55 ? MF_CHECKED : 0), IDM_WATEROPAC_50, L"Water Props: 50%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.waterPropOpacityPct > 55 && g_settings.waterPropOpacityPct <= 85 ? MF_CHECKED : 0), IDM_WATEROPAC_75, L"Water Props: 75%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.waterPropOpacityPct > 85 ? MF_CHECKED : 0), IDM_WATEROPAC_100, L"Water Props: 100%");
    AppendMenuW(layerOpacSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.weatherOpacityPct <= 55 ? MF_CHECKED : 0), IDM_WTHOPAC_50, L"Weather: 50%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.weatherOpacityPct > 55 && g_settings.weatherOpacityPct <= 85 ? MF_CHECKED : 0), IDM_WTHOPAC_75, L"Weather: 75%");
    AppendMenuW(layerOpacSub, MF_STRING | (g_settings.weatherOpacityPct > 85 ? MF_CHECKED : 0), IDM_WTHOPAC_100, L"Weather: 100%");
    AppendMenuW(propSub, MF_POPUP, reinterpret_cast<UINT_PTR>(layerOpacSub), L"Layer Opacities (Props / Weather)");
    AppendMenuW(propSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(propSub, MF_STRING | (!g_settings.propLighthouseLeft ? MF_CHECKED : 0), IDM_LH_RIGHT, L"Lighthouse Cliff: Right");
    AppendMenuW(propSub, MF_STRING | (g_settings.propLighthouseLeft ? MF_CHECKED : 0), IDM_LH_LEFT, L"Lighthouse Cliff: Left");
    AppendMenuW(propSub, MF_SEPARATOR, 0, nullptr);

    HMENU pOptSub = CreatePopupMenu();
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propScalePct == 70 ? MF_CHECKED : 0), IDM_PSCALE_70, L"Size: 70%");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propScalePct == 100 ? MF_CHECKED : 0), IDM_PSCALE_100, L"Size: 100%");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propScalePct == 130 ? MF_CHECKED : 0), IDM_PSCALE_130, L"Size: 130%");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propScalePct == 160 ? MF_CHECKED : 0), IDM_PSCALE_160, L"Size: 160%");
    AppendMenuW(pOptSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propSpeedPct == 50 ? MF_CHECKED : 0), IDM_PSPD_50, L"Speed: 50%");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propSpeedPct == 100 ? MF_CHECKED : 0), IDM_PSPD_100, L"Speed: 100%");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propSpeedPct == 150 ? MF_CHECKED : 0), IDM_PSPD_150, L"Speed: 150%");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propSpeedPct == 200 ? MF_CHECKED : 0), IDM_PSPD_200, L"Speed: 200%");
    AppendMenuW(pOptSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propWaterCount == 1 ? MF_CHECKED : 0), IDM_PWCNT_1, L"Water Props Repeat: 1x");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propWaterCount == 2 ? MF_CHECKED : 0), IDM_PWCNT_2, L"Water Props Repeat: 2x");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propWaterCount == 3 ? MF_CHECKED : 0), IDM_PWCNT_3, L"Water Props Repeat: 3x");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propFishCount == 1 ? MF_CHECKED : 0), IDM_PFCNT_1, L"Fish School: 1");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propFishCount == 2 ? MF_CHECKED : 0), IDM_PFCNT_2, L"Fish School: 2");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propFishCount == 4 ? MF_CHECKED : 0), IDM_PFCNT_4, L"Fish School: 4");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propBirdsCount == 1 ? MF_CHECKED : 0), IDM_PBCNT_1, L"Birds Flock: 1");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propBirdsCount == 3 ? MF_CHECKED : 0), IDM_PBCNT_3, L"Birds Flock: 3");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propBirdsCount == 6 ? MF_CHECKED : 0), IDM_PBCNT_6, L"Birds Flock: 6");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propCloudsCount == 1 ? MF_CHECKED : 0), IDM_PCCNT_1, L"Clouds Count: 1");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propCloudsCount == 2 ? MF_CHECKED : 0), IDM_PCCNT_2, L"Clouds Count: 2");
    AppendMenuW(pOptSub, MF_STRING | (g_settings.propCloudsCount == 4 ? MF_CHECKED : 0), IDM_PCCNT_4, L"Clouds Count: 4");
    AppendMenuW(propSub, MF_POPUP, reinterpret_cast<UINT_PTR>(pOptSub), L"Prop Size, Speed & Counts");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(propSub), L"Cartoon Props");

    HMENU monSub = CreatePopupMenu();
    AppendMenuW(monSub, MF_STRING | (g_settings.monitorMode == MonitorMode::Primary ? MF_CHECKED : 0), IDM_MON_PRIMARY, L"Primary Monitor Only");
    AppendMenuW(monSub, MF_STRING | (g_settings.monitorMode == MonitorMode::All ? MF_CHECKED : 0), IDM_MON_ALL, L"All Monitors");
    AppendMenuW(monSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(monSub, MF_STRING | (g_settings.monitorMode == MonitorMode::Specific && g_settings.monitorNumber == 1 ? MF_CHECKED : 0), IDM_MON_SPEC_1, L"Monitor 1");
    AppendMenuW(monSub, MF_STRING | (g_settings.monitorMode == MonitorMode::Specific && g_settings.monitorNumber == 2 ? MF_CHECKED : 0), IDM_MON_SPEC_2, L"Monitor 2");
    AppendMenuW(monSub, MF_STRING | (g_settings.monitorMode == MonitorMode::Specific && g_settings.monitorNumber == 3 ? MF_CHECKED : 0), IDM_MON_SPEC_3, L"Monitor 3");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(monSub), L"Monitor Placement");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (g_settings.pauseInFullscreen ? MF_CHECKED : 0),
                IDM_PAUSE_FULLSCREEN, L"Pause Animations in Fullscreen");
    AppendMenuW(menu, MF_STRING | (g_settings.lockPosition ? MF_CHECKED : 0),
                IDM_LOCK_POS, L"Lock Position");
    AppendMenuW(menu, MF_STRING | (g_settings.clickThrough ? MF_CHECKED : 0),
                IDM_CLICK_THROUGH, L"Click-Through Ghost Mode");
    AppendMenuW(menu, MF_STRING | (g_settings.pinToDesktop ? MF_CHECKED : 0),
                IDM_PIN_DESKTOP, L"Pin to Desktop");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_RESET_OVERRIDES, L"Reset Quick Overrides to Settings");

    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, nullptr);
    DestroyMenu(menu);

    if (cmd >= IDM_DIR_BASE && cmd < IDM_DIR_BASE + 16) {
        int idx = static_cast<int>(cmd - IDM_DIR_BASE);
        g_settings.propDir[idx] = (g_settings.propDir[idx] + 1) % 3;
        wchar_t ovk[32];
        swprintf_s(ovk, L"ov_propDir%d", idx);
        SaveIntOverride(ovk, g_settings.propDir[idx]);
        RenderAllClocks();
        return;
    }

    switch (cmd) {
        case IDM_CLOCK_ANALOG:
            g_settings.mainClock = MainClockMode::Analog;
            SaveIntOverride(L"ov_mainClock", 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_CLOCK_DIGITAL:
            g_settings.mainClock = MainClockMode::Digital;
            SaveIntOverride(L"ov_mainClock", 1);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_CLOCK_FLIP:
            g_settings.mainClock = MainClockMode::Flip;
            SaveIntOverride(L"ov_mainClock", 2);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_CLOCK_ORBITAL:
            g_settings.mainClock = MainClockMode::Orbital;
            SaveIntOverride(L"ov_mainClock", 3);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_CLOCK_DOTMATRIX:
            g_settings.mainClock = MainClockMode::DotMatrix;
            SaveIntOverride(L"ov_mainClock", 4);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_CLOCK_ROMAN:
            g_settings.mainClock = MainClockMode::Roman;
            SaveIntOverride(L"ov_mainClock", 5);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_CLOCK_WORD:
            g_settings.mainClock = MainClockMode::Word;
            SaveIntOverride(L"ov_mainClock", 6);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_CLOCK_HORIZON:
            g_settings.mainClock = MainClockMode::Horizon;
            SaveIntOverride(L"ov_mainClock", 7);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_TIME_24H:
            g_settings.timeFormat24 = !g_settings.timeFormat24;
            SaveIntOverride(L"ov_timeFormat24", g_settings.timeFormat24 ? 1 : 0);
            RenderAllClocks();
            break;
        case IDM_STYLE_ACRYLIC:
            g_settings.styleMode = StyleMode::Acrylic;
            SaveIntOverride(L"ov_styleMode", 0);
            RenderAllClocks();
            break;
        case IDM_STYLE_TRANSLUCENT:
            g_settings.styleMode = StyleMode::TranslucentDial;
            SaveIntOverride(L"ov_styleMode", 1);
            RenderAllClocks();
            break;
        case IDM_STYLE_SOLID:
            g_settings.styleMode = StyleMode::Solid;
            SaveIntOverride(L"ov_styleMode", 2);
            RenderAllClocks();
            break;
        case IDM_BOTTOM_WAVE_DATE:
            g_settings.bottomContent = BottomContent::WaveDate;
            SaveIntOverride(L"ov_bottomContent", 0);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_BOTTOM_DATE_CLEAN:
            g_settings.bottomContent = BottomContent::DateClean;
            SaveIntOverride(L"ov_bottomContent", 1);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_BOTTOM_WAVES_ONLY:
            g_settings.bottomContent = BottomContent::WavesOnly;
            SaveIntOverride(L"ov_bottomContent", 2);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_ANIM_STATIC:
            g_settings.waveAnimation = WaveAnimation::Static;
            SaveIntOverride(L"ov_waveAnimation", 0);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_ANIM_AMBIENT:
            g_settings.waveAnimation = WaveAnimation::Ambient;
            SaveIntOverride(L"ov_waveAnimation", 1);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_ANIM_AUDIO:
            g_settings.waveAnimation = WaveAnimation::Audio;
            SaveIntOverride(L"ov_waveAnimation", 2);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_ANIM_HOVER:
            g_settings.waveAnimation = WaveAnimation::Hover;
            SaveIntOverride(L"ov_waveAnimation", 3);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_ANIM_TIME_TIDE:
            g_settings.waveAnimation = WaveAnimation::TimeTide;
            SaveIntOverride(L"ov_waveAnimation", 4);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_THEME_AUTO:
            g_settings.theme = ThemeSetting::Auto;
            SaveIntOverride(L"ov_theme", 0);
            RenderAllClocks();
            break;
        case IDM_THEME_LIGHT:
            g_settings.theme = ThemeSetting::Light;
            SaveIntOverride(L"ov_theme", 1);
            RenderAllClocks();
            break;
        case IDM_THEME_DARK:
            g_settings.theme = ThemeSetting::Dark;
            SaveIntOverride(L"ov_theme", 2);
            RenderAllClocks();
            break;
        case IDM_PAL_ADAPTIVE:
            g_settings.colorPalette = ColorPalette::Adaptive;
            SaveIntOverride(L"ov_colorPalette", 0);
            RenderAllClocks();
            break;
        case IDM_PAL_MONOCHROME:
            g_settings.colorPalette = ColorPalette::Monochrome;
            SaveIntOverride(L"ov_colorPalette", 1);
            RenderAllClocks();
            break;
        case IDM_PAL_NORDIC:
            g_settings.colorPalette = ColorPalette::NordicSlate;
            SaveIntOverride(L"ov_colorPalette", 2);
            RenderAllClocks();
            break;
        case IDM_PAL_MATCHA:
            g_settings.colorPalette = ColorPalette::MatchaSage;
            SaveIntOverride(L"ov_colorPalette", 3);
            RenderAllClocks();
            break;
        case IDM_PAL_TERRACOTTA:
            g_settings.colorPalette = ColorPalette::Terracotta;
            SaveIntOverride(L"ov_colorPalette", 4);
            RenderAllClocks();
            break;
        case IDM_PAL_GOLD:
            g_settings.colorPalette = ColorPalette::ObsidianGold;
            SaveIntOverride(L"ov_colorPalette", 5);
            RenderAllClocks();
            break;
        case IDM_PAL_CUSTOM:
            g_settings.colorPalette = ColorPalette::Custom;
            SaveIntOverride(L"ov_colorPalette", 6);
            RenderAllClocks();
            break;
        case IDM_CONTRAST_BEZEL:
            g_settings.contrastBezel = !g_settings.contrastBezel;
            SaveIntOverride(L"ov_contrastBezel", g_settings.contrastBezel ? 1 : 0);
            RenderAllClocks();
            break;
        case IDM_TEXT_AUTO:
            g_settings.textColorMode = TextColorMode::Auto;
            SaveIntOverride(L"ov_textColorMode", 0);
            RenderAllClocks();
            break;
        case IDM_TEXT_PALETTE:
            g_settings.textColorMode = TextColorMode::Palette;
            SaveIntOverride(L"ov_textColorMode", 1);
            RenderAllClocks();
            break;
        case IDM_TEXT_CUSTOM:
            g_settings.textColorMode = TextColorMode::Custom;
            SaveIntOverride(L"ov_textColorMode", 2);
            RenderAllClocks();
            break;
        case IDM_TSTYLE_CLASSIC:
            g_settings.textStyleEffect = TextStyleEffect::Classic;
            SaveIntOverride(L"ov_textStyleEffect", 0);
            RenderAllClocks(); break;
        case IDM_TSTYLE_GRADIENT:
            g_settings.textStyleEffect = TextStyleEffect::Gradient;
            SaveIntOverride(L"ov_textStyleEffect", 1);
            RenderAllClocks(); break;
        case IDM_TSTYLE_NEON:
            g_settings.textStyleEffect = TextStyleEffect::Neon;
            SaveIntOverride(L"ov_textStyleEffect", 2);
            RenderAllClocks(); break;
        case IDM_TSTYLE_EXTRUDED:
            g_settings.textStyleEffect = TextStyleEffect::Extruded;
            SaveIntOverride(L"ov_textStyleEffect", 3);
            RenderAllClocks(); break;
        case IDM_TSTYLE_ENGRAVED:
            g_settings.textStyleEffect = TextStyleEffect::Engraved;
            SaveIntOverride(L"ov_textStyleEffect", 4);
            RenderAllClocks(); break;
        case IDM_TSTYLE_FROSTED:
            g_settings.textStyleEffect = TextStyleEffect::Frosted;
            SaveIntOverride(L"ov_textStyleEffect", 5);
            RenderAllClocks(); break;
        case IDM_CSTYLE_CLASSIC:
            g_settings.clockTextStyleEffect = TextStyleEffect::Classic;
            SaveIntOverride(L"ov_clockTextStyleEffect", 0);
            RenderAllClocks(); break;
        case IDM_CSTYLE_GRADIENT:
            g_settings.clockTextStyleEffect = TextStyleEffect::Gradient;
            SaveIntOverride(L"ov_clockTextStyleEffect", 1);
            RenderAllClocks(); break;
        case IDM_CSTYLE_NEON:
            g_settings.clockTextStyleEffect = TextStyleEffect::Neon;
            SaveIntOverride(L"ov_clockTextStyleEffect", 2);
            RenderAllClocks(); break;
        case IDM_CSTYLE_EXTRUDED:
            g_settings.clockTextStyleEffect = TextStyleEffect::Extruded;
            SaveIntOverride(L"ov_clockTextStyleEffect", 3);
            RenderAllClocks(); break;
        case IDM_CSTYLE_ENGRAVED:
            g_settings.clockTextStyleEffect = TextStyleEffect::Engraved;
            SaveIntOverride(L"ov_clockTextStyleEffect", 4);
            RenderAllClocks(); break;
        case IDM_CSTYLE_FROSTED:
            g_settings.clockTextStyleEffect = TextStyleEffect::Frosted;
            SaveIntOverride(L"ov_clockTextStyleEffect", 5);
            RenderAllClocks(); break;
        case IDM_FONT_ITALIC:
            g_settings.fontItalic = !g_settings.fontItalic;
            SaveIntOverride(L"ov_fontItalic", g_settings.fontItalic ? 1 : 0);
            if (g_settings.fontItalic) g_settings.fontStyle |= FontStyleItalic;
            else g_settings.fontStyle &= ~FontStyleItalic;
            RenderAllClocks(); break;
        case IDM_PROP_SAILBOAT:
            g_settings.propSailboat = !g_settings.propSailboat;
            SaveIntOverride(L"ov_propSailboat", g_settings.propSailboat ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_CRUISE:
            g_settings.propCruise = !g_settings.propCruise;
            SaveIntOverride(L"ov_propCruise", g_settings.propCruise ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_PAPERBOAT:
            g_settings.propPaperBoat = !g_settings.propPaperBoat;
            SaveIntOverride(L"ov_propPaperBoat", g_settings.propPaperBoat ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_SURFER:
            g_settings.propSurfer = !g_settings.propSurfer;
            SaveIntOverride(L"ov_propSurfer", g_settings.propSurfer ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_BOTTLE:
            g_settings.propBottle = !g_settings.propBottle;
            SaveIntOverride(L"ov_propBottle", g_settings.propBottle ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_FISH:
            g_settings.propFish = !g_settings.propFish;
            SaveIntOverride(L"ov_propFish", g_settings.propFish ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_PIRATE:
            g_settings.propPirateShip = !g_settings.propPirateShip;
            SaveIntOverride(L"ov_propPirateShip", g_settings.propPirateShip ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_WHALE:
            g_settings.propWhale = !g_settings.propWhale;
            SaveIntOverride(L"ov_propWhale", g_settings.propWhale ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_KITE:
            g_settings.propKite = !g_settings.propKite;
            SaveIntOverride(L"ov_propKite", g_settings.propKite ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_BIRDS:
            g_settings.propBirds = !g_settings.propBirds;
            SaveIntOverride(L"ov_propBirds", g_settings.propBirds ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_PLANE:
            g_settings.propPlane = !g_settings.propPlane;
            SaveIntOverride(L"ov_propPlane", g_settings.propPlane ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_LIGHTHOUSE:
            g_settings.propLighthouse = !g_settings.propLighthouse;
            SaveIntOverride(L"ov_propLighthouse", g_settings.propLighthouse ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_SHORE1_OFF:
            g_settings.shorelineProp1 = ShorelineProp1::Off;
            SaveIntOverride(L"ov_shorelineProp1", 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_SHORE1_BEACH:
            g_settings.shorelineProp1 = ShorelineProp1::Beach;
            SaveIntOverride(L"ov_shorelineProp1", 1);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_SHORE2_OFF:
            g_settings.shorelineProp2 = ShorelineProp2::Off;
            SaveIntOverride(L"ov_shorelineProp2", 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_SHORE2_CITY:
            g_settings.shorelineProp2 = ShorelineProp2::City;
            SaveIntOverride(L"ov_shorelineProp2", 1);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_SHORE2_BRIDGE:
            g_settings.shorelineProp2 = ShorelineProp2::Bridge;
            SaveIntOverride(L"ov_shorelineProp2", 2);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_SHORE2_FOREST:
            g_settings.shorelineProp2 = ShorelineProp2::Forest;
            SaveIntOverride(L"ov_shorelineProp2", 3);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_SUBMARINE:
            g_settings.propSubmarine = !g_settings.propSubmarine;
            SaveIntOverride(L"ov_propSubmarine", g_settings.propSubmarine ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_BUOY:
            g_settings.propBuoy = !g_settings.propBuoy;
            SaveIntOverride(L"ov_propBuoy", g_settings.propBuoy ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_DUCK:
            g_settings.propDuck = !g_settings.propDuck;
            SaveIntOverride(L"ov_propDuck", g_settings.propDuck ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_SWIMMER:
            g_settings.propSwimmer = !g_settings.propSwimmer;
            SaveIntOverride(L"ov_propSwimmer", g_settings.propSwimmer ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_SEAGULL:
            g_settings.propSeagull = !g_settings.propSeagull;
            SaveIntOverride(L"ov_propSeagull", g_settings.propSeagull ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_BALLOON:
            g_settings.propBalloon = !g_settings.propBalloon;
            SaveIntOverride(L"ov_propBalloon", g_settings.propBalloon ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_PROP_CLOUDS:
            g_settings.propClouds = !g_settings.propClouds;
            SaveIntOverride(L"ov_propClouds", g_settings.propClouds ? 1 : 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_ATMOS_OFF:
            g_settings.skyAtmosphere = SkyAtmosphere::Off;
            SaveIntOverride(L"ov_skyAtmosphere", 0);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_ATMOS_AUTO:
            g_settings.skyAtmosphere = SkyAtmosphere::Auto;
            SaveIntOverride(L"ov_skyAtmosphere", 1);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_ATMOS_DAY:
            g_settings.skyAtmosphere = SkyAtmosphere::Day;
            SaveIntOverride(L"ov_skyAtmosphere", 2);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_ATMOS_NIGHT:
            g_settings.skyAtmosphere = SkyAtmosphere::Night;
            SaveIntOverride(L"ov_skyAtmosphere", 3);
            UpdateTimerInterval(); RenderAllClocks(); break;
        case IDM_INTERACTIVE_PROPS:
            g_settings.interactiveProps = !g_settings.interactiveProps;
            SaveIntOverride(L"ov_interactiveProps", g_settings.interactiveProps ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_PROPS_OVER_TEXT:
            g_settings.propsOverText = !g_settings.propsOverText;
            SaveIntOverride(L"ov_propsOverText", g_settings.propsOverText ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_PROP_OCCLUSION:
            g_settings.propWaveOcclusion = !g_settings.propWaveOcclusion;
            SaveIntOverride(L"ov_propWaveOcclusion", g_settings.propWaveOcclusion ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_PROP_FLIP_WATER:
            g_settings.propFlipWater = !g_settings.propFlipWater;
            SaveIntOverride(L"ov_propFlipWater", g_settings.propFlipWater ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_PROP_FLIP_SKY:
            g_settings.propFlipSky = !g_settings.propFlipSky;
            SaveIntOverride(L"ov_propFlipSky", g_settings.propFlipSky ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_PROP_REFLECTIONS:
            g_settings.propWaterReflections = !g_settings.propWaterReflections;
            SaveIntOverride(L"ov_propWaterReflections", g_settings.propWaterReflections ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_PROP_SUNMOON_REF:
            g_settings.propSunMoonReflections = !g_settings.propSunMoonReflections;
            SaveIntOverride(L"ov_propSunMoonReflections", g_settings.propSunMoonReflections ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_BLUE_WAVES:
            g_settings.blueWaves = !g_settings.blueWaves;
            SaveIntOverride(L"ov_blueWaves", g_settings.blueWaves ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_WEATHER_OFF:
            g_settings.weatherMode = WeatherMode::Off;
            SaveIntOverride(L"ov_weatherMode", 0);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_WEATHER_RAIN:
            g_settings.weatherMode = WeatherMode::Rain;
            SaveIntOverride(L"ov_weatherMode", 1);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_WEATHER_SNOW:
            g_settings.weatherMode = WeatherMode::Snow;
            SaveIntOverride(L"ov_weatherMode", 2);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_WEATHER_STORM:
            g_settings.weatherMode = WeatherMode::Storm;
            SaveIntOverride(L"ov_weatherMode", 3);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_WEATHER_SUNNY:
            g_settings.weatherMode = WeatherMode::Sunny;
            SaveIntOverride(L"ov_weatherMode", 4);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_WEATHER_RANDOM:
            g_settings.weatherMode = WeatherMode::Random;
            g_randWeatherNextTick = 0;
            SaveIntOverride(L"ov_weatherMode", 5);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_WEATHER_RND_TIME:
            g_settings.weatherRandomTime = !g_settings.weatherRandomTime;
            g_randWeatherNextTick = 0;
            SaveIntOverride(L"ov_weatherRandomTime", g_settings.weatherRandomTime ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_WEATHER_AFFECTS:
            g_settings.weatherAffectsProps = !g_settings.weatherAffectsProps;
            SaveIntOverride(L"ov_weatherAffectsProps", g_settings.weatherAffectsProps ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_WDUR_10:
            g_settings.weatherDurationSec = 10;
            g_randWeatherNextTick = 0;
            SaveIntOverride(L"ov_weatherDurationSec", 10);
            RenderAllClocks();
            break;
        case IDM_WDUR_30:
            g_settings.weatherDurationSec = 30;
            g_randWeatherNextTick = 0;
            SaveIntOverride(L"ov_weatherDurationSec", 30);
            RenderAllClocks();
            break;
        case IDM_WDUR_60:
            g_settings.weatherDurationSec = 60;
            g_randWeatherNextTick = 0;
            SaveIntOverride(L"ov_weatherDurationSec", 60);
            RenderAllClocks();
            break;
        case IDM_WDUR_300:
            g_settings.weatherDurationSec = 300;
            g_randWeatherNextTick = 0;
            SaveIntOverride(L"ov_weatherDurationSec", 300);
            RenderAllClocks();
            break;
        case IDM_WDUR_1800:
            g_settings.weatherDurationSec = 1800;
            g_randWeatherNextTick = 0;
            SaveIntOverride(L"ov_weatherDurationSec", 1800);
            RenderAllClocks();
            break;
        case IDM_ATMOSOPAC_50:
            g_settings.skyAtmosOpacityPct = 50;
            SaveIntOverride(L"ov_skyAtmosOpacityPct", 50);
            RenderAllClocks();
            break;
        case IDM_ATMOSOPAC_75:
            g_settings.skyAtmosOpacityPct = 75;
            SaveIntOverride(L"ov_skyAtmosOpacityPct", 75);
            RenderAllClocks();
            break;
        case IDM_ATMOSOPAC_100:
            g_settings.skyAtmosOpacityPct = 100;
            SaveIntOverride(L"ov_skyAtmosOpacityPct", 100);
            RenderAllClocks();
            break;
        case IDM_PROPS_AVOID_CLOCK:
            g_settings.propsAvoidClock = !g_settings.propsAvoidClock;
            SaveIntOverride(L"ov_propsAvoidClock", g_settings.propsAvoidClock ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_SHORELINE_CLEANDATE:
            g_settings.shorelineInCleanDate = !g_settings.shorelineInCleanDate;
            SaveIntOverride(L"ov_shorelineInCleanDate", g_settings.shorelineInCleanDate ? 1 : 0);
            RenderAllClocks(); break;
        case IDM_SKYOPAC_50:
            g_settings.skyPropOpacityPct = 50;
            SaveIntOverride(L"ov_skyPropOpacityPct", 50);
            RenderAllClocks();
            break;
        case IDM_SKYOPAC_75:
            g_settings.skyPropOpacityPct = 75;
            SaveIntOverride(L"ov_skyPropOpacityPct", 75);
            RenderAllClocks();
            break;
        case IDM_SKYOPAC_100:
            g_settings.skyPropOpacityPct = 100;
            SaveIntOverride(L"ov_skyPropOpacityPct", 100);
            RenderAllClocks();
            break;
        case IDM_SHOREOPAC_50:
            g_settings.shorePropOpacityPct = 50;
            SaveIntOverride(L"ov_shorePropOpacityPct", 50);
            RenderAllClocks();
            break;
        case IDM_SHOREOPAC_75:
            g_settings.shorePropOpacityPct = 75;
            SaveIntOverride(L"ov_shorePropOpacityPct", 75);
            RenderAllClocks();
            break;
        case IDM_SHOREOPAC_100:
            g_settings.shorePropOpacityPct = 100;
            SaveIntOverride(L"ov_shorePropOpacityPct", 100);
            RenderAllClocks();
            break;
        case IDM_WATEROPAC_50:
            g_settings.waterPropOpacityPct = 50;
            SaveIntOverride(L"ov_waterPropOpacityPct", 50);
            RenderAllClocks();
            break;
        case IDM_WATEROPAC_75:
            g_settings.waterPropOpacityPct = 75;
            SaveIntOverride(L"ov_waterPropOpacityPct", 75);
            RenderAllClocks();
            break;
        case IDM_WATEROPAC_100:
            g_settings.waterPropOpacityPct = 100;
            SaveIntOverride(L"ov_waterPropOpacityPct", 100);
            RenderAllClocks();
            break;
        case IDM_WTHOPAC_50:
            g_settings.weatherOpacityPct = 50;
            SaveIntOverride(L"ov_weatherOpacityPct", 50);
            RenderAllClocks();
            break;
        case IDM_WTHOPAC_75:
            g_settings.weatherOpacityPct = 75;
            SaveIntOverride(L"ov_weatherOpacityPct", 75);
            RenderAllClocks();
            break;
        case IDM_WTHOPAC_100:
            g_settings.weatherOpacityPct = 100;
            SaveIntOverride(L"ov_weatherOpacityPct", 100);
            RenderAllClocks();
            break;
        case IDM_DLAYOUT_STACKED:
            g_settings.digitalLayout = DigitalLayout::Stacked;
            SaveIntOverride(L"ov_digitalLayout", 0);
            RenderAllClocks();
            break;
        case IDM_DLAYOUT_INLINE:
            g_settings.digitalLayout = DigitalLayout::Inline;
            SaveIntOverride(L"ov_digitalLayout", 1);
            RenderAllClocks();
            break;
        case IDM_PEEK_2S:  g_settings.peekDurationMs = 2000; SaveIntOverride(L"ov_peekDurationMs", 2000); break;
        case IDM_PEEK_OFF:       g_settings.peekClockIdx = 0; SaveIntOverride(L"ov_peekClock", 0); break;
        case IDM_PEEK_ANALOG:    g_settings.peekClockIdx = 1; SaveIntOverride(L"ov_peekClock", 1); break;
        case IDM_PEEK_DIGITAL:   g_settings.peekClockIdx = 2; SaveIntOverride(L"ov_peekClock", 2); break;
        case IDM_PEEK_FLIP:      g_settings.peekClockIdx = 3; SaveIntOverride(L"ov_peekClock", 3); break;
        case IDM_PEEK_ORBITAL:   g_settings.peekClockIdx = 4; SaveIntOverride(L"ov_peekClock", 4); break;
        case IDM_PEEK_DOTMATRIX: g_settings.peekClockIdx = 5; SaveIntOverride(L"ov_peekClock", 5); break;
        case IDM_PEEK_ROMAN:     g_settings.peekClockIdx = 6; SaveIntOverride(L"ov_peekClock", 6); break;
        case IDM_PEEK_WORD:      g_settings.peekClockIdx = 7; SaveIntOverride(L"ov_peekClock", 7); break;
        case IDM_PEEK_HORIZON:   g_settings.peekClockIdx = 8; SaveIntOverride(L"ov_peekClock", 8); break;
        case IDM_PEEK_35S: g_settings.peekDurationMs = 3500; SaveIntOverride(L"ov_peekDurationMs", 3500); break;
        case IDM_PEEK_5S:  g_settings.peekDurationMs = 5000; SaveIntOverride(L"ov_peekDurationMs", 5000); break;
        case IDM_PEEK_8S:  g_settings.peekDurationMs = 8000; SaveIntOverride(L"ov_peekDurationMs", 8000); break;
        case IDM_CHEIGHT_BASE + 0: case IDM_CHEIGHT_BASE + 1: case IDM_CHEIGHT_BASE + 2:
        case IDM_CHEIGHT_BASE + 3: case IDM_CHEIGHT_BASE + 4: case IDM_CHEIGHT_BASE + 5:
        case IDM_CHEIGHT_BASE + 6: {
            const int hVals[7] = { -15, -10, -5, 0, 5, 10, 15 };
            int idx = static_cast<int>(g_settings.mainClock);
            g_settings.clockHeightPct[idx] = hVals[cmd - IDM_CHEIGHT_BASE];
            wchar_t ovk[32];
            swprintf_s(ovk, L"ov_clockHeight%d", idx);
            SaveIntOverride(ovk, g_settings.clockHeightPct[idx]);
            RenderAllClocks();
            break;
        }
        case IDM_BLUR_0:   g_settings.blurStrength = 0;   SaveIntOverride(L"ov_blurStrength", 0);   RenderAllClocks(); break;
        case IDM_BLUR_25:  g_settings.blurStrength = 25;  SaveIntOverride(L"ov_blurStrength", 25);  RenderAllClocks(); break;
        case IDM_BLUR_50:  g_settings.blurStrength = 50;  SaveIntOverride(L"ov_blurStrength", 50);  RenderAllClocks(); break;
        case IDM_BLUR_65:  g_settings.blurStrength = 65;  SaveIntOverride(L"ov_blurStrength", 65);  RenderAllClocks(); break;
        case IDM_BLUR_85:  g_settings.blurStrength = 85;  SaveIntOverride(L"ov_blurStrength", 85);  RenderAllClocks(); break;
        case IDM_BLUR_100: g_settings.blurStrength = 100; SaveIntOverride(L"ov_blurStrength", 100); RenderAllClocks(); break;
        case IDM_WIDTH_180: g_settings.clockWidth = 180; SaveIntOverride(L"ov_clockWidth", 180); RenderAllClocks(); break;
        case IDM_WIDTH_220: g_settings.clockWidth = 220; SaveIntOverride(L"ov_clockWidth", 220); RenderAllClocks(); break;
        case IDM_WIDTH_250: g_settings.clockWidth = 250; SaveIntOverride(L"ov_clockWidth", 250); RenderAllClocks(); break;
        case IDM_WIDTH_300: g_settings.clockWidth = 300; SaveIntOverride(L"ov_clockWidth", 300); RenderAllClocks(); break;
        case IDM_WIDTH_360: g_settings.clockWidth = 360; SaveIntOverride(L"ov_clockWidth", 360); RenderAllClocks(); break;
        case IDM_WIDTH_450: g_settings.clockWidth = 450; SaveIntOverride(L"ov_clockWidth", 450); RenderAllClocks(); break;
        case IDM_OPAC_100: g_settings.opacity = 100; SaveIntOverride(L"ov_opacity", 100); RenderAllClocks(); break;
        case IDM_OPAC_150: g_settings.opacity = 150; SaveIntOverride(L"ov_opacity", 150); RenderAllClocks(); break;
        case IDM_OPAC_200: g_settings.opacity = 200; SaveIntOverride(L"ov_opacity", 200); RenderAllClocks(); break;
        case IDM_OPAC_255: g_settings.opacity = 255; SaveIntOverride(L"ov_opacity", 255); RenderAllClocks(); break;
        case IDM_SHAD_0:   g_settings.shadowIntensity = 0;   SaveIntOverride(L"ov_shadowIntensity", 0);   RenderAllClocks(); break;
        case IDM_SHAD_50:  g_settings.shadowIntensity = 50;  SaveIntOverride(L"ov_shadowIntensity", 50);  RenderAllClocks(); break;
        case IDM_SHAD_100: g_settings.shadowIntensity = 100; SaveIntOverride(L"ov_shadowIntensity", 100); RenderAllClocks(); break;
        case IDM_SHAD_135: g_settings.shadowIntensity = 135; SaveIntOverride(L"ov_shadowIntensity", 135); RenderAllClocks(); break;
        case IDM_AR_100: g_settings.aspectRatioPct = 100; SaveIntOverride(L"ov_aspectRatioPct", 100); RenderAllClocks(); break;
        case IDM_AR_150: g_settings.aspectRatioPct = 150; SaveIntOverride(L"ov_aspectRatioPct", 150); RenderAllClocks(); break;
        case IDM_AR_192: g_settings.aspectRatioPct = 192; SaveIntOverride(L"ov_aspectRatioPct", 192); RenderAllClocks(); break;
        case IDM_AR_220: g_settings.aspectRatioPct = 220; SaveIntOverride(L"ov_aspectRatioPct", 220); RenderAllClocks(); break;
        case IDM_CR_0:   g_settings.cornerRadiusPct = 0;  SaveIntOverride(L"ov_cornerRadiusPct", 0);  RenderAllClocks(); break;
        case IDM_CR_6:   g_settings.cornerRadiusPct = 6;  SaveIntOverride(L"ov_cornerRadiusPct", 6);  RenderAllClocks(); break;
        case IDM_CR_11:  g_settings.cornerRadiusPct = 11; SaveIntOverride(L"ov_cornerRadiusPct", 11); RenderAllClocks(); break;
        case IDM_CR_25:  g_settings.cornerRadiusPct = 25; SaveIntOverride(L"ov_cornerRadiusPct", 25); RenderAllClocks(); break;
        case IDM_CR_50:  g_settings.cornerRadiusPct = 50; SaveIntOverride(L"ov_cornerRadiusPct", 50); RenderAllClocks(); break;
        case IDM_WAMP_0:   g_settings.waveAmplitudePct = 0;   SaveIntOverride(L"ov_waveAmplitudePct", 0);   RenderAllClocks(); break;
        case IDM_WAMP_50:  g_settings.waveAmplitudePct = 50;  SaveIntOverride(L"ov_waveAmplitudePct", 50);  RenderAllClocks(); break;
        case IDM_WAMP_100: g_settings.waveAmplitudePct = 100; SaveIntOverride(L"ov_waveAmplitudePct", 100); RenderAllClocks(); break;
        case IDM_WAMP_150: g_settings.waveAmplitudePct = 150; SaveIntOverride(L"ov_waveAmplitudePct", 150); RenderAllClocks(); break;
        case IDM_WAMP_200: g_settings.waveAmplitudePct = 200; SaveIntOverride(L"ov_waveAmplitudePct", 200); RenderAllClocks(); break;
        case IDM_WSPD_50:  g_settings.waveSpeedPct = 50;  SaveIntOverride(L"ov_waveSpeedPct", 50);  RenderAllClocks(); break;
        case IDM_WSPD_100: g_settings.waveSpeedPct = 100; SaveIntOverride(L"ov_waveSpeedPct", 100); RenderAllClocks(); break;
        case IDM_WSPD_150: g_settings.waveSpeedPct = 150; SaveIntOverride(L"ov_waveSpeedPct", 150); RenderAllClocks(); break;
        case IDM_WSPD_250: g_settings.waveSpeedPct = 250; SaveIntOverride(L"ov_waveSpeedPct", 250); RenderAllClocks(); break;
        case IDM_WD_FULL:
            g_settings.weekdayFormat = WeekdayFormat::Full;
            SaveIntOverride(L"ov_weekdayFormat", 0);
            RenderAllClocks();
            break;
        case IDM_WD_SHORT:
            g_settings.weekdayFormat = WeekdayFormat::Short;
            SaveIntOverride(L"ov_weekdayFormat", 1);
            RenderAllClocks();
            break;
        case IDM_WD_HIDDEN:
            g_settings.weekdayFormat = WeekdayFormat::Hidden;
            SaveIntOverride(L"ov_weekdayFormat", 2);
            RenderAllClocks();
            break;
        case IDM_MO_FULL:
            g_settings.monthFormat = MonthFormat::Full;
            SaveIntOverride(L"ov_monthFormat", 0);
            RenderAllClocks();
            break;
        case IDM_MO_SHORT:
            g_settings.monthFormat = MonthFormat::Short;
            SaveIntOverride(L"ov_monthFormat", 1);
            RenderAllClocks();
            break;
        case IDM_MO_NUM:
            g_settings.monthFormat = MonthFormat::Numeric;
            SaveIntOverride(L"ov_monthFormat", 2);
            RenderAllClocks();
            break;
        case IDM_MO_HIDDEN:
            g_settings.monthFormat = MonthFormat::Hidden;
            SaveIntOverride(L"ov_monthFormat", 3);
            RenderAllClocks();
            break;
        case IDM_YR_FULL:
            g_settings.yearFormat = YearFormat::Full;
            SaveIntOverride(L"ov_yearFormat", 0);
            RenderAllClocks();
            break;
        case IDM_YR_SHORT:
            g_settings.yearFormat = YearFormat::Short;
            SaveIntOverride(L"ov_yearFormat", 1);
            RenderAllClocks();
            break;
        case IDM_YR_HIDDEN:
            g_settings.yearFormat = YearFormat::Hidden;
            SaveIntOverride(L"ov_yearFormat", 2);
            RenderAllClocks();
            break;
        case IDM_TOPAC_0:   g_settings.textOpacity = 0;   SaveIntOverride(L"ov_textOpacity", 0);   RenderAllClocks(); break;
        case IDM_TOPAC_35:  g_settings.textOpacity = 35;  SaveIntOverride(L"ov_textOpacity", 35);  RenderAllClocks(); break;
        case IDM_TOPAC_70:  g_settings.textOpacity = 70;  SaveIntOverride(L"ov_textOpacity", 70);  RenderAllClocks(); break;
        case IDM_TOPAC_100: g_settings.textOpacity = 100; SaveIntOverride(L"ov_textOpacity", 100); RenderAllClocks(); break;
        case IDM_TBRD_0: g_settings.textBorderWidth = 0; SaveIntOverride(L"ov_textBorderWidth", 0); RenderAllClocks(); break;
        case IDM_TBRD_1: g_settings.textBorderWidth = 1; SaveIntOverride(L"ov_textBorderWidth", 1); RenderAllClocks(); break;
        case IDM_TBRD_2: g_settings.textBorderWidth = 2; SaveIntOverride(L"ov_textBorderWidth", 2); RenderAllClocks(); break;
        case IDM_TBRD_3: g_settings.textBorderWidth = 3; SaveIntOverride(L"ov_textBorderWidth", 3); RenderAllClocks(); break;
        case IDM_TBRD_4: g_settings.textBorderWidth = 4; SaveIntOverride(L"ov_textBorderWidth", 4); RenderAllClocks(); break;
        case IDM_TBRDC_AUTO:
            g_settings.textBorderColorMode = TextColorMode::Auto;
            SaveIntOverride(L"ov_textBorderColorMode", 0);
            RenderAllClocks();
            break;
        case IDM_TBRDC_PAL:
            g_settings.textBorderColorMode = TextColorMode::Palette;
            SaveIntOverride(L"ov_textBorderColorMode", 1);
            RenderAllClocks();
            break;
        case IDM_TBRDC_CUST:
            g_settings.textBorderColorMode = TextColorMode::Custom;
            SaveIntOverride(L"ov_textBorderColorMode", 2);
            RenderAllClocks();
            break;
        case IDM_FWEIGHT_BOLD:
            g_settings.fontStyle = FontStyleBold | (g_settings.fontItalic ? FontStyleItalic : 0);
            SaveIntOverride(L"ov_fontWeight", 1);
            RenderAllClocks();
            break;
        case IDM_FWEIGHT_REG:
            g_settings.fontStyle = FontStyleRegular | (g_settings.fontItalic ? FontStyleItalic : 0);
            SaveIntOverride(L"ov_fontWeight", 0);
            RenderAllClocks();
            break;
        case IDM_TCASE_UPPER: g_settings.textCase = TextCaseMode::Upper; SaveIntOverride(L"ov_textCase", 0); RenderAllClocks(); break;
        case IDM_TCASE_TITLE: g_settings.textCase = TextCaseMode::Title; SaveIntOverride(L"ov_textCase", 1); RenderAllClocks(); break;
        case IDM_TCASE_LOWER: g_settings.textCase = TextCaseMode::Lower; SaveIntOverride(L"ov_textCase", 2); RenderAllClocks(); break;
        case IDM_TSCALE_75:  g_settings.textScale = 75;  SaveIntOverride(L"ov_textScale", 75);  RenderAllClocks(); break;
        case IDM_TSCALE_90:  g_settings.textScale = 90;  SaveIntOverride(L"ov_textScale", 90);  RenderAllClocks(); break;
        case IDM_TSCALE_100: g_settings.textScale = 100; SaveIntOverride(L"ov_textScale", 100); RenderAllClocks(); break;
        case IDM_TSCALE_115: g_settings.textScale = 115; SaveIntOverride(L"ov_textScale", 115); RenderAllClocks(); break;
        case IDM_TSCALE_130: g_settings.textScale = 130; SaveIntOverride(L"ov_textScale", 130); RenderAllClocks(); break;
        case IDM_FONT_SEGOE:
            g_settings.fontFamily = L"Segoe UI";
            SaveIntOverride(L"ov_fontFamilyIdx", 0);
            RenderAllClocks();
            break;
        case IDM_FONT_VAR:
            g_settings.fontFamily = L"Segoe UI Variable Display";
            SaveIntOverride(L"ov_fontFamilyIdx", 1);
            RenderAllClocks();
            break;
        case IDM_FONT_CALIBRI:  g_settings.fontFamily = L"Calibri"; SaveIntOverride(L"ov_fontFamilyIdx", 2); RenderAllClocks(); break;
        case IDM_FONT_CONSOLAS:
            g_settings.fontFamily = L"Consolas";
            SaveIntOverride(L"ov_fontFamilyIdx", 3);
            RenderAllClocks();
            break;
        case IDM_FONT_GEORGIA:  g_settings.fontFamily = L"Georgia"; SaveIntOverride(L"ov_fontFamilyIdx", 4); RenderAllClocks(); break;
        case IDM_FONT_IMPACT:   g_settings.fontFamily = L"Impact"; SaveIntOverride(L"ov_fontFamilyIdx", 5); RenderAllClocks(); break;
        case IDM_MON_PRIMARY:
            g_settings.monitorMode = MonitorMode::Primary;
            SaveIntOverride(L"ov_monitorMode", 0);
            PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
            break;
        case IDM_MON_ALL:
            g_settings.monitorMode = MonitorMode::All;
            SaveIntOverride(L"ov_monitorMode", 1);
            PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
            break;
        case IDM_MON_SPEC_1:
            g_settings.monitorMode = MonitorMode::Specific;
            g_settings.monitorNumber = 1;
            SaveIntOverride(L"ov_monitorMode", 2);
            SaveIntOverride(L"ov_monitorNumber", 1);
            PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
            break;
        case IDM_MON_SPEC_2:
            g_settings.monitorMode = MonitorMode::Specific;
            g_settings.monitorNumber = 2;
            SaveIntOverride(L"ov_monitorMode", 2);
            SaveIntOverride(L"ov_monitorNumber", 2);
            PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
            break;
        case IDM_MON_SPEC_3:
            g_settings.monitorMode = MonitorMode::Specific;
            g_settings.monitorNumber = 3;
            SaveIntOverride(L"ov_monitorMode", 2);
            SaveIntOverride(L"ov_monitorNumber", 3);
            PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
            break;
        case IDM_LH_RIGHT:
            g_settings.propLighthouseLeft = false;
            SaveIntOverride(L"ov_propLighthouseLeft", 0);
            RenderAllClocks();
            break;
        case IDM_LH_LEFT:
            g_settings.propLighthouseLeft = true;
            SaveIntOverride(L"ov_propLighthouseLeft", 1);
            RenderAllClocks();
            break;
        case IDM_PSCALE_70:  g_settings.propScalePct = 70;  SaveIntOverride(L"ov_propScalePct", 70);  RenderAllClocks(); break;
        case IDM_PSCALE_100: g_settings.propScalePct = 100; SaveIntOverride(L"ov_propScalePct", 100); RenderAllClocks(); break;
        case IDM_PSCALE_130: g_settings.propScalePct = 130; SaveIntOverride(L"ov_propScalePct", 130); RenderAllClocks(); break;
        case IDM_PSCALE_160: g_settings.propScalePct = 160; SaveIntOverride(L"ov_propScalePct", 160); RenderAllClocks(); break;
        case IDM_PSPD_50:  g_settings.propSpeedPct = 50;  SaveIntOverride(L"ov_propSpeedPct", 50);  RenderAllClocks(); break;
        case IDM_PSPD_100: g_settings.propSpeedPct = 100; SaveIntOverride(L"ov_propSpeedPct", 100); RenderAllClocks(); break;
        case IDM_PSPD_150: g_settings.propSpeedPct = 150; SaveIntOverride(L"ov_propSpeedPct", 150); RenderAllClocks(); break;
        case IDM_PSPD_200: g_settings.propSpeedPct = 200; SaveIntOverride(L"ov_propSpeedPct", 200); RenderAllClocks(); break;
        case IDM_PWCNT_1: g_settings.propWaterCount = 1; SaveIntOverride(L"ov_propWaterCount", 1); RenderAllClocks(); break;
        case IDM_PWCNT_2: g_settings.propWaterCount = 2; SaveIntOverride(L"ov_propWaterCount", 2); RenderAllClocks(); break;
        case IDM_PWCNT_3: g_settings.propWaterCount = 3; SaveIntOverride(L"ov_propWaterCount", 3); RenderAllClocks(); break;
        case IDM_PFCNT_1: g_settings.propFishCount = 1; SaveIntOverride(L"ov_propFishCount", 1); RenderAllClocks(); break;
        case IDM_PFCNT_2: g_settings.propFishCount = 2; SaveIntOverride(L"ov_propFishCount", 2); RenderAllClocks(); break;
        case IDM_PFCNT_4: g_settings.propFishCount = 4; SaveIntOverride(L"ov_propFishCount", 4); RenderAllClocks(); break;
        case IDM_PBCNT_1: g_settings.propBirdsCount = 1; SaveIntOverride(L"ov_propBirdsCount", 1); RenderAllClocks(); break;
        case IDM_PBCNT_3: g_settings.propBirdsCount = 3; SaveIntOverride(L"ov_propBirdsCount", 3); RenderAllClocks(); break;
        case IDM_PBCNT_6: g_settings.propBirdsCount = 6; SaveIntOverride(L"ov_propBirdsCount", 6); RenderAllClocks(); break;
        case IDM_PCCNT_1: g_settings.propCloudsCount = 1; SaveIntOverride(L"ov_propCloudsCount", 1); RenderAllClocks(); break;
        case IDM_PCCNT_2: g_settings.propCloudsCount = 2; SaveIntOverride(L"ov_propCloudsCount", 2); RenderAllClocks(); break;
        case IDM_PCCNT_4: g_settings.propCloudsCount = 4; SaveIntOverride(L"ov_propCloudsCount", 4); RenderAllClocks(); break;
        case IDM_SEC_OFF:
            g_settings.secondHand = SecondHandMode::Off;
            SaveIntOverride(L"ov_secondHand", 0);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_SEC_TICK:
            g_settings.secondHand = SecondHandMode::Tick;
            SaveIntOverride(L"ov_secondHand", 1);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_SEC_SWEEP:
            g_settings.secondHand = SecondHandMode::Sweep;
            SaveIntOverride(L"ov_secondHand", 2);
            UpdateTimerInterval();
            RenderAllClocks();
            break;
        case IDM_LOCK_POS:
            g_settings.lockPosition = !g_settings.lockPosition;
            SaveIntOverride(L"ov_lockPosition", g_settings.lockPosition ? 1 : 0);
            break;
        case IDM_CLICK_THROUGH:
            g_settings.clickThrough = !g_settings.clickThrough;
            SaveIntOverride(L"ov_clickThrough", g_settings.clickThrough ? 1 : 0);
            ApplyClickThroughToAll();
            break;
        case IDM_PIN_DESKTOP:
            g_settings.pinToDesktop = !g_settings.pinToDesktop;
            SaveIntOverride(L"ov_pinToDesktop", g_settings.pinToDesktop ? 1 : 0);
            for (auto& inst : g_instances) {
                if (inst->hwnd) {
                    SetWindowPos(inst->hwnd, g_settings.pinToDesktop ? HWND_BOTTOM : HWND_TOP,
                                 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                }
            }
            break;
        case IDM_PAUSE_FULLSCREEN:
            g_settings.pauseInFullscreen = !g_settings.pauseInFullscreen;
            SaveIntOverride(L"ov_pauseFullscreen", g_settings.pauseInFullscreen ? 1 : 0);
            g_fullscreenPaused = IsFullscreenActive();
            UpdateTimerInterval();
            break;
        case IDM_RESET_OVERRIDES:
            ResetAllOverrides();
            LoadSettings();
            PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
            break;
    }
}

void DestroyAllInstances() {
    if (!g_instances.empty() && g_instances[0]->hwnd) {
        KillTimer(g_instances[0]->hwnd, kTimerId);
    }
    for (auto& inst : g_instances) {
        if (inst->hwnd) {
            DestroyWindow(inst->hwnd);
            inst->hwnd = nullptr;
        }
    }
    g_instances.clear();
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
            ShowWindow(inst->hwnd, SW_SHOWNOACTIVATE);
            SetWindowPos(inst->hwnd, g_settings.pinToDesktop ? HWND_BOTTOM : HWND_TOP,
                         0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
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
                bool wasPaused = g_fullscreenPaused;
                g_fullscreenPaused = IsFullscreenActive();
                if (wasPaused != g_fullscreenPaused) {
                    UpdateTimerInterval();
                }
                if (g_fullscreenPaused) {
                    return 0;
                }

                bool wasHoverFast = g_hoverActive || (g_hoverEnergy > 0.005f) || !g_ripples.empty();
                bool wasTrans = AnyInstanceTransitioning();
                RenderAllClocks();
                bool nowTrans = AnyInstanceTransitioning();
                bool nowHoverFast = g_hoverActive || (g_hoverEnergy > 0.005f) || !g_ripples.empty();
                if (wasTrans != nowTrans ||
                    (g_settings.waveAnimation == WaveAnimation::Hover && wasHoverFast != nowHoverFast)) {
                    UpdateTimerInterval();
                }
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

        case WM_LBUTTONUP: {
            auto TriggerAtCursor = [&]() {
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
                    PropBurstZone z = (ny < 0.44f) ? PropBurstZone::Sky : ((ny < 0.56f) ? PropBurstZone::Shoreline : PropBurstZone::Water);
                    TriggerPropBurst(z, nx, ny);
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
                RenderAllClocks();
                return 0;
            }
            if (GetKeyState(VK_SHIFT) & 0x8000) {
                g_settings.opacity = ClampInt(g_settings.opacity + step * 10, 50, 255);
                SaveIntOverride(L"ov_opacity", g_settings.opacity);
                RenderAllClocks();
                return 0;
            }
            if (GetKeyState(VK_MENU) & 0x8000) {
                g_settings.blurStrength = ClampInt(g_settings.blurStrength + step * 5, 0, 100);
                SaveIntOverride(L"ov_blurStrength", g_settings.blurStrength);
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

            if (g_settings.monitorMode != prevMonMode ||
                g_settings.monitorNumber != prevMonNum ||
                g_settings.pinToDesktop != prevPin) {
                CreateClockInstances();
                return 0;
            }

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

        case kMsgShutdown:
            PostQuitMessage(0);
            return 0;

        case WM_DESTROY:
            KillTimer(hwnd, kTimerId);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

std::atomic<HWND> g_controllerHwnd{nullptr};
HANDLE g_readyEvent = nullptr;
bool g_threadStartOk = false;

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

    HWND ctrl = CreateWindowExW(0, kWndClassName, L"WaveClockCtrl", 0,
                                0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    g_controllerHwnd.store(ctrl);
    CreateClockInstances();
    g_threadStartOk = (ctrl != nullptr);
    if (g_readyEvent) SetEvent(g_readyEvent);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_QUIT) break;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_controllerHwnd.store(nullptr);
    if (ctrl) DestroyWindow(ctrl);
    DestroyAllInstances();
    g_noiseTile.reset();
    ReleaseAudioMeter();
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

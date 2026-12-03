// ==WindhawkMod==
// @id              wallpaper-manager
// @name            Wallpaper Manager
// @description     12-style wallpaper picker & live wallpaper manager (videos/GIFs) with 12 transitions, desktop & lock screen support, multi-folder hotkeys, and SubCut AI subject cutouts.
// @homepage        https://github.com/deepak-raven/Windhawk-mod/tree/main/wallpaper-manager
// @version         1.0.0
// @author          Deepak
// @github          https://github.com/deepak-raven
// @include         explorer.exe
// @include         LockApp.exe
// @architecture    x86-64
// @license         GPL-3.0
// @compilerOptions -lcomctl32 -ld2d1 -ldwrite -lwindowscodecs -lole32 -lshell32 -lshlwapi -ldwmapi -lgdi32 -luser32 -luuid -loleaut32 -ld3d11 -ldxgi -ldcomp -lmfplat -lmfreadwrite -lmfuuid -lmf
// ==/WindhawkMod==
//
// Wallpaper Manager
// Copyright (c) 2026 Deepak S — Licensed under GPL-3.0
//
// Based on Fast Wallpaper Switcher — Copyright (c) 2026 sarthakaksh
// https://github.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets
//
// Original Fast Wallpaper Switcher MIT License Notice:
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// Note: This source mod is licensed under GPL-3.0; SubCut ONNX weights
// (`subcut_int8.onnx`) are licensed under CC BY-NC 4.0 (Non-Commercial use only).

// ==WindhawkModReadme==
/*
# Wallpaper Manager

An animated wallpaper picker and live wallpaper manager for Windows. Expanded
from [`sarthakaksh`](https://github.com/sarthakaksh)'s [Fast Wallpaper
Switcher](https://github.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/tree/main/fast-wallpaper-switcher)
with **Live Wallpapers (desktop & lock screen)**, automatic **`SubCut` AI
subject cutouts** + built-in **Brush / Lasso Cutout Editor (`C`)**, and
**multi-folder hotkeys**, alongside **12 picker styles** and **12 animated
transitions**.

## Features

- **12 picker styles:** 8 band/carousel styles (`Strip`, `Fan`, `Slant`,
  `Cards`, `Coverflow`, `Deck`, `Flow`, `Liquid`) and 4 full-screen styles
  (`Hexagons`, `Spiral`, `Fisheye grid`, `Tunnel`).
- **12 animated transitions:** `Fade`, `Circle reveal`, `Slide`, `Zoom`, `Ink`,
  `Slash`, `Whip`, `Glitch`, `Hyperspace`, `Burn`, `Freeze`, and `Dust`.
- **Automatic & editable subject cutouts:** `Ink` and `Dust` transitions wrap
  around your wallpaper's subject using `SubCut` INT8 ONNX (with a Pure C++
  fallback) and a built-in **Brush / Lasso Cutout Editor (`C`)**.
- **Desktop & lock screen support:** Apply any static or live wallpaper to your
  desktop (`Enter`), or to both your desktop and Windows lock screen
  (`Shift + Enter`).
- **Live wallpapers (videos & GIFs):** Play `.mp4`, `.m4v`, `.webm`, `.mkv`,
  `.mov`, `.avi`, `.wmv`, `.gif`, and animated `.webp` files on your desktop and
  lock screen (`Shift + Enter`).
- **Multiple folders & custom hotkeys:** Add extra wallpaper folders in
  settings, each with its own dedicated hotkey and optional `N` cycling inside
  the picker.

## Previews

### Picker styles

| | | |
|---|---|---|
| **Strip** ![Strip](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/01_strip.png) | **Fan** ![Fan](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/02_fan.png) | **Slant** ![Slant](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/03_slant.png) |
| **Cards** ![Cards](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/04_cards.png) | **Coverflow** ![Coverflow](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/05_coverflow.png) | **Deck** ![Deck](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/06_deck.png) |
| **Flow** ![Flow](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/07_flow.png) | **Liquid** ![Liquid](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/08_liquid.png) | **Hexagons** ![Hexagons](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/09_hexagons.png) |
| **Spiral** ![Spiral](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/10_spiral.png) | **Fisheye grid** ![Fisheye](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/11_fisheye.png) | **Tunnel** ![Tunnel](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/styles/12_tunnel.png) |

### Transitions

| | | |
|---|---|---|
| **Fade** ![Fade](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/01_fade.webp) | **Circle** ![Circle](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/02_circle.webp) | **Slide** ![Slide](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/03_slide.webp) |
| **Zoom** ![Zoom](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/04_zoom.webp) | **Ink** ![Ink](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/05_ink.webp) | **Slash** ![Slash](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/06_slash.webp) |
| **Whip** ![Whip](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/07_whip.webp) | **Glitch** ![Glitch](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/08_glitch.webp) | **Hyperspace** ![Hyperspace](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/09_hyperspace.webp) |
| **Burn** ![Burn](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/10_burn.webp) | **Freeze** ![Freeze](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/11_freeze.webp) | **Dust** ![Dust](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/wallpaper-manager/previews/transitions/12_dust.webp) |

## Picker controls

Press the picker hotkey (default `Ctrl+Alt+W`) to open the picker on the
monitor under your cursor.

| Key / mouse                     | Action                                       |
|---------------------------------|----------------------------------------------|
| Left / Right (or A / D), wheel  | Browse wallpapers                            |
| Up / Down (Hexagons, Fisheye)   | Move a row up / down                         |
| Home / End, PageUp / PageDown   | First / last, or jump 5 back / forward       |
| Enter / Space, click center     | Apply wallpaper with the active transition   |
| `Shift + Enter`                 | Apply to both desktop & Windows lock screen  |
| Click a side picture            | Bring it to the center                       |
| `T`                             | Cycle transition                             |
| `S`                             | Cycle normal picker styles                   |
| `F`                             | Cycle full-screen styles (Hexagons, Spiral, Fisheye, Tunnel) |
| `C`                             | Open the Subject Cutout Editor (Ink / Dust)  |
| `M`                             | Mute / unmute live video wallpapers          |
| `N`                             | Cycle to the next navigable folder (when >1 folder is enabled) |
| `Esc`, click outside            | Close the picker                             |

The first time you open the picker without a configured folder, it prompts you
to pick one.

## Subject cutouts & editor (`C`)

When using **Ink** or **Dust**, pressing `Enter` uses the saved cutout for
that wallpaper if present, runs an ONNX matting model if configured and
available, or falls back automatically to the built-in Pure C++ subject
detector.

Press **`C`** in the picker to open the **SubCut Subject Editor**:
- **Add (`1`) / Remove (`2`)** with **Brush (`B`)** (scroll wheel resizes,
  right-drag quick-removes) or **Lasso (`L`)** (edits only inside your loop).
- **`Z` / `Ctrl+Z`:** Undo.
- **`R`:** Reset to auto-detection.
- **`Upload Cutout (O)`:** Pick an external transparent PNG cutout (same framing
  as the wallpaper, with a transparent background).
- **`Enter`:** Save and apply.

> **Optional ONNX model download & storage:**
> - **What is downloaded & from where:** When **Allow downloading SubCut
>   ONNX model** is enabled (`true` by default), **Subject cutout model path**
>   uses `subcut_int8.onnx` (inside Windhawk's mod storage folder via
>   `Wh_GetModStoragePath`), and Windows' `onnxruntime.dll` is present, the mod
>   downloads `subcut_int8.onnx` (~7.7 MB) once over HTTPS from Hugging Face
>   (`huggingface.co/SDeepak/SubCut`, pinned to commit
>   `f5c5bdaccad85040898254d5272be03f9c9f5e4d`) and verifies its SHA-256 digest
>   (`81b913eb89d90645579d138c139128dd7c8d469cb4879a2d27cec30c4334f8a8`) before
>   saving it.
> - **When it runs:** Nothing is downloaded with the default **Circle reveal**
>   transition. The download starts only if `subcut_int8.onnx` is not already
>   saved in mod storage and `Ink` or `Dust` is active at startup/reload, or
>   when cutout inference runs (`Ink`/`Dust` transition, picker prewarm, or
>   cutout editor).
> - **How to disable or swap models:** Turn off **Allow downloading SubCut
>   ONNX model** or clear **Subject cutout model path** for built-in Pure C++
>   only (zero network requests). You can also supply your own local `.onnx`
>   matting model (`SubCut`, `U2Net`, `ISNet`, `RMBG-1.4`, `BiRefNet`) and
>   optionally enable **GPU acceleration (DirectML)**.

## Live wallpapers (videos & GIFs)

Enable **Live wallpapers → Enable live wallpapers (videos & GIFs)** in
settings to include videos and animated GIF/WebP files in the picker and
hotkeys.

- **Seamless transitions:** Transitions animate into the live wallpaper's first
  frame before playback begins.
- **Hardware-accelerated playback:** Powered by Windows Media Foundation,
  Direct3D 11, and DirectComposition behind desktop icons (Windows 10 and
  Windows 11 24H2+).
- **Audio & power management:** Muted by default (with volume control), always
  pauses during Windows Energy Saver, and can auto-pause when a window is
  fullscreen/maximized or on battery power.
- **Lock screen (`Shift + Enter`):** Sets the first frame as the Windows lock
  screen image and stages the live media in Windhawk mod storage for
  `LockApp.exe` playback behind the lock-screen UI (muted; pauses when unlocked
  or on Energy Saver). `LockApp.exe` hooking stays inactive unless **Enable live
  wallpapers** is turned on and a lock-screen live wallpaper has been staged
  (if `LockApp.exe` was already running before your first `Shift + Enter`, it
  activates once `LockApp.exe` restarts or a mod setting is saved).

## Storage & persistent Windows settings

- **Windhawk mod storage:** All caches (`masks`, `live_frames`, `subjects`,
  per-monitor `active_desktop_*.jpg` still frames), staged lock-screen files,
  and the optional `subcut_int8.onnx` model are stored inside Windhawk's mod
  storage folder (`Wh_GetModStoragePath`, typically
  `%ProgramData%\Windhawk\Engine\ModsWritable\mod-storage\wallpaper-manager\`).
- **System wallpaper & lock-screen state:** Applying a wallpaper (`Enter` or
  Next/Prev/Random hotkeys) calls `IDesktopWallpaper::SetWallpaper`, and
  `Shift + Enter` calls `LockScreen.SetImageFileAsync` (which also switches the
  Windows lock screen from Spotlight to Picture). Windows keeps those active
  desktop wallpaper and lock-screen image settings even after disabling or
  removing the mod. Windhawk automatically deletes the mod's storage folder when
  the mod is removed, so if your last desktop wallpaper was a live video/GIF,
  any monitor still pointing to `active_desktop_*.jpg` will point to a deleted
  file until you pick a static wallpaper — pick a static wallpaper before
  removing the mod (or in Windows Settings afterward).

## Relationship to existing mods

This mod extends [Fast Wallpaper
Switcher](https://github.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/tree/main/fast-wallpaper-switcher)
with an integrated **Picker + AI Cutout Editor + Live Video/GIF Wallpaper +
Lock Screen Live Wallpaper** workflow:
- Unlike standalone **Simple Wallpaper Switcher**, this mod adds a GPU-accelerated
  interactive visual picker (12 layouts), 12 shader/procedural transitions,
  live video/GIF playback, and multi-folder hotkeys (`Ctrl+Alt+W` by default,
  configurable under **Hotkeys** to avoid conflicts if both mods are installed).
- Unlike **Live Video Wallpaper** and **Lock Screen Live Wallpaper** separately,
  this mod unifies static images, animated transitions, desktop live
  wallpapers, and lock-screen live wallpapers inside one shared picker (`Enter`
  and `Shift + Enter`), matching the live playback seamlessly to the transition's
  ending frame without modifying Windows shell binaries or requiring external
  players.

## Performance & resource usage

- **GPU-accelerated UI & video:** Picker animations, transitions, and live
  wallpapers use Direct2D, Direct3D 11, DirectComposition, and Windows Media
  Foundation instead of CPU-heavy software rendering.
- **Zero idle AI overhead:** `SubCut` INT8 (`~7.7 MB`) is loaded on demand and
  automatically unloads ONNX Runtime after 15 seconds of inactivity (with
  optional DirectML GPU acceleration in settings).
- **Prewarmed cutouts & bounded caches:** Cutouts are prewarmed while you
  browse Ink/Dust, and disk caches are automatically LRU-pruned (`masks`,
  `live_frames`, and `subjects`).
- **Live wallpaper hibernation & power saving:** Live playback automatically
  pauses on Windows Energy Saver (and optionally on battery or when a window
  is fullscreen/maximized), and hibernates paused sessions to free resources.

## Multi-folder & hotkeys

- **Extra folders & hotkeys:** Add extra wallpaper folders in settings with
  their own global hotkeys and toggle whether each folder appears in `N`
  cycling.
- **Global hotkeys:** Configure **Open the picker** (`Ctrl+Alt+W`), **Next
  picture**, **Previous picture**, and **Random picture** under **Hotkeys**
  (leave empty to disable).

## License & credits

- **Mod License:** [GPL-3.0](https://www.gnu.org/licenses/gpl-3.0.html) —
  Copyright (c) 2026 Deepak S.
- **Original Mod:** Based on [Fast Wallpaper Switcher](https://github.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/tree/main/fast-wallpaper-switcher)
  by [sarthakaksh](https://github.com/sarthakaksh) (MIT License).
- **SubCut Model Weights:** [`SDeepak/SubCut`](https://huggingface.co/SDeepak/SubCut)
  (distilled from [`ZhengPeng7/BiRefNet`](https://huggingface.co/ZhengPeng7/BiRefNet)
  with MobileNetV4, DIS5K, DUTS, and diverse wallpapers) — licensed under
  [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/)
  (**Non-Commercial use only**).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- folder: ""
  $name: Wallpaper folder
  $description: Full path of the folder with your pictures. Leave empty to choose it from the picker (the first time it asks).
- folderNavigable: true
  $name: Include main folder in picker cycling (N)
  $description: Allow switching to/from this main folder when pressing N inside the picker.
- extraFolders:
  - - folder: ""
      $name: Folder path
      $description: Full path of the extra wallpaper folder.
    - hotkey: ""
      $name: Hotkey
      $description: "Shortcut to open the picker for this folder (e.g. Ctrl+Alt+1). Empty = off."
    - navigable: true
      $name: Include in picker cycling (N)
      $description: Allow switching to this folder when pressing N inside the picker.
  $name: Extra folders & hotkeys
  $description: Add more wallpaper folders, each with its own dedicated picker hotkey.
- transitionSettings:
  - transition: circle
    $name: Transition
    $options:
    - fade: Fade
    - circle: Circle reveal
    - slide: Slide
    - zoom: Zoom
    - ink: Ink (sketch the subject, then bleed)
    - slash: Slash (tilted strips lift and flip in 3D)
    - whip: Whip (sliced plane pulls back and whip-spins 540°)
    - glitch: Glitch (pixel-sort streaks and RGB split sweep across)
    - warp: Hyperspace (zoom streaks, flash, then the new wallpaper drops in)
    - burn: Burn (fire eats the old wallpaper, embers and sparks)
    - freeze: Freeze (frost spreads over the old wallpaper, then thaws into the new one)
    - dust: Dust (the old wallpaper crumbles into grains and the wind blows them away; uses the subject cutout like Ink)
    - random: Random (pick one at random each time)
  - transitionDurations:
    - duration: 700
      $name: Transition length (ms)
      $description: 0 = no transition, the wallpaper just changes.
    - slashDuration: 1200
      $name: Slash transition length (ms)
      $description: Used by the Slash transition (6 strips, staggered, so it needs a bit longer). Still 0 = no transition if the length above is 0.
    - whipDuration: 1500
      $name: Whip transition length (ms)
      $description: Used by the Whip transition (pull back, 540° spin, landing). Still 0 = no transition if the length above is 0.
    - glitchDuration: 1100
      $name: Glitch transition length (ms)
      $description: Used by the Glitch transition. Still 0 = no transition if the length above is 0.
    - warpDuration: 1300
      $name: Hyperspace transition length (ms)
      $description: Used by the Hyperspace Warp transition. Still 0 = no transition if the length above is 0.
    - burnDuration: 2200
      $name: Burn transition length (ms)
      $description: Used by the Burn transition (fire spreading, then the embers dying out). Still 0 = no transition if the length above is 0.
    - freezeDuration: 2400
      $name: Freeze transition length (ms)
      $description: Used by the Freeze transition (frost spreading, then thawing). Still 0 = no transition if the length above is 0.
    - dustDuration: 2600
      $name: Dust transition length (ms)
      $description: Used by the Dust transition (the crumbling, then the last grains blowing away). Still 0 = no transition if the length above is 0.
    - inkDuration: 2400
      $name: Ink transition length, with subject (ms)
      $description: Used by the Ink transition when the wallpaper has a subject (it has three phases, so it needs longer). Still 0 = no transition if the length above is 0.
    - inkDropsDuration: 1800
      $name: Ink transition length, no subject / ink drops (ms)
      $description: Used by the Ink transition when the wallpaper has no subject (just ink drops). Still 0 = no transition if the length above is 0.
    $name: Transition durations (ms)
    $description: Fine-tune the duration of each transition individually.
  - whipBackdrop: dark
    $name: Whip backdrop
    $description: The colour behind the strips in the Whip transition.
    $options:
    - dark: Near-black
    - beige: Light beige
  - whipSpin: "360"
    $name: Whip spin
    $description: How far the plane spins in the Whip transition. The new wallpaper always ends facing you.
    $options:
    - "180": Half turn (180°)
    - "360": One turn (360°)
    - "540": One and a half turns (540°)
    - "720": Two turns (720°)
  - inkLineWidth: 60
    $name: Ink - pencil line thickness (%)
    $description: Thickness of the thin outline (and its glow) drawn around the subject. 100 = the old look.
  - inkGlow: 50
    $name: Ink - glow / harshness (%)
    $description: How strong and bright the outline and its glow are. 0 = almost invisible, 100 = the old look.
  - inkRibbonWidth: 70
    $name: Ink - marker stroke thickness (%)
    $description: Thickness of the band of new wallpaper that follows the outline. 100 = the old look.
  $name: Transition settings
  $description: Durations and visual options for wallpaper transitions.
- pickerStyle: strip
  $name: Picker style
  $description: How the pictures are laid out in the picker (press S inside it to change).
  $options:
  - strip: Strip (flat row)
  - fan: Fan (arc of cards)
  - slant: Slant (leaning cards, wide middle)
  - cards: Cards (upright cards, wide middle, file info)
  - coverflow: Coverflow (turned cards in perspective, floor reflection)
  - deck: Deck (a stack of cards, the middle one on top)
  - flow: Flow (overlapping cards on a smooth S-curve ribbon)
  - liquid: Liquid (slanted accordion that bends and RGB-splits with speed)
  - hex: Hexagons (honeycomb grid, hover to light up)
  - spiral: Spiral (circles gliding along a double spiral)
  - fisheye: Fisheye grid (tidy grid, tiles swell near the mouse)
  - tunnel: Depth tunnel (frames on corridor walls, fly through)
- ambient: true
  $name: Ambient backdrop
  $description: Full-screen picker styles show a blurred, darkened copy of the selected wallpaper behind them (cross-fades as you browse). Off = flat dark dim.
- showFileLabel: true
  $name: Show file label
  $description: Show the filename and index pill in the picker (turn off to hide).
- showKeybindGuide: true
  $name: Show keybind guide
  $description: Show the bottom keybind guide bar in the picker (turn off to hide).
- cutoutModelPath: "subcut_int8.onnx"
  $name: Subject cutout model path (.onnx)
  $description: Path to a .onnx subject cutout model (filename resolved inside Windhawk mod storage, full path, or empty for Pure C++ only). Supports SubCut, U2Net/U2NetP, ISNet, RMBG-1.4, and BiRefNet.
- allowModelDownload: true
  $name: Allow downloading SubCut ONNX model
  $description: Allow downloading subcut_int8.onnx (~7.7 MB, SHA-256 verified) from Hugging Face to Windhawk mod storage when Ink or Dust transitions are used. Turn off for local-only Pure C++ or a manually supplied .onnx file.
- cutoutUseGpu: false
  $name: GPU acceleration (DirectML)
  $description: Run compatible ONNX models (e.g. BiRefNet, RMBG-1.4, FP16/FP32) on your GPU via Windows DirectML for much faster inference on large models. Automatically falls back to pure CPU if the model uses ops unsupported by DirectML.
- liveWallpapers:
  - enableLiveWallpapers: false
    $name: Enable live wallpapers (videos & GIFs)
    $description: Show video and animated GIF/WebP files from your wallpaper folder in the picker and hotkeys (.mp4, .m4v, .webm, .mkv, .mov, .avi, .wmv, .gif, animated .webp). Off = static pictures only.
  - liveMute: true
    $name: Mute live wallpaper audio
    $description: Keep video wallpapers silent by default. Turn off to play audio from live wallpapers.
  - liveVolume: 50
    $name: Live wallpaper volume (%)
    $description: Audio volume (0-100) when live wallpaper audio is unmuted.
  - livePauseFullscreen: true
    $name: Auto-pause when fullscreen or maximized
    $description: Pause live wallpaper playback on a monitor while an app window is maximized or fullscreen on that monitor.
  - livePauseBattery: true
    $name: Auto-pause on battery power
    $description: Pause live wallpaper playback while the PC is running on battery power.
  $name: Live wallpapers (videos & GIFs)
  $description: Playback, audio, and power-saving options for video and animated GIF/WebP wallpapers.
- monitors: cursor
  $name: Monitors to change
  $options:
  - cursor: The monitor under the mouse
  - primary: The primary monitor
  - all: All monitors
- hotkeys:
  - hotkeyPicker: Ctrl+Alt+W
    $name: Open the picker
    $description: "Like Ctrl+Alt+W, Win+Shift+F5. Empty = off."
  - hotkeyNext: Ctrl+Alt+Shift+Right
    $name: Next picture
  - hotkeyPrev: Ctrl+Alt+Shift+Left
    $name: Previous picture
  - hotkeyRandom: ""
    $name: Random picture
  $name: Hotkeys
  $description: Global keyboard shortcuts for the picker and quick switching.
*/
// ==/WindhawkModSettings==
// clang-format on

#include <audiosessiontypes.h>
#include <commctrl.h>
#include <d2d1_1.h>
#include <d3d10.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi1_3.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mfmediaengine.h>
#include <mfreadwrite.h>
#include <ocidl.h>
#include <bcrypt.h>
#include <roapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <tlhelp32.h>
#include <urlmon.h>
#include <weakreference.h>
#include <wincodec.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <windowsx.h>
#include <winstring.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <queue>
#include <random>
#include <string>
#include <vector>

EXTERN_C IMAGE_DOS_HEADER __ImageBase;
inline HINSTANCE SelfModuleInstance() {
  return reinterpret_cast<HINSTANCE>(&__ImageBase);
}

using Microsoft::WRL::ComPtr;

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

constexpr PCWSTR kWallpaperTypes[] = {L".jpg", L".jpeg", L".jfif",
                                      L".png", L".bmp",  L".webp"};
constexpr PCWSTR kLiveVideoTypes[] = {L".mp4", L".m4v", L".webm", L".mkv",
                                      L".mov", L".avi", L".wmv"};
constexpr PCWSTR kLiveGifTypes[] = {L".gif"};
constexpr size_t kWallpaperMax = 1000;

constexpr UINT WM_APP_RELOAD = WM_APP + 1;
constexpr UINT WM_APP_PICKFOLDER = WM_APP + 2;
constexpr UINT WM_APP_THUMB = WM_APP + 3;
constexpr UINT WM_APP_PICKSUBJECT = WM_APP + 4;
constexpr UINT WM_APP_STEPDONE = WM_APP + 5;
constexpr UINT WM_APP_ENSURE_ZORDER = WM_APP + 6;
constexpr UINT WM_APP_ORT_USED = WM_APP + 7;
constexpr UINT WM_APP_LIVE_HIBERNATE = WM_APP + 8;
constexpr UINT WM_APP_LIVE_WAKE = WM_APP + 9;
constexpr UINT WM_APP_SHUTDOWN = WM_APP + 10;

// How long the finished picture stays over the desktop while Windows brings
// the new wallpaper in underneath (it is visible to recordings too).
// Minimum time the finished picture stays over the desktop while Windows
// brings the new wallpaper in underneath. The audio visualizer (a child of the
// desktop) can only show once the picture is gone, so keep this short.
// How long the finished picture still covers the clock widget after the
// animation ends (the clock then shows above the still picture).
constexpr double kWidgetRevealDelaySeconds = 0.20;
// How long the finished picture stays over the desktop. The audio visualizer
// can only show once it is gone, so this is also the visualizer's delay.
// Keep it at least as long as the clock delay above.
constexpr double kWallpaperHoldSeconds = 0.60;
// Extra hold per MB of the new picture file (big pictures decode slower).
constexpr double kWallpaperHoldPerMB = 0.04;
// The hold never goes beyond this.
constexpr double kWallpaperHoldMaxSeconds = 1.0;

enum class Transition {
  Fade,
  Circle,
  Slide,
  Zoom,
  Ink,
  Slash,
  Whip,
  Glitch,
  Warp,
  Burn,
  Freeze,
  Dust,
  Random,
  Count
};
constexpr PCWSTR kTransitionNames[] = {L"Fade",   L"Circle", L"Slide",  L"Zoom",
                                       L"Ink",    L"Slash",  L"Whip",   L"Glitch",
                                       L"Warp",   L"Burn",   L"Freeze", L"Dust",
                                       L"Random"};
// Transitions that use the remembered subject cutout (C / Del in the picker).
inline bool UsesSubject(int t) {
  return t == (int)Transition::Ink || t == (int)Transition::Dust;
}

enum class PickerStyle {
  Strip,
  Fan,
  Slant,
  Cards,
  Coverflow,
  Deck,
  Flow,
  Liquid,
  Hex,
  Spiral,
  Fisheye,
  Tunnel,
  Count
};
constexpr PCWSTR kPickerStyleNames[] = {
    L"Strip", L"Fan",    L"Slant", L"Cards",  L"Coverflow", L"Deck",
    L"Flow",  L"Liquid", L"Hex",   L"Spiral", L"Fisheye",   L"Tunnel"};
// The styles that fill the whole screen (H cycles these, S the others).
constexpr bool IsFullStyle(int style) {
  return style >= (int)PickerStyle::Hex && style < (int)PickerStyle::Count;
}

struct SrwExclusiveGuard {
  SRWLOCK *lock;
  explicit SrwExclusiveGuard(SRWLOCK *l) : lock(l) {
    AcquireSRWLockExclusive(lock);
  }
  ~SrwExclusiveGuard() { ReleaseSRWLockExclusive(lock); }
  SrwExclusiveGuard(const SrwExclusiveGuard &) = delete;
  SrwExclusiveGuard &operator=(const SrwExclusiveGuard &) = delete;
};

struct SrwSharedGuard {
  SRWLOCK *lock;
  explicit SrwSharedGuard(SRWLOCK *l) : lock(l) { AcquireSRWLockShared(lock); }
  ~SrwSharedGuard() { ReleaseSRWLockShared(lock); }
  SrwSharedGuard(const SrwSharedGuard &) = delete;
  SrwSharedGuard &operator=(const SrwSharedGuard &) = delete;
};

std::atomic<bool> g_unloading{false};
std::atomic<int> g_busy{0}; // transitions running
volatile BOOL g_copyCancel = FALSE;
std::atomic<DWORD> g_mainThreadId{0};
std::atomic<bool> g_liveClassRegistered{false};
SRWLOCK g_modalLock = SRWLOCK_INIT;
HWND g_editorHwnd = nullptr;

struct TrackedThreads {
  SRWLOCK lock = SRWLOCK_INIT;
  std::vector<HANDLE> handles;
  bool stopping = false;

  void ResetForInit() {
    SrwExclusiveGuard g(&lock);
    stopping = false;
  }

  bool Spawn(LPTHREAD_START_ROUTINE proc, LPVOID param) {
    SrwExclusiveGuard g(&lock);
    if (stopping || g_unloading.load()) {
      return false;
    }
    for (size_t i = handles.size(); i-- > 0;) {
      if (WaitForSingleObject(handles[i], 0) == WAIT_OBJECT_0) {
        CloseHandle(handles[i]);
        handles[i] = handles.back();
        handles.pop_back();
      }
    }
    HANDLE h = CreateThread(nullptr, 0, proc, param, 0, nullptr);
    if (!h) {
      return false;
    }
    handles.push_back(h);
    return true;
  }

  void JoinAllAndStop() {
    std::vector<HANDLE> toJoin;
    {
      SrwExclusiveGuard g(&lock);
      stopping = true;
      toJoin.swap(handles);
    }
    for (HANDLE h : toJoin) {
      if (h) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
      }
    }
    for (;;) {
      std::vector<HANDLE> more;
      {
        SrwExclusiveGuard g(&lock);
        more.swap(handles);
      }
      if (more.empty()) {
        break;
      }
      for (HANDLE h : more) {
        if (h) {
          WaitForSingleObject(h, INFINITE);
          CloseHandle(h);
        }
      }
    }
  }
};

TrackedThreads g_trackedThreads;
std::atomic<unsigned> g_carouselGeneration{0};
// Ink look (percent), read by the transition threads.
std::atomic<int> g_inkLine{60};
std::atomic<int> g_inkGlow{50};
std::atomic<int> g_inkRibbon{70};
std::atomic<int> g_whipLight{0}; // Whip backdrop: 0 dark, 1 beige
std::atomic<int> g_whipSpin{2};  // Whip spin, in half turns
// Live wallpaper playback settings (read lock-free by live session threads).
std::atomic<bool> g_liveEnabled{false};
std::atomic<bool> g_liveMute{true};
std::atomic<int> g_liveVolume{50};
std::atomic<bool> g_livePauseFullscreen{true};
std::atomic<bool> g_livePauseBattery{true};
std::atomic<bool> g_sessionLocked{false};

// GUID_POWER_SAVING_STATUS ({E00958C0-C213-4ACE-AC77-FECCED2EEEA5})
constexpr GUID kGuidPowerSavingStatus = {
    0xE00958C0,
    0xC213,
    0x4ACE,
    {0xAC, 0x77, 0xFE, 0xCC, 0xED, 0x2E, 0xEE, 0xA5}};
HPOWERNOTIFY g_powerSavingNotify = nullptr;

HANDLE g_mutex = nullptr;
HANDLE g_thread = nullptr;
HANDLE g_stop = nullptr;
volatile HWND g_hwnd = nullptr;
std::wstring g_lastPath;
std::wstring
    g_pendingWallpaper; // (main thread only) waits for the subject dialog
// A next / previous / random pressed while a transition was still running
// (main thread only): it runs when the transition ends instead of being lost.
bool g_stepPending = false;
int g_pendingStep = 0;
// Hotkeys registered right now (main thread only), and the retries left for
// the ones that weren't (the system may not be ready at startup).
bool g_hotkeyOk[4] = {};
constexpr int kExtraHotkeyBaseId = 100;
std::vector<bool> g_extraHotkeyOk;
int g_hotkeyRetries = 0;
constexpr UINT_PTR kHotkeyRetryTimer = 1;
int g_liveRestoreRetries = 0;
constexpr UINT_PTR kLiveRestoreTimer = 2;
constexpr UINT_PTR kOrtIdleTimer = 3;
constexpr UINT_PTR kLiveHibernateTimer = 4;

struct ExtraFolderHotkey {
  std::wstring folder;
  std::wstring hotkey;
  bool navigable = true;
};

struct Config {
  std::wstring folder;
  bool folderNavigable = true;
  int transition = 1;
  int pickerStyle = 0; // 0 strip, 1 fan
  int durationMs = 700;
  int inkMs = 2400;
  int inkDropsMs = 1800;
  int slashMs = 1200;
  int whipMs = 1500;
  int glitchMs = 1100;
  int warpMs = 1300;
  int burnMs = 2200;
  int freezeMs = 2400;
  int dustMs = 2600;
  int monitors = 0; // 0 cursor, 1 primary, 2 all
  bool ambient = true;
  bool showLabel = true;
  bool showHint = true;
  bool enableLiveWallpapers = false;
  bool liveMute = true;
  int liveVolume = 50;
  bool livePauseFullscreen = true;
  bool livePauseBattery = true;
  std::wstring hotkeys[4];
  std::vector<ExtraFolderHotkey> extraFolders;
};
Config g_cfg; // (main thread only)

struct ModelCfgState {
  SRWLOCK lock = SRWLOCK_INIT;
  std::wstring modelPath = L"subcut_int8.onnx";
  bool useGpu = false;
  bool allowDownload = false;
};
ModelCfgState g_modelCfg;

// Actions: the events' order, and the hotkeys' ids (+ 1).
enum Action {
  ActionPicker = 0,
  ActionNext = 1,
  ActionPrev = 2,
  ActionRandom = 3
};

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

double NowSeconds() {
  static const LARGE_INTEGER freq = [] {
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    return f;
  }();
  LARGE_INTEGER c;
  QueryPerformanceCounter(&c);
  return (double)c.QuadPart / (double)freq.QuadPart;
}

void WaitForFrame() {
  if (FAILED(DwmFlush())) {
    Sleep(8);
  }
}

std::wstring GetSettingString(PCWSTR name) {
  PCWSTR value = Wh_GetStringSetting(name);
  std::wstring result = value ? value : L"";
  Wh_FreeStringSetting(value);
  return result;
}

std::wstring GetStoredString(PCWSTR key) {
  wchar_t buffer[1024];
  buffer[0] = 0;
  Wh_GetStringValue(key, buffer, ARRAYSIZE(buffer));
  return buffer;
}

inline void SetThreadDpiPerMonitorV2Safe() {
  if (HMODULE u32 = GetModuleHandleW(L"user32.dll")) {
    using FnSetDpiCtx = HANDLE(WINAPI *)(HANDLE);
    if (auto fn = (FnSetDpiCtx)GetProcAddress(u32, "SetThreadDpiAwarenessContext")) {
      fn(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4)));
    }
  }
}

inline UINT GetWindowDpiSafe(HWND hwnd) {
  if (HMODULE u32 = GetModuleHandleW(L"user32.dll")) {
    using FnGetDpi = UINT(WINAPI *)(HWND);
    if (auto fn = (FnGetDpi)GetProcAddress(u32, "GetDpiForWindow")) {
      const UINT dpi = hwnd ? fn(hwnd) : 0;
      if (dpi >= 24) {
        return dpi;
      }
    }
  }
  HDC dc = GetDC(hwnd);
  const int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
  if (dc) {
    ReleaseDC(hwnd, dc);
  }
  return dpi >= 24 ? (UINT)dpi : 96u;
}

inline PCWSTR PickUiFontFamily(IDWriteFactory *dwrite) {
  ComPtr<IDWriteFontCollection> col;
  if (dwrite && SUCCEEDED(dwrite->GetSystemFontCollection(col.GetAddressOf(), FALSE)) &&
      col) {
    UINT32 idx = 0;
    BOOL exists = FALSE;
    if (SUCCEEDED(col->FindFamilyName(L"Segoe UI Variable Text", &idx, &exists)) &&
        exists) {
      return L"Segoe UI Variable Text";
    }
  }
  return L"Segoe UI";
}

// ---------------------------------------------------------------------------
// Hotkeys: "Ctrl+Alt+Shift+Right"
// ---------------------------------------------------------------------------

bool ParseHotkey(const std::wstring &text, UINT *mods, UINT *vk) {
  *mods = 0;
  *vk = 0;
  size_t start = 0;
  while (start <= text.size()) {
    size_t end = text.find(L'+', start);
    if (end == std::wstring::npos) {
      end = text.size();
    }
    std::wstring token = text.substr(start, end - start);
    start = end + 1;
    // trim + lower
    while (!token.empty() && iswspace(token.front()))
      token.erase(0, 1);
    while (!token.empty() && iswspace(token.back()))
      token.pop_back();
    for (auto &ch : token)
      ch = (wchar_t)towlower(ch);
    if (token.empty()) {
      continue;
    }
    if (token == L"ctrl" || token == L"control") {
      *mods |= MOD_CONTROL;
    } else if (token == L"alt") {
      *mods |= MOD_ALT;
    } else if (token == L"shift") {
      *mods |= MOD_SHIFT;
    } else if (token == L"win" || token == L"windows" || token == L"super") {
      *mods |= MOD_WIN;
    } else if (token.size() == 1 && ((token[0] >= L'a' && token[0] <= L'z') ||
                                     (token[0] >= L'0' && token[0] <= L'9'))) {
      *vk = (UINT)towupper(token[0]);
    } else if (token[0] == L'f' && token.size() >= 2 && iswdigit(token[1])) {
      int n = _wtoi(token.c_str() + 1);
      if (n >= 1 && n <= 24) {
        *vk = VK_F1 + n - 1;
      }
    } else if (token == L"left") {
      *vk = VK_LEFT;
    } else if (token == L"right") {
      *vk = VK_RIGHT;
    } else if (token == L"up") {
      *vk = VK_UP;
    } else if (token == L"down") {
      *vk = VK_DOWN;
    } else if (token == L"space") {
      *vk = VK_SPACE;
    } else if (token == L"enter" || token == L"return") {
      *vk = VK_RETURN;
    } else if (token == L"tab") {
      *vk = VK_TAB;
    } else if (token == L"home") {
      *vk = VK_HOME;
    } else if (token == L"end") {
      *vk = VK_END;
    } else if (token == L"pageup") {
      *vk = VK_PRIOR;
    } else if (token == L"pagedown") {
      *vk = VK_NEXT;
    } else if (token == L"insert") {
      *vk = VK_INSERT;
    } else if (token == L"delete") {
      *vk = VK_DELETE;
    }
  }
  return *vk != 0;
}

// Registers the hotkeys that aren't registered yet. Returns how many failed.
int TryRegisterHotkeys(bool log) {
  int failed = 0;
  for (int i = 0; i < 4; i++) {
    UINT mods, vk;
    if (g_hotkeyOk[i] || g_cfg.hotkeys[i].empty() ||
        !ParseHotkey(g_cfg.hotkeys[i], &mods, &vk)) {
      continue;
    }
    if (RegisterHotKey(g_hwnd, i + 1, mods | MOD_NOREPEAT, vk)) {
      g_hotkeyOk[i] = true;
    } else {
      failed++;
      if (log) {
        Wh_Log(L"Could not register hotkey \"%s\" (already used by "
               L"another program?)",
               g_cfg.hotkeys[i].c_str());
      }
    }
  }
  for (size_t i = 0; i < g_cfg.extraFolders.size(); i++) {
    UINT mods, vk;
    if ((i < g_extraHotkeyOk.size() && g_extraHotkeyOk[i]) ||
        g_cfg.extraFolders[i].folder.empty() ||
        g_cfg.extraFolders[i].hotkey.empty() ||
        !ParseHotkey(g_cfg.extraFolders[i].hotkey, &mods, &vk)) {
      continue;
    }
    if (RegisterHotKey(g_hwnd, kExtraHotkeyBaseId + (int)i,
                       mods | MOD_NOREPEAT, vk)) {
      if (i < g_extraHotkeyOk.size()) {
        g_extraHotkeyOk[i] = true;
      }
    } else {
      failed++;
      if (log) {
        Wh_Log(L"Could not register extra folder hotkey \"%s\" (already used "
               L"by another program?)",
               g_cfg.extraFolders[i].hotkey.c_str());
      }
    }
  }
  return failed;
}

void RegisterHotkeys() {
  KillTimer(g_hwnd, kHotkeyRetryTimer);
  for (int i = 0; i < 4; i++) {
    UnregisterHotKey(g_hwnd, i + 1);
    g_hotkeyOk[i] = false;
  }
  for (size_t i = 0; i < g_extraHotkeyOk.size(); i++) {
    UnregisterHotKey(g_hwnd, kExtraHotkeyBaseId + (int)i);
  }
  g_extraHotkeyOk.assign(g_cfg.extraFolders.size(), false);
  if (TryRegisterHotkeys(true) > 0) {
    // Try again every 3 s for a minute (e.g. the system wasn't ready).
    g_hotkeyRetries = 20;
    SetTimer(g_hwnd, kHotkeyRetryTimer, 3000, nullptr);
  }
}

// ---------------------------------------------------------------------------
// Config
// ---------------------------------------------------------------------------

void LoadLivePlaybackSettings() {
  g_liveEnabled = Wh_GetIntSetting(L"liveWallpapers.enableLiveWallpapers") != 0;
  const int storedMute = Wh_GetIntValue(L"pickedLiveMute", -1);
  g_liveMute = storedMute >= 0
                   ? (storedMute != 0)
                   : (Wh_GetIntSetting(L"liveWallpapers.liveMute") != 0);
  g_liveVolume =
      std::clamp(Wh_GetIntSetting(L"liveWallpapers.liveVolume"), 0, 100);
  g_livePauseFullscreen =
      Wh_GetIntSetting(L"liveWallpapers.livePauseFullscreen") != 0;
  g_livePauseBattery =
      Wh_GetIntSetting(L"liveWallpapers.livePauseBattery") != 0;
}

void LoadConfig() {
  g_cfg.folder = GetStoredString(L"pickedFolder");
  if (g_cfg.folder.empty()) {
    g_cfg.folder = GetSettingString(L"folder");
  }
  g_cfg.folderNavigable = Wh_GetIntSetting(L"folderNavigable") != 0;
  const int stored = Wh_GetIntValue(L"pickedTransition", -1);
  if (stored >= 0 && stored < (int)Transition::Count) {
    g_cfg.transition = stored;
  } else {
    const std::wstring t = GetSettingString(L"transitionSettings.transition");
    g_cfg.transition = t == L"fade"     ? 0
                       : t == L"slide"  ? 2
                       : t == L"zoom"   ? 3
                       : t == L"ink"    ? 4
                       : t == L"slash"  ? 5
                       : t == L"whip"   ? 6
                       : t == L"glitch" ? 7
                       : t == L"warp"   ? 8
                       : t == L"burn"   ? 9
                       : t == L"freeze" ? 10
                       : t == L"dust"   ? 11
                       : t == L"random" ? (int)Transition::Random
                                        : 1;
  }
  const int storedStyle = Wh_GetIntValue(L"pickedStyle", -1);
  if (storedStyle >= 0 && storedStyle < (int)PickerStyle::Count) {
    g_cfg.pickerStyle = storedStyle;
  } else {
    const std::wstring ps = GetSettingString(L"pickerStyle");
    g_cfg.pickerStyle = ps == L"fan"         ? (int)PickerStyle::Fan
                        : ps == L"slant"     ? (int)PickerStyle::Slant
                        : ps == L"cards"     ? (int)PickerStyle::Cards
                        : ps == L"coverflow" ? (int)PickerStyle::Coverflow
                        : ps == L"deck"      ? (int)PickerStyle::Deck
                        : ps == L"flow"      ? (int)PickerStyle::Flow
                        : ps == L"liquid"    ? (int)PickerStyle::Liquid
                        : ps == L"hex"       ? (int)PickerStyle::Hex
                        : ps == L"spiral"    ? (int)PickerStyle::Spiral
                        : ps == L"fisheye"   ? (int)PickerStyle::Fisheye
                        : ps == L"tunnel"    ? (int)PickerStyle::Tunnel
                                             : 0;
  }
  g_cfg.durationMs = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.transitionDurations.duration"), 0,
      5000);
  g_cfg.inkMs = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.transitionDurations.inkDuration"),
      300, 10000);
  g_cfg.inkDropsMs = std::clamp(
      Wh_GetIntSetting(
          L"transitionSettings.transitionDurations.inkDropsDuration"),
      300, 10000);
  g_cfg.slashMs = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.transitionDurations.slashDuration"),
      300, 10000);
  g_cfg.whipMs = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.transitionDurations.whipDuration"),
      300, 10000);
  g_cfg.glitchMs = std::clamp(
      Wh_GetIntSetting(
          L"transitionSettings.transitionDurations.glitchDuration"),
      300, 10000);
  g_cfg.warpMs = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.transitionDurations.warpDuration"),
      300, 10000);
  g_cfg.burnMs = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.transitionDurations.burnDuration"),
      300, 10000);
  g_cfg.freezeMs = std::clamp(
      Wh_GetIntSetting(
          L"transitionSettings.transitionDurations.freezeDuration"),
      300, 10000);
  g_cfg.dustMs = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.transitionDurations.dustDuration"),
      300, 10000);
  g_whipLight =
      GetSettingString(L"transitionSettings.whipBackdrop") == L"beige" ? 1 : 0;
  g_whipSpin = std::clamp(
      (_wtoi(GetSettingString(L"transitionSettings.whipSpin").c_str()) + 90) /
          180,
      1, 8);
  g_inkLine = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.inkLineWidth"), 10, 300);
  g_inkGlow =
      std::clamp(Wh_GetIntSetting(L"transitionSettings.inkGlow"), 0, 300);
  g_inkRibbon = std::clamp(
      Wh_GetIntSetting(L"transitionSettings.inkRibbonWidth"), 20, 300);
  const std::wstring m = GetSettingString(L"monitors");
  g_cfg.monitors = m == L"primary" ? 1 : m == L"all" ? 2 : 0;
  g_cfg.ambient = Wh_GetIntSetting(L"ambient") != 0;
  g_cfg.showLabel = Wh_GetIntSetting(L"showFileLabel") != 0;
  g_cfg.showHint = Wh_GetIntSetting(L"showKeybindGuide") != 0;
  LoadLivePlaybackSettings();
  g_cfg.enableLiveWallpapers = g_liveEnabled.load();
  g_cfg.liveMute = g_liveMute.load();
  g_cfg.liveVolume = g_liveVolume.load();
  g_cfg.livePauseFullscreen = g_livePauseFullscreen.load();
  g_cfg.livePauseBattery = g_livePauseBattery.load();
  {
    const std::wstring cp = GetSettingString(L"cutoutModelPath");
    const bool ug = Wh_GetIntSetting(L"cutoutUseGpu") != 0;
    const bool adl = Wh_GetIntSetting(L"allowModelDownload") != 0;
    SrwExclusiveGuard modelGuard(&g_modelCfg.lock);
    g_modelCfg.modelPath = cp;
    g_modelCfg.useGpu = ug;
    g_modelCfg.allowDownload = adl;
  }
  g_cfg.hotkeys[ActionPicker] = GetSettingString(L"hotkeys.hotkeyPicker");
  g_cfg.hotkeys[ActionNext] = GetSettingString(L"hotkeys.hotkeyNext");
  g_cfg.hotkeys[ActionPrev] = GetSettingString(L"hotkeys.hotkeyPrev");
  g_cfg.hotkeys[ActionRandom] = GetSettingString(L"hotkeys.hotkeyRandom");
  g_cfg.extraFolders.clear();
  for (int i = 0; i < 64; i++) {
    PCWSTR f = Wh_GetStringSetting(L"extraFolders[%d].folder", i);
    PCWSTR hk = Wh_GetStringSetting(L"extraFolders[%d].hotkey", i);
    std::wstring folderStr = f ? f : L"";
    std::wstring hotkeyStr = hk ? hk : L"";
    Wh_FreeStringSetting(f);
    Wh_FreeStringSetting(hk);
    if (folderStr.empty() && hotkeyStr.empty()) {
      if (i > 0) {
        break;
      }
      continue;
    }
    if (!folderStr.empty()) {
      bool nav = Wh_GetIntSetting(L"extraFolders[%d].navigable", i) != 0;
      g_cfg.extraFolders.push_back(
          {std::move(folderStr), std::move(hotkeyStr), nav});
    }
  }
}

std::vector<std::wstring> GetNavigableFolders() {
  std::vector<std::wstring> nav;
  if (g_cfg.folderNavigable && !g_cfg.folder.empty()) {
    nav.push_back(g_cfg.folder);
  }
  for (const auto &ef : g_cfg.extraFolders) {
    if (ef.navigable && !ef.folder.empty()) {
      bool dup = false;
      for (const auto &existing : nav) {
        if (_wcsicmp(existing.c_str(), ef.folder.c_str()) == 0) {
          dup = true;
          break;
        }
      }
      if (!dup) {
        nav.push_back(ef.folder);
      }
    }
  }
  return nav;
}

bool HasMultipleNavigableFolders() {
  return GetNavigableFolders().size() > 1;
}

// ---------------------------------------------------------------------------
// Live wallpaper format detection & first-frame cache
// ---------------------------------------------------------------------------

bool IsVideoPath(const std::wstring &path) {
  PCWSTR ext = PathFindExtensionW(path.c_str());
  if (!ext || !*ext) {
    return false;
  }
  for (PCWSTR type : kLiveVideoTypes) {
    if (_wcsicmp(ext, type) == 0) {
      return true;
    }
  }
  return false;
}

bool IsGifPath(const std::wstring &path) {
  PCWSTR ext = PathFindExtensionW(path.c_str());
  if (!ext || !*ext) {
    return false;
  }
  for (PCWSTR type : kLiveGifTypes) {
    if (_wcsicmp(ext, type) == 0) {
      return true;
    }
  }
  return false;
}

bool IsLiveExtension(const std::wstring &path) {
  return IsVideoPath(path) || IsGifPath(path);
}

bool IsAnimatedImageFile(IWICImagingFactory *wic, const std::wstring &path) {
  if (!wic) {
    return false;
  }
  ComPtr<IWICBitmapDecoder> decoder;
  UINT count = 0;
  if (SUCCEEDED(wic->CreateDecoderFromFilename(
          path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
          decoder.GetAddressOf())) &&
      SUCCEEDED(decoder->GetFrameCount(&count))) {
    return count > 1;
  }
  return false;
}

bool IsLiveWallpaperOrAnimated(const std::wstring &path) {
  if (IsVideoPath(path)) {
    return true;
  }
  PCWSTR ext = PathFindExtensionW(path.c_str());
  if (!ext) {
    return false;
  }
  if (_wcsicmp(ext, L".gif") == 0 || _wcsicmp(ext, L".webp") == 0) {
    ComPtr<IWICImagingFactory> wic;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.GetAddressOf())))) {
      return IsAnimatedImageFile(wic.Get(), path);
    }
    return _wcsicmp(ext, L".gif") == 0;
  }
  return false;
}

// ---------------------------------------------------------------------------
// The pictures in a folder, sorted as Explorer sorts them
// ---------------------------------------------------------------------------

std::vector<std::wstring> ListWallpapersUncached(const std::wstring &folder,
                                                 bool includeLive);

// (main thread only) The last list, reused while the folder is unchanged (its
// last-write time moves when pictures are added, removed or renamed).
std::wstring g_listFolder;
FILETIME g_listStamp{};
std::vector<std::wstring> g_listCache;
bool g_listIncludeLive = false;
bool g_listValid = false;

std::vector<std::wstring> ListWallpapers(const std::wstring &folder) {
  WIN32_FILE_ATTRIBUTE_DATA attr{};
  const bool known =
      !folder.empty() &&
      GetFileAttributesEx(folder.c_str(), GetFileExInfoStandard, &attr);
  const bool includeLive = g_cfg.enableLiveWallpapers;
  if (known && g_listValid && g_listIncludeLive == includeLive &&
      _wcsicmp(g_listFolder.c_str(), folder.c_str()) == 0 &&
      CompareFileTime(&g_listStamp, &attr.ftLastWriteTime) == 0) {
    return g_listCache;
  }
  std::vector<std::wstring> paths =
      ListWallpapersUncached(folder, includeLive);
  g_listValid = known;
  if (known) {
    g_listFolder = folder;
    g_listStamp = attr.ftLastWriteTime;
    g_listIncludeLive = includeLive;
    g_listCache = paths;
  }
  return paths;
}

std::vector<std::wstring> ListWallpapersUncached(const std::wstring &folder,
                                                 bool includeLive) {
  std::vector<std::wstring> paths;
  std::wstring currentFolder;
  if (folder.empty()) {
    return paths;
  }
  const std::wstring base = folder.back() == L'\\' ? folder : folder + L"\\";
  WIN32_FIND_DATA data;
  HANDLE find = FindFirstFileEx((base + L"*").c_str(), FindExInfoBasic, &data,
                                FindExSearchNameMatch, nullptr,
                                FIND_FIRST_EX_LARGE_FETCH);
  if (find == INVALID_HANDLE_VALUE) {
    return paths;
  }
  do {
    if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      continue;
    }
    PCWSTR extension = PathFindExtension(data.cFileName);
    bool match = false;
    for (PCWSTR type : kWallpaperTypes) {
      if (_wcsicmp(extension, type) == 0) {
        match = true;
        break;
      }
    }
    if (!match && includeLive) {
      for (PCWSTR type : kLiveVideoTypes) {
        if (_wcsicmp(extension, type) == 0) {
          match = true;
          break;
        }
      }
      if (!match) {
        for (PCWSTR type : kLiveGifTypes) {
          if (_wcsicmp(extension, type) == 0) {
            match = true;
            break;
          }
        }
      }
    }
    if (match) {
      paths.push_back(base + data.cFileName);
    }
  } while (paths.size() < kWallpaperMax && FindNextFile(find, &data));
  FindClose(find);
  std::sort(paths.begin(), paths.end(),
            [](const std::wstring &a, const std::wstring &b) {
              return StrCmpLogicalW(a.c_str(), b.c_str()) < 0;
            });
  return paths;
}

// ---------------------------------------------------------------------------
// Windows' wallpaper of a monitor
// ---------------------------------------------------------------------------

bool MonitorIdFor(IDesktopWallpaper *wallpaper, const RECT &monitor,
                  std::wstring *id) {
  UINT count = 0;
  wallpaper->GetMonitorDevicePathCount(&count);
  for (UINT i = 0; i < count; i++) {
    PWSTR path = nullptr;
    RECT rect{};
    if (SUCCEEDED(wallpaper->GetMonitorDevicePathAt(i, &path)) && path) {
      if (SUCCEEDED(wallpaper->GetMonitorRECT(path, &rect)) &&
          EqualRect(&rect, &monitor)) {
        *id = path;
        CoTaskMemFree(path);
        return true;
      }
      CoTaskMemFree(path);
    }
  }
  return false;
}

void SetMonitorWallpaper(const RECT &monitor, PCWSTR path) {
  ComPtr<IDesktopWallpaper> wallpaper;
  if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                              IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
    return;
  }
  std::wstring id;
  if (MonitorIdFor(wallpaper.Get(), monitor, &id)) {
    wallpaper->SetWallpaper(id.c_str(), path);
    return;
  }
  // (Not matched: with a single monitor it's that one; otherwise the
  // others' wallpapers stay as they are.)
  UINT count = 0;
  wallpaper->GetMonitorDevicePathCount(&count);
  if (count == 1) {
    wallpaper->SetWallpaper(nullptr, path);
  }
}

std::wstring CurrentWallpaperPath(const RECT &monitor) {
  std::wstring result;
  ComPtr<IDesktopWallpaper> wallpaper;
  if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                              IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
    return result;
  }
  std::wstring id;
  const bool found = MonitorIdFor(wallpaper.Get(), monitor, &id);
  PWSTR path = nullptr;
  if (SUCCEEDED(wallpaper->GetWallpaper(found ? id.c_str() : nullptr, &path)) &&
      path) {
    result = path;
    CoTaskMemFree(path);
  }
  return result;
}

// ---------------------------------------------------------------------------
// Live wallpaper frame-0 cache & Media Foundation metadata helpers
// ---------------------------------------------------------------------------

inline unsigned long long Fnv1a64(unsigned long long h, const void *data,
                                  size_t bytes) {
  const uint8_t *p = (const uint8_t *)data;
  for (size_t i = 0; i < bytes; i++) {
    h ^= p[i];
    h *= 1099511628211ull;
  }
  return h;
}

std::wstring HashToHex16(unsigned long long h) {
  static const wchar_t *hex = L"0123456789abcdef";
  std::wstring s;
  s.reserve(16);
  for (int shift = 60; shift >= 0; shift -= 4) {
    s += hex[(h >> shift) & 15];
  }
  return s;
}

std::wstring MonitorStableKey(const RECT &monitor, bool *outHasDevId = nullptr) {
  std::wstring ident;
  bool hasDevId = false;
  {
    ComPtr<IDesktopWallpaper> wallpaper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
      std::wstring devId;
      if (MonitorIdFor(wallpaper.Get(), monitor, &devId) && !devId.empty()) {
        ident = devId;
        hasDevId = true;
      }
    }
  }
  if (outHasDevId) {
    *outHasDevId = hasDevId;
  }
  if (ident.empty()) {
    wchar_t buf[128];
    _snwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, L"rect:%ld,%ld,%ld,%ld",
                 monitor.left, monitor.top, monitor.right, monitor.bottom);
    ident = buf;
  }
  unsigned long long h = 1469598103934665603ull;
  for (wchar_t ch : ident) {
    wchar_t lc = (wchar_t)towlower(ch);
    h = Fnv1a64(h, &lc, sizeof(lc));
  }
  return L"liveMon_" + HashToHex16(h);
}

std::wstring GetModStorageDir() {
  wchar_t buf[1024]{};
  const size_t len = Wh_GetModStoragePath(buf, ARRAYSIZE(buf));
  if (len == 0 || len >= ARRAYSIZE(buf)) {
    return L"";
  }
  CreateDirectoryW(buf, nullptr);
  return std::wstring(buf);
}

std::wstring LiveFramesDir() {
  const std::wstring base = GetModStorageDir();
  if (base.empty()) {
    return L"";
  }
  const std::wstring dir = base + L"\\live_frames";
  SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
  return dir;
}

std::wstring LiveFrameCachePath(const std::wstring &mediaPath) {
  std::wstring dir = LiveFramesDir();
  if (dir.empty() || mediaPath.empty()) {
    return L"";
  }
  unsigned long long h = 1469598103934665603ull;
  for (wchar_t ch : mediaPath) {
    wchar_t lc = (wchar_t)towlower(ch);
    h = Fnv1a64(h, &lc, sizeof(lc));
  }
  WIN32_FILE_ATTRIBUTE_DATA attr{};
  if (GetFileAttributesExW(mediaPath.c_str(), GetFileExInfoStandard, &attr)) {
    h = Fnv1a64(h, &attr.nFileSizeLow, sizeof(attr.nFileSizeLow));
    h = Fnv1a64(h, &attr.nFileSizeHigh, sizeof(attr.nFileSizeHigh));
    h = Fnv1a64(h, &attr.ftLastWriteTime, sizeof(attr.ftLastWriteTime));
  }
  return dir + L"\\" + HashToHex16(h) + L".jpg";
}

// Prune oldest files in a cache folder once file count or total bytes exceed caps.
static void PruneCacheDirLru(const std::wstring &dir, size_t maxFiles,
                             uint64_t maxBytes,
                             const std::wstring &keepPath = L"") {
  if (dir.empty()) {
    return;
  }
  struct Entry {
    std::wstring path;
    uint64_t size;
    uint64_t mtime;
  };
  std::vector<Entry> entries;
  size_t totalCount = 0;
  uint64_t totalBytes = 0;
  WIN32_FIND_DATAW fd{};
  HANDLE hFind = FindFirstFileW((dir + L"\\*").c_str(), &fd);
  if (hFind == INVALID_HANDLE_VALUE) {
    return;
  }
  do {
    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      continue;
    }
    const std::wstring full = dir + L"\\" + fd.cFileName;
    const uint64_t sz = ((uint64_t)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
    totalCount++;
    totalBytes += sz;
    if (!keepPath.empty() && _wcsicmp(full.c_str(), keepPath.c_str()) == 0) {
      continue;
    }
    const uint64_t mt = ((uint64_t)fd.ftLastWriteTime.dwHighDateTime << 32) |
                        fd.ftLastWriteTime.dwLowDateTime;
    entries.push_back({full, sz, mt});
  } while (FindNextFileW(hFind, &fd));
  FindClose(hFind);

  if (totalCount <= maxFiles && totalBytes <= maxBytes) {
    return;
  }
  std::sort(entries.begin(), entries.end(),
            [](const Entry &a, const Entry &b) { return a.mtime < b.mtime; });
  for (const Entry &e : entries) {
    if (totalCount <= maxFiles && totalBytes <= maxBytes) {
      break;
    }
    if (DeleteFileW(e.path.c_str())) {
      totalBytes = totalBytes >= e.size ? (totalBytes - e.size) : 0;
      totalCount = totalCount > 0 ? (totalCount - 1) : 0;
    }
  }
}

struct ScopedMF {
  bool ok = false;
  ScopedMF() { ok = SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_LITE)); }
  void Shutdown() {
    if (ok) {
      MFShutdown();
      ok = false;
    }
  }
  ~ScopedMF() { Shutdown(); }
};

bool SaveBGRAImage(IWICImagingFactory *wic, const uint32_t *pixels, UINT width,
                   UINT height, const std::wstring &outPath, bool asJpeg) {
  if (!wic || !pixels || !width || !height || outPath.empty()) {
    return false;
  }
  const std::wstring tmpPath = outPath + L".tmp";
  bool ok = false;
  std::vector<BYTE> bgrBuf;
  if (asJpeg) {
    const size_t nPix = (size_t)width * height;
    bgrBuf.resize(nPix * 3);
    for (size_t i = 0; i < nPix; ++i) {
      const uint32_t px = pixels[i];
      bgrBuf[i * 3 + 0] = (BYTE)(px & 0xFF);
      bgrBuf[i * 3 + 1] = (BYTE)((px >> 8) & 0xFF);
      bgrBuf[i * 3 + 2] = (BYTE)((px >> 16) & 0xFF);
    }
  }
  {
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> encoder;
    ComPtr<IWICBitmapFrameEncode> frame;
    ComPtr<IPropertyBag2> props;
    const GUID container =
        asJpeg ? GUID_ContainerFormatJpeg : GUID_ContainerFormatPng;
    if (SUCCEEDED(wic->CreateStream(stream.GetAddressOf())) &&
        SUCCEEDED(stream->InitializeFromFilename(tmpPath.c_str(),
                                                 GENERIC_WRITE)) &&
        SUCCEEDED(wic->CreateEncoder(container, nullptr,
                                     encoder.GetAddressOf())) &&
        SUCCEEDED(
            encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) &&
        SUCCEEDED(encoder->CreateNewFrame(frame.GetAddressOf(),
                                          asJpeg ? props.GetAddressOf()
                                                 : nullptr))) {
      if (asJpeg && props) {
        PROPBAG2 opt{};
        opt.pstrName = const_cast<LPOLESTR>(L"ImageQuality");
        VARIANT var{};
        VariantInit(&var);
        var.vt = VT_R4;
        var.fltVal = 0.94f;
        props->Write(1, &opt, &var);
      }
      if (SUCCEEDED(frame->Initialize(asJpeg ? props.Get() : nullptr)) &&
          SUCCEEDED(frame->SetSize(width, height))) {
        WICPixelFormatGUID wantFmt = asJpeg ? GUID_WICPixelFormat24bppBGR
                                            : GUID_WICPixelFormat32bppBGRA;
        WICPixelFormatGUID fmt = wantFmt;
        const UINT stride = width * (asJpeg ? 3u : 4u);
        BYTE *dataPtr = asJpeg ? bgrBuf.data() : (BYTE *)pixels;
        if (SUCCEEDED(frame->SetPixelFormat(&fmt)) &&
            IsEqualGUID(fmt, wantFmt) &&
            SUCCEEDED(frame->WritePixels(height, stride, stride * height,
                                         dataPtr)) &&
            SUCCEEDED(frame->Commit()) && SUCCEEDED(encoder->Commit())) {
          ok = true;
        }
      }
    }
  }
  if (ok) {
    if (!MoveFileExW(tmpPath.c_str(), outPath.c_str(),
                     MOVEFILE_REPLACE_EXISTING)) {
      DeleteFileW(tmpPath.c_str());
      return false;
    }
    return true;
  }
  DeleteFileW(tmpPath.c_str());
  return false;
}

bool ExtractVideoFrame0ToPng(IWICImagingFactory *wic,
                             const std::wstring &videoPath,
                             const std::wstring &outPath) {
  ScopedMF mf;
  if (!mf.ok) {
    return false;
  }
  ComPtr<IMFAttributes> attrs;
  if (FAILED(MFCreateAttributes(attrs.GetAddressOf(), 2))) {
    return false;
  }
  attrs->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE);
  attrs->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, TRUE);
  ComPtr<IMFSourceReader> reader;
  if (FAILED(MFCreateSourceReaderFromURL(videoPath.c_str(), attrs.Get(),
                                         reader.GetAddressOf()))) {
    return false;
  }
  reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS, FALSE);
  reader->SetStreamSelection(MF_SOURCE_READER_FIRST_VIDEO_STREAM, TRUE);
  ComPtr<IMFMediaType> rgbType;
  if (FAILED(MFCreateMediaType(rgbType.GetAddressOf()))) {
    return false;
  }
  rgbType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
  rgbType->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);
  if (FAILED(reader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM,
                                         nullptr, rgbType.Get()))) {
    return false;
  }
  ComPtr<IMFSample> sample;
  for (int tries = 0; tries < 60; tries++) {
    DWORD flags = 0;
    ComPtr<IMFSample> s;
    HRESULT hr = reader->ReadSample(MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0,
                                    nullptr, &flags, nullptr, s.GetAddressOf());
    if (FAILED(hr) || (flags & MF_SOURCE_READERF_ERROR) ||
        (flags & MF_SOURCE_READERF_ENDOFSTREAM)) {
      break;
    }
    if (s) {
      sample = s;
      break;
    }
  }
  if (!sample) {
    return false;
  }
  ComPtr<IMFMediaType> curType;
  if (FAILED(reader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM,
                                         curType.GetAddressOf()))) {
    return false;
  }
  UINT32 codedW = 0, codedH = 0;
  if (FAILED(MFGetAttributeSize(curType.Get(), MF_MT_FRAME_SIZE, &codedW,
                                &codedH)) ||
      !codedW || !codedH) {
    return false;
  }
  UINT32 dispX = 0, dispY = 0, dispW = codedW, dispH = codedH;
  MFVideoArea area{};
  if (SUCCEEDED(curType->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE,
                                 (UINT8 *)&area, sizeof(area), nullptr)) &&
      area.Area.cx > 0 && area.Area.cy > 0 && area.OffsetX.value >= 0 &&
      area.OffsetY.value >= 0 &&
      (UINT32)(area.OffsetX.value + area.Area.cx) <= codedW &&
      (UINT32)(area.OffsetY.value + area.Area.cy) <= codedH) {
    dispX = (UINT32)area.OffsetX.value;
    dispY = (UINT32)area.OffsetY.value;
    dispW = (UINT32)area.Area.cx;
    dispH = (UINT32)area.Area.cy;
  }
  INT32 defStride = (INT32)codedW * 4;
  UINT32 rawStride = 0;
  if (SUCCEEDED(curType->GetUINT32(MF_MT_DEFAULT_STRIDE, &rawStride))) {
    defStride = (INT32)rawStride;
  }
  ComPtr<IMFMediaBuffer> buf;
  if (FAILED(sample->ConvertToContiguousBuffer(buf.GetAddressOf()))) {
    return false;
  }
  std::vector<uint32_t> pixels((size_t)dispW * dispH);
  ComPtr<IMF2DBuffer> buf2d;
  if (SUCCEEDED(buf.As(&buf2d))) {
    BYTE *scan0 = nullptr;
    LONG pitch = 0;
    if (FAILED(buf2d->Lock2D(&scan0, &pitch)) || !scan0) {
      return false;
    }
    for (UINT32 y = 0; y < dispH; y++) {
      const uint32_t *src =
          (const uint32_t *)(scan0 + (ptrdiff_t)(dispY + y) * pitch) + dispX;
      uint32_t *dst = pixels.data() + (size_t)y * dispW;
      for (UINT32 x = 0; x < dispW; x++) {
        dst[x] = src[x] | 0xFF000000u;
      }
    }
    buf2d->Unlock2D();
  } else {
    BYTE *data = nullptr;
    DWORD curLen = 0;
    if (FAILED(buf->Lock(&data, nullptr, &curLen)) || !data) {
      return false;
    }
    const LONG pitch = defStride;
    BYTE *base = pitch >= 0 ? data : data + (ptrdiff_t)(codedH - 1) * (-pitch);
    const DWORD needed = (DWORD)((size_t)codedH * (size_t)std::abs(pitch));
    if (curLen >= needed) {
      for (UINT32 y = 0; y < dispH; y++) {
        const uint32_t *src =
            (const uint32_t *)(base + (ptrdiff_t)(dispY + y) * pitch) + dispX;
        uint32_t *dst = pixels.data() + (size_t)y * dispW;
        for (UINT32 x = 0; x < dispW; x++) {
          dst[x] = src[x] | 0xFF000000u;
        }
      }
    } else {
      buf->Unlock();
      return false;
    }
    buf->Unlock();
  }
  return SaveBGRAImage(wic, pixels.data(), dispW, dispH, outPath, true);
}

bool ExtractImageFrame0ToPng(IWICImagingFactory *wic,
                             const std::wstring &imgPath,
                             const std::wstring &outPath) {
  if (!wic) {
    return false;
  }
  ComPtr<IWICBitmapDecoder> decoder;
  ComPtr<IWICBitmapFrameDecode> frame;
  ComPtr<IWICFormatConverter> converter;
  UINT w = 0, h = 0;
  if (FAILED(wic->CreateDecoderFromFilename(
          imgPath.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
          decoder.GetAddressOf())) ||
      FAILED(decoder->GetFrame(0, frame.GetAddressOf())) ||
      FAILED(frame->GetSize(&w, &h)) || !w || !h ||
      FAILED(wic->CreateFormatConverter(converter.GetAddressOf())) ||
      FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeMedianCut))) {
    return false;
  }
  std::vector<uint32_t> pixels((size_t)w * h);
  if (FAILED(converter->CopyPixels(nullptr, w * 4, (UINT)(pixels.size() * 4),
                                   (BYTE *)pixels.data()))) {
    return false;
  }
  for (uint32_t &px : pixels) {
    const uint32_t a = px >> 24;
    if (a == 0) {
      px = 0xFF000000u;
    } else if (a < 255) {
      const uint32_t r = (((px >> 16) & 0xFF) * a) / 255;
      const uint32_t g = (((px >> 8) & 0xFF) * a) / 255;
      const uint32_t b = ((px & 0xFF) * a) / 255;
      px = 0xFF000000u | (r << 16) | (g << 8) | b;
    }
  }
  return SaveBGRAImage(wic, pixels.data(), w, h, outPath, true);
}

SRWLOCK g_liveExtractLock = SRWLOCK_INIT;

std::wstring EnsureLiveFirstFrameFile(const std::wstring &mediaPath) {
  if (mediaPath.empty()) {
    return L"";
  }
  const std::wstring outPath = LiveFrameCachePath(mediaPath);
  if (outPath.empty()) {
    return L"";
  }
  if (PathFileExistsW(outPath.c_str())) {
    return outPath;
  }
  bool ok = false;
  {
    SrwExclusiveGuard extractGuard(&g_liveExtractLock);
    if (PathFileExistsW(outPath.c_str())) {
      return outPath;
    }
    ComPtr<IWICImagingFactory> wic;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.GetAddressOf())))) {
      if (IsVideoPath(mediaPath)) {
        ok = ExtractVideoFrame0ToPng(wic.Get(), mediaPath, outPath);
      } else {
        ok = ExtractImageFrame0ToPng(wic.Get(), mediaPath, outPath);
      }
    }
  }
  if (ok) {
    PruneCacheDirLru(LiveFramesDir(), 16, 24ULL * 1024 * 1024, outPath);
  }
  return ok ? outPath : L"";
}

bool GetVideoDimensions(const std::wstring &videoPath, UINT *outW,
                        UINT *outH) {
  *outW = 0;
  *outH = 0;
  const std::wstring cached = LiveFrameCachePath(videoPath);
  if (!cached.empty() && PathFileExistsW(cached.c_str())) {
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.GetAddressOf()))) &&
        SUCCEEDED(wic->CreateDecoderFromFilename(
            cached.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnDemand, decoder.GetAddressOf())) &&
        SUCCEEDED(decoder->GetFrame(0, frame.GetAddressOf())) &&
        SUCCEEDED(frame->GetSize(outW, outH)) && *outW && *outH) {
      return true;
    }
  }
  ScopedMF mf;
  if (!mf.ok) {
    return false;
  }
  ComPtr<IMFSourceReader> reader;
  ComPtr<IMFMediaType> type;
  if (FAILED(MFCreateSourceReaderFromURL(videoPath.c_str(), nullptr,
                                         reader.GetAddressOf())) ||
      FAILED(reader->GetNativeMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0,
                                          type.GetAddressOf()))) {
    return false;
  }
  UINT32 w = 0, h = 0;
  if (FAILED(MFGetAttributeSize(type.Get(), MF_MT_FRAME_SIZE, &w, &h)) ||
      !w || !h) {
    return false;
  }
  MFVideoArea area{};
  if (SUCCEEDED(type->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, (UINT8 *)&area,
                              sizeof(area), nullptr)) &&
      area.Area.cx > 0 && area.Area.cy > 0) {
    w = (UINT32)area.Area.cx;
    h = (UINT32)area.Area.cy;
  }
  *outW = w;
  *outH = h;
  return true;
}

HBITMAP LoadThumbHBitmapFromImageFile(const std::wstring &imagePath, SIZE size) {
  if (imagePath.empty() || size.cx <= 0 || size.cy <= 0) {
    return nullptr;
  }
  ComPtr<IWICImagingFactory> wic;
  ComPtr<IWICBitmapDecoder> decoder;
  ComPtr<IWICBitmapFrameDecode> frame;
  if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                              CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(wic.GetAddressOf()))) ||
      FAILED(wic->CreateDecoderFromFilename(
          imagePath.c_str(), nullptr, GENERIC_READ,
          WICDecodeMetadataCacheOnDemand, decoder.GetAddressOf())) ||
      FAILED(decoder->GetFrame(0, frame.GetAddressOf()))) {
    return nullptr;
  }
  UINT sw = 0, sh = 0;
  if (FAILED(frame->GetSize(&sw, &sh)) || !sw || !sh) {
    return nullptr;
  }
  const double scale =
      std::min((double)size.cx / (double)sw, (double)size.cy / (double)sh);
  const UINT tw = std::max<UINT>(1, (UINT)std::lround(sw * scale));
  const UINT th = std::max<UINT>(1, (UINT)std::lround(sh * scale));
  ComPtr<IWICBitmapScaler> scaler;
  ComPtr<IWICFormatConverter> converter;
  if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
      FAILED(scaler->Initialize(frame.Get(), tw, th,
                                WICBitmapInterpolationModeLinear)) ||
      FAILED(wic->CreateFormatConverter(converter.GetAddressOf())) ||
      FAILED(converter->Initialize(scaler.Get(), GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeMedianCut))) {
    return nullptr;
  }
  BITMAPINFO bmi{};
  bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth = (LONG)tw;
  bmi.bmiHeader.biHeight = -(LONG)th;
  bmi.bmiHeader.biPlanes = 1;
  bmi.bmiHeader.biBitCount = 32;
  bmi.bmiHeader.biCompression = BI_RGB;
  void *bits = nullptr;
  HDC screen = GetDC(nullptr);
  HBITMAP bmp =
      CreateDIBSection(screen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
  if (screen) {
    ReleaseDC(nullptr, screen);
  }
  if (!bmp || !bits) {
    if (bmp) {
      DeleteObject(bmp);
    }
    return nullptr;
  }
  if (FAILED(converter->CopyPixels(nullptr, tw * 4, tw * th * 4,
                                   (BYTE *)bits))) {
    DeleteObject(bmp);
    return nullptr;
  }
  return bmp;
}

// ---------------------------------------------------------------------------
// The picture as Windows will show it on a monitor of `size`
// ---------------------------------------------------------------------------

// What part of the scaled picture is shown (and so how big it is on the
// monitor): cut to the monitor if bigger, whole if smaller.
WICRect WallpaperCut(UINT scaledWidth, UINT scaledHeight, SIZE size) {
  const UINT w = std::min<UINT>(scaledWidth, (UINT)size.cx);
  const UINT h = std::min<UINT>(scaledHeight, (UINT)size.cy);
  WICRect rect;
  rect.X = (INT)((scaledWidth - w) / 2);
  rect.Y = (INT)((scaledHeight - h) / 2);
  rect.Width = (INT)w;
  rect.Height = (INT)h;
  return rect;
}

// The picture as Windows will show it on a monitor of `size`, by its
// wallpaper position: cut to fill it ("Fill"; "Span" too), whole inside it
// ("Fit"), stretched, or at its own size in the middle ("Center", "Tile");
// turned as the photo says (its EXIF orientation). `place` gets where it
// goes on the monitor.
ComPtr<IWICBitmapSource>
LoadWallpaperPicture(IWICImagingFactory *wic, PCWSTR path, SIZE size,
                     DESKTOP_WALLPAPER_POSITION position, D2D1_RECT_F *place) {
  std::wstring resolvedPath;
  if (path && IsVideoPath(path)) {
    resolvedPath = EnsureLiveFirstFrameFile(path);
    if (resolvedPath.empty()) {
      return nullptr;
    }
    path = resolvedPath.c_str();
  }
  ComPtr<IWICBitmapDecoder> decoder;
  ComPtr<IWICBitmapFrameDecode> frame;
  if (FAILED(wic->CreateDecoderFromFilename(path, nullptr, GENERIC_READ,
                                            WICDecodeMetadataCacheOnDemand,
                                            decoder.GetAddressOf())) ||
      FAILED(decoder->GetFrame(0, frame.GetAddressOf()))) {
    return nullptr;
  }
  ComPtr<IWICBitmapSource> source;
  frame.As(&source);
  // Turned as the camera says (JPEG's EXIF orientation).
  ComPtr<IWICMetadataQueryReader> metadata;
  PROPVARIANT value;
  PropVariantInit(&value);
  if (SUCCEEDED(frame->GetMetadataQueryReader(metadata.GetAddressOf())) &&
      SUCCEEDED(
          metadata->GetMetadataByName(L"/app1/ifd/{ushort=274}", &value)) &&
      value.vt == VT_UI2) {
    const WICBitmapTransformOptions turn =
        value.uiVal == 3   ? WICBitmapTransformRotate180
        : value.uiVal == 6 ? WICBitmapTransformRotate90
        : value.uiVal == 8 ? WICBitmapTransformRotate270
                           : WICBitmapTransformRotate0;
    if (turn != WICBitmapTransformRotate0) {
      // Materialize the decoder frame into RAM before rotating so
      // Rotate90/270 + scaler never reads JPEG columns sequentially by
      // restarting the decoder on every scanline.
      ComPtr<IWICBitmap> cachedSrc;
      if (SUCCEEDED(wic->CreateBitmapFromSource(
              source.Get(), WICBitmapCacheOnLoad, cachedSrc.GetAddressOf()))) {
        ComPtr<IWICBitmapSource> memSrc;
        cachedSrc.As(&memSrc);
        source = memSrc;
      }
      ComPtr<IWICBitmapFlipRotator> rotator;
      if (SUCCEEDED(wic->CreateBitmapFlipRotator(rotator.GetAddressOf())) &&
          SUCCEEDED(rotator->Initialize(source.Get(), turn))) {
        ComPtr<IWICBitmapSource> rotated;
        rotator.As(&rotated);
        source = rotated;
      }
    }
  }
  PropVariantClear(&value);
  UINT width = 0, height = 0;
  if (!source || FAILED(source->GetSize(&width, &height)) || !width ||
      !height) {
    return nullptr;
  }
  const double fill =
      std::max((double)size.cx / width, (double)size.cy / height);
  const double fit =
      std::min((double)size.cx / width, (double)size.cy / height);
  UINT scaledWidth = width, scaledHeight = height;
  switch (position) {
  case DWPOS_FIT:
    scaledWidth = std::max<UINT>(1, (UINT)std::lround(width * fit));
    scaledHeight = std::max<UINT>(1, (UINT)std::lround(height * fit));
    break;
  case DWPOS_STRETCH:
    scaledWidth = size.cx;
    scaledHeight = size.cy;
    break;
  case DWPOS_CENTER:
  case DWPOS_TILE:
    break;
  default:
    scaledWidth = std::max<UINT>(size.cx, (UINT)std::ceil(width * fill));
    scaledHeight = std::max<UINT>(size.cy, (UINT)std::ceil(height * fill));
    break;
  }
  const WICRect crop = WallpaperCut(scaledWidth, scaledHeight, size);
  const UINT shownWidth = crop.Width;
  const UINT shownHeight = crop.Height;
  ComPtr<IWICBitmapScaler> scaler;
  ComPtr<IWICBitmapClipper> clipper;
  ComPtr<IWICFormatConverter> converter;
  if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
      FAILED(scaler->Initialize(source.Get(), scaledWidth, scaledHeight,
                                WICBitmapInterpolationModeLinear)) ||
      FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
      FAILED(clipper->Initialize(scaler.Get(), &crop)) ||
      FAILED(wic->CreateFormatConverter(converter.GetAddressOf())) ||
      FAILED(converter->Initialize(clipper.Get(), GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeMedianCut))) {
    return nullptr;
  }
  const float left = (size.cx - (float)shownWidth) / 2;
  const float top = (size.cy - (float)shownHeight) / 2;
  *place = {left, top, left + shownWidth, top + shownHeight};
  // Decode and scale once into memory so callers (animPrep + d2dRes) never
  // run the WIC decoder and scaler twice on the same image.
  ComPtr<IWICBitmap> cached;
  if (SUCCEEDED(wic->CreateBitmapFromSource(
          converter.Get(), WICBitmapCacheOnLoad, cached.GetAddressOf()))) {
    ComPtr<IWICBitmapSource> result;
    cached.As(&result);
    return result;
  }
  ComPtr<IWICBitmapSource> result;
  converter.As(&result);
  return result;
}

// ---------------------------------------------------------------------------
// A layered window's canvas: a Direct2D DC render target on a DIB section
// ---------------------------------------------------------------------------

struct LayeredCanvas {
  ComPtr<ID2D1DCRenderTarget> target;
  HDC dc = nullptr;
  HBITMAP dib = nullptr;
  HGDIOBJ oldBitmap = nullptr;
  SIZE size{};

  bool Create(ID2D1Factory *factory) {
    const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        0, 0, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
    if (FAILED(factory->CreateDCRenderTarget(&props, target.GetAddressOf()))) {
      return false;
    }
    target->SetDpi(96.0f, 96.0f);
    HDC screen = GetDC(nullptr);
    dc = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    return dc != nullptr;
  }

  bool Begin(SIZE wanted) {
    if (!dc || !target) {
      return false;
    }
    if (!dib || wanted.cx != size.cx || wanted.cy != size.cy) {
      if (dib) {
        SelectObject(dc, oldBitmap);
        DeleteObject(dib);
        dib = nullptr;
      }
      BITMAPINFO info{};
      info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
      info.bmiHeader.biWidth = wanted.cx;
      info.bmiHeader.biHeight = -wanted.cy;
      info.bmiHeader.biPlanes = 1;
      info.bmiHeader.biBitCount = 32;
      info.bmiHeader.biCompression = BI_RGB;
      void *bits = nullptr;
      dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
      if (!dib) {
        return false;
      }
      oldBitmap = SelectObject(dc, dib);
      size = wanted;
    }
    const RECT rect{0, 0, wanted.cx, wanted.cy};
    if (FAILED(target->BindDC(dc, &rect))) {
      return false;
    }
    target->BeginDraw();
    target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
    return true;
  }

  // Ends the drawing without showing it.
  void Finish() { target->EndDraw(); }

  // Ends the drawing and shows it as the window's picture.
  void End(HWND window, POINT position, BYTE alpha) {
    target->EndDraw();
    SIZE sz = size;
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(window, nullptr, &position, &sz, dc, &source, 0, &blend,
                        ULW_ALPHA);
  }

  void Destroy() {
    target.Reset();
    if (dib) {
      SelectObject(dc, oldBitmap);
      DeleteObject(dib);
      dib = nullptr;
    }
    if (dc) {
      DeleteDC(dc);
      dc = nullptr;
    }
  }
};

// ---------------------------------------------------------------------------
// The ink transition. With a subject (a cut-out PNG): a thin glowing pencil
// outline of it, a thick marker stroke along the outline (the new picture),
// then the new picture bleeds inward and outward with a ragged edge. Without
// one: ink drops pop up, swell with rough edges and merge.
//
// Every pixel gets a "reveal time" (0..kInkT) once, up front. A frame then
// only touches the pixels whose time is near "now" (they are bucketed by
// time), so even big monitors stay smooth.
// ---------------------------------------------------------------------------

constexpr int kInkT = 1023;    // reveal times go 0..kInkT
constexpr int kInkFeather = 3; // soft edge of the reveal, in those units
// Subject mode only:
constexpr int kInkWetTrail =
    48; // how long fresh ink stays darker behind the front
constexpr float kInkSubjectDone =
    0.64f; // the subject is fully filled in by this share of the time
constexpr float kInkOutsideStart =
    0.46f; // the background starts flooding here (a beat after the subject)
constexpr int kDx8[8] = {-1, -1, 0, 1, 1, 1, 0, -1}; // clockwise from West
constexpr int kDy8[8] = {0, -1, -1, -1, 0, 1, 1, 1};

struct InkLine {
  std::vector<D2D1_POINT_2F> pts; // the outline, smoothed
};

float InkHash(int x, int y, unsigned seed) {
  unsigned h =
      (unsigned)x * 374761393u + (unsigned)y * 668265263u + seed * 2246822519u;
  h = (h ^ (h >> 13)) * 1274126177u;
  h ^= h >> 16;
  return (float)(h & 0xFFFFFF) / 16777215.0f;
}

float InkValueNoise(float x, float y, unsigned seed) {
  const int xi = (int)std::floor(x);
  const int yi = (int)std::floor(y);
  const float fx = x - xi;
  const float fy = y - yi;
  const float sx = fx * fx * (3 - 2 * fx);
  const float sy = fy * fy * (3 - 2 * fy);
  const float a = InkHash(xi, yi, seed);
  const float b = InkHash(xi + 1, yi, seed);
  const float c = InkHash(xi, yi + 1, seed);
  const float d = InkHash(xi + 1, yi + 1, seed);
  const float top = a + (b - a) * sx;
  const float bottom = c + (d - c) * sx;
  return top + (bottom - top) * sy;
}

// Folds a coordinate back and forth inside 0..limit (a noise that never runs
// out, without a seam).
float InkMirror(float v, float limit) {
  float t = std::fmod(v, 2 * limit);
  if (t < 0) {
    t += 2 * limit;
  }
  return t < limit ? t : 2 * limit - t;
}

// A smooth, many-scale noise (-1..1) kept on a coarse grid (4 px a cell).
struct InkNoise {
  static constexpr int kCell = 4;
  int gw = 0, gh = 0;
  std::vector<float> grid;

  void Build(SIZE size, unsigned seed) {
    gw = size.cx / kCell + 2;
    gh = size.cy / kCell + 2;
    grid.assign((size_t)gw * gh, 0.0f);
    float lo = 1e9f, hi = -1e9f;
    for (int gy = 0; gy < gh; gy++) {
      for (int gx = 0; gx < gw; gx++) {
        const float px = (float)(gx * kCell);
        const float py = (float)(gy * kCell);
        float sum = 0, norm = 0, amp = 0.5f, scale = 1.0f / 120.0f;
        for (int o = 0; o < 4; o++) {
          sum += amp * InkValueNoise(px * scale + o * 17.3f,
                                     py * scale + o * 9.1f, seed + o * 101u);
          norm += amp;
          amp *= 0.55f;
          scale *= 2.5f;
        }
        const float v = sum / norm;
        grid[(size_t)gy * gw + gx] = v;
        lo = std::min(lo, v);
        hi = std::max(hi, v);
      }
    }
    const float span = std::max(hi - lo, 1e-4f);
    for (float &v : grid) {
      v = (v - lo) / span * 2 - 1;
    }
  }

  float At(float x, float y) const {
    const float fx = std::clamp(x / kCell, 0.0f, (float)(gw - 1) - 0.001f);
    const float fy = std::clamp(y / kCell, 0.0f, (float)(gh - 1) - 0.001f);
    const int ix = (int)fx;
    const int iy = (int)fy;
    const float tx = fx - ix;
    const float ty = fy - iy;
    const float *r0 = &grid[(size_t)iy * gw + ix];
    const float *r1 = r0 + gw;
    const float a = r0[0] + (r0[1] - r0[0]) * tx;
    const float b = r1[0] + (r1[1] - r1[0]) * tx;
    return a + (b - a) * ty;
  }
};

// Distance to the nearest seed (d == 0), carrying that seed's value `u`
// along (two-pass chamfer).
void InkChamfer(int W, int H, std::vector<float> &d, std::vector<float> &u) {
  const float kDiag = 1.4142f;
  auto relax = [&](size_t i, int nx, int ny, float cost) {
    if (nx < 0 || nx >= W || ny < 0 || ny >= H) {
      return;
    }
    const size_t j = (size_t)ny * W + nx;
    const float c = d[j] + cost;
    if (c < d[i]) {
      d[i] = c;
      u[i] = u[j];
    }
  };
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      const size_t i = (size_t)y * W + x;
      relax(i, x - 1, y, 1);
      relax(i, x, y - 1, 1);
      relax(i, x - 1, y - 1, kDiag);
      relax(i, x + 1, y - 1, kDiag);
    }
  }
  for (int y = H - 1; y >= 0; y--) {
    for (int x = W - 1; x >= 0; x--) {
      const size_t i = (size_t)y * W + x;
      relax(i, x + 1, y, 1);
      relax(i, x, y + 1, 1);
      relax(i, x + 1, y + 1, kDiag);
      relax(i, x - 1, y + 1, kDiag);
    }
  }
}

// Subject mode: finds the outline(s) of the cut-out (`mask`: 1 = subject),
// and gives every pixel its reveal time:
//   0.05..0.36  the marker ribbon along the outline, following the pencil
//   0.36..0.97  the bleed, inward and outward, at the same speed, with a
//               ragged edge
bool InkBuildSubject(const std::vector<uint8_t> &mask, SIZE size,
                     const InkNoise &noise, std::vector<uint16_t> *T,
                     std::vector<InkLine> *lines) {
  const int W = size.cx, H = size.cy;
  const size_t N = (size_t)W * H;
  auto at = [&](int x, int y) { return mask[(size_t)y * W + x] != 0; };
  auto fg = [&](int x, int y) {
    return x >= 0 && x < W && y >= 0 && y < H && at(x, y);
  };

  // Outline pixels: subject pixels with a background pixel next to them (the
  // screen's edge doesn't count).
  std::vector<float> ad((size_t)N, 1e9f), uu((size_t)N, 0.0f);
  size_t seeds = 0;
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      if (!at(x, y)) {
        continue;
      }
      const bool edge =
          (x > 0 && !at(x - 1, y)) || (x < W - 1 && !at(x + 1, y)) ||
          (y > 0 && !at(x, y - 1)) || (y < H - 1 && !at(x, y + 1));
      if (edge) {
        ad[(size_t)y * W + x] = 0;
        seeds++;
      }
    }
  }
  if (!seeds) {
    return false;
  }

  // Follow each outline around (Moore-neighbour tracing), cutting it where
  // it runs along the screen's border.
  std::vector<uint8_t> visited(N, 0);
  std::vector<std::vector<POINT>> runs;
  std::vector<POINT> trace, run;
  const size_t cap = (size_t)(W + H) * 8;
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      const size_t i = (size_t)y * W + x;
      if (ad[i] != 0 || visited[i]) {
        continue;
      }
      int b = -1;
      for (int dir : {0, 2, 4, 6}) {
        if (!fg(x + kDx8[dir], y + kDy8[dir])) {
          b = dir;
          break;
        }
      }
      if (b < 0) {
        continue;
      }
      trace.clear();
      int cx = x, cy = y;
      trace.push_back({cx, cy});
      visited[i] = 1;
      for (size_t step = 0; step < cap; step++) {
        bool moved = false;
        for (int k = 1; k <= 8; k++) {
          const int dir = (b + k) & 7;
          const int nx = cx + kDx8[dir];
          const int ny = cy + kDy8[dir];
          if (!fg(nx, ny)) {
            continue;
          }
          const int pd = (dir + 7) & 7;
          const int bx = cx + kDx8[pd];
          const int by = cy + kDy8[pd];
          cx = nx;
          cy = ny;
          for (int j = 0; j < 8; j++) {
            if (cx + kDx8[j] == bx && cy + kDy8[j] == by) {
              b = j;
              break;
            }
          }
          moved = true;
          break;
        }
        if (!moved || (cx == x && cy == y)) {
          break;
        }
        trace.push_back({cx, cy});
        visited[(size_t)cy * W + cx] = 1;
      }
      run.clear();
      for (const POINT &p : trace) {
        if (p.x == 0 || p.y == 0 || p.x == W - 1 || p.y == H - 1) {
          if (run.size() >= 40) {
            runs.push_back(run);
          }
          run.clear();
        } else {
          run.push_back(p);
        }
      }
      if (run.size() >= 40) {
        runs.push_back(run);
      }
    }
  }
  if (runs.empty()) {
    return false;
  }
  std::sort(runs.begin(), runs.end(),
            [](const auto &a, const auto &b) { return a.size() > b.size(); });
  if (runs.size() > 16) {
    runs.resize(16);
  }

  // Each outline: where along it (0..1) every pixel of it is (for the
  // ribbon's timing), and a smoothed, thinned copy to draw as the pencil.
  for (const auto &r : runs) {
    const int n = (int)r.size();
    for (int k = 0; k < n; k++) {
      const size_t i = (size_t)r[k].y * W + r[k].x;
      if (ad[i] == 0) {
        uu[i] = (float)k / (float)(n - 1);
      }
    }
    InkLine line;
    auto smooth = [&](int k) {
      float sx = 0, sy = 0;
      int c = 0;
      for (int o = -4; o <= 4; o++) {
        const int j = k + o;
        if (j < 0 || j >= n) {
          continue;
        }
        sx += (float)r[j].x;
        sy += (float)r[j].y;
        c++;
      }
      return D2D1::Point2F(sx / c + 0.5f, sy / c + 0.5f);
    };
    for (int k = 0; k < n; k += 3) {
      line.pts.push_back(smooth(k));
    }
    if ((n - 1) % 3 != 0) {
      line.pts.push_back(smooth(n - 1));
    }
    lines->push_back(std::move(line));
  }

  InkChamfer(W, H, ad, uu);
  float maxAd = 1;
  for (float a : ad) {
    if (a < 1e8f) {
      maxAd = std::max(maxAd, a);
    }
  }

  const float minDim = (float)std::min(W, H);
  const float halfW =
      std::max(2.0f, std::max(9.0f, 0.016f * minDim) *
                         (g_inkRibbon / 100.0f)); // marker half width
  // How deep the subject is (its widest distance from the outline), so it
  // always fills in over the same stretch of time, big or small.
  float maxIn = 1;
  for (size_t i = 0; i < N; i++) {
    if (mask[i] && ad[i] < 1e8f) {
      maxIn = std::max(maxIn, ad[i]);
    }
  }
  const float span = std::max(1.0f, maxAd - halfW);
  const float spanIn = std::max(1.0f, maxIn - halfW);
  T->assign(N, 0);
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      const size_t i = (size_t)y * W + x;
      const float a = ad[i];
      const float n = noise.At((float)x, (float)y);
      const float edge = halfW * (1.0f + 0.45f * n); // ragged ribbon
      float tm;
      if (a <= edge) {
        tm = 0.05f + 0.27f * uu[i] + 0.04f * (a / edge);
      } else {
        const float eff = a + n * (8.0f + 0.16f * a); // ragged bleed
        if (mask[i]) {
          // Inside the subject: floods from the outline inward,
          // fast at first, slowing toward the middle.
          const float k = std::clamp((eff - halfW) / spanIn, 0.0f, 1.0f);
          const float e = 1.0f - (1.0f - k) * (1.0f - k);
          tm = 0.34f + (kInkSubjectDone - 0.34f) * e;
        } else {
          // Outside: after a short beat, spreads over the rest.
          const float k = std::clamp((eff - halfW) / span, 0.0f, 1.0f);
          tm = kInkOutsideStart + (0.97f - kInkOutsideStart) * k;
        }
      }
      (*T)[i] = (uint16_t)std::clamp((int)std::lround(tm * kInkT), 0, kInkT);
    }
  }
  return true;
}

// No-subject mode: 5-8 drops pop up (a few moments apart) and swell with a
// rough edge; where they meet, the nearest one wins, so they merge.
void InkBuildSplatter(SIZE size, const InkNoise &noise,
                      std::vector<uint16_t> *T) {
  const int W = size.cx, H = size.cy;
  const size_t N = (size_t)W * H;
  const float Wf = (float)W, Hf = (float)H;
  const float minDim = std::min(Wf, Hf);
  const float diag = std::hypot(Wf, Hf);
  std::mt19937 rng{std::random_device{}()};
  auto rnd = [&](float lo, float hi) {
    return lo + (hi - lo) * ((rng() & 0xFFFFFF) / 16777215.0f);
  };
  struct Drop {
    float x, y, r0, delay, speed, ox, oy;
  };
  std::vector<Drop> drops;
  const int count = 5 + (int)(rng() % 4);
  for (int i = 0; i < count; i++) {
    Drop d{};
    for (int tries = 0; tries < 30; tries++) {
      d.x = rnd(0.08f * Wf, 0.92f * Wf);
      d.y = rnd(0.10f * Hf, 0.90f * Hf);
      bool ok = true;
      for (const Drop &o : drops) {
        if (std::hypot(o.x - d.x, o.y - d.y) < 0.16f * diag) {
          ok = false;
          break;
        }
      }
      if (ok) {
        break;
      }
    }
    d.r0 = rnd(0.014f, 0.032f) * minDim;
    d.delay = i == 0 ? 0.0f : rnd(0.0f, 0.20f) * 0.35f * diag;
    d.speed = rnd(0.75f, 1.3f);
    d.ox = rnd(0.0f, 2 * Wf);
    d.oy = rnd(0.0f, 2 * Hf);
    drops.push_back(d);
  }
  std::vector<float> raw(N);
  float maxRaw = 1;
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      float best = 1e30f;
      for (const Drop &d : drops) {
        const float dx = (float)x - d.x;
        const float dy = (float)y - d.y;
        const float dist = std::sqrt(dx * dx + dy * dy);
        const float n = noise.At(InkMirror((float)x + d.ox, Wf),
                                 InkMirror((float)y + d.oy, Hf));
        const float eff = dist + n * (0.5f * d.r0 + 0.2f * dist);
        const float v = d.delay + std::max(0.0f, eff - d.r0) / d.speed;
        best = std::min(best, v);
      }
      raw[(size_t)y * W + x] = best;
      maxRaw = std::max(maxRaw, best);
    }
  }
  T->assign(N, 0);
  for (size_t i = 0; i < N; i++) {
    (*T)[i] = (uint16_t)std::clamp(
        (int)std::lround(raw[i] / maxRaw * 0.97f * kInkT), 0, kInkT);
  }
}

// Darkens (and cools) an opaque pixel by w = 0..255: fresh, wet ink.
inline uint32_t InkWet(uint32_t s, unsigned w) {
  const unsigned r = (((s >> 16) & 255u) * (256u - ((w * 78u) >> 8))) >> 8;
  const unsigned g = (((s >> 8) & 255u) * (256u - ((w * 68u) >> 8))) >> 8;
  const unsigned b = ((s & 255u) * (256u - ((w * 36u) >> 8))) >> 8;
  return 0xFF000000u | (r << 16) | (g << 8) | b;
}

// ---------------------------------------------------------------------------
// Shared binary mask refiner: morphological closing, small-speck removal,
// and border-seeded enclosed hole filling.
// ---------------------------------------------------------------------------
void RefineBinaryMask(int W, int H, std::vector<uint8_t> &mask,
                      size_t minIslandArea, bool closeTwice,
                      size_t *outCount = nullptr) {
  const size_t N = (size_t)W * H;
  if (W < 4 || H < 4 || mask.size() < N) {
    if (outCount)
      *outCount = 0;
    return;
  }
  {
    std::vector<uint8_t> temp(N, 0);
    auto dilate3x3 = [&](const std::vector<uint8_t> &in,
                         std::vector<uint8_t> &out) {
      out = in;
      for (int y = 1; y < H - 1; y++) {
        for (int x = 1; x < W - 1; x++) {
          const size_t si = (size_t)y * W + x;
          if (in[si] || in[si - 1] || in[si + 1] || in[si - W] || in[si + W] ||
              in[si - W - 1] || in[si - W + 1] || in[si + W - 1] ||
              in[si + W + 1]) {
            out[si] = 1;
          }
        }
      }
    };
    auto erode3x3 = [&](const std::vector<uint8_t> &in,
                        std::vector<uint8_t> &out) {
      out = in;
      for (int y = 1; y < H - 1; y++) {
        for (int x = 1; x < W - 1; x++) {
          const size_t si = (size_t)y * W + x;
          if (!(in[si] && in[si - 1] && in[si + 1] && in[si - W] &&
                in[si + W])) {
            out[si] = 0;
          }
        }
      }
    };
    if (closeTwice) {
      dilate3x3(mask, temp);
      dilate3x3(temp, mask);
      erode3x3(mask, temp);
      erode3x3(temp, mask);
    } else {
      dilate3x3(mask, temp);
      erode3x3(temp, mask);
    }
  }

  const int dx[4] = {-1, 1, 0, 0};
  const int dy[4] = {0, 0, -1, 1};
  std::vector<uint8_t> compVisited(N, 0);
  std::vector<int> compQueue;
  compQueue.reserve(N / 4);
  for (size_t i = 0; i < N; i++) {
    if (!mask[i] || compVisited[i])
      continue;
    compQueue.clear();
    compVisited[i] = 1;
    compQueue.push_back((int)i);
    size_t head = 0;
    while (head < compQueue.size()) {
      const int curr = compQueue[head++];
      const int cx = curr % W, cy = curr / W;
      for (int k = 0; k < 4; k++) {
        const int nx = cx + dx[k], ny = cy + dy[k];
        if (nx >= 0 && nx < W && ny >= 0 && ny < H) {
          const int ni = ny * W + nx;
          if (!compVisited[ni] && mask[ni]) {
            compVisited[ni] = 1;
            compQueue.push_back(ni);
          }
        }
      }
    }
    if (compQueue.size() < minIslandArea) {
      for (int idx : compQueue)
        mask[idx] = 0;
    }
  }

  // Flood background from Top, Left, Right borders (+ bottom corners) to fill
  // enclosed holes.
  std::vector<uint8_t> visited(N, 0);
  std::vector<int> queue;
  queue.reserve(N / 2);
  for (int x = 0; x < W; x++) {
    if (!mask[x]) {
      visited[x] = 1;
      queue.push_back(x);
    }
    if (x < W / 8 || x >= (W * 7) / 8) {
      const size_t bi = (size_t)(H - 1) * W + x;
      if (!mask[bi] && !visited[bi]) {
        visited[bi] = 1;
        queue.push_back((int)bi);
      }
    }
  }
  for (int y = 0; y < H; y++) {
    const size_t li = (size_t)y * W;
    if (!mask[li] && !visited[li]) {
      visited[li] = 1;
      queue.push_back((int)li);
    }
    const size_t ri = (size_t)y * W + (W - 1);
    if (!mask[ri] && !visited[ri]) {
      visited[ri] = 1;
      queue.push_back((int)ri);
    }
  }
  size_t head = 0;
  while (head < queue.size()) {
    const int curr = queue[head++];
    const int cx = curr % W, cy = curr / W;
    for (int k = 0; k < 4; k++) {
      const int nx = cx + dx[k], ny = cy + dy[k];
      if (nx >= 0 && nx < W && ny >= 0 && ny < H) {
        const int ni = ny * W + nx;
        if (!visited[ni] && !mask[ni]) {
          visited[ni] = 1;
          queue.push_back(ni);
        }
      }
    }
  }
  size_t count = 0;
  for (size_t i = 0; i < N; i++) {
    mask[i] = visited[i] ? 0 : 1;
    if (mask[i])
      count++;
  }
  if (outCount)
    *outCount = count;
}

// ---------------------------------------------------------------------------
// Fallback pure-C++ auto-subject detector (used when offline or pre-Win11).
// ---------------------------------------------------------------------------
bool AutoDetectSubjectPureCV(const std::vector<uint32_t> &pixels, SIZE size,
                             std::vector<uint8_t> &outMask) {
  const int W = size.cx, H = size.cy;
  if (W < 32 || H < 32 || pixels.size() < (size_t)W * H) {
    return false;
  }
  const size_t N = (size_t)W * H;

  // 1. Downscale to compact grid for sub-4ms evaluation
  const int sW = 240;
  const int sH = 135;
  const size_t sN = (size_t)sW * sH;
  std::vector<uint8_t> rSmall(sN), gSmall(sN), bSmall(sN);

  for (int sy = 0; sy < sH; sy++) {
    const int origY = (sy * H) / sH;
    const size_t rowOff = (size_t)origY * W;
    for (int sx = 0; sx < sW; sx++) {
      const int origX = (sx * W) / sW;
      const uint32_t c = pixels[rowOff + origX];
      const size_t si = (size_t)sy * sW + sx;
      rSmall[si] = (uint8_t)((c >> 16) & 0xFF);
      gSmall[si] = (uint8_t)((c >> 8) & 0xFF);
      bSmall[si] = (uint8_t)(c & 0xFF);
    }
  }

  auto colorDist = [](int r1, int g1, int b1, int r2, int g2, int b2) -> float {
    const float rMean = 0.5f * (float)(r1 + r2);
    const float dr = (float)(r1 - r2);
    const float dg = (float)(g1 - g2);
    const float db = (float)(b1 - b2);
    const float wr = 2.0f + rMean / 256.0f;
    const float wg = 4.0f;
    const float wb = 2.0f + (255.0f - rMean) / 256.0f;
    return std::sqrt(wr * dr * dr + wg * dg * dg + wb * db * db);
  };

  // 2. Build a multi-color border palette from Top, Left, Right borders
  // (Exclude bottom center so portraits/characters touching bottom aren't
  // treated as bg.)
  struct RGB {
    uint8_t r, g, b;
  };
  std::vector<RGB> palette;
  palette.reserve(16);
  auto tryAddBorder = [&](int x, int y) {
    const size_t si = (size_t)y * sW + x;
    const uint8_t r = rSmall[si], g = gSmall[si], b = bSmall[si];
    for (const auto &p : palette) {
      if (colorDist(r, g, b, p.r, p.g, p.b) < 18.0f) {
        return;
      }
    }
    if (palette.size() < 24) {
      palette.push_back({r, g, b});
    }
  };

  // Sample top border and upper 12% of sides so dark terrain/cloaks along
  // lower edges don't enter the background palette.
  for (int x = 0; x < sW; x += 2) {
    tryAddBorder(x, 1);
    tryAddBorder(x, 4);
  }
  const int sideLimit = std::max(4, (sH * 12) / 100);
  for (int y = 0; y < sideLimit; y += 2) {
    tryAddBorder(1, y);
    tryAddBorder(sW - 2, y);
  }
  if (palette.empty()) {
    return false;
  }

  // 3. Per-pixel minimum distance to the border palette -> 0..255 map +
  // histogram
  std::vector<uint8_t> distU8(sN, 0);
  unsigned hist[256] = {};
  for (size_t i = 0; i < sN; i++) {
    const int r = rSmall[i], g = gSmall[i], b = bSmall[i];
    float minD = 1e9f;
    for (const auto &p : palette) {
      const float d = colorDist(r, g, b, p.r, p.g, p.b);
      if (d < minD) {
        minD = d;
      }
    }
    // Scale perceptual distance (max ~765) so typical foreground jumps map
    // nicely into 0..255
    const int v = std::clamp((int)std::lround(minD * 0.65f), 0, 255);
    distU8[i] = (uint8_t)v;
    hist[v]++;
  }

  // 4. Otsu adaptive threshold (finds the natural bimodal gap between bg and
  // subject)
  double sumAll = 0.0;
  for (int t = 0; t < 256; t++) {
    sumAll += (double)t * hist[t];
  }
  double sumB = 0.0;
  size_t wB = 0;
  double maxVar = 0.0;
  int otsuT = 0;
  for (int t = 0; t < 256; t++) {
    wB += hist[t];
    if (wB == 0)
      continue;
    const size_t wF = sN - wB;
    if (wF == 0)
      break;
    sumB += (double)t * hist[t];
    const double mB = sumB / (double)wB;
    const double mF = (sumAll - sumB) / (double)wF;
    const double diff = mB - mF;
    const double varBetween = (double)wB * (double)wF * diff * diff;
    if (varBetween > maxVar) {
      maxVar = varBetween;
      otsuT = t;
    }
  }

  // Reject flat / low-contrast scenes where foreground isn't clearly distinct
  // from border
  if (otsuT < 28) {
    return false;
  }

  std::vector<uint8_t> sMask(sN, 0);
  for (size_t i = 0; i < sN; i++) {
    if (distU8[i] >= otsuT) {
      sMask[i] = 1;
    }
  }

  // 4b. Smooth top-edge gradient flood-fill (handles wide sky gradients
  // cleanly, e.g. dunes)
  {
    std::vector<uint8_t> sky(sN, 0);
    std::queue<int> sq;
    for (int x = 0; x < sW; x++) {
      sky[x] = 1;
      sq.push(x);
    }
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    while (!sq.empty()) {
      const int cur = sq.front();
      sq.pop();
      const int cx = cur % sW, cy = cur / sW;
      for (int k = 0; k < 4; k++) {
        const int nx = cx + dx[k], ny = cy + dy[k];
        if (nx < 0 || nx >= sW || ny < 0 || ny >= sH)
          continue;
        const int ni = ny * sW + nx;
        if (sky[ni])
          continue;
        const int dStep = std::abs((int)rSmall[ni] - rSmall[cur]) +
                          std::abs((int)gSmall[ni] - gSmall[cur]) +
                          std::abs((int)bSmall[ni] - bSmall[cur]);
        if (dStep <= 18) {
          sky[ni] = 1;
          sq.push(ni);
        }
      }
    }
    size_t skyCnt = 0;
    for (uint8_t v : sky)
      if (v)
        skyCnt++;
    size_t bottomSky = 0;
    for (int x = 0; x < sW; x++)
      if (sky[(size_t)(sH - 1) * sW + x])
        bottomSky++;
    if (skyCnt >= sN * 12 / 100 && skyCnt <= sN * 80 / 100 &&
        bottomSky < (size_t)(sW / 3)) {
      for (size_t i = 0; i < sN; i++) {
        sMask[i] = sky[i] ? 0 : 1;
      }
    }
  }

  // 5-7. Morphological closing, speck removal (< 2%), and enclosed hole filling
  size_t subCount = 0;
  RefineBinaryMask(sW, sH, sMask, sN / 50, true, &subCount);

  // Verify subject coverage (sweet spot is 4% to 78% screen coverage)
  const float coverage = (float)subCount / (float)sN;
  if (coverage < 0.04f || coverage > 0.78f) {
    return false;
  }

  // 8. Smooth bilinear upscale (240x135 -> W x H) to eliminate staircase
  // blockiness
  outMask.assign(N, 0);
  const float scaleX = (float)(sW - 1) / (float)std::max(1, W - 1);
  const float scaleY = (float)(sH - 1) / (float)std::max(1, H - 1);
  for (int y = 0; y < H; y++) {
    const float fy = (float)y * scaleY;
    const int y0 = (int)fy;
    const int y1 = std::min(y0 + 1, sH - 1);
    const float wy = fy - (float)y0;
    const size_t row0 = (size_t)y0 * sW;
    const size_t row1 = (size_t)y1 * sW;
    const size_t outRow = (size_t)y * W;
    for (int x = 0; x < W; x++) {
      const float fx = (float)x * scaleX;
      const int x0 = (int)fx;
      const int x1 = std::min(x0 + 1, sW - 1);
      const float wx = fx - (float)x0;

      const float v00 = (float)sMask[row0 + x0];
      const float v10 = (float)sMask[row0 + x1];
      const float v01 = (float)sMask[row1 + x0];
      const float v11 = (float)sMask[row1 + x1];
      const float v = (v00 * (1.0f - wx) + v10 * wx) * (1.0f - wy) +
                      (v01 * (1.0f - wx) + v11 * wx) * wy;
      if (v >= 0.5f) {
        outMask[outRow + x] = 1;
      }
    }
  }

  return true;
}

// ---------------------------------------------------------------------------
// Native C++ ONNX Runtime inference using Windows 11's built-in
// C:\Windows\System32\onnxruntime.dll + subcut_int8.onnx (~7.7 MB, cached
// once). Disables ORT's CPU memory arena (+~10 MB instead of ~248 MB in
// explorer) and caches per-wallpaper 320x320 masks as ~15 KB 8-bit grayscale
// PNGs.
// ---------------------------------------------------------------------------
#ifdef _WIN64
#define FAST_ORT_CALL
#else
#define FAST_ORT_CALL __stdcall
#endif

struct OrtEnv;
struct OrtStatus;
struct OrtMemoryInfo;
struct OrtSession;
struct OrtValue;
struct OrtRunOptions;
struct OrtSessionOptions;

struct OrtRawApiBase {
  const void *(FAST_ORT_CALL *GetApi)(uint32_t version);
  const char *(FAST_ORT_CALL *GetVersionString)();
};

struct OrtRawApi {
  void *raw[110];

  const char *GetErrorMessage(const OrtStatus *s) const {
    return reinterpret_cast<const char *(FAST_ORT_CALL *)(const OrtStatus *)>(
        raw[2])(s);
  }
  OrtStatus *CreateEnv(int level, const char *logid, OrtEnv **out) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(int, const char *, OrtEnv **)>(raw[3])(level, logid,
                                                                out);
  }
  OrtStatus *CreateSession(const OrtEnv *env, const wchar_t *path,
                           const OrtSessionOptions *opts,
                           OrtSession **out) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(const OrtEnv *, const wchar_t *,
                         const OrtSessionOptions *, OrtSession **)>(raw[7])(
        env, path, opts, out);
  }
  OrtStatus *Run(OrtSession *sess, const OrtRunOptions *ro,
                 const char *const *inNames, const OrtValue *const *ins,
                 size_t inLen, const char *const *outNames, size_t outLen,
                 OrtValue **outs) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(OrtSession *, const OrtRunOptions *,
                         const char *const *, const OrtValue *const *, size_t,
                         const char *const *, size_t, OrtValue **)>(raw[9])(
        sess, ro, inNames, ins, inLen, outNames, outLen, outs);
  }
  OrtStatus *CreateSessionOptions(OrtSessionOptions **out) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(OrtSessionOptions **)>(
        raw[10])(out);
  }
  OrtStatus *SetSessionExecutionMode(OrtSessionOptions *opts, int mode) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(OrtSessionOptions *, int)>(raw[13])(opts, mode);
  }
  OrtStatus *DisableMemPattern(OrtSessionOptions *opts) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(OrtSessionOptions *)>(
        raw[17])(opts);
  }
  OrtStatus *DisableCpuMemArena(OrtSessionOptions *opts) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(OrtSessionOptions *)>(
        raw[19])(opts);
  }
  OrtStatus *SetSessionGraphOptimizationLevel(OrtSessionOptions *opts,
                                              int level) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(OrtSessionOptions *, int)>(raw[23])(opts, level);
  }
  OrtStatus *SetIntraOpNumThreads(OrtSessionOptions *opts, int n) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(OrtSessionOptions *, int)>(raw[24])(opts, n);
  }
  OrtStatus *CreateTensorWithDataAsOrtValue(const OrtMemoryInfo *info,
                                            void *data, size_t len,
                                            const int64_t *shape,
                                            size_t shapeLen, int type,
                                            OrtValue **out) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(const OrtMemoryInfo *, void *, size_t, const int64_t *,
                         size_t, int, OrtValue **)>(raw[49])(
        info, data, len, shape, shapeLen, type, out);
  }
  OrtStatus *IsTensor(const OrtValue *val, int *out) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(const OrtValue *,
                                                         int *)>(raw[50])(val,
                                                                          out);
  }
  OrtStatus *GetTensorMutableData(OrtValue *val, void **out) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(OrtValue *, void **)>(
        raw[51])(val, out);
  }
  OrtStatus *CreateRunOptions(OrtRunOptions **out) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(OrtRunOptions **)>(
        raw[39])(out);
  }
  OrtStatus *RunOptionsSetTerminate(OrtRunOptions *opts) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(OrtRunOptions *)>(
        raw[46])(opts);
  }
  OrtStatus *GetTensorElementType(const void *info, int *out) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(const void *, int *)>(
        raw[60])(info, out);
  }
  OrtStatus *GetTensorShapeElementCount(const void *info, size_t *out) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(const void *,
                                                         size_t *)>(raw[64])(
        info, out);
  }
  OrtStatus *GetTensorTypeAndShape(const OrtValue *val, void **out) const {
    return reinterpret_cast<OrtStatus *(FAST_ORT_CALL *)(const OrtValue *,
                                                         void **)>(raw[65])(
        val, out);
  }
  OrtStatus *CreateCpuMemoryInfo(int allocType, int memType,
                                 OrtMemoryInfo **out) const {
    return reinterpret_cast<OrtStatus *(
        FAST_ORT_CALL *)(int, int, OrtMemoryInfo **)>(raw[69])(allocType,
                                                               memType, out);
  }
  void ReleaseEnv(OrtEnv *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(OrtEnv *)>(raw[92])(p);
  }
  void ReleaseStatus(OrtStatus *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(OrtStatus *)>(raw[93])(p);
  }
  void ReleaseMemoryInfo(OrtMemoryInfo *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(OrtMemoryInfo *)>(raw[94])(p);
  }
  void ReleaseSession(OrtSession *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(OrtSession *)>(raw[95])(p);
  }
  void ReleaseValue(OrtValue *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(OrtValue *)>(raw[96])(p);
  }
  void ReleaseRunOptions(OrtRunOptions *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(OrtRunOptions *)>(raw[97])(p);
  }
  void ReleaseTensorTypeAndShapeInfo(void *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(void *)>(raw[99])(p);
  }
  void ReleaseSessionOptions(OrtSessionOptions *p) const {
    reinterpret_cast<void(FAST_ORT_CALL *)(OrtSessionOptions *)>(raw[100])(p);
  }
};

struct ActiveOrtRunGuard {
  SRWLOCK lock = SRWLOCK_INIT;
  const OrtRawApi *api = nullptr;
  OrtRunOptions *ro = nullptr;
};
ActiveOrtRunGuard g_activeOrtRun;

class SubCutBindStatusCallback final : public IBindStatusCallback {
  std::atomic<LONG> m_ref{1};

public:
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) {
      return E_POINTER;
    }
    if (riid == __uuidof(IUnknown) || riid == __uuidof(IBindStatusCallback)) {
      *ppv = static_cast<IBindStatusCallback *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)++m_ref; }
  ULONG STDMETHODCALLTYPE Release() override {
    LONG r = --m_ref;
    if (r == 0) {
      delete this;
    }
    return (ULONG)r;
  }
  HRESULT STDMETHODCALLTYPE OnStartBinding(DWORD, IBinding *) override {
    return g_unloading.load() ? E_ABORT : S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetPriority(LONG *) override { return E_NOTIMPL; }
  HRESULT STDMETHODCALLTYPE OnLowResource(DWORD) override { return S_OK; }
  HRESULT STDMETHODCALLTYPE OnProgress(ULONG, ULONG, ULONG, LPCWSTR) override {
    return g_unloading.load() ? E_ABORT : S_OK;
  }
  HRESULT STDMETHODCALLTYPE OnStopBinding(HRESULT, LPCWSTR) override {
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetBindInfo(DWORD *, BINDINFO *) override {
    return E_NOTIMPL;
  }
  HRESULT STDMETHODCALLTYPE OnDataAvailable(DWORD, DWORD, FORMATETC *,
                                            STGMEDIUM *) override {
    return g_unloading.load() ? E_ABORT : S_OK;
  }
  HRESULT STDMETHODCALLTYPE OnObjectAvailable(REFIID, IUnknown *) override {
    return S_OK;
  }
};

struct OnnxModelSpec {
  std::string inName = "input";
  std::string outName = "logits";
  int inChans = 3;
  int netW = 512;
  int netH = 512;
  int elemType = 1; // 1 = FP32, 10 = FP16
};

struct OrtSubjectState {
  SRWLOCK lock = SRWLOCK_INIT;
  HMODULE dll = nullptr;
  const OrtRawApi *api = nullptr;
  OrtEnv *env = nullptr;
  OrtSessionOptions *opts = nullptr;
  OrtSession *sess = nullptr;
  OrtMemoryInfo *mem = nullptr;
  std::wstring loadedPath;
  bool loadedGpu = false;
  OnnxModelSpec spec;
  bool unavailable = false;
};

OrtSubjectState g_ort;
std::atomic<ULONGLONG> g_ortLastUsedMs{0};
std::atomic<ULONGLONG> g_subcutLastAttemptMs{0};
std::atomic<int> g_subcutDownloadState{0}; // 0=idle, 1=downloading, 2=ready, 3=failed

constexpr PCWSTR kSubCutPinnedUrl =
    L"https://huggingface.co/SDeepak/SubCut/resolve/"
    L"f5c5bdaccad85040898254d5272be03f9c9f5e4d/subcut_int8.onnx";
constexpr char kSubCutExpectedSha256[] =
    "81b913eb89d90645579d138c139128dd7c8d469cb4879a2d27cec30c4334f8a8";

std::wstring GetFastWallpaperCacheDir() { return GetModStorageDir(); }

std::wstring GetSystemOnnxRuntimePath() {
  wchar_t sysDir[MAX_PATH]{};
  const UINT n = GetSystemDirectoryW(sysDir, ARRAYSIZE(sysDir));
  if (n > 0 && n < ARRAYSIZE(sysDir)) {
    return std::wstring(sysDir) + L"\\onnxruntime.dll";
  }
  return L"";
}

bool VerifyFileSha256Hex(const std::wstring &path, const char *expectedHex) {
  if (path.empty() || !expectedHex || strlen(expectedHex) != 64) {
    return false;
  }
  HMODULE bcrypt =
      LoadLibraryExW(L"bcrypt.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!bcrypt) {
    return false;
  }
  using FnOpen = NTSTATUS(WINAPI *)(BCRYPT_ALG_HANDLE *, LPCWSTR, LPCWSTR, ULONG);
  using FnClose = NTSTATUS(WINAPI *)(BCRYPT_ALG_HANDLE, ULONG);
  using FnCreate = NTSTATUS(WINAPI *)(BCRYPT_ALG_HANDLE, BCRYPT_HASH_HANDLE *,
                                      PUCHAR, ULONG, PUCHAR, ULONG, ULONG);
  using FnHashData = NTSTATUS(WINAPI *)(BCRYPT_HASH_HANDLE, PUCHAR, ULONG, ULONG);
  using FnFinish = NTSTATUS(WINAPI *)(BCRYPT_HASH_HANDLE, PUCHAR, ULONG, ULONG);
  using FnDestroy = NTSTATUS(WINAPI *)(BCRYPT_HASH_HANDLE);
  auto pOpen =
      reinterpret_cast<FnOpen>(GetProcAddress(bcrypt, "BCryptOpenAlgorithmProvider"));
  auto pClose =
      reinterpret_cast<FnClose>(GetProcAddress(bcrypt, "BCryptCloseAlgorithmProvider"));
  auto pCreate =
      reinterpret_cast<FnCreate>(GetProcAddress(bcrypt, "BCryptCreateHash"));
  auto pData =
      reinterpret_cast<FnHashData>(GetProcAddress(bcrypt, "BCryptHashData"));
  auto pFinish =
      reinterpret_cast<FnFinish>(GetProcAddress(bcrypt, "BCryptFinishHash"));
  auto pDestroy =
      reinterpret_cast<FnDestroy>(GetProcAddress(bcrypt, "BCryptDestroyHash"));
  bool match = false;
  if (pOpen && pClose && pCreate && pData && pFinish && pDestroy) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    if (pOpen(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) >= 0 && alg) {
      if (pCreate(alg, &hash, nullptr, 0, nullptr, 0, 0) >= 0 && hash) {
        HANDLE hf = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                                nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                                nullptr);
        if (hf != INVALID_HANDLE_VALUE) {
          uint8_t buf[32768];
          DWORD got = 0;
          bool readOk = true;
          while (!g_unloading.load() &&
                 ReadFile(hf, buf, sizeof(buf), &got, nullptr) && got > 0) {
            if (pData(hash, buf, got, 0) < 0) {
              readOk = false;
              break;
            }
          }
          CloseHandle(hf);
          uint8_t digest[32]{};
          if (readOk && !g_unloading.load() &&
              pFinish(hash, digest, sizeof(digest), 0) >= 0) {
            static const char kHex[] = "0123456789abcdef";
            char actual[65]{};
            for (int i = 0; i < 32; i++) {
              actual[i * 2] = kHex[(digest[i] >> 4) & 0xF];
              actual[i * 2 + 1] = kHex[digest[i] & 0xF];
            }
            match = (_stricmp(actual, expectedHex) == 0);
          }
        }
        pDestroy(hash);
      }
      pClose(alg, 0);
    }
  }
  FreeLibrary(bcrypt);
  return match;
}

ULONGLONG GetModelFileSize(const std::wstring &path) {
  WIN32_FILE_ATTRIBUTE_DATA fad{};
  if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad) ||
      (fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
    return 0;
  }
  return ((ULONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
}

bool IsValidModelFile(const std::wstring &path,
                      ULONGLONG minBytes = 1000000ULL) {
  return GetModelFileSize(path) > minBytes;
}

std::wstring TrimPathString(std::wstring s) {
  auto isTrim = [](wchar_t ch) {
    return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n' ||
           ch == L'"';
  };
  while (!s.empty() && isTrim(s.front()))
    s.erase(s.begin());
  while (!s.empty() && isTrim(s.back()))
    s.pop_back();
  return s;
}

bool IsOrtRuntimeAvailable() {
  if (GetModuleHandleW(L"onnxruntime.dll") != nullptr) {
    return true;
  }
  const std::wstring sysOrt = GetSystemOnnxRuntimePath();
  if (!sysOrt.empty() &&
      GetFileAttributesW(sysOrt.c_str()) != INVALID_FILE_ATTRIBUTES) {
    return true;
  }
  wchar_t sysDir[MAX_PATH]{};
  const UINT n = GetSystemDirectoryW(sysDir, ARRAYSIZE(sysDir));
  return (n > 0 && n < ARRAYSIZE(sysDir) &&
          SearchPathW(sysDir, L"onnxruntime.dll", nullptr, 0, nullptr,
                      nullptr) > 0);
}

// Resolves active ONNX path per settings. Returns false when Pure C++ mode or
// missing file.
bool ResolveSubjectModel(std::wstring &outPath, int &outNorm,
                         bool &outCanDownload, int &outMode) {
  outPath.clear();
  std::wstring raw;
  bool allowDl = false;
  {
    SrwSharedGuard guard(&g_modelCfg.lock);
    raw = TrimPathString(g_modelCfg.modelPath);
    allowDl = g_modelCfg.allowDownload;
  }

  outCanDownload = false;
  outNorm = 0;
  if (raw.empty()) {
    outMode = 3; // Pure C++ only
    return false;
  }

  std::wstring expanded;
  const bool hasPathSep = (raw.find(L'\\') != std::wstring::npos ||
                           raw.find(L'/') != std::wstring::npos ||
                           raw.find(L':') != std::wstring::npos);
  if (!hasPathSep && raw.find(L'%') == std::wstring::npos) {
    const std::wstring storage = GetFastWallpaperCacheDir();
    expanded = storage.empty() ? raw : (storage + L"\\" + raw);
  } else {
    wchar_t expBuf[MAX_PATH * 2] = {};
    const DWORD expLen =
        ExpandEnvironmentStringsW(raw.c_str(), expBuf, ARRAYSIZE(expBuf));
    expanded =
        (expLen > 0 && expLen < ARRAYSIZE(expBuf)) ? std::wstring(expBuf) : raw;
  }

  const bool isDefaultSubcut =
      StrStrIW(expanded.c_str(), L"subcut_int8.onnx") != nullptr;
  const std::wstring storage = GetFastWallpaperCacheDir();
  const bool inStorage =
      !storage.empty() && expanded.size() > storage.size() &&
      _wcsnicmp(expanded.c_str(), storage.c_str(), storage.size()) == 0;
  outCanDownload =
      allowDl && isDefaultSubcut && inStorage && IsOrtRuntimeAvailable();
  outMode = isDefaultSubcut ? 0 : 2;
  outNorm = (StrStrIW(expanded.c_str(), L"rmbg") != nullptr ||
             StrStrIW(expanded.c_str(), L"isnet") != nullptr)
                ? 1
                : 0;

  if (IsValidModelFile(expanded, 4096ULL)) {
    outPath = expanded;
    return true;
  }
  return false;
}

std::wstring FindSubCutModel() {
  std::wstring path;
  int norm = 0, mode = 0;
  bool canDl = false;
  return ResolveSubjectModel(path, norm, canDl, mode) ? path : std::wstring();
}

DWORD WINAPI DownloadSubCutThreadProc(LPVOID) {
  bool ok = false;
  try {
    const std::wstring cacheDir = GetFastWallpaperCacheDir();
    if (!cacheDir.empty() && !g_unloading) {
      SHCreateDirectoryExW(nullptr, cacheDir.c_str(), nullptr);
      const std::wstring target = cacheDir + L"\\subcut_int8.onnx";
      const std::wstring tmp = cacheDir + L"\\subcut_int8.onnx.tmp";
      if (IsValidModelFile(target)) {
        ok = true;
      } else {
        HMODULE urlmon = LoadLibraryExW(L"urlmon.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (urlmon) {
          using FnDownload = HRESULT(WINAPI *)(LPUNKNOWN, LPCWSTR, LPCWSTR,
                                               DWORD, LPBINDSTATUSCALLBACK);
          auto fn = reinterpret_cast<FnDownload>(
              GetProcAddress(urlmon, "URLDownloadToFileW"));
          if (fn) {
            SubCutBindStatusCallback cb;
            const HRESULT hr =
                fn(nullptr, kSubCutPinnedUrl, tmp.c_str(), 0, &cb);
            if (SUCCEEDED(hr) && !g_unloading && IsValidModelFile(tmp) &&
                VerifyFileSha256Hex(tmp, kSubCutExpectedSha256)) {
              ok = MoveFileExW(tmp.c_str(), target.c_str(),
                               MOVEFILE_REPLACE_EXISTING) != FALSE;
            }
            if (!ok) {
              DeleteFileW(tmp.c_str());
            }
          }
          FreeLibrary(urlmon);
        }
      }
    }
  } catch (...) {
    ok = false;
  }
  g_subcutLastAttemptMs = GetTickCount64();
  g_subcutDownloadState = ok ? 2 : 3;
  return 0;
}

void EnsureSubCutModelAsync() {
  std::wstring path;
  int norm = 0, mode = 0;
  bool canDl = false;
  if (ResolveSubjectModel(path, norm, canDl, mode) || !canDl) {
    return;
  }
  int expected = 0;
  if (!g_subcutDownloadState.compare_exchange_strong(expected, 1)) {
    if (expected == 3 &&
        (GetTickCount64() - g_subcutLastAttemptMs.load() >= 30000ULL) &&
        g_subcutDownloadState.compare_exchange_strong(expected, 1)) {
      // Allow retrying transient offline/startup failures after cooldown
    } else {
      return;
    }
  }
  g_subcutLastAttemptMs = GetTickCount64();
  if (!g_trackedThreads.Spawn(DownloadSubCutThreadProc, nullptr)) {
    g_subcutDownloadState = 3;
  }
}

void OrtSubjectCleanup() {
  SrwExclusiveGuard guard(&g_ort.lock);
  if (g_ort.api) {
    if (g_ort.mem) {
      g_ort.api->ReleaseMemoryInfo(g_ort.mem);
      g_ort.mem = nullptr;
    }
    if (g_ort.sess) {
      g_ort.api->ReleaseSession(g_ort.sess);
      g_ort.sess = nullptr;
    }
    if (g_ort.opts) {
      g_ort.api->ReleaseSessionOptions(g_ort.opts);
      g_ort.opts = nullptr;
    }
    if (g_ort.env) {
      g_ort.api->ReleaseEnv(g_ort.env);
      g_ort.env = nullptr;
    }
    g_ort.api = nullptr;
  }
  if (g_ort.dll) {
    FreeLibrary(g_ort.dll);
    g_ort.dll = nullptr;
  }
  g_ort.loadedPath.clear();
  g_ort.loadedGpu = false;
  g_ort.spec = OnnxModelSpec{};
  g_ort.unavailable = false;
}

int SelectBestDmlAdapterId() {
  int bestDev = 0;
  HMODULE dxgi =
      LoadLibraryExW(L"dxgi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!dxgi)
    return bestDev;
  using FnCreateFactory = HRESULT(WINAPI *)(REFIID, void **);
  auto fn = reinterpret_cast<FnCreateFactory>(
      GetProcAddress(dxgi, "CreateDXGIFactory1"));
  if (fn) {
    static constexpr GUID kIidFactory1 = {
        0x770aae78,
        0xf26f,
        0x4dba,
        {0xa8, 0x29, 0x25, 0x3c, 0x83, 0xd1, 0xb3, 0x87}};
    ComPtr<IDXGIFactory1> fac;
    if (SUCCEEDED(fn(kIidFactory1,
                     reinterpret_cast<void **>(fac.GetAddressOf()))) &&
        fac) {
      SIZE_T bestVram = 0;
      for (UINT i = 0;; i++) {
        ComPtr<IDXGIAdapter1> ad;
        if (fac->EnumAdapters1(i, ad.GetAddressOf()) == DXGI_ERROR_NOT_FOUND)
          break;
        DXGI_ADAPTER_DESC1 desc{};
        if (SUCCEEDED(ad->GetDesc1(&desc)) &&
            !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) &&
            desc.DedicatedVideoMemory > bestVram) {
          bestVram = desc.DedicatedVideoMemory;
          bestDev = (int)i;
        }
      }
    }
  }
  FreeLibrary(dxgi);
  return bestDev;
}

bool CreateOrtSessionForModel(const OrtRawApi *api, HMODULE dll, OrtEnv *env,
                              const std::wstring &modelPath, bool wantGpu,
                              OrtSessionOptions *&outOpts,
                              OrtSession *&outSess) {
  if (outSess) {
    api->ReleaseSession(outSess);
    outSess = nullptr;
  }
  if (outOpts) {
    api->ReleaseSessionOptions(outOpts);
    outOpts = nullptr;
  }

  SYSTEM_INFO si{};
  GetSystemInfo(&si);
  const int threads = std::clamp((int)si.dwNumberOfProcessors / 2, 1, 4);

  using FnAppendDml = OrtStatus *(FAST_ORT_CALL *)(OrtSessionOptions *, int);
  auto appendDml = wantGpu && dll
                       ? reinterpret_cast<FnAppendDml>(GetProcAddress(
                             dll, "OrtSessionOptionsAppendExecutionProvider_DML"))
                       : nullptr;

  auto buildOpts = [&](bool enableDml, int adapterId) -> OrtSessionOptions * {
    OrtSessionOptions *opts = nullptr;
    OrtStatus *st = api->CreateSessionOptions(&opts);
    if (st || !opts) {
      if (st)
        api->ReleaseStatus(st);
      return nullptr;
    }
    if (OrtStatus *s1 = api->SetIntraOpNumThreads(opts, threads))
      api->ReleaseStatus(s1);
    if (OrtStatus *s2 = api->SetSessionGraphOptimizationLevel(opts, 99))
      api->ReleaseStatus(s2);
    if (enableDml && appendDml) {
      if (OrtStatus *s3 = api->DisableMemPattern(opts))
        api->ReleaseStatus(s3);
      if (OrtStatus *s4 = api->SetSessionExecutionMode(opts, 0))
        api->ReleaseStatus(s4);
      if (OrtStatus *sd = appendDml(opts, adapterId)) {
        api->ReleaseStatus(sd);
        api->ReleaseSessionOptions(opts);
        return nullptr;
      }
    } else {
      if (OrtStatus *s3 = api->DisableCpuMemArena(opts))
        api->ReleaseStatus(s3);
    }
    return opts;
  };

  if (appendDml) {
    const int devId = SelectBestDmlAdapterId();
    OrtSessionOptions *dmlOpts = buildOpts(true, devId);
    if (dmlOpts) {
      OrtSession *sess = nullptr;
      OrtStatus *st =
          api->CreateSession(env, modelPath.c_str(), dmlOpts, &sess);
      if (!st && sess) {
        outOpts = dmlOpts;
        outSess = sess;
        return true;
      }
      if (st)
        api->ReleaseStatus(st);
      if (sess)
        api->ReleaseSession(sess);
      api->ReleaseSessionOptions(dmlOpts);
    }
  }

  OrtSessionOptions *cpuOpts = buildOpts(false, 0);
  if (!cpuOpts)
    return false;
  OrtSession *sess = nullptr;
  OrtStatus *st = api->CreateSession(env, modelPath.c_str(), cpuOpts, &sess);
  if (!st && sess) {
    outOpts = cpuOpts;
    outSess = sess;
    return true;
  }
  if (st)
    api->ReleaseStatus(st);
  if (sess)
    api->ReleaseSession(sess);
  api->ReleaseSessionOptions(cpuOpts);
  return false;
}

constexpr int kSubMaskSize = 512;
constexpr size_t kSubMaskPixels = (size_t)kSubMaskSize * kSubMaskSize;

std::wstring ComputeMaskCachePath(const std::vector<uint32_t> &pixels,
                                  SIZE size) {
  const std::wstring cacheDir = GetFastWallpaperCacheDir();
  if (cacheDir.empty()) {
    return L"";
  }
  std::wstring modelPath;
  int norm = 0, mode = 0;
  bool canDl = false;
  ResolveSubjectModel(modelPath, norm, canDl, mode);

  unsigned long long h = 14695981039346656037ull;
  auto mix = [&](unsigned long long v) {
    h ^= v;
    h *= 1099511628211ull;
  };
  mix(0x53430005ull);
  mix((unsigned long long)mode);
  mix((unsigned long long)norm);
  if (!modelPath.empty()) {
    for (wchar_t ch : modelPath)
      mix((unsigned long long)towlower(ch));
    mix(GetModelFileSize(modelPath));
  }
  mix((unsigned long long)size.cx);
  mix((unsigned long long)size.cy);
  const size_t total = pixels.size();
  const size_t step = std::max<size_t>(1, total / 4096);
  for (size_t i = 0; i < total; i += step) {
    mix((unsigned long long)pixels[i]);
  }
  static const wchar_t *hex = L"0123456789abcdef";
  std::wstring name;
  name.reserve(16);
  for (int shift = 60; shift >= 0; shift -= 4) {
    name += hex[(h >> shift) & 15];
  }
  return cacheDir + L"\\masks\\" + name + L".png";
}

bool LoadCachedMask320(IWICImagingFactory *wic, const std::wstring &path,
                       std::vector<uint8_t> &mask320) {
  if (!wic || path.empty() || !PathFileExistsW(path.c_str())) {
    return false;
  }
  ComPtr<IWICBitmapDecoder> decoder;
  ComPtr<IWICBitmapFrameDecode> frame;
  if (FAILED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                            WICDecodeMetadataCacheOnDemand,
                                            decoder.GetAddressOf())) ||
      FAILED(decoder->GetFrame(0, frame.GetAddressOf()))) {
    return false;
  }
  UINT w = 0, h = 0;
  if (FAILED(frame->GetSize(&w, &h)) || w != (UINT)kSubMaskSize ||
      h != (UINT)kSubMaskSize) {
    return false;
  }
  ComPtr<IWICFormatConverter> conv;
  if (FAILED(wic->CreateFormatConverter(conv.GetAddressOf())) ||
      FAILED(conv->Initialize(frame.Get(), GUID_WICPixelFormat8bppGray,
                              WICBitmapDitherTypeNone, nullptr, 0,
                              WICBitmapPaletteTypeCustom))) {
    return false;
  }
  std::vector<uint8_t> buf(kSubMaskPixels);
  if (FAILED(conv->CopyPixels(nullptr, (UINT)kSubMaskSize, (UINT)buf.size(),
                              buf.data()))) {
    return false;
  }
  mask320 = std::move(buf);
  return true;
}

void SaveCachedMask320(IWICImagingFactory *wic, const std::wstring &path,
                       const std::vector<uint8_t> &mask320) {
  if (!wic || path.empty() || mask320.size() != kSubMaskPixels) {
    return;
  }
  const size_t slash = path.find_last_of(L'\\');
  if (slash != std::wstring::npos) {
    SHCreateDirectoryExW(nullptr, path.substr(0, slash).c_str(), nullptr);
  }
  const std::wstring tmp = path + L".tmp";
  bool ok = false;
  {
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> encoder;
    ComPtr<IWICBitmapFrameEncode> frame;
    WICPixelFormatGUID fmt = GUID_WICPixelFormat8bppGray;
    if (SUCCEEDED(wic->CreateStream(stream.GetAddressOf())) &&
        SUCCEEDED(stream->InitializeFromFilename(tmp.c_str(), GENERIC_WRITE)) &&
        SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr,
                                     encoder.GetAddressOf())) &&
        SUCCEEDED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) &&
        SUCCEEDED(encoder->CreateNewFrame(frame.GetAddressOf(), nullptr)) &&
        SUCCEEDED(frame->Initialize(nullptr)) &&
        SUCCEEDED(frame->SetSize((UINT)kSubMaskSize, (UINT)kSubMaskSize)) &&
        SUCCEEDED(frame->SetPixelFormat(&fmt)) &&
        IsEqualGUID(fmt, GUID_WICPixelFormat8bppGray) &&
        SUCCEEDED(frame->WritePixels((UINT)kSubMaskSize, (UINT)kSubMaskSize,
                                     (UINT)mask320.size(),
                                     const_cast<BYTE *>(mask320.data()))) &&
        SUCCEEDED(frame->Commit()) && SUCCEEDED(encoder->Commit())) {
      ok = true;
    }
  }
  if (ok) {
    MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
    const std::wstring maskDir = GetFastWallpaperCacheDir() + L"\\masks";
    PruneCacheDirLru(maskDir, 64, 4ULL * 1024 * 1024, path);
  } else {
    DeleteFileW(tmp.c_str());
  }
}

uint16_t FloatToFp16(float f) {
  uint32_t x = 0;
  std::memcpy(&x, &f, 4);
  const uint32_t sign = (x >> 16) & 0x8000u;
  const int exp = (int)((x >> 23) & 0xFFu) - 127 + 15;
  uint32_t mant = x & 0x7FFFFFu;
  if (exp <= 0) {
    if (exp < -10)
      return (uint16_t)sign;
    mant = (mant | 0x800000u) >> (1 - exp);
    return (uint16_t)(sign | ((mant + 0x1000u) >> 13));
  }
  if (exp >= 31)
    return (uint16_t)(sign | 0x7C00u);
  const uint32_t rounded = ((uint32_t)exp << 10) + ((mant + 0x1000u) >> 13);
  if (rounded >= 0x7C00u)
    return (uint16_t)(sign | 0x7C00u);
  return (uint16_t)(sign | rounded);
}

float Fp16ToFloat(uint16_t h) {
  const uint32_t sign = (uint32_t)(h & 0x8000u) << 16;
  const uint32_t exp = (h >> 10) & 0x1Fu;
  uint32_t mant = h & 0x3FFu;
  uint32_t out = 0;
  if (exp == 0) {
    if (mant == 0) {
      out = sign;
    } else {
      int e = -14;
      while ((mant & 0x400u) == 0) {
        mant <<= 1;
        e--;
      }
      mant &= 0x3FFu;
      out = sign | ((uint32_t)(e + 127) << 23) | (mant << 13);
    }
  } else if (exp == 31) {
    out = sign | 0x7F800000u | (mant << 13);
  } else {
    out = sign | ((exp + 127 - 15) << 23) | (mant << 13);
  }
  float f = 0.0f;
  std::memcpy(&f, &out, 4);
  return f;
}

// Inspects ONNX GraphProto inputs/outputs directly via protobuf wire tags
// without loading weights.
bool InspectOnnxFile(const std::wstring &path, OnnxModelSpec &spec) {
  spec = OnnxModelSpec{};
  HANDLE hf = CreateFileW(path.c_str(), GENERIC_READ,
                          FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (hf == INVALID_HANDLE_VALUE)
    return false;
  LARGE_INTEGER fsz{};
  if (!GetFileSizeEx(hf, &fsz) || fsz.QuadPart <= 0) {
    CloseHandle(hf);
    return false;
  }

  auto getPos = [&]() -> int64_t {
    LARGE_INTEGER z{}, cur{};
    SetFilePointerEx(hf, z, &cur, FILE_CURRENT);
    return cur.QuadPart;
  };
  auto seekAbs = [&](int64_t p) -> bool {
    LARGE_INTEGER dst{};
    dst.QuadPart = p;
    return SetFilePointerEx(hf, dst, nullptr, FILE_BEGIN) != FALSE;
  };
  auto readExact = [&](void *buf, size_t n) -> bool {
    DWORD got = 0;
    return ReadFile(hf, buf, (DWORD)n, &got, nullptr) && got == n;
  };
  auto readVarintF = [&](uint64_t &val) -> bool {
    val = 0;
    for (int s = 0; s < 64; s += 7) {
      uint8_t b = 0;
      if (!readExact(&b, 1))
        return false;
      val |= (uint64_t)(b & 0x7Fu) << s;
      if ((b & 0x80u) == 0)
        return true;
    }
    return false;
  };
  auto skipFileField = [&](uint64_t wire, int64_t endPos) -> bool {
    if (wire == 0) {
      uint64_t dummy = 0;
      return readVarintF(dummy);
    }
    if (wire == 1)
      return seekAbs(std::min(endPos, getPos() + 8));
    if (wire == 5)
      return seekAbs(std::min(endPos, getPos() + 4));
    if (wire == 2) {
      uint64_t len = 0;
      if (!readVarintF(len))
        return false;
      const int64_t cur = getPos();
      if (cur < 0 || cur > endPos || len > (uint64_t)(endPos - cur))
        return false;
      return seekAbs(cur + (int64_t)len);
    }
    return false;
  };

  struct MemSlice {
    const uint8_t *p;
    size_t i, n;
    bool readVar(uint64_t &v) {
      v = 0;
      for (int s = 0; s < 64 && i < n; s += 7) {
        uint8_t b = p[i++];
        v |= (uint64_t)(b & 0x7Fu) << s;
        if ((b & 0x80u) == 0)
          return true;
      }
      return false;
    }
    bool skip(uint64_t w) {
      if (w == 0) {
        uint64_t d = 0;
        return readVar(d);
      }
      if (w == 1) {
        if (n - i < 8)
          return false;
        i += 8;
        return true;
      }
      if (w == 5) {
        if (n - i < 4)
          return false;
        i += 4;
        return true;
      }
      if (w == 2) {
        uint64_t l = 0;
        if (!readVar(l) || l > n - i)
          return false;
        i += (size_t)l;
        return true;
      }
      return false;
    }
  };

  auto parseDim = [](MemSlice ms) -> int64_t {
    int64_t val = 0;
    while (ms.i < ms.n) {
      uint64_t tag = 0;
      if (!ms.readVar(tag))
        break;
      const uint64_t fn = tag >> 3, wt = tag & 7;
      if (fn == 1 && wt == 0) {
        uint64_t v = 0;
        if (!ms.readVar(v))
          break;
        val = (int64_t)v;
      } else if (!ms.skip(wt))
        break;
    }
    return val;
  };

  auto parseValueInfo = [&](const uint8_t *buf, size_t len, std::string &name,
                            int &elemType, std::vector<int64_t> &dims) {
    name.clear();
    elemType = 0;
    dims.clear();
    MemSlice ms{buf, 0, len};
    while (ms.i < ms.n) {
      uint64_t tag = 0;
      if (!ms.readVar(tag))
        break;
      const uint64_t fn = tag >> 3, wt = tag & 7;
      if (fn == 1 && wt == 2) {
        uint64_t sl = 0;
        if (!ms.readVar(sl) || sl > ms.n - ms.i)
          break;
        name.assign(reinterpret_cast<const char *>(ms.p + ms.i), (size_t)sl);
        ms.i += (size_t)sl;
      } else if (fn == 2 && wt == 2) {
        uint64_t tl = 0;
        if (!ms.readVar(tl) || tl > ms.n - ms.i)
          break;
        MemSlice tMs{ms.p + ms.i, 0, (size_t)tl};
        ms.i += (size_t)tl;
        while (tMs.i < tMs.n) {
          uint64_t tTag = 0;
          if (!tMs.readVar(tTag))
            break;
          const uint64_t tfn = tTag >> 3, twt = tTag & 7;
          if (tfn == 1 && twt == 2) {
            uint64_t tsl = 0;
            if (!tMs.readVar(tsl) || tsl > tMs.n - tMs.i)
              break;
            MemSlice tenMs{tMs.p + tMs.i, 0, (size_t)tsl};
            tMs.i += (size_t)tsl;
            while (tenMs.i < tenMs.n) {
              uint64_t eTag = 0;
              if (!tenMs.readVar(eTag))
                break;
              const uint64_t efn = eTag >> 3, ewt = eTag & 7;
              if (efn == 1 && ewt == 0) {
                uint64_t et = 0;
                if (!tenMs.readVar(et))
                  break;
                elemType = (int)et;
              } else if (efn == 2 && ewt == 2) {
                uint64_t shl = 0;
                if (!tenMs.readVar(shl) || shl > tenMs.n - tenMs.i)
                  break;
                MemSlice shMs{tenMs.p + tenMs.i, 0, (size_t)shl};
                tenMs.i += (size_t)shl;
                while (shMs.i < shMs.n) {
                  uint64_t dTag = 0;
                  if (!shMs.readVar(dTag))
                    break;
                  const uint64_t dfn = dTag >> 3, dwt = dTag & 7;
                  if (dfn == 1 && dwt == 2) {
                    uint64_t dl = 0;
                    if (!shMs.readVar(dl) || dl > shMs.n - shMs.i)
                      break;
                    dims.push_back(parseDim({shMs.p + shMs.i, 0, (size_t)dl}));
                    shMs.i += (size_t)dl;
                  } else if (!shMs.skip(dwt))
                    break;
                }
              } else if (!tenMs.skip(ewt))
                break;
            }
          } else if (!tMs.skip(twt))
            break;
        }
      } else if (!ms.skip(wt))
        break;
    }
  };

  bool foundIn = false, foundOut = false;
  while (getPos() < fsz.QuadPart && !(foundIn && foundOut)) {
    uint64_t tag = 0;
    if (!readVarintF(tag))
      break;
    const uint64_t fn = tag >> 3, wt = tag & 7;
    if (fn == 7 && wt == 2) {
      uint64_t glen = 0;
      if (!readVarintF(glen))
        break;
      const int64_t curPos = getPos();
      if (curPos < 0 || curPos > fsz.QuadPart)
        break;
      const uint64_t rem = (uint64_t)(fsz.QuadPart - curPos);
      const int64_t gEnd = curPos + (int64_t)std::min(glen, rem);
      std::vector<uint8_t> viBuf;
      while (getPos() < gEnd && !(foundIn && foundOut)) {
        uint64_t gtag = 0;
        if (!readVarintF(gtag))
          break;
        const uint64_t gfn = gtag >> 3, gwt = gtag & 7;
        if ((gfn == 11 || gfn == 12) && gwt == 2) {
          uint64_t vlen = 0;
          if (!readVarintF(vlen))
            break;
          const int64_t vCur = getPos();
          if (vCur < 0 || vCur > gEnd)
            break;
          if (vlen > 65536) {
            const uint64_t vRem = (uint64_t)(gEnd - vCur);
            if (vlen > vRem || !seekAbs(vCur + (int64_t)vlen))
              break;
            continue;
          }
          viBuf.resize((size_t)vlen);
          if (vlen > 0 && !readExact(viBuf.data(), (size_t)vlen))
            break;
          std::string name;
          int et = 0;
          std::vector<int64_t> dims;
          parseValueInfo(viBuf.data(), viBuf.size(), name, et, dims);
          if (gfn == 11 && !foundIn && !name.empty() && dims.size() == 4 &&
              dims[0] <= 1 && (dims[1] == 3 || dims[1] == 4) &&
              (dims[2] <= 0 || dims[2] >= 64) &&
              (dims[3] <= 0 || dims[3] >= 64)) {
            spec.inName = name;
            spec.inChans = (int)dims[1];
            spec.netH =
                (dims[2] > 0) ? std::clamp((int)dims[2], 128, 2048) : 512;
            spec.netW =
                (dims[3] > 0) ? std::clamp((int)dims[3], 128, 2048) : 512;
            spec.elemType = (et == 10) ? 10 : 1;
            foundIn = true;
          } else if (gfn == 12 && !foundOut && !name.empty()) {
            spec.outName = name;
            foundOut = true;
          }
        } else if (!skipFileField(gwt, gEnd))
          break;
      }
      break;
    } else if (!skipFileField(wt, fsz.QuadPart))
      break;
  }

  CloseHandle(hf);
  return foundIn && foundOut;
}

bool RunSubCutInference(const std::vector<uint32_t> &pixels, SIZE size,
                        std::vector<uint8_t> &mask320) {
  std::wstring modelPath;
  int norm = 0, mode = 0;
  bool canDl = false;
  if (!ResolveSubjectModel(modelPath, norm, canDl, mode) || modelPath.empty()) {
    if (canDl)
      EnsureSubCutModelAsync();
    return false;
  }
  bool wantGpu = false;
  {
    SrwSharedGuard modelGuard(&g_modelCfg.lock);
    wantGpu = g_modelCfg.useGpu;
  }

  // 1. Lazily initialize / hot-swap ONNX Runtime session when model or GPU setting changes
  OnnxModelSpec spec;
  {
    SrwExclusiveGuard ortGuard(&g_ort.lock);
    if (g_unloading) {
      return false;
    }
    if (g_ort.loadedPath != modelPath || g_ort.loadedGpu != wantGpu) {
      if (g_ort.api) {
        if (g_ort.sess) {
          g_ort.api->ReleaseSession(g_ort.sess);
          g_ort.sess = nullptr;
        }
        if (g_ort.opts) {
          g_ort.api->ReleaseSessionOptions(g_ort.opts);
          g_ort.opts = nullptr;
        }
      }
      g_ort.loadedPath.clear();
      g_ort.unavailable = false;
    }
    if (g_ort.unavailable) {
      return false;
    }
    if (!g_ort.sess) {
      if (!g_ort.dll) {
        const std::wstring sysOrt = GetSystemOnnxRuntimePath();
        if (!sysOrt.empty()) {
          g_ort.dll = LoadLibraryExW(sysOrt.c_str(), nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        if (!g_ort.dll) {
          g_ort.dll = LoadLibraryExW(L"onnxruntime.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
      }
      if (g_ort.dll && !g_ort.api) {
        auto getBase =
            reinterpret_cast<const OrtRawApiBase *(FAST_ORT_CALL *)()>(
                GetProcAddress(g_ort.dll, "OrtGetApiBase"));
        if (getBase) {
          const OrtRawApiBase *base = getBase();
          if (base && base->GetApi) {
            g_ort.api = static_cast<const OrtRawApi *>(base->GetApi(17));
            if (!g_ort.api) {
              g_ort.api = static_cast<const OrtRawApi *>(base->GetApi(14));
            }
          }
        }
      }
      if (!g_ort.api) {
        g_ort.unavailable = true;
        return false;
      }

      const OrtRawApi *api = g_ort.api;
      OrtStatus *st = nullptr;
      if (!g_ort.env) {
        st = api->CreateEnv(3, "WallpaperManager", &g_ort.env);
        if (st) {
          api->ReleaseStatus(st);
          g_ort.env = nullptr;
        }
      }
      if (g_ort.env && !g_ort.sess) {
        g_ort.spec = OnnxModelSpec{};
        InspectOnnxFile(modelPath, g_ort.spec);
        CreateOrtSessionForModel(api, g_ort.dll, g_ort.env, modelPath, wantGpu,
                                 g_ort.opts, g_ort.sess);
      }
      if (g_ort.sess && !g_ort.mem) {
        st = api->CreateCpuMemoryInfo(0, 0, &g_ort.mem);
        if (st) {
          api->ReleaseStatus(st);
          g_ort.mem = nullptr;
        }
      }
      if (!g_ort.sess || !g_ort.mem) {
        g_ort.unavailable = true;
        return false;
      }
      g_ort.loadedPath = modelPath;
      g_ort.loadedGpu = wantGpu;
    }
    spec = g_ort.spec;
  }

  const int W = size.cx, H = size.cy;
  const int netW = spec.netW, netH = spec.netH;
  const size_t netPixels = (size_t)netW * netH;
  constexpr int kMaskSize = kSubMaskSize;
  constexpr size_t kMaskPixels = kSubMaskPixels;

  // 2. Preprocess RGB into netW x netH (letterbox for SubCut, direct resize for
  // standard models)
  const bool useLetterbox = (mode == 0);
  const float scale = std::min((float)netW / (float)W, (float)netH / (float)H);
  const int nw =
      useLetterbox ? std::clamp((int)std::lround(W * scale), 1, netW) : netW;
  const int nh =
      useLetterbox ? std::clamp((int)std::lround(H * scale), 1, netH) : netH;
  const int padTop = useLetterbox ? (netH - nh) / 2 : 0;
  const int padLeft = useLetterbox ? (netW - nw) / 2 : 0;

  std::vector<float> fp32Data((size_t)spec.inChans * netPixels, 0.0f);
  {
    const float mean[3] = {norm == 1   ? 0.5f
                           : norm == 2 ? 0.0f
                                       : 0.485f,
                           norm == 1   ? 0.5f
                           : norm == 2 ? 0.0f
                                       : 0.456f,
                           norm == 1   ? 0.5f
                           : norm == 2 ? 0.0f
                                       : 0.406f};
    const float invStd[3] = {norm == 0 ? (1.0f / 0.229f) : 1.0f,
                             norm == 0 ? (1.0f / 0.224f) : 1.0f,
                             norm == 0 ? (1.0f / 0.225f) : 1.0f};
    const float inv255 = 1.0f / 255.0f;
    for (int c = 0; c < 3; c++) {
      std::fill(fp32Data.begin() + (size_t)c * netPixels,
                fp32Data.begin() + (size_t)(c + 1) * netPixels,
                (0.0f - mean[c]) * invStd[c]);
    }

    const float sx = (float)W / (float)nw;
    const float sy = (float)H / (float)nh;
    for (int dy = 0; dy < nh; dy++) {
      const float fy =
          std::clamp((dy + 0.5f) * sy - 0.5f, 0.0f, (float)(H - 1));
      const int y0 = (int)fy, y1 = std::min(y0 + 1, H - 1);
      const float wy = fy - y0;
      const size_t dstRow = (size_t)(padTop + dy) * netW + padLeft;
      for (int dx = 0; dx < nw; dx++) {
        const float fx =
            std::clamp((dx + 0.5f) * sx - 0.5f, 0.0f, (float)(W - 1));
        const int x0 = (int)fx, x1 = std::min(x0 + 1, W - 1);
        const float wx = fx - x0;

        const uint32_t c00 = pixels[(size_t)y0 * W + x0];
        const uint32_t c10 = pixels[(size_t)y0 * W + x1];
        const uint32_t c01 = pixels[(size_t)y1 * W + x0];
        const uint32_t c11 = pixels[(size_t)y1 * W + x1];

        auto interp = [&](int shift) {
          const float v00 = (float)((c00 >> shift) & 0xFF);
          const float v10 = (float)((c10 >> shift) & 0xFF);
          const float v01 = (float)((c01 >> shift) & 0xFF);
          const float v11 = (float)((c11 >> shift) & 0xFF);
          return (v00 * (1.0f - wx) + v10 * wx) * (1.0f - wy) +
                 (v01 * (1.0f - wx) + v11 * wx) * wy;
        };

        const size_t idx = dstRow + dx;
        fp32Data[idx] = (interp(16) * inv255 - mean[0]) * invStd[0];
        fp32Data[netPixels + idx] = (interp(8) * inv255 - mean[1]) * invStd[1];
        fp32Data[2 * netPixels + idx] =
            (interp(0) * inv255 - mean[2]) * invStd[2];
      }
    }
  }

  std::vector<uint16_t> fp16Data;
  void *rawInputPtr = fp32Data.data();
  size_t rawInputBytes = fp32Data.size() * sizeof(float);
  if (spec.elemType == 10) {
    fp16Data.resize(fp32Data.size());
    for (size_t i = 0; i < fp32Data.size(); i++) {
      fp16Data[i] = FloatToFp16(fp32Data[i]);
    }
    rawInputPtr = fp16Data.data();
    rawInputBytes = fp16Data.size() * sizeof(uint16_t);
  }

  // 3. Run ONNX Runtime inference
  std::vector<float> p;
  bool inferOk = false;
  {
    struct OrtUsedNotifier {
      ~OrtUsedNotifier() {
        g_ortLastUsedMs = GetTickCount64();
        if (g_hwnd && !g_unloading) {
          PostMessageW(g_hwnd, WM_APP_ORT_USED, 0, 0);
        }
      }
    } ortUsedNotifier;
    SrwExclusiveGuard ortGuard(&g_ort.lock);
    g_ortLastUsedMs = GetTickCount64();
    if (g_unloading || !g_ort.sess || g_ort.loadedPath != modelPath) {
      return false;
    }

    const OrtRawApi *api = g_ort.api;
    const int64_t inShape[4] = {1, spec.inChans, netH, netW};
    const char *inNames[] = {spec.inName.c_str()};
    const char *outNames[] = {spec.outName.c_str()};
    struct ScopedOrtVal {
      const OrtRawApi *api = nullptr;
      OrtValue *v = nullptr;
      ~ScopedOrtVal() {
        if (api && v) {
          api->ReleaseValue(v);
        }
      }
    };
    ScopedOrtVal inTensorGuard{api, nullptr};
    OrtStatus *st = api->CreateTensorWithDataAsOrtValue(
        g_ort.mem, rawInputPtr, rawInputBytes, inShape, 4, spec.elemType,
        &inTensorGuard.v);
    if (st || !inTensorGuard.v) {
      if (st)
        api->ReleaseStatus(st);
      return false;
    }
    struct ScopedOrtRo {
      const OrtRawApi *api = nullptr;
      OrtRunOptions *ro = nullptr;
      ActiveOrtRunGuard *active = nullptr;
      ~ScopedOrtRo() {
        if (active) {
          SrwExclusiveGuard guard(&active->lock);
          active->api = nullptr;
          active->ro = nullptr;
        }
        if (api && ro) {
          api->ReleaseRunOptions(ro);
        }
      }
    } roGuard{api, nullptr, nullptr};
    OrtStatus *stRo = api->CreateRunOptions(&roGuard.ro);
    if (stRo) {
      api->ReleaseStatus(stRo);
      roGuard.ro = nullptr;
    }
    bool aborted = false;
    if (roGuard.ro) {
      SrwExclusiveGuard guard(&g_activeOrtRun.lock);
      if (g_unloading.load()) {
        aborted = true;
      } else {
        g_activeOrtRun.api = api;
        g_activeOrtRun.ro = roGuard.ro;
        roGuard.active = &g_activeOrtRun;
      }
    }
    ScopedOrtVal outTensorGuard{api, nullptr};
    st = aborted ? nullptr
                 : api->Run(g_ort.sess, roGuard.ro, inNames, &inTensorGuard.v, 1,
                            outNames, 1, &outTensorGuard.v);
    if (roGuard.active) {
      SrwExclusiveGuard guard(&g_activeOrtRun.lock);
      g_activeOrtRun.api = nullptr;
      g_activeOrtRun.ro = nullptr;
      roGuard.active = nullptr;
    }
    if (!aborted && !st && outTensorGuard.v && !g_unloading) {
      int isTensor = 0;
      OrtStatus *stTensor = api->IsTensor(outTensorGuard.v, &isTensor);
      if (stTensor) {
        api->ReleaseStatus(stTensor);
      }
      void *shapeInfo = nullptr;
      int outElemType = 0;
      size_t outCount = 0;
      if (isTensor && !stTensor) {
        OrtStatus *stInfo =
            api->GetTensorTypeAndShape(outTensorGuard.v, &shapeInfo);
        if (stInfo) {
          api->ReleaseStatus(stInfo);
        } else if (shapeInfo) {
          OrtStatus *stType = api->GetTensorElementType(shapeInfo, &outElemType);
          OrtStatus *stCnt =
              api->GetTensorShapeElementCount(shapeInfo, &outCount);
          if (stType) {
            api->ReleaseStatus(stType);
            outElemType = 0;
          }
          if (stCnt) {
            api->ReleaseStatus(stCnt);
            outCount = 0;
          }
          api->ReleaseTensorTypeAndShapeInfo(shapeInfo);
        }
      }
      void *predRaw = nullptr;
      OrtStatus *st2 =
          (outCount >= netPixels && (outElemType == 1 || outElemType == 10))
              ? api->GetTensorMutableData(outTensorGuard.v, &predRaw)
              : nullptr;
      if (!st2 && predRaw) {
        std::vector<float> predF(netPixels);
        float outMin = 1e9f, outMax = -1e9f;
        if (outElemType == 10) {
          const uint16_t *p16 = static_cast<const uint16_t *>(predRaw);
          for (size_t i = 0; i < netPixels; i++) {
            const float v = Fp16ToFloat(p16[i]);
            predF[i] = v;
            outMin = std::min(outMin, v);
            outMax = std::max(outMax, v);
          }
        } else {
          const float *p32 = static_cast<const float *>(predRaw);
          for (size_t i = 0; i < netPixels; i++) {
            const float v = p32[i];
            predF[i] = v;
            outMin = std::min(outMin, v);
            outMax = std::max(outMax, v);
          }
        }
        // Auto-detect raw logits vs already-activated [0,1] probabilities
        const bool applySigmoid = (outMin < -0.05f || outMax > 1.05f);
        auto probAt = [&](int lx, int ly) {
          const float v = predF[(size_t)(padTop + ly) * netW + (padLeft + lx)];
          if (applySigmoid) {
            const float z = std::clamp(v, -20.0f, 20.0f);
            return 1.0f / (1.0f + std::exp(-z));
          }
          return std::clamp(v, 0.0f, 1.0f);
        };

        p.resize(kMaskPixels);
        const float sx = (float)nw / (float)kMaskSize;
        const float sy = (float)nh / (float)kMaskSize;
        for (int y = 0; y < kMaskSize; y++) {
          const float fy =
              std::clamp((y + 0.5f) * sy - 0.5f, 0.0f, (float)(nh - 1));
          const int y0 = (int)fy, y1 = std::min(y0 + 1, nh - 1);
          const float wy = fy - y0;
          for (int x = 0; x < kMaskSize; x++) {
            const float fx =
                std::clamp((x + 0.5f) * sx - 0.5f, 0.0f, (float)(nw - 1));
            const int x0 = (int)fx, x1 = std::min(x0 + 1, nw - 1);
            const float wx = fx - x0;
            p[(size_t)y * kMaskSize + x] =
                (probAt(x0, y0) * (1.0f - wx) + probAt(x1, y0) * wx) *
                    (1.0f - wy) +
                (probAt(x0, y1) * (1.0f - wx) + probAt(x1, y1) * wx) * wy;
          }
        }
        inferOk = true;
      } else if (st2) {
        api->ReleaseStatus(st2);
      }
    } else if (st) {
      api->ReleaseStatus(st);
    }
  }

  if (!inferOk || p.size() != kMaskPixels) {
    return false;
  }

  // Pure raw model output without post-processing or CV heuristics
  mask320.resize(kMaskPixels);
  for (size_t i = 0; i < kMaskPixels; i++) {
    mask320[i] = (uint8_t)std::clamp((int)std::lround(p[i] * 255.0f), 0, 255);
  }
  return true;
}

void SetHighPerfThread(bool enable) {
  SetThreadPriority(GetCurrentThread(), enable ? THREAD_PRIORITY_ABOVE_NORMAL
                                               : THREAD_PRIORITY_NORMAL);
  struct PowerThrottlingState {
    ULONG Version;
    ULONG ControlMask;
    ULONG StateMask;
  } pts{1, enable ? 1u : 0u, 0u};
  using FnSetThreadInfo = BOOL(WINAPI *)(HANDLE, int, LPVOID, ULONG);
  static auto fn = reinterpret_cast<FnSetThreadInfo>(GetProcAddress(
      GetModuleHandleW(L"kernel32.dll"), "SetThreadInformation"));
  if (fn) {
    fn(GetCurrentThread(), 3 /* ThreadPowerThrottling */, &pts, sizeof(pts));
  }
}

struct MaskRamEntry {
  std::wstring key;
  std::vector<uint8_t> mask320;
};

struct MaskRamCache {
  SRWLOCK lock = SRWLOCK_INIT;
  std::vector<MaskRamEntry> entries;

  bool Get(const std::wstring &key, std::vector<uint8_t> &out) {
    if (key.empty())
      return false;
    SrwSharedGuard guard(&lock);
    for (const auto &e : entries) {
      if (e.key == key) {
        out = e.mask320;
        return true;
      }
    }
    return false;
  }

  void Put(const std::wstring &key, const std::vector<uint8_t> &mask320) {
    if (key.empty() || mask320.size() != kSubMaskPixels)
      return;
    SrwExclusiveGuard guard(&lock);
    for (auto &e : entries) {
      if (e.key == key) {
        e.mask320 = mask320;
        return;
      }
    }
    if (entries.size() >= 8) {
      entries.erase(entries.begin());
    }
    entries.push_back({key, mask320});
  }

  void Clear() {
    SrwExclusiveGuard guard(&lock);
    entries.clear();
  }
};

MaskRamCache g_maskRam;

bool EnsureMask320Cached(IWICImagingFactory *wic,
                         const std::vector<uint32_t> &pixels, SIZE size,
                         std::vector<uint8_t> &mask320) {
  const std::wstring cachePath = ComputeMaskCachePath(pixels, size);
  if (g_maskRam.Get(cachePath, mask320)) {
    return true;
  }
  if (LoadCachedMask320(wic, cachePath, mask320)) {
    g_maskRam.Put(cachePath, mask320);
    return true;
  }
  if (RunSubCutInference(pixels, size, mask320)) {
    SaveCachedMask320(wic, cachePath, mask320);
    g_maskRam.Put(cachePath, mask320);
    return true;
  }
  return false;
}

// Clean bilinear upsampling from maskGrid (gridS x gridS) to W x H without
// altering probabilities.
void UpsampleMaskBilinear(const std::vector<uint8_t> &maskGrid, int gridS,
                          int W, int H, std::vector<uint8_t> &outAlpha) {
  const size_t N = (size_t)W * H;
  outAlpha.assign(N, 0);
  if (W <= 0 || H <= 0 || gridS < 2 ||
      maskGrid.size() < (size_t)gridS * gridS) {
    return;
  }
  const float sx = (float)(gridS - 1) / (float)std::max(1, W - 1);
  const float sy = (float)(gridS - 1) / (float)std::max(1, H - 1);
  for (int y = 0; y < H; y++) {
    const float fy = (float)y * sy;
    const int y0 = (int)fy, y1 = std::min(y0 + 1, gridS - 1);
    const float wy = fy - y0;
    const size_t r0 = (size_t)y0 * gridS, r1 = (size_t)y1 * gridS;
    const size_t outRow = (size_t)y * W;
    for (int x = 0; x < W; x++) {
      const float fx = (float)x * sx;
      const int x0 = (int)fx, x1 = std::min(x0 + 1, gridS - 1);
      const float wx = fx - x0;
      const float v =
          (maskGrid[r0 + x0] * (1.0f - wx) + maskGrid[r0 + x1] * wx) *
              (1.0f - wy) +
          (maskGrid[r1 + x0] * (1.0f - wx) + maskGrid[r1 + x1] * wx) * wy;
      outAlpha[outRow + x] = (uint8_t)std::clamp((int)std::lround(v), 0, 255);
    }
  }
}

// O(N) separable sliding-window box filter on a S x S float grid.
void BoxFilterSquare(const std::vector<float> &src, int S, int r,
                     std::vector<float> &tmp, std::vector<float> &dst) {
  const size_t NN = (size_t)S * S;
  tmp.resize(NN);
  dst.resize(NN);
  const float invW = 1.0f / (float)(2 * r + 1);

  // Horizontal pass
  for (int y = 0; y < S; y++) {
    const float *row = src.data() + (size_t)y * S;
    float *out = tmp.data() + (size_t)y * S;
    float sum = row[0] * (float)(r + 1);
    for (int k = 1; k <= r; k++) {
      sum += row[std::min(k, S - 1)];
    }
    for (int x = 0; x < S; x++) {
      out[x] = sum * invW;
      sum += row[std::min(x + r + 1, S - 1)] - row[std::max(x - r, 0)];
    }
  }

  // Vertical pass
  for (int x = 0; x < S; x++) {
    float sum = tmp[x] * (float)(r + 1);
    for (int k = 1; k <= r; k++) {
      sum += tmp[(size_t)std::min(k, S - 1) * S + x];
    }
    for (int y = 0; y < S; y++) {
      dst[(size_t)y * S + x] = sum * invW;
      sum += tmp[(size_t)std::min(y + r + 1, S - 1) * S + x] -
             tmp[(size_t)std::max(y - r, 0) * S + x];
    }
  }
}

// Fast Guided Filter: computes linear edge-transfer coefficients (a, b) at
// gridS x gridS, then applies q = a * I + b at full W x H resolution.
void UpsampleMaskGuided(const std::vector<uint8_t> &maskGrid, int gridS,
                        const std::vector<uint32_t> &guidePx, int W, int H,
                        std::vector<uint8_t> &outAlpha) {
  const size_t N = (size_t)W * H;
  if (W <= 0 || H <= 0 || gridS < 8 ||
      maskGrid.size() < (size_t)gridS * gridS || guidePx.size() < N) {
    UpsampleMaskBilinear(maskGrid, gridS, W, H, outAlpha);
    return;
  }

  const size_t G = (size_t)gridS * gridS;
  std::vector<float> I(G), p(G), II(G), Ip(G);
  const float inv255 = 1.0f / 255.0f;
  const float lumScale = 1.0f / (255.0f * 255.0f);

  // 1. Sample full-res guide luminance into gridS x gridS (aligned with bilinear endpoints)
  for (int gy = 0; gy < gridS; gy++) {
    const int sy = (H > 1) ? (gy * (H - 1)) / (gridS - 1) : 0;
    const uint32_t *srcRow = guidePx.data() + (size_t)sy * W;
    const size_t gRow = (size_t)gy * gridS;
    for (int gx = 0; gx < gridS; gx++) {
      const int sx = (W > 1) ? (gx * (W - 1)) / (gridS - 1) : 0;
      const uint32_t px = srcRow[sx];
      const float r = (float)((px >> 16) & 0xFF);
      const float g = (float)((px >> 8) & 0xFF);
      const float b = (float)(px & 0xFF);
      const float lum = (77.0f * r + 150.0f * g + 29.0f * b) * lumScale;
      const float m = (float)maskGrid[gRow + gx] * inv255;
      I[gRow + gx] = lum;
      p[gRow + gx] = m;
      II[gRow + gx] = lum * lum;
      Ip[gRow + gx] = lum * m;
    }
  }

  // 2. Local window stats at gridS x gridS (r=4 => 9x9 window, eps=1e-3)
  constexpr int kRadius = 4;
  constexpr float kEps = 1e-3f;
  std::vector<float> tmp, meanI, meanp, meanII, meanIp, a(G), b(G), meanA, meanB;
  BoxFilterSquare(I, gridS, kRadius, tmp, meanI);
  BoxFilterSquare(p, gridS, kRadius, tmp, meanp);
  BoxFilterSquare(II, gridS, kRadius, tmp, meanII);
  BoxFilterSquare(Ip, gridS, kRadius, tmp, meanIp);

  for (size_t i = 0; i < G; i++) {
    const float varI = std::max(0.0f, meanII[i] - meanI[i] * meanI[i]);
    const float covIp = meanIp[i] - meanI[i] * meanp[i];
    const float ai = covIp / (varI + kEps);
    a[i] = ai;
    b[i] = meanp[i] - ai * meanI[i];
  }

  BoxFilterSquare(a, gridS, kRadius, tmp, meanA);
  BoxFilterSquare(b, gridS, kRadius, tmp, meanB);

  // 3. Bilinearly upsample (meanA, meanB) and apply q = a * I_full + b
  outAlpha.assign(N, 0);
  const float sx = (float)(gridS - 1) / (float)std::max(1, W - 1);
  const float sy = (float)(gridS - 1) / (float)std::max(1, H - 1);
  for (int y = 0; y < H; y++) {
    const float fy = (float)y * sy;
    const int y0 = (int)fy, y1 = std::min(y0 + 1, gridS - 1);
    const float wy = fy - y0;
    const size_t r0 = (size_t)y0 * gridS, r1 = (size_t)y1 * gridS;
    const size_t outRow = (size_t)y * W;
    for (int x = 0; x < W; x++) {
      const float fx = (float)x * sx;
      const int x0 = (int)fx, x1 = std::min(x0 + 1, gridS - 1);
      const float wx = fx - x0;
      const float w00 = (1.0f - wx) * (1.0f - wy);
      const float w10 = wx * (1.0f - wy);
      const float w01 = (1.0f - wx) * wy;
      const float w11 = wx * wy;
      const float ax = meanA[r0 + x0] * w00 + meanA[r0 + x1] * w10 +
                       meanA[r1 + x0] * w01 + meanA[r1 + x1] * w11;
      const float bx = meanB[r0 + x0] * w00 + meanB[r0 + x1] * w10 +
                       meanB[r1 + x0] * w01 + meanB[r1 + x1] * w11;
      const float pxVal =
          (maskGrid[r0 + x0] * w00 + maskGrid[r0 + x1] * w10 +
           maskGrid[r1 + x0] * w01 + maskGrid[r1 + x1] * w11) *
          inv255;
      const uint32_t px = guidePx[outRow + x];
      const float r = (float)((px >> 16) & 0xFF);
      const float g = (float)((px >> 8) & 0xFF);
      const float bl = (float)(px & 0xFF);
      const float lum = (77.0f * r + 150.0f * g + 29.0f * bl) * lumScale;
      const float qGuided = std::clamp(ax * lum + bx, 0.0f, 1.0f);
      const float edgeW =
          std::clamp(std::min(pxVal, 1.0f - pxVal) / 0.08f, 0.0f, 1.0f);
      const float q = pxVal * (1.0f - edgeW) + qGuided * edgeW;
      outAlpha[outRow + x] = (uint8_t)std::lround(q * 255.0f);
    }
  }
}

bool AutoDetectSubject(IWICImagingFactory *wic,
                       const std::vector<uint32_t> &pixels, SIZE size,
                       std::vector<uint8_t> &outMask) {
  const int W = size.cx, H = size.cy;
  if (W < 32 || H < 32 || pixels.size() < (size_t)W * H) {
    return false;
  }
  const size_t N = (size_t)W * H;

  // 1. Try RAM cache -> disk cache -> live ONNX model via
  // System32\onnxruntime.dll
  std::vector<uint8_t> mask320;
  const bool gotNetMask = EnsureMask320Cached(wic, pixels, size, mask320);

  if (gotNetMask && mask320.size() == kSubMaskPixels) {
    std::vector<uint8_t> alphaFull;
    UpsampleMaskGuided(mask320, kSubMaskSize, pixels, W, H, alphaFull);
    outMask.assign(N, 0);
    size_t covered = 0;
    for (size_t i = 0; i < N; i++) {
      if (alphaFull[i] >= 128) {
        outMask[i] = 1;
        covered++;
      }
    }
    if (covered > N / 500 && covered < N * 95 / 100) {
      return true;
    }
    outMask.clear();
  }

  // 2. Fallback to pure-C++ detector when SubCut returned low-confidence/empty
  // or ORT unavailable
  return AutoDetectSubjectPureCV(pixels, size, outMask);
}

struct InkAnim {
  SIZE size{};
  bool subject = false;
  std::vector<uint32_t> src;    // the new picture on the monitor (opaque)
  std::vector<uint32_t> frame;  // what is shown now (premultiplied)
  std::vector<uint32_t> order;  // pixels sorted by reveal time
  std::vector<uint32_t> bstart; // where each reveal time starts in `order`
  std::vector<InkLine> lines;
  uint8_t alphaLut[2 * kInkFeather + 1] = {};
  uint8_t rimLut[2 * kInkFeather + 1] = {};
  uint8_t wetLut[kInkWetTrail + 1] = {};
  int lastP = -kInkFeather - 1;
  ID2D1Factory *factory = nullptr;
  ComPtr<ID2D1Bitmap> reveal;
  ComPtr<ID2D1StrokeStyle> stroke;

  // The heavy part (no drawing): the picture's pixels, the subject's
  // outline and every pixel's reveal time.
  bool Prepare(IWICImagingFactory *wic, IWICBitmapSource *picture,
               const D2D1_RECT_F &pictureRect, SIZE monitorSize,
               COLORREF background, DESKTOP_WALLPAPER_POSITION position,
               const std::wstring &subjectPath) {
    size = monitorSize;
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !picture) {
      return false;
    }
    const size_t N = (size_t)W * H;
    UINT pw = 0, ph = 0;
    if (FAILED(picture->GetSize(&pw, &ph)) || !pw || !ph) {
      return false;
    }
    std::vector<uint32_t> px((size_t)pw * ph);
    if (FAILED(picture->CopyPixels(nullptr, pw * 4, (UINT)(px.size() * 4),
                                   (BYTE *)px.data()))) {
      return false;
    }
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    src.assign(N, bg);
    const int ox = (int)std::floor(pictureRect.left);
    const int oy = (int)std::floor(pictureRect.top);
    for (int y = 0; y < (int)ph; y++) {
      const int dy = y + oy;
      if (dy < 0 || dy >= H) {
        continue;
      }
      for (int x = 0; x < (int)pw; x++) {
        const int dx = x + ox;
        if (dx >= 0 && dx < W) {
          src[(size_t)dy * W + dx] = px[(size_t)y * pw + x] | 0xFF000000u;
        }
      }
    }
    px.clear();
    px.shrink_to_fit();

    InkNoise noise;
    noise.Build(size, std::random_device{}());
    std::vector<uint16_t> T;
    subject = false;
    if (!subjectPath.empty()) {
      D2D1_RECT_F place{};
      ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
          wic, subjectPath.c_str(), size, position, &place);
      UINT sw = 0, sh = 0;
      if (pic && SUCCEEDED(pic->GetSize(&sw, &sh)) && sw && sh) {
        std::vector<uint32_t> sp((size_t)sw * sh);
        if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4, (UINT)(sp.size() * 4),
                                      (BYTE *)sp.data()))) {
          std::vector<uint8_t> mask(N, 0);
          const int sx0 = (int)std::floor(place.left);
          const int sy0 = (int)std::floor(place.top);
          size_t covered = 0;
          for (int y = 0; y < (int)sh; y++) {
            const int dy = y + sy0;
            if (dy < 0 || dy >= H) {
              continue;
            }
            for (int x = 0; x < (int)sw; x++) {
              const int dx = x + sx0;
              if (dx >= 0 && dx < W && (sp[(size_t)y * sw + x] >> 24) >= 128) {
                mask[(size_t)dy * W + dx] = 1;
                covered++;
              }
            }
          }
          // (A picture with no transparency, or almost nothing in
          // it, has no subject to outline.)
          if (covered > N / 500 && covered < N * 97 / 100) {
            subject = InkBuildSubject(mask, size, noise, &T, &lines);
          }
        }
      }
    }
    // If no manual cutout was supplied or found, auto-detect subject from
    // wallpaper
    if (!subject) {
      std::vector<uint8_t> autoMask;
      if (AutoDetectSubject(wic, src, size, autoMask)) {
        subject = InkBuildSubject(autoMask, size, noise, &T, &lines);
      }
    }
    if (!subject) {
      lines.clear();
      InkBuildSplatter(size, noise, &T);
    }

    // Pixels sorted by reveal time.
    bstart.assign(kInkT + 2, 0);
    for (size_t i = 0; i < N; i++) {
      bstart[T[i] + 1]++;
    }
    for (int v = 0; v <= kInkT; v++) {
      bstart[v + 1] += bstart[v];
    }
    order.resize(N);
    std::vector<uint32_t> next(bstart.begin(), bstart.begin() + kInkT + 1);
    for (size_t i = 0; i < N; i++) {
      order[next[T[i]]++] = (uint32_t)i;
    }
    // The soft edge, and a faint bright rim on it (wet ink).
    for (int d = -kInkFeather; d <= kInkFeather; d++) {
      const float s = (d + kInkFeather) / (2.0f * kInkFeather);
      const float e = s * s * (3 - 2 * s);
      alphaLut[d + kInkFeather] = (uint8_t)std::lround(e * 255);
      rimLut[d + kInkFeather] = (uint8_t)std::lround(4 * e * (1 - e) * 46);
    }
    for (int d = 0; d <= kInkWetTrail; d++) {
      const float q = 1.0f - (float)d / (float)kInkWetTrail;
      wetLut[d] = (uint8_t)std::lround(255.0f * q * q);
    }
    frame.assign(N, 0);
    lastP = -kInkFeather - 1;
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target, ID2D1Factory *f) {
    factory = f;
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    if (FAILED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()))) {
      return false;
    }
    factory->CreateStrokeStyle(
        D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                    D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
        nullptr, 0, stroke.GetAddressOf());
    return true;
  }

  void Release() {
    reveal.Reset();
    stroke.Reset();
    factory = nullptr;
  }

  // The pencil: each outline is drawn from its start to its end (fast), as
  // a thin white line with a soft icy glow and a bright pen tip; it fades
  // away once the ink is bleeding.
  void DrawSketch(ID2D1DCRenderTarget *target, float t) {
    const float x = std::clamp(t / 0.20f, 0.0f, 1.0f);
    const float f = 1 - (1 - x) * (1 - x);
    const float fade =
        t < 0.38f ? 1.0f : std::max(0.0f, 1 - (t - 0.38f) / 0.16f);
    if (f <= 0 || fade <= 0 || !factory) {
      return;
    }
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
    if (!brush) {
      return;
    }
    const float sc = std::max(1.0f, size.cy / 1080.0f);
    const float lineK = g_inkLine / 100.0f;
    const float glowK = g_inkGlow / 100.0f;
    // A flash of glow when the marker closes the outline.
    const float pz = (t - 0.34f) / 0.05f;
    const float pulse = std::exp(-pz * pz);
    const float widths[3] = {11 * sc * lineK * (1.0f + 0.6f * pulse),
                             5.5f * sc * lineK * (1.0f + 0.4f * pulse),
                             std::max(0.8f, 1.8f * sc * lineK)};
    const float alphas[3] = {
        std::min(1.0f, 0.10f * glowK * (1.0f + 2.0f * pulse)),
        std::min(1.0f, 0.22f * glowK * (1.0f + 1.6f * pulse)),
        std::min(1.0f, 0.95f * (0.5f + 0.5f * glowK))};
    for (const InkLine &line : lines) {
      const int n = (int)line.pts.size();
      const int count = std::clamp((int)(f * (n - 1)) + 1, 2, n);
      ComPtr<ID2D1PathGeometry> geometry;
      ComPtr<ID2D1GeometrySink> sink;
      if (FAILED(factory->CreatePathGeometry(geometry.GetAddressOf())) ||
          FAILED(geometry->Open(sink.GetAddressOf()))) {
        continue;
      }
      sink->BeginFigure(line.pts[0], D2D1_FIGURE_BEGIN_HOLLOW);
      sink->AddLines(line.pts.data() + 1, (UINT32)(count - 1));
      sink->EndFigure(D2D1_FIGURE_END_OPEN);
      sink->Close();
      for (int k = 0; k < 3; k++) {
        brush->SetColor(k < 2
                            ? D2D1::ColorF(0.62f, 0.86f, 1.0f, alphas[k] * fade)
                            : D2D1::ColorF(1, 1, 1, alphas[k] * fade));
        target->DrawGeometry(geometry.Get(), brush.Get(), widths[k],
                             stroke.Get());
      }
      if (f < 1) {
        const D2D1_POINT_2F head = line.pts[count - 1];
        brush->SetColor(D2D1::ColorF(0.62f, 0.86f, 1.0f,
                                     std::min(1.0f, 0.35f * glowK) * fade));
        target->FillEllipse(D2D1::Ellipse(head, 8 * sc * lineK, 8 * sc * lineK),
                            brush.Get());
        brush->SetColor(D2D1::ColorF(1, 1, 1, alphas[2] * fade));
        target->FillEllipse(D2D1::Ellipse(head, std::max(1.2f, 3 * sc * lineK),
                                          std::max(1.2f, 3 * sc * lineK)),
                            brush.Get());
      }
    }
  }

  // t: 0..1 through the transition. Draws into the (already begun) target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal) {
      return;
    }
    const float t = (float)std::clamp(time, 0.0, 1.0);
    // (The drops slow down as they merge; the subject's phases are linear.)
    const float prog = subject ? t : 1 - std::pow(1 - t, 1.15f);
    const int P =
        (int)std::lround(prog * (kInkT + 2 * kInkFeather)) - kInkFeather;
    // Subject mode: pixels just behind the front are redrawn each frame
    // a bit darker (wet ink) and settle to their real colours. The wet
    // look is gone by the end.
    const int trail = subject ? kInkWetTrail : 0;
    const float wetFade = 1.0f - std::clamp((t - 0.90f) / 0.10f, 0.0f, 1.0f);
    const int lo = std::max(0, lastP - kInkFeather - trail);
    const int hi = std::min(kInkT, P + kInkFeather);
    for (int tv = lo; tv <= hi; tv++) {
      const int diff = std::clamp(P - tv, -kInkFeather, kInkFeather);
      const unsigned a = alphaLut[diff + kInkFeather];
      const unsigned rim = rimLut[diff + kInkFeather];
      unsigned wet = 0;
      if (trail > 0) {
        const int behind = std::clamp(P - tv, 0, kInkWetTrail);
        wet = (unsigned)(wetLut[behind] * wetFade);
      }
      for (uint32_t k = bstart[tv]; k < bstart[tv + 1]; k++) {
        const uint32_t idx = order[k];
        uint32_t s = src[idx];
        if (wet) {
          s = InkWet(s, wet);
        }
        if (a == 255 && rim == 0) {
          frame[idx] = s;
          continue;
        }
        auto mix = [&](unsigned c) {
          return std::min(255u, (c * a + 127) / 255 + rim);
        };
        frame[idx] = (std::min(255u, a + rim) << 24) |
                     (mix((s >> 16) & 255) << 16) | (mix((s >> 8) & 255) << 8) |
                     mix(s & 255);
      }
    }
    lastP = P;
    reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    if (subject) {
      DrawSketch(target, t);
    }
  }
};

// ---------------------------------------------------------------------------
// The slash transition: the wallpaper is cut into tilted strips. In a quick
// wave each strip comes forward, turns 180 degrees about its own axis (old
// picture on the front, new one on the back, swapped when it is edge-on),
// then drops flat. Perspective is done on the CPU: every screen pixel is
// mapped back to a point on a strip (closed form), so the turn is exact.
// ---------------------------------------------------------------------------

constexpr int kSlashStrips = 6;
constexpr float kSlashTiltDeg = 20.0f;       // lean of the cuts from vertical
constexpr double kSlashStagger = 0.085;      // start delay between neighbours
constexpr float kSlashLift = 0.10f;          // how far a strip comes forward
constexpr float kSlashGap = 0.16f;           // how much a lifted strip narrows
constexpr float kSlashShade = 0.50f;         // darkness when edge-on
constexpr uint32_t kSlashVoid = 0xFF07080Au; // the near-black behind

// Blend of two opaque/premultiplied pixels, t = 0..256 (two channels a time).
inline uint32_t SlashLerp(uint32_t a, uint32_t b, uint32_t t) {
  const uint32_t rb =
      (((a & 0x00FF00FFu) * (256 - t) + (b & 0x00FF00FFu) * t) >> 8) &
      0x00FF00FFu;
  const uint32_t ag =
      (((a >> 8) & 0x00FF00FFu) * (256 - t) + ((b >> 8) & 0x00FF00FFu) * t) &
      0xFF00FF00u;
  return rb | ag;
}

// Darkens an opaque pixel, sh = 0..256.
inline uint32_t SlashShadeColor(uint32_t c, uint32_t sh) {
  const uint32_t rb = (((c & 0x00FF00FFu) * sh) >> 8) & 0x00FF00FFu;
  const uint32_t g = ((((c >> 8) & 0xFFu) * sh) >> 8) & 0xFFu;
  return 0xFF000000u | rb | (g << 8);
}

// Bilinear sample at (x, y), in pixel-centre coordinates.
inline uint32_t SlashSample(const uint32_t *img, int W, int H, float x,
                            float y) {
  x -= 0.5f;
  y -= 0.5f;
  int x0 = (int)std::floor(x);
  int y0 = (int)std::floor(y);
  const uint32_t fx = (uint32_t)((x - (float)x0) * 256.0f);
  const uint32_t fy = (uint32_t)((y - (float)y0) * 256.0f);
  const int x1 = std::clamp(x0 + 1, 0, W - 1);
  const int y1 = std::clamp(y0 + 1, 0, H - 1);
  x0 = std::clamp(x0, 0, W - 1);
  y0 = std::clamp(y0, 0, H - 1);
  const uint32_t *r0 = img + (size_t)y0 * W;
  const uint32_t *r1 = img + (size_t)y1 * W;
  return SlashLerp(SlashLerp(r0[x0], r0[x1], fx), SlashLerp(r1[x0], r1[x1], fx),
                   fy);
}

struct SlashAnim {
  SIZE size{};
  std::vector<uint32_t> oldPx, newPx, frame; // opaque, monitor-sized
  float F = 1;                               // camera distance
  float half = 0; // half the screen's extent across the strips
  float stripW = 0;
  float cosP = 1, sinP = 0; // the strips' across-direction n = (cosP, sinP)
  ComPtr<ID2D1Bitmap> reveal;

  // A picture placed on the monitor (what Windows would show), opaque.
  static bool Compose(IWICBitmapSource *picture, const D2D1_RECT_F &rect,
                      SIZE size, uint32_t bg, std::vector<uint32_t> *out) {
    const int W = size.cx, H = size.cy;
    out->assign((size_t)W * H, bg);
    if (!picture) {
      return true;
    }
    UINT pw = 0, ph = 0;
    if (FAILED(picture->GetSize(&pw, &ph)) || !pw || !ph) {
      return false;
    }
    std::vector<uint32_t> px((size_t)pw * ph);
    if (FAILED(picture->CopyPixels(nullptr, pw * 4, (UINT)(px.size() * 4),
                                   (BYTE *)px.data()))) {
      return false;
    }
    const int ox = (int)std::floor(rect.left);
    const int oy = (int)std::floor(rect.top);
    for (int y = 0; y < (int)ph; y++) {
      const int dy = y + oy;
      if (dy < 0 || dy >= H) {
        continue;
      }
      for (int x = 0; x < (int)pw; x++) {
        const int dx = x + ox;
        if (dx >= 0 && dx < W) {
          (*out)[(size_t)dy * W + dx] = px[(size_t)y * pw + x] | 0xFF000000u;
        }
      }
    }
    return true;
  }

  bool Prepare(IWICBitmapSource *newPicture, const D2D1_RECT_F &newRect,
               IWICBitmapSource *oldPicture, const D2D1_RECT_F &oldRect,
               SIZE monitorSize, COLORREF background) {
    size = monitorSize;
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !newPicture) {
      return false;
    }
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    if (!Compose(newPicture, newRect, size, bg, &newPx)) {
      return false;
    }
    // (No readable old picture = the plain background colour.)
    Compose(oldPicture, oldRect, size, bg, &oldPx);
    if (oldPx.size() != newPx.size()) {
      oldPx.assign(newPx.size(), bg);
    }
    frame.assign(newPx.size(), kSlashVoid);
    const float phi = kSlashTiltDeg * 3.14159265f / 180.0f;
    cosP = std::cos(phi);
    sinP = std::sin(phi);
    half = 0.5f * ((float)W * cosP + (float)H * sinP);
    stripW = 2 * half / kSlashStrips;
    F = 1.7f * (float)std::min(W, H);
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target) {
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    return SUCCEEDED(target->CreateBitmap(
        D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        reveal.GetAddressOf()));
  }

  void Release() {
    reveal.Reset();
    oldPx.clear();
    oldPx.shrink_to_fit();
    newPx.clear();
    newPx.shrink_to_fit();
    frame.clear();
    frame.shrink_to_fit();
  }

  // A strip lying flat (before it starts: the old picture; after: the new).
  void DrawFlat(int k, bool useNew) {
    const int W = size.cx, H = size.cy;
    const float Cx = W * 0.5f, Cy = H * 0.5f;
    const float a = -half + (k + 0.5f) * stripW;
    const float hw = stripW * 0.5f + 1.5f; // (a little overlap: no seams)
    const uint32_t *src = (useNew ? newPx : oldPx).data();
    for (int y = 0; y < H; y++) {
      const float base = (y + 0.5f - Cy) * sinP;
      const int x0 =
          std::max(0, (int)std::floor((a - hw - 1 - base) / cosP + Cx - 0.5f));
      const int x1 = std::min(
          W - 1, (int)std::ceil((a + hw + 1 - base) / cosP + Cx - 0.5f));
      uint32_t *row = frame.data() + (size_t)y * W;
      const uint32_t *srow = src + (size_t)y * W;
      for (int x = x0; x <= x1; x++) {
        const float q = (x + 0.5f - Cx) * cosP + base;
        const float cov = 0.5f + hw - std::fabs(q - a);
        if (cov <= 0) {
          continue;
        }
        row[x] = cov >= 1.0f
                     ? srow[x]
                     : SlashLerp(row[x], srow[x], (uint32_t)(cov * 256.0f));
      }
    }
  }

  // A strip in the air: lifted by liftN (0..1), turned by theta (0..pi).
  // Coordinates are measured from the screen's centre C: n = (cosP, sinP)
  // across the strips, d = (-sinP, cosP) along them. The strip's axis is at
  // n-offset `a`; a point of it at distance u from the axis, after the turn
  // and the perspective, lands at
  //   q = F (a + u cos) / (F - L - u sin)
  // which is solved for u from the pixel's q.
  void DrawLifted(int k, float liftN, float theta) {
    const int W = size.cx, H = size.cy;
    const float Cx = W * 0.5f, Cy = H * 0.5f;
    const float a = -half + (k + 0.5f) * stripW;
    const float hwBase = stripW * 0.5f;
    const float hw = hwBase * (1.0f - kSlashGap * liftN);
    const float L = liftN * kSlashLift * F;
    const float c = std::cos(theta), sn = std::sin(theta);
    // Which face looks at the camera (and how fast the picture moves).
    const float K = c * (F - L) + sn * a;
    const bool back = K < 0;
    const float absK = std::max(std::fabs(K), 1e-3f);
    const float shadeBase = 1.0f - kSlashShade * sn;
    auto qAt = [&](float u) { return F * (a + u * c) / (F - L - u * sn); };
    const float q1 = qAt(-hw), q2 = qAt(hw);
    const float qmin = std::min(q1, q2) - 2;
    const float qmax = std::max(q1, q2) + 2;
    const uint32_t *src = (back ? newPx : oldPx).data();
    const float nx = cosP, ny = sinP, dx = -sinP, dy = cosP;
    for (int y = 0; y < H; y++) {
      const float ys = y + 0.5f - Cy;
      const float base = ys * sinP;
      const int x0 =
          std::max(0, (int)std::floor((qmin - base) / cosP + Cx - 0.5f));
      const int x1 =
          std::min(W - 1, (int)std::ceil((qmax - base) / cosP + Cx - 0.5f));
      uint32_t *row = frame.data() + (size_t)y * W;
      for (int x = x0; x <= x1; x++) {
        const float xs = x + 0.5f - Cx;
        const float q = xs * cosP + base;
        const float qd = -xs * sinP + ys * cosP;
        const float den = F * c + q * sn;
        if (std::fabs(den) < 1e-3f) {
          continue;
        }
        const float u = (q * (F - L) - F * a) / den;
        const float au = std::fabs(u);
        const float zd = F - L - u * sn; // distance to the camera
        if (au > hw + 3 || zd < 1.0f) {
          continue;
        }
        // Soft edge, in screen pixels.
        const float cov = 0.5f + (hw - au) * (F * absK / (zd * zd));
        if (cov <= 0) {
          continue;
        }
        // Back to the flat strip: along it, and across (the back is
        // seen mirrored, so it reads the other way: not mirrored).
        const float tAlong = qd * (zd / F);
        const float off = back ? a - u : a + u;
        const float sx = Cx + tAlong * dx + off * nx;
        const float sy = Cy + tAlong * dy + off * ny;
        if (sx < 0 || sx >= W || sy < 0 || sy >= H) {
          continue;
        }
        uint32_t col = SlashSample(src, W, H, sx, sy);
        const float sh =
            std::clamp(shadeBase + 0.14f * (u / hwBase) * sn, 0.15f, 1.0f);
        const uint32_t sh256 = (uint32_t)(sh * 256.0f);
        if (sh256 < 256) {
          col = SlashShadeColor(col, sh256);
        }
        row[x] = cov >= 1.0f ? col
                             : SlashLerp(row[x], col, (uint32_t)(cov * 256.0f));
      }
    }
  }

  // time: 0..1 through the transition. Draws into the (already begun)
  // target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal || frame.empty()) {
      return;
    }
    auto clamp01 = [](double v) { return std::clamp(v, 0.0, 1.0); };
    auto easeOut = [](double x) {
      const double y = 1 - x;
      return 1 - y * y * y;
    };
    auto easeInOut = [](double x) {
      return x < 0.5 ? 4 * x * x * x : 1 - std::pow(-2 * x + 2, 3) / 2;
    };
    const double t = clamp01(time);
    struct Pose {
      int k;
      float lift, theta;
      bool idle, newFace;
    };
    Pose poses[kSlashStrips];
    const double span = 1.0 - (kSlashStrips - 1) * kSlashStagger;
    for (int k = 0; k < kSlashStrips; k++) {
      // Each strip's own 0..1: lift, then the turn, then the drop.
      const double tau = clamp01((t - k * kSlashStagger) / span);
      const double up = easeOut(clamp01(tau / 0.25));
      const double flip = easeInOut(clamp01((tau - 0.14) / 0.58));
      const double drop = easeOut(clamp01((tau - 0.72) / 0.28));
      poses[k] = {k, (float)(up * (1 - drop)), (float)(3.14159265 * flip),
                  tau <= 0 || tau >= 1, tau >= 1};
    }
    // The ones nearest the camera last.
    std::stable_sort(
        poses, poses + kSlashStrips,
        [](const Pose &a, const Pose &b) { return a.lift < b.lift; });
    std::fill(frame.begin(), frame.end(), kSlashVoid);
    for (const Pose &p : poses) {
      if (p.idle) {
        DrawFlat(p.k, p.newFace);
      } else {
        DrawLifted(p.k, p.lift, p.theta);
      }
    }
    reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
  }
};

// ---------------------------------------------------------------------------
// The whip transition: the wallpaper (a plane) pulls back, tilts and slices
// into 10 vertical strips with gaps and a stepped up / down stagger; then the
// whole plane whip-spins 540 degrees about its own vertical axis in strong
// perspective (old picture on the front faces, new one on the back faces),
// and finally straightens, closes the gaps and locks into the new picture.
//
// Every screen pixel is mapped back onto a strip by a ray / plane
// intersection (closed form, one division), so the perspective is exact.
// Rows are split between a few worker threads.
// ---------------------------------------------------------------------------

constexpr int kWhipStrips = 10;
constexpr float kWhipTiltDeg = -9.0f; // roll of the pulled-back plane
constexpr float kWhipPull = 0.22f;    // pull back (share of camera distance)
constexpr float kWhipGap = 0.10f;     // spread between strips (share of width)
constexpr float kWhipStep = 0.055f;   // up / down stagger (share of height)
constexpr float kWhipShade = 0.45f;   // darkness when a strip is edge-on
constexpr double kWhipSpinFrom = 0.17; // the spin's window (share of time)
constexpr double kWhipSpinTo = 0.80;
constexpr double kWhipSpinStagger = 0.0028; // delay between neighbours
constexpr uint32_t kWhipDark = 0xFF0A0B0Eu;
constexpr uint32_t kWhipLight = 0xFFE6DDCCu;

struct WhipStripState {
  float c = 1, sn = 0;          // cos / sin of the strip's spin
  float xc = 0;                 // centre of the strip in the flat picture
  float dk = 0;                 // its up / down step
  float shade = 1;              // 1 = facing the camera
  float zc = 0;                 // depth of its centre (painter's order)
  bool frontNew = false;        // its front face already shows the new picture
  float cx[4] = {}, cy[4] = {}; // corners on the screen (from the centre)
  float ymin = 0, ymax = 0;
  bool wide = false; // a corner is too close to the camera
};

struct WhipFrame {
  WhipStripState st[kWhipStrips];
  int order[kWhipStrips] = {};
  float F = 1, M0 = 1, cosR = 1, sinR = 0, g = 0, ov = 0;
};

struct WhipAnim;
DWORD WINAPI WhipWorker(LPVOID parameter);

struct WhipJob {
  WhipAnim *self;
  int y0, y1;
  const WhipFrame *frame;
};

struct WhipAnim {
  SIZE size{};
  std::vector<uint32_t> oldPx, newPx, frame;
  uint32_t voidColor = kWhipDark;
  float F = 1;
  ComPtr<ID2D1Bitmap> reveal;

  bool Prepare(IWICBitmapSource *newPicture, const D2D1_RECT_F &newRect,
               IWICBitmapSource *oldPicture, const D2D1_RECT_F &oldRect,
               SIZE monitorSize, COLORREF background) {
    size = monitorSize;
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !newPicture) {
      return false;
    }
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
      return false;
    }
    // (No readable old picture = the plain background colour.)
    SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
    if (oldPx.size() != newPx.size()) {
      oldPx.assign(newPx.size(), bg);
    }
    voidColor = g_whipLight ? kWhipLight : kWhipDark;
    frame.assign(newPx.size(), voidColor);
    F = 0.9f * (float)W; // camera distance: strong perspective
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target) {
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    return SUCCEEDED(target->CreateBitmap(
        D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        reveal.GetAddressOf()));
  }

  void Release() {
    reveal.Reset();
    oldPx.clear();
    oldPx.shrink_to_fit();
    newPx.clear();
    newPx.shrink_to_fit();
    frame.clear();
    frame.shrink_to_fit();
  }

  // Draws the rows y0..y1 (the backdrop, then the strips far to near).
  // A strip at spin phi is the plane point (u cos, v, -u sin), turned about
  // the screen's z by the roll and pushed back by `pb`. A ray through a
  // pixel hits it at parameter m (closed form), which gives the point's
  // place u, v on the strip.
  void RenderRows(int y0, int y1, const WhipFrame &f) {
    const int W = size.cx, H = size.cy;
    const float Cx = W * 0.5f, Cy = H * 0.5f;
    const float w = (float)W / kWhipStrips;
    const float hw = w * 0.5f + f.ov;
    const float hh = H * 0.5f + f.ov;
    for (int y = y0; y < y1; y++) {
      std::fill(frame.begin() + (size_t)y * W,
                frame.begin() + (size_t)(y + 1) * W, voidColor);
    }
    for (int oi = 0; oi < kWhipStrips; oi++) {
      const WhipStripState &s = f.st[f.order[oi]];
      const bool back = s.c <= 0;
      const uint32_t *src = (back || s.frontNew ? newPx : oldPx).data();
      const float cAbs = std::max(std::fabs(s.c), 0.05f);
      for (int y = y0; y < y1; y++) {
        const float sy = y + 0.5f - Cy;
        int xa = 0, xb = W - 1;
        if (!s.wide) {
          if (sy < s.ymin - 2 || sy > s.ymax + 2) {
            continue;
          }
          const float se = std::clamp(sy, s.ymin, s.ymax - 0.001f);
          float lo = 1e9f, hi = -1e9f;
          for (int e = 0; e < 4; e++) {
            const float ax = s.cx[e], ay = s.cy[e];
            const float bx = s.cx[(e + 1) & 3];
            const float by = s.cy[(e + 1) & 3];
            if ((ay <= se && by > se) || (by <= se && ay > se)) {
              const float xx = ax + (bx - ax) * (se - ay) / (by - ay);
              lo = std::min(lo, xx);
              hi = std::max(hi, xx);
            }
          }
          if (lo > hi) {
            continue;
          }
          xa = std::max(0, (int)std::floor(lo + Cx - 0.5f) - 2);
          xb = std::min(W - 1, (int)std::ceil(hi + Cx - 0.5f) + 2);
        }
        uint32_t *row = frame.data() + (size_t)y * W;
        for (int x = xa; x <= xb; x++) {
          const float sx = x + 0.5f - Cx;
          const float ax = sx * f.cosR + sy * f.sinR;
          const float ay = -sx * f.sinR + sy * f.cosR;
          const float den = f.F * s.c - ax * s.sn;
          if (std::fabs(den) < 1e-3f) {
            continue;
          }
          const float m = f.M0 * s.c / den;
          if (m < 0.1f) {
            continue; // behind the camera, or edge-on
          }
          const float Qx = m * ax;
          const float Qy = m * ay;
          const float Qz = f.M0 - m * f.F;
          const float u = Qx * s.c - Qz * s.sn;
          const float lx = u - s.xc * f.g; // along the picture
          const float ly = Qy - s.dk;      // down the picture
          const float ex = std::fabs(lx - s.xc);
          const float ey = std::fabs(ly);
          // Soft edges, in screen pixels (a turned strip is
          // narrower on the screen by its cos).
          const float covX = 0.5f + (hw - ex) * cAbs / m;
          const float covY = 0.5f + (hh - ey) / m;
          const float cov = std::min(covX, covY);
          if (cov <= 0) {
            continue;
          }
          // The back is seen from behind: it reads mirrored the
          // other way, so the new picture is not mirrored.
          const float tx =
              std::clamp(back ? Cx - lx : Cx + lx, 0.0f, W - 0.001f);
          const float ty = std::clamp(Cy + ly, 0.0f, H - 0.001f);
          uint32_t col = SlashSample(src, W, H, tx, ty);
          const float depthDim =
              std::clamp(1.0f - 0.18f * (m - 1.0f), 0.7f, 1.0f);
          const uint32_t sh256 =
              (uint32_t)(std::clamp(s.shade * depthDim, 0.0f, 1.0f) * 256.0f);
          if (sh256 < 256) {
            col = SlashShadeColor(col, sh256);
          }
          row[x] = cov >= 1.0f
                       ? col
                       : SlashLerp(row[x], col, (uint32_t)(cov * 256.0f));
        }
      }
    }
  }

  // time: 0..1 through the transition. Draws into the (already begun)
  // target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal || frame.empty()) {
      return;
    }
    const int W = size.cx, H = size.cy;
    auto clamp01 = [](double v) { return std::clamp(v, 0.0, 1.0); };
    auto easeOut = [](double x) {
      const double y = 1 - x;
      return 1 - y * y * y;
    };
    auto easeInOut = [](double x) {
      return x < 0.5 ? 4 * x * x * x : 1 - std::pow(-2 * x + 2, 3) / 2;
    };
    const double t = clamp01(time);
    if (t <= 0.0) {
      frame = oldPx;
    } else if (t >= 1.0) {
      frame = newPx;
    } else {
      WhipFrame fr;
      const float pi = 3.14159265f;
      // How far "open" the plane is: pulled back, tilted, spread out,
      // stepped. It opens first, and closes with the landing.
      const double open = easeInOut(clamp01(t / 0.22));
      const double land = easeOut(clamp01((t - 0.70) / 0.30));
      const float o = (float)(open * (1.0 - land));
      const float pb = o * kWhipPull * F;
      const float rho = o * kWhipTiltDeg * pi / 180.0f;
      fr.F = F;
      fr.M0 = F + pb;
      fr.cosR = std::cos(rho);
      fr.sinR = std::sin(rho);
      fr.g = o * kWhipGap;
      fr.ov = 1.5f * (1.0f - o); // (a little overlap when closed)
      const float amp = o * kWhipStep * (float)H;
      const float w = (float)W / kWhipStrips;
      static const float pat[kWhipStrips] = {0.6f,  -0.8f, 0.3f,  -0.5f, 0.9f,
                                             -0.4f, 0.7f,  -0.9f, 0.2f,  -0.6f};
      const int cxs[4] = {-1, 1, 1, -1};
      const int cys[4] = {-1, -1, 1, 1};
      for (int k = 0; k < kWhipStrips; k++) {
        WhipStripState &s = fr.st[k];
        // Each strip spins a little after its left neighbour.
        const double s0 = kWhipSpinFrom + k * kWhipSpinStagger;
        const double s1 =
            kWhipSpinTo - (kWhipStrips - 1 - k) * kWhipSpinStagger;
        const int halfTurns = g_whipSpin;
        const double spin = 3.14159265358979 * halfTurns;
        const double phi = spin * easeInOut(clamp01((t - s0) / (s1 - s0)));
        s.c = (float)std::cos(phi);
        s.sn = (float)std::sin(phi);
        // After the half turn the front shows the new picture, so
        // the turn ends on it.
        s.frontNew = phi >= 3.14159265358979;
        s.xc = -W * 0.5f + (k + 0.5f) * w;
        s.dk = amp * pat[k];
        s.shade = 1.0f - kWhipShade * std::fabs(s.sn);
        s.zc = -s.xc * (1.0f + fr.g) * s.sn - pb;
        s.ymin = 1e9f;
        s.ymax = -1e9f;
        for (int e = 0; e < 4; e++) {
          const float lx = s.xc + cxs[e] * w * 0.5f;
          const float ly = cys[e] * H * 0.5f;
          const float u = lx + s.xc * fr.g;
          const float v = ly + s.dk;
          const float x1 = u * s.c;
          const float z1 = -u * s.sn - pb;
          const float X = x1 * fr.cosR - v * fr.sinR;
          const float Y = x1 * fr.sinR + v * fr.cosR;
          const float zd = F - z1;
          if (zd < 0.1f * F) {
            s.wide = true;
            continue;
          }
          s.cx[e] = X * F / zd;
          s.cy[e] = Y * F / zd;
          s.ymin = std::min(s.ymin, s.cy[e]);
          s.ymax = std::max(s.ymax, s.cy[e]);
        }
        fr.order[k] = k;
      }
      // Far strips first.
      std::sort(fr.order, fr.order + kWhipStrips,
                [&](int a, int b) { return fr.st[a].zc < fr.st[b].zc; });
      // Rows are split between a few threads (they don't overlap).
      int n = (int)std::min<DWORD>(
          4, std::max<DWORD>(1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
      if (H < 240) {
        n = 1;
      }
      const int band = (H + n - 1) / n;
      WhipJob jobs[4];
      HANDLE threads[4];
      int started = 0;
      for (int i = 1; i < n; i++) {
        const int y0 = i * band;
        const int y1 = std::min(H, (i + 1) * band);
        if (y0 >= y1) {
          break;
        }
        jobs[i] = {this, y0, y1, &fr};
        HANDLE th = CreateThread(nullptr, 0, WhipWorker, &jobs[i], 0, nullptr);
        if (th) {
          threads[started++] = th;
        } else {
          RenderRows(y0, y1, fr);
        }
      }
      RenderRows(0, std::min(H, band), fr);
      if (started) {
        WaitForMultipleObjects((DWORD)started, threads, TRUE, INFINITE);
        for (int i = 0; i < started; i++) {
          CloseHandle(threads[i]);
        }
      }
    }
    reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
  }
};

DWORD WINAPI WhipWorker(LPVOID parameter) {
  auto *job = (WhipJob *)parameter;
  job->self->RenderRows(job->y0, job->y1, *job->frame);
  return 0;
}

// ---------------------------------------------------------------------------
// The glitch transition: a band sweeps left to right. Behind it the new
// wallpaper is clean, ahead of it the old one is. Inside the band the picture
// is torn into random horizontal strips that shift sideways; pixels are
// stretched into streaks (pixel-sort look), the colour channels are split and
// the old / new pictures are chopped together in blocks. The pattern re-rolls
// about 36 times during the transition, so it flickers.
// ---------------------------------------------------------------------------

struct GlitchAnim {
  SIZE size{};
  std::vector<uint32_t> oldPx, newPx, frame; // opaque, monitor-sized
  std::vector<int> rowStrip;                 // row -> strip
  std::vector<float> stripJit;               // per strip, -1..1
  int stripCount = 0;
  unsigned seed = 0;
  ComPtr<ID2D1Bitmap> reveal;

  bool Prepare(IWICBitmapSource *newPicture, const D2D1_RECT_F &newRect,
               IWICBitmapSource *oldPicture, const D2D1_RECT_F &oldRect,
               SIZE monitorSize, COLORREF background) {
    size = monitorSize;
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !newPicture) {
      return false;
    }
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
      return false;
    }
    // (No readable old picture = the plain background colour.)
    SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
    if (oldPx.size() != newPx.size()) {
      oldPx.assign(newPx.size(), bg);
    }
    frame.assign(newPx.size(), bg);

    // Random horizontal strips (a few rows to a few dozen rows tall).
    std::mt19937 rng{std::random_device{}()};
    seed = rng();
    rowStrip.assign((size_t)H, 0);
    stripJit.clear();
    const int maxH = std::max(6, H / 24);
    int y = 0;
    while (y < H) {
      const int h = 2 + (int)(rng() % (unsigned)maxH);
      const int idx = (int)stripJit.size();
      stripJit.push_back(((rng() & 0xFFFF) / 65535.0f) * 2.0f - 1.0f);
      for (int k = 0; k < h && y < H; k++, y++) {
        rowStrip[(size_t)y] = idx;
      }
    }
    stripCount = (int)stripJit.size();
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target) {
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    return SUCCEEDED(target->CreateBitmap(
        D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        reveal.GetAddressOf()));
  }

  void Release() {
    reveal.Reset();
    oldPx.clear();
    oldPx.shrink_to_fit();
    newPx.clear();
    newPx.shrink_to_fit();
    frame.clear();
    frame.shrink_to_fit();
    rowStrip.clear();
    rowStrip.shrink_to_fit();
    stripJit.clear();
    stripJit.shrink_to_fit();
  }

  // time: 0..1 through the transition. Draws into the (already begun)
  // target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal || frame.empty()) {
      return;
    }
    const int W = size.cx, H = size.cy;
    const double t = std::clamp(time, 0.0, 1.0);
    if (t <= 0.0) {
      frame = oldPx;
    } else if (t >= 1.0) {
      frame = newPx;
    } else {
      const float e = (float)(0.5 - 0.5 * std::cos(3.14159265358979 * t));
      const float bandW = std::max(120.0f, W * 0.28f);
      const float sc = std::max(1.0f, H / 1080.0f);
      // The front runs from off the left edge to off the right edge
      // (extra room for the per-strip jitter, so it starts and ends
      // clean).
      const float X = -1.6f * bandW + e * ((float)W + 3.2f * bandW);
      const int tq = (int)(t * 36.0);

      // This moment's parameters of every strip.
      std::vector<float> ox(stripCount), split(stripCount);
      std::vector<int> len(stripCount);
      std::vector<uint8_t> streak(stripCount);
      for (int i = 0; i < stripCount; i++) {
        ox[i] = (InkHash(i, tq, seed) - 0.5f) * 2.0f;
        len[i] =
            std::max(4, (int)((14.0f + InkHash(i, tq, seed + 7) * 90.0f) * sc));
        streak[i] = InkHash(i, tq, seed + 13) > 0.45f ? 1 : 0;
        split[i] = (4.0f + InkHash(i, tq, seed + 23) * 14.0f) * sc;
      }
      const int selW = std::max(8, (int)(24.0f * sc));

      for (int y = 0; y < H; y++) {
        const int si = rowStrip[(size_t)y];
        const float Xs = X + stripJit[si] * bandW * 0.6f;
        const int xl = std::clamp((int)std::ceil(Xs - bandW), 0, W);
        const int xr = std::clamp((int)std::ceil(Xs), xl, W);
        uint32_t *row = frame.data() + (size_t)y * W;
        const uint32_t *oRow = oldPx.data() + (size_t)y * W;
        const uint32_t *nRow = newPx.data() + (size_t)y * W;
        // Behind the band: clean new. Ahead of it: clean old.
        if (xl > 0) {
          memcpy(row, nRow, (size_t)xl * 4);
        }
        if (xr < W) {
          memcpy(row + xr, oRow + xr, (size_t)(W - xr) * 4);
        }
        // In the band: the glitch.
        const bool doStreak = streak[si] != 0;
        const int L = len[si];
        const int sp = (int)split[si];
        for (int x = xl; x < xr; x++) {
          const float u = std::clamp((Xs - x) / bandW, 0.0f, 1.0f);
          const float env = std::sin(3.14159265f * u);
          const bool useNew =
              InkHash(x / selW, si, seed + 31 + (unsigned)tq) < u;
          const uint32_t *s = useNew ? nRow : oRow;
          int sx = doStreak ? (x / L) * L : x;
          sx += (int)(ox[si] * bandW * 0.35f * env);
          const int sr = std::clamp(sx - sp, 0, W - 1);
          const int sg = std::clamp(sx, 0, W - 1);
          const int sb = std::clamp(sx + sp, 0, W - 1);
          uint32_t col = 0xFF000000u | (s[sr] & 0x00FF0000u) |
                         (s[sg] & 0x0000FF00u) | (s[sb] & 0x000000FFu);
          if (y & 1) {
            col = SlashShadeColor(col, 232); // faint scanlines
          }
          row[x] = col;
        }
      }
    }
    reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
  }
};

// ---------------------------------------------------------------------------
// The hyperspace warp transition: the old wallpaper zooms toward the camera,
// getting more and more radial streaks (a radial blur toward the middle) and
// brighter; at the peak a white-blue flash hides the swap; the new wallpaper
// then drops out of the warp, its zoom and streaks easing back to a sharp
// picture.
//
// Every output pixel averages a few samples along the ray toward the middle
// of the screen. Rows are split between a few worker threads.
// ---------------------------------------------------------------------------

struct WarpParams {
  bool useNew = false;
  float z = 1.0f;     // zoom (>= 1: the picture is magnified about the middle)
  float bl = 0.0f;    // streak length (0..0.6 of the way to the middle)
  float glow = 0.0f;  // brightness boost (0..1)
  float flash = 0.0f; // white-blue flash (0..1)
  int n = 3;          // samples per pixel
};

struct WarpAnim;
DWORD WINAPI WarpWorker(LPVOID parameter);

struct WarpJob {
  WarpAnim *self;
  int y0, y1;
  const WarpParams *params;
};

struct WarpAnim {
  static constexpr float kMaxZoom = 2.6f;
  static constexpr double kFlashHalfWidth = 0.14; // share of the time

  SIZE size{};
  std::vector<uint32_t> oldPx, newPx, frame; // opaque, monitor-sized
  ComPtr<ID2D1Bitmap> reveal;

  bool Prepare(IWICBitmapSource *newPicture, const D2D1_RECT_F &newRect,
               IWICBitmapSource *oldPicture, const D2D1_RECT_F &oldRect,
               SIZE monitorSize, COLORREF background) {
    size = monitorSize;
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !newPicture) {
      return false;
    }
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
      return false;
    }
    // (No readable old picture = the plain background colour.)
    SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
    if (oldPx.size() != newPx.size()) {
      oldPx.assign(newPx.size(), bg);
    }
    frame.assign(newPx.size(), bg);
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target) {
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    return SUCCEEDED(target->CreateBitmap(
        D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        reveal.GetAddressOf()));
  }

  void Release() {
    reveal.Reset();
    oldPx.clear();
    oldPx.shrink_to_fit();
    newPx.clear();
    newPx.shrink_to_fit();
    frame.clear();
    frame.shrink_to_fit();
  }

  // Draws the rows y0..y1.
  void RenderRows(int y0, int y1, const WarpParams &p) {
    const int W = size.cx, H = size.cy;
    const float cx = W * 0.5f, cy = H * 0.5f;
    const float invRmax = 1.0f / std::max(1.0f, std::hypot(cx, cy));
    const uint32_t *src = (p.useNew ? newPx : oldPx).data();
    const float invZ = 1.0f / p.z;
    const int n = std::max(1, p.n);
    const float invN = 1.0f / (float)n;
    const float invN1 = n > 1 ? 1.0f / (float)(n - 1) : 0.0f;
    for (int y = y0; y < y1; y++) {
      uint32_t *row = frame.data() + (size_t)y * W;
      const float dy = y + 0.5f - cy;
      for (int x = 0; x < W; x++) {
        const float dx = x + 0.5f - cx;
        int r = 0, g = 0, b = 0;
        for (int i = 0; i < n; i++) {
          const float sf = invZ * (1.0f - p.bl * (float)i * invN1);
          const int sx = std::clamp((int)(cx + dx * sf), 0, W - 1);
          const int sy = std::clamp((int)(cy + dy * sf), 0, H - 1);
          const uint32_t c = src[(size_t)sy * W + sx];
          r += (int)((c >> 16) & 255);
          g += (int)((c >> 8) & 255);
          b += (int)(c & 255);
        }
        int R = (int)(r * invN), G = (int)(g * invN), B = (int)(b * invN);
        if (p.flash > 0.0f) {
          // Brightest in the middle, still strong at the edges.
          const float rr = std::sqrt(dx * dx + dy * dy) * invRmax;
          const float w =
              std::clamp(p.flash * (0.75f + 0.25f * (1.0f - rr)), 0.0f, 1.0f);
          const int wi = (int)(w * 256.0f);
          R += ((6 - R) * wi) / 256;
          G += ((8 - G) * wi) / 256;
          B += ((18 - B) * wi) / 256;
        }
        row[x] = 0xFF000000u | ((uint32_t)R << 16) | ((uint32_t)G << 8) |
                 (uint32_t)B;
      }
    }
  }

  // time: 0..1 through the transition. Draws into the (already begun)
  // target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal || frame.empty()) {
      return;
    }
    const int H = size.cy;
    const double t = std::clamp(time, 0.0, 1.0);
    if (t <= 0.0) {
      frame = oldPx;
    } else if (t >= 1.0) {
      frame = newPx;
    } else {
      WarpParams p;
      float b;
      if (t < 0.5) {
        // Old wallpaper: the zoom and the streaks speed up.
        const float u = (float)(t / 0.5);
        p.useNew = false;
        p.z = 1.0f + (kMaxZoom - 1.0f) * u * u * u;
        b = u * u;
      } else {
        // New wallpaper: out of the warp, slowing down.
        const float w = 1.0f - (float)((t - 0.5) / 0.5);
        p.useNew = true;
        p.z = 1.0f + (kMaxZoom - 1.0f) * w * w * w;
        b = w * w;
      }
      p.bl = b * 0.6f;
      p.glow = b;
      p.n = 3 + (int)(b * 13.0f);
      const double d = std::fabs(t - 0.5) / kFlashHalfWidth;
      p.flash = d < 1.0 ? (float)std::pow(1.0 - d, 1.5) : 0.0f;

      if (p.z <= 1.002f && p.bl <= 0.002f && p.flash <= 0.002f) {
        // (Nothing to do to the picture: a plain copy.)
        frame = p.useNew ? newPx : oldPx;
      } else {
        // Rows are split between a few threads (they don't overlap).
        int n = (int)std::min<DWORD>(
            4,
            std::max<DWORD>(1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
        if (H < 240) {
          n = 1;
        }
        const int band = (H + n - 1) / n;
        WarpJob jobs[4];
        HANDLE threads[4];
        int started = 0;
        for (int i = 1; i < n; i++) {
          const int y0 = i * band;
          const int y1 = std::min(H, (i + 1) * band);
          if (y0 >= y1) {
            break;
          }
          jobs[i] = {this, y0, y1, &p};
          HANDLE th =
              CreateThread(nullptr, 0, WarpWorker, &jobs[i], 0, nullptr);
          if (th) {
            threads[started++] = th;
          } else {
            RenderRows(y0, y1, p);
          }
        }
        RenderRows(0, std::min(H, band), p);
        if (started) {
          WaitForMultipleObjects((DWORD)started, threads, TRUE, INFINITE);
          for (int i = 0; i < started; i++) {
            CloseHandle(threads[i]);
          }
        }
      }
    }
    reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
  }
};

DWORD WINAPI WarpWorker(LPVOID parameter) {
  auto *job = (WarpJob *)parameter;
  job->self->RenderRows(job->y0, job->y1, *job->params);
  return 0;
}

// ---------------------------------------------------------------------------
// The burn transition: a fire starts where you pressed (and in a couple of
// other places a moment later) and eats the old wallpaper like paper. Just
// ahead of the fire the paper browns and chars black; the edge itself glows
// white-hot down to deep red, flickering; behind it the new wallpaper is lit
// warm by the flames, ember specks glow and die on it, and sparks fly up.
//
// Like Ink, every pixel gets a burn-arrival time once, up front, and a frame
// only touches the pixels near "now" (they are bucketed by time).
// ---------------------------------------------------------------------------

constexpr int kBurnT = 2047; // burn-arrival times go 0..kBurnT

struct BurnLut {
  float hole = 0;   // 0..1: how much of the pixel is burnt away
  float scorch = 0; // paper side: browning
  float charw = 0;  // paper side: black char
  float rim = 0;    // paper side: glow of the burning edge
  float spill = 0;  // hole side: firelight on the new picture
  float life = 0;   // hole side: how alive the ember specks still are
};

struct BurnSpark {
  float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1, size = 1, phase = 0;
};

struct BurnAnim {
  SIZE size{};
  double lengthSeconds = 1.0;
  double lastT = 0;
  float sc = 1;
  int lead = 0, trail = 0; // buckets: paper side / hole side of the front
  int lastP = 0;
  std::vector<uint32_t> oldPx, newPx, frame; // opaque, monitor-sized
  std::vector<uint32_t> order;               // pixels sorted by burn time
  std::vector<uint32_t> bstart; // where each burn time starts in `order`
  std::vector<uint8_t> nz;      // smooth noise per pixel (flicker phase)
  std::vector<uint8_t> grain;   // blocky random per pixel (ember specks)
  std::vector<BurnLut> lut;
  std::vector<BurnSpark> sparks;
  uint32_t pal[256] = {}; // fire colours: black ... white-hot
  float flick[256] = {};
  std::mt19937 rng{std::random_device{}()};
  ComPtr<ID2D1Bitmap> reveal;

  static uint32_t Pack(float R, float G, float B) {
    return 0xFF000000u | ((uint32_t)std::clamp((int)R, 0, 255) << 16) |
           ((uint32_t)std::clamp((int)G, 0, 255) << 8) |
           (uint32_t)std::clamp((int)B, 0, 255);
  }

  void AddFire(float &R, float &G, float &B, float x) const {
    if (x <= 0.02f) {
      return;
    }
    const uint32_t c = pal[std::clamp((int)(x * (255.0f / 1.2f)), 0, 255)];
    R += (float)((c >> 16) & 255);
    G += (float)((c >> 8) & 255);
    B += (float)(c & 255);
  }

  // A pixel of the old paper, `s` buckets ahead of the fire.
  uint32_t Paper(uint32_t o, const BurnLut &L, float f) const {
    float R = (float)((o >> 16) & 255);
    float G = (float)((o >> 8) & 255);
    float B = (float)(o & 255);
    const float w = L.scorch;
    if (w > 0.002f) {
      R *= 1.0f - 0.55f * w;
      G *= 1.0f - 0.75f * w;
      B *= 1.0f - 0.92f * w;
    }
    const float c = L.charw;
    if (c > 0.002f) {
      R += (14.0f - R) * c;
      G += (10.0f - G) * c;
      B += (8.0f - B) * c;
    }
    AddFire(R, G, B, L.rim * f);
    return Pack(R, G, B);
  }

  // A pixel of the new wallpaper, behind the fire.
  uint32_t Hole(uint32_t n, uint8_t g, const BurnLut &L, float f) const {
    float R = (float)((n >> 16) & 255);
    float G = (float)((n >> 8) & 255);
    float B = (float)(n & 255);
    const float sp = L.spill;
    if (sp > 0.004f) {
      const float lift = 1.0f + 0.35f * sp;
      R *= lift;
      G *= lift;
      B *= lift;
    }
    float x = 1.05f * sp * f;
    if (g >= 240 && L.life > 0.0f) {
      const float str = (float)(g - 240) * (1.0f / 15.0f);
      const float l2 = L.life * L.life;
      x += 0.95f * str * (str > 0.5f ? l2 : l2 * l2) * (0.55f + 0.7f * f);
    }
    AddFire(R, G, B, x);
    return Pack(R, G, B);
  }

  // The heavy part (no drawing): both pictures' pixels, every pixel's burn
  // time, and the look-up tables.
  bool Prepare(IWICBitmapSource *newPicture, const D2D1_RECT_F &newRect,
               IWICBitmapSource *oldPicture, const D2D1_RECT_F &oldRect,
               SIZE monitorSize, COLORREF background, POINT ignition,
               double seconds) {
    size = monitorSize;
    lengthSeconds = std::max(0.2, seconds);
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !newPicture) {
      return false;
    }
    const size_t N = (size_t)W * H;
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
      return false;
    }
    // (No readable old picture = the plain background colour.)
    SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
    if (oldPx.size() != newPx.size()) {
      oldPx.assign(newPx.size(), bg);
    }
    frame = oldPx;
    sc = std::max(1.0f, H / 1080.0f);

    auto rnd = [&](float a, float b) {
      return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
    };
    const float Wf = (float)W, Hf = (float)H;
    const float diag = std::hypot(Wf, Hf);

    // The fires: the first where you pressed, the others a bit later.
    struct Fire {
      float x, y, delay, speed;
    };
    std::vector<Fire> fires;
    fires.push_back({std::clamp((float)ignition.x, 0.0f, Wf),
                     std::clamp((float)ignition.y, 0.0f, Hf), 0.0f, 1.0f});
    const int extra = 2 + (int)(rng() % 2);
    for (int i = 0; i < extra; i++) {
      fires.push_back({rnd(0.1f * Wf, 0.9f * Wf), rnd(0.15f * Hf, 0.95f * Hf),
                       rnd(0.05f, 0.14f) * diag, rnd(0.8f, 1.1f)});
    }

    InkNoise noise;
    const unsigned seed0 = (unsigned)rng();
    noise.Build(size, seed0);
    const int cell = std::max(2, (int)std::lround(3 * sc));
    const float amp0 = 22.0f * sc;
    std::vector<float> raw(N);
    nz.assign(N, 0);
    grain.assign(N, 0);
    float maxRaw = 1.0f;
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        const size_t i = (size_t)y * W + x;
        const float n = noise.At((float)x, (float)y); // -1..1
        float best = 1e30f;
        for (const Fire &f : fires) {
          const float dx = (float)x - f.x;
          float dy = (float)y - f.y;
          dy *= dy < 0 ? 0.82f : 1.12f; // fire climbs faster than it sinks
          best =
              std::min(best, f.delay + std::sqrt(dx * dx + dy * dy) / f.speed);
        }
        float v = best + n * (amp0 + 0.09f * best);     // ragged fingers
        v += (InkHash(x, y, seed0) - 0.5f) * 3.0f * sc; // paper fibres
        v = std::max(v, 0.0f);
        raw[i] = v;
        maxRaw = std::max(maxRaw, v);
        nz[i] = (uint8_t)std::clamp((int)((n * 0.5f + 0.5f) * 255.0f), 0, 255);
        grain[i] = (uint8_t)std::clamp(
            (int)(InkHash(x / cell, y / cell, seed0 + 77u) * 255.0f), 0, 255);
      }
    }
    const float bk = (float)kBurnT / maxRaw; // buckets per pixel
    std::vector<uint16_t> T(N);
    for (size_t i = 0; i < N; i++) {
      T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0, kBurnT);
    }
    raw.clear();
    raw.shrink_to_fit();

    // Pixels sorted by burn time.
    bstart.assign(kBurnT + 2, 0);
    for (size_t i = 0; i < N; i++) {
      bstart[T[i] + 1]++;
    }
    for (int v = 0; v <= kBurnT; v++) {
      bstart[v + 1] += bstart[v];
    }
    order.resize(N);
    std::vector<uint32_t> next(bstart.begin(), bstart.begin() + kBurnT + 1);
    for (size_t i = 0; i < N; i++) {
      order[next[T[i]]++] = (uint32_t)i;
    }

    // How the look changes with the distance to the front (in buckets;
    // positive = still paper, negative = already burnt away).
    auto sstep = [](float e0, float e1, float v) {
      const float t = std::clamp((v - e0) / (e1 - e0), 0.0f, 1.0f);
      return t * t * (3 - 2 * t);
    };
    const float featherB = std::max(1.0f, 1.3f * bk);
    const float rimB = std::max(1.5f, 7.0f * sc * bk);
    const float charB = std::max(4.0f, 24.0f * sc * bk);
    const float scorchB = std::max(8.0f, 80.0f * sc * bk);
    const float spillB = std::max(2.0f, 9.0f * sc * bk);
    const float lifeB = 0.20f * (float)kBurnT;
    lead = (int)std::ceil(scorchB + featherB) + 2;
    trail = (int)std::ceil(std::max(lifeB, 6.0f * spillB)) + 2;
    lut.assign((size_t)(lead + trail + 1), BurnLut{});
    for (int s = -trail; s <= lead; s++) {
      BurnLut &L = lut[(size_t)(s + trail)];
      const float sf = (float)s;
      const float h = std::clamp((featherB - sf) / (2 * featherB), 0.0f, 1.0f);
      L.hole = h * h * (3 - 2 * h);
      const float sp = std::max(sf, 0.0f);
      L.scorch = std::pow(1.0f - sstep(0.0f, scorchB, sp), 1.4f);
      L.charw = 1.0f - sstep(0.3f * charB, charB, sp);
      L.rim = 1.25f * std::exp(-sp / rimB);
      const float d = std::max(-sf, 0.0f);
      L.spill = std::exp(-d / spillB);
      L.life = std::clamp(1.0f - d / lifeB, 0.0f, 1.0f);
    }

    // Fire colours, from black through red and orange to white-hot.
    struct Stop {
      float x, r, g, b;
    };
    const Stop stops[] = {{0.00f, 0, 0, 0},      {0.22f, 95, 10, 0},
                          {0.45f, 215, 55, 4},   {0.70f, 255, 135, 20},
                          {0.92f, 255, 205, 80}, {1.20f, 255, 246, 205}};
    for (int i = 0; i < 256; i++) {
      const float x = i / 255.0f * 1.20f;
      int j = 0;
      while (j < 4 && x > stops[j + 1].x) {
        j++;
      }
      const float f = std::clamp(
          (x - stops[j].x) / (stops[j + 1].x - stops[j].x), 0.0f, 1.0f);
      const int r = (int)(stops[j].r + (stops[j + 1].r - stops[j].r) * f);
      const int g = (int)(stops[j].g + (stops[j + 1].g - stops[j].g) * f);
      const int b = (int)(stops[j].b + (stops[j + 1].b - stops[j].b) * f);
      pal[i] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
    }
    // Flame flicker: a few waves of different speeds added together.
    for (int i = 0; i < 256; i++) {
      const float a = i * (2.0f * 3.14159265f / 256.0f);
      flick[i] = 0.78f + 0.16f * std::sin(a) + 0.09f * std::sin(3 * a + 1.1f) +
                 0.06f * std::sin(7 * a + 2.3f);
    }
    sparks.clear();
    lastT = 0;
    lastP = -lead - trail - 4;
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target) {
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    return SUCCEEDED(target->CreateBitmap(
        D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        reveal.GetAddressOf()));
  }

  void Release() {
    reveal.Reset();
    oldPx.clear();
    oldPx.shrink_to_fit();
    newPx.clear();
    newPx.shrink_to_fit();
    frame.clear();
    frame.shrink_to_fit();
    order.clear();
    order.shrink_to_fit();
    nz.clear();
    nz.shrink_to_fit();
    grain.clear();
    grain.shrink_to_fit();
    sparks.clear();
  }

  // time: 0..1 through the transition. Draws into the (already begun)
  // target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal || frame.empty() || bstart.empty()) {
      return;
    }
    const int W = size.cx;
    const double t = std::clamp(time, 0.0, 1.0);
    const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
    lastT = t;
    if (t >= 1.0) {
      frame = newPx;
      sparks.clear();
    } else {
      // The front: slow to catch, then it runs; the last stretch of
      // time is the embers dying out.
      const double prog = std::pow(t, 1.2);
      const int P = (int)std::lround(-(double)lead +
                                     prog * (double)(kBurnT + lead + trail));
      const int tick = (int)(t * lengthSeconds * 540.0);
      const int lo = std::max(0, lastP - trail - 1);
      const int hi = std::min(kBurnT, P + lead);
      for (int tv = lo; tv <= hi; tv++) {
        const int s = tv - P;
        const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
        if (s < -trail) {
          // Done burning: the clean new picture.
          for (uint32_t k = k0; k < k1; k++) {
            const uint32_t idx = order[k];
            frame[idx] = newPx[idx];
          }
          continue;
        }
        const BurnLut &L = lut[(size_t)(s + trail)];
        for (uint32_t k = k0; k < k1; k++) {
          const uint32_t idx = order[k];
          const float f = flick[(nz[idx] + tick) & 255];
          uint32_t col;
          if (L.hole >= 0.999f) {
            col = Hole(newPx[idx], grain[idx], L, f);
          } else if (L.hole <= 0.001f) {
            col = Paper(oldPx[idx], L, f);
          } else {
            col = SlashLerp(Paper(oldPx[idx], L, f),
                            Hole(newPx[idx], grain[idx], L, f),
                            (uint32_t)(L.hole * 256.0f));
          }
          frame[idx] = col;
        }
      }
      lastP = P;

      // Sparks leave the burning edge and float up.
      auto rnd = [&](float a, float b) {
        return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
      };
      if (P >= 0 && P <= kBurnT && dt > 0.0) {
        const uint32_t cnt = bstart[P + 1] - bstart[P];
        if (cnt > 0) {
          const float want =
              std::min(30.0f, (float)cnt * 0.010f * (float)(dt * 60.0));
          int n = (int)want;
          if ((rng() & 0xFFFF) / 65535.0f < want - (float)n) {
            n++;
          }
          for (int i = 0; i < n && sparks.size() < 700; i++) {
            const uint32_t idx = order[bstart[P] + rng() % cnt];
            BurnSpark sp;
            const uint32_t row = idx / (uint32_t)W;
            sp.x = (float)(idx % (uint32_t)W);
            sp.y = (float)row;
            sp.vx = rnd(-70.0f, 70.0f) * sc;
            sp.vy = -rnd(50.0f, 260.0f) * sc;
            sp.life = rnd(0.45f, 1.1f);
            sp.size = rnd(1.1f, 2.6f) * sc;
            sp.phase = rnd(0.0f, 6.28f);
            sparks.push_back(sp);
          }
        }
      }
      for (BurnSpark &sp : sparks) {
        sp.age += (float)dt;
        sp.vx += std::sin(sp.age * 9.0f + sp.phase) * 260.0f * sc *
                 (float)dt;              // flutter
        sp.vy -= 40.0f * sc * (float)dt; // the heat lifts it
        sp.x += sp.vx * (float)dt;
        sp.y += sp.vy * (float)dt;
      }
      sparks.erase(
          std::remove_if(sparks.begin(), sparks.end(),
                         [](const BurnSpark &s) { return s.age >= s.life; }),
          sparks.end());
    }
    reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    if (t < 1.0 && !sparks.empty()) {
      ComPtr<ID2D1SolidColorBrush> brush;
      target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                    brush.GetAddressOf());
      if (brush) {
        const float u = (float)std::clamp((t - 0.90) / 0.10, 0.0, 1.0);
        const float endFade = 1.0f - u * u * (3 - 2 * u);
        for (const BurnSpark &sp : sparks) {
          const float p = sp.age / sp.life;
          const float a = std::pow(1.0f - p, 1.3f) * endFade;
          if (a <= 0.01f) {
            continue;
          }
          // Yellow-white at first, cooling to orange, then red.
          const float cr = std::clamp(1.0f - 0.35f * p, 0.0f, 1.0f);
          const float cg = std::clamp(0.95f - 0.75f * p, 0.0f, 1.0f);
          const float cb = std::clamp(0.55f - 0.55f * p, 0.0f, 1.0f);
          const float rad = sp.size * (1.0f - 0.45f * p);
          const D2D1_POINT_2F c = D2D1::Point2F(sp.x, sp.y);
          brush->SetColor(D2D1::ColorF(1.0f, 0.45f, 0.08f, 0.10f * a));
          target->FillEllipse(D2D1::Ellipse(c, rad * 3.2f, rad * 3.2f),
                              brush.Get());
          brush->SetColor(D2D1::ColorF(1.0f, 0.55f, 0.12f, 0.55f * a));
          target->DrawLine(
              c, D2D1::Point2F(sp.x - sp.vx * 0.035f, sp.y - sp.vy * 0.035f),
              brush.Get(), rad * 1.3f);
          brush->SetColor(D2D1::ColorF(cr, cg, cb, 0.95f * a));
          target->FillEllipse(D2D1::Ellipse(c, rad, rad), brush.Get());
        }
      }
    }
  }
};

// ---------------------------------------------------------------------------
// The freeze transition: frost starts where you pressed (and in a couple of
// other places a moment later) and spreads as a six-armed crystal. Ahead of
// it, crystal flecks of frost creep over the old wallpaper; at the front a
// cold bright line; behind it the new wallpaper sits under milky frosted glass
// that thaws away in uneven patches with shiny edges. Glints twinkle on the
// frost and ice dust drifts down.
//
// Like Burn and Ink, every pixel gets an arrival time once, up front, and a
// frame only touches the pixels near "now" (rows of them split between a few
// threads).
// ---------------------------------------------------------------------------

// Box-blurs `count` lines of `len` pixels (rows, or columns), the edges
// repeating. Used by FrostBlur.
void FrostBlurLines(const uint32_t *in, uint32_t *out, int count, int len,
                    size_t elemStep, size_t lineStep, int r) {
  const int win = 2 * r + 1;
  for (int l = 0; l < count; l++) {
    const uint32_t *a = in + (size_t)l * lineStep;
    uint32_t *b = out + (size_t)l * lineStep;
    int sr = 0, sg = 0, sb = 0;
    for (int i = -r; i <= r; i++) {
      const uint32_t c = a[(size_t)std::clamp(i, 0, len - 1) * elemStep];
      sr += (int)((c >> 16) & 255);
      sg += (int)((c >> 8) & 255);
      sb += (int)(c & 255);
    }
    for (int x = 0; x < len; x++) {
      b[(size_t)x * elemStep] = 0xFF000000u | ((uint32_t)(sr / win) << 16) |
                                ((uint32_t)(sg / win) << 8) |
                                (uint32_t)(sb / win);
      const uint32_t add =
          a[(size_t)std::clamp(x + r + 1, 0, len - 1) * elemStep];
      const uint32_t rem = a[(size_t)std::clamp(x - r, 0, len - 1) * elemStep];
      sr += (int)((add >> 16) & 255) - (int)((rem >> 16) & 255);
      sg += (int)((add >> 8) & 255) - (int)((rem >> 8) & 255);
      sb += (int)(add & 255) - (int)(rem & 255);
    }
  }
}

// A blurred copy of a monitor-sized picture: shrunk 4x, box-blurred twice,
// then scaled back up smoothly (much cheaper than blurring at full size).
void FrostBlur(const std::vector<uint32_t> &src, int W, int H, int radius,
               std::vector<uint32_t> *out) {
  constexpr int ds = 4;
  const int w = std::max(1, (W + ds - 1) / ds);
  const int h = std::max(1, (H + ds - 1) / ds);
  std::vector<uint32_t> a((size_t)w * h), b((size_t)w * h);
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      int sr = 0, sg = 0, sb = 0, n = 0;
      for (int yy = y * ds; yy < std::min(H, y * ds + ds); yy++) {
        for (int xx = x * ds; xx < std::min(W, x * ds + ds); xx++) {
          const uint32_t c = src[(size_t)yy * W + xx];
          sr += (int)((c >> 16) & 255);
          sg += (int)((c >> 8) & 255);
          sb += (int)(c & 255);
          n++;
        }
      }
      n = std::max(n, 1);
      a[(size_t)y * w + x] = 0xFF000000u | ((uint32_t)(sr / n) << 16) |
                             ((uint32_t)(sg / n) << 8) | (uint32_t)(sb / n);
    }
  }
  const int r = std::max(1, radius / ds);
  for (int pass = 0; pass < 2; pass++) {
    FrostBlurLines(a.data(), b.data(), h, w, 1, (size_t)w, r); // rows
    FrostBlurLines(b.data(), a.data(), w, h, (size_t)w, 1, r); // columns
  }
  out->resize((size_t)W * H);
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      (*out)[(size_t)y * W + x] =
          SlashSample(a.data(), w, h, (x + 0.5f) / ds, (y + 0.5f) / ds);
    }
  }
}

constexpr int kFreezeT = 2047; // arrival times go 0..kFreezeT

struct FreezeLut {
  float hole = 0; // 0..1: how much of the pixel is past the front
  float xl = 0;   // ahead of the front: 0 at it ... 1 where the frost starts
  float xd = 0;   // behind the front: 0 at it ... 1 where it has thawed
  float rim = 0;  // cold glow around the front
  float core = 0; // its bright thin line
};

struct IceSpark {
  float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1, size = 1, phase = 0;
};

struct FreezeAnim;
DWORD WINAPI FreezeWorker(LPVOID parameter);

struct FreezeJob {
  FreezeAnim *self;
  int tvLo, tvHi, P, tick;
};

struct FreezeAnim {
  SIZE size{};
  double lengthSeconds = 1.0;
  double lastT = 0;
  float sc = 1;
  int lead = 0, trail = 0; // buckets: ahead of the front / behind it
  int lastP = 0;
  std::vector<uint32_t> oldPx, newPx, oldFrost, newFrost, frame;
  std::vector<uint32_t> order;  // pixels sorted by arrival time
  std::vector<uint32_t> bstart; // where each arrival time starts in `order`
  std::vector<uint8_t> nz;      // smooth noise per pixel (thaw patches)
  std::vector<uint8_t> grain;   // blocky random per pixel (flecks, glints)
  std::vector<FreezeLut> lut;
  std::vector<IceSpark> sparks;
  float twinkle[256] = {};
  std::mt19937 rng{std::random_device{}()};
  ComPtr<ID2D1Bitmap> reveal;

  static uint32_t Pack(float R, float G, float B) {
    return 0xFF000000u | ((uint32_t)std::clamp((int)R, 0, 255) << 16) |
           ((uint32_t)std::clamp((int)G, 0, 255) << 8) |
           (uint32_t)std::clamp((int)B, 0, 255);
  }

  static float Sstep(float e0, float e1, float v) {
    const float t = std::clamp((v - e0) / (e1 - e0), 0.0f, 1.0f);
    return t * t * (3 - 2 * t);
  }

  // One side of the front: the picture, frosted by F (0 = clear, 1 = solid
  // frost), with a shine on the frost's edges and twinkling glints.
  uint32_t Frost(uint32_t clean, uint32_t frosted, float F, uint8_t g,
                 uint8_t nzv, int tick) const {
    if (F <= 0.002f) {
      return clean;
    }
    const uint32_t col =
        F >= 0.998f ? frosted
                    : SlashLerp(clean, frosted, (uint32_t)(F * 256.0f));
    const float e = 4.0f * F * (1.0f - F);
    const bool glint = g >= 244 && F > 0.35f;
    if (e < 0.03f && !glint) {
      return col;
    }
    float R = (float)((col >> 16) & 255);
    float G = (float)((col >> 8) & 255);
    float B = (float)(col & 255);
    R += 55.0f * e;
    G += 85.0f * e;
    B += 105.0f * e;
    if (glint) {
      const float k =
          170.0f * F * twinkle[(tick + (int)g * 37 + (int)nzv * 11) & 255];
      R += k;
      G += k;
      B += k;
    }
    return Pack(R, G, B);
  }

  uint32_t Shade(uint32_t idx, const FreezeLut &L, int tick) const {
    const uint8_t nzv = nz[idx];
    const uint8_t g = grain[idx];
    const float nzf = nzv * (1.0f / 255.0f);
    const float gf = g * (1.0f / 255.0f);
    uint32_t a = 0, b = 0;
    if (L.hole < 0.999f) {
      // The old wallpaper, flecks of frost creeping in.
      const float thr = 0.15f + 0.73f * 0.5f * (nzf + gf);
      const float F = 1.0f - Sstep(thr - 0.12f, thr + 0.12f, L.xl);
      a = Frost(oldPx[idx], oldFrost[idx], F, g, nzv, tick);
    }
    if (L.hole > 0.001f) {
      // The new wallpaper, thawing in patches.
      const float thr = 0.12f + 0.72f * (0.8f * nzf + 0.2f * gf);
      const float F = 1.0f - Sstep(thr - 0.12f, thr + 0.12f, L.xd);
      b = Frost(newPx[idx], newFrost[idx], F, g, nzv, tick);
    }
    uint32_t col = L.hole >= 0.999f ? b
                   : L.hole <= 0.001f
                       ? a
                       : SlashLerp(a, b, (uint32_t)(L.hole * 256.0f));
    if (L.rim > 0.02f) {
      // The cold bright line along the front.
      float R = (float)((col >> 16) & 255);
      float G = (float)((col >> 8) & 255);
      float B = (float)(col & 255);
      R += 40.0f * L.rim + 90.0f * L.core;
      G += 95.0f * L.rim + 100.0f * L.core;
      B += 120.0f * L.rim + 110.0f * L.core;
      col = Pack(R, G, B);
    }
    return col;
  }

  // Updates the pixels of the burn-times tvLo..tvHi (different threads get
  // different ones).
  void Process(int tvLo, int tvHi, int P, int tick) {
    for (int tv = tvLo; tv <= tvHi; tv++) {
      const int s = tv - P;
      const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
      if (s < -trail) {
        // Thawed: the clean new picture.
        for (uint32_t k = k0; k < k1; k++) {
          const uint32_t idx = order[k];
          frame[idx] = newPx[idx];
        }
        continue;
      }
      const FreezeLut &L = lut[(size_t)(s + trail)];
      for (uint32_t k = k0; k < k1; k++) {
        const uint32_t idx = order[k];
        frame[idx] = Shade(idx, L, tick);
      }
    }
  }

  // The heavy part (no drawing): both pictures and their frosted copies,
  // every pixel's arrival time, and the look-up tables.
  bool Prepare(IWICBitmapSource *newPicture, const D2D1_RECT_F &newRect,
               IWICBitmapSource *oldPicture, const D2D1_RECT_F &oldRect,
               SIZE monitorSize, COLORREF background, POINT ignition,
               double seconds) {
    size = monitorSize;
    lengthSeconds = std::max(0.2, seconds);
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !newPicture) {
      return false;
    }
    const size_t N = (size_t)W * H;
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
      return false;
    }
    // (No readable old picture = the plain background colour.)
    SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
    if (oldPx.size() != newPx.size()) {
      oldPx.assign(newPx.size(), bg);
    }
    frame = oldPx;
    sc = std::max(1.0f, H / 1080.0f);

    // Frosted glass copies of both pictures: blurred, washed with ice blue.
    const int blurR = (int)std::lround(16 * sc);
    FrostBlur(oldPx, W, H, blurR, &oldFrost);
    FrostBlur(newPx, W, H, blurR, &newFrost);
    for (std::vector<uint32_t> *v : {&oldFrost, &newFrost}) {
      for (uint32_t &c : *v) {
        c = Pack((float)((c >> 16) & 255) * 0.58f + 86.0f,
                 (float)((c >> 8) & 255) * 0.58f + 97.0f,
                 (float)(c & 255) * 0.58f + 105.0f);
      }
    }

    auto rnd = [&](float a, float b) {
      return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
    };
    const float Wf = (float)W, Hf = (float)H;
    const float diag = std::hypot(Wf, Hf);

    // The crystals: the first where you pressed, the others a bit later.
    // Each grows faster along six arms (turned by its own angle).
    struct Crystal {
      float x, y, delay, speed, cs, sn;
    };
    std::vector<Crystal> crystals;
    auto addCrystal = [&](float x, float y, float delay, float speed) {
      const float a = rnd(0.0f, 1.0472f);
      crystals.push_back({x, y, delay, speed, std::cos(a), std::sin(a)});
    };
    addCrystal(std::clamp((float)ignition.x, 0.0f, Wf),
               std::clamp((float)ignition.y, 0.0f, Hf), 0.0f, 1.0f);
    const int extra = 1 + (int)(rng() % 2);
    for (int i = 0; i < extra; i++) {
      addCrystal(rnd(0.1f * Wf, 0.9f * Wf), rnd(0.1f * Hf, 0.9f * Hf),
                 rnd(0.05f, 0.12f) * diag, rnd(0.85f, 1.1f));
    }

    InkNoise noise;
    const unsigned seed0 = (unsigned)rng();
    noise.Build(size, seed0);
    const int cell = std::max(2, (int)std::lround(3 * sc));
    const float amp0 = 20.0f * sc;
    std::vector<float> raw(N);
    nz.assign(N, 0);
    grain.assign(N, 0);
    float maxRaw = 1.0f;
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        const size_t i = (size_t)y * W + x;
        const float n = noise.At((float)x, (float)y); // -1..1
        float best = 1e30f;
        for (const Crystal &c : crystals) {
          const float dx = (float)x - c.x;
          const float dy = (float)y - c.y;
          const float dist = std::sqrt(dx * dx + dy * dy);
          float arms = 1.0f;
          if (dist > 1.0f) {
            // cos(6 * angle) from cos(angle): six arms.
            const float cc = (dx * c.cs + dy * c.sn) / dist;
            const float c2 = cc * cc, c4 = c2 * c2;
            const float cos6 = 32.0f * c4 * c2 - 48.0f * c4 + 18.0f * c2 - 1.0f;
            const float p = 0.5f + 0.5f * cos6;
            arms = 1.0f + 0.5f * p * p * p;
          }
          best = std::min(best, c.delay + dist / (c.speed * arms));
        }
        float v = best + n * (amp0 + 0.07f * best); // feathery edge
        v += (InkHash(x, y, seed0) - 0.5f) * 2.0f * sc;
        v = std::max(v, 0.0f);
        raw[i] = v;
        maxRaw = std::max(maxRaw, v);
        nz[i] = (uint8_t)std::clamp(
            (int)((0.5f + 0.5f * std::clamp(n * 2.2f, -1.0f, 1.0f)) * 255.0f),
            0, 255);
        grain[i] = (uint8_t)std::clamp(
            (int)(InkHash(x / cell, y / cell, seed0 + 77u) * 255.0f), 0, 255);
      }
    }
    const float bk = (float)kFreezeT / maxRaw; // buckets per pixel
    std::vector<uint16_t> T(N);
    for (size_t i = 0; i < N; i++) {
      T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0, kFreezeT);
    }
    raw.clear();
    raw.shrink_to_fit();

    // Pixels sorted by arrival time.
    bstart.assign(kFreezeT + 2, 0);
    for (size_t i = 0; i < N; i++) {
      bstart[T[i] + 1]++;
    }
    for (int v = 0; v <= kFreezeT; v++) {
      bstart[v + 1] += bstart[v];
    }
    order.resize(N);
    std::vector<uint32_t> next(bstart.begin(), bstart.begin() + kFreezeT + 1);
    for (size_t i = 0; i < N; i++) {
      order[next[T[i]]++] = (uint32_t)i;
    }

    // How the look changes with the distance to the front (in buckets;
    // positive = still ahead of it, negative = behind it).
    const float featherB = std::max(1.0f, 1.3f * bk);
    const float rimB = std::max(1.5f, 5.0f * sc * bk);
    const float leadB = std::max(8.0f, 90.0f * sc * bk);
    const float trailB = 0.34f * (float)kFreezeT;
    lead = (int)std::ceil(leadB + featherB) + 2;
    trail = (int)std::ceil(trailB) + 2;
    lut.assign((size_t)(lead + trail + 1), FreezeLut{});
    for (int s = -trail; s <= lead; s++) {
      FreezeLut &L = lut[(size_t)(s + trail)];
      const float sf = (float)s;
      const float h = std::clamp((featherB - sf) / (2 * featherB), 0.0f, 1.0f);
      L.hole = h * h * (3 - 2 * h);
      L.xl = std::clamp(std::max(sf, 0.0f) / leadB, 0.0f, 1.0f);
      L.xd = std::clamp(std::max(-sf, 0.0f) / trailB, 0.0f, 1.0f);
      const float a = std::fabs(sf);
      L.rim = std::exp(-a / rimB);
      L.core = std::exp(-a / (0.35f * rimB));
    }
    // Glint twinkle: short bright pulses.
    for (int i = 0; i < 256; i++) {
      const float s = std::sin(i * (2.0f * 3.14159265f / 256.0f) * 2.0f);
      twinkle[i] = s > 0.0f ? std::pow(s, 6.0f) : 0.0f;
    }
    sparks.clear();
    lastT = 0;
    lastP = -lead - trail - 4;
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target) {
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    return SUCCEEDED(target->CreateBitmap(
        D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        reveal.GetAddressOf()));
  }

  void Release() {
    reveal.Reset();
    oldPx.clear();
    oldPx.shrink_to_fit();
    newPx.clear();
    newPx.shrink_to_fit();
    oldFrost.clear();
    oldFrost.shrink_to_fit();
    newFrost.clear();
    newFrost.shrink_to_fit();
    frame.clear();
    frame.shrink_to_fit();
    order.clear();
    order.shrink_to_fit();
    nz.clear();
    nz.shrink_to_fit();
    grain.clear();
    grain.shrink_to_fit();
    sparks.clear();
  }

  // time: 0..1 through the transition. Draws into the (already begun)
  // target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal || frame.empty() || bstart.empty()) {
      return;
    }
    const int W = size.cx;
    const double t = std::clamp(time, 0.0, 1.0);
    const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
    lastT = t;
    if (t >= 1.0) {
      frame = newPx;
      sparks.clear();
    } else {
      // The frost runs fast at first; the thaw is the slow last part.
      const double prog = 1.0 - std::pow(1.0 - t, 1.6);
      const int P = (int)std::lround(-(double)lead +
                                     prog * (double)(kFreezeT + lead + trail));
      const int tick = (int)(t * lengthSeconds * 540.0);
      const int lo = std::max(0, lastP - trail - 1);
      const int hi = std::min(kFreezeT, P + lead);
      if (lo <= hi) {
        // The rows of work are split between a few threads (by the
        // number of pixels, they don't overlap).
        const uint32_t pxLo = bstart[lo], pxHi = bstart[hi + 1];
        int n = (int)std::min<DWORD>(
            4,
            std::max<DWORD>(1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
        if (pxHi - pxLo < 80000) {
          n = 1;
        }
        int cut[5] = {lo, hi + 1, hi + 1, hi + 1, hi + 1};
        for (int i = 1; i < n; i++) {
          const uint32_t want =
              pxLo + (uint32_t)((uint64_t)(pxHi - pxLo) * i / n);
          const auto it = std::lower_bound(bstart.begin() + lo,
                                           bstart.begin() + hi + 2, want);
          cut[i] = std::clamp((int)(it - bstart.begin()), cut[i - 1], hi + 1);
        }
        cut[n] = hi + 1;
        FreezeJob jobs[4];
        HANDLE threads[4];
        int started = 0;
        for (int i = 1; i < n; i++) {
          if (cut[i] >= cut[i + 1]) {
            continue;
          }
          jobs[i] = {this, cut[i], cut[i + 1] - 1, P, tick};
          HANDLE th =
              CreateThread(nullptr, 0, FreezeWorker, &jobs[i], 0, nullptr);
          if (th) {
            threads[started++] = th;
          } else {
            Process(cut[i], cut[i + 1] - 1, P, tick);
          }
        }
        Process(cut[0], cut[1] - 1, P, tick);
        if (started) {
          WaitForMultipleObjects((DWORD)started, threads, TRUE, INFINITE);
          for (int i = 0; i < started; i++) {
            CloseHandle(threads[i]);
          }
        }
      }
      lastP = P;

      // Ice dust leaves the front and drifts down.
      auto rnd = [&](float a, float b) {
        return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
      };
      if (P >= 0 && P <= kFreezeT && dt > 0.0) {
        const uint32_t cnt = bstart[P + 1] - bstart[P];
        if (cnt > 0) {
          const float want =
              std::min(22.0f, (float)cnt * 0.007f * (float)(dt * 60.0));
          int n = (int)want;
          if ((rng() & 0xFFFF) / 65535.0f < want - (float)n) {
            n++;
          }
          for (int i = 0; i < n && sparks.size() < 500; i++) {
            const uint32_t idx = order[bstart[P] + rng() % cnt];
            IceSpark sp;
            const uint32_t row = idx / (uint32_t)W;
            sp.x = (float)(idx % (uint32_t)W);
            sp.y = (float)row;
            sp.vx = rnd(-25.0f, 25.0f) * sc;
            sp.vy = rnd(-20.0f, 40.0f) * sc;
            sp.life = rnd(0.5f, 1.2f);
            sp.size = rnd(1.2f, 2.8f) * sc;
            sp.phase = rnd(0.0f, 6.28f);
            sparks.push_back(sp);
          }
        }
      }
      for (IceSpark &sp : sparks) {
        sp.age += (float)dt;
        sp.vx += std::sin(sp.age * 5.0f + sp.phase) * 30.0f * sc *
                 (float)dt;              // sways
        sp.vy += 20.0f * sc * (float)dt; // sinks
        sp.x += sp.vx * (float)dt;
        sp.y += sp.vy * (float)dt;
      }
      sparks.erase(
          std::remove_if(sparks.begin(), sparks.end(),
                         [](const IceSpark &s) { return s.age >= s.life; }),
          sparks.end());
    }
    reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    if (t < 1.0 && !sparks.empty()) {
      ComPtr<ID2D1SolidColorBrush> brush;
      target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                    brush.GetAddressOf());
      if (brush) {
        const float u = (float)std::clamp((t - 0.90) / 0.10, 0.0, 1.0);
        const float endFade = 1.0f - u * u * (3 - 2 * u);
        for (const IceSpark &sp : sparks) {
          const float p = sp.age / sp.life;
          const float tw = 0.55f + 0.45f * std::sin(sp.age * 28.0f + sp.phase);
          const float a = std::pow(1.0f - p, 0.8f) * tw * endFade;
          if (a <= 0.01f) {
            continue;
          }
          const float rad = sp.size * (1.0f - 0.3f * p);
          const D2D1_POINT_2F c = D2D1::Point2F(sp.x, sp.y);
          brush->SetColor(D2D1::ColorF(0.55f, 0.82f, 1.0f, 0.10f * a));
          target->FillEllipse(D2D1::Ellipse(c, rad * 3.0f, rad * 3.0f),
                              brush.Get());
          // A four-point glint.
          brush->SetColor(D2D1::ColorF(0.85f, 0.95f, 1.0f, 0.8f * a));
          const float arm = rad * 2.6f;
          const float wd = std::max(1.0f, rad * 0.5f);
          target->DrawLine(D2D1::Point2F(sp.x - arm, sp.y),
                           D2D1::Point2F(sp.x + arm, sp.y), brush.Get(), wd);
          target->DrawLine(D2D1::Point2F(sp.x, sp.y - arm),
                           D2D1::Point2F(sp.x, sp.y + arm), brush.Get(), wd);
          brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f * a));
          target->FillEllipse(D2D1::Ellipse(c, rad * 0.9f, rad * 0.9f),
                              brush.Get());
        }
      }
    }
  }
};

DWORD WINAPI FreezeWorker(LPVOID parameter) {
  auto *job = (FreezeJob *)parameter;
  job->self->Process(job->tvLo, job->tvHi, job->P, job->tick);
  return 0;
}

// ---------------------------------------------------------------------------
// The dust transition. The old wallpaper crumbles into thousands of its own
// grains that the wind carries away; the new wallpaper is left behind.
// Without a subject the crumbling is a wind-swept wave. With a subject (the
// cut-out PNG Ink uses) it starts on the subject's outline: the subject
// appears first, then the crumbling spreads outward over the rest.
//
// Like Ink / Burn, every pixel gets an arrival time once, up front, and a
// frame only touches the pixels near "now". The grains are drawn straight
// into the frame's pixels.
// ---------------------------------------------------------------------------

constexpr int kDustT = 2047;        // arrival times go 0..kDustT
constexpr int kDustFeather = 4;     // soft edge of each pixel's change
constexpr double kDustFront = 0.68; // share of the time the crumbling takes
constexpr size_t kDustMaxParticles = 160000;

struct DustParticle {
  float x, y, vx, vy, age, life, phase;
  uint32_t color;
  int size;
};

struct DustAnim {
  SIZE size{};
  double lengthSeconds = 1.0;
  double lastT = 0;
  float sc = 1;
  bool subject = false;
  int lastP = -kDustFeather - 1;
  int spawnP = -1;
  int step = 16; // one pixel in `step` of the crumbling edge becomes a grain
  std::vector<uint32_t> oldPx, newPx, frame, shown;
  std::vector<uint32_t> order;  // pixels sorted by arrival time
  std::vector<uint32_t> bstart; // where each arrival time starts in `order`
  std::vector<DustParticle> parts;
  uint16_t alphaLut[2 * kDustFeather + 1] = {};
  uint8_t rimLut[2 * kDustFeather + 1] = {};
  std::mt19937 rng{std::random_device{}()};
  ComPtr<ID2D1Bitmap> reveal;

  // The heavy part (no drawing): both pictures, the subject's outline and
  // every pixel's arrival time.
  bool Prepare(IWICImagingFactory *wic, IWICBitmapSource *newPicture,
               const D2D1_RECT_F &newRect, IWICBitmapSource *oldPicture,
               const D2D1_RECT_F &oldRect, SIZE monitorSize,
               COLORREF background, DESKTOP_WALLPAPER_POSITION position,
               const std::wstring &subjectPath, double seconds) {
    size = monitorSize;
    lengthSeconds = std::max(0.2, seconds);
    const int W = size.cx, H = size.cy;
    if (W <= 0 || H <= 0 || !newPicture) {
      return false;
    }
    const size_t N = (size_t)W * H;
    const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                        ((uint32_t)GetGValue(background) << 8) |
                        (uint32_t)GetBValue(background);
    if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
      return false;
    }
    // (No readable old picture = the plain background colour.)
    SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
    if (oldPx.size() != newPx.size()) {
      oldPx.assign(newPx.size(), bg);
    }
    frame = oldPx;
    shown = oldPx;
    sc = std::max(1.0f, H / 1080.0f);
    const float minDim = (float)std::min(W, H);
    const unsigned seed0 = (unsigned)rng();
    InkNoise noise;
    noise.Build(size, seed0);
    std::vector<float> raw(N, 0.0f); // arrival time, in pixels

    // The subject's cutout (the same one Ink uses).
    std::vector<uint8_t> mask;
    subject = false;
    if (!subjectPath.empty()) {
      D2D1_RECT_F place{};
      ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
          wic, subjectPath.c_str(), size, position, &place);
      UINT sw = 0, sh = 0;
      size_t covered = 0;
      if (pic && SUCCEEDED(pic->GetSize(&sw, &sh)) && sw && sh) {
        std::vector<uint32_t> sp((size_t)sw * sh);
        if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4, (UINT)(sp.size() * 4),
                                      (BYTE *)sp.data()))) {
          mask.assign(N, 0);
          const int sx0 = (int)std::floor(place.left);
          const int sy0 = (int)std::floor(place.top);
          for (int y = 0; y < (int)sh; y++) {
            const int dy = y + sy0;
            if (dy < 0 || dy >= H) {
              continue;
            }
            for (int x = 0; x < (int)sw; x++) {
              const int dx = x + sx0;
              if (dx >= 0 && dx < W && (sp[(size_t)y * sw + x] >> 24) >= 128) {
                mask[(size_t)dy * W + dx] = 1;
                covered++;
              }
            }
          }
        }
      }
      // (A picture with no transparency, or almost nothing in it, has
      // no subject.)
      subject = !mask.empty() && covered > N / 500 && covered < N * 97 / 100;
    }

    // If no manual cutout was supplied or found, auto-detect subject from
    // wallpaper
    if (!subject) {
      std::vector<uint8_t> autoMask;
      if (AutoDetectSubject(wic, newPx, size, autoMask)) {
        mask = std::move(autoMask);
        subject = true;
      }
    }

    if (subject) {
      // Distance to the outline. The inside goes faster, so the subject
      // is complete well before the rest of the picture.
      std::vector<float> d(N, 1e9f), u(N, 0.0f);
      size_t seeds = 0;
      for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
          const size_t i = (size_t)y * W + x;
          if (!mask[i]) {
            continue;
          }
          const bool edge =
              (x > 0 && !mask[i - 1]) || (x < W - 1 && !mask[i + 1]) ||
              (y > 0 && !mask[i - W]) || (y < H - 1 && !mask[i + W]);
          if (edge) {
            d[i] = 0;
            seeds++;
          }
        }
      }
      if (!seeds) {
        subject = false;
      } else {
        InkChamfer(W, H, d, u);
        for (size_t i = 0; i < N; i++) {
          raw[i] = mask[i] ? d[i] * 0.55f : d[i];
        }
      }
    }
    mask.clear();
    mask.shrink_to_fit();

    if (!subject) {
      // A wave across the screen, tilted a little, going with the wind.
      const float ang = -0.32f;
      const float dx = std::cos(ang), dy = std::sin(ang);
      const float projMin = std::min(
          {0.0f, (float)W * dx, (float)H * dy, (float)W * dx + (float)H * dy});
      for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
          raw[(size_t)y * W + x] = (float)x * dx + (float)y * dy - projMin;
        }
      }
    }

    // Ragged, clumpy, grainy edge: big noise, patches of ~20 px, and
    // blocky grain, spread over a wide crumbling band.
    const float ampBase = (subject ? 9.0f : 26.0f) * sc;
    const float bandW = (subject ? 0.075f : 0.13f) * minDim;
    const float patchScale = 20.0f * sc;
    const int cell = std::max(2, (int)std::lround(2.2f * sc));
    float maxRaw = 1.0f;
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        const size_t i = (size_t)y * W + x;
        const float e = raw[i];
        const float n = noise.At((float)x, (float)y); // -1..1
        const float patch =
            InkValueNoise((float)x / patchScale + 5.3f,
                          (float)y / patchScale + 1.7f, seed0 + 11u) -
            0.5f;
        const float grain = InkHash(x / cell, y / cell, seed0 + 7u) - 0.5f;
        float v = e + 0.75f * bandW + n * (ampBase + 0.08f * e) +
                  (0.55f * grain + 0.95f * patch) * bandW;
        v = std::max(v, 0.0f);
        raw[i] = v;
        maxRaw = std::max(maxRaw, v);
      }
    }
    std::vector<uint16_t> T(N);
    const float bk = (float)kDustT / maxRaw;
    for (size_t i = 0; i < N; i++) {
      T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0, kDustT);
    }
    raw.clear();
    raw.shrink_to_fit();

    // Pixels sorted by arrival time.
    bstart.assign(kDustT + 2, 0);
    for (size_t i = 0; i < N; i++) {
      bstart[T[i] + 1]++;
    }
    for (int v = 0; v <= kDustT; v++) {
      bstart[v + 1] += bstart[v];
    }
    order.resize(N);
    std::vector<uint32_t> next(bstart.begin(), bstart.begin() + kDustT + 1);
    for (size_t i = 0; i < N; i++) {
      order[next[T[i]]++] = (uint32_t)i;
    }

    // The soft edge of a pixel's change, and a faint glint on it.
    for (int dd = -kDustFeather; dd <= kDustFeather; dd++) {
      const float s = (dd + kDustFeather) / (2.0f * kDustFeather);
      const float e = s * s * (3 - 2 * s);
      alphaLut[dd + kDustFeather] = (uint16_t)std::lround(e * 256.0f);
      rimLut[dd + kDustFeather] =
          (uint8_t)std::lround(4.0f * e * (1.0f - e) * 34.0f);
    }
    step = std::max(1, (int)(N / 150000));
    parts.clear();
    lastT = 0;
    lastP = -kDustFeather - 1;
    spawnP = -1;
    return true;
  }

  // Needs the render target (call between its Begin and Finish).
  bool CreateResources(ID2D1DCRenderTarget *target) {
    target->SetDpi(96.0f, 96.0f); // (1 unit = 1 pixel)
    return SUCCEEDED(target->CreateBitmap(
        D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        reveal.GetAddressOf()));
  }

  void Release() {
    reveal.Reset();
    oldPx.clear();
    oldPx.shrink_to_fit();
    newPx.clear();
    newPx.shrink_to_fit();
    frame.clear();
    frame.shrink_to_fit();
    shown.clear();
    shown.shrink_to_fit();
    order.clear();
    order.shrink_to_fit();
    parts.clear();
    parts.shrink_to_fit();
  }

  // time: 0..1 through the transition. Draws into the (already begun)
  // target.
  void Draw(ID2D1DCRenderTarget *target, double time) {
    if (!reveal || frame.empty() || bstart.empty()) {
      return;
    }
    const int W = size.cx, H = size.cy;
    const double t = std::clamp(time, 0.0, 1.0);
    const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
    lastT = t;
    if (t >= 1.0) {
      shown = newPx;
      parts.clear();
    } else {
      // The crumbling runs for the first part of the time; the rest is
      // the last grains blowing away.
      const double x = std::clamp(t / kDustFront, 0.0, 1.0);
      const double prog = x * x * (3 - 2 * x);
      const int P =
          (int)std::lround(prog * (double)(kDustT + 2 * kDustFeather)) -
          kDustFeather;
      const int lo = std::max(0, lastP - kDustFeather);
      const int hi = std::min(kDustT, P + kDustFeather);
      for (int tv = lo; tv <= hi; tv++) {
        const int diff = std::clamp(P - tv, -kDustFeather, kDustFeather);
        const uint32_t a = alphaLut[diff + kDustFeather];
        const uint32_t rim = rimLut[diff + kDustFeather];
        for (uint32_t k = bstart[tv]; k < bstart[tv + 1]; k++) {
          const uint32_t idx = order[k];
          uint32_t c = a >= 256 ? newPx[idx]
                       : a == 0 ? oldPx[idx]
                                : SlashLerp(oldPx[idx], newPx[idx], a);
          if (rim) {
            const uint32_t r = std::min<uint32_t>(255, ((c >> 16) & 255) + rim);
            const uint32_t g = std::min<uint32_t>(255, ((c >> 8) & 255) + rim);
            const uint32_t b = std::min<uint32_t>(255, (c & 255) + rim);
            c = 0xFF000000u | (r << 16) | (g << 8) | b;
          }
          frame[idx] = c;
        }
      }
      lastP = P;

      // Grains leave the crumbling edge (the old pixel's own colour).
      auto rnd = [&](float a, float b) {
        return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
      };
      if (dt > 0.0) {
        const float remain = (float)((1.0 - t) * lengthSeconds);
        const int upTo = std::min(kDustT, P);
        for (int tv = std::max(0, spawnP + 1); tv <= upTo; tv++) {
          const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
          if (k1 <= k0) {
            continue;
          }
          for (uint32_t k = k0 + (uint32_t)(rng() % (unsigned)step); k < k1;
               k += (uint32_t)step) {
            if (parts.size() >= kDustMaxParticles) {
              break;
            }
            const uint32_t idx = order[k];
            DustParticle p{};
            const uint32_t row = idx / (uint32_t)W;
            p.x = (float)(idx % (uint32_t)W);
            p.y = (float)row;
            const float speed = rnd(140.0f, 540.0f) * sc;
            p.vx = 0.949f * speed + rnd(-40.0f, 40.0f) * sc;
            p.vy = -0.314f * speed + rnd(-90.0f, 50.0f) * sc;
            p.age = 0;
            p.life =
                std::min(rnd(0.55f, 1.25f), std::max(0.15f, remain * 0.97f));
            p.phase = rnd(0.0f, 6.28f);
            p.color = oldPx[idx];
            p.size = std::clamp((int)std::lround(rnd(1.3f, 2.9f) * sc), 1, 6);
            parts.push_back(p);
          }
        }
        spawnP = std::max(spawnP, upTo);
      }

      // Move the grains: they start slowly, then the wind takes them.
      size_t keep = 0;
      for (size_t i = 0; i < parts.size(); i++) {
        DustParticle p = parts[i];
        p.age += (float)dt;
        if (p.age >= p.life) {
          continue;
        }
        const float ramp = std::min(1.0f, p.age * 3.5f);
        p.x += p.vx * ramp * (float)dt;
        p.y += (p.vy * ramp + std::sin(p.age * 7.0f + p.phase) * 40.0f * sc) *
               (float)dt;
        parts[keep++] = p;
      }
      parts.resize(keep);

      // The frame, plus the grains on top of it.
      shown = frame;
      for (const DustParticle &p : parts) {
        const float q = p.age / p.life;
        const uint32_t a256 = (uint32_t)((1.0f - q * q) * 256.0f);
        if (a256 < 6) {
          continue;
        }
        const int x0 = (int)p.x, y0 = (int)p.y;
        const uint32_t col = p.color | 0xFF000000u;
        for (int yy = std::max(0, y0); yy < std::min(H, y0 + p.size); yy++) {
          uint32_t *row = shown.data() + (size_t)yy * W;
          for (int xx = std::max(0, x0); xx < std::min(W, x0 + p.size); xx++) {
            row[xx] = SlashLerp(row[xx], col, a256);
          }
        }
      }
    }
    reveal->CopyFromMemory(nullptr, shown.data(), (UINT32)size.cx * 4);
    target->DrawBitmap(reveal.Get(),
                       D2D1::RectF(0, 0, (float)size.cx, (float)size.cy), 1.0f,
                       D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
  }
};

// Applies a still image file as the Windows Lock Screen via WinRT LockScreen API.
bool SetLockScreenWallpaper(const std::wstring &imagePath) {
  if (imagePath.empty() || g_unloading) {
    return false;
  }
  if (GetFileAttributesW(imagePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
    Wh_Log(L"Lock screen skipped (missing file: %s)", imagePath.c_str());
    return false;
  }

  HMODULE combase = GetModuleHandleW(L"combase.dll");
  if (!combase) {
    combase =
        LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  if (!combase) {
    Wh_Log(L"Lock screen update failed (combase.dll unavailable)");
    return false;
  }

  using FnRoGetActivationFactory =
      HRESULT(WINAPI *)(HSTRING, REFIID, void **);
  using FnWindowsCreateStringReference =
      HRESULT(STDAPICALLTYPE *)(PCWSTR, UINT32, HSTRING_HEADER *, HSTRING *);
  auto pRoGetActivationFactory = (FnRoGetActivationFactory)GetProcAddress(
      combase, "RoGetActivationFactory");
  auto pWindowsCreateStringReference =
      (FnWindowsCreateStringReference)GetProcAddress(
          combase, "WindowsCreateStringReference");
  if (!pRoGetActivationFactory || !pWindowsCreateStringReference) {
    Wh_Log(L"Lock screen update failed (WinRT exports unavailable)");
    return false;
  }

  // ILockScreenStatics: 3EE9D3AD-B607-40AE-B426-7631D9821269
  static const GUID kIidLockScreenStatics = {
      0x3EE9D3AD,
      0xB607,
      0x40AE,
      {0xB4, 0x26, 0x76, 0x31, 0xD9, 0x82, 0x12, 0x69}};
  // IStorageFileStatics: 5984C710-DAF2-43C8-8BB4-A4D3EACFD03F
  static const GUID kIidStorageFileStatics = {
      0x5984C710,
      0xDAF2,
      0x43C8,
      {0x8B, 0xB4, 0xA4, 0xD3, 0xEA, 0xCF, 0xD0, 0x3F}};
  // IAsyncInfo: 00000036-0000-0000-C000-000000000046
  static const GUID kIidAsyncInfo = {
      0x00000036,
      0x0000,
      0x0000,
      {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

  struct IInspectableAbi : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetIids(ULONG *, IID **) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *) = 0;
  };
  struct IAsyncInfoAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_Id(unsigned int *id) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Status(int *status) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT *errorCode) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
  };
  struct IAsyncStorageFileOpAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(void *handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(void **handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(void **results) = 0;
  };
  struct IAsyncActionAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(void *handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(void **handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults() = 0;
  };
  struct IStorageFileStaticsAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE GetFileFromPathAsync(HSTRING path,
                                                           void **op) = 0;
  };
  struct ILockScreenStaticsAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_OriginalImageFile(void **value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetImageStream(void **value) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetImageFileAsync(void *value,
                                                        void **op) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetImageStreamAsync(void *value,
                                                          void **op) = 0;
  };

  const HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  const bool needUninit = SUCCEEDED(hrCo);
  auto cleanupCo = [&]() {
    if (needUninit) {
      CoUninitialize();
    }
  };
  if (FAILED(hrCo) && hrCo != RPC_E_CHANGED_MODE) {
    Wh_Log(L"Lock screen update failed (CoInitializeEx hr=0x%08lX)", hrCo);
    return false;
  }

  auto makeHStringRef = [&](PCWSTR text, HSTRING *outStr,
                            HSTRING_HEADER *hdr) -> HRESULT {
    return pWindowsCreateStringReference(text, (UINT32)wcslen(text), hdr,
                                         outStr);
  };

  auto waitAsync = [&](IInspectableAbi *asyncObj, PCWSTR step) -> bool {
    ComPtr<IAsyncInfoAbi> info;
    HRESULT hrQ = asyncObj->QueryInterface(kIidAsyncInfo,
                                           (void **)info.GetAddressOf());
    if (FAILED(hrQ) || !info) {
      Wh_Log(L"Lock screen update failed (%s QueryInterface hr=0x%08lX)", step,
             hrQ);
      return false;
    }
    const ULONGLONG deadline = GetTickCount64() + 10000;
    int status = 0;
    for (;;) {
      status = 0;
      const HRESULT hrS = info->get_Status(&status);
      if (FAILED(hrS)) {
        Wh_Log(L"Lock screen update failed (%s get_Status hr=0x%08lX)", step,
               hrS);
        return false;
      }
      if (status != 0) { // AsyncStatus::Started == 0
        break;
      }
      if (g_unloading) {
        info->Cancel();
        return false;
      }
      if (GetTickCount64() >= deadline) {
        info->Cancel();
        Wh_Log(L"Lock screen update timed out (%s)", step);
        return false;
      }
      MsgWaitForMultipleObjects(0, nullptr, FALSE, 15, QS_ALLINPUT);
      MSG msg;
      while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
          PostQuitMessage((int)msg.wParam);
          info->Cancel();
          return false;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
      }
    }
    if (status != 1) { // AsyncStatus::Completed == 1
      HRESULT err = E_FAIL;
      info->get_ErrorCode(&err);
      Wh_Log(L"Lock screen update failed (%s status=%d err=0x%08lX)", step,
             status, err);
      return false;
    }
    return true;
  };

  bool success = false;
  {
    HSTRING sfClass{};
    HSTRING_HEADER sfClassHdr{};
    ComPtr<IStorageFileStaticsAbi> sfStatics;
    HRESULT hr = makeHStringRef(L"Windows.Storage.StorageFile", &sfClass,
                                &sfClassHdr);
    if (SUCCEEDED(hr)) {
      hr = pRoGetActivationFactory(sfClass, kIidStorageFileStatics,
                                   (void **)sfStatics.GetAddressOf());
    }
    if (FAILED(hr) || !sfStatics) {
      Wh_Log(L"Lock screen update failed (StorageFile factory hr=0x%08lX)", hr);
      cleanupCo();
      return false;
    }

    HSTRING pathStr{};
    HSTRING_HEADER pathHdr{};
    hr = makeHStringRef(imagePath.c_str(), &pathStr, &pathHdr);
    ComPtr<IAsyncStorageFileOpAbi> fileOp;
    if (SUCCEEDED(hr)) {
      hr = sfStatics->GetFileFromPathAsync(pathStr,
                                           (void **)fileOp.GetAddressOf());
    }
    if (FAILED(hr) || !fileOp) {
      Wh_Log(L"Lock screen update failed (GetFileFromPathAsync hr=0x%08lX)",
             hr);
      cleanupCo();
      return false;
    }
    if (!waitAsync(fileOp.Get(), L"GetFileFromPathAsync")) {
      cleanupCo();
      return false;
    }

    ComPtr<IInspectableAbi> storageFile;
    hr = fileOp->GetResults((void **)storageFile.GetAddressOf());
    if (FAILED(hr) || !storageFile) {
      Wh_Log(L"Lock screen update failed (StorageFile GetResults hr=0x%08lX)",
             hr);
      cleanupCo();
      return false;
    }

    HSTRING lsClass{};
    HSTRING_HEADER lsClassHdr{};
    ComPtr<ILockScreenStaticsAbi> lockStatics;
    hr = makeHStringRef(L"Windows.System.UserProfile.LockScreen", &lsClass,
                        &lsClassHdr);
    if (SUCCEEDED(hr)) {
      hr = pRoGetActivationFactory(lsClass, kIidLockScreenStatics,
                                   (void **)lockStatics.GetAddressOf());
    }
    if (FAILED(hr) || !lockStatics) {
      Wh_Log(L"Lock screen update failed (LockScreen factory hr=0x%08lX)", hr);
      cleanupCo();
      return false;
    }

    ComPtr<IAsyncActionAbi> setOp;
    hr = lockStatics->SetImageFileAsync(storageFile.Get(),
                                        (void **)setOp.GetAddressOf());
    if (FAILED(hr) || !setOp) {
      Wh_Log(L"Lock screen update failed (SetImageFileAsync hr=0x%08lX)", hr);
      cleanupCo();
      return false;
    }
    if (!waitAsync(setOp.Get(), L"SetImageFileAsync")) {
      cleanupCo();
      return false;
    }
    hr = setOp->GetResults();
    if (FAILED(hr)) {
      Wh_Log(L"Lock screen update failed (SetImageFileAsync GetResults hr=0x%08lX)",
             hr);
      cleanupCo();
      return false;
    }
    success = true;
    Wh_Log(L"Lock screen updated: %s", imagePath.c_str());
  }
  cleanupCo();
  return success;
}

bool IsLockAppProcess() {
  static const bool cached = []() {
    wchar_t modPath[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, modPath, ARRAYSIZE(modPath));
    if (n == 0 || n >= ARRAYSIZE(modPath)) {
      return false;
    }
    PCWSTR base = PathFindFileNameW(modPath);
    return base && _wcsicmp(base, L"LockApp.exe") == 0;
  }();
  return cached;
}

struct LockScreenLiveMeta {
  int rev = 0;
  bool isVideo = false;
  std::wstring mediaPath;
  std::wstring frame0Path;
};

std::wstring LockLiveMetaFilePath() {
  const std::wstring dir = GetModStorageDir();
  return dir.empty() ? L"" : (dir + L"\\lockscreen_live.ini");
}

void LockApp_Diag(const wchar_t *fmt, ...) {
  if (!IsLockAppProcess() || !fmt) {
    return;
  }
  static std::atomic<int> diagMode{-1};
  int mode = diagMode.load(std::memory_order_relaxed);
  if (mode == 0) {
    return;
  }
  const std::wstring dir = GetModStorageDir();
  if (dir.empty()) {
    return;
  }
  if (mode < 0) {
    const std::wstring flagPath = dir + L"\\lock_diag.enable";
    mode = (GetFileAttributesW(flagPath.c_str()) != INVALID_FILE_ATTRIBUTES)
               ? 1
               : 0;
    diagMode.store(mode, std::memory_order_relaxed);
    if (mode == 0) {
      return;
    }
  }
  wchar_t msgBuf[512]{};
  va_list ap;
  va_start(ap, fmt);
  _vsnwprintf_s(msgBuf, ARRAYSIZE(msgBuf), _TRUNCATE, fmt, ap);
  va_end(ap);

  wchar_t lineW[600]{};
  swprintf_s(lineW, L"[%lu pid=%lu] %s\r\n", GetTickCount(), GetCurrentProcessId(),
             msgBuf);
  char utf8[1200]{};
  const int n = WideCharToMultiByte(CP_UTF8, 0, lineW, -1, utf8, sizeof(utf8),
                                    nullptr, nullptr);
  if (n <= 1) {
    return;
  }
  const std::wstring path = dir + L"\\lock_diag.log";
  HANDLE h = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                         nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) {
    return;
  }
  LARGE_INTEGER fsz{};
  if (GetFileSizeEx(h, &fsz) && fsz.QuadPart > 16384) {
    LARGE_INTEGER z{};
    SetFilePointerEx(h, z, nullptr, FILE_BEGIN);
    SetEndOfFile(h);
  } else {
    LARGE_INTEGER z{};
    SetFilePointerEx(h, z, nullptr, FILE_END);
  }
  DWORD nw = 0;
  WriteFile(h, utf8, (DWORD)(n - 1), &nw, nullptr);
  CloseHandle(h);
}

LockScreenLiveMeta ReadLockScreenLiveMeta() {
  LockScreenLiveMeta meta;
  const std::wstring ini = LockLiveMetaFilePath();
  if (ini.empty()) {
    return meta;
  }
  HANDLE h = CreateFileW(ini.c_str(), GENERIC_READ,
                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                         nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) {
    return meta;
  }
  BYTE raw[4096]{};
  DWORD nr = 0;
  const BOOL ok = ReadFile(h, raw, sizeof(raw) - 2, &nr, nullptr);
  CloseHandle(h);
  if (!ok || nr < 2) {
    return meta;
  }
  std::wstring text((const wchar_t *)raw, nr / sizeof(wchar_t));
  if (!text.empty() && text[0] == 0xFEFF) {
    text.erase(0, 1);
  }
  size_t pos = 0;
  while (pos < text.size()) {
    size_t eol = text.find(L'\n', pos);
    if (eol == std::wstring::npos) {
      eol = text.size();
    }
    std::wstring line = text.substr(pos, eol - pos);
    if (!line.empty() && line.back() == L'\r') {
      line.pop_back();
    }
    const size_t eq = line.find(L'=');
    if (eq != std::wstring::npos) {
      const std::wstring k = line.substr(0, eq);
      const std::wstring v = line.substr(eq + 1);
      if (k == L"rev") {
        meta.rev = _wtoi(v.c_str());
      } else if (k == L"isVideo") {
        meta.isVideo = (_wtoi(v.c_str()) != 0);
      } else if (k == L"media") {
        meta.mediaPath = v;
      } else if (k == L"frame0") {
        meta.frame0Path = v;
      }
    }
    pos = eol + 1;
  }
  return meta;
}

bool WriteLockScreenLiveMeta(const LockScreenLiveMeta &meta) {
  const std::wstring ini = LockLiveMetaFilePath();
  if (ini.empty()) {
    return false;
  }
  const std::wstring tmp = ini + L".tmp";
  std::wstring text;
  text += L"rev=" + std::to_wstring(meta.rev) + L"\r\n";
  text += L"isVideo=" + std::to_wstring(meta.isVideo ? 1 : 0) + L"\r\n";
  text += L"media=" + meta.mediaPath + L"\r\n";
  text += L"frame0=" + meta.frame0Path + L"\r\n";

  HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                         FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) {
    return false;
  }
  const DWORD bytes = (DWORD)(text.size() * sizeof(wchar_t));
  DWORD nw = 0;
  const BOOL ok = WriteFile(h, text.data(), bytes, &nw, nullptr) && nw == bytes;
  CloseHandle(h);
  if (!ok) {
    DeleteFileW(tmp.c_str());
    return false;
  }
  return MoveFileExW(tmp.c_str(), ini.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

void CleanupOldLockScreenMedia(int keepRev) {
  const std::wstring dir = GetModStorageDir();
  if (dir.empty()) {
    return;
  }
  const std::wstring keepMediaPrefix =
      keepRev > 0 ? (L"lockscreen_live_" + std::to_wstring(keepRev) + L".")
                  : L"";
  const std::wstring keepFramePrefix =
      keepRev > 0 ? (L"lockscreen_frame0_" + std::to_wstring(keepRev) + L".")
                  : L"";
  WIN32_FIND_DATAW fd{};
  HANDLE hFind = FindFirstFileW((dir + L"\\lockscreen_*").c_str(), &fd);
  if (hFind == INVALID_HANDLE_VALUE) {
    return;
  }
  do {
    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      continue;
    }
    const std::wstring name = fd.cFileName;
    if (_wcsicmp(name.c_str(), L"lockscreen_live.ini") == 0 ||
        _wcsicmp(name.c_str(), L"lockscreen_live.ini.tmp") == 0) {
      continue;
    }
    const bool keepLive =
        !keepMediaPrefix.empty() &&
        name.size() > keepMediaPrefix.size() &&
        _wcsnicmp(name.c_str(), keepMediaPrefix.c_str(),
                  keepMediaPrefix.size()) == 0;
    const bool keepFrame =
        !keepFramePrefix.empty() &&
        name.size() > keepFramePrefix.size() &&
        _wcsnicmp(name.c_str(), keepFramePrefix.c_str(),
                  keepFramePrefix.size()) == 0;
    if (!keepLive && !keepFrame) {
      DeleteFileW((dir + L"\\" + name).c_str());
    }
  } while (FindNextFileW(hFind, &fd));
  FindClose(hFind);
}

bool StageLockScreenLiveMedia(const std::wstring &srcMedia,
                              const std::wstring &srcFrame0) {
  const std::wstring dir = GetModStorageDir();
  if (dir.empty() || srcMedia.empty() || g_unloading.load()) {
    return false;
  }
  PCWSTR ext = PathFindExtensionW(srcMedia.c_str());
  if (!ext || !*ext) {
    return false;
  }
  const LockScreenLiveMeta prev = ReadLockScreenLiveMeta();
  const int newRev = std::max(1, prev.rev + 1);
  // Copy to a temp file inside Wh_GetModStoragePath first so the file
  // inherits ModsWritable's ALL APPLICATION PACKAGES read ACL before renaming.
  const std::wstring tmpMedia = dir + L"\\lockscreen_live.tmp" + ext;
  const std::wstring dstMedia =
      dir + L"\\lockscreen_live_" + std::to_wstring(newRev) + ext;
  if (!CopyFileExW(srcMedia.c_str(), tmpMedia.c_str(), nullptr, nullptr,
                   const_cast<BOOL *>(&g_copyCancel), 0) ||
      g_unloading.load() ||
      !MoveFileExW(tmpMedia.c_str(), dstMedia.c_str(),
                   MOVEFILE_REPLACE_EXISTING)) {
    DeleteFileW(tmpMedia.c_str());
    if (!g_unloading.load()) {
      Wh_Log(L"Lock screen live copy failed for %s (err=%lu)", srcMedia.c_str(),
             GetLastError());
    }
    return false;
  }
  std::wstring dstFrame0;
  if (!srcFrame0.empty() && !g_unloading.load() &&
      GetFileAttributesW(srcFrame0.c_str()) != INVALID_FILE_ATTRIBUTES) {
    PCWSTR fExtRaw = PathFindExtensionW(srcFrame0.c_str());
    const std::wstring fExt = (fExtRaw && *fExtRaw) ? fExtRaw : L".png";
    const std::wstring tmpFrame = dir + L"\\lockscreen_frame0.tmp" + fExt;
    const std::wstring finalFrame =
        dir + L"\\lockscreen_frame0_" + std::to_wstring(newRev) + fExt;
    if (CopyFileExW(srcFrame0.c_str(), tmpFrame.c_str(), nullptr, nullptr,
                    const_cast<BOOL *>(&g_copyCancel), 0) &&
        !g_unloading.load() &&
        MoveFileExW(tmpFrame.c_str(), finalFrame.c_str(),
                    MOVEFILE_REPLACE_EXISTING)) {
      dstFrame0 = finalFrame;
    } else {
      DeleteFileW(tmpFrame.c_str());
    }
  }
  LockScreenLiveMeta next;
  next.rev = newRev;
  next.isVideo = IsVideoPath(srcMedia);
  next.mediaPath = dstMedia;
  next.frame0Path = dstFrame0;
  if (!WriteLockScreenLiveMeta(next)) {
    Wh_Log(L"Lock screen live metadata write failed");
    return false;
  }
  CleanupOldLockScreenMedia(newRev);
  Wh_Log(L"Lock screen live staged (rev=%d): %s", newRev, dstMedia.c_str());
  return true;
}

void ClearLockScreenLiveMedia() {
  LockScreenLiveMeta empty;
  empty.rev = 0;
  WriteLockScreenLiveMeta(empty);
  CleanupOldLockScreenMedia(0);
}

struct WallpaperChange {
  std::wstring path;
  RECT monitor;
  Transition transition;
  // Where a circle grows from (on the screen).
  POINT origin;
  double seconds;
  // Ink transition: the cut-out of the subject (empty = ink drops).
  std::wstring subject;
  bool isLive = false;
  bool allowAudio = false;
  bool applyLockScreen = false;
};

// ---------------------------------------------------------------------------
// Live wallpaper engine (Direct3D 11 + DirectComposition + Media Foundation /
// WIC animated GIF/WebP)
// ---------------------------------------------------------------------------

constexpr PCWSTR kLiveWindowClass = L"WallpaperManagerLiveHost";

static bool ZIsAbove(HWND a, HWND b);

bool FindDesktopHost(HWND *outParent, HWND *outInsertAfter, HWND *outDefView,
                     bool allowBareFallback = false) {
  *outParent = nullptr;
  *outInsertAfter = nullptr;
  *outDefView = nullptr;

  HWND progman = FindWindowW(L"Progman", nullptr);
  if (!progman) {
    return false;
  }

  HWND defView = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
  HWND workerInProgman = FindWindowExW(progman, nullptr, L"WorkerW", nullptr);
  if (defView && !workerInProgman) {
    SendMessageTimeoutW(progman, 0x052C, 0x0D, 0x01,
                        SMTO_ABORTIFHUNG | SMTO_NORMAL, 500, nullptr);
    defView = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
  } else if (!defView) {
    struct FindDefData {
      HWND defView = nullptr;
      HWND owner = nullptr;
    } fdd{};
    EnumWindows(
        [](HWND w, LPARAM lp) -> BOOL {
          DWORD pid = 0;
          if (!GetWindowThreadProcessId(w, &pid) || pid != GetCurrentProcessId()) {
            return TRUE;
          }
          auto *d = (FindDefData *)lp;
          HWND dv = FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr);
          if (dv) {
            d->defView = dv;
            d->owner = w;
            return FALSE;
          }
          return TRUE;
        },
        (LPARAM)&fdd);
    if (!fdd.defView) {
      SendMessageTimeoutW(progman, 0x052C, 0x0D, 0x01,
                          SMTO_ABORTIFHUNG | SMTO_NORMAL, 500, nullptr);
      defView = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
    }
  }

  // Windows 11 24H2+ Raised Desktop (or Win10 when SHELLDLL_DefView is inside
  // Progman): parent directly to Progman and place right below SHELLDLL_DefView.
  if (defView) {
    *outParent = progman;
    *outInsertAfter = defView;
    *outDefView = defView;
    return true;
  }

  // Classic Windows 10 / pre-24H2: SHELLDLL_DefView is inside a top-level
  // WorkerW, and the wallpaper host WorkerW sits directly after it.
  struct ClassicFind {
    HWND topWithDefView = nullptr;
  } cf{};
  EnumWindows(
      [](HWND w, LPARAM lp) -> BOOL {
        if (FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr)) {
          ((ClassicFind *)lp)->topWithDefView = w;
          return FALSE;
        }
        return TRUE;
      },
      (LPARAM)&cf);
  if (cf.topWithDefView) {
    HWND workerW = FindWindowExW(nullptr, cf.topWithDefView, L"WorkerW", nullptr);
    if (workerW) {
      *outParent = workerW;
      *outInsertAfter = HWND_TOP;
      *outDefView = nullptr;
      return true;
    }
  }

  if (!allowBareFallback) {
    return false;
  }
  *outParent = progman;
  *outInsertAfter = HWND_BOTTOM;
  *outDefView = nullptr;
  return true;
}

constexpr ULONGLONG kWnfPoEnergySaverState = 0x41C6013DA3BC2075ULL;
constexpr ULONGLONG kWnfPoEnergySaverModernState = 0x41840B3EA3BDF075ULL;

using FnNtQueryWnfStateData = LONG(NTAPI *)(const ULONGLONG *, const VOID *,
                                            const VOID *, ULONG *, PVOID,
                                            ULONG *);
using FnWnfCallback = LONG(NTAPI *)(ULONGLONG, ULONG, const VOID *, PVOID,
                                    const VOID *, ULONG);
using FnRtlSubscribeWnfStateChangeNotification =
    LONG(NTAPI *)(PVOID *, ULONGLONG, ULONG, FnWnfCallback, PVOID, const VOID *,
                  ULONG, ULONG);
using FnRtlUnsubscribeWnfNotificationWaitForCompletion = LONG(NTAPI *)(PVOID);

template <typename T> T GetNtdllProc(const char *name) {
  HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
  return ntdll ? reinterpret_cast<T>(GetProcAddress(ntdll, name)) : nullptr;
}

bool QueryWnfBytes(ULONGLONG stateName, void *buf, ULONG bufSize,
                   ULONG *outSize, ULONG *outStamp = nullptr) {
  auto fn = GetNtdllProc<FnNtQueryWnfStateData>("NtQueryWnfStateData");
  if (!fn) {
    return false;
  }
  ULONG stamp = 0;
  ULONG sz = bufSize;
  const LONG st = fn(&stateName, nullptr, nullptr, &stamp, buf, &sz);
  if (outStamp) {
    *outStamp = stamp;
  }
  if (outSize) {
    *outSize = sz;
  }
  return st >= 0;
}

bool IsWindowsEnergySaverActive() {
  // Windows 11 24H2/26H2+ manual Standard Energy Saver updates kernel WNF
  // 0x41840B3EA3BDF075 (level in bits 14..21: 0x00=Off, 0x80=Standard,
  // 0xF0=Extreme) without setting bit 1 of legacy WNF_PO_ENERGY_SAVER_STATE
  // (0x41C6013DA3BC2075, the only WNF inspected by GetSystemPowerStatus()).
  // Avoid WNF_PO_ENERGY_SAVER_SETTING (0x41C6013DA3BC2875), whose dword[1]
  // stores the battery auto-trigger threshold percentage (e.g., 30) whenever on
  // battery rather than active Energy Saver engagement.
  BYTE stateBuf[32]{};
  ULONG stateSz = 0;
  if (QueryWnfBytes(kWnfPoEnergySaverState, stateBuf, sizeof(stateBuf),
                    &stateSz) &&
      stateSz >= 1 && (stateBuf[0] & 0x02) != 0) {
    return true;
  }
  ULONG modernDwords[8]{};
  ULONG modernSz = 0;
  if (QueryWnfBytes(kWnfPoEnergySaverModernState, modernDwords,
                    sizeof(modernDwords), &modernSz) &&
      modernSz >= sizeof(ULONG) && (modernDwords[0] & 0x3FC000U) >= 0x200000U) {
    return true;
  }
  return false;
}

bool ShouldPauseLiveForMonitor(const RECT &monitor) {
  if (g_sessionLocked.load()) {
    return true;
  }
  if (IsWindowsEnergySaverActive()) {
    return true;
  }
  SYSTEM_POWER_STATUS sps{};
  if (GetSystemPowerStatus(&sps)) {
    if ((sps.SystemStatusFlag & 1) != 0) {
      return true;
    }
    if (g_livePauseBattery.load() && sps.ACLineStatus == 0) {
      return true;
    }
  }
  BOOL ssRunning = FALSE;
  if (SystemParametersInfoW(SPI_GETSCREENSAVERRUNNING, 0, &ssRunning, 0) &&
      ssRunning) {
    return true;
  }
  if (!g_livePauseFullscreen.load()) {
    return false;
  }

  struct PauseScan {
    RECT monitor;
    long long monW;
    long long monH;
    long long monArea;
    bool pause = false;
  } scan{monitor,
         std::max<long long>(1, monitor.right - monitor.left),
         std::max<long long>(1, monitor.bottom - monitor.top),
         std::max<long long>(1, (long long)(monitor.right - monitor.left) *
                                    (monitor.bottom - monitor.top)),
         false};

  EnumWindows(
      [](HWND w, LPARAM lp) -> BOOL {
        auto *s = (PauseScan *)lp;
        if (!IsWindowVisible(w) || IsIconic(w)) {
          return TRUE;
        }
        const LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
        if (ex & WS_EX_TOOLWINDOW) {
          return TRUE;
        }
        // Ignore click-through layered overlays (e.g., transition overlays).
        if ((ex & (WS_EX_TRANSPARENT | WS_EX_LAYERED)) ==
            (WS_EX_TRANSPARENT | WS_EX_LAYERED)) {
          return TRUE;
        }
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked,
                                            sizeof(cloaked))) &&
            cloaked != 0) {
          return TRUE;
        }
        wchar_t cls[128]{};
        GetClassNameW(w, cls, ARRAYSIZE(cls));
        DWORD wPid = 0;
        GetWindowThreadProcessId(w, &wPid);
        if (wPid == GetCurrentProcessId() &&
            _wcsicmp(cls, L"CabinetWClass") != 0 &&
            _wcsicmp(cls, L"ExploreWClass") != 0) {
          return TRUE;
        }
        if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            _wcsicmp(cls, L"WhDesktopClock_Clock") == 0 ||
            _wcsnicmp(cls, L"WallpaperManager", 16) == 0) {
          return TRUE;
        }
        using FnInternalGetWindowText = int(WINAPI *)(HWND, LPWSTR, int);
        static auto pInternalGetWindowText =
            reinterpret_cast<FnInternalGetWindowText>(GetProcAddress(
                GetModuleHandleW(L"user32.dll"), "InternalGetWindowText"));
        if (pInternalGetWindowText) {
          wchar_t title[128]{};
          pInternalGetWindowText(w, title, ARRAYSIZE(title));
          for (wchar_t *p = title; *p; p++) {
            *p = (wchar_t)towlower(*p);
          }
          if (wcsstr(title, L"yasb")) {
            RECT r{};
            GetWindowRect(w, &r);
            if (r.bottom - r.top < 200) {
              return TRUE;
            }
          }
        }
        RECT wr{};
        if (!GetWindowRect(w, &wr)) {
          return TRUE;
        }
        RECT inter{};
        if (!IntersectRect(&inter, &wr, &s->monitor)) {
          return TRUE;
        }
        const long long iw = inter.right - inter.left;
        const long long ih = inter.bottom - inter.top;
        const long long iarea = iw * ih;
        if (iarea * 100 < s->monArea * 50) {
          return TRUE;
        }
        if (IsZoomed(w) ||
            (iw * 100 >= s->monW * 95 && ih * 100 >= s->monH * 95)) {
          DWORD pid = 0;
          GetWindowThreadProcessId(w, &pid);
          HANDLE proc = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,
                                          FALSE, pid)
                            : nullptr;
          bool skip = false;
          if (proc) {
            wchar_t path[MAX_PATH]{};
            DWORD len = ARRAYSIZE(path);
            if (QueryFullProcessImageNameW(proc, 0, path, &len)) {
              PCWSTR exe = PathFindFileNameW(path);
              skip = _wcsicmp(exe, L"StartMenuExperienceHost.exe") == 0 ||
                     _wcsicmp(exe, L"SearchHost.exe") == 0 ||
                     _wcsicmp(exe, L"SearchApp.exe") == 0 ||
                     _wcsicmp(exe, L"SearchUI.exe") == 0 ||
                     _wcsicmp(exe, L"ShellExperienceHost.exe") == 0;
            }
            CloseHandle(proc);
          }
          if (!skip) {
            s->pause = true;
            return FALSE;
          }
        }
        return TRUE;
      },
      (LPARAM)&scan);

  return scan.pause;
}

void ComputeMediaPlacement(double mediaW, double mediaH, SIZE monSize,
                           DESKTOP_WALLPAPER_POSITION pos,
                           MFVideoNormalizedRect *outSrcNorm, RECT *outDstRect,
                           D2D1_RECT_F *outSrcPx, UINT pxW, UINT pxH) {
  const double mw = std::max(1.0, mediaW);
  const double mh = std::max(1.0, mediaH);
  const double dw = std::max(1.0, (double)monSize.cx);
  const double dh = std::max(1.0, (double)monSize.cy);

  *outSrcNorm = {0.0f, 0.0f, 1.0f, 1.0f};
  *outDstRect = {0, 0, monSize.cx, monSize.cy};
  if (outSrcPx) {
    *outSrcPx = {0.0f, 0.0f, (float)pxW, (float)pxH};
  }

  switch (pos) {
  case DWPOS_FIT: {
    const double scale = std::min(dw / mw, dh / mh);
    const LONG rw = std::max<LONG>(1, (LONG)std::lround(mw * scale));
    const LONG rh = std::max<LONG>(1, (LONG)std::lround(mh * scale));
    const LONG left = (monSize.cx - rw) / 2;
    const LONG top = (monSize.cy - rh) / 2;
    *outDstRect = {left, top, left + rw, top + rh};
    break;
  }
  case DWPOS_STRETCH:
    break;
  case DWPOS_CENTER:
  case DWPOS_TILE: {
    if (mw >= dw && mh >= dh) {
      const float u = (float)((mw - dw) / (2.0 * mw));
      const float v = (float)((mh - dh) / (2.0 * mh));
      *outSrcNorm = {u, v, 1.0f - u, 1.0f - v};
      if (outSrcPx) {
        *outSrcPx = {u * pxW, v * pxH, (1.0f - u) * pxW, (1.0f - v) * pxH};
      }
    } else {
      const double cropW = std::min(mw, dw);
      const double cropH = std::min(mh, dh);
      const float u = (float)((mw - cropW) / (2.0 * mw));
      const float v = (float)((mh - cropH) / (2.0 * mh));
      *outSrcNorm = {u, v, 1.0f - u, 1.0f - v};
      if (outSrcPx) {
        *outSrcPx = {u * pxW, v * pxH, (1.0f - u) * pxW, (1.0f - v) * pxH};
      }
      const LONG rw = (LONG)std::lround(cropW);
      const LONG rh = (LONG)std::lround(cropH);
      const LONG left = (monSize.cx - rw) / 2;
      const LONG top = (monSize.cy - rh) / 2;
      *outDstRect = {left, top, left + rw, top + rh};
    }
    break;
  }
  default: { // DWPOS_FILL / DWPOS_SPAN
    const double scale = std::max(dw / mw, dh / mh);
    const double shownW = dw / scale;
    const double shownH = dh / scale;
    const float u = (float)std::clamp((mw - shownW) / (2.0 * mw), 0.0, 0.49);
    const float v = (float)std::clamp((mh - shownH) / (2.0 * mh), 0.0, 0.49);
    *outSrcNorm = {u, v, 1.0f - u, 1.0f - v};
    if (outSrcPx) {
      *outSrcPx = {u * pxW, v * pxH, (1.0f - u) * pxW, (1.0f - v) * pxH};
    }
    break;
  }
  }
}

class LiveMediaNotify final : public IMFMediaEngineNotify {
public:
  explicit LiveMediaNotify(HANDLE wakeEvent) : m_wake(wakeEvent) {}
  ~LiveMediaNotify() = default;

  std::atomic<bool> canPlay{false};
  std::atomic<bool> firstFrameReady{false};
  std::atomic<bool> formatChanged{false};
  std::atomic<bool> hasError{false};

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) {
      return E_POINTER;
    }
    if (riid == __uuidof(IUnknown) || riid == __uuidof(IMFMediaEngineNotify)) {
      *ppv = static_cast<IMFMediaEngineNotify *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }

  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)InterlockedIncrement(&m_ref);
  }

  ULONG STDMETHODCALLTYPE Release() override {
    const LONG c = InterlockedDecrement(&m_ref);
    if (c == 0) {
      delete this;
    }
    return (ULONG)c;
  }

  HRESULT STDMETHODCALLTYPE EventNotify(DWORD event, DWORD_PTR,
                                        DWORD) override {
    switch (event) {
    case MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA:
    case MF_MEDIA_ENGINE_EVENT_CANPLAY:
    case MF_MEDIA_ENGINE_EVENT_CANPLAYTHROUGH:
      canPlay = true;
      break;
    case MF_MEDIA_ENGINE_EVENT_FIRSTFRAMEREADY:
      firstFrameReady = true;
      canPlay = true;
      break;
    case MF_MEDIA_ENGINE_EVENT_FORMATCHANGE:
      formatChanged = true;
      break;
    case MF_MEDIA_ENGINE_EVENT_ERROR:
      hasError = true;
      break;
    default:
      break;
    }
    if (m_wake) {
      SetEvent(m_wake);
    }
    return S_OK;
  }

private:
  volatile LONG m_ref = 1;
  HANDLE m_wake = nullptr;
};

struct LiveGifPlayer {
  struct CachedFrame {
    std::vector<uint32_t> pixels;
    UINT delayMs = 100;
  };
  ComPtr<IWICImagingFactory> wic;
  ComPtr<IWICBitmapDecoder> decoder;
  UINT frameCount = 0;
  UINT canvasW = 0;
  UINT canvasH = 0;
  UINT curFrame = 0;
  bool cachedAll = false;
  std::vector<CachedFrame> cache;
  std::vector<uint32_t> canvas;
  std::vector<uint32_t> prevCanvas;
  std::vector<uint32_t> frameTmp;
  uint32_t bgColor = 0xFF000000u;

  void Close() {
    decoder.Reset();
    wic.Reset();
    cache.clear();
    cache.shrink_to_fit();
    canvas.clear();
    canvas.shrink_to_fit();
    prevCanvas.clear();
    prevCanvas.shrink_to_fit();
    frameTmp.clear();
    frameTmp.shrink_to_fit();
  }

  bool Open(IWICImagingFactory *wicFactory, const std::wstring &path,
            COLORREF bg) {
    wic = wicFactory;
    bgColor = 0xFF000000u | ((uint32_t)GetRValue(bg) << 16) |
              ((uint32_t)GetGValue(bg) << 8) | (uint32_t)GetBValue(bg);
    if (!wic ||
        FAILED(wic->CreateDecoderFromFilename(
            path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
            decoder.GetAddressOf())) ||
        FAILED(decoder->GetFrameCount(&frameCount)) || frameCount == 0) {
      return false;
    }
    ComPtr<IWICMetadataQueryReader> globalMeta;
    if (SUCCEEDED(decoder->GetMetadataQueryReader(globalMeta.GetAddressOf()))) {
      PROPVARIANT v;
      PropVariantInit(&v);
      if (SUCCEEDED(globalMeta->GetMetadataByName(L"/logscrdesc/Width", &v)) &&
          v.vt == VT_UI2) {
        canvasW = v.uiVal;
      }
      PropVariantClear(&v);
      if (SUCCEEDED(globalMeta->GetMetadataByName(L"/logscrdesc/Height", &v)) &&
          v.vt == VT_UI2) {
        canvasH = v.uiVal;
      }
      PropVariantClear(&v);
    }
    if (!canvasW || !canvasH) {
      ComPtr<IWICBitmapFrameDecode> f0;
      if (FAILED(decoder->GetFrame(0, f0.GetAddressOf())) ||
          FAILED(f0->GetSize(&canvasW, &canvasH)) || !canvasW || !canvasH) {
        return false;
      }
    }
    if (canvasW > 8192 || canvasH > 8192 ||
        (unsigned long long)canvasW * canvasH > 32ull * 1024ull * 1024ull) {
      return false;
    }
    try {
      canvas.assign((size_t)canvasW * canvasH, bgColor);
      prevCanvas = canvas;
      curFrame = 0;
      const unsigned long long totalBytes =
          (unsigned long long)frameCount * canvasW * canvasH * 4ull;
      if (totalBytes <= 16ull * 1024ull * 1024ull) {
        cachedAll = true;
        cache.reserve(frameCount);
        for (UINT i = 0; i < frameCount; i++) {
          UINT delayMs = 100;
          if (!DecodeNextFrame(i, &delayMs)) {
            break;
          }
          cache.push_back({canvas, delayMs});
        }
        if (cache.empty()) {
          return false;
        }
        frameCount = (UINT)cache.size();
        decoder.Reset(); // All frames cached in RAM
      }
    } catch (...) {
      Close();
      return false;
    }
    return true;
  }

  UINT prevDisposal = 0;
  UINT prevFx = 0, prevFy = 0, prevFw = 0, prevFh = 0;

  void ApplyPendingDisposal() {
    if (prevDisposal == 2) {
      for (UINT y = 0; y < prevFh; y++) {
        const UINT dy = prevFy + y;
        if (dy >= canvasH) {
          break;
        }
        uint32_t *row = canvas.data() + (size_t)dy * canvasW;
        for (UINT x = 0; x < prevFw; x++) {
          const UINT dx = prevFx + x;
          if (dx >= canvasW) {
            break;
          }
          row[dx] = bgColor;
        }
      }
    } else if (prevDisposal == 3) {
      canvas = prevCanvas;
    }
    prevDisposal = 0;
  }

  bool DecodeNextFrame(UINT idx, UINT *outDelayMs) {
    *outDelayMs = 100;
    ComPtr<IWICBitmapFrameDecode> frame;
    if (!decoder || FAILED(decoder->GetFrame(idx, frame.GetAddressOf()))) {
      return false;
    }
    if (idx == 0) {
      canvas.assign((size_t)canvasW * canvasH, bgColor);
      prevDisposal = 0;
    } else {
      ApplyPendingDisposal();
    }
    UINT fx = 0, fy = 0, fw = 0, fh = 0;
    if (FAILED(frame->GetSize(&fw, &fh)) || !fw || !fh || fw > 8192 ||
        fh > 8192 || (unsigned long long)fw * fh > 32ull * 1024ull * 1024ull) {
      return false;
    }
    UINT disposal = 0;
    ComPtr<IWICMetadataQueryReader> meta;
    if (SUCCEEDED(frame->GetMetadataQueryReader(meta.GetAddressOf()))) {
      auto readU16 = [&](PCWSTR name, UINT *out) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(meta->GetMetadataByName(name, &v))) {
          if (v.vt == VT_UI2) {
            *out = v.uiVal;
          } else if (v.vt == VT_UI1) {
            *out = v.bVal;
          } else if (v.vt == VT_UI4) {
            *out = v.ulVal;
          }
        }
        PropVariantClear(&v);
      };
      readU16(L"/imgdesc/Left", &fx);
      readU16(L"/imgdesc/Top", &fy);
      UINT delay10ms = 0;
      readU16(L"/grctlext/Delay", &delay10ms);
      if (delay10ms > 0) {
        *outDelayMs = delay10ms < 2 ? 100 : delay10ms * 10;
      } else {
        UINT ms = 0;
        readU16(L"/frame/Duration", &ms);
        if (ms == 0) {
          readU16(L"/ANMF/FrameDuration", &ms);
        }
        if (ms > 0) {
          *outDelayMs = ms < 20 ? 100 : ms;
        }
      }
      readU16(L"/grctlext/Disposal", &disposal);
    }
    if (disposal == 3) {
      prevCanvas = canvas;
    }
    prevDisposal = disposal;
    prevFx = fx;
    prevFy = fy;
    prevFw = fw;
    prevFh = fh;

    ComPtr<IWICFormatConverter> conv;
    if (FAILED(wic->CreateFormatConverter(conv.GetAddressOf())) ||
        FAILED(conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppBGRA,
                                WICBitmapDitherTypeNone, nullptr, 0,
                                WICBitmapPaletteTypeMedianCut))) {
      return false;
    }
    frameTmp.resize((size_t)fw * fh);
    if (FAILED(conv->CopyPixels(nullptr, fw * 4, (UINT)(frameTmp.size() * 4),
                                (BYTE *)frameTmp.data()))) {
      return false;
    }

    for (UINT y = 0; y < fh; y++) {
      const UINT dy = fy + y;
      if (dy >= canvasH) {
        break;
      }
      uint32_t *dstRow = canvas.data() + (size_t)dy * canvasW;
      const uint32_t *srcRow = frameTmp.data() + (size_t)y * fw;
      for (UINT x = 0; x < fw; x++) {
        const UINT dx = fx + x;
        if (dx >= canvasW) {
          break;
        }
        const uint32_t sp = srcRow[x];
        const uint32_t a = sp >> 24;
        if (a == 255) {
          dstRow[dx] = sp;
        } else if (a > 0) {
          const uint32_t dp = dstRow[dx];
          const uint32_t ia = 255 - a;
          const uint32_t r =
              (((sp >> 16) & 0xFF) * a + ((dp >> 16) & 0xFF) * ia) / 255;
          const uint32_t g =
              (((sp >> 8) & 0xFF) * a + ((dp >> 8) & 0xFF) * ia) / 255;
          const uint32_t b = ((sp & 0xFF) * a + (dp & 0xFF) * ia) / 255;
          dstRow[dx] = 0xFF000000u | (r << 16) | (g << 8) | b;
        }
      }
    }
    return true;
  }

  const uint32_t *Advance(UINT *outDelayMs) {
    try {
      if (cachedAll) {
        if (cache.empty()) {
          return nullptr;
        }
        const CachedFrame &cf = cache[curFrame % cache.size()];
        *outDelayMs = cf.delayMs;
        curFrame = (curFrame + 1) % frameCount;
        return cf.pixels.data();
      }
      UINT delayMs = 100;
      if (!DecodeNextFrame(curFrame, &delayMs)) {
        curFrame = 0;
        return canvas.empty() ? nullptr : canvas.data();
      }
      *outDelayMs = delayMs;
      curFrame = (curFrame + 1) % frameCount;
      return canvas.empty() ? nullptr : canvas.data();
    } catch (...) {
      *outDelayMs = 100;
      return nullptr;
    }
  }
};

bool IsLockScreenPausedByState();
bool ShouldPauseLockScreen();
SIZE LockApp_GetTargetPixelSize();
bool LockApp_SyncScaleAndSize(LONG *outW, LONG *outH, float *outSx, float *outSy);
uint64_t LockApp_BindSwapChain(IDXGISwapChain1 *swapChain, float sx, float sy);
bool LockApp_IsBindDone(uint64_t seq);
void LockApp_UpdateMatrix(IDXGISwapChain1 *swapChain, float sx, float sy);
void LockApp_SetPanelVisible(bool visible);
void LockApp_Wake();
void LockApp_RequestSync();
struct LiveSession;
bool LockApp_ShouldClearUiOnExit(LiveSession *s);

struct LiveSession {
  RECT monitor{};
  std::wstring mediaPath;
  std::wstring frame0Path;
  bool isVideo = false;
  bool allowAudio = false;
  bool isLockScreen = false;
  HANDLE stopEvent = nullptr;
  HANDLE wakeEvent = nullptr;
  HANDLE readyEvent = nullptr;
  HANDLE thread = nullptr;
  std::atomic<HWND> hwnd{nullptr};
  std::atomic<LONG> refCount{1};
};
RECT LiveSession_GetMonitor(const LiveSession *s);
void LiveSession_SetMonitor(LiveSession *s, const RECT &rc);

inline void LiveSession_Release(LiveSession *s) {
  if (!s || --s->refCount > 0) {
    return;
  }
  if (s->thread) {
    CloseHandle(s->thread);
    s->thread = nullptr;
  }
  if (s->stopEvent) {
    CloseHandle(s->stopEvent);
  }
  if (s->wakeEvent) {
    CloseHandle(s->wakeEvent);
  }
  if (s->readyEvent) {
    CloseHandle(s->readyEvent);
  }
  delete s;
}

LRESULT CALLBACK LiveHostProc(HWND hwnd, UINT msg, WPARAM wParam,
                              LPARAM lParam) {
  switch (msg) {
  case WM_NCHITTEST:
    return HTTRANSPARENT;
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_ERASEBKGND:
    return 1;
  case WM_APP_ENSURE_ZORDER:
    return 0;
  case WM_DESTROY:
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool PaintImageFileToSwapChain(IWICImagingFactory *wic,
                               ID2D1DeviceContext *d2dCtx,
                               IDXGISwapChain1 *swapChain,
                               const std::wstring &imagePath, SIZE monSize,
                               DESKTOP_WALLPAPER_POSITION pos, COLORREF bg) {
  if (!wic || !d2dCtx || !swapChain || imagePath.empty()) {
    return false;
  }
  D2D1_RECT_F place{};
  ComPtr<IWICBitmapSource> pic =
      LoadWallpaperPicture(wic, imagePath.c_str(), monSize, pos, &place);
  if (!pic) {
    return false;
  }
  ComPtr<IDXGISurface> backSurf;
  if (FAILED(swapChain->GetBuffer(0, IID_PPV_ARGS(backSurf.GetAddressOf())))) {
    return false;
  }
  const D2D1_BITMAP_PROPERTIES1 bp1 = D2D1::BitmapProperties1(
      D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
      96.0f, 96.0f);
  ComPtr<ID2D1Bitmap1> targetBmp;
  ComPtr<ID2D1Bitmap> srcBmp;
  if (FAILED(d2dCtx->CreateBitmapFromDxgiSurface(backSurf.Get(), &bp1,
                                                 targetBmp.GetAddressOf())) ||
      FAILED(d2dCtx->CreateBitmapFromWicBitmap(pic.Get(), nullptr,
                                               srcBmp.GetAddressOf()))) {
    return false;
  }
  d2dCtx->SetTarget(targetBmp.Get());
  d2dCtx->BeginDraw();
  d2dCtx->Clear(D2D1::ColorF(GetRValue(bg) / 255.0f, GetGValue(bg) / 255.0f,
                             GetBValue(bg) / 255.0f, 1.0f));
  d2dCtx->DrawBitmap(srcBmp.Get(), place, 1.0f,
                     D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
  const HRESULT hrEnd = d2dCtx->EndDraw();
  d2dCtx->SetTarget(nullptr);
  if (FAILED(hrEnd)) {
    return false;
  }
  swapChain->Present(0, 0);
  return true;
}

bool PaintBGRAPixelsToSwapChain(ID2D1DeviceContext *d2dCtx,
                                IDXGISwapChain1 *swapChain,
                                const uint32_t *pixels, UINT imgW, UINT imgH,
                                SIZE monSize, DESKTOP_WALLPAPER_POSITION pos,
                                COLORREF bg, ID2D1Bitmap **inOutScratchBmp,
                                UINT *inOutW, UINT *inOutH) {
  if (!d2dCtx || !swapChain || !pixels || !imgW || !imgH) {
    return false;
  }
  if (!*inOutScratchBmp || *inOutW != imgW || *inOutH != imgH) {
    if (*inOutScratchBmp) {
      (*inOutScratchBmp)->Release();
      *inOutScratchBmp = nullptr;
    }
    const D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_IGNORE),
        96.0f, 96.0f);
    if (FAILED(d2dCtx->CreateBitmap(D2D1::SizeU(imgW, imgH), pixels, imgW * 4,
                                    &props, inOutScratchBmp))) {
      return false;
    }
    *inOutW = imgW;
    *inOutH = imgH;
  } else {
    const D2D1_RECT_U r{0, 0, imgW, imgH};
    (*inOutScratchBmp)->CopyFromMemory(&r, pixels, imgW * 4);
  }

  MFVideoNormalizedRect unusedNorm{};
  RECT dstRect{};
  D2D1_RECT_F srcPx{};
  ComputeMediaPlacement((double)imgW, (double)imgH, monSize, pos, &unusedNorm,
                        &dstRect, &srcPx, imgW, imgH);
  const D2D1_RECT_F dstF{(float)dstRect.left, (float)dstRect.top,
                         (float)dstRect.right, (float)dstRect.bottom};

  ComPtr<IDXGISurface> backSurf;
  if (FAILED(swapChain->GetBuffer(0, IID_PPV_ARGS(backSurf.GetAddressOf())))) {
    return false;
  }
  const D2D1_BITMAP_PROPERTIES1 bp1 = D2D1::BitmapProperties1(
      D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
      96.0f, 96.0f);
  ComPtr<ID2D1Bitmap1> targetBmp;
  if (FAILED(d2dCtx->CreateBitmapFromDxgiSurface(backSurf.Get(), &bp1,
                                                 targetBmp.GetAddressOf()))) {
    return false;
  }
  d2dCtx->SetTarget(targetBmp.Get());
  d2dCtx->BeginDraw();
  d2dCtx->Clear(D2D1::ColorF(GetRValue(bg) / 255.0f, GetGValue(bg) / 255.0f,
                             GetBValue(bg) / 255.0f, 1.0f));
  d2dCtx->DrawBitmap(*inOutScratchBmp, dstF, 1.0f,
                     D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &srcPx);
  const HRESULT hrEnd = d2dCtx->EndDraw();
  d2dCtx->SetTarget(nullptr);
  if (FAILED(hrEnd)) {
    return false;
  }
  swapChain->Present(0, 0);
  return true;
}

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

// Reads the container/stream native frame period (ms) without decoding samples.
static double QueryVideoNativeFrameMs(const std::wstring &path) {
  if (path.empty()) {
    return 0.0;
  }
  ComPtr<IMFSourceReader> sr;
  if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), nullptr,
                                         sr.GetAddressOf()))) {
    return 0.0;
  }
  ComPtr<IMFMediaType> mt;
  if (FAILED(sr->GetNativeMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0,
                                    mt.GetAddressOf()))) {
    return 0.0;
  }
  UINT32 num = 0, den = 1;
  if (SUCCEEDED(
          MFGetAttributeRatio(mt.Get(), MF_MT_FRAME_RATE, &num, &den)) &&
      num > 0 && den > 0) {
    const double fps = (double)num / (double)den;
    if (fps >= 1.0 && fps <= 240.0) {
      return 1000.0 / fps;
    }
  }
  return 0.0;
}

/*
 * Precompiled D3D11 SM4 fullscreen-triangle VS + Studio (16..235) -> Full (0..255) PS
 * (fxc /T vs_4_0 /E VSMain, fxc /T ps_4_0 /E PSMain):
 *
 * struct VSOut { float4 pos : SV_POSITION; float2 uv : TEXCOORD0; };
 * VSOut VSMain(uint id : SV_VertexID) {
 *   VSOut o;
 *   float2 p = float2((id == 1) ? 3.0f : -1.0f, (id == 2) ? -3.0f : 1.0f);
 *   o.pos = float4(p, 0.0f, 1.0f);
 *   o.uv  = float2((p.x + 1.0f) * 0.5f, (1.0f - p.y) * 0.5f);
 *   return o;
 * }
 * Texture2D tex0 : register(t0);
 * SamplerState sam0 : register(s0);
 * float4 PSMain(VSOut i) : SV_TARGET {
 *   float4 c = tex0.Sample(sam0, i.uv);
 *   c.rgb = saturate((c.rgb - (16.0f / 255.0f)) * (255.0f / 219.0f));
 *   return float4(c.rgb, 1.0f);
 * }
 */
static const unsigned char kStudioToFullVsDxbc[636] = {
    0x44, 0x58, 0x42, 0x43, 0x48, 0x8F, 0x80, 0x95, 0x36, 0x88, 0x63, 0x05, 0x35, 0xBE, 0x24, 0x38,
    0x97, 0xCC, 0x00, 0xBE, 0x01, 0x00, 0x00, 0x00, 0x7C, 0x02, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x34, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0xB4, 0x00, 0x00, 0x00, 0x0C, 0x01, 0x00, 0x00,
    0x00, 0x02, 0x00, 0x00, 0x52, 0x44, 0x45, 0x46, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x04, 0xFE, 0xFF,
    0x00, 0x81, 0x00, 0x00, 0x1C, 0x00, 0x00, 0x00, 0x4D, 0x69, 0x63, 0x72, 0x6F, 0x73, 0x6F, 0x66,
    0x74, 0x20, 0x28, 0x52, 0x29, 0x20, 0x48, 0x4C, 0x53, 0x4C, 0x20, 0x53, 0x68, 0x61, 0x64, 0x65,
    0x72, 0x20, 0x43, 0x6F, 0x6D, 0x70, 0x69, 0x6C, 0x65, 0x72, 0x20, 0x31, 0x30, 0x2E, 0x31, 0x00,
    0x49, 0x53, 0x47, 0x4E, 0x2C, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x53, 0x56, 0x5F, 0x56, 0x65, 0x72, 0x74, 0x65,
    0x78, 0x49, 0x44, 0x00, 0x4F, 0x53, 0x47, 0x4E, 0x50, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x03, 0x0C, 0x00, 0x00, 0x53, 0x56, 0x5F, 0x50, 0x4F, 0x53, 0x49, 0x54, 0x49, 0x4F, 0x4E, 0x00,
    0x54, 0x45, 0x58, 0x43, 0x4F, 0x4F, 0x52, 0x44, 0x00, 0xAB, 0xAB, 0xAB, 0x53, 0x48, 0x44, 0x52,
    0xEC, 0x00, 0x00, 0x00, 0x40, 0x00, 0x01, 0x00, 0x3B, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x04,
    0x12, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x67, 0x00, 0x00, 0x04,
    0xF2, 0x20, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x65, 0x00, 0x00, 0x03,
    0x32, 0x20, 0x10, 0x00, 0x01, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00,
    0x36, 0x00, 0x00, 0x08, 0xC2, 0x20, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x40, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F,
    0x20, 0x00, 0x00, 0x0A, 0x32, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x10, 0x10, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x40, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x37, 0x00, 0x00, 0x0F, 0x32, 0x20, 0x10, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x46, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x40, 0x00, 0x00,
    0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0x40, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x40, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x0A, 0x32, 0x20, 0x10, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x46, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40,
    0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x01,
    0x53, 0x54, 0x41, 0x54, 0x74, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

static const unsigned char kStudioToFullPsDxbc[684] = {
    0x44, 0x58, 0x42, 0x43, 0x0D, 0xE0, 0x49, 0x4A, 0x9B, 0xE1, 0x37, 0x21, 0xBB, 0x7E, 0x32, 0x1A,
    0x5A, 0x59, 0xF2, 0x7B, 0x01, 0x00, 0x00, 0x00, 0xAC, 0x02, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x34, 0x00, 0x00, 0x00, 0xCC, 0x00, 0x00, 0x00, 0x24, 0x01, 0x00, 0x00, 0x58, 0x01, 0x00, 0x00,
    0x30, 0x02, 0x00, 0x00, 0x52, 0x44, 0x45, 0x46, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x04, 0xFF, 0xFF,
    0x00, 0x81, 0x00, 0x00, 0x66, 0x00, 0x00, 0x00, 0x5C, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x61, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x00, 0x00, 0x73, 0x61, 0x6D, 0x30, 0x00, 0x74, 0x65, 0x78,
    0x30, 0x00, 0x4D, 0x69, 0x63, 0x72, 0x6F, 0x73, 0x6F, 0x66, 0x74, 0x20, 0x28, 0x52, 0x29, 0x20,
    0x48, 0x4C, 0x53, 0x4C, 0x20, 0x53, 0x68, 0x61, 0x64, 0x65, 0x72, 0x20, 0x43, 0x6F, 0x6D, 0x70,
    0x69, 0x6C, 0x65, 0x72, 0x20, 0x31, 0x30, 0x2E, 0x31, 0x00, 0xAB, 0xAB, 0x49, 0x53, 0x47, 0x4E,
    0x50, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0F, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03, 0x03, 0x00, 0x00, 0x53, 0x56, 0x5F, 0x50,
    0x4F, 0x53, 0x49, 0x54, 0x49, 0x4F, 0x4E, 0x00, 0x54, 0x45, 0x58, 0x43, 0x4F, 0x4F, 0x52, 0x44,
    0x00, 0xAB, 0xAB, 0xAB, 0x4F, 0x53, 0x47, 0x4E, 0x2C, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x53, 0x56, 0x5F, 0x54,
    0x41, 0x52, 0x47, 0x45, 0x54, 0x00, 0xAB, 0xAB, 0x53, 0x48, 0x44, 0x52, 0xD0, 0x00, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00, 0x5A, 0x00, 0x00, 0x03, 0x00, 0x60, 0x10, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x58, 0x18, 0x00, 0x04, 0x00, 0x70, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x55, 0x55, 0x00, 0x00, 0x62, 0x10, 0x00, 0x03, 0x32, 0x10, 0x10, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x65, 0x00, 0x00, 0x03, 0xF2, 0x20, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x02,
    0x01, 0x00, 0x00, 0x00, 0x45, 0x00, 0x00, 0x09, 0xF2, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x46, 0x10, 0x10, 0x00, 0x01, 0x00, 0x00, 0x00, 0x46, 0x7E, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x60, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x72, 0x00, 0x10, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x46, 0x02, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x40, 0x00, 0x00,
    0x81, 0x80, 0x80, 0xBD, 0x81, 0x80, 0x80, 0xBD, 0x81, 0x80, 0x80, 0xBD, 0x00, 0x00, 0x00, 0x00,
    0x38, 0x20, 0x00, 0x0A, 0x72, 0x20, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46, 0x02, 0x10, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x40, 0x00, 0x00, 0x85, 0x0A, 0x95, 0x3F, 0x85, 0x0A, 0x95, 0x3F,
    0x85, 0x0A, 0x95, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x36, 0x00, 0x00, 0x05, 0x82, 0x20, 0x10, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x40, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x3E, 0x00, 0x00, 0x01,
    0x53, 0x54, 0x41, 0x54, 0x74, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// Detects whether the GPU's DXVA VideoProcessor (used internally by
// IMFMediaEngine::TransferVideoFrame) outputs studio 16..235 RGB instead of
// full 0..255 RGB. Result is cached per adapter LUID for instant reuse.
static bool ProbeGpuOutputsStudioRangeCached(ID3D11Device *d3dDevice,
                                             ID3D11DeviceContext *d3dCtx) {
  if (!d3dDevice || !d3dCtx) {
    return false;
  }
  LUID luid{};
  {
    ComPtr<IDXGIDevice> dxgid;
    ComPtr<IDXGIAdapter> adp;
    DXGI_ADAPTER_DESC desc{};
    if (SUCCEEDED(d3dDevice->QueryInterface(IID_PPV_ARGS(dxgid.GetAddressOf()))) &&
        SUCCEEDED(dxgid->GetAdapter(adp.GetAddressOf())) &&
        SUCCEEDED(adp->GetDesc(&desc))) {
      luid = desc.AdapterLuid;
    }
  }
  static SRWLOCK s_lock = SRWLOCK_INIT;
  static bool s_valid = false;
  static LUID s_luid{};
  static bool s_studio = false;
  AcquireSRWLockShared(&s_lock);
  if (s_valid && s_luid.LowPart == luid.LowPart &&
      s_luid.HighPart == luid.HighPart) {
    const bool cached = s_studio;
    ReleaseSRWLockShared(&s_lock);
    return cached;
  }
  ReleaseSRWLockShared(&s_lock);

  bool isStudio = false;
  ComPtr<ID3D11VideoDevice> vd;
  ComPtr<ID3D11VideoContext> vc;
  if (SUCCEEDED(d3dDevice->QueryInterface(IID_PPV_ARGS(vd.GetAddressOf()))) &&
      SUCCEEDED(d3dCtx->QueryInterface(IID_PPV_ARGS(vc.GetAddressOf())))) {
    std::vector<uint8_t> buf(64 * 64 + 64 * 32);
    memset(buf.data(), 16, 64 * 64);
    memset(buf.data() + 64 * 64, 128, 64 * 32);
    D3D11_TEXTURE2D_DESC ntd{};
    ntd.Width = 64;
    ntd.Height = 64;
    ntd.MipLevels = 1;
    ntd.ArraySize = 1;
    ntd.Format = DXGI_FORMAT_NV12;
    ntd.SampleDesc = {1, 0};
    ntd.Usage = D3D11_USAGE_DEFAULT;
    D3D11_SUBRESOURCE_DATA sd{buf.data(), 64, 0};
    ComPtr<ID3D11Texture2D> nvTex, bgTex, stg;
    if (SUCCEEDED(d3dDevice->CreateTexture2D(&ntd, &sd, nvTex.GetAddressOf()))) {
      D3D11_VIDEO_PROCESSOR_CONTENT_DESC cd{};
      cd.InputFrameFormat = D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE;
      cd.InputWidth = 64;
      cd.InputHeight = 64;
      cd.OutputWidth = 64;
      cd.OutputHeight = 64;
      cd.Usage = D3D11_VIDEO_USAGE_PLAYBACK_NORMAL;
      ComPtr<ID3D11VideoProcessorEnumerator> vpe;
      ComPtr<ID3D11VideoProcessor> vp;
      D3D11_TEXTURE2D_DESC btd{};
      btd.Width = 64;
      btd.Height = 64;
      btd.MipLevels = 1;
      btd.ArraySize = 1;
      btd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
      btd.SampleDesc = {1, 0};
      btd.Usage = D3D11_USAGE_DEFAULT;
      btd.BindFlags = D3D11_BIND_RENDER_TARGET;
      if (SUCCEEDED(vd->CreateVideoProcessorEnumerator(&cd, vpe.GetAddressOf())) &&
          vpe &&
          SUCCEEDED(vd->CreateVideoProcessor(vpe.Get(), 0, vp.GetAddressOf())) &&
          vp &&
          SUCCEEDED(d3dDevice->CreateTexture2D(&btd, nullptr, bgTex.GetAddressOf()))) {
        btd.Usage = D3D11_USAGE_STAGING;
        btd.BindFlags = 0;
        btd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        D3D11_VIDEO_PROCESSOR_INPUT_VIEW_DESC ivd{};
        ivd.ViewDimension = D3D11_VPIV_DIMENSION_TEXTURE2D;
        D3D11_VIDEO_PROCESSOR_OUTPUT_VIEW_DESC ovd{};
        ovd.ViewDimension = D3D11_VPOV_DIMENSION_TEXTURE2D;
        ComPtr<ID3D11VideoProcessorInputView> piv;
        ComPtr<ID3D11VideoProcessorOutputView> pov;
        if (SUCCEEDED(d3dDevice->CreateTexture2D(&btd, nullptr, stg.GetAddressOf())) &&
            SUCCEEDED(vd->CreateVideoProcessorInputView(nvTex.Get(), vpe.Get(),
                                                        &ivd, piv.GetAddressOf())) &&
            SUCCEEDED(vd->CreateVideoProcessorOutputView(bgTex.Get(), vpe.Get(),
                                                         &ovd, pov.GetAddressOf()))) {
          D3D11_VIDEO_PROCESSOR_STREAM st{};
          st.Enable = TRUE;
          st.pInputSurface = piv.Get();
          if (SUCCEEDED(vc->VideoProcessorBlt(vp.Get(), pov.Get(), 0, 1, &st))) {
            d3dCtx->CopyResource(stg.Get(), bgTex.Get());
            D3D11_MAPPED_SUBRESOURCE mp{};
            if (SUCCEEDED(d3dCtx->Map(stg.Get(), 0, D3D11_MAP_READ, 0, &mp))) {
              const uint8_t *p =
                  (const uint8_t *)mp.pData + 32 * mp.RowPitch + 32 * 4;
              isStudio = (p[0] >= 12 && p[0] <= 22 && p[1] >= 12 &&
                          p[1] <= 22 && p[2] >= 12 && p[2] <= 22);
              d3dCtx->Unmap(stg.Get(), 0);
            }
          }
        }
      }
    }
  }

  AcquireSRWLockExclusive(&s_lock);
  s_valid = true;
  s_luid = luid;
  s_studio = isStudio;
  ReleaseSRWLockExclusive(&s_lock);
  return isStudio;
}

static DWORD WINAPI LivePlayerThreadImpl(LPVOID param) {
  LiveSession *sess = (LiveSession *)param;
  struct ScopedSessionWorker {
    LiveSession *s;
    explicit ScopedSessionWorker(LiveSession *sessPtr) : s(sessPtr) {}
    ~ScopedSessionWorker() { LiveSession_Release(s); }
  } workerGuard(sess);
  SetThreadDpiPerMonitorV2Safe();
  struct ScopedComUninit {
    HRESULT hr = E_FAIL;
    ScopedComUninit() { hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED); }
    void Uninit() {
      if (SUCCEEDED(hr)) {
        CoUninitialize();
        hr = E_FAIL;
      }
    }
    ~ScopedComUninit() { Uninit(); }
  } comGuard;
  ScopedMF mf;

  auto signalReady = [&]() {
    if (sess->readyEvent) {
      SetEvent(sess->readyEvent);
    }
  };

  const bool isLock = sess->isLockScreen;
  bool loweredPriority = false;
  if (isLock && ShouldPauseLockScreen()) {
    // Let LockApp's XAML/UI thread win CPU/GPU while uncloaking on Win+L.
    if (SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL)) {
      loweredPriority = true;
    }
  }
  SIZE monSize =
      isLock
          ? LockApp_GetTargetPixelSize()
          : SIZE{std::max<LONG>(1, sess->monitor.right - sess->monitor.left),
                 std::max<LONG>(1, sess->monitor.bottom - sess->monitor.top)};
  DESKTOP_WALLPAPER_POSITION wpPos = DWPOS_FILL;
  COLORREF bgCol = 0;
  if (!isLock) {
    ComPtr<IDesktopWallpaper> dw;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(dw.GetAddressOf())))) {
      dw->GetPosition(&wpPos);
      dw->GetBackgroundColor(&bgCol);
    }
  }

  // Create D3D11 + DXGI + D2D1 + DComp before creating the child window so the
  // child attached to Progman never blocks Explorer's shell thread during setup.
  ComPtr<ID3D11Device> d3dDevice;
  ComPtr<ID3D11DeviceContext> d3dCtx;
  D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
  const D3D_FEATURE_LEVEL levels[] = {
      D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1,
      D3D_FEATURE_LEVEL_10_0};
  ComPtr<IDXGIFactory1> prefFactory;
  ComPtr<IDXGIAdapter1> prefAdapter;
  if (SUCCEEDED(CreateDXGIFactory1(IID_PPV_ARGS(prefFactory.GetAddressOf())))) {
    prefFactory->EnumAdapters1(0, prefAdapter.GetAddressOf());
  }
  HRESULT hr = E_FAIL;
  if (prefAdapter) {
    hr = D3D11CreateDevice(
        prefAdapter.Get(), D3D_DRIVER_TYPE_UNKNOWN, nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_VIDEO_SUPPORT,
        levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, d3dDevice.GetAddressOf(),
        &fl, d3dCtx.GetAddressOf());
  }
  prefAdapter.Reset();
  prefFactory.Reset();
  if (FAILED(hr)) {
    hr = D3D11CreateDevice(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_VIDEO_SUPPORT,
        levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, d3dDevice.GetAddressOf(),
        &fl, d3dCtx.GetAddressOf());
  }
  if (FAILED(hr)) {
    hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                           D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels,
                           ARRAYSIZE(levels), D3D11_SDK_VERSION,
                           d3dDevice.GetAddressOf(), &fl,
                           d3dCtx.GetAddressOf());
  }
  if (FAILED(hr)) {
    hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr,
                           D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels,
                           ARRAYSIZE(levels), D3D11_SDK_VERSION,
                           d3dDevice.GetAddressOf(), &fl,
                           d3dCtx.GetAddressOf());
  }
  if (FAILED(hr) || !d3dDevice) {
    Wh_Log(L"LiveWallpaper: D3D11CreateDevice failed (0x%08X)", hr);
    if (isLock) {
      LockApp_Diag(L"Player D3D11CreateDevice failed 0x%08X", hr);
    }
    signalReady();
    return 0;
  }

  ComPtr<ID3D10Multithread> mt;
  if (SUCCEEDED(d3dDevice.As(&mt)) && mt) {
    mt->SetMultithreadProtected(TRUE);
  }

  ComPtr<IDXGIDevice> dxgiDevice;
  ComPtr<IDXGIAdapter> dxgiAdapter;
  ComPtr<IDXGIFactory2> dxgiFactory;
  if (FAILED(d3dDevice.As(&dxgiDevice)) ||
      FAILED(dxgiDevice->GetAdapter(dxgiAdapter.GetAddressOf())) ||
      FAILED(dxgiAdapter->GetParent(IID_PPV_ARGS(dxgiFactory.GetAddressOf())))) {
    signalReady();
    return 0;
  }

  ComPtr<ID2D1Factory1> d2dFactory;
  ComPtr<ID2D1Device> d2dDevice;
  ComPtr<ID2D1DeviceContext> d2dCtx;
  ComPtr<IWICImagingFactory> wic;
  bool useD2DFallback = false;
  auto ensureD2D = [&]() -> bool {
    if (!d2dCtx) {
      if (!d2dFactory) {
        D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                          IID_PPV_ARGS(d2dFactory.GetAddressOf()));
      }
      if (d2dFactory &&
          SUCCEEDED(d2dFactory->CreateDevice(dxgiDevice.Get(),
                                             d2dDevice.GetAddressOf())) &&
          SUCCEEDED(d2dDevice->CreateDeviceContext(
              D2D1_DEVICE_CONTEXT_OPTIONS_NONE, d2dCtx.GetAddressOf()))) {
        d2dCtx->SetDpi(96.0f, 96.0f);
      } else {
        d2dCtx.Reset();
        d2dDevice.Reset();
      }
    }
    return d2dCtx != nullptr;
  };
  auto ensureWic = [&]() -> bool {
    if (!wic) {
      CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                       IID_PPV_ARGS(wic.GetAddressOf()));
    }
    return wic != nullptr;
  };
  auto releaseD2D = [&]() {
    if (d2dCtx) {
      d2dCtx->SetTarget(nullptr);
    }
    d2dCtx.Reset();
    d2dDevice.Reset();
    d2dFactory.Reset();
    wic.Reset();
  };

  // Pre-load GIF/WebP animation or setup Media Engine before attaching HWND.
  LiveGifPlayer gifPlayer;
  bool gifReady = false;
  if (!sess->isVideo) {
    ensureD2D();
    ensureWic();
    gifReady = gifPlayer.Open(wic.Get(), sess->mediaPath, bgCol);
    if (!gifReady) {
      Wh_Log(L"LiveWallpaper: failed to open animated image %s",
             sess->mediaPath.c_str());
      signalReady();
      return 0;
    }
  }

  ComPtr<IMFDXGIDeviceManager> dxgiMgr;
  ComPtr<IMFMediaEngine> mediaEngine;
  ComPtr<LiveMediaNotify> notify;
  struct ScopedMeShutdown {
    ComPtr<IMFMediaEngine> &me;
    ComPtr<LiveMediaNotify> &cb;
    ComPtr<IMFDXGIDeviceManager> &dm;
    ~ScopedMeShutdown() {
      if (me) {
        me->Shutdown();
        me.Reset();
      }
      cb.Reset();
      dm.Reset();
    }
  } meGuard{mediaEngine, notify, dxgiMgr};
  bool usingNv12Rt = false;
  auto initMediaEngine = [&](DWORD meFlags, DXGI_FORMAT outFmt) -> bool {
    if (mediaEngine) {
      mediaEngine->Shutdown();
      mediaEngine.Reset();
    }
    dxgiMgr.Reset();
    notify.Reset();
    UINT resetToken = 0;
    ComPtr<IMFAttributes> attrs;
    ComPtr<IMFMediaEngineClassFactory> meFactory;
    notify.Attach(new LiveMediaNotify(sess->wakeEvent));
    if (FAILED(MFCreateDXGIDeviceManager(&resetToken, dxgiMgr.GetAddressOf())) ||
        FAILED(dxgiMgr->ResetDevice(d3dDevice.Get(), resetToken)) ||
        FAILED(MFCreateAttributes(attrs.GetAddressOf(), 4)) ||
        FAILED(attrs->SetUnknown(MF_MEDIA_ENGINE_DXGI_MANAGER,
                                 dxgiMgr.Get())) ||
        FAILED(attrs->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT, outFmt)) ||
        FAILED(attrs->SetUnknown(MF_MEDIA_ENGINE_CALLBACK, notify.Get())) ||
        FAILED(attrs->SetUINT32(MF_MEDIA_ENGINE_AUDIO_CATEGORY,
                                AudioCategory_Media)) ||
        FAILED(CoCreateInstance(CLSID_MFMediaEngineClassFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(meFactory.GetAddressOf()))) ||
        FAILED(meFactory->CreateInstance(meFlags, attrs.Get(),
                                         mediaEngine.GetAddressOf())) ||
        !mediaEngine) {
      mediaEngine.Reset();
      dxgiMgr.Reset();
      notify.Reset();
      return false;
    }
    mediaEngine->SetLoop(TRUE);
    mediaEngine->SetAutoPlay(FALSE);
    const bool muted = isLock || !sess->allowAudio || g_liveMute.load();
    mediaEngine->SetMuted(muted ? TRUE : FALSE);
    mediaEngine->SetVolume(
        muted ? 0.0 : std::clamp(g_liveVolume.load(), 0, 100) / 100.0);
    BSTR srcBstr = SysAllocString(sess->mediaPath.c_str());
    HRESULT setHr = E_FAIL;
    if (srcBstr) {
      setHr = mediaEngine->SetSource(srcBstr);
      SysFreeString(srcBstr);
    }
    if (FAILED(setHr)) {
      mediaEngine->Shutdown();
      mediaEngine.Reset();
      dxgiMgr.Reset();
      notify.Reset();
      return false;
    }
    usingNv12Rt = (outFmt == DXGI_FORMAT_NV12);
    if (isLock) {
      LockApp_Diag(L"Player SetSource hr=0x%08X fmt=%u flags=0x%lx path=%s",
                   setHr, (unsigned)outFmt, (unsigned long)meFlags,
                   sess->mediaPath.c_str());
    }
    return true;
  };

  if (sess->isVideo && mf.ok) {
    if (!initMediaEngine(MF_MEDIA_ENGINE_REAL_TIME_MODE, DXGI_FORMAT_NV12) &&
        !initMediaEngine(0, DXGI_FORMAT_B8G8R8A8_UNORM)) {
      Wh_Log(L"LiveWallpaper: IMFMediaEngine setup failed for %s",
             sess->mediaPath.c_str());
      if (isLock) {
        LockApp_Diag(L"Player MediaEngine setup failed");
      }
      signalReady();
      return 0;
    }
  } else if (sess->isVideo) {
    signalReady();
    return 0;
  }

  HWND parentHwnd = nullptr, insertAfter = nullptr, defView = nullptr;
  HWND hwnd = nullptr;
  if (!isLock) {
    // Wait for Explorer's SHELLDLL_DefView / WorkerW to finish initializing
    // (up to 20s on cold boot).
    for (int i = 0; i < 100 && !g_unloading; i++) {
      if (WaitForSingleObject(sess->stopEvent, 0) == WAIT_OBJECT_0) {
        break;
      }
      if (FindDesktopHost(&parentHwnd, &insertAfter, &defView, false) &&
          parentHwnd) {
        break;
      }
      if (WaitForSingleObject(sess->stopEvent, 200) == WAIT_OBJECT_0) {
        break;
      }
    }
    if (!parentHwnd && !g_unloading &&
        WaitForSingleObject(sess->stopEvent, 0) != WAIT_OBJECT_0) {
      FindDesktopHost(&parentHwnd, &insertAfter, &defView, true);
    }
    if (!parentHwnd ||
        WaitForSingleObject(sess->stopEvent, 0) == WAIT_OBJECT_0 ||
        g_unloading) {
      signalReady();
      return 0;
    }

    POINT clientPt{sess->monitor.left, sess->monitor.top};
    ScreenToClient(parentHwnd, &clientPt);
    hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT |
            WS_EX_NOREDIRECTIONBITMAP,
        kLiveWindowClass, L"WallpaperManagerLive",
        WS_CHILD | WS_VISIBLE | WS_DISABLED | WS_CLIPSIBLINGS, clientPt.x,
        clientPt.y, monSize.cx, monSize.cy, parentHwnd, nullptr,
        SelfModuleInstance(), nullptr);
    if (!hwnd) {
      signalReady();
      return 0;
    }
    sess->hwnd = hwnd;
    SetWindowPos(hwnd, insertAfter, clientPt.x, clientPt.y, monSize.cx,
                 monSize.cy, SWP_NOACTIVATE | SWP_SHOWWINDOW);
  }

  DXGI_SWAP_CHAIN_DESC1 scDesc{};
  scDesc.Width = (UINT)monSize.cx;
  scDesc.Height = (UINT)monSize.cy;
  scDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
  scDesc.SampleDesc = {1, 0};
  scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  scDesc.BufferCount = 2;
  scDesc.Scaling = DXGI_SCALING_STRETCH;
  scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
  scDesc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;

  ComPtr<IDCompositionDevice> dcompDev;
  ComPtr<IDCompositionTarget> dcompTarget;
  ComPtr<IDCompositionVisual> dcompVisual;
  ComPtr<IDXGISwapChain1> swapChain;
  bool useDComp = false;
  float lockScaleX = 1.0f, lockScaleY = 1.0f;

  if (isLock) {
    LONG lockW = monSize.cx, lockH = monSize.cy;
    LockApp_SyncScaleAndSize(&lockW, &lockH, &lockScaleX, &lockScaleY);
    if (lockW != monSize.cx || lockH != monSize.cy) {
      monSize = {lockW, lockH};
      scDesc.Width = (UINT)monSize.cx;
      scDesc.Height = (UINT)monSize.cy;
    }
    HRESULT scHr = dxgiFactory->CreateSwapChainForComposition(
        d3dDevice.Get(), &scDesc, nullptr, swapChain.GetAddressOf());
    if (SUCCEEDED(scHr) && swapChain) {
      LockApp_UpdateMatrix(swapChain.Get(), lockScaleX, lockScaleY);
    }
    LockApp_Diag(L"Player sc=%p hr=0x%08X %ldx%ld scale=%.2f",
                 swapChain.Get(), scHr, monSize.cx, monSize.cy, lockScaleX);
  } else if (SUCCEEDED(DCompositionCreateDevice(
                 dxgiDevice.Get(), IID_PPV_ARGS(dcompDev.GetAddressOf()))) &&
             SUCCEEDED(dcompDev->CreateTargetForHwnd(
                 hwnd, TRUE, dcompTarget.GetAddressOf())) &&
             SUCCEEDED(dcompDev->CreateVisual(dcompVisual.GetAddressOf())) &&
             SUCCEEDED(dxgiFactory->CreateSwapChainForComposition(
                 d3dDevice.Get(), &scDesc, nullptr, swapChain.GetAddressOf())) &&
             SUCCEEDED(dcompVisual->SetContent(swapChain.Get())) &&
             SUCCEEDED(dcompTarget->SetRoot(dcompVisual.Get())) &&
             SUCCEEDED(dcompDev->Commit())) {
    useDComp = true;
  } else {
    dcompVisual.Reset();
    dcompTarget.Reset();
    dcompDev.Reset();
    swapChain.Reset();
    dxgiFactory->CreateSwapChainForHwnd(d3dDevice.Get(), hwnd, &scDesc, nullptr,
                                        nullptr, swapChain.GetAddressOf());
  }

  if (!swapChain) {
    if (hwnd) {
      DestroyWindow(hwnd);
      sess->hwnd = nullptr;
    }
    signalReady();
    return 0;
  }

  bool isPaused =
      isLock ? ShouldPauseLockScreen() : ShouldPauseLiveForMonitor(sess->monitor);
  if (loweredPriority && !isPaused) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
    loweredPriority = false;
  }
  bool lockBound = false;
  bool lockVisible = false;
  DWORD lockBindTick = 0;
  uint64_t lockBindSeq = 0;
  double lockShownAt = 0.0;
  auto showLockPanelOnce = [&](const wchar_t *stage, bool forceReveal = false) {
    if (!isLock || lockVisible) {
      return;
    }
    if (!lockBound) {
      lockBound = true;
      lockBindTick = GetTickCount();
      if (swapChain) {
        lockBindSeq =
            LockApp_BindSwapChain(swapChain.Get(), lockScaleX, lockScaleY);
      }
      if (!forceReveal) {
        // Keep panel Collapsed on Frame 1 so SetSwapChain settles and at
        // least one post-bind Present() latches SetMatrixTransform first.
        return;
      }
    }
    if (!forceReveal && !LockApp_IsBindDone(lockBindSeq)) {
      return;
    }
    lockVisible = true;
    lockShownAt = NowSeconds();
    LockApp_Diag(L"Player Present+Show %s %ldx%ld scale=%.2f", stage,
                 monSize.cx, monSize.cy, lockScaleX);
    LockApp_SetPanelVisible(true);
  };

  // Paint frame 0 right away on desktop or non-video lock media so there is no
  // blank flash when revealed. On lock-screen videos, BackgroundImageNoPassword
  // beneath the collapsed SwapChainPanel already shows frame0, avoiding a
  // ~110-137ms CPU PNG decode + D2D/WIC init before playback starts.
  bool frame0Painted = false;
  if (!sess->frame0Path.empty() && !(isLock && sess->isVideo) &&
      (!isLock || !isPaused) && ensureD2D() && ensureWic()) {
    if (PaintImageFileToSwapChain(wic.Get(), d2dCtx.Get(), swapChain.Get(),
                                  sess->frame0Path, monSize, wpPos, bgCol)) {
      frame0Painted = true;
      showLockPanelOnce(L"frame0", !gifReady);
    }
  }
  if (sess->isVideo) {
    // Keep D2D/WIC released during steady-state video playback; recreated
    // lazily only if direct DXGI TransferVideoFrame fails on this GPU/codec.
    releaseD2D();
  }
  signalReady();

  MFVideoNormalizedRect srcNorm{0.0f, 0.0f, 1.0f, 1.0f};
  RECT dstRect{0, 0, monSize.cx, monSize.cy};
  D2D1_RECT_F srcPx{0.0f, 0.0f, 1.0f, 1.0f};
  D2D1_RECT_F dstF{0.0f, 0.0f, (float)monSize.cx, (float)monSize.cy};
  DWORD videoW = 0, videoH = 0;
  ComPtr<ID3D11Texture2D> videoTex;
  ComPtr<ID2D1Bitmap1> videoBmp;
  bool studioExpand = false;
  bool studioChecked = false;
  ComPtr<ID3D11VertexShader> studioVs;
  ComPtr<ID3D11PixelShader> studioPs;
  ComPtr<ID3D11SamplerState> studioSamp;
  ComPtr<ID3D11Texture2D> studioTex;
  ComPtr<ID3D11ShaderResourceView> studioSrv;
  UINT studioW = 0, studioH = 0;
  struct SwapRtvSlot {
    ComPtr<ID3D11Texture2D> tex;
    ComPtr<ID3D11RenderTargetView> rtv;
  } swapRtvs[2];
  UINT nextSwapRtvSlot = 0;
  auto clearSwapRtvs = [&]() {
    if (d3dCtx) {
      d3dCtx->OMSetRenderTargets(0, nullptr, nullptr);
    }
    for (auto &slot : swapRtvs) {
      slot.rtv.Reset();
      slot.tex.Reset();
    }
    nextSwapRtvSlot = 0;
  };
  auto getSwapRtv = [&](ID3D11Texture2D *t) -> ID3D11RenderTargetView * {
    for (auto &slot : swapRtvs) {
      if (slot.tex.Get() == t) {
        return slot.rtv.Get();
      }
    }
    ComPtr<ID3D11RenderTargetView> rtv;
    if (FAILED(d3dDevice->CreateRenderTargetView(t, nullptr,
                                                 rtv.GetAddressOf()))) {
      return nullptr;
    }
    SwapRtvSlot &dstSlot = swapRtvs[nextSwapRtvSlot % 2];
    nextSwapRtvSlot++;
    dstSlot.tex = t;
    dstSlot.rtv = rtv;
    return rtv.Get();
  };
  auto releaseStudio = [&]() {
    studioSrv.Reset();
    studioTex.Reset();
    studioW = 0;
    studioH = 0;
  };
  bool placementValid = false;
  auto updateVideoPlacement = [&]() {
    if (!mediaEngine) {
      return;
    }
    DWORD vw = 0, vh = 0;
    if (SUCCEEDED(mediaEngine->GetNativeVideoSize(&vw, &vh)) && vw && vh) {
      // GetNativeVideoSize already accounts for picture/pixel aspect ratio.
      ComputeMediaPlacement((double)vw, (double)vh, monSize, wpPos, &srcNorm,
                            &dstRect, &srcPx, vw, vh);
      dstF = {(float)dstRect.left, (float)dstRect.top, (float)dstRect.right,
              (float)dstRect.bottom};
      if (!studioChecked) {
        studioChecked = true;
        if (sess->isVideo && !useD2DFallback &&
            ProbeGpuOutputsStudioRangeCached(d3dDevice.Get(), d3dCtx.Get())) {
          D3D11_SAMPLER_DESC sd{};
          sd.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
          sd.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
          sd.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
          sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
          if (SUCCEEDED(d3dDevice->CreateVertexShader(
                  kStudioToFullVsDxbc, sizeof(kStudioToFullVsDxbc), nullptr,
                  studioVs.GetAddressOf())) &&
              SUCCEEDED(d3dDevice->CreatePixelShader(
                  kStudioToFullPsDxbc, sizeof(kStudioToFullPsDxbc), nullptr,
                  studioPs.GetAddressOf())) &&
              SUCCEEDED(d3dDevice->CreateSamplerState(
                  &sd, studioSamp.GetAddressOf()))) {
            studioExpand = true;
          } else {
            studioSamp.Reset();
            studioPs.Reset();
            studioVs.Reset();
          }
        }
      }
      if (studioExpand && !useD2DFallback) {
        const UINT needW = (UINT)std::max<LONG>(1, dstRect.right - dstRect.left);
        const UINT needH = (UINT)std::max<LONG>(1, dstRect.bottom - dstRect.top);
        if (!studioTex || !studioSrv || needW != studioW || needH != studioH) {
          releaseStudio();
          D3D11_TEXTURE2D_DESC td{};
          td.Width = needW;
          td.Height = needH;
          td.MipLevels = 1;
          td.ArraySize = 1;
          td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
          td.SampleDesc = {1, 0};
          td.Usage = D3D11_USAGE_DEFAULT;
          td.BindFlags =
              D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
          if (SUCCEEDED(d3dDevice->CreateTexture2D(&td, nullptr,
                                                   studioTex.GetAddressOf())) &&
              SUCCEEDED(d3dDevice->CreateShaderResourceView(
                  studioTex.Get(), nullptr, studioSrv.GetAddressOf()))) {
            studioW = needW;
            studioH = needH;
          } else {
            releaseStudio();
            studioExpand = false;
          }
        }
      }
      if (useD2DFallback) {
        ensureD2D();
        if (vw != videoW || vh != videoH || !videoTex) {
          videoBmp.Reset();
          videoTex.Reset();
          videoW = vw;
          videoH = vh;
          D3D11_TEXTURE2D_DESC td{};
          td.Width = vw;
          td.Height = vh;
          td.MipLevels = 1;
          td.ArraySize = 1;
          td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
          td.SampleDesc = {1, 0};
          td.Usage = D3D11_USAGE_DEFAULT;
          td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
          if (SUCCEEDED(d3dDevice->CreateTexture2D(&td, nullptr,
                                                   videoTex.GetAddressOf())) &&
              d2dCtx) {
            ComPtr<IDXGISurface> vSurf;
            if (SUCCEEDED(videoTex.As(&vSurf))) {
              const D2D1_BITMAP_PROPERTIES1 vbp = D2D1::BitmapProperties1(
                  D2D1_BITMAP_OPTIONS_NONE,
                  D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                    D2D1_ALPHA_MODE_IGNORE),
                  96.0f, 96.0f);
              d2dCtx->CreateBitmapFromDxgiSurface(vSurf.Get(), &vbp,
                                                  videoBmp.GetAddressOf());
            }
          }
        }
      } else {
        videoW = vw;
        videoH = vh;
      }
      placementValid = true;
    }
  };

  MFARGB borderArgb{GetBValue(bgCol), GetGValue(bgCol), GetRValue(bgCol), 255};
  float bgFloat[4] = {GetRValue(bgCol) / 255.0f, GetGValue(bgCol) / 255.0f,
                    GetBValue(bgCol) / 255.0f, 1.0f};

  bool videoStarted = false;
  bool videoRenderedOnce = false;
  DWORD videoStartedTick = 0;
  double framePeriodMs = 16.667;
  bool framePeriodProbed = false;
  double nextFrameAtMs = 0.0;
  LONGLONG lastVideoPts = -1;
  bool videoPrevMiss = false;
  bool videoPermanentlyFailed = false;
  int errorRetries = 0;
  double nextRetryAt = 0.0;
  bool lastMuted = isLock || !sess->allowAudio || g_liveMute.load();
  int lastVolume = g_liveVolume.load();
  double lastPauseCheck = NowSeconds();
  double pauseStart = isPaused ? lastPauseCheck : 0.0;
  bool hibernateRequested = false;
  double lastZCheck = lastPauseCheck;
  double nextGifAt = lastPauseCheck;
  ID2D1Bitmap *gifScratchBmp = nullptr;
  UINT gifScratchW = 0, gifScratchH = 0;

  if (!sess->isVideo && gifReady && !isPaused) {
    UINT delayMs = 100;
    const uint32_t *px = gifPlayer.Advance(&delayMs);
    if (PaintBGRAPixelsToSwapChain(d2dCtx.Get(), swapChain.Get(), px,
                                   gifPlayer.canvasW, gifPlayer.canvasH,
                                   monSize, wpPos, bgCol, &gifScratchBmp,
                                   &gifScratchW, &gifScratchH)) {
      showLockPanelOnce(L"gif");
    }
    nextGifAt = NowSeconds() + delayMs / 1000.0;
  }

  struct ScopedTimerHandle {
    HANDLE h = nullptr;
    ~ScopedTimerHandle() {
      if (h) {
        CloseHandle(h);
      }
    }
  } hiTimer{CreateWaitableTimerExW(
      nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS)};

  HANDLE handles[3] = {sess->stopEvent, sess->wakeEvent, hiTimer.h};
  for (;;) {
    DWORD waitMs = 500;
    double highResWaitMs = -1.0;
    if (!isPaused) {
      if (sess->isVideo) {
        if (videoPermanentlyFailed) {
          waitMs = INFINITE;
        } else if (videoStarted && mediaEngine && notify && notify->canPlay.load()) {
          if (isLock && !lockVisible) {
            highResWaitMs = 6.0;
          } else if (nextFrameAtMs > 0.0) {
            if (videoPrevMiss) {
              highResWaitMs = (framePeriodMs < 25.0) ? 2.0 : 3.5;
            } else {
              highResWaitMs = std::clamp(
                  nextFrameAtMs - (NowSeconds() * 1000.0), 1.5,
                  std::min(45.0, framePeriodMs));
            }
          } else {
            highResWaitMs = (framePeriodMs < 25.0) ? 4.0 : 8.0;
          }
        } else {
          waitMs = 16;
        }
      } else if (gifReady) {
        const double remMs = (nextGifAt - NowSeconds()) * 1000.0;
        if (remMs <= 0.5) {
          waitMs = 0;
        } else if (remMs <= 50.0) {
          highResWaitMs = std::max(1.0, remMs);
        } else {
          waitMs = (DWORD)std::min(500.0, remMs);
        }
      }
    } else if (isLock) {
      if (hiTimer.h) {
        CancelWaitableTimer(hiTimer.h);
      }
      if (hibernateRequested || pauseStart <= 0.0) {
        // Lock screen pause conditions push wakeEvent directly, so avoid 500ms polling.
        waitMs = INFINITE;
      } else if (!lockVisible && !IsLockScreenPausedByState()) {
        // Pre-warmed at WTS_SESSION_LOCK while CoreWindow is still cloaked:
        // check every 15ms so video frame 1 reveals as soon as DWM uncloaks.
        waitMs = 15;
      } else {
        const double rem = 2.5 - (NowSeconds() - pauseStart);
        waitMs = rem <= 0.02
                     ? 0
                     : (DWORD)std::clamp(rem * 1000.0 + 25.0, 50.0, 2500.0);
      }
    } else if (hiTimer.h) {
      CancelWaitableTimer(hiTimer.h);
    }

    DWORD handleCount = 2;
    DWORD effWaitMs = waitMs;
    if (highResWaitMs > 0.0) {
      if (hiTimer.h) {
        LARGE_INTEGER due{};
        due.QuadPart = -(LONGLONG)std::llround(highResWaitMs * 10000.0);
        if (SetWaitableTimer(hiTimer.h, &due, 0, nullptr, nullptr, FALSE)) {
          handleCount = 3;
          effWaitMs = (DWORD)std::ceil(highResWaitMs) + 8;
        } else {
          effWaitMs = std::max<DWORD>(1, (DWORD)std::lround(highResWaitMs));
        }
      } else {
        effWaitMs = std::max<DWORD>(1, (DWORD)std::lround(highResWaitMs));
      }
    }

    const DWORD w = MsgWaitForMultipleObjectsEx(
        handleCount, handles, effWaitMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    if (w == WAIT_OBJECT_0 || g_unloading) {
      break;
    }
    const bool woken = (w == WAIT_OBJECT_0 + 1);

    // Drain all messages promptly so Progman is never stalled.
    MSG msg;
    bool ensureZNow = woken;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
      if (msg.message == WM_QUIT) {
        goto exit_loop;
      }
      if (msg.message == WM_APP_ENSURE_ZORDER ||
          msg.message == WM_SETTINGCHANGE ||
          msg.message == WM_DISPLAYCHANGE) {
        ensureZNow = true;
      }
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }

    const double now = NowSeconds();
    if (woken ||
        (isLock && isPaused && !lockVisible && !IsLockScreenPausedByState() &&
         !hibernateRequested) ||
        now - lastPauseCheck >= 0.5) {
      lastPauseCheck = now;
      const bool shouldPause =
          isLock ? ShouldPauseLockScreen()
                 : ShouldPauseLiveForMonitor(sess->monitor);
      if (shouldPause != isPaused) {
        isPaused = shouldPause;
        if (loweredPriority && !isPaused) {
          SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
          loweredPriority = false;
        }
        pauseStart = isPaused ? now : 0.0;
        hibernateRequested = false;
        if (mediaEngine && notify && notify->canPlay.load()) {
          if (isPaused) {
            mediaEngine->Pause();
          } else {
            mediaEngine->Play();
          }
        }
        lastVideoPts = -1;
        nextFrameAtMs = 0.0;
        videoPrevMiss = false;
        if (!isPaused && !sess->isVideo) {
          nextGifAt = now;
        }
        if (isLock) {
          if (isPaused && lockVisible) {
            lockVisible = false;
            LockApp_SetPanelVisible(false);
          }
        }
      } else if (isPaused && !hibernateRequested && !g_unloading) {
        if (pauseStart <= 0.0) {
          pauseStart = now;
        } else if (now - pauseStart >= 2.5) {
          if (isLock) {
            hibernateRequested = true;
            LockApp_RequestSync();
          } else if (g_hwnd &&
                     PostMessageW(g_hwnd, WM_APP_LIVE_HIBERNATE, 0,
                                  (LPARAM)sess)) {
            hibernateRequested = true;
          }
        }
      }
      if (mediaEngine && !isLock) {
        const bool wantMute = !sess->allowAudio || g_liveMute.load();
        const int wantVol = std::clamp(g_liveVolume.load(), 0, 100);
        if (wantMute != lastMuted) {
          lastMuted = wantMute;
          mediaEngine->SetMuted(wantMute ? TRUE : FALSE);
        }
        if (wantVol != lastVolume) {
          lastVolume = wantVol;
          mediaEngine->SetVolume(wantVol / 100.0);
        }
      }
    }

    const double zInterval =
        (isLock && (!lockVisible || (lockShownAt > 0.0 && now - lockShownAt < 1.5)))
            ? 0.05
            : 1.0;
    if (ensureZNow || now - lastZCheck >= zInterval) {
      lastZCheck = now;
      if (isLock) {
        LONG newW = monSize.cx, newH = monSize.cy;
        float newSx = lockScaleX, newSy = lockScaleY;
        if (LockApp_SyncScaleAndSize(&newW, &newH, &newSx, &newSy)) {
          if (newW != monSize.cx || newH != monSize.cy) {
            monSize = {newW, newH};
            clearSwapRtvs();
            if (d2dCtx) {
              d2dCtx->SetTarget(nullptr);
            }
            swapChain->ResizeBuffers(2, (UINT)monSize.cx, (UINT)monSize.cy,
                                     DXGI_FORMAT_B8G8R8A8_UNORM, 0);
            lockScaleX = newSx;
            lockScaleY = newSy;
            LockApp_UpdateMatrix(swapChain.Get(), lockScaleX, lockScaleY);
            placementValid = false;
            if (!sess->isVideo && gifReady) {
              nextGifAt = now;
            }
          } else if (fabsf(newSx - lockScaleX) > 0.001f ||
                     fabsf(newSy - lockScaleY) > 0.001f) {
            lockScaleX = newSx;
            lockScaleY = newSy;
            LockApp_UpdateMatrix(swapChain.Get(), lockScaleX, lockScaleY);
          }
        }
      } else {
        {
          ComPtr<IDesktopWallpaper> dw;
          if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr,
                                         CLSCTX_ALL,
                                         IID_PPV_ARGS(dw.GetAddressOf())))) {
            DESKTOP_WALLPAPER_POSITION newPos = wpPos;
            COLORREF newBg = bgCol;
            if (SUCCEEDED(dw->GetPosition(&newPos)) &&
                SUCCEEDED(dw->GetBackgroundColor(&newBg)) &&
                (newPos != wpPos || newBg != bgCol)) {
              wpPos = newPos;
              bgCol = newBg;
              borderArgb = {GetBValue(bgCol), GetGValue(bgCol), GetRValue(bgCol),
                            255};
              bgFloat[0] = GetRValue(bgCol) / 255.0f;
              bgFloat[1] = GetGValue(bgCol) / 255.0f;
              bgFloat[2] = GetBValue(bgCol) / 255.0f;
              placementValid = false;
              if (!sess->isVideo && gifReady) {
                nextGifAt = now;
              }
            }
          }
        }
        RECT monCur = LiveSession_GetMonitor(sess);
        HMONITOR hm = MonitorFromPoint(
            {(monCur.left + monCur.right) / 2,
             (monCur.top + monCur.bottom) / 2},
            MONITOR_DEFAULTTONULL);
        if (hm) {
          MONITORINFO mi{sizeof(mi)};
          if (GetMonitorInfoW(hm, &mi) && !EqualRect(&mi.rcMonitor, &monCur)) {
            LiveSession_SetMonitor(sess, mi.rcMonitor);
            monSize = {
                std::max<LONG>(1, mi.rcMonitor.right - mi.rcMonitor.left),
                std::max<LONG>(1, mi.rcMonitor.bottom - mi.rcMonitor.top)};
            clearSwapRtvs();
            if (d2dCtx) {
              d2dCtx->SetTarget(nullptr);
            }
            swapChain->ResizeBuffers(2, (UINT)monSize.cx, (UINT)monSize.cy,
                                     DXGI_FORMAT_B8G8R8A8_UNORM, 0);
            if (useDComp && dcompDev) {
              dcompDev->Commit();
            }
            placementValid = false;
          }
        }
        HWND curParent = nullptr, curAfter = nullptr, curDefView = nullptr;
        if (FindDesktopHost(&curParent, &curAfter, &curDefView, true) &&
            curParent) {
          if (GetParent(hwnd) != curParent) {
            SetParent(hwnd, curParent);
            parentHwnd = curParent;
            defView = curDefView;
          }
          POINT pt{sess->monitor.left, sess->monitor.top};
          ScreenToClient(curParent, &pt);
          RECT cr{};
          GetWindowRect(hwnd, &cr);
          const bool rectMismatch = !EqualRect(&cr, &sess->monitor);
          bool zMismatch = !IsWindowVisible(hwnd);
          if (!zMismatch) {
            if (curDefView) {
              HWND childWorker =
                  FindWindowExW(curParent, nullptr, L"WorkerW", nullptr);
              const bool belowDef = ZIsAbove(curDefView, hwnd);
              const bool aboveWorker =
                  !childWorker || ZIsAbove(hwnd, childWorker);
              zMismatch = !belowDef || !aboveWorker;
            } else {
              // Classic WorkerW host: keep live windows above any non-live
              // child without fighting sibling live monitors in multi-mon.
              bool nonLiveAbove = false;
              int guard = 0;
              for (HWND w = GetWindow(hwnd, GW_HWNDPREV); w && guard < 64;
                   w = GetWindow(w, GW_HWNDPREV), guard++) {
                wchar_t cls[64]{};
                if (GetClassNameW(w, cls, ARRAYSIZE(cls)) > 0 &&
                    _wcsicmp(cls, kLiveWindowClass) == 0) {
                  continue;
                }
                nonLiveAbove = true;
                break;
              }
              zMismatch = nonLiveAbove;
            }
          }
          if (rectMismatch || zMismatch || ensureZNow) {
            SetWindowPos(hwnd, curAfter, pt.x, pt.y, monSize.cx, monSize.cy,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
          }
        }
      }
    }

    if (sess->isVideo && mediaEngine && notify) {
      if (notify->hasError.load()) {
        if (usingNv12Rt && !videoRenderedOnce &&
            initMediaEngine(0, DXGI_FORMAT_B8G8R8A8_UNORM)) {
          videoStarted = false;
          placementValid = false;
          nextRetryAt = 0.0;
          lastVideoPts = -1;
          nextFrameAtMs = 0.0;
          videoPrevMiss = false;
          continue;
        }
        if (isLock && nextRetryAt == 0.0) {
          LockApp_Diag(L"Player MediaEngine error retry=%d", errorRetries);
        }
        if (errorRetries < 2) {
          if (nextRetryAt == 0.0) {
            nextRetryAt = now + 1.5;
          } else if (now >= nextRetryAt) {
            errorRetries++;
            nextRetryAt = 0.0;
            notify->hasError = false;
            notify->canPlay = false;
            notify->firstFrameReady = false;
            videoStarted = false;
            lastVideoPts = -1;
            nextFrameAtMs = 0.0;
            videoPrevMiss = false;
            BSTR retrySrc = SysAllocString(sess->mediaPath.c_str());
            if (retrySrc) {
              mediaEngine->SetSource(retrySrc);
              SysFreeString(retrySrc);
            }
          }
        } else {
          videoPermanentlyFailed = true;
          if (!videoRenderedOnce && !frame0Painted) {
            Wh_Log(L"LiveWallpaper: codec/source unavailable (%s)",
                   sess->mediaPath.c_str());
            goto exit_loop;
          }
        }
        // Keep static frame0 visible while retrying or if codec/source fails.
        continue;
      }
      if (notify->formatChanged.exchange(false) || !placementValid) {
        updateVideoPlacement();
      }
      if (notify->canPlay.load() && !videoStarted) {
        videoStarted = true;
        videoStartedTick = GetTickCount();
        lastVideoPts = -1;
        nextFrameAtMs = 0.0;
        videoPrevMiss = false;
        if (!framePeriodProbed) {
          framePeriodProbed = true;
          const double nativeMs = QueryVideoNativeFrameMs(sess->mediaPath);
          if (nativeMs > 0.0) {
            framePeriodMs = nativeMs;
          }
        }
        updateVideoPlacement();
        if (isLock) {
          LockApp_Diag(L"Player canPlay paused=%d vw=%lu vh=%lu period=%.2fms studio=%d",
                       isPaused ? 1 : 0, videoW, videoH, framePeriodMs,
                       studioExpand ? 1 : 0);
        }
        if (!isPaused) {
          mediaEngine->Play();
        }
      }
      if (!isPaused && videoStarted) {
        LONGLONG pts = 0;
        if (mediaEngine->OnVideoStreamTick(&pts) == S_OK) {
          const double tickMs = NowSeconds() * 1000.0;
          if (lastVideoPts >= 0 && pts > lastVideoPts) {
            const double ptsDtMs = (pts - lastVideoPts) / 10000.0;
            if (ptsDtMs >= 4.0 && ptsDtMs <= framePeriodMs * 1.35) {
              framePeriodMs = framePeriodMs * 0.8 + ptsDtMs * 0.2;
            } else if (ptsDtMs >= 4.0 && ptsDtMs < framePeriodMs * 0.8) {
              framePeriodMs = ptsDtMs;
            }
            if (ptsDtMs > framePeriodMs * 1.65 && nextFrameAtMs > 0.0) {
              nextFrameAtMs = tickMs + framePeriodMs * 0.85;
            }
          }
          lastVideoPts = pts;
          if (isLock && !lockVisible && !notify->firstFrameReady.load() &&
              (DWORD)(GetTickCount() - videoStartedTick) < 350) {
            nextFrameAtMs = 0.0;
            videoPrevMiss = false;
            continue;
          }
          if (isLock && lockBound && !lockVisible) {
            LONG curW = monSize.cx, curH = monSize.cy;
            float curSx = lockScaleX, curSy = lockScaleY;
            if (LockApp_SyncScaleAndSize(&curW, &curH, &curSx, &curSy)) {
              if (curW != monSize.cx || curH != monSize.cy) {
                monSize = {curW, curH};
                clearSwapRtvs();
                if (d2dCtx) {
                  d2dCtx->SetTarget(nullptr);
                }
                swapChain->ResizeBuffers(2, (UINT)monSize.cx, (UINT)monSize.cy,
                                         DXGI_FORMAT_B8G8R8A8_UNORM, 0);
                lockScaleX = curSx;
                lockScaleY = curSy;
                LockApp_UpdateMatrix(swapChain.Get(), lockScaleX, lockScaleY);
                placementValid = false;
              } else if (fabsf(curSx - lockScaleX) > 0.001f ||
                         fabsf(curSy - lockScaleY) > 0.001f) {
                lockScaleX = curSx;
                lockScaleY = curSy;
                LockApp_UpdateMatrix(swapChain.Get(), lockScaleX, lockScaleY);
              }
            }
          }
          if (!placementValid) {
            updateVideoPlacement();
          }
          bool rendered = false;
          if (!useD2DFallback) {
            ComPtr<ID3D11Texture2D> backTex;
            if (SUCCEEDED(swapChain->GetBuffer(
                    0, IID_PPV_ARGS(backTex.GetAddressOf())))) {
              const bool needClear =
                  dstRect.left > 0 || dstRect.top > 0 ||
                  dstRect.right < monSize.cx || dstRect.bottom < monSize.cy;
              bool transferOk = false;
              if (studioExpand && studioTex && studioSrv && studioVs &&
                  studioPs && studioSamp) {
                const RECT studioDst{0, 0, (LONG)studioW, (LONG)studioH};
                if (SUCCEEDED(mediaEngine->TransferVideoFrame(
                        studioTex.Get(), &srcNorm, &studioDst, &borderArgb))) {
                  ID3D11RenderTargetView *rtv = getSwapRtv(backTex.Get());
                  if (rtv) {
                    if (needClear) {
                      d3dCtx->ClearRenderTargetView(rtv, bgFloat);
                    }
                    d3dCtx->OMSetRenderTargets(1, &rtv, nullptr);
                    D3D11_VIEWPORT vp{(float)dstRect.left, (float)dstRect.top,
                                      (float)studioW, (float)studioH, 0.0f,
                                      1.0f};
                    d3dCtx->RSSetViewports(1, &vp);
                    d3dCtx->IASetInputLayout(nullptr);
                    d3dCtx->IASetPrimitiveTopology(
                        D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
                    d3dCtx->VSSetShader(studioVs.Get(), nullptr, 0);
                    d3dCtx->PSSetShader(studioPs.Get(), nullptr, 0);
                    d3dCtx->PSSetShaderResources(0, 1, studioSrv.GetAddressOf());
                    d3dCtx->PSSetSamplers(0, 1, studioSamp.GetAddressOf());
                    d3dCtx->Draw(3, 0);
                    ID3D11ShaderResourceView *nullSrv = nullptr;
                    d3dCtx->PSSetShaderResources(0, 1, &nullSrv);
                    d3dCtx->OMSetRenderTargets(0, nullptr, nullptr);
                    transferOk = true;
                  }
                }
              } else {
                if (needClear) {
                  if (ID3D11RenderTargetView *rtv = getSwapRtv(backTex.Get())) {
                    d3dCtx->ClearRenderTargetView(rtv, bgFloat);
                  }
                }
                transferOk = SUCCEEDED(mediaEngine->TransferVideoFrame(
                    backTex.Get(), &srcNorm, &dstRect, &borderArgb));
              }
              if (transferOk) {
                if (isLock && !lockVisible) {
                  d3dCtx->Flush();
                }
                swapChain->Present(0, 0);
                videoRenderedOnce = true;
                showLockPanelOnce(L"videoD3D");
                rendered = true;
              } else if (usingNv12Rt && !videoRenderedOnce &&
                         initMediaEngine(0, DXGI_FORMAT_B8G8R8A8_UNORM)) {
                videoStarted = false;
                placementValid = false;
                lastVideoPts = -1;
                nextFrameAtMs = 0.0;
                videoPrevMiss = false;
                continue;
              } else {
                useD2DFallback = true;
                clearSwapRtvs();
                releaseStudio();
                studioExpand = false;
                updateVideoPlacement();
              }
            }
          }
          if (!rendered && videoTex && videoBmp && d2dCtx && videoW && videoH) {
            const RECT fullVideo{0, 0, (LONG)videoW, (LONG)videoH};
            if (SUCCEEDED(mediaEngine->TransferVideoFrame(
                    videoTex.Get(), nullptr, &fullVideo, &borderArgb))) {
              ComPtr<IDXGISurface> backSurf;
              if (SUCCEEDED(swapChain->GetBuffer(
                      0, IID_PPV_ARGS(backSurf.GetAddressOf())))) {
                const D2D1_BITMAP_PROPERTIES1 bp1 = D2D1::BitmapProperties1(
                    D2D1_BITMAP_OPTIONS_TARGET |
                        D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                      D2D1_ALPHA_MODE_IGNORE),
                    96.0f, 96.0f);
                ComPtr<ID2D1Bitmap1> targetBmp;
                if (SUCCEEDED(d2dCtx->CreateBitmapFromDxgiSurface(
                        backSurf.Get(), &bp1, targetBmp.GetAddressOf()))) {
                  d2dCtx->SetTarget(targetBmp.Get());
                  d2dCtx->BeginDraw();
                  if (dstRect.left > 0 || dstRect.top > 0 ||
                      dstRect.right < monSize.cx ||
                      dstRect.bottom < monSize.cy) {
                    d2dCtx->Clear(D2D1::ColorF(bgFloat[0], bgFloat[1],
                                               bgFloat[2], 1.0f));
                  }
                  d2dCtx->DrawBitmap(videoBmp.Get(), dstF, 1.0f,
                                     D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                     &srcPx);
                  const HRESULT hrDraw = d2dCtx->EndDraw();
                  d2dCtx->SetTarget(nullptr);
                  if (SUCCEEDED(hrDraw)) {
                    if (isLock && !lockVisible && d3dCtx) {
                      d3dCtx->Flush();
                    }
                    swapChain->Present(0, 0);
                    videoRenderedOnce = true;
                    rendered = true;
                    showLockPanelOnce(L"videoD2D");
                  }
                }
              }
            }
          }
          if (rendered) {
            const double doneMs = NowSeconds() * 1000.0;
            if (nextFrameAtMs <= 0.0 || pts <= 0) {
              nextFrameAtMs = doneMs + framePeriodMs;
            } else if (videoPrevMiss) {
              nextFrameAtMs = tickMs + framePeriodMs + 0.3;
            } else {
              nextFrameAtMs = std::clamp(nextFrameAtMs + framePeriodMs - 0.3,
                                         doneMs + 1.5, doneMs + framePeriodMs);
            }
            videoPrevMiss = false;
          }
        } else {
          const double missNowMs = NowSeconds() * 1000.0;
          videoPrevMiss =
              (nextFrameAtMs <= 0.0 || missNowMs >= nextFrameAtMs - 4.0);
          if (isLock && !lockVisible && lockBound &&
              (LockApp_IsBindDone(lockBindSeq) ||
               (DWORD)(GetTickCount() - lockBindTick) >= 250) &&
              (DWORD)(GetTickCount() - lockBindTick) >= 50) {
            // Do not call Present(0, 0) without drawing a new frame, or FLIP_SEQUENTIAL
            // would flip the uninitialized backbuffer (black) to the front.
            showLockPanelOnce(L"videoRevealFallback", true);
          }
        }
      }
    } else if (!sess->isVideo && gifReady && !isPaused && now >= nextGifAt) {
      UINT delayMs = 100;
      const uint32_t *px = gifPlayer.Advance(&delayMs);
      if (PaintBGRAPixelsToSwapChain(d2dCtx.Get(), swapChain.Get(), px,
                                     gifPlayer.canvasW, gifPlayer.canvasH,
                                     monSize, wpPos, bgCol, &gifScratchBmp,
                                     &gifScratchW, &gifScratchH)) {
        showLockPanelOnce(L"gifLoop");
      }
      nextGifAt = now + delayMs / 1000.0;
    } else if (isLock && !sess->isVideo && gifReady && !isPaused &&
               !lockVisible && lockBound &&
               (DWORD)(GetTickCount() - lockBindTick) >= 50) {
      showLockPanelOnce(L"gifRevealFallback", true);
    }
  }

exit_loop:
  if (isLock && LockApp_ShouldClearUiOnExit(sess)) {
    LockApp_SetPanelVisible(false);
    LockApp_BindSwapChain(nullptr, 1.0f, 1.0f);
  }
  clearSwapRtvs();
  releaseStudio();
  studioSamp.Reset();
  studioPs.Reset();
  studioVs.Reset();
  videoBmp.Reset();
  videoTex.Reset();
  if (gifScratchBmp) {
    gifScratchBmp->Release();
    gifScratchBmp = nullptr;
  }
  if (d2dCtx) {
    d2dCtx->SetTarget(nullptr);
  }
  if (mediaEngine) {
    mediaEngine->Shutdown();
    mediaEngine.Reset();
  }
  notify.Reset();
  dxgiMgr.Reset();
  if (hwnd) {
    sess->hwnd = nullptr;
    DestroyWindow(hwnd);
    MSG drain;
    while (PeekMessageW(&drain, nullptr, 0, 0, PM_REMOVE)) {
      TranslateMessage(&drain);
      DispatchMessageW(&drain);
    }
  }
  dcompVisual.Reset();
  dcompTarget.Reset();
  dcompDev.Reset();
  swapChain.Reset();
  d2dCtx.Reset();
  d2dDevice.Reset();
  d2dFactory.Reset();
  gifPlayer.Close();
  wic.Reset();
  dxgiFactory.Reset();
  dxgiAdapter.Reset();
  dxgiDevice.Reset();
  mt.Reset();
  d3dCtx.Reset();
  d3dDevice.Reset();
  mf.Shutdown();
  comGuard.Uninit();
  return 0;
}

DWORD WINAPI LivePlayerThreadProc(LPVOID param) {
  try {
    return LivePlayerThreadImpl(param);
  } catch (...) {
    return 0;
  }
}

struct LiveHibernatedMonitor {
  RECT monitor{};
  std::wstring mediaPath;
  std::wstring frame0Path;
  bool allowAudio = false;
};

struct LiveManagerState {
  SRWLOCK lock = SRWLOCK_INIT;
  SRWLOCK opLock = SRWLOCK_INIT;
  std::vector<LiveSession *> sessions;
  std::vector<LiveHibernatedMonitor> hibernated;
};
LiveManagerState g_liveMgr;

RECT LiveSession_GetMonitor(const LiveSession *s) {
  if (!s) {
    return RECT{};
  }
  SrwSharedGuard guard(&g_liveMgr.lock);
  return s->monitor;
}

void LiveSession_SetMonitor(LiveSession *s, const RECT &rc) {
  if (!s) {
    return;
  }
  SrwExclusiveGuard guard(&g_liveMgr.lock);
  s->monitor = rc;
}

void LiveManager_DestroySession(LiveSession *s) {
  if (!s) {
    return;
  }
  if (s->stopEvent) {
    SetEvent(s->stopEvent);
  }
  if (s->thread) {
    WaitForSingleObject(s->thread, INFINITE);
    CloseHandle(s->thread);
    s->thread = nullptr;
  }
  LiveSession_Release(s);
}

void LiveManager_EraseHibernatedLocked(const RECT &monitor) {
  for (size_t i = 0; i < g_liveMgr.hibernated.size();) {
    if (EqualRect(&g_liveMgr.hibernated[i].monitor, &monitor)) {
      g_liveMgr.hibernated.erase(g_liveMgr.hibernated.begin() + i);
    } else {
      i++;
    }
  }
}

void LiveManager_StopMonitorUnlocked(const RECT &monitor) {
  std::vector<LiveSession *> toStop;
  {
    SrwExclusiveGuard guard(&g_liveMgr.lock);
    for (size_t i = 0; i < g_liveMgr.sessions.size();) {
      if (EqualRect(&g_liveMgr.sessions[i]->monitor, &monitor)) {
        toStop.push_back(g_liveMgr.sessions[i]);
        g_liveMgr.sessions.erase(g_liveMgr.sessions.begin() + i);
      } else {
        i++;
      }
    }
    LiveManager_EraseHibernatedLocked(monitor);
  }
  for (LiveSession *s : toStop) {
    LiveManager_DestroySession(s);
  }
}

void LiveManager_StopMonitor(const RECT &monitor) {
  SrwExclusiveGuard opGuard(&g_liveMgr.opLock);
  LiveManager_StopMonitorUnlocked(monitor);
}

void LiveManager_StopAll() {
  std::vector<LiveSession *> toStop;
  {
    SrwExclusiveGuard guard(&g_liveMgr.lock);
    toStop.swap(g_liveMgr.sessions);
    g_liveMgr.hibernated.clear();
  }
  for (LiveSession *s : toStop) {
    if (s->stopEvent) {
      SetEvent(s->stopEvent);
    }
  }
  for (LiveSession *s : toStop) {
    LiveManager_DestroySession(s);
  }
}

void LiveManager_StartMonitor(const RECT &monitor, const std::wstring &mediaPath,
                              const std::wstring &frame0Path, bool allowAudio,
                              HANDLE readyEventOut = nullptr) {
  SrwExclusiveGuard opGuard(&g_liveMgr.opLock);
  LiveManager_StopMonitorUnlocked(monitor);
  if (g_unloading || mediaPath.empty()) {
    if (readyEventOut) {
      SetEvent(readyEventOut);
    }
    return;
  }
  auto *s = new LiveSession();
  s->monitor = monitor;
  s->mediaPath = mediaPath;
  s->frame0Path = frame0Path;
  s->isVideo = IsVideoPath(mediaPath);
  s->allowAudio = allowAudio;
  s->stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  s->wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  if (readyEventOut) {
    DuplicateHandle(GetCurrentProcess(), readyEventOut, GetCurrentProcess(),
                    &s->readyEvent, 0, FALSE, DUPLICATE_SAME_ACCESS);
  } else {
    s->readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  }
  if (!s->stopEvent || !s->wakeEvent || !s->readyEvent) {
    if (readyEventOut) {
      SetEvent(readyEventOut);
    }
    LiveManager_DestroySession(s);
    return;
  }
  s->refCount.fetch_add(1);
  s->thread = CreateThread(nullptr, 0, LivePlayerThreadProc, s, 0, nullptr);
  if (!s->thread) {
    s->refCount--;
    if (readyEventOut) {
      SetEvent(readyEventOut);
    }
    LiveManager_DestroySession(s);
    return;
  }
  bool added = false;
  {
    SrwExclusiveGuard guard(&g_liveMgr.lock);
    if (!g_unloading.load()) {
      g_liveMgr.sessions.push_back(s);
      added = true;
    }
  }
  if (!added) {
    LiveManager_DestroySession(s);
  }
}

void LiveManager_EnsureZOrder(const RECT &monitor) {
  SrwSharedGuard guard(&g_liveMgr.lock);
  for (LiveSession *s : g_liveMgr.sessions) {
    if (EqualRect(&s->monitor, &monitor)) {
      if (s->hwnd) {
        PostMessageW(s->hwnd, WM_APP_ENSURE_ZORDER, 0, 0);
      }
      if (s->wakeEvent) {
        SetEvent(s->wakeEvent);
      }
    }
  }
}

void LiveManager_SignalAll(bool ensureZOrder) {
  SrwSharedGuard guard(&g_liveMgr.lock);
  for (LiveSession *s : g_liveMgr.sessions) {
    if (ensureZOrder && s->hwnd) {
      PostMessageW(s->hwnd, WM_APP_ENSURE_ZORDER, 0, 0);
    }
    if (s->wakeEvent) {
      SetEvent(s->wakeEvent);
    }
  }
}

void LiveManager_WakeAll() { LiveManager_SignalAll(false); }

void LiveManager_EnsureAllZOrder() { LiveManager_SignalAll(true); }

void LiveManager_HibernateSession(LiveSession *target) {
  if (!target || g_unloading) {
    return;
  }
  RECT mon{};
  bool found = false;
  {
    SrwSharedGuard guard(&g_liveMgr.lock);
    for (LiveSession *s : g_liveMgr.sessions) {
      if (s == target) {
        mon = s->monitor;
        found = true;
        break;
      }
    }
  }
  if (!found || !ShouldPauseLiveForMonitor(mon)) {
    return;
  }

  LiveSession *toDestroy = nullptr;
  bool startTimer = false;
  {
    SrwExclusiveGuard guard(&g_liveMgr.lock);
    for (size_t i = 0; i < g_liveMgr.sessions.size(); i++) {
      if (g_liveMgr.sessions[i] == target) {
        LiveManager_EraseHibernatedLocked(target->monitor);
        g_liveMgr.hibernated.push_back({target->monitor, target->mediaPath,
                                        target->frame0Path,
                                        target->allowAudio});
        g_liveMgr.sessions.erase(g_liveMgr.sessions.begin() + i);
        toDestroy = target;
        startTimer = true;
        break;
      }
    }
  }
  if (toDestroy) {
    Wh_Log(L"LiveWallpaper: hibernating paused session on monitor (%ld,%ld,%ld,%ld)",
           toDestroy->monitor.left, toDestroy->monitor.top,
           toDestroy->monitor.right, toDestroy->monitor.bottom);
    LiveManager_DestroySession(toDestroy);
    if (startTimer && g_hwnd && !g_unloading) {
      SetTimer(g_hwnd, kLiveHibernateTimer, 750, nullptr);
    }
  }
}

void LiveManager_ResumeHibernated() {
  if (g_unloading || !g_liveEnabled.load()) {
    if (g_hwnd) {
      KillTimer(g_hwnd, kLiveHibernateTimer);
    }
    return;
  }
  std::vector<LiveHibernatedMonitor> snapshot;
  {
    SrwSharedGuard guard(&g_liveMgr.lock);
    snapshot = g_liveMgr.hibernated;
  }
  if (snapshot.empty()) {
    if (g_hwnd) {
      KillTimer(g_hwnd, kLiveHibernateTimer);
    }
    return;
  }
  std::vector<RECT> readyMons;
  for (const auto &item : snapshot) {
    if (!ShouldPauseLiveForMonitor(item.monitor)) {
      readyMons.push_back(item.monitor);
    }
  }
  std::vector<LiveHibernatedMonitor> toResume;
  bool anyLeft = false;
  if (!readyMons.empty()) {
    SrwExclusiveGuard guard(&g_liveMgr.lock);
    for (size_t i = 0; i < g_liveMgr.hibernated.size();) {
      bool ready = false;
      for (const RECT &r : readyMons) {
        if (EqualRect(&g_liveMgr.hibernated[i].monitor, &r)) {
          ready = true;
          break;
        }
      }
      if (ready) {
        toResume.push_back(std::move(g_liveMgr.hibernated[i]));
        g_liveMgr.hibernated.erase(g_liveMgr.hibernated.begin() + i);
      } else {
        i++;
      }
    }
    anyLeft = !g_liveMgr.hibernated.empty();
  } else {
    SrwSharedGuard guard(&g_liveMgr.lock);
    anyLeft = !g_liveMgr.hibernated.empty();
  }
  if (!anyLeft && g_hwnd) {
    KillTimer(g_hwnd, kLiveHibernateTimer);
  }
  for (const auto &h : toResume) {
    if (!g_liveEnabled.load() || g_unloading) {
      break;
    }
    Wh_Log(L"LiveWallpaper: resuming hibernated %s on monitor (%ld,%ld,%ld,%ld)",
           h.mediaPath.c_str(), h.monitor.left, h.monitor.top, h.monitor.right,
           h.monitor.bottom);
    LiveManager_StartMonitor(h.monitor, h.mediaPath, h.frame0Path,
                             h.allowAudio);
  }
}

PVOID g_wnfEnergySaverStateSub = nullptr;
PVOID g_wnfEnergySaverModernSub = nullptr;

LONG NTAPI EnergySaverWnfCallback(ULONGLONG, ULONG, const VOID *, PVOID,
                                  const VOID *, ULONG) {
  if (!g_unloading) {
    if (IsLockAppProcess()) {
      LockApp_RequestSync();
      LockApp_Wake();
    } else {
      LiveManager_WakeAll();
      if (g_hwnd) {
        PostMessageW(g_hwnd, WM_APP_LIVE_WAKE, 0, 0);
      }
    }
  }
  return 0;
}

void RegisterEnergySaverWnfNotifications() {
  auto subFn = GetNtdllProc<FnRtlSubscribeWnfStateChangeNotification>(
      "RtlSubscribeWnfStateChangeNotification");
  if (!subFn) {
    return;
  }
  auto subscribeOne = [&](ULONGLONG stateName, PVOID *slot) {
    if (*slot) {
      return;
    }
    ULONG stamp = 0;
    BYTE tmp[32]{};
    ULONG sz = sizeof(tmp);
    QueryWnfBytes(stateName, tmp, sz, &sz, &stamp);
    subFn(slot, stateName, stamp, EnergySaverWnfCallback, nullptr, nullptr, 0,
          0);
  };
  subscribeOne(kWnfPoEnergySaverState, &g_wnfEnergySaverStateSub);
  subscribeOne(kWnfPoEnergySaverModernState, &g_wnfEnergySaverModernSub);
}

void UnregisterEnergySaverWnfNotifications() {
  auto unsubFn = GetNtdllProc<FnRtlUnsubscribeWnfNotificationWaitForCompletion>(
      "RtlUnsubscribeWnfNotificationWaitForCompletion");
  auto unsubOne = [&](PVOID *slot) {
    if (*slot && unsubFn) {
      unsubFn(*slot);
    }
    *slot = nullptr;
  };
  unsubOne(&g_wnfEnergySaverStateSub);
  unsubOne(&g_wnfEnergySaverModernSub);
}

void LiveManager_SaveMonitor(const RECT &monitor, const std::wstring &path) {
  const std::wstring key = MonitorStableKey(monitor);
  if (path.empty()) {
    Wh_DeleteValue(key.c_str());
    Wh_DeleteValue(L"liveMonDefault");
  } else {
    Wh_SetStringValue(key.c_str(), path.c_str());
    Wh_SetStringValue(L"liveMonDefault", path.c_str());
  }
}

void LiveManager_ClearMonitor(const RECT &monitor) {
  Wh_DeleteValue(MonitorStableKey(monitor).c_str());
  Wh_DeleteValue(L"liveMonDefault");
}

std::wstring LiveManager_ActivePathForMonitor(const RECT &monitor) {
  std::wstring res;
  SrwSharedGuard guard(&g_liveMgr.lock);
  for (LiveSession *s : g_liveMgr.sessions) {
    if (EqualRect(&s->monitor, &monitor)) {
      res = s->mediaPath;
      break;
    }
  }
  if (res.empty()) {
    for (const auto &h : g_liveMgr.hibernated) {
      if (EqualRect(&h.monitor, &monitor)) {
        res = h.mediaPath;
        break;
      }
    }
  }
  return res;
}

bool IsExternalStaticWallpaperOverride(const std::wstring &curWp,
                                       const std::wstring &savedLivePath) {
  if (curWp.empty()) {
    return false;
  }
  const std::wstring storageDir = GetModStorageDir();
  if ((!storageDir.empty() && curWp.size() > storageDir.size() &&
       _wcsnicmp(curWp.c_str(), storageDir.c_str(), storageDir.size()) == 0 &&
       (curWp[storageDir.size()] == L'\\' ||
        curWp[storageDir.size()] == L'/')) ||
      StrStrIW(curWp.c_str(), L"\\wallpaper-manager\\") != nullptr ||
      StrStrIW(curWp.c_str(), L"\\WallpaperManager\\") != nullptr ||
      StrStrIW(curWp.c_str(), L"\\Microsoft\\Windows\\Themes\\") != nullptr ||
      _wcsicmp(curWp.c_str(), savedLivePath.c_str()) == 0) {
    return false;
  }
  return PathFileExistsW(curWp.c_str()) != FALSE;
}

std::wstring CurrentLogicalWallpaperPath(const RECT &monitor) {
  std::wstring live = LiveManager_ActivePathForMonitor(monitor);
  if (!live.empty()) {
    return live;
  }
  std::wstring curWp = CurrentWallpaperPath(monitor);
  if (g_liveEnabled.load()) {
    std::wstring saved = GetStoredString(MonitorStableKey(monitor).c_str());
    if (saved.empty()) {
      saved = GetStoredString(L"liveMonDefault");
    }
    if (!saved.empty() && PathFileExistsW(saved.c_str()) &&
        !IsExternalStaticWallpaperOverride(curWp, saved)) {
      return saved;
    }
  }
  return curWp;
}

bool LiveManager_RestorePersisted() {
  if (!g_liveEnabled.load() || g_unloading) {
    return true;
  }
  HWND hostParent = nullptr, hostAfter = nullptr, hostDefView = nullptr;
  if (!FindDesktopHost(&hostParent, &hostAfter, &hostDefView, false) ||
      !hostParent) {
    return false;
  }
  std::vector<RECT> mons;
  EnumDisplayMonitors(
      nullptr, nullptr,
      [](HMONITOR hm, HDC, LPRECT, LPARAM lp) -> BOOL {
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(hm, &mi)) {
          ((std::vector<RECT> *)lp)->push_back(mi.rcMonitor);
        }
        return TRUE;
      },
      (LPARAM)&mons);
  if (mons.empty()) {
    return false;
  }

  int restoredCount = 0;
  bool needRetryForDevId = false;
  for (const RECT &mon : mons) {
    if (!LiveManager_ActivePathForMonitor(mon).empty()) {
      restoredCount++;
      continue;
    }
    bool hasDevId = false;
    const std::wstring key = MonitorStableKey(mon, &hasDevId);
    std::wstring saved = GetStoredString(key.c_str());
    if (saved.empty()) {
      if (!hasDevId) {
        needRetryForDevId = true;
        continue;
      }
      if (mons.size() == 1) {
        saved = GetStoredString(L"liveMonDefault");
      }
      if (saved.empty()) {
        continue;
      }
    }
    if (!PathFileExistsW(saved.c_str())) {
      continue;
    }
    if (!IsLiveWallpaperOrAnimated(saved)) {
      Wh_DeleteValue(key.c_str());
      continue;
    }
    const std::wstring curWp = CurrentWallpaperPath(mon);
    if (IsExternalStaticWallpaperOverride(curWp, saved)) {
      // User explicitly switched to another static wallpaper via Windows.
      Wh_DeleteValue(key.c_str());
      if (mons.size() == 1) {
        Wh_DeleteValue(L"liveMonDefault");
      }
      continue;
    }
    const std::wstring frame0 = EnsureLiveFirstFrameFile(saved);
    if (mons.size() == 1) {
      Wh_SetStringValue(L"liveMonDefault", saved.c_str());
    }
    Wh_Log(L"LiveWallpaper: restoring %s on monitor (%ld,%ld,%ld,%ld)",
           saved.c_str(), mon.left, mon.top, mon.right, mon.bottom);
    LiveManager_StartMonitor(mon, saved, frame0, restoredCount == 0);
    restoredCount++;
  }
  return !needRetryForDevId;
}

void ScheduleLiveRestoreRetry(HWND hwnd) {
  if (!hwnd || !g_liveEnabled.load() || g_unloading) {
    return;
  }
  g_liveRestoreRetries = 60;
  SetTimer(hwnd, kLiveRestoreTimer, 500, nullptr);
}

void LiveManager_OnSettingsChanged() {
  if (!g_liveEnabled.load()) {
    if (g_hwnd) {
      KillTimer(g_hwnd, kLiveRestoreTimer);
      KillTimer(g_hwnd, kLiveHibernateTimer);
    }
    LiveManager_StopAll();
    return;
  }
  bool hasAny = false;
  {
    SrwSharedGuard guard(&g_liveMgr.lock);
    for (LiveSession *s : g_liveMgr.sessions) {
      hasAny = true;
      if (s->wakeEvent) {
        SetEvent(s->wakeEvent);
      }
    }
    if (!g_liveMgr.hibernated.empty()) {
      hasAny = true;
    }
  }
  LiveManager_ResumeHibernated();
  if (!hasAny && !LiveManager_RestorePersisted()) {
    ScheduleLiveRestoreRetry(g_hwnd);
  }
}

// ---- Z-order helpers: keep the transition directly above the desktop ----

// True if window `a` is higher in the z-order than window `b`.
static bool ZIsAbove(HWND a, HWND b) {
  int guard = 0;
  for (HWND w = GetWindow(a, GW_HWNDNEXT); w && guard < 2000;
       w = GetWindow(w, GW_HWNDNEXT), guard++) {
    if (w == b) {
      return true;
    }
  }
  return false;
}

// Puts `window` directly above the clock widget and the bar, but still under
// normal app windows. Safe to call every few frames: it does nothing if the
// position is already right.
static void PlaceTransitionBase(HWND window, bool coverWidgets = true) {
  HWND progman = FindWindow(L"Progman", nullptr);
  if (!progman) {
    SetWindowPos(window, HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return;
  }
  auto isTopmost = [](HWND w) {
    return w && (GetWindowLongPtr(w, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
  };

  // Only the clock widget is covered. The YASB bar is not looked for at
  // all, so it always stays above the transition. The transition is never
  // topmost, so it also stays under every app window.
  // While animating, the transition covers the clock widget. After the
  // animation (coverWidgets = false) it sits right above the desktop, under
  // the clock and every other widget, so they show again at once.
  HWND clock =
      coverWidgets ? FindWindow(L"WhDesktopClock_Clock", nullptr) : nullptr;
  if (clock && (!IsWindowVisible(clock) || isTopmost(clock))) {
    clock = nullptr;
  }
  HWND target = clock ? clock : progman; // no clock: just above the desktop

  HWND prev = GetWindow(target, GW_HWNDPREV);
  if (prev == window) {
    return; // already directly above the target
  }
  if (!prev || isTopmost(prev)) {
    SetWindowPos(window, HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
  } else {
    // Insert right below `prev`, which is right above the target.
    SetWindowPos(window, prev, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
  }
}

// Places the transition window directly above the desktop (below normal app windows).
static void PlaceTransitionWindow(HWND window, bool coverWidgets = true) {
  PlaceTransitionBase(window, coverWidgets);
}

DWORD WINAPI WallpaperChangeThreadImpl(LPVOID parameter) {
  std::unique_ptr<WallpaperChange> change((WallpaperChange *)parameter);
  struct ScopedBusy {
    ~ScopedBusy() {
      g_busy--;
      if (!g_unloading && g_hwnd) {
        PostMessage(g_hwnd, WM_APP_STEPDONE, 0, 0);
      }
    }
  } busyGuard;
  // (In the monitor's real pixels.)
  SetThreadDpiPerMonitorV2Safe();
  const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  // How Windows places its wallpaper, and the color around a smaller one.
  DESKTOP_WALLPAPER_POSITION wallpaperPosition = DWPOS_FILL;
  COLORREF backgroundColor = 0;
  {
    ComPtr<IDesktopWallpaper> wallpaper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
      wallpaper->GetPosition(&wallpaperPosition);
      wallpaper->GetBackgroundColor(&backgroundColor);
    }
  }
  D2D1_RECT_F pictureRect{};
  const SIZE size{change->monitor.right - change->monitor.left,
                  change->monitor.bottom - change->monitor.top};
  const double length = change->seconds;
  const double prepStart = NowSeconds();
  SetHighPerfThread(true);
  ComPtr<IWICImagingFactory> wic;
  ComPtr<ID2D1Factory> factory;
  ComPtr<IWICBitmapSource> picture;
  LayeredCanvas canvas;
  HWND window = nullptr;
  const std::wstring frame0Path =
      change->isLive ? EnsureLiveFirstFrameFile(change->path) : std::wstring();
  const std::wstring staticPath =
      (change->isLive && !frame0Path.empty()) ? frame0Path : change->path;
  if (length > 0 &&
      SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                 CLSCTX_INPROC_SERVER,
                                 IID_PPV_ARGS(wic.GetAddressOf()))) &&
      SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                  factory.GetAddressOf())) &&
      canvas.Create(factory.Get()) &&
      (picture = LoadWallpaperPicture(wic.Get(), staticPath.c_str(), size,
                                      wallpaperPosition, &pictureRect))) {
    // It doesn't take the mouse, and stays under the apps' windows,
    // just above the desktop.
    window = CreateWindowEx(WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                            L"STATIC", nullptr, WS_POPUP, 0, 0, 0, 0, nullptr,
                            nullptr, nullptr, nullptr);
  }
  const double tSetup = NowSeconds();
  // The ink transition works its pixels out first (a moment; the window
  // isn't shown yet).
  InkAnim ink;
  bool inkReady = false;
  if (window && change->transition == Transition::Ink) {
    try {
      inkReady =
          ink.Prepare(wic.Get(), picture.Get(), pictureRect, size,
                      backgroundColor, wallpaperPosition, change->subject);
    } catch (...) {
      inkReady = false;
      ink = InkAnim(); // let go of the big arrays
    }
  }
  // The slash transition needs the old wallpaper too (what's on the
  // screen now), laid out the way Windows shows it.
  SlashAnim slash;
  bool slashReady = false;
  if (window && change->transition == Transition::Slash) {
    try {
      D2D1_RECT_F oldRect{};
      ComPtr<IWICBitmapSource> oldPicture;
      const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
      if (!oldPath.empty()) {
        oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(), size,
                                          wallpaperPosition, &oldRect);
      }
      slashReady = slash.Prepare(picture.Get(), pictureRect, oldPicture.Get(),
                                 oldRect, size, backgroundColor);
    } catch (...) {
      slashReady = false;
      slash = SlashAnim(); // let go of the big arrays
    }
  }
  // The whip transition needs the old wallpaper too, like Slash.
  WhipAnim whip;
  bool whipReady = false;
  if (window && change->transition == Transition::Whip) {
    try {
      D2D1_RECT_F oldRect{};
      ComPtr<IWICBitmapSource> oldPicture;
      const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
      if (!oldPath.empty()) {
        oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(), size,
                                          wallpaperPosition, &oldRect);
      }
      whipReady = whip.Prepare(picture.Get(), pictureRect, oldPicture.Get(),
                               oldRect, size, backgroundColor);
    } catch (...) {
      whipReady = false;
      whip = WhipAnim(); // let go of the big arrays
    }
  }
  // The glitch transition needs the old wallpaper too, like Slash and Whip.
  GlitchAnim glitch;
  bool glitchReady = false;
  if (window && change->transition == Transition::Glitch) {
    try {
      D2D1_RECT_F oldRect{};
      ComPtr<IWICBitmapSource> oldPicture;
      const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
      if (!oldPath.empty()) {
        oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(), size,
                                          wallpaperPosition, &oldRect);
      }
      glitchReady = glitch.Prepare(picture.Get(), pictureRect, oldPicture.Get(),
                                   oldRect, size, backgroundColor);
    } catch (...) {
      glitchReady = false;
      glitch = GlitchAnim(); // let go of the big arrays
    }
  }
  // The freeze transition needs the old wallpaper too, like Slash and Whip.
  FreezeAnim freeze;
  bool freezeReady = false;
  if (window && change->transition == Transition::Freeze) {
    try {
      D2D1_RECT_F oldRect{};
      ComPtr<IWICBitmapSource> oldPicture;
      const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
      if (!oldPath.empty()) {
        oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(), size,
                                          wallpaperPosition, &oldRect);
      }
      // Where the frost starts, on this monitor (the mouse, or the
      // middle when it comes from the picker).
      const POINT ignition{change->origin.x - change->monitor.left,
                           change->origin.y - change->monitor.top};
      freezeReady =
          freeze.Prepare(picture.Get(), pictureRect, oldPicture.Get(), oldRect,
                         size, backgroundColor, ignition, length);
    } catch (...) {
      freezeReady = false;
      freeze = FreezeAnim(); // let go of the big arrays
    }
  }
  // The dust transition needs the old wallpaper too, and the subject.
  DustAnim dust;
  bool dustReady = false;
  if (window && change->transition == Transition::Dust) {
    try {
      D2D1_RECT_F oldRect{};
      ComPtr<IWICBitmapSource> oldPicture;
      const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
      if (!oldPath.empty()) {
        oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(), size,
                                          wallpaperPosition, &oldRect);
      }
      dustReady = dust.Prepare(wic.Get(), picture.Get(), pictureRect,
                               oldPicture.Get(), oldRect, size, backgroundColor,
                               wallpaperPosition, change->subject, length);
    } catch (...) {
      dustReady = false;
      dust = DustAnim(); // let go of the big arrays
    }
  }
  // The burn transition needs the old wallpaper too, like Slash and Whip.
  BurnAnim burn;
  bool burnReady = false;
  if (window && change->transition == Transition::Burn) {
    try {
      D2D1_RECT_F oldRect{};
      ComPtr<IWICBitmapSource> oldPicture;
      const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
      if (!oldPath.empty()) {
        oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(), size,
                                          wallpaperPosition, &oldRect);
      }
      // Where the fire starts, on this monitor (the mouse, or the
      // middle when it comes from the picker).
      const POINT ignition{change->origin.x - change->monitor.left,
                           change->origin.y - change->monitor.top};
      burnReady =
          burn.Prepare(picture.Get(), pictureRect, oldPicture.Get(), oldRect,
                       size, backgroundColor, ignition, length);
    } catch (...) {
      burnReady = false;
      burn = BurnAnim(); // let go of the big arrays
    }
  }
  // The warp transition needs the old wallpaper too, like Slash and Whip.
  WarpAnim warp;
  bool warpReady = false;
  if (window && change->transition == Transition::Warp) {
    try {
      D2D1_RECT_F oldRect{};
      ComPtr<IWICBitmapSource> oldPicture;
      const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
      if (!oldPath.empty()) {
        oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(), size,
                                          wallpaperPosition, &oldRect);
      }
      warpReady = warp.Prepare(picture.Get(), pictureRect, oldPicture.Get(),
                               oldRect, size, backgroundColor);
    } catch (...) {
      warpReady = false;
      warp = WarpAnim(); // let go of the big arrays
    }
  }
  const double tAnimPrep = NowSeconds();
  double tBmp = tAnimPrep;
  ComPtr<ID2D1Bitmap> bitmap;
  if (window && canvas.Begin(size)) {
    canvas.target->CreateBitmapFromWicBitmap(picture.Get(), nullptr,
                                             bitmap.GetAddressOf());
    tBmp = NowSeconds();
    if (inkReady) {
      inkReady = ink.CreateResources(canvas.target.Get(), factory.Get());
    }
    if (slashReady) {
      slashReady = slash.CreateResources(canvas.target.Get());
    }
    if (whipReady) {
      whipReady = whip.CreateResources(canvas.target.Get());
    }
    if (glitchReady) {
      glitchReady = glitch.CreateResources(canvas.target.Get());
    }
    if (warpReady) {
      warpReady = warp.CreateResources(canvas.target.Get());
    }
    if (burnReady) {
      burnReady = burn.CreateResources(canvas.target.Get());
    }
    if (freezeReady) {
      freezeReady = freeze.CreateResources(canvas.target.Get());
    }
    if (dustReady) {
      dustReady = dust.CreateResources(canvas.target.Get());
    }
    canvas.Finish();
  }
  SetHighPerfThread(false);
  const double tEnd = NowSeconds();
  Wh_Log(L"Prepare %.3fs (load=%.3fs animPrep=%.3fs d2dBmp=%.3fs d2dRes=%.3fs "
         L"trans=%d)",
         tEnd - prepStart, tSetup - prepStart, tAnimPrep - tSetup,
         tBmp - tAnimPrep, tEnd - tBmp, (int)change->transition);
  if (change->transition == Transition::Ink && !inkReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  if (change->transition == Transition::Slash && !slashReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  if (change->transition == Transition::Whip && !whipReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  if (change->transition == Transition::Glitch && !glitchReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  if (change->transition == Transition::Freeze && !freezeReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  if (change->transition == Transition::Dust && !dustReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  if (change->transition == Transition::Burn && !burnReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  if (change->transition == Transition::Warp && !warpReady) {
    change->transition = Transition::Circle; // (it couldn't start)
  }
  const POINT position{change->monitor.left, change->monitor.top};
  // Placed above the desktop, the clock widget and the YASB bar, but still
  // under normal app windows (see PlaceTransitionWindow).
  bool coverWidgets = true;
  auto placeOverDesktop = [window, &coverWidgets]() {
    PlaceTransitionWindow(window, coverWidgets);
  };
  if (window && bitmap) {
    // Not a full-screen app to the taskbar (it covers the whole
    // monitor): a taskbar left showing the desktop stopped being on top
    // during the transition (explorer's "NonRudeHWND" mark).
    SetProp(window, L"NonRudeHWND", (HANDLE)TRUE);
    placeOverDesktop();
    const float w = (float)size.cx;
    const float h = (float)size.cy;
    const D2D1_POINT_2F origin{(float)(change->origin.x - change->monitor.left),
                               (float)(change->origin.y - change->monitor.top)};
    const float reach = std::hypot(std::max(origin.x, w - origin.x),
                                   std::max(origin.y, h - origin.y));
    const double start = NowSeconds();
    bool shown = false;
    int frameCount = 0;
    for (;;) {
      const double t = std::clamp((NowSeconds() - start) / length, 0.0, 1.0);
      const float k =
          (float)(t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2);
      if (!canvas.Begin(size)) {
        break;
      }
      ID2D1DCRenderTarget *target = canvas.target.Get();
      const D2D1_RECT_F full{0, 0, w, h};
      // The background color around a smaller picture, then it (`x`
      // to the right).
      ComPtr<ID2D1SolidColorBrush> fillBrush;
      target->CreateSolidColorBrush(
          D2D1::ColorF(GetRValue(backgroundColor) / 255.0f,
                       GetGValue(backgroundColor) / 255.0f,
                       GetBValue(backgroundColor) / 255.0f, 1),
          fillBrush.GetAddressOf());
      auto drawPicture = [&](float x, float opacity) {
        if (fillBrush) {
          fillBrush->SetOpacity(opacity);
          target->FillRectangle({x, 0, x + w, h}, fillBrush.Get());
        }
        target->DrawBitmap(bitmap.Get(),
                           {pictureRect.left + x, pictureRect.top,
                            pictureRect.right + x, pictureRect.bottom},
                           opacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
      };
      switch (change->transition) {
      case Transition::Circle: {
        ComPtr<ID2D1EllipseGeometry> circle;
        factory->CreateEllipseGeometry(
            D2D1::Ellipse(origin, reach * k, reach * k), circle.GetAddressOf());
        ComPtr<ID2D1Layer> layer;
        if (circle &&
            SUCCEEDED(target->CreateLayer(nullptr, layer.GetAddressOf()))) {
          target->PushLayer(D2D1::LayerParameters(full, circle.Get()),
                            layer.Get());
          drawPicture(0, 1);
          target->PopLayer();
        }
        break;
      }
      case Transition::Slide: {
        drawPicture((1 - k) * w, 0.4f + 0.6f * k);
        break;
      }
      case Transition::Zoom: {
        target->SetTransform(D2D1::Matrix3x2F::Scale(
            1.12f - 0.12f * k, 1.12f - 0.12f * k, D2D1::Point2F(w / 2, h / 2)));
        drawPicture(0, k);
        target->SetTransform(D2D1::Matrix3x2F::Identity());
        break;
      }
      case Transition::Ink:
        ink.Draw(target, t);
        break;
      case Transition::Slash:
        slash.Draw(target, t);
        break;
      case Transition::Whip:
        whip.Draw(target, t);
        break;
      case Transition::Glitch:
        glitch.Draw(target, t);
        break;
      case Transition::Warp:
        warp.Draw(target, t);
        break;
      case Transition::Burn:
        burn.Draw(target, t);
        break;
      case Transition::Freeze:
        freeze.Draw(target, t);
        break;
      case Transition::Dust:
        dust.Draw(target, t);
        break;
      default:
        drawPicture(0, k);
        break;
      }
      canvas.End(window, position, 255);
      if (!shown) {
        ShowWindow(window, SW_SHOWNOACTIVATE);
        placeOverDesktop();
        shown = true;
      } else if (++frameCount % 10 == 0) {
        placeOverDesktop(); // the bar may have re-raised itself
      }
      if (t >= 1 || g_unloading) {
        break;
      }
      WaitForFrame();
    }
  }
  // The animation is over: update Windows' wallpaper beneath the transition
  // overlay so the still image matches immediately, including live frame 0.
  const double animationEnd = NowSeconds();
  const double setStart = animationEnd;
  std::wstring desktopWallpaperPath = staticPath;
  std::wstring prevActiveToDelete;
  bool canSetDesktopWallpaper = !desktopWallpaperPath.empty() &&
                                !IsVideoPath(desktopWallpaperPath);
  if (change->isLive) {
    canSetDesktopWallpaper = false;
    if (!frame0Path.empty()) {
      const std::wstring storageDir = GetModStorageDir();
      if (!storageDir.empty()) {
        const std::wstring monKey = MonitorStableKey(change->monitor);
        const std::wstring curWp = CurrentWallpaperPath(change->monitor);
        const std::wstring slotA =
            storageDir + L"\\active_desktop_" + monKey + L"_a.jpg";
        const std::wstring slotB =
            storageDir + L"\\active_desktop_" + monKey + L"_b.jpg";
        const std::wstring slotLegacy =
            storageDir + L"\\active_desktop_" + monKey + L".jpg";
        const bool curIsA =
            !curWp.empty() && _wcsicmp(curWp.c_str(), slotA.c_str()) == 0;
        const std::wstring fixedActive = curIsA ? slotB : slotA;
        const std::wstring tmpActive =
            storageDir + L"\\active_desktop_" + monKey + L".tmp.jpg";
        if (CopyFileExW(frame0Path.c_str(), tmpActive.c_str(), nullptr, nullptr,
                        const_cast<BOOL *>(&g_copyCancel), 0) &&
            !g_unloading.load() &&
            MoveFileExW(tmpActive.c_str(), fixedActive.c_str(),
                        MOVEFILE_REPLACE_EXISTING)) {
          desktopWallpaperPath = fixedActive;
          canSetDesktopWallpaper = true;
          if (!curWp.empty() &&
              (_wcsicmp(curWp.c_str(), slotA.c_str()) == 0 ||
               _wcsicmp(curWp.c_str(), slotB.c_str()) == 0 ||
               _wcsicmp(curWp.c_str(), slotLegacy.c_str()) == 0) &&
              _wcsicmp(curWp.c_str(), fixedActive.c_str()) != 0) {
            prevActiveToDelete = curWp;
          }
        } else {
          DeleteFileW(tmpActive.c_str());
        }
      }
    }
  }
  if (canSetDesktopWallpaper && !g_unloading.load()) {
    SetMonitorWallpaper(change->monitor, desktopWallpaperPath.c_str());
    if (!prevActiveToDelete.empty()) {
      DeleteFileW(prevActiveToDelete.c_str());
    }
  } else if (change->isLive) {
    Wh_Log(L"Desktop SetWallpaper skipped (no staged still frame for %s)",
           change->path.c_str());
  }
  const double setTook = NowSeconds() - setStart;
  HANDLE liveReadyEvent = nullptr;
  if (change->isLive) {
    LiveManager_SaveMonitor(change->monitor, change->path);
    liveReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    LiveManager_StartMonitor(change->monitor, change->path, frame0Path,
                             change->allowAudio, liveReadyEvent);
  } else {
    LiveManager_ClearMonitor(change->monitor);
    LiveManager_StopMonitor(change->monitor);
  }
  // How long to keep the still picture: the minimum, plus a bit for big
  // files, plus extra if Windows was slow to take the new wallpaper.
  double holdSeconds = kWallpaperHoldSeconds;
  {
    WIN32_FILE_ATTRIBUTE_DATA fileAttr{};
    if (GetFileAttributesEx(staticPath.c_str(), GetFileExInfoStandard,
                            &fileAttr)) {
      const double mb =
          (double)(((unsigned long long)fileAttr.nFileSizeHigh << 32) |
                   fileAttr.nFileSizeLow) /
          (1024.0 * 1024.0);
      holdSeconds += mb * kWallpaperHoldPerMB;
    }
  }
  holdSeconds += std::max(0.0, setTook - 0.05) * 2.0;
  holdSeconds = std::min(holdSeconds, kWallpaperHoldMaxSeconds);
  Wh_Log(L"Wallpaper hold %.2f s (SetWallpaper took %.3f s, live=%d)",
         holdSeconds, setTook, change->isLive ? 1 : 0);
  if (window) {
    // Keep the finished picture on screen until Windows has surely
    // finished its own fade underneath (stops early if the mod unloads).
    if (IsWindowVisible(window) && !g_unloading) {
      // Waits in short slices (ends at once on unload) and keeps the
      // still picture under the widgets.
      const double holdEnd = NowSeconds() + holdSeconds;
      while (!g_unloading) {
        const double left = holdEnd - NowSeconds();
        const bool livePending =
            liveReadyEvent &&
            WaitForSingleObject(liveReadyEvent, 0) != WAIT_OBJECT_0 &&
            (NowSeconds() - animationEnd < kWallpaperHoldMaxSeconds + 1.0);
        if (left <= 0 && !livePending) {
          break;
        }
        const DWORD sliceMs =
            left > 0 ? (DWORD)(std::min(left, 0.03) * 1000) + 1 : 25;
        if (WaitForSingleObject(g_stop, sliceMs) == WAIT_OBJECT_0) {
          break;
        }
        if (coverWidgets &&
            NowSeconds() - animationEnd >= kWidgetRevealDelaySeconds) {
          coverWidgets = false; // the clock shows now
        }
        placeOverDesktop();
      }
    }
    if (change->isLive && !g_unloading) {
      LiveManager_EnsureZOrder(change->monitor);
    }
    for (int step = 2; step >= 0; step--) {
      BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)(step * 255 / 2), AC_SRC_ALPHA};
      UpdateLayeredWindow(window, nullptr, nullptr, nullptr, nullptr, nullptr,
                          0, &blend, ULW_ALPHA);
      if (!g_unloading) {
        WaitForFrame();
      }
    }
    RemoveProp(window, L"NonRudeHWND");
    DestroyWindow(window);
  } else if (liveReadyEvent) {
    if (g_stop) {
      HANDLE waitHandles[2] = {liveReadyEvent, g_stop};
      WaitForMultipleObjects(2, waitHandles, FALSE, 1500);
    } else {
      WaitForSingleObject(liveReadyEvent, 1500);
    }
    if (!g_unloading) {
      LiveManager_EnsureZOrder(change->monitor);
    }
  }
  if (liveReadyEvent) {
    CloseHandle(liveReadyEvent);
  }
  ink.Release();
  slash.Release();
  whip.Release();
  glitch.Release();
  warp.Release();
  burn.Release();
  freeze.Release();
  dust.Release();
  bitmap.Reset();
  canvas.Destroy();
  factory.Reset();
  picture.Reset();
  wic.Reset();
  if (change->applyLockScreen && !g_unloading) {
    const std::wstring lockPath =
        (IsVideoPath(staticPath) && !frame0Path.empty()) ? frame0Path
                                                         : staticPath;
    if (!lockPath.empty() && !IsVideoPath(lockPath)) {
      SetLockScreenWallpaper(lockPath);
    } else {
      Wh_Log(L"Lock screen skipped (no still image for %s)",
             change->path.c_str());
    }
    if (change->isLive) {
      StageLockScreenLiveMedia(change->path, frame0Path);
    } else {
      ClearLockScreenLiveMedia();
    }
  }
  if (SUCCEEDED(com)) {
    CoUninitialize();
  }
  return 0;
}

DWORD WINAPI WallpaperChangeThreadProc(LPVOID parameter) {
  try {
    return WallpaperChangeThreadImpl(parameter);
  } catch (...) {
    return 0;
  }
}

// ---------------------------------------------------------------------------
// Which monitors, and starting a change
// ---------------------------------------------------------------------------

std::vector<RECT> TargetMonitors(POINT cursor) {
  std::vector<RECT> monitors;
  auto add = [&](HMONITOR monitor) {
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfo(monitor, &info)) {
      monitors.push_back(info.rcMonitor);
    }
  };
  if (g_cfg.monitors == 2) {
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR monitor, HDC, LPRECT, LPARAM param) -> BOOL {
          MONITORINFO info{sizeof(info)};
          if (GetMonitorInfo(monitor, &info)) {
            ((std::vector<RECT> *)param)->push_back(info.rcMonitor);
          }
          return TRUE;
        },
        (LPARAM)&monitors);
  } else if (g_cfg.monitors == 1) {
    add(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY));
  } else {
    add(MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY));
  }
  return monitors;
}

// The ink transition's subjects (a cut-out PNG per wallpaper), remembered by
// the wallpaper's path.
std::wstring InkSubjectKey(const std::wstring &wallpaper) {
  unsigned long long h = 1469598103934665603ull;
  for (wchar_t ch : wallpaper) {
    h ^= (unsigned long long)towlower(ch);
    h *= 1099511628211ull;
  }
  static const wchar_t *hex = L"0123456789abcdef";
  std::wstring key = L"subject_";
  for (int shift = 60; shift >= 0; shift -= 4) {
    key += hex[(h >> shift) & 15];
  }
  return key;
}

std::wstring InkSubjectFor(const std::wstring &wallpaper) {
  const std::wstring key = InkSubjectKey(wallpaper);
  std::wstring subject = GetStoredString(key.c_str());
  if (!subject.empty() && !PathFileExists(subject.c_str())) {
    subject.clear();
    Wh_DeleteValue(key.c_str());
  }
  return subject;
}

std::string SubjectUtf8Encode(const std::wstring &w) {
  if (w.empty()) return {};
  const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(),
                                    nullptr, 0, nullptr, nullptr);
  if (n <= 0) return {};
  std::string out((size_t)n, '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), out.data(), n,
                      nullptr, nullptr);
  return out;
}

std::wstring SubjectUtf8Decode(const std::string &s) {
  if (s.empty()) return {};
  const int n =
      MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
  if (n <= 0) return {};
  std::wstring out((size_t)n, L'\0');
  MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), out.data(), n);
  return out;
}

bool ReadSubjectIndex(
    const std::wstring &indexPath,
    std::vector<std::pair<std::wstring, std::wstring>> &entries) {
  entries.clear();
  HANDLE h = CreateFileW(indexPath.c_str(), GENERIC_READ,
                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                         nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) return false;
  LARGE_INTEGER sz{};
  std::string raw;
  if (GetFileSizeEx(h, &sz) && sz.QuadPart > 0 &&
      sz.QuadPart <= 4 * 1024 * 1024) {
    raw.resize((size_t)sz.QuadPart);
    DWORD read = 0;
    if (!ReadFile(h, raw.data(), (DWORD)raw.size(), &read, nullptr)) {
      raw.clear();
    } else {
      raw.resize(read);
    }
  }
  CloseHandle(h);
  size_t pos = 0;
  while (pos < raw.size()) {
    size_t nl = raw.find('\n', pos);
    std::string line =
        (nl == std::string::npos) ? raw.substr(pos) : raw.substr(pos, nl - pos);
    pos = (nl == std::string::npos) ? raw.size() : nl + 1;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    size_t tab = line.find('\t');
    if (tab == std::string::npos || tab == 0 || tab + 1 >= line.size()) {
      continue;
    }
    std::wstring key = SubjectUtf8Decode(line.substr(0, tab));
    std::wstring wp = SubjectUtf8Decode(line.substr(tab + 1));
    if (!key.empty() && !wp.empty()) {
      entries.emplace_back(std::move(key), std::move(wp));
    }
  }
  return true;
}

void WriteSubjectIndex(
    const std::wstring &subjectsDir, const std::wstring &indexPath,
    const std::vector<std::pair<std::wstring, std::wstring>> &entries) {
  CreateDirectoryW(subjectsDir.c_str(), nullptr);
  std::string out;
  for (const auto &e : entries) {
    out += SubjectUtf8Encode(e.first);
    out.push_back('\t');
    out += SubjectUtf8Encode(e.second);
    out.push_back('\n');
  }
  const std::wstring tmpPath = indexPath + L".tmp";
  HANDLE h = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr,
                         CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) return;
  DWORD written = 0;
  const BOOL ok =
      out.empty() ||
      (WriteFile(h, out.data(), (DWORD)out.size(), &written, nullptr) &&
       written == out.size());
  CloseHandle(h);
  if (ok) {
    MoveFileExW(tmpPath.c_str(), indexPath.c_str(), MOVEFILE_REPLACE_EXISTING);
  } else {
    DeleteFileW(tmpPath.c_str());
  }
}

void RecordSubjectWallpaperSource(const std::wstring &wallpaper,
                                  const std::wstring &subjectPath) {
  if (wallpaper.empty() || subjectPath.empty()) return;
  const std::wstring cacheRoot = GetFastWallpaperCacheDir();
  if (cacheRoot.empty()) return;
  const std::wstring subjectsDir = cacheRoot + L"\\subjects";
  const std::wstring indexPath = subjectsDir + L"\\index.tsv";
  const std::wstring key = InkSubjectKey(wallpaper);
  std::vector<std::pair<std::wstring, std::wstring>> entries;
  ReadSubjectIndex(indexPath, entries);
  bool updated = false;
  for (auto &e : entries) {
    if (e.first == key) {
      e.second = wallpaper;
      updated = true;
      break;
    }
  }
  if (!updated) {
    entries.emplace_back(key, wallpaper);
  }
  WriteSubjectIndex(subjectsDir, indexPath, entries);
}

void PruneDeletedWallpaperSubjects() {
  const std::wstring cacheRoot = GetFastWallpaperCacheDir();
  if (cacheRoot.empty()) return;
  const std::wstring subjectsDir = cacheRoot + L"\\subjects";
  const std::wstring indexPath = subjectsDir + L"\\index.tsv";
  std::vector<std::pair<std::wstring, std::wstring>> entries;
  if (!ReadSubjectIndex(indexPath, entries) || entries.empty()) return;

  std::vector<std::pair<std::wstring, std::wstring>> kept;
  kept.reserve(entries.size());
  bool changed = false;
  const std::wstring subjectsPrefix = subjectsDir + L"\\";
  for (auto &e : entries) {
    const std::wstring &key = e.first;
    const std::wstring &wp = e.second;
    const DWORD attrs = GetFileAttributesW(wp.c_str());
    const DWORD err = (attrs == INVALID_FILE_ATTRIBUTES) ? GetLastError() : 0;
    bool deleted = false;
    if (attrs == INVALID_FILE_ATTRIBUTES &&
        (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND)) {
      wchar_t volRoot[MAX_PATH]{};
      if (GetVolumePathNameW(wp.c_str(), volRoot, ARRAYSIZE(volRoot)) &&
          PathFileExists(volRoot)) {
        deleted = true;
      }
    }
    if (deleted) {
      const std::wstring cutoutPath = subjectsPrefix + key + L".png";
      DeleteFileW(cutoutPath.c_str());
      const std::wstring stored = GetStoredString(key.c_str());
      if (!stored.empty() &&
          _wcsnicmp(stored.c_str(), subjectsPrefix.c_str(),
                    subjectsPrefix.size()) == 0) {
        DeleteFileW(stored.c_str());
      }
      Wh_DeleteValue(key.c_str());
      changed = true;
    } else {
      kept.push_back(std::move(e));
    }
  }
  if (changed) {
    if (kept.empty()) {
      DeleteFileW(indexPath.c_str());
    } else {
      WriteSubjectIndex(subjectsDir, indexPath, kept);
    }
  }
}

// A picture of the folder comes in as the wallpaper, with the transition
// chosen (one at a time). `fromCenter`: a circle grows from the middle of
// the monitor (from the picker), not from the mouse. `subject`: for the ink
// transition, the cut-out of the picture's subject (empty = ink drops).
void ApplyWallpaper(const std::wstring &path, bool fromCenter,
                    const std::wstring &subject = L"",
                    bool applyLockScreen = false) {
  if (g_busy > 0 || g_unloading) {
    return;
  }
  int activeTrans = g_cfg.transition;
  std::wstring activeSubject = subject;
  if (activeTrans == (int)Transition::Random) {
    static std::mt19937 transRng{std::random_device{}()};
    activeTrans = (int)(transRng() % (unsigned)Transition::Random);
    if (UsesSubject(activeTrans) && activeSubject.empty()) {
      activeSubject = InkSubjectFor(path);
    }
  }
  const double seconds =
      g_cfg.durationMs <= 0 ? 0.0
      : activeTrans == (int)Transition::Ink
          ? (activeSubject.empty() ? g_cfg.inkDropsMs : g_cfg.inkMs) / 1000.0
      : activeTrans == (int)Transition::Slash  ? g_cfg.slashMs / 1000.0
      : activeTrans == (int)Transition::Whip   ? g_cfg.whipMs / 1000.0
      : activeTrans == (int)Transition::Glitch ? g_cfg.glitchMs / 1000.0
      : activeTrans == (int)Transition::Warp   ? g_cfg.warpMs / 1000.0
      : activeTrans == (int)Transition::Burn   ? g_cfg.burnMs / 1000.0
      : activeTrans == (int)Transition::Freeze ? g_cfg.freezeMs / 1000.0
      : activeTrans == (int)Transition::Dust   ? g_cfg.dustMs / 1000.0
                                               : g_cfg.durationMs / 1000.0;
  const bool isLive =
      g_cfg.enableLiveWallpapers && IsLiveWallpaperOrAnimated(path);
  POINT cursor{};
  GetCursorPos(&cursor);
  int monIndex = 0;
  for (const RECT &monitor : TargetMonitors(cursor)) {
    POINT origin = !fromCenter && PtInRect(&monitor, cursor)
                       ? cursor
                       : POINT{(monitor.left + monitor.right) / 2,
                               (monitor.top + monitor.bottom) / 2};
    auto *change = new WallpaperChange{
        path,    monitor, (Transition)activeTrans, origin,
        seconds, activeSubject, isLive,            monIndex == 0,
        applyLockScreen && monIndex == 0};
    monIndex++;
    g_busy++;
    if (!g_trackedThreads.Spawn(WallpaperChangeThreadProc, change)) {
      g_busy--;
      delete change;
    }
  }
  g_lastPath = path;
  Wh_SetStringValue(L"lastPath", path.c_str());
}

int IndexOfPath(const std::vector<std::wstring> &paths,
                const std::wstring &path) {
  if (path.empty()) {
    return -1;
  }
  for (size_t i = 0; i < paths.size(); i++) {
    if (_wcsicmp(paths[i].c_str(), path.c_str()) == 0) {
      return (int)i;
    }
  }
  return -1;
}

void OpenPanel(const std::wstring &overrideFolder = L"");

// step: +1 next, -1 previous, 0 random.
void StepWallpaper(int step) {
  if (g_busy > 0) {
    // A transition is still running: remember this press (the last one
    // wins) and do it when that transition ends.
    g_pendingStep = step;
    g_stepPending = true;
    return;
  }
  g_stepPending = false;
  const std::vector<std::wstring> paths = ListWallpapers(g_cfg.folder);
  if (paths.empty()) {
    // No pictures there (or no folder chosen yet): the picker asks for
    // a folder.
    OpenPanel();
    return;
  }
  POINT cursor{};
  GetCursorPos(&cursor);
  const std::vector<RECT> monitors = TargetMonitors(cursor);
  int current = -1;
  if (!monitors.empty()) {
    current = IndexOfPath(paths, CurrentLogicalWallpaperPath(monitors[0]));
  }
  if (current < 0) {
    current = IndexOfPath(paths, g_lastPath);
  }
  const int count = (int)paths.size();
  int index;
  if (step == 0) {
    static std::mt19937 rng{std::random_device{}()};
    index = (int)(rng() % (unsigned)count);
    if (count > 1 && index == current) {
      index = (index + 1 + (int)(rng() % (unsigned)(count - 1))) % count;
    }
  } else {
    index = current < 0 ? (step > 0 ? 0 : count - 1)
                        : ((current + step) % count + count) % count;
  }
  ApplyWallpaper(paths[index], false,
                 UsesSubject(g_cfg.transition) ? InkSubjectFor(paths[index])
                                               : std::wstring());
}

// ---------------------------------------------------------------------------
// The picker: a strip of the folder's pictures in the middle of the screen,
// the chosen one big (the preview). A layered window (per-pixel alpha), just
// the strip's height.
// ---------------------------------------------------------------------------

struct ThumbJob {
  HWND hwnd;
  std::vector<std::pair<int, std::wstring>> items; // (index, path)
  SIZE size;
  unsigned generation;
  bool slow = false; // hex grid: spread the pictures out
};

struct ThumbResult {
  unsigned generation;
  int index;
  HBITMAP bitmap;
};

struct CarouselItem {
  ComPtr<ID2D1Bitmap> bitmap;
  ComPtr<ID2D1Bitmap> hexBmp;           // the picture cut to the hexagon (once)
  ComPtr<ID2D1Bitmap> spBmp;            // the picture cut to a circle (spiral)
  ComPtr<ID2D1Bitmap> spMip;            // a smaller copy for the small circles
  std::wstring badge;                   // the name shown in the hex's pill
  ComPtr<ID2D1Bitmap> fishBmp, fishMip; // rounded tile (full / half size)
  ComPtr<ID2D1Bitmap> tunBmp, tunMip;   // tunnel frame (full / half size)
  std::vector<uint32_t> ambPx;          // blurred, darkened backdrop pixels
  ComPtr<ID2D1Bitmap> lqR, lqG,
      lqB;        // liquid: one colour channel each (RGB split)
  char state = 0; // 0 not asked, 1 being read, 2 read (or failed)
};

struct CarouselState {
  HWND hwnd = nullptr;
  LayeredCanvas canvas;
  ComPtr<ID2D1Factory> d2d;
  ComPtr<IDWriteFactory> dwrite;
  ComPtr<IWICImagingFactory> wic;
  ComPtr<IDWriteTextFormat> labelFormat;
  ComPtr<IDWriteTextFormat> hintFormat;
  std::vector<std::wstring> paths;
  std::wstring currentFolder;
  std::vector<CarouselItem> items;
  RECT monitor{};
  POINT position{};
  SIZE size{};
  // The big (middle) and the smaller pictures' sizes, the gap, where the
  // pictures' middle is.
  float scale = 1, bigW = 0, bigH = 0, smallW = 0, smallH = 0, gap = 0,
        centerY = 0;
  // Past the ends it goes around (with enough pictures to not repeat on
  // the screen).
  bool wrap = false;
  // The place of the middle picture (moving to `target`), as a position
  // in the (endless, if it wraps) row.
  double scroll = 0;
  int target = 0;
  double lastTick = 0, openStart = 0;
  bool timer = false;
  unsigned generation = 0;
  // The fan layout: card size, circle radius, where the middle card rests,
  // where the name goes under it.
  float fanW = 0, fanH = 0, fanRadius = 0, fanCenterY = 0, fanLabelY = 0;
  // Below 1 while opening (cards rise and spread out).
  float spread = 1;
  // 0 = strip ... 1 = fan; moves to mixTarget (smooth style change).
  double styleMix = 0, mixTarget = 0;
  // The slant style: 0 = not, 1 = fully (moves to slantTarget).
  double slantMix = 0, slantTarget = 0;
  // The coverflow style: 0 = not, 1 = fully (moves to cfTarget). The middle
  // card's size, its middle line (the horizon) and where the name goes.
  double cfMix = 0, cfTarget = 0;
  float cvW = 0, cvH = 0, cvCy = 0, cvLabelY = 0;
  // The deck style: 0 = not, 1 = fully (moves to dkTarget). The middle
  // card's size, its middle line and where the name goes.
  double dkMix = 0, dkTarget = 0;
  // The flow style: 0 = not, 1 = fully (moves to flTarget).
  double flMix = 0, flTarget = 0;
  float dkW = 0, dkH = 0, dkCy = 0, dkLabelY = 0;
  // How much the narrow-side layout leans: 1 = Slant, 0 = Cards.
  double leanMix = 0, leanTarget = 0;
  // The hexagon style: a honeycomb grid (pointy-top hexagons, odd rows
  // shifted by half a hexagon) over the whole monitor. `hex` is true while
  // the grid is what's shown (the window is then as big as the monitor).
  bool hex = false;
  // Flat-top honeycomb: vertical columns of `hexPerCol` hexagons, odd
  // columns shifted down by half a pitch. Picture i is in column
  // i / hexPerCol, slot i % hexPerCol.
  int hexCols = 1, hexPerCol = 3;
  float hexW = 0, hexH = 0, hexR = 0, hexPitchX = 0, hexPitchY = 0, hexTop = 0,
        hexLabelY = 0;
  double hexScroll = 0;       // the column that sits at the screen's middle
  double hexScrollTarget = 0; // (smooth, inertial scroll moves to this)
  bool hexWheel = false;      // the last scroll came from the wheel
  double hexClock = 0; // seconds since the grid appeared (pop-in stagger)
  bool hexDrag = false, hexDragMoved = false;
  float hexDragX = 0;
  double hexDragScroll = 0;
  std::vector<float> hexAmt;  // per picture: 0 dark ... 1 selected
  std::vector<float> hexShow; // per picture: 0 empty slot ... 1 popped in
  ComPtr<ID2D1PathGeometry> hexGeom;
  POINT mouseLast{-1, -1};
  // The window of the other styles (the band), to come back to.
  SIZE bandSize{};
  POINT bandPosition{};
  // The hexagon grid's window is a band as wide as the monitor and as tall
  // as the grid and its texts; the dimmed desktop is another window behind.
  float hexBandH = 0;
  HWND dimHwnd = nullptr;
  int dimAlpha = 0;
  // The spiral style: circles on a double spiral, the selected one big in
  // the middle. `spScroll` glides to `target` like a spring.
  bool spiral = false, spWrap = false;
  double spScroll = 0, spVel = 0, spClock = 0;
  float spU = 0, spCx = 0, spCy = 0, spEx = 1, spBig = 0, spLabelY = 0;
  SIZE spSize{}, spThumb{};
  POINT spPosition{};
  // A change between the grid and the other styles (-1 none, 0 to the
  // band, 1 to the grid): it fades out, the window changes, it fades in.
  int switchTo = -1;
  double switchStart = 0;
  // Cards style: text formats and the file info of the middle card.
  ComPtr<IDWriteTextFormat> chipMono, chipSmall, chipSans;
  int infoIndex = -1;
  std::wstring infoDims, infoSize, infoName, infoType;
  // Slant style: width of a side card, and the gap between cards.
  float slantSmallW = 0, slantGap = 0;
  // Liquid style: 0 = not, 1 = fully (moves to lqTarget); the scroll's
  // speed (places / s, drives the bend and the RGB split); a clock for the
  // wave.
  double lqMix = 0, lqTarget = 0, lqVel = 0, lqClock = 0;
  float lqW = 0, lqH = 0, lqCy = 0,
        lqLabelY = 0; // Liquid's middle card + label
  double openLen = 0.16;
  SIZE thumbSize{};
  // Ambient backdrop: the dim window's own per-pixel-alpha canvas.
  bool ambOn = false, ambBusy = false;
  LayeredCanvas dimCanvas;
  int ambW = 0, ambH = 0, ambFrom = -1, ambTo = -1, ambDrawnTo = -2,
      ambAlpha = -1;
  double ambStart = 0;
  struct AmbEntry {
    int index = -1;
    double used = 0;
    ComPtr<ID2D1Bitmap> bmp;
  };
  AmbEntry ambCache[4];
  // Fisheye and Tunnel (full-screen): window size and place.
  bool fish = false, tun = false;
  SIZE fxSize{};
  POINT fxPosition{};
  // Fisheye grid.
  int fishCols = 4, fishRows = 1;
  float fishTW = 0, fishTH = 0, fishGap = 0, fishLabelY = 0, fishViewY = 0;
  SIZE fishBake{}, fishThumb{};
  double fishScroll = 0, fishVel = 0, fishScrollTarget = 0, fishClock = 0;
  double fishFc = 0, fishFr = 0, fishFcV = 0, fishFrV = 0;
  bool fishMouse = false, fishDrag = false, fishDragMoved = false;
  float fishDragY = 0;
  double fishDragScroll = 0;
  POINT fishMouseAt{-1, -1};
  std::vector<float> fishShow;                   // per picture: pop-in
  std::vector<float> fishX, fishW, fishY, fishH; // last layout: cells
  // Depth tunnel.
  bool tunWrap = false;
  double tunScroll = 0, tunVel = 0, tunClock = 0;
  float tunVx = 0, tunVy = 0, tunWall = 0, tunFrameH = 0, tunLift = 0,
        tunHeroW = 0, tunHeroH = 0, tunWallHH = 0, tunLabelY = 0;
  SIZE tunBake{}, tunThumb{};
};

CarouselState g_car;
bool g_panelClassRegistered = false;
constexpr PCWSTR kPanelClass = L"WallpaperManagerPicker";
constexpr PCWSTR kMessageClass = L"WallpaperManagerMessages";
constexpr PCWSTR kDimClass = L"WallpaperManagerDim";
bool g_dimClassRegistered = false;

int CarCount() { return (int)g_car.paths.size(); }

bool CarValid(int v) { return g_car.wrap || (v >= 0 && v < CarCount()); }

int CarIndex(int v) {
  const int n = CarCount();
  return g_car.wrap ? ((v % n) + n) % n : v;
}

// 0 band, 1 hexagons, 2 spiral, 3 fisheye grid, 4 tunnel.
int CarMode() {
  const CarouselState &C = g_car;
  return C.hex ? 1 : C.spiral ? 2 : C.fish ? 3 : C.tun ? 4 : 0;
}

// A critically damped spring (no overshoot), a few substeps.
void SpringStep(double &x, double &v, double goal, double omega, double dt) {
  const int steps = 3;
  const double h = dt / steps;
  for (int k = 0; k < steps; k++) {
    v += (omega * omega * (goal - x) - 2.0 * omega * v) * h;
    x += v * h;
  }
}

bool SpringSettled(double x, double v, double goal, double eps = 0.0006,
                   double veps = 0.004) {
  return std::fabs(goal - x) < eps && std::fabs(v) < veps;
}

constexpr float kPi = 3.14159265f;
constexpr float kFanStepDeg = 5.0f; // tilt per card
constexpr float kFanGapDeg = 4.0f;  // extra room around the middle card
constexpr float kFanSmall = 0.84f;  // size of the side cards
constexpr float kFanLift = 0.06f;   // how much the middle card rises
constexpr float kFanReach = 5.0f;   // cards fade out this many places away
constexpr float kFanRadiusK = 3.6f; // arc radius, in card heights

// Where a card is: center, size, tilt (degrees, clockwise), how "in the
// middle" it is (1..0) and its opacity.
struct CardPose {
  float cx, cy, w, h, angle, closeness, alpha;
  float skew = 0; // lean: horizontal shear (0 = none)
  float yaw =
      0; // turn about the vertical axis (radians, > 0: right edge farther)
};

// The flat row. `d`: places from the middle.
CardPose StripPose(float d) {
  const CarouselState &C = g_car;
  const float ad = std::fabs(d);
  const float closeness = std::clamp(1 - ad, 0.0f, 1.0f);
  const float w = C.smallW + (C.bigW - C.smallW) * closeness;
  const float h = C.smallH + (C.bigH - C.smallH) * closeness;
  const float shift =
      (d < 0 ? -1.0f : 1.0f) * (C.bigW - C.smallW) / 2 * std::min(ad, 1.0f);
  const float cx = C.size.cx / 2.0f + d * (C.smallW + C.gap) + shift;
  return {cx, C.centerY, w, h, 0.0f, closeness, 1.0f};
}

// The fan: cards sit on a big circle below, each turned to point away from
// its center; the middle one is bigger, raised and in front.
CardPose FanPose(float d, float spread) {
  const CarouselState &C = g_car;
  const float ad = std::fabs(d);
  const float sign = d < 0 ? -1.0f : 1.0f;
  const float linear = std::clamp(1 - ad, 0.0f, 1.0f);
  const float e = linear * linear * (3 - 2 * linear); // smooth peak
  const float angle =
      (d * kFanStepDeg + sign * std::min(ad, 1.0f) * kFanGapDeg) * spread;
  const float rad = angle * kPi / 180;
  const float scale = kFanSmall + (1 - kFanSmall) * e;
  const float reach =
      C.wrap ? std::min(kFanReach, CarCount() / 2.0f) : kFanReach;
  CardPose pose;
  pose.cx = C.size.cx / 2.0f + C.fanRadius * std::sin(rad);
  pose.cy = C.fanCenterY + C.fanRadius * (1 - std::cos(rad)) -
            C.fanH * kFanLift * e + (1 - spread) * C.fanH * 0.5f;
  pose.w = C.fanW * scale;
  pose.h = C.fanH * scale;
  pose.angle = angle;
  pose.closeness = e;
  pose.alpha = std::clamp((reach - ad) / 1.2f, 0.0f, 1.0f);
  return pose;
}

// How much the slant style leans (0.35 is about 19 degrees).
constexpr float kSlantK = 0.35f;

// The slant: all cards the same height and leaning the same way; the middle
// one wide, the others narrow slices that fade out away from the middle.
CardPose SlantPose(float d) {
  const CarouselState &C = g_car;
  const float ad = std::fabs(d);
  const float closeness = std::clamp(1 - ad, 0.0f, 1.0f);
  const float w = C.slantSmallW + (C.bigW - C.slantSmallW) * closeness;
  const float shift = (d < 0 ? -1.0f : 1.0f) * (C.bigW - C.slantSmallW) / 2 *
                      std::min(ad, 1.0f);
  const float cx = C.size.cx / 2.0f + d * (C.slantSmallW + C.slantGap) + shift;
  const float reach = C.wrap ? std::min(6.5f, CarCount() / 2.0f) : 6.5f;
  const float alpha = std::clamp((reach - ad) / 1.5f, 0.0f, 1.0f);
  return {cx,   C.centerY, w,     C.bigH,
          0.0f, closeness, alpha, kSlantK * (float)C.leanMix};
}

// The strip or the slant (or in between while changing style).
CardPose BasePose(float d) {
  const float u = (float)g_car.slantMix;
  if (u <= 0.001f) {
    return StripPose(d);
  }
  const CardPose k = SlantPose(d);
  if (u >= 0.999f) {
    return k;
  }
  const CardPose s = StripPose(d);
  auto mix = [u](float a, float b) { return a + (b - a) * u; };
  return {mix(s.cx, k.cx),       mix(s.cy, k.cy),
          mix(s.w, k.w),         mix(s.h, k.h),
          mix(s.angle, k.angle), mix(s.closeness, k.closeness),
          mix(s.alpha, k.alpha), mix(s.skew, k.skew)};
}

// Coverflow: the middle card faces you, the others stand turned toward it,
// close together, like covers on a shelf.
constexpr float kCoverYaw = 1.05f; // how far the side cards turn (about 60 deg)
constexpr float kCoverOffset = 0.74f; // first side card's place (card widths)
constexpr float kCoverStep = 0.17f;   // spacing of the next ones (card widths)
constexpr float kCoverSide =
    0.88f; // side cards' height (share of the middle's)
constexpr float kCoverReach = 6.2f; // cards fade out this many places away

CardPose CoverPose(float d) {
  const CarouselState &C = g_car;
  const float ad = std::fabs(d);
  const float sign = d < 0 ? -1.0f : 1.0f;
  const float t = std::clamp(ad, 0.0f, 1.0f);
  const float e = t * t * (3 - 2 * t);
  // (Opening: the cards slide out a little while fading in.)
  const float off =
      C.cvW * (kCoverOffset * t + kCoverStep * std::max(ad - 1.0f, 0.0f)) *
      (0.4f + 0.6f * C.spread);
  const float reach =
      C.wrap ? std::min(kCoverReach, CarCount() / 2.0f) : kCoverReach;
  CardPose p;
  p.cx = C.size.cx / 2.0f + sign * off;
  p.w = C.cvW;
  p.h = C.cvH * (1.0f - (1.0f - kCoverSide) * e);
  p.cy = C.cvCy + (C.cvH - p.h) / 2; // (all stand on the same floor)
  p.angle = 0.0f;
  p.closeness = std::clamp(1.0f - ad, 0.0f, 1.0f);
  p.alpha = std::clamp((reach - ad) / 1.8f, 0.0f, 1.0f);
  p.skew = 0.0f;
  p.yaw = -sign * kCoverYaw * e; // (the outer edge comes toward you)
  return p;
}

// The pose now: the strip, the fan, or in between while changing style.
CardPose CarPoseNoCover(float d) {
  const float m = (float)g_car.styleMix;
  if (m <= 0.001f) {
    return BasePose(d);
  }
  const CardPose f = FanPose(d, g_car.spread);
  if (m >= 0.999f) {
    return f;
  }
  const CardPose s = BasePose(d);
  auto mix = [m](float a, float b) { return a + (b - a) * m; };
  return {mix(s.cx, f.cx),       mix(s.cy, f.cy),
          mix(s.w, f.w),         mix(s.h, f.h),
          mix(s.angle, f.angle), mix(s.closeness, f.closeness),
          mix(s.alpha, f.alpha), mix(s.skew, f.skew)};
}

// Deck: the middle card on top, the others stacked behind it on both sides,
// each smaller, a little tilted and darker; a sliver of each one shows.
constexpr float kDeckShrink = 0.14f; // size lost per place
constexpr float kDeckPeek = 0.18f; // how much of each card shows (card widths)
constexpr float kDeckTilt = 3.0f;  // degrees per place (up to 2 places)
constexpr float kDeckReach = 5.2f; // cards fade out this many places away

CardPose DeckPose(float d) {
  const CarouselState &C = g_car;
  const float ad = std::fabs(d);
  const float sign = d < 0 ? -1.0f : 1.0f;
  const float s = std::max(0.45f, 1.0f - kDeckShrink * ad);
  // Each card's outer edge sits `kDeckPeek` further out than the one in front
  // of it. (Opening: the stack spreads out from under the middle card.)
  const float off =
      C.dkW * (0.5f + kDeckPeek * ad - 0.5f * s) * (0.3f + 0.7f * C.spread);
  const float reach =
      C.wrap ? std::min(kDeckReach, CarCount() / 2.0f) : kDeckReach;
  CardPose p;
  p.cx = C.size.cx / 2.0f + sign * off;
  p.w = C.dkW * s;
  p.h = C.dkH * s;
  p.cy = C.dkCy - C.dkH * 0.035f * std::min(ad, 3.0f);
  p.angle = sign * kDeckTilt * std::min(ad, 2.0f);
  p.closeness = std::clamp(1.0f - ad, 0.0f, 1.0f);
  p.alpha = std::clamp((reach - ad) / 1.6f, 0.0f, 1.0f);
  return p;
}

// The pose now, with the deck blended in while changing to / from it.
CardPose CarPoseWithDeck(float d) {
  const CardPose s = CarPoseNoCover(d);
  const float c = (float)g_car.dkMix;
  if (c <= 0.001f) {
    return s;
  }
  const CardPose v = DeckPose(d);
  if (c >= 0.999f) {
    return v;
  }
  auto mix = [c](float a, float b) { return a + (b - a) * c; };
  CardPose r;
  r.cx = mix(s.cx, v.cx);
  r.cy = mix(s.cy, v.cy);
  r.w = mix(s.w, v.w);
  r.h = mix(s.h, v.h);
  r.angle = mix(s.angle, v.angle);
  r.closeness = mix(s.closeness, v.closeness);
  r.alpha = mix(s.alpha, v.alpha);
  r.skew = mix(s.skew, v.skew);
  r.yaw = mix(s.yaw, v.yaw);
  return r;
}

// The pose now, with Coverflow blended in while changing to / from it.
CardPose CarPoseNoFlow(float d) {
  const CardPose s = CarPoseWithDeck(d);
  const float c = (float)g_car.cfMix;
  if (c <= 0.001f) {
    return s;
  }
  const CardPose v = CoverPose(d);
  if (c >= 0.999f) {
    return v;
  }
  auto mix = [c](float a, float b) { return a + (b - a) * c; };
  CardPose r;
  r.cx = mix(s.cx, v.cx);
  r.cy = mix(s.cy, v.cy);
  r.w = mix(s.w, v.w);
  r.h = mix(s.h, v.h);
  r.angle = mix(s.angle, v.angle);
  r.closeness = mix(s.closeness, v.closeness);
  r.alpha = mix(s.alpha, v.alpha);
  r.skew = mix(s.skew, v.skew);
  r.yaw = mix(s.yaw, v.yaw);
  return r;
}

// Flow: overlapping cards along a smooth S-curve. The left side rises, the
// right side dips, each card leans along the curve; the middle one is big,
// straight and on top.
constexpr float kFlowReach = 5.6f; // cards fade out this many places away
constexpr float kFlowSwing =
    0.20f; // height of the curve (share of the card's height)
constexpr float kFlowTilt = 8.0f; // degrees of lean at the far ends
constexpr float kFlowMin =
    0.64f; // size of the side cards (share of the middle's)

CardPose FlowPose(float d) {
  const CarouselState &C = g_car;
  const float ad = std::fabs(d);
  const float sign = d < 0 ? -1.0f : 1.0f;
  const float t = std::clamp(1.0f - ad, 0.0f, 1.0f);
  const float e = t * t * (3 - 2 * t); // smooth peak at the middle
  const float beyond = std::clamp(ad - 1.0f, 0.0f, 3.0f);
  const float s = (kFlowMin + (1.0f - kFlowMin) * e) * (1.0f - 0.04f * beyond);
  // (Opening: the ribbon spreads out from the middle while fading in.)
  const float open = 0.55f + 0.45f * C.spread;
  const float off =
      C.bigW *
      (0.52f * std::min(ad, 1.0f) + 0.34f * std::max(ad - 1.0f, 0.0f)) * open;
  const float curve = std::tanh(d * 0.9f);
  const float reach =
      C.wrap ? std::min(kFlowReach, CarCount() / 2.0f) : kFlowReach;
  CardPose p;
  p.w = C.bigW * s;
  p.h = C.bigH * s;
  p.cx = C.size.cx / 2.0f + sign * off;
  p.cy = C.centerY + curve * kFlowSwing * C.bigH * open;
  p.angle = curve * kFlowTilt * open;
  p.closeness = t;
  p.alpha = std::clamp((reach - ad) / 1.6f, 0.0f, 1.0f);
  p.skew = 0.0f;
  p.yaw = 0.0f;
  return p;
}

// The pose now: everything else, with Flow blended in while changing
// to / from it.
CardPose CarPoseNoLiquid(float d) {
  const CardPose s = CarPoseNoFlow(d);
  const float c = (float)g_car.flMix;
  if (c <= 0.001f) {
    return s;
  }
  const CardPose v = FlowPose(d);
  if (c >= 0.999f) {
    return v;
  }
  auto mix = [c](float a, float b) { return a + (b - a) * c; };
  CardPose r;
  r.cx = mix(s.cx, v.cx);
  r.cy = mix(s.cy, v.cy);
  r.w = mix(s.w, v.w);
  r.h = mix(s.h, v.h);
  r.angle = mix(s.angle, v.angle);
  r.closeness = mix(s.closeness, v.closeness);
  r.alpha = mix(s.alpha, v.alpha);
  r.skew = mix(s.skew, v.skew);
  r.yaw = mix(s.yaw, v.yaw);
  return r;
}

// Liquid: slanted accordion. The middle card is widescreen, the others are
// narrow slivers that get shorter away from the middle and sag a little.
constexpr float kLqSkew = 0.404f; // lean (tan 22 deg)
constexpr float kLqReach = 4.4f;  // cards fade out this many places away
constexpr float kLqBend =
    0.34f; // single C-curve, max (share of the middle card's height)
constexpr float kLqVelMax =
    14.0f; // scroll speed (places / s) is clamped to this
constexpr float kLqSplit =
    16.0f; // RGB offset at full speed, px (before the curve / lens factors)
constexpr float kLqVelRef =
    10.0f; // speed (places / s) where the split reaches full strength
constexpr float kLqPinch =
    0.30f; // barrel pinch of the top / bottom edges (0 = off)
constexpr float kLqBorderVel =
    9.0f; // speed (places / s) where the border is fully faded
constexpr float kLqActiveK = 0.42f; // middle card width (share of the monitor)
constexpr float kLqSliceK = 0.066f; // side card width (share of the monitor)

CardPose LiquidPose(float d) {
  const CarouselState &C = g_car;
  const float ad = std::fabs(d);
  const float sign = d < 0 ? -1.0f : 1.0f;
  const float close = std::clamp(1.0f - ad, 0.0f, 1.0f);
  const float e = close * close * (3 - 2 * close);
  const float midW = C.lqW;
  const float midH = C.lqH;
  const float sliceW = std::round(C.size.cx * kLqSliceK);
  const float gap = std::round(3 * C.scale);
  const float w = sliceW + (midW - sliceW) * close;
  const float shift = sign * (midW - sliceW) / 2 * std::min(ad, 1.0f);
  const float beyond = std::min(std::max(ad - 1.0f, 0.0f), 4.0f);
  const float sag = std::min(ad, 5.0f);
  const float reach = C.wrap ? std::min(kLqReach, CarCount() / 2.0f) : kLqReach;
  CardPose p;
  p.cx = C.size.cx / 2.0f + d * (sliceW + gap) + shift;
  p.w = w;
  p.h = midH * (0.80f + 0.20f * e) * (1.0f - 0.04f * beyond);
  p.cy = C.lqCy + midH * 0.0045f * sag * sag;
  p.angle = 0.0f;
  p.closeness = close;
  p.alpha = std::clamp((reach - ad) / 1.5f, 0.0f, 1.0f);
  p.skew = kLqSkew;
  p.yaw = 0.0f;
  return p;
}

// The pose now, with Liquid blended in while changing to / from it.
CardPose CarPose(float d) {
  const CardPose s = CarPoseNoLiquid(d);
  const float c = (float)g_car.lqMix;
  if (c <= 0.001f) {
    return s;
  }
  const CardPose v = LiquidPose(d);
  if (c >= 0.999f) {
    return v;
  }
  auto mix = [c](float a, float b) { return a + (b - a) * c; };
  CardPose r;
  r.cx = mix(s.cx, v.cx);
  r.cy = mix(s.cy, v.cy);
  r.w = mix(s.w, v.w);
  r.h = mix(s.h, v.h);
  r.angle = mix(s.angle, v.angle);
  r.closeness = mix(s.closeness, v.closeness);
  r.alpha = mix(s.alpha, v.alpha);
  r.skew = mix(s.skew, v.skew);
  r.yaw = mix(s.yaw, v.yaw);
  return r;
}

// Whether a point is on the (turned) card.
bool CarPoseHit(const CardPose &p, float x, float y) {
  const float rad = p.angle * kPi / 180;
  const float dx = x - p.cx;
  const float dy = y - p.cy;
  const float ly = -dx * std::sin(rad) + dy * std::cos(rad);
  const float lx = dx * std::cos(rad) + dy * std::sin(rad) + p.skew * ly;
  // (A turned card is narrower on the screen.)
  return std::fabs(lx) <= p.w / 2 * std::max(0.2f, std::cos(p.yaw)) &&
         std::fabs(ly) <= p.h / 2;
}

DWORD WINAPI ThumbnailThreadProc(LPVOID parameter) {
  try {
    std::unique_ptr<ThumbJob> job((ThumbJob *)parameter);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    for (const auto &[index, path] : job->items) {
      if (g_unloading || job->generation != g_carouselGeneration) {
        break;
      }
      HBITMAP bitmap = nullptr;
      ComPtr<IShellItemImageFactory> images;
      if (SUCCEEDED(SHCreateItemFromParsingName(
              path.c_str(), nullptr, IID_PPV_ARGS(images.GetAddressOf())))) {
        if (FAILED(images->GetImage(job->size,
                                    SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY,
                                    &bitmap))) {
          bitmap = nullptr;
        }
      }
      if (!bitmap && IsLiveExtension(path)) {
        const std::wstring framePath = EnsureLiveFirstFrameFile(path);
        if (!framePath.empty()) {
          bitmap = LoadThumbHBitmapFromImageFile(framePath, job->size);
        }
      }
      auto *result = new ThumbResult{job->generation, index, bitmap};
      if (!PostMessage(job->hwnd, WM_APP_THUMB, 0, (LPARAM)result)) {
        if (bitmap) {
          DeleteObject(bitmap);
        }
        delete result;
        break;
      }
      if (job->slow) {
        if (g_stop && WaitForSingleObject(g_stop, 12) == WAIT_OBJECT_0) {
          break;
        }
        if (!g_stop) {
          Sleep(12); // spread the pictures out so frames keep flowing
        }
      }
    }
    if (SUCCEEDED(com)) {
      CoUninitialize();
    }
  } catch (...) {
  }
  return 0;
}

// ---------------------------------------------------------------------------
// The hexagon style: setup, scrolling and picture loading (drawing and mouse
// are further down).
// ---------------------------------------------------------------------------

constexpr float kHexSizeK = 0.18f; // hexagon HEIGHT / the monitor's height
constexpr float kHexDim = 0.28f; // how dark the unselected ones are (0 = none)
constexpr float kHexPop = 0.10f; // how much the selected one grows
constexpr float kHexBackdrop = 0.42f; // how much the desktop is dimmed
constexpr float kHexActiveCols =
    2.3f; // full-size zone: +- this many columns (~5 columns)

// Vertical reserve below the gallery adjusted for whichever overlay pills are
// enabled.
float CarBottomReserve(float bothOn, float oneOn, float noneOn = 0.0f) {
  if (g_cfg.showLabel && g_cfg.showHint)
    return bothOn;
  if (g_cfg.showLabel || g_cfg.showHint)
    return oneOn;
  return noneOn;
}

// Sizes of the honeycomb for this monitor, and the hexagon's shape.
void HexSetup() {
  CarouselState &C = g_car;
  const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
  const float gap = std::round(8 * C.scale);
  C.hexPerCol = 3;
  C.hexH = std::round(monitorH * kHexSizeK);
  C.hexR = C.hexH / 1.7320508f; // circumradius (flat-top: height = sqrt(3) R)
  C.hexW = 2 * C.hexR;
  C.hexPitchY = C.hexH + gap;
  // (Keeps the gap the same between neighbours in the next column too.)
  C.hexPitchX = 0.75f * C.hexW + gap * 0.8660254f;
  C.hexCols = std::max(1, (CarCount() + C.hexPerCol - 1) / C.hexPerCol);
  // 3 hexagons + the half-pitch stagger = 3.5 rows tall.
  const float gridH = C.hexH + 2.5f * C.hexPitchY;
  C.hexTop = std::round(20 * C.scale);
  C.hexLabelY = C.hexTop + gridH + std::round(14 * C.scale);
  C.hexBandH =
      std::ceil(C.hexTop + gridH +
                std::round(CarBottomReserve(100.0f, 54.0f, 20.0f) * C.scale));
  C.hexAmt.assign(CarCount(), 0.0f);
  C.hexShow.assign(CarCount(), 0.0f);

  // One flat-top hexagon around (0, 0); every card moves and scales it.
  C.hexGeom.Reset();
  ComPtr<ID2D1GeometrySink> sink;
  if (SUCCEEDED(C.d2d->CreatePathGeometry(C.hexGeom.GetAddressOf())) &&
      SUCCEEDED(C.hexGeom->Open(sink.GetAddressOf()))) {
    const float r = C.hexR;
    const float hh = C.hexH / 2;
    sink->BeginFigure(D2D1::Point2F(r, 0), D2D1_FIGURE_BEGIN_FILLED);
    const D2D1_POINT_2F pts[5] = {
        {r / 2, hh}, {-r / 2, hh}, {-r, 0}, {-r / 2, -hh}, {r / 2, -hh}};
    sink->AddLines(pts, 5);
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
  }
}

// A picture cut to the hexagon once (soft edge): the grid then only draws
// ready bitmaps, which is much lighter than clipping every hexagon with a
// layer on every frame.
ComPtr<ID2D1Bitmap> HexBake(ID2D1RenderTarget *target, IWICImagingFactory *wic,
                            IWICBitmapSource *source) {
  const CarouselState &C = g_car;
  const UINT W = (UINT)std::lround(C.hexW);
  const UINT H = (UINT)std::lround(C.hexH);
  UINT sw = 0, sh = 0;
  if (!target || !wic || !source || W < 4 || H < 4 ||
      FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
    return nullptr;
  }
  // Cut to fill the hexagon's box.
  const double k = std::max((double)W / sw, (double)H / sh);
  const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
  const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
  const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2), (INT)W,
                     (INT)H};
  ComPtr<IWICBitmapScaler> scaler;
  ComPtr<IWICBitmapClipper> clipper;
  if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
      FAILED(scaler->Initialize(source, coverW, coverH,
                                WICBitmapInterpolationModeFant)) ||
      FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
      FAILED(clipper->Initialize(scaler.Get(), &crop))) {
    return nullptr;
  }
  std::vector<uint32_t> px((size_t)W * H);
  if (FAILED(clipper->CopyPixels(nullptr, W * 4, (UINT)(px.size() * 4),
                                 (BYTE *)px.data()))) {
    return nullptr;
  }
  // The hexagon's soft mask (flat top): distance to its nearest edge.
  const float R = W / 2.0f;  // circumradius
  const float hh = H / 2.0f; // half height
  for (UINT y = 0; y < H; y++) {
    for (UINT x = 0; x < W; x++) {
      const float dx = std::fabs(x + 0.5f - R);
      const float dy = std::fabs(y + 0.5f - hh);
      const float d = std::min(hh - dy, (1.7320508f * (R - dx) - dy) / 2.0f);
      const float cover = std::clamp(d + 0.5f, 0.0f, 1.0f);
      if (cover >= 1.0f) {
        continue;
      }
      uint32_t &p = px[(size_t)y * W + x];
      auto scaleChannel = [&](int shift) {
        return (uint32_t)std::lround(((p >> shift) & 255) * cover) << shift;
      };
      p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
          scaleChannel(0);
    }
  }
  ComPtr<ID2D1Bitmap> bitmap;
  target->CreateBitmap(
      D2D1::SizeU(W, H), px.data(), W * 4,
      D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                               D2D1_ALPHA_MODE_PREMULTIPLIED),
                             96.0f, 96.0f),
      bitmap.GetAddressOf());
  return bitmap;
}

// Puts the selected picture's column in the middle (smoothly; `center`: at
// once, for when the grid opens).
void HexReveal(bool center) {
  CarouselState &C = g_car;
  const int colIdx = C.target / std::max(1, C.hexPerCol);
  const double col = (double)colIdx;
  C.hexScrollTarget = std::clamp(col, 0.0, (double)std::max(0, C.hexCols - 1));
  if (center) {
    C.hexScroll = C.hexScrollTarget;
  }
}

// The pictures of the columns around the middle, nearest first, are read on
// a thread; the far ones are let go.
void HexRequest() {
  CarouselState &C = g_car;
  const int n = CarCount();
  const int span = (int)std::ceil(C.size.cx / 2.0f / C.hexPitchX) + 2;
  const int midCol = (int)std::lround(C.hexScrollTarget);
  const int first = std::max(0, (midCol - span) * C.hexPerCol);
  const int last = std::min(n - 1, (midCol + span + 1) * C.hexPerCol - 1);
  std::vector<int> want;
  for (int i = first; i <= last; i++) {
    want.push_back(i);
  }
  const int midIndex = midCol * C.hexPerCol + 1;
  std::sort(want.begin(), want.end(), [&](int a, int b) {
    return std::abs(a - midIndex) < std::abs(b - midIndex);
  });
  const SIZE hexThumb{(LONG)std::ceil(C.hexW * 1.25f),
                      (LONG)std::ceil(C.hexH * 1.25f)};
  auto *job = new ThumbJob{C.hwnd, {}, hexThumb, C.generation, true};
  for (int i : want) {
    if (C.items[i].state == 0) {
      C.items[i].state = 1;
      job->items.push_back({i, C.paths[i]});
    }
  }
  for (int i = 0; i < n; i++) {
    if (C.items[i].state == 2 &&
        (i < first - 3 * C.hexPerCol || i > last + 3 * C.hexPerCol)) {
      C.items[i].bitmap.Reset();
      C.items[i].hexBmp.Reset();
      C.items[i].state = 0;
    }
  }
  if (job->items.empty()) {
    delete job;
    return;
  }
  if (!g_trackedThreads.Spawn(ThumbnailThreadProc, job)) {
    for (const auto &item : job->items) {
      C.items[item.first].state = 0;
    }
    delete job;
  }
}

// ---------------------------------------------------------------------------
// The spiral style
// ---------------------------------------------------------------------------

constexpr int kSpiralN = 8;
constexpr float kSpiralStep = 1.2566f;  // turn per place along an arm (72 deg)
constexpr float kSpiralTheta0 = -0.35f; // where the first place points
constexpr float kSpiralReach = 7.0f;    // places from the middle that show
// Distance from the middle and diameter (units of the spiral's size) at
// 0, 1, 2 ... 7 places from the selected picture. Tune the look here.
constexpr float kSpiralR[kSpiralN] = {0.0f,  0.31f,  0.335f, 0.37f,
                                      0.39f, 0.405f, 0.415f, 0.42f};
constexpr float kSpiralD[kSpiralN] = {0.36f,  0.20f,  0.145f, 0.11f,
                                      0.085f, 0.065f, 0.05f,  0.04f};

struct SpiralSpot {
  float x, y, d, alpha, close;
};

// Smooth (Catmull-Rom) value of a table at a fractional place. `ext` is how
// the table continues below 0: +1 mirrored (sizes), -1 flipped (distances).
float SpiralTable(const float *t, float a, float ext) {
  a = std::clamp(a, 0.0f, (float)(kSpiralN - 1) - 0.001f);
  const int i = (int)a;
  const float f = a - (float)i;
  const float p0 = i > 0 ? t[i - 1] : ext * t[1];
  const float p1 = t[i];
  const float p2 = t[i + 1];
  const float p3 = i + 2 < kSpiralN ? t[i + 2] : t[kSpiralN - 1];
  return 0.5f *
         (2 * p1 + (p2 - p0) * f + (2 * p0 - 5 * p1 + 4 * p2 - p3) * f * f +
          (3 * p1 - p0 - 3 * p2 + p3) * f * f * f);
}

bool SpiralValid(int v) { return g_car.spWrap || (v >= 0 && v < CarCount()); }

int SpiralIndex(int v) {
  const int n = CarCount();
  return g_car.spWrap ? ((v % n) + n) % n : v;
}

// Where the picture `u` places from the selected one goes (u is fractional
// while it glides). Pictures after the selected one are on one arm, the ones
// before it on the other (the same arm turned half way round), so a picture
// passes straight through the middle when it changes arm. `spClock` drives
// the bloom of the opening: nearer pictures come first.
SpiralSpot SpiralPlace(float u) {
  const CarouselState &C = g_car;
  const float a = std::fabs(u);
  const float side = u < 0 ? -1.0f : 1.0f;
  const float q =
      std::clamp(((float)C.spClock - 0.045f * a) / 0.6f, 0.0f, 1.0f);
  const float e = 1.0f - (1.0f - q) * (1.0f - q) * (1.0f - q);
  const float theta = kSpiralTheta0 + a * kSpiralStep - (1.0f - e) * 1.5f;
  const float r = SpiralTable(kSpiralR, a, -1.0f) * (0.2f + 0.8f * e);
  const float d = SpiralTable(kSpiralD, a, 1.0f) * (0.5f + 0.5f * e);
  SpiralSpot s;
  s.x = C.spCx + side * r * std::cos(theta) * C.spEx * C.spU;
  s.y = C.spCy + side * r * std::sin(theta) * C.spU;
  s.d = d * C.spU;
  s.alpha = std::clamp((kSpiralReach - a) / 2.5f, 0.0f, 1.0f) * e;
  const float c = std::clamp(1.0f - a, 0.0f, 1.0f);
  s.close = c * c * (3 - 2 * c);
  return s;
}

// Sizes for this monitor. The window is as tall as the monitor and a bit
// narrower than it (cheaper to draw); the dimmed desktop is behind it.
void SpiralSetup() {
  CarouselState &C = g_car;
  const float monitorW = (float)(C.monitor.right - C.monitor.left);
  const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
  C.spU = std::round(monitorH * 0.92f);
  C.spEx = std::min(1.55f, 0.9f * monitorW / monitorH);
  C.spBig = std::round(kSpiralD[0] * C.spU);
  const float width = std::min(monitorW, std::round(monitorH * 1.5f));
  C.spSize = {(LONG)width, (LONG)monitorH};
  C.spPosition = {C.monitor.left + (LONG)((monitorW - width) / 2),
                  C.monitor.top};
  C.spCx = width / 2;
  const float spCenterFrac = CarBottomReserve(0.455f, 0.480f, 0.500f);
  C.spCy = std::round(monitorH * spCenterFrac);
  C.spLabelY = std::round(
      monitorH * (g_cfg.showLabel && g_cfg.showHint ? 0.885f : 0.915f));
  C.spWrap = CarCount() >= 17;
  const float box = C.spBig * 1.25f;
  C.spThumb = {(LONG)std::ceil(box * monitorW / monitorH),
               (LONG)std::ceil(box)};
}

// A picture cut to a circle of diameter D once (soft edge), like HexBake.
ComPtr<ID2D1Bitmap> SpiralBake(ID2D1RenderTarget *target,
                               IWICImagingFactory *wic,
                               IWICBitmapSource *source, UINT D) {
  UINT sw = 0, sh = 0;
  if (!target || !wic || !source || D < 8 ||
      FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
    return nullptr;
  }
  const double k = std::max((double)D / sw, (double)D / sh);
  const UINT coverW = std::max<UINT>(D, (UINT)std::ceil(sw * k));
  const UINT coverH = std::max<UINT>(D, (UINT)std::ceil(sh * k));
  const WICRect crop{(INT)((coverW - D) / 2), (INT)((coverH - D) / 2), (INT)D,
                     (INT)D};
  ComPtr<IWICBitmapScaler> scaler;
  ComPtr<IWICBitmapClipper> clipper;
  if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
      FAILED(scaler->Initialize(source, coverW, coverH,
                                WICBitmapInterpolationModeFant)) ||
      FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
      FAILED(clipper->Initialize(scaler.Get(), &crop))) {
    return nullptr;
  }
  std::vector<uint32_t> px((size_t)D * D);
  if (FAILED(clipper->CopyPixels(nullptr, D * 4, (UINT)(px.size() * 4),
                                 (BYTE *)px.data()))) {
    return nullptr;
  }
  const float R = D / 2.0f;
  const float inner = (R - 1.0f) * (R - 1.0f);
  for (UINT y = 0; y < D; y++) {
    for (UINT x = 0; x < D; x++) {
      const float dx = x + 0.5f - R;
      const float dy = y + 0.5f - R;
      const float d2 = dx * dx + dy * dy;
      if (d2 <= inner) {
        continue; // (well inside: untouched)
      }
      uint32_t &p = px[(size_t)y * D + x];
      const float cover = std::clamp(R - std::sqrt(d2) + 0.5f, 0.0f, 1.0f);
      if (cover <= 0.0f) {
        p = 0;
        continue;
      }
      auto scaleChannel = [&](int shift) {
        return (uint32_t)std::lround(((p >> shift) & 255) * cover) << shift;
      };
      p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
          scaleChannel(0);
    }
  }
  ComPtr<ID2D1Bitmap> bitmap;
  target->CreateBitmap(
      D2D1::SizeU(D, D), px.data(), D * 4,
      D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                               D2D1_ALPHA_MODE_PREMULTIPLIED),
                             96.0f, 96.0f),
      bitmap.GetAddressOf());
  return bitmap;
}

// The pictures around the selected one (nearest first) are read on a thread;
// the far ones are let go.
void SpiralRequest() {
  CarouselState &C = g_car;
  const int n = CarCount();
  const int center = CarIndex(C.target);
  auto *job = new ThumbJob{C.hwnd, {}, C.spThumb, C.generation, true};
  for (int k = 0; k <= 8; k++) {
    for (int sign : {1, -1}) {
      if (k == 0 && sign == -1) {
        continue;
      }
      const int v = C.target + sign * k;
      if (!SpiralValid(v)) {
        continue;
      }
      const int i = SpiralIndex(v);
      if (C.items[i].state == 0) {
        C.items[i].state = 1;
        job->items.push_back({i, C.paths[i]});
      }
    }
  }
  for (int i = 0; i < n; i++) {
    int distance = std::abs(i - center);
    if (C.spWrap) {
      distance = std::min(distance, n - distance);
    }
    if (C.items[i].state == 2 && distance > 16) {
      C.items[i].spBmp.Reset();
      C.items[i].spMip.Reset();
      C.items[i].state = 0;
    }
  }
  if (job->items.empty()) {
    delete job;
    return;
  }
  if (!g_trackedThreads.Spawn(ThumbnailThreadProc, job)) {
    for (const auto &item : job->items) {
      C.items[item.first].state = 0;
    }
    delete job;
  }
}
// ---------------------------------------------------------------------------
// Fisheye grid + depth tunnel: sizes, baking, picture requests
// ---------------------------------------------------------------------------

void CarRequest();
void CarKick();

constexpr float kFishPeak = 1.38f;  // size of the tile at the focus
constexpr float kFishRadius = 1.7f; // reach of the swelling, in tiles
constexpr float kFishRows = 6.0f;   // rows that fit in view, unmagnified
constexpr float kFishAspect = 1.6f; // tile width / height

constexpr float kTunK = 0.55f;     // perspective: scale = 1 / (1 + k * depth)
constexpr float kTunSpan = 1.3f;   // a frame's length along the wall (places)
constexpr float kTunReach = 10.0f; // frames ahead that show

float FishGauss(float d) {
  const float sigma = kFishRadius * 0.5f;
  return std::exp(-d * d / (2 * sigma * sigma));
}

// A picture cut to a rounded rectangle of W x H (soft edge), baked once.
ComPtr<ID2D1Bitmap> RoundBake(ID2D1RenderTarget *target,
                              IWICImagingFactory *wic, IWICBitmapSource *source,
                              UINT W, UINT H, float radius) {
  UINT sw = 0, sh = 0;
  if (!target || !wic || !source || W < 4 || H < 4 ||
      FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
    return nullptr;
  }
  const double k = std::max((double)W / sw, (double)H / sh);
  const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
  const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
  const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2), (INT)W,
                     (INT)H};
  ComPtr<IWICBitmapScaler> scaler;
  ComPtr<IWICBitmapClipper> clipper;
  if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
      FAILED(scaler->Initialize(source, coverW, coverH,
                                WICBitmapInterpolationModeFant)) ||
      FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
      FAILED(clipper->Initialize(scaler.Get(), &crop))) {
    return nullptr;
  }
  std::vector<uint32_t> px((size_t)W * H);
  if (FAILED(clipper->CopyPixels(nullptr, W * 4, (UINT)(px.size() * 4),
                                 (BYTE *)px.data()))) {
    return nullptr;
  }
  const float hw = W / 2.0f, hh = H / 2.0f;
  radius = std::min(radius, std::min(hw, hh));
  for (UINT y = 0; y < H; y++) {
    for (UINT x = 0; x < W; x++) {
      const float qx = std::fabs(x + 0.5f - hw) - (hw - radius);
      const float qy = std::fabs(y + 0.5f - hh) - (hh - radius);
      if (qx <= 0.0f && qy <= 0.0f) {
        continue;
      }
      const float dist = std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f)) +
                         std::min(std::max(qx, qy), 0.0f) - radius;
      const float cover = std::clamp(0.5f - dist, 0.0f, 1.0f);
      if (cover >= 1.0f) {
        continue;
      }
      uint32_t &p = px[(size_t)y * W + x];
      auto scaleChannel = [&](int shift) {
        return (uint32_t)std::lround(((p >> shift) & 255) * cover) << shift;
      };
      p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
          scaleChannel(0);
    }
  }
  ComPtr<ID2D1Bitmap> bitmap;
  target->CreateBitmap(
      D2D1::SizeU(W, H), px.data(), W * 4,
      D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                               D2D1_ALPHA_MODE_PREMULTIPLIED),
                             96.0f, 96.0f),
      bitmap.GetAddressOf());
  return bitmap;
}

void FishSetup() {
  CarouselState &C = g_car;
  const float monitorW = (float)(C.monitor.right - C.monitor.left);
  const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
  const float s = C.scale;
  const float height = std::round(monitorH * 0.92f);
  C.fxSize = {(LONG)monitorW, (LONG)height};
  C.fxPosition = {C.monitor.left,
                  C.monitor.top + (LONG)((monitorH - height) / 2)};
  C.fishGap = std::round(10 * s);
  const float labelH = std::round(CarBottomReserve(92.0f, 52.0f, 0.0f) * s);
  const float area = height - labelH - std::round(24 * s);
  const float sigma = kFishRadius * 0.5f;
  const float extra = (kFishPeak - 1.0f) * sigma * 2.5066f; // extra tiles
  C.fishTH = std::floor((area - 4 * C.fishGap) / kFishRows);
  C.fishTW = std::floor(C.fishTH * kFishAspect);
  const int cols = (int)std::floor(
      (monitorW - 2 * std::round(24 * s) + C.fishGap) / (C.fishTW + C.fishGap) -
      extra);
  C.fishCols = std::clamp(cols, 2, 12);
  C.fishRows = std::max(1, (CarCount() + C.fishCols - 1) / C.fishCols);
  C.fishViewY = std::round(12 * s + area * 0.5f);
  C.fishLabelY = height - labelH;
  C.fishBake = {(LONG)std::ceil(C.fishTW * kFishPeak),
                (LONG)std::ceil(C.fishTH * kFishPeak)};
  C.fishThumb = C.fishBake;
  C.fishShow.assign(CarCount(), 0.0f);
  C.fishX.assign(C.fishCols, 0.0f);
  C.fishW.assign(C.fishCols, 0.0f);
  C.fishY.assign(C.fishRows, 0.0f);
  C.fishH.assign(C.fishRows, 0.0f);
}

// Cell sizes and places for the current focus and scroll. A column's width
// follows its nearest tile to the focus row, a row's height its nearest to
// the focus column, so tiles (centered in their cells) never overlap.
void FishLayout() {
  CarouselState &C = g_car;
  const int cols = C.fishCols, rows = C.fishRows;
  if ((int)C.fishX.size() != cols || (int)C.fishY.size() != rows) {
    return;
  }
  const double fc = C.fishFc, fr = C.fishFr;
  const float cMin = (float)std::fabs(
      fc - std::clamp(std::round(fc), 0.0, (double)(cols - 1)));
  const float rMin = (float)std::fabs(
      fr - std::clamp(std::round(fr), 0.0, (double)(rows - 1)));
  const float peak = kFishPeak - 1.0f;
  float totalW = 0;
  for (int c = 0; c < cols; c++) {
    C.fishW[c] =
        C.fishTW * (1.0f + peak * FishGauss((float)(c - fc)) * FishGauss(rMin));
    totalW += C.fishW[c] + C.fishGap;
  }
  totalW -= C.fishGap;
  float x = (C.fxSize.cx - totalW) / 2;
  for (int c = 0; c < cols; c++) {
    C.fishX[c] = x;
    x += C.fishW[c] + C.fishGap;
  }
  float y = 0;
  for (int r = 0; r < rows; r++) {
    C.fishH[r] =
        C.fishTH * (1.0f + peak * FishGauss((float)(r - fr)) * FishGauss(cMin));
    C.fishY[r] = y;
    y += C.fishH[r] + C.fishGap;
  }
  const double sc = std::clamp(C.fishScroll, 0.0, (double)(rows - 1));
  const int r0 = (int)std::floor(sc);
  const int r1 = std::min(rows - 1, r0 + 1);
  const float t = (float)(sc - r0);
  const float c0 = C.fishY[r0] + C.fishH[r0] / 2;
  const float c1 = C.fishY[r1] + C.fishH[r1] / 2;
  const float anchor = c0 + (c1 - c0) * t;
  for (int r = 0; r < rows; r++) {
    C.fishY[r] += C.fishViewY - anchor;
  }
}

// The picture whose cell is under a point (or -1).
int FishAt(float x, float y) {
  const CarouselState &C = g_car;
  if ((int)C.fishX.size() != C.fishCols || (int)C.fishY.size() != C.fishRows) {
    return -1;
  }
  const float half = C.fishGap / 2;
  int c = -1, r = -1;
  for (int i = 0; i < C.fishCols; i++) {
    if (x >= C.fishX[i] - half && x < C.fishX[i] + C.fishW[i] + half) {
      c = i;
      break;
    }
  }
  for (int i = 0; i < C.fishRows; i++) {
    if (y >= C.fishY[i] - half && y < C.fishY[i] + C.fishH[i] + half) {
      r = i;
      break;
    }
  }
  if (c < 0 || r < 0) {
    return -1;
  }
  const int index = r * C.fishCols + c;
  return index < CarCount() ? index : -1;
}

// Where the swelling wants to be: under the mouse (read from the last
// layout), or on the selected tile when the keyboard is used.
void FishFocusGoal(double *gc, double *gr) {
  const CarouselState &C = g_car;
  const int cols = C.fishCols, rows = C.fishRows;
  const int rowIdx = C.target / cols;
  *gc = C.target % cols;
  *gr = (double)rowIdx;
  if (!C.fishMouse || C.fishMouseAt.x < 0 || (int)C.fishX.size() != cols ||
      (int)C.fishY.size() != rows) {
    return;
  }
  const float mx = (float)C.fishMouseAt.x, my = (float)C.fishMouseAt.y;
  const float half = C.fishGap / 2;
  double fc = mx < C.fishX[0] ? 0.0 : (double)(cols - 1);
  for (int c = 0; c < cols; c++) {
    if (mx >= C.fishX[c] - half && mx < C.fishX[c] + C.fishW[c] + half) {
      fc = c + (mx - (C.fishX[c] + C.fishW[c] / 2)) / (C.fishW[c] + C.fishGap);
      break;
    }
  }
  double fr = my < C.fishY[0] ? 0.0 : (double)(rows - 1);
  for (int r = 0; r < rows; r++) {
    if (my >= C.fishY[r] - half && my < C.fishY[r] + C.fishH[r] + half) {
      fr = r + (my - (C.fishY[r] + C.fishH[r] / 2)) / (C.fishH[r] + C.fishGap);
      break;
    }
  }
  // Snap to whole tiles: the swelling glides from tile to tile (the spring
  // smooths it) instead of wobbling with every pixel of the mouse.
  double snapC = std::clamp(std::round(fc), 0.0, (double)(cols - 1));
  const double snapR = std::clamp(std::round(fr), 0.0, (double)(rows - 1));
  if ((int)snapR * cols + (int)snapC >= CarCount()) {
    snapC = (double)((CarCount() - 1) % cols); // (the last row may be short)
  }
  *gc = snapC;
  *gr = snapR;
}

void FishSelect(int index, bool reveal) {
  CarouselState &C = g_car;
  index = std::clamp(index, 0, CarCount() - 1);
  C.target = index;
  C.scroll = index;
  if (reveal) {
    C.fishScrollTarget = std::clamp(index / C.fishCols, 0, C.fishRows - 1);
  }
  CarRequest();
  CarKick();
}

// The pictures of the rows around the middle, nearest first, are read on a
// thread; the far ones are let go.
void FishRequest() {
  CarouselState &C = g_car;
  const int n = CarCount();
  const int midRow = (int)std::lround(C.fishScrollTarget);
  const int first = std::max(0, (midRow - 5) * C.fishCols);
  const int last = std::min(n - 1, (midRow + 6) * C.fishCols - 1);
  std::vector<int> want;
  for (int i = first; i <= last; i++) {
    want.push_back(i);
  }
  const int midIndex = midRow * C.fishCols + C.fishCols / 2;
  std::sort(want.begin(), want.end(), [&](int a, int b) {
    return std::abs(a - midIndex) < std::abs(b - midIndex);
  });
  auto *job = new ThumbJob{C.hwnd, {}, C.fishThumb, C.generation, true};
  for (int i : want) {
    if (C.items[i].state == 0) {
      C.items[i].state = 1;
      job->items.push_back({i, C.paths[i]});
    }
  }
  for (int i = 0; i < n; i++) {
    if (C.items[i].state == 2 &&
        (i < first - 3 * C.fishCols || i > last + 3 * C.fishCols)) {
      C.items[i].fishBmp.Reset();
      C.items[i].fishMip.Reset();
      C.items[i].state = 0;
    }
  }
  if (job->items.empty()) {
    delete job;
    return;
  }
  if (!g_trackedThreads.Spawn(ThumbnailThreadProc, job)) {
    for (const auto &item : job->items) {
      C.items[item.first].state = 0;
    }
    delete job;
  }
}

bool TunValid(int v) { return g_car.tunWrap || (v >= 0 && v < CarCount()); }

int TunIndex(int v) {
  const int n = CarCount();
  return g_car.tunWrap ? ((v % n) + n) % n : v;
}

void TunnelSetup() {
  CarouselState &C = g_car;
  const float monitorW = (float)(C.monitor.right - C.monitor.left);
  const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
  const float height = std::round(monitorH * 0.92f);
  C.fxSize = {(LONG)monitorW, (LONG)height};
  C.fxPosition = {C.monitor.left,
                  C.monitor.top + (LONG)((monitorH - height) / 2)};
  C.tunHeroH = std::round(std::min(height * 0.50f, monitorW * 0.44f / 1.6f));
  C.tunHeroW = std::round(C.tunHeroH * 1.6f);
  C.tunVx = monitorW * 0.5f;
  C.tunVy = std::round(height * CarBottomReserve(0.42f, 0.46f, 0.50f));
  C.tunWall = std::round(monitorW * 0.58f);
  C.tunFrameH = std::round(height * 0.40f);
  C.tunLift = std::round(height * 0.04f);
  C.tunWallHH = std::round(height * 0.62f);
  C.tunLabelY = C.tunVy + C.tunHeroH / 2 + std::round(18 * C.scale);
  C.tunWrap = CarCount() >= 17;
  C.tunBake = {(LONG)C.tunHeroW, (LONG)C.tunHeroH};
  C.tunThumb = {(LONG)std::ceil(C.tunHeroW * 1.1f),
                (LONG)std::ceil(C.tunHeroH * 1.1f)};
}

// The frame `v` as a quad: vertical left / right edges at xL / xR, the top
// edge at tL..tR and the bottom edge at bL..bR.
struct TunQuad {
  float xL = 0, xR = 0, tL = 0, bL = 0, tR = 0, bR = 0;
  float alpha = 1, dark = 0, hero = 0;
};

// The camera's fly-in at the opening (places, goes 6 -> 0).
float TunFly() {
  const float q = 1.0f - (float)std::clamp(g_car.tunClock / 0.9, 0.0, 1.0);
  return 6.0f * q * q * q;
}

// d: places from the camera (0 = the selected one, > 0 further on).
bool TunnelPose(int v, float d, TunQuad *q) {
  const CarouselState &C = g_car;
  if (d < -1.4f || d > kTunReach) {
    return false;
  }
  const float side = (((v % 2) + 2) % 2) ? 1.0f : -1.0f;
  const float half = kTunSpan * 0.5f;
  auto P = [](float z) { return 1.0f / (1.0f + kTunK * std::max(z, -1.5f)); };
  const float pn = P(d - half), pf = P(d + half);
  const float xn = C.tunVx + side * C.tunWall * pn;
  const float xf = C.tunVx + side * C.tunWall * pf;
  const float cn = C.tunVy - C.tunLift * pn, cf = C.tunVy - C.tunLift * pf;
  const float hn = C.tunFrameH * pn * 0.5f, hf = C.tunFrameH * pf * 0.5f;
  TunQuad w;
  if (side < 0) {
    w.xL = xn;
    w.xR = xf;
    w.tL = cn - hn;
    w.bL = cn + hn;
    w.tR = cf - hf;
    w.bR = cf + hf;
  } else {
    w.xL = xf;
    w.xR = xn;
    w.tL = cf - hf;
    w.bL = cf + hf;
    w.tR = cn - hn;
    w.bR = cn + hn;
  }
  // Near the camera it turns to face it (the selected one: straight-on).
  const float hw = C.tunHeroW * 0.5f, hh = C.tunHeroH * 0.5f;
  const float t = std::clamp(1.0f - std::fabs(d), 0.0f, 1.0f);
  const float k = t * t * (3 - 2 * t);
  auto mix = [k](float a, float b) { return a + (b - a) * k; };
  q->xL = mix(w.xL, C.tunVx - hw);
  q->xR = mix(w.xR, C.tunVx + hw);
  q->tL = mix(w.tL, C.tunVy - hh);
  q->bL = mix(w.bL, C.tunVy + hh);
  q->tR = mix(w.tR, C.tunVy - hh);
  q->bR = mix(w.bR, C.tunVy + hh);
  const float fog = std::clamp(d / kTunReach, 0.0f, 1.0f);
  q->hero = k;
  q->dark = 0.62f * std::pow(fog, 0.8f) * (1.0f - k);
  q->alpha = d < 0 ? std::clamp(1.0f + d, 0.0f, 1.0f)
                   : std::clamp((kTunReach - d) / 2.5f, 0.0f, 1.0f);
  return q->alpha > 0.01f;
}

// A point on frame `v` (`d` places from the camera), `u` of the way across it
// (0 = its left edge, 1 = its right edge), with true perspective: its x on
// the screen and the top / bottom edge there. Matches TunnelPose at both ends.
void TunnelEdge(int v, float d, float u, float hero, float *x, float *top,
                float *bottom) {
  const CarouselState &C = g_car;
  const float side = (((v % 2) + 2) % 2) ? 1.0f : -1.0f;
  const float half = kTunSpan * 0.5f;
  const float z =
      side < 0 ? (d - half) + u * kTunSpan : (d + half) - u * kTunSpan;
  const float P = 1.0f / (1.0f + kTunK * std::max(z, -1.5f));
  const float wx = C.tunVx + side * C.tunWall * P;
  const float cy = C.tunVy - C.tunLift * P;
  const float hh = C.tunFrameH * P * 0.5f;
  const float hw = C.tunHeroW * 0.5f, hhh = C.tunHeroH * 0.5f;
  const float hx = C.tunVx - hw + u * 2 * hw;
  *x = wx + (hx - wx) * hero;
  *top = (cy - hh) + ((C.tunVy - hhh) - (cy - hh)) * hero;
  *bottom = (cy + hh) + ((C.tunVy + hhh) - (cy + hh)) * hero;
}

// The frame under a point (the nearest to the camera): its place in the row.
bool TunnelHit(float x, float y, int *hit) {
  const CarouselState &C = g_car;
  const float fly = TunFly();
  const int base = (int)std::floor(C.tunScroll);
  float best = 1e9f;
  bool found = false;
  for (int v = base - 2; v <= base + (int)kTunReach + 2; v++) {
    if (!TunValid(v)) {
      continue;
    }
    const float dd = (float)(v - C.tunScroll);
    const float d = dd + (dd >= -0.001f ? fly : 0.0f);
    TunQuad q;
    if (!TunnelPose(v, d, &q) || q.alpha < 0.3f || x < q.xL || x > q.xR ||
        q.xR - q.xL < 1.0f) {
      continue;
    }
    const float u = (x - q.xL) / (q.xR - q.xL);
    const float top = q.tL + (q.tR - q.tL) * u;
    const float bottom = q.bL + (q.bR - q.bL) * u;
    if (y >= top && y <= bottom && std::fabs(d) < best) {
      best = std::fabs(d);
      *hit = v;
      found = true;
    }
  }
  return found;
}

// The frames ahead of the camera (and two behind) are read on a thread.
void TunnelRequest() {
  CarouselState &C = g_car;
  const int n = CarCount();
  const int center = CarIndex(C.target);
  auto *job = new ThumbJob{C.hwnd, {}, C.tunThumb, C.generation, true};
  for (int k = 0; k <= 12; k++) {
    for (int sign : {1, -1}) {
      if ((k == 0 && sign == -1) || (sign == -1 && k > 2)) {
        continue;
      }
      const int v = C.target + sign * k;
      if (!TunValid(v)) {
        continue;
      }
      const int i = TunIndex(v);
      if (C.items[i].state == 0) {
        C.items[i].state = 1;
        job->items.push_back({i, C.paths[i]});
      }
    }
  }
  for (int i = 0; i < n; i++) {
    int distance = std::abs(i - center);
    if (C.tunWrap) {
      distance = std::min(distance, n - distance);
    }
    if (C.items[i].state == 2 && distance > 20) {
      C.items[i].tunBmp.Reset();
      C.items[i].tunMip.Reset();
      C.items[i].state = 0;
    }
  }
  if (job->items.empty()) {
    delete job;
    return;
  }
  if (!g_trackedThreads.Spawn(ThumbnailThreadProc, job)) {
    for (const auto &item : job->items) {
      C.items[item.first].state = 0;
    }
    delete job;
  }
}
// the far ones are let go.
struct PrewarmRequest {
  SRWLOCK lock = SRWLOCK_INIT;
  std::wstring path;
  std::wstring lastScheduledPath;
  RECT monitor{};
  RECT lastScheduledMonitor{};
  std::vector<std::wstring> donePaths;
  std::atomic<unsigned> gen{0};
  std::atomic<bool> active{false};
};

PrewarmRequest g_prewarm;

DWORD WINAPI PrewarmSubjectThreadProc(LPVOID) {
  try {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    ComPtr<IWICImagingFactory> wic;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     IID_PPV_ARGS(wic.GetAddressOf()));

    for (;;) {
      const unsigned seenGen = g_prewarm.gen.load();
      // Debounce rapid arrow-key browsing (260 ms)
      for (int i = 0; i < 13 && !g_unloading && g_prewarm.gen.load() == seenGen;
           i++) {
        if (g_stop && WaitForSingleObject(g_stop, 20) == WAIT_OBJECT_0) {
          break;
        }
        if (!g_stop) {
          Sleep(20);
        }
      }
      if (g_unloading) {
        g_prewarm.active = false;
        break;
      }
      if (g_prewarm.gen.load() != seenGen)
        continue;

      std::wstring path;
      RECT mon{};
      {
        SrwSharedGuard guard(&g_prewarm.lock);
        path = g_prewarm.path;
        mon = g_prewarm.monitor;
      }

      if (path.empty() || !wic) {
        g_prewarm.active = false;
        if (g_prewarm.gen.load() != seenGen && !g_unloading && wic &&
            !g_prewarm.active.exchange(true)) {
          continue;
        }
        break;
      }
      const SIZE size{mon.right - mon.left, mon.bottom - mon.top};
      if (size.cx >= 32 && size.cy >= 32) {
        DESKTOP_WALLPAPER_POSITION pos = DWPOS_FILL;
        COLORREF bgColor = 0;
        {
          ComPtr<IDesktopWallpaper> wp;
          if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr,
                                         CLSCTX_ALL,
                                         IID_PPV_ARGS(wp.GetAddressOf())))) {
            wp->GetPosition(&pos);
            wp->GetBackgroundColor(&bgColor);
          }
        }
        D2D1_RECT_F rect{};
        ComPtr<IWICBitmapSource> pic =
            LoadWallpaperPicture(wic.Get(), path.c_str(), size, pos, &rect);
        if (pic && !g_unloading && g_prewarm.gen.load() == seenGen) {
          const uint32_t bg = 0xFF000000u |
                              ((uint32_t)GetRValue(bgColor) << 16) |
                              ((uint32_t)GetGValue(bgColor) << 8) |
                              (uint32_t)GetBValue(bgColor);
          std::vector<uint32_t> px;
          if (SlashAnim::Compose(pic.Get(), rect, size, bg, &px) &&
              !g_unloading && g_prewarm.gen.load() == seenGen) {
            std::vector<uint8_t> mask320;
            if (EnsureMask320Cached(wic.Get(), px, size, mask320)) {
              SrwExclusiveGuard guard(&g_prewarm.lock);
              if (std::find(g_prewarm.donePaths.begin(),
                            g_prewarm.donePaths.end(),
                            path) == g_prewarm.donePaths.end()) {
                if (g_prewarm.donePaths.size() >= 64) {
                  g_prewarm.donePaths.erase(g_prewarm.donePaths.begin());
                }
                g_prewarm.donePaths.push_back(path);
              }
            }
          }
        }
      }
      if (g_prewarm.gen.load() == seenGen) {
        g_prewarm.active = false;
        if (g_prewarm.gen.load() != seenGen && !g_unloading &&
            !g_prewarm.active.exchange(true)) {
          continue;
        }
        break;
      }
    }

    wic.Reset();
    if (SUCCEEDED(com)) {
      CoUninitialize();
    }
  } catch (...) {
    g_prewarm.active = false;
  }
  return 0;
}

void PrewarmCenteredWallpaper() {
  if (g_unloading || !UsesSubject(g_cfg.transition) || !g_car.hwnd ||
      CarCount() <= 0) {
    return;
  }
  const int center = CarIndex(g_car.target);
  const std::wstring path = g_car.paths[center];
  if (path.empty() || !InkSubjectFor(path).empty()) {
    return;
  }
  {
    SrwExclusiveGuard prewarmGuard(&g_prewarm.lock);
    const bool monChanged =
        !EqualRect(&g_prewarm.lastScheduledMonitor, &g_car.monitor);
    if (monChanged) {
      g_prewarm.donePaths.clear();
    }
    const bool alreadyDone =
        !monChanged &&
        (path == g_prewarm.lastScheduledPath ||
         std::find(g_prewarm.donePaths.begin(), g_prewarm.donePaths.end(),
                   path) != g_prewarm.donePaths.end());
    if (alreadyDone) {
      return;
    }
    g_prewarm.path = path;
    g_prewarm.lastScheduledPath = path;
    g_prewarm.monitor = g_car.monitor;
    g_prewarm.lastScheduledMonitor = g_car.monitor;
  }
  g_prewarm.gen++;
  if (!g_prewarm.active.exchange(true)) {
    if (!g_trackedThreads.Spawn(PrewarmSubjectThreadProc, nullptr)) {
      g_prewarm.active = false;
    }
  }
}

void CarRequest() {
  PrewarmCenteredWallpaper();
  CarouselState &C = g_car;
  if (C.hex) {
    HexRequest();
    return;
  }
  if (C.spiral) {
    SpiralRequest();
    return;
  }
  if (C.fish) {
    FishRequest();
    return;
  }
  if (C.tun) {
    TunnelRequest();
    return;
  }
  const int n = CarCount();
  const int center = CarIndex(C.target);
  auto *job = new ThumbJob{C.hwnd, {}, C.thumbSize, C.generation};
  for (int k = 0; k <= 6; k++) {
    for (int sign : {1, -1}) {
      if (k == 0 && sign == -1) {
        continue;
      }
      const int v = C.target + sign * k;
      if (!CarValid(v)) {
        continue;
      }
      const int i = CarIndex(v);
      if (C.items[i].state == 0 ||
          (C.lqTarget > 0.5 && k <= 3 && C.items[i].state == 2 &&
           C.items[i].bitmap && !C.items[i].lqR)) {
        C.items[i].state = 1;
        job->items.push_back({i, C.paths[i]});
      }
    }
  }
  for (int i = 0; i < n; i++) {
    int distance = std::abs(i - center);
    if (C.wrap) {
      distance = std::min(distance, n - distance);
    }
    if (distance > 4) { // colour copies are only needed near the middle
      C.items[i].lqR.Reset();
      C.items[i].lqG.Reset();
      C.items[i].lqB.Reset();
    }
    if (C.items[i].state == 2 && distance > 14) {
      C.items[i].bitmap.Reset();
      C.items[i].hexBmp.Reset();
      C.items[i].lqR.Reset();
      C.items[i].lqG.Reset();
      C.items[i].lqB.Reset();
      C.items[i].state = 0;
    }
  }
  if (job->items.empty()) {
    delete job;
    return;
  }
  if (!g_trackedThreads.Spawn(ThumbnailThreadProc, job)) {
    for (const auto &item : job->items) {
      C.items[item.first].state = 0;
    }
    delete job;
  }
}

// Draws a pill with a line of text, centered; returns where it ends.
float CarPill(ID2D1DCRenderTarget *target, ID2D1SolidColorBrush *brush,
              const std::wstring &text, IDWriteTextFormat *format, float y,
              float padX, float padY, float backAlpha, float textAlpha,
              float maxWidth) {
  CarouselState &C = g_car;
  ComPtr<IDWriteTextLayout> layout;
  if (!format || FAILED(C.dwrite->CreateTextLayout(
                     text.c_str(), (UINT32)text.size(), format, maxWidth,
                     1000.0f, layout.GetAddressOf()))) {
    return y;
  }
  DWRITE_TEXT_METRICS metrics{};
  layout->GetMetrics(&metrics);
  const float w = std::min(metrics.width, maxWidth);
  const D2D1_RECT_F rect{(C.size.cx - w) / 2 - padX, y,
                         (C.size.cx + w) / 2 + padX,
                         y + metrics.height + 2 * padY};
  const float radius = (rect.bottom - rect.top) / 2;
  brush->SetColor(D2D1::ColorF(0, 0, 0, backAlpha));
  target->FillRoundedRectangle({rect, radius, radius}, brush);
  brush->SetColor(D2D1::ColorF(1, 1, 1, textAlpha));
  target->DrawTextLayout({(C.size.cx - w) / 2, y + padY}, layout.Get(), brush);
  return rect.bottom;
}

// Renders the filename pill and/or keybind guide pill per user settings.
void CarDrawOverlayPills(ID2D1DCRenderTarget *target,
                         ID2D1SolidColorBrush *brush, const std::wstring &label,
                         const std::wstring &hint, float labelY, float s,
                         float opacityScale, float hintMaxFrac) {
  CarouselState &C = g_car;
  float y = labelY;
  if (g_cfg.showLabel) {
    y = CarPill(target, brush, label, C.labelFormat.Get(), y,
                std::round(16 * s), std::round(6 * s), 0.6f,
                0.95f * opacityScale, C.size.cx * 0.55f) +
        std::round(8 * s);
  }
  if (g_cfg.showHint) {
    CarPill(target, brush, hint, C.hintFormat.Get(), y, std::round(14 * s),
            std::round(4 * s), 0.45f, 0.7f * opacityScale,
            C.size.cx * hintMaxFrac);
  }
}

void ExtensionBadgeColor(const std::wstring &ext, float *r, float *g, float *b) {
  *r = 0.7f;
  *g = 0.7f;
  *b = 0.75f;
  if (ext == L"PNG") {
    *r = 0.96f;
    *g = 0.42f;
    *b = 0.46f;
  } else if (ext == L"JPG" || ext == L"JPEG" || ext == L"JFIF") {
    *r = 0.40f;
    *g = 0.70f;
    *b = 0.98f;
  } else if (ext == L"WEBP") {
    *r = 0.45f;
    *g = 0.88f;
    *b = 0.58f;
  } else if (ext == L"GIF") {
    *r = 0.98f;
    *g = 0.74f;
    *b = 0.30f;
  } else if (ext == L"MP4" || ext == L"WEBM" || ext == L"MKV" ||
             ext == L"MOV" || ext == L"AVI" || ext == L"WMV" ||
             ext == L"M4V") {
    *r = 0.72f;
    *g = 0.52f;
    *b = 1.0f;
  }
}

// Formats the bottom label pill for the currently focused carousel item.
std::wstring CarItemLabel(int index, int totalCount) {
  const std::wstring &path = g_car.paths[index];
  std::wstring name = PathFindFileName(path.c_str());
  PathRemoveExtension(&name[0]);
  name.resize(wcslen(name.c_str()));
  std::wstring label = name;
  if (IsLiveExtension(path)) {
    label += L"   \u25B6 LIVE";
  }
  label += L"   \u00B7   " + std::to_wstring(index + 1) + L" / " +
           std::to_wstring(totalCount);
  return label;
}

// Draws a compact ▶ play icon in the top-right corner of a live wallpaper card.
void CarDrawLiveBadge(ID2D1DCRenderTarget *target, ID2D1SolidColorBrush *brush,
                      const D2D1_RECT_F &rect, float scale, float alpha) {
  CarouselState &C = g_car;
  if (alpha <= 0.02f || !C.chipSmall) {
    return;
  }
  const std::wstring text = L"\u25B6";
  ComPtr<IDWriteTextLayout> layout;
  if (FAILED(C.dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(),
                                        C.chipSmall.Get(), 40.0f, 40.0f,
                                        layout.GetAddressOf()))) {
    return;
  }
  DWRITE_TEXT_METRICS tm{};
  layout->GetMetrics(&tm);
  const float margin = std::round(12 * scale);
  const float x = rect.right - margin - tm.width;
  const float y = rect.top + margin;
  const float shadowOff = std::max(1.0f, std::round(1.2f * scale));
  brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.55f * alpha));
  target->DrawTextLayout({x + shadowOff, y + shadowOff}, layout.Get(), brush);
  brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f * alpha));
  target->DrawTextLayout({x, y}, layout.Get(), brush);
}

// Reads what the chip shows for a picture (once per picture): its size in
// pixels (only the file's header is read), file size, name and type.
void CarLoadInfo(int index) {
  CarouselState &C = g_car;
  if (C.infoIndex == index) {
    return;
  }
  C.infoIndex = index;
  const std::wstring &path = C.paths[index];
  C.infoName = PathFindFileName(path.c_str());
  PCWSTR ext = PathFindExtension(path.c_str());
  C.infoType = ext && *ext ? ext + 1 : L"";
  for (auto &ch : C.infoType) {
    ch = (wchar_t)towupper(ch);
  }
  C.infoSize.clear();
  C.infoDims.clear();
  WIN32_FILE_ATTRIBUTE_DATA attr{};
  if (GetFileAttributesEx(path.c_str(), GetFileExInfoStandard, &attr)) {
    const unsigned long long bytes =
        ((unsigned long long)attr.nFileSizeHigh << 32) | attr.nFileSizeLow;
    if (bytes >= 1024ull * 1024) {
      const unsigned long long tenths = bytes * 10 / (1024ull * 1024);
      C.infoSize = std::to_wstring(tenths / 10) + L"." +
                   std::to_wstring(tenths % 10) + L" MB";
    } else {
      const unsigned long long tenths = bytes * 10 / 1024;
      C.infoSize = std::to_wstring(tenths / 10) + L"." +
                   std::to_wstring(tenths % 10) + L" KB";
    }
  }
  if (IsVideoPath(path)) {
    UINT w = 0, h = 0;
    if (GetVideoDimensions(path, &w, &h) && w && h) {
      C.infoDims = std::to_wstring(w) + L" \u00D7 " + std::to_wstring(h);
    }
  } else if (C.wic) {
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    UINT w = 0, h = 0;
    if (SUCCEEDED(C.wic->CreateDecoderFromFilename(
            path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
            decoder.GetAddressOf())) &&
        SUCCEEDED(decoder->GetFrame(0, frame.GetAddressOf())) &&
        SUCCEEDED(frame->GetSize(&w, &h))) {
      C.infoDims = std::to_wstring(w) + L" \u00D7 " + std::to_wstring(h);
    }
  }
}

// Cards style: a small box in the corner of the middle card with the
// picture's size in pixels, its file size, its name and a badge with its type.
void CarChip(ID2D1DCRenderTarget *target, ID2D1SolidColorBrush *brush,
             const D2D1_RECT_F &card, int index, float alpha) {
  CarouselState &C = g_car;
  if (alpha <= 0.01f || !C.chipMono || !C.chipSmall || !C.chipSans) {
    return;
  }
  CarLoadInfo(index);
  const float s = C.scale;
  const float pad = std::round(12 * s);
  const float margin = std::round(14 * s);
  const float gap = std::round(3 * s);
  const float badgeGap = std::round(8 * s);
  const float badgePadX = std::round(6 * s);
  const float badgePadY = std::round(2 * s);
  const float maxInner =
      std::max(40.0f, (card.right - card.left) - 2 * margin - 2 * pad);
  auto make = [&](const std::wstring &text, IDWriteTextFormat *format,
                  float width) -> ComPtr<IDWriteTextLayout> {
    ComPtr<IDWriteTextLayout> layout;
    C.dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(), format,
                               std::max(10.0f, width), 200.0f,
                               layout.GetAddressOf());
    return layout;
  };

  ComPtr<IDWriteTextLayout> dims, size, name, badge;
  DWRITE_TEXT_METRICS dm{}, sm{}, nm{}, bm{};
  float badgeW = 0;
  if (!C.infoDims.empty()) {
    dims = make(C.infoDims, C.chipMono.Get(), maxInner);
  }
  if (!C.infoSize.empty()) {
    size = make(C.infoSize, C.chipSmall.Get(), maxInner);
  }
  if (!C.infoType.empty()) {
    badge = make(C.infoType, C.chipSmall.Get(), maxInner);
  }
  if (badge) {
    badge->GetMetrics(&bm);
    badgeW = bm.width + 2 * badgePadX;
  }
  name = make(C.infoName, C.chipSans.Get(),
              maxInner - (badge ? badgeW + badgeGap : 0));
  if (!name) {
    return;
  }
  float contentW = 0, contentH = 0;
  if (dims) {
    dims->GetMetrics(&dm);
    contentW = std::max(contentW, dm.width);
    contentH += dm.height + gap;
  }
  if (size) {
    size->GetMetrics(&sm);
    contentW = std::max(contentW, sm.width);
    contentH += sm.height + gap;
  }
  name->GetMetrics(&nm);
  const float nameW =
      std::min(nm.width, maxInner - (badge ? badgeW + badgeGap : 0));
  contentW = std::max(contentW, nameW + (badge ? badgeGap + badgeW : 0));
  contentH += nm.height;

  const float left = card.left + margin;
  const float bottom = card.bottom - margin;
  const D2D1_RECT_F box{left, bottom - contentH - 2 * pad,
                        left + contentW + 2 * pad, bottom};
  const float r = std::round(8 * s);
  brush->SetColor(D2D1::ColorF(0.05f, 0.05f, 0.06f, 0.78f * alpha));
  target->FillRoundedRectangle({box, r, r}, brush);
  brush->SetColor(D2D1::ColorF(1, 1, 1, 0.10f * alpha));
  target->DrawRoundedRectangle({box, r, r}, brush, 1.0f);

  float y = box.top + pad;
  if (dims) {
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f * alpha));
    target->DrawTextLayout({left + pad, y}, dims.Get(), brush);
    y += dm.height + gap;
  }
  if (size) {
    brush->SetColor(D2D1::ColorF(0.68f, 0.68f, 0.72f, 0.9f * alpha));
    target->DrawTextLayout({left + pad, y}, size.Get(), brush);
    y += sm.height + gap;
  }
  brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f * alpha));
  target->DrawTextLayout({left + pad, y}, name.Get(), brush);
  if (badge) {
    float cr = 0.7f, cg = 0.7f, cb = 0.75f;
    ExtensionBadgeColor(C.infoType, &cr, &cg, &cb);
    const float bh = bm.height + 2 * badgePadY;
    const float bx = left + pad + nameW + badgeGap;
    const float by = y + (nm.height - bh) / 2;
    const float br = std::round(4 * s);
    brush->SetColor(D2D1::ColorF(cr, cg, cb, 0.18f * alpha));
    target->FillRoundedRectangle({{bx, by, bx + badgeW, by + bh}, br, br},
                                 brush);
    brush->SetColor(D2D1::ColorF(cr, cg, cb, alpha));
    target->DrawTextLayout({bx + badgePadX, by + badgePadY}, badge.Get(),
                           brush);
  }
}

void CarKick(); // (defined further down; the hexagon code below uses it)

// ---------------------------------------------------------------------------
// The hexagon style: where a hexagon is, drawing, and the mouse
// ---------------------------------------------------------------------------

// The middle of picture `i` on the screen. Columns are fixed to the scrolling
// track; odd columns sit half a pitch lower so the honeycomb interlocks.
void HexCenter(int i, float *cx, float *cy) {
  const CarouselState &C = g_car;
  const int col = i / C.hexPerCol;
  const int r = i % C.hexPerCol;
  *cx = C.size.cx / 2.0f + (float)(col - C.hexScroll) * C.hexPitchX;
  *cy = C.hexTop + C.hexH / 2 + r * C.hexPitchY +
        ((col & 1) ? C.hexPitchY / 2 : 0.0f);
}

// Edge falloff: full size and opacity in the middle zone, then each hexagon
// shrinks around its own center and fades out toward the left / right edges.
struct HexFall {
  float scale, alpha;
};

HexFall HexFalloff(float cx) {
  const CarouselState &C = g_car;
  const float half = C.size.cx / 2.0f;
  const float d = std::fabs(cx - half);
  const float outer = half * 0.97f;
  const float inner = std::min(C.hexPitchX * kHexActiveCols, outer * 0.6f);
  const float t =
      std::clamp((d - inner) / std::max(1.0f, outer - inner), 0.0f, 1.0f);
  const float e = t * t * (3 - 2 * t); // smoothstep
  return {1.0f - e, 1.0f - e};
}

// The columns that can be on the screen now.
void HexColRange(int *first, int *last) {
  const CarouselState &C = g_car;
  const int span = (int)std::ceil(C.size.cx / 2.0f / C.hexPitchX) + 1;
  *first = std::max(0, (int)std::floor(C.hexScroll) - span);
  *last = std::min(C.hexCols - 1, (int)std::ceil(C.hexScroll) + span);
}

// The picture under a point of the window, or -1.
int HexAt(float x, float y) {
  CarouselState &C = g_car;
  int firstCol, lastCol;
  HexColRange(&firstCol, &lastCol);
  const float hw = C.hexR;
  const float hh = C.hexH / 2;
  int best = -1;
  float bestDist = 1e30f;
  for (int col = firstCol; col <= lastCol; col++) {
    for (int r = 0; r < C.hexPerCol; r++) {
      const int i = col * C.hexPerCol + r;
      if (i >= CarCount()) {
        break;
      }
      float cx, cy;
      HexCenter(i, &cx, &cy);
      const HexFall f = HexFalloff(cx);
      if (f.alpha < 0.2f) {
        continue;
      }
      const float dx = std::fabs(x - cx) / f.scale;
      const float dy = std::fabs(y - cy) / f.scale;
      if (dx <= hw && dy <= hh && 1.7320508f * dx + dy <= 1.7320508f * hw) {
        const float dist = std::hypot(x - cx, y - cy);
        if (dist < bestDist) {
          bestDist = dist;
          best = i;
        }
      }
    }
  }
  return best;
}

// Selects a picture (keys or mouse) and scrolls to it if it's out of view.
void HexSelect(int index, bool reveal = true) {
  CarouselState &C = g_car;
  index = std::clamp(index, 0, CarCount() - 1);
  if (index == C.target) {
    return;
  }
  C.target = index;
  C.scroll = index; // (the strip's own scroll isn't used in the grid)
  C.hexWheel = false;
  if (reveal) {
    HexReveal(false);
  }
  CarRequest();
  CarKick();
}

// ---------------------------------------------------------------------------
// Ambient backdrop: a blurred, darkened copy of the selected picture, blurred
// once per picture (1/8 size), cached (max 4 bitmaps), cross-faded.
// ---------------------------------------------------------------------------

constexpr float kAmbAlpha = 0.92f;    // opacity of the backdrop window
constexpr float kAmbVignette = 0.55f; // darkness at the edges
constexpr double kAmbFade = 0.25;     // cross-fade (seconds)

// Bakes the backdrop pixels of a thumbnail (once, on arrival).
void AmbientStore(int index, IWICBitmapSource *source) {
  CarouselState &C = g_car;
  const UINT W = (UINT)C.ambW, H = (UINT)C.ambH;
  UINT sw = 0, sh = 0;
  if (!g_cfg.ambient || !C.wic || !source || W < 8 || H < 8 ||
      FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
    return;
  }
  const double k = std::max((double)W / sw, (double)H / sh);
  const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
  const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
  const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2), (INT)W,
                     (INT)H};
  ComPtr<IWICBitmapScaler> scaler;
  ComPtr<IWICBitmapClipper> clipper;
  if (FAILED(C.wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
      FAILED(scaler->Initialize(source, coverW, coverH,
                                WICBitmapInterpolationModeFant)) ||
      FAILED(C.wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
      FAILED(clipper->Initialize(scaler.Get(), &crop))) {
    return;
  }
  std::vector<uint32_t> a((size_t)W * H), b((size_t)W * H);
  if (FAILED(clipper->CopyPixels(nullptr, W * 4, (UINT)(a.size() * 4),
                                 (BYTE *)a.data()))) {
    return;
  }
  for (int pass = 0; pass < 2; pass++) {
    FrostBlurLines(a.data(), b.data(), (int)H, (int)W, 1, (size_t)W, 5);
    FrostBlurLines(b.data(), a.data(), (int)W, (int)H, (size_t)W, 1, 5);
  }
  for (uint32_t &c : a) { // about 60% darker
    c = 0xFF000000u | (((((c >> 16) & 255) * 100) >> 8) << 16) |
        (((((c >> 8) & 255) * 100) >> 8) << 8) | (((c & 255) * 100) >> 8);
  }
  C.items[index].ambPx = std::move(a);
  // Let go of the pixels of pictures that were dropped.
  for (CarouselItem &it : C.items) {
    if (it.state != 2 && !it.ambPx.empty()) {
      it.ambPx.clear();
      it.ambPx.shrink_to_fit();
    }
  }
}

// The cached backdrop bitmap of a picture (made from its pixels when needed).
ID2D1Bitmap *AmbientGet(int index) {
  CarouselState &C = g_car;
  if (index < 0 || index >= CarCount() || !C.dimCanvas.target) {
    return nullptr;
  }
  for (auto &e : C.ambCache) {
    if (e.index == index && e.bmp) {
      e.used = NowSeconds();
      return e.bmp.Get();
    }
  }
  CarouselItem &item = C.items[index];
  if (item.ambPx.empty() ||
      item.ambPx.size() != (size_t)C.ambW * (size_t)C.ambH) {
    return nullptr;
  }
  int slot = -1;
  for (int i = 0; i < 4; i++) {
    const auto &e = C.ambCache[i];
    if (e.index >= 0 && (e.index == C.ambFrom || e.index == C.ambTo)) {
      continue;
    }
    if (slot < 0 || e.used < C.ambCache[slot].used) {
      slot = i;
    }
  }
  if (slot < 0) {
    return nullptr;
  }
  auto &e = C.ambCache[slot];
  e.bmp.Reset();
  e.index = -1;
  if (FAILED(C.dimCanvas.target->CreateBitmap(
          D2D1::SizeU((UINT32)C.ambW, (UINT32)C.ambH), item.ambPx.data(),
          (UINT32)C.ambW * 4,
          D2D1::BitmapProperties(
              D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                D2D1_ALPHA_MODE_PREMULTIPLIED),
              96.0f, 96.0f),
          e.bmp.GetAddressOf()))) {
    return nullptr;
  }
  e.index = index;
  e.used = NowSeconds();
  return e.bmp.Get();
}

// Redraws the backdrop only when the picture or the cross-fade changed; a
// change of the picker's fade only re-presents it.
void AmbientRender(float opacity) {
  CarouselState &C = g_car;
  if (!C.dimHwnd || !C.dimCanvas.target || CarCount() == 0) {
    return;
  }
  const double now = NowSeconds();
  const int want = CarIndex(C.target);
  if (want != C.ambTo && AmbientGet(want)) {
    C.ambFrom = C.ambTo;
    C.ambTo = want;
    C.ambStart = now;
  }
  const float f =
      C.ambFrom < 0
          ? 1.0f
          : (float)std::clamp((now - C.ambStart) / kAmbFade, 0.0, 1.0);
  const float e = f * f * (3 - 2 * f);
  const bool fading = f < 1.0f;
  if (fading || C.ambBusy || C.ambDrawnTo != C.ambTo) {
    const SIZE sz{C.monitor.right - C.monitor.left,
                  C.monitor.bottom - C.monitor.top};
    if (C.dimCanvas.Begin(sz)) {
      ID2D1DCRenderTarget *t = C.dimCanvas.target.Get();
      const D2D1_RECT_F full{0, 0, (float)sz.cx, (float)sz.cy};
      ID2D1Bitmap *to = AmbientGet(C.ambTo);
      ID2D1Bitmap *from = fading ? AmbientGet(C.ambFrom) : nullptr;
      if (to) {
        if (from) {
          t->DrawBitmap(from, full, 1.0f,
                        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
        t->DrawBitmap(to, full, from ? e : 1.0f,
                      D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        const D2D1_GRADIENT_STOP stops[3] = {
            {0.0f, D2D1::ColorF(0, 0, 0, 0.0f)},
            {0.55f, D2D1::ColorF(0, 0, 0, 0.0f)},
            {1.0f, D2D1::ColorF(0, 0, 0, kAmbVignette)}};
        ComPtr<ID2D1GradientStopCollection> collection;
        ComPtr<ID2D1RadialGradientBrush> vignette;
        const D2D1_POINT_2F mid = D2D1::Point2F(sz.cx * 0.5f, sz.cy * 0.5f);
        const float reach = std::hypot(mid.x, mid.y);
        if (SUCCEEDED(t->CreateGradientStopCollection(
                stops, 3, collection.GetAddressOf())) &&
            SUCCEEDED(t->CreateRadialGradientBrush(
                D2D1::RadialGradientBrushProperties(mid, D2D1::Point2F(0, 0),
                                                    reach, reach),
                collection.Get(), vignette.GetAddressOf()))) {
          t->FillRectangle(full, vignette.Get());
        }
      } else {
        ComPtr<ID2D1SolidColorBrush> flat;
        t->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0.42f),
                                 flat.GetAddressOf());
        if (flat) {
          t->FillRectangle(full, flat.Get());
        }
      }
      C.dimCanvas.Finish();
    }
    C.ambDrawnTo = C.ambTo;
    C.ambAlpha = -1; // present again
  }
  C.ambBusy = fading; // (one more frame after it ends)
  const int a =
      (int)std::lround(std::clamp(opacity, 0.0f, 1.0f) * kAmbAlpha * 255.0f);
  if (a != C.ambAlpha && C.dimCanvas.dib) {
    C.ambAlpha = a;
    SIZE s = C.dimCanvas.size;
    POINT src{0, 0};
    POINT pos{C.monitor.left, C.monitor.top};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)a, AC_SRC_ALPHA};
    UpdateLayeredWindow(C.dimHwnd, nullptr, &pos, &s, C.dimCanvas.dc, &src, 0,
                        &blend, ULW_ALPHA);
  }
}

// The dimmed desktop behind the grid: a window of its own (plain black with a
// constant see-through level, so it costs nothing to draw), under the picker.
// A click on it closes the picker; the wheel still scrolls the grid.
LRESULT CALLBACK DimProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  switch (msg) {
  case WM_ERASEBKGND: {
    RECT rect;
    GetClientRect(hwnd, &rect);
    FillRect((HDC)wParam, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));
    return 1;
  }
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_MOUSEWHEEL:
    if (g_car.hwnd) {
      SendMessage(g_car.hwnd, WM_MOUSEWHEEL, wParam, lParam);
    }
    return 0;
  case WM_LBUTTONUP:
  case WM_RBUTTONUP:
    if (g_car.hwnd) {
      PostMessage(g_car.hwnd, WM_CLOSE, 0, 0);
    }
    return 0;
  }
  return DefWindowProc(hwnd, msg, wParam, lParam);
}

// How dark the desktop is: follows the picker's own fade.
void HexSetDim(float opacity) {
  CarouselState &C = g_car;
  if (!C.dimHwnd) {
    return;
  }
  if (C.ambOn) {
    AmbientRender(opacity);
    return;
  }
  const int alpha =
      (int)std::lround(std::clamp(opacity, 0.0f, 1.0f) * kHexBackdrop * 255.0f);
  if (alpha == C.dimAlpha) {
    return;
  }
  C.dimAlpha = alpha;
  SetLayeredWindowAttributes(C.dimHwnd, 0, (BYTE)alpha, LWA_ALPHA);
}

// Shows (under the picker) or hides the dimmed desktop.
void HexShowDim(bool on) {
  CarouselState &C = g_car;
  if (on) {
    if (!g_dimClassRegistered) {
      WNDCLASS wc{};
      wc.lpfnWndProc = DimProc;
      wc.hInstance = SelfModuleInstance();
      wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
      wc.lpszClassName = kDimClass;
      if (RegisterClass(&wc)) {
        g_dimClassRegistered = true;
      }
    }
    const int w = C.monitor.right - C.monitor.left;
    const int h = C.monitor.bottom - C.monitor.top;
    if (!C.dimHwnd && g_dimClassRegistered) {
      C.dimHwnd = CreateWindowEx(
          WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
          kDimClass, L"", WS_POPUP, C.monitor.left, C.monitor.top, w, h,
          nullptr, nullptr, SelfModuleInstance(), nullptr);
      if (C.dimHwnd) {
        C.dimAlpha = 0;
        C.ambOn = g_cfg.ambient;
        if (C.ambOn) {
          // Per-pixel alpha: AmbientRender fills it.
          C.ambOn = C.dimCanvas.Create(C.d2d.Get());
          if (C.ambOn) {
            C.dimCanvas.target->SetDpi(96.0f, 96.0f);
          }
        }
        if (!C.ambOn) {
          SetLayeredWindowAttributes(C.dimHwnd, 0, 0, LWA_ALPHA);
        }
      }
    }
    if (C.dimHwnd) {
      SetWindowPos(C.dimHwnd, HWND_TOPMOST, C.monitor.left, C.monitor.top, w, h,
                   SWP_NOACTIVATE | SWP_SHOWWINDOW);
      // (The picker stays over it.)
      SetWindowPos(C.hwnd, HWND_TOP, 0, 0, 0, 0,
                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
  } else if (C.dimHwnd) {
    if (!C.ambOn) {
      SetLayeredWindowAttributes(C.dimHwnd, 0, 0, LWA_ALPHA);
    }
    C.ambAlpha = -1;
    C.dimAlpha = 0;
    ShowWindow(C.dimHwnd, SW_HIDE);
  }
}

// The name pill at the bottom-center of a hexagon (drawn in the hexagon's own
// coordinates, so it scales with it).
void HexBadge(ID2D1DCRenderTarget *target, ID2D1SolidColorBrush *brush,
              int index, float alpha) {
  CarouselState &C = g_car;
  if (alpha <= 0.02f || !C.chipSans) {
    return;
  }
  CarouselItem &item = C.items[index];
  if (item.badge.empty()) {
    std::wstring name = PathFindFileName(C.paths[index].c_str());
    const size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos && dot > 0) {
      name.resize(dot);
    }
    item.badge = name;
  }
  const float s = C.scale;
  const float maxW = C.hexW * 0.46f;
  ComPtr<IDWriteTextLayout> layout;
  if (FAILED(C.dwrite->CreateTextLayout(
          item.badge.c_str(), (UINT32)item.badge.size(), C.chipSans.Get(), maxW,
          100.0f, layout.GetAddressOf()))) {
    return;
  }
  DWRITE_TEXT_METRICS m{};
  layout->GetMetrics(&m);
  const float w = std::min(m.width, maxW);
  const float padX = std::round(8 * s);
  const float padY = std::round(3 * s);
  const float h = m.height + 2 * padY;
  const float bottom = C.hexH / 2 - std::round(14 * s);
  const D2D1_RECT_F rect{-w / 2 - padX, bottom - h, w / 2 + padX, bottom};
  brush->SetColor(D2D1::ColorF(0, 0, 0, 0.62f * alpha));
  target->FillRoundedRectangle({rect, h / 2, h / 2}, brush);
  brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f * alpha));
  target->DrawTextLayout({-w / 2, bottom - h + padY}, layout.Get(), brush);
}

// The honeycomb: dark empty slots, pictures popping into them, every hexagon
// scaled / faded by its place on the screen; the selected one is lit and
// framed.
void CarDrawHex(float opacity) {
  CarouselState &C = g_car;
  if (!C.hwnd || !C.canvas.Begin(C.size)) {
    return;
  }
  ID2D1DCRenderTarget *target = C.canvas.target.Get();
  ComPtr<ID2D1SolidColorBrush> brush;
  target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.GetAddressOf());
  if (!brush || !C.hexGeom) {
    C.canvas.End(C.hwnd, C.position, 0);
    return;
  }
  const int n = CarCount();
  if ((int)C.hexAmt.size() != n) {
    C.hexAmt.assign(n, 0.0f);
  }
  if ((int)C.hexShow.size() != n) {
    C.hexShow.assign(n, 0.0f);
  }
  const float s = C.scale;
  const D2D1_MATRIX_3X2_F none = D2D1::Matrix3x2F::Identity();

  // (The dimmed desktop is a window of its own; it fades with the picker.)
  HexSetDim(opacity);

  struct Cell {
    int index;
    float cx, cy, scale, alpha, amt, show;
  };
  std::vector<Cell> cells;
  int firstCol, lastCol;
  HexColRange(&firstCol, &lastCol);
  for (int col = firstCol; col <= lastCol; col++) {
    for (int r = 0; r < C.hexPerCol; r++) {
      const int i = col * C.hexPerCol + r;
      if (i >= n) {
        break;
      }
      float cx, cy;
      HexCenter(i, &cx, &cy);
      const HexFall f = HexFalloff(cx);
      if (f.alpha < 0.01f) {
        continue;
      }
      cells.push_back({i, cx, cy, f.scale, f.alpha, C.hexAmt[i], C.hexShow[i]});
    }
  }
  // The lit ones last, so they are over their neighbours.
  std::sort(cells.begin(), cells.end(),
            [](const Cell &a, const Cell &b) { return a.amt < b.amt; });

  for (const Cell &v : cells) {
    CarouselItem &item = C.items[v.index];
    const float ease = 1.0f - std::pow(1.0f - v.show, 3.0f);
    const float pop = v.scale * (1.0f + kHexPop * v.amt) * (0.7f + 0.3f * ease);

    // The empty slot (stays under the picture; shows while it isn't in).
    const bool covered = ease > 0.99f && v.alpha > 0.99f && item.hexBmp;
    if (!covered) {
      target->SetTransform(D2D1::Matrix3x2F::Scale(v.scale, v.scale) *
                           D2D1::Matrix3x2F::Translation(v.cx, v.cy));
      brush->SetColor(D2D1::ColorF(0.03f, 0.04f, 0.08f,
                                   0.40f * v.alpha * (1.0f - 0.6f * ease)));
      target->FillGeometry(C.hexGeom.Get(), brush.Get());
    }

    if (ease < 0.01f || !item.hexBmp) {
      target->SetTransform(none);
      continue;
    }
    const float a = v.alpha * ease;

    // A soft shadow under the lit one.
    if (v.amt > 0.02f) {
      for (int i = 3; i >= 1; i--) {
        const float grow = pop * (1.0f + 0.03f * i);
        target->SetTransform(D2D1::Matrix3x2F::Scale(grow, grow) *
                             D2D1::Matrix3x2F::Translation(v.cx, v.cy + 6 * s));
        brush->SetColor(D2D1::ColorF(0, 0, 0, 0.10f * v.amt * a));
        target->FillGeometry(C.hexGeom.Get(), brush.Get());
      }
    }

    target->SetTransform(D2D1::Matrix3x2F::Scale(pop, pop) *
                         D2D1::Matrix3x2F::Translation(v.cx, v.cy));
    const D2D1_SIZE_F size = item.hexBmp->GetSize();
    target->DrawBitmap(
        item.hexBmp.Get(),
        {-size.width / 2, -size.height / 2, size.width / 2, size.height / 2}, a,
        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    // The ones that aren't selected are a little dimmed.
    const float dark = kHexDim * (1.0f - v.amt) * a;
    if (dark > 0.005f) {
      brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
      target->FillGeometry(C.hexGeom.Get(), brush.Get());
    }
    // The selected one: a clean white frame.
    if (v.amt > 0.02f) {
      brush->SetColor(D2D1::ColorF(1, 1, 1, v.amt * a));
      target->DrawGeometry(C.hexGeom.Get(), brush.Get(),
                           std::max(2.0f, 2.5f * s));
    }
    // The name pill (not on the tiny ones at the edges).
    if (ease > 0.3f && v.scale > 0.45f) {
      HexBadge(target, brush.Get(), v.index, a);
    }
    target->SetTransform(none);
  }

  // The name, the place in the folder, and the keys.
  const int index = C.target;
  const std::wstring label = CarItemLabel(index, n);
  const std::wstring hint =
      std::wstring(L"hover or \u2190 \u2191 \u2193 \u2192 browse     wheel / "
                   L"drag scroll     Enter / click set     Shift+Enter +lock     T transition: ") +
      kTransitionNames[g_cfg.transition] +
      (UsesSubject(g_cfg.transition) ? L"     C Cutout" : L"") +
      (g_cfg.enableLiveWallpapers && index >= 0 &&
               index < (int)C.paths.size() && IsVideoPath(C.paths[index])
           ? (g_liveMute.load() ? L"     M Unmute" : L"     M Mute")
           : L"") +
      L"     F next full-screen style     S normal styles" +
      (HasMultipleNavigableFolders() ? L"     N next folder" : L"") +
      L"     Esc close";
  CarDrawOverlayPills(target, brush.Get(), label, hint, C.hexLabelY, s, 1.0f,
                      0.8f);
  C.canvas.End(C.hwnd, C.position,
               (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// The picture under a point of the window: its place in the row.
bool SpiralHit(float x, float y, int *hit) {
  CarouselState &C = g_car;
  const int base = (int)std::floor(C.spScroll);
  float bestD = -1;
  bool found = false;
  for (int v = base - 8; v <= base + 9; v++) {
    if (!SpiralValid(v)) {
      continue;
    }
    const float u = (float)(v - C.spScroll);
    if (std::fabs(u) >= kSpiralReach - 0.5f) {
      continue;
    }
    const SpiralSpot p = SpiralPlace(u);
    if (p.alpha < 0.3f) {
      continue;
    }
    const float rad = std::max(p.d / 2, 10.0f * C.scale);
    const float dx = x - p.x, dy = y - p.y;
    if (dx * dx + dy * dy <= rad * rad && p.d > bestD) {
      bestD = p.d;
      *hit = v;
      found = true;
    }
  }
  return found;
}

// The spiral: a soft glow behind the middle, a thin thread along both arms,
// and the circles on it (small ones first, the big ones over them).
void CarDrawSpiral(float opacity) {
  CarouselState &C = g_car;
  if (!C.hwnd || !C.canvas.Begin(C.size)) {
    return;
  }
  ID2D1DCRenderTarget *target = C.canvas.target.Get();
  ComPtr<ID2D1SolidColorBrush> brush;
  target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.GetAddressOf());
  if (!brush) {
    C.canvas.End(C.hwnd, C.position, 0);
    return;
  }
  const float s = C.scale;
  const D2D1_POINT_2F mid = D2D1::Point2F(C.spCx, C.spCy);
  const float open = (float)std::clamp(C.spClock / 0.6, 0.0, 1.0);

  // (The dimmed desktop is a window of its own; it fades with the picker.)
  HexSetDim(opacity);

  // A soft glow behind the middle picture.
  {
    const float rg = C.spBig * 1.05f;
    const D2D1_GRADIENT_STOP stops[2] = {
        {0.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.20f * open)},
        {1.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.0f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1RadialGradientBrush> glow;
    if (SUCCEEDED(target->CreateGradientStopCollection(
            stops, 2, collection.GetAddressOf())) &&
        SUCCEEDED(target->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties(mid, D2D1::Point2F(0, 0), rg,
                                                rg),
            collection.Get(), glow.GetAddressOf()))) {
      target->FillEllipse(D2D1::Ellipse(mid, rg, rg), glow.Get());
    }
  }

  // The thread the pictures glide along (both arms, fading out).
  {
    D2D1_POINT_2F last{};
    bool have = false;
    for (int k = -70; k <= 70; k++) {
      const SpiralSpot p = SpiralPlace(k * 0.1f);
      const D2D1_POINT_2F pt = D2D1::Point2F(p.x, p.y);
      if (have) {
        brush->SetColor(D2D1::ColorF(0.75f, 0.88f, 1.0f, 0.20f * p.alpha));
        target->DrawLine(last, pt, brush.Get(), std::max(1.0f, 1.3f * s));
      }
      last = pt;
      have = true;
    }
  }

  struct Entry {
    int v;
    SpiralSpot p;
  };
  std::vector<Entry> entries;
  const int base = (int)std::floor(C.spScroll);
  for (int v = base - 8; v <= base + 9; v++) {
    if (!SpiralValid(v)) {
      continue;
    }
    const float u = (float)(v - C.spScroll);
    if (std::fabs(u) >= kSpiralReach) {
      continue;
    }
    const SpiralSpot p = SpiralPlace(u);
    if (p.alpha < 0.01f) {
      continue;
    }
    entries.push_back({v, p});
  }
  std::sort(entries.begin(), entries.end(),
            [](const Entry &a, const Entry &b) { return a.p.d < b.p.d; });

  for (const Entry &e : entries) {
    const SpiralSpot &p = e.p;
    CarouselItem &item = C.items[SpiralIndex(e.v)];
    const float rad = p.d / 2;
    const D2D1_POINT_2F c = D2D1::Point2F(p.x, p.y);

    // A soft shadow.
    for (int i = 3; i >= 1; i--) {
      const float g = rad + i * (0.035f * p.d + 1.5f * s);
      brush->SetColor(D2D1::ColorF(0, 0, 0, 0.08f * p.alpha));
      target->FillEllipse(
          D2D1::Ellipse(D2D1::Point2F(p.x, p.y + 0.05f * p.d + 3 * s), g, g),
          brush.Get());
    }

    // The picture (the smaller copy for the small circles), or a dark
    // disc while it is being read.
    ID2D1Bitmap *bmp = item.spBmp.Get();
    if (item.spMip && p.d < 0.8f * C.spBig) {
      bmp = item.spMip.Get();
    }
    if (bmp) {
      const D2D1_RECT_F rect{p.x - rad, p.y - rad, p.x + rad, p.y + rad};
      target->DrawBitmap(bmp, rect, p.alpha,
                         D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    } else {
      brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 0.85f * p.alpha));
      target->FillEllipse(D2D1::Ellipse(c, rad, rad), brush.Get());
    }

    // The ones away from the middle are a little dimmed.
    const float dark = 0.40f * (1.0f - p.close) * p.alpha;
    if (dark > 0.005f) {
      brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
      target->FillEllipse(D2D1::Ellipse(c, rad, rad), brush.Get());
    }

    // A hairline on all of them, a lit ring on the selected one.
    brush->SetColor(D2D1::ColorF(1, 1, 1, (0.10f + 0.10f * p.close) * p.alpha));
    target->DrawEllipse(D2D1::Ellipse(c, rad - 0.5f, rad - 0.5f), brush.Get(),
                        1.0f);
    if (p.close > 0.02f) {
      const float k = p.close * p.alpha;
      const float w = std::max(2.0f, 3.0f * s);
      brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * k));
      target->DrawEllipse(D2D1::Ellipse(c, rad + w, rad + w), brush.Get(),
                          w * 4.0f);
      brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * k));
      target->DrawEllipse(D2D1::Ellipse(c, rad + 0.5f * w, rad + 0.5f * w),
                          brush.Get(), w * 2.2f);
      brush->SetColor(D2D1::ColorF(1, 1, 1, k));
      target->DrawEllipse(D2D1::Ellipse(c, rad - 0.5f * w, rad - 0.5f * w),
                          brush.Get(), w);
    }
  }

  // The name, the place in the folder, and the keys.
  const int index = SpiralIndex(C.target);
  const std::wstring label = CarItemLabel(index, CarCount());
  const std::wstring hint =
      std::wstring(L"\u2190 \u2191 \u2193 \u2192 browse     wheel scroll     "
                   L"Enter / click set     Shift+Enter +lock     T transition: ") +
      kTransitionNames[g_cfg.transition] +
      (UsesSubject(g_cfg.transition) ? L"     C Cutout" : L"") +
      (g_cfg.enableLiveWallpapers && index >= 0 &&
               index < (int)C.paths.size() && IsVideoPath(C.paths[index])
           ? (g_liveMute.load() ? L"     M Unmute" : L"     M Mute")
           : L"") +
      L"     F next full-screen style     S normal styles" +
      (HasMultipleNavigableFolders() ? L"     N next folder" : L"") +
      L"     Esc close";
  CarDrawOverlayPills(target, brush.Get(), label, hint, C.spLabelY, s, 1.0f,
                      0.9f);
  C.canvas.End(C.hwnd, C.position,
               (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// Switches the window between the band (strip, fan, slant, cards) and the
// full-screen styles: 1 = the hexagon grid (a band of its own, with the dimmed
// desktop behind it), 2 = the spiral. This is instant; CarSwitchMode does it
// while nothing shows.
void CarSetMode(int mode) {
  CarouselState &C = g_car;
  const int now = CarMode();
  if (!C.hwnd || now == mode) {
    return;
  }
  C.hex = mode == 1;
  C.spiral = mode == 2;
  C.fish = mode == 3;
  C.tun = mode == 4;
  C.target = CarIndex(C.target);
  C.scroll = C.target;
  C.lqVel = 0;
  // (The pictures being read were for the other layout: drop them.)
  C.generation = ++g_carouselGeneration;
  const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
  if (mode == 1) {
    C.hexAmt.assign(CarCount(), 0.0f);
    C.hexShow.assign(CarCount(), 0.0f); // every tile pops in again
    C.hexClock = 0;
    C.hexDrag = C.hexDragMoved = false;
    C.size = {C.monitor.right - C.monitor.left, (LONG)C.hexBandH};
    C.position = {C.monitor.left,
                  C.monitor.top + (LONG)((monitorH - C.hexBandH) / 2)};
    // Only a real mouse move selects: the mouse resting where it is
    // doesn't.
    POINT cursor{};
    GetCursorPos(&cursor);
    C.mouseLast = {cursor.x - C.position.x, cursor.y - C.position.y};
    HexReveal(true);
    HexShowDim(true);
  } else if (mode == 2) {
    SpiralSetup();
    C.size = C.spSize;
    C.position = C.spPosition;
    C.spScroll = C.target;
    C.spVel = 0;
    C.spClock = 0; // the bloom plays again
    HexShowDim(true);
  } else if (mode == 3) {
    FishSetup();
    C.size = C.fxSize;
    C.position = C.fxPosition;
    const double row = std::clamp(C.target / C.fishCols, 0, C.fishRows - 1);
    C.fishScroll = C.fishScrollTarget = row;
    C.fishVel = 0;
    C.fishClock = 0;
    const int frIdx = C.target / C.fishCols;
    C.fishFc = C.target % C.fishCols;
    C.fishFr = (double)frIdx;
    C.fishFcV = C.fishFrV = 0;
    C.fishMouse = C.fishDrag = C.fishDragMoved = false;
    C.fishMouseAt = {-1, -1};
    HexShowDim(true);
  } else if (mode == 4) {
    TunnelSetup();
    C.size = C.fxSize;
    C.position = C.fxPosition;
    C.tunScroll = C.target;
    C.tunVel = 0;
    C.tunClock = 0; // the fly-in plays again
    HexShowDim(true);
  } else {
    C.size = C.bandSize;
    C.position = C.bandPosition;
    C.ambBusy = false;
    HexShowDim(false);
  }
  // Pictures read for another layout don't have the bitmap this one needs:
  // read them again.
  for (CarouselItem &it : C.items) {
    const bool have = mode == 1   ? (bool)it.hexBmp
                      : mode == 2 ? (bool)it.spBmp
                      : mode == 3 ? (bool)it.fishBmp
                      : mode == 4 ? (bool)it.tunBmp
                                  : (bool)it.bitmap;
    if (mode != 2) {
      it.spBmp.Reset();
      it.spMip.Reset();
    }
    if (mode != 3) {
      it.fishBmp.Reset();
      it.fishMip.Reset();
    }
    if (mode != 4) {
      it.tunBmp.Reset();
      it.tunMip.Reset();
    }
    if (mode != 0) {
      it.lqR.Reset();
      it.lqG.Reset();
      it.lqB.Reset();
    }
    if (it.state == 1 || (it.state == 2 && !have)) {
      it.state = 0;
    }
  }
  SetWindowPos(C.hwnd, HWND_TOPMOST, C.position.x, C.position.y, C.size.cx,
               C.size.cy, SWP_NOACTIVATE);
  CarRequest();
}

// Asks for another layout (0 band, 1 hexagons, 2 spiral): the picker fades
// out, CarTick changes the window while nothing shows, and it fades back in.
void CarSwitchMode(int want) {
  CarouselState &C = g_car;
  if (!C.hwnd) {
    return;
  }
  const int now = CarMode();
  if (now == want) {
    if (C.switchTo >= 0) {
      // Changed its mind halfway: stay, fade back in.
      C.switchTo = -1;
      C.openStart = NowSeconds();
      C.openLen = 0.12;
    }
    return;
  }
  if (C.switchTo == want) {
    return;
  }
  C.switchTo = want;
  C.switchStart = NowSeconds();
}

// The keys line shared by the full-screen styles.
std::wstring CarHint(PCWSTR keys, int index) {
  return std::wstring(keys) + L"     Shift+Enter +lock     T transition: " +
         kTransitionNames[g_cfg.transition] +
         (UsesSubject(g_cfg.transition) ? L"     C Cutout" : L"") +
         (g_cfg.enableLiveWallpapers && index >= 0 &&
                  index < (int)g_car.paths.size() &&
                  IsVideoPath(g_car.paths[index])
              ? (g_liveMute.load() ? L"     M Unmute" : L"     M Mute")
              : L"") +
         L"     F next full-screen style     S normal styles" +
         (HasMultipleNavigableFolders() ? L"     N next folder" : L"") +
         L"     Esc close";
}

// The name pill at the bottom of a tile.
void FishBadge(ID2D1DCRenderTarget *target, ID2D1SolidColorBrush *brush,
               int index, float cx, float bottom, float maxW, float alpha) {
  CarouselState &C = g_car;
  if (alpha <= 0.02f || !C.chipSans) {
    return;
  }
  CarouselItem &item = C.items[index];
  if (item.badge.empty()) {
    std::wstring name = PathFindFileName(C.paths[index].c_str());
    const size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos && dot > 0) {
      name.resize(dot);
    }
    item.badge = name;
  }
  ComPtr<IDWriteTextLayout> layout;
  if (FAILED(C.dwrite->CreateTextLayout(
          item.badge.c_str(), (UINT32)item.badge.size(), C.chipSans.Get(),
          std::max(20.0f, maxW), 100.0f, layout.GetAddressOf()))) {
    return;
  }
  DWRITE_TEXT_METRICS m{};
  layout->GetMetrics(&m);
  const float w = std::min(m.width, maxW);
  const float padX = std::round(8 * C.scale);
  const float padY = std::round(3 * C.scale);
  const float h = m.height + 2 * padY;
  const D2D1_RECT_F rect{cx - w / 2 - padX, bottom - h, cx + w / 2 + padX,
                         bottom};
  brush->SetColor(D2D1::ColorF(0, 0, 0, 0.62f * alpha));
  target->FillRoundedRectangle({rect, h / 2, h / 2}, brush);
  brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f * alpha));
  target->DrawTextLayout({cx - w / 2, bottom - h + padY}, layout.Get(), brush);
}

// The fisheye grid: a tidy grid; tiles near the focus swell and push the
// others apart.
void CarDrawFish(float opacity) {
  CarouselState &C = g_car;
  if (!C.hwnd || !C.canvas.Begin(C.size)) {
    return;
  }
  ID2D1DCRenderTarget *target = C.canvas.target.Get();
  ComPtr<ID2D1SolidColorBrush> brush;
  target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.GetAddressOf());
  if (!brush || C.fishCols <= 0) {
    C.canvas.End(C.hwnd, C.position, 0);
    return;
  }
  const int n = CarCount();
  if ((int)C.fishShow.size() != n) {
    C.fishShow.assign(n, 0.0f);
  }
  HexSetDim(opacity);
  FishLayout();
  const float s = C.scale;
  const float peak = kFishPeak - 1.0f;
  const float fadeZone = std::round(70 * s);
  const float cornerR = std::round(14 * s);
  for (int pass = 0; pass < 2; pass++) { // the selected one last
    for (int r = 0; r < C.fishRows; r++) {
      const float cellH = C.fishH[r];
      const float cy = C.fishY[r] + cellH / 2;
      const float edge =
          std::clamp(std::min(cy, C.fishLabelY - cy) / fadeZone, 0.0f, 1.0f);
      if (edge <= 0.01f) {
        continue;
      }
      for (int c = 0; c < C.fishCols; c++) {
        const int i = r * C.fishCols + c;
        if (i >= n) {
          break;
        }
        if ((i == C.target) != (pass == 1)) {
          continue;
        }
        const float cx = C.fishX[c] + C.fishW[c] / 2;
        const float dist = (float)std::hypot(c - C.fishFc, r - C.fishFr);
        const float sc = std::min({1.0f + peak * FishGauss(dist),
                                   C.fishW[c] / C.fishTW, cellH / C.fishTH});
        CarouselItem &item = C.items[i];
        const float ease = 1.0f - std::pow(1.0f - C.fishShow[i], 3.0f);
        const float pop = sc * (0.93f + 0.07f * ease);
        const float w = C.fishTW * pop, h = C.fishTH * pop;
        const float a = edge * ease;
        const D2D1_RECT_F rect{cx - w / 2, cy - h / 2, cx + w / 2, cy + h / 2};
        const float rad = cornerR * (w / (float)C.fishBake.cx);
        if (!item.fishBmp || ease < 0.99f) {
          // The empty slot, until the picture pops in.
          const float ws = C.fishTW * sc, hs = C.fishTH * sc;
          brush->SetColor(D2D1::ColorF(0.03f, 0.04f, 0.08f,
                                       0.40f * edge * (1.0f - 0.6f * ease)));
          target->FillRoundedRectangle(
              {{cx - ws / 2, cy - hs / 2, cx + ws / 2, cy + hs / 2}, rad, rad},
              brush.Get());
        }
        if (!item.fishBmp || ease < 0.01f) {
          continue;
        }
        const float lift = std::clamp((sc - 1.1f) / peak, 0.0f, 1.0f);
        if (lift > 0.02f) {
          for (int k = 3; k >= 1; k--) {
            const float g = k * 4 * s;
            brush->SetColor(D2D1::ColorF(0, 0, 0, 0.10f * lift * a));
            target->FillRoundedRectangle(
                {{rect.left - g, rect.top - g + 6 * s, rect.right + g,
                  rect.bottom + g + 6 * s},
                 rad + g,
                 rad + g},
                brush.Get());
          }
        }
        ID2D1Bitmap *bmp = item.fishBmp.Get();
        if (item.fishMip && sc / kFishPeak < 0.6f) {
          bmp = item.fishMip.Get();
        }
        target->DrawBitmap(bmp, rect, a, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        const float dark =
            0.30f * (1.0f - std::clamp((sc - 1.0f) / peak, 0.0f, 1.0f)) * a;
        if (dark > 0.005f) {
          brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
          target->FillRoundedRectangle({rect, rad, rad}, brush.Get());
        }
        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.10f * a));
        target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(), 1.0f);
        if (i == C.target) {
          const float w2 = std::max(2.0f, 3.0f * s);
          brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * a));
          target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                       w2 * 4.0f);
          brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * a));
          target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                       w2 * 2.2f);
          brush->SetColor(D2D1::ColorF(1, 1, 1, a));
          target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(), w2);
          FishBadge(target, brush.Get(), i, cx,
                    rect.bottom - std::round(12 * s), w * 0.8f, a);
        }
      }
    }
  }
  const int index = C.target;
  const std::wstring label = CarItemLabel(index, n);
  const std::wstring hint =
      CarHint(L"\u2190 \u2191 \u2193 \u2192 select     wheel / drag scroll     "
              L"hover swell     Enter / click set",
              index);
  CarDrawOverlayPills(target, brush.Get(), label, hint, C.fishLabelY, s, 1.0f,
                      0.9f);
  C.canvas.End(C.hwnd, C.position,
               (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// The depth tunnel: frames on the walls of a corridor, the camera flies
// along it; the selected frame faces you at the end.
void CarDrawTunnel(float opacity) {
  CarouselState &C = g_car;
  if (!C.hwnd || !C.canvas.Begin(C.size)) {
    return;
  }
  ID2D1DCRenderTarget *target = C.canvas.target.Get();
  ComPtr<ID2D1SolidColorBrush> brush;
  ComPtr<ID2D1Layer> layer;
  target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.GetAddressOf());
  target->CreateLayer(nullptr, layer.GetAddressOf());
  if (!brush || !layer) {
    C.canvas.End(C.hwnd, C.position, 0);
    return;
  }
  HexSetDim(opacity);
  const float s = C.scale;
  const D2D1_POINT_2F vp = D2D1::Point2F(C.tunVx, C.tunVy);
  const float open = (float)std::clamp(C.tunClock / 0.9, 0.0, 1.0);
  const float fly = TunFly();
  const D2D1_MATRIX_3X2_F none = D2D1::Matrix3x2F::Identity();
  const float cornerR = std::round(10 * s);

  // Thin glowing lines of the corridor, converging on the vanishing point.
  {
    const D2D1_GRADIENT_STOP stops[3] = {
        {0.0f, D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.0f)},
        {0.45f, D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f)},
        {1.0f, D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.40f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    if (SUCCEEDED(target->CreateGradientStopCollection(
            stops, 3, collection.GetAddressOf()))) {
      for (int e = 0; e < 4; e++) {
        const float sx = (e & 1) ? 1.0f : -1.0f;
        const float sy = (e & 2) ? 1.0f : -1.0f;
        const D2D1_POINT_2F end = D2D1::Point2F(
            vp.x + sx * C.tunWall * 1.25f, vp.y + sy * C.tunWallHH * 1.25f);
        ComPtr<ID2D1LinearGradientBrush> lg;
        if (SUCCEEDED(target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(vp, end), collection.Get(),
                lg.GetAddressOf()))) {
          lg->SetOpacity(0.30f * open);
          target->DrawLine(vp, end, lg.Get(), std::max(4.0f, 7.0f * s));
          lg->SetOpacity(open);
          target->DrawLine(vp, end, lg.Get(), std::max(1.0f, 1.4f * s));
        }
      }
    }
  }

  const int base = (int)std::floor(C.tunScroll);
  for (int v = base + (int)kTunReach + 2; v >= base - 2; v--) { // far to near
    if (!TunValid(v)) {
      continue;
    }
    const float dd = (float)(v - C.tunScroll);
    const float d = dd + (dd >= -0.001f ? fly : 0.0f);
    TunQuad q;
    if (!TunnelPose(v, d, &q) || q.xR - q.xL < 2.0f) {
      continue;
    }
    const float left = std::min(q.xL, q.xR), right = std::max(q.xL, q.xR);
    const float top = std::min(q.tL, q.tR), bottom = std::max(q.bL, q.bR);
    if (right < -20 || left > C.size.cx + 20 || bottom < 0 || top > C.size.cy) {
      continue;
    }
    CarouselItem &item = C.items[TunIndex(v)];
    ID2D1Bitmap *bmp = item.tunBmp.Get();
    if (item.tunMip && (q.xR - q.xL) < 0.5f * C.tunHeroW) {
      bmp = item.tunMip.Get();
    }
    ComPtr<ID2D1PathGeometry> poly;
    ComPtr<ID2D1GeometrySink> sink;
    if (SUCCEEDED(C.d2d->CreatePathGeometry(poly.GetAddressOf())) &&
        SUCCEEDED(poly->Open(sink.GetAddressOf()))) {
      sink->BeginFigure(D2D1::Point2F(q.xL, q.tL), D2D1_FIGURE_BEGIN_FILLED);
      const D2D1_POINT_2F pts[3] = {{q.xR, q.tR}, {q.xR, q.bR}, {q.xL, q.bL}};
      sink->AddLines(pts, 3);
      sink->EndFigure(D2D1_FIGURE_END_CLOSED);
      sink->Close();
    } else {
      poly.Reset();
    }
    const float pad = 16 * s;
    target->PushLayer(
        D2D1::LayerParameters(
            D2D1::RectF(left - pad, top - pad, right + pad, bottom + pad),
            nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(),
            q.alpha),
        layer.Get());
    if (bmp) {
      const D2D1_SIZE_F bs = bmp->GetSize();
      const bool flat = q.hero > 0.999f;
      // Thin slices (about 3 px) with a perspective-correct picture, so
      // the sloped frame reads as one continuous surface, not steps.
      const int N =
          flat ? 1 : std::clamp((int)std::ceil((right - left) / 3.0f), 4, 220);
      float x0, t0, b0;
      TunnelEdge(v, d, 0.0f, q.hero, &x0, &t0, &b0);
      for (int j = 0; j < N; j++) {
        const float u0 = (float)j / N, u1 = (float)(j + 1) / N;
        float x1, t1, b1;
        TunnelEdge(v, d, u1, q.hero, &x1, &t1, &b1);
        const float w = x1 - x0;
        if (w > 0.01f) {
          const float cm = (t0 + t1 + b0 + b1) * 0.25f;
          const float hm = ((b0 - t0) + (b1 - t1)) * 0.5f;
          const float xm = (x0 + x1) * 0.5f;
          const float sh = ((t1 - t0) + (b1 - b0)) * 0.5f / w;
          // A little overlap hides seams; the picture is widened by
          // the same share so it stays continuous.
          const float over = j + 1 < N ? 1.25f : 0.0f;
          const float uo = std::min(1.0f, u1 + (u1 - u0) * over / w);
          target->SetTransform(
              D2D1::Matrix3x2F(1.0f, sh, 0.0f, 1.0f, 0.0f, -sh * xm));
          const D2D1_RECT_F dst{x0, cm - hm * 0.5f, x1 + over, cm + hm * 0.5f};
          const D2D1_RECT_F src{u0 * bs.width, 0, uo * bs.width, bs.height};
          target->DrawBitmap(bmp, dst, 1.0f,
                             D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
        }
        x0 = x1;
        t0 = t1;
        b0 = b1;
      }
      target->SetTransform(none);
    } else if (poly) {
      brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 0.85f));
      target->FillGeometry(poly.Get(), brush.Get());
    }
    if (poly) {
      if (q.dark > 0.01f) { // fog
        brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, q.dark));
        target->FillGeometry(poly.Get(), brush.Get());
      }
      brush->SetColor(D2D1::ColorF(0.75f, 0.9f, 1.0f, 0.16f * (1.0f - q.hero)));
      target->DrawGeometry(poly.Get(), brush.Get(), 1.0f);
    }
    const float ringK = q.hero * q.hero * q.hero * q.hero;
    if (ringK > 0.02f) { // the lit ring of the selected frame
      const D2D1_RECT_F rc{q.xL, q.tL, q.xR, q.bL};
      const float w2 = std::max(2.0f, 3.0f * s);
      brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * ringK));
      target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                   w2 * 4.0f);
      brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * ringK));
      target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                   w2 * 2.2f);
      brush->SetColor(D2D1::ColorF(1, 1, 1, ringK));
      target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(), w2);
    }
    target->PopLayer();
  }

  const int index = CarIndex(C.target);
  const std::wstring label = CarItemLabel(index, CarCount());
  const std::wstring hint =
      CarHint(L"\u2190 \u2191 \u2193 \u2192 / wheel fly     click a frame to "
              L"select, again to set     Enter set",
              index);
  CarDrawOverlayPills(target, brush.Get(), label, hint, C.tunLabelY, s, open,
                      0.9f);
  C.canvas.End(C.hwnd, C.position,
               (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

constexpr float kCoverSlicePx =
    4.5f; // a slice's width (smaller = smoother, heavier)
constexpr float kCoverRefl = 0.42f; // reflection height (share of the card's)

// A card of the Coverflow style (also while another style changes into it):
// turned about its vertical axis with true perspective, drawn in thin slices,
// with its reflection on the floor under it. It is all drawn in the card's own
// frame and then moved by `turn` (the fan's tilt, the slant's lean), so it
// blends with the other styles.
void CarCoverCard(ID2D1DCRenderTarget *target, ID2D1SolidColorBrush *brush,
                  ID2D1Layer *layer, const CarouselItem &item,
                  const CardPose &pose, const D2D1::Matrix3x2F &turn,
                  float radius, float frameW, float glow, float slant,
                  float places) {
  CarouselState &C = g_car;
  const float cf = (float)C.cfMix;
  const float hw = pose.w / 2, hh = pose.h / 2;
  const float hz = C.cvCy;         // the horizon (eye level)
  const float offY = pose.cy - hz; // the card's middle, below it
  const float cosY = std::cos(pose.yaw), sinY = std::sin(pose.yaw);
  const float F = 2.4f * C.cvW; // camera distance
  const D2D1::Matrix3x2F none = D2D1::Matrix3x2F::Identity();
  // A point of the card (x across, y down, from its middle) on the screen.
  auto place = [&](float x, float y, float *sx, float *sy) {
    const float f = F / (F + x * sinY);
    *sx = pose.cx + x * cosY * f;
    *sy = hz + (offY + y) * f;
  };

  // The card's outline (rounded corners, in perspective).
  ComPtr<ID2D1PathGeometry> path;
  ComPtr<ID2D1GeometrySink> sink;
  if (FAILED(C.d2d->CreatePathGeometry(path.GetAddressOf())) ||
      FAILED(path->Open(sink.GetAddressOf()))) {
    return;
  }
  const float r = std::min(radius, std::min(hw, hh));
  bool first = true;
  for (int c = 0; c < 4; c++) {
    const float cxs = (c == 0 || c == 3) ? 1.0f : -1.0f;
    const float cys = c < 2 ? 1.0f : -1.0f;
    for (int k = 0; k <= 6; k++) {
      const float a = (90.0f * c + 90.0f * k / 6.0f) * kPi / 180.0f;
      float px, py;
      place(cxs * (hw - r) + r * std::cos(a), cys * (hh - r) + r * std::sin(a),
            &px, &py);
      if (first) {
        sink->BeginFigure(D2D1::Point2F(px, py), D2D1_FIGURE_BEGIN_FILLED);
        first = false;
      } else {
        sink->AddLine(D2D1::Point2F(px, py));
      }
    }
  }
  sink->EndFigure(D2D1_FIGURE_END_CLOSED);
  sink->Close();
  ComPtr<ID2D1TransformedGeometry> clip;
  if (FAILED(C.d2d->CreateTransformedGeometry(path.Get(), &turn,
                                              clip.GetAddressOf()))) {
    return;
  }

  // The picture's part that fills the card.
  float srcX = 0, srcY = 0, srcW = 1, srcH = 1;
  if (item.bitmap) {
    const D2D1_SIZE_F bs = item.bitmap->GetSize();
    const float aspect = pose.w / pose.h;
    if (bs.width / bs.height > aspect) {
      srcH = bs.height;
      srcW = srcH * aspect;
    } else {
      srcW = bs.width;
      srcH = srcW / aspect;
    }
    srcX = (bs.width - srcW) / 2;
    srcY = (bs.height - srcH) / 2;
  }

  const int N =
      std::fabs(sinY) < 0.02f
          ? 1
          : std::clamp((int)std::ceil(pose.w * std::fabs(cosY) / kCoverSlicePx),
                       4, 160);
  // Thin slices (the picture mapped with perspective); `reflect`: the
  // bottom of the picture, flipped under the card's bottom edge.
  auto slices = [&](bool reflect) {
    if (!item.bitmap) {
      return;
    }
    const int n = reflect && N > 1 ? std::max(3, N / 2) : N;
    float x0, t0, b0, unused;
    place(-hw, -hh, &x0, &t0);
    place(-hw, hh, &unused, &b0);
    for (int j = 0; j < n; j++) {
      const float u0 = (float)j / n, u1 = (float)(j + 1) / n;
      float x1, t1, b1;
      place(-hw + u1 * pose.w, -hh, &x1, &t1);
      place(-hw + u1 * pose.w, hh, &unused, &b1);
      const float w = x1 - x0;
      if (w > 0.01f) {
        const float cm = (t0 + t1 + b0 + b1) * 0.25f;
        const float hm = ((b0 - t0) + (b1 - t1)) * 0.5f;
        const float xm = (x0 + x1) * 0.5f;
        const float sh = ((t1 - t0) + (b1 - b0)) * 0.5f / w;
        // A little overlap hides seams; the picture is widened by the
        // same share so it stays continuous.
        const float over = j + 1 < n ? 1.25f : 0.0f;
        const float uo = std::min(1.0f, u1 + (u1 - u0) * over / w);
        D2D1::Matrix3x2F m(1.0f, sh, 0.0f, 1.0f, 0.0f, -sh * xm);
        float yTop = cm - hm * 0.5f;
        const float yBot = cm + hm * 0.5f;
        float sY0 = srcY;
        if (reflect) {
          yTop = yBot - hm * kCoverRefl;
          sY0 = srcY + srcH * (1.0f - kCoverRefl);
          m = D2D1::Matrix3x2F::Scale(1.0f, -1.0f, D2D1::Point2F(xm, yBot)) * m;
        }
        target->SetTransform(m * turn);
        const D2D1_RECT_F dst{x0, yTop, x1 + over, yBot};
        const D2D1_RECT_F src{srcX + u0 * srcW, sY0, srcX + uo * srcW,
                              srcY + srcH};
        target->DrawBitmap(item.bitmap.Get(), dst, 1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
      }
      x0 = x1;
      t0 = t1;
      b0 = b1;
    }
    target->SetTransform(none);
  };

  // The card.
  target->SetTransform(none);
  target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), clip.Get(),
                                          D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                          D2D1::IdentityMatrix(), pose.alpha),
                    layer);
  if (item.bitmap) {
    slices(false);
  } else {
    target->SetTransform(turn);
    brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 1));
    target->FillGeometry(path.Get(), brush);
    target->SetTransform(none);
  }
  // Shade: the sides are darker, and a turned card gets darker toward its
  // far edge.
  {
    const float sideShade = (0.35f + 0.2f * slant) * (1.0f - cf) + 0.18f * cf;
    const float base = (1.0f - pose.closeness) * sideShade;
    const float k = std::min(1.0f, std::fabs(sinY) * 1.2f);
    const float nearA = base * (1.0f - 0.3f * k);
    const float farA = std::min(0.8f, base + 0.30f * std::fabs(sinY));
    const float aL = pose.yaw > 0 ? nearA : farA;
    const float aR = pose.yaw > 0 ? farA : nearA;
    if (aL > 0.005f || aR > 0.005f) {
      const D2D1_GRADIENT_STOP stops[2] = {
          {0.0f, D2D1::ColorF(0.01f * slant, 0.02f * slant, 0.05f * slant, aL)},
          {1.0f,
           D2D1::ColorF(0.01f * slant, 0.02f * slant, 0.05f * slant, aR)}};
      ComPtr<ID2D1GradientStopCollection> collection;
      ComPtr<ID2D1LinearGradientBrush> shade;
      const float half = hw * std::fabs(cosY);
      if (SUCCEEDED(target->CreateGradientStopCollection(
              stops, 2, collection.GetAddressOf())) &&
          SUCCEEDED(target->CreateLinearGradientBrush(
              D2D1::LinearGradientBrushProperties(
                  D2D1::Point2F(pose.cx - half, 0),
                  D2D1::Point2F(pose.cx + half, 0)),
              collection.Get(), shade.GetAddressOf()))) {
        target->SetTransform(turn);
        target->FillGeometry(path.Get(), shade.Get());
        target->SetTransform(none);
      }
    }
  }
  // The middle card's frame (white, with a soft icy glow).
  if (pose.closeness > 0.05f) {
    const float cr = 1 + (0.55f - 1) * glow;
    const float cg = 1 + (0.85f - 1) * glow;
    target->SetTransform(turn);
    if (glow > 0.01f) {
      brush->SetColor(D2D1::ColorF(cr, cg, 1, 0.22f * glow * pose.closeness));
      target->DrawGeometry(path.Get(), brush, frameW * 7.0f);
    }
    brush->SetColor(D2D1::ColorF(cr, cg, 1, pose.closeness * pose.closeness));
    target->DrawGeometry(path.Get(), brush, frameW * 2.0f);
    target->SetTransform(none);
  }
  target->PopLayer();

  // The reflection: the bottom of the picture, flipped, fading away down.
  const float refl = cf * pose.alpha * (0.45f + 0.55f * pose.closeness) *
                     0.42f * std::clamp((4.5f - places) / 2.0f, 0.0f, 1.0f);
  if (refl > 0.01f && item.bitmap) {
    const float yb = hz + offY + hh; // the bottom edge, at the middle
    const D2D1_GRADIENT_STOP stops[3] = {
        {0.0f, D2D1::ColorF(0, 0, 0, refl)},
        {0.45f, D2D1::ColorF(0, 0, 0, refl * 0.30f)},
        {1.0f, D2D1::ColorF(0, 0, 0, 0.0f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1LinearGradientBrush> fade;
    if (SUCCEEDED(target->CreateGradientStopCollection(
            stops, 3, collection.GetAddressOf())) &&
        SUCCEEDED(target->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(
                D2D1::Point2F(0, yb),
                D2D1::Point2F(0, yb + 2 * hh * kCoverRefl)),
            collection.Get(), fade.GetAddressOf()))) {
      target->SetTransform(none);
      target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                              D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                              D2D1::IdentityMatrix(), 1.0f,
                                              fade.Get()),
                        layer);
      slices(true);
      target->SetTransform(none);
      target->PopLayer();
    }
  }
}

// Three copies of a picture, one colour channel each, with alpha 0: drawn
// over each other they ADD up, so shifting them splits the colours.
void LqBakeChannels(CarouselItem &item, IWICBitmapSource *source) {
  CarouselState &C = g_car;
  UINT w = 0, h = 0;
  if (!C.canvas.target || !source || FAILED(source->GetSize(&w, &h)) || !w ||
      !h) {
    return;
  }
  std::vector<uint32_t> px((size_t)w * h);
  if (FAILED(source->CopyPixels(nullptr, w * 4, (UINT)(px.size() * 4),
                                (BYTE *)px.data()))) {
    return;
  }
  ComPtr<ID2D1Bitmap> *outs[3] = {&item.lqB, &item.lqG, &item.lqR};
  std::vector<uint32_t> ch(px.size());
  for (int k = 0; k < 3; k++) {
    const int shift = k * 8; // B, G, R of a BGRA pixel
    for (size_t i = 0; i < px.size(); i++) {
      ch[i] = px[i] & (0xFFu << shift);
    }
    outs[k]->Reset();
    C.canvas.target->CreateBitmap(
        D2D1::SizeU(w, h), ch.data(), w * 4,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                 D2D1_ALPHA_MODE_PREMULTIPLIED),
                               96.0f, 96.0f),
        outs[k]->GetAddressOf());
  }
  if (!item.lqR || !item.lqG || !item.lqB) {
    item.lqR.Reset();
    item.lqG.Reset();
    item.lqB.Reset();
  }
}

// One Liquid card (also while another style glides into / out of it). The
// card is cut into horizontal strips; each strip is sheared so that the
// card's edges follow  lean + bend + wave  continuously. The speed of the
// scroll gives the bend (the middle of the card lags behind) and the RGB split.
void LqDrawCard(ID2D1DCRenderTarget *target, ID2D1SolidColorBrush *brush,
                ID2D1Layer *layer, CarouselItem &item, int index,
                const CardPose &pose, float d, float flatRadius, float slant,
                float deck, float gk) {
  CarouselState &C = g_car;
  const float s = C.scale;
  const float lm = (float)C.lqMix;
  const float W = pose.w, H = pose.h;
  if (W < 2.0f || H < 2.0f) {
    return;
  }
  const float top = pose.cy - H * 0.5f;
  const float bottom = pose.cy + H * 0.5f;
  const float cy = pose.cy;
  const D2D1::Matrix3x2F none = D2D1::Matrix3x2F::Identity();
  const D2D1::Matrix3x2F rot =
      D2D1::Matrix3x2F::Rotation(pose.angle, D2D1::Point2F(pose.cx, pose.cy));

  // Speed (clamped) -> one smooth C-curve, a barrel pinch, a border fade
  // and the RGB dispersion (all fade out with the style, all 0 when the
  // row is still).
  const float vel = (float)C.lqVel;
  const float velC = std::clamp(vel, -kLqVelMax, kLqVelMax);
  const float bendN = std::tanh(velC / 5.0f) * lm;
  const float chromN = std::min(1.0f, std::fabs(velC) / kLqVelRef) * lm;
  const float chromaPx = (velC < 0 ? -1.0f : 1.0f) * chromN * kLqSplit * s;
  // Lens: the dispersion is a bit stronger on the cards farther from the
  // middle of the screen.
  const float lensK =
      0.6f + 0.4f * std::min(1.0f, std::fabs(pose.cx - C.size.cx * 0.5f) /
                                       (C.size.cx * 0.35f));
  // The bend is measured against the MIDDLE card's size and place, the same
  // for every card, so neighbours always shift together and never collide.
  const float bendAmp = kLqBend * C.lqH * bendN;
  const float curveTop = C.lqCy - C.lqH * 0.5f;
  const float skew = pose.skew;
  // How far the card is moved sideways at height y: the lean plus the
  // C-curve, sin(PI * v), nothing else.
  auto shiftAt = [&](float y) {
    const float v = std::clamp((y - curveTop) / C.lqH, 0.0f, 1.0f);
    return skew * (cy - y) + bendAmp * std::sin(kPi * v);
  };

  // Strip boundaries (whole pixels). At rest the shape is a plain
  // parallelogram, so one strip is exact and cheap.
  const bool bending = std::fabs(bendAmp) > 0.5f;
  const int N = bending ? std::clamp((int)std::ceil(H / 24.0f), 8, 18) : 1;
  std::vector<float> yb((size_t)N + 1);
  for (int k = 0; k <= N; k++) {
    yb[(size_t)k] = std::round(top + H * (float)k / (float)N);
  }
  yb[0] = std::floor(top);
  yb[(size_t)N] = std::ceil(bottom);
  for (int k = 1; k <= N; k++) {
    if (yb[(size_t)k] <= yb[(size_t)k - 1]) {
      yb[(size_t)k] = yb[(size_t)k - 1] + 1.0f;
    }
  }

  // The outline: rounded corners, and the sides follow the bend.
  const float r = std::max(
      1.0f, std::min({flatRadius * (1.0f - lm) + std::round(13 * s) * lm,
                      W * 0.5f, H * 0.5f}));
  struct Pt {
    float y, inset;
  };
  std::vector<Pt> pts;
  const int arc = 8;
  for (int i = 0; i <= arc; i++) {
    const float th = kPi * 0.5f * (float)i / (float)arc;
    pts.push_back({top + r * (1.0f - std::cos(th)), r * (1.0f - std::sin(th))});
  }
  for (int k = 1; k < N; k++) {
    const float y = yb[(size_t)k];
    if (y > top + r + 0.5f && y < bottom - r - 0.5f) {
      pts.push_back({y, 0.0f});
    }
  }
  for (int i = arc; i >= 0; i--) {
    const float th = kPi * 0.5f * (float)i / (float)arc;
    pts.push_back(
        {bottom - r * (1.0f - std::cos(th)), r * (1.0f - std::sin(th))});
  }
  const float xlBase = pose.cx - W * 0.5f;
  const float xrBase = pose.cx + W * 0.5f;
  ComPtr<ID2D1PathGeometry> poly;
  ComPtr<ID2D1GeometrySink> sink;
  if (FAILED(C.d2d->CreatePathGeometry(poly.GetAddressOf())) ||
      FAILED(poly->Open(sink.GetAddressOf()))) {
    return;
  }
  // Barrel pinch: the outline is squeezed towards the card's middle line,
  // more the farther it is from the screen's centre (one lens warp for the
  // whole ribbon, so neighbours stay in step). It only moves the outline
  // inwards, so the picture always covers it.
  const float halfScreen = C.size.cx * 0.5f;
  const float pinchK = kLqPinch * std::fabs(bendN);
  auto squeeze = [&](float xn, float y) {
    const float q = std::min(1.0f, std::fabs(xn - halfScreen) / halfScreen);
    return cy + (y - cy) * (1.0f - pinchK * q * q);
  };
  const float ua = r / W, ub = 1.0f - r / W;
  const int M =
      (pinchK > 0.004f && ub > ua) ? std::clamp((int)(W / 40.0f), 2, 10) : 0;
  // Left side down, bottom edge across, right side up, top edge back.
  for (size_t i = 0; i < pts.size(); i++) {
    const float yy = squeeze(xlBase + pts[i].inset, pts[i].y);
    const D2D1_POINT_2F p =
        D2D1::Point2F(xlBase + shiftAt(yy) + pts[i].inset, yy);
    if (i == 0) {
      sink->BeginFigure(p, D2D1_FIGURE_BEGIN_FILLED);
    } else {
      sink->AddLine(p);
    }
  }
  for (int k = 1; k < M; k++) { // bottom edge, left to right
    const float xn = xlBase + (ua + (ub - ua) * (float)k / M) * W;
    const float yy = squeeze(xn, bottom);
    sink->AddLine(D2D1::Point2F(xn + shiftAt(yy), yy));
  }
  for (size_t i = pts.size(); i-- > 0;) {
    const float yy = squeeze(xrBase - pts[i].inset, pts[i].y);
    sink->AddLine(D2D1::Point2F(xrBase + shiftAt(yy) - pts[i].inset, yy));
  }
  for (int k = M - 1; k >= 1; k--) { // top edge, right to left
    const float xn = xlBase + (ua + (ub - ua) * (float)k / M) * W;
    const float yy = squeeze(xn, top);
    sink->AddLine(D2D1::Point2F(xn + shiftAt(yy), yy));
  }
  sink->EndFigure(D2D1_FIGURE_END_CLOSED);
  sink->Close();
  ComPtr<ID2D1TransformedGeometry> clip;
  if (FAILED(C.d2d->CreateTransformedGeometry(poly.Get(), &rot,
                                              clip.GetAddressOf()))) {
    return;
  }

  ID2D1Bitmap *img = item.bitmap.Get();
  const bool split = img && std::fabs(d) < 2.6f &&
                     std::fabs(chromaPx) >= 0.6f && item.lqR && item.lqG &&
                     item.lqB;

  // The card.
  target->SetTransform(none);
  target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), clip.Get(),
                                          D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                          D2D1::IdentityMatrix(), pose.alpha),
                    layer);
  target->SetTransform(rot);
  brush->SetColor(split ? D2D1::ColorF(0, 0, 0, 1)
                        : D2D1::ColorF(0.10f, 0.11f, 0.14f, 1));
  target->FillGeometry(poly.Get(), brush);
  if (img) {
    // The picture keeps one size (cut to fill the card), so a narrow card
    // is a window onto its centre and is never squeezed.
    const D2D1_SIZE_F bs = img->GetSize();
    const float f = std::max(W / bs.width, H / bs.height);
    const float halfSrcW = W * 0.5f / f;
    const float sx0 = std::max(0.0f, bs.width * 0.5f - halfSrcW);
    const float sx1 = std::min(bs.width, bs.width * 0.5f + halfSrcW);
    ID2D1Bitmap *chans[3] = {item.lqR.Get(), item.lqG.Get(), item.lqB.Get()};
    for (int k = 0; k < N; k++) {
      const float y0 = yb[(size_t)k], y1 = yb[(size_t)k + 1];
      const float S0 = shiftAt(y0), S1 = shiftAt(y1);
      const float sh = (S1 - S0) / (y1 - y0);
      target->SetTransform(
          D2D1::Matrix3x2F(1.0f, 0.0f, sh, 1.0f, S0 - sh * y0, 0.0f) * rot);
      const float sy0 =
          std::clamp(bs.height * 0.5f + (y0 - cy) / f, 0.0f, bs.height);
      const float sy1 =
          std::clamp(bs.height * 0.5f + (y1 - cy) / f, 0.0f, bs.height);
      if (sy1 - sy0 < 0.01f) {
        continue;
      }
      const D2D1_RECT_F src{sx0, sy0, sx1, sy1};
      if (!split) {
        target->DrawBitmap(img, D2D1::RectF(xlBase, y0, xrBase, y1), 1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
      } else {
        // The offset follows the arc's slope (steepest near the top
        // and bottom, where the edges bend most) and the lens factor,
        // so the fringe curves with the card and is 0 when still.
        const float vm =
            std::clamp(((y0 + y1) * 0.5f - curveTop) / C.lqH, 0.0f, 1.0f);
        const float o =
            chromaPx * (0.30f + 0.70f * std::fabs(std::cos(kPi * vm))) * lensK;
        const float offs[3] = {-o, 0.0f, o};
        for (int j = 0; j < 3; j++) {
          target->DrawBitmap(
              chans[j], D2D1::RectF(xlBase + offs[j], y0, xrBase + offs[j], y1),
              1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
        }
      }
    }
  }
  // The side cards are darker.
  {
    const float depth = std::clamp(std::fabs(d) - 1.0f, 0.0f, 4.0f);
    const float darkA =
        std::min(0.85f, (1.0f - pose.closeness) * (0.35f * (1.0f - lm) +
                                                   0.50f * lm + 0.2f * slant) +
                            0.10f * deck * depth);
    if (darkA > 0.005f) {
      target->SetTransform(rot);
      brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, darkA));
      target->FillGeometry(poly.Get(), brush);
    }
  }
  target->SetTransform(none);
  target->PopLayer();

  // The thin frame of the middle card.
  if (pose.closeness > 0.05f) {
    // The border fades out while the row whips and returns as it settles.
    const float vf = std::min(1.0f, std::fabs(vel) / kLqBorderVel);
    const float borderK = 1.0f - lm * vf * vf * (3.0f - 2.0f * vf);
    const float k = pose.closeness * pose.closeness * pose.alpha * borderK;
    const float flatFrame = std::max(2.0f - 0.5f * slant,
                                     std::round(3 * s * (1.0f - 0.5f * slant)));
    const float fw = flatFrame * (1.0f - lm) + std::max(1.5f, 1.5f * s) * lm;
    const float cr = 1 + (0.55f - 1) * gk;
    const float cg = 1 + (0.85f - 1) * gk;
    target->SetTransform(rot);
    if (gk > 0.01f) {
      brush->SetColor(D2D1::ColorF(cr, cg, 1, 0.22f * gk * k));
      target->DrawGeometry(poly.Get(), brush, fw * 3.5f);
    }
    brush->SetColor(D2D1::ColorF(cr, cg, 1, k));
    target->DrawGeometry(poly.Get(), brush, fw);
    target->SetTransform(none);
  }

  // File name (bottom left) and type badge (top left) on the middle card.
  const float lc = std::clamp((pose.closeness - 0.5f) * 2.0f, 0.0f, 1.0f);
  const float la = lc * lc * pose.alpha * lm;
  if (la > 0.02f && C.chipSans && C.chipSmall && index >= 0 &&
      index < CarCount()) {
    const std::wstring &path = C.paths[index];
    const std::wstring name = PathFindFileName(path.c_str());
    const float mg = std::round(14 * s);
    const float padX = std::round(9 * s);
    const float padY = std::round(4 * s);
    const float maxTextW = std::max(20.0f, W * 0.7f - mg);
    target->SetTransform(rot);
    ComPtr<IDWriteTextLayout> nameL;
    C.dwrite->CreateTextLayout(name.c_str(), (UINT32)name.size(),
                               C.chipSans.Get(), maxTextW, 100.0f,
                               nameL.GetAddressOf());
    if (nameL) {
      DWRITE_TEXT_METRICS tm{};
      nameL->GetMetrics(&tm);
      const float ph = tm.height + 2 * padY;
      const float py1 = bottom - mg;
      const float px0 = xlBase + shiftAt(py1 - ph * 0.5f) + mg;
      const D2D1_RECT_F rc{px0, py1 - ph,
                           px0 + std::min(tm.width, maxTextW) + 2 * padX, py1};
      brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.03f, 0.62f * la));
      target->FillRoundedRectangle({rc, ph / 2, ph / 2}, brush);
      brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f * la));
      target->DrawTextLayout({px0 + padX, py1 - ph + padY}, nameL.Get(), brush);
    }
    PCWSTR dot = PathFindExtension(path.c_str());
    std::wstring ext = dot && *dot ? dot + 1 : L"";
    for (auto &ch : ext) {
      ch = (wchar_t)towupper(ch);
    }
    ComPtr<IDWriteTextLayout> extL;
    if (!ext.empty()) {
      C.dwrite->CreateTextLayout(ext.c_str(), (UINT32)ext.size(),
                                 C.chipSmall.Get(), 200.0f, 50.0f,
                                 extL.GetAddressOf());
    }
    if (extL) {
      DWRITE_TEXT_METRICS tm{};
      extL->GetMetrics(&tm);
      float cr = 0.7f, cg = 0.7f, cb = 0.75f;
      ExtensionBadgeColor(ext, &cr, &cg, &cb);
      const float bpx = std::round(6 * s), bpy = std::round(2 * s);
      const float bh = tm.height + 2 * bpy;
      const float by = top + mg;
      const float bx = xlBase + shiftAt(by + bh * 0.5f) + mg;
      const D2D1_RECT_F rc{bx, by, bx + tm.width + 2 * bpx, by + bh};
      brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.03f, 0.55f * la));
      target->FillRoundedRectangle({rc, std::round(4 * s), std::round(4 * s)},
                                   brush);
      brush->SetColor(D2D1::ColorF(cr, cg, cb, la));
      target->DrawTextLayout({bx + bpx, by + bpy}, extL.Get(), brush);
    }
    target->SetTransform(none);
  }
}

void CarDraw(float opacity) {
  CarouselState &C = g_car;
  if (C.hex) {
    CarDrawHex(opacity);
    return;
  }
  if (C.spiral) {
    CarDrawSpiral(opacity);
    return;
  }
  if (C.fish) {
    CarDrawFish(opacity);
    return;
  }
  if (C.tun) {
    CarDrawTunnel(opacity);
    return;
  }
  if (!C.hwnd || !C.canvas.Begin(C.size)) {
    return;
  }
  ID2D1DCRenderTarget *target = C.canvas.target.Get();
  ComPtr<ID2D1SolidColorBrush> brush;
  ComPtr<ID2D1Layer> layer;
  target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.GetAddressOf());
  target->CreateLayer(nullptr, layer.GetAddressOf());
  if (!brush || !layer) {
    C.canvas.End(C.hwnd, C.position, 0);
    return;
  }
  // The fan opens: cards rise and spread out a little while fading in.
  C.spread = 0.7f + 0.3f * opacity;
  const float s = C.scale;
  const float m = (float)C.styleMix;
  const float slant = (float)C.slantMix;
  const float deck = (float)C.dkMix;
  const float flow = (float)C.flMix;
  // 1 only in the Cards style (narrow layout, no lean).
  const float cardsK = std::clamp(slant - (float)C.leanMix, 0.0f, 1.0f);
  const float baseRadius = std::round(10 * s);
  const D2D1_MATRIX_3X2_F none = D2D1::Matrix3x2F::Identity();

  // Coverflow: a soft glow on the floor under the middle card.
  if (C.cfMix > 0.01) {
    const float k = (float)C.cfMix * opacity;
    const D2D1_POINT_2F mid =
        D2D1::Point2F(C.size.cx / 2.0f, C.cvCy + C.cvH / 2);
    const float rx = C.cvW * 0.95f, ry = C.cvH * 0.22f;
    const D2D1_GRADIENT_STOP stops[2] = {
        {0.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.22f * k)},
        {1.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.0f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1RadialGradientBrush> floorGlow;
    if (SUCCEEDED(target->CreateGradientStopCollection(
            stops, 2, collection.GetAddressOf())) &&
        SUCCEEDED(target->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties(mid, D2D1::Point2F(0, 0), rx,
                                                ry),
            collection.Get(), floorGlow.GetAddressOf()))) {
      target->FillEllipse(D2D1::Ellipse(mid, rx, ry), floorGlow.Get());
    }
  }

  // From the farthest to the nearest, so the middle one is over the rest.
  const int base = (int)std::floor(C.scroll);
  std::vector<std::pair<float, int>> order;
  for (int v = base - 6; v <= base + 7; v++) {
    if (CarValid(v)) {
      order.push_back({(float)std::fabs(v - C.scroll), v});
    }
  }
  std::sort(order.begin(), order.end(),
            [](const auto &a, const auto &b) { return a.first > b.first; });

  // Liquid: the whole row fades out toward the left / right edges (the fade
  // grows with the style, so changing style stays smooth).
  ComPtr<ID2D1Layer> edgeLayer;
  ComPtr<ID2D1GradientStopCollection> edgeStops;
  ComPtr<ID2D1LinearGradientBrush> edgeBrush;
  bool edgeFade = false;
  if (C.lqMix > 0.01) {
    const float ea = 1.0f - (float)C.lqMix;
    const D2D1_GRADIENT_STOP stops[6] = {{0.0f, D2D1::ColorF(0, 0, 0, ea)},
                                         {0.05f, D2D1::ColorF(0, 0, 0, ea)},
                                         {0.20f, D2D1::ColorF(0, 0, 0, 1.0f)},
                                         {0.80f, D2D1::ColorF(0, 0, 0, 1.0f)},
                                         {0.95f, D2D1::ColorF(0, 0, 0, ea)},
                                         {1.0f, D2D1::ColorF(0, 0, 0, ea)}};
    if (SUCCEEDED(target->CreateGradientStopCollection(
            stops, 6, edgeStops.GetAddressOf())) &&
        SUCCEEDED(target->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(
                D2D1::Point2F(0, 0), D2D1::Point2F((float)C.size.cx, 0)),
            edgeStops.Get(), edgeBrush.GetAddressOf())) &&
        SUCCEEDED(target->CreateLayer(nullptr, edgeLayer.GetAddressOf()))) {
      target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                              D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                              D2D1::IdentityMatrix(), 1.0f,
                                              edgeBrush.Get()),
                        edgeLayer.Get());
      edgeFade = true;
    }
  }
  for (const auto &entry : order) {
    const int v = entry.second;
    const CardPose pose = CarPose((float)(v - C.scroll));
    const float rad = pose.angle * kPi / 180;
    const float halfX = std::fabs(pose.w / 2 * std::cos(rad)) +
                        std::fabs(pose.h / 2 * std::sin(rad)) +
                        std::fabs(pose.skew * pose.h / 2);
    if (pose.alpha < 0.01f || pose.cx + halfX < 0 ||
        pose.cx - halfX > C.size.cx) {
      continue;
    }
    CarouselItem &item = C.items[CarIndex(v)];
    const D2D1_RECT_F rect{pose.cx - pose.w / 2, pose.cy - pose.h / 2,
                           pose.cx + pose.w / 2, pose.cy + pose.h / 2};
    // (Slant cards have nearly square corners.)
    const float radius =
        baseRadius *
        (1.0f - 0.7f * std::clamp(pose.skew / kSlantK, 0.0f, 1.0f));
    const D2D1_ROUNDED_RECT rounded{rect, radius, radius};
    // Lean (shear around the card's middle line), then turn.
    const D2D1::Matrix3x2F lean(1.0f, 0.0f, -pose.skew, 1.0f,
                                pose.skew * pose.cy, 0.0f);
    // `straight` only turns (for the pictures); `turn` also leans (for
    // the card's shape, its shade and its frame).
    const D2D1::Matrix3x2F straight =
        D2D1::Matrix3x2F::Rotation(pose.angle, D2D1::Point2F(pose.cx, pose.cy));
    const D2D1_MATRIX_3X2_F turn = lean * straight;

    // A soft shadow under the card (fan and deck).
    const float shadowK = std::max({m, deck, flow});
    if (shadowK > 0.01f) {
      target->SetTransform(turn);
      for (int i = 3; i >= 1; i--) {
        const float grow = i * 4 * s;
        brush->SetColor(D2D1::ColorF(0, 0, 0, 0.10f * shadowK * pose.alpha));
        target->FillRoundedRectangle(
            {{rect.left - grow, rect.top - grow + 6 * s, rect.right + grow,
              rect.bottom + grow + 6 * s},
             radius + grow,
             radius + grow},
            brush.Get());
      }
      target->SetTransform(none);
    }

    // Coverflow (or on its way): the card turned in perspective, with its
    // reflection.
    const bool persp = C.cfMix > 0.002 || std::fabs(pose.yaw) > 0.002f;
    if (persp) {
      CarCoverCard(
          target, brush.Get(), layer.Get(), item, pose, lean * straight, radius,
          std::max(2.0f - 0.5f * slant,
                   std::round(3 * s * (1.0f - 0.5f * slant))),
          std::max(m, (float)C.cfMix), slant, (float)std::fabs(v - C.scroll));
    } else if (C.lqMix > 0.002) {
      // Liquid (or on its way): bends and splits with the scroll's speed.
      LqDrawCard(target, brush.Get(), layer.Get(), item, CarIndex(v), pose,
                 (float)(v - C.scroll), radius, slant, deck,
                 std::max({m, deck, flow}));
    } else {
      // The card, cut to its rounded (and turned) shape.
      ComPtr<ID2D1RoundedRectangleGeometry> clip;
      ComPtr<ID2D1TransformedGeometry> clipTurned;
      if (FAILED(C.d2d->CreateRoundedRectangleGeometry(rounded,
                                                       clip.GetAddressOf())) ||
          FAILED(C.d2d->CreateTransformedGeometry(clip.Get(), &turn,
                                                  clipTurned.GetAddressOf()))) {
        continue;
      }
      target->PushLayer(
          D2D1::LayerParameters(D2D1::InfiniteRect(), clipTurned.Get(),
                                D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                D2D1::IdentityMatrix(), pose.alpha),
          layer.Get());
      target->SetTransform(turn);
      brush->SetColor(D2D1::ColorF(0.1f, 0.1f, 0.12f, 1));
      target->FillRectangle(rect, brush.Get());
      if (item.bitmap) {
        // Cut to fill. The picture stays straight: only the card's shape
        // leans, so it must cover the leaning frame's full width.
        const float reachW = pose.w + std::fabs(pose.skew) * pose.h;
        const D2D1_SIZE_F size = item.bitmap->GetSize();
        const float scale = std::max(reachW / size.width, pose.h / size.height);
        const float w = size.width * scale;
        const float h = size.height * scale;
        target->SetTransform(straight);
        target->DrawBitmap(item.bitmap.Get(),
                           {pose.cx - w / 2, pose.cy - h / 2, pose.cx + w / 2,
                            pose.cy + h / 2},
                           1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        target->SetTransform(turn);
      }
      // The ones at the sides are a bit darker (in the deck, the deeper in
      // the stack, the darker).
      if (pose.closeness < 1) {
        const float depth =
            std::clamp((float)std::fabs(v - C.scroll) - 1.0f, 0.0f, 4.0f);
        brush->SetColor(D2D1::ColorF(
            0.01f * slant, 0.02f * slant, 0.06f * slant,
            std::min(0.85f, (1 - pose.closeness) * (0.35f + 0.2f * slant) +
                                0.10f * deck * depth)));
        target->FillRectangle(rect, brush.Get());
      }
      if (deck > 0.01f) {
        // A glassy highlight along the top, and a fine light edge.
        const D2D1_GRADIENT_STOP gs[2] = {
            {0.0f, D2D1::ColorF(1, 1, 1,
                                0.13f * deck * (0.6f + 0.4f * pose.closeness))},
            {1.0f, D2D1::ColorF(1, 1, 1, 0.0f)}};
        ComPtr<ID2D1GradientStopCollection> gloss;
        ComPtr<ID2D1LinearGradientBrush> sheen;
        if (SUCCEEDED(target->CreateGradientStopCollection(
                gs, 2, gloss.GetAddressOf())) &&
            SUCCEEDED(target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(0, rect.top),
                    D2D1::Point2F(0, rect.top + pose.h * 0.45f)),
                gloss.Get(), sheen.GetAddressOf()))) {
          target->FillRectangle(rect, sheen.Get());
        }
        brush->SetColor(
            D2D1::ColorF(1, 1, 1, 0.14f * deck * (1 - pose.closeness)));
        target->DrawRoundedRectangle({rect, radius, radius}, brush.Get(), 1.0f);
      }
      // The middle one has a frame (white in the strip, icy blue in the
      // fan, with a soft glow).
      if (pose.closeness > 0.05f) {
        const float frame = std::max(2.0f - 0.5f * slant,
                                     std::round(3 * s * (1.0f - 0.5f * slant)));
        const D2D1_RECT_F inner{rect.left + frame / 2, rect.top + frame / 2,
                                rect.right - frame / 2,
                                rect.bottom - frame / 2};
        const float gk = std::max({m, deck, flow});
        const float cr = 1 + (0.55f - 1) * gk;
        const float cg = 1 + (0.85f - 1) * gk;
        if (gk > 0.01f) {
          brush->SetColor(D2D1::ColorF(cr, cg, 1, 0.22f * gk * pose.closeness));
          target->DrawRoundedRectangle({inner, radius, radius}, brush.Get(),
                                       frame * 3.5f);
        }
        brush->SetColor(
            D2D1::ColorF(cr, cg, 1, pose.closeness * pose.closeness));
        target->DrawRoundedRectangle({inner, radius, radius}, brush.Get(),
                                     frame);
      }
      target->SetTransform(none);
      target->PopLayer();
    } // (the flat card)
    // Cards style: the file info sits on the card that is in the middle.
    if (cardsK > 0.01f && pose.closeness > 0.5f) {
      const float c = (pose.closeness - 0.5f) * 2.0f;
      CarChip(target, brush.Get(), rect, CarIndex(v),
              cardsK * pose.alpha * c * c);
    }
    if (!persp && C.lqMix <= 0.002 && pose.closeness > 0.1f &&
        IsLiveExtension(C.paths[CarIndex(v)])) {
      target->SetTransform(turn);
      CarDrawLiveBadge(target, brush.Get(), rect, s,
                       pose.closeness * pose.alpha);
      target->SetTransform(none);
    }
  }

  if (edgeFade) {
    target->PopLayer();
  }
  // The name and the place in the row, and the keys.
  const int index = CarIndex(C.target);
  const std::wstring label = CarItemLabel(index, CarCount());
  const std::wstring hint =
      std::wstring(L"\u2190 \u2192 browse     Enter set     Shift+Enter +lock     T transition: ") +
      kTransitionNames[g_cfg.transition] +
      (UsesSubject(g_cfg.transition) ? L"     C Cutout" : L"") +
      (g_cfg.enableLiveWallpapers && index >= 0 &&
               index < (int)C.paths.size() && IsVideoPath(C.paths[index])
           ? (g_liveMute.load() ? L"     M Unmute" : L"     M Mute")
           : L"") +
      L"     S style: " + kPickerStyleNames[g_cfg.pickerStyle] +
      L"     F full-screen styles" +
      (HasMultipleNavigableFolders() ? L"     N next folder" : L"") +
      L"     Esc close";
  const float stripY = C.centerY + C.bigH / 2 + std::round(14 * s);
  float y = stripY + (C.fanLabelY - stripY) * m;
  y += (C.dkLabelY - y) * (float)C.dkMix; // Deck: just under the stack
  y += (C.cvLabelY - y) * (float)C.cfMix; // Coverflow: under the reflection
  y += (C.lqLabelY - y) * (float)C.lqMix; // Liquid: under the big card
  CarDrawOverlayPills(target, brush.Get(), label, hint, y, s, 1.0f, 0.8f);
  C.canvas.End(C.hwnd, C.position,
               (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// Moving, fading in: drawn at each tick of the timer until it settles.
void CarTick() {
  CarouselState &C = g_car;
  if (!C.hwnd) {
    return;
  }
  const double now = NowSeconds();
  const double dt = std::min(0.05, now - C.lastTick);
  C.lastTick = now;
  const double diff = C.target - C.scroll;
  bool moving = std::fabs(diff) > 0.002;
  if (C.lqTarget > 0.5 || C.lqMix > 0.01) {
    // Liquid: an elastic spring (a little under-damped, so it settles with
    // a small overshoot). Its speed bends the cards and splits the colours.
    const double omega = 13.0, zeta = 0.72;
    const int steps = 4;
    const double h = dt / steps;
    for (int k = 0; k < steps; k++) {
      const double accel = omega * omega * ((double)C.target - C.scroll) -
                           2.0 * zeta * omega * C.lqVel;
      C.lqVel += accel * h;
      C.scroll += C.lqVel * h;
    }
    C.lqClock += dt;
    if (std::fabs((double)C.target - C.scroll) < 0.0008 &&
        std::fabs(C.lqVel) < 0.01) {
      C.scroll = C.target;
      C.lqVel = 0;
      moving = false;
    } else {
      moving = true;
    }
  } else {
    C.lqVel = 0;
    if (moving) {
      C.scroll += diff * (1 - std::exp(-dt * 16));
    } else {
      C.scroll = C.target;
    }
  }
  // Changing style: the layout slides from one to the other.
  const double mixDiff = C.mixTarget - C.styleMix;
  const bool mixing = std::fabs(mixDiff) > 0.002;
  if (mixing) {
    C.styleMix += mixDiff * (1 - std::exp(-dt * 9));
  } else {
    C.styleMix = C.mixTarget;
  }
  const double slantDiff = C.slantTarget - C.slantMix;
  const bool slanting = std::fabs(slantDiff) > 0.002;
  if (slanting) {
    C.slantMix += slantDiff * (1 - std::exp(-dt * 9));
  } else {
    C.slantMix = C.slantTarget;
  }
  const double leanDiff = C.leanTarget - C.leanMix;
  const bool leaning = std::fabs(leanDiff) > 0.002;
  if (leaning) {
    C.leanMix += leanDiff * (1 - std::exp(-dt * 9));
  } else {
    C.leanMix = C.leanTarget;
  }
  // Changing to / from Coverflow: the turn, the reflection and the layout
  // glide.
  const double cfDiff = C.cfTarget - C.cfMix;
  const bool covering = std::fabs(cfDiff) > 0.002;
  if (covering) {
    C.cfMix += cfDiff * (1 - std::exp(-dt * 8));
  } else {
    C.cfMix = C.cfTarget;
  }
  // Changing to / from the deck: the stack spreads, tilts and darkens.
  const double dkDiff = C.dkTarget - C.dkMix;
  const bool decking = std::fabs(dkDiff) > 0.002;
  if (decking) {
    C.dkMix += dkDiff * (1 - std::exp(-dt * 8));
  } else {
    C.dkMix = C.dkTarget;
  }
  // Changing to / from the drum: the ring turns in / out.
  const double drDiff = C.flTarget - C.flMix;
  const bool flowing = std::fabs(drDiff) > 0.002;
  if (flowing) {
    C.flMix += drDiff * (1 - std::exp(-dt * 8));
  } else {
    C.flMix = C.flTarget;
  }
  // Changing to / from Liquid: the layout, the lean and the fade glide.
  const double lqDiff = C.lqTarget - C.lqMix;
  const bool liquidMix = std::fabs(lqDiff) > 0.002;
  if (liquidMix) {
    C.lqMix += lqDiff * (1 - std::exp(-dt * 7));
  } else {
    C.lqMix = C.lqTarget;
  }
  // Changing between the grid and the other styles: the picture fades out,
  // the window changes while nothing shows, then it fades back in.
  float fadeOut = 1.0f;
  bool switching = false;
  if (C.switchTo >= 0) {
    const double q = (now - C.switchStart) / 0.12;
    if (q < 1.0) {
      fadeOut = (float)(1.0 - q);
      switching = true;
    } else {
      CarSetMode(C.switchTo);
      C.switchTo = -1;
      C.openStart = now;
      C.openLen = 0.22;
    }
  }
  // The honeycomb: it glides to the scroll target (damped, so the wheel
  // feels inertial), every hexagon lights up smoothly, and the pictures
  // pop into their slots one after another.
  bool hexBusy = false;
  if (C.hex) {
    const double scrollDiff = C.hexScrollTarget - C.hexScroll;
    if (std::fabs(scrollDiff) > 0.002) {
      C.hexScroll += scrollDiff * (1 - std::exp(-dt * 7));
      hexBusy = true;
      // While wheel-scrolling, the hexagon under the resting mouse
      // lights up as columns pass by.
      if (C.hexWheel && C.mouseLast.x >= 0) {
        const int hit = HexAt((float)C.mouseLast.x, (float)C.mouseLast.y);
        if (hit >= 0 && hit != C.target) {
          C.target = hit;
          C.scroll = hit;
        }
      }
    } else {
      C.hexScroll = C.hexScrollTarget;
    }
    C.hexClock += dt;
    if (C.hexClock < 1.2) {
      hexBusy = true;
    }
    const int perCol = std::max(1, C.hexPerCol);
    const float k = (float)(1 - std::exp(-dt * 16));
    for (int i = 0; i < (int)C.hexAmt.size() && i < (int)C.hexShow.size();
         i++) {
      const float goal = i == C.target ? 1.0f : 0.0f;
      float &a = C.hexAmt[i];
      if (std::fabs(goal - a) > 0.004f) {
        a += (goal - a) * k;
        hexBusy = true;
      } else {
        a = goal;
      }
      float &sh = C.hexShow[i];
      if (C.items[i].hexBmp) {
        // Ripple out from the middle: farther columns pop in later.
        const int colIdx = i / perCol;
        const float delay =
            std::min(0.8f, (float)(std::fabs((double)colIdx - C.hexScroll) * 0.05) +
                               (i % perCol) * 0.03f);
        if (sh < 1.0f) {
          if (C.hexClock >= delay) {
            sh = std::min(1.0f, sh + (float)dt * 4.5f);
          }
          hexBusy = true;
        }
      } else {
        sh = 0.0f;
      }
    }
  }
  // The spiral: the row glides to the selected picture as a spring (soft
  // start and stop, no overshoot); the opening blooms.
  if (C.spiral) {
    const double omega = 11.0; // higher = snappier
    const int steps = 3;
    const double h = dt / steps;
    for (int k = 0; k < steps; k++) {
      const double accel = omega * omega * ((double)C.target - C.spScroll) -
                           2.0 * omega * C.spVel;
      C.spVel += accel * h;
      C.spScroll += C.spVel * h;
    }
    if (std::fabs((double)C.target - C.spScroll) < 0.0006 &&
        std::fabs(C.spVel) < 0.004) {
      C.spScroll = C.target;
      C.spVel = 0;
    } else {
      hexBusy = true;
    }
    C.spClock += dt;
    if (C.spClock < 1.0) {
      hexBusy = true;
    }
  }
  // The fisheye grid: the swelling focus and the scroll are springs; the
  // pictures pop into their tiles one after another.
  if (C.fish) {
    double gc = 0, gr = 0;
    FishFocusGoal(&gc, &gr);
    SpringStep(C.fishFc, C.fishFcV, gc, 9.0, dt);
    SpringStep(C.fishFr, C.fishFrV, gr, 9.0, dt);
    if (SpringSettled(C.fishFc, C.fishFcV, gc, 0.003, 0.01) &&
        SpringSettled(C.fishFr, C.fishFrV, gr, 0.003, 0.01)) {
      C.fishFc = gc;
      C.fishFr = gr;
      C.fishFcV = C.fishFrV = 0;
    } else {
      hexBusy = true;
    }
    SpringStep(C.fishScroll, C.fishVel, C.fishScrollTarget, 8.0, dt);
    if (SpringSettled(C.fishScroll, C.fishVel, C.fishScrollTarget)) {
      C.fishScroll = C.fishScrollTarget;
      C.fishVel = 0;
    } else {
      hexBusy = true;
    }
    C.fishClock += dt;
    if (C.fishClock < 1.2) {
      hexBusy = true;
    }
    const int perRow = std::max(1, C.fishCols);
    for (int i = 0; i < (int)C.fishShow.size() && i < (int)C.items.size();
         i++) {
      float &sh = C.fishShow[i];
      if (C.items[i].fishBmp) {
        const int rowIdx = i / perRow;
        const float delay = std::min(
            0.8f, (float)(std::fabs((double)rowIdx - C.fishScroll) * 0.06) +
                      (i % perRow) * 0.03f);
        if (sh < 1.0f) {
          if (C.fishClock >= delay) {
            sh = std::min(1.0f, sh + (float)dt * 3.0f);
          }
          hexBusy = true;
        }
      } else {
        sh = 0.0f;
      }
    }
  }
  // The tunnel: the camera glides to the selected frame as a spring; the
  // opening flies in.
  if (C.tun) {
    SpringStep(C.tunScroll, C.tunVel, (double)C.target, 10.0, dt);
    if (SpringSettled(C.tunScroll, C.tunVel, (double)C.target)) {
      C.tunScroll = C.target;
      C.tunVel = 0;
    } else {
      hexBusy = true;
    }
    C.tunClock += dt;
    if (C.tunClock < 1.0) {
      hexBusy = true;
    }
  }
  const double p = std::clamp((now - C.openStart) / C.openLen, 0.0, 1.0);
  CarDraw((float)(1 - std::pow(1 - p, 3)) * fadeOut);
  if (!moving && !mixing && !slanting && !leaning && !covering && !decking &&
      !flowing && !liquidMix && !hexBusy && !C.ambBusy && !switching &&
      p >= 1) {
    KillTimer(C.hwnd, 1);
    C.timer = false;
  }
}

void CarKick() {
  CarouselState &C = g_car;
  if (C.hwnd && !C.timer) {
    C.timer = true;
    C.lastTick = NowSeconds();
    SetTimer(C.hwnd, 1, 8, nullptr);
  }
}

void ClosePanel() {
  if (g_car.hwnd) {
    DestroyWindow(g_car.hwnd);
  }
}

void CarMove(int delta) {
  CarouselState &C = g_car;
  if (C.hex) {
    HexSelect(C.target + delta);
    return;
  }
  if (C.spiral) {
    int target = C.target + delta;
    if (!C.spWrap) {
      target = std::clamp(target, 0, CarCount() - 1);
    }
    if (target == C.target) {
      return;
    }
    C.target = target;
    C.scroll = target;
    // A long jump only glides the last few places.
    C.spScroll =
        std::clamp(C.spScroll, (double)target - 12.0, (double)target + 12.0);
    CarRequest();
    CarKick();
    return;
  }
  if (C.fish) {
    C.fishMouse = false; // the keyboard takes the focus back
    FishSelect(C.target + delta, true);
    return;
  }
  if (C.tun) {
    int tt = C.target + delta;
    if (!C.tunWrap) {
      tt = std::clamp(tt, 0, CarCount() - 1);
    }
    if (tt == C.target) {
      return;
    }
    C.target = tt;
    C.scroll = tt;
    // A long jump only flies the last few places.
    C.tunScroll = std::clamp(C.tunScroll, (double)tt - 12.0, (double)tt + 12.0);
    CarRequest();
    CarKick();
    return;
  }
  int target = C.target + delta;
  if (!C.wrap) {
    target = std::clamp(target, 0, CarCount() - 1);
  }
  if (target == C.target) {
    return;
  }
  C.target = target;
  if (C.lqTarget > 0.5) {
    C.scroll =
        std::clamp(C.scroll, (double)target - 12.0, (double)target + 12.0);
  }
  CarRequest();
  CarKick();
}

// The middle picture comes in as the wallpaper. With the ink transition it
// uses the subject remembered for it, or asks for one (`chooseSubject`: asks
// even if there is one).
void CarApply(bool chooseSubject = false, bool applyLockScreen = false) {
  if (g_busy > 0) {
    return;
  }
  // Cancel any pending debounce prewarm so Enter takes priority immediately
  AcquireSRWLockExclusive(&g_prewarm.lock);
  g_prewarm.path.clear();
  g_prewarm.lastScheduledPath.clear();
  ReleaseSRWLockExclusive(&g_prewarm.lock);
  g_prewarm.gen++;
  const std::wstring path = g_car.paths[CarIndex(g_car.target)];
  std::wstring subject;
  if (UsesSubject(g_cfg.transition)) {
    // Enter never asks: it uses the remembered subject, or ink drops.
    // The dialog only opens when you press C.
    if (!chooseSubject) {
      subject = InkSubjectFor(path);
    }
    if (chooseSubject) {
      // (The file dialog takes the focus: the picker closes first.)
      ClosePanel();
      g_pendingWallpaper = path;
      PostMessage(g_hwnd, WM_APP_PICKSUBJECT, 0, 0);
      return;
    }
  }
  ClosePanel();
  ApplyWallpaper(path, true, subject, applyLockScreen);
}

// The last non-hexagon style, so H / S can come back to it from the grid
// (main thread only).
int g_bandStyle = 0;
int g_fullStyle = (int)PickerStyle::Hex;

// Applies a picker style (0 strip, 1 fan, 2 slant, 3 cards, 4 hex).
void CarSetStyle(int style) {
  CarouselState &C = g_car;
  g_cfg.pickerStyle = style;
  Wh_SetIntValue(L"pickedStyle", style);
  C.mixTarget = style == (int)PickerStyle::Fan ? 1.0 : 0.0;
  C.slantTarget =
      style == (int)PickerStyle::Slant || style == (int)PickerStyle::Cards
          ? 1.0
          : 0.0;
  C.leanTarget = style == (int)PickerStyle::Slant ? 1.0 : 0.0;
  C.cfTarget = style == (int)PickerStyle::Coverflow ? 1.0 : 0.0;
  C.dkTarget = style == (int)PickerStyle::Deck ? 1.0 : 0.0;
  C.flTarget = style == (int)PickerStyle::Flow ? 1.0 : 0.0;
  C.lqTarget = style == (int)PickerStyle::Liquid ? 1.0 : 0.0;
  if (style == (int)PickerStyle::Liquid) {
    CarRequest(); // (the pictures already read get their colour copies)
  }
  CarSwitchMode(style == (int)PickerStyle::Hex       ? 1
                : style == (int)PickerStyle::Spiral  ? 2
                : style == (int)PickerStyle::Fisheye ? 3
                : style == (int)PickerStyle::Tunnel  ? 4
                                                     : 0);
  CarKick();
}

LRESULT CALLBACK CarouselProc(HWND hwnd, UINT msg, WPARAM wParam,
                              LPARAM lParam) {
  CarouselState &C = g_car;
  switch (msg) {
  case WM_ERASEBKGND:
    return 1;
  case WM_TIMER:
    CarTick();
    // Wait for the screen's next refresh, so frames are evenly spaced.
    if (C.timer) {
      DwmFlush();
    }
    return 0;
  case WM_ACTIVATE:
    if (LOWORD(wParam) == WA_INACTIVE && NowSeconds() - C.openStart > 0.18) {
      DestroyWindow(hwnd);
    }
    return 0;
  case WM_MOUSEWHEEL: {
    const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
    if (C.fish) {
      C.fishScrollTarget =
          std::clamp(C.fishScrollTarget - (double)delta / WHEEL_DELTA, 0.0,
                     (double)(C.fishRows - 1));
      CarRequest();
      CarKick();
      return 0;
    }
    if (C.hex) {
      // Horizontal, smooth scrolling (one notch = one column;
      // touchpads scroll in proportion to their small deltas).
      const double cols = -(double)delta / WHEEL_DELTA;
      C.hexScrollTarget = std::clamp(C.hexScrollTarget + cols, 0.0,
                                     (double)std::max(0, C.hexCols - 1));
      C.hexWheel = true;
      CarRequest();
      CarKick();
      return 0;
    }
    CarMove(delta < 0 ? 1 : -1);
    return 0;
  }
  case WM_MOUSEMOVE:
    if (C.fish) {
      const POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
      if (C.fishDrag) {
        if (!C.fishDragMoved && std::fabs((float)p.y - C.fishDragY) > 6.0f) {
          C.fishDragMoved = true;
        }
        if (C.fishDragMoved) {
          C.fishScrollTarget =
              std::clamp(C.fishDragScroll - (double)(p.y - C.fishDragY) /
                                                (C.fishTH + C.fishGap),
                         0.0, (double)(C.fishRows - 1));
          CarRequest();
        }
      }
      if (p.x != C.fishMouseAt.x || p.y != C.fishMouseAt.y) {
        C.fishMouse = true;
        C.fishMouseAt = p;
        CarKick();
      }
      return 0;
    }
    // Hexagon grid: the hexagon under the mouse becomes the selected
    // one (only when the mouse really moved).
    if (C.hex) {
      const POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
      if (C.hexDrag) {
        // Dragging: the mouse's X moves the track.
        if (!C.hexDragMoved && std::fabs((float)p.x - C.hexDragX) > 6.0f) {
          C.hexDragMoved = true;
        }
        if (C.hexDragMoved) {
          C.hexScrollTarget = std::clamp(
              C.hexDragScroll - (double)(p.x - C.hexDragX) / C.hexPitchX, 0.0,
              (double)std::max(0, C.hexCols - 1));
          C.hexWheel = false;
          CarRequest();
          CarKick();
        }
        C.mouseLast = p;
        return 0;
      }
      if (p.x != C.mouseLast.x || p.y != C.mouseLast.y) {
        C.mouseLast = p;
        const int hit = HexAt((float)p.x, (float)p.y);
        if (hit >= 0) {
          HexSelect(hit, false);
        }
      }
    }
    return 0;
  case WM_KEYDOWN:
    switch (wParam) {
    case VK_ESCAPE:
      DestroyWindow(hwnd);
      break;
    case VK_RIGHT:
    case 'D':
      CarMove(C.hex ? C.hexPerCol : 1); // next column, same slot
      break;
    case VK_LEFT:
    case 'A':
      CarMove(C.hex ? -C.hexPerCol : -1);
      break;
    case VK_NEXT:
      CarMove(C.hex ? 5 * C.hexPerCol : C.fish ? 3 * C.fishCols : 5);
      break;
    case VK_PRIOR:
      CarMove(C.hex ? -5 * C.hexPerCol : C.fish ? -3 * C.fishCols : -5);
      break;
    case VK_DOWN:
      // (Stays inside its column.)
      if (C.hex && C.target % C.hexPerCol < C.hexPerCol - 1 &&
          C.target + 1 < CarCount()) {
        CarMove(1);
      } else if (C.spiral || C.tun) {
        CarMove(1);
      } else if (C.fish) {
        CarMove(C.fishCols);
      }
      break;
    case VK_UP:
      if (C.hex && C.target % C.hexPerCol > 0) {
        CarMove(-1);
      } else if (C.spiral || C.tun) {
        CarMove(-1);
      } else if (C.fish) {
        CarMove(-C.fishCols);
      }
      break;
    case VK_HOME:
      CarMove(C.wrap ? -CarIndex(C.target) : -C.target);
      break;
    case VK_END:
      CarMove(C.wrap ? CarCount() - 1 - CarIndex(C.target)
                     : CarCount() - 1 - C.target);
      break;
    case VK_RETURN:
      CarApply(false, (GetKeyState(VK_SHIFT) & 0x8000) != 0);
      break;
    case VK_SPACE:
      CarApply();
      break;
    case 'C':
      if (UsesSubject(g_cfg.transition)) {
        CarApply(true);
      }
      break;
    case 'T':
      g_cfg.transition = (g_cfg.transition + 1) % (int)Transition::Count;
      Wh_SetIntValue(L"pickedTransition", g_cfg.transition);
      PrewarmCenteredWallpaper();
      CarKick();
      break;
    case 'S': {
      // Cycles Strip, Fan, Slant, Cards only (never a
      // full-screen style). From a full-screen style it goes
      // back to the last of those.
      int next;
      if (IsFullStyle(g_cfg.pickerStyle)) {
        next = g_bandStyle;
      } else {
        next = (g_cfg.pickerStyle + 1) % (int)PickerStyle::Hex;
      }
      g_bandStyle = next;
      CarSetStyle(next);
      break;
    }
    case 'F': {
      // Full-screen styles: each press goes to the next one
      // (Hexagons, Spiral, ...). From a normal style it goes
      // to the last full-screen one used.
      int next;
      if (IsFullStyle(g_cfg.pickerStyle)) {
        const int count = (int)PickerStyle::Count - (int)PickerStyle::Hex;
        next = (int)PickerStyle::Hex +
               (g_cfg.pickerStyle - (int)PickerStyle::Hex + 1) % count;
      } else {
        g_bandStyle = g_cfg.pickerStyle;
        next = g_fullStyle;
      }
      g_fullStyle = next;
      CarSetStyle(next);
      break;
    }
    case 'M': {
      if (g_cfg.enableLiveWallpapers) {
        const bool nextMute = !g_liveMute.load();
        g_liveMute = nextMute;
        g_cfg.liveMute = nextMute;
        Wh_SetIntValue(L"pickedLiveMute", nextMute ? 1 : 0);
        LiveManager_OnSettingsChanged();
        CarKick();
      }
      break;
    }
    case 'N': {
      const std::vector<std::wstring> nav = GetNavigableFolders();
      if (nav.size() > 1) {
        int curIdx = -1;
        for (size_t i = 0; i < nav.size(); i++) {
          if (_wcsicmp(nav[i].c_str(), C.currentFolder.c_str()) == 0) {
            curIdx = (int)i;
            break;
          }
        }
        const int n = (int)nav.size();
        for (int step = 1; step <= n; step++) {
          const std::wstring &nextFolder = nav[(curIdx + step) % n];
          if (_wcsicmp(nextFolder.c_str(), C.currentFolder.c_str()) == 0) {
            continue;
          }
          if (!ListWallpapers(nextFolder).empty()) {
            const std::wstring target = nextFolder;
            ClosePanel();
            OpenPanel(target);
            break;
          }
        }
      }
      break;
    }
    }
    return 0;
  case WM_LBUTTONDOWN:
    if (C.fish) {
      C.fishDrag = true;
      C.fishDragMoved = false;
      C.fishDragY = (float)GET_Y_LPARAM(lParam);
      C.fishDragScroll = C.fishScrollTarget;
      SetCapture(hwnd);
      return 0;
    }
    if (C.hex) {
      C.hexDrag = true;
      C.hexDragMoved = false;
      C.hexDragX = (float)GET_X_LPARAM(lParam);
      C.hexDragScroll = C.hexScrollTarget;
      SetCapture(hwnd);
    }
    return 0;
  case WM_LBUTTONUP: {
    // The nearest to the middle of the pictures under the mouse.
    const float x = (float)GET_X_LPARAM(lParam);
    const float y = (float)GET_Y_LPARAM(lParam);
    if (C.hex) {
      const bool wasDrag = C.hexDragMoved;
      if (C.hexDrag) {
        C.hexDrag = false;
        ReleaseCapture();
      }
      C.hexDragMoved = false;
      if (wasDrag) {
        return 0; // it was a drag, not a click
      }
      // The hexagon under the mouse is already the selected one
      // (hover): a click sets it; a click on nothing closes.
      const int hit = HexAt(x, y);
      if (hit < 0) {
        DestroyWindow(hwnd);
      } else if (hit == C.target) {
        CarApply();
      } else {
        HexSelect(hit);
      }
      return 0;
    }
    if (C.spiral) {
      int hit = 0;
      if (SpiralHit(x, y, &hit)) {
        if (hit == C.target) {
          CarApply();
        } else {
          CarMove(hit - C.target);
        }
      } else {
        DestroyWindow(hwnd);
      }
      return 0;
    }
    if (C.fish) {
      const bool wasDrag = C.fishDragMoved;
      if (C.fishDrag) {
        C.fishDrag = false;
        ReleaseCapture();
      }
      C.fishDragMoved = false;
      if (wasDrag) {
        return 0;
      }
      const int tile = FishAt(x, y);
      if (tile < 0) {
        DestroyWindow(hwnd);
      } else if (tile == C.target) {
        CarApply();
      } else {
        FishSelect(tile, false);
      }
      return 0;
    }
    if (C.tun) {
      int frame = 0;
      if (TunnelHit(x, y, &frame)) {
        if (frame == C.target) {
          CarApply();
        } else {
          CarMove(frame - C.target);
        }
      } else {
        DestroyWindow(hwnd);
      }
      return 0;
    }
    const int base = (int)std::floor(C.scroll);
    bool found = false;
    int hit = 0;
    float best = 1e9f;
    for (int v = base - 6; v <= base + 7; v++) {
      if (!CarValid(v)) {
        continue;
      }
      const float d = (float)(v - C.scroll);
      const CardPose pose = CarPose(d);
      const float distance = std::fabs(d);
      if (pose.alpha > 0.2f && CarPoseHit(pose, x, y) && distance < best) {
        best = distance;
        hit = v;
        found = true;
      }
    }
    if (found) {
      if (hit == C.target) {
        CarApply();
      } else {
        CarMove(hit - C.target);
      }
    }
    return 0;
  }
  case WM_APP_THUMB: {
    std::unique_ptr<ThumbResult> result((ThumbResult *)lParam);
    const bool ok = result->generation == C.generation && result->index >= 0 &&
                    result->index < CarCount();
    if (!ok) {
      if (result->bitmap) {
        DeleteObject(result->bitmap);
      }
      return 0;
    }
    CarouselItem &item = C.items[result->index];
    item.state = 2;
    if (result->bitmap) {
      ComPtr<IWICBitmap> wicBitmap;
      ComPtr<IWICFormatConverter> converter;
      if (C.wic &&
          SUCCEEDED(C.wic->CreateBitmapFromHBITMAP(result->bitmap, nullptr,
                                                   WICBitmapIgnoreAlpha,
                                                   wicBitmap.GetAddressOf())) &&
          SUCCEEDED(C.wic->CreateFormatConverter(converter.GetAddressOf())) &&
          SUCCEEDED(converter->Initialize(wicBitmap.Get(),
                                          GUID_WICPixelFormat32bppPBGRA,
                                          WICBitmapDitherTypeNone, nullptr, 0,
                                          WICBitmapPaletteTypeMedianCut)) &&
          C.canvas.target) {
        AmbientStore(result->index, converter.Get());
        if (C.fish) {
          item.fishBmp =
              RoundBake(C.canvas.target.Get(), C.wic.Get(), converter.Get(),
                        (UINT)C.fishBake.cx, (UINT)C.fishBake.cy,
                        std::round(14 * C.scale));
          item.fishMip =
              RoundBake(C.canvas.target.Get(), C.wic.Get(), converter.Get(),
                        (UINT)C.fishBake.cx / 2, (UINT)C.fishBake.cy / 2,
                        std::round(7 * C.scale));
        } else if (C.tun) {
          item.tunBmp = RoundBake(C.canvas.target.Get(), C.wic.Get(),
                                  converter.Get(), (UINT)C.tunBake.cx,
                                  (UINT)C.tunBake.cy, std::round(10 * C.scale));
          item.tunMip =
              RoundBake(C.canvas.target.Get(), C.wic.Get(), converter.Get(),
                        (UINT)C.tunBake.cx / 2, (UINT)C.tunBake.cy / 2,
                        std::round(5 * C.scale));
        } else if (C.spiral) {
          item.spBmp = SpiralBake(C.canvas.target.Get(), C.wic.Get(),
                                  converter.Get(), (UINT)std::lround(C.spBig));
          item.spMip =
              SpiralBake(C.canvas.target.Get(), C.wic.Get(), converter.Get(),
                         (UINT)std::lround(C.spBig * 0.6f));
        } else {
          if (!C.hex) {
            C.canvas.target->CreateBitmapFromWicBitmap(
                converter.Get(), nullptr, item.bitmap.ReleaseAndGetAddressOf());
          }
          item.hexBmp =
              HexBake(C.canvas.target.Get(), C.wic.Get(), converter.Get());
          if (!C.hex && C.lqTarget > 0.5) {
            const int cnt = CarCount();
            int dist = std::abs(result->index - CarIndex(C.target));
            if (C.wrap) {
              dist = std::min(dist, cnt - dist);
            }
            if (dist <= 3) {
              LqBakeChannels(item, converter.Get());
            }
          }
        }
      }
      DeleteObject(result->bitmap);
    }
    CarKick();
    return 0;
  }
  case WM_DESTROY: {
    KillTimer(hwnd, 1);
    // The picture threads are told to stop; what they posted to this
    // window, about to go, is freed here.
    g_carouselGeneration++;
    MSG pending;
    while (PeekMessage(&pending, hwnd, WM_APP_THUMB, WM_APP_THUMB, PM_REMOVE)) {
      std::unique_ptr<ThumbResult> result((ThumbResult *)pending.lParam);
      if (result->bitmap) {
        DeleteObject(result->bitmap);
      }
    }
    if (C.dimHwnd) {
      DestroyWindow(C.dimHwnd);
      C.dimHwnd = nullptr;
    }
    for (auto &e : C.ambCache) {
      e.bmp.Reset();
    }
    C.dimCanvas.Destroy();
    C.items.clear();
    C.canvas.Destroy();
    g_car = CarouselState();
    return 0;
  }
  }
  return DefWindowProc(hwnd, msg, wParam, lParam);
}

void BringToFront(HWND hwnd) {
  BringWindowToTop(hwnd);
  SetForegroundWindow(hwnd);
  SetActiveWindow(hwnd);
  SetFocus(hwnd);
}

void OpenPanel(const std::wstring &overrideFolder) {
  if (g_car.hwnd) {
    ClosePanel();
    return;
  }
  const std::wstring &targetFolder =
      overrideFolder.empty() ? g_cfg.folder : overrideFolder;
  std::vector<std::wstring> paths = ListWallpapers(targetFolder);
  if (paths.empty()) {
    if (overrideFolder.empty()) {
      // No folder (or no pictures in it): ask for one.
      PostMessage(g_hwnd, WM_APP_PICKFOLDER, 0, 0);
    } else {
      Wh_Log(L"No wallpapers found in extra folder: %s", targetFolder.c_str());
    }
    return;
  }
  if (!g_panelClassRegistered) {
    WNDCLASS wc{};
    wc.lpfnWndProc = CarouselProc;
    wc.hInstance = SelfModuleInstance();
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = kPanelClass;
    if (!RegisterClass(&wc)) {
      return;
    }
    g_panelClassRegistered = true;
  }
  POINT cursor{};
  GetCursorPos(&cursor);
  MONITORINFO info{sizeof(info)};
  GetMonitorInfo(MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY), &info);

  g_car = CarouselState();
  CarouselState &C = g_car;
  C.currentFolder = targetFolder;
  C.paths = std::move(paths);
  C.items.assign(C.paths.size(), CarouselItem{});
  C.monitor = info.rcMonitor;
  C.wrap = CarCount() >= 9;
  C.generation = ++g_carouselGeneration;
  C.hwnd = CreateWindowEx(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                          kPanelClass, L"Wallpapers", WS_POPUP, C.monitor.left,
                          C.monitor.top, 100, 100, nullptr, nullptr,
                          SelfModuleInstance(), nullptr);
  if (!C.hwnd) {
    g_car = CarouselState();
    return;
  }
  C.scale = GetWindowDpiSafe(C.hwnd) / 96.0f;
  CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                   IID_PPV_ARGS(C.wic.GetAddressOf()));
  D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, C.d2d.GetAddressOf());
  DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                      (IUnknown **)C.dwrite.GetAddressOf());
  if (!C.d2d || !C.dwrite || !C.canvas.Create(C.d2d.Get())) {
    DestroyWindow(C.hwnd);
    return;
  }
  PCWSTR uiFont = PickUiFontFamily(C.dwrite.Get());
  C.dwrite->CreateTextFormat(
      uiFont, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
      DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 15 * C.scale, L"",
      C.labelFormat.GetAddressOf());
  C.dwrite->CreateTextFormat(
      uiFont, nullptr, DWRITE_FONT_WEIGHT_NORMAL,
      DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12 * C.scale, L"",
      C.hintFormat.GetAddressOf());
  C.dwrite->CreateTextFormat(
      L"Consolas", nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
      DWRITE_FONT_STRETCH_NORMAL, 13 * C.scale, L"", C.chipMono.GetAddressOf());
  C.dwrite->CreateTextFormat(L"Consolas", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                             DWRITE_FONT_STYLE_NORMAL,
                             DWRITE_FONT_STRETCH_NORMAL, 10.5f * C.scale, L"",
                             C.chipSmall.GetAddressOf());
  C.dwrite->CreateTextFormat(
      uiFont, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
      DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f * C.scale,
      L"", C.chipSans.GetAddressOf());
  for (IDWriteTextFormat *format :
       {C.labelFormat.Get(), C.hintFormat.Get(), C.chipMono.Get(),
        C.chipSmall.Get(), C.chipSans.Get()}) {
    if (!format) {
      continue;
    }
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    ComPtr<IDWriteInlineObject> ellipsis;
    if (SUCCEEDED(C.dwrite->CreateEllipsisTrimmingSign(
            format, ellipsis.GetAddressOf()))) {
      const DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0,
                                     0};
      format->SetTrimming(&trimming, ellipsis.Get());
    }
  }
  // The strip: the monitor's width, in the middle of it. The middle
  // picture is about a third of the width, with the monitor's shape.
  const float monitorW = (float)(C.monitor.right - C.monitor.left);
  const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
  C.bigW = std::round(monitorW * 0.35f);
  C.bigH = std::round(C.bigW * monitorH / monitorW);
  C.smallW = std::round(C.bigW * 0.83f);
  C.smallH = std::round(C.bigH * 0.83f);
  C.gap = std::round(14 * C.scale);
  C.slantSmallW = std::round(C.bigW * 0.17f); // the narrow side slices
  C.slantGap = std::round(10 * C.scale);
  const float margin = std::round(12 * C.scale);
  const float pillPad =
      std::round(CarBottomReserve(100.0f, 52.0f, 0.0f) * C.scale);
  const float stripBand = C.bigH + margin * 2 + pillPad;

  // The fan: portrait cards on a big circle.
  C.fanH = std::round(std::min(monitorH * 0.42f, monitorW * 0.55f));
  C.fanW = std::round(C.fanH * 0.66f);
  C.fanRadius = C.fanH * kFanRadiusK;
  C.fanCenterY = margin + C.fanH * kFanLift + C.fanH / 2;
  C.size = {(LONG)monitorW, 100}; // (the width is what the fan reads)
  C.spread = 1;
  float fanBottom = 0;
  for (int i = 0; i <= 24; i++) {
    const CardPose p = FanPose(i * 0.25f, 1.0f);
    if (p.alpha < 0.02f) {
      continue;
    }
    const float r = p.angle * kPi / 180;
    fanBottom = std::max(fanBottom, p.cy + std::fabs(p.w / 2 * std::sin(r)) +
                                        std::fabs(p.h / 2 * std::cos(r)));
  }
  C.fanLabelY = fanBottom + std::round(14 * C.scale);
  const float fanBand =
      fanBottom + std::round(CarBottomReserve(100.0f, 52.0f, 12.0f) * C.scale);

  // Liquid: the middle card is half the monitor's width.
  C.lqW = std::round(monitorW * kLqActiveK);
  C.lqH = std::round(std::min(C.lqW * 0.5625f, monitorH * 0.5f));
  const float lqBand = C.lqH + margin * 2 + pillPad;
  const float bandH = std::max({stripBand, fanBand, lqBand});
  C.fanCenterY += (bandH - fanBand) / 2;
  C.fanLabelY += (bandH - fanBand) / 2;
  C.lqCy = (bandH - lqBand) / 2 + margin + C.lqH / 2;
  C.lqLabelY = C.lqCy + C.lqH / 2 + std::round(14 * C.scale);
  C.size = {(LONG)monitorW, (LONG)bandH};
  // The strip stays in the middle of the (taller) window.
  C.centerY = (bandH - stripBand) / 2 + margin + C.bigH / 2;
  // Coverflow: the middle card a little smaller than the strip's and raised,
  // with room under it for the reflection and the name.
  C.cvW = std::round(C.bigW * 0.80f);
  C.cvH = std::round(C.bigH * 0.80f);
  C.cvCy = C.centerY - std::round(C.bigH * 0.10f);
  C.cvLabelY =
      C.cvCy + C.cvH / 2 + std::round(0.20f * C.cvH) + std::round(8 * C.scale);
  // Deck: the middle card on top of the stack, the name just under it.
  C.dkW = std::round(C.bigW * 0.90f);
  C.dkH = std::round(C.bigH * 0.90f);
  C.dkCy = C.centerY - std::round(C.bigH * 0.02f);
  C.dkLabelY = C.dkCy + C.dkH / 2 + std::round(22 * C.scale);
  C.thumbSize = {(LONG)std::ceil(std::max({C.bigW, C.fanH * 1.8f, C.lqW})),
                 (LONG)std::ceil(std::max({C.bigH, C.fanH, C.lqH}))};
  C.position = {C.monitor.left, C.monitor.top + (LONG)((monitorH - bandH) / 2)};
  C.bandSize = C.size;
  C.bandPosition = C.position;
  C.ambW = std::max(16, (int)(monitorW / 8));
  C.ambH = std::max(16, (int)(monitorH / 8));
  HexSetup();
  // It starts at the picture now the wallpaper.
  int start = IndexOfPath(C.paths, CurrentLogicalWallpaperPath(C.monitor));
  if (start < 0) {
    start = IndexOfPath(C.paths, g_lastPath);
  }
  C.target = std::max(0, start);
  C.scroll = C.target;
  C.styleMix = C.mixTarget =
      g_cfg.pickerStyle == (int)PickerStyle::Fan ? 1.0 : 0.0;
  C.slantMix = C.slantTarget =
      g_cfg.pickerStyle == (int)PickerStyle::Slant ||
              g_cfg.pickerStyle == (int)PickerStyle::Cards
          ? 1.0
          : 0.0;
  C.leanMix = C.leanTarget =
      g_cfg.pickerStyle == (int)PickerStyle::Slant ? 1.0 : 0.0;
  C.cfMix = C.cfTarget =
      g_cfg.pickerStyle == (int)PickerStyle::Coverflow ? 1.0 : 0.0;
  C.dkMix = C.dkTarget =
      g_cfg.pickerStyle == (int)PickerStyle::Deck ? 1.0 : 0.0;
  C.flMix = C.flTarget =
      g_cfg.pickerStyle == (int)PickerStyle::Flow ? 1.0 : 0.0;
  C.lqMix = C.lqTarget =
      g_cfg.pickerStyle == (int)PickerStyle::Liquid ? 1.0 : 0.0;
  C.lqVel = 0;
  C.lqClock = 0;
  C.openLen = C.mixTarget > 0.5 ? 0.38
              : (C.cfTarget > 0.5 || C.flTarget > 0.5)
                  ? 0.30
                  : 0.16; // the fan, Coverflow and Drum open slower
  C.openStart = NowSeconds();
  if (IsFullStyle(g_cfg.pickerStyle)) {
    g_fullStyle = g_cfg.pickerStyle;
    // (The window changes to the full-screen layout.)
    CarSetMode(g_cfg.pickerStyle == (int)PickerStyle::Hex       ? 1
               : g_cfg.pickerStyle == (int)PickerStyle::Spiral  ? 2
               : g_cfg.pickerStyle == (int)PickerStyle::Fisheye ? 3
                                                                : 4);
  } else {
    g_bandStyle = g_cfg.pickerStyle;
  }
  CarRequest();
  CarDraw(0);
  SetWindowPos(C.hwnd, HWND_TOPMOST, C.position.x, C.position.y, C.size.cx,
               C.size.cy, SWP_NOACTIVATE);
  ShowWindow(C.hwnd, SW_SHOW);
  BringToFront(C.hwnd);
  CarKick();
}

// ---------------------------------------------------------------------------
// Folder dialog
// ---------------------------------------------------------------------------

std::wstring PickFolder(HWND owner) {
  std::wstring result;
  ComPtr<IFileOpenDialog> dialog;
  if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL,
                              IID_PPV_ARGS(dialog.GetAddressOf())))) {
    return result;
  }
  DWORD options = 0;
  dialog->GetOptions(&options);
  dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
  dialog->SetTitle(L"The folder with your wallpapers");
  if (g_unloading.load() || FAILED(dialog->Show(owner)) || g_unloading.load()) {
    return result;
  }
  ComPtr<IShellItem> item;
  PWSTR path = nullptr;
  if (SUCCEEDED(dialog->GetResult(item.GetAddressOf())) &&
      SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
    result = path;
    CoTaskMemFree(path);
  }
  return result;
}

// The cut-out of the wallpaper's subject (a PNG with a transparent
// background). Cancel = no subject (ink drops).
std::wstring PickSubject(HWND owner) {
  std::wstring result;
  ComPtr<IFileOpenDialog> dialog;
  if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL,
                              IID_PPV_ARGS(dialog.GetAddressOf())))) {
    return result;
  }
  DWORD options = 0;
  dialog->GetOptions(&options);
  dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST);
  const COMDLG_FILTERSPEC filters[] = {
      {L"Pictures with transparency", L"*.png;*.webp;*.tif;*.tiff"},
      {L"All pictures", L"*.png;*.webp;*.bmp;*.jpg;*.jpeg"}};
  dialog->SetFileTypes(ARRAYSIZE(filters), filters);
  dialog->SetTitle(
      L"Subject of this wallpaper (PNG, transparent background, same size). "
      L"Cancel = ink drops, no subject");
  if (g_unloading.load() || FAILED(dialog->Show(owner)) || g_unloading.load()) {
    return result;
  }
  ComPtr<IShellItem> item;
  PWSTR path = nullptr;
  if (SUCCEEDED(dialog->GetResult(item.GetAddressOf())) &&
      SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
    result = path;
    CoTaskMemFree(path);
  }
  return result;
}

// Saves a transparent 32-bit BGRA subject cutout PNG aligned to `W x H` monitor
// framing.
bool SaveSubjectCutoutPng(IWICImagingFactory *wic, const std::wstring &path,
                          const std::vector<uint32_t> &srcPx, int W, int H,
                          const std::vector<uint8_t> &mask320) {
  if (!wic || path.empty() || W <= 0 || H <= 0 ||
      srcPx.size() < (size_t)W * H || mask320.size() != kSubMaskPixels) {
    return false;
  }
  const size_t slash = path.find_last_of(L'\\');
  if (slash != std::wstring::npos) {
    SHCreateDirectoryExW(nullptr, path.substr(0, slash).c_str(), nullptr);
  }

  const size_t N = (size_t)W * H;
  std::vector<uint8_t> alphaFull;
  UpsampleMaskGuided(mask320, kSubMaskSize, srcPx, W, H, alphaFull);
  std::vector<uint32_t> rgba(N, 0);
  size_t covered = 0;
  for (size_t i = 0; i < N; i++) {
    const uint8_t a = alphaFull[i];
    if (a > 0) {
      rgba[i] = (srcPx[i] & 0x00FFFFFFu) | ((uint32_t)a << 24);
      if (a >= 128)
        covered++;
    }
  }
  if (covered < N / 500) {
    return false;
  }

  const std::wstring tmp = path + L".tmp";
  bool ok = false;
  {
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> encoder;
    ComPtr<IWICBitmapFrameEncode> frame;
    WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
    if (SUCCEEDED(wic->CreateStream(stream.GetAddressOf())) &&
        SUCCEEDED(stream->InitializeFromFilename(tmp.c_str(), GENERIC_WRITE)) &&
        SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr,
                                     encoder.GetAddressOf())) &&
        SUCCEEDED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) &&
        SUCCEEDED(encoder->CreateNewFrame(frame.GetAddressOf(), nullptr)) &&
        SUCCEEDED(frame->Initialize(nullptr)) &&
        SUCCEEDED(frame->SetSize((UINT)W, (UINT)H)) &&
        SUCCEEDED(frame->SetPixelFormat(&fmt)) &&
        SUCCEEDED(frame->WritePixels((UINT)H, (UINT)(W * 4),
                                     (UINT)(rgba.size() * 4),
                                     reinterpret_cast<BYTE *>(rgba.data()))) &&
        SUCCEEDED(frame->Commit()) && SUCCEEDED(encoder->Commit())) {
      ok = true;
    }
  }
  if (ok) {
    MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
    return true;
  }
  DeleteFileW(tmp.c_str());
  return false;
}

// ---------------------------------------------------------------------------
// Interactive SubCut Add / Remove (Brush & Lasso) Editor (opened via U hotkey)
// ---------------------------------------------------------------------------
constexpr PCWSTR kSubjectEditorClass = L"WallpaperManagerSubjectEditor";

struct SubjectEditorState {
  ComPtr<IWICImagingFactory> wic;
  std::wstring wallpaperPath;
  SIZE monSize{1920, 1080};
  std::vector<uint32_t> srcPx;  // monitor-framed wallpaper pixels
  std::vector<uint32_t> prevPx; // downscaled preview pixels (prevW x prevH)
  std::vector<uint8_t> mask320; // current 320x320 mask
  std::vector<uint8_t>
      prevMask; // upsampled preview binary mask (prevW x prevH)
  std::vector<std::vector<uint8_t>> undoStack;

  // 512x512 letterboxed geometry (mirrors RunSubCutInference)
  struct UvPt {
    float u, v;
  };
  int nw = 512, nh = 512, padTop = 0, padLeft = 0;
  std::vector<UvPt> dragLasso;

  enum OpMode { OpAdd = 0, OpRemove = 1 };
  enum ToolShape { ShapeBrush = 0, ShapeLasso = 1 };
  int op = OpAdd;
  int shape = ShapeLasso;
  int brushRad = 14; // radius in 512-space pixels (mouse wheel resizes)

  bool dragging = false;
  bool dragIsAdd = true;
  int dragShape = ShapeLasso;
  float lastBrushU = 0, lastBrushV = 0;

  int winW = 900, winH = 600;
  RECT canvasRect{};
  int prevW = 0, prevH = 0;
  RECT rcOp[2]{};    // Add, Remove
  RECT rcShape[2]{}; // Brush, Lasso (positioned under Add / Remove)
  RECT rcReset{}, rcPngFile{}, rcCancel{}, rcApply{};

  HDC memDc = nullptr;
  HBITMAP dib = nullptr;
  void *dibBits = nullptr;
  HFONT uiFont = nullptr;
  HFONT titleFont = nullptr;

  bool done = false;
  bool applied = false;
  std::wstring outSubjectPath;
  std::wstring statusText;
};

void SubjectEditorPushUndo(SubjectEditorState &st) {
  if (st.mask320.size() != kSubMaskPixels)
    return;
  if (st.undoStack.size() >= 20)
    st.undoStack.erase(st.undoStack.begin());
  st.undoStack.push_back(st.mask320);
}

// Scanline-rasterizes `pts` ([0..1] UV) into an arbitrary grid (`gridW x
// gridH`, mapped into sub-rect `xOff..xOff+subW`).
void RasterizePolygon(const std::vector<SubjectEditorState::UvPt> &pts,
                      int gridW, int gridH, int xOff, int yOff, int subW,
                      int subH, std::vector<uint8_t> &outMask) {
  outMask.assign((size_t)gridW * gridH, 0);
  const size_t nPts = pts.size();
  if (nPts < 3)
    return;
  std::vector<float> px(nPts), py(nPts);
  float minY = (float)gridH, maxY = 0.0f;
  for (size_t i = 0; i < nPts; i++) {
    px[i] = (float)xOff + pts[i].u * (float)std::max(1, subW - 1);
    py[i] = (float)yOff + pts[i].v * (float)std::max(1, subH - 1);
    minY = std::min(minY, py[i]);
    maxY = std::max(maxY, py[i]);
  }
  const int yStart = std::max(yOff, (int)std::floor(minY));
  const int yEnd = std::min(yOff + subH - 1, (int)std::ceil(maxY));
  std::vector<float> nodes;
  nodes.reserve(nPts);
  for (int y = yStart; y <= yEnd; y++) {
    nodes.clear();
    const float yf = (float)y + 0.5f;
    for (size_t i = 0, j = nPts - 1; i < nPts; j = i++) {
      const float yi = py[i], yj = py[j];
      if ((yi < yf && yj >= yf) || (yj < yf && yi >= yf)) {
        nodes.push_back(px[i] + (yf - yi) / (yj - yi) * (px[j] - px[i]));
      }
    }
    std::sort(nodes.begin(), nodes.end());
    for (size_t k = 0; k + 1 < nodes.size(); k += 2) {
      const int x0 = std::max(xOff, (int)std::ceil(nodes[k] - 0.5f));
      const int x1 =
          std::min(xOff + subW - 1, (int)std::floor(nodes[k + 1] - 0.5f));
      for (int x = x0; x <= x1; x++) {
        outMask[(size_t)y * gridW + x] = 1;
      }
    }
  }
}

void SubjectEditorUpdateMaskPrev(SubjectEditorState &st) {
  const int W = st.prevW, H = st.prevH;
  st.prevMask.assign((size_t)W * H, 0);
  if (st.mask320.size() != kSubMaskPixels || W <= 0 || H <= 0)
    return;
  std::vector<uint8_t> alphaPrev;
  UpsampleMaskBilinear(st.mask320, kSubMaskSize, W, H, alphaPrev);
  for (size_t i = 0; i < (size_t)W * H; i++) {
    if (alphaPrev[i] >= 128)
      st.prevMask[i] = 1;
  }
}

void SubjectEditorRunAuto(SubjectEditorState &st) {
  if (RunSubCutInference(st.srcPx, st.monSize, st.mask320)) {
    bool anyFg = false;
    for (uint8_t m : st.mask320)
      if (m >= 128) {
        anyFg = true;
        break;
      }
    if (!anyFg) {
      std::vector<uint8_t> cvFull;
      if (AutoDetectSubjectPureCV(st.srcPx, st.monSize, cvFull)) {
        for (int y = 0; y < kSubMaskSize; y++) {
          const int sy = (y * st.monSize.cy) / kSubMaskSize;
          for (int x = 0; x < kSubMaskSize; x++) {
            st.mask320[(size_t)y * kSubMaskSize + x] =
                cvFull[(size_t)sy * st.monSize.cx +
                       (x * st.monSize.cx) / kSubMaskSize]
                    ? 220
                    : 0;
          }
        }
      }
    }
    st.statusText = L"1 Add / 2 Remove  |  B Brush (Wheel size) / L Lasso  |  "
                    L"Z Undo  |  Enter Apply";
  } else {
    st.mask320.assign(kSubMaskPixels, 0);
    std::vector<uint8_t> cvFull;
    if (AutoDetectSubjectPureCV(st.srcPx, st.monSize, cvFull)) {
      for (int y = 0; y < kSubMaskSize; y++) {
        const int sy = (y * st.monSize.cy) / kSubMaskSize;
        for (int x = 0; x < kSubMaskSize; x++) {
          st.mask320[(size_t)y * kSubMaskSize + x] =
              cvFull[(size_t)sy * st.monSize.cx +
                     (x * st.monSize.cx) / kSubMaskSize]
                  ? 220
                  : 0;
        }
      }
    }
    std::wstring mPath;
    int mNorm = 0, mMode = 0;
    bool mDl = false;
    ResolveSubjectModel(mPath, mNorm, mDl, mMode);
    const int dlState = g_subcutDownloadState.load();
    st.statusText =
        mMode == 3 ? L"Pure C++ mode \u2014 manual Brush/Lasso active"
        : mDl && mPath.empty()
            ? (dlState == 3
                   ? L"SubCut download failed (offline?) \u2014 Pure C++ + "
                     L"Brush/Lasso active"
                   : L"Downloading SubCut model (~7.7 MB) \u2014 "
                     L"Brush & Lasso work directly")
        : mPath.empty()
            ? L"Pure C++ auto-detect \u2014 Brush/Lasso active (add .onnx for AI)"
            : (IsOrtRuntimeAvailable()
                   ? L"Pure C++ auto-detect \u2014 ONNX model inference failed"
                   : L"Pure C++ auto-detect \u2014 ONNX Runtime not available");
  }
  SubjectEditorUpdateMaskPrev(st);
}

// Reloads the user's previously saved subject PNG (if any) so re-editing
// continues from their last cutout.
bool SubjectEditorLoadSaved(SubjectEditorState &st,
                            DESKTOP_WALLPAPER_POSITION pos) {
  const std::wstring savedPath = InkSubjectFor(st.wallpaperPath);
  if (savedPath.empty() || !st.wic)
    return false;
  const int W = st.monSize.cx, H = st.monSize.cy;
  if (W <= 0 || H <= 0)
    return false;

  D2D1_RECT_F place{};
  ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
      st.wic.Get(), savedPath.c_str(), st.monSize, pos, &place);
  UINT sw = 0, sh = 0;
  if (!pic || FAILED(pic->GetSize(&sw, &sh)) || !sw || !sh)
    return false;

  std::vector<uint32_t> sp((size_t)sw * sh);
  if (FAILED(pic->CopyPixels(nullptr, sw * 4, (UINT)(sp.size() * 4),
                             reinterpret_cast<BYTE *>(sp.data())))) {
    return false;
  }

  const size_t N = (size_t)W * H;
  std::vector<uint8_t> alpha(N, 0);
  const int sx0 = (int)std::floor(place.left);
  const int sy0 = (int)std::floor(place.top);
  size_t covered = 0;
  for (int y = 0; y < (int)sh; y++) {
    const int dy = y + sy0;
    if (dy < 0 || dy >= H)
      continue;
    for (int x = 0; x < (int)sw; x++) {
      const int dx = x + sx0;
      if (dx >= 0 && dx < W) {
        const uint8_t a = (uint8_t)(sp[(size_t)y * sw + x] >> 24);
        alpha[(size_t)dy * W + dx] = a;
        if (a >= 128)
          covered++;
      }
    }
  }
  if (covered < N / 500)
    return false;

  st.mask320.assign(kSubMaskPixels, 0);
  for (int y = 0; y < kSubMaskSize; y++) {
    const int sy = std::clamp(
        (int)std::lround((double)y * (H - 1) / (kSubMaskSize - 1)), 0, H - 1);
    for (int x = 0; x < kSubMaskSize; x++) {
      const int sx = std::clamp(
          (int)std::lround((double)x * (W - 1) / (kSubMaskSize - 1)), 0, W - 1);
      st.mask320[(size_t)y * kSubMaskSize + x] =
          (alpha[(size_t)sy * W + sx] >= 128) ? 255 : 0;
    }
  }
  st.statusText = L"Loaded saved cutout  |  1 Add / 2 Remove  |  R Reset to AI "
                  L" |  Enter Apply";
  SubjectEditorUpdateMaskPrev(st);
  return true;
}

// Applies Add or Remove intelligently STRICTLY inside `pts` — pixels outside
// `pts` are never modified.
void SubjectEditorApplyLocalLasso(
    SubjectEditorState &st, const std::vector<SubjectEditorState::UvPt> &pts,
    bool isAdd) {
  if (pts.size() < 3 || st.mask320.size() != kSubMaskPixels)
    return;
  std::vector<uint8_t> poly320;
  RasterizePolygon(pts, kSubMaskSize, kSubMaskSize, 0, 0, kSubMaskSize,
                   kSubMaskSize, poly320);

  size_t polyArea = 0;
  for (uint8_t v : poly320)
    if (v)
      polyArea++;
  if (polyArea < 16)
    return;

  float uMin = 1.0f, uMax = 0.0f, vMin = 1.0f, vMax = 0.0f;
  for (const auto &pt : pts) {
    uMin = std::min(uMin, pt.u);
    uMax = std::max(uMax, pt.u);
    vMin = std::min(vMin, pt.v);
    vMax = std::max(vMax, pt.v);
  }
  std::vector<uint8_t> aiMask320;
  bool gotAi = false;
  {
    // Cropped Auto inference around the lassoed region (tighter pad on large
    // loops)
    const int W = st.monSize.cx, H = st.monSize.cy;
    const float bw = (uMax - uMin) * W, bh = (vMax - vMin) * H;
    const float padFrac =
        ((uMax - uMin) >= 0.55f && (vMax - vMin) >= 0.55f) ? 0.15f : 0.35f;
    const float mx = std::max(24.0f, bw * padFrac),
                my = std::max(24.0f, bh * padFrac);
    int x0 = std::max(0, (int)std::floor(uMin * W - mx));
    int y0 = std::max(0, (int)std::floor(vMin * H - my));
    const int maxX1 = std::min(W, std::max(32, (int)std::ceil(uMax * W + mx)));
    const int maxY1 = std::min(H, std::max(32, (int)std::ceil(vMax * H + my)));
    const int cw = std::min(W, std::max(32, maxX1 - x0));
    const int ch = std::min(H, std::max(32, maxY1 - y0));
    if (cw <= 0 || ch <= 0)
      return;
    x0 = std::clamp(x0, 0, W - cw);
    y0 = std::clamp(y0, 0, H - ch);
    std::vector<uint32_t> cropPx((size_t)cw * ch);
    for (int y = 0; y < ch; y++) {
      const uint32_t *srcRow = &st.srcPx[(size_t)(y0 + y) * W + x0];
      std::copy(srcRow, srcRow + cw, &cropPx[(size_t)y * cw]);
    }
    std::vector<uint8_t> cropMask;
    if (RunSubCutInference(cropPx, {cw, ch}, cropMask) &&
        cropMask.size() == kSubMaskPixels) {
      aiMask320.assign(kSubMaskPixels, 0);
      const float gMax = (float)(kSubMaskSize - 1);
      for (int y = 0; y < kSubMaskSize; y++) {
        const float myPos = ((float)y / gMax) * (H - 1);
        const float cy =
            std::clamp((myPos - y0) * gMax / std::max(1, ch - 1), 0.0f, gMax);
        const int cy0 = (int)cy, cy1 = std::min(cy0 + 1, kSubMaskSize - 1);
        const float wy = cy - cy0;
        for (int x = 0; x < kSubMaskSize; x++) {
          if (!poly320[(size_t)y * kSubMaskSize + x])
            continue;
          const float mxPos = ((float)x / gMax) * (W - 1);
          const float cx =
              std::clamp((mxPos - x0) * gMax / std::max(1, cw - 1), 0.0f, gMax);
          const int cx0 = (int)cx, cx1 = std::min(cx0 + 1, kSubMaskSize - 1);
          const float wx = cx - cx0;
          const float v =
              (cropMask[(size_t)cy0 * kSubMaskSize + cx0] * (1.0f - wx) +
               cropMask[(size_t)cy0 * kSubMaskSize + cx1] * wx) *
                  (1.0f - wy) +
              (cropMask[(size_t)cy1 * kSubMaskSize + cx0] * (1.0f - wx) +
               cropMask[(size_t)cy1 * kSubMaskSize + cx1] * wx) *
                  wy;
          aiMask320[(size_t)y * kSubMaskSize + x] =
              (uint8_t)std::clamp((int)std::lround(v), 0, 255);
        }
      }
      gotAi = true;
    }
  }

  size_t aiHits = 0;
  if (gotAi) {
    for (size_t i = 0; i < kSubMaskPixels; i++) {
      if (poly320[i] && aiMask320[i] >= 128)
        aiHits++;
    }
  }

  SubjectEditorPushUndo(st);
  if (isAdd) {
    if (aiHits >= 12) {
      for (size_t i = 0; i < kSubMaskPixels; i++) {
        if (poly320[i])
          st.mask320[i] = std::max(st.mask320[i], aiMask320[i]);
      }
    } else {
      for (size_t i = 0; i < kSubMaskPixels; i++) {
        if (poly320[i])
          st.mask320[i] = 255;
      }
    }
  } else {
    // Remove Lasso: if AI cleanly isolated a sub-object (<88% of loop), remove
    // ONLY that object; otherwise clear the whole loop interior. External areas
    // are untouched either way.
    const bool smartSubObj = (aiHits >= 12 && aiHits < (polyArea * 88) / 100);
    for (size_t i = 0; i < kSubMaskPixels; i++) {
      if (!poly320[i])
        continue;
      if (!smartSubObj || aiMask320[i] >= 128)
        st.mask320[i] = 0;
    }
  }
  SubjectEditorUpdateMaskPrev(st);
}

void SubjectEditorPaintStroke(SubjectEditorState &st, float u, float v,
                              bool isAdd) {
  if (st.mask320.size() != kSubMaskPixels)
    return;
  const float rad320 =
      (float)st.brushRad * (float)kSubMaskSize / (float)std::max(1, st.nw);
  const int cx3 = (int)std::lround(u * (float)(kSubMaskSize - 1));
  const int cy3 = (int)std::lround(v * (float)(kSubMaskSize - 1));
  const int r3 = std::max(2, (int)std::lround(rad320));
  const uint8_t mVal = isAdd ? 255 : 0;
  for (int dy = -r3; dy <= r3; dy++) {
    const int y = cy3 + dy;
    if (y < 0 || y >= kSubMaskSize)
      continue;
    for (int dx = -r3; dx <= r3; dx++) {
      const int x = cx3 + dx;
      if (x >= 0 && x < kSubMaskSize && dx * dx + dy * dy <= r3 * r3) {
        st.mask320[(size_t)y * kSubMaskSize + x] = mVal;
      }
    }
  }
  if (st.prevW > 0 && st.prevH > 0 &&
      st.prevMask.size() == (size_t)st.prevW * st.prevH) {
    const int pr = std::max(3, (int)std::lround((double)st.brushRad * st.prevW /
                                                std::max(1, st.nw)));
    const int px = (int)std::lround(u * (st.prevW - 1));
    const int py = (int)std::lround(v * (st.prevH - 1));
    const uint8_t pv = isAdd ? 1 : 0;
    for (int dy = -pr; dy <= pr; dy++) {
      const int y = py + dy;
      if (y < 0 || y >= st.prevH)
        continue;
      for (int dx = -pr; dx <= pr; dx++) {
        const int x = px + dx;
        if (x >= 0 && x < st.prevW && dx * dx + dy * dy <= pr * pr) {
          st.prevMask[(size_t)y * st.prevW + x] = pv;
        }
      }
    }
  }
}

void SubjectEditorPaintLine(SubjectEditorState &st, float u0, float v0,
                            float u1, float v1, bool isAdd) {
  const float dx = (u1 - u0) * (float)st.nw;
  const float dy = (v1 - v0) * (float)st.nh;
  const int steps =
      std::max(1, (int)std::ceil(std::sqrt(dx * dx + dy * dy) / 3.0f));
  for (int s = 0; s <= steps; s++) {
    const float t = (float)s / (float)steps;
    SubjectEditorPaintStroke(st, u0 + (u1 - u0) * t, v0 + (v1 - v0) * t, isAdd);
  }
}

void SubjectEditorPaint(HWND hwnd, SubjectEditorState &st) {
  if (!st.memDc || !st.dibBits) {
    PAINTSTRUCT ps{};
    BeginPaint(hwnd, &ps);
    EndPaint(hwnd, &ps);
    return;
  }
  uint32_t *buf = static_cast<uint32_t *>(st.dibBits);
  const int W = st.winW, H = st.winH;
  std::fill(buf, buf + (size_t)W * H, 0xFF1A1B1Fu);

  // Draw preview: selected area bright (clean subtle white edge),
  // removed/unselected dimmed
  const int ox = st.canvasRect.left, oy = st.canvasRect.top;
  const int cw = st.prevW, ch = st.prevH;
  for (int y = 0; y < ch; y++) {
    for (int x = 0; x < cw; x++) {
      const size_t si = (size_t)y * cw + x;
      const uint32_t c = st.prevPx[si];
      uint32_t R = (c >> 16) & 255u, G = (c >> 8) & 255u, B = c & 255u;
      const bool fg = st.prevMask[si] != 0;
      bool edge = false;
      if (fg && x > 0 && x + 1 < cw && y > 0 && y + 1 < ch) {
        edge = !st.prevMask[si - 1] || !st.prevMask[si + 1] ||
               !st.prevMask[si - cw] || !st.prevMask[si + cw];
      }
      if (!fg) {
        R /= 4;
        G /= 4;
        B /= 4;
      } else if (edge) {
        R = (R + 245) / 2;
        G = (G + 248) / 2;
        B = (B + 255) / 2;
      }
      buf[(size_t)(oy + y) * W + (ox + x)] =
          0xFF000000u | (R << 16) | (G << 8) | B;
    }
  }

  auto drawPill = [&](const RECT &rc, PCWSTR text, COLORREF fillCol,
                      COLORREF borderCol, COLORREF txtCol) {
    HBRUSH hb = CreateSolidBrush(fillCol);
    HPEN hp = CreatePen(PS_SOLID, 1, borderCol);
    HGDIOBJ ob = SelectObject(st.memDc, hb), op = SelectObject(st.memDc, hp);
    RoundRect(st.memDc, rc.left, rc.top, rc.right, rc.bottom, 8, 8);
    SelectObject(st.memDc, ob);
    SelectObject(st.memDc, op);
    DeleteObject(hb);
    DeleteObject(hp);
    SetTextColor(st.memDc, txtCol);
    RECT tr = rc;
    DrawTextW(st.memDc, text, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  };

  SetBkMode(st.memDc, TRANSPARENT);
  HGDIOBJ oldF = SelectObject(st.memDc, st.titleFont);
  SetTextColor(st.memDc, RGB(236, 238, 244));
  RECT titleRc{16, 8, 320, 42};
  DrawTextW(st.memDc, L"SubCut Subject Editor", -1, &titleRc,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  // Subtle helper under title
  SelectObject(st.memDc, st.uiFont);
  SetTextColor(st.memDc, RGB(140, 146, 160));
  RECT subRc{16, 40, st.rcShape[0].left - 12, 66};
  DrawTextW(
      st.memDc,
      L"Selected = bright, removed = dimmed  (Lasso only edits inside loop)",
      -1, &subRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  // Two primary options: Add / Remove
  const PCWSTR opLbls[2] = {L"1 Add", L"2 Remove"};
  for (int i = 0; i < 2; i++) {
    const bool active = (st.op == i);
    drawPill(st.rcOp[i], opLbls[i], active ? RGB(54, 62, 76) : RGB(33, 35, 41),
             active ? RGB(150, 220, 250) : RGB(68, 72, 82),
             active ? RGB(248, 250, 254) : RGB(175, 180, 192));
  }

  // Two tools right under Add / Remove: Brush / Lasso
  const PCWSTR shapeLbls[2] = {L"B Brush", L"L Lasso"};
  for (int i = 0; i < 2; i++) {
    const bool active = (st.shape == i);
    drawPill(st.rcShape[i], shapeLbls[i],
             active ? RGB(45, 50, 60) : RGB(29, 31, 37),
             active ? RGB(120, 190, 225) : RGB(58, 62, 72),
             active ? RGB(240, 244, 250) : RGB(160, 166, 178));
  }

  // Show glowing Lasso contour only while actively drawing
  if (st.dragging && st.dragShape == SubjectEditorState::ShapeLasso &&
      st.dragLasso.size() >= 2) {
    std::vector<POINT> gdiPts(st.dragLasso.size());
    for (size_t i = 0; i < st.dragLasso.size(); i++) {
      gdiPts[i].x =
          ox +
          std::clamp((int)std::lround(st.dragLasso[i].u * (cw - 1)), 0, cw - 1);
      gdiPts[i].y =
          oy +
          std::clamp((int)std::lround(st.dragLasso[i].v * (ch - 1)), 0, ch - 1);
    }
    HPEN hpDark = CreatePen(PS_SOLID, 4, RGB(12, 16, 22));
    HPEN hpGlow = CreatePen(
        PS_SOLID, 2, st.dragIsAdd ? RGB(110, 235, 255) : RGB(220, 224, 235));
    HGDIOBJ op = SelectObject(st.memDc, hpDark);
    Polyline(st.memDc, gdiPts.data(), (int)gdiPts.size());
    SelectObject(st.memDc, hpGlow);
    Polyline(st.memDc, gdiPts.data(), (int)gdiPts.size());
    if (gdiPts.size() >= 3) {
      HPEN hpClose = CreatePen(PS_DOT, 1, RGB(190, 240, 255));
      SelectObject(st.memDc, hpClose);
      MoveToEx(st.memDc, gdiPts.back().x, gdiPts.back().y, nullptr);
      LineTo(st.memDc, gdiPts[0].x, gdiPts[0].y);
      SelectObject(st.memDc, op);
      DeleteObject(hpClose);
    }
    HBRUSH hbAnchor = CreateSolidBrush(RGB(255, 255, 255));
    HGDIOBJ ob = SelectObject(st.memDc, hbAnchor);
    SelectObject(st.memDc, hpDark);
    Ellipse(st.memDc, gdiPts[0].x - 4, gdiPts[0].y - 4, gdiPts[0].x + 4,
            gdiPts[0].y + 4);
    SelectObject(st.memDc, ob);
    SelectObject(st.memDc, op);
    DeleteObject(hbAnchor);
    DeleteObject(hpGlow);
    DeleteObject(hpDark);
  }

  // Brush cursor circle preview on hover/drag for Brush
  if (st.shape == SubjectEditorState::ShapeBrush ||
      (st.dragging && st.dragShape == SubjectEditorState::ShapeBrush)) {
    POINT cur{};
    GetCursorPos(&cur);
    ScreenToClient(hwnd, &cur);
    if (PtInRect(&st.canvasRect, cur)) {
      const int pr = std::max(
          3, (int)std::lround((double)st.brushRad * cw / std::max(1, st.nw)));
      HPEN hpRing = CreatePen(PS_SOLID, 1, RGB(240, 244, 250));
      HGDIOBJ op = SelectObject(st.memDc, hpRing),
              ob = SelectObject(st.memDc, GetStockObject(NULL_BRUSH));
      Ellipse(st.memDc, cur.x - pr, cur.y - pr, cur.x + pr, cur.y + pr);
      SelectObject(st.memDc, op);
      SelectObject(st.memDc, ob);
      DeleteObject(hpRing);
    }
  }

  // Subtle canvas border
  {
    HPEN hp = CreatePen(PS_SOLID, 1, RGB(58, 62, 72));
    HGDIOBJ op = SelectObject(st.memDc, hp),
            ob = SelectObject(st.memDc, GetStockObject(NULL_BRUSH));
    Rectangle(st.memDc, ox - 1, oy - 1, ox + cw + 1, oy + ch + 1);
    SelectObject(st.memDc, op);
    SelectObject(st.memDc, ob);
    DeleteObject(hp);
  }

  // Bottom status + buttons
  SetTextColor(st.memDc, RGB(175, 180, 192));
  RECT stRc{16, st.winH - 46, st.rcReset.left - 10, st.winH - 10};
  DrawTextW(st.memDc, st.statusText.c_str(), -1, &stRc,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  drawPill(st.rcReset, L"Reset (R)", RGB(38, 40, 47), RGB(72, 76, 86),
           RGB(220, 224, 232));
  drawPill(st.rcPngFile, L"Upload Cutout (O)", RGB(38, 40, 47), RGB(72, 76, 86),
           RGB(220, 224, 232));
  drawPill(st.rcCancel, L"Cancel", RGB(38, 40, 47), RGB(72, 76, 86),
           RGB(220, 224, 232));
  drawPill(st.rcApply, L"Apply (Enter)", RGB(42, 130, 88), RGB(70, 210, 140),
           RGB(248, 252, 249));
  SelectObject(st.memDc, oldF);

  PAINTSTRUCT ps;
  HDC hdc = BeginPaint(hwnd, &ps);
  BitBlt(hdc, 0, 0, W, H, st.memDc, 0, 0, SRCCOPY);
  EndPaint(hwnd, &ps);
}

void SubjectEditorFinish(HWND hwnd, SubjectEditorState &st, bool apply) {
  if (apply) {
    const std::wstring dir = GetFastWallpaperCacheDir() + L"\\subjects";
    const std::wstring outPath =
        dir + L"\\" + InkSubjectKey(st.wallpaperPath) + L".png";
    if (SaveSubjectCutoutPng(st.wic.Get(), outPath, st.srcPx, st.monSize.cx,
                             st.monSize.cy, st.mask320)) {
      st.outSubjectPath = outPath;
      st.applied = true;
    }
  }
  st.done = true;
  DestroyWindow(hwnd);
}

LRESULT CALLBACK SubjectEditorProc(HWND hwnd, UINT msg, WPARAM wParam,
                                   LPARAM lParam) {
  auto *st = reinterpret_cast<SubjectEditorState *>(
      GetWindowLongPtrW(hwnd, GWLP_USERDATA));
  if (msg == WM_NCCREATE) {
    auto *cs = reinterpret_cast<CREATESTRUCTW *>(lParam);
    SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                      reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
    return TRUE;
  }
  if (!st)
    return DefWindowProcW(hwnd, msg, wParam, lParam);

  auto ptToCanvasUv = [&](int px, int py, float &u, float &v) {
    u = std::clamp((float)(px - st->canvasRect.left) /
                       (float)std::max(1, st->prevW - 1),
                   0.0f, 1.0f);
    v = std::clamp((float)(py - st->canvasRect.top) /
                       (float)std::max(1, st->prevH - 1),
                   0.0f, 1.0f);
  };

  switch (msg) {
  case WM_SETCURSOR:
    if (LOWORD(lParam) == HTCLIENT) {
      POINT pt{};
      GetCursorPos(&pt);
      ScreenToClient(hwnd, &pt);
      const bool onCanvas = PtInRect(&st->canvasRect, pt) != FALSE;
      SetCursor(LoadCursorW(nullptr, onCanvas ? IDC_CROSS : IDC_ARROW));
      return TRUE;
    }
    break;
  case WM_ERASEBKGND:
    return 1;
  case WM_PAINT:
    SubjectEditorPaint(hwnd, *st);
    return 0;
  case WM_MOUSEWHEEL: {
    const int step = (GET_WHEEL_DELTA_WPARAM(wParam) > 0) ? 3 : -3;
    st->brushRad = std::clamp(st->brushRad + step, 4, 40);
    InvalidateRect(hwnd, nullptr, FALSE);
    return 0;
  }
  case WM_LBUTTONDOWN: {
    const POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    for (int i = 0; i < 2; i++) {
      if (PtInRect(&st->rcOp[i], pt)) {
        st->op = i;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
      if (PtInRect(&st->rcShape[i], pt)) {
        st->shape = i;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
    }
    if (PtInRect(&st->rcReset, pt)) {
      SubjectEditorPushUndo(*st);
      st->dragLasso.clear();
      SubjectEditorRunAuto(*st);
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
    if (PtInRect(&st->rcPngFile, pt)) {
      const std::wstring picked = PickSubject(hwnd);
      if (!picked.empty()) {
        st->outSubjectPath = picked;
        st->applied = true;
        st->done = true;
        DestroyWindow(hwnd);
      }
      return 0;
    }
    if (PtInRect(&st->rcCancel, pt)) {
      SubjectEditorFinish(hwnd, *st, false);
      return 0;
    }
    if (PtInRect(&st->rcApply, pt)) {
      SubjectEditorFinish(hwnd, *st, true);
      return 0;
    }
    if (PtInRect(&st->canvasRect, pt)) {
      float u = 0, v = 0;
      ptToCanvasUv(pt.x, pt.y, u, v);
      bool isAdd = (st->op == SubjectEditorState::OpAdd);
      if (GetKeyState(VK_SHIFT) & 0x8000)
        isAdd = true;
      else if (GetKeyState(VK_MENU) & 0x8000)
        isAdd = false;
      st->dragging = true;
      st->dragIsAdd = isAdd;
      st->dragShape = st->shape;
      if (st->dragShape == SubjectEditorState::ShapeLasso) {
        st->dragLasso.clear();
        st->dragLasso.push_back({u, v});
      } else {
        SubjectEditorPushUndo(*st);
        st->lastBrushU = u;
        st->lastBrushV = v;
        SubjectEditorPaintStroke(*st, u, v, isAdd);
      }
      SetCapture(hwnd);
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  }
  case WM_RBUTTONDOWN: {
    const POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    if (PtInRect(&st->canvasRect, pt)) {
      float u = 0, v = 0;
      ptToCanvasUv(pt.x, pt.y, u, v);
      st->dragging = true;
      st->dragIsAdd = false;
      st->dragShape = SubjectEditorState::ShapeBrush;
      SubjectEditorPushUndo(*st);
      st->lastBrushU = u;
      st->lastBrushV = v;
      SubjectEditorPaintStroke(*st, u, v, false);
      SetCapture(hwnd);
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  }
  case WM_MOUSEMOVE: {
    const POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    if (st->dragging) {
      float u = 0, v = 0;
      ptToCanvasUv(pt.x, pt.y, u, v);
      if (st->dragShape == SubjectEditorState::ShapeLasso) {
        if (st->dragLasso.empty() ||
            std::hypot((u - st->dragLasso.back().u) * st->prevW,
                       (v - st->dragLasso.back().v) * st->prevH) >= 3.0f) {
          st->dragLasso.push_back({u, v});
        }
      } else {
        SubjectEditorPaintLine(*st, st->lastBrushU, st->lastBrushV, u, v,
                               st->dragIsAdd);
        st->lastBrushU = u;
        st->lastBrushV = v;
      }
      InvalidateRect(hwnd, nullptr, FALSE);
    } else if (st->shape == SubjectEditorState::ShapeBrush &&
               PtInRect(&st->canvasRect, pt)) {
      InvalidateRect(hwnd, &st->canvasRect, FALSE);
    }
    return 0;
  }
  case WM_LBUTTONUP:
  case WM_RBUTTONUP: {
    if (st->dragging) {
      st->dragging = false;
      if (GetCapture() == hwnd)
        ReleaseCapture();
      if (st->dragShape == SubjectEditorState::ShapeLasso) {
        if (st->dragLasso.size() >= 3) {
          SubjectEditorApplyLocalLasso(*st, st->dragLasso, st->dragIsAdd);
        }
        st->dragLasso.clear();
      }
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  }
  case WM_KEYDOWN:
    if (wParam == VK_ESCAPE) {
      SubjectEditorFinish(hwnd, *st, false);
      return 0;
    } else if (wParam == VK_RETURN) {
      SubjectEditorFinish(hwnd, *st, true);
      return 0;
    } else if (wParam == '1') {
      st->op = SubjectEditorState::OpAdd;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    } else if (wParam == '2') {
      st->op = SubjectEditorState::OpRemove;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    } else if (wParam == 'B') {
      st->shape = SubjectEditorState::ShapeBrush;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    } else if (wParam == 'L') {
      st->shape = SubjectEditorState::ShapeLasso;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    } else if (wParam == 'Z') {
      if (!st->undoStack.empty()) {
        st->mask320 = std::move(st->undoStack.back());
        st->undoStack.pop_back();
        SubjectEditorUpdateMaskPrev(*st);
        InvalidateRect(hwnd, nullptr, FALSE);
      }
      return 0;
    } else if (wParam == 'R') {
      SubjectEditorPushUndo(*st);
      st->dragLasso.clear();
      SubjectEditorRunAuto(*st);
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    } else if (wParam == 'O') {
      const std::wstring picked = PickSubject(hwnd);
      if (!picked.empty()) {
        st->outSubjectPath = picked;
        st->applied = true;
        st->done = true;
        DestroyWindow(hwnd);
      }
      return 0;
    }
    break;
  case WM_CLOSE:
  case WM_APP_SHUTDOWN:
    SubjectEditorFinish(hwnd, *st, false);
    return 0;
  case WM_DESTROY:
    st->done = true;
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool EditSubjectCutout(HWND owner, const std::wstring &wallpaperPath,
                       std::wstring &outSubjectPath) {
  outSubjectPath.clear();
  SubjectEditorState st;
  if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                              CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(st.wic.GetAddressOf()))) ||
      !st.wic) {
    return false;
  }
  st.wallpaperPath = wallpaperPath;

  POINT cursor{};
  GetCursorPos(&cursor);
  const std::vector<RECT> mons = TargetMonitors(cursor);
  const RECT mon = mons.empty() ? RECT{0, 0, GetSystemMetrics(SM_CXSCREEN),
                                       GetSystemMetrics(SM_CYSCREEN)}
                                : mons[0];
  HMONITOR hMon = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
  MONITORINFO mi{sizeof(mi)};
  const RECT work = (hMon && GetMonitorInfoW(hMon, &mi)) ? mi.rcWork : mon;
  st.monSize = {std::max<LONG>(1, mon.right - mon.left),
                std::max<LONG>(1, mon.bottom - mon.top)};

  DESKTOP_WALLPAPER_POSITION pos = DWPOS_FILL;
  COLORREF bgCol = 0;
  {
    ComPtr<IDesktopWallpaper> dw;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(dw.GetAddressOf())))) {
      dw->GetPosition(&pos);
      dw->GetBackgroundColor(&bgCol);
    }
  }
  D2D1_RECT_F picRect{};
  ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
      st.wic.Get(), wallpaperPath.c_str(), st.monSize, pos, &picRect);
  UINT pw = 0, ph = 0;
  if (!pic || FAILED(pic->GetSize(&pw, &ph)) || !pw || !ph) {
    return false;
  }
  std::vector<uint32_t> px((size_t)pw * ph);
  if (FAILED(pic->CopyPixels(nullptr, pw * 4, (UINT)(px.size() * 4),
                             reinterpret_cast<BYTE *>(px.data())))) {
    return false;
  }
  const size_t N = (size_t)st.monSize.cx * st.monSize.cy;
  const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(bgCol) << 16) |
                      ((uint32_t)GetGValue(bgCol) << 8) |
                      (uint32_t)GetBValue(bgCol);
  st.srcPx.assign(N, bg);
  const int ox = (int)std::floor(picRect.left),
            oy = (int)std::floor(picRect.top);
  for (int y = 0; y < (int)ph; y++) {
    const int dy = y + oy;
    if (dy < 0 || dy >= st.monSize.cy)
      continue;
    for (int x = 0; x < (int)pw; x++) {
      const int dx = x + ox;
      if (dx >= 0 && dx < st.monSize.cx) {
        st.srcPx[(size_t)dy * st.monSize.cx + dx] =
            px[(size_t)y * pw + x] | 0xFF000000u;
      }
    }
  }

  const float erScale = 512.0f / (float)std::max(st.monSize.cx, st.monSize.cy);
  st.nw = std::max(1, (int)std::lround(st.monSize.cx * erScale));
  st.nh = std::max(1, (int)std::lround(st.monSize.cy * erScale));
  st.padLeft = (512 - st.nw) / 2;
  st.padTop = (512 - st.nh) / 2;

  // Fit preview cleanly inside monitor work area
  const int workW = std::max<LONG>(400, work.right - work.left);
  const int workH = std::max<LONG>(300, work.bottom - work.top);
  const int pad = 16, topBar = 72, botBar = 56;
  const int maxCanvasW = std::min(1080, workW * 68 / 100 - pad * 2);
  const int maxCanvasH = std::min(680, workH * 72 / 100 - topBar - botBar);
  const double pScale = std::min((double)maxCanvasW / st.monSize.cx,
                                 (double)maxCanvasH / st.monSize.cy);
  st.prevW = std::max(320, (int)std::lround(st.monSize.cx * pScale));
  st.prevH = std::max(180, (int)std::lround(st.monSize.cy * pScale));
  st.winW = st.prevW + pad * 2;
  st.winH = topBar + st.prevH + botBar;
  st.canvasRect = {pad, topBar, pad + st.prevW, topBar + st.prevH};

  st.prevPx.resize((size_t)st.prevW * st.prevH);
  for (int y = 0; y < st.prevH; y++) {
    const int sy = (y * st.monSize.cy) / st.prevH;
    for (int x = 0; x < st.prevW; x++) {
      st.prevPx[(size_t)y * st.prevW + x] =
          st.srcPx[(size_t)sy * st.monSize.cx + (x * st.monSize.cx) / st.prevW];
    }
  }

  {
    const int bw = 96, gap = 8;
    const int rx = st.winW - pad;
    st.rcOp[1] = {rx - bw, 8, rx, 34};
    st.rcOp[0] = {st.rcOp[1].left - gap - bw, 8, st.rcOp[1].left - gap, 34};
    st.rcShape[1] = {rx - bw, 40, rx, 64};
    st.rcShape[0] = {st.rcShape[1].left - gap - bw, 40,
                     st.rcShape[1].left - gap, 64};
  }
  const int by1 = st.winH - 42, by2 = st.winH - 12;
  st.rcApply = {st.winW - pad - 112, by1, st.winW - pad, by2};
  st.rcCancel = {st.rcApply.left - 8 - 76, by1, st.rcApply.left - 8, by2};
  st.rcPngFile = {st.rcCancel.left - 8 - 132, by1, st.rcCancel.left - 8, by2};
  st.rcReset = {st.rcPngFile.left - 8 - 84, by1, st.rcPngFile.left - 8, by2};

  if (!SubjectEditorLoadSaved(st, pos)) {
    SubjectEditorRunAuto(st);
  }

  HINSTANCE inst = SelfModuleInstance();
  WNDCLASSW wc{};
  wc.lpfnWndProc = SubjectEditorProc;
  wc.hInstance = inst;
  wc.hCursor = LoadCursorW(nullptr, IDC_CROSS);
  wc.lpszClassName = kSubjectEditorClass;
  const bool edClassReg = RegisterClassW(&wc) != 0;

  HDC screenDc = GetDC(nullptr);
  st.memDc = CreateCompatibleDC(screenDc);
  BITMAPINFO bmi{};
  bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth = st.winW;
  bmi.bmiHeader.biHeight = -st.winH;
  bmi.bmiHeader.biPlanes = 1;
  bmi.bmiHeader.biBitCount = 32;
  bmi.bmiHeader.biCompression = BI_RGB;
  st.dib =
      CreateDIBSection(st.memDc, &bmi, DIB_RGB_COLORS, &st.dibBits, nullptr, 0);
  ReleaseDC(nullptr, screenDc);

  HGDIOBJ oldBmp = st.dib ? SelectObject(st.memDc, st.dib) : nullptr;
  st.uiFont =
      CreateFontW(-14, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                  OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                  DEFAULT_PITCH, L"Segoe UI");
  st.titleFont =
      CreateFontW(-16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                  CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

  const int wx = work.left + (workW - st.winW) / 2;
  const int wy = work.top + (workH - st.winH) / 2;
  HWND edHwnd = edClassReg
                    ? CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                                      kSubjectEditorClass,
                                      L"SubCut Subject Editor",
                                      WS_POPUP | WS_VISIBLE, wx, wy, st.winW,
                                      st.winH, owner, nullptr, inst, &st)
                    : nullptr;
  if (edHwnd) {
    {
      SrwExclusiveGuard guard(&g_modalLock);
      g_editorHwnd = edHwnd;
    }
    const BOOL dark = TRUE;
    const DWORD round = 2; // DWMWCP_ROUND
    DwmSetWindowAttribute(edHwnd, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(edHwnd, 33, &round, sizeof(round));
    SetForegroundWindow(edHwnd);
    SetFocus(edHwnd);
    InvalidateRect(edHwnd, nullptr, FALSE);
    MSG msg;
    while (!st.done && !g_unloading && GetMessageW(&msg, nullptr, 0, 0) > 0) {
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }
    {
      SrwExclusiveGuard guard(&g_modalLock);
      if (g_editorHwnd == edHwnd) {
        g_editorHwnd = nullptr;
      }
    }
    if (IsWindow(edHwnd))
      DestroyWindow(edHwnd);
  }
  if (edClassReg) {
    UnregisterClassW(kSubjectEditorClass, inst);
  }

  if (oldBmp)
    SelectObject(st.memDc, oldBmp);
  if (st.dib)
    DeleteObject(st.dib);
  if (st.memDc)
    DeleteDC(st.memDc);
  if (st.uiFont)
    DeleteObject(st.uiFont);
  if (st.titleFont)
    DeleteObject(st.titleFont);

  if (st.applied && !st.outSubjectPath.empty()) {
    outSubjectPath = st.outSubjectPath;
    return true;
  }
  return false;
}

// ---------------------------------------------------------------------------
// The mod's thread: hidden window (hotkeys), named events, message loop
// ---------------------------------------------------------------------------

void RunAction(int action) {
  switch (action) {
  case ActionPicker:
    OpenPanel();
    break;
  case ActionNext:
    StepWallpaper(+1);
    break;
  case ActionPrev:
    StepWallpaper(-1);
    break;
  case ActionRandom:
    StepWallpaper(0);
    break;
  }
}

LRESULT CALLBACK MessageProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
  switch (msg) {
  case WM_APP_SHUTDOWN:
    PostQuitMessage(0);
    return 0;
  case WM_HOTKEY:
    if (wParam >= 1 && wParam <= 4) {
      RunAction((int)wParam - 1);
    } else if (wParam >= kExtraHotkeyBaseId) {
      const size_t idx = (size_t)(wParam - kExtraHotkeyBaseId);
      if (idx < g_cfg.extraFolders.size()) {
        OpenPanel(g_cfg.extraFolders[idx].folder);
      }
    }
    return 0;
  case WM_APP_RELOAD:
    LoadConfig();
    if (UsesSubject(g_cfg.transition)) {
      EnsureSubCutModelAsync();
    }
    RegisterHotkeys();
    LiveManager_OnSettingsChanged();
    LiveManager_WakeAll();
    return 0;
  case WM_APP_ORT_USED:
    SetTimer(hwnd, kOrtIdleTimer, 15000, nullptr);
    return 0;
  case WM_APP_LIVE_HIBERNATE:
    LiveManager_HibernateSession(reinterpret_cast<LiveSession *>(lParam));
    return 0;
  case WM_APP_LIVE_WAKE:
    LiveManager_ResumeHibernated();
    return 0;
  case WM_DISPLAYCHANGE:
    LiveManager_EnsureAllZOrder();
    return 0;
  case WM_WTSSESSION_CHANGE:
    if (wParam == 0x7 /* WTS_SESSION_LOCK */) {
      g_sessionLocked = true;
      LiveManager_WakeAll();
    } else if (wParam == 0x8 /* WTS_SESSION_UNLOCK */) {
      g_sessionLocked = false;
      LiveManager_WakeAll();
      LiveManager_ResumeHibernated();
    }
    return 0;
  case WM_POWERBROADCAST:
    if (wParam == PBT_POWERSETTINGCHANGE && lParam != 0) {
      const auto *pbs =
          reinterpret_cast<const POWERBROADCAST_SETTING *>(lParam);
      if (IsEqualGUID(pbs->PowerSetting, kGuidPowerSavingStatus)) {
        LiveManager_WakeAll();
        LiveManager_ResumeHibernated();
      }
    } else if (wParam == PBT_APMPOWERSTATUSCHANGE) {
      LiveManager_WakeAll();
      LiveManager_ResumeHibernated();
    }
    return TRUE;
  case WM_APP_STEPDONE:
    if (g_stepPending && g_busy == 0 && !g_unloading) {
      g_stepPending = false;
      StepWallpaper(g_pendingStep);
    }
    return 0;
  case WM_TIMER:
    if (wParam == kHotkeyRetryTimer) {
      const int prevRetries = g_hotkeyRetries;
      g_hotkeyRetries = std::max(0, g_hotkeyRetries - 1);
      const int left = TryRegisterHotkeys(prevRetries == 1);
      if (left == 0) {
        KillTimer(hwnd, kHotkeyRetryTimer);
      } else if (prevRetries == 1) {
        // Keep checking every 15s in case desktop/hotkey clears later.
        SetTimer(hwnd, kHotkeyRetryTimer, 15000, nullptr);
      }
    } else if (wParam == kLiveRestoreTimer) {
      g_liveRestoreRetries = std::max(0, g_liveRestoreRetries - 1);
      if (!g_liveEnabled.load() || g_unloading ||
          LiveManager_RestorePersisted() || g_liveRestoreRetries == 0) {
        KillTimer(hwnd, kLiveRestoreTimer);
      }
    } else if (wParam == kLiveHibernateTimer) {
      LiveManager_ResumeHibernated();
    } else if (wParam == kOrtIdleTimer) {
      if (g_unloading) {
        KillTimer(hwnd, kOrtIdleTimer);
      } else {
        const ULONGLONG last = g_ortLastUsedMs.load();
        if (last == 0) {
          KillTimer(hwnd, kOrtIdleTimer);
        } else if (GetTickCount64() - last >= 15000ULL) {
          if (TryAcquireSRWLockExclusive(&g_ort.lock)) {
            const bool loaded = (g_ort.sess != nullptr || g_ort.dll != nullptr);
            const bool idle =
                !g_unloading && loaded &&
                GetTickCount64() - g_ortLastUsedMs.load() >= 15000ULL;
            ReleaseSRWLockExclusive(&g_ort.lock);
            if (!loaded) {
              KillTimer(hwnd, kOrtIdleTimer);
            } else if (idle) {
              KillTimer(hwnd, kOrtIdleTimer);
              OrtSubjectCleanup();
              g_maskRam.Clear();
            }
          } else {
            SetTimer(hwnd, kOrtIdleTimer, 5000, nullptr);
          }
        }
      }
    }
    return 0;
  case WM_APP_PICKFOLDER: {
    const std::wstring folder = PickFolder(hwnd);
    if (!folder.empty()) {
      Wh_SetStringValue(L"pickedFolder", folder.c_str());
      g_cfg.folder = folder;
      // (Only with pictures in it, or it would ask again and
      // again.)
      if (!ListWallpapers(folder).empty()) {
        OpenPanel();
      }
    }
    return 0;
  }
  case WM_APP_PICKSUBJECT: {
    const std::wstring wallpaper = g_pendingWallpaper;
    g_pendingWallpaper.clear();
    if (wallpaper.empty()) {
      return 0;
    }
    std::wstring subject;
    if (EditSubjectCutout(hwnd, wallpaper, subject) && !subject.empty()) {
      Wh_SetStringValue(InkSubjectKey(wallpaper).c_str(), subject.c_str());
      RecordSubjectWallpaperSource(wallpaper, subject);
      ApplyWallpaper(wallpaper, true, subject);
    } else if (!g_unloading) {
      OpenPanel();
    }
    return 0;
  }
  case WM_DESTROY:
    KillTimer(hwnd, kOrtIdleTimer);
    KillTimer(hwnd, kLiveHibernateTimer);
    KillTimer(hwnd, kLiveRestoreTimer);
    if (g_powerSavingNotify) {
      UnregisterPowerSettingNotification(g_powerSavingNotify);
      g_powerSavingNotify = nullptr;
    }
    PostQuitMessage(0);
    return 0;
  }
  return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool IsNonShellExplorerProcess() {
  const PCWSTR cmd = GetCommandLineW();
  if (!cmd)
    return false;
  return StrStrIW(cmd, L"-tool-mod") != nullptr ||
         StrStrIW(cmd, L"/factory,") != nullptr ||
         StrStrIW(cmd, L"/separate") != nullptr;
}

DWORD WINAPI MainThreadProc(LPVOID) {
  // Wait for this process to become the desktop shell owner so -tool-mod or
  // ordinary File Explorer folder windows never steal the singleton mutex.
  const DWORD myPid = GetCurrentProcessId();
  bool isShellOwner = false;
  for (int waited = 0; waited < 30000 && !g_unloading; waited += 200) {
    HWND shellWnd = GetShellWindow();
    if (!shellWnd)
      shellWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (shellWnd) {
      DWORD shellPid = 0;
      GetWindowThreadProcessId(shellWnd, &shellPid);
      if (shellPid == myPid) {
        isShellOwner = true;
        break;
      }
      if (shellPid != 0) {
        break;
      }
    }
    if (WaitForSingleObject(g_stop, 200) == WAIT_OBJECT_0) {
      return 0;
    }
  }
  if (!isShellOwner || g_unloading) {
    return 0;
  }

  g_mutex = CreateMutex(nullptr, FALSE, L"Local\\WallpaperManagerMod");
  if (g_mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
    CloseHandle(g_mutex);
    g_mutex = nullptr;
    return 0;
  }

  struct ScopedMainTidReset {
    ScopedMainTidReset() {
      SrwExclusiveGuard guard(&g_modalLock);
      g_mainThreadId.store(GetCurrentThreadId());
    }
    ~ScopedMainTidReset() {
      SrwExclusiveGuard guard(&g_modalLock);
      g_mainThreadId.store(0);
    }
  } mainTidGuard;

  SetThreadDpiPerMonitorV2Safe();
  const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  HINSTANCE instance = SelfModuleInstance();
  WNDCLASS wc{};
  wc.lpfnWndProc = MessageProc;
  wc.hInstance = instance;
  wc.lpszClassName = kMessageClass;
  const bool msgClassRegistered = RegisterClass(&wc) != 0;

  WNDCLASSW liveWc{};
  liveWc.lpfnWndProc = LiveHostProc;
  liveWc.hInstance = instance;
  liveWc.lpszClassName = kLiveWindowClass;
  g_liveClassRegistered = (RegisterClassW(&liveWc) != 0);

  HWND hwnd = msgClassRegistered
                  ? CreateWindowEx(WS_EX_TOOLWINDOW, kMessageClass, L"",
                                   WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                   instance, nullptr)
                  : nullptr;
  g_hwnd = hwnd;
  if (hwnd && !g_unloading) {
    g_powerSavingNotify = RegisterPowerSettingNotification(
        hwnd, &kGuidPowerSavingStatus, DEVICE_NOTIFY_WINDOW_HANDLE);
    RegisterEnergySaverWnfNotifications();
    bool wtsRegistered = false;
    bool wtsLoaded = false;
    HMODULE wtsMod = GetModuleHandleW(L"wtsapi32.dll");
    if (!wtsMod) {
      wtsMod = LoadLibraryExW(L"wtsapi32.dll", nullptr,
                              LOAD_LIBRARY_SEARCH_SYSTEM32);
      wtsLoaded = (wtsMod != nullptr);
    }
    if (wtsMod) {
      using FnWtsReg = BOOL(WINAPI *)(HWND, DWORD);
      if (auto fn = (FnWtsReg)GetProcAddress(wtsMod, "WTSRegisterSessionNotification")) {
        wtsRegistered = (fn(hwnd, 0 /* NOTIFY_FOR_THIS_SESSION */) != FALSE);
      }
    }
    LoadConfig();
    if (UsesSubject(g_cfg.transition)) {
      EnsureSubCutModelAsync();
    }
    g_lastPath = GetStoredString(L"lastPath");
    RegisterHotkeys();
    if (!LiveManager_RestorePersisted()) {
      ScheduleLiveRestoreRetry(hwnd);
    }
    PruneCacheDirLru(LiveFramesDir(), 16, 24ULL * 1024 * 1024);
    const std::wstring cacheRoot = GetFastWallpaperCacheDir();
    if (!cacheRoot.empty()) {
      PruneCacheDirLru(cacheRoot + L"\\masks", 64, 4ULL * 1024 * 1024);
      PruneDeletedWallpaperSubjects();
    }
    bool running = true;
    while (running) {
      const DWORD wait =
          MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT);
      if (wait == WAIT_OBJECT_0) {
        break; // stop
      }
      MSG msg;
      while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
          running = false;
          break;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
      }
    }
    for (int i = 0; i < 4; i++) {
      UnregisterHotKey(hwnd, i + 1);
    }
    for (size_t i = 0; i < g_extraHotkeyOk.size(); i++) {
      UnregisterHotKey(hwnd, kExtraHotkeyBaseId + (int)i);
    }
    if (wtsRegistered && wtsMod) {
      using FnWtsUnreg = BOOL(WINAPI *)(HWND);
      if (auto fn = (FnWtsUnreg)GetProcAddress(wtsMod,
                                               "WTSUnRegisterSessionNotification")) {
        fn(hwnd);
      }
    }
    if (wtsLoaded && wtsMod) {
      FreeLibrary(wtsMod);
    }
    UnregisterEnergySaverWnfNotifications();
  }
  LiveManager_StopAll();
  ClosePanel();
  if (hwnd) {
    DestroyWindow(hwnd);
  }
  g_hwnd = nullptr;
  if (msgClassRegistered) {
    UnregisterClass(kMessageClass, instance);
  }
  if (g_panelClassRegistered) {
    UnregisterClass(kPanelClass, instance);
    g_panelClassRegistered = false;
  }
  if (g_dimClassRegistered) {
    UnregisterClass(kDimClass, instance);
    g_dimClassRegistered = false;
  }
  if (SUCCEEDED(com)) {
    CoUninitialize();
  }
  return 0;
}

// ---------------------------------------------------------------------------
// Lock screen live wallpaper host (LockApp.exe XAML visual tree + SwapChain)
// ---------------------------------------------------------------------------

struct WinRtComApi {
  decltype(&RoGetActivationFactory) roGetActivationFactory = nullptr;
  decltype(&RoActivateInstance) roActivateInstance = nullptr;
  decltype(&WindowsCreateStringReference) createStringRef = nullptr;
  decltype(&WindowsGetStringRawBuffer) getStringRaw = nullptr;
  decltype(&WindowsDeleteString) deleteString = nullptr;
  bool valid = false;
};

static WinRtComApi GetWinRtComApi() {
  WinRtComApi api;
  HMODULE combase = GetModuleHandleW(L"combase.dll");
  if (!combase) {
    combase =
        LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  if (!combase) {
    return api;
  }
  api.roGetActivationFactory = (decltype(&RoGetActivationFactory))GetProcAddress(
      combase, "RoGetActivationFactory");
  api.roActivateInstance =
      (decltype(&RoActivateInstance))GetProcAddress(combase, "RoActivateInstance");
  api.createStringRef =
      (decltype(&WindowsCreateStringReference))GetProcAddress(
          combase, "WindowsCreateStringReference");
  api.getStringRaw = (decltype(&WindowsGetStringRawBuffer))GetProcAddress(
      combase, "WindowsGetStringRawBuffer");
  api.deleteString = (decltype(&WindowsDeleteString))GetProcAddress(
      combase, "WindowsDeleteString");
  api.valid = api.roGetActivationFactory && api.createStringRef &&
              api.getStringRaw && api.deleteString;
  return api;
}

// {F92F19D2-3ADE-45A6-A20C-F6F1EA90554B}
constexpr GUID kIidSwapChainPanelNative = {
    0xF92F19D2,
    0x3ADE,
    0x45A6,
    {0xA2, 0x0C, 0xF6, 0xF1, 0xEA, 0x90, 0x55, 0x4B}};
// {676D0BE9-B65C-41C6-BA40-58CF87F201C1}
constexpr GUID kIidUIElement = {
    0x676D0BE9,
    0xB65C,
    0x41C6,
    {0xBA, 0x40, 0x58, 0xCF, 0x87, 0xF2, 0x01, 0xC1}};
// {A391D09B-4A99-4B7C-9D8D-6FA5D01F6FBF}
constexpr GUID kIidFrameworkElement = {
    0xA391D09B,
    0x4A99,
    0x4B7C,
    {0x9D, 0x8D, 0x6F, 0xA5, 0xD0, 0x1F, 0x6F, 0xBF}};
// {5C526665-F60E-4912-AF59-5FE0680F089D}
constexpr GUID kIidDependencyObject = {
    0x5C526665,
    0xF60E,
    0x4912,
    {0xAF, 0x59, 0x5F, 0xE0, 0x68, 0x0F, 0x08, 0x9D}};
// {A50A4BBD-8361-469C-90DA-E9A40C7474DF}
constexpr GUID kIidPanel = {
    0xA50A4BBD,
    0x8361,
    0x469C,
    {0x90, 0xDA, 0xE9, 0xA4, 0x0C, 0x74, 0x74, 0xDF}};
// {B4C1E3AC-8768-5B9D-A661-F63330B8507B}
constexpr GUID kIidVectorUIElement = {
    0xB4C1E3AC,
    0x8768,
    0x5B9D,
    {0xA6, 0x61, 0xF6, 0x33, 0x30, 0xB8, 0x50, 0x7B}};
// {C589644F-EBA8-427A-B75A-9F1F93A11AE9}
constexpr GUID kIidSwapChainPanel = {
    0xC589644F,
    0xEBA8,
    0x427A,
    {0xB7, 0x5A, 0x9F, 0x1F, 0x93, 0xA1, 0x1A, 0xE9}};
// {F38F8D7F-1A48-49CB-86D2-10EAAAF6FD70}
constexpr GUID kIidSwapChainPanelFactory = {
    0xF38F8D7F,
    0x1A48,
    0x49CB,
    {0x86, 0xD2, 0x10, 0xEA, 0xAA, 0xF6, 0xFD, 0x70}};
// {93328409-4EA1-4AFA-83DC-0C4E73E88BB1}
constexpr GUID kIidWindowStatics = {
    0x93328409,
    0x4EA1,
    0x4AFA,
    {0x83, 0xDC, 0x0C, 0x4E, 0x73, 0xE8, 0x8B, 0xB1}};
// {3276167D-C9F6-462D-9DE2-AE4C1FD8C2E5}
constexpr GUID kIidWindow = {
    0x3276167D,
    0xC9F6,
    0x462D,
    {0x9D, 0xE2, 0xAE, 0x4C, 0x1F, 0xD8, 0xC2, 0xE5}};
// {E75758C4-D25D-4B1D-971F-596F17F12BAA}
constexpr GUID kIidVisualTreeHelperStatics = {
    0xE75758C4,
    0xD25D,
    0x4B1D,
    {0x97, 0x1F, 0x59, 0x6F, 0x17, 0xF1, 0x2B, 0xAA}};
// {6FE69556-704A-47A0-8F24-C28D936FDA47}
constexpr GUID kGuidConsoleDisplayState = {
    0x6FE69556,
    0x704A,
    0x47A0,
    {0x8F, 0x24, 0xC2, 0x8D, 0x93, 0x6F, 0xDA, 0x47}};

struct AbiWinSize {
  float Width;
  float Height;
};
struct AbiWinPoint {
  float X;
  float Y;
};
struct AbiWinRect {
  float X;
  float Y;
  float Width;
  float Height;
};
struct AbiWinThickness {
  double Left;
  double Top;
  double Right;
  double Bottom;
};

struct IWindowStaticsAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Current(void **) = 0;
};

struct IWindowAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Bounds(AbiWinRect *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Visible(bool *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Content(void **) = 0;
};

struct IVisualTreeHelperStaticsAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE
  FindElementsInHostCoordinatesPoint(AbiWinPoint, void *, void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE
  FindElementsInHostCoordinatesRect(AbiWinRect, void *, void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE
  FindAllElementsInHostCoordinatesPoint(AbiWinPoint, void *, bool, void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE
  FindAllElementsInHostCoordinatesRect(AbiWinRect, void *, bool, void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetChild(void *, int32_t, void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetChildrenCount(void *, int32_t *) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetParent(void *, void **) = 0;
};

struct ISwapChainPanelNativeAbi : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE SetSwapChain(IDXGISwapChain *swapChain) = 0;
};

struct IUIElementAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_DesiredSize(AbiWinSize *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_AllowDrop(bool *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_AllowDrop(bool) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Opacity(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Opacity(double) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Clip(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Clip(void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_RenderTransform(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_RenderTransform(void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Projection(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Projection(void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_RenderTransformOrigin(AbiWinPoint *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_RenderTransformOrigin(AbiWinPoint) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsHitTestVisible(bool *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsHitTestVisible(bool) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Visibility(int32_t *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Visibility(int32_t) = 0;
};

struct IFrameworkElementAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Triggers(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Resources(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Resources(void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Tag(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Tag(void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Language(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Language(void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ActualWidth(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ActualHeight(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Width(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Width(double) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Height(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Height(double) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_MinWidth(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_MinWidth(double) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_MaxWidth(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_MaxWidth(double) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_MinHeight(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_MinHeight(double) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_MaxHeight(double *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_MaxHeight(double) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_HorizontalAlignment(int32_t *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_HorizontalAlignment(int32_t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_VerticalAlignment(int32_t *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_VerticalAlignment(int32_t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Margin(AbiWinThickness *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Margin(AbiWinThickness) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Name(HSTRING *) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Name(HSTRING) = 0;
};

struct IPanelAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Children(void **) = 0;
};

struct IVectorUIElementAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE GetAt(uint32_t, void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Size(uint32_t *) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetView(void **) = 0;
  virtual HRESULT STDMETHODCALLTYPE IndexOf(void *, uint32_t *, bool *) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetAt(uint32_t, void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE InsertAt(uint32_t, void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE RemoveAt(uint32_t) = 0;
};

struct ISwapChainPanelAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_CompositionScaleX(float *) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_CompositionScaleY(float *) = 0;
};

struct ISwapChainPanelFactoryAbi : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(void *, void **,
                                                   void **) = 0;
};

struct LockAppState {
  SRWLOCK lock = SRWLOCK_INIT;
  std::atomic<HWND> coreHwnd{nullptr};
  std::atomic<bool> displayOff{false};
  std::atomic<bool> sessionUnlocked{false};
  std::atomic<bool> wtsRegistered{false};
  std::atomic<bool> wnfRegistered{false};
  std::atomic<bool> hasPanel{false};
  std::atomic<bool> panelIsPassword{false};
  std::atomic<int> activeRev{0};
  std::atomic<LONG> clientW{1920};
  std::atomic<LONG> clientH{1080};
  std::atomic<float> scaleX{1.0f};
  std::atomic<float> scaleY{1.0f};
  std::atomic<uint64_t> bindReqSeq{0};
  std::atomic<uint64_t> bindDoneSeq{0};
  HPOWERNOTIFY displayNotify = nullptr;
  HPOWERNOTIFY saverNotify = nullptr;
  ComPtr<IWeakReference> parentWeak;
  ComPtr<IWeakReference> panelWeak;
  int bootSyncLeft = 0;
  LiveSession *session = nullptr;
};

LockAppState g_lockState;
constexpr UINT_PTR kLockSubclassId = 0x46574C4B;
constexpr UINT_PTR kLockSyncTimer = 92;
constexpr UINT_PTR kLockBootSyncTimer = 93;
constexpr PCWSTR kLockSwapChainName = L"WallpaperManagerLockSwapChain";

static UINT g_wmLockBindSc = 0;
static UINT g_wmLockSetVis = 0;
static UINT g_wmLockSync = 0;
static UINT g_wmLockDetach = 0;

static void LockApp_EnsureMsgs() {
  if (!g_wmLockBindSc) {
    g_wmLockBindSc = RegisterWindowMessageW(L"WallpaperManagerLock_BindSC");
    g_wmLockSetVis = RegisterWindowMessageW(L"WallpaperManagerLock_SetVis");
    g_wmLockSync = RegisterWindowMessageW(L"WallpaperManagerLock_Sync");
    g_wmLockDetach = RegisterWindowMessageW(L"WallpaperManagerLock_Detach");
  }
}

static bool LockApp_IsCoreVisible(HWND cw) {
  if (!cw || !IsWindow(cw) || !IsWindowVisible(cw)) {
    return false;
  }
  BOOL cloaked = FALSE;
  if (SUCCEEDED(DwmGetWindowAttribute(cw, DWMWA_CLOAKED, &cloaked,
                                      sizeof(cloaked))) &&
      cloaked) {
    return false;
  }
  return true;
}

bool IsLockScreenPausedByState() {
  if (IsWindowsEnergySaverActive()) {
    return true;
  }
  SYSTEM_POWER_STATUS sps{};
  if (GetSystemPowerStatus(&sps)) {
    if ((sps.SystemStatusFlag & 1) != 0) {
      return true;
    }
    if (g_livePauseBattery.load() && sps.ACLineStatus == 0) {
      return true;
    }
  }
  if (g_lockState.displayOff.load() || g_lockState.sessionUnlocked.load()) {
    return true;
  }
  HWND cw = g_lockState.coreHwnd.load();
  if (!LockApp_IsCoreVisible(cw)) {
    return true;
  }
  return false;
}

bool ShouldPauseLockScreen() {
  if (g_unloading || !g_liveEnabled.load() ||
      g_lockState.activeRev.load() <= 0) {
    return true;
  }
  return IsLockScreenPausedByState();
}

SIZE LockApp_GetTargetPixelSize() {
  LONG w = g_lockState.clientW.load();
  LONG h = g_lockState.clientH.load();
  HWND cw = g_lockState.coreHwnd.load();
  if (cw && IsWindow(cw)) {
    RECT rc{};
    if (GetClientRect(cw, &rc)) {
      if (rc.right - rc.left > 0) {
        w = rc.right - rc.left;
      }
      if (rc.bottom - rc.top > 0) {
        h = rc.bottom - rc.top;
      }
    }
  }
  return {std::max<LONG>(1, w), std::max<LONG>(1, h)};
}

bool LockApp_SyncScaleAndSize(LONG *outW, LONG *outH, float *outSx,
                              float *outSy) {
  const SIZE sz = LockApp_GetTargetPixelSize();
  *outW = sz.cx;
  *outH = sz.cy;
  *outSx = std::max(0.25f, g_lockState.scaleX.load());
  *outSy = std::max(0.25f, g_lockState.scaleY.load());
  return true;
}

void LockApp_UpdateMatrix(IDXGISwapChain1 *swapChain, float sx, float sy) {
  if (!swapChain) {
    return;
  }
  ComPtr<IDXGISwapChain2> sc2;
  if (SUCCEEDED(swapChain->QueryInterface(IID_PPV_ARGS(sc2.GetAddressOf()))) &&
      sc2) {
    DXGI_MATRIX_3X2_F mat{};
    mat._11 = 1.0f / std::max(0.25f, sx);
    mat._22 = 1.0f / std::max(0.25f, sy);
    sc2->SetMatrixTransform(&mat);
  }
}

uint64_t LockApp_BindSwapChain(IDXGISwapChain1 *swapChain, float sx, float sy) {
  if (swapChain) {
    LockApp_UpdateMatrix(swapChain, sx, sy);
  }
  HWND cw = g_lockState.coreHwnd.load();
  if (!cw || !IsWindow(cw)) {
    return g_lockState.bindDoneSeq.load();
  }
  LockApp_EnsureMsgs();
  const uint64_t seq = ++g_lockState.bindReqSeq;
  if (swapChain) {
    swapChain->AddRef();
  }
  if (!PostMessageW(cw, g_wmLockBindSc, (WPARAM)seq, (LPARAM)swapChain)) {
    if (swapChain) {
      swapChain->Release();
    }
    return g_lockState.bindDoneSeq.load();
  }
  return seq;
}

bool LockApp_IsBindDone(uint64_t seq) {
  return g_lockState.bindDoneSeq.load() >= seq;
}

void LockApp_SetPanelVisible(bool visible) {
  HWND cw = g_lockState.coreHwnd.load();
  if (!cw || !IsWindow(cw)) {
    return;
  }
  LockApp_EnsureMsgs();
  PostMessageW(cw, g_wmLockSetVis, visible ? 1 : 0, 0);
}

void LockApp_Wake() {
  SrwSharedGuard guard(&g_lockState.lock);
  LiveSession *s = g_lockState.session;
  if (s && s->wakeEvent) {
    SetEvent(s->wakeEvent);
  }
}

void LockApp_RequestSync() {
  HWND cw = g_lockState.coreHwnd.load();
  if (cw && IsWindow(cw)) {
    LockApp_EnsureMsgs();
    PostMessageW(cw, g_wmLockSync, 0, 0);
  }
}

bool LockApp_ShouldClearUiOnExit(LiveSession *s) {
  AcquireSRWLockShared(&g_lockState.lock);
  const bool clearUi =
      (g_lockState.session == s) ||
      (g_lockState.session == nullptr && g_lockState.activeRev.load() <= 0);
  ReleaseSRWLockShared(&g_lockState.lock);
  return clearUi;
}

static std::atomic<DWORD> g_lockExplicitUnlockTick{0};

struct LockSyncCallParam {
  void (*fn)(HWND);
  HWND hWnd;
};

static SRWLOCK g_lockCallHookLock = SRWLOCK_INIT;
static std::vector<LockSyncCallParam *> g_lockActiveCalls;

static DWORD WINAPI LockApp_DestroySessionThread(LPVOID lp) {
  try {
    LiveManager_DestroySession((LiveSession *)lp);
  } catch (...) {
  }
  return 0;
}

static void LockApp_DestroySessionAsync(LiveSession *old) {
  if (!old) {
    return;
  }
  if (old->stopEvent) {
    SetEvent(old->stopEvent);
  }
  if (!g_trackedThreads.Spawn(LockApp_DestroySessionThread, old)) {
    LiveManager_DestroySession(old);
  }
}

static void LockApp_ClearPanelUiDirect() {
  ComPtr<IWeakReference> pWeak;
  AcquireSRWLockShared(&g_lockState.lock);
  pWeak = g_lockState.panelWeak;
  ReleaseSRWLockShared(&g_lockState.lock);
  if (!pWeak) {
    return;
  }
  ComPtr<IInspectable> scInsp;
  if (FAILED(pWeak->Resolve(__uuidof(IInspectable), scInsp.GetAddressOf())) ||
      !scInsp) {
    return;
  }
  ComPtr<IUIElementAbi> scUi;
  if (SUCCEEDED(scInsp->QueryInterface(kIidUIElement,
                                       (void **)scUi.GetAddressOf())) &&
      scUi) {
    scUi->put_Visibility(1);
  }
  ComPtr<ISwapChainPanelNativeAbi> native;
  if (SUCCEEDED(scInsp->QueryInterface(kIidSwapChainPanelNative,
                                       (void **)native.GetAddressOf())) &&
      native) {
    native->SetSwapChain(nullptr);
  }
}

static void LockApp_ReleaseSession(bool asyncDestroy) {
  LiveSession *old = nullptr;
  AcquireSRWLockExclusive(&g_lockState.lock);
  old = g_lockState.session;
  g_lockState.session = nullptr;
  const int prevRev = g_lockState.activeRev.exchange(0);
  ReleaseSRWLockExclusive(&g_lockState.lock);
  if (old || prevRev > 0) {
    LockApp_Diag(L"ReleaseSession old=%p rev=%d async=%d", old, prevRev,
                 asyncDestroy ? 1 : 0);
    HWND cw = g_lockState.coreHwnd.load();
    if (cw && GetWindowThreadProcessId(cw, nullptr) == GetCurrentThreadId()) {
      LockApp_ClearPanelUiDirect();
    } else {
      LockApp_SetPanelVisible(false);
      LockApp_BindSwapChain(nullptr, 1.0f, 1.0f);
    }
  }
  if (old) {
    if (asyncDestroy && !g_unloading) {
      LockApp_DestroySessionAsync(old);
    } else {
      LiveManager_DestroySession(old);
    }
  }
}

static void LockApp_UpdateSyncTimer(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) {
    return;
  }
  bool hasSess = false;
  {
    SrwSharedGuard guard(&g_lockState.lock);
    hasSess = (g_lockState.session != nullptr);
  }
  bool needSession = false;
  if (!hasSess && g_liveEnabled.load() && !IsLockScreenPausedByState()) {
    const LockScreenLiveMeta meta = ReadLockScreenLiveMeta();
    needSession =
        (meta.rev > 0 && !meta.mediaPath.empty() &&
         GetFileAttributesW(meta.mediaPath.c_str()) != INVALID_FILE_ATTRIBUTES);
  }
  const bool needRetry = !g_unloading && !g_lockState.sessionUnlocked.load() &&
                         !g_lockState.displayOff.load() &&
                         (!g_lockState.hasPanel.load() ||
                          !LockApp_IsCoreVisible(hwnd) || needSession);
  if (needRetry) {
    SetTimer(hwnd, kLockSyncTimer, 250, nullptr);
  } else {
    KillTimer(hwnd, kLockSyncTimer);
  }
}

static void LockApp_RefreshUiMetricsOnUiThread() {
  float dpiScale = 0.0f;
  HWND cw = g_lockState.coreHwnd.load();
  if (cw && IsWindow(cw)) {
    RECT rc{};
    if (GetClientRect(cw, &rc)) {
      if (rc.right - rc.left > 0) {
        g_lockState.clientW = rc.right - rc.left;
      }
      if (rc.bottom - rc.top > 0) {
        g_lockState.clientH = rc.bottom - rc.top;
      }
    }
    const UINT dpi = GetWindowDpiSafe(cw);
    if (dpi >= 24) {
      dpiScale = (float)dpi / 96.0f;
    }
  }
  bool measuredLayout = false;
  ComPtr<IWeakReference> pWeak;
  AcquireSRWLockShared(&g_lockState.lock);
  pWeak = g_lockState.panelWeak;
  ReleaseSRWLockShared(&g_lockState.lock);
  if (pWeak) {
    ComPtr<IInspectable> scInsp;
    if (SUCCEEDED(pWeak->Resolve(__uuidof(IInspectable), scInsp.GetAddressOf())) &&
        scInsp) {
      double aw = 0.0, ah = 0.0;
      ComPtr<IFrameworkElementAbi> fe;
      if (SUCCEEDED(scInsp->QueryInterface(kIidFrameworkElement,
                                           (void **)fe.GetAddressOf())) &&
          fe) {
        fe->get_ActualWidth(&aw);
        fe->get_ActualHeight(&ah);
        measuredLayout = (aw > 1.0 && ah > 1.0);
      }
      ComPtr<ISwapChainPanelAbi> scp;
      if (SUCCEEDED(scInsp->QueryInterface(kIidSwapChainPanel,
                                           (void **)scp.GetAddressOf())) &&
          scp) {
        float sx = 1.0f, sy = 1.0f;
        if (SUCCEEDED(scp->get_CompositionScaleX(&sx)) && sx > 0.1f) {
          if (measuredLayout || sx > 1.05f || dpiScale <= 1.05f) {
            g_lockState.scaleX = sx;
          } else if (dpiScale > 1.05f) {
            g_lockState.scaleX = dpiScale;
          }
        }
        if (SUCCEEDED(scp->get_CompositionScaleY(&sy)) && sy > 0.1f) {
          if (measuredLayout || sy > 1.05f || dpiScale <= 1.05f) {
            g_lockState.scaleY = sy;
          } else if (dpiScale > 1.05f) {
            g_lockState.scaleY = dpiScale;
          }
        }
      }
      if (measuredLayout) {
        const float sx = g_lockState.scaleX.load();
        const float sy = g_lockState.scaleY.load();
        const LONG pw = std::max<LONG>(1, (LONG)std::lround(aw * sx));
        const LONG ph = std::max<LONG>(1, (LONG)std::lround(ah * sy));
        g_lockState.clientW = pw;
        g_lockState.clientH = ph;
      }
    }
  } else if (dpiScale >= 0.25f) {
    g_lockState.scaleX = dpiScale;
    g_lockState.scaleY = dpiScale;
  }
}

static void LockApp_SyncMedia(bool forceRestart) {
  if (g_unloading) {
    return;
  }
  const LockScreenLiveMeta meta = ReadLockScreenLiveMeta();
  HWND cw = g_lockState.coreHwnd.load();
  const bool wantPlay =
      !g_unloading && g_liveEnabled.load() && g_lockState.hasPanel.load() &&
      !g_lockState.sessionUnlocked.load() && LockApp_IsCoreVisible(cw) &&
      !IsLockScreenPausedByState() && meta.rev > 0 && !meta.mediaPath.empty() &&
      GetFileAttributesW(meta.mediaPath.c_str()) != INVALID_FILE_ATTRIBUTES;

  if (!wantPlay) {
    static int lastSkipState = -1;
    const int stateMask =
        (g_liveEnabled.load() ? 1 : 0) |
        (g_lockState.hasPanel.load() ? 2 : 0) |
        (g_lockState.sessionUnlocked.load() ? 4 : 0) |
        (LockApp_IsCoreVisible(cw) ? 8 : 0) |
        (IsLockScreenPausedByState() ? 16 : 0) |
        (meta.rev > 0 ? 32 : 0);
    if (stateMask != lastSkipState) {
      lastSkipState = stateMask;
      LockApp_Diag(L"SyncMedia skip rev=%d mask=0x%x (en=%d panel=%d unlk=%d vis=%d paused=%d)",
                   meta.rev, stateMask, (int)g_liveEnabled.load(),
                   (int)g_lockState.hasPanel.load(),
                   (int)g_lockState.sessionUnlocked.load(),
                   (int)LockApp_IsCoreVisible(cw),
                   (int)IsLockScreenPausedByState());
    }
    if (g_lockState.session != nullptr || g_lockState.activeRev.load() != 0) {
      LockApp_ReleaseSession(true);
    }
    return;
  }

  const int curRev = g_lockState.activeRev.load();
  AcquireSRWLockShared(&g_lockState.lock);
  const bool hasSess = (g_lockState.session != nullptr);
  ReleaseSRWLockShared(&g_lockState.lock);
  if (!forceRestart && hasSess && curRev == meta.rev) {
    LockApp_Wake();
    return;
  }

  LiveSession *old = nullptr;
  AcquireSRWLockExclusive(&g_lockState.lock);
  old = g_lockState.session;
  g_lockState.session = nullptr;
  g_lockState.activeRev = meta.rev;
  ReleaseSRWLockExclusive(&g_lockState.lock);
  if (old) {
    LockApp_DestroySessionAsync(old);
  }

  LockApp_Diag(L"SyncMedia start rev=%d video=%d path=%s", meta.rev,
               meta.isVideo ? 1 : 0, meta.mediaPath.c_str());
  auto *s = new LiveSession();
  s->mediaPath = meta.mediaPath;
  s->frame0Path = meta.frame0Path;
  s->isVideo = meta.isVideo;
  s->allowAudio = false;
  s->isLockScreen = true;
  s->stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  s->wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  if (!s->stopEvent || !s->wakeEvent) {
    LiveManager_DestroySession(s);
    g_lockState.activeRev = 0;
    return;
  }
  s->refCount.fetch_add(1);
  s->thread = CreateThread(nullptr, 0, LivePlayerThreadProc, s, 0, nullptr);
  if (!s->thread) {
    s->refCount--;
    LiveManager_DestroySession(s);
    g_lockState.activeRev = 0;
    return;
  }
  AcquireSRWLockExclusive(&g_lockState.lock);
  if (g_unloading) {
    LiveSession *drop = s;
    ReleaseSRWLockExclusive(&g_lockState.lock);
    LiveManager_DestroySession(drop);
    g_lockState.activeRev = 0;
    return;
  }
  g_lockState.session = s;
  ReleaseSRWLockExclusive(&g_lockState.lock);
}

static void LockApp_DetachPanelOnUiThread() {
  ComPtr<IWeakReference> parentWeak, panelWeak;
  AcquireSRWLockExclusive(&g_lockState.lock);
  parentWeak.Swap(g_lockState.parentWeak);
  panelWeak.Swap(g_lockState.panelWeak);
  g_lockState.hasPanel = false;
  ReleaseSRWLockExclusive(&g_lockState.lock);

  if (panelWeak) {
    ComPtr<IInspectable> scInsp;
    if (SUCCEEDED(panelWeak->Resolve(__uuidof(IInspectable),
                                     scInsp.GetAddressOf())) &&
        scInsp) {
      ComPtr<ISwapChainPanelNativeAbi> native;
      if (SUCCEEDED(scInsp->QueryInterface(kIidSwapChainPanelNative,
                                           (void **)native.GetAddressOf())) &&
          native) {
        native->SetSwapChain(nullptr);
      }
      ComPtr<IUIElementAbi> scUi;
      scInsp->QueryInterface(kIidUIElement, (void **)scUi.GetAddressOf());
      if (scUi) {
        scUi->put_Visibility(1);
      }
      if (parentWeak && scUi) {
        ComPtr<IInspectable> parentInsp;
        if (SUCCEEDED(parentWeak->Resolve(__uuidof(IInspectable),
                                          parentInsp.GetAddressOf())) &&
            parentInsp) {
          ComPtr<IPanelAbi> panel;
          if (SUCCEEDED(parentInsp->QueryInterface(
                  kIidPanel, (void **)panel.GetAddressOf())) &&
              panel) {
            ComPtr<IInspectable> colInsp;
            if (SUCCEEDED(panel->get_Children((void **)colInsp.GetAddressOf())) &&
                colInsp) {
              ComPtr<IVectorUIElementAbi> children;
              if (SUCCEEDED(colInsp->QueryInterface(
                      kIidVectorUIElement,
                      (void **)children.GetAddressOf())) &&
                  children) {
                uint32_t idx = 0;
                bool found = false;
                if (SUCCEEDED(children->IndexOf(scUi.Get(), &idx, &found)) &&
                    found) {
                  children->RemoveAt(idx);
                }
              }
            }
          }
        }
      }
    }
  }
}

static void LockApp_AttachFoundPanelOnUiThread(IInspectable *parentInsp,
                                               IInspectable *bgInsp,
                                               bool isPassword,
                                               const WinRtComApi &api) {
  if (!parentInsp || !bgInsp || !api.valid || g_unloading.load()) {
    return;
  }
  ComPtr<IPanelAbi> panel;
  ComPtr<IUIElementAbi> bgUi;
  if (FAILED(parentInsp->QueryInterface(kIidPanel, (void **)panel.GetAddressOf())) ||
      !panel ||
      FAILED(bgInsp->QueryInterface(kIidUIElement, (void **)bgUi.GetAddressOf())) ||
      !bgUi) {
    LockApp_Diag(L"AttachPanel: parent not IPanel (pw=%d)", (int)isPassword);
    return;
  }

  ComPtr<IInspectable> childrenInsp;
  ComPtr<IVectorUIElementAbi> children;
  if (FAILED(panel->get_Children((void **)childrenInsp.GetAddressOf())) ||
      !childrenInsp ||
      FAILED(childrenInsp->QueryInterface(kIidVectorUIElement,
                                          (void **)children.GetAddressOf())) ||
      !children) {
    return;
  }

  uint32_t count = 0;
  children->get_Size(&count);
  ComPtr<IInspectable> existingScInsp;
  for (uint32_t i = 0; i < count; i++) {
    ComPtr<IInspectable> childInsp;
    if (SUCCEEDED(children->GetAt(i, (void **)childInsp.GetAddressOf())) &&
        childInsp) {
      ComPtr<IFrameworkElementAbi> fe;
      if (SUCCEEDED(childInsp->QueryInterface(kIidFrameworkElement,
                                              (void **)fe.GetAddressOf())) &&
          fe) {
        HSTRING nm = nullptr;
        if (SUCCEEDED(fe->get_Name(&nm)) && nm) {
          PCWSTR raw = api.getStringRaw(nm, nullptr);
          const bool match = raw && wcscmp(raw, kLockSwapChainName) == 0;
          api.deleteString(nm);
          if (match) {
            existingScInsp = childInsp;
            break;
          }
        }
      }
    }
  }

  const bool hadPrevPanel = g_lockState.hasPanel.load();
  if (hadPrevPanel && existingScInsp) {
    ComPtr<IWeakReference> curWeak;
    {
      SrwSharedGuard guard(&g_lockState.lock);
      curWeak = g_lockState.panelWeak;
    }
    if (curWeak) {
      ComPtr<IInspectable> curInsp;
      if (SUCCEEDED(curWeak->Resolve(__uuidof(IInspectable),
                                     curInsp.GetAddressOf())) &&
          curInsp) {
        ComPtr<IUnknown> uOld, uFound;
        if (SUCCEEDED(curInsp.As(&uOld)) &&
            SUCCEEDED(existingScInsp.As(&uFound)) &&
            uOld.Get() == uFound.Get()) {
          g_lockState.panelIsPassword = isPassword;
          return;
        }
      }
    }
  }

  ComPtr<IInspectable> scInsp = existingScInsp;
  if (!scInsp) {
    HSTRING cls{};
    HSTRING_HEADER clsHdr{};
    if (SUCCEEDED(api.createStringRef(L"Windows.UI.Xaml.Controls.SwapChainPanel",
                                      39, &clsHdr, &cls))) {
      ComPtr<ISwapChainPanelFactoryAbi> fac;
      if (SUCCEEDED(api.roGetActivationFactory(cls, kIidSwapChainPanelFactory,
                                               (void **)fac.GetAddressOf())) &&
          fac) {
        ComPtr<IInspectable> inner;
        fac->CreateInstance(nullptr, (void **)inner.GetAddressOf(),
                            (void **)scInsp.GetAddressOf());
      }
      if (!scInsp && api.roActivateInstance) {
        api.roActivateInstance(cls, scInsp.GetAddressOf());
      }
    }
    if (!scInsp) {
      Wh_Log(L"LockApp: failed to create SwapChainPanel");
      return;
    }

    ComPtr<IFrameworkElementAbi> fe;
    if (SUCCEEDED(scInsp->QueryInterface(kIidFrameworkElement,
                                         (void **)fe.GetAddressOf())) &&
        fe) {
      HSTRING nm{};
      HSTRING_HEADER nmHdr{};
      if (SUCCEEDED(api.createStringRef(kLockSwapChainName,
                                        (UINT32)wcslen(kLockSwapChainName),
                                        &nmHdr, &nm))) {
        fe->put_Name(nm);
      }
      fe->put_HorizontalAlignment(3); // Stretch
      fe->put_VerticalAlignment(3);   // Stretch
    }
    ComPtr<IUIElementAbi> scUi;
    if (SUCCEEDED(scInsp->QueryInterface(kIidUIElement,
                                         (void **)scUi.GetAddressOf())) &&
        scUi) {
      scUi->put_IsHitTestVisible(false);
      scUi->put_Visibility(1); // Collapsed until first frame is drawn
      uint32_t bgIdx = 0;
      bool found = false;
      children->IndexOf(bgUi.Get(), &bgIdx, &found);
      const uint32_t insertIdx = found ? std::min(bgIdx + 1, count) : count;
      if (FAILED(children->InsertAt(insertIdx, scUi.Get()))) {
        Wh_Log(L"LockApp: SwapChainPanel InsertAt(%u) failed", insertIdx);
        return;
      }
    }
  } else {
    ComPtr<IUIElementAbi> exUi;
    if (SUCCEEDED(existingScInsp->QueryInterface(kIidUIElement,
                                                 (void **)exUi.GetAddressOf())) &&
        exUi) {
      exUi->put_IsHitTestVisible(false);
      exUi->put_Visibility(1);
    }
    ComPtr<ISwapChainPanelNativeAbi> exNative;
    if (SUCCEEDED(existingScInsp->QueryInterface(
            kIidSwapChainPanelNative, (void **)exNative.GetAddressOf())) &&
        exNative) {
      exNative->SetSwapChain(nullptr);
    }
  }

  if (hadPrevPanel) {
    LockApp_DetachPanelOnUiThread();
  }

  ComPtr<IWeakReferenceSource> pwSrc, scWSrc;
  ComPtr<IWeakReference> pWeak, scWeak;
  if (SUCCEEDED(parentInsp->QueryInterface(IID_PPV_ARGS(pwSrc.GetAddressOf()))) &&
      SUCCEEDED(pwSrc->GetWeakReference(pWeak.GetAddressOf())) && pWeak &&
      SUCCEEDED(scInsp.As(&scWSrc)) &&
      SUCCEEDED(scWSrc->GetWeakReference(scWeak.GetAddressOf())) && scWeak) {
    {
      SrwExclusiveGuard guard(&g_lockState.lock);
      g_lockState.parentWeak = pWeak;
      g_lockState.panelWeak = scWeak;
      g_lockState.hasPanel = true;
      g_lockState.panelIsPassword = isPassword;
    }
    LockApp_RefreshUiMetricsOnUiThread();
    LockApp_Diag(L"AttachPanel ok pw=%d size=%ldx%ld scale=%.2f",
                 (int)isPassword, g_lockState.clientW.load(),
                 g_lockState.clientH.load(), g_lockState.scaleX.load());
    Wh_Log(L"LockApp: attached SwapChainPanel (password=%d)", (int)isPassword);
    LockApp_SyncMedia(hadPrevPanel);
  }
}

static void LockApp_EnsurePanelAttachedOnUiThread(HWND hwnd) {
  if (g_unloading.load() || !hwnd || !IsWindow(hwnd)) {
    return;
  }
  const WinRtComApi api = GetWinRtComApi();
  if (!api.valid) {
    return;
  }

  HSTRING vthCls{};
  HSTRING_HEADER vthHdr{};
  ComPtr<IVisualTreeHelperStaticsAbi> vth;
  HRESULT hrVth = S_OK;
  if (SUCCEEDED(hrVth = api.createStringRef(
                    L"Windows.UI.Xaml.Media.VisualTreeHelper", 38, &vthHdr,
                    &vthCls))) {
    hrVth = api.roGetActivationFactory(vthCls, kIidVisualTreeHelperStatics,
                                       (void **)vth.GetAddressOf());
  }
  if (!vth) {
    LockApp_Diag(L"EnsurePanel: VisualTreeHelper failed hr=0x%08X", hrVth);
    return;
  }

  // Verify whether our currently tracked SwapChainPanel is still live & parented.
  if (g_lockState.hasPanel.load()) {
    ComPtr<IWeakReference> curWeak;
    AcquireSRWLockShared(&g_lockState.lock);
    curWeak = g_lockState.panelWeak;
    ReleaseSRWLockShared(&g_lockState.lock);
    bool stillAttached = false;
    if (curWeak) {
      ComPtr<IInspectable> scInsp;
      if (SUCCEEDED(curWeak->Resolve(__uuidof(IInspectable),
                                     scInsp.GetAddressOf())) &&
          scInsp) {
        ComPtr<IUnknown> scDep;
        ComPtr<IInspectable> scPar;
        if (SUCCEEDED(scInsp->QueryInterface(kIidDependencyObject,
                                             (void **)scDep.GetAddressOf())) &&
            scDep && SUCCEEDED(vth->GetParent(scDep.Get(), (void **)scPar.GetAddressOf())) &&
            scPar) {
          stillAttached = true;
        }
      }
    }
    if (!stillAttached) {
      LockApp_DetachPanelOnUiThread();
    } else if (!g_lockState.panelIsPassword.load()) {
      return;
    }
  }

  HSTRING winCls{};
  HSTRING_HEADER winHdr{};
  ComPtr<IWindowStaticsAbi> winStatics;
  HRESULT hrWin = S_OK;
  if (FAILED(hrWin = api.createStringRef(L"Windows.UI.Xaml.Window", 22,
                                         &winHdr, &winCls)) ||
      FAILED(hrWin = api.roGetActivationFactory(
                 winCls, kIidWindowStatics,
                 (void **)winStatics.GetAddressOf())) ||
      !winStatics) {
    LockApp_Diag(L"EnsurePanel: WindowStatics failed hr=0x%08X", hrWin);
    return;
  }
  ComPtr<IInspectable> winInsp;
  ComPtr<IWindowAbi> win;
  ComPtr<IInspectable> rootInsp;
  HRESULT hrCur = S_OK;
  if (FAILED(hrCur = winStatics->get_Current((void **)winInsp.GetAddressOf())) ||
      !winInsp ||
      FAILED(hrCur = winInsp->QueryInterface(kIidWindow,
                                             (void **)win.GetAddressOf())) ||
      !win ||
      FAILED(hrCur = win->get_Content((void **)rootInsp.GetAddressOf())) ||
      !rootInsp) {
    LockApp_Diag(L"EnsurePanel: Window.Current/Content failed hr=0x%08X win=%p root=%p",
                 hrCur, win.Get(), rootInsp.Get());
    return;
  }

  ComPtr<IInspectable> bestParent, bestBg, candParent, candBg;
  bool foundBest = false, foundCand = false;
  int visited = 0;
  std::queue<ComPtr<IInspectable>> q;
  q.push(rootInsp);
  while (!q.empty() && visited < 4096 && !foundBest && !g_unloading.load()) {
    ComPtr<IInspectable> cur = std::move(q.front());
    q.pop();
    visited++;
    if (!cur) {
      continue;
    }
    ComPtr<IFrameworkElementAbi> fe;
    if (SUCCEEDED(cur->QueryInterface(kIidFrameworkElement,
                                      (void **)fe.GetAddressOf())) &&
        fe) {
      HSTRING nm = nullptr;
      if (SUCCEEDED(fe->get_Name(&nm)) && nm) {
        PCWSTR raw = api.getStringRaw(nm, nullptr);
        const bool isNoPass =
            raw && (_wcsicmp(raw, L"BackgroundImageNoPassword") == 0);
        const bool isPass =
            raw && (_wcsicmp(raw, L"BackgroundImagePassword") == 0);
        api.deleteString(nm);
        if (isNoPass || isPass) {
          ComPtr<IInspectable> probe = cur;
          ComPtr<IInspectable> foundPanel;
          for (int hop = 0; hop < 4 && probe; hop++) {
            ComPtr<IUnknown> depObj;
            if (FAILED(probe->QueryInterface(kIidDependencyObject,
                                             (void **)depObj.GetAddressOf())) ||
                !depObj) {
              break;
            }
            ComPtr<IInspectable> par;
            if (FAILED(vth->GetParent(depObj.Get(),
                                      (void **)par.GetAddressOf())) ||
                !par) {
              break;
            }
            ComPtr<IPanelAbi> pTest;
            if (SUCCEEDED(par->QueryInterface(
                    kIidPanel, (void **)pTest.GetAddressOf())) &&
                pTest) {
              foundPanel = par;
              break;
            }
            probe = par;
          }
          if (foundPanel) {
            if (isNoPass) {
              bestParent = foundPanel;
              bestBg = cur;
              foundBest = true;
              break;
            } else if (!foundCand) {
              candParent = foundPanel;
              candBg = cur;
              foundCand = true;
            }
          }
        }
      }
    }
    ComPtr<IUnknown> depObj;
    if (SUCCEEDED(cur->QueryInterface(kIidDependencyObject,
                                      (void **)depObj.GetAddressOf())) &&
        depObj) {
      int32_t count = 0;
      if (SUCCEEDED(vth->GetChildrenCount(depObj.Get(), &count)) && count > 0) {
        const int32_t safeCount = std::min<int32_t>(count, 256);
        for (int32_t i = 0; i < safeCount; i++) {
          ComPtr<IInspectable> child;
          if (SUCCEEDED(vth->GetChild(depObj.Get(), i,
                                      (void **)child.GetAddressOf())) &&
              child) {
            q.push(std::move(child));
          }
        }
      }
    }
  }

  if (foundBest) {
    LockApp_AttachFoundPanelOnUiThread(bestParent.Get(), bestBg.Get(), false,
                                       api);
  } else if (foundCand && !g_lockState.hasPanel.load()) {
    LockApp_AttachFoundPanelOnUiThread(candParent.Get(), candBg.Get(), true, api);
  } else {
    LockApp_Diag(L"EnsurePanel: bg not found visited=%d hasPanel=%d", visited,
                 g_lockState.hasPanel.load() ? 1 : 0);
  }
  LockApp_UpdateSyncTimer(hwnd);
}

static void LockApp_CleanupCoreNotifications(HWND hwnd) {
  KillTimer(hwnd, kLockSyncTimer);
  KillTimer(hwnd, kLockBootSyncTimer);
  if (g_lockState.displayNotify) {
    UnregisterPowerSettingNotification(g_lockState.displayNotify);
    g_lockState.displayNotify = nullptr;
  }
  if (g_lockState.saverNotify) {
    UnregisterPowerSettingNotification(g_lockState.saverNotify);
    g_lockState.saverNotify = nullptr;
  }
  if (g_lockState.wtsRegistered.exchange(false)) {
    HMODULE wts = GetModuleHandleW(L"wtsapi32.dll");
    if (wts) {
      using FnWtsUnreg = BOOL(WINAPI *)(HWND);
      if (auto fn = (FnWtsUnreg)GetProcAddress(
              wts, "WTSUnRegisterSessionNotification")) {
        fn(hwnd);
      }
    }
  }
}

static void LockApp_ActivateCoreSync(HWND hwnd) {
  if (g_unloading) {
    return;
  }
  g_lockState.sessionUnlocked = false;
  g_lockState.bootSyncLeft = 0;
  KillTimer(hwnd, kLockBootSyncTimer);
  LockApp_EnsurePanelAttachedOnUiThread(hwnd);
  LockApp_UpdateSyncTimer(hwnd);
  LockApp_RefreshUiMetricsOnUiThread();
  LockApp_SyncMedia(false);
  LockApp_Wake();
}

static LRESULT CALLBACK LockCoreSubclassProc(HWND hwnd, UINT msg, WPARAM wParam,
                                             LPARAM lParam, UINT_PTR,
                                             DWORD_PTR) {
  LockApp_EnsureMsgs();
  if (msg == g_wmLockBindSc) {
    IDXGISwapChain1 *sc = (IDXGISwapChain1 *)lParam;
    const uint64_t seq = (uint64_t)wParam;
    const bool allowBind =
        !sc || (!g_unloading && !g_lockState.sessionUnlocked.load() &&
                g_lockState.activeRev.load() > 0);
    if (allowBind) {
      if (sc) {
        LockApp_RefreshUiMetricsOnUiThread();
        LockApp_UpdateMatrix(sc, g_lockState.scaleX.load(),
                             g_lockState.scaleY.load());
      }
      ComPtr<IWeakReference> pWeak;
      AcquireSRWLockShared(&g_lockState.lock);
      pWeak = g_lockState.panelWeak;
      ReleaseSRWLockShared(&g_lockState.lock);
      if (pWeak) {
        ComPtr<IInspectable> scInsp;
        if (SUCCEEDED(
                pWeak->Resolve(__uuidof(IInspectable), scInsp.GetAddressOf())) &&
            scInsp) {
          ComPtr<ISwapChainPanelNativeAbi> native;
          if (SUCCEEDED(scInsp->QueryInterface(
                  kIidSwapChainPanelNative, (void **)native.GetAddressOf())) &&
              native) {
            native->SetSwapChain(sc);
          }
        }
      }
      if (sc) {
        LockApp_UpdateMatrix(sc, g_lockState.scaleX.load(),
                             g_lockState.scaleY.load());
      }
    }
    if (sc) {
      sc->Release();
    }
    if (seq > 0) {
      uint64_t prevSeq = g_lockState.bindDoneSeq.load();
      while (prevSeq < seq &&
             !g_lockState.bindDoneSeq.compare_exchange_weak(prevSeq, seq)) {
      }
      LockApp_Wake();
    }
    return 0;
  }
  if (msg == g_wmLockSetVis) {
    const bool vis =
        (wParam != 0) && !g_unloading && !g_lockState.sessionUnlocked.load() &&
        g_lockState.activeRev.load() > 0;
    if (vis) {
      LockApp_RefreshUiMetricsOnUiThread();
    }
    ComPtr<IWeakReference> pWeak;
    AcquireSRWLockShared(&g_lockState.lock);
    pWeak = g_lockState.panelWeak;
    ReleaseSRWLockShared(&g_lockState.lock);
    if (pWeak) {
      ComPtr<IInspectable> scInsp;
      if (SUCCEEDED(pWeak->Resolve(__uuidof(IInspectable), scInsp.GetAddressOf())) &&
          scInsp) {
        ComPtr<IUIElementAbi> scUi;
        if (SUCCEEDED(scInsp->QueryInterface(kIidUIElement,
                                             (void **)scUi.GetAddressOf())) &&
            scUi) {
          scUi->put_Visibility(vis ? 0 : 1);
        }
      }
    }
    return 0;
  }
  if (msg == g_wmLockSync) {
    if (g_lockState.sessionUnlocked.load() && LockApp_IsCoreVisible(hwnd)) {
      LockApp_ActivateCoreSync(hwnd);
    } else {
      LockApp_EnsurePanelAttachedOnUiThread(hwnd);
      LockApp_RefreshUiMetricsOnUiThread();
      LockApp_SyncMedia(false);
    }
    return 0;
  }
  if (msg == g_wmLockDetach) {
    LockApp_CleanupCoreNotifications(hwnd);
    LockApp_DetachPanelOnUiThread();
    RemoveWindowSubclass(hwnd, LockCoreSubclassProc, kLockSubclassId);
    if (g_lockState.coreHwnd.load() == hwnd) {
      g_lockState.coreHwnd = nullptr;
    }
    return 0;
  }

  switch (msg) {
  case WM_TIMER:
    if (wParam == kLockBootSyncTimer) {
      if (g_unloading || !g_lockState.sessionUnlocked.load()) {
        g_lockState.bootSyncLeft = 0;
        KillTimer(hwnd, kLockBootSyncTimer);
      } else if (LockApp_IsCoreVisible(hwnd)) {
        LockApp_Diag(L"BootSync became visible %p", hwnd);
        LockApp_ActivateCoreSync(hwnd);
      } else if (g_lockState.bootSyncLeft <= 0) {
        KillTimer(hwnd, kLockBootSyncTimer);
      } else {
        g_lockState.bootSyncLeft--;
      }
      return 0;
    }
    if (wParam == kLockSyncTimer) {
      if (!g_unloading && !g_lockState.sessionUnlocked.load() &&
          !g_lockState.displayOff.load()) {
        if (!g_lockState.hasPanel.load() || g_lockState.panelIsPassword.load()) {
          LockApp_EnsurePanelAttachedOnUiThread(hwnd);
          LockApp_RefreshUiMetricsOnUiThread();
        }
        LockApp_SyncMedia(false);
        LockApp_UpdateSyncTimer(hwnd);
      } else {
        LockApp_UpdateSyncTimer(hwnd);
        if (!g_unloading &&
            (g_lockState.sessionUnlocked.load() || !IsWindowVisible(hwnd))) {
          LockApp_ReleaseSession(true);
        }
      }
      return 0;
    }
    break;
  case WM_WTSSESSION_CHANGE: {
    if (wParam == 0x7 /* WTS_SESSION_LOCK */) {
      g_lockExplicitUnlockTick = 0;
      LockApp_Diag(L"WTS_SESSION_LOCK %p vis=%d", hwnd,
                   LockApp_IsCoreVisible(hwnd) ? 1 : 0);
      LockApp_ActivateCoreSync(hwnd);
    } else if (wParam == 0x8 /* WTS_SESSION_UNLOCK */) {
      LockApp_Diag(L"WTS_SESSION_UNLOCK %p", hwnd);
      g_lockExplicitUnlockTick = GetTickCount();
      g_lockState.sessionUnlocked = true;
      g_lockState.bootSyncLeft = 0;
      KillTimer(hwnd, kLockBootSyncTimer);
      LockApp_UpdateSyncTimer(hwnd);
      LockApp_ReleaseSession(true);
    }
    break;
  }
  case WM_POWERBROADCAST: {
    if (wParam == PBT_POWERSETTINGCHANGE && lParam) {
      const auto *pbs = (const POWERBROADCAST_SETTING *)lParam;
      if (IsEqualGUID(pbs->PowerSetting, kGuidConsoleDisplayState) &&
          pbs->DataLength >= sizeof(DWORD)) {
        const DWORD st = *(const DWORD *)pbs->Data;
        g_lockState.displayOff = (st == 0);
        LockApp_Diag(L"PBT displayState=%lu %p", st, hwnd);
        LockApp_UpdateSyncTimer(hwnd);
        if (!g_lockState.displayOff.load()) {
          LockApp_SyncMedia(false);
        }
        LockApp_Wake();
      } else if (IsEqualGUID(pbs->PowerSetting, kGuidPowerSavingStatus)) {
        LockApp_SyncMedia(false);
        LockApp_Wake();
      }
    } else if (wParam == PBT_APMPOWERSTATUSCHANGE) {
      LockApp_SyncMedia(false);
      LockApp_Wake();
    }
    break;
  }
  case WM_SHOWWINDOW: {
    LockApp_Diag(L"WM_SHOWWINDOW w=%Iu %p", (SIZE_T)wParam, hwnd);
    if (wParam) {
      g_lockExplicitUnlockTick = 0;
      LockApp_ActivateCoreSync(hwnd);
    } else {
      g_lockExplicitUnlockTick = GetTickCount();
      g_lockState.bootSyncLeft = 0;
      KillTimer(hwnd, kLockBootSyncTimer);
      LockApp_UpdateSyncTimer(hwnd);
      LockApp_ReleaseSession(true);
    }
    break;
  }
  case WM_WINDOWPOSCHANGED:
  case WM_SIZE:
  case WM_DPICHANGED: {
    if (LockApp_IsCoreVisible(hwnd)) {
      if (msg == WM_WINDOWPOSCHANGED && !g_lockState.sessionUnlocked.load() &&
          g_lockState.hasPanel.load() && g_lockState.activeRev.load() > 0) {
        AcquireSRWLockShared(&g_lockState.lock);
        const bool hasSess = (g_lockState.session != nullptr);
        ReleaseSRWLockShared(&g_lockState.lock);
        RECT cr{};
        if (hasSess && GetClientRect(hwnd, &cr) &&
            (cr.right - cr.left) == g_lockState.clientW.load() &&
            (cr.bottom - cr.top) == g_lockState.clientH.load()) {
          LockApp_Wake();
          break;
        }
      }
      LockApp_ActivateCoreSync(hwnd);
    } else {
      LockApp_UpdateSyncTimer(hwnd);
      if (!IsWindowVisible(hwnd) &&
          (g_lockState.sessionUnlocked.load() ||
           g_lockExplicitUnlockTick.load() != 0)) {
        LockApp_ReleaseSession(true);
      } else {
        LockApp_Wake();
      }
    }
    break;
  }
  case WM_ACTIVATE: {
    const DWORD ut = g_lockExplicitUnlockTick.load();
    if (LOWORD(wParam) != WA_INACTIVE && g_lockState.sessionUnlocked.load() &&
        (ut == 0 || (DWORD)(GetTickCount() - ut) >= 2000) &&
        LockApp_IsCoreVisible(hwnd)) {
      LockApp_Diag(L"WM_ACTIVATE visible re-sync %p", hwnd);
      LockApp_ActivateCoreSync(hwnd);
    }
    break;
  }
  case WM_ACTIVATEAPP:
  case WM_SETFOCUS: {
    const DWORD ut = g_lockExplicitUnlockTick.load();
    if ((msg == WM_SETFOCUS || wParam) && g_lockState.sessionUnlocked.load() &&
        (ut == 0 || (DWORD)(GetTickCount() - ut) >= 2000) &&
        LockApp_IsCoreVisible(hwnd)) {
      LockApp_Diag(L"%s visible re-sync %p",
                   msg == WM_SETFOCUS ? L"WM_SETFOCUS" : L"WM_ACTIVATEAPP",
                   hwnd);
      LockApp_ActivateCoreSync(hwnd);
    }
    break;
  }
  case WM_PAINT: {
    const DWORD ut = g_lockExplicitUnlockTick.load();
    if (g_lockState.sessionUnlocked.load() &&
        (ut == 0 || (DWORD)(GetTickCount() - ut) >= 2000) &&
        LockApp_IsCoreVisible(hwnd)) {
      LockApp_Diag(L"WM_PAINT visible re-sync %p", hwnd);
      LockApp_ActivateCoreSync(hwnd);
    }
    break;
  }
  case WM_NCDESTROY: {
    LRESULT lr = DefSubclassProc(hwnd, msg, wParam, lParam);
    LockApp_CleanupCoreNotifications(hwnd);
    RemoveWindowSubclass(hwnd, LockCoreSubclassProc, kLockSubclassId);
    if (g_lockState.coreHwnd.load() == hwnd) {
      g_lockState.coreHwnd = nullptr;
    }
    return lr;
  }
  }
  return DefSubclassProc(hwnd, msg, wParam, lParam);
}

static void LockApp_AttachToCoreWindowOnUiThread(HWND hCoreWnd) {
  if (!hCoreWnd || !IsWindow(hCoreWnd) || g_unloading) {
    return;
  }
  LockApp_EnsureMsgs();
  HWND existing = g_lockState.coreHwnd.load();
  if (existing && existing != hCoreWnd && IsWindow(existing) &&
      (g_lockState.hasPanel.load() || LockApp_IsCoreVisible(existing))) {
    RECT rc{};
    GetClientRect(hCoreWnd, &rc);
    const bool tiny = (rc.right - rc.left < 64 || rc.bottom - rc.top < 64);
    if (!LockApp_IsCoreVisible(hCoreWnd) || tiny) {
      LockApp_Diag(L"Skip secondary CoreWindow %p over active %p", hCoreWnd,
                   existing);
      return;
    }
  }
  HWND prev = g_lockState.coreHwnd.exchange(hCoreWnd);
  if (prev && prev != hCoreWnd && IsWindow(prev)) {
    SendMessageW(prev, g_wmLockDetach, 0, 0);
  }

  SetWindowSubclass(hCoreWnd, LockCoreSubclassProc, kLockSubclassId, 0);
  if (!g_lockState.wtsRegistered.exchange(true)) {
    HMODULE wts = GetModuleHandleW(L"wtsapi32.dll");
    if (!wts) {
      wts = LoadLibraryExW(L"wtsapi32.dll", nullptr,
                           LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (wts) {
      using FnWtsReg = BOOL(WINAPI *)(HWND, DWORD);
      if (auto fn = (FnWtsReg)GetProcAddress(wts,
                                             "WTSRegisterSessionNotification")) {
        if (!fn(hCoreWnd, 0 /* NOTIFY_FOR_THIS_SESSION */)) {
          g_lockState.wtsRegistered = false;
        }
      } else {
        g_lockState.wtsRegistered = false;
      }
    } else {
      g_lockState.wtsRegistered = false;
    }
  }
  if (!g_lockState.displayNotify) {
    g_lockState.displayNotify = RegisterPowerSettingNotification(
        hCoreWnd, &kGuidConsoleDisplayState, DEVICE_NOTIFY_WINDOW_HANDLE);
  }
  if (!g_lockState.saverNotify) {
    g_lockState.saverNotify = RegisterPowerSettingNotification(
        hCoreWnd, &kGuidPowerSavingStatus, DEVICE_NOTIFY_WINDOW_HANDLE);
  }
  if (!g_lockState.wnfRegistered.exchange(true)) {
    RegisterEnergySaverWnfNotifications();
  }
  LockApp_RefreshUiMetricsOnUiThread();
  const bool vis = LockApp_IsCoreVisible(hCoreWnd);
  LockApp_Diag(L"AttachToCoreWindow %p visible=%d", hCoreWnd, vis ? 1 : 0);
  if (vis) {
    LockApp_ActivateCoreSync(hCoreWnd);
  } else {
    g_lockState.sessionUnlocked = true;
    g_lockState.bootSyncLeft = 40;
    SetTimer(hCoreWnd, kLockBootSyncTimer, 250, nullptr);
    LockApp_UpdateSyncTimer(hCoreWnd);
    LockApp_RefreshUiMetricsOnUiThread();
    LockApp_EnsurePanelAttachedOnUiThread(hCoreWnd);
  }
}

static UINT g_wmLockSyncCall = 0;

static LRESULT CALLBACK LockApp_CallWndProcHook(int nCode, WPARAM wParam,
                                                LPARAM lParam) {
  if (nCode == HC_ACTION && lParam && !g_unloading.load()) {
    const auto *cwp = reinterpret_cast<const CWPSTRUCT *>(lParam);
    if (cwp->message == g_wmLockSyncCall && cwp->lParam) {
      auto *cp = reinterpret_cast<LockSyncCallParam *>(cwp->lParam);
      bool ours = false;
      {
        SrwExclusiveGuard guard(&g_lockCallHookLock);
        for (size_t i = 0; i < g_lockActiveCalls.size(); ++i) {
          if (g_lockActiveCalls[i] == cp) {
            g_lockActiveCalls.erase(g_lockActiveCalls.begin() + i);
            ours = true;
            break;
          }
        }
      }
      if (ours && cp->fn && cwp->hwnd == cp->hWnd && !g_unloading.load()) {
        cp->fn(cp->hWnd);
      }
    }
  }
  return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool LockApp_RunOnWindowThread(HWND hWnd, void (*fn)(HWND)) {
  if (g_unloading.load() || !hWnd || !IsWindow(hWnd)) {
    return false;
  }
  const DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
  if (!tid) {
    return false;
  }
  if (tid == GetCurrentThreadId()) {
    if (!g_unloading.load()) {
      fn(hWnd);
    }
    return true;
  }
  if (!g_wmLockSyncCall) {
    g_wmLockSyncCall = RegisterWindowMessageW(L"WallpaperManagerLock_Call");
  }
  HHOOK hook = nullptr;
  LockSyncCallParam cp{fn, hWnd};
  {
    SrwExclusiveGuard guard(&g_lockCallHookLock);
    if (g_unloading.load()) {
      return false;
    }
    hook = SetWindowsHookExW(WH_CALLWNDPROC, LockApp_CallWndProcHook, nullptr,
                             tid);
    if (!hook) {
      return false;
    }
    g_lockActiveCalls.push_back(&cp);
  }
  SendMessageW(hWnd, g_wmLockSyncCall, 0, reinterpret_cast<LPARAM>(&cp));
  {
    SrwExclusiveGuard guard(&g_lockCallHookLock);
    for (size_t i = 0; i < g_lockActiveCalls.size(); ++i) {
      if (g_lockActiveCalls[i] == &cp) {
        g_lockActiveCalls.erase(g_lockActiveCalls.begin() + i);
        break;
      }
    }
  }
  UnhookWindowsHookEx(hook);
  return true;
}

static void LockApp_OnWindowCreated(HWND hWnd, LPCWSTR lpClassName) {
  if (g_unloading || !hWnd) {
    return;
  }
  const bool textual = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;
  bool isCore =
      textual && _wcsicmp(lpClassName, L"Windows.UI.Core.CoreWindow") == 0;
  if (!isCore && !textual) {
    wchar_t cls[64]{};
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0 &&
        _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
      isCore = true;
    }
  }
  if (isCore) {
    Wh_Log(L"LockApp: CoreWindow created %p", hWnd);
    LockApp_Diag(L"CoreWindow created %p", hWnd);
    LockApp_RunOnWindowThread(hWnd, LockApp_AttachToCoreWindowOnUiThread);
  }
}

using FnCreateWindowInBand = HWND(WINAPI *)(DWORD, LPCWSTR, LPCWSTR, DWORD, int,
                                            int, int, int, HWND, HMENU,
                                            HINSTANCE, PVOID, DWORD);
static FnCreateWindowInBand g_createWindowInBandOrig = nullptr;
HWND WINAPI CreateWindowInBand_LockHook(DWORD dwExStyle, LPCWSTR lpClassName,
                                        LPCWSTR lpWindowName, DWORD dwStyle,
                                        int X, int Y, int nWidth, int nHeight,
                                        HWND hWndParent, HMENU hMenu,
                                        HINSTANCE hInstance, PVOID lpParam,
                                        DWORD dwBand) {
  HWND h = g_createWindowInBandOrig(dwExStyle, lpClassName, lpWindowName,
                                    dwStyle, X, Y, nWidth, nHeight, hWndParent,
                                    hMenu, hInstance, lpParam, dwBand);
  if (h) {
    LockApp_OnWindowCreated(h, lpClassName);
  }
  return h;
}

using FnCreateWindowInBandEx = HWND(WINAPI *)(DWORD, LPCWSTR, LPCWSTR, DWORD,
                                              int, int, int, int, HWND, HMENU,
                                              HINSTANCE, PVOID, DWORD, DWORD);
static FnCreateWindowInBandEx g_createWindowInBandExOrig = nullptr;
HWND WINAPI CreateWindowInBandEx_LockHook(DWORD dwExStyle, LPCWSTR lpClassName,
                                          LPCWSTR lpWindowName, DWORD dwStyle,
                                          int X, int Y, int nWidth, int nHeight,
                                          HWND hWndParent, HMENU hMenu,
                                          HINSTANCE hInstance, PVOID lpParam,
                                          DWORD dwBand, DWORD dwTypeFlags) {
  HWND h = g_createWindowInBandExOrig(
      dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
      hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
  if (h) {
    LockApp_OnWindowCreated(h, lpClassName);
  }
  return h;
}

static BOOL CALLBACK LockApp_EnumCoreProc(HWND h, LPARAM lp) {
  auto *wnds = (std::vector<HWND> *)lp;
  DWORD pid = 0;
  if (GetWindowThreadProcessId(h, &pid) && pid == GetCurrentProcessId()) {
    wchar_t cls[64]{};
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) > 0 &&
        _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
      for (HWND existing : *wnds) {
        if (existing == h) {
          return TRUE;
        }
      }
      wnds->push_back(h);
    }
  }
  return TRUE;
}

static std::vector<HWND> LockApp_GetCoreWindows() {
  std::vector<HWND> wnds;
  EnumWindows(LockApp_EnumCoreProc, (LPARAM)&wnds);
  HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (snap != INVALID_HANDLE_VALUE) {
    const DWORD selfPid = GetCurrentProcessId();
    THREADENTRY32 te{};
    te.dwSize = sizeof(te);
    if (Thread32First(snap, &te)) {
      do {
        if (te.dwSize >= FIELD_OFFSET(THREADENTRY32, th32OwnerProcessID) +
                             sizeof(te.th32OwnerProcessID) &&
            te.th32OwnerProcessID == selfPid) {
          EnumThreadWindows(te.th32ThreadID, LockApp_EnumCoreProc,
                            (LPARAM)&wnds);
        }
        te.dwSize = sizeof(te);
      } while (Thread32Next(snap, &te));
    }
    CloseHandle(snap);
  }
  return wnds;
}

static BOOL LockApp_ModInit() {
  LoadLivePlaybackSettings();
  const LockScreenLiveMeta meta = ReadLockScreenLiveMeta();
  if (!g_liveEnabled.load() || meta.rev <= 0 || meta.mediaPath.empty()) {
    return FALSE;
  }
  g_unloading = false;
  InterlockedExchange((volatile LONG *)&g_copyCancel, FALSE);
  g_trackedThreads.ResetForInit();
  if (!g_stop) {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  }
  LockApp_Diag(L"ModInit live=%d batt=%d fs=%d rev=%d",
               g_liveEnabled.load() ? 1 : 0,
               g_livePauseBattery.load() ? 1 : 0,
               g_livePauseFullscreen.load() ? 1 : 0, meta.rev);
  HMODULE user32 =
      LoadLibraryExW(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (user32) {
    if (auto p = reinterpret_cast<FnCreateWindowInBand>(
            GetProcAddress(user32, "CreateWindowInBand"))) {
      WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_LockHook,
                                     &g_createWindowInBandOrig);
    }
    if (auto p = reinterpret_cast<FnCreateWindowInBandEx>(
            GetProcAddress(user32, "CreateWindowInBandEx"))) {
      WindhawkUtils::SetFunctionHook(p, CreateWindowInBandEx_LockHook,
                                     &g_createWindowInBandExOrig);
    }
  }
  return TRUE;
}

static HWND PickPreferredLockCoreWindow(const std::vector<HWND> &list) {
  HWND best = nullptr;
  long long bestScore = -1;
  for (HWND cw : list) {
    if (!cw || !IsWindow(cw)) {
      continue;
    }
    RECT rc{};
    GetClientRect(cw, &rc);
    const long long area = (long long)std::max<LONG>(0, rc.right - rc.left) *
                           (long long)std::max<LONG>(0, rc.bottom - rc.top);
    const long long score =
        (LockApp_IsCoreVisible(cw) ? (1LL << 50) : 0) +
        ((rc.right - rc.left >= 64 && rc.bottom - rc.top >= 64) ? (1LL << 40)
                                                               : 0) +
        area;
    if (score > bestScore) {
      bestScore = score;
      best = cw;
    }
  }
  return best;
}

static DWORD WINAPI LockApp_BootCoreRetryThread(LPVOID) {
  try {
    for (int i = 0; i < 54 && !g_unloading && !g_lockState.coreHwnd.load();
         i++) {
      if (g_stop && WaitForSingleObject(g_stop, 150) == WAIT_OBJECT_0) {
        break;
      }
      if (!g_stop) {
        Sleep(150);
      }
      if (g_unloading || g_lockState.coreHwnd.load()) {
        break;
      }
      std::vector<HWND> cores = LockApp_GetCoreWindows();
      if (!cores.empty()) {
        LockApp_Diag(L"BootRetry found cores=%zu at %d", cores.size(), i);
        if (HWND cw = PickPreferredLockCoreWindow(cores)) {
          LockApp_RunOnWindowThread(cw, LockApp_AttachToCoreWindowOnUiThread);
        }
        break;
      }
    }
  } catch (...) {
  }
  return 0;
}

static void LockApp_ModAfterInit() {
  std::vector<HWND> cores = LockApp_GetCoreWindows();
  LockApp_Diag(L"ModAfterInit cores=%zu", cores.size());
  if (!cores.empty()) {
    if (HWND best = PickPreferredLockCoreWindow(cores)) {
      Wh_Log(L"LockApp: hooking existing CoreWindow %p", best);
      LockApp_RunOnWindowThread(best, LockApp_AttachToCoreWindowOnUiThread);
    }
  }
  if (cores.empty() && !g_unloading) {
    g_trackedThreads.Spawn(LockApp_BootCoreRetryThread, nullptr);
  }
}

static void LockApp_ModSettingsChanged() {
  LoadLivePlaybackSettings();
  HWND cw = g_lockState.coreHwnd.load();
  if (cw && IsWindow(cw)) {
    LockApp_EnsureMsgs();
    PostMessageW(cw, g_wmLockSync, 0, 0);
  }
  LockApp_Wake();
}

static void LockApp_ModUninit() {
  g_unloading = true;
  InterlockedExchange((volatile LONG *)&g_copyCancel, TRUE);
  if (g_stop) {
    SetEvent(g_stop);
  }
  g_trackedThreads.JoinAllAndStop();
  LiveSession *sess = nullptr;
  {
    SrwExclusiveGuard guard(&g_lockState.lock);
    sess = g_lockState.session;
    g_lockState.session = nullptr;
    g_lockState.activeRev = 0;
  }
  if (sess) {
    LiveManager_DestroySession(sess);
  }
  if (g_lockState.wnfRegistered.exchange(false)) {
    UnregisterEnergySaverWnfNotifications();
  }
  LockApp_EnsureMsgs();
  std::vector<HWND> detachTargets = LockApp_GetCoreWindows();
  if (HWND cw = g_lockState.coreHwnd.load(); cw && IsWindow(cw)) {
    if (std::find(detachTargets.begin(), detachTargets.end(), cw) ==
        detachTargets.end()) {
      detachTargets.push_back(cw);
    }
  }
  for (HWND cw : detachTargets) {
    if (cw && IsWindow(cw)) {
      SendMessageW(cw, g_wmLockDetach, 0, 0);
    }
  }
  if (g_lockState.wnfRegistered.exchange(false)) {
    UnregisterEnergySaverWnfNotifications();
  }
  g_trackedThreads.JoinAllAndStop();
  if (g_stop) {
    CloseHandle(g_stop);
    g_stop = nullptr;
  }
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
  if (IsLockAppProcess()) {
    return LockApp_ModInit();
  }
  // Never activate inside Windhawk -tool-mod hosts or separate folder windows.
  if (IsNonShellExplorerProcess()) {
    return FALSE;
  }
  g_unloading = false;
  g_liveClassRegistered = false;
  g_subcutDownloadState = 0;
  g_subcutLastAttemptMs = 0;
  InterlockedExchange((volatile LONG *)&g_copyCancel, FALSE);
  g_trackedThreads.ResetForInit();
  g_stop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
  if (!g_stop) {
    return FALSE;
  }
  g_thread = CreateThread(nullptr, 0, MainThreadProc, nullptr, 0, nullptr);
  if (!g_thread) {
    CloseHandle(g_stop);
    g_stop = nullptr;
    return FALSE;
  }
  return TRUE;
}

void Wh_ModAfterInit() {
  if (IsLockAppProcess()) {
    LockApp_ModAfterInit();
  }
}

void Wh_ModSettingsChanged() {
  if (IsLockAppProcess()) {
    LockApp_ModSettingsChanged();
    return;
  }
  // What the settings page says wins over what the picker chose.
  Wh_DeleteValue(L"pickedFolder");
  Wh_DeleteValue(L"pickedTransition");
  Wh_DeleteValue(L"pickedStyle");
  Wh_DeleteValue(L"pickedLiveMute");
  if (g_hwnd) {
    PostMessage(g_hwnd, WM_APP_RELOAD, 0, 0);
  }
}

void Wh_ModUninit() {
  if (IsLockAppProcess()) {
    LockApp_ModUninit();
    return;
  }
  g_unloading = true;
  InterlockedExchange((volatile LONG *)&g_copyCancel, TRUE);
  {
    SrwExclusiveGuard guard(&g_activeOrtRun.lock);
    if (g_activeOrtRun.api && g_activeOrtRun.ro) {
      if (OrtStatus *st =
              g_activeOrtRun.api->RunOptionsSetTerminate(g_activeOrtRun.ro)) {
        g_activeOrtRun.api->ReleaseStatus(st);
      }
    }
  }
  if (g_stop) {
    SetEvent(g_stop);
  }
  {
    SrwExclusiveGuard guard(&g_modalLock);
    if (HWND eh = g_editorHwnd; eh && IsWindow(eh)) {
      PostMessageW(eh, WM_APP_SHUTDOWN, 0, 0);
    }
    if (DWORD tid = g_mainThreadId.load()) {
      const DWORD selfPid = GetCurrentProcessId();
      EnumThreadWindows(
          tid,
          [](HWND h, LPARAM lp) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            if (pid != (DWORD)lp) {
              return TRUE;
            }
            wchar_t cls[32]{};
            if (GetClassNameW(h, cls, ARRAYSIZE(cls)) > 0 &&
                wcscmp(cls, L"#32770") == 0) {
              PostMessageW(h, WM_CLOSE, 0, 0);
            }
            return TRUE;
          },
          (LPARAM)selfPid);
    }
  }
  if (HWND hw = g_hwnd) {
    PostMessageW(hw, WM_APP_SHUTDOWN, 0, 0);
  }
  LiveManager_StopAll();
  if (g_thread) {
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
  }
  g_trackedThreads.JoinAllAndStop();
  LiveManager_StopAll();
  if (g_liveClassRegistered.exchange(false)) {
    UnregisterClassW(kLiveWindowClass, SelfModuleInstance());
  }
  OrtSubjectCleanup();
  g_maskRam.Clear();
  if (g_stop) {
    CloseHandle(g_stop);
    g_stop = nullptr;
  }
  if (g_mutex) {
    CloseHandle(g_mutex);
    g_mutex = nullptr;
  }
}
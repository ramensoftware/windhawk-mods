// ==WindhawkMod==
// @id              fast-wallpaper-switcher
// @name            Fast Wallpaper Switcher
// @description     Browse your pictures, videos, Wallpaper Engine and Wallhaven wallpapers in an animated picker with 14 layouts, and switch with 14 transitions like Ink, Burn, Freeze and Dust. Hotkeys and per-wallpaper subject cutouts.
// @homepage        https://github.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets
// @version         1.4.0
// @author          sarthakaksh
// @github          https://github.com/sarthakaksh
// @include         windhawk.exe
// @license         GPL-3.0
// @compilerOptions -ld2d1 -ldwrite -lwindowscodecs -lole32 -lshell32 -lshlwapi -ldwmapi -lgdi32 -luser32 -luuid -loleaut32 -lmfplat -lmfreadwrite -lmfuuid -ladvapi32 -lwinhttp -ld3d11 -ldxgi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Fast Wallpaper Switcher

A fast, good-looking wallpaper picker for Windows. Press a hotkey, browse your
wallpapers in a carousel, and switch with an animated transition: Ink, Burn,
Freeze, Dust, Anime, Glitch, Hyperspace and more. It works with pictures, video
wallpapers, Wallpaper Engine and Wallhaven.

⭐ Like it? Star the project: https://github.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets

## 🚀 Quick start

1. Install and enable the mod.
2. Press `Ctrl+Alt+Shift+W`.
3. The first time, choose the folder that contains your wallpapers.
4. Browse, press `Enter`, and enjoy the transition.

**Tip:** for the cleanest result, turn off Windows' own wallpaper fade.
Press `Win+R`, run `SystemPropertiesPerformance.exe`, choose **Custom**, and
uncheck **Animate controls and elements inside windows**.

### Picker styles

| | | |
|---|---|---|
| **Strip** ![Strip](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/01_strip.jpg) | **Fan** ![Fan](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/02_fan.jpg) | **Slant** ![Slant](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/03_slant.png) |
| **Cards** ![Cards](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/04_cards.jpg) | **Coverflow** ![Coverflow](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/05_coverflow.jpg) | **Deck** ![Deck](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/06_deck.jpg) |
| **Flow** ![Flow](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/07_flow.jpg) | **Liquid** ![Liquid](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/08_liquid.jpg) | **Hexagons** ![Hexagons](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/09_hexagons.jpg) |
| **Spiral** ![Spiral](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/10_spiral.jpg) | **Fisheye grid** ![Fisheye](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/11_fisheye.jpg) | **Radial** ![Radial](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/rudbiHW2IJ.png) |
| **Tunnel** ![Tunnel](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/12_tunnel.jpg) | **Orbit** ![Orbit](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/styles/N9ZM6tRb7B.jpg) | |

### Transitions

| | | |
|---|---|---|
| **Fade** ![Fade](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/01_fade.webp) | **Circle** ![Circle](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/02_circle.webp) | **Slide** ![Slide](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/03_slide.webp) |
| **Zoom** ![Zoom](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/04_zoom.webp) | **Ink** ![Ink](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/05_ink.webp) | **Slash** ![Slash](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/06_slash.webp) |
| **Whip** ![Whip](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/07_whip.webp) | **Glitch** ![Glitch](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/08_glitch.webp) | **Hyperspace** ![Hyperspace](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/09_hyperspace.webp) |
| **Burn** ![Burn](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/10_burn.webp) | **Freeze** ![Freeze](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/11_freeze.webp) | **Dust** ![Dust](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/12_dust.webp) |
| **Anime** ![Anime](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/anime.webp) | **Breath** ![Breath](https://raw.githubusercontent.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets/main/previews/transitions/breath.webp) | |

## ✨ Features

- **14 picker styles**, from a classic carousel to full-screen layouts
  (Hexagons, Spiral, Fisheye grid, Tunnel, Radial fan)
- **14 animated transitions**: Fade, Circle, Slide, Zoom, Ink, Slash, Whip,
  Glitch, Hyperspace, Burn, Freeze, Dust, Anime, Breathe (plus Random and None)
- **Subject cutouts** for Ink, Dust, Anime and Breathe, remembered per wallpaper
- **Video wallpapers**: .mp4 / .m4v / .mov / .wmv / .webm files in your folder
  show up in the picker with a play badge and play as live wallpapers
- **Wallpaper Engine mode**: browse and set your Wallpaper Engine wallpapers,
  revealed live by the transition
- **Wallhaven mode**: browse and download wallpapers from wallhaven.cc
- **Favorites**: star wallpapers with `V`, show only the starred ones with `Q`
- **Search**: press `/` to filter pictures by name, Wallpaper Engine wallpapers by
  name or tag, or to search wallhaven.cc in Wallhaven mode
- **Wallpaper Engine type filter**: see which wallpapers are Scene, Video, Web
  or Application (optional badge on the pictures), and press `Y` to show only
  one type
- **Live previews** in the Radial fan: nearby Wallpaper Engine wallpapers play
- **Saved folders**: jump between the wallpaper folders you use
- **Hotkeys** for next / previous / random without opening the picker
- **Scriptable**: trigger everything from other tools via named events
- **Multi-monitor**: change the monitor under the mouse, the main one, or all
- Works with the **Desktop Clock** mod from the same repo, which switches
  layout at exactly the right moment so it never flashes the old one

## ⌨️ The picker

A strip of your wallpapers appears in the middle of the screen. The one in the
center is big: that's the preview.

| Key / mouse                      | Does                                   |
|----------------------------------|----------------------------------------|
| Left / Right (or A / D), wheel   | browse                                 |
| Up / Down                        | Hexagons, Fisheye: move up / down;     |
|                                  | Spiral, Tunnel, Radial: previous / next|
| Home / End, PageUp / PageDown    | first / last, 5 back / forward         |
| Enter / Space, click the middle  | set it (with the transition)           |
| Click a side picture             | bring it to the middle                 |
| T                                | change the transition (Images and      |
|                                  | Wallhaven share one, Wallpaper Engine  |
|                                  | has its own)                           |
| S                                | change the picker style (the 9 normal  |
|                                  | ones)                                  |
| H                                | full-screen styles (Hexagons, Spiral,  |
|                                  | Fisheye grid, Tunnel, Radial fan)      |
| W                                | switch source: Images, Wallpaper       |
|                                  | Engine, Wallhaven                      |
| Tab                              | saved folders (see below)              |
| C / Shift+C                      | Wallpaper Engine: set / remove a       |
|                                  | custom thumbnail                       |
| Y / Shift+Y                      | Wallpaper Engine: filter by type       |
|                                  | (Scene, Video, Web, Application)       |
| Shift + T / S / H / W            | same as T / S / H / W, but backwards   |
| F                                | add / choose another folder            |
| V                                | star / unstar a wallpaper (favorite)   |
| Q                                | Images: show only favorites            |
| U / Delete                       | set / forget the subject cutout        |
|                                  | (Ink / Dust / Anime / Breathe)         |
| R / B / G                        | Wallhaven: next batch / previous batch |
|                                  | / downloaded pictures                  |
| L                                | Wallhaven: find pictures like this one |
| O                                | Wallhaven: change the sorting (Toplist,|
|                                  | Latest, Random, Hot; Relevance after   |
|                                  | a search)                              |
| / or Ctrl+F                      | search (see Search below)              |
| K / Shift+K                      | Images and Wallpaper Engine: open the  |
|                                  | colour palette / clear the colour      |
| Esc, click anywhere else         | close                                  |

Extra controls in the full-screen styles:
- **Hexagons:** the mouse hover selects, click sets. The wheel or dragging scrolls.
- **Spiral:** arrows or the wheel glide along the spiral. Click a circle to bring
  it to the middle, click the middle one to set it.
- **Fisheye:** the wheel or drag scrolls rows, tiles swell near the mouse.
- **Tunnel:** arrows or wheel fly forward / back, click a frame to pick it,
  click it again to set it.
- **Radial fan:** wedges fan out from the right edge. Arrows or the wheel rotate
  it, click a wedge to select it, click again (or press Enter) to set it, and
  the fan sweeps away.

What you choose in the picker (folder, transition, style, source) is
remembered. Saving the settings page resets the folder, transition and style to
what the settings say.

## 🎲 Hotkeys

Next / previous / random wallpaper without opening the picker. They use the
source you used last (pictures and videos, Wallpaper Engine, or Wallhaven).
Defaults: `Ctrl+Alt+Shift+W` opens the picker, `Ctrl+Alt+Shift+Right` / `Left`
go next / previous, and random has no key. They are editable in the settings,
and an empty field means off. If one doesn't work,
another program (komorebi's whkd, for example) is already using it. Check the
mod's log.

## ⏱️ Auto change

Set **Auto change - every (minutes)** in the settings to change the wallpaper
by itself. 0 means off (the default). It waits while the PC is locked or an
app is full screen. With "Same source as the hotkeys" it follows the last
source you used (pictures, Wallpaper Engine or Wallhaven); otherwise it
steps through your wallpaper folder. In Wallhaven mode this connects to
wallhaven.cc every N minutes (see Network use and privacy).

## ⭐ Favorites from everywhere

Turn on **Favorites from everywhere** in the settings. Then `Q` in the picker
shows your starred wallpapers from all saved folders and from Wallpaper Engine
together in one list. Press `Q` again to go back. Each wallpaper keeps its own
transition (Images or Wallpaper Engine), and `V` still stars / unstars.
Search is not available in this list. Wallhaven downloads are not included.
With the setting off, `Q` works as before (current folder only).

## 🔍 Sharper Radial fan

Turn on **Radial fan - high quality pictures** in the settings if the big
wedges of the Radial fan look soft. It loads larger pictures (up to
2560x1440), so it uses more memory. It is off by default. Small source pictures
(like some Wallpaper Engine previews) can't get sharper than the file itself:
use `C` in the picker to set a custom high-resolution thumbnail for those.

## 🙈 Hiding picker styles

Don't use some of the 14 picker styles? List them in **Hide picker styles** in
the settings (for example `fan, deck, tunnel`). `S` and `H` (and their Shift
versions) then skip them. Normal styles are strip, fan, slant, cards,
coverflow, deck, flow, liquid and orbit. Full-screen styles are hex, spiral,
fisheye, tunnel and radial. Empty means nothing is hidden. If you hide every
style of one group, that group ignores the setting.

## 🎬 Video wallpapers

Put `.mp4`, `.m4v`, `.mov`, `.wmv` or `.webm` files in your wallpaper folder.
They appear in the picker with the pictures, marked with a **play badge**, and
the name under the picker reads "▶ name · VIDEO". `Enter` plays the video as a
live wallpaper behind your icons, using the normal Images transition. Pick any
other wallpaper to stop it. The last video comes back after a restart.

- Every transition reveals the real playing video, not a still of it.
- It plays through Windows' own media engine, so the file needs a format
  Windows can play. If one doesn't play, its codec is probably not supported.
- Nothing runs until you pick a video.
- It pauses when an app covers it (or only for full-screen apps, or whenever an
  app is focused, or never), when the PC is locked, and optionally on battery.
  After a while paused it frees its CPU, GPU and memory completely and comes
  back by itself.
- Fit mode, sound, frame rate and the pause rules are in the settings. "Video
  wallpapers" there is the master switch; off hides videos from the picker.

## 🎮 Wallpaper Engine

Press `W` in the picker to switch to your Wallpaper Engine wallpapers (the ones
you own or subscribed to). The mod finds Steam and Wallpaper Engine by itself;
set the paths in the settings if it can't. `Enter` sets the wallpaper, and the
next / previous / random hotkeys step through this list while the mode is on.
The mod remembers the mode. This mode has its own transition (`T` changes the
one for the source you are in), and the built-in default wallpapers can be added
in the settings.

**Sorting:** set "Wallpaper Engine - sort wallpapers by" and "sort order" in
the settings (name, date modified, date added, Workshop ID or random).

**Live reveal:** the new wallpaper loads hidden under the old one and the
transition reveals the real running wallpaper. It works with every transition.
If the reveal starts too early or late, adjust the two "Wallpaper Engine" wait
settings. Turn "reveal the live wallpaper" off to use the preview picture
instead.

**Radial fan live previews:** in the Radial fan, the Wallpaper Engine wallpapers
in the middle (the selected one and two on each side) play live. Video
wallpapers play their real video (muted), the others play their preview.gif.
The frame rate, and whether a custom thumbnail or the live preview comes first,
are in the settings. Turn it off for still pictures only.

### 🏷️ Type badge and filter

Every wallpaper has a type: **Scene**, **Video**, **Web** or **Application**.
Web and Application wallpapers are usually the heavy ones. In Wallpaper Engine
mode the type shows after the name under the picker. If you also want a small
badge in the corner of each picture, turn on **Wallpaper Engine - show the type
badge on the pictures** in the settings (off by default).

Press `Y` to show only one type (Shift+`Y` goes backwards): All, Scene, Video,
Web, Application. Types you have no wallpapers of are skipped. The current
filter is shown next to "W mode" in the key guide and is remembered. Next /
previous / random hotkeys follow it too while Wallpaper Engine mode is on.
This key only works in Wallpaper Engine mode.

### 🖼️ Custom thumbnails

Wallpaper Engine's own preview images are often small and blurry. For any live
wallpaper you can use your own high-quality picture instead. It is used in the
picker and in the transition.

1. Open the picker and press `W` to switch to Wallpaper Engine mode.
2. Select the wallpaper and press `C`.
3. Choose an image (PNG, JPG, BMP or WebP), ideally your monitor's resolution.
4. Press `Shift+C` on that wallpaper to go back to the Steam thumbnail.

It is remembered **per wallpaper**. The mod stores the path of your image, so
keep the file where it is; if it is moved or deleted, the Steam thumbnail is
used again. Ink and Dust cutouts are remembered per thumbnail image, so after
changing a thumbnail, press `U` once to set the cutout again.

## 🌐 Wallhaven mode

Browse and set wallpapers straight from wallhaven.cc.

1. Paste your API key in the settings (wallhaven.cc > Account > Settings > API Key).
   Without a key the mode is hidden.
2. Open the picker and press `W` until the mode says Wallhaven
   (Images > Wallpaper Engine > Wallhaven).
3. Browse as usual. `Enter` downloads the full picture into the Wallhaven download
   folder, then sets it with the Images transition.
   `R` = next batch, `B` = previous batch (the picker stays open, batches are cached,
   going back is instant), `G` = show the pictures you already downloaded
   (press `G` again to return to the online batch).
4. Categories, purity, sorting, search words, resolution, ratios, colour and the number
   of pages are all in the settings. NSFW purity needs the API key.

Batches and thumbnails are cached in the mod's own Windhawk storage folder
(removed together with the mod)
and cleaned after the number of days set in the settings (a fresh batch is fetched
after that). The mod remembers which batch you were on.
Downloaded pictures stay in the download folder, so you build a collection.
Next / previous / random hotkeys step through the loaded results in this mode.

**Where does it save things?** Search previews are small temporary pictures
kept in the mod's own storage. They are deleted automatically after the number
of days set in the settings (default 3). Only wallpapers you set are saved
permanently, in the download folder. Nothing else is stored, and removing the
mod removes the temporary files.

**Network use and privacy:** this mode only connects to the internet when an
API key is set in the settings. Clear the key to turn it off completely. It
connects when you press `W`, `R`, `B`, `L`, `O` or `Enter` in the picker, when you open
the picker while Wallhaven is the remembered mode, when you use next /
previous / random in this mode, every N minutes when Auto change is on
with "Same source as the hotkeys" and Wallhaven was the last mode you used
(no key press needed), when you change its settings, and once
at start-up if Wallhaven was the mode you used last. The mod sends your API
key and your search settings (categories, purity, sorting, search words,
resolution, ratios, colour, page) to `wallhaven.cc`. The search words you type
in the picker are not sent while you type. They are sent when you press
`Enter`, and again when that search loads another batch or changes sorting.
Pressing `L` sends the ID of the selected picture to find similar ones.
Thumbnails and full
pictures come from the addresses in Wallhaven's answers; the mod only accepts
HTTPS addresses on `wallhaven.cc` and its subdomains, never follows redirects,
and the API key is not sent with those downloads.

## 🌌 Subject cutouts (Ink, Dust, Anime, Breathe)

These four transitions can wrap around the main subject of your wallpaper, such
as a character or a mountain, using a **PNG cutout** (transparent background,
**same size as the wallpaper**).

1. Select the wallpaper in the picker and press `T` until Ink, Dust, Anime or
   Breathe is chosen.
2. Press `U` and pick the cutout PNG. It's remembered **per wallpaper**.
3. Press `Delete` in the picker to forget the cutout. `Cancel` in the dialog falls back to the
   no-cutout version.

Without a cutout, Ink uses ink drops, Dust uses a wind wave, Anime skips its
subject phase (and runs shorter) and Breathe runs as one even wave.
`Enter` never asks anything: it uses the cutout saved for that wallpaper, and
Random uses it too.

Ready-made cutouts for the sample wallpapers are in the `cutout/` folder of the
GitHub repo.

## 🔍 Search

Press `/` (or `Ctrl+F`) in the picker and type.

- **Images:** the list is filtered by name as you type.
- **Wallpaper Engine:** the list is filtered by name **and tags** as you type, so
  `anime` or `nature` finds every wallpaper with that tag.
- **Wallhaven:** press `W` until the mode says Wallhaven, press `/`, type your
  words, then press `Enter`. This searches wallhaven.cc itself, so it needs the
  API key. Nothing is sent while you type, only when you press `Enter`.
  - Wallhaven tag tips: `+tag` must have it, `-tag` must not have it,
    `@user` pictures from one user, `id:123` a tag id, `type:png` a file type.
  - Picker searches are sorted by Relevance, like the website, whatever
    sorting is set in the settings.
  - The picker stays open and the results replace the list. If nothing is
    found, you keep the old list and see a short message.
  - `Esc` while typing stops typing. `Esc` after a search (or after changing
    the sorting with `O`) goes back to the list and the settings you had,
    without loading again.
  - `L` on a picture finds pictures like it.
  - `O` changes the sorting: Toplist, Latest, Random, Hot. Press it again for
    the next one. After a search, Relevance is part of the list too (it needs
    search words). The sorting you pick is not remembered either.
  - If Wallhaven can't load, the picker tells you why: "API key refused"
    (check the key in the settings), "too many requests" (wait a minute), or
    "can't reach wallhaven.cc" (check your internet).
  - The search is not remembered. Saving the settings page puts back the
    search words from the settings.
  - One search is one request to wallhaven.cc per page. Please don't search
    again and again quickly (Wallhaven allows about 45 requests a minute).
  - Search works on the online results, not on the downloaded pictures (`G`).

## 🎨 Colour filter

Press `K` in the picker (Images and Wallpaper Engine) to open the palette, then
click a colour, or move with Left / Right and press Enter. Pick the same colour
again, or press `Shift+K`, to clear it. `Esc` closes the palette, then clears
the filter, then closes the picker.

The first time, the colours are read in the background and saved, so later
uses are instant.

## 📁 Saved folders

The mod remembers the folders you have used. Press `Tab` in the picker for the
list (up to 9). `1`-`9`, a click, or the arrows and `Enter` open one, and the
picker reloads with it. The ✕ or `Delete` removes a folder from the list, and
"Add folder..." (or `F`) picks a new one. The folder in use is marked.

## 🔌 Triggering it from other tools

The mod creates named events. Setting one runs the action, so it works with
status bars, scripts, Stream Deck, task scheduler and so on.

| Event                        | Action        |
|------------------------------|---------------|
| `Local\FastWallpaper.Picker` | open picker   |
| `Local\FastWallpaper.Next`   | next picture  |
| `Local\FastWallpaper.Prev`   | previous      |
| `Local\FastWallpaper.Random` | random        |

PowerShell one-liner:

    powershell -NoProfile -WindowStyle Hidden -Command "[Threading.EventWaitHandle]::OpenExisting('Local\FastWallpaper.Picker').Set()"

## Good to know

- **Seeing the old wallpaper flash for a moment after a transition?** After the
  animation, the finished picture stays on screen while Windows loads the real
  wallpaper underneath. On a slower PC that can need more time. In the mod
  settings, raise "Flash fix - base hold time" (default 910 ms) in steps of
  200 ms (1100, 1300, 1500...) until the flash is gone. If only big wallpapers
  flash, raise "extra hold per MB". On a slow or busy PC, raise "slow PC
  boost". Use the smallest value that works.
- **The heavy transitions use memory.** Each one builds full-screen pictures,
  which can take a few hundred MB at 4K, more with "All monitors". On a
  low-memory PC, use Fade, Circle, Slide or Zoom.
- **It changes your Windows wallpaper setting.** Choosing a wallpaper sets it
  through Windows itself, the same as Settings > Personalization > Background.
  Windows saves it in your profile, so the last wallpaper stays after you
  disable or remove the mod (for a video wallpaper that is a still of it). It
  also replaces a Slideshow or Windows Spotlight background. With Auto change
  on, this also happens by itself every N minutes, without any key press.
  The mod keeps its caches
  (video stills, Wallhaven thumbnails, the colour index) in its own Windhawk
  storage folder, which is removed with the mod. Outside it, the mod only
  writes your Wallhaven downloads, into the folder you chose. The caches are
  shared by all Windows accounts on the PC (they hold only pictures and public
  Wallhaven results, never your API key).
- **It controls Wallpaper Engine.** In Wallpaper Engine mode the mod starts
  Wallpaper Engine if it is not running and tells it which wallpaper to show
  (`-control openWallpaper`). Wallpaper Engine remembers that choice after the
  mod is disabled. When you pick a picture or a video while Wallpaper Engine
  is running, the mod tells it to close its wallpaper on that monitor
  (`-control closeWallpaper`), including one you set in Wallpaper Engine
  yourself. With Auto change on, this also happens by itself every N
  minutes, so it can close a Wallpaper Engine wallpaper you set yourself.
  With "Same source as the hotkeys" in Wallpaper Engine mode, Auto change
  sends `-control openWallpaper` instead. When Wallpaper Engine mode has no transition window (for example
  the transition is None and "reveal the live wallpaper" is off), the
  wallpaper's preview picture is set as the Windows wallpaper first, so a
  short flash shows the right picture. After the picker closes, if no window
  has the focus the mod gives the focus to the desktop, and if the desktop (not
  an app) has the focus it sends `-control play`. Wallpaper Engine's own
  "pause when another application is focused" rule can otherwise leave a new
  wallpaper frozen. Nothing is sent while a normal app has the focus, so your
  pause rule keeps working.
- **Several Windows accounts on one PC.** The mod runs once per signed-in
  account, and each account keeps its own saved choices (folders, last
  wallpaper, video, transition, style, subjects, thumbnails), so accounts don't
  affect each other. Choices saved by an older version are taken over by the
  first account that uses them.
- **It runs in its own process.** The mod runs in a separate Windhawk process,
  not inside Explorer, so a problem in it can't take the taskbar down.
- **Why a separate mod?** Simple Wallpaper Switcher is a light picker with
  simple transitions. This mod is a much larger engine: 14 picker layouts,
  10 pixel-based transitions (Ink, Slash, Whip, Glitch, Hyperspace, Burn,
  Freeze, Dust, Anime, Breathe), per-wallpaper subject cutouts, hotkeys and named events for
  next / previous / random, and cooperation with the Desktop Clock and Audio
  Visualizer mods. Folding all of that into a small mod would change its
  scope, so it is kept separate.
- **License.** GPL-3.0, because part of the code comes from the Mac Island &
  Dock and Live Video Wallpaper mods.

## 🧩 Part of a bigger setup

This mod is part of **windhawk-wallpaper-adaptive-widgets**, a desktop that
changes with your wallpaper:

- 🎵 **Audio Visualizer + Lyrics**: remembers its layout per wallpaper
- 🕒 **Desktop Clock**: its style and position change per wallpaper
- 🖼️ **Sample wallpapers and cutouts** for the "behind the subject" 3D effect

👉 **https://github.com/sarthakaksh/windhawk-wallpaper-adaptive-widgets**
Screenshots, sample wallpapers, subject cutouts and companion mods are all there.

## 🤝 Support and contributing

- 🐛 Bug or feature request? Open an issue on GitHub.
- 🔧 Want to add a transition or picker style? Pull requests are welcome.
- 🖼️ Made a nice wallpaper + cutout combo? Share it in the repo.
- ⭐ A star on GitHub helps other people find the project.

## 🙏 Credits

- Built on top of the **Mac Island & Dock** Windhawk mod
- **Video wallpapers** use the media engine + Direct3D 11 technique of the
  **Live Video Wallpaper** mod by AKS HAY ([sysakshay](https://github.com/sysakshay))
- **Ink transition** inspired by [pocket-dots](https://github.com/diegoMalagrida/pocket-dots)
  by diegoMalagrida
- Many ideas inspired by [skwd-wall](https://github.com/liixini/skwd-wall)
  by liixini
- Made by **sarthakaksh**
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- folder: ""
  $name: Wallpaper folder
  $description: Full path of the folder with your pictures. Leave empty to choose it from the picker (the first time it asks, or press F in it).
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
  - anime: Anime (drawing process, blue pencil sketch then black ink then flat cel colour then the full picture; uses the subject cutout)
  - breathe: Breathe (colour-first light breath, old drains to calm mono, melts into the new palette, then condenses into the new wallpaper; optional subject cutout)
  - random: Random (a different transition each time)
  - none: None (instant, no animation)
- weTransition: none
  $name: Transition for Wallpaper Engine mode
  $description: The transition used when you switch wallpapers in Wallpaper Engine mode. The setting above is used for normal image mode. Press T in the picker to change the one for the mode you are in.
  $options:
  - fade: Fade
  - circle: Circle reveal
  - slide: Slide
  - zoom: Zoom
  - ink: Ink (sketch the subject, then bleed)
  - slash: Slash (tilted strips lift and flip in 3D)
  - whip: Whip (sliced plane pulls back and whip-spins)
  - glitch: Glitch (pixel-sort streaks and RGB split sweep across)
  - warp: Hyperspace (zoom streaks, flash, then the new wallpaper drops in)
  - burn: Burn (fire eats the old wallpaper, embers and sparks)
  - freeze: Freeze (frost spreads over the old wallpaper, then thaws into the new one)
  - dust: Dust (the old wallpaper crumbles into grains and the wind blows them away)
  - anime: Anime (drawing process, blue pencil sketch then black ink then flat cel colour then the full picture)
  - breathe: Breathe (colour-first light breath)
  - random: Random (a different transition each time)
  - none: None (instant, no animation)
- hideTransitions: ""
  $name: Hide transitions
  $description: "Names of transitions to leave out of the Random transition and the T key in the picker, separated by commas. Example: burn, glitch, dust. Names: fade, circle, slide, zoom, ink, slash, whip, glitch, hyperspace, burn, freeze, dust, anime, breathe, none, random. Empty = nothing hidden. If you hide all of them, the setting is ignored."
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
- animeDuration: 2350
  $name: Anime transition length (ms)
  $description: Used by the Anime drawing-process transition. The whole timeline is scaled to this length. With no subject cutout the empty subject phase is skipped and the length shrinks to 1.87/2.35 of this. Still 0 = no transition if the length above is 0.
- breatheDuration: 1550
  $name: Breathe transition length (ms)
  $description: Used by the Breathe transition. Still 0 = no transition if the length above is 0.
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
- inkDuration: 2400
  $name: Ink transition length, with subject (ms)
  $description: Used by the Ink transition when the wallpaper has a subject (it has three phases, so it needs longer). Still 0 = no transition if the length above is 0.
- inkDropsDuration: 1800
  $name: Ink transition length, no subject / ink drops (ms)
  $description: Used by the Ink transition when the wallpaper has no subject (just ink drops). Still 0 = no transition if the length above is 0.
- inkLineWidth: 60
  $name: Ink - pencil line thickness (%)
  $description: Thickness of the thin outline (and its glow) drawn around the subject. 100 = the old look.
- inkGlow: 50
  $name: Ink - glow / harshness (%)
  $description: How strong and bright the outline and its glow are. 0 = almost invisible, 100 = the old look.
- inkRibbonWidth: 70
  $name: Ink - marker stroke thickness (%)
  $description: Thickness of the band of new wallpaper that follows the outline. 100 = the old look.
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
  - orbit: Orbit (upright cards on a cylinder inside a fixed slanted window)
  - hex: Hexagons (honeycomb grid, hover to light up)
  - spiral: Spiral (circles gliding along a double spiral)
  - fisheye: Fisheye grid (tidy grid, tiles swell near the mouse)
  - tunnel: Depth tunnel (frames on corridor walls, fly through)
  - radial: Radial fan (wedges fanning from the right edge, rotate to scroll)
- hideStyles: ""
  $name: Hide picker styles
  $description: "Names of picker styles to skip when you press S / H (and Shift+S / Shift+H) in the picker, separated by commas. Example: fan, deck, tunnel. Normal styles: strip, fan, slant, cards, coverflow, deck, flow, liquid, orbit. Full-screen styles: hex, spiral, fisheye, tunnel, radial. Empty = nothing hidden. If you hide all styles of one group, that group ignores this setting."
- sortBy: name
  $name: Sort wallpapers by
  $description: How the wallpapers are ordered in the picker, and for next / previous. Videos are sorted together with pictures.
  $options:
  - name: Name (natural order, 2 before 10)
  - modified: Date modified
  - created: Date created
  - size: File size
  - type: File type (extension)
  - random: Random (a new shuffle each time the folder is listed)
- sortOrder: asc
  $name: Sort order
  $description: Ascending = A to Z, oldest first, smallest first. Descending = Z to A, newest first, biggest first. Ignored for Random.
  $options:
  - asc: Ascending
  - desc: Descending
- ambient: false
  $name: Ambient backdrop
  $description: Full-screen picker styles show a blurred, darkened copy of the selected wallpaper behind them (cross-fades as you browse). Off = flat dark dim.
- showHints: true
  $name: Show the key guide in the picker
  $description: "The line of key hints under the wallpaper name (browse, Enter, T transition, S style...). Turn off for a cleaner picker. The name and the position counter always stay."
- colorBar: false
  $name: Always show the colour bar
  $description: "The colour filter bar is shown in the picker without pressing K (Images and Wallpaper Engine). The key guide, if on, is shown under it. New pictures have their colours read in the background when the picker opens."
- favAllSources: false
  $name: Favorites from everywhere
  $description: "When on, pressing Q in the picker shows your starred wallpapers from ALL saved folders and from Wallpaper Engine together in one list. Off = Q only shows favorites of the current folder (Images mode)."
- radLive: true
  $name: Radial fan - live previews (Wallpaper Engine)
  $description: "Wallpaper Engine wallpapers near the middle of the Radial fan play live. Video wallpapers play their real video, the others play their preview.gif. Off = still pictures."
- radLiveFps: 30
  $name: Radial fan - live preview frame rate
  $description: "Maximum frame rate of the live previews (10 to 60). Lower it if the PC is busy."
- radLivePriority: custom
  $name: Radial fan - custom thumbnail or live preview first
  $description: "Decides what a Wallpaper Engine wallpaper shows in the Radial fan when you set a custom thumbnail with C on it."
  $options:
  - custom: Custom thumbnail first (that wallpaper stays a still picture)
  - live: Live preview first (the video or gif plays, the custom thumbnail is only shown while it loads)
- radHiQ: false
  $name: Radial fan - high quality pictures
  $description: "Loads sharper pictures for the big wedges of the Radial fan (up to 2560x1440). Uses more memory (roughly 50-100 MB more while the fan is open) and the first open can take a moment longer. Off = normal quality."
- monitors: cursor
  $name: Monitors to change
  $options:
  - cursor: The monitor under the mouse
  - primary: The primary monitor
  - all: All monitors
- holdMs: 910
  $name: Flash fix - base hold time (ms)
  $description: "After a transition ends, the finished picture stays on screen this long while Windows loads the new wallpaper underneath. If you briefly see the OLD wallpaper right after a transition, raise this a little at a time (800, 1000, 1200, 1500...) until the flash is gone. Do not go higher than needed, because the Audio Visualizer only comes back after the hold. Default 910."
- holdPerMB: 40
  $name: Flash fix - extra hold per MB of picture (ms)
  $description: "Big picture files take Windows longer to load, so every MB of the new picture adds this much to the hold. Raise it if only big wallpapers flash. 0 = off. Default 40."
- holdMaxMs: 2000
  $name: Flash fix - longest hold (ms)
  $description: "The total hold never goes beyond this (and never below the base hold). If you raised the settings above a lot, raise this too. Default 2000."
- holdAdaptive: 100
  $name: Flash fix - slow PC boost (%)
  $description: "Right after setting the wallpaper the mod measures how slow your PC is (how long Windows took, how busy the screen compositor is) and adds extra hold time. 100 = normal, 0 = off. Raise it (150, 200, 300) on a slow or busy PC. Default 100."
- hotkeyPicker: Ctrl+Alt+Shift+W
  $name: Hotkey - open the picker
  $description: "Like Ctrl+Alt+Shift+W, Win+Shift+F5. Empty = off."
- hotkeyNext: Ctrl+Alt+Shift+Right
  $name: Hotkey - next picture
- hotkeyPrev: Ctrl+Alt+Shift+Left
  $name: Hotkey - previous picture
- hotkeyRandom: ""
  $name: Hotkey - random picture
- autoMinutes: 0
  $name: Auto change - every (minutes)
  $description: "Changes the wallpaper by itself every this many minutes (1 to 1440). 0 = off (default). It waits while the picker is open, a transition is running, the PC is locked or a full-screen app / game is running."
- autoOrder: next
  $name: Auto change - order
  $options:
  - next: In order (next picture)
  - random: Random
- autoSource: folder
  $name: Auto change - source
  $options:
  - folder: Always the wallpaper folder (pictures and videos)
  - current: Same source as the hotkeys (Wallpaper Engine / Wallhaven if that was the last mode)
- weExe: ""
  $name: Wallpaper Engine executable
  $description: Full path of wallpaper64.exe (or wallpaper32.exe). Leave empty to auto-detect from Steam.
- weFolder: ""
  $name: Wallpaper Engine workshop folder
  $description: Like D:\SteamLibrary\steamapps\workshop\content\431960. Leave empty to auto-detect. WE's own projects\myprojects is scanned too.
- weIncludeDefaults: false
  $name: Include Wallpaper Engine default wallpapers
  $description: Also list the built-in wallpapers from projects\defaultprojects. Off = only your own and subscribed wallpapers.
- weTypeBadge: false
  $name: Wallpaper Engine - show the type badge on the pictures
  $description: "Draws a small SCENE / VIDEO / WEB / APPLICATION badge in the corner of each wallpaper in the picker. Off (default) = no badge on the pictures. The type still shows after the name under the picker, and the Y filter works either way."
- weSortBy: name
  $name: Wallpaper Engine - sort wallpapers by
  $description: How the Wallpaper Engine wallpapers are ordered in the picker, and for next / previous. Random gives a new shuffle each time the list is scanned (mod start, settings change, or subscribing / unsubscribing).
  $options:
  - name: Name (natural order, 2 before 10)
  - modified: Date modified (last update)
  - created: Date added (when it was subscribed / created)
  - id: Workshop ID
  - random: Random
- weSortOrder: asc
  $name: Wallpaper Engine - sort order
  $description: Ascending = A to Z, oldest first, lowest ID first. Descending = Z to A, newest first, highest ID first. Ignored for Random.
  $options:
  - asc: Ascending
  - desc: Descending
- weLive: true
  $name: Wallpaper Engine - reveal the live wallpaper
  $description: "The new Wallpaper Engine wallpaper is loaded first, hidden under the old wallpaper, and the transition then reveals the real running wallpaper (no still preview that gets swapped afterwards). Works with every transition. Off = always use the preview picture."
- weLiveSettleMs: 0
  $name: Wallpaper Engine - extra wait once it appears (ms)
  $description: "After the new wallpaper is seen on the screen, wait this long before revealing it (lets Wallpaper Engine's own fade-in finish)."
- weLiveMaxMs: 5000
  $name: Wallpaper Engine - longest wait for it to load (ms)
  $description: "If the new wallpaper can't be detected on the screen, the reveal starts after this time anyway."
- whApiKey: ""
  $name: Wallhaven - API key
  $description: Get it from wallhaven.cc > Account > Settings > API Key. Leave empty to hide the Wallhaven mode. Once filled, press W in the picker to switch to it.
- whCatGeneral: true
  $name: Wallhaven - category General
- whCatAnime: true
  $name: Wallhaven - category Anime
- whCatPeople: true
  $name: Wallhaven - category People
- whPuritySfw: true
  $name: Wallhaven - purity SFW
- whPuritySketchy: false
  $name: Wallhaven - purity Sketchy
- whPurityNsfw: false
  $name: Wallhaven - purity NSFW
  $description: Needs a valid API key.
- whSorting: toplist
  $name: Wallhaven - sorting
  $options:
  - date_added: Date added (newest)
  - relevance: Relevance
  - random: Random
  - views: Views
  - favorites: Favorites
  - toplist: Toplist
  - hot: Hot
- whTopRange: 1M
  $name: Wallhaven - toplist range
  $description: Only used when sorting is Toplist.
  $options:
  - 1d: Last day
  - 3d: Last 3 days
  - 1w: Last week
  - 1M: Last month
  - 3M: Last 3 months
  - 6M: Last 6 months
  - 1y: Last year
- whOrder: desc
  $name: Wallhaven - order
  $options:
  - desc: Descending
  - asc: Ascending
- whQuery: ""
  $name: Wallhaven - search words
  $description: Tags and keywords. Use +tag and -tag to include or exclude, @username for an uploader, id:123 for a tag id, type:png for a file type. Empty means no filter.
- whMatchScreen: false
  $name: Wallhaven - only pictures at least as big as my main screen
- whAtLeast: ""
  $name: Wallhaven - minimum resolution
  $description: Like 1920x1080. Overrides the option above when filled.
- whResolutions: ""
  $name: Wallhaven - exact resolutions
  $description: Comma separated, like 1920x1080,2560x1440. Empty means any.
- whRatios: ""
  $name: Wallhaven - aspect ratios
  $description: Comma separated, like 16x9,16x10,21x9. Empty means any.
- whColors: ""
  $name: Wallhaven - main colour
  $description: A hex colour like 660000 (the colours Wallhaven offers). Empty means any.
- whPages: 2
  $name: Wallhaven - pages per batch
  $description: How many result pages are loaded at once (24 pictures each, 1 to 10). Press R in the picker for the next batch.
- whThumbs: large
  $name: Wallhaven - thumbnail quality
  $options:
  - large: Large (fast)
  - original: Original (sharper, slower)
- whFolder: ""
  $name: Wallhaven - download folder
  $description: Where full pictures are saved. Empty means Pictures\Wallhaven.
- whCacheDays: 3
  $name: Wallhaven - refresh batches and clean thumbnails after (days)
  $description: Cached result batches older than this are dropped (you get a fresh batch) and thumbnails not used for this long are deleted. 0 = keep forever. Downloaded wallpapers are never deleted.
- videoEnabled: true
  $name: Video wallpapers
  $description: List .mp4 / .m4v / .mov / .wmv / .webm files from the wallpaper folder in the picker and play the one you pick as a live wallpaper. Nothing video-related runs until you actually pick a video. Pick any image to stop it.
- videoBadge: center
  $name: Video - play badge in the picker
  $description: "Where the play badge is drawn on video wallpapers in the picker."
  $options:
  - center: Center (big)
  - corner: Top-right corner (small)
  - none: None
- videoFit: cover
  $name: Video - fit mode
  $options:
  - cover: Cover (zoom and crop to fill, no distortion)
  - fill: Fill (stretch)
  - fit: Fit (letterbox, black bars)
- videoMuted: true
  $name: Video - mute audio
- videoVolume: 100
  $name: Video - volume (0-100)
  $description: Used when audio is not muted.
- videoBattery: pause
  $name: Video - on battery
  $options:
  - pause: Pause the video (best battery life)
  - normal: Keep playing
- videoFps: "60"
  $name: Video - maximum frame rate
  $options:
  - "60": 60 FPS
  - "30": 30 FPS
  - "15": 15 FPS
- videoPause: covered
  $name: Video - when to pause
  $description: "Which situation pauses the video (it stops using the CPU and GPU while paused)."
  $options:
  - covered: Covered (an app window fills the whole screen, like a maximized window)
  - fullscreen: Only full-screen apps and games
  - focused: Whenever an app is focused (plays only while the desktop is in focus)
  - never: Never (only the lock screen and the battery setting pause it)
- videoFreeAfter: 30
  $name: Video - free CPU and RAM after paused (seconds)
  $description: "After the video has been paused this long, the video engine and the GPU device are released completely (the desktop shows a still of the video). It comes back by itself when the pause ends, after about a second. 0 = never release, only pause."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <d2d1.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <wincodec.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <wrl/client.h>
#include <tlhelp32.h>
#include <winhttp.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <mfapi.h>
#include <mfmediaengine.h>
#include <sddl.h>

#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <memory>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>

using Microsoft::WRL::ComPtr;

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif
#ifndef WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
#define WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY 4
#endif

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

constexpr PCWSTR kWallpaperTypes[] = {L".jpg",  L".jpeg", L".jfif",
                                      L".png",  L".bmp",  L".webp"};
constexpr PCWSTR kVideoTypes[] = {L".mp4", L".m4v", L".mov", L".wmv", L".webm"};
constexpr size_t kWallpaperMax = 1000;

inline bool VwIsVideoFile(const std::wstring& path) {
    PCWSTR ext = PathFindExtension(path.c_str());
    if (!ext || !*ext) {
        return false;
    }
    for (PCWSTR type : kVideoTypes) {
        if (_wcsicmp(ext, type) == 0) {
            return true;
        }
    }
    return false;
}

// The video player is defined further down ("Video wallpaper" section).
bool VwIsActive();
void VwStart(const std::wstring& path, int monitor);
void VwStop(int monitor);  // -1 = every monitor

constexpr UINT WM_APP_RELOAD = WM_APP + 1;
constexpr UINT WM_APP_PICKFOLDER = WM_APP + 2;
constexpr UINT WM_APP_THUMB = WM_APP + 3;
constexpr UINT WM_APP_PICKSUBJECT = WM_APP + 4;
// Message of the Desktop Clock Widget mod, posted to its control window: "the
// wallpaper was just changed, switch your layout now". Ignored if that mod
// isn't loaded.
constexpr UINT kClockWallpaperNow = WM_APP + 2;
// Also for the Desktop Clock mod's control window: wParam 1 = a live wallpaper
// is starting (hide the clock now), 2 = look for a live wallpaper again now.
constexpr UINT kClockLive = WM_APP + 3;
constexpr UINT WM_APP_STEPDONE = WM_APP + 5;
constexpr UINT WM_APP_CLOSEDIALOG = WM_APP + 6;
constexpr UINT WM_APP_WESCAN = WM_APP + 7;
constexpr UINT WM_APP_WETHUMB = WM_APP + 8;  // choose / reset a custom WE thumbnail
constexpr UINT WM_APP_WHSCAN = WM_APP + 9;   // a Wallhaven search finished
constexpr UINT WM_APP_WHAPPLY = WM_APP + 10; // a Wallhaven picture was downloaded
constexpr UINT WM_APP_WHNEXT = WM_APP + 11;  // load the next Wallhaven batch
// A Wallpaper Engine wallpaper keeps the finished picture on screen at least
// this long, so the live scene has time to load underneath.
constexpr double kWeHoldSeconds = 1.4;
// Live reveal: if the new wallpaper can't be detected on the screen, wait this
// long (counted from starting Wallpaper Engine) before revealing.
constexpr double kLiveBlindWaitSeconds = 2.2;

// Windows showing a new wallpaper: looked at this often, for this long at
// most; without a look, the transition's window goes after a moment.
constexpr DWORD kWallpaperSampleMs = 25;
constexpr double kWallpaperShownSeconds = 1.5;
constexpr DWORD kWallpaperShownFallbackMs = 250;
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
// (Flash fix) These four are only the DEFAULTS of the "Flash fix" settings.
// The values really used come from the settings page (g_holdMs etc. below).
// Base hold, in ms (the finished picture stays at least this long):
constexpr int kWallpaperHoldMs = 910;
// Extra hold per MB of the new picture file, in ms (big pictures decode slower).
constexpr int kWallpaperHoldPerMBMs = 40;
// The hold never goes beyond this, in ms.
constexpr int kWallpaperHoldMaxMs = 2000;
// Strength of the automatic "slow PC" extra hold, in percent.
constexpr int kWallpaperHoldAdaptivePct = 100;

enum class Transition { Fade, Circle, Slide, Zoom, Ink, Slash, Whip, Glitch, Warp, Burn, Freeze, Dust, None, Anime, Breathe, Random, Count };
constexpr PCWSTR kTransitionNames[] = {L"Fade", L"Circle", L"Slide", L"Zoom",
                                       L"Ink",  L"Slash",  L"Whip",  L"Glitch",
                                       L"Warp", L"Burn", L"Freeze", L"Dust",
                                       L"None", L"Anime", L"Breathe", L"Random"};
// Transitions that use the remembered subject cutout (U / Del in the picker).
inline bool UsesSubject(int t) {
    return t == (int)Transition::Ink || t == (int)Transition::Dust ||
           t == (int)Transition::Anime || t == (int)Transition::Breathe;
}
// Transitions that can take a cover away to show a live Wallpaper Engine
// wallpaper underneath (the others need the new picture's pixels).
inline bool LiveSupported(int t) {
    return t == (int)Transition::Fade || t == (int)Transition::Circle ||
           t == (int)Transition::Slide || t == (int)Transition::Zoom ||
           t == (int)Transition::Ink || t == (int)Transition::Burn ||
           t == (int)Transition::Freeze || t == (int)Transition::Dust ||
           t == (int)Transition::Slash || t == (int)Transition::Whip ||
           t == (int)Transition::Glitch || t == (int)Transition::Warp ||
           t == (int)Transition::Anime || t == (int)Transition::Breathe;
}

enum class PickerStyle { Strip, Fan, Slant, Cards, Coverflow, Deck, Flow, Liquid, Orbit, Hex, Spiral, Fisheye, Tunnel, Radial, Count };
constexpr PCWSTR kPickerStyleNames[] = {L"Strip", L"Fan",  L"Slant",
                                        L"Cards", L"Coverflow", L"Deck", L"Flow", L"Liquid",
                                        L"Orbit", L"Hex", L"Spiral", L"Fisheye",
                                        L"Tunnel", L"Radial"};
// The styles that fill the whole screen (H cycles these, S the others).
constexpr bool IsFullStyle(int style) {
    return style >= (int)PickerStyle::Hex && style < (int)PickerStyle::Count;
}

std::atomic<bool> g_unloading{false};
std::atomic<int> g_threads{0};  // every worker thread of the mod
std::atomic<int> g_busy{0};     // transitions running
// Set when a new wallpaper was requested while a transition is still in its
// "hold" phase: the running one ends its hold early.
std::atomic<bool> g_skipHold{false};
// A picker choice made while a transition was running (main thread only): it
// runs as soon as that transition ends instead of being dropped.
std::wstring g_pendingApplyPath;
std::wstring g_pendingApplySubject;
std::wstring g_pendingApplyWe;   // project.json of a queued WE apply (empty = image)
std::wstring g_pendingWeJson;    // waits for the subject dialog (main thread only)
std::wstring g_pendingThumbJson; // WE wallpaper whose custom thumbnail is being set (main thread only)
std::wstring g_openAtWeJson;     // reopen the picker on this WE wallpaper (main thread only)
bool g_applyPending = false;
bool g_instantApply = false;   // next apply uses "None" (radial close)
std::wstring g_whInstantId;    // Wallhaven download the radial close waits for
bool g_radCover = false;       // this apply is a radial close of an image
std::atomic<bool> g_radCoverUp{false};  // its new picture is on screen
std::atomic<unsigned> g_carouselGeneration{0};
std::atomic<bool> g_dialogPending{false};  // a file dialog is opening / open
int g_dialogMonitor = 0;                   // (main thread only)
// Ink look (percent), read by the transition threads.
std::atomic<int> g_inkLine{60};
std::atomic<int> g_inkGlow{50};
std::atomic<int> g_inkRibbon{70};
std::atomic<int> g_whipLight{0};  // Whip backdrop: 0 dark, 1 beige
std::atomic<int> g_whipSpin{2};   // Whip spin, in half turns
// Video wallpaper settings (read by the video thread).
std::atomic<bool> g_vwEnabled{true};
std::atomic<int> g_vwFit{1};  // 0 fill, 1 cover, 2 fit
std::atomic<int> g_vwBadge{0};  // 0 center, 1 top-right corner, 2 none
std::atomic<bool> g_vwMuted{true};
std::atomic<int> g_vwVolume{100};
std::atomic<bool> g_vwBatteryPause{true};
std::atomic<int> g_vwFps{60};
std::atomic<int> g_vwPauseMode{1};   // 0 never, 1 covered, 2 fullscreen, 3 focused
std::atomic<int> g_vwFreeAfter{30};  // seconds paused before releasing (0 = never)
// Flash fix, read by the transition threads. Set from the settings in LoadConfig.
std::atomic<int> g_holdMs{kWallpaperHoldMs};
std::atomic<int> g_holdPerMB{kWallpaperHoldPerMBMs};
std::atomic<int> g_holdMaxMs{kWallpaperHoldMaxMs};
std::atomic<int> g_holdAdaptive{kWallpaperHoldAdaptivePct};

HANDLE g_thread = nullptr;
IFileDialog* g_openDialog = nullptr;  // (main thread only) while a dialog shows

// Duplicate handles of every thread the mod starts, so unloading can wait
// until each one has really exited.
std::vector<HANDLE> g_workers;
SRWLOCK g_workersLock = SRWLOCK_INIT;

HANDLE StartTrackedThread(LPSECURITY_ATTRIBUTES attributes,
                          SIZE_T stackSize,
                          LPTHREAD_START_ROUTINE start,
                          LPVOID parameter,
                          DWORD flags,
                          LPDWORD threadId) {
    HANDLE thread =
        CreateThread(attributes, stackSize, start, parameter, flags, threadId);
    HANDLE copy = nullptr;
    if (thread && DuplicateHandle(GetCurrentProcess(), thread,
                                  GetCurrentProcess(), &copy, SYNCHRONIZE,
                                  FALSE, 0)) {
        AcquireSRWLockExclusive(&g_workersLock);
        // Let go of the ones that already finished.
        g_workers.erase(
            std::remove_if(g_workers.begin(), g_workers.end(),
                           [](HANDLE handle) {
                               if (WaitForSingleObject(handle, 0) !=
                                   WAIT_OBJECT_0) {
                                   return false;
                               }
                               CloseHandle(handle);
                               return true;
                           }),
            g_workers.end());
        g_workers.push_back(copy);
        ReleaseSRWLockExclusive(&g_workersLock);
    }
    return thread;
}

// Untracked thread for short helpers that are joined inside the same function.
inline HANDLE RawCreateThread(LPSECURITY_ATTRIBUTES attributes,
                              SIZE_T stackSize,
                              LPTHREAD_START_ROUTINE start,
                              LPVOID parameter,
                              DWORD flags,
                              LPDWORD threadId) {
    return CreateThread(attributes, stackSize, start, parameter, flags,
                        threadId);
}

// Every CreateThread below goes through the tracker.
#define CreateThread StartTrackedThread
HANDLE g_stop = nullptr;
HANDLE g_events[4] = {};  // picker, next, prev, random
volatile HWND g_hwnd = nullptr;
std::wstring g_lastPath;
std::wstring g_pendingWallpaper;  // (main thread only) waits for the subject dialog
// A next / previous / random pressed while a transition was still running
// (main thread only): it runs when the transition ends instead of being lost.
bool g_stepPending = false;
int g_pendingStep = 0;
// Hotkeys registered right now (main thread only), and the retries left for
// the ones that weren't (the system may not be ready at startup).
bool g_hotkeyOk[4] = {};
int g_hotkeyRetries = 0;
constexpr UINT_PTR kHotkeyRetryTimer = 1;

struct WhConfig {
    std::wstring key;
    std::wstring cats = L"111";
    std::wstring purity = L"100";
    std::wstring sorting = L"toplist";
    std::wstring order = L"desc";
    std::wstring topRange = L"1M";
    std::wstring query, atLeast, resolutions, ratios, colors, folder;
    std::wstring thumbs = L"large";
    int pages = 2;
    int cacheDays = 3;
};

struct Config {
    std::wstring folder;
    int transition = 1;  // Circle
    int weTransition = 12;  // Wallpaper Engine mode's own transition (12 = None)
    int pickerStyle = 0;  // 0 strip, 1 fan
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
    int animeMs = 2350;
    int breatheMs = 1550;
    int monitors = 0;  // 0 cursor, 1 primary, 2 all
    bool ambient = true;
    bool showHints = true;
    bool colorBar = false;
    int sortBy = 0;  // 0 name, 1 modified, 2 created, 3 size, 4 type, 5 random
    bool sortDesc = false;
    std::wstring hotkeys[4];
    std::wstring weExe;
    std::wstring weFolder;
    bool weDefaults = false;
    bool weTypeBadge = false;
    int weSortBy = 0;  // 0 name, 1 modified, 2 created, 3 id, 4 random
    bool weSortDesc = false;
    bool weLive = true;
    int weLiveSettleMs = 0;
    int weLiveMaxMs = 5000;
    bool radLive = true;
    int radLiveFps = 30;
    bool radCustomFirst = true;
    bool radHiQ = false;
    bool favAll = false;
    int autoMinutes = 0;  // 0 = off
    bool autoRandom = false;
    bool autoFolderOnly = true;
    WhConfig wh;
};
Config g_cfg;  // (main thread only)

// Wallhaven picker search (main thread only)
std::wstring g_whTyped;          // what is being typed (never sent while typing)
std::wstring g_whSettingsQuery;  // the query from the settings page (for Esc)
std::wstring g_whSettingsSorting, g_whSettingsOrder;  // sorting from the settings page
std::wstring g_whPrevSorting, g_whPrevOrder;          // to go back to if a search finds nothing
int g_whSavedPage = 1, g_whSavedLast = 1;             // the list shown before the search
bool g_whHaveSaved = false;
struct WhItem;                                        // (defined further down)
std::wstring g_whPrevQuery;      // query to go back to if the search finds nothing
std::wstring g_whPrevSig;
std::wstring g_whSearchText;     // the text of the search that is loading
bool g_whSearchActive = false;   // a picker search is on now
bool g_whPrevActive = false;
bool g_whSearchPending = false;  // a search is waiting for its result

// Each mode has its own transition: Wallpaper Engine mode or normal images.
inline int& TransitionFor(bool we) {
    return we ? g_cfg.weTransition : g_cfg.transition;
}

// Transitions the user hid in the settings: skipped by Random and by T.
bool g_transitionHidden[(int)Transition::Count] = {};

// The next (or previous) transition that isn't hidden. If every one is
// hidden, the current one stays.
int NextTransition(int current, bool backwards) {
    const int count = (int)Transition::Count;
    int t = current;
    for (int i = 0; i < count; i++) {
        t = (t + (backwards ? count - 1 : 1)) % count;
        if (!g_transitionHidden[t]) {
            return t;
        }
    }
    return current;
}

// Picker styles the user hid in the settings: skipped by S and H.
bool g_styleHidden[(int)PickerStyle::Count] = {};

// The next (or previous) style of a group (first .. first + count - 1) that
// isn't hidden. If every one is hidden, the current one stays.
int StepStyle(int from, int first, int count, bool backwards) {
    int t = from;
    for (int i = 0; i < count; i++) {
        t = first + ((t - first + (backwards ? count - 1 : 1)) % count);
        if (!g_styleHidden[t]) {
            return t;
        }
    }
    return from;
}

// Actions: the events' order, and the hotkeys' ids (+ 1).
enum Action { ActionPicker = 0, ActionNext = 1, ActionPrev = 2, ActionRandom = 3 };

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

// Gives freed memory back to Windows, so Task Manager shows the real use.
void TrimMemory() {
    HeapCompact(GetProcessHeap(), 0);
}

std::wstring GetSettingString(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

// Windhawk storage is shared by all accounts on the PC. Every value the mod
// stores gets the user's SID in front of its name, so each account has its own.
std::wstring UserValueName(PCWSTR name) {
    static const std::wstring prefix = [] {
        std::wstring result;
        HANDLE token;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
            DWORD size;
            PWSTR sid;
            if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer),
                                    &size) &&
                ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid, &sid)) {
                result = std::wstring(sid) + L"_";
                LocalFree(sid);
            }
            CloseHandle(token);
        }
        return result;
    }();
    return prefix + name;
}

// Values saved by older versions have no SID in their name. The first account
// that asks for one takes it over (it is moved, not copied), so nothing is
// lost and accounts never share it afterwards.
constexpr int kNoIntValue = -2147483641;

int UserGetInt(PCWSTR name, int defaultValue) {
    const std::wstring own = UserValueName(name);
    int value = Wh_GetIntValue(own.c_str(), kNoIntValue);
    if (value != kNoIntValue) {
        return value;
    }
    value = Wh_GetIntValue(name, kNoIntValue);  // saved by an older version
    if (value == kNoIntValue) {
        return defaultValue;
    }
    Wh_SetIntValue(own.c_str(), value);
    Wh_DeleteValue(name);
    return value;
}

BOOL UserSetInt(PCWSTR name, int value) {
    return Wh_SetIntValue(UserValueName(name).c_str(), value);
}

BOOL UserSetString(PCWSTR name, PCWSTR value) {
    return Wh_SetStringValue(UserValueName(name).c_str(), value);
}

BOOL UserDeleteValue(PCWSTR name) {
    Wh_DeleteValue(name);  // (a value from an older version must not come back)
    return Wh_DeleteValue(UserValueName(name).c_str());
}

std::wstring GetStoredString(PCWSTR key) {
    const std::wstring own = UserValueName(key);
    std::wstring buffer(32768, L'\0');
    Wh_GetStringValue(own.c_str(), buffer.data(), (UINT)buffer.size());
    buffer.resize(wcslen(buffer.c_str()));
    if (!buffer.empty()) {
        return buffer;
    }
    // Saved by an older version (no SID in the name): take it over.
    buffer.assign(32768, L'\0');
    Wh_GetStringValue(key, buffer.data(), (UINT)buffer.size());
    buffer.resize(wcslen(buffer.c_str()));
    if (!buffer.empty()) {
        Wh_SetStringValue(own.c_str(), buffer.c_str());
        Wh_DeleteValue(key);
    }
    return buffer;
}

// The mod's own folder (Windhawk deletes it when the mod is removed).
// Falls back to %LOCALAPPDATA% only if that isn't available.
std::wstring ModCacheRoot() {
    wchar_t buf[MAX_PATH] = {};
    Wh_GetModStoragePath(buf, ARRAYSIZE(buf));
    if (buf[0]) {
        std::wstring s = buf;
        while (!s.empty() && s.back() == L'\\') s.pop_back();
        return s;
    }
    wchar_t local[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr,
                                   SHGFP_TYPE_CURRENT, local)) &&
        local[0]) {
        return std::wstring(local) + L"\\FastWallpaperSwitcher";
    }
    wchar_t temp[MAX_PATH] = {};
    const DWORD n = GetTempPathW(ARRAYSIZE(temp), temp);
    return (n > 0 && n < ARRAYSIZE(temp) ? std::wstring(temp) : std::wstring()) +
           L"FastWallpaperSwitcher";
}

// ---------------------------------------------------------------------------
// Hotkeys: "Ctrl+Alt+Shift+Right"
// ---------------------------------------------------------------------------

bool ParseHotkey(const std::wstring& text, UINT* mods, UINT* vk) {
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
        while (!token.empty() && iswspace(token.front())) token.erase(0, 1);
        while (!token.empty() && iswspace(token.back())) token.pop_back();
        for (auto& ch : token) ch = (wchar_t)towlower(ch);
        if (token.empty()) {
            continue;
        }
        if (token == L"ctrl" || token == L"control") {
            *mods |= MOD_CONTROL;
        } else if (token == L"alt") {
            *mods |= MOD_ALT;
        } else if (token == L"shift") {
            *mods |= MOD_SHIFT;
        } else if (token == L"win" || token == L"windows" ||
                   token == L"super") {
            *mods |= MOD_WIN;
        } else if (token.size() == 1 &&
                   ((token[0] >= L'a' && token[0] <= L'z') ||
                    (token[0] >= L'0' && token[0] <= L'9'))) {
            *vk = (UINT)towupper(token[0]);
        } else if (token[0] == L'f' && token.size() >= 2 &&
                   iswdigit(token[1])) {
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
    return failed;
}

void RegisterHotkeys() {
    KillTimer(g_hwnd, kHotkeyRetryTimer);
    for (int i = 0; i < 4; i++) {
        UnregisterHotKey(g_hwnd, i + 1);
        g_hotkeyOk[i] = false;
    }
    if (TryRegisterHotkeys(true) > 0) {
        // Try again every 3 s for a minute (e.g. the system wasn't ready).
        g_hotkeyRetries = 20;
        SetTimer(g_hwnd, kHotkeyRetryTimer, 3000, nullptr);
    }
}

// ---------------------------------------------------------------------------
// Config
// ---------------------------------------------------------------------------

void LoadConfig() {
    g_cfg.folder = GetStoredString(L"pickedFolder");
    if (g_cfg.folder.empty()) {
        g_cfg.folder = GetSettingString(L"folder");
    }
    const int stored = UserGetInt(L"pickedTransition", -1);
    if (stored >= 0 && stored < (int)Transition::Count) {
        g_cfg.transition = stored;
    } else {
        const std::wstring t = GetSettingString(L"transition");
        g_cfg.transition = t == L"fade"    ? 0
                           : t == L"slide" ? 2
                           : t == L"zoom"  ? 3
                           : t == L"ink"   ? 4
                           : t == L"slash" ? 5
                           : t == L"whip"  ? 6
                           : t == L"glitch" ? 7
                           : t == L"warp" ? 8
                           : t == L"burn" ? 9
                           : t == L"freeze" ? 10
                           : t == L"dust" ? 11
                           : t == L"anime" ? 13
                           : t == L"breathe" ? 14
                           : t == L"random" ? 15
                           : t == L"none" ? 12
                           : t == L"circle" ? 1
                                            : 1;  // default: Circle
    }
    const int storedWe = UserGetInt(L"pickedWeTransition", -1);
    if (storedWe >= 0 && storedWe < (int)Transition::Count) {
        g_cfg.weTransition = storedWe;
    } else {
        const std::wstring wt = GetSettingString(L"weTransition");
        g_cfg.weTransition = wt == L"fade"     ? 0
                             : wt == L"circle" ? 1
                             : wt == L"slide"  ? 2
                             : wt == L"zoom"   ? 3
                             : wt == L"ink"    ? 4
                             : wt == L"slash"  ? 5
                             : wt == L"whip"   ? 6
                             : wt == L"glitch" ? 7
                             : wt == L"warp"   ? 8
                             : wt == L"burn"   ? 9
                             : wt == L"freeze" ? 10
                             : wt == L"dust"   ? 11
                             : wt == L"anime"  ? 13
                             : wt == L"breathe" ? 14
                             : wt == L"random" ? 15
                                               : 12;  // none
    }
    const int storedStyle = UserGetInt(L"pickedStyle", -1);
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
                            : ps == L"orbit"     ? (int)PickerStyle::Orbit
                            : ps == L"hex"       ? (int)PickerStyle::Hex
                            : ps == L"spiral"    ? (int)PickerStyle::Spiral
                            : ps == L"fisheye"   ? (int)PickerStyle::Fisheye
                            : ps == L"tunnel"    ? (int)PickerStyle::Tunnel
                            : ps == L"radial"    ? (int)PickerStyle::Radial
                                                 : 0;
    }
    g_cfg.durationMs = std::clamp(Wh_GetIntSetting(L"duration"), 0, 5000);
    g_cfg.inkMs = std::clamp(Wh_GetIntSetting(L"inkDuration"), 300, 10000);
    g_cfg.inkDropsMs =
        std::clamp(Wh_GetIntSetting(L"inkDropsDuration"), 300, 10000);
    g_cfg.slashMs = std::clamp(Wh_GetIntSetting(L"slashDuration"), 300, 10000);
    g_cfg.whipMs = std::clamp(Wh_GetIntSetting(L"whipDuration"), 300, 10000);
    g_cfg.glitchMs = std::clamp(Wh_GetIntSetting(L"glitchDuration"), 300, 10000);
    g_cfg.warpMs = std::clamp(Wh_GetIntSetting(L"warpDuration"), 300, 10000);
    g_cfg.burnMs = std::clamp(Wh_GetIntSetting(L"burnDuration"), 300, 10000);
    g_cfg.freezeMs = std::clamp(Wh_GetIntSetting(L"freezeDuration"), 300, 10000);
    g_cfg.dustMs = std::clamp(Wh_GetIntSetting(L"dustDuration"), 300, 10000);
    g_cfg.animeMs = std::clamp(Wh_GetIntSetting(L"animeDuration"), 300, 10000);
    g_cfg.breatheMs = std::clamp(Wh_GetIntSetting(L"breatheDuration"), 300, 10000);
    {
        static const struct {
            PCWSTR key;
            int id;
        } kHideMap[] = {
            {L"fade", (int)Transition::Fade},
            {L"circle", (int)Transition::Circle},
            {L"slide", (int)Transition::Slide},
            {L"zoom", (int)Transition::Zoom},
            {L"ink", (int)Transition::Ink},
            {L"slash", (int)Transition::Slash},
            {L"whip", (int)Transition::Whip},
            {L"glitch", (int)Transition::Glitch},
            {L"warp", (int)Transition::Warp},
            {L"hyperspace", (int)Transition::Warp},
            {L"burn", (int)Transition::Burn},
            {L"freeze", (int)Transition::Freeze},
            {L"dust", (int)Transition::Dust},
            {L"anime", (int)Transition::Anime},
            {L"breathe", (int)Transition::Breathe},
            {L"none", (int)Transition::None},
            {L"random", (int)Transition::Random},
        };
        for (bool& h : g_transitionHidden) {
            h = false;
        }
        // Split the text at commas, semicolons and spaces; names are not
        // case sensitive and unknown words are ignored.
        const std::wstring list = GetSettingString(L"hideTransitions");
        size_t pos = 0;
        while (pos <= list.size()) {
            size_t end = list.find_first_of(L",; \t", pos);
            if (end == std::wstring::npos) {
                end = list.size();
            }
            std::wstring word = list.substr(pos, end - pos);
            pos = end + 1;
            for (auto& ch : word) {
                ch = (wchar_t)towlower(ch);
            }
            for (const auto& e : kHideMap) {
                if (word == e.key) {
                    g_transitionHidden[e.id] = true;
                }
            }
        }
    }
    {
        static const struct {
            PCWSTR key;
            int id;
        } kStyleHideMap[] = {
            {L"strip", (int)PickerStyle::Strip},
            {L"fan", (int)PickerStyle::Fan},
            {L"slant", (int)PickerStyle::Slant},
            {L"cards", (int)PickerStyle::Cards},
            {L"coverflow", (int)PickerStyle::Coverflow},
            {L"deck", (int)PickerStyle::Deck},
            {L"flow", (int)PickerStyle::Flow},
            {L"liquid", (int)PickerStyle::Liquid},
            {L"orbit", (int)PickerStyle::Orbit},
            {L"hex", (int)PickerStyle::Hex},
            {L"hexagons", (int)PickerStyle::Hex},
            {L"spiral", (int)PickerStyle::Spiral},
            {L"fisheye", (int)PickerStyle::Fisheye},
            {L"tunnel", (int)PickerStyle::Tunnel},
            {L"radial", (int)PickerStyle::Radial},
        };
        for (bool& h : g_styleHidden) {
            h = false;
        }
        const std::wstring styleList = GetSettingString(L"hideStyles");
        size_t spos = 0;
        while (spos <= styleList.size()) {
            size_t send = styleList.find_first_of(L",; \t", spos);
            if (send == std::wstring::npos) {
                send = styleList.size();
            }
            std::wstring word = styleList.substr(spos, send - spos);
            spos = send + 1;
            for (auto& ch : word) {
                ch = (wchar_t)towlower(ch);
            }
            for (const auto& e : kStyleHideMap) {
                if (word == e.key) {
                    g_styleHidden[e.id] = true;
                }
            }
        }
    }
    g_whipLight = GetSettingString(L"whipBackdrop") == L"beige" ? 1 : 0;
    g_whipSpin = std::clamp(
        (_wtoi(GetSettingString(L"whipSpin").c_str()) + 90) / 180, 1, 8);
    g_inkLine = std::clamp(Wh_GetIntSetting(L"inkLineWidth"), 10, 300);
    g_inkGlow = std::clamp(Wh_GetIntSetting(L"inkGlow"), 0, 300);
    g_inkRibbon = std::clamp(Wh_GetIntSetting(L"inkRibbonWidth"), 20, 300);
    const std::wstring m = GetSettingString(L"monitors");
    g_cfg.monitors = m == L"primary" ? 1 : m == L"all" ? 2 : 0;
    g_cfg.ambient = Wh_GetIntSetting(L"ambient") != 0;
    g_cfg.showHints = Wh_GetIntSetting(L"showHints") != 0;
    g_cfg.colorBar = Wh_GetIntSetting(L"colorBar") != 0;
    {
        const std::wstring sb = GetSettingString(L"sortBy");
        g_cfg.sortBy = sb == L"modified"  ? 1
                       : sb == L"created" ? 2
                       : sb == L"size"    ? 3
                       : sb == L"type"    ? 4
                       : sb == L"random"  ? 5
                                          : 0;
        g_cfg.sortDesc = GetSettingString(L"sortOrder") == L"desc";
    }
    g_cfg.hotkeys[ActionPicker] = GetSettingString(L"hotkeyPicker");
    g_cfg.hotkeys[ActionNext] = GetSettingString(L"hotkeyNext");
    g_cfg.hotkeys[ActionPrev] = GetSettingString(L"hotkeyPrev");
    g_cfg.hotkeys[ActionRandom] = GetSettingString(L"hotkeyRandom");
    g_cfg.weExe = GetSettingString(L"weExe");
    g_cfg.weFolder = GetSettingString(L"weFolder");
    g_cfg.weDefaults = Wh_GetIntSetting(L"weIncludeDefaults") != 0;
    g_cfg.weTypeBadge = Wh_GetIntSetting(L"weTypeBadge") != 0;
    {
        const std::wstring sb = GetSettingString(L"weSortBy");
        g_cfg.weSortBy = sb == L"modified"  ? 1
                         : sb == L"created" ? 2
                         : sb == L"id"      ? 3
                         : sb == L"random"  ? 4
                                            : 0;
        g_cfg.weSortDesc = GetSettingString(L"weSortOrder") == L"desc";
    }
    g_cfg.weLive = Wh_GetIntSetting(L"weLive") != 0;
    g_cfg.weLiveSettleMs =
        std::clamp(Wh_GetIntSetting(L"weLiveSettleMs"), 0, 5000);
    g_cfg.weLiveMaxMs =
        std::clamp(Wh_GetIntSetting(L"weLiveMaxMs"), 500, 30000);
    g_cfg.radLive = Wh_GetIntSetting(L"radLive") != 0;
    g_cfg.radLiveFps = std::clamp(Wh_GetIntSetting(L"radLiveFps"), 10, 60);
    g_cfg.radCustomFirst = GetSettingString(L"radLivePriority") != L"live";
    g_cfg.radHiQ = Wh_GetIntSetting(L"radHiQ") != 0;
    g_cfg.favAll = Wh_GetIntSetting(L"favAllSources") != 0;
    g_cfg.autoMinutes = std::clamp(Wh_GetIntSetting(L"autoMinutes"), 0, 1440);
    g_cfg.autoRandom = GetSettingString(L"autoOrder") == L"random";
    g_cfg.autoFolderOnly = GetSettingString(L"autoSource") != L"current";
    // Flash fix: how long the finished picture covers the desktop.
    g_holdMs = std::clamp(Wh_GetIntSetting(L"holdMs"), 200, 10000);
    g_holdPerMB = std::clamp(Wh_GetIntSetting(L"holdPerMB"), 0, 1000);
    g_holdMaxMs = std::clamp(Wh_GetIntSetting(L"holdMaxMs"), 200, 15000);
    g_holdAdaptive = std::clamp(Wh_GetIntSetting(L"holdAdaptive"), 0, 1000);
    g_vwEnabled = Wh_GetIntSetting(L"videoEnabled") != 0;
    {
        const std::wstring fit = GetSettingString(L"videoFit");
        g_vwFit = fit == L"fill" ? 0 : fit == L"fit" ? 2 : 1;
        int fps = _wtoi(GetSettingString(L"videoFps").c_str());
        g_vwFps = fps > 0 ? std::clamp(fps, 5, 120) : 60;
        g_vwBatteryPause = GetSettingString(L"videoBattery") != L"normal";
        const std::wstring pauseMode = GetSettingString(L"videoPause");
        g_vwPauseMode = pauseMode == L"never"        ? 0
                        : pauseMode == L"fullscreen" ? 2
                        : pauseMode == L"focused"    ? 3
                                                     : 1;
        g_vwFreeAfter = std::clamp(Wh_GetIntSetting(L"videoFreeAfter"), 0, 3600);
    }
    g_vwMuted = Wh_GetIntSetting(L"videoMuted") != 0;
    {
        const std::wstring badge = GetSettingString(L"videoBadge");
        g_vwBadge = badge == L"corner" ? 1 : badge == L"none" ? 2 : 0;
    }
    g_vwVolume = std::clamp(Wh_GetIntSetting(L"videoVolume"), 0, 100);
    {
        WhConfig& w = g_cfg.wh;
        auto trim = [](std::wstring s) {
            while (!s.empty() && iswspace(s.front())) s.erase(0, 1);
            while (!s.empty() && iswspace(s.back())) s.pop_back();
            return s;
        };
        w.key = trim(GetSettingString(L"whApiKey"));
        w.cats = std::wstring(Wh_GetIntSetting(L"whCatGeneral") ? L"1" : L"0") +
                 (Wh_GetIntSetting(L"whCatAnime") ? L"1" : L"0") +
                 (Wh_GetIntSetting(L"whCatPeople") ? L"1" : L"0");
        if (w.cats == L"000") w.cats = L"111";
        w.purity =
            std::wstring(Wh_GetIntSetting(L"whPuritySfw") ? L"1" : L"0") +
            (Wh_GetIntSetting(L"whPuritySketchy") ? L"1" : L"0") +
            (Wh_GetIntSetting(L"whPurityNsfw") ? L"1" : L"0");
        if (w.purity == L"000") w.purity = L"100";
        w.sorting = trim(GetSettingString(L"whSorting"));
        w.topRange = trim(GetSettingString(L"whTopRange"));
        w.order = trim(GetSettingString(L"whOrder"));
        w.query = trim(GetSettingString(L"whQuery"));
        g_whSettingsQuery = w.query;
        g_whSettingsSorting = w.sorting;
        g_whSettingsOrder = w.order;
        g_whHaveSaved = false;
        g_whSearchActive = false;
        g_whSearchPending = false;
        g_whTyped.clear();
        w.atLeast = trim(GetSettingString(L"whAtLeast"));
        if (w.atLeast.empty() && Wh_GetIntSetting(L"whMatchScreen")) {
            MONITORINFO mi{sizeof(mi)};
            if (GetMonitorInfo(
                    MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi)) {
                w.atLeast =
                    std::to_wstring(mi.rcMonitor.right - mi.rcMonitor.left) +
                    L"x" +
                    std::to_wstring(mi.rcMonitor.bottom - mi.rcMonitor.top);
            }
        }
        w.resolutions = trim(GetSettingString(L"whResolutions"));
        w.ratios = trim(GetSettingString(L"whRatios"));
        w.colors = trim(GetSettingString(L"whColors"));
        w.colors.erase(std::remove(w.colors.begin(), w.colors.end(), L'#'),
                       w.colors.end());
        w.folder = trim(GetSettingString(L"whFolder"));
        w.thumbs = GetSettingString(L"whThumbs") == L"original" ? L"original"
                                                                : L"large";
        w.pages = std::clamp(Wh_GetIntSetting(L"whPages"), 1, 10);
        w.cacheDays = std::clamp(Wh_GetIntSetting(L"whCacheDays"), 0, 365);
    }
}

// ---------------------------------------------------------------------------
// The pictures in a folder, sorted as Explorer sorts them
// ---------------------------------------------------------------------------

struct WpSortInfo {
    std::wstring path;
    std::wstring ext;
    FILETIME modified{};
    FILETIME created{};
    unsigned long long size = 0;
};

std::vector<std::wstring> ListWallpapersUncached(const std::wstring& folder);

// ---- Favorites: a star on a wallpaper, remembered by its path (main thread only) ----
bool g_favOnly = false;
std::unordered_map<std::wstring, bool> g_favCache;

std::wstring FavKey(const std::wstring& path) {
    unsigned long long h = 1469598103934665603ull;
    for (wchar_t ch : path) {
        h ^= (unsigned long long)towlower(ch);
        h *= 1099511628211ull;
    }
    static const wchar_t* hex = L"0123456789abcdef";
    std::wstring key = L"fav_";
    for (int shift = 60; shift >= 0; shift -= 4) {
        key += hex[(h >> shift) & 15];
    }
    return key;
}

bool IsFavorite(const std::wstring& path) {
    if (path.empty()) {
        return false;
    }
    auto it = g_favCache.find(path);
    if (it == g_favCache.end()) {
        const std::wstring key = UserValueName(FavKey(path).c_str());
        it = g_favCache.emplace(path, Wh_GetIntValue(key.c_str(), 0) != 0).first;
    }
    return it->second;
}

void SetFavorite(const std::wstring& path, bool on) {
    if (path.empty()) {
        return;
    }
    if (on) {
        UserSetInt(FavKey(path).c_str(), 1);
    } else {
        UserDeleteValue(FavKey(path).c_str());
    }
    g_favCache[path] = on;
}

// (main thread only) The last list, reused while the folder is unchanged (its
// last-write time moves when pictures are added, removed or renamed).
std::wstring g_listFolder;
FILETIME g_listStamp{};
std::vector<std::wstring> g_listCache;
bool g_listValid = false;

std::vector<std::wstring> ListWallpapersAll(const std::wstring& folder) {
    WIN32_FILE_ATTRIBUTE_DATA attr{};
    const bool known =
        !folder.empty() &&
        GetFileAttributesEx(folder.c_str(), GetFileExInfoStandard, &attr);
    if (known && g_listValid &&
        _wcsicmp(g_listFolder.c_str(), folder.c_str()) == 0 &&
        CompareFileTime(&g_listStamp, &attr.ftLastWriteTime) == 0) {
        return g_listCache;
    }
    std::vector<std::wstring> paths = ListWallpapersUncached(folder);
    g_listValid = known;
    if (known) {
        g_listFolder = folder;
        g_listStamp = attr.ftLastWriteTime;
        g_listCache = paths;
    }
    return paths;
}

// The list the picker and next / previous / random use. With "favorites only"
// on it is just the starred ones (never empty: with no favorites it shows all).
std::vector<std::wstring> ListWallpapers(const std::wstring& folder) {
    std::vector<std::wstring> all = ListWallpapersAll(folder);
    if (!g_favOnly) {
        return all;
    }
    std::vector<std::wstring> favs;
    for (const auto& p : all) {
        if (IsFavorite(p)) {
            favs.push_back(p);
        }
    }
    return favs.empty() ? all : favs;
}

std::vector<std::wstring> ListWallpapersUncached(const std::wstring& folder) {
    std::vector<std::wstring> paths;
    std::vector<WpSortInfo> infos;
    if (folder.empty()) {
        return paths;
    }
    const std::wstring base =
        folder.back() == L'\\' ? folder : folder + L"\\";
    WIN32_FIND_DATA data;
    HANDLE find = FindFirstFileEx((base + L"*").c_str(), FindExInfoBasic,
                                  &data, FindExSearchNameMatch, nullptr,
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
        // Videos only when the feature is on. A folder without videos is
        // listed exactly as before.
        if (!match && g_vwEnabled) {
            for (PCWSTR type : kVideoTypes) {
                if (_wcsicmp(extension, type) == 0) {
                    match = true;
                    break;
                }
            }
        }
        if (match) {
            WpSortInfo info;
            info.path = base + data.cFileName;
            info.ext = extension ? extension : L"";
            info.modified = data.ftLastWriteTime;
            info.created = data.ftCreationTime;
            info.size = ((unsigned long long)data.nFileSizeHigh << 32) |
                        data.nFileSizeLow;
            infos.push_back(std::move(info));
        }
    } while (infos.size() < kWallpaperMax && FindNextFile(find, &data));
    FindClose(find);

    if (g_cfg.sortBy == 5) {
        static std::mt19937 shuffleRng{std::random_device{}()};
        std::shuffle(infos.begin(), infos.end(), shuffleRng);
    } else {
        const int by = g_cfg.sortBy;
        const bool desc = g_cfg.sortDesc;
        std::sort(infos.begin(), infos.end(),
                  [by, desc](const WpSortInfo& a, const WpSortInfo& b) {
                      int r = 0;
                      switch (by) {
                          case 1:
                              r = CompareFileTime(&a.modified, &b.modified);
                              break;
                          case 2:
                              r = CompareFileTime(&a.created, &b.created);
                              break;
                          case 3:
                              r = a.size < b.size ? -1 : a.size > b.size ? 1 : 0;
                              break;
                          case 4:
                              r = _wcsicmp(a.ext.c_str(), b.ext.c_str());
                              break;
                      }
                      if (r == 0) {  // ties (and "Name") use natural order
                          r = StrCmpLogicalW(a.path.c_str(), b.path.c_str());
                      }
                      return desc ? r > 0 : r < 0;
                  });
    }
    paths.reserve(infos.size());
    for (WpSortInfo& info : infos) {
        paths.push_back(std::move(info.path));
    }
    return paths;
}

// ---------------------------------------------------------------------------
// Wallpaper Engine: finding it, scanning its wallpapers, driving its CLI
// ---------------------------------------------------------------------------

struct WeItem {
    std::wstring title;    // shown in the picker
    std::wstring preview;  // preview image (the picker + transition image)
    std::wstring json;     // full path of project.json
    FILETIME modified{};   // folder last-write time (sorting)
    FILETIME created{};    // folder creation time (sorting)
    unsigned long long id = 0;  // Workshop ID = folder name (sorting)
    std::wstring type;     // scene / video / web / application (lowercase)
    std::wstring tags;     // all tags, lowercase, separated by spaces
};

bool g_weMode = false;  // (main thread only) last mode used; saved as pickedWeMode
std::wstring g_lastWeJson;  // (main thread only)
bool g_weSwitchPending = false;  // (main thread only) W pressed while scanning
double g_weScanStart = 0;        // (main thread only) when the last scan started
bool g_weRescan = false;         // (main thread only) settings changed mid-scan
SRWLOCK g_weLock = SRWLOCK_INIT;
std::vector<WeItem> g_weList;  // guarded by g_weLock
bool g_weReady = false;        // guarded by g_weLock
std::atomic<bool> g_weScanning{false};
std::atomic<ULONGLONG> g_weStamp{0};
std::atomic<ULONGLONG> g_weFp{0};  // fingerprint of the WE folders at the last scan (0 = never scanned)

std::wstring WeReadFile(const std::wstring& path, DWORD maxBytes) {
    std::wstring out;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return out;
    }
    LARGE_INTEGER size{};
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0) {
        const DWORD want = (DWORD)std::min<LONGLONG>(size.QuadPart, maxBytes);
        std::string bytes(want, '\0');
        DWORD got = 0;
        if (ReadFile(file, &bytes[0], want, &got, nullptr) && got > 0) {
            bytes.resize(got);
            const int len = MultiByteToWideChar(CP_UTF8, 0, bytes.data(),
                                                (int)bytes.size(), nullptr, 0);
            if (len > 0) {
                out.resize(len);
                MultiByteToWideChar(CP_UTF8, 0, bytes.data(), (int)bytes.size(),
                                    &out[0], len);
                if (!out.empty() && out[0] == 0xFEFF) {
                    out.erase(0, 1);
                }
            }
        }
    }
    CloseHandle(file);
    return out;
}

// The string value of the first "key": "value" in a JSON text (a small,
// safe helper, not a full parser).
std::wstring WeJsonString(const std::wstring& t, PCWSTR key) {
    const std::wstring pat = std::wstring(L"\"") + key + L"\"";
    size_t pos = 0;
    while ((pos = t.find(pat, pos)) != std::wstring::npos) {
        size_t p = pos + pat.size();
        while (p < t.size() && iswspace(t[p])) p++;
        if (p < t.size() && t[p] == L':') {
            p++;
            while (p < t.size() && iswspace(t[p])) p++;
            if (p < t.size() && t[p] == L'"') {
                std::wstring v;
                for (p++; p < t.size() && t[p] != L'"'; p++) {
                    if (t[p] != L'\\' || p + 1 >= t.size()) {
                        v += t[p];
                        continue;
                    }
                    const wchar_t e = t[++p];
                    switch (e) {
                        case L'n': v += L' '; break;
                        case L't': v += L' '; break;
                        case L'r': case L'b': case L'f': break;
                        case L'u':
                            if (p + 4 < t.size()) {
                                v += (wchar_t)wcstol(t.substr(p + 1, 4).c_str(),
                                                     nullptr, 16);
                                p += 4;
                            }
                            break;
                        default: v += e; break;  // \" \\ \/
                    }
                }
                return v;
            }
        }
        pos += pat.size();
    }
    return L"";
}

// The wallpaper's type. "type" also appears inside the user properties
// ("bool", "slider"...), so only one of the four known values counts.
std::wstring WeProjectType(const std::wstring& t) {
    const std::wstring pat = L"\"type\"";
    size_t pos = 0;
    while ((pos = t.find(pat, pos)) != std::wstring::npos) {
        size_t p = pos + pat.size();
        pos = p;
        while (p < t.size() && iswspace(t[p])) p++;
        if (p >= t.size() || t[p] != L':') continue;
        p++;
        while (p < t.size() && iswspace(t[p])) p++;
        if (p >= t.size() || t[p] != L'"') continue;
        const size_t end = t.find(L'"', p + 1);
        if (end == std::wstring::npos) break;
        std::wstring v = t.substr(p + 1, end - p - 1);
        for (auto& ch : v) ch = (wchar_t)towlower(ch);
        if (v == L"scene" || v == L"video" || v == L"web" ||
            v == L"application") {
            return v;
        }
    }
    return L"";
}

// "tags": ["Anime", "Nature"]  ->  "anime nature"
std::wstring WeProjectTags(const std::wstring& t) {
    const size_t key = t.find(L"\"tags\"");
    if (key == std::wstring::npos) return L"";
    size_t p = key + 6;
    while (p < t.size() && (iswspace(t[p]) || t[p] == L':')) p++;
    if (p >= t.size() || t[p] != L'[') return L"";
    std::wstring out;
    for (p++; p < t.size() && t[p] != L']'; p++) {
        if (t[p] != L'"') continue;
        std::wstring tag;
        for (p++; p < t.size() && t[p] != L'"'; p++) {
            if (t[p] == L'\\' && p + 1 < t.size()) p++;
            tag += (wchar_t)towlower(t[p]);
        }
        if (!tag.empty()) {
            if (!out.empty()) out += L' ';
            out += tag;
        }
    }
    return out;
}

std::vector<std::wstring> WeSteamLibraries() {
    std::vector<std::wstring> libs;
    auto add = [&](std::wstring p) {
        for (auto& ch : p) {
            if (ch == L'/') ch = L'\\';
        }
        while (!p.empty() && p.back() == L'\\') p.pop_back();
        if (p.empty()) return;
        for (const auto& l : libs) {
            if (_wcsicmp(l.c_str(), p.c_str()) == 0) return;
        }
        libs.push_back(p);
    };
    wchar_t buf[MAX_PATH];
    DWORD sz = sizeof(buf);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath",
                     RRF_RT_REG_SZ, nullptr, buf, &sz) == ERROR_SUCCESS) {
        add(buf);
    }
    sz = sizeof(buf);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Valve\\Steam",
                     L"InstallPath", RRF_RT_REG_SZ, nullptr, buf,
                     &sz) == ERROR_SUCCESS) {
        add(buf);
    }
    wchar_t pf[MAX_PATH];
    if (GetEnvironmentVariableW(L"ProgramFiles(x86)", pf, MAX_PATH)) {
        add(std::wstring(pf) + L"\\Steam");
    }
    add(L"C:\\Program Files (x86)\\Steam");
    add(L"C:\\Program Files\\Steam");
    // Other library folders from libraryfolders.vdf.
    const size_t roots = libs.size();
    for (size_t i = 0; i < roots; i++) {
        const std::wstring vdf =
            WeReadFile(libs[i] + L"\\steamapps\\libraryfolders.vdf", 1 << 20);
        size_t pos = 0;
        while ((pos = vdf.find(L"\"path\"", pos)) != std::wstring::npos) {
            const size_t q1 = vdf.find(L'"', pos + 6);
            const size_t q2 = q1 == std::wstring::npos
                                  ? q1
                                  : vdf.find(L'"', q1 + 1);
            if (q2 == std::wstring::npos) break;
            std::wstring value = vdf.substr(q1 + 1, q2 - q1 - 1);
            size_t d;
            while ((d = value.find(L"\\\\")) != std::wstring::npos) {
                value.erase(d, 1);
            }
            add(value);
            pos = q2 + 1;
        }
    }
    return libs;
}

std::wstring WeFindExe(const std::wstring& setting) {
    if (!setting.empty() && PathFileExists(setting.c_str())) {
        return setting;
    }
    for (const auto& lib : WeSteamLibraries()) {
        for (PCWSTR name : {L"wallpaper64.exe", L"wallpaper32.exe"}) {
            const std::wstring p =
                lib + L"\\steamapps\\common\\wallpaper_engine\\" + name;
            if (PathFileExists(p.c_str())) {
                return p;
            }
        }
    }
    return L"";
}

bool WeProcessRunning() {
    bool found = false;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        return false;
    }
    PROCESSENTRY32W pe{sizeof(pe)};
    for (BOOL ok = Process32FirstW(snap, &pe); ok && !found;
         ok = Process32NextW(snap, &pe)) {
        found = _wcsicmp(pe.szExeFile, L"wallpaper64.exe") == 0 ||
                _wcsicmp(pe.szExeFile, L"wallpaper32.exe") == 0;
    }
    CloseHandle(snap);
    return found;
}

// True when a live wallpaper (Wallpaper Engine or the video player) is on screen.
bool WeIsRunning() {
    return VwIsActive() || WeProcessRunning();
}

// WE saves changed properties in config.json ("wproperties") under the path it
// opened: normally the main file, or project.json if this mod set it. Returns
// the one that has saved settings.
static std::wstring WeResolveOpenFileImpl(const std::wstring& exe,
                                          const std::wstring& projectJson) {
    const size_t slash = projectJson.find_last_of(L'\\');
    if (slash == std::wstring::npos) {
        return projectJson;
    }
    const std::wstring dir = projectJson.substr(0, slash + 1);
    std::wstring file =
        WeJsonString(WeReadFile(projectJson, 1 << 20), L"file");
    std::replace(file.begin(), file.end(), L'/', L'\\');
    if (file.empty() || file.find(L"..") != std::wstring::npos ||
        file.find(L':') != std::wstring::npos) {
        return projectJson;  // e.g. a Workshop preset
    }
    std::vector<std::wstring> candidates;
    auto add = [&](const std::wstring& p) {
        if (PathFileExists(p.c_str())) {
            candidates.push_back(p);
        }
    };
    const size_t dot = file.find_last_of(L'.');
    if (dot != std::wstring::npos &&
        _wcsicmp(file.c_str() + dot, L".json") == 0) {
        add(dir + file.substr(0, dot) + L".pkg");  // packed scene
    }
    add(dir + file);
    if (candidates.empty()) {
        return projectJson;
    }
    candidates.push_back(projectJson);
    for (auto& c : candidates) {
        std::replace(c.begin(), c.end(), L'\\', L'/');
    }

    const std::wstring cfg = WeReadFile(
        exe.substr(0, exe.find_last_of(L'\\') + 1) + L"config.json", 32 << 20);
    auto next = [&](size_t p) {
        while (p < cfg.size() && iswspace(cfg[p])) p++;
        return p;
    };
    std::vector<std::wstring> saved(candidates.size());  // spelled as WE did
    int depth = 0, props = -1;  // props: depth of the paths in "wproperties"
    for (size_t i = 0; i < cfg.size(); i++) {
        if (cfg[i] == L'{') {
            depth++;
            continue;
        }
        if (cfg[i] == L'}') {
            if (--depth < props) props = -1;
            continue;
        }
        if (cfg[i] != L'"') continue;
        std::wstring text;
        for (i++; i < cfg.size() && cfg[i] != L'"'; i++) {
            if (cfg[i] == L'\\' && i + 1 < cfg.size()) i++;
            text += cfg[i];
        }
        size_t p = next(i + 1);
        if (p >= cfg.size() || cfg[p] != L':') continue;  // a value, not a key
        p = next(p + 1);
        if (p >= cfg.size() || cfg[p] != L'{') continue;
        if (text == L"wproperties") {
            props = depth + 1;
            continue;
        }
        const size_t inside = next(p + 1);
        if (depth != props || inside >= cfg.size() || cfg[inside] == L'}') {
            continue;
        }
        std::wstring path = text;
        std::replace(path.begin(), path.end(), L'\\', L'/');
        for (size_t c = 0; c < candidates.size(); c++) {
            if (_wcsicmp(path.c_str(), candidates[c].c_str()) == 0) {
                saved[c] = text;
            }
        }
    }
    for (const auto& key : saved) {
        if (!key.empty()) return key;
    }
    return projectJson;  // nothing saved: open it the way the old mod did
}

// Never lets a failure here take down the transition thread.
std::wstring WeResolveOpenFile(const std::wstring& exe,
                               const std::wstring& projectJson) {
    try {
        return WeResolveOpenFileImpl(exe, projectJson);
    } catch (...) {
        return projectJson;
    }
}

// wallpaper64.exe -control <control> [-file "<file>"] -monitor <n>, hidden,
// not waited for. Called from transition threads, never the UI thread.
void WeLaunch(const std::wstring& exeSetting,
              PCWSTR control,
              PCWSTR file,
              int monitor) {
    const bool opening = _wcsicmp(control, L"openWallpaper") == 0;
    // Videos are played by the built-in video player, not Wallpaper Engine.
    if (opening && file && *file && VwIsVideoFile(file)) {
        if (WeProcessRunning()) {
            WeLaunch(exeSetting, L"closeWallpaper", nullptr, monitor);
        }
        VwStart(file, monitor);
        return;
    }
    if (VwIsActive()) {
        VwStop(monitor);  // a still image / Wallpaper Engine takes this monitor over
    }
    if (!opening && !WeProcessRunning()) {
        return;  // nothing of Wallpaper Engine to close
    }
    const std::wstring exe = WeFindExe(exeSetting);
    if (exe.empty()) {
        Wh_Log(L"Wallpaper Engine executable not found");
        return;
    }
    std::wstring cmd = L"\"" + exe + L"\" -control " + control;
    if (file && *file) {
        std::wstring f = file;
        if (opening) {
            f = WeResolveOpenFile(exe, f);
            // WE keys saved wallpaper properties by a forward-slash path.
            for (auto& ch : f) {
                if (ch == L'\\') ch = L'/';
            }
        }
        cmd += L" -file \"" + f + L"\"";
    }
    cmd += L" -monitor " + std::to_wstring(monitor);
    std::wstring dir = exe;
    const size_t slash = dir.find_last_of(L'\\');
    if (slash != std::wstring::npos) dir.resize(slash);
    std::vector<wchar_t> buf(cmd.begin(), cmd.end());
    buf.push_back(0);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(exe.c_str(), buf.data(), nullptr, nullptr, FALSE,
                       CREATE_NO_WINDOW, nullptr, dir.c_str(), &si, &pi)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    } else {
        Wh_Log(L"Could not start Wallpaper Engine (%lu)", GetLastError());
    }
}

// The workshop ids Steam still lists as installed for Wallpaper Engine (an
// unsubscribed item can leave its folder behind). Returns false if the list
// couldn't be read (then nothing is filtered).
bool WeInstalledIds(const std::wstring& lib, std::vector<std::wstring>* ids) {
    const std::wstring acf = WeReadFile(
        lib + L"\\steamapps\\workshop\\appworkshop_431960.acf", 4 << 20);
    const size_t sec = acf.find(L"\"WorkshopItemsInstalled\"");
    if (sec == std::wstring::npos) return false;
    const size_t open = acf.find(L'{', sec);
    if (open == std::wstring::npos) return false;
    int depth = 1;
    size_t p = open + 1;
    while (p < acf.size() && depth > 0) {
        const wchar_t ch = acf[p];
        if (ch == L'{') {
            depth++;
        } else if (ch == L'}') {
            depth--;
        } else if (ch == L'"') {
            const size_t end = acf.find(L'"', p + 1);
            if (end == std::wstring::npos) break;
            if (depth == 1) {
                ids->push_back(acf.substr(p + 1, end - p - 1));
            }
            p = end;
        }
        p++;
    }
    return true;
}

// A plain dark picture for your own wallpapers that have no preview yet
// (made once, only if needed). C in the picker sets a real thumbnail.
std::wstring WeNoPreviewImage() {
    const std::wstring dir = ModCacheRoot();
    SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    const std::wstring path = dir + L"\\we_no_preview.bmp";
    if (PathFileExists(path.c_str())) return path;

    constexpr int W = 320, H = 180;
    std::vector<DWORD> px(W * H, 0x00202028);
    const DWORD bytes = (DWORD)(px.size() * sizeof(DWORD));
    BITMAPINFOHEADER ih{sizeof(ih), W, H, 1, 32, BI_RGB};
    BITMAPFILEHEADER fh{};
    fh.bfType = 0x4D42;
    fh.bfOffBits = sizeof(fh) + sizeof(ih);
    fh.bfSize = fh.bfOffBits + bytes;

    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return L"";
    DWORD written = 0;
    const bool ok = WriteFile(file, &fh, sizeof(fh), &written, nullptr) &&
                    WriteFile(file, &ih, sizeof(ih), &written, nullptr) &&
                    WriteFile(file, px.data(), bytes, &written, nullptr);
    CloseHandle(file);
    if (!ok) {
        DeleteFileW(path.c_str());
        return L"";
    }
    return path;
}

void WeScanRoot(const std::wstring& root,
                std::vector<WeItem>& out,
                std::vector<std::wstring>& seen,
                const std::vector<std::wstring>* only = nullptr,
                bool own = false) {
    if (root.empty()) return;
    WIN32_FIND_DATA data;
    HANDLE find = FindFirstFileEx((root + L"\\*").c_str(), FindExInfoBasic,
                                  &data, FindExSearchNameMatch, nullptr,
                                  FIND_FIRST_EX_LARGE_FETCH);
    if (find == INVALID_HANDLE_VALUE) return;
    do {
        if (g_unloading || out.size() >= kWallpaperMax) break;
        if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
            data.cFileName[0] == L'.') {
            continue;
        }
        if (only) {
            bool listed = false;
            for (const auto& id : *only) {
                if (_wcsicmp(id.c_str(), data.cFileName) == 0) {
                    listed = true;
                    break;
                }
            }
            if (!listed) continue;  // unsubscribed, folder left behind
        }
        const std::wstring dir = root + L"\\" + data.cFileName;
        const std::wstring json = dir + L"\\project.json";
        if (!PathFileExists(json.c_str())) continue;
        bool dup = false;
        for (const auto& s : seen) {
            if (_wcsicmp(s.c_str(), json.c_str()) == 0) dup = true;
        }
        if (dup) continue;
        const std::wstring text = WeReadFile(json, 1 << 20);
        // Editor assets are building blocks, not wallpapers.
        if (_wcsicmp(WeJsonString(text, L"category").c_str(), L"asset") == 0) {
            continue;
        }
        std::wstring title = WeJsonString(text, L"title");
        std::wstring preview = WeJsonString(text, L"preview");
        std::wstring previewPath;
        if (!preview.empty()) {
            for (auto& ch : preview) {
                if (ch == L'/') ch = L'\\';
            }
            if (preview.find(L"..") == std::wstring::npos &&
                preview.find(L':') == std::wstring::npos) {
                const std::wstring p = dir + L"\\" + preview;
                if (PathFileExists(p.c_str())) previewPath = p;
            }
        }
        if (previewPath.empty()) {
            for (PCWSTR n : {L"preview.jpg", L"preview.png", L"preview.gif",
                             L"preview.jpeg", L"preview.webp", L"preview.bmp"}) {
                const std::wstring p = dir + L"\\" + n;
                if (PathFileExists(p.c_str())) {
                    previewPath = p;
                    break;
                }
            }
        }
        if (previewPath.empty() && own) previewPath = WeNoPreviewImage();
        if (previewPath.empty()) continue;  // nothing to show
        if (title.empty()) title = data.cFileName;
        seen.push_back(json);
        WeItem item{title, previewPath, json};
        item.modified = data.ftLastWriteTime;
        item.created = data.ftCreationTime;
        item.id = _wcstoui64(data.cFileName, nullptr, 10);  // 0 if not numeric
        item.type = WeProjectType(text);
        item.tags = WeProjectTags(text);
        out.push_back(std::move(item));
    } while (FindNextFile(find, &data));
    FindClose(find);
}

std::vector<WeItem> WeScan(const std::wstring& exeSetting,
                           const std::wstring& folderSetting,
                           bool includeDefaults,
                           int sortBy = 0,
                           bool sortDesc = false) {
    std::vector<WeItem> out;
    std::vector<std::wstring> seen;
    std::wstring dir = WeFindExe(exeSetting);
    const size_t slash = dir.find_last_of(L'\\');
    const bool haveDir = slash != std::wstring::npos;
    if (haveDir) {
        dir.resize(slash);
        // First, so the list limit can never cut off your own wallpapers.
        WeScanRoot(dir + L"\\projects\\myprojects", out, seen, nullptr, true);
    }
    if (!folderSetting.empty()) {
        WeScanRoot(folderSetting, out, seen);
    } else {
        for (const auto& lib : WeSteamLibraries()) {
            std::vector<std::wstring> ids;
            const bool known = WeInstalledIds(lib, &ids);
            WeScanRoot(lib + L"\\steamapps\\workshop\\content\\431960", out,
                       seen, known ? &ids : nullptr);
        }
    }
    if (haveDir && includeDefaults) {
        WeScanRoot(dir + L"\\projects\\defaultprojects", out, seen);
    }
    if (sortBy == 4) {
        std::mt19937 rng{std::random_device{}()};
        std::shuffle(out.begin(), out.end(), rng);
    } else {
        std::sort(out.begin(), out.end(),
                  [sortBy, sortDesc](const WeItem& a, const WeItem& b) {
                      int r = 0;
                      switch (sortBy) {
                          case 1:
                              r = CompareFileTime(&a.modified, &b.modified);
                              break;
                          case 2:
                              r = CompareFileTime(&a.created, &b.created);
                              break;
                          case 3:
                              r = a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
                              break;
                      }
                      if (r == 0) {  // ties (and "Name") use natural title order
                          r = StrCmpLogicalW(a.title.c_str(), b.title.c_str());
                      }
                      return sortDesc ? r > 0 : r < 0;
                  });
    }
    return out;
}

// A tiny fingerprint of what the Wallpaper Engine list is built from: the
// last-write times of the workshop folders, Steam's "installed items" file and
// WE's own project folders. Subscribing / unsubscribing changes them. It is
// only a few file-attribute reads, done when the picker opens.
ULONGLONG WeFingerprint(const std::wstring& exeSetting,
                        const std::wstring& folderSetting,
                        bool includeDefaults) {
    ULONGLONG h = 1469598103934665603ull;
    auto add = [&](const std::wstring& p) {
        WIN32_FILE_ATTRIBUTE_DATA a{};
        ULONGLONG v = 0;
        if (GetFileAttributesEx(p.c_str(), GetFileExInfoStandard, &a)) {
            v = (((ULONGLONG)a.ftLastWriteTime.dwHighDateTime << 32) |
                 a.ftLastWriteTime.dwLowDateTime) ^
                0x9E3779B97F4A7C15ull;
        }
        h = (h ^ v) * 1099511628211ull;
    };
    if (!folderSetting.empty()) {
        add(folderSetting);
    } else {
        for (const auto& lib : WeSteamLibraries()) {
            add(lib + L"\\steamapps\\workshop\\content\\431960");
            add(lib + L"\\steamapps\\workshop\\appworkshop_431960.acf");
        }
    }
    std::wstring dir = WeFindExe(exeSetting);
    const size_t slash = dir.find_last_of(L'\\');
    if (slash != std::wstring::npos) {
        dir.resize(slash);
        if (includeDefaults) {
            add(dir + L"\\projects\\defaultprojects");
        }
        add(dir + L"\\projects\\myprojects");
    }
    return h ? h : 1;
}

struct WeScanJob {
    std::wstring exe, folder;
    bool defaults = false;
    int sortBy = 0;
    bool sortDesc = false;
};

DWORD WINAPI WeScanThread(LPVOID parameter) {
    std::unique_ptr<WeScanJob> job((WeScanJob*)parameter);
    const ULONGLONG fp = WeFingerprint(job->exe, job->folder, job->defaults);
    std::vector<WeItem> items = WeScan(job->exe, job->folder, job->defaults,
                                       job->sortBy, job->sortDesc);
    if (!g_unloading) {
        const int count = (int)items.size();
        AcquireSRWLockExclusive(&g_weLock);
        g_weList = std::move(items);
        g_weReady = true;
        ReleaseSRWLockExclusive(&g_weLock);
        g_weStamp = GetTickCount64();
        g_weFp = fp;
        Wh_Log(L"Wallpaper Engine: %d wallpapers found", count);
    }
    g_weScanning = false;
    if (!g_unloading && g_hwnd) {
        PostMessage(g_hwnd, WM_APP_WESCAN, 0, 0);
    }
    g_threads--;
    return 0;
}

// Main thread only. Does nothing while a scan is already running.
void WeStartScan() {
    if (g_unloading || g_weScanning.exchange(true)) {
        return;
    }
    g_weScanStart = NowSeconds();
    g_threads++;
    auto* job = new WeScanJob{g_cfg.weExe, g_cfg.weFolder, g_cfg.weDefaults,
                              g_cfg.weSortBy, g_cfg.weSortDesc};
    HANDLE thread = CreateThread(nullptr, 0, WeScanThread, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        g_weScanning = false;
        delete job;
    }
}

// Main thread. If the Wallpaper Engine folders changed since the last scan
// (subscribed / unsubscribed something), rescans right now, so the list is
// correct before it is used. Costs a few file-attribute reads otherwise.
void WeRefreshIfStale() {
    if (g_unloading || g_weScanning || g_weFp == 0) {
        return;  // (never scanned yet, or a scan is running: it will fix it)
    }
    const ULONGLONG fp =
        WeFingerprint(g_cfg.weExe, g_cfg.weFolder, g_cfg.weDefaults);
    if (fp == g_weFp) {
        return;
    }
    std::vector<WeItem> items =
        WeScan(g_cfg.weExe, g_cfg.weFolder, g_cfg.weDefaults, g_cfg.weSortBy,
               g_cfg.weSortDesc);
    AcquireSRWLockExclusive(&g_weLock);
    g_weList = std::move(items);
    g_weReady = true;
    ReleaseSRWLockExclusive(&g_weLock);
    g_weFp = fp;
    g_weStamp = GetTickCount64();
    Wh_Log(L"Wallpaper Engine folders changed: list refreshed");
}

// Custom thumbnails for Wallpaper Engine wallpapers (chosen with C in the
// picker), stored per project.json path. Cached in memory (main thread only),
// so the stored values are read once per wallpaper.
std::unordered_map<std::wstring, std::wstring> g_weThumbCache;

std::wstring WeThumbKey(const std::wstring& json) {
    unsigned long long h = 1469598103934665603ull;
    for (wchar_t ch : json) {
        h ^= (unsigned long long)towlower(ch);
        h *= 1099511628211ull;
    }
    static const wchar_t* hex = L"0123456789abcdef";
    std::wstring key = L"wethumb_";
    for (int shift = 60; shift >= 0; shift -= 4) {
        key += hex[(h >> shift) & 15];
    }
    return key;
}

// The custom thumbnail of a WE wallpaper, or empty (none, or the file is gone).
std::wstring WeCustomThumb(const std::wstring& json) {
    auto it = g_weThumbCache.find(json);
    if (it == g_weThumbCache.end()) {
        it = g_weThumbCache
                 .emplace(json, GetStoredString(WeThumbKey(json).c_str()))
                 .first;
    }
    if (!it->second.empty() && !PathFileExists(it->second.c_str())) {
        return L"";
    }
    return it->second;
}

// false = not scanned yet. Wallpapers whose files are gone (unsubscribed) are
// left out, so there are no black cards. A custom thumbnail replaces the
// Steam preview (in the picker and in the transition).
bool WeSnapshot(std::vector<WeItem>* out) {
    AcquireSRWLockShared(&g_weLock);
    const bool ready = g_weReady;
    if (ready) *out = g_weList;
    ReleaseSRWLockShared(&g_weLock);
    if (ready) {
        out->erase(std::remove_if(out->begin(), out->end(),
                                  [](const WeItem& it) {
                                      return !PathFileExists(it.json.c_str()) ||
                                             !PathFileExists(it.preview.c_str());
                                  }),
                   out->end());
        for (WeItem& it : *out) {
            const std::wstring custom = WeCustomThumb(it.json);
            if (!custom.empty()) {
                it.preview = custom;
            }
        }
    }
    return ready;
}

// Type filter of Wallpaper Engine mode (Y in the picker). 0 = all. (main thread only)
int g_weTypeFilter = 0;
constexpr int kWeTypeCount = 5;
constexpr PCWSTR kWeTypeKeys[kWeTypeCount] = {L"", L"scene", L"video", L"web",
                                              L"application"};
constexpr PCWSTR kWeTypeNames[kWeTypeCount] = {L"All", L"Scene", L"Video",
                                               L"Web", L"Application"};

// Keeps only the wallpapers of the chosen type. If none is left (the type
// is gone), the filter goes back to "All".
void WeApplyTypeFilter(std::vector<WeItem>* list) {
    if (g_weTypeFilter <= 0 || g_weTypeFilter >= kWeTypeCount) {
        return;
    }
    std::vector<WeItem> kept;
    for (const WeItem& it : *list) {
        if (it.type == kWeTypeKeys[g_weTypeFilter]) {
            kept.push_back(it);
        }
    }
    if (kept.empty()) {
        g_weTypeFilter = 0;
        UserSetInt(L"weTypeFilter", 0);
        return;
    }
    *list = std::move(kept);
}

// Index (in `jsons`) of the wallpaper Wallpaper Engine is showing right now,
// read from its config.json (one small file, only when the picker opens).
// Falls back to the last one this mod set.
int WeCurrentIndex(const std::vector<std::wstring>& jsons) {
    auto find = [&](const std::wstring& p) {
        // Compared by folder: WE records the main file, we list project.json.
        auto folder = [](const std::wstring& s) {
            return s.substr(0, s.find_last_of(L'\\') + 1);
        };
        const std::wstring want = folder(p);
        if (want.empty()) return -1;
        for (size_t i = 0; i < jsons.size(); i++) {
            if (_wcsicmp(folder(jsons[i]).c_str(), want.c_str()) == 0) {
                return (int)i;
            }
        }
        return -1;
    };
    const std::wstring exe = WeFindExe(g_cfg.weExe);
    const size_t slash = exe.find_last_of(L'\\');
    if (slash != std::wstring::npos) {
        const std::wstring text =
            WeReadFile(exe.substr(0, slash) + L"\\config.json", 4 << 20);
        const size_t sel = text.find(L"\"selectedwallpapers\"");
        if (sel != std::wstring::npos) {
            std::wstring file = WeJsonString(text.substr(sel), L"file");
            for (auto& ch : file) {
                if (ch == L'/') ch = L'\\';
            }
            const int i = find(file);
            if (i >= 0) return i;
        }
    }
    return find(g_lastWeJson);
}

// ---------------------------------------------------------------------------
// Wallhaven (wallhaven.cc): search through the API, thumbnails and full
// pictures downloaded with WinHTTP
// ---------------------------------------------------------------------------

std::wstring CurrentWallpaperPath(const RECT& monitor);  // (defined further down)
bool WhPickerShowsOnlineBatch();  // (defined after g_car)

struct WhItem {
    std::wstring id;
    std::wstring title;     // shown in the picker
    std::wstring thumbUrl;  // thumbnail on the web
    std::wstring thumb;     // thumbnail in the local cache (picker + transition)
    std::wstring full;      // URL of the full picture
    std::wstring ext;       // extension of the full picture (.jpg / .png)
    std::wstring local;     // downloaded pictures: the file on disk
};

struct WhApplied {
    std::wstring id, file, subject;
};

bool g_whMode = false;           // (main thread only) last mode used was Wallhaven
bool g_whSwitchPending = false;  // (main thread only) W pressed while loading
bool g_whRescan = false;         // (main thread only) settings changed mid-scan
bool g_whReopen = false;         // (main thread only) open the picker when loaded
bool g_pendingWhActive = false;  // (main thread only) waits for the subject dialog
WhItem g_pendingWhItem;          // (main thread only)
std::wstring g_lastWhId;         // (main thread only)
bool g_whSwapWanted = false;     // (main thread only) a batch change is loading for the open picker
int g_whNavSerial = 0;           // (main thread only) g_whSerial when that change started
double g_whReopenAt = 0;         // (main thread only) when the picker asked to open
std::wstring g_whSigNow;         // (main thread only) the search the loaded list belongs to
std::wstring g_whNote;           // (main thread only) short message shown in the picker's hint
std::atomic<int> g_whSerial{0};  // bumped each time a new batch replaces the list
std::atomic<bool> g_whFailed{false};
std::atomic<bool> g_whNoResults{false};  // the last search worked but found nothing
std::atomic<int> g_whErrStatus{0};       // why the last load failed: HTTP code, 0 = no connection, -1 = pictures failed

// A short, plain reason for the picker's message line.
std::wstring WhErrorText() {
    const int st = g_whErrStatus;
    if (st == 401) return L"API key refused (check it in the mod settings)";
    if (st == 429) return L"Wallhaven says too many requests, wait a minute";
    if (st == 403) return L"Wallhaven refused the request (check the API key and purity)";
    if (st == -1) return L"the pictures could not be downloaded";
    if (st >= 500) return L"Wallhaven server problem (HTTP " + std::to_wstring(st) + L"), try later";
    if (st > 0 && st != 200) return L"Wallhaven error (HTTP " + std::to_wstring(st) + L")";
    return L"can't reach wallhaven.cc (check your internet)";
}

std::wstring WhSortName(const std::wstring& s) {
    if (s == L"toplist") return L"Toplist";
    if (s == L"date_added") return L"Latest";
    if (s == L"random") return L"Random";
    if (s == L"relevance") return L"Relevance";
    if (s == L"hot") return L"Hot";
    if (s == L"views") return L"Views";
    if (s == L"favorites") return L"Favorites";
    return s;
}
SRWLOCK g_whLock = SRWLOCK_INIT;
std::vector<WhItem> g_whList;    // guarded by g_whLock
std::vector<WhItem> g_whSavedList;  // (main thread only) list shown before a picker search
std::atomic<bool> g_whReady{false};
std::atomic<bool> g_whScanning{false};
std::atomic<int> g_whStage{0};       // 0 idle, 1 searching, 2 loading pictures
std::atomic<int> g_whThumbDone{0};
std::atomic<int> g_whThumbTotal{0};
double g_whScanStart = 0;            // (main thread only) when the last search started
std::atomic<int> g_whGen{0};     // bumped when the settings change (drops stale scans)
std::atomic<int> g_whPage{1};    // first page of the batch now loaded
std::atomic<int> g_whLast{1};    // last page that exists

inline bool WhAvailable() { return !g_cfg.wh.key.empty(); }

std::wstring WhUtf8(const std::string& s) {
    if (s.empty()) return L"";
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(),
                                      nullptr, 0);
    std::wstring w(n > 0 ? n : 0, L'\0');
    if (n > 0) {
        MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
    }
    return w;
}

std::wstring WhEncode(const std::wstring& s) {
    std::string u8;
    const int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(),
                                      nullptr, 0, nullptr, nullptr);
    if (n > 0) {
        u8.resize(n);
        WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), &u8[0], n,
                            nullptr, nullptr);
    }
    std::wstring out;
    for (unsigned char c : u8) {
        if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') || c == '-' || c == '_' || c == '.' ||
            c == '~') {
            out += (wchar_t)c;
        } else {
            wchar_t b[8];
            swprintf_s(b, L"%%%02X", (unsigned)c);
            out += b;
        }
    }
    return out;
}

bool WhFileOk(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA a{};
    return GetFileAttributesEx(path.c_str(), GetFileExInfoStandard, &a) &&
           !(a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
           (a.nFileSizeLow || a.nFileSizeHigh);
}

bool WhWriteFile(const std::wstring& path, const std::string& data) {
    const std::wstring tmp = path + L".part";
    HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    bool ok = true;
    size_t off = 0;
    while (off < data.size()) {
        const DWORD chunk = (DWORD)std::min<size_t>(data.size() - off, 1 << 24);
        DWORD written = 0;
        if (!WriteFile(f, data.data() + off, chunk, &written, nullptr) ||
            !written) {
            ok = false;
            break;
        }
        off += written;
    }
    CloseHandle(f);
    if (!ok || !MoveFileExW(tmp.c_str(), path.c_str(),
                            MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

// ---- Checks for everything that comes from the server ----

bool WhSafeId(const std::wstring& id) {
    if (id.empty() || id.size() > 16) return false;
    for (wchar_t c : id) {
        if (!((c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'z') ||
              (c >= L'A' && c <= L'Z'))) return false;
    }
    return true;
}

bool WhSafeExt(const std::wstring& ext) {
    for (PCWSTR e : {L".jpg", L".jpeg", L".png", L".webp"}) {
        if (_wcsicmp(ext.c_str(), e) == 0) return true;
    }
    return false;
}

// Plain printable ASCII only (no spaces, tabs or line breaks).
bool WhSafeUrl(const std::wstring& url) {
    if (url.empty() || url.size() > 512) return false;
    for (wchar_t c : url) {
        if (c <= L' ' || c >= 0x7F) return false;
    }
    return true;
}

// "<id>.<ext>" with nothing else (used when a cached batch is read back).
bool WhSafeThumbName(const std::wstring& name) {
    const size_t dot = name.find_last_of(L'.');
    if (dot == std::wstring::npos) return false;
    return WhSafeId(name.substr(0, dot)) && WhSafeExt(name.substr(dot));
}

// wallhaven.cc or *.wallhaven.cc
bool WhHostAllowed(PCWSTR host) {
    static const wchar_t kRoot[] = L"wallhaven.cc";
    const size_t n = wcslen(host);
    const size_t r = ARRAYSIZE(kRoot) - 1;
    if (n == r) return _wcsicmp(host, kRoot) == 0;
    return n > r && host[n - r - 1] == L'.' &&
           _wcsicmp(host + n - r, kRoot) == 0;
}

constexpr size_t kWhMaxBytes = 64u * 1024u * 1024u;

HINTERNET WhOpenSession() {
    HINTERNET ses = WinHttpOpen(L"FastWallpaperSwitcher/1.2 (Windhawk)",
                                WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr,
                                nullptr, 0);
    if (!ses) {
        ses = WinHttpOpen(L"FastWallpaperSwitcher/1.2 (Windhawk)",
                          WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, nullptr, nullptr,
                          0);
    }
    if (ses) {
        WinHttpSetTimeouts(ses, 10000, 10000, 20000, 60000);
    }
    return ses;
}

// GET into memory. `headers` is "Name: value\r\n" lines (or empty).
bool WhHttpGet(HINTERNET ses,
               const std::wstring& url,
               const std::wstring& headers,
               std::string* body,
               DWORD* status) {
    body->clear();
    if (status) *status = 0;
    wchar_t host[256] = {}, path[2048] = {}, extra[4096] = {};
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    uc.lpszHostName = host;
    uc.dwHostNameLength = ARRAYSIZE(host);
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = ARRAYSIZE(path);
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = ARRAYSIZE(extra);
    if (!ses || !WinHttpCrackUrl(url.c_str(), (DWORD)url.size(), 0, &uc)) {
        return false;
    }
    if (uc.nScheme != INTERNET_SCHEME_HTTPS || !WhHostAllowed(host)) {
        Wh_Log(L"Wallhaven: refused a request to %s", host);
        return false;
    }
    HINTERNET con = WinHttpConnect(ses, host, uc.nPort, 0);
    if (!con) return false;
    const std::wstring object = std::wstring(path) + extra;
    HINTERNET req = WinHttpOpenRequest(
        con, L"GET", object.c_str(), nullptr, nullptr, nullptr,
        uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    bool ok = false;
    if (req) {
        // Never follow redirects: the host check above would not cover where a
        // redirect leads, and the API key must not travel there.
        DWORD noRedirect = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
        WinHttpSetOption(req, WINHTTP_OPTION_REDIRECT_POLICY, &noRedirect,
                         sizeof(noRedirect));
        const wchar_t* hdr = headers.empty() ? nullptr : headers.c_str();
        const DWORD hlen = headers.empty() ? 0 : (DWORD)-1;
        if (WinHttpSendRequest(req, hdr, hlen, nullptr, 0, 0, 0) &&
            WinHttpReceiveResponse(req, nullptr)) {
            DWORD code = 0, size = sizeof(code);
            WinHttpQueryHeaders(
                req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                nullptr, &code, &size, nullptr);
            if (status) *status = code;
            ok = code == 200;
            while (ok) {
                DWORD avail = 0;
                if (!WinHttpQueryDataAvailable(req, &avail)) {
                    ok = false;
                    break;
                }
                if (avail == 0) break;
                if (body->size() + avail > kWhMaxBytes) {
                    Wh_Log(L"Wallhaven: answer too large, stopped");
                    ok = false;
                    break;
                }
                const size_t old = body->size();
                body->resize(old + avail);
                DWORD got = 0;
                if (!WinHttpReadData(req, &(*body)[old], avail, &got)) {
                    ok = false;
                    break;
                }
                body->resize(old + got);
                if (g_unloading) {
                    ok = false;
                    break;
                }
            }
        }
        WinHttpCloseHandle(req);
    }
    WinHttpCloseHandle(con);
    return ok;
}

std::wstring WhBuildUrl(const WhConfig& c, int page, const std::wstring& seed) {
    std::wstring u = L"https://wallhaven.cc/api/v1/search?page=" +
                     std::to_wstring(page);
    u += L"&categories=" + c.cats + L"&purity=" + c.purity + L"&sorting=" +
         WhEncode(c.sorting) + L"&order=" + WhEncode(c.order);
    if (c.sorting == L"toplist") u += L"&topRange=" + WhEncode(c.topRange);
    if (c.sorting == L"random") u += L"&seed=" + seed;
    if (!c.query.empty()) u += L"&q=" + WhEncode(c.query);
    if (!c.atLeast.empty()) u += L"&atleast=" + WhEncode(c.atLeast);
    if (!c.resolutions.empty()) u += L"&resolutions=" + WhEncode(c.resolutions);
    if (!c.ratios.empty()) u += L"&ratios=" + WhEncode(c.ratios);
    if (!c.colors.empty()) u += L"&colors=" + WhEncode(c.colors);
    return u;
}

// Reads the pictures out of one search answer (a small helper, not a full
// JSON parser: every picture starts with {"id":"...).
void WhParse(const std::wstring& t,
             const std::wstring& thumbDir,
             const std::wstring& quality,
             std::vector<WhItem>* out,
             int* lastPage) {
    static const std::wstring lp = L"\"last_page\":";
    const size_t l = t.find(lp);
    if (l != std::wstring::npos) {
        *lastPage = std::max(1, _wtoi(t.c_str() + l + lp.size()));
    }
    auto extOf = [](const std::wstring& u, PCWSTR fallback) {
        const size_t dot = u.find_last_of(L'.');
        const size_t sl = u.find_last_of(L'/');
        if (dot == std::wstring::npos ||
            (sl != std::wstring::npos && dot < sl) || u.size() - dot > 6) {
            return std::wstring(fallback);
        }
        return u.substr(dot);
    };
    static const std::wstring key = L"{\"id\":\"";
    size_t pos = t.find(key);
    while (pos != std::wstring::npos) {
        const size_t next = t.find(key, pos + key.size());
        const std::wstring chunk =
            t.substr(pos, next == std::wstring::npos ? std::wstring::npos
                                                     : next - pos);
        pos = next;
        WhItem it;
        it.id = WeJsonString(chunk, L"id");
        it.full = WeJsonString(chunk, L"path");
        it.thumbUrl = WeJsonString(chunk, quality.c_str());
        std::wstring res = WeJsonString(chunk, L"resolution");
        if (!WhSafeId(it.id) || !WhSafeUrl(it.full) ||
            !WhSafeUrl(it.thumbUrl)) {
            continue;
        }
        bool resOk = true;
        for (wchar_t c : res) {
            if (!((c >= L'0' && c <= L'9') || c == L'x')) resOk = false;
        }
        if (!resOk) res.clear();
        bool dup = false;
        for (const WhItem& o : *out) {
            if (o.id == it.id) {
                dup = true;
                break;
            }
        }
        if (dup) continue;
        it.ext = extOf(it.full, L".jpg");
        const std::wstring thumbExt = extOf(it.thumbUrl, L".jpg");
        if (!WhSafeExt(it.ext) || !WhSafeExt(thumbExt)) {
            continue;
        }
        it.thumb = thumbDir + L"\\" + it.id + thumbExt;
        it.title = it.id;
        if (!res.empty()) {
            it.title += L"  \u00B7  " + res;
        }
        out->push_back(std::move(it));
    }
}

// ---- Cache: batches and thumbnails, cleaned after a few days ----

constexpr ULONGLONG kWhDay = 864000000000ULL;  // one day, in FILETIME ticks

ULONGLONG WhFt(const FILETIME& f) {
    return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime;
}

ULONGLONG WhNow() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return WhFt(ft);
}

// Marks a cached file as used now (so what you use is not cleaned).
void WhTouch(const std::wstring& path) {
    HANDLE h = CreateFileW(path.c_str(), FILE_WRITE_ATTRIBUTES,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        FILETIME ft;
        GetSystemTimeAsFileTime(&ft);
        SetFileTime(h, nullptr, nullptr, &ft);
        CloseHandle(h);
    }
}

unsigned long long WhHash(const std::wstring& s) {
    unsigned long long h = 1469598103934665603ull;
    for (wchar_t ch : s) {
        h ^= (unsigned long long)ch;
        h *= 1099511628211ull;
    }
    return h;
}

// Everything that changes WHICH pictures a search returns.
std::wstring WhSigBase(const WhConfig& c) {
    return c.cats + L"|" + c.purity + L"|" + c.sorting + L"|" + c.order + L"|" +
           (c.sorting == L"toplist" ? c.topRange : std::wstring()) + L"|" +
           c.query + L"|" + c.atLeast + L"|" + c.resolutions + L"|" + c.ratios +
           L"|" + c.colors + L"|" + c.thumbs + L"|" + std::to_wstring(c.pages);
}

// Random sorting needs one seed for all pages; it changes every `cacheDays`.
std::wstring WhSeed(const WhConfig& c) {
    static const wchar_t kAlpha[] =
        L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    const unsigned long long bucket =
        c.cacheDays > 0 ? WhNow() / (kWhDay * (unsigned)c.cacheDays) : 0;
    unsigned long long h =
        WhHash(WhSigBase(c) + L"#" + std::to_wstring(bucket));
    std::wstring seed;
    for (int i = 0; i < 6; i++) {
        seed += kAlpha[h % 62];
        h /= 62;
    }
    return seed;
}

std::wstring WhSig(const WhConfig& c) {
    std::wstring base = WhSigBase(c);
    if (c.sorting == L"random") {
        base += L"#" + WhSeed(c);
    }
    wchar_t buf[24];
    swprintf_s(buf, L"%016llx", WhHash(base));
    return buf;
}

void WhCleanDir(const std::wstring& dir, ULONGLONG maxAge, ULONGLONG now) {
    WIN32_FIND_DATA d;
    HANDLE f = FindFirstFileEx((dir + L"\\*").c_str(), FindExInfoBasic, &d,
                               FindExSearchNameMatch, nullptr, 0);
    if (f == INVALID_HANDLE_VALUE) return;
    do {
        if (d.cFileName[0] == L'.' &&
            (!d.cFileName[1] || (d.cFileName[1] == L'.' && !d.cFileName[2]))) {
            continue;
        }
        const std::wstring p = dir + L"\\" + d.cFileName;
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            WhCleanDir(p, maxAge, now);
            continue;
        }
        const ULONGLONG t = WhFt(d.ftLastWriteTime);
        if (now > t && now - t > maxAge) {
            DeleteFileW(p.c_str());
        }
    } while (!g_unloading && FindNextFile(f, &d));
    FindClose(f);
}

// Only ever touches the cache folder (never the download folder). At most
// once an hour.
void WhCleanCache(const std::wstring& root, int days) {
    if (days <= 0) return;
    static ULONGLONG last = 0;
    const ULONGLONG now = WhNow();
    if (last && now - last < 36000000000ULL) return;
    last = now;
    WhCleanDir(root, (ULONGLONG)days * kWhDay, now);
}

std::wstring WhBatchPath(const std::wstring& root,
                         const std::wstring& sig,
                         int page) {
    return root + L"\\batches\\" + sig + L"_" + std::to_wstring(page) + L".txt";
}

// A batch saved on disk: first line = last page, then one picture per line.
bool WhLoadBatch(const std::wstring& file,
                 int days,
                 const std::wstring& thumbDir,
                 std::vector<WhItem>* out,
                 int* lastPage) {
    WIN32_FILE_ATTRIBUTE_DATA attr{};
    if (!GetFileAttributesEx(file.c_str(), GetFileExInfoStandard, &attr)) {
        return false;
    }
    const ULONGLONG now = WhNow(), t = WhFt(attr.ftLastWriteTime);
    if (days > 0 && now > t && now - t > (ULONGLONG)days * kWhDay) {
        DeleteFileW(file.c_str());  // too old: a fresh batch is fetched instead
        return false;
    }
    const std::wstring text = WeReadFile(file, 1 << 20);
    std::vector<WhItem> items;
    int last = 0;
    size_t pos = 0;
    while (pos < text.size()) {
        size_t end = text.find(L'\n', pos);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(pos, end - pos);
        pos = end + 1;
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (line.empty()) continue;
        if (last == 0) {
            last = std::max(1, _wtoi(line.c_str()));
            continue;
        }
        std::vector<std::wstring> f;
        size_t s = 0;
        for (;;) {
            const size_t tab = line.find(L'\t', s);
            f.push_back(line.substr(
                s, tab == std::wstring::npos ? std::wstring::npos : tab - s));
            if (tab == std::wstring::npos) break;
            s = tab + 1;
        }
        if (f.size() < 6 || !WhSafeId(f[0]) || !WhSafeExt(f[4]) ||
            !WhSafeThumbName(f[5]) || !WhSafeUrl(f[2]) || !WhSafeUrl(f[3])) {
            continue;
        }
        WhItem it;
        it.id = f[0];
        it.title = f[1];
        it.thumbUrl = f[2];
        it.full = f[3];
        it.ext = f[4];
        it.thumb = thumbDir + L"\\" + f[5];
        items.push_back(std::move(it));
    }
    if (items.empty()) return false;
    *out = std::move(items);
    *lastPage = last;
    return true;
}

void WhSaveBatch(const std::wstring& file,
                 const std::vector<WhItem>& items,
                 int lastPage) {
    std::wstring dir = file;
    const size_t slash = dir.find_last_of(L'\\');
    if (slash != std::wstring::npos) {
        dir.resize(slash);
        SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    }
    std::wstring t = std::to_wstring(lastPage) + L"\n";
    for (const WhItem& it : items) {
        const size_t sl = it.thumb.find_last_of(L'\\');
        t += it.id + L"\t" + it.title + L"\t" + it.thumbUrl + L"\t" + it.full +
             L"\t" + it.ext + L"\t" +
             (sl == std::wstring::npos ? it.thumb : it.thumb.substr(sl + 1)) +
             L"\n";
    }
    std::string u8;
    const int n = WideCharToMultiByte(CP_UTF8, 0, t.c_str(), (int)t.size(),
                                      nullptr, 0, nullptr, nullptr);
    if (n > 0) {
        u8.resize(n);
        WideCharToMultiByte(CP_UTF8, 0, t.c_str(), (int)t.size(), &u8[0], n,
                            nullptr, nullptr);
        WhWriteFile(file, u8);
    }
}

struct WhThumbShared {
    std::vector<WhItem>* items = nullptr;
    std::atomic<int> next{0};
    std::atomic<int> okCount{0};
    std::atomic<int> badCount{0};
};

DWORD WINAPI WhThumbWorker(LPVOID parameter) {
    auto* s = (WhThumbShared*)parameter;
    HINTERNET ses = WhOpenSession();
    if (ses) {
        for (;;) {
            if (g_unloading) break;
            // The server is not answering: stop instead of waiting for every
            // picture to time out.
            if (s->badCount >= 8 && s->okCount == 0) break;
            const int i = s->next++;
            if (i >= (int)s->items->size()) break;
            WhItem& it = (*s->items)[i];
            if (WhFileOk(it.thumb)) {
                WhTouch(it.thumb);
                s->okCount++;
                g_whThumbDone++;
                continue;
            }
            std::string body;
            DWORD st = 0;
            if (WhHttpGet(ses, it.thumbUrl, L"", &body, &st) && !body.empty() &&
                WhWriteFile(it.thumb, body)) {
                s->okCount++;
            } else if (++s->badCount == 1) {
                Wh_Log(L"Wallhaven: a picture download failed (HTTP %lu); "
                       L"more failures stop this batch",
                       st);
            }
            g_whThumbDone++;
        }
        WinHttpCloseHandle(ses);
    }
    return 0;
}

struct WhScanJob {
    WhConfig cfg;
    int pageStart = 1;
    int gen = 0;
    std::wstring sig, seed;
};

DWORD WINAPI WhScanThread(LPVOID parameter) {
    std::unique_ptr<WhScanJob> job((WhScanJob*)parameter);
    const double scanT0 = NowSeconds();
    std::vector<WhItem> items;
    int lastPage = 1;
    int firstPage = std::max(1, job->pageStart);
    bool failed = false;
    g_whErrStatus = 0;

    const std::wstring root = ModCacheRoot() + L"\\wallhaven";
    const std::wstring thumbDir = root + L"\\" + job->cfg.thumbs;
    SHCreateDirectoryExW(nullptr, thumbDir.c_str(), nullptr);
    WhCleanCache(root, job->cfg.cacheDays);
    const std::wstring seed = job->seed;
    const bool fromCache = WhLoadBatch(WhBatchPath(root, job->sig, firstPage),
                                       job->cfg.cacheDays, thumbDir, &items,
                                       &lastPage);

    HINTERNET ses = fromCache ? nullptr : WhOpenSession();
    if (fromCache) {
        // (this batch is cached: no request to wallhaven.cc)
    } else if (!ses) {
        failed = true;
    } else {
        const std::wstring headers = L"X-API-Key: " + job->cfg.key + L"\r\n";
        for (int k = 0; k < job->cfg.pages && !g_unloading; k++) {
            const int page = firstPage + k;
            if (k > 0 && page > lastPage) break;
            std::string body;
            DWORD status = 0;
            if (!WhHttpGet(ses, WhBuildUrl(job->cfg, page, seed), headers,
                           &body, &status)) {
                Wh_Log(L"Wallhaven: request failed (HTTP %lu)%s", status,
                       status == 401   ? L" - the API key was refused"
                       : status == 429 ? L" - too many requests, wait a minute"
                                       : L"");
                g_whErrStatus = (int)status;
                failed = true;
                break;
            }
            const size_t before = items.size();
            WhParse(WhUtf8(body), thumbDir, job->cfg.thumbs, &items,
                    &lastPage);
            if (k == 0 && items.empty() && page > 1) {
                // Past the last page: start again at page 1.
                firstPage = 1;
                lastPage = 1;
                k = -1;
                continue;
            }
            if (items.size() == before) break;
        }
        WinHttpCloseHandle(ses);
    }

    if (!items.empty() && !g_unloading) {
        Wh_Log(L"Wallhaven: search took %.1f s, now loading %d pictures",
               NowSeconds() - scanT0, (int)items.size());
        g_whThumbTotal = (int)items.size();
        g_whThumbDone = 0;
        g_whStage = 2;
        WhThumbShared shared;
        shared.items = &items;
        HANDLE threads[4];
        int started = 0;
        for (int i = 0; i < 4; i++) {
            HANDLE th =
                RawCreateThread(nullptr, 0, WhThumbWorker, &shared, 0, nullptr);
            if (th) threads[started++] = th;
        }
        if (!started) {
            WhThumbWorker(&shared);
        } else {
            WaitForMultipleObjects((DWORD)started, threads, TRUE, INFINITE);
            for (int i = 0; i < started; i++) CloseHandle(threads[i]);
        }
        if (shared.okCount == 0 && shared.badCount > 0) {
            failed = true;  // not one picture could be loaded
            g_whErrStatus = -1;
        }
    }

    if (!fromCache && !failed && !items.empty() && !g_unloading) {
        WhSaveBatch(WhBatchPath(root, job->sig, firstPage), items, lastPage);
    }

    g_whStage = 0;
    Wh_Log(L"Wallhaven: finished after %.1f s%s", NowSeconds() - scanT0,
           failed ? L" (failed)" : L"");
    if (!g_unloading && job->gen == g_whGen) {
        Wh_Log(L"Wallhaven: %d wallpapers loaded (page %d of %d)%s",
               (int)items.size(), firstPage, lastPage,
               failed ? L", with errors" : L"");
        const bool got = !items.empty();
        AcquireSRWLockExclusive(&g_whLock);
        if (got) g_whList = std::move(items);
        ReleaseSRWLockExclusive(&g_whLock);
        if (got) {
            g_whPage = firstPage;
            g_whLast = lastPage;
            ++g_whSerial;
        }
        g_whFailed = failed || !got;
        g_whNoResults = !got && !failed;
        g_whReady = true;
    }
    g_whScanning = false;
    if (!g_unloading && g_hwnd) {
        PostMessage(g_hwnd, WM_APP_WHSCAN, 0, 0);
    }
    g_threads--;
    return 0;
}

// Main thread only. Does nothing while a search is already running.
void WhStartScan(int pageStart) {
    if (g_unloading || !WhAvailable() || g_whScanning.exchange(true)) {
        return;
    }
    g_whScanStart = NowSeconds();
    g_whStage = 1;
    g_whThumbDone = 0;
    g_whThumbTotal = 0;
    g_threads++;
    if (pageStart == 1 && !g_whReady) {
        // first load (or after a settings change): continue at the batch you were on
        pageStart = std::max(1, UserGetInt(L"lastWhPage", 1));
    }
    auto* job = new WhScanJob{g_cfg.wh, pageStart, g_whGen.load(),
                              WhSig(g_cfg.wh), WhSeed(g_cfg.wh)};
    HANDLE thread = CreateThread(nullptr, 0, WhScanThread, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        g_whScanning = false;
        delete job;
    }
}

// false = nothing loaded yet. Pictures whose thumbnail failed are left out.
bool WhSnapshot(std::vector<WhItem>* out) {
    AcquireSRWLockShared(&g_whLock);
    const bool ready = g_whReady;
    if (ready) *out = g_whList;
    ReleaseSRWLockShared(&g_whLock);
    if (ready) {
        out->erase(std::remove_if(out->begin(), out->end(),
                                  [](const WhItem& it) {
                                      return !WhFileOk(it.thumb);
                                  }),
                   out->end());
    }
    return ready;
}

// Main thread: the settings changed. The loaded batch is only dropped when
// the search itself changed (filters, sorting, pages...), not for the
// download folder, the cache days or the key.
void WhApplySettings() {
    const std::wstring sig = WhSig(g_cfg.wh);
    const bool changed = sig != g_whSigNow;
    g_whSigNow = sig;
    if (!WhAvailable()) {
        ++g_whGen;
        AcquireSRWLockExclusive(&g_whLock);
        g_whList.clear();
        g_whReady = false;
        ReleaseSRWLockExclusive(&g_whLock);
        if (g_whMode) {
            g_whMode = false;
            UserSetInt(L"pickedWeMode", 0);
        }
        g_whSwitchPending = false;
        g_whReopen = false;
        g_whSwapWanted = false;
        return;
    }
    if (!changed) {
        return;
    }
    ++g_whGen;
    AcquireSRWLockExclusive(&g_whLock);
    g_whList.clear();
    g_whReady = false;
    ReleaseSRWLockExclusive(&g_whLock);
    g_whSavedList.clear();
    g_whHaveSaved = false;
    UserSetInt(L"lastWhPage", 1);
    g_whNote.clear();
    if (WhPickerShowsOnlineBatch()) {
        g_whSwapWanted = true;  // the open picker gets the new results
        g_whNavSerial = g_whSerial;
    }
    if (g_whScanning) {
        g_whRescan = true;
    } else if (g_whMode || g_whSwitchPending || g_whReopen || g_whSwapWanted) {
        WhStartScan(1);
    }
}

// Main thread only.
std::wstring WhDownloadFolder() {
    std::wstring f = g_cfg.wh.folder;
    while (!f.empty() && (f.back() == L'\\' || f.back() == L'/')) f.pop_back();
    if (f.empty()) {
        wchar_t pics[MAX_PATH] = {};
        if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_MYPICTURES, nullptr,
                                       SHGFP_TYPE_CURRENT, pics))) {
            f = std::wstring(pics) + L"\\Wallhaven";
        } else {
            f = L"C:\\Wallhaven";
        }
    }
    return f;
}

// Where the full picture is (or will be) saved. Main thread only.
std::wstring WhLocalPath(const WhItem& it) {
    if (!it.local.empty()) {
        return it.local;  // already downloaded
    }
    return WhDownloadFolder() + L"\\wallhaven-" + it.id + it.ext;
}

// The index of the Wallhaven picture that is the wallpaper now (or the last
// one set), -1 if none.
int WhCurrentIndex(const std::vector<WhItem>& items, const RECT& monitor) {
    std::wstring id;
    const std::wstring cur = CurrentWallpaperPath(monitor);
    if (!cur.empty()) {
        std::wstring name = PathFindFileName(cur.c_str());
        const size_t dot = name.find_last_of(L'.');
        if (dot != std::wstring::npos) name.resize(dot);
        if (name.rfind(L"wallhaven-", 0) == 0) id = name.substr(10);
    }
    for (int pass = 0; pass < 2; pass++) {
        const std::wstring& want = pass == 0 ? id : g_lastWhId;
        if (want.empty()) continue;
        for (size_t i = 0; i < items.size(); i++) {
            if (_wcsicmp(items[i].id.c_str(), want.c_str()) == 0) {
                return (int)i;
            }
        }
    }
    return -1;
}

struct WhApplyJob {
    WhItem item;
    std::wstring file;
    std::wstring subject;
};

DWORD WINAPI WhApplyThread(LPVOID parameter) {
    std::unique_ptr<WhApplyJob> job((WhApplyJob*)parameter);
    bool ok = WhFileOk(job->file);
    if (!ok && !g_unloading) {
        std::wstring dir = job->file;
        const size_t slash = dir.find_last_of(L'\\');
        if (slash != std::wstring::npos) {
            dir.resize(slash);
            SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
        }
        HINTERNET ses = WhOpenSession();
        if (ses) {
            std::string body;
            DWORD status = 0;
            ok = WhHttpGet(ses, job->item.full, L"", &body, &status) &&
                 !body.empty() && WhWriteFile(job->file, body);
            WinHttpCloseHandle(ses);
            if (!ok) {
                Wh_Log(L"Wallhaven: could not download %s (HTTP %lu)",
                       job->item.id.c_str(), status);
            }
        }
    }
    if (ok && !g_unloading && g_hwnd) {
        auto* done = new WhApplied{job->item.id, job->file, job->subject};
        if (!PostMessage(g_hwnd, WM_APP_WHAPPLY, 0, (LPARAM)done)) {
            delete done;
        }
    }
    g_threads--;
    return 0;
}

// Main thread: downloads the full picture (if it isn't there yet), then the
// main thread sets it with the Images transition.
void WhStartApply(const WhItem& item, const std::wstring& subject) {
    if (g_unloading) return;
    g_threads++;
    auto* job = new WhApplyJob{item, WhLocalPath(item), subject};
    HANDLE thread = CreateThread(nullptr, 0, WhApplyThread, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        delete job;
    }
}

// ---------------------------------------------------------------------------
// Windows' wallpaper of a monitor
// ---------------------------------------------------------------------------

bool MonitorIdFor(IDesktopWallpaper* wallpaper,
                  const RECT& monitor,
                  std::wstring* id) {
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

void SetMonitorWallpaper(const RECT& monitor, PCWSTR path) {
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

std::wstring CurrentWallpaperPath(const RECT& monitor) {
    std::wstring result;
    ComPtr<IDesktopWallpaper> wallpaper;
    if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
        return result;
    }
    std::wstring id;
    const bool found = MonitorIdFor(wallpaper.Get(), monitor, &id);
    PWSTR path = nullptr;
    if (SUCCEEDED(wallpaper->GetWallpaper(found ? id.c_str() : nullptr,
                                          &path)) &&
        path) {
        result = path;
        CoTaskMemFree(path);
    }
    return result;
}

// ===========================================================================
// Video wallpaper
//
// Idle until a video is applied (or one was applied in an earlier session):
// no thread, no D3D device, no Media Foundation before that, and everything
// is freed again when the video stops. It runs on its own thread inside this
// tool process; its windows are children of the desktop's WorkerW window.
//
// The Media Foundation media engine + D3D11 swap chain technique follows the
// "Live Video Wallpaper" mod by AKS HAY (https://github.com/sysakshay, GPL-3.0).
// ===========================================================================

constexpr UINT kVwMsgStart = WM_APP + 101;     // (thread messages)
constexpr UINT kVwMsgStop = WM_APP + 102;
constexpr UINT kVwMsgEngine = WM_APP + 103;
constexpr UINT kVwMsgSettings = WM_APP + 104;
constexpr PCWSTR kVwSurfaceClass = L"FastWallpaperVideoSurface";

std::atomic<DWORD> g_vwThreadId{0};
std::atomic<int> g_vwActive{0};  // monitors playing a video right now
SRWLOCK g_vwLock = SRWLOCK_INIT;      // starting the thread
SRWLOCK g_vwInfoLock = SRWLOCK_INIT;  // g_vwInfoPath / g_vwInfoMask
std::wstring g_vwInfoPath;
unsigned g_vwInfoMask = 0;  // bit n = monitor n plays g_vwInfoPath

bool VwIsActive() {
    return g_vwActive.load() > 0;
}

// ---- Posters: a still of the video (for transitions and the Windows wallpaper)

std::wstring VwPosterPathFor(const std::wstring& video) {
    WIN32_FILE_ATTRIBUTE_DATA a{};
    if (!GetFileAttributesEx(video.c_str(), GetFileExInfoStandard, &a)) {
        return L"";
    }
    const std::wstring cacheRoot = ModCacheRoot();
    unsigned long long h = 1469598103934665603ull;
    auto mix = [&](unsigned long long v) {
        h ^= v;
        h *= 1099511628211ull;
    };
    for (wchar_t ch : video) {
        mix((unsigned long long)towlower(ch));
    }
    mix(a.ftLastWriteTime.dwLowDateTime);
    mix(a.ftLastWriteTime.dwHighDateTime);
    mix(a.nFileSizeLow);
    wchar_t name[40];
    swprintf_s(name, L"\\%016llx.jpg", h);
    return cacheRoot + L"\\posters" + name;
}

// Makes (once, then cached) a JPEG still of the video from Windows' own
// thumbnail. Empty if Windows can't make a thumbnail for it.
std::wstring VwMakePoster(const std::wstring& video, SIZE want) {
    const std::wstring out = VwPosterPathFor(video);
    if (out.empty()) {
        return L"";
    }
    if (PathFileExists(out.c_str())) {
        return out;
    }
    std::wstring dir = out;
    dir.resize(dir.find_last_of(L'\\'));
    SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);

    ComPtr<IShellItemImageFactory> images;
    if (FAILED(SHCreateItemFromParsingName(
            video.c_str(), nullptr, IID_PPV_ARGS(images.GetAddressOf())))) {
        return L"";
    }
    HBITMAP hbm = nullptr;
    if (FAILED(images->GetImage(want, SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY,
                                &hbm)) ||
        !hbm) {
        return L"";
    }
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IWICBitmap> bmp;
    const bool ok =
        SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.GetAddressOf()))) &&
        SUCCEEDED(wic->CreateBitmapFromHBITMAP(hbm, nullptr,
                                               WICBitmapIgnoreAlpha,
                                               bmp.GetAddressOf()));
    DeleteObject(hbm);
    if (!ok) {
        return L"";
    }
    UINT w = 0, h = 0;
    ComPtr<IWICBitmapSource> rgb;
    if (FAILED(bmp->GetSize(&w, &h)) || !w || !h ||
        FAILED(WICConvertBitmapSource(GUID_WICPixelFormat24bppBGR, bmp.Get(),
                                      rgb.GetAddressOf()))) {
        return L"";
    }
    const std::wstring tmp = out + L".part";
    bool saved = false;
    {
        ComPtr<IWICStream> stream;
        ComPtr<IWICBitmapEncoder> encoder;
        ComPtr<IWICBitmapFrameEncode> frame;
        WICPixelFormatGUID format = GUID_WICPixelFormat24bppBGR;
        saved =
            SUCCEEDED(wic->CreateStream(stream.GetAddressOf())) &&
            SUCCEEDED(stream->InitializeFromFilename(tmp.c_str(),
                                                     GENERIC_WRITE)) &&
            SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatJpeg, nullptr,
                                         encoder.GetAddressOf())) &&
            SUCCEEDED(encoder->Initialize(stream.Get(),
                                          WICBitmapEncoderNoCache)) &&
            SUCCEEDED(encoder->CreateNewFrame(frame.GetAddressOf(), nullptr)) &&
            SUCCEEDED(frame->Initialize(nullptr)) &&
            SUCCEEDED(frame->SetSize(w, h)) &&
            SUCCEEDED(frame->SetPixelFormat(&format)) &&
            SUCCEEDED(frame->WriteSource(rgb.Get(), nullptr)) &&
            SUCCEEDED(frame->Commit()) && SUCCEEDED(encoder->Commit());
    }
    if (!saved ||
        !MoveFileExW(tmp.c_str(), out.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmp.c_str());
        return L"";
    }
    return out;
}

// ---- Monitors

BOOL CALLBACK VwMonProc(HMONITOR, HDC, LPRECT rect, LPARAM param) {
    ((std::vector<RECT>*)param)->push_back(*rect);
    return TRUE;
}

// Same numbering as MonitorIndexOf (the order EnumDisplayMonitors gives).
bool VwMonitorRect(int index, RECT* out) {
    std::vector<RECT> all;
    EnumDisplayMonitors(nullptr, nullptr, VwMonProc, (LPARAM)&all);
    if (index < 0 || index >= (int)all.size()) {
        return false;
    }
    *out = all[index];
    return true;
}

int VwMonitorIndexOf(const RECT& rect) {
    std::vector<RECT> all;
    EnumDisplayMonitors(nullptr, nullptr, VwMonProc, (LPARAM)&all);
    for (size_t i = 0; i < all.size(); i++) {
        if (EqualRect(&all[i], &rect)) {
            return (int)i;
        }
    }
    return -1;
}

// The video playing on a monitor (empty if none). Costs nothing when no video
// is active.
std::wstring VwPlayingPathFor(const RECT& monitor) {
    if (g_vwActive.load() <= 0) {
        return L"";
    }
    const int index = VwMonitorIndexOf(monitor);
    std::wstring path;
    AcquireSRWLockShared(&g_vwInfoLock);
    if (index >= 0 && index < 31 && (g_vwInfoMask & (1u << index))) {
        path = g_vwInfoPath;
    }
    ReleaseSRWLockShared(&g_vwInfoLock);
    return path;
}

// What the picker / next / previous should treat as "the current wallpaper".
std::wstring SelectedPathFor(const RECT& monitor) {
    std::wstring video = VwPlayingPathFor(monitor);
    return video.empty() ? CurrentWallpaperPath(monitor) : video;
}

// ---- Media engine callback (runs on a Media Foundation thread)

class VwNotify : public IMFMediaEngineNotify {
public:
    explicit VwNotify(DWORD threadId) : refs(1), tid(threadId) {}
    virtual ~VwNotify() = default;
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == IID_IUnknown || riid == __uuidof(IMFMediaEngineNotify)) {
            *ppv = static_cast<IMFMediaEngineNotify*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&refs); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG c = InterlockedDecrement(&refs);
        if (c == 0) {
            delete this;
        }
        return c;
    }
    STDMETHODIMP EventNotify(DWORD event, DWORD_PTR param1, DWORD) override {
        if (event == MF_MEDIA_ENGINE_EVENT_CANPLAY ||
            event == MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA ||
            event == MF_MEDIA_ENGINE_EVENT_ERROR) {
            PostThreadMessage(tid, kVwMsgEngine, (WPARAM)event, (LPARAM)param1);
        }
        return S_OK;
    }

private:
    volatile LONG refs;
    DWORD tid;
};

// ---- State (touched only by the video thread)

struct VwSurface {
    HWND hwnd = nullptr;
    int monitor = 0;
    RECT rect{};
    SIZE size{};
    bool shown = false;
    ComPtr<IDXGISwapChain1> swap;
    ComPtr<ID3D11Texture2D> target;  // what the engine draws into
    ComPtr<ID3D11RenderTargetView> rtv;
};

struct VwState {
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IMFDXGIDeviceManager> mgr;
    ComPtr<IMFMediaEngine> engine;
    UINT token = 0;
    std::vector<VwSurface> surfaces;
    std::wstring path;
    HANDLE timer = nullptr;  // high-resolution waitable timer: the frame poll
    UINT_PTR watch = 0;      // 250 ms housekeeping timer
    bool timerOn = false;
    int timerMs = 0;
    bool canPlay = false, needFirst = false, playing = false;
    bool covered = false, onBattery = false, locked = false;
    DWORD videoW = 0, videoH = 0;
    DWORD loadTick = 0, lastFrameTick = 0;
    double lastPresentAt = 0;
    int loadRetries = 0;
    int watchTicks = 0;
    int noHostTries = 0;
    bool suspended = false;   // engine / device / windows released while paused
    DWORD pausedSince = 0;    // tick when the current pause began
    DWORD lastWatchTick = 0;  // for detecting a resume from sleep
    DWORD resumeUntil = 0;    // hold the video paused until this tick
};
[[clang::no_destroy]] VwState g_vw;

LRESULT CALLBACK VwSurfaceProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATEANDEAT;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---- The desktop window we live in

BOOL CALLBACK VwEnumHost(HWND hwnd, LPARAM lParam) {
    if (FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr)) {
        // Classic layout: the WorkerW right behind the one holding the icons.
        *reinterpret_cast<HWND*>(lParam) =
            FindWindowExW(nullptr, hwnd, L"WorkerW", nullptr);
        return FALSE;
    }
    return TRUE;
}

HWND VwFindHost() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) {
        return nullptr;
    }
    for (int pass = 0; pass < 2; pass++) {
        HWND host = nullptr;
        EnumWindows(VwEnumHost, (LPARAM)&host);
        if (host) {
            return host;
        }
        // Newer layout: a WorkerW child of Progman without the icon view.
        for (HWND w = nullptr;
             (w = FindWindowExW(progman, w, L"WorkerW", nullptr)) != nullptr;) {
            if (!FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr)) {
                return w;
            }
        }
        if (pass == 0) {
            DWORD_PTR result = 0;  // ask the shell to create the WorkerW
            SendMessageTimeoutW(progman, 0x052C, 0, 0, SMTO_NORMAL, 1000,
                                &result);
        }
    }
    return nullptr;
}

// ---- Bookkeeping shared with the rest of the mod

void VwWatchEnable(bool on) {
    VwState& S = g_vw;
    extern VOID CALLBACK VwWatchProc(HWND, UINT, UINT_PTR, DWORD);
    if (on && !S.watch) {
        S.lastWatchTick = 0;  // a fresh start is not a resume from sleep
        S.resumeUntil = 0;
        S.watch = SetTimer(nullptr, 0, 250, VwWatchProc);
    } else if (!on && S.watch) {
        KillTimer(nullptr, S.watch);
        S.watch = 0;
        S.lastWatchTick = 0;
        S.resumeUntil = 0;
    }
}

void VwPublish(bool persist) {
    VwState& S = g_vw;
    unsigned mask = 0;
    for (const VwSurface& s : S.surfaces) {
        if (s.monitor >= 0 && s.monitor < 31) {
            mask |= 1u << s.monitor;
        }
    }
    AcquireSRWLockExclusive(&g_vwInfoLock);
    g_vwInfoPath = S.path;
    g_vwInfoMask = mask;
    ReleaseSRWLockExclusive(&g_vwInfoLock);
    g_vwActive = (int)S.surfaces.size();
    if (persist) {
        UserSetString(L"vwPath", S.path.c_str());
        UserSetInt(L"vwMask", (int)mask);
    }
    VwWatchEnable(!S.surfaces.empty());
}

// ---- Device and media engine

std::wstring VwUrl(const std::wstring& path) {
    wchar_t buf[2084] = {};
    DWORD len = ARRAYSIZE(buf);
    if (SUCCEEDED(UrlCreateFromPathW(path.c_str(), buf, &len, 0))) {
        return buf;
    }
    std::wstring url = L"file:///";
    for (wchar_t c : path) {
        url += c == L'\\' ? L'/' : c;
    }
    return url;
}

void VwApplyAudio() {
    VwState& S = g_vw;
    if (S.engine) {
        S.engine->SetMuted(g_vwMuted.load() ? TRUE : FALSE);
        S.engine->SetVolume(g_vwVolume.load() / 100.0);
    }
}

bool VwInitDevice() {
    VwState& S = g_vw;
    D3D_FEATURE_LEVEL level;
    HRESULT hr = E_FAIL;
    for (UINT flags : {(UINT)(D3D11_CREATE_DEVICE_BGRA_SUPPORT |
                              D3D11_CREATE_DEVICE_VIDEO_SUPPORT),
                       (UINT)D3D11_CREATE_DEVICE_BGRA_SUPPORT}) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
                               nullptr, 0, D3D11_SDK_VERSION,
                               S.dev.ReleaseAndGetAddressOf(), &level,
                               S.ctx.ReleaseAndGetAddressOf());
        if (SUCCEEDED(hr)) {
            break;
        }
    }
    if (FAILED(hr)) {
        Wh_Log(L"Video wallpaper: D3D11CreateDevice failed, hr=0x%08lX",
               (unsigned long)hr);
        return false;
    }
    // Media Foundation uses the device from its own threads.
    ComPtr<ID3D10Multithread> multithread;
    if (SUCCEEDED(S.dev->QueryInterface(
            __uuidof(ID3D10Multithread), (void**)multithread.GetAddressOf()))) {
        multithread->SetMultithreadProtected(TRUE);
    }
    if (FAILED(MFCreateDXGIDeviceManager(&S.token, S.mgr.ReleaseAndGetAddressOf())) ||
        FAILED(S.mgr->ResetDevice(S.dev.Get(), S.token))) {
        Wh_Log(L"Video wallpaper: DXGI device manager failed");
        return false;
    }
    return true;
}

bool VwInitEngine() {
    VwState& S = g_vw;
    ComPtr<IMFAttributes> attrs;
    if (FAILED(MFCreateAttributes(attrs.GetAddressOf(), 3))) {
        return false;
    }
    ComPtr<VwNotify> notify;
    notify.Attach(new VwNotify(GetCurrentThreadId()));
    if (FAILED(attrs->SetUnknown(MF_MEDIA_ENGINE_CALLBACK, notify.Get())) ||
        FAILED(attrs->SetUnknown(MF_MEDIA_ENGINE_DXGI_MANAGER, S.mgr.Get())) ||
        FAILED(attrs->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT,
                                DXGI_FORMAT_B8G8R8A8_UNORM))) {
        return false;
    }
    ComPtr<IMFMediaEngineClassFactory> factory;
    HRESULT hr = CoCreateInstance(CLSID_MFMediaEngineClassFactory, nullptr,
                                  CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(factory.GetAddressOf()));
    if (SUCCEEDED(hr)) {
        hr = factory->CreateInstance(0, attrs.Get(),
                                     S.engine.ReleaseAndGetAddressOf());
    }
    if (FAILED(hr)) {
        Wh_Log(L"Video wallpaper: media engine failed, hr=0x%08lX",
               (unsigned long)hr);
        return false;
    }
    S.engine->SetLoop(TRUE);
    VwApplyAudio();
    return true;
}

bool VwEnsurePipeline() {
    VwState& S = g_vw;
    if (S.engine && S.dev) {
        return true;
    }
    S.engine.Reset();
    if (VwInitDevice() && VwInitEngine()) {
        return true;
    }
    S.engine.Reset();
    S.mgr.Reset();
    S.ctx.Reset();
    S.dev.Reset();
    return false;
}

void VwSetTimer(bool on);

void VwReleaseSurface(VwSurface& s) {
    s.rtv.Reset();
    s.target.Reset();
    s.swap.Reset();
    if (s.hwnd) {
        if (IsWindow(s.hwnd)) {
            DestroyWindow(s.hwnd);
        }
        s.hwnd = nullptr;
    }
    s.shown = false;
}

// Frees the engine, the windows and the device (the path is kept).
void VwReleaseAll() {
    VwState& S = g_vw;
    VwSetTimer(false);
    if (S.engine) {
        S.engine->Shutdown();
    }
    S.engine.Reset();
    for (VwSurface& s : S.surfaces) {
        VwReleaseSurface(s);
    }
    S.surfaces.clear();
    if (S.ctx) {
        S.ctx->ClearState();
        S.ctx->Flush();
    }
    S.ctx.Reset();
    S.mgr.Reset();
    S.dev.Reset();
    S.canPlay = S.needFirst = S.playing = false;
    S.covered = S.locked = false;
    S.suspended = false;
    S.pausedSince = 0;
    S.videoW = S.videoH = 0;
    S.lastFrameTick = S.loadTick = 0;
}

bool VwLoadSource() {
    VwState& S = g_vw;
    S.canPlay = false;
    S.playing = false;
    S.needFirst = true;
    S.videoW = S.videoH = 0;
    S.lastFrameTick = 0;
    S.loadTick = GetTickCount();
    VwSetTimer(false);
    BSTR url = SysAllocString(VwUrl(S.path).c_str());
    if (!url) {
        return false;
    }
    const HRESULT hr = S.engine->SetSource(url);
    SysFreeString(url);
    if (FAILED(hr)) {
        Wh_Log(L"Video wallpaper: SetSource failed for %s, hr=0x%08lX",
               S.path.c_str(), (unsigned long)hr);
        return false;
    }
    Wh_Log(L"Video wallpaper: loading %s", S.path.c_str());
    return true;
}

// ---- Surfaces: one window + swap chain per monitor

bool VwBuildSurface(VwSurface& s, HWND host) {
    VwState& S = g_vw;
    RECT r;
    if (!S.dev || !VwMonitorRect(s.monitor, &r)) {
        return false;
    }
    if (!host) {
        // No desktop host yet (shell still starting): wait a while before
        // falling back to a plain top-level window.
        if (++S.noHostTries < 15) {
            return false;
        }
    } else {
        S.noHostTries = 0;
    }
    // A child window must have the same DPI awareness as its parent.
    DPI_AWARENESS_CONTEXT oldContext = nullptr;
    if (host) {
        DPI_AWARENESS_CONTEXT hostContext = GetWindowDpiAwarenessContext(host);
        if (hostContext) {
            oldContext = SetThreadDpiAwarenessContext(hostContext);
        }
    }
    POINT pos{r.left, r.top};
    if (host) {
        ScreenToClient(host, &pos);
    }
    const int w = r.right - r.left, h = r.bottom - r.top;
    const DWORD style = (host ? WS_CHILD : WS_POPUP) | WS_CLIPSIBLINGS | WS_DISABLED;
    const DWORD exStyle =
        WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | (host ? 0 : WS_EX_TOOLWINDOW);
    HWND hwnd = CreateWindowExW(exStyle, kVwSurfaceClass, L"FastWallpaperVideo",
                                style, pos.x, pos.y, w, h, host, nullptr,
                                GetModuleHandle(nullptr), nullptr);
    if (oldContext) {
        SetThreadDpiAwarenessContext(oldContext);
    }
    if (!hwnd) {
        Wh_Log(L"Video wallpaper: could not create the window (%lu)", GetLastError());
        return false;
    }

    ComPtr<IDXGIDevice> dxgiDevice;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> factory;
    ComPtr<IDXGISwapChain1> swap;
    ComPtr<ID3D11Texture2D> target;
    ComPtr<ID3D11RenderTargetView> rtv;
    DXGI_SWAP_CHAIN_DESC1 sd{};
    sd.Width = w;
    sd.Height = h;
    sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    D3D11_TEXTURE2D_DESC td{};
    td.Width = w;
    td.Height = h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_RENDER_TARGET;
    const bool ok =
        SUCCEEDED(S.dev->QueryInterface(IID_PPV_ARGS(dxgiDevice.GetAddressOf()))) &&
        SUCCEEDED(dxgiDevice->GetAdapter(adapter.GetAddressOf())) &&
        SUCCEEDED(adapter->GetParent(IID_PPV_ARGS(factory.GetAddressOf()))) &&
        SUCCEEDED(factory->CreateSwapChainForHwnd(S.dev.Get(), hwnd, &sd, nullptr,
                                                  nullptr, swap.GetAddressOf())) &&
        SUCCEEDED(S.dev->CreateTexture2D(&td, nullptr, target.GetAddressOf())) &&
        SUCCEEDED(S.dev->CreateRenderTargetView(target.Get(), nullptr,
                                                rtv.GetAddressOf()));
    if (!ok) {
        Wh_Log(L"Video wallpaper: swap chain creation failed");
        DestroyWindow(hwnd);
        return false;
    }
    s.hwnd = hwnd;
    s.rect = r;
    s.size = {w, h};
    s.shown = false;
    s.swap = swap;
    s.target = target;
    s.rtv = rtv;
    SetWindowPos(hwnd, HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    Wh_Log(L"Video wallpaper: surface for monitor %d ready (%dx%d, %s)", s.monitor,
           w, h, host ? L"child of the desktop WorkerW" : L"top-level fallback");
    return true;
}

void VwAddSurface(int monitor) {
    VwState& S = g_vw;
    RECT r;
    if (!VwMonitorRect(monitor, &r)) {
        return;
    }
    for (const VwSurface& s : S.surfaces) {
        if (s.monitor == monitor) {
            return;
        }
    }
    VwSurface s;
    s.monitor = monitor;
    s.rect = r;
    VwBuildSurface(s, VwFindHost());  // if it fails, the watch timer retries
    S.surfaces.push_back(std::move(s));
}

// Once a second: rebuild windows that died (Explorer restart), changed size or
// moved to another host; keep them at the bottom.
void VwRepairSurface(VwSurface& s) {
    RECT r;
    if (!VwMonitorRect(s.monitor, &r)) {
        return;
    }
    HWND host = VwFindHost();
    const bool alive = s.hwnd && IsWindow(s.hwnd);
    const bool sizeChanged =
        alive && ((r.right - r.left) != s.size.cx || (r.bottom - r.top) != s.size.cy);
    const bool wrongParent = alive && host && GetParent(s.hwnd) != host;
    if (!alive || sizeChanged || wrongParent) {
        VwReleaseSurface(s);
        VwBuildSurface(s, host);
        return;
    }
    s.rect = r;
    POINT pos{r.left, r.top};
    if (host) {
        ScreenToClient(host, &pos);
    }
    SetWindowPos(s.hwnd, HWND_BOTTOM, pos.x, pos.y, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE);
}

// ---- Play / pause

bool VwAnyLive() {
    for (const VwSurface& s : g_vw.surfaces) {
        if (s.hwnd) {
            return true;
        }
    }
    return false;
}

bool VwShouldPause() {
    const VwState& S = g_vw;
    return S.covered || S.locked || (S.onBattery && g_vwBatteryPause.load()) ||
           !VwAnyLive() ||
           (S.resumeUntil && (LONG)(S.resumeUntil - GetTickCount()) > 0);
}

// The engine is polled twice per target frame; most polls are cheap no-ops.
void VwSetTimer(bool on) {
    VwState& S = g_vw;
    if (!S.timer) {
        return;
    }
    int ms = 0;
    if (on) {
        ms = std::max(4, 500 / std::clamp(g_vwFps.load(), 5, 120));
    }
    if (on == S.timerOn && ms == S.timerMs) {
        return;
    }
    if (on) {
        LARGE_INTEGER due;
        due.QuadPart = -10000LL * ms;
        SetWaitableTimer(S.timer, &due, ms, nullptr, nullptr, FALSE);
    } else {
        CancelWaitableTimer(S.timer);
    }
    S.timerOn = on;
    S.timerMs = ms;
}

void VwUpdatePlayback() {
    VwState& S = g_vw;
    if (!S.engine || !S.canPlay) {
        VwSetTimer(false);
        return;
    }
    // The very first frame is always shown, even if we start out paused.
    const bool pause = VwShouldPause() && !(S.needFirst && VwAnyLive());
    if (pause) {
        if (S.playing) {
            S.engine->Pause();
            S.playing = false;
        }
        VwSetTimer(false);
    } else {
        if (!S.playing) {
            S.engine->Play();
            S.playing = true;
            S.lastFrameTick = GetTickCount();  // restart the stall clock
        }
        VwSetTimer(true);
    }
}

void VwOnCanPlay() {
    VwState& S = g_vw;
    if (!S.engine) {
        return;
    }
    S.canPlay = true;
    if (!S.lastFrameTick) {
        S.lastFrameTick = GetTickCount();
    }
    DWORD w = 0, h = 0;
    if (SUCCEEDED(S.engine->GetNativeVideoSize(&w, &h)) && w && h) {
        S.videoW = w;
        S.videoH = h;
    }
    VwApplyAudio();
    VwUpdatePlayback();
}

// ---- Drawing

// The poster becomes Windows' own wallpaper under the video, so disabling the
// mod (or an Explorer restart) leaves a still of the video, not an old picture.
void VwSetStill(const VwSurface& s) {
    const std::wstring poster = VwPosterPathFor(g_vw.path);
    if (poster.empty() || !PathFileExists(poster.c_str())) {
        return;
    }
    if (_wcsicmp(CurrentWallpaperPath(s.rect).c_str(), poster.c_str()) != 0) {
        SetMonitorWallpaper(s.rect, poster.c_str());
    }
}

HRESULT VwDrawSurface(VwSurface& s) {
    VwState& S = g_vw;
    const int W = s.size.cx, H = s.size.cy;
    const int fit = g_vwFit.load();
    MFVideoNormalizedRect src = {0.0f, 0.0f, 1.0f, 1.0f};
    RECT dest = {0, 0, W, H};
    bool crop = false;
    if (S.videoW && S.videoH && W > 0 && H > 0) {
        const float va = (float)S.videoW / (float)S.videoH;
        const float wa = (float)W / (float)H;
        if (fit == 1) {  // cover: crop the video
            if (va > wa) {
                const float cw = wa / va;
                src.left = (1.0f - cw) / 2.0f;
                src.right = src.left + cw;
                crop = true;
            } else if (va < wa) {
                const float ch = va / wa;
                src.top = (1.0f - ch) / 2.0f;
                src.bottom = src.top + ch;
                crop = true;
            }
        } else if (fit == 2) {  // fit: letterbox
            const float sc = std::min((float)W / S.videoW, (float)H / S.videoH);
            const int dw = (int)(S.videoW * sc), dh = (int)(S.videoH * sc);
            dest = {(W - dw) / 2, (H - dh) / 2, (W - dw) / 2 + dw, (H - dh) / 2 + dh};
        }
    }
    if (fit == 2) {
        static const float kBlack[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        S.ctx->ClearRenderTargetView(s.rtv.Get(), kBlack);
    }
    static const MFARGB kBorder = {0, 0, 0, 0xFF};
    HRESULT hr = S.engine->TransferVideoFrame(s.target.Get(), crop ? &src : nullptr,
                                              &dest, &kBorder);
    if (FAILED(hr)) {
        return hr;
    }
    // Draw into an ordinary texture, then copy into the flip-model back buffer.
    ComPtr<ID3D11Texture2D> backBuffer;
    hr = s.swap->GetBuffer(0, IID_PPV_ARGS(backBuffer.GetAddressOf()));
    if (FAILED(hr)) {
        return hr;
    }
    S.ctx->CopyResource(backBuffer.Get(), s.target.Get());
    hr = s.swap->Present(0, 0);
    if (SUCCEEDED(hr) && !s.shown) {
        s.shown = true;
        ShowWindow(s.hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(s.hwnd, HWND_BOTTOM, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        VwSetStill(s);
    }
    return hr;
}

void VwRebuild();

void VwRenderTick() {
    VwState& S = g_vw;
    if (!S.engine || !S.canPlay || !S.playing) {
        return;
    }
    const double now = NowSeconds();
    const int fps = std::clamp(g_vwFps.load(), 5, 120);
    if (now - S.lastPresentAt < 1.0 / fps - 0.002) {
        return;  // frame-rate cap
    }
    LONGLONG pts = 0;
    if (S.engine->OnVideoStreamTick(&pts) != S_OK) {
        return;  // no new frame yet
    }
    S.lastPresentAt = now;
    S.lastFrameTick = GetTickCount();
    if (!S.videoW) {
        DWORD w = 0, h = 0;
        if (SUCCEEDED(S.engine->GetNativeVideoSize(&w, &h)) && w && h) {
            S.videoW = w;
            S.videoH = h;
        }
    }
    bool lost = false, any = false;
    for (VwSurface& s : S.surfaces) {
        if (!s.hwnd || !s.swap) {
            continue;
        }
        const HRESULT hr = VwDrawSurface(s);
        if (SUCCEEDED(hr)) {
            any = true;
        } else if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
            lost = true;
        }
    }
    if (lost) {
        Wh_Log(L"Video wallpaper: GPU device lost, rebuilding");
        VwRebuild();
        return;
    }
    if (any && S.needFirst) {
        S.needFirst = false;
        Wh_Log(L"Video wallpaper: first frame presented");
        VwUpdatePlayback();
    }
}

// ---- Housekeeping every 250 ms: covered / battery / locked, repairs, stalls

// True when apps cover every monitor the video plays on.
bool VwCovered() {
    VwState& S = g_vw;
    std::vector<RECT> mons;
    for (const VwSurface& s : S.surfaces) {
        mons.push_back(s.rect);  // (also while released: no window then)
    }
    if (mons.empty()) {
        return false;
    }
    std::vector<char> done(mons.size(), 0);
    size_t left = mons.size();
    HWND fg = GetForegroundWindow();
    HWND fgRoot = fg ? GetAncestor(fg, GA_ROOT) : nullptr;
    for (HWND h = GetTopWindow(nullptr); h && left; h = GetWindow(h, GW_HWNDNEXT)) {
        bool ours = false;
        for (const VwSurface& s : S.surfaces) {
            if (s.hwnd == h) {
                ours = true;
            }
        }
        if (ours) {
            break;
        }
        if (!IsWindowVisible(h) || IsIconic(h)) {
            continue;
        }
        wchar_t cls[16] = {};
        GetClassNameW(h, cls, ARRAYSIZE(cls));
        if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")) {
            break;  // reached the desktop: nothing above it covers the rest
        }
        const LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
        const LONG st = GetWindowLongW(h, GWL_STYLE);
        if (ex & WS_EX_TRANSPARENT) {
            continue;
        }
        if ((ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) && !(ex & WS_EX_APPWINDOW)) {
            continue;
        }
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked,
                                            sizeof(cloaked))) &&
            cloaked) {
            continue;
        }
        const bool zoomed = IsZoomed(h) != FALSE;
        if (!(zoomed || (st & (WS_CAPTION | WS_THICKFRAME)) ||
              (ex & WS_EX_APPWINDOW) || h == fgRoot)) {
            continue;  // borderless helper, not a real app window
        }
        RECT wr{};
        if (zoomed) {
            MONITORINFO mi{sizeof(mi)};
            if (!GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST),
                                 &mi)) {
                continue;
            }
            wr = mi.rcMonitor;
        } else if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS,
                                                &wr, sizeof(wr))) &&
                   !GetWindowRect(h, &wr)) {
            continue;
        }
        for (size_t i = 0; i < mons.size(); i++) {
            const RECT& m = mons[i];
            if (!done[i] && wr.left <= m.left + 4 && wr.top <= m.top + 4 &&
                wr.right >= m.right - 4 && wr.bottom >= m.bottom - 4) {
                done[i] = 1;
                left--;
            }
        }
    }
    return left == 0;
}

void VwHandleStop(int monitor);

// Windows that belong to the shell (desktop, taskbar, start menu...): having
// one of these in front doesn't count as "an app is focused".
bool VwIsShellWindow(HWND h) {
    wchar_t cls[80] = {};
    if (!GetClassNameW(h, cls, ARRAYSIZE(cls))) {
        return false;
    }
    static const PCWSTR kShell[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow", L"NotifyIconOverflowWindow",
        L"TopLevelWindowForOverflowXamlIsland", L"XamlExplorerHostIslandWindow",
        L"Shell_InputSwitchTopLevelWindow", L"FastWallpaperSwitcherPicker",
        L"FastWallpaperSwitcherDim"};
    for (PCWSTR name : kShell) {
        if (!wcscmp(cls, name)) {
            return true;
        }
    }
    return false;
}

// True when `h` is a real app window a user would say "has the focus".
// False for the shell, windows of this mod (picker, transition, video
// surface), cloaked / hidden "ghost" windows, tool windows and tiny windows.
bool VwIsRealAppWindow(HWND h) {
    if (!h || !IsWindow(h) || !IsWindowVisible(h) || IsIconic(h)) {
        return false;
    }
    if (VwIsShellWindow(h)) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId()) {
        return false;
    }
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return false;
    }
    const LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if ((ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) &&
        !(ex & WS_EX_APPWINDOW)) {
        return false;
    }
    RECT r{};
    if (!GetWindowRect(h, &r) || (r.right - r.left) < 50 ||
        (r.bottom - r.top) < 50) {
        return false;
    }
    return true;
}

// A real full-screen app or game (also borderless full-screen windows).
bool VwFullscreenApp() {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
        (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
         state == QUNS_PRESENTATION_MODE)) {
        return true;
    }
    HWND fg = GetForegroundWindow();
    if (!fg || !VwIsRealAppWindow(fg)) {
        return false;
    }
    if ((GetWindowLongW(fg, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) {
        return false;  // has a title bar: not full screen
    }
    RECT wr{};
    if (!GetWindowRect(fg, &wr)) {
        return false;
    }
    for (const VwSurface& s : g_vw.surfaces) {
        if (wr.left <= s.rect.left && wr.top <= s.rect.top &&
            wr.right >= s.rect.right && wr.bottom >= s.rect.bottom) {
            return true;
        }
    }
    return false;
}

// Any app window has the focus (not the desktop, the taskbar or the start menu).
bool VwAppFocused() {
    HWND fg = GetForegroundWindow();
    if (!fg) {
        return false;
    }
    HWND root = GetAncestor(fg, GA_ROOT);
    if (root) {
        fg = root;
    }
    return VwIsRealAppWindow(fg);
}

// Does the "when to pause" setting say the video should be paused right now?
bool VwPauseWanted() {
    switch (g_vwPauseMode.load()) {
        case 0:
            return false;
        case 2:
            return VwFullscreenApp();
        case 3:
            return VwAppFocused();
        default:
            return VwCovered();
    }
}

// Releases the media engine, the GPU device, the swap chains and the windows
// (the poster still is the Windows wallpaper under them), and trims the
// memory. The path and the monitors are kept, so VwResume can bring it back.
void VwSuspend() {
    VwState& S = g_vw;
    if (S.suspended || !S.engine || S.needFirst) {
        return;
    }
    const std::wstring poster = VwPosterPathFor(S.path);
    if (poster.empty() || !PathFileExists(poster.c_str())) {
        return;  // nothing to leave on the desktop: stay loaded
    }
    VwSetTimer(false);
    S.engine->Shutdown();
    S.engine.Reset();
    for (VwSurface& s : S.surfaces) {
        VwReleaseSurface(s);
    }
    if (S.ctx) {
        S.ctx->ClearState();
        S.ctx->Flush();
    }
    S.ctx.Reset();
    S.mgr.Reset();
    S.dev.Reset();
    S.canPlay = S.needFirst = S.playing = false;
    S.videoW = S.videoH = 0;
    S.lastFrameTick = S.loadTick = 0;
    S.pausedSince = 0;
    S.suspended = true;
    SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1);
    Wh_Log(L"Video wallpaper: paused for a while, released the engine and the GPU device");
}

void VwResume() {
    VwState& S = g_vw;
    if (!S.suspended) {
        return;
    }
    S.suspended = false;
    S.pausedSince = 0;
    S.loadRetries = 0;
    S.lastFrameTick = GetTickCount();
    Wh_Log(L"Video wallpaper: bringing the video back");
    if (!VwEnsurePipeline() || !VwLoadSource()) {
        VwHandleStop(-1);
        return;
    }
    HWND host = VwFindHost();
    for (VwSurface& s : S.surfaces) {
        VwBuildSurface(s, host);  // if it fails, the 1 s repair retries
    }
}

void VwWatch() {
    VwState& S = g_vw;
    if (S.surfaces.empty()) {
        S.lastWatchTick = 0;
        return;
    }
    {
        // This timer fires every 250 ms. If it was this late, the PC slept
        // (or hung): don't call that a stalled video, and let the system
        // settle for a few seconds before playing again.
        const DWORD tickNow = GetTickCount();
        if (S.lastWatchTick && tickNow - S.lastWatchTick > 3000) {
            S.lastFrameTick = tickNow;
            if (S.loadTick) {
                S.loadTick = tickNow;
            }
            S.resumeUntil = tickNow + 5000;
            Wh_Log(L"Video wallpaper: resumed after %lu ms, waiting before playing",
                   (unsigned long)(tickNow - S.lastWatchTick));
        }
        S.lastWatchTick = tickNow;
        if (S.resumeUntil && (LONG)(S.resumeUntil - tickNow) <= 0) {
            S.resumeUntil = 0;
        }
    }
    S.watchTicks++;
    if (S.watchTicks % 4 == 0) {  // once a second
        SYSTEM_POWER_STATUS power{};
        S.onBattery = GetSystemPowerStatus(&power) && power.ACLineStatus == 0;
        HDESK desktop = OpenInputDesktop(0, FALSE, DESKTOP_SWITCHDESKTOP);
        S.locked = desktop == nullptr;  // locked / secure desktop
        if (desktop) {
            CloseDesktop(desktop);
        }
        if (!S.suspended) {
            for (VwSurface& s : S.surfaces) {
                VwRepairSurface(s);
            }
        }
    }
    S.covered = VwPauseWanted();
    if (S.suspended) {
        // Released: come back as soon as nothing wants it paused any more.
        const bool hold =
            S.resumeUntil && (LONG)(S.resumeUntil - GetTickCount()) > 0;
        if (!S.covered && !S.locked &&
            !(S.onBattery && g_vwBatteryPause.load()) && !hold) {
            VwResume();
        }
        return;
    }
    VwUpdatePlayback();
    // Paused long enough: free the engine, the GPU device and the windows.
    const int freeAfter = g_vwFreeAfter.load();
    if (freeAfter > 0 && S.engine && S.canPlay && !S.needFirst &&
        !S.playing && VwShouldPause()) {
        if (!S.pausedSince) {
            S.pausedSince = GetTickCount();
        } else if (GetTickCount() - S.pausedSince >=
                   (DWORD)freeAfter * 1000) {
            VwSuspend();
        }
    } else {
        S.pausedSince = 0;
    }

    const DWORD now = GetTickCount();
    if (S.engine && !S.canPlay && S.loadTick && now - S.loadTick > 12000) {
        if (S.loadRetries < 2) {
            S.loadRetries++;
            Wh_Log(L"Video wallpaper: not playable after 12 s, retrying (%d/2)",
                   S.loadRetries);
            VwRebuild();
        } else {
            S.loadTick = 0;
            Wh_Log(L"Video wallpaper: giving up, the file/codec is probably not "
                   L"supported by Windows' media engine");
        }
    } else if (S.canPlay && S.playing && S.lastFrameTick &&
               now - S.lastFrameTick > 8000) {
        Wh_Log(L"Video wallpaper: playback stalled, rebuilding");
        VwRebuild();
    }
}

VOID CALLBACK VwWatchProc(HWND, UINT, UINT_PTR, DWORD) {
    VwWatch();
}

// ---- Commands (video thread)

void VwRebuild() {
    VwState& S = g_vw;
    static DWORD s_first = 0;
    static int s_count = 0;
    const DWORD now = GetTickCount();
    if (now - s_first > 60000) {
        s_first = now;
        s_count = 0;
    }
    if (++s_count > 4) {
        Wh_Log(L"Video wallpaper: rebuilding keeps failing, stopping");
        VwHandleStop(-1);
        return;
    }
    const std::wstring path = S.path;
    std::vector<int> monitors;
    for (const VwSurface& s : S.surfaces) {
        monitors.push_back(s.monitor);
    }
    VwReleaseAll();
    S.path = path;
    if (!VwEnsurePipeline() || !VwLoadSource()) {
        VwHandleStop(-1);
        return;
    }
    for (int m : monitors) {
        VwAddSurface(m);
    }
    VwPublish(false);
}

void VwHandleStart(const std::wstring& path, int monitor) {
    VwState& S = g_vw;
    if (!g_vwEnabled || !PathFileExists(path.c_str())) {
        return;
    }
    if (S.suspended) {
        VwResume();  // (bring the old one back first: keeps monitors and state right)
    }
    const bool same = S.engine && _wcsicmp(S.path.c_str(), path.c_str()) == 0;
    if (!same) {
        // A different video: monitors that had the old one lose it.
        for (VwSurface& s : S.surfaces) {
            VwReleaseSurface(s);
        }
        S.surfaces.clear();
        if (!VwEnsurePipeline()) {
            VwHandleStop(-1);
            return;
        }
        S.path = path;
        S.loadRetries = 0;
        if (!VwLoadSource()) {
            VwHandleStop(-1);
            return;
        }
    }
    VwAddSurface(monitor);
    VwPublish(true);
    VwUpdatePlayback();
}

void VwHandleStop(int monitor) {
    VwState& S = g_vw;
    for (size_t i = S.surfaces.size(); i-- > 0;) {
        if (monitor < 0 || S.surfaces[i].monitor == monitor) {
            VwReleaseSurface(S.surfaces[i]);
            S.surfaces.erase(S.surfaces.begin() + i);
        }
    }
    if (S.surfaces.empty()) {
        VwReleaseAll();  // no monitor left: free the engine and the GPU device
        S.path.clear();
        Wh_Log(L"Video wallpaper: stopped");
    }
    VwPublish(true);
    VwUpdatePlayback();
}

// ---- The thread

DWORD WINAPI VwThreadProc(LPVOID parameter) {
    HANDLE ready = (HANDLE)parameter;
    VwState& S = g_vw;
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    MSG msg;
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // creates the queue
    const bool mf = SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_FULL));
    WNDCLASSW wc{};
    wc.lpfnWndProc = VwSurfaceProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = kVwSurfaceClass;
    const bool cls = RegisterClassW(&wc) != 0;
    S.timer = CreateWaitableTimerExW(nullptr, nullptr,
                                     CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                     TIMER_ALL_ACCESS);
    if (!S.timer) {
        S.timer = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
    }
    const bool good = mf && cls && S.timer;
    if (good) {
        g_vwThreadId = GetCurrentThreadId();
    } else {
        Wh_Log(L"Video wallpaper: thread setup failed (mf=%d class=%d timer=%d)",
               mf, cls, S.timer != nullptr);
    }
    SetEvent(ready);
    if (good && g_unloading) {
        PostQuitMessage(0);
    }
    for (bool running = good; running;) {
        const DWORD w =
            MsgWaitForMultipleObjects(1, &S.timer, FALSE, INFINITE, QS_ALLINPUT);
        if (w == WAIT_OBJECT_0) {
            VwRenderTick();
        }
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }
            if (!msg.hwnd) {
                if (msg.message == kVwMsgStart) {
                    std::unique_ptr<std::wstring> path((std::wstring*)msg.lParam);
                    VwHandleStart(*path, (int)(LONG_PTR)msg.wParam);
                    continue;
                }
                if (msg.message == kVwMsgStop) {
                    VwHandleStop((int)(LONG_PTR)msg.wParam);
                    continue;
                }
                if (msg.message == kVwMsgEngine) {
                    const DWORD event = (DWORD)msg.wParam;
                    if (event == MF_MEDIA_ENGINE_EVENT_CANPLAY ||
                        event == MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA) {
                        VwOnCanPlay();
                    } else if (event == MF_MEDIA_ENGINE_EVENT_ERROR) {
                        Wh_Log(L"Video wallpaper: media engine error %ld",
                               (long)msg.lParam);
                    }
                    continue;
                }
                if (msg.message == kVwMsgSettings) {
                    if (!g_vwEnabled) {
                        // (Switched off: stop, but remember the video.)
                        VwReleaseAll();
                        S.path.clear();
                        VwPublish(false);
                    } else {
                        VwApplyAudio();
                        VwUpdatePlayback();
                    }
                    continue;
                }
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    g_vwThreadId = 0;
    VwWatchEnable(false);
    VwReleaseAll();  // (the remembered video stays in the settings)
    g_vwActive = 0;
    if (S.timer) {
        CloseHandle(S.timer);
        S.timer = nullptr;
    }
    if (cls) {
        UnregisterClassW(kVwSurfaceClass, GetModuleHandle(nullptr));
    }
    if (mf) {
        MFShutdown();
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

bool VwEnsureThread() {
    if (g_unloading) {
        return false;
    }
    AcquireSRWLockExclusive(&g_vwLock);
    bool ok = g_vwThreadId != 0;
    if (!ok) {
        HANDLE ready = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        if (ready) {
            HANDLE thread =
                CreateThread(nullptr, 0, VwThreadProc, ready, 0, nullptr);
            if (thread) {
                CloseHandle(thread);
                if (WaitForSingleObject(ready, 10000) == WAIT_OBJECT_0) {
                    CloseHandle(ready);
                }
                ok = g_vwThreadId != 0;
            } else {
                CloseHandle(ready);
            }
        }
    }
    ReleaseSRWLockExclusive(&g_vwLock);
    return ok;
}

// ---- Public API (any thread)

void VwStart(const std::wstring& path, int monitor) {
    if (!g_vwEnabled || !VwEnsureThread()) {
        return;
    }
    auto* copy = new std::wstring(path);
    if (!PostThreadMessage(g_vwThreadId, kVwMsgStart, (WPARAM)(LONG_PTR)monitor,
                           (LPARAM)copy)) {
        delete copy;
    }
}

void VwStop(int monitor) {
    const DWORD tid = g_vwThreadId;
    if (tid) {
        PostThreadMessage(tid, kVwMsgStop, (WPARAM)(LONG_PTR)monitor, 0);
    }
}

// Mod start: bring back the video that was playing last time.
void VwRestore() {
    if (!g_vwEnabled) {
        return;
    }
    const std::wstring path = GetStoredString(L"vwPath");
    const int mask = UserGetInt(L"vwMask", 0);
    if (path.empty() || !mask || !PathFileExists(path.c_str())) {
        return;
    }
    for (int i = 0; i < 31; i++) {
        if (mask & (1 << i)) {
            VwStart(path, i);
        }
    }
}

// Settings page changed (main thread).
void VwSettingsChanged() {
    const DWORD tid = g_vwThreadId;
    if (tid) {
        PostThreadMessage(tid, kVwMsgSettings, 0, 0);
    }
    if (g_vwEnabled && !VwIsActive()) {
        VwRestore();  // (just switched on: bring the video back)
    }
}

void VwShutdown() {
    const DWORD tid = g_vwThreadId;
    if (tid) {
        PostThreadMessage(tid, WM_QUIT, 0, 0);
    }
}

// ---------------------------------------------------------------------------
// The picture as Windows will show it on a monitor of `size`
// ---------------------------------------------------------------------------

// What part of the scaled picture is shown (and so how big it is on the
// monitor): cut to the monitor if bigger, whole if smaller. Horizontally the
// cut is in the middle. For a filling picture ("Fill" / "Span") Windows keeps
// a third of the cut height above and two thirds below (measured on
// Windows 11), so the crop must do the same or the transition picture sits
// higher than the real wallpaper.
WICRect WallpaperCut(UINT scaledWidth,
                     UINT scaledHeight,
                     SIZE size,
                     DESKTOP_WALLPAPER_POSITION position) {
    const UINT w = std::min<UINT>(scaledWidth, (UINT)size.cx);
    const UINT h = std::min<UINT>(scaledHeight, (UINT)size.cy);
    const bool fills = position == DWPOS_FILL || position == DWPOS_SPAN;
    WICRect rect;
    rect.X = (INT)((scaledWidth - w) / 2);
    rect.Y = (INT)std::lround((scaledHeight - h) / (fills ? 3.0 : 2.0));
    rect.Width = (INT)w;
    rect.Height = (INT)h;
    return rect;
}

// The picture as Windows will show it on a monitor of `size`, by its
// wallpaper position: cut to fill it ("Fill"; "Span" too), whole inside it
// ("Fit"), stretched, or at its own size in the middle ("Center", "Tile");
// turned as the photo says (its EXIF orientation). `place` gets where it
// goes on the monitor.
ComPtr<IWICBitmapSource> LoadWallpaperPicture(
    IWICImagingFactory* wic,
    PCWSTR path,
    SIZE size,
    DESKTOP_WALLPAPER_POSITION position,
    D2D1_RECT_F* place) {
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
        SUCCEEDED(metadata->GetMetadataByName(L"/app1/ifd/{ushort=274}",
                                              &value)) &&
        value.vt == VT_UI2) {
        const WICBitmapTransformOptions turn =
            value.uiVal == 3   ? WICBitmapTransformRotate180
            : value.uiVal == 6 ? WICBitmapTransformRotate90
            : value.uiVal == 8 ? WICBitmapTransformRotate270
                               : WICBitmapTransformRotate0;
        ComPtr<IWICBitmapFlipRotator> rotator;
        if (turn != WICBitmapTransformRotate0 &&
            SUCCEEDED(wic->CreateBitmapFlipRotator(rotator.GetAddressOf())) &&
            SUCCEEDED(rotator->Initialize(source.Get(), turn))) {
            ComPtr<IWICBitmapSource> rotated;
            rotator.As(&rotated);
            source = rotated;
        }
    }
    PropVariantClear(&value);
    // GIF frames are palette-based: turn frame 0 into plain 32-bit colour.
    {
        GUID container{};
        if (SUCCEEDED(decoder->GetContainerFormat(&container)) &&
            container == GUID_ContainerFormatGif) {
            ComPtr<IWICFormatConverter> gif;
            if (SUCCEEDED(wic->CreateFormatConverter(gif.GetAddressOf())) &&
                SUCCEEDED(gif->Initialize(source.Get(),
                                          GUID_WICPixelFormat32bppPBGRA,
                                          WICBitmapDitherTypeNone, nullptr, 0,
                                          WICBitmapPaletteTypeMedianCut))) {
                ComPtr<IWICBitmapSource> converted;
                gif.As(&converted);
                source = converted;
            }
        }
    }
    UINT width = 0, height = 0;
    if (!source || FAILED(source->GetSize(&width, &height)) || !width ||
        !height) {
        return nullptr;
    }
    const double fill = std::max((double)size.cx / width,
                                 (double)size.cy / height);
    const double fit = std::min((double)size.cx / width,
                                (double)size.cy / height);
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
            scaledWidth =
                std::max<UINT>(size.cx, (UINT)std::ceil(width * fill));
            scaledHeight =
                std::max<UINT>(size.cy, (UINT)std::ceil(height * fill));
            break;
    }
    const WICRect crop =
        WallpaperCut(scaledWidth, scaledHeight, size, position);
    const UINT shownWidth = crop.Width;
    const UINT shownHeight = crop.Height;
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICBitmapClipper> clipper;
    ComPtr<IWICFormatConverter> converter;
    if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
        FAILED(scaler->Initialize(source.Get(), scaledWidth, scaledHeight,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
        FAILED(clipper->Initialize(scaler.Get(), &crop)) ||
        FAILED(wic->CreateFormatConverter(converter.GetAddressOf())) ||
        FAILED(converter->Initialize(clipper.Get(),
                                     GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeMedianCut))) {
        return nullptr;
    }
    const float left = (size.cx - (float)shownWidth) / 2;
    const float top = (size.cy - (float)shownHeight) / 2;
    *place = {left, top, left + shownWidth, top + shownHeight};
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

    bool Create(ID2D1Factory* factory) {
        const D2D1_RENDER_TARGET_PROPERTIES props =
            D2D1::RenderTargetProperties(
                D2D1_RENDER_TARGET_TYPE_DEFAULT,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                0, 0, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
        if (FAILED(factory->CreateDCRenderTarget(&props,
                                                 target.GetAddressOf()))) {
            return false;
        }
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
            void* bits = nullptr;
            dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr,
                                   0);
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
        UpdateLayeredWindow(window, nullptr, &position, &sz, dc, &source, 0,
                            &blend, ULW_ALPHA);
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
// Looking at the screen, to know when Windows shows the new wallpaper
// ---------------------------------------------------------------------------

// What's on the monitor's screen, shrunk to a few pixels (a window excluded
// from captures isn't in it): to see when Windows shows a new wallpaper.
constexpr int kScreenSampleWidth = 48;
constexpr int kScreenSampleHeight = 27;

std::vector<DWORD> SampleScreen(const RECT& monitor) {
    std::vector<DWORD> pixels;
    HDC screen = GetDC(nullptr);
    HDC dc = screen ? CreateCompatibleDC(screen) : nullptr;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), kScreenSampleWidth,
                      -kScreenSampleHeight, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP bitmap = dc ? CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits,
                                           nullptr, 0)
                        : nullptr;
    if (bitmap) {
        HGDIOBJ old = SelectObject(dc, bitmap);
        SetStretchBltMode(dc, HALFTONE);
        if (StretchBlt(dc, 0, 0, kScreenSampleWidth, kScreenSampleHeight,
                       screen, monitor.left, monitor.top,
                       monitor.right - monitor.left,
                       monitor.bottom - monitor.top, SRCCOPY)) {
            GdiFlush();
            pixels.assign((const DWORD*)bits,
                          (const DWORD*)bits +
                              kScreenSampleWidth * kScreenSampleHeight);
        }
        SelectObject(dc, old);
        DeleteObject(bitmap);
    }
    if (dc) {
        DeleteDC(dc);
    }
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    return pixels;
}

// Copies what is on a monitor's screen right now (every visible window, icon
// and widget) as opaque pixels. Used as the cover when the old wallpaper is a
// live one (there is no file to read it from).
bool CaptureMonitor(const RECT& monitor, std::vector<uint32_t>* out) {
    const int W = monitor.right - monitor.left;
    const int H = monitor.bottom - monitor.top;
    if (W <= 0 || H <= 0) {
        return false;
    }
    bool ok = false;
    HDC screen = GetDC(nullptr);
    HDC dc = screen ? CreateCompatibleDC(screen) : nullptr;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP bitmap = dc ? CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits,
                                           nullptr, 0)
                        : nullptr;
    if (bitmap && bits) {
        HGDIOBJ old = SelectObject(dc, bitmap);
        ok = BitBlt(dc, 0, 0, W, H, screen, monitor.left, monitor.top,
                    SRCCOPY | CAPTUREBLT) != FALSE;
        GdiFlush();
        if (ok) {
            out->assign((const uint32_t*)bits,
                        (const uint32_t*)bits + (size_t)W * H);
            for (uint32_t& p : *out) {
                p |= 0xFF000000u;
            }
        }
        SelectObject(dc, old);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    if (dc) {
        DeleteDC(dc);
    }
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    return ok;
}

// Whether two pixels differ by more than `threshold` in a color.
bool PixelDiffers(DWORD a, DWORD b, int threshold) {
    for (int shift : {0, 8, 16}) {
        if (std::abs((int)((a >> shift) & 0xFF) - (int)((b >> shift) & 0xFF)) >
            threshold) {
            return true;
        }
    }
    return false;
}

// How many of two samples' pixels differ by more than `threshold` in a
// color.
int SampleChanges(const std::vector<DWORD>& a,
                  const std::vector<DWORD>& b,
                  int threshold) {
    int changes = 0;
    for (size_t i = 0; i < a.size() && i < b.size(); i++) {
        changes += PixelDiffers(a[i], b[i], threshold);
    }
    return changes;
}

// Whether the screen (`now`) shows the new picture as the transition's
// window showed it (`wanted`), at the pixels where it differs from the old
// wallpaper (`places`): all of them but a few (a video or a moving window
// there). In between, Windows is still bringing it in (its own fade and
// zoom).
bool SampleShows(const std::vector<DWORD>& now,
                 const std::vector<DWORD>& wanted,
                 const std::vector<size_t>& places) {
    size_t off = 0;
    for (size_t i : places) {
        if (i >= now.size() || i >= wanted.size() ||
            PixelDiffers(now[i], wanted[i], 40)) {
            off++;
        }
    }
    return off * 10 <= places.size();
}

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

constexpr int kInkT = 1023;      // reveal times go 0..kInkT
constexpr int kInkFeather = 3;   // soft edge of the reveal, in those units
// Subject mode only:
constexpr int kInkWetTrail = 48;           // how long fresh ink stays darker behind the front
constexpr float kInkSubjectDone = 0.64f;   // the subject is fully filled in by this share of the time
constexpr float kInkOutsideStart = 0.46f;  // the background starts flooding here (a beat after the subject)
constexpr int kDx8[8] = {-1, -1, 0, 1, 1, 1, 0, -1};  // clockwise from West
constexpr int kDy8[8] = {0, -1, -1, -1, 0, 1, 1, 1};

struct InkLine {
    std::vector<D2D1_POINT_2F> pts;  // the outline, smoothed
};

float InkHash(int x, int y, unsigned seed) {
    unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u +
                 seed * 2246822519u;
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
                                               py * scale + o * 9.1f,
                                               seed + o * 101u);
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
        for (float& v : grid) {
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
        const float* r0 = &grid[(size_t)iy * gw + ix];
        const float* r1 = r0 + gw;
        const float a = r0[0] + (r0[1] - r0[0]) * tx;
        const float b = r1[0] + (r1[1] - r1[0]) * tx;
        return a + (b - a) * ty;
    }
};

// Distance to the nearest seed (d == 0), carrying that seed's value `u`
// along (two-pass chamfer).
void InkChamfer(int W, int H, std::vector<float>& d, std::vector<float>& u) {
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
bool InkBuildSubject(const std::vector<uint8_t>& mask,
                     SIZE size,
                     const InkNoise& noise,
                     std::vector<uint16_t>* T,
                     std::vector<InkLine>* lines) {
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
            const bool edge = (x > 0 && !at(x - 1, y)) ||
                              (x < W - 1 && !at(x + 1, y)) ||
                              (y > 0 && !at(x, y - 1)) ||
                              (y < H - 1 && !at(x, y + 1));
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
            for (const POINT& p : trace) {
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
              [](const auto& a, const auto& b) { return a.size() > b.size(); });
    if (runs.size() > 16) {
        runs.resize(16);
    }

    // Each outline: where along it (0..1) every pixel of it is (for the
    // ribbon's timing), and a smoothed, thinned copy to draw as the pencil.
    for (const auto& r : runs) {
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
    const float halfW = std::max(
        2.0f, std::max(9.0f, 0.016f * minDim) * (g_inkRibbon / 100.0f));  // marker half width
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
            const float edge = halfW * (1.0f + 0.45f * n);  // ragged ribbon
            float tm;
            if (a <= edge) {
                tm = 0.05f + 0.27f * uu[i] + 0.04f * (a / edge);
            } else {
                const float eff = a + n * (8.0f + 0.16f * a);  // ragged bleed
                if (mask[i]) {
                    // Inside the subject: floods from the outline inward,
                    // fast at first, slowing toward the middle.
                    const float k =
                        std::clamp((eff - halfW) / spanIn, 0.0f, 1.0f);
                    const float e = 1.0f - (1.0f - k) * (1.0f - k);
                    tm = 0.34f + (kInkSubjectDone - 0.34f) * e;
                } else {
                    // Outside: after a short beat, spreads over the rest.
                    const float k =
                        std::clamp((eff - halfW) / span, 0.0f, 1.0f);
                    tm = kInkOutsideStart + (0.97f - kInkOutsideStart) * k;
                }
            }
            (*T)[i] = (uint16_t)std::clamp((int)std::lround(tm * kInkT), 0,
                                           kInkT);
        }
    }
    return true;
}

// No-subject mode: 5-8 drops pop up (a few moments apart) and swell with a
// rough edge; where they meet, the nearest one wins, so they merge.
void InkBuildSplatter(SIZE size,
                      const InkNoise& noise,
                      std::vector<uint16_t>* T) {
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
            for (const Drop& o : drops) {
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
            for (const Drop& d : drops) {
                const float dx = (float)x - d.x;
                const float dy = (float)y - d.y;
                const float dist = std::sqrt(dx * dx + dy * dy);
                const float n = noise.At(InkMirror((float)x + d.ox, Wf),
                                         InkMirror((float)y + d.oy, Hf));
                const float eff = dist + n * (0.5f * d.r0 + 0.2f * dist);
                const float v =
                    d.delay + std::max(0.0f, eff - d.r0) / d.speed;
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

// ---- Live reveal helpers (premultiplied pixels) ----
// With a live Wallpaper Engine wallpaper the "new picture" is not drawn at all:
// the old picture covers the screen, and the transition makes the cover
// see-through where the new wallpaper has arrived.

// A premultiplied pixel with every channel (alpha too) scaled by k = 0..255.
inline uint32_t LiveScale(uint32_t p, unsigned k) {
    if (k >= 255) {
        return p;
    }
    if (k == 0) {
        return 0;
    }
    auto ch = [&](int shift) {
        return (((p >> shift) & 255u) * k + 127u) / 255u;
    };
    return (ch(24) << 24) | (ch(16) << 16) | (ch(8) << 8) | ch(0);
}

// `top` over `bottom`, both premultiplied.
inline uint32_t LiveOver(uint32_t top, uint32_t bottom) {
    const unsigned k = 255u - (top >> 24);
    if (k == 255u) {
        return bottom;
    }
    if (k == 0) {
        return top;
    }
    auto ch = [&](int shift) {
        return std::min(255u, ((top >> shift) & 255u) +
                                  ((((bottom >> shift) & 255u) * k + 127u) /
                                   255u));
    };
    return (ch(24) << 24) | (ch(16) << 16) | (ch(8) << 8) | ch(0);
}

// Ink, live: `s` is the cover's pixel, `a` (0..255) how much of the new
// wallpaper shows there, `rim` the faint bright edge, `wet` fresh dark ink.
inline uint32_t InkLivePixel(uint32_t s, unsigned a, unsigned rim, unsigned wet) {
    uint32_t px = a >= 255 ? 0u : LiveScale(s, 255u - a);
    if (wet && a) {
        const unsigned dark = (wet * a * 72u) / 65025u;
        if (dark) {
            px = LiveOver(dark << 24, px);
        }
    }
    if (rim) {
        px = LiveOver((rim << 24) | (rim << 16) | (rim << 8) | rim, px);
    }
    return px;
}

struct InkAnim {
    SIZE size{};
    bool subject = false;
    bool live = false;  // live reveal: `src` is the cover, alpha is inverted
    std::vector<uint32_t> src;     // the new picture on the monitor (opaque)
    std::vector<uint32_t> frame;   // what is shown now (premultiplied)
    std::vector<uint32_t> order;   // pixels sorted by reveal time
    std::vector<uint32_t> bstart;  // where each reveal time starts in `order`
    std::vector<InkLine> lines;
    uint8_t alphaLut[2 * kInkFeather + 1] = {};
    uint8_t rimLut[2 * kInkFeather + 1] = {};
    uint8_t wetLut[kInkWetTrail + 1] = {};
    int lastP = -kInkFeather - 1;
    ID2D1Factory* factory = nullptr;
    ComPtr<ID2D1Bitmap> reveal;
    ComPtr<ID2D1StrokeStyle> stroke;

    // The heavy part (no drawing): the picture's pixels, the subject's
    // outline and every pixel's reveal time.
    bool Prepare(IWICImagingFactory* wic,
                 IWICBitmapSource* picture,
                 const D2D1_RECT_F& pictureRect,
                 SIZE monitorSize,
                 COLORREF background,
                 DESKTOP_WALLPAPER_POSITION position,
                 const std::wstring& subjectPath) {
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
        if (FAILED(picture->CopyPixels(nullptr, pw * 4,
                                       (UINT)(px.size() * 4),
                                       (BYTE*)px.data()))) {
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
        if (g_unloading) return false;
        std::vector<uint16_t> T;
        subject = false;
        if (!subjectPath.empty()) {
            D2D1_RECT_F place{};
            ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
                wic, subjectPath.c_str(), size, position, &place);
            UINT sw = 0, sh = 0;
            if (pic && SUCCEEDED(pic->GetSize(&sw, &sh)) && sw && sh) {
                std::vector<uint32_t> sp((size_t)sw * sh);
                if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4,
                                              (UINT)(sp.size() * 4),
                                              (BYTE*)sp.data()))) {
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
                            if (dx >= 0 && dx < W &&
                                (sp[(size_t)y * sw + x] >> 24) >= 128) {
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
        if (!subject) {
            if (g_unloading) return false;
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
        if (live) {
            frame = src;  // the cover, until the ink reveals what is under it
        } else {
            frame.assign(N, 0);
        }
        lastP = -kInkFeather - 1;
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target, ID2D1Factory* f) {
        factory = f;
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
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
            D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND,
                                        D2D1_LINE_JOIN_ROUND),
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
    void DrawSketch(ID2D1DCRenderTarget* target, float t) {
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
        for (const InkLine& line : lines) {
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
                brush->SetColor(k < 2 ? D2D1::ColorF(0.62f, 0.86f, 1.0f,
                                                     alphas[k] * fade)
                                      : D2D1::ColorF(1, 1, 1, alphas[k] * fade));
                target->DrawGeometry(geometry.Get(), brush.Get(), widths[k],
                                     stroke.Get());
            }
            if (f < 1) {
                const D2D1_POINT_2F head = line.pts[count - 1];
                brush->SetColor(D2D1::ColorF(0.62f, 0.86f, 1.0f,
                                             std::min(1.0f, 0.35f * glowK) * fade));
                target->FillEllipse(
                    D2D1::Ellipse(head, 8 * sc * lineK, 8 * sc * lineK),
                    brush.Get());
                brush->SetColor(D2D1::ColorF(1, 1, 1, alphas[2] * fade));
                target->FillEllipse(
                    D2D1::Ellipse(head, std::max(1.2f, 3 * sc * lineK),
                                  std::max(1.2f, 3 * sc * lineK)),
                    brush.Get());
            }
        }
    }

    // t: 0..1 through the transition. Draws into the (already begun) target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal) {
            return;
        }
        const float t = (float)std::clamp(time, 0.0, 1.0);
        // (The drops slow down as they merge; the subject's phases are linear.)
        const float prog = subject ? t : 1 - std::pow(1 - t, 1.15f);
        const int P = (int)std::lround(prog * (kInkT + 2 * kInkFeather)) -
                      kInkFeather;
        // Subject mode: pixels just behind the front are redrawn each frame
        // a bit darker (wet ink) and settle to their real colours. The wet
        // look is gone by the end.
        const int trail = subject ? kInkWetTrail : 0;
        const float wetFade =
            1.0f - std::clamp((t - 0.90f) / 0.10f, 0.0f, 1.0f);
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
                if (live) {
                    frame[idx] = InkLivePixel(src[idx], a, rim, wet);
                    continue;
                }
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
                             (mix((s >> 16) & 255) << 16) |
                             (mix((s >> 8) & 255) << 8) | mix(s & 255);
            }
        }
        lastP = P;
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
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
constexpr float kSlashTiltDeg = 20.0f;    // lean of the cuts from vertical
constexpr double kSlashStagger = 0.085;   // start delay between neighbours
constexpr float kSlashLift = 0.10f;       // how far a strip comes forward
constexpr float kSlashGap = 0.16f;        // how much a lifted strip narrows
constexpr float kSlashShade = 0.50f;      // darkness when edge-on
constexpr uint32_t kSlashVoid = 0xFF07080Au;  // the near-black behind

// Blend of two opaque/premultiplied pixels, t = 0..256 (two channels a time).
inline uint32_t SlashLerp(uint32_t a, uint32_t b, uint32_t t) {
    const uint32_t rb = (((a & 0x00FF00FFu) * (256 - t) +
                          (b & 0x00FF00FFu) * t) >> 8) & 0x00FF00FFu;
    const uint32_t ag = (((a >> 8) & 0x00FF00FFu) * (256 - t) +
                         ((b >> 8) & 0x00FF00FFu) * t) & 0xFF00FF00u;
    return rb | ag;
}

// Darkens an opaque pixel, sh = 0..256.
inline uint32_t SlashShadeColor(uint32_t c, uint32_t sh) {
    const uint32_t rb = (((c & 0x00FF00FFu) * sh) >> 8) & 0x00FF00FFu;
    const uint32_t g = ((((c >> 8) & 0xFFu) * sh) >> 8) & 0xFFu;
    return 0xFF000000u | rb | (g << 8);
}

// Bilinear sample at (x, y), in pixel-centre coordinates.
inline uint32_t SlashSample(const uint32_t* img, int W, int H, float x,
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
    const uint32_t* r0 = img + (size_t)y0 * W;
    const uint32_t* r1 = img + (size_t)y1 * W;
    return SlashLerp(SlashLerp(r0[x0], r0[x1], fx),
                     SlashLerp(r1[x0], r1[x1], fx), fy);
}

struct SlashAnim {
    SIZE size{};
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    float F = 1;        // camera distance
    float half = 0;     // half the screen's extent across the strips
    float stripW = 0;
    float cosP = 1, sinP = 0;  // the strips' across-direction n = (cosP, sinP)
    bool live = false;  // live reveal: old picture is the cover, new faces / gaps are see-through
    ComPtr<ID2D1Bitmap> reveal;

    // A picture placed on the monitor (what Windows would show), opaque.
    static bool Compose(IWICBitmapSource* picture,
                        const D2D1_RECT_F& rect,
                        SIZE size,
                        uint32_t bg,
                        std::vector<uint32_t>* out) {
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
                                       (BYTE*)px.data()))) {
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
                    (*out)[(size_t)dy * W + dx] =
                        px[(size_t)y * pw + x] | 0xFF000000u;
                }
            }
        }
        return true;
    }

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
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
        if (live) {
            // The new face is see-through: the real running wallpaper shows there.
            std::fill(newPx.begin(), newPx.end(), 0u);
        }
        frame.assign(newPx.size(), live ? 0u : kSlashVoid);
        const float phi = kSlashTiltDeg * 3.14159265f / 180.0f;
        cosP = std::cos(phi);
        sinP = std::sin(phi);
        half = 0.5f * ((float)W * cosP + (float)H * sinP);
        stripW = 2 * half / kSlashStrips;
        F = 1.7f * (float)std::min(W, H);
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
        const float hw = stripW * 0.5f + 1.5f;  // (a little overlap: no seams)
        const uint32_t* src = (useNew ? newPx : oldPx).data();
        for (int y = 0; y < H; y++) {
            const float base = (y + 0.5f - Cy) * sinP;
            const int x0 = std::max(
                0, (int)std::floor((a - hw - 1 - base) / cosP + Cx - 0.5f));
            const int x1 = std::min(
                W - 1, (int)std::ceil((a + hw + 1 - base) / cosP + Cx - 0.5f));
            uint32_t* row = frame.data() + (size_t)y * W;
            const uint32_t* srow = src + (size_t)y * W;
            for (int x = x0; x <= x1; x++) {
                const float q = (x + 0.5f - Cx) * cosP + base;
                const float cov = 0.5f + hw - std::fabs(q - a);
                if (cov <= 0) {
                    continue;
                }
                row[x] = cov >= 1.0f
                             ? srow[x]
                             : SlashLerp(row[x], srow[x],
                                         (uint32_t)(cov * 256.0f));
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
        auto qAt = [&](float u) {
            return F * (a + u * c) / (F - L - u * sn);
        };
        const float q1 = qAt(-hw), q2 = qAt(hw);
        const float qmin = std::min(q1, q2) - 2;
        const float qmax = std::max(q1, q2) + 2;
        const uint32_t* src = (back ? newPx : oldPx).data();
        const float nx = cosP, ny = sinP, dx = -sinP, dy = cosP;
        for (int y = 0; y < H; y++) {
            const float ys = y + 0.5f - Cy;
            const float base = ys * sinP;
            const int x0 = std::max(
                0, (int)std::floor((qmin - base) / cosP + Cx - 0.5f));
            const int x1 = std::min(
                W - 1, (int)std::ceil((qmax - base) / cosP + Cx - 0.5f));
            uint32_t* row = frame.data() + (size_t)y * W;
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
                const float zd = F - L - u * sn;  // distance to the camera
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
                const float sh = std::clamp(
                    shadeBase + 0.14f * (u / hwBase) * sn, 0.15f, 1.0f);
                const uint32_t sh256 = (uint32_t)(sh * 256.0f);
                if (live && back) {
                    // Back face = the live wallpaper seen through, only dimmed a bit
                    // when the strip is turned edge-on (premultiplied black).
                    col = ((256u - std::min(sh256, 256u)) * 7u / 10u) << 24;
                } else if (sh256 < 256) {
                    col = SlashShadeColor(col, sh256);
                }
                row[x] = cov >= 1.0f
                             ? col
                             : SlashLerp(row[x], col, (uint32_t)(cov * 256.0f));
            }
        }
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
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
            poses[k] = {k, (float)(up * (1 - drop)),
                        (float)(3.14159265 * flip), tau <= 0 || tau >= 1,
                        tau >= 1};
        }
        // The ones nearest the camera last.
        std::stable_sort(poses, poses + kSlashStrips,
                         [](const Pose& a, const Pose& b) {
                             return a.lift < b.lift;
                         });
        std::fill(frame.begin(), frame.end(), live ? 0u : kSlashVoid);
        for (const Pose& p : poses) {
            if (p.idle) {
                DrawFlat(p.k, p.newFace);
            } else {
                DrawLifted(p.k, p.lift, p.theta);
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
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
constexpr float kWhipTiltDeg = -9.0f;  // roll of the pulled-back plane
constexpr float kWhipPull = 0.22f;     // pull back (share of camera distance)
constexpr float kWhipGap = 0.10f;      // spread between strips (share of width)
constexpr float kWhipStep = 0.055f;    // up / down stagger (share of height)
constexpr float kWhipShade = 0.45f;    // darkness when a strip is edge-on
constexpr double kWhipSpin = 3.14159265358979 * 2;  // 360 degrees
constexpr double kWhipSpinFrom = 0.17;    // the spin's window (share of time)
constexpr double kWhipSpinTo = 0.80;
constexpr double kWhipSpinStagger = 0.0028;  // delay between neighbours
constexpr uint32_t kWhipDark = 0xFF0A0B0Eu;
constexpr uint32_t kWhipLight = 0xFFE6DDCCu;

struct WhipStripState {
    float c = 1, sn = 0;     // cos / sin of the strip's spin
    float xc = 0;            // centre of the strip in the flat picture
    float dk = 0;            // its up / down step
    float shade = 1;         // 1 = facing the camera
    float zc = 0;            // depth of its centre (painter's order)
    bool frontNew = false;   // its front face already shows the new picture
    float cx[4] = {}, cy[4] = {};  // corners on the screen (from the centre)
    float ymin = 0, ymax = 0;
    bool wide = false;       // a corner is too close to the camera
};

struct WhipFrame {
    WhipStripState st[kWhipStrips];
    int order[kWhipStrips] = {};
    float F = 1, M0 = 1, cosR = 1, sinR = 0, g = 0, ov = 0;
};

struct WhipAnim;
DWORD WINAPI WhipWorker(LPVOID parameter);

struct WhipJob {
    WhipAnim* self;
    int y0, y1;
    const WhipFrame* frame;
};

struct WhipAnim {
    SIZE size{};
    std::vector<uint32_t> oldPx, newPx, frame;
    uint32_t voidColor = kWhipDark;
    bool live = false;
    float F = 1;
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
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
        if (live) std::fill(newPx.begin(), newPx.end(), 0u);
        frame.assign(newPx.size(), voidColor);
        F = 0.9f * (float)W;  // camera distance: strong perspective
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
    void RenderRows(int y0, int y1, const WhipFrame& f) {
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
            const WhipStripState& s = f.st[f.order[oi]];
            const bool back = s.c <= 0;
            const uint32_t* src = (back || s.frontNew ? newPx : oldPx).data();
            const float cAbs = std::max(std::fabs(s.c), 0.05f);
            for (int y = y0; y < y1; y++) {
                const float sy = y + 0.5f - Cy;
                int xa = 0, xb = W - 1;
                if (!s.wide) {
                    if (sy < s.ymin - 2 || sy > s.ymax + 2) {
                        continue;
                    }
                    const float se =
                        std::clamp(sy, s.ymin, s.ymax - 0.001f);
                    float lo = 1e9f, hi = -1e9f;
                    for (int e = 0; e < 4; e++) {
                        const float ax = s.cx[e], ay = s.cy[e];
                        const float bx = s.cx[(e + 1) & 3];
                        const float by = s.cy[(e + 1) & 3];
                        if ((ay <= se && by > se) || (by <= se && ay > se)) {
                            const float xx = ax + (bx - ax) * (se - ay) /
                                                     (by - ay);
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
                uint32_t* row = frame.data() + (size_t)y * W;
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
                        continue;  // behind the camera, or edge-on
                    }
                    const float Qx = m * ax;
                    const float Qy = m * ay;
                    const float Qz = f.M0 - m * f.F;
                    const float u = Qx * s.c - Qz * s.sn;
                    const float lx = u - s.xc * f.g;  // along the picture
                    const float ly = Qy - s.dk;       // down the picture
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
                    const float tx = std::clamp(back ? Cx - lx : Cx + lx,
                                                0.0f, W - 0.001f);
                    const float ty = std::clamp(Cy + ly, 0.0f, H - 0.001f);
                    uint32_t col = SlashSample(src, W, H, tx, ty);
                    const float depthDim =
                        std::clamp(1.0f - 0.18f * (m - 1.0f), 0.7f, 1.0f);
                    const uint32_t sh256 =
                        (uint32_t)(std::clamp(s.shade * depthDim, 0.0f, 1.0f) *
                                   256.0f);
                    if (live && (back || s.frontNew)) {
                        col = ((256u - std::min(sh256, 256u)) * 7u / 10u) << 24;
                    } else if (sh256 < 256) {
                        col = SlashShadeColor(col, sh256);
                    }
                    row[x] = cov >= 1.0f
                                 ? col
                                 : SlashLerp(row[x], col,
                                             (uint32_t)(cov * 256.0f));
                }
            }
        }
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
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
            fr.ov = 1.5f * (1.0f - o);  // (a little overlap when closed)
            const float amp = o * kWhipStep * (float)H;
            const float w = (float)W / kWhipStrips;
            static const float pat[kWhipStrips] = {0.6f,  -0.8f, 0.3f, -0.5f,
                                                   0.9f,  -0.4f, 0.7f, -0.9f,
                                                   0.2f,  -0.6f};
            const int cxs[4] = {-1, 1, 1, -1};
            const int cys[4] = {-1, -1, 1, 1};
            for (int k = 0; k < kWhipStrips; k++) {
                WhipStripState& s = fr.st[k];
                // Each strip spins a little after its left neighbour.
                const double s0 = kWhipSpinFrom + k * kWhipSpinStagger;
                const double s1 =
                    kWhipSpinTo - (kWhipStrips - 1 - k) * kWhipSpinStagger;
                const int halfTurns = g_whipSpin;
                const double spin = 3.14159265358979 * halfTurns;
                const double phi =
                    spin * easeInOut(clamp01((t - s0) / (s1 - s0)));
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
            std::sort(fr.order, fr.order + kWhipStrips, [&](int a, int b) {
                return fr.st[a].zc < fr.st[b].zc;
            });
            // Rows are split between a few threads (they don't overlap).
            int n = (int)std::min<DWORD>(
                4, std::max<DWORD>(1,
                                   GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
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
                HANDLE th =
                    RawCreateThread(nullptr, 0, WhipWorker, &jobs[i], 0, nullptr);
                if (th) {
                    threads[started++] = th;
                } else {
                    RenderRows(y0, y1, fr);
                }
            }
            RenderRows(0, std::min(H, band), fr);
            if (started) {
                WaitForMultipleObjects((DWORD)started, threads, TRUE,
                                       INFINITE);
                for (int i = 0; i < started; i++) {
                    CloseHandle(threads[i]);
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

DWORD WINAPI WhipWorker(LPVOID parameter) {
    auto* job = (WhipJob*)parameter;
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
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    std::vector<int> rowStrip;                  // row -> strip
    std::vector<float> stripJit;                // per strip, -1..1
    int stripCount = 0;
    unsigned seed = 0;
    bool live = false;
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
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

        if (live) std::fill(newPx.begin(), newPx.end(), 0u);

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
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
    void Draw(ID2D1DCRenderTarget* target, double time) {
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
                len[i] = std::max(
                    4, (int)((14.0f + InkHash(i, tq, seed + 7) * 90.0f) * sc));
                streak[i] = InkHash(i, tq, seed + 13) > 0.45f ? 1 : 0;
                split[i] = (4.0f + InkHash(i, tq, seed + 23) * 14.0f) * sc;
            }
            const int selW = std::max(8, (int)(24.0f * sc));

            for (int y = 0; y < H; y++) {
                const int si = rowStrip[(size_t)y];
                const float Xs = X + stripJit[si] * bandW * 0.6f;
                const int xl = std::clamp((int)std::ceil(Xs - bandW), 0, W);
                const int xr = std::clamp((int)std::ceil(Xs), xl, W);
                uint32_t* row = frame.data() + (size_t)y * W;
                const uint32_t* oRow = oldPx.data() + (size_t)y * W;
                const uint32_t* nRow = newPx.data() + (size_t)y * W;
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
                    if (live && useNew) {
                        row[x] = 0;  // see-through
                        continue;
                    }
                    const uint32_t* s = useNew ? nRow : oRow;
                    int sx = doStreak ? (x / L) * L : x;
                    sx += (int)(ox[si] * bandW * 0.35f * env);
                    const int sr = std::clamp(sx - sp, 0, W - 1);
                    const int sg = std::clamp(sx, 0, W - 1);
                    const int sb = std::clamp(sx + sp, 0, W - 1);
                    uint32_t col = 0xFF000000u | (s[sr] & 0x00FF0000u) |
                                   (s[sg] & 0x0000FF00u) | (s[sb] & 0x000000FFu);
                    if (y & 1) {
                        col = SlashShadeColor(col, 232);  // faint scanlines
                    }
                    row[x] = col;
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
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
    float z = 1.0f;      // zoom (>= 1: the picture is magnified about the middle)
    float bl = 0.0f;     // streak length (0..0.6 of the way to the middle)
    float glow = 0.0f;   // brightness boost (0..1)
    float flash = 0.0f;  // white-blue flash (0..1)
    int n = 3;           // samples per pixel
    float alpha = 1.0f;
};

struct WarpAnim;
DWORD WINAPI WarpWorker(LPVOID parameter);

struct WarpJob {
    WarpAnim* self;
    int y0, y1;
    const WarpParams* params;
};

struct WarpAnim {
    static constexpr float kMaxZoom = 2.6f;
    static constexpr double kFlashHalfWidth = 0.14;  // share of the time
    bool live = false;

    SIZE size{};
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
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
        if (live) std::fill(newPx.begin(), newPx.end(), 0u);
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
    void RenderRows(int y0, int y1, const WarpParams& p) {
        const int W = size.cx, H = size.cy;
        const float cx = W * 0.5f, cy = H * 0.5f;
        const float invRmax = 1.0f / std::max(1.0f, std::hypot(cx, cy));
        const uint32_t* src = (p.useNew ? newPx : oldPx).data();
        const float invZ = 1.0f / p.z;
        const int n = std::max(1, p.n);
        const float invN = 1.0f / (float)n;
        const float invN1 = n > 1 ? 1.0f / (float)(n - 1) : 0.0f;
        const int glow256 = 256;
        for (int y = y0; y < y1; y++) {
            uint32_t* row = frame.data() + (size_t)y * W;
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
                int R = (int)(r * invN), G = (int)(g * invN),
                    B = (int)(b * invN);
                if (glow256 > 256) {
                    R = std::min(255, (R * glow256) >> 8);
                    G = std::min(255, (G * glow256) >> 8);
                    B = std::min(255, (B * glow256) >> 8);
                }
                int A = (int)(p.alpha * 255.0f);
                R = R * A / 255;
                G = G * A / 255;
                B = B * A / 255;
                if (p.flash > 0.0f) {
                    // Brightest in the middle, still strong at the edges.
                    const float rr =
                        std::sqrt(dx * dx + dy * dy) * invRmax;
                    const float w = std::clamp(
                        p.flash * (0.75f + 0.25f * (1.0f - rr)), 0.0f, 1.0f);
                    const int wi = (int)(w * 256.0f);
                    R += ((6 - R) * wi) / 256;
                    G += ((8 - G) * wi) / 256;
                    B += ((18 - B) * wi) / 256;
                    A += ((255 - A) * wi) / 256;
                }
                row[x] = ((uint32_t)A << 24) | ((uint32_t)R << 16) |
                         ((uint32_t)G << 8) | (uint32_t)B;
            }
        }
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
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
                p.useNew = !live;
                p.alpha = live ? w * w : 1.0f;
                p.z = 1.0f + (kMaxZoom - 1.0f) * w * w * w;
                b = w * w;
            }
            p.bl = b * 0.6f;
            p.glow = b;
            p.n = 3 + (int)(b * 13.0f);
            const double d = std::fabs(t - 0.5) / kFlashHalfWidth;
            p.flash = d < 1.0 ? (float)std::pow(1.0 - d, 1.5) : 0.0f;

            if (p.z <= 1.002f && p.bl <= 0.002f && p.flash <= 0.002f &&
                p.alpha >= 1.0f) {
                // (Nothing to do to the picture: a plain copy.)
                frame = p.useNew ? newPx : oldPx;
            } else {
                // Rows are split between a few threads (they don't overlap).
                int n = (int)std::min<DWORD>(
                    4, std::max<DWORD>(
                           1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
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
                    HANDLE th = RawCreateThread(nullptr, 0, WarpWorker, &jobs[i],
                                             0, nullptr);
                    if (th) {
                        threads[started++] = th;
                    } else {
                        RenderRows(y0, y1, p);
                    }
                }
                RenderRows(0, std::min(H, band), p);
                if (started) {
                    WaitForMultipleObjects((DWORD)started, threads, TRUE,
                                           INFINITE);
                    for (int i = 0; i < started; i++) {
                        CloseHandle(threads[i]);
                    }
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

DWORD WINAPI WarpWorker(LPVOID parameter) {
    auto* job = (WarpJob*)parameter;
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

constexpr int kBurnT = 2047;  // burn-arrival times go 0..kBurnT

struct BurnLut {
    float hole = 0;    // 0..1: how much of the pixel is burnt away
    float scorch = 0;  // paper side: browning
    float charw = 0;   // paper side: black char
    float rim = 0;     // paper side: glow of the burning edge
    float spill = 0;   // hole side: firelight on the new picture
    float life = 0;    // hole side: how alive the ember specks still are
};

struct BurnSpark {
    float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1, size = 1, phase = 0;
};

struct BurnAnim {
    bool live = false;  // live reveal: the burnt-away side is see-through
    SIZE size{};
    double lengthSeconds = 1.0;
    double lastT = 0;
    float sc = 1;
    int lead = 0, trail = 0;  // buckets: paper side / hole side of the front
    int lastP = 0;
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    std::vector<uint32_t> order;   // pixels sorted by burn time
    std::vector<uint32_t> bstart;  // where each burn time starts in `order`
    std::vector<uint8_t> nz;       // smooth noise per pixel (flicker phase)
    std::vector<uint8_t> grain;    // blocky random per pixel (ember specks)
    std::vector<BurnLut> lut;
    std::vector<BurnSpark> sparks;
    uint32_t pal[256] = {};        // fire colours: black ... white-hot
    float flick[256] = {};
    std::mt19937 rng{std::random_device{}()};
    ComPtr<ID2D1Bitmap> reveal;

    static uint32_t Pack(float R, float G, float B) {
        return 0xFF000000u |
               ((uint32_t)std::clamp((int)R, 0, 255) << 16) |
               ((uint32_t)std::clamp((int)G, 0, 255) << 8) |
               (uint32_t)std::clamp((int)B, 0, 255);
    }

    void AddFire(float& R, float& G, float& B, float x) const {
        if (x <= 0.02f) {
            return;
        }
        const uint32_t c = pal[std::clamp((int)(x * (255.0f / 1.2f)), 0, 255)];
        R += (float)((c >> 16) & 255);
        G += (float)((c >> 8) & 255);
        B += (float)(c & 255);
    }

    // A pixel of the old paper, `s` buckets ahead of the fire.
    uint32_t Paper(uint32_t o, const BurnLut& L, float f) const {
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
    uint32_t Hole(uint32_t n, uint8_t g, const BurnLut& L, float f) const {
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
            x += 0.95f * str * (str > 0.5f ? l2 : l2 * l2) *
                 (0.55f + 0.7f * f);
        }
        AddFire(R, G, B, x);
        return Pack(R, G, B);
    }

    // Live: the burnt-away side is see-through; only the firelight and the
    // glowing embers are drawn over the live wallpaper.
    uint32_t HoleLive(uint8_t g, const BurnLut& L, float f) const {
        float x = 1.05f * L.spill * f;
        if (g >= 240 && L.life > 0.0f) {
            const float str = (float)(g - 240) * (1.0f / 15.0f);
            const float l2 = L.life * L.life;
            x += 0.95f * str * (str > 0.5f ? l2 : l2 * l2) *
                 (0.55f + 0.7f * f);
        }
        float R = 0, G = 0, B = 0;
        AddFire(R, G, B, x);
        const float A = std::min(255.0f, std::max({R, G, B}));
        if (A < 1.0f) {
            return 0;
        }
        return ((uint32_t)A << 24) | ((uint32_t)std::min(R, A) << 16) |
               ((uint32_t)std::min(G, A) << 8) | (uint32_t)std::min(B, A);
    }

    // The heavy part (no drawing): both pictures' pixels, every pixel's burn
    // time, and the look-up tables.
    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 POINT ignition,
                 double seconds) {
        size = monitorSize;
        lengthSeconds = std::max(0.2, seconds);
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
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
            fires.push_back({rnd(0.1f * Wf, 0.9f * Wf),
                             rnd(0.15f * Hf, 0.95f * Hf),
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
        if (g_unloading) return false;
        for (int y = 0; y < H; y++) {
            if (g_unloading) return false;
            for (int x = 0; x < W; x++) {
                const size_t i = (size_t)y * W + x;
                const float n = noise.At((float)x, (float)y);  // -1..1
                float best = 1e30f;
                for (const Fire& f : fires) {
                    const float dx = (float)x - f.x;
                    float dy = (float)y - f.y;
                    dy *= dy < 0 ? 0.82f : 1.12f;  // fire climbs faster than it sinks
                    best = std::min(best,
                                    f.delay + std::sqrt(dx * dx + dy * dy) / f.speed);
                }
                float v = best + n * (amp0 + 0.09f * best);  // ragged fingers
                v += (InkHash(x, y, seed0) - 0.5f) * 3.0f * sc;  // paper fibres
                v = std::max(v, 0.0f);
                raw[i] = v;
                maxRaw = std::max(maxRaw, v);
                nz[i] = (uint8_t)std::clamp((int)((n * 0.5f + 0.5f) * 255.0f),
                                            0, 255);
                grain[i] = (uint8_t)std::clamp(
                    (int)(InkHash(x / cell, y / cell, seed0 + 77u) * 255.0f), 0,
                    255);
            }
        }
        const float bk = (float)kBurnT / maxRaw;  // buckets per pixel
        std::vector<uint16_t> T(N);
        for (size_t i = 0; i < N; i++) {
            T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0,
                                        kBurnT);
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
            BurnLut& L = lut[(size_t)(s + trail)];
            const float sf = (float)s;
            const float h =
                std::clamp((featherB - sf) / (2 * featherB), 0.0f, 1.0f);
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
        const Stop stops[] = {{0.00f, 0, 0, 0},       {0.22f, 95, 10, 0},
                              {0.45f, 215, 55, 4},    {0.70f, 255, 135, 20},
                              {0.92f, 255, 205, 80},  {1.20f, 255, 246, 205}};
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
            flick[i] = 0.78f + 0.16f * std::sin(a) +
                       0.09f * std::sin(3 * a + 1.1f) +
                       0.06f * std::sin(7 * a + 2.3f);
        }
        sparks.clear();
        lastT = 0;
        lastP = -lead - trail - 4;
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty() || bstart.empty()) {
            return;
        }
        const int W = size.cx;
        const double t = std::clamp(time, 0.0, 1.0);
        const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
        lastT = t;
        if (t >= 1.0) {
            if (live) {
                std::fill(frame.begin(), frame.end(), 0u);
            } else {
                frame = newPx;
            }
            sparks.clear();
        } else {
            // The front: slow to catch, then it runs; the last stretch of
            // time is the embers dying out.
            const double prog = std::pow(t, 1.2);
            const int P = (int)std::lround(
                -(double)lead + prog * (double)(kBurnT + lead + trail));
            const int tick = (int)(t * lengthSeconds * 540.0);
            const int lo = std::max(0, lastP - trail - 1);
            const int hi = std::min(kBurnT, P + lead);
            for (int tv = lo; tv <= hi; tv++) {
                const int s = tv - P;
                const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
                if (s < -trail) {
                    // Done burning: the clean new picture (live: nothing,
                    // the real wallpaper shows through).
                    for (uint32_t k = k0; k < k1; k++) {
                        const uint32_t idx = order[k];
                        frame[idx] = live ? 0u : newPx[idx];
                    }
                    continue;
                }
                const BurnLut& L = lut[(size_t)(s + trail)];
                for (uint32_t k = k0; k < k1; k++) {
                    const uint32_t idx = order[k];
                    const float f = flick[(nz[idx] + tick) & 255];
                    if (live) {
                        const unsigned hk = (unsigned)std::lround(
                            std::clamp(L.hole, 0.0f, 1.0f) * 255.0f);
                        uint32_t px =
                            hk >= 255 ? 0u
                                      : LiveScale(Paper(oldPx[idx], L, f),
                                                  255u - hk);
                        if (hk > 0) {
                            px = LiveOver(
                                LiveScale(HoleLive(grain[idx], L, f), hk), px);
                        }
                        frame[idx] = px;
                        continue;
                    }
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
                    const float want = std::min(
                        30.0f, (float)cnt * 0.010f * (float)(dt * 60.0));
                    int n = (int)want;
                    if ((rng() & 0xFFFF) / 65535.0f < want - (float)n) {
                        n++;
                    }
                    for (int i = 0; i < n && sparks.size() < 700; i++) {
                        const uint32_t idx = order[bstart[P] + rng() % cnt];
                        BurnSpark sp;
                        sp.x = (float)(idx % (uint32_t)W);
                        sp.y = (float)(idx / (uint32_t)W);
                        sp.vx = rnd(-70.0f, 70.0f) * sc;
                        sp.vy = -rnd(50.0f, 260.0f) * sc;
                        sp.life = rnd(0.45f, 1.1f);
                        sp.size = rnd(1.1f, 2.6f) * sc;
                        sp.phase = rnd(0.0f, 6.28f);
                        sparks.push_back(sp);
                    }
                }
            }
            for (BurnSpark& sp : sparks) {
                sp.age += (float)dt;
                sp.vx += std::sin(sp.age * 9.0f + sp.phase) * 260.0f * sc *
                         (float)dt;  // flutter
                sp.vy -= 40.0f * sc * (float)dt;  // the heat lifts it
                sp.x += sp.vx * (float)dt;
                sp.y += sp.vy * (float)dt;
            }
            sparks.erase(std::remove_if(sparks.begin(), sparks.end(),
                                        [](const BurnSpark& s) {
                                            return s.age >= s.life;
                                        }),
                         sparks.end());
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        if (t < 1.0 && !sparks.empty()) {
            ComPtr<ID2D1SolidColorBrush> brush;
            target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                          brush.GetAddressOf());
            if (brush) {
                const float u =
                    (float)std::clamp((t - 0.90) / 0.10, 0.0, 1.0);
                const float endFade = 1.0f - u * u * (3 - 2 * u);
                for (const BurnSpark& sp : sparks) {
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
                        c,
                        D2D1::Point2F(sp.x - sp.vx * 0.035f,
                                      sp.y - sp.vy * 0.035f),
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
void FrostBlurLines(const uint32_t* in,
                    uint32_t* out,
                    int count,
                    int len,
                    size_t elemStep,
                    size_t lineStep,
                    int r) {
    const int win = 2 * r + 1;
    for (int l = 0; l < count; l++) {
        const uint32_t* a = in + (size_t)l * lineStep;
        uint32_t* b = out + (size_t)l * lineStep;
        int sr = 0, sg = 0, sb = 0;
        for (int i = -r; i <= r; i++) {
            const uint32_t c = a[(size_t)std::clamp(i, 0, len - 1) * elemStep];
            sr += (int)((c >> 16) & 255);
            sg += (int)((c >> 8) & 255);
            sb += (int)(c & 255);
        }
        for (int x = 0; x < len; x++) {
            b[(size_t)x * elemStep] = 0xFF000000u |
                                      ((uint32_t)(sr / win) << 16) |
                                      ((uint32_t)(sg / win) << 8) |
                                      (uint32_t)(sb / win);
            const uint32_t add =
                a[(size_t)std::clamp(x + r + 1, 0, len - 1) * elemStep];
            const uint32_t rem =
                a[(size_t)std::clamp(x - r, 0, len - 1) * elemStep];
            sr += (int)((add >> 16) & 255) - (int)((rem >> 16) & 255);
            sg += (int)((add >> 8) & 255) - (int)((rem >> 8) & 255);
            sb += (int)(add & 255) - (int)(rem & 255);
        }
    }
}

// A blurred copy of a monitor-sized picture: shrunk 4x, box-blurred twice,
// then scaled back up smoothly (much cheaper than blurring at full size).
void FrostBlur(const std::vector<uint32_t>& src,
               int W,
               int H,
               int radius,
               std::vector<uint32_t>* out) {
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
                                   ((uint32_t)(sg / n) << 8) |
                                   (uint32_t)(sb / n);
        }
    }
    const int r = std::max(1, radius / ds);
    for (int pass = 0; pass < 2; pass++) {
        FrostBlurLines(a.data(), b.data(), h, w, 1, (size_t)w, r);  // rows
        FrostBlurLines(b.data(), a.data(), w, h, (size_t)w, 1, r);  // columns
    }
    out->resize((size_t)W * H);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            (*out)[(size_t)y * W + x] = SlashSample(
                a.data(), w, h, (x + 0.5f) / ds, (y + 0.5f) / ds);
        }
    }
}

constexpr int kFreezeT = 2047;  // arrival times go 0..kFreezeT

struct FreezeLut {
    float hole = 0;  // 0..1: how much of the pixel is past the front
    float xl = 0;    // ahead of the front: 0 at it ... 1 where the frost starts
    float xd = 0;    // behind the front: 0 at it ... 1 where it has thawed
    float rim = 0;   // cold glow around the front
    float core = 0;  // its bright thin line
};

struct IceSpark {
    float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1, size = 1, phase = 0;
};

struct FreezeAnim;
DWORD WINAPI FreezeWorker(LPVOID parameter);

struct FreezeJob {
    FreezeAnim* self;
    int tvLo, tvHi, P, tick;
};

struct FreezeAnim {
    bool live = false;  // live reveal: the frost is a see-through layer
    SIZE size{};
    double lengthSeconds = 1.0;
    double lastT = 0;
    float sc = 1;
    int lead = 0, trail = 0;  // buckets: ahead of the front / behind it
    int lastP = 0;
    std::vector<uint32_t> oldPx, newPx, oldFrost, newFrost, frame;
    std::vector<uint32_t> order;   // pixels sorted by arrival time
    std::vector<uint32_t> bstart;  // where each arrival time starts in `order`
    std::vector<uint8_t> nz;       // smooth noise per pixel (thaw patches)
    std::vector<uint8_t> grain;    // blocky random per pixel (flecks, glints)
    std::vector<FreezeLut> lut;
    std::vector<IceSpark> sparks;
    float twinkle[256] = {};
    std::mt19937 rng{std::random_device{}()};
    ComPtr<ID2D1Bitmap> reveal;

    static uint32_t Pack(float R, float G, float B) {
        return 0xFF000000u |
               ((uint32_t)std::clamp((int)R, 0, 255) << 16) |
               ((uint32_t)std::clamp((int)G, 0, 255) << 8) |
               (uint32_t)std::clamp((int)B, 0, 255);
    }

    static float Sstep(float e0, float e1, float v) {
        const float t = std::clamp((v - e0) / (e1 - e0), 0.0f, 1.0f);
        return t * t * (3 - 2 * t);
    }

    // One side of the front: the picture, frosted by F (0 = clear, 1 = solid
    // frost), with a shine on the frost's edges and twinkling glints.
    uint32_t Frost(uint32_t clean,
                   uint32_t frosted,
                   float F,
                   uint8_t g,
                   uint8_t nzv,
                   int tick) const {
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
                170.0f * F *
                twinkle[(tick + (int)g * 37 + (int)nzv * 11) & 255];
            R += k;
            G += k;
            B += k;
        }
        return Pack(R, G, B);
    }

    uint32_t Shade(uint32_t idx, const FreezeLut& L, int tick) const {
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
        uint32_t col =
            L.hole >= 0.999f ? b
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

    // Live: the frosted glass as a see-through layer over the live wallpaper.
    uint32_t FrostLive(uint32_t frosted,
                       float F,
                       uint8_t g,
                       uint8_t nzv,
                       int tick) const {
        if (F <= 0.002f) {
            return 0;
        }
        const float e = 4.0f * F * (1.0f - F);
        float A = 255.0f * F + 105.0f * e;
        float R = (float)((frosted >> 16) & 255) * F + 55.0f * e;
        float G = (float)((frosted >> 8) & 255) * F + 85.0f * e;
        float B = (float)(frosted & 255) * F + 105.0f * e;
        if (g >= 244 && F > 0.35f) {
            const float k =
                170.0f * F *
                twinkle[(tick + (int)g * 37 + (int)nzv * 11) & 255];
            R += k;
            G += k;
            B += k;
            A += k;
        }
        A = std::min(A, 255.0f);
        return ((uint32_t)A << 24) | ((uint32_t)std::min(R, A) << 16) |
               ((uint32_t)std::min(G, A) << 8) | (uint32_t)std::min(B, A);
    }

    uint32_t ShadeLive(uint32_t idx, const FreezeLut& L, int tick) const {
        const uint8_t nzv = nz[idx];
        const uint8_t g = grain[idx];
        const float nzf = nzv * (1.0f / 255.0f);
        const float gf = g * (1.0f / 255.0f);
        const unsigned hk = (unsigned)std::lround(
            std::clamp(L.hole, 0.0f, 1.0f) * 255.0f);
        uint32_t px = 0;
        if (hk < 255) {
            // The old wallpaper (the cover), flecks of frost creeping in.
            const float thr = 0.15f + 0.73f * 0.5f * (nzf + gf);
            const float F = 1.0f - Sstep(thr - 0.12f, thr + 0.12f, L.xl);
            px = LiveScale(Frost(oldPx[idx], oldFrost[idx], F, g, nzv, tick),
                           255u - hk);
        }
        if (hk > 0) {
            // Behind the front: frosted glass over the live wallpaper,
            // thawing in patches.
            const float thr = 0.12f + 0.72f * (0.8f * nzf + 0.2f * gf);
            const float F = 1.0f - Sstep(thr - 0.12f, thr + 0.12f, L.xd);
            px = LiveOver(
                LiveScale(FrostLive(newFrost[idx], F, g, nzv, tick), hk), px);
        }
        if (L.rim > 0.02f) {
            const float R = 40.0f * L.rim + 90.0f * L.core;
            const float G = 95.0f * L.rim + 100.0f * L.core;
            const float B = 120.0f * L.rim + 110.0f * L.core;
            const float A = std::min(255.0f, std::max({R, G, B}));
            px = LiveOver(((uint32_t)A << 24) |
                              ((uint32_t)std::min(R, A) << 16) |
                              ((uint32_t)std::min(G, A) << 8) |
                              (uint32_t)std::min(B, A),
                          px);
        }
        return px;
    }

    // Updates the pixels of the burn-times tvLo..tvHi (different threads get
    // different ones).
    void Process(int tvLo, int tvHi, int P, int tick) {
        for (int tv = tvLo; tv <= tvHi; tv++) {
            const int s = tv - P;
            const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
            if (s < -trail) {
                // Thawed: the clean new picture (live: nothing, the real
                // wallpaper shows through).
                for (uint32_t k = k0; k < k1; k++) {
                    const uint32_t idx = order[k];
                    frame[idx] = live ? 0u : newPx[idx];
                }
                continue;
            }
            const FreezeLut& L = lut[(size_t)(s + trail)];
            for (uint32_t k = k0; k < k1; k++) {
                const uint32_t idx = order[k];
                frame[idx] =
                    live ? ShadeLive(idx, L, tick) : Shade(idx, L, tick);
            }
        }
    }

    // The heavy part (no drawing): both pictures and their frosted copies,
    // every pixel's arrival time, and the look-up tables.
    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 POINT ignition,
                 double seconds) {
        size = monitorSize;
        lengthSeconds = std::max(0.2, seconds);
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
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
        for (std::vector<uint32_t>* v : {&oldFrost, &newFrost}) {
            for (uint32_t& c : *v) {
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
            if (g_unloading) return false;
            for (int x = 0; x < W; x++) {
                const size_t i = (size_t)y * W + x;
                const float n = noise.At((float)x, (float)y);  // -1..1
                float best = 1e30f;
                for (const Crystal& c : crystals) {
                    const float dx = (float)x - c.x;
                    const float dy = (float)y - c.y;
                    const float dist = std::sqrt(dx * dx + dy * dy);
                    float arms = 1.0f;
                    if (dist > 1.0f) {
                        // cos(6 * angle) from cos(angle): six arms.
                        const float cc = (dx * c.cs + dy * c.sn) / dist;
                        const float c2 = cc * cc, c4 = c2 * c2;
                        const float cos6 =
                            32.0f * c4 * c2 - 48.0f * c4 + 18.0f * c2 - 1.0f;
                        const float p = 0.5f + 0.5f * cos6;
                        arms = 1.0f + 0.5f * p * p * p;
                    }
                    best = std::min(best, c.delay + dist / (c.speed * arms));
                }
                float v = best + n * (amp0 + 0.07f * best);  // feathery edge
                v += (InkHash(x, y, seed0) - 0.5f) * 2.0f * sc;
                v = std::max(v, 0.0f);
                raw[i] = v;
                maxRaw = std::max(maxRaw, v);
                nz[i] = (uint8_t)std::clamp(
                    (int)((0.5f + 0.5f * std::clamp(n * 2.2f, -1.0f, 1.0f)) *
                          255.0f),
                    0, 255);
                grain[i] = (uint8_t)std::clamp(
                    (int)(InkHash(x / cell, y / cell, seed0 + 77u) * 255.0f), 0,
                    255);
            }
        }
        const float bk = (float)kFreezeT / maxRaw;  // buckets per pixel
        std::vector<uint16_t> T(N);
        for (size_t i = 0; i < N; i++) {
            T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0,
                                        kFreezeT);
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
        std::vector<uint32_t> next(bstart.begin(),
                                   bstart.begin() + kFreezeT + 1);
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
            FreezeLut& L = lut[(size_t)(s + trail)];
            const float sf = (float)s;
            const float h =
                std::clamp((featherB - sf) / (2 * featherB), 0.0f, 1.0f);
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
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty() || bstart.empty()) {
            return;
        }
        const int W = size.cx;
        const double t = std::clamp(time, 0.0, 1.0);
        const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
        lastT = t;
        if (t >= 1.0) {
            if (live) {
                std::fill(frame.begin(), frame.end(), 0u);
            } else {
                frame = newPx;
            }
            sparks.clear();
        } else {
            // The frost runs fast at first; the thaw is the slow last part.
            const double prog = 1.0 - std::pow(1.0 - t, 1.6);
            const int P = (int)std::lround(
                -(double)lead + prog * (double)(kFreezeT + lead + trail));
            const int tick = (int)(t * lengthSeconds * 540.0);
            const int lo = std::max(0, lastP - trail - 1);
            const int hi = std::min(kFreezeT, P + lead);
            if (lo <= hi) {
                // The rows of work are split between a few threads (by the
                // number of pixels, they don't overlap).
                const uint32_t pxLo = bstart[lo], pxHi = bstart[hi + 1];
                int n = (int)std::min<DWORD>(
                    4, std::max<DWORD>(
                           1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
                if (pxHi - pxLo < 80000) {
                    n = 1;
                }
                int cut[5] = {lo, hi + 1, hi + 1, hi + 1, hi + 1};
                for (int i = 1; i < n; i++) {
                    const uint32_t want =
                        pxLo + (uint32_t)((uint64_t)(pxHi - pxLo) * i / n);
                    const auto it = std::lower_bound(
                        bstart.begin() + lo, bstart.begin() + hi + 2, want);
                    cut[i] = std::clamp((int)(it - bstart.begin()), cut[i - 1],
                                        hi + 1);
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
                    HANDLE th = RawCreateThread(nullptr, 0, FreezeWorker, &jobs[i],
                                             0, nullptr);
                    if (th) {
                        threads[started++] = th;
                    } else {
                        Process(cut[i], cut[i + 1] - 1, P, tick);
                    }
                }
                Process(cut[0], cut[1] - 1, P, tick);
                if (started) {
                    WaitForMultipleObjects((DWORD)started, threads, TRUE,
                                           INFINITE);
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
                    const float want = std::min(
                        22.0f, (float)cnt * 0.007f * (float)(dt * 60.0));
                    int n = (int)want;
                    if ((rng() & 0xFFFF) / 65535.0f < want - (float)n) {
                        n++;
                    }
                    for (int i = 0; i < n && sparks.size() < 500; i++) {
                        const uint32_t idx = order[bstart[P] + rng() % cnt];
                        IceSpark sp;
                        sp.x = (float)(idx % (uint32_t)W);
                        sp.y = (float)(idx / (uint32_t)W);
                        sp.vx = rnd(-25.0f, 25.0f) * sc;
                        sp.vy = rnd(-20.0f, 40.0f) * sc;
                        sp.life = rnd(0.5f, 1.2f);
                        sp.size = rnd(1.2f, 2.8f) * sc;
                        sp.phase = rnd(0.0f, 6.28f);
                        sparks.push_back(sp);
                    }
                }
            }
            for (IceSpark& sp : sparks) {
                sp.age += (float)dt;
                sp.vx += std::sin(sp.age * 5.0f + sp.phase) * 30.0f * sc *
                         (float)dt;  // sways
                sp.vy += 20.0f * sc * (float)dt;  // sinks
                sp.x += sp.vx * (float)dt;
                sp.y += sp.vy * (float)dt;
            }
            sparks.erase(std::remove_if(sparks.begin(), sparks.end(),
                                        [](const IceSpark& s) {
                                            return s.age >= s.life;
                                        }),
                         sparks.end());
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        if (t < 1.0 && !sparks.empty()) {
            ComPtr<ID2D1SolidColorBrush> brush;
            target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                          brush.GetAddressOf());
            if (brush) {
                const float u =
                    (float)std::clamp((t - 0.90) / 0.10, 0.0, 1.0);
                const float endFade = 1.0f - u * u * (3 - 2 * u);
                for (const IceSpark& sp : sparks) {
                    const float p = sp.age / sp.life;
                    const float tw =
                        0.55f + 0.45f * std::sin(sp.age * 28.0f + sp.phase);
                    const float a =
                        std::pow(1.0f - p, 0.8f) * tw * endFade;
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
                                     D2D1::Point2F(sp.x + arm, sp.y),
                                     brush.Get(), wd);
                    target->DrawLine(D2D1::Point2F(sp.x, sp.y - arm),
                                     D2D1::Point2F(sp.x, sp.y + arm),
                                     brush.Get(), wd);
                    brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f * a));
                    target->FillEllipse(
                        D2D1::Ellipse(c, rad * 0.9f, rad * 0.9f), brush.Get());
                }
            }
        }
    }
};

DWORD WINAPI FreezeWorker(LPVOID parameter) {
    auto* job = (FreezeJob*)parameter;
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

constexpr int kDustT = 2047;                 // arrival times go 0..kDustT
constexpr int kDustFeather = 4;              // soft edge of each pixel's change
constexpr double kDustFront = 0.68;          // share of the time the crumbling takes
constexpr size_t kDustMaxParticles = 160000;

struct DustParticle {
    float x, y, vx, vy, age, life, phase;
    uint32_t color;
    int size;
};

struct DustAnim {
    bool live = false;  // live reveal: the old wallpaper crumbles away
    SIZE size{};
    double lengthSeconds = 1.0;
    double lastT = 0;
    float sc = 1;
    bool subject = false;
    int lastP = -kDustFeather - 1;
    int spawnP = -1;
    int step = 16;  // one pixel in `step` of the crumbling edge becomes a grain
    std::vector<uint32_t> oldPx, newPx, frame, shown;
    std::vector<uint32_t> order;   // pixels sorted by arrival time
    std::vector<uint32_t> bstart;  // where each arrival time starts in `order`
    std::vector<DustParticle> parts;
    uint16_t alphaLut[2 * kDustFeather + 1] = {};
    uint8_t rimLut[2 * kDustFeather + 1] = {};
    std::mt19937 rng{std::random_device{}()};
    ComPtr<ID2D1Bitmap> reveal;

    // The heavy part (no drawing): both pictures, the subject's outline and
    // every pixel's arrival time.
    bool Prepare(IWICImagingFactory* wic,
                 IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 DESKTOP_WALLPAPER_POSITION position,
                 const std::wstring& subjectPath,
                 double seconds) {
        size = monitorSize;
        lengthSeconds = std::max(0.2, seconds);
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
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
        std::vector<float> raw(N, 0.0f);  // arrival time, in pixels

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
                if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4,
                                              (UINT)(sp.size() * 4),
                                              (BYTE*)sp.data()))) {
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
                            if (dx >= 0 && dx < W &&
                                (sp[(size_t)y * sw + x] >> 24) >= 128) {
                                mask[(size_t)dy * W + dx] = 1;
                                covered++;
                            }
                        }
                    }
                }
            }
            // (A picture with no transparency, or almost nothing in it, has
            // no subject.)
            subject = !mask.empty() && covered > N / 500 &&
                      covered < N * 97 / 100;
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
                    const bool edge = (x > 0 && !mask[i - 1]) ||
                                      (x < W - 1 && !mask[i + 1]) ||
                                      (y > 0 && !mask[i - W]) ||
                                      (y < H - 1 && !mask[i + W]);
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
                    raw[(size_t)y * W + x] =
                        (float)x * dx + (float)y * dy - projMin;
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
            if (g_unloading) return false;
            for (int x = 0; x < W; x++) {
                const size_t i = (size_t)y * W + x;
                const float e = raw[i];
                const float n = noise.At((float)x, (float)y);  // -1..1
                const float patch =
                    InkValueNoise((float)x / patchScale + 5.3f,
                                  (float)y / patchScale + 1.7f, seed0 + 11u) -
                    0.5f;
                const float grain =
                    InkHash(x / cell, y / cell, seed0 + 7u) - 0.5f;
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
            T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0,
                                        kDustT);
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
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty() || bstart.empty()) {
            return;
        }
        const int W = size.cx, H = size.cy;
        const double t = std::clamp(time, 0.0, 1.0);
        const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
        lastT = t;
        if (t >= 1.0) {
            if (live) {
                std::fill(shown.begin(), shown.end(), 0u);
            } else {
                shown = newPx;
            }
            parts.clear();
        } else {
            // The crumbling runs for the first part of the time; the rest is
            // the last grains blowing away.
            const double x = std::clamp(t / kDustFront, 0.0, 1.0);
            const double prog = x * x * (3 - 2 * x);
            const int P = (int)std::lround(
                            prog * (double)(kDustT + 2 * kDustFeather)) -
                          kDustFeather;
            const int lo = std::max(0, lastP - kDustFeather);
            const int hi = std::min(kDustT, P + kDustFeather);
            for (int tv = lo; tv <= hi; tv++) {
                const int diff =
                    std::clamp(P - tv, -kDustFeather, kDustFeather);
                const uint32_t a = alphaLut[diff + kDustFeather];
                const uint32_t rim = rimLut[diff + kDustFeather];
                for (uint32_t k = bstart[tv]; k < bstart[tv + 1]; k++) {
                    const uint32_t idx = order[k];
                    if (live) {
                        uint32_t px =
                            a >= 256
                                ? 0u
                                : LiveScale(oldPx[idx], ((256u - a) * 255u) >> 8);
                        if (rim) {
                            px = LiveOver((rim << 24) | (rim * 0x010101u), px);
                        }
                        frame[idx] = px;
                        continue;
                    }
                    uint32_t c = a >= 256 ? newPx[idx]
                                 : a == 0 ? oldPx[idx]
                                          : SlashLerp(oldPx[idx], newPx[idx], a);
                    if (rim) {
                        const uint32_t r =
                            std::min<uint32_t>(255, ((c >> 16) & 255) + rim);
                        const uint32_t g =
                            std::min<uint32_t>(255, ((c >> 8) & 255) + rim);
                        const uint32_t b =
                            std::min<uint32_t>(255, (c & 255) + rim);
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
                    for (uint32_t k = k0 + (uint32_t)(rng() % (unsigned)step);
                         k < k1; k += (uint32_t)step) {
                        if (parts.size() >= kDustMaxParticles) {
                            break;
                        }
                        const uint32_t idx = order[k];
                        DustParticle p{};
                        p.x = (float)(idx % (uint32_t)W);
                        p.y = (float)(idx / (uint32_t)W);
                        const float speed = rnd(140.0f, 540.0f) * sc;
                        p.vx = 0.949f * speed + rnd(-40.0f, 40.0f) * sc;
                        p.vy = -0.314f * speed + rnd(-90.0f, 50.0f) * sc;
                        p.age = 0;
                        p.life = std::min(rnd(0.55f, 1.25f),
                                          std::max(0.15f, remain * 0.97f));
                        p.phase = rnd(0.0f, 6.28f);
                        p.color = oldPx[idx];
                        p.size = std::clamp(
                            (int)std::lround(rnd(1.3f, 2.9f) * sc), 1, 6);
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
                p.y += (p.vy * ramp +
                        std::sin(p.age * 7.0f + p.phase) * 40.0f * sc) *
                       (float)dt;
                parts[keep++] = p;
            }
            parts.resize(keep);

            // The frame, plus the grains on top of it.
            shown = frame;
            for (const DustParticle& p : parts) {
                const float q = p.age / p.life;
                const uint32_t a256 = (uint32_t)((1.0f - q * q) * 256.0f);
                if (a256 < 6) {
                    continue;
                }
                const int x0 = (int)p.x, y0 = (int)p.y;
                const uint32_t col = p.color | 0xFF000000u;
                for (int yy = std::max(0, y0); yy < std::min(H, y0 + p.size);
                     yy++) {
                    uint32_t* row = shown.data() + (size_t)yy * W;
                    for (int xx = std::max(0, x0);
                         xx < std::min(W, x0 + p.size); xx++) {
                        row[xx] = live ? LiveOver(LiveScale(col, std::min(255u, a256)),
                                                  row[xx])
                                       : SlashLerp(row[xx], col, a256);
                    }
                }
            }
        }
        reveal->CopyFromMemory(nullptr, shown.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

// ---------------------------------------------------------------------------
// The anime drawing-process transition (2.60 s timeline, scaled to the
// setting). Everything heavy (XDoG + chroma-Sobel line art, Kuwahara cel
// colour, subject mask, bounds, outline) is baked ONCE in Prepare(), before
// the timer starts. A frame only samples the baked textures and runs
// smoothstep math. No subject (coverage < 1.5%) = skip the empty subject
// phase: the clock starts at 0.72 s and the whole thing lasts 1.88 s.
// ---------------------------------------------------------------------------

constexpr float kAnimeLenSub = 2.60f;
constexpr float kAnimeLenNoSub = 1.88f;
constexpr float kAnimeSkip = 0.72f;
constexpr float kAnimePreEnd = 0.42f;
constexpr float kAnimeSlant = 0.20f;
constexpr float kAnimeAxis = 0.66f;
constexpr float kAnimeFgS[4] = {0.40f, 0.84f, 1.28f, 1.68f};
constexpr float kAnimeFgE[4] = {0.78f, 1.22f, 1.66f, 2.08f};
constexpr float kAnimeFgEdge[4] = {0.002f, 0.002f, 0.002f, 0.002f};
constexpr float kAnimeBgS[4] = {0.72f, 1.08f, 1.44f, 1.78f};
constexpr float kAnimeBgE[4] = {1.88f, 2.18f, 2.46f, 2.60f};
constexpr float kAnimeBgEdge[4] = {0.002f, 0.002f, 0.002f, 0.002f};
constexpr float kAnimeBgHalf[4] = {0.78f, 0.78f, 0.78f, 0.78f};

inline float AnimeSmooth(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline float AnimeSS(float e0, float e1, float x) {
    return AnimeSmooth((x - e0) / (e1 - e0));
}

// Steady-glide easing: smooth start / end, readable mid-travel.
inline float AnimeGlide(float u) {
    u = std::clamp(u, 0.0f, 1.0f);
    const float s = u * u * (3.0f - 2.0f * u);
    return u + (s - u) * 0.55f;
}

inline uint32_t AnimePack(float r, float g, float b) {
    auto c = [](float v) {
        return (uint32_t)(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f);
    };
    return 0xFF000000u | (c(r) << 16) | (c(g) << 8) | c(b);
}

// Separable convolution of one float plane (edges repeat).
void AnimeConv(const float* in, float* out, float* tmp, int W, int H,
               const std::vector<float>& k) {
    const int r = (int)k.size() / 2;
    for (int y = 0; y < H; y++) {
        const float* a = in + (size_t)y * W;
        float* t = tmp + (size_t)y * W;
        for (int x = 0; x < W; x++) {
            float acc = 0;
            for (int i = -r; i <= r; i++) {
                acc += k[(size_t)(i + r)] * a[std::clamp(x + i, 0, W - 1)];
            }
            t[x] = acc;
        }
    }
    for (int y = 0; y < H; y++) {
        float* o = out + (size_t)y * W;
        for (int x = 0; x < W; x++) {
            float acc = 0;
            for (int i = -r; i <= r; i++) {
                acc += k[(size_t)(i + r)] *
                       tmp[(size_t)std::clamp(y + i, 0, H - 1) * W + x];
            }
            o[x] = acc;
        }
    }
}

void AnimeGauss(const float* in, float* out, float* tmp, int W, int H,
                float sigma, int r) {
    std::vector<float> k((size_t)(2 * r + 1));
    float sum = 0;
    for (int i = -r; i <= r; i++) {
        k[(size_t)(i + r)] = std::exp(-(float)(i * i) / (2 * sigma * sigma));
        sum += k[(size_t)(i + r)];
    }
    for (float& v : k) {
        v /= sum;
    }
    AnimeConv(in, out, tmp, W, H, k);
}

// The layer stack: old -> blue -> ink -> cel -> new, each mixed by its mask.
inline uint32_t AnimeChain(const float* m,
                           const uint32_t* const* tex,
                           size_t i,
                           uint32_t oldColor) {
    uint32_t c = oldColor;
    int start = 0;
    for (int k = 3; k >= 0; k--) {
        if (m[k] >= 0.999f) {
            c = tex[k][i];
            start = k + 1;
            break;
        }
    }
    for (int k = start; k < 4; k++) {
        if (m[k] > 0.002f) {
            c = SlashLerp(c, tex[k][i], (uint32_t)(m[k] * 256.0f));
        }
    }
    return c;
}

struct AnimeAnim;
DWORD WINAPI AnimeWorker(LPVOID parameter);

struct AnimeParams {
    int fgState[4];  // 0 not started, 1 sweeping, 2 done
    float fgLo[4], fgInv[4];
    int bgState[4];
    float bgHi[4], bgInv[4];
};

struct AnimeJob {
    AnimeAnim* self;
    int y0, y1;
    const AnimeParams* params;
};

struct AnimeOutPx {
    uint32_t idx;
    float prog;  // 0 (top of the silhouette) ... 1 (bottom)
    float fgc;   // slanted horizontal coordinate (for the pass-1 wipe)
    uint8_t a;
};

struct AnimeAnim {
    SIZE size{};
    bool live = false;  // live reveal: the final layer is see-through
    bool hasSubject = false;
    float maskCoverage = 0;
    float fgMin = 0, fgMax = 1;
    std::vector<uint32_t> oldPx, newPx, blueTex, inkTex, celTex, frame;
    std::vector<uint8_t> mask;  // cleanMask (0..255)
    std::vector<AnimeOutPx> outline;
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICImagingFactory* wic,
                 IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 DESKTOP_WALLPAPER_POSITION position,
                 const std::wstring& subjectPath) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 4 || H <= 4 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }

        // ---- C. clean subject mask: smoothstep(0.12, 0.88, raw) ----
        mask.clear();
        outline.clear();
        hasSubject = false;
        size_t covered = 0;
        if (!subjectPath.empty()) {
            D2D1_RECT_F place{};
            ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
                wic, subjectPath.c_str(), size, position, &place);
            UINT sw = 0, sh = 0;
            if (pic && SUCCEEDED(pic->GetSize(&sw, &sh)) && sw && sh) {
                std::vector<uint32_t> sp((size_t)sw * sh);
                if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4,
                                              (UINT)(sp.size() * 4),
                                              (BYTE*)sp.data()))) {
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
                            if (dx < 0 || dx >= W) {
                                continue;
                            }
                            const float raw =
                                (float)(sp[(size_t)y * sw + x] >> 24) / 255.0f;
                            const uint8_t c =
                                (uint8_t)std::lround(AnimeSS(0.12f, 0.88f, raw) * 255.0f);
                            mask[(size_t)dy * W + dx] = c;
                            if (c > 127) {
                                covered++;
                            }
                        }
                    }
                }
            }
        }
        maskCoverage = (float)covered / (float)N;
        hasSubject = !mask.empty() && maskCoverage >= 0.015f &&
                     maskCoverage < 0.97f;
        if (!hasSubject) {
            mask.clear();
            mask.shrink_to_fit();
        }

        // ---- tight slanted bounds + the silhouette outline ----
        if (hasSubject) {
            fgMin = 1e9f;
            fgMax = -1e9f;
            int minx = W, maxx = 0, miny = H, maxy = 0;
            for (int y = 0; y < H; y++) {
                const float slant = (0.5f - (y + 0.5f) / H) * kAnimeSlant;
                for (int x = 0; x < W; x++) {
                    if (mask[(size_t)y * W + x] > 25) {  // cleanMask > 0.1
                        const float f = (x + 0.5f) / W - slant;
                        fgMin = std::min(fgMin, f);
                        fgMax = std::max(fgMax, f);
                        minx = std::min(minx, x);
                        maxx = std::max(maxx, x);
                        miny = std::min(miny, y);
                        maxy = std::max(maxy, y);
                    }
                }
            }
            fgMin -= 0.02f;
            fgMax += 0.02f;
            if (g_unloading) return false;
            const float cx = 0.5f * (minx + maxx);
            const float spanY = (float)std::max(1, maxy - miny);
            const float maxDist =
                std::hypot(std::max(1.0f, 0.5f * (maxx - minx)), spanY);
            auto fgAt = [&](int x, int y) {
                return x >= 0 && x < W && y >= 0 && y < H &&
                       mask[(size_t)y * W + x] > 127;
            };
            static const int dx8[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
            static const int dy8[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
            static const int dx4[4] = {-1, 1, 0, 0};
            static const int dy4[4] = {0, 0, -1, 1};
            const int y0 = std::max(0, miny - 2), y1 = std::min(H - 1, maxy + 2);
            const int x0 = std::max(0, minx - 2), x1 = std::min(W - 1, maxx + 2);
            for (int y = y0; y <= y1; y++) {
                const float slant = (0.5f - (y + 0.5f) / H) * kAnimeSlant;
                for (int x = x0; x <= x1; x++) {
                    uint8_t a = 0;
                    if (!fgAt(x, y)) {
                        // dilated ring (about 1 px outside the mask)
                        for (int k = 0; k < 8 && !a; k++) {
                            if (fgAt(x + dx8[k], y + dy8[k])) {
                                a = 255;
                            }
                        }
                    } else {
                        // eroded ring (about 0.8 px inside): ~1.8 px in all
                        for (int k = 0; k < 4 && !a; k++) {
                            if (!fgAt(x + dx4[k], y + dy4[k])) {
                                a = 200;
                            }
                        }
                    }
                    if (!a) {
                        continue;
                    }
                    // arc-vertical progress from (cx, topY) down to botY
                    const float vert =
                        std::clamp(((float)y - miny) / spanY, 0.0f, 1.0f);
                    const float arc =
                        std::hypot((float)x - cx, (float)y - miny) / maxDist;
                    const float prog =
                        std::clamp(0.7f * vert + 0.3f * arc, 0.0f, 1.0f);
                    outline.push_back({(uint32_t)((size_t)y * W + x), prog,
                                       (x + 0.5f) / W - slant, a});
                }
            }
        }

        // ---- A. XDoG + chroma Sobel line art (pure edge contrast) ----
        blueTex.resize(N);
        inkTex.resize(N);
        std::vector<uint8_t> eK(N);
        {
            std::vector<float> src(N), tmp(N), g2(N), g1[3];
            for (int c = 0; c < 3; c++) {
                g1[c].resize(N);
            }
            for (size_t i = 0; i < N; i++) {
                const uint32_t p = newPx[i];
                src[i] = (0.299f * ((p >> 16) & 255) + 0.587f * ((p >> 8) & 255) +
                          0.114f * (p & 255)) * (1.0f / 255.0f);
            }
            AnimeGauss(src.data(), g2.data(), tmp.data(), W, H, 2.1f, 4);
            if (g_unloading) return false;
            for (int c = 0; c < 3; c++) {
                const int shift = c == 0 ? 16 : c == 1 ? 8 : 0;
                for (size_t i = 0; i < N; i++) {
                    src[i] = (float)((newPx[i] >> shift) & 255) * (1.0f / 255.0f);
                }
                AnimeGauss(src.data(), g1[c].data(), tmp.data(), W, H, 0.9f, 2);
                if (g_unloading) return false;
            }
            for (int y = 0; y < H; y++) {
                if (g_unloading) return false;
                for (int x = 0; x < W; x++) {
                    const size_t i = (size_t)y * W + x;
                    const float L1 = 0.299f * g1[0][i] + 0.587f * g1[1][i] +
                                     0.114f * g1[2][i];
                    const float dogL = std::max(0.0f, g2[i] - L1) * 4.5f;
                    float chroma = 0.0f;
                    if (x > 0 && y > 0 && x < W - 1 && y < H - 1) {
                        float best = 0.0f;
                        for (int c = 0; c < 3; c++) {
                            const float* p = g1[c].data();
                            const float gx =
                                (p[i - W + 1] + 2 * p[i + 1] + p[i + W + 1]) -
                                (p[i - W - 1] + 2 * p[i - 1] + p[i + W - 1]);
                            const float gy =
                                (p[i + W - 1] + 2 * p[i + W] + p[i + W + 1]) -
                                (p[i - W - 1] + 2 * p[i - W] + p[i - W + 1]);
                            best = std::max(best, gx * gx + gy * gy);
                        }
                        chroma = std::sqrt(best) * 0.25f;  // normalised Sobel
                    }
                    const float rawEdge = std::max(dogL, chroma * 0.65f);
                    const float eBlue = AnimeSS(0.030f, 0.105f, rawEdge);
                    const float eBlack = AnimeSS(0.038f, 0.095f, rawEdge);
                    const float wb = eBlue * 0.80f;
                    blueTex[i] = AnimePack(0.96f + (0.37f - 0.96f) * wb,
                                           0.97f + (0.62f - 0.97f) * wb,
                                           0.99f + (0.91f - 0.99f) * wb);
                    const float wk = eBlack * 0.90f;
                    inkTex[i] = AnimePack(0.98f + (0.114f - 0.98f) * wk,
                                          0.968f + (0.114f - 0.968f) * wk,
                                          0.94f + (0.133f - 0.94f) * wk);
                    eK[i] = (uint8_t)std::lround(eBlack * 255.0f);
                }
            }
        }

        // ---- B. flat matte cel colour: 5x5 Kuwahara (no floor() banding),
        // sat * 0.76, lifted blacks / tamed highlights, ink on top ----
        celTex.resize(N);
        {
            std::vector<float> src(N), tmp(N), bl(N), bl2(N), bc[3];
            for (int c = 0; c < 3; c++) {
                bc[c].resize(N);
            }
            const std::vector<float> box3(3, 1.0f / 3.0f);
            for (int c = 0; c < 3; c++) {
                const int shift = c == 0 ? 16 : c == 1 ? 8 : 0;
                for (size_t i = 0; i < N; i++) {
                    src[i] = (float)((newPx[i] >> shift) & 255) * (1.0f / 255.0f);
                }
                AnimeConv(src.data(), bc[c].data(), tmp.data(), W, H, box3);
                if (g_unloading) return false;
            }
            for (size_t i = 0; i < N; i++) {
                const uint32_t p = newPx[i];
                src[i] = (0.299f * ((p >> 16) & 255) + 0.587f * ((p >> 8) & 255) +
                          0.114f * (p & 255)) * (1.0f / 255.0f);
            }
            AnimeConv(src.data(), bl.data(), tmp.data(), W, H, box3);
            for (size_t i = 0; i < N; i++) {
                src[i] *= src[i];
            }
            AnimeConv(src.data(), bl2.data(), tmp.data(), W, H, box3);
            if (g_unloading) return false;
            // pow(cel, 0.90) as a look-up table
            float lut[1025];
            for (int i = 0; i <= 1024; i++) {
                lut[i] = std::pow(i / 1024.0f, 0.90f);
            }
            auto grade = [&](float v) {
                v = std::clamp(v, 0.0f, 1.0f);
                return 0.11f + (0.89f - 0.11f) * lut[(int)(v * 1024.0f)];
            };
            for (int y = 0; y < H; y++) {
                if (g_unloading) return false;
                for (int x = 0; x < W; x++) {
                    const size_t i = (size_t)y * W + x;
                    // 4 overlapping 3x3 quadrants: keep the flattest one
                    size_t bestJ = i;
                    float bestV = 1e9f;
                    for (int q = 0; q < 4; q++) {
                        const int qx = std::clamp(x + ((q & 1) ? 1 : -1), 0, W - 1);
                        const int qy = std::clamp(y + ((q & 2) ? 1 : -1), 0, H - 1);
                        const size_t j = (size_t)qy * W + qx;
                        const float v = bl2[j] - bl[j] * bl[j];
                        if (v < bestV) {
                            bestV = v;
                            bestJ = j;
                        }
                    }
                    float r = bc[0][bestJ], g = bc[1][bestJ], b = bc[2][bestJ];
                    const float L = 0.299f * r + 0.587f * g + 0.114f * b;
                    r = L + (r - L) * 0.76f;
                    g = L + (g - L) * 0.76f;
                    b = L + (b - L) * 0.76f;
                    r = grade(r);
                    g = grade(g);
                    b = grade(b);
                    const float w = 0.62f * (eK[i] * (1.0f / 255.0f));
                    celTex[i] = AnimePack(r + (0.11f - r) * w, g + (0.11f - g) * w,
                                          b + (0.13f - b) * w);
                }
            }
        }
        // Art layers are baked; the "new" layer now shows the live wallpaper.
        if (live) std::fill(newPx.begin(), newPx.end(), 0u);
        frame = oldPx;
        return true;
    }

    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        for (std::vector<uint32_t>* v :
             {&oldPx, &newPx, &blueTex, &inkTex, &celTex, &frame}) {
            v->clear();
            v->shrink_to_fit();
        }
        mask.clear();
        mask.shrink_to_fit();
        outline.clear();
        outline.shrink_to_fit();
    }

    // Per-frame composite: samples baked textures + smoothstep only.
    void RenderRows(int y0, int y1, const AnimeParams& p) {
        const int W = size.cx, H = size.cy;
        const float invW = 1.0f / (float)W, invH = 1.0f / (float)H;
        const uint32_t* tex[4] = {blueTex.data(), inkTex.data(), celTex.data(),
                                  newPx.data()};
        for (int y = y0; y < y1; y++) {
            const float v = (y + 0.5f) * invH;
            const float slant = (0.5f - v) * kAnimeSlant;
            const float axis = kAnimeAxis + slant;  // bgAxisX
            uint32_t* row = frame.data() + (size_t)y * W;
            for (int x = 0; x < W; x++) {
                const size_t i = (size_t)y * W + x;
                const float u = (x + 0.5f) * invW;
                const uint32_t sm = hasSubject ? mask[i] : 0u;
                const uint32_t oc = oldPx[i];
                uint32_t bgc = oc, fgc = oc;
                float m[4];
                if (sm < 255) {
                    const float d = std::fabs(u - axis);  // bgDist
                    for (int k = 0; k < 4; k++) {
                        m[k] = p.bgState[k] == 0
                                   ? 0.0f
                                   : p.bgState[k] == 2
                                         ? 1.0f
                                         : AnimeSmooth((p.bgHi[k] - d) * p.bgInv[k]);
                    }
                    bgc = AnimeChain(m, tex, i, oc);
                }
                if (sm > 0) {
                    const float f = u - slant;  // fgCoord
                    for (int k = 0; k < 4; k++) {
                        m[k] = p.fgState[k] == 0
                                   ? 0.0f
                                   : p.fgState[k] == 2
                                         ? 1.0f
                                         : AnimeSmooth((f - p.fgLo[k]) * p.fgInv[k]);
                    }
                    fgc = AnimeChain(m, tex, i, oc);
                }
                row[x] = sm == 0     ? bgc
                         : sm == 255 ? fgc
                                     : SlashLerp(bgc, fgc, sm + (sm >> 7));
            }
        }
    }

    // time: 0..1 through the transition.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty()) {
            return;
        }
        const int H = size.cy;
        const double t = std::clamp(time, 0.0, 1.0);
        if (t <= 0.0) {
            frame = oldPx;
        } else if (t >= 1.0) {
            frame = newPx;  // exactly the unmodified new picture
        } else {
            // No subject: the clock starts at 0.72 s (strip 1 begins at once).
            const float ts = hasSubject
                                 ? (float)(t * kAnimeLenSub)
                                 : kAnimeSkip + (float)(t * kAnimeLenNoSub);
            AnimeParams p{};
            bool any = false;
            for (int k = 0; k < 4; k++) {
                // Subject pass k: slanted front, right to left, over the
                // subject's own tight bounds.
                if (!hasSubject || ts <= kAnimeFgS[k]) {
                    p.fgState[k] = 0;
                } else if (ts >= kAnimeFgE[k]) {
                    p.fgState[k] = 2;
                    any = true;
                } else {
                    const float e = AnimeGlide((ts - kAnimeFgS[k]) /
                                               (kAnimeFgE[k] - kAnimeFgS[k]));
                    const float edge = kAnimeFgEdge[k];
                    const float pad = 0.0f;
                    const float a = fgMax + pad, b = fgMin - pad;
                    const float front = a + (b - a) * e;
                    p.fgState[k] = 1;
                    p.fgLo[k] = front - edge;
                    p.fgInv[k] = 1.0f / (2 * edge);
                    any = true;
                }
                // Background strip k: opens both ways from the shared axis.
                if (ts <= kAnimeBgS[k]) {
                    p.bgState[k] = 0;
                } else if (ts >= kAnimeBgE[k]) {
                    p.bgState[k] = 2;
                    any = true;
                } else {
                    const float e = AnimeGlide((ts - kAnimeBgS[k]) /
                                               (kAnimeBgE[k] - kAnimeBgS[k]));
                    const float edge = kAnimeBgEdge[k];
                    // (starts at -edge so a strip never pops in half-visible)
                    const float hw = -edge + (kAnimeBgHalf[k] + edge) * e;
                    p.bgState[k] = 1;
                    p.bgHi[k] = hw + edge;
                    p.bgInv[k] = 1.0f / (2 * edge);
                    any = true;
                }
            }
            if (!any) {
                frame = oldPx;
            } else {
                int n = (int)std::min<DWORD>(
                    4, std::max<DWORD>(
                           1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
                if (H < 240) {
                    n = 1;
                }
                const int band = (H + n - 1) / n;
                AnimeJob jobs[4];
                HANDLE threads[4];
                int started = 0;
                for (int i = 1; i < n; i++) {
                    const int y0 = i * band;
                    const int y1 = std::min(H, (i + 1) * band);
                    if (y0 >= y1) {
                        break;
                    }
                    jobs[i] = {this, y0, y1, &p};
                    HANDLE th = RawCreateThread(nullptr, 0, AnimeWorker,
                                                &jobs[i], 0, nullptr);
                    if (th) {
                        threads[started++] = th;
                    } else {
                        RenderRows(y0, y1, p);
                    }
                }
                RenderRows(0, std::min(H, band), p);
                if (started) {
                    WaitForMultipleObjects((DWORD)started, threads, TRUE,
                                           INFINITE);
                    for (int i = 0; i < started; i++) {
                        CloseHandle(threads[i]);
                    }
                }
            }
            // Pre-pass: sky-blue silhouette stroke (#63A4F2), traced from the
            // top down both sides, times (1 - fgMask1).
            if (hasSubject && p.fgState[0] != 2) {
                const float P = AnimeGlide(ts / kAnimePreEnd) * 1.02f;
                for (const AnimeOutPx& o : outline) {
                    if (o.prog > P) {
                        continue;
                    }
                    float keep = 1.0f;
                    if (p.fgState[0] == 1) {
                        keep = 1.0f - AnimeSmooth((o.fgc - p.fgLo[0]) * p.fgInv[0]);
                    }
                    const uint32_t a256 =
                        (uint32_t)((o.a * (1.0f / 255.0f)) * keep * 256.0f);
                    if (a256) {
                        frame[o.idx] = SlashLerp(frame[o.idx], 0xFF63A4F2u, a256);
                    }
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

DWORD WINAPI AnimeWorker(LPVOID parameter) {
    auto* job = (AnimeJob*)parameter;
    job->self->RenderRows(job->y0, job->y1, *job->params);
    return 0;
}

// ---------------------------------------------------------------------------
// The "Breathe" transition (colour-first). Everything heavy is baked ONCE in
// Prepare() (before the timer starts): a tiny spatial colour wash (32x18) and
// a soft, dreamy copy of the new picture (192x108). A frame only samples
// textures and runs smoothstep math.
// Chain per pixel: old -> calm mono -> lit by the new palette -> pure colour
// wash -> soft new form -> sharp new picture.
// ---------------------------------------------------------------------------

constexpr float kBreatheSpread = 0.55f;
constexpr float kBreatheScale = 0.018f;

struct BreatheAnim;
DWORD WINAPI BreatheWorker(LPVOID parameter);

struct BreatheJob {
    BreatheAnim* self;
    int y0, y1;
    float p, pFlow;
};

// Area-average shrink of a monitor-sized picture to w x h (once).
inline void BreatheShrink(const std::vector<uint32_t>& src, int W, int H,
                          int w, int h, std::vector<uint32_t>* out) {
    out->assign((size_t)w * h, 0xFF000000u);
    for (int y = 0; y < h; y++) {
        const int y0 = (int)((long long)y * H / h);
        const int y1 = std::max(y0 + 1, (int)((long long)(y + 1) * H / h));
        const int sy = std::max(1, (y1 - y0) / 6);
        for (int x = 0; x < w; x++) {
            const int x0 = (int)((long long)x * W / w);
            const int x1 = std::max(x0 + 1, (int)((long long)(x + 1) * W / w));
            const int sx = std::max(1, (x1 - x0) / 6);
            unsigned r = 0, g = 0, b = 0, n = 0;
            for (int yy = y0; yy < y1 && yy < H; yy += sy) {
                for (int xx = x0; xx < x1 && xx < W; xx += sx) {
                    const uint32_t c = src[(size_t)yy * W + xx];
                    r += (c >> 16) & 255;
                    g += (c >> 8) & 255;
                    b += c & 255;
                    n++;
                }
            }
            n = std::max(n, 1u);
            (*out)[(size_t)y * w + x] = 0xFF000000u | ((r / n) << 16) |
                                        ((g / n) << 8) | (b / n);
        }
    }
}

// Two separable box passes (a close match for a light Gaussian).
inline void BreatheBlur(std::vector<uint32_t>& img, int w, int h, int r,
                        int passes) {
    std::vector<uint32_t> tmp(img.size());
    for (int i = 0; i < passes; i++) {
        FrostBlurLines(img.data(), tmp.data(), h, w, 1, (size_t)w, r);
        FrostBlurLines(tmp.data(), img.data(), w, h, (size_t)w, 1, r);
    }
}

struct BreatheAnim {
    static constexpr int kWashW = 32, kWashH = 18;
    static constexpr int kSoftW = 192, kSoftH = 108;
    bool live = false;  // live reveal: the sharp stage is see-through

    SIZE size{};
    bool hasSubject = false;
    std::vector<uint32_t> oldPx, newPx, frame;
    std::vector<uint8_t> mask;  // cleanMask 0..255 (only if hasSubject)
    std::vector<uint32_t> washTex, softTex;
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICImagingFactory* wic,
                 IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 DESKTOP_WALLPAPER_POSITION position,
                 const std::wstring& subjectPath) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 4 || H <= 4 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        frame = oldPx;

        // ---- optional subject mask: smoothstep(0.12, 0.88, raw) ----
        mask.clear();
        hasSubject = false;
        size_t covered = 0;
        if (!subjectPath.empty()) {
            D2D1_RECT_F place{};
            ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
                wic, subjectPath.c_str(), size, position, &place);
            UINT sw = 0, sh = 0;
            if (pic && SUCCEEDED(pic->GetSize(&sw, &sh)) && sw && sh) {
                std::vector<uint32_t> sp((size_t)sw * sh);
                if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4,
                                              (UINT)(sp.size() * 4),
                                              (BYTE*)sp.data()))) {
                    mask.assign(N, 0);
                    const int sx0 = (int)std::floor(place.left);
                    const int sy0 = (int)std::floor(place.top);
                    for (int y = 0; y < (int)sh; y++) {
                        const int dy = y + sy0;
                        if (dy < 0 || dy >= H) continue;
                        for (int x = 0; x < (int)sw; x++) {
                            const int dx = x + sx0;
                            if (dx < 0 || dx >= W) continue;
                            const float raw =
                                (float)(sp[(size_t)y * sw + x] >> 24) / 255.0f;
                            const uint8_t c = (uint8_t)std::lround(
                                AnimeSS(0.12f, 0.88f, raw) * 255.0f);
                            mask[(size_t)dy * W + dx] = c;
                            if (c > 127) covered++;
                        }
                    }
                }
            }
        }
        hasSubject = !mask.empty() && (float)covered / (float)N >= 0.015f &&
                     covered < N * 97 / 100;
        if (!hasSubject) {
            mask.clear();
            mask.shrink_to_fit();
        }
        if (g_unloading) return false;

        // ---- colorWashTex: ~32x18, 2 light blurs, then enriched ----
        BreatheShrink(newPx, W, H, kWashW, kWashH, &washTex);
        BreatheBlur(washTex, kWashW, kWashH, 1, 2);
        for (uint32_t& c : washTex) {
            float r = ((c >> 16) & 255) / 255.0f;
            float g = ((c >> 8) & 255) / 255.0f;
            float b = (c & 255) / 255.0f;
            const float L = 0.299f * r + 0.587f * g + 0.114f * b;
            r = L + (r - L) * 1.18f;  // sat *= 1.18
            g = L + (g - L) * 1.18f;
            b = L + (b - L) * 1.18f;
            auto lift = [](float v) {
                v = std::pow(std::clamp(v, 0.0f, 1.0f), 0.92f);
                return 0.06f + (0.96f - 0.06f) * v;  // lift crushed blacks
            };
            c = AnimePack(lift(r), lift(g), lift(b));
        }

        // ---- softNewTex: ~1/10 resolution, 1-2 blurs ----
        BreatheShrink(newPx, W, H, kSoftW, kSoftH, &softTex);
        BreatheBlur(softTex, kSoftW, kSoftH, 1, 2);
        if (live) std::fill(newPx.begin(), newPx.end(), 0u);
        return true;
    }

    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        for (std::vector<uint32_t>* v :
             {&oldPx, &newPx, &frame, &washTex, &softTex}) {
            v->clear();
            v->shrink_to_fit();
        }
        mask.clear();
        mask.shrink_to_fit();
    }

    // Per frame: table lookups and integer blends.
    void RenderRows(int y0, int y1, float p, float pFlow) {
        struct Step {
            uint16_t drain, tint, wash, soft, sharp;  // 0..256
            float lead, invOld, invNew;
        };
        struct Table {
            Step s[1025];
            Table() {
                for (int i = 0; i <= 1024; i++) {
                    const float q = i / 1024.0f;
                    auto w = [](float v) {
                        return (uint16_t)(v * 256.0f + 0.5f);
                    };
                    s[i] = {
                        w(AnimeSS(0.0f, 0.36f, q)),
                        w(AnimeSS(0.16f, 0.48f, q) * 0.85f),
                        w(AnimeSS(0.32f, 0.58f, q)),
                        w(AnimeSS(0.46f, 0.74f, q)),
                        w(AnimeSS(0.64f, 1.0f, q)),
                        0.14f * AnimeSS(0.36f, 0.60f, q),
                        1.0f / (1.0f + kBreatheScale * AnimeSS(0.0f, 0.55f, q)),
                        1.0f / (1.0f + kBreatheScale *
                                           (1.0f - AnimeSS(0.45f, 1.0f, q)))};
                }
            }
        };
        static const Table table;

        const int W = size.cx, H = size.cy;
        const float Cx = W * 0.5f, Cy = H * 0.5f;
        const float sinP = std::sin(p * 3.14159265f);
        const float stepX = 0.82f * kBreatheSpread / W;
        const float washX = (float)kWashW / W, washY = (float)kWashH / H;
        const float softX = (float)kSoftW / W, softY = (float)kSoftH / H;
        for (int y = y0; y < y1; y++) {
            const float v = (y + 0.5f) / H;
            const float base = pFlow * (1.0f + kBreatheSpread) -
                               (1.0f - v) * 0.18f * kBreatheSpread;
            const float dy = y + 0.5f - Cy;
            uint32_t* row = frame.data() + (size_t)y * W;
            const uint32_t* oldRow = oldPx.data() + (size_t)y * W;
            for (int x = 0; x < W; x++) {
                const int li = std::clamp(
                    (int)((base - (x + 0.5f) * stepX) * 1024.0f + 0.5f), 0,
                    1024);
                if (li == 0) {  // the wave hasn't arrived: untouched
                    row[x] = oldRow[x];
                    continue;
                }
                int mi = li;
                if (hasSubject) {
                    const int m = mask[(size_t)y * W + x];
                    if (m) {
                        mi = std::min(1024, li + (int)(table.s[li].lead * sinP *
                                                       m * (1024.0f / 255.0f)));
                    }
                }
                const Step& a = table.s[li];
                const Step& b = table.s[mi];
                const float dx = x + 0.5f - Cx;
                const float nx = Cx + dx * b.invNew, ny = Cy + dy * b.invNew;
                if (b.sharp >= 256) {
                    row[x] = SlashSample(newPx.data(), W, H, nx, ny);
                    continue;
                }
                uint32_t wash = 0;
                if (a.tint || a.wash) {
                    wash = SlashSample(washTex.data(), kWashW, kWashH,
                                       nx * washX, ny * washY);
                }
                uint32_t col = wash;
                if (a.wash < 256) {
                    const uint32_t old = SlashSample(
                        oldPx.data(), W, H, Cx + dx * a.invOld,
                        Cy + dy * a.invOld);
                    const int L = (54 * (int)((old >> 16) & 255) +
                                   183 * (int)((old >> 8) & 255) +
                                   19 * (int)(old & 255)) >> 8;
                    const int mono = 20 + ((L * 215) >> 8);
                    col = SlashLerp(old, 0xFF000000u | (uint32_t)mono * 0x010101u,
                                    a.drain);
                    if (a.tint) {
                        const int Lw = L + (L >> 7);
                        uint32_t out = 0xFF000000u;
                        for (int sh = 0; sh <= 16; sh += 8) {
                            const int wc = (wash >> sh) & 255;
                            const int mul = (mono * wc * 373) >> 16;
                            const int scr =
                                255 - (((255 - mono) * (255 - wc)) >> 8);
                            const int tc = mul + (((scr - mul) * Lw) >> 8);
                            int c = (col >> sh) & 255;
                            c += ((tc - c) * a.tint) >> 8;
                            out |= (uint32_t)std::clamp(c, 0, 255) << sh;
                        }
                        col = out;
                    }
                    if (a.wash) {
                        col = SlashLerp(col, wash, a.wash);
                    }
                }
                if (b.soft) {
                    col = SlashLerp(col,
                                    SlashSample(softTex.data(), kSoftW, kSoftH,
                                                nx * softX, ny * softY),
                                    b.soft);
                }
                if (b.sharp) {
                    // (Live reveal: newPx is empty, so this fades alpha too.)
                    col = SlashLerp(col,
                                    SlashSample(newPx.data(), W, H, nx, ny),
                                    b.sharp);
                }
                row[x] = col;
            }
        }
    }

    // time: 0..1 through the transition.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty()) {
            return;
        }
        const int H = size.cy;
        const double t = std::clamp(time, 0.0, 1.0);
        if (t <= 0.0) {
            frame = oldPx;
        } else if (t >= 1.0) {
            frame = newPx;  // exactly the unmodified new picture
        } else {
            const float p = (float)t;
            const float easeP = p * p * (3.0f - 2.0f * p);
            const float pFlow = p + (easeP - p) * 0.65f;  // mix(p, easeP, 0.65)
            int n = (int)std::min<DWORD>(
                4, std::max<DWORD>(
                       1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
            if (H < 240) {
                n = 1;
            }
            const int band = (H + n - 1) / n;
            BreatheJob jobs[4];
            HANDLE threads[4];
            int started = 0;
            for (int i = 1; i < n; i++) {
                const int y0 = i * band;
                const int y1 = std::min(H, (i + 1) * band);
                if (y0 >= y1) {
                    break;
                }
                jobs[i] = {this, y0, y1, p, pFlow};
                HANDLE th = RawCreateThread(nullptr, 0, BreatheWorker,
                                            &jobs[i], 0, nullptr);
                if (th) {
                    threads[started++] = th;
                } else {
                    RenderRows(y0, y1, p, pFlow);
                }
            }
            RenderRows(0, std::min(H, band), p, pFlow);
            if (started) {
                WaitForMultipleObjects((DWORD)started, threads, TRUE, INFINITE);
                for (int i = 0; i < started; i++) {
                    CloseHandle(threads[i]);
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

DWORD WINAPI BreatheWorker(LPVOID parameter) {
    auto* job = (BreatheJob*)parameter;
    job->self->RenderRows(job->y0, job->y1, job->p, job->pFlow);
    return 0;
}

// A few-pixel sample (same size and layout as SampleScreen) of how Windows'
// own still wallpaper looks on a monitor. This is what shows if Wallpaper
// Engine's window is empty for a moment.
std::vector<DWORD> SampleStillFull(IWICImagingFactory* wic,
                               const std::wstring& path,
                               SIZE size,
                               DESKTOP_WALLPAPER_POSITION position,
                               COLORREF background) {
    std::vector<DWORD> out;
    if (!wic || path.empty() || size.cx <= 0 || size.cy <= 0) {
        return out;
    }
    try {
        D2D1_RECT_F place{};
        ComPtr<IWICBitmapSource> picture =
            LoadWallpaperPicture(wic, path.c_str(), size, position, &place);
        if (!picture) {
            return out;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        std::vector<uint32_t> full;
        if (!SlashAnim::Compose(picture.Get(), place, size, bg, &full) ||
            full.size() != (size_t)size.cx * (size_t)size.cy) {
            return out;
        }
        const int W = size.cx, H = size.cy;
        out.assign((size_t)kScreenSampleWidth * kScreenSampleHeight, 0);
        for (int sy = 0; sy < kScreenSampleHeight; sy++) {
            const int y0 = sy * H / kScreenSampleHeight;
            const int y1 =
                std::max(y0 + 1, (sy + 1) * H / kScreenSampleHeight);
            const int stepY = std::max(1, (y1 - y0) / 4);
            for (int sx = 0; sx < kScreenSampleWidth; sx++) {
                const int x0 = sx * W / kScreenSampleWidth;
                const int x1 =
                    std::max(x0 + 1, (sx + 1) * W / kScreenSampleWidth);
                const int stepX = std::max(1, (x1 - x0) / 4);
                unsigned r = 0, g = 0, b = 0, n = 0;
                for (int y = y0; y < y1 && y < H; y += stepY) {
                    for (int x = x0; x < x1 && x < W; x += stepX) {
                        const uint32_t c = full[(size_t)y * W + x];
                        r += (c >> 16) & 255;
                        g += (c >> 8) & 255;
                        b += c & 255;
                        n++;
                    }
                }
                n = std::max(n, 1u);
                out[(size_t)sy * kScreenSampleWidth + sx] =
                    ((r / n) << 16) | ((g / n) << 8) | (b / n);
            }
        }
    } catch (...) {
        out.clear();
    }
    return out;
}

// Cached, cheaper version of SampleStillFull: worked out on a 1/8-size copy,
// and remembered, so only the first time costs anything.
SRWLOCK g_stillLock = SRWLOCK_INIT;
std::wstring g_stillPath;
SIZE g_stillSize{};
int g_stillPos = -1;
COLORREF g_stillBg = 0;
std::vector<DWORD> g_stillSample;

std::vector<DWORD> SampleStill(IWICImagingFactory* wic,
                               const std::wstring& path,
                               SIZE size,
                               DESKTOP_WALLPAPER_POSITION position,
                               COLORREF background) {
    AcquireSRWLockShared(&g_stillLock);
    if (!g_stillSample.empty() && g_stillSize.cx == size.cx &&
        g_stillSize.cy == size.cy && g_stillPos == (int)position &&
        g_stillBg == background &&
        _wcsicmp(g_stillPath.c_str(), path.c_str()) == 0) {
        std::vector<DWORD> copy = g_stillSample;
        ReleaseSRWLockShared(&g_stillLock);
        return copy;
    }
    ReleaseSRWLockShared(&g_stillLock);
    SIZE work = size;
    if (position != DWPOS_CENTER && position != DWPOS_TILE) {
        work.cx = std::max<LONG>(kScreenSampleWidth * 2, size.cx / 8);
        work.cy = std::max<LONG>(kScreenSampleHeight * 2, size.cy / 8);
    }
    std::vector<DWORD> out =
        SampleStillFull(wic, path, work, position, background);
    if (!out.empty()) {
        AcquireSRWLockExclusive(&g_stillLock);
        g_stillPath = path;
        g_stillSize = size;
        g_stillPos = (int)position;
        g_stillBg = background;
        g_stillSample = out;
        ReleaseSRWLockExclusive(&g_stillLock);
    }
    return out;
}

// Works the still out in the background when the picker opens, so the first
// Enter already finds it ready.
struct StillPrewarm {
    RECT monitor;
};

DWORD WINAPI StillPrewarmThread(LPVOID parameter) {
    std::unique_ptr<StillPrewarm> job((StillPrewarm*)parameter);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (!g_unloading) {
        DESKTOP_WALLPAPER_POSITION position = DWPOS_FILL;
        COLORREF background = 0;
        ComPtr<IDesktopWallpaper> wallpaper;
        if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr,
                                       CLSCTX_ALL,
                                       IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
            wallpaper->GetPosition(&position);
            wallpaper->GetBackgroundColor(&background);
        }
        ComPtr<IWICImagingFactory> wic;
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                       CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(wic.GetAddressOf())))) {
            const SIZE size{job->monitor.right - job->monitor.left,
                            job->monitor.bottom - job->monitor.top};
            const std::wstring path = CurrentWallpaperPath(job->monitor);
            if (!path.empty()) {
                SampleStill(wic.Get(), path, size, position, background);
            }
        }
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    g_threads--;
    return 0;
}

void StartStillPrewarm(const RECT& monitor) {
    if (g_unloading) {
        return;
    }
    g_threads++;
    auto* job = new StillPrewarm{monitor};
    HANDLE thread = CreateThread(nullptr, 0, StillPrewarmThread, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        delete job;
    }
}

// True when the screen (`now`) looks like Windows' still: at the places where
// the old picture and the still differ, `now` matches the still (a few places
// are allowed to differ: icons, the taskbar).
bool SampleIsStill(const std::vector<DWORD>& now,
                   const std::vector<DWORD>& still,
                   const std::vector<size_t>& places) {
    if (places.size() < 40 || still.empty()) {
        return false;
    }
    size_t off = 0;
    for (size_t i : places) {
        if (i >= now.size() || i >= still.size() ||
            PixelDiffers(now[i], still[i], 40)) {
            off++;
        }
    }
    return off * 5 <= places.size();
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
    // Wallpaper Engine: project.json to open at the end (empty = a normal
    // image; `path` is then the preview used for the transition).
    std::wstring weJson;
    std::wstring weExe;  // the setting (empty = auto-detect)
    int monitorIndex = 0;
    // Wallpaper Engine live reveal (see the thread).
    bool live = false;
    int liveSettleMs = 700;
    int liveMaxMs = 5000;
    bool radCover = false;  // show the new picture at once, then set it
};

// ---- Z-order helpers: put the transition above the clock widget and the YASB bar ----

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

// The highest window of the desktop layer: Progman, or (Windows 10 layout) a
// visible top-level WorkerW that paints the wallpaper / holds the icons.
static HWND FindDesktopTop() {
    HWND progman = FindWindow(L"Progman", nullptr);
    if (!progman) {
        return nullptr;
    }
    for (HWND w = GetTopWindow(nullptr); w; w = GetWindow(w, GW_HWNDNEXT)) {
        if (w == progman) {
            return progman;
        }
        wchar_t cls[16] = {};
        GetClassName(w, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, L"WorkerW") == 0 && IsWindowVisible(w)) {
            return w;
        }
    }
    return progman;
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
    HWND clock = coverWidgets ? FindWindow(L"WhDesktopClock_Clock", nullptr)
                              : nullptr;
    if (clock && (!IsWindowVisible(clock) || isTopmost(clock))) {
        clock = nullptr;
    }
    // A clock that is below the desktop layer can't be used as the anchor.
    if (clock) {
        HWND top = FindDesktopTop();
        if (top && ZIsAbove(top, clock)) {
            clock = nullptr;
        }
    }
    // No clock: just above the whole desktop layer (on Windows 10 that can be
    // a WorkerW sitting above Progman, which is what paints the wallpaper).
    HWND desktopTop = FindDesktopTop();
    HWND target = clock ? clock : (desktopTop ? desktopTop : progman);

    HWND prev = GetWindow(target, GW_HWNDPREV);
    if (prev == window) {
        return;  // already directly above the target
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

struct BarList {
    HWND self;
    HWND bars[8];
    int count;
};

// Collects every visible YASB bar window (one per monitor).
static BOOL CALLBACK CollectBarsProc(HWND w, LPARAM lp) {
    BarList* list = (BarList*)lp;
    if (w == list->self || !IsWindowVisible(w) || list->count >= 8) {
        return TRUE;
    }
    wchar_t title[128]{};
    GetWindowText(w, title, ARRAYSIZE(title));
    for (wchar_t* p = title; *p; p++) {
        *p = (wchar_t)towlower(*p);
    }
    if (wcsstr(title, L"yasb")) {
        RECT r{};
        GetWindowRect(w, &r);
        if (r.right - r.left > 400 && r.bottom - r.top < 200) {
            list->bars[list->count++] = w;
        }
    }
    return TRUE;
}

// Places the transition over the desktop and the clock widget, then makes
// sure the YASB bar(s) are above it (but still under app windows).
static void PlaceTransitionWindow(HWND window, bool coverWidgets = true) {
    PlaceTransitionBase(window, coverWidgets);

    BarList list{window, {}, 0};
    EnumWindows(CollectBarsProc, (LPARAM)&list);
    for (int i = 0; i < list.count; i++) {
        HWND bar = list.bars[i];
        if (GetWindowLongPtr(bar, GWL_EXSTYLE) & WS_EX_TOPMOST) {
            continue;  // a topmost bar is already above the transition
        }
        if (!ZIsAbove(window, bar)) {
            continue;  // the bar is already above the transition
        }
        // Put the bar directly above the transition.
        HWND prev = GetWindow(window, GW_HWNDPREV);
        if (!prev || (GetWindowLongPtr(prev, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            SetWindowPos(bar, HWND_TOP, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        } else {
            SetWindowPos(bar, prev, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }
}

// A real screenshot of the monitor as the "old" picture, for when a live
// wallpaper (Wallpaper Engine / video) is on screen: Windows' stored still is
// stale then and would flash.
static ComPtr<IWICBitmapSource> CaptureLiveOld(IWICImagingFactory* wic,
                                               const RECT& monitor,
                                               SIZE size,
                                               D2D1_RECT_F* rect) {
    ComPtr<IWICBitmapSource> result;
    WaitForFrame();  // (the picker is really gone from the screen)
    std::vector<uint32_t> shot;
    if (CaptureMonitor(monitor, &shot) &&
        shot.size() == (size_t)size.cx * (size_t)size.cy) {
        ComPtr<IWICBitmap> wb;
        if (SUCCEEDED(wic->CreateBitmapFromMemory(
                (UINT)size.cx, (UINT)size.cy, GUID_WICPixelFormat32bppPBGRA,
                (UINT)size.cx * 4, (UINT)(shot.size() * 4),
                (BYTE*)shot.data(), wb.GetAddressOf()))) {
            wb.As(&result);
            *rect = {0.0f, 0.0f, (float)size.cx, (float)size.cy};
        }
    }
    return result;
}

constexpr PCWSTR kTransitionClass = L"FastWallpaperSwitcherTransition";
DWORD WINAPI WallpaperChangeThreadProc(LPVOID parameter) {
    std::unique_ptr<WallpaperChange> change((WallpaperChange*)parameter);
    const double tThreadStart = NowSeconds();
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
#ifdef THREAD_POWER_THROTTLING_CURRENT_VERSION
    {
        THREAD_POWER_THROTTLING_STATE pt{};
        pt.Version = THREAD_POWER_THROTTLING_CURRENT_VERSION;
        pt.ControlMask = THREAD_POWER_THROTTLING_EXECUTION_SPEED;
        pt.StateMask = 0;
        SetThreadInformation(GetCurrentThread(), ThreadPowerThrottling, &pt,
                             sizeof(pt));
    }
#endif
    // (In the monitor's real pixels.)
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    // How Windows places its wallpaper, and the color around a smaller one.
    DESKTOP_WALLPAPER_POSITION wallpaperPosition = DWPOS_FILL;
    COLORREF backgroundColor = 0;
    {
        ComPtr<IDesktopWallpaper> wallpaper;
        if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr,
                                       CLSCTX_ALL,
                                       IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
            wallpaper->GetPosition(&wallpaperPosition);
            wallpaper->GetBackgroundColor(&backgroundColor);
        }
    }
    D2D1_RECT_F pictureRect{};
    const SIZE size{change->monitor.right - change->monitor.left,
                    change->monitor.bottom - change->monitor.top};
    // radCover: a one-frame "transition" straight to the new picture.
    double length = change->radCover ? 1e-9 : change->seconds;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<ID2D1Factory> factory;
    ComPtr<IWICBitmapSource> picture;
    LayeredCanvas canvas;
    HWND window = nullptr;
    if ((length > 0 || change->live) &&
        SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.GetAddressOf()))) &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                    factory.GetAddressOf())) &&
        canvas.Create(factory.Get()) &&
        ((length <= 0 && change->live) ||
         (picture = LoadWallpaperPicture(wic.Get(), change->path.c_str(), size,
                                         wallpaperPosition, &pictureRect)))) {
        // It doesn't take the mouse, and stays under the apps' windows,
        // just above the desktop.
        window = CreateWindowEx(WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                    WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kTransitionClass, nullptr, WS_POPUP, 0, 0, 0,
                                0, nullptr, nullptr, GetModuleHandle(nullptr),
                                nullptr);
    }
    // ---- Wallpaper Engine: reveal the LIVE wallpaper ----
    // The old wallpaper covers the monitor as a still, the new Wallpaper
    // Engine wallpaper is loaded under it where nobody sees it, and the
    // transition then takes the cover away. What it reveals is the real,
    // already running wallpaper (no preview that is swapped afterwards).
    bool live = false;
    bool liveExcluded = false;
    bool liveOldMoves = false;
    bool liveLaunched = false;
    double liveLaunchAt = 0;
    const bool instantLive = length <= 0;  // None: no animation, no fade
    std::vector<DWORD> liveBase;
    std::vector<DWORD> liveStill;         // how Windows' own still looks
    std::vector<size_t> liveStillPlaces;  // where it differs from the old picture
    ComPtr<IWICBitmapSource> oldCapture;
    ComPtr<ID2D1Bitmap> oldBitmap;
    const D2D1_RECT_F liveRect{0.0f, 0.0f, (float)size.cx, (float)size.cy};
    if (window && change->live) {
        const POINT livePos{change->monitor.left, change->monitor.top};
        liveOldMoves = WeIsRunning();  // a live wallpaper is on the screen now
        std::vector<uint32_t> shot;
        bool haveShot = false;
        if (liveOldMoves) {
            WaitForFrame();  // (the picker is really gone from the screen)
            haveShot = CaptureMonitor(change->monitor, &shot);
        }
        if (!haveShot) {
            // A still wallpaper: its picture, as Windows shows it.
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            const uint32_t bg = 0xFF000000u |
                                ((uint32_t)GetRValue(backgroundColor) << 16) |
                                ((uint32_t)GetGValue(backgroundColor) << 8) |
                                (uint32_t)GetBValue(backgroundColor);
            haveShot = SlashAnim::Compose(oldPicture.Get(), oldRect, size, bg,
                                          &shot);
        }
        if (haveShot && shot.size() == (size_t)size.cx * (size_t)size.cy) {
            ComPtr<IWICBitmap> wb;
            if (SUCCEEDED(wic->CreateBitmapFromMemory(
                    (UINT)size.cx, (UINT)size.cy,
                    GUID_WICPixelFormat32bppPBGRA, (UINT)size.cx * 4,
                    (UINT)(shot.size() * 4), (BYTE*)shot.data(),
                    wb.GetAddressOf()))) {
                wb.As(&oldCapture);
            }
        }
        std::vector<uint32_t>().swap(shot);
        // None: the old picture is captured, so start the new wallpaper NOW.
        // It takes WE a moment to even begin, and the cover is built and
        // shown while it does. The "before" sample is taken first, so the
        // comparison stays honest.
        if (instantLive && oldCapture) {
            liveBase = SampleScreen(change->monitor);
            WeLaunch(change->weExe, L"openWallpaper", change->weJson.c_str(),
                     change->monitorIndex);
            liveLaunched = true;
            liveLaunchAt = NowSeconds();
        }
        if (oldCapture && canvas.Begin(size)) {
            ID2D1DCRenderTarget* t = canvas.target.Get();
            t->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
            t->CreateBitmapFromWicBitmap(oldCapture.Get(), nullptr,
                                         oldBitmap.GetAddressOf());
            if (oldBitmap) {
                t->DrawBitmap(oldBitmap.Get(), liveRect, 1.0f,
                              D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
                canvas.End(window, livePos, 255);
                live = true;
            } else {
                canvas.Finish();
            }
        }
    }
    if (live) {
        // Out of screen captures, so the desktop under the cover can be looked
        // at (to see when the new wallpaper is there).
        liveExcluded =
            SetWindowDisplayAffinity(window, WDA_EXCLUDEFROMCAPTURE) != FALSE;
        SetProp(window, L"NonRudeHWND", (HANDLE)TRUE);
        PlaceTransitionWindow(window, true);
        ShowWindow(window, SW_SHOWNOACTIVATE);
        PlaceTransitionWindow(window, true);
        if (liveExcluded && !instantLive) {
            WaitForFrame();
            WaitForFrame();
            liveBase = SampleScreen(change->monitor);
        }
        // The clock and the visualizer step aside first (the cover hides it).
        if (HWND clockCtrl = FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
            PostMessage(clockCtrl, kClockLive, 1, 0);
        }
        if (HANDLE liveEvent = OpenEventW(
                EVENT_MODIFY_STATE, FALSE,
                L"Local\\WhVisualizer.LiveWallpaperStart")) {
            SetEvent(liveEvent);
            CloseHandle(liveEvent);
        }
        // The live wallpaper loads under the cover (already started if None).
        if (!liveLaunched) {
            WeLaunch(change->weExe, L"openWallpaper", change->weJson.c_str(),
                     change->monitorIndex);
            liveLaunched = true;
            liveLaunchAt = NowSeconds();
        }
        // While WE loads, work out how Windows' own still looks, so it is
        // never taken for the new wallpaper.
        if (liveExcluded && !liveBase.empty()) {
            liveStill = SampleStill(wic.Get(),
                                    CurrentWallpaperPath(change->monitor), size,
                                    wallpaperPosition, backgroundColor);
            if (liveStill.size() == liveBase.size()) {
                for (size_t i = 0; i < liveBase.size(); i++) {
                    if (PixelDiffers(liveBase[i], liveStill[i], 40)) {
                        liveStillPlaces.push_back(i);
                    }
                }
            } else {
                liveStill.clear();
            }
        }
    }
    // The ink transition works its pixels out first (a moment; the window
    // isn't shown yet).
    if (length <= 0) {
        change->transition = Transition::None;  // (nothing to prepare)
    }
    InkAnim ink;
    bool inkReady = false;
    if (window && change->transition == Transition::Ink) {
        try {
            ink.live = live;  // (live: the old picture is the cover)
            inkReady = ink.Prepare(wic.Get(),
                                   live ? oldCapture.Get() : picture.Get(),
                                   live ? liveRect : pictureRect, size,
                                   backgroundColor, wallpaperPosition,
                                   change->subject);
        } catch (...) {
            inkReady = false;
            ink = InkAnim();  // let go of the big arrays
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
            // Wallpaper Engine target while a live wallpaper is on screen:
            // Windows' stored still is stale, so use a real screenshot.
            if (!live && !change->weJson.empty() && WeIsRunning()) {
                WaitForFrame();  // (the picker is really gone from the screen)
                std::vector<uint32_t> shot;
                if (CaptureMonitor(change->monitor, &shot) &&
                    shot.size() == (size_t)size.cx * (size_t)size.cy) {
                    ComPtr<IWICBitmap> wb;
                    if (SUCCEEDED(wic->CreateBitmapFromMemory(
                            (UINT)size.cx, (UINT)size.cy,
                            GUID_WICPixelFormat32bppPBGRA, (UINT)size.cx * 4,
                            (UINT)(shot.size() * 4), (BYTE*)shot.data(),
                            wb.GetAddressOf()))) {
                        wb.As(&oldPicture);
                        oldRect = {0.0f, 0.0f, (float)size.cx,
                                   (float)size.cy};
                    }
                }
            }
            if (!live && !oldPicture) {
                const std::wstring oldPath =
                    CurrentWallpaperPath(change->monitor);
                if (!oldPath.empty()) {
                    oldPicture = LoadWallpaperPicture(
                        wic.Get(), oldPath.c_str(), size, wallpaperPosition,
                        &oldRect);
                }
            }
            slash.live = live;
            slashReady = slash.Prepare(
                picture.Get(), pictureRect,
                live ? oldCapture.Get() : oldPicture.Get(),
                live ? liveRect : oldRect, size, backgroundColor);
        } catch (...) {
            slashReady = false;
            slash = SlashAnim();  // let go of the big arrays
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
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            whip.live = live;
            whipReady = whip.Prepare(picture.Get(), pictureRect,
                                     live ? oldCapture.Get() : oldPicture.Get(),
                                     live ? liveRect : oldRect, size,
                                     backgroundColor);
        } catch (...) {
            whipReady = false;
            whip = WhipAnim();  // let go of the big arrays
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
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            glitch.live = live;
            glitchReady = glitch.Prepare(picture.Get(), pictureRect,
                                         live ? oldCapture.Get() : oldPicture.Get(),
                                         live ? liveRect : oldRect, size,
                                         backgroundColor);
        } catch (...) {
            glitchReady = false;
            glitch = GlitchAnim();  // let go of the big arrays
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
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            // Where the frost starts, on this monitor (the mouse, or the
            // middle when it comes from the picker).
            const POINT ignition{change->origin.x - change->monitor.left,
                                 change->origin.y - change->monitor.top};
            freeze.live = live;
            freezeReady = freeze.Prepare(
                picture.Get(), pictureRect,
                live ? oldCapture.Get() : oldPicture.Get(),
                live ? liveRect : oldRect, size, backgroundColor, ignition,
                length);
        } catch (...) {
            freezeReady = false;
            freeze = FreezeAnim();  // let go of the big arrays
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
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            dust.live = live;
            dustReady = dust.Prepare(wic.Get(), picture.Get(), pictureRect,
                                     live ? oldCapture.Get() : oldPicture.Get(),
                                     live ? liveRect : oldRect, size,
                                     backgroundColor, wallpaperPosition,
                                     change->subject, length);
        } catch (...) {
            dustReady = false;
            dust = DustAnim();  // let go of the big arrays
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
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            // Where the fire starts, on this monitor (the mouse, or the
            // middle when it comes from the picker).
            const POINT ignition{change->origin.x - change->monitor.left,
                                 change->origin.y - change->monitor.top};
            burn.live = live;
            burnReady = burn.Prepare(picture.Get(), pictureRect,
                                     live ? oldCapture.Get() : oldPicture.Get(),
                                     live ? liveRect : oldRect, size,
                                     backgroundColor, ignition, length);
        } catch (...) {
            burnReady = false;
            burn = BurnAnim();  // let go of the big arrays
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
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            warp.live = live;
            warpReady = warp.Prepare(picture.Get(), pictureRect,
                                     live ? oldCapture.Get() : oldPicture.Get(),
                                     live ? liveRect : oldRect, size,
                                     backgroundColor);
        } catch (...) {
            warpReady = false;
            warp = WarpAnim();  // let go of the big arrays
        }
    }
    // The anime drawing-process transition needs the old wallpaper and the
    // subject. Everything heavy is baked here, before the timer starts.
    AnimeAnim anime;
    bool animeReady = false;
    if (window && change->transition == Transition::Anime) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            if (!live && change->weJson.empty() && WeIsRunning()) {
                oldPicture = CaptureLiveOld(wic.Get(), change->monitor, size,
                                            &oldRect);
            }
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPicture && !oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            anime.live = live;
            animeReady = anime.Prepare(wic.Get(), picture.Get(), pictureRect,
                                       live ? oldCapture.Get() : oldPicture.Get(),
                                       live ? liveRect : oldRect, size,
                                       backgroundColor, wallpaperPosition,
                                       change->subject);
            // No foreground subject: the empty phase is skipped, so the whole
            // run is 1.88 s instead of 2.60 s (the timer starts after this).
            if (animeReady && !anime.hasSubject) {
                length *= kAnimeLenNoSub / kAnimeLenSub;
            }
        } catch (...) {
            animeReady = false;
            anime = AnimeAnim();  // let go of the big arrays
        }
    }
    // The breathe transition needs the old wallpaper and the optional subject.
    // Everything heavy is baked here, before the timer starts.
    BreatheAnim breathe;
    bool breatheReady = false;
    if (window && change->transition == Transition::Breathe) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            if (!live && change->weJson.empty() && WeIsRunning()) {
                oldPicture = CaptureLiveOld(wic.Get(), change->monitor, size,
                                            &oldRect);
            }
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPicture && !oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            breathe.live = live;
            breatheReady = breathe.Prepare(
                wic.Get(), picture.Get(), pictureRect,
                live ? oldCapture.Get() : oldPicture.Get(),
                live ? liveRect : oldRect, size, backgroundColor,
                wallpaperPosition, change->subject);
        } catch (...) {
            breatheReady = false;
            breathe = BreatheAnim();  // let go of the big arrays
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    if (window && length > 0 && canvas.Begin(size)) {
        canvas.target->CreateBitmapFromWicBitmap(picture.Get(), nullptr,
                                                 bitmap.GetAddressOf());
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
        if (animeReady) {
            animeReady = anime.CreateResources(canvas.target.Get());
        }
        if (breatheReady) {
            breatheReady = breathe.CreateResources(canvas.target.Get());
        }
        canvas.Finish();
    }
    if (change->transition == Transition::Ink && !inkReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Slash && !slashReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Whip && !whipReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Glitch && !glitchReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Freeze && !freezeReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Dust && !dustReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Burn && !burnReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Warp && !warpReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Anime && !animeReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Breathe && !breatheReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    Wh_Log(L"Transition %d ready %.0f ms after the thread started",
           (int)change->transition, (NowSeconds() - tThreadStart) * 1000.0);
    if (live) {
        // The transition is prepared; now wait until the new wallpaper is
        // really on the screen under the cover (it is looked at through the
        // cover, which is out of captures), then a short settle time.
        const double maxWait = std::max(0.5, change->liveMaxMs / 1000.0);
        const double settle = std::clamp(change->liveSettleMs / 1000.0, 0.0, 5.0);
        const int samplePixels = kScreenSampleWidth * kScreenSampleHeight;
        // (An old live wallpaper moves by itself: ask for a bigger change.)
        const int needed =
            liveOldMoves ? samplePixels * 3 / 10 : std::max(8, samplePixels / 30);
        const int diffLevel = liveOldMoves ? 48 : 24;
        double seenAt = -1;
        int spins = 0;
        int arrivedCount = 0;
        while (!g_unloading && !g_skipHold) {
            const double nowT = NowSeconds();
            if (liveExcluded && !liveBase.empty()) {
                if (seenAt < 0) {
                    const std::vector<DWORD> now = SampleScreen(change->monitor);
                    // The new wallpaper is there when the screen changed from
                    // the old one AND it is not just Windows' still showing
                    // through an empty WE window.
                    const bool arrived =
                        now.size() == liveBase.size() &&
                        SampleChanges(now, liveBase, diffLevel) >= needed &&
                        !SampleIsStill(now, liveStill, liveStillPlaces);
                    arrivedCount = arrived ? arrivedCount + 1 : 0;
                    if (arrivedCount >= (instantLive ? 2 : 1)) {
                        seenAt = nowT;
                    }
                }
                if (seenAt >= 0 && nowT - seenAt >= settle) {
                    break;
                }
                if (nowT - liveLaunchAt >= maxWait) {
                    break;
                }
            } else if (nowT - liveLaunchAt >= kLiveBlindWaitSeconds) {
                break;  // (can't look under the cover: a fixed wait)
            }
            if (++spins % 8 == 0) {
                PlaceTransitionWindow(window, true);
            }
            if (instantLive && nowT - liveLaunchAt < 1.5) {
                SwitchToThread();  // look again at once, no sleep
            } else {
                Sleep(instantLive ? 8 : 30);
            }
        }
        Wh_Log(L"Live reveal: waited %.2f s (%s)",
               NowSeconds() - liveLaunchAt,
               seenAt >= 0 ? L"wallpaper seen"
                           : liveExcluded ? L"timeout" : L"blind wait");
        if (liveExcluded) {
            SetWindowDisplayAffinity(window, WDA_NONE);
        }
    }
    const POINT position{change->monitor.left, change->monitor.top};
    // Placed above the desktop, the clock widget and the YASB bar, but still
    // under normal app windows (see PlaceTransitionWindow).
    bool coverWidgets = true;
    auto placeOverDesktop = [window, &coverWidgets]() {
        PlaceTransitionWindow(window, coverWidgets);
    };
    if (window && bitmap && length > 0) {
        // Not a full-screen app to the taskbar (it covers the whole
        // monitor): a taskbar left showing the desktop stopped being on top
        // during the transition (explorer's "NonRudeHWND" mark).
        SetProp(window, L"NonRudeHWND", (HANDLE)TRUE);
        placeOverDesktop();
        const float w = (float)size.cx;
        const float h = (float)size.cy;
        const D2D1_POINT_2F origin{
            (float)(change->origin.x - change->monitor.left),
            (float)(change->origin.y - change->monitor.top)};
        const float reach = std::hypot(std::max(origin.x, w - origin.x),
                                       std::max(origin.y, h - origin.y));
        const double start = NowSeconds();
        bool shown = false;
        int frameCount = 0;
        int totalFrames = 0;
        double lastFrameAt = start, worstFrame = 0, firstFrame = 0;
        for (;;) {
            const double frameStart = NowSeconds();
            const double t =
                std::clamp((NowSeconds() - start) / length, 0.0, 1.0);
            const float k = (float)(t < 0.5 ? 4 * t * t * t
                                            : 1 - std::pow(-2 * t + 2, 3) / 2);
            if (!canvas.Begin(size)) {
                break;
            }
            ID2D1DCRenderTarget* target = canvas.target.Get();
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
                                   opacity,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            };
            if (live && (change->transition == Transition::Fade ||
                         change->transition == Transition::Circle ||
                         change->transition == Transition::Slide ||
                         change->transition == Transition::Zoom)) {
                // The cover (the old wallpaper) goes away; the live wallpaper
                // under it shows.
                auto drawOld = [&](float x, float opacity) {
                    target->DrawBitmap(oldBitmap.Get(), {x, 0, x + w, h},
                                       opacity,
                                       D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                };
                if (change->transition == Transition::Circle) {
                    // The cover with a growing round hole.
                    ComPtr<ID2D1EllipseGeometry> circle;
                    ComPtr<ID2D1RectangleGeometry> screenRect;
                    ComPtr<ID2D1GeometryGroup> ring;
                    ComPtr<ID2D1Layer> layer;
                    factory->CreateEllipseGeometry(
                        D2D1::Ellipse(origin, reach * k, reach * k),
                        circle.GetAddressOf());
                    factory->CreateRectangleGeometry(full,
                                                     screenRect.GetAddressOf());
                    if (circle && screenRect) {
                        ID2D1Geometry* parts[2] = {screenRect.Get(),
                                                   circle.Get()};
                        factory->CreateGeometryGroup(D2D1_FILL_MODE_ALTERNATE,
                                                     parts, 2,
                                                     ring.GetAddressOf());
                    }
                    if (ring && SUCCEEDED(target->CreateLayer(
                                    nullptr, layer.GetAddressOf()))) {
                        target->PushLayer(
                            D2D1::LayerParameters(full, ring.Get()),
                            layer.Get());
                        drawOld(0, 1);
                        target->PopLayer();
                    }
                } else if (change->transition == Transition::Slide) {
                    drawOld(-k * w, 1.0f - 0.6f * k);
                } else if (change->transition == Transition::Zoom) {
                    target->SetTransform(D2D1::Matrix3x2F::Scale(
                        1.0f + 0.12f * k, 1.0f + 0.12f * k,
                        D2D1::Point2F(w / 2, h / 2)));
                    drawOld(0, 1.0f - k);
                    target->SetTransform(D2D1::Matrix3x2F::Identity());
                } else {
                    drawOld(0, 1.0f - k);
                }
            } else
            switch (change->transition) {
                case Transition::Circle: {
                    ComPtr<ID2D1EllipseGeometry> circle;
                    factory->CreateEllipseGeometry(
                        D2D1::Ellipse(origin, reach * k, reach * k),
                        circle.GetAddressOf());
                    ComPtr<ID2D1Layer> layer;
                    if (circle &&
                        SUCCEEDED(target->CreateLayer(nullptr,
                                                      layer.GetAddressOf()))) {
                        target->PushLayer(
                            D2D1::LayerParameters(full, circle.Get()),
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
                        1.12f - 0.12f * k, 1.12f - 0.12f * k,
                        D2D1::Point2F(w / 2, h / 2)));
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
                case Transition::Anime:
                    anime.Draw(target, t);
                    break;
                case Transition::Breathe:
                    breathe.Draw(target, t);
                    break;
                default:
                    drawPicture(0, k);
                    break;
            }
            canvas.End(window, position, 255);
            {
                const double nowF = NowSeconds();
                if (totalFrames == 0) {
                    firstFrame = nowF - start;
                } else {
                    worstFrame = std::max(worstFrame, nowF - lastFrameAt);
                }
                lastFrameAt = nowF;
                totalFrames++;
            }
            if (!shown) {
                ShowWindow(window, SW_SHOWNOACTIVATE);
                placeOverDesktop();
                shown = true;
                // Slash + Wallpaper Engine: load the live wallpaper NOW, under
                // the animation, instead of after it ends.
                if (change->transition == Transition::Slash &&
                    !change->weJson.empty() && !liveLaunched) {
                    if (HWND clockCtrl =
                            FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
                        PostMessage(clockCtrl, kClockLive, 1, 0);
                    }
                    if (HANDLE liveEvent = OpenEventW(
                            EVENT_MODIFY_STATE, FALSE,
                            L"Local\\WhVisualizer.LiveWallpaperStart")) {
                        SetEvent(liveEvent);
                        CloseHandle(liveEvent);
                    }
                    WeLaunch(change->weExe, L"openWallpaper",
                             change->weJson.c_str(), change->monitorIndex);
                    liveLaunched = true;
                    liveLaunchAt = NowSeconds();
                }
            } else if (++frameCount % 10 == 0) {
                placeOverDesktop();  // the bar may have re-raised itself
            }
            if (t >= 1 || g_unloading) {
                Wh_Log(L"Transition %d: %d frames in %.2f s (avg %.1f ms), "
                       L"first frame %.0f ms, worst frame %.0f ms",
                       (int)change->transition, totalFrames, length,
                       length * 1000.0 / std::max(1, totalFrames),
                       firstFrame * 1000.0, worstFrame * 1000.0);
                break;
            }
            WaitForFrame();
            // Breathe is slow and soft: about 48-72 FPS is enough.
            while (change->transition == Transition::Breathe && !g_unloading &&
                   NowSeconds() - frameStart < 0.0125) {
                WaitForFrame();
            }
        }
    }
    if (change->radCover) {
        WaitForFrame();  // the new picture is really on the screen
        g_radCoverUp = true;
    }
    // (The window is no longer hidden from captures: it stays visible, to the
    // screen and to recordings alike, until Windows has surely shown the new
    // wallpaper under it.)
    const std::vector<DWORD> wanted;
    const bool sampled = false;
    const std::vector<DWORD> before;
    // The animation is over: the finished picture stays as a still image
    // UNDER the clock / visualizer, so they come back right now while
    // Windows loads the real wallpaper beneath.
    // The clock stays covered for a moment (see kWidgetRevealDelaySeconds).
    const bool weApply = !change->weJson.empty();
    const double animationEnd = NowSeconds();
    const double setStart = animationEnd;
    if (weApply && liveLaunched) {
        // (Already started under the cover, and already revealed.)
    } else if (weApply) {
        // Tell the clock first, so it is already hidden when WE appears.
        if (HWND clockCtrl = FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
            PostMessage(clockCtrl, kClockLive, 1, 0);
        }
        // Same for the audio visualizer / lyrics / cutout overlay.
        if (HANDLE liveEvent = OpenEventW(EVENT_MODIFY_STATE, FALSE,
                                          L"Local\\WhVisualizer.LiveWallpaperStart")) {
            SetEvent(liveEvent);
            CloseHandle(liveEvent);
        }
        // No transition window (None / 0 ms): nothing covers the desktop while
        // the new live wallpaper loads, and Wallpaper Engine can briefly show
        // Windows' own still wallpaper (a stale picture) underneath. Make that
        // still the NEW wallpaper's preview first, so even a flash shows the
        // right picture. No waiting.
        if (!window) {
            PCWSTR previewExt = PathFindExtension(change->path.c_str());
            const bool previewIsGif =
                previewExt && _wcsicmp(previewExt, L".gif") == 0;
            const std::wstring currentStill =
                CurrentWallpaperPath(change->monitor);
            if (!previewIsGif &&
                _wcsicmp(currentStill.c_str(), change->path.c_str()) != 0) {
                SetMonitorWallpaper(change->monitor, change->path.c_str());
            }
        }
        WeLaunch(change->weExe, L"openWallpaper", change->weJson.c_str(),
                 change->monitorIndex);
    } else {
        // A normal image: close WE's wallpaper first, or it would cover it.
        if (WeIsRunning()) {
            WeLaunch(change->weExe, L"closeWallpaper", nullptr,
                     change->monitorIndex);
        }
        SetMonitorWallpaper(change->monitor, change->path.c_str());
    }
    const double setTook = NowSeconds() - setStart;
    // How long to keep the still picture: the base hold, plus a bit for big
    // files, plus extra if Windows was slow to take the new wallpaper. All of
    // it is tunable in the settings ("Flash fix").
    const double holdBase = g_holdMs / 1000.0;
    const double holdPerMB = g_holdPerMB / 1000.0;
    const double holdMax = std::max(g_holdMaxMs / 1000.0, holdBase);
    const double holdAdaptive = g_holdAdaptive / 100.0;
    double holdSeconds = holdBase;
    {
        WIN32_FILE_ATTRIBUTE_DATA fileAttr{};
        if (GetFileAttributesEx(change->path.c_str(), GetFileExInfoStandard,
                                &fileAttr)) {
            const double mb =
                (double)(((unsigned long long)fileAttr.nFileSizeHigh << 32) |
                         fileAttr.nFileSizeLow) /
                (1024.0 * 1024.0);
            holdSeconds += mb * holdPerMB;
        }
    }
    holdSeconds += std::max(0.0, setTook - 0.05) * 4.0 * holdAdaptive;
    // Probe how busy the compositor is: a few frames right after the change.
    // On a loaded system they are slow, and Windows is also slow to finish
    // showing the new wallpaper, so the picture must stay up longer.
    {
        const double probeStart = NowSeconds();
        for (int i = 0; i < 6 && window && !live && !g_unloading && !g_skipHold; i++) {
            WaitForFrame();
        }
        const double perFrame = (NowSeconds() - probeStart) / 6.0;
        holdSeconds += std::max(0.0, perFrame - 0.020) * 60.0 * holdAdaptive;
    }
    holdSeconds = std::min(holdSeconds, holdMax);
    if (weApply) {
        holdSeconds = std::max(holdSeconds, kWeHoldSeconds);
    }
    if (live) {
        holdSeconds = 0;  // the real wallpaper is already on the screen
    }
    Wh_Log(L"Wallpaper hold %.2f s (SetWallpaper took %.3f s)", holdSeconds,
           setTook);
    // Tell the Desktop Clock Widget mod (if loaded) to switch its layout now,
    // while the transition still covers the screen.
    if (HWND clockCtrl = FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
        PostMessage(clockCtrl, kClockWallpaperNow, 0, 0);
    }
    if (window) {
        // It stays until Windows shows the new one under it as it does (its
        // own fade and zoom done: the desktop's pixels look like it and
        // hold still), not over the old one; then it fades away. With
        // nothing of the desktop showing (or the same picture), it goes at
        // once; after a while at most, and at once when the mod is
        // unloading.
        const int pixels = kScreenSampleWidth * kScreenSampleHeight;
        std::vector<size_t> places;
        if (before.size() == wanted.size()) {
            for (size_t i = 0; i < before.size(); i++) {
                if (PixelDiffers(before[i], wanted[i], 24)) {
                    places.push_back(i);
                }
            }
        }
        const double since = NowSeconds();
        std::vector<DWORD> last = before;
        int still = 0;
        while (!places.empty() && !g_unloading &&
               NowSeconds() - since < kWallpaperShownSeconds && still < 1) {
            Sleep(kWallpaperSampleMs);
            std::vector<DWORD> now = SampleScreen(change->monitor);
            if (now.size() != before.size()) {
                break;
            }
            // (A fade moves a few levels a look: "still" is almost none.)
            still = SampleShows(now, wanted, places) &&
                            SampleChanges(now, last, 4) <= pixels / 50
                        ? still + 1
                        : 0;
            last = std::move(now);
        }
        // Keep the finished picture on screen until Windows has surely
        // finished its own fade underneath (stops early if the mod unloads).
        if (IsWindowVisible(window) && !g_unloading) {
            // Waits in short slices (ends at once on unload) and keeps the
            // still picture under the widgets.
            const double holdEnd = NowSeconds() + holdSeconds;
            while (!g_unloading && !g_skipHold) {
                const double left = holdEnd - NowSeconds();
                if (left <= 0) {
                    break;
                }
                if (WaitForSingleObject(
                        g_stop, (DWORD)(std::min(left, 0.03) * 1000) + 1) ==
                    WAIT_OBJECT_0) {
                    break;
                }
                if (coverWidgets && !weApply &&
                    NowSeconds() - animationEnd >= kWidgetRevealDelaySeconds) {
                    coverWidgets = false;  // the clock shows now
                    // (A normal image: the clock re-checks for a live wallpaper
                    // right away, so it comes back without waiting.)
                    if (HWND clockCtrl =
                            FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
                        PostMessage(clockCtrl, kClockLive, 2, 0);
                    }
                }
                placeOverDesktop();
            }
        }
        // Once more just before the window leaves, in case Windows hadn't
        // reported the new picture yet the first time.
        if (HWND clockCtrl = FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
            PostMessage(clockCtrl, kClockWallpaperNow, 0, 0);
        }
        if (sampled) {
            SetWindowDisplayAffinity(window, WDA_NONE);
        }
        for (int step = live ? 0 : 7; step >= 0; step--) {
            BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)(step * 255 / 7),
                                AC_SRC_ALPHA};
            UpdateLayeredWindow(window, nullptr, nullptr, nullptr, nullptr,
                                nullptr, 0, &blend, ULW_ALPHA);
            if (!g_unloading && !live) {
                WaitForFrame();
            }
        }
        RemoveProp(window, L"NonRudeHWND");
        DestroyWindow(window);
    }
    ink.Release();
    slash.Release();
    whip.Release();
    glitch.Release();
    warp.Release();
    burn.Release();
    freeze.Release();
    dust.Release();
    anime.Release();
    breathe.Release();
    bitmap.Reset();
    oldBitmap.Reset();
    oldCapture.Reset();
    canvas.Destroy();
    factory.Reset();
    picture.Reset();
    wic.Reset();
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    if (--g_busy == 0) {
        TrimMemory();  // the heavy transitions leave a lot of freed memory behind
    }
    // Tell the main thread, so a press made meanwhile can run now.
    if (!g_unloading && g_hwnd) {
        PostMessage(g_hwnd, WM_APP_STEPDONE, 0, 0);
    }
    g_threads--;
    return 0;
}

// ---------------------------------------------------------------------------
// Which monitors, and starting a change
// ---------------------------------------------------------------------------

BOOL CALLBACK EnumMonitorsProc(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfo(monitor, &info)) {
        ((std::vector<RECT>*)param)->push_back(info.rcMonitor);
    }
    return TRUE;
}

std::vector<RECT> TargetMonitors(POINT cursor) {
    std::vector<RECT> monitors;
    auto add = [&](HMONITOR monitor) {
        MONITORINFO info{sizeof(info)};
        if (GetMonitorInfo(monitor, &info)) {
            monitors.push_back(info.rcMonitor);
        }
    };
    if (g_cfg.monitors == 2) {
        EnumDisplayMonitors(nullptr, nullptr, EnumMonitorsProc,
                            (LPARAM)&monitors);
    } else if (g_cfg.monitors == 1) {
        add(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY));
    } else {
        add(MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY));
    }
    return monitors;
}

// The monitor's number as Wallpaper Engine's -monitor flag expects (the
// system's enumeration order).
int MonitorIndexOf(const RECT& monitor) {
    std::vector<RECT> all;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonitorsProc, (LPARAM)&all);
    for (size_t i = 0; i < all.size(); i++) {
        if (EqualRect(&all[i], &monitor)) return (int)i;
    }
    return 0;
}

// The ink transition's subjects (a cut-out PNG per wallpaper), remembered by
// the wallpaper's path.
std::wstring InkSubjectKey(const std::wstring& wallpaper) {
    unsigned long long h = 1469598103934665603ull;
    for (wchar_t ch : wallpaper) {
        h ^= (unsigned long long)towlower(ch);
        h *= 1099511628211ull;
    }
    static const wchar_t* hex = L"0123456789abcdef";
    std::wstring key = L"subject_";
    for (int shift = 60; shift >= 0; shift -= 4) {
        key += hex[(h >> shift) & 15];
    }
    return key;
}

std::wstring InkSubjectFor(const std::wstring& wallpaper) {
    std::wstring subject = GetStoredString(InkSubjectKey(wallpaper).c_str());
    if (!subject.empty() && !PathFileExists(subject.c_str())) {
        subject.clear();
    }
    return subject;
}

// A picture of the folder comes in as the wallpaper, with the transition
// chosen (one at a time). `fromCenter`: a circle grows from the middle of
// the monitor (from the picker), not from the mouse. `subject`: for the ink
// transition, the cut-out of the picture's subject (empty = ink drops).
void ApplyWallpaperImpl(const std::wstring& path,
                    bool fromCenter,
                    const std::wstring& subject = L"",
                    const std::wstring& weJson = L"") {
    if (g_busy > 0 || g_unloading) {
        return;
    }
    g_skipHold = false;
    const double seconds =
        g_cfg.durationMs <= 0 || g_cfg.transition == (int)Transition::None ? 0.0
        : g_cfg.transition == (int)Transition::Ink
            ? (subject.empty() ? g_cfg.inkDropsMs : g_cfg.inkMs) / 1000.0
        : g_cfg.transition == (int)Transition::Slash
            ? g_cfg.slashMs / 1000.0
        : g_cfg.transition == (int)Transition::Whip
            ? g_cfg.whipMs / 1000.0
        : g_cfg.transition == (int)Transition::Glitch
            ? g_cfg.glitchMs / 1000.0
        : g_cfg.transition == (int)Transition::Warp
            ? g_cfg.warpMs / 1000.0
        : g_cfg.transition == (int)Transition::Burn
            ? g_cfg.burnMs / 1000.0
            : g_cfg.transition == (int)Transition::Freeze
            ? g_cfg.freezeMs / 1000.0
            : g_cfg.transition == (int)Transition::Dust
            ? g_cfg.dustMs / 1000.0
            : g_cfg.transition == (int)Transition::Anime
            ? g_cfg.animeMs / 1000.0
            : g_cfg.transition == (int)Transition::Breathe
            ? g_cfg.breatheMs / 1000.0
            : g_cfg.durationMs / 1000.0;
    POINT cursor{};
    GetCursorPos(&cursor);
    for (const RECT& monitor : TargetMonitors(cursor)) {
        POINT origin = !fromCenter && PtInRect(&monitor, cursor)
                           ? cursor
                           : POINT{(monitor.left + monitor.right) / 2,
                                   (monitor.top + monitor.bottom) / 2};
        // Choosing the wallpaper that is already active: nothing new will
        // appear on the screen, so don't wait long for it.
        const bool sameWe = !weJson.empty() &&
                            _wcsicmp(weJson.c_str(), g_lastWeJson.c_str()) == 0;
        auto* change = new WallpaperChange{
            path,
            monitor,
            (Transition)g_cfg.transition,
            origin,
            seconds,
            subject,
            weJson,
            g_cfg.weExe,
            MonitorIndexOf(monitor),
            !weJson.empty() && (g_cfg.weLive || VwIsVideoFile(weJson)) &&
                (seconds <= 0 || LiveSupported(g_cfg.transition)),
            (sameWe || seconds <= 0) ? 0 : g_cfg.weLiveSettleMs,
            sameWe ? std::min(g_cfg.weLiveMaxMs, 700) : g_cfg.weLiveMaxMs};
        change->radCover = g_radCover;
        g_busy++;
        g_threads++;
        HANDLE thread = CreateThread(nullptr, 0, WallpaperChangeThreadProc,
                                     change, 0, nullptr);
        if (thread) {
            CloseHandle(thread);
        } else {
            g_busy--;
            g_threads--;
            delete change;
        }
    }
    if (!weJson.empty()) {
        g_lastWeJson = weJson;
        UserSetString(L"lastWe", weJson.c_str());
    } else {
        g_lastPath = path;
        UserSetString(L"lastPath", path.c_str());
    }
}

// Wallpaper Engine wallpapers use the Wallpaper Engine transition, normal
// images use the normal one. (Main thread only, like g_cfg.)
void ApplyWallpaper(const std::wstring& pathIn,
                    bool fromCenter,
                    const std::wstring& subject = L"",
                    const std::wstring& weJsonIn = L"") {
    if (g_busy > 0 || g_unloading) {
        return;
    }
    std::wstring path = pathIn, weJson = weJsonIn;
    bool isVideo = false;
    if (weJson.empty() && g_vwEnabled && VwIsVideoFile(path)) {
        // A video: the transition runs on a still of it (the poster), and the
        // video file plays the role of Wallpaper Engine's "live wallpaper".
        POINT cursor{};
        GetCursorPos(&cursor);
        const std::vector<RECT> mons = TargetMonitors(cursor);
        SIZE want{1920, 1080};
        if (!mons.empty()) {
            want = {mons[0].right - mons[0].left, mons[0].bottom - mons[0].top};
        }
        std::wstring poster = VwMakePoster(path, want);
        if (poster.empty() && !mons.empty()) {
            poster = CurrentWallpaperPath(mons[0]);  // no thumbnail available
        }
        isVideo = true;
        weJson = path;
        path = poster.empty() ? path : poster;
    }
    const int keep = g_cfg.transition;
    // Videos use the normal (images) transition, not the Wallpaper Engine one.
    int chosen = g_instantApply
                     ? (int)Transition::None
                     : TransitionFor(!weJson.empty() && !isVideo);
    std::wstring useSubject = subject;
    if (chosen == (int)Transition::Random) {
        // Any real transition except None, never the same one twice in a row.
        static std::mt19937 randRng{std::random_device{}()};
        static int lastRandom = -1;
        // Everything except None, Random and the ones hidden in the settings
        // (if the user hid all of them, hiding is ignored).
        std::vector<int> pool;
        for (int t = 0; t < (int)Transition::Random; t++) {
            if (t != (int)Transition::None && !g_transitionHidden[t]) {
                pool.push_back(t);
            }
        }
        if (pool.empty()) {
            for (int t = 0; t < (int)Transition::Random; t++) {
                if (t != (int)Transition::None) {
                    pool.push_back(t);
                }
            }
        }
        int pick = pool[randRng() % pool.size()];
        // Never the same one twice in a row (when there is a choice).
        while (pool.size() > 1 && pick == lastRandom) {
            pick = pool[randRng() % pool.size()];
        }
        lastRandom = pick;
        chosen = pick;
        // Subject transitions use the cutout remembered for this wallpaper.
        if (UsesSubject(chosen) && useSubject.empty()) {
            useSubject = InkSubjectFor(path);
        }
    }
    g_cfg.transition = chosen;
    g_radCover = g_instantApply && weJson.empty();  // images only
    g_instantApply = false;
    ApplyWallpaperImpl(path, fromCenter, useSubject, weJson);
    g_cfg.transition = keep;
}

// Like ApplyWallpaper, but a request made while a transition is still running
// is queued (and that transition's hold is cut short) instead of being lost.
void RequestWallpaper(const std::wstring& path,
                      const std::wstring& subject = L"",
                      const std::wstring& weJson = L"") {
    if (g_busy > 0 && !g_unloading) {
        g_pendingApplyPath = path;
        g_pendingApplySubject = subject;
        g_pendingApplyWe = weJson;
        g_applyPending = true;
        g_skipHold = true;
        return;
    }
    ApplyWallpaper(path, true, subject, weJson);
}

int IndexOfPath(const std::vector<std::wstring>& paths,
                const std::wstring& path) {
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

void OpenPanel();

// step: +1 next, -1 previous, 0 random.
void StepWallpaper(int step) {
    if (g_busy > 0) {
        // A transition is still running: remember this press (the last one
        // wins) and do it when that transition ends.
        g_pendingStep = step;
        g_stepPending = true;
        g_skipHold = true;
        return;
    }
    g_stepPending = false;
    if (g_weMode) {
        WeRefreshIfStale();
        std::vector<WeItem> list;
        if (WeSnapshot(&list)) {
            WeApplyTypeFilter(&list);
        }
        if (!list.empty()) {
            std::vector<std::wstring> jsons;
            for (const auto& it : list) jsons.push_back(it.json);
            const int cnt = (int)list.size();
            const int cur = WeCurrentIndex(jsons);
            int idx;
            if (step == 0) {
                static std::mt19937 weRng{std::random_device{}()};
                idx = (int)(weRng() % (unsigned)cnt);
                if (cnt > 1 && idx == cur) {
                    idx = (idx + 1 + (int)(weRng() % (unsigned)(cnt - 1))) % cnt;
                }
            } else {
                idx = cur < 0 ? (step > 0 ? 0 : cnt - 1)
                              : ((cur + step) % cnt + cnt) % cnt;
            }
            ApplyWallpaper(list[idx].preview, false,
                           UsesSubject(TransitionFor(true))
                               ? InkSubjectFor(list[idx].preview)
                               : std::wstring(),
                           list[idx].json);
            return;
        }
        Wh_Log(L"Wallpaper Engine mode, but no list yet: using images");
    }
    if (g_whMode) {
        std::vector<WhItem> list;
        if (WhSnapshot(&list) && !list.empty()) {
            POINT wc{};
            GetCursorPos(&wc);
            const std::vector<RECT> wm = TargetMonitors(wc);
            const int cnt = (int)list.size();
            const int cur = wm.empty() ? -1 : WhCurrentIndex(list, wm[0]);
            int idx;
            if (step == 0) {
                static std::mt19937 whRng{std::random_device{}()};
                idx = (int)(whRng() % (unsigned)cnt);
                if (cnt > 1 && idx == cur) {
                    idx = (idx + 1 + (int)(whRng() % (unsigned)(cnt - 1))) % cnt;
                }
            } else {
                idx = cur < 0 ? (step > 0 ? 0 : cnt - 1)
                              : ((cur + step) % cnt + cnt) % cnt;
            }
            WhStartApply(list[idx],
                         UsesSubject(g_cfg.transition)
                             ? InkSubjectFor(WhLocalPath(list[idx]))
                             : std::wstring());
            return;
        }
        if (!g_whScanning && !g_whReady) {
            WhStartScan(1);
        }
        Wh_Log(L"Wallhaven list is not ready yet: using images");
    }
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
        current = IndexOfPath(paths, SelectedPathFor(monitors[0]));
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
                   UsesSubject(g_cfg.transition)
                       ? InkSubjectFor(paths[index])
                       : std::wstring());
}

// ---------------------------------------------------------------------------
// Colour filter: colour engine (pure functions: no UI, files or threads)
// ---------------------------------------------------------------------------

enum CfColor {
    CfRed, CfOrange, CfYellow, CfGreen, CfTeal, CfBlue,
    CfPurple, CfPink, CfBrown, CfWhite, CfGrey, CfBlack, CfColorCount
};

struct CfCategory {
    PCWSTR name;
    BYTE r, g, b;  // swatch
};

constexpr CfCategory kCfCategories[CfColorCount] = {
    {L"Red", 0xE5, 0x39, 0x35},    {L"Orange", 0xFB, 0x8C, 0x00},
    {L"Yellow", 0xFD, 0xD8, 0x35}, {L"Green", 0x43, 0xA0, 0x47},
    {L"Teal", 0x00, 0x96, 0x88},   {L"Blue", 0x1E, 0x6F, 0xE0},
    {L"Purple", 0x8E, 0x24, 0xAA}, {L"Pink", 0xF0, 0x62, 0x92},
    {L"Brown", 0x79, 0x55, 0x48},  {L"White", 0xF5, 0xF5, 0xF5},
    {L"Grey", 0x9E, 0x9E, 0x9E},   {L"Black", 0x14, 0x14, 0x14},
};

struct CfLab {
    float L, a, b;
};

struct CfLch {
    float L, C, h;  // h in degrees, 0..360
};

struct CfCluster {
    CfLab lab;
    float share;  // 0..1 of the sampled pixels
};

struct CfPalette {
    CfCluster c[3];  // biggest first
    int count = 0;
};

float CfLinear(BYTE v) {
    const float s = v / 255.0f;
    return s <= 0.04045f ? s / 12.92f : std::pow((s + 0.055f) / 1.055f, 2.4f);
}

CfLab CfSrgbToOklab(BYTE r, BYTE g, BYTE b) {
    const float lr = CfLinear(r), lg = CfLinear(g), lb = CfLinear(b);
    const float l = std::cbrt(0.4122214708f * lr + 0.5363325363f * lg +
                              0.0514459929f * lb);
    const float m = std::cbrt(0.2119034982f * lr + 0.6806995451f * lg +
                              0.1073969566f * lb);
    const float s = std::cbrt(0.0883024619f * lr + 0.2817188376f * lg +
                              0.6299787005f * lb);
    return {0.2104542553f * l + 0.7936177850f * m - 0.0040720468f * s,
            1.9779984951f * l - 2.4285922050f * m + 0.4505937099f * s,
            0.0259040371f * l + 0.7827717662f * m - 0.8086757660f * s};
}

CfLch CfOklabToOklch(const CfLab& c) {
    float h = std::atan2(c.b, c.a) * (180.0f / 3.14159265f);
    if (h < 0) {
        h += 360.0f;
    }
    return {c.L, std::sqrt(c.a * c.a + c.b * c.b), h};
}

float CfDistance(const CfLab& x, const CfLab& y) {
    const float dL = x.L - y.L, da = x.a - y.a, db = x.b - y.b;
    return std::sqrt(dL * dL + da * da + db * db);
}

// The main colours of a 32-bit BGRA picture (premultiplied alpha, as WIC's
// PBGRA; mostly transparent pixels are ignored). About 64x64 pixels are read.
CfPalette CfDominantColors(const BYTE* bgra, UINT width, UINT height,
                           UINT stride) {
    CfPalette result;
    if (!bgra || !width || !height) {
        return result;
    }
    const UINT stepX = std::max(1u, width / 64);
    const UINT stepY = std::max(1u, height / 64);
    std::vector<CfLab> px;
    for (UINT y = stepY / 2; y < height; y += stepY) {
        const BYTE* row = bgra + (size_t)y * stride;
        for (UINT x = stepX / 2; x < width; x += stepX) {
            const BYTE* p = row + (size_t)x * 4;
            const int a = p[3];
            if (a < 128) {
                continue;
            }
            const auto straight = [a](int v) {
                return (BYTE)std::min(255, (v * 255 + a / 2) / a);
            };
            px.push_back(CfSrgbToOklab(straight(p[2]), straight(p[1]),
                                       straight(p[0])));
        }
    }
    if (px.empty()) {
        return result;
    }

    constexpr int kClusters = 5;
    CfLab mean{0, 0, 0};
    for (const CfLab& c : px) {
        mean.L += c.L;
        mean.a += c.a;
        mean.b += c.b;
    }
    const float total = (float)px.size();
    mean = {mean.L / total, mean.a / total, mean.b / total};

    // Deterministic start: the pixel nearest the mean, then each time the
    // pixel farthest from the centres chosen so far.
    CfLab centre[kClusters];
    size_t first = 0;
    for (size_t i = 1; i < px.size(); i++) {
        if (CfDistance(px[i], mean) < CfDistance(px[first], mean)) {
            first = i;
        }
    }
    centre[0] = px[first];
    std::vector<float> nearest(px.size(), 1e9f);
    for (int k = 1; k < kClusters; k++) {
        size_t farthest = 0;
        for (size_t i = 0; i < px.size(); i++) {
            nearest[i] =
                std::min(nearest[i], CfDistance(px[i], centre[k - 1]));
            if (nearest[i] > nearest[farthest]) {
                farthest = i;
            }
        }
        centre[k] = px[farthest];
    }

    std::vector<int> owner(px.size(), -1);
    int count[kClusters] = {};
    for (int iter = 0; iter < 10; iter++) {
        bool changed = false;
        for (size_t i = 0; i < px.size(); i++) {
            int best = 0;
            for (int k = 1; k < kClusters; k++) {
                if (CfDistance(px[i], centre[k]) <
                    CfDistance(px[i], centre[best])) {
                    best = k;
                }
            }
            if (owner[i] != best) {
                owner[i] = best;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
        CfLab sum[kClusters] = {};
        std::fill(count, count + kClusters, 0);
        for (size_t i = 0; i < px.size(); i++) {
            const int k = owner[i];
            sum[k].L += px[i].L;
            sum[k].a += px[i].a;
            sum[k].b += px[i].b;
            count[k]++;
        }
        for (int k = 0; k < kClusters; k++) {
            if (count[k]) {
                const float n = (float)count[k];
                centre[k] = {sum[k].L / n, sum[k].a / n, sum[k].b / n};
            }
        }
    }

    std::vector<CfCluster> found;
    for (int k = 0; k < kClusters; k++) {
        if (count[k]) {
            found.push_back({centre[k], count[k] / total});
        }
    }
    // Merge the closest pair until none is closer than 0.08.
    while (found.size() > 1) {
        size_t bi = 0, bj = 1;
        float best = 1e9f;
        for (size_t i = 0; i < found.size(); i++) {
            for (size_t j = i + 1; j < found.size(); j++) {
                const float d = CfDistance(found[i].lab, found[j].lab);
                if (d < best) {
                    best = d;
                    bi = i;
                    bj = j;
                }
            }
        }
        if (best >= 0.08f) {
            break;
        }
        CfCluster& x = found[bi];
        const CfCluster y = found[bj];
        const float w = x.share + y.share;
        x.lab = {(x.lab.L * x.share + y.lab.L * y.share) / w,
                 (x.lab.a * x.share + y.lab.a * y.share) / w,
                 (x.lab.b * x.share + y.lab.b * y.share) / w};
        x.share = w;
        found.erase(found.begin() + bj);
    }
    std::stable_sort(found.begin(), found.end(),
                     [](const CfCluster& x, const CfCluster& y) {
                         return x.share > y.share;
                     });
    result.count = (int)std::min<size_t>(found.size(), 3);
    for (int i = 0; i < result.count; i++) {
        result.c[i] = found[i];
    }
    return result;
}

CfColor CfClassify(const CfLab& lab) {
    const CfLch c = CfOklabToOklch(lab);
    if (c.L < 0.18f) {
        return CfBlack;
    }
    if (c.C < 0.04f) {
        return c.L < 0.25f ? CfBlack : c.L > 0.85f ? CfWhite : CfGrey;
    }
    if (c.h >= 35 && c.h < 90 &&
        (c.L < 0.62f || (c.C < 0.08f && c.L < 0.80f))) {
        return CfBrown;
    }
    if (c.h >= 15 && c.h < 40) {
        return c.L > 0.78f ? CfPink : CfRed;
    }
    if (c.h < 15 || c.h >= 335) {
        return CfPink;
    }
    if (c.h < 80) {
        return CfOrange;
    }
    if (c.h < 115) {
        return CfYellow;
    }
    if (c.h < 170) {
        return CfGreen;
    }
    if (c.h < 220) {
        return CfTeal;
    }
    if (c.h < 285) {
        return CfBlue;
    }
    return CfPurple;
}

// Lower is better; -1 = the picture doesn't have this colour.
float CfMatchScore(const CfPalette& palette, CfColor color) {
    const CfCategory& cat = kCfCategories[color];
    const CfLab swatch = CfSrgbToOklab(cat.r, cat.g, cat.b);
    float best = -1.0f;
    for (int i = 0; i < palette.count; i++) {
        const CfCluster& c = palette.c[i];
        if (c.share < 0.15f || CfClassify(c.lab) != color) {
            continue;
        }
        const float score =
            CfDistance(c.lab, swatch) + 0.35f * (1.0f - c.share);
        if (best < 0 || score < best) {
            best = score;
        }
    }
    return best;
}



// ---------------------------------------------------------------------------
// Colour filter: cache and background indexer. Nothing here runs or allocates
// until ColorIndexStart is called.
// ---------------------------------------------------------------------------

constexpr UINT WM_APP_COLORS = WM_APP + 12;  // colour indexing made progress

struct CfEntry {
    uint64_t time = 0;
    uint64_t size = 0;
    CfPalette palette;  // count 0 = couldn't be read (not saved to the file)
};

SRWLOCK g_ciLock = SRWLOCK_INIT;  // guards the next five
std::unordered_map<std::wstring, CfEntry> g_ciMap;  // key: lowercase path
std::vector<std::wstring> g_ciQueue;
std::unordered_map<std::wstring, bool> g_ciQueued;  // keys in g_ciQueue
size_t g_ciNext = 0;
bool g_ciRunning = false;
bool g_ciLoaded = false;  // (indexer thread only)
std::atomic<int> g_ciDone{0};
std::atomic<int> g_ciTotal{0};

std::wstring CfLower(std::wstring s) {
    if (!s.empty()) {
        CharLowerBuffW(&s[0], (DWORD)s.size());
    }
    return s;
}

bool CfFileStamp(const std::wstring& path, uint64_t* time, uint64_t* size) {
    WIN32_FILE_ATTRIBUTE_DATA a{};
    if (!GetFileAttributesEx(path.c_str(), GetFileExInfoStandard, &a)) {
        return false;
    }
    *time = ((uint64_t)a.ftLastWriteTime.dwHighDateTime << 32) |
            a.ftLastWriteTime.dwLowDateTime;
    *size = ((uint64_t)a.nFileSizeHigh << 32) | a.nFileSizeLow;
    return true;
}

std::wstring CfIndexPath() {
    return ModCacheRoot() + L"\\" + UserValueName(L"colors_v1.txt");
}

// Line: path \t time \t size { \t L \t a \t b \t share } (1 to 3 times)
bool CfParseLine(const std::string& line, std::wstring* key, CfEntry* entry) {
    std::vector<std::string> f;
    size_t start = 0;
    for (;;) {
        const size_t tab = line.find('\t', start);
        f.push_back(line.substr(start, tab - start));
        if (tab == std::string::npos) {
            break;
        }
        start = tab + 1;
    }
    if (f.size() < 7 || f.size() > 15 || (f.size() - 3) % 4 || f[0].empty()) {
        return false;
    }
    const int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                                        f[0].data(), (int)f[0].size(),
                                        nullptr, 0);
    if (len <= 0) {
        return false;
    }
    key->resize(len);
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, f[0].data(),
                        (int)f[0].size(), &(*key)[0], len);
    char* end = nullptr;
    entry->time = strtoull(f[1].c_str(), &end, 10);
    if (end == f[1].c_str() || *end) {
        return false;
    }
    entry->size = strtoull(f[2].c_str(), &end, 10);
    if (end == f[2].c_str() || *end) {
        return false;
    }
    entry->palette.count = (int)(f.size() - 3) / 4;
    for (int i = 0; i < entry->palette.count; i++) {
        float v[4];
        for (int j = 0; j < 4; j++) {
            const std::string& s = f[3 + i * 4 + j];
            v[j] = strtof(s.c_str(), &end);
            if (end == s.c_str() || *end || !std::isfinite(v[j])) {
                return false;
            }
        }
        entry->palette.c[i] = {{v[0], v[1], v[2]}, v[3]};
    }
    return true;
}

void CfLoadIndex() {
    HANDLE file = CreateFileW(CfIndexPath().c_str(), GENERIC_READ,
                              FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return;
    }
    std::string data;
    LARGE_INTEGER size{};
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 &&
        size.QuadPart < 32 * 1024 * 1024) {
        data.resize((size_t)size.QuadPart);
        DWORD read = 0;
        if (!ReadFile(file, &data[0], (DWORD)data.size(), &read, nullptr)) {
            read = 0;
        }
        data.resize(read);
    }
    CloseHandle(file);
    size_t start = 0;
    while (start < data.size() && !g_unloading) {
        const size_t eol = data.find('\n', start);
        if (eol == std::string::npos) {
            break;  // a cut-off last line
        }
        std::wstring key;
        CfEntry entry;
        if (CfParseLine(data.substr(start, eol - start), &key, &entry)) {
            AcquireSRWLockExclusive(&g_ciLock);
            g_ciMap[key] = entry;
            ReleaseSRWLockExclusive(&g_ciLock);
        }
        start = eol + 1;
    }
}

void CfSaveIndex() {
    std::string data;
    AcquireSRWLockShared(&g_ciLock);
    for (const auto& [key, entry] : g_ciMap) {
        if (!entry.palette.count) {
            continue;
        }
        const int len = WideCharToMultiByte(CP_UTF8, 0, key.data(),
                                            (int)key.size(), nullptr, 0,
                                            nullptr, nullptr);
        if (len <= 0) {
            continue;
        }
        const size_t at = data.size();
        data.resize(at + len);
        WideCharToMultiByte(CP_UTF8, 0, key.data(), (int)key.size(), &data[at],
                            len, nullptr, nullptr);
        char buf[128];
        sprintf_s(buf, sizeof(buf), "\t%llu\t%llu",
                  (unsigned long long)entry.time,
                  (unsigned long long)entry.size);
        data += buf;
        for (int i = 0; i < entry.palette.count; i++) {
            const CfCluster& c = entry.palette.c[i];
            sprintf_s(buf, sizeof(buf), "\t%.4f\t%.4f\t%.4f\t%.4f", c.lab.L,
                      c.lab.a, c.lab.b, c.share);
            data += buf;
        }
        data += '\n';
    }
    ReleaseSRWLockShared(&g_ciLock);
    SHCreateDirectoryExW(nullptr, ModCacheRoot().c_str(), nullptr);
    if (!WhWriteFile(CfIndexPath(), data)) {
        Wh_Log(L"Colour index: couldn't save");
    }
}

// The shell's thumbnail: pictures, GIFs and videos.
bool CfShellPixels(const std::wstring& path, std::vector<BYTE>* px, UINT* w,
                   UINT* h) {
    ComPtr<IShellItemImageFactory> images;
    HBITMAP hbm = nullptr;
    if (FAILED(SHCreateItemFromParsingName(
            path.c_str(), nullptr, IID_PPV_ARGS(images.GetAddressOf()))) ||
        FAILED(images->GetImage(SIZE{64, 64},
                                SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY,
                                &hbm)) ||
        !hbm) {
        return false;
    }
    bool ok = false;
    BITMAP bm{};
    if (GetObject(hbm, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight != 0 &&
        bm.bmWidth <= 4096 && std::abs(bm.bmHeight) <= 4096) {
        *w = (UINT)bm.bmWidth;
        *h = (UINT)std::abs(bm.bmHeight);
        px->resize((size_t)*w * *h * 4);
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = (LONG)*w;
        info.bmiHeader.biHeight = -(LONG)*h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        HDC dc = GetDC(nullptr);
        ok = dc && GetDIBits(dc, hbm, 0, *h, px->data(), &info,
                             DIB_RGB_COLORS) == (int)*h;
        if (dc) {
            ReleaseDC(nullptr, dc);
        }
    }
    DeleteObject(hbm);
    if (ok) {
        // Many thumbnails leave the alpha channel empty: then it is opaque.
        bool hasAlpha = false;
        for (size_t i = 3; i < px->size() && !hasAlpha; i += 4) {
            hasAlpha = (*px)[i] != 0;
        }
        if (!hasAlpha) {
            for (size_t i = 3; i < px->size(); i += 4) {
                (*px)[i] = 255;
            }
        }
    }
    return ok;
}

// Fallback: decode with WIC (first frame) and scale down.
bool CfWicPixels(IWICImagingFactory* wic, const std::wstring& path,
                 std::vector<BYTE>* px, UINT* w, UINT* h) {
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICFormatConverter> converter;
    if (!wic ||
        FAILED(wic->CreateDecoderFromFilename(
            path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
            decoder.GetAddressOf())) ||
        FAILED(decoder->GetFrame(0, frame.GetAddressOf())) ||
        FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
        FAILED(scaler->Initialize(frame.Get(), 64, 64,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateFormatConverter(converter.GetAddressOf())) ||
        FAILED(converter->Initialize(
            scaler.Get(), GUID_WICPixelFormat32bppPBGRA,
            WICBitmapDitherTypeNone, nullptr, 0.0,
            WICBitmapPaletteTypeCustom))) {
        return false;
    }
    *w = *h = 64;
    px->resize(64 * 64 * 4);
    return SUCCEEDED(converter->CopyPixels(nullptr, 64 * 4, (UINT)px->size(),
                                           px->data()));
}

DWORD WINAPI CfIndexThread(LPVOID) {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    {
        ComPtr<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(wic.GetAddressOf()));
        if (!g_ciLoaded) {
            CfLoadIndex();
            g_ciLoaded = !g_unloading;
        }
        int unsaved = 0;
        for (;;) {
            std::wstring path;
            AcquireSRWLockExclusive(&g_ciLock);
            if (!g_unloading && g_ciNext < g_ciQueue.size()) {
                path = g_ciQueue[g_ciNext++];
            }
            ReleaseSRWLockExclusive(&g_ciLock);

            if (path.empty()) {
                if (unsaved) {
                    CfSaveIndex();
                    unsaved = 0;
                }
                AcquireSRWLockExclusive(&g_ciLock);
                // More may have been queued while saving.
                const bool finished =
                    g_unloading || g_ciNext >= g_ciQueue.size();
                if (finished) {
                    g_ciQueue.clear();
                    g_ciQueued.clear();
                    g_ciNext = 0;
                    g_ciRunning = false;
                }
                ReleaseSRWLockExclusive(&g_ciLock);
                if (finished) {
                    break;
                }
                continue;
            }

            const std::wstring key = CfLower(path);
            CfEntry entry;
            if (CfFileStamp(path, &entry.time, &entry.size)) {
                AcquireSRWLockShared(&g_ciLock);
                const auto it = g_ciMap.find(key);
                const bool fresh = it != g_ciMap.end() &&
                                   it->second.time == entry.time &&
                                   it->second.size == entry.size;
                ReleaseSRWLockShared(&g_ciLock);
                if (!fresh) {
                    std::vector<BYTE> px;
                    UINT w = 0, h = 0;
                    if (CfShellPixels(path, &px, &w, &h) ||
                        CfWicPixels(wic.Get(), path, &px, &w, &h)) {
                        entry.palette =
                            CfDominantColors(px.data(), w, h, w * 4);
                    }
                    AcquireSRWLockExclusive(&g_ciLock);
                    g_ciMap[key] = entry;
                    ReleaseSRWLockExclusive(&g_ciLock);
                    if (++unsaved >= 50) {
                        CfSaveIndex();
                        unsaved = 0;
                    }
                }
            }
            if (++g_ciDone % 10 == 0 && !g_unloading && g_hwnd) {
                PostMessage(g_hwnd, WM_APP_COLORS, 0, 0);
            }
        }
    }
    if (!g_unloading && g_hwnd) {
        PostMessage(g_hwnd, WM_APP_COLORS, 0, 0);
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    g_threads--;
    return 0;
}

void ColorIndexStart(const std::vector<std::wstring>& paths) {
    if (g_unloading) {
        return;
    }
    AcquireSRWLockExclusive(&g_ciLock);
    if (!g_ciRunning) {
        g_ciDone = 0;
        g_ciTotal = 0;
    }
    for (const std::wstring& path : paths) {
        if (!path.empty() && g_ciQueued.emplace(CfLower(path), true).second) {
            g_ciQueue.push_back(path);
            g_ciTotal++;
        }
    }
    if (!g_ciRunning && !g_ciQueue.empty()) {
        g_threads++;
        HANDLE thread =
            CreateThread(nullptr, 0, CfIndexThread, nullptr, 0, nullptr);
        if (thread) {
            CloseHandle(thread);
            g_ciRunning = true;
        } else {
            g_threads--;
            g_ciQueue.clear();
            g_ciQueued.clear();
        }
    }
    ReleaseSRWLockExclusive(&g_ciLock);
}

void ColorIndexProgress(int* done, int* total) {
    *done = g_ciDone;
    *total = g_ciTotal;
}

// False while the picture hasn't been analysed (or couldn't be).
bool ColorIndexGet(const std::wstring& path, CfPalette* out) {
    const std::wstring key = CfLower(path);
    AcquireSRWLockShared(&g_ciLock);
    const auto it = g_ciMap.find(key);
    const bool found = it != g_ciMap.end() && it->second.palette.count > 0;
    if (found) {
        *out = it->second.palette;
    }
    ReleaseSRWLockShared(&g_ciLock);
    return found;
}

// ---------------------------------------------------------------------------
// The picker: a strip of the folder's pictures in the middle of the screen,
// the chosen one big (the preview). A layered window (per-pixel alpha), just
// the strip's height.
// ---------------------------------------------------------------------------

struct ThumbJob {
    HWND hwnd;
    std::vector<std::pair<int, std::wstring>> items;  // (index, path)
    SIZE size;
    unsigned generation;
    bool slow = false;  // hex grid: spread the pictures out
};

struct ThumbResult {
    unsigned generation;
    int index;
    HBITMAP bitmap;
};

struct CarouselItem {
    ComPtr<ID2D1Bitmap> bitmap;
    ComPtr<ID2D1Bitmap> hexBmp;  // the picture cut to the hexagon (once)
    ComPtr<ID2D1Bitmap> spBmp;   // the picture cut to a circle (spiral)
    ComPtr<ID2D1Bitmap> spMip;   // a smaller copy for the small circles
    std::wstring badge;          // the name shown in the hex's pill
    ComPtr<ID2D1Bitmap> fishBmp, fishMip;  // rounded tile (full / half size)
    ComPtr<ID2D1Bitmap> tunBmp, tunMip;    // tunnel frame (full / half size)
    std::vector<uint32_t> ambPx;  // blurred, darkened backdrop pixels
    ComPtr<ID2D1Bitmap> lqR, lqG, lqB;  // liquid: one colour channel each (RGB split)
    char state = 0;  // 0 not asked, 1 being read, 2 read (or failed)
};

struct CarouselState {
    HWND hwnd = nullptr;
    LayeredCanvas canvas;
    ComPtr<ID2D1Factory> d2d;
    ComPtr<IDWriteFactory> dwrite;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IDWriteTextFormat> labelFormat;
    ComPtr<IDWriteTextFormat> hintFormat;
    std::vector<std::wstring> paths;  // pictures (WE: the preview images)
    bool we = false;                  // this list is Wallpaper Engine's
    std::vector<std::wstring> names;  // WE: titles
    std::vector<std::wstring> jsons;  // WE: project.json paths
    std::vector<std::wstring> weTypes;  // WE: type of each wallpaper
    bool mixed = false;               // combined favorites list (jsons[i] empty = image)
    bool wh = false;                  // this list is Wallhaven's (titles are in `names`)
    std::vector<WhItem> whItems;      // Wallhaven: the pictures
    bool whGallery = false;           // Wallhaven: showing the downloaded pictures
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
    // The orbit style: 0 = not, 1 = fully (moves to orTarget).
    double orMix = 0, orTarget = 0, orVel = 0;
    float orW = 0, orH = 0, orCy = 0, orLabelY = 0, orWinW = 0, orWinH = 0,
          orR = 0;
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
    float hexW = 0, hexH = 0, hexR = 0, hexPitchX = 0, hexPitchY = 0,
          hexTop = 0, hexLabelY = 0;
    double hexScroll = 0;        // the column that sits at the screen's middle
    double hexScrollTarget = 0;  // (smooth, inertial scroll moves to this)
    bool hexWheel = false;       // the last scroll came from the wheel
    double hexClock = 0;         // seconds since the grid appeared (pop-in stagger)
    bool hexDrag = false, hexDragMoved = false;
    float hexDragX = 0;
    double hexDragScroll = 0;
    std::vector<float> hexAmt;   // per picture: 0 dark ... 1 selected
    std::vector<float> hexShow;  // per picture: 0 empty slot ... 1 popped in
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
    // speed (places / s, drives the bend and the RGB split); a clock for the wave.
    double lqMix = 0, lqTarget = 0, lqVel = 0, lqClock = 0;
    float lqW = 0, lqH = 0, lqCy = 0, lqLabelY = 0;  // Liquid's middle card + label
    double openLen = 0.16;
    SIZE thumbSize{};
    bool statusShown = false;  // the loading line was on screen at the last slow tick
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
    std::vector<float> fishShow;                    // per picture: pop-in
    std::vector<float> fishX, fishW, fishY, fishH;  // last layout: cells
    // Depth tunnel.
    bool tunWrap = false;
    double tunScroll = 0, tunVel = 0, tunClock = 0;
    float tunVx = 0, tunVy = 0, tunWall = 0, tunFrameH = 0, tunLift = 0,
          tunHeroW = 0, tunHeroH = 0, tunWallHH = 0, tunLabelY = 0;
    SIZE tunBake{}, tunThumb{};
    // Video marker: the play triangle, made once.
    ComPtr<ID2D1PathGeometry> vidTri;
    // Radial fan.
    bool rad = false;
    double radScroll = 0, radVel = 0;
    double radOpenT = 0, radLoadWait = 0;
    double radCloseT = 0, radReadyFor = 0, radWaited = 0;
    bool radClosing = false;
    float radHub = 0;
    SIZE radThumb{};
    ComPtr<IDWriteTextFormat> radBig, radSmall;
    // Search box (Images / Wallpaper Engine).
    bool searching = false;
    D2D1_RECT_F searchRect{};
};

CarouselState g_car;

// ---- Search (main thread only) ----
std::wstring g_searchQuery;
bool g_searchNoMatch = false;
bool g_searchReload = false;

// Every word of the query must be inside the name (not case sensitive).
bool SearchMatch(const std::wstring& name) {
    size_t pos = 0;
    while (pos < g_searchQuery.size()) {
        size_t end = g_searchQuery.find(L' ', pos);
        if (end == std::wstring::npos) {
            end = g_searchQuery.size();
        }
        const std::wstring word = g_searchQuery.substr(pos, end - pos);
        pos = end + 1;
        if (!word.empty() && !StrStrIW(name.c_str(), word.c_str())) {
            return false;
        }
    }
    return true;
}

bool WhPickerShowsOnlineBatch() {
    return g_car.hwnd && g_car.wh && !g_car.whGallery;
}
// ---- What the picker is waiting for (so it never looks frozen) ----
std::wstring g_switchNote;     // (main thread only) message about the last mode change
double g_switchNoteUntil = 0;  // (main thread only)

void SetSwitchNote(const std::wstring& text, double seconds = 6.0) {
    g_switchNote = text;
    g_switchNoteUntil = NowSeconds() + seconds;
}

// "" = nothing to say. Otherwise a short line shown in front of the name.
std::wstring CarStatusText() {
    const double now = NowSeconds();
    auto secs = [&](double since) {
        const int s = since > 0 ? (int)std::max(0.0, now - since) : 0;
        return L"  \u00B7  " + std::to_wstring(s) + L" s";
    };
    const bool whBatch =
        g_car.hwnd && g_car.wh && !g_car.whGallery && g_whScanning;
    if (g_whSwitchPending || whBatch) {
        std::wstring s = L"Loading Wallhaven";
        if (g_whStage == 2 && g_whThumbTotal > 0) {
            s += L" " + std::to_wstring(g_whThumbDone.load()) + L"/" +
                 std::to_wstring(g_whThumbTotal.load()) + L" pictures";
        } else {
            s += L", searching";
        }
        s += secs(g_whScanStart);
        if (g_whSwitchPending) {
            s += L"  \u00B7  W to skip";
        }
        return s;
    }
    if (g_weSwitchPending) {
        return L"Scanning Wallpaper Engine" + secs(g_weScanStart) +
               L"  \u00B7  W to skip";
    }
    if (!g_switchNote.empty() && now < g_switchNoteUntil) {
        return g_switchNote;
    }
    return L"";
}

bool g_panelClassRegistered = false;
constexpr PCWSTR kPanelClass = L"FastWallpaperSwitcherPicker";
constexpr PCWSTR kMessageClass = L"FastWallpaperSwitcherMessages";
constexpr PCWSTR kDimClass = L"FastWallpaperSwitcherDim";
bool g_dimClassRegistered = false;

int CarCount() { return (int)g_car.paths.size(); }

bool CarValid(int v) {
    return g_car.wrap || g_car.rad || (v >= 0 && v < CarCount());
}

int CarIndex(int v) {
    const int n = CarCount();
    return (g_car.wrap || g_car.rad) ? ((v % n) + n) % n : v;
}

// The name shown for a picture: WE title, or the file's name.
std::wstring CarName(int index, bool withExt) {
    const CarouselState& C = g_car;
    if (index < 0 || index >= CarCount()) return L"";
    if ((C.we || C.wh) && index < (int)C.names.size()) return C.names[index];
    if (C.mixed && index < (int)C.names.size() && !C.names[index].empty())
        return C.names[index];
    std::wstring n = PathFindFileName(C.paths[index].c_str());
    if (!withExt) {
        const size_t dot = n.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0) n.resize(dot);
    }
    return n;
}

std::wstring CarModeName() {
    const CarouselState& C = g_car;
    if (C.wh) {
        if (C.whGallery) {
            return L"Wallhaven downloads (" + std::to_wstring(CarCount()) +
                   L")  \u00B7  G back to online" +
                   (g_whNote.empty() ? std::wstring() : L"  \u00B7  " + g_whNote);
        }
        const int pages = std::max(1, g_cfg.wh.pages);
        std::wstring s = L"Wallhaven ";
        if (g_whSearchActive) {
            std::wstring q = g_cfg.wh.query;
            if (q.size() > 24) {
                q.resize(23);
                q += L"\u2026";
            }
            s += L"\"" + q + L"\"  ";
        }
        if (g_cfg.wh.sorting != g_whSettingsSorting &&
            !(g_whSearchActive && g_cfg.wh.sorting == L"relevance")) {
            s += L"[" + WhSortName(g_cfg.wh.sorting) + L"]  ";
        }
        s += std::to_wstring((g_whPage - 1) / pages + 1) + L"/" +
             std::to_wstring((g_whLast - 1) / pages + 1);
        const bool whCustom = g_whSearchActive ||
                              g_cfg.wh.sorting != g_whSettingsSorting ||
                              g_cfg.wh.order != g_whSettingsOrder;
        s += g_whScanning
                 ? std::wstring(L"  loading...")
                 : std::wstring(L"  \u00B7  R next  B back  G downloaded  / search  L similar  O sort") +
                       (whCustom ? L"  Esc back" : L"");
        if (!g_whNote.empty()) {
            s += L"  \u00B7  " + g_whNote;
        }
        return s;
    }
    if (C.mixed) {
        return L"Favorites (all folders + Wallpaper Engine)";
    }
    if (C.we) {
        return std::wstring(L"Wallpaper Engine  (Y type: ") +
               kWeTypeNames[std::clamp(g_weTypeFilter, 0, kWeTypeCount - 1)] +
               L")";
    }
    return g_favOnly ? L"Images (favorites)" : L"Images";
}

// ---- Favorites: which wallpaper a card is, and its star ----

// The key a card is remembered by.
std::wstring CarFavPath(int index) {
    const CarouselState& C = g_car;
    if (index < 0 || index >= CarCount()) {
        return L"";
    }
    if ((C.we || C.mixed) && index < (int)C.jsons.size() &&
        !C.jsons[index].empty()) {
        return C.jsons[index];
    }
    if (C.wh && index < (int)C.whItems.size()) {
        return WhLocalPath(C.whItems[index]);
    }
    return C.paths[index];
}

bool CarIsFav(int index) {
    return IsFavorite(CarFavPath(index));
}

// A gold star centered at (x, y), radius r.
void CarFavStar(ID2D1DCRenderTarget* target,
                ID2D1SolidColorBrush* brush,
                float x,
                float y,
                float r,
                float alpha) {
    CarouselState& C = g_car;
    const float pi = 3.14159265f;
    ComPtr<ID2D1PathGeometry> geo;
    ComPtr<ID2D1GeometrySink> sink;
    if (alpha <= 0.02f || FAILED(C.d2d->CreatePathGeometry(geo.GetAddressOf())) ||
        FAILED(geo->Open(sink.GetAddressOf()))) {
        return;
    }
    for (int i = 0; i < 10; i++) {
        const float a = -pi / 2 + i * pi / 5;
        const float rr = (i & 1) ? r * 0.42f : r;
        const D2D1_POINT_2F p =
            D2D1::Point2F(x + rr * std::cos(a), y + rr * std::sin(a));
        if (i == 0) {
            sink->BeginFigure(p, D2D1_FIGURE_BEGIN_FILLED);
        } else {
            sink->AddLine(p);
        }
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    brush->SetColor(D2D1::ColorF(0, 0, 0, 0.45f * alpha));
    target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), r * 1.35f, r * 1.35f),
                        brush);
    brush->SetColor(D2D1::ColorF(1.0f, 0.80f, 0.20f, alpha));
    target->FillGeometry(geo.Get(), brush);
}

// The star in the top-left corner of a card (uses the caller's transform).
void CarFavMark(ID2D1DCRenderTarget* target,
                ID2D1SolidColorBrush* brush,
                float cx,
                float cy,
                float w,
                float h,
                float alpha,
                float skew = 0.0f) {
    const float s = g_car.scale;
    const float side = std::min(w, h);
    if (alpha <= 0.02f || side < 40.0f * s) {
        return;
    }
    const float r = std::clamp(side * 0.07f, 8.0f * s, 14.0f * s);
    const float inset = r + std::max(8.0f * s, side * 0.03f);
    CarFavStar(target, brush, cx - w / 2 + inset + skew * (h / 2 - inset),
               cy - h / 2 + inset, r, alpha);
}

// ---- Video marks: a play badge and a "VIDEO" word in the label ----

bool CarIsVideo(int index) {
    const CarouselState& C = g_car;
    return g_vwEnabled && index >= 0 && index < CarCount() && !C.we && !C.wh &&
           VwIsVideoFile(C.paths[index]);
}

// "name · 3 / 20" becomes "▶  name · 3 / 20 · VIDEO" for a selected video.
// The play badge shows on a video, except a starred video that is not the
// selected one: that one shows only its star.
bool CarShowVideoBadge(int index) {
    if (!CarIsVideo(index)) {
        return false;
    }
    return !(CarIsFav(index) && CarIndex(g_car.target) != index);
}

std::wstring CarVideoLabel(const std::wstring& label) {
    const int n = CarCount();
    if (n <= 0) {
        return label;
    }
    const int index = ((g_car.target % n) + n) % n;
    // Wallpaper Engine mode: "name · 3 / 20 · SCENE"
    if (g_car.we && index < (int)g_car.weTypes.size() &&
        !g_car.weTypes[index].empty()) {
        std::wstring type = g_car.weTypes[index];
        for (auto& ch : type) ch = (wchar_t)towupper(ch);
        return label + L"   \u00B7   " + type;
    }
    if (!g_vwEnabled || !CarIsVideo(index)) {
        return label;
    }
    return L"\u25B6  " + label + L"   \u00B7   VIDEO";
}

// A play badge in the middle of a card. Uses whatever transform the caller
// has set (turn, scale...).
void CarVideoMark(ID2D1DCRenderTarget* target,
                  ID2D1SolidColorBrush* brush,
                  float cx,
                  float cy,
                  float w,
                  float h,
                  float alpha) {
    CarouselState& C = g_car;
    const float s = C.scale;
    const float side = std::min(w, h);
    const int badgeMode = g_vwBadge.load();
    if (badgeMode == 2 || alpha <= 0.02f || side < 22.0f * s) {
        return;
    }
    float r = std::clamp(side * 0.30f, 18.0f * s, 46.0f * s) / 2;
    if (badgeMode == 1) {
        r = std::clamp(side * 0.09f, 9.0f * s, 15.0f * s);
        const float inset = r + std::max(6.0f * s, side * 0.03f);
        cx += w / 2 - inset;
        cy -= h / 2 - inset;
    }
    const D2D1_POINT_2F c = D2D1::Point2F(cx, cy);
    brush->SetColor(D2D1::ColorF(0.05f, 0.05f, 0.06f, 0.68f * alpha));
    target->FillEllipse(D2D1::Ellipse(c, r, r), brush);
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.55f * alpha));
    target->DrawEllipse(D2D1::Ellipse(c, r - 0.5f, r - 0.5f), brush,
                        std::max(1.0f, 1.2f * s));
    if (!C.vidTri) {
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(C.d2d->CreatePathGeometry(C.vidTri.GetAddressOf())) &&
            SUCCEEDED(C.vidTri->Open(sink.GetAddressOf()))) {
            sink->BeginFigure(D2D1::Point2F(-0.5f, -1.0f),
                              D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(D2D1::Point2F(0.9f, 0.0f));
            sink->AddLine(D2D1::Point2F(-0.5f, 1.0f));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
        } else {
            C.vidTri.Reset();
        }
    }
    if (C.vidTri) {
        D2D1::Matrix3x2F cur;
        target->GetTransform(&cur);
        const float t = r * 0.46f;
        target->SetTransform(D2D1::Matrix3x2F::Scale(t, t) *
                             D2D1::Matrix3x2F::Translation(cx, cy) * cur);
        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f * alpha));
        target->FillGeometry(C.vidTri.Get(), brush);
        target->SetTransform(cur);
    }
}

// Wallpaper Engine mode only: a small pill with the wallpaper's type in the
// top-right corner of a card (uses the caller's transform, like CarFavMark).
void CarTypeMark(ID2D1DCRenderTarget* target,
                 ID2D1SolidColorBrush* brush,
                 int index,
                 float cx,
                 float cy,
                 float w,
                 float h,
                 float alpha,
                 float skew = 0.0f) {
    CarouselState& C = g_car;
    if (!g_cfg.weTypeBadge || !C.we || alpha <= 0.02f || !C.chipSmall ||
        index < 0 || index >= (int)C.weTypes.size() ||
        C.weTypes[index].empty()) {
        return;
    }
    const float s = C.scale;
    const float side = std::min(w, h);
    if (side < 60.0f * s) {
        return;
    }
    std::wstring text = C.weTypes[index];
    for (auto& ch : text) ch = (wchar_t)towupper(ch);
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(C.dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(),
                                          C.chipSmall.Get(), 200.0f, 50.0f,
                                          layout.GetAddressOf()))) {
        return;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    // Same colour language as the file-type chip: cool = light, warm = heavy.
    float cr = 0.7f, cg = 0.7f, cb = 0.75f;
    if (C.weTypes[index] == L"scene") {
        cr = 0.40f, cg = 0.70f, cb = 0.98f;
    } else if (C.weTypes[index] == L"video") {
        cr = 0.45f, cg = 0.88f, cb = 0.58f;
    } else if (C.weTypes[index] == L"web") {
        cr = 1.0f, cg = 0.72f, cb = 0.45f;
    } else if (C.weTypes[index] == L"application") {
        cr = 0.96f, cg = 0.42f, cb = 0.46f;
    }
    const float padX = std::round(6 * s), padY = std::round(2 * s);
    const float bw = m.width + 2 * padX, bh = m.height + 2 * padY;
    const float inset = std::max(8.0f * s, side * 0.03f) + 4 * s;
    const float right = cx + w / 2 - inset + skew * (h / 2 - inset);
    const float top = cy - h / 2 + inset;
    const D2D1_RECT_F rc{right - bw, top, right, top + bh};
    const float br = std::round(4 * s);
    brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.03f, 0.62f * alpha));
    target->FillRoundedRectangle({rc, br, br}, brush);
    brush->SetColor(D2D1::ColorF(cr, cg, cb, 0.18f * alpha));
    target->FillRoundedRectangle({rc, br, br}, brush);
    brush->SetColor(D2D1::ColorF(cr, cg, cb, alpha));
    target->DrawTextLayout({rc.left + padX, rc.top + padY}, layout.Get(), brush);
}

// The transition of the mode the picker is showing now.
// In the combined favorites list, an item with a project.json is a
// Wallpaper Engine one.
bool CarItemIsWe(int index) {
    const CarouselState& C = g_car;
    if (C.we) {
        return true;
    }
    const int n = CarCount();
    if (!C.mixed || n <= 0) {
        return false;
    }
    const int i = ((index % n) + n) % n;
    return i < (int)C.jsons.size() && !C.jsons[i].empty();
}

int& CarTransition() { return TransitionFor(CarItemIsWe(g_car.target)); }

// 0 band, 1 hexagons, 2 spiral, 3 fisheye grid, 4 tunnel.
int CarMode() {
    const CarouselState& C = g_car;
    return C.hex ? 1 : C.spiral ? 2 : C.fish ? 3 : C.tun ? 4 : C.rad ? 5 : 0;
}

// A critically damped spring (no overshoot), a few substeps.
void SpringStep(double& x, double& v, double goal, double omega, double dt) {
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
constexpr float kFanStepDeg = 5.0f;   // tilt per card
constexpr float kFanGapDeg = 4.0f;    // extra room around the middle card
constexpr float kFanSmall = 0.84f;    // size of the side cards
constexpr float kFanLift = 0.06f;     // how much the middle card rises
constexpr float kFanReach = 5.0f;     // cards fade out this many places away
constexpr float kFanRadiusK = 3.6f;   // arc radius, in card heights

// Where a card is: center, size, tilt (degrees, clockwise), how "in the
// middle" it is (1..0) and its opacity.
struct CardPose {
    float cx, cy, w, h, angle, closeness, alpha;
    float skew = 0;  // lean: horizontal shear (0 = none)
    float yaw = 0;   // turn about the vertical axis (radians, > 0: right edge farther)
};

// The flat row. `d`: places from the middle.
CardPose StripPose(float d) {
    const CarouselState& C = g_car;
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
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float linear = std::clamp(1 - ad, 0.0f, 1.0f);
    const float e = linear * linear * (3 - 2 * linear);  // smooth peak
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
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float closeness = std::clamp(1 - ad, 0.0f, 1.0f);
    const float w = C.slantSmallW + (C.bigW - C.slantSmallW) * closeness;
    const float shift = (d < 0 ? -1.0f : 1.0f) *
                        (C.bigW - C.slantSmallW) / 2 * std::min(ad, 1.0f);
    const float cx = C.size.cx / 2.0f + d * (C.slantSmallW + C.slantGap) + shift;
    const float reach = C.wrap ? std::min(6.5f, CarCount() / 2.0f) : 6.5f;
    const float alpha = std::clamp((reach - ad) / 1.5f, 0.0f, 1.0f);
    return {cx,       C.centerY, w, C.bigH, 0.0f, closeness,
            alpha,    kSlantK * (float)C.leanMix};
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
constexpr float kCoverYaw = 1.05f;     // how far the side cards turn (about 60 deg)
constexpr float kCoverOffset = 0.74f;  // first side card's place (card widths)
constexpr float kCoverStep = 0.17f;    // spacing of the next ones (card widths)
constexpr float kCoverSide = 0.88f;    // side cards' height (share of the middle's)
constexpr float kCoverReach = 6.2f;    // cards fade out this many places away

CardPose CoverPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float t = std::clamp(ad, 0.0f, 1.0f);
    const float e = t * t * (3 - 2 * t);
    // (Opening: the cards slide out a little while fading in.)
    const float off = C.cvW * (kCoverOffset * t +
                               kCoverStep * std::max(ad - 1.0f, 0.0f)) *
                      (0.4f + 0.6f * C.spread);
    const float reach =
        C.wrap ? std::min(kCoverReach, CarCount() / 2.0f) : kCoverReach;
    CardPose p;
    p.cx = C.size.cx / 2.0f + sign * off;
    p.w = C.cvW;
    p.h = C.cvH * (1.0f - (1.0f - kCoverSide) * e);
    p.cy = C.cvCy + (C.cvH - p.h) / 2;  // (all stand on the same floor)
    p.angle = 0.0f;
    p.closeness = std::clamp(1.0f - ad, 0.0f, 1.0f);
    p.alpha = std::clamp((reach - ad) / 1.8f, 0.0f, 1.0f);
    p.skew = 0.0f;
    p.yaw = -sign * kCoverYaw * e;  // (the outer edge comes toward you)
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
    return {mix(s.cx, f.cx),     mix(s.cy, f.cy),
            mix(s.w, f.w),       mix(s.h, f.h),
            mix(s.angle, f.angle), mix(s.closeness, f.closeness),
            mix(s.alpha, f.alpha), mix(s.skew, f.skew)};
}

// Deck: the middle card on top, the others stacked behind it on both sides,
// each smaller, a little tilted and darker; a sliver of each one shows.
constexpr float kDeckShrink = 0.14f;  // size lost per place
constexpr float kDeckPeek = 0.18f;    // how much of each card shows (card widths)
constexpr float kDeckTilt = 3.0f;     // degrees per place (up to 2 places)
constexpr float kDeckReach = 5.2f;    // cards fade out this many places away

CardPose DeckPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float s = std::max(0.45f, 1.0f - kDeckShrink * ad);
    // Each card's outer edge sits `kDeckPeek` further out than the one in front
    // of it. (Opening: the stack spreads out from under the middle card.)
    const float off = C.dkW * (0.5f + kDeckPeek * ad - 0.5f * s) *
                      (0.3f + 0.7f * C.spread);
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
constexpr float kFlowReach = 5.6f;   // cards fade out this many places away
constexpr float kFlowSwing = 0.20f;  // height of the curve (share of the card's height)
constexpr float kFlowTilt = 8.0f;    // degrees of lean at the far ends
constexpr float kFlowMin = 0.64f;    // size of the side cards (share of the middle's)

CardPose FlowPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float t = std::clamp(1.0f - ad, 0.0f, 1.0f);
    const float e = t * t * (3 - 2 * t);  // smooth peak at the middle
    const float beyond = std::clamp(ad - 1.0f, 0.0f, 3.0f);
    const float s = (kFlowMin + (1.0f - kFlowMin) * e) * (1.0f - 0.04f * beyond);
    // (Opening: the ribbon spreads out from the middle while fading in.)
    const float open = 0.55f + 0.45f * C.spread;
    const float off = C.bigW * (0.52f * std::min(ad, 1.0f) +
                                0.34f * std::max(ad - 1.0f, 0.0f)) * open;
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
constexpr float kLqSkew = 0.404f;      // lean (tan 22 deg)
constexpr float kLqReach = 4.4f;       // cards fade out this many places away
constexpr float kLqBend = 0.34f;       // single C-curve, max (share of the middle card's height)
constexpr float kLqVelMax = 14.0f;     // scroll speed (places / s) is clamped to this
constexpr float kLqSplit = 16.0f;      // RGB offset at full speed, px (before the curve / lens factors)
constexpr float kLqVelRef = 10.0f;     // speed (places / s) where the split reaches full strength
constexpr float kLqPinch = 0.30f;      // barrel pinch of the top / bottom edges (0 = off)
constexpr float kLqBorderVel = 9.0f;   // speed (places / s) where the border is fully faded
constexpr float kLqActiveK = 0.42f;    // middle card width (share of the monitor)
constexpr float kLqSliceK = 0.066f;    // side card width (share of the monitor)

CardPose LiquidPose(float d) {
    const CarouselState& C = g_car;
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
    const float reach =
        C.wrap ? std::min(kLqReach, CarCount() / 2.0f) : kLqReach;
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
CardPose CarPoseNoOrbit(float d) {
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

constexpr float kOrbStep = 0.90f;      // angle between two places (radians)
constexpr float kOrbParallax = 0.22f;  // how far the picture lags inside its card
constexpr float kOrbSlantDeg = 15.5f;  // lean of the window's sides

// Cards on a front-facing cylinder: upright, locked to one height.
CardPose OrbitPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float dc = std::clamp(d, -1.65f, 1.65f);
    const float depth = std::cos(std::min(ad, 1.5f) * kOrbStep);
    const float edge = std::cos(kOrbStep);
    const float tDepth = std::clamp((depth - edge) / (1.0f - edge), 0.0f, 1.0f);
    float scale = 0.945f + 0.055f * AnimeSS(0.0f, 1.0f, tDepth);
    if (ad > 1.0f) {
        // Second shelf: 0.945 at |d| = 1 down to 0.86 at |d| = 2.
        scale = 0.945f + (0.86f - 0.945f) * AnimeSS(1.0f, 2.0f, ad);
    }
    CardPose p;
    p.cx = C.size.cx / 2.0f + C.orR * std::sin(dc * kOrbStep);
    p.cy = C.orCy;
    p.w = C.orW * scale;
    p.h = C.orH * scale;
    p.angle = 0.0f;
    p.closeness = tDepth;
    p.alpha = 1.0f - AnimeSS(1.25f, 2.2f, ad);
    p.skew = 0.0f;
    p.yaw = 0.0f;
    return p;
}

// The pose now, with Orbit blended in while changing to / from it.
CardPose CarPose(float d) {
    const CardPose s = CarPoseNoOrbit(d);
    const float c = (float)g_car.orMix;
    if (c <= 0.001f) {
        return s;
    }
    const CardPose v = OrbitPose(d);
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
bool CarPoseHit(const CardPose& p, float x, float y) {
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
    std::unique_ptr<ThumbJob> job((ThumbJob*)parameter);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    for (const auto& [index, path] : job->items) {
        if (g_unloading || job->generation != g_carouselGeneration) {
            break;
        }
        HBITMAP bitmap = nullptr;
        ComPtr<IShellItemImageFactory> images;
        if (SUCCEEDED(SHCreateItemFromParsingName(
                path.c_str(), nullptr,
                IID_PPV_ARGS(images.GetAddressOf())))) {
            if (FAILED(images->GetImage(
                    job->size, SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY,
                    &bitmap))) {
                bitmap = nullptr;
            }
        }
        auto* result = new ThumbResult{job->generation, index, bitmap};
        if (!PostMessage(job->hwnd, WM_APP_THUMB, 0, (LPARAM)result)) {
            if (bitmap) {
                DeleteObject(bitmap);
            }
            delete result;
            break;
        }
        if (job->slow) {
            Sleep(12);  // spread the pictures out so frames keep flowing
        }
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    g_threads--;
    return 0;
}

// ---------------------------------------------------------------------------
// The hexagon style: setup, scrolling and picture loading (drawing and mouse
// are further down).
// ---------------------------------------------------------------------------

constexpr float kHexSizeK = 0.18f;      // hexagon HEIGHT / the monitor's height
constexpr float kHexDim = 0.28f;        // how dark the unselected ones are (0 = none)
constexpr float kHexPop = 0.10f;        // how much the selected one grows
constexpr float kHexBackdrop = 0.42f;   // how much the desktop is dimmed
constexpr float kHexActiveCols = 2.3f;  // full-size zone: +- this many columns (~5 columns)

// Sizes of the honeycomb for this monitor, and the hexagon's shape.
void HexSetup() {
    CarouselState& C = g_car;
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    const float gap = std::round(8 * C.scale);
    C.hexPerCol = 3;
    C.hexH = std::round(monitorH * kHexSizeK);
    C.hexR = C.hexH / 1.7320508f;  // circumradius (flat-top: height = sqrt(3) R)
    C.hexW = 2 * C.hexR;
    C.hexPitchY = C.hexH + gap;
    // (Keeps the gap the same between neighbours in the next column too.)
    C.hexPitchX = 0.75f * C.hexW + gap * 0.8660254f;
    C.hexCols = std::max(1, (CarCount() + C.hexPerCol - 1) / C.hexPerCol);
    // 3 hexagons + the half-pitch stagger = 3.5 rows tall.
    const float gridH = C.hexH + 2.5f * C.hexPitchY;
    C.hexTop = std::round(20 * C.scale);
    C.hexLabelY = C.hexTop + gridH + std::round(14 * C.scale);
    C.hexBandH = std::ceil(C.hexLabelY + std::round(116 * C.scale));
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
        const D2D1_POINT_2F pts[5] = {{r / 2, hh},
                                      {-r / 2, hh},
                                      {-r, 0},
                                      {-r / 2, -hh},
                                      {r / 2, -hh}};
        sink->AddLines(pts, 5);
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
    }
}

// A picture cut to the hexagon once (soft edge): the grid then only draws
// ready bitmaps, which is much lighter than clipping every hexagon with a
// layer on every frame.
ComPtr<ID2D1Bitmap> HexBake(ID2D1RenderTarget* target,
                            IWICImagingFactory* wic,
                            IWICBitmapSource* source) {
    const CarouselState& C = g_car;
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
    const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2),
                       (INT)W, (INT)H};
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
                                   (BYTE*)px.data()))) {
        return nullptr;
    }
    // The hexagon's soft mask (flat top): distance to its nearest edge.
    const float R = W / 2.0f;   // circumradius
    const float hh = H / 2.0f;  // half height
    for (UINT y = 0; y < H; y++) {
        for (UINT x = 0; x < W; x++) {
            const float dx = std::fabs(x + 0.5f - R);
            const float dy = std::fabs(y + 0.5f - hh);
            const float d =
                std::min(hh - dy, (1.7320508f * (R - dx) - dy) / 2.0f);
            const float cover = std::clamp(d + 0.5f, 0.0f, 1.0f);
            if (cover >= 1.0f) {
                continue;
            }
            uint32_t& p = px[(size_t)y * W + x];
            auto scaleChannel = [&](int shift) {
                return (uint32_t)std::lround(((p >> shift) & 255) * cover)
                       << shift;
            };
            p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
                scaleChannel(0);
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    target->CreateBitmap(
        D2D1::SizeU(W, H), px.data(), W * 4,
        D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f),
        bitmap.GetAddressOf());
    return bitmap;
}

// Puts the selected picture's column in the middle (smoothly; `center`: at
// once, for when the grid opens).
void HexReveal(bool center) {
    CarouselState& C = g_car;
    const double col = (double)(C.target / std::max(1, C.hexPerCol));
    C.hexScrollTarget = std::clamp(col, 0.0, (double)std::max(0, C.hexCols - 1));
    if (center) {
        C.hexScroll = C.hexScrollTarget;
    }
}

// The pictures of the columns around the middle, nearest first, are read on
// a thread; the far ones are let go.
void HexRequest() {
    CarouselState& C = g_car;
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
    auto* job = new ThumbJob{C.hwnd, {}, hexThumb, C.generation, true};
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
    g_threads++;
    HANDLE thread = CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0,
                                 nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}

// ---------------------------------------------------------------------------
// The spiral style
// ---------------------------------------------------------------------------

constexpr int kSpiralN = 8;
constexpr float kSpiralStep = 1.2566f;   // turn per place along an arm (72 deg)
constexpr float kSpiralTheta0 = -0.35f;  // where the first place points
constexpr float kSpiralReach = 7.0f;     // places from the middle that show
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
float SpiralTable(const float* t, float a, float ext) {
    a = std::clamp(a, 0.0f, (float)(kSpiralN - 1) - 0.001f);
    const int i = (int)a;
    const float f = a - (float)i;
    const float p0 = i > 0 ? t[i - 1] : ext * t[1];
    const float p1 = t[i];
    const float p2 = t[i + 1];
    const float p3 = i + 2 < kSpiralN ? t[i + 2] : t[kSpiralN - 1];
    return 0.5f * (2 * p1 + (p2 - p0) * f +
                   (2 * p0 - 5 * p1 + 4 * p2 - p3) * f * f +
                   (3 * p1 - p0 - 3 * p2 + p3) * f * f * f);
}

bool SpiralValid(int v) {
    return g_car.spWrap || (v >= 0 && v < CarCount());
}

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
    const CarouselState& C = g_car;
    const float a = std::fabs(u);
    const float side = u < 0 ? -1.0f : 1.0f;
    const float q =
        std::clamp(((float)C.spClock - 0.045f * a) / 0.6f, 0.0f, 1.0f);
    const float e = 1.0f - (1.0f - q) * (1.0f - q) * (1.0f - q);
    const float theta =
        kSpiralTheta0 + a * kSpiralStep - (1.0f - e) * 1.5f;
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
    CarouselState& C = g_car;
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
    C.spCy = std::round(monitorH * 0.455f);
    C.spLabelY = std::round(monitorH * 0.885f);
    C.spWrap = CarCount() >= 17;
    const float box = C.spBig * 1.25f;
    C.spThumb = {(LONG)std::ceil(box * monitorW / monitorH),
                 (LONG)std::ceil(box)};
}

// A picture cut to a circle of diameter D once (soft edge), like HexBake.
ComPtr<ID2D1Bitmap> SpiralBake(ID2D1RenderTarget* target,
                               IWICImagingFactory* wic,
                               IWICBitmapSource* source,
                               UINT D) {
    UINT sw = 0, sh = 0;
    if (!target || !wic || !source || D < 8 ||
        FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
        return nullptr;
    }
    const double k = std::max((double)D / sw, (double)D / sh);
    const UINT coverW = std::max<UINT>(D, (UINT)std::ceil(sw * k));
    const UINT coverH = std::max<UINT>(D, (UINT)std::ceil(sh * k));
    const WICRect crop{(INT)((coverW - D) / 2), (INT)((coverH - D) / 2),
                       (INT)D, (INT)D};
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
                                   (BYTE*)px.data()))) {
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
                continue;  // (well inside: untouched)
            }
            uint32_t& p = px[(size_t)y * D + x];
            const float cover =
                std::clamp(R - std::sqrt(d2) + 0.5f, 0.0f, 1.0f);
            if (cover <= 0.0f) {
                p = 0;
                continue;
            }
            auto scaleChannel = [&](int shift) {
                return (uint32_t)std::lround(((p >> shift) & 255) * cover)
                       << shift;
            };
            p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
                scaleChannel(0);
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    target->CreateBitmap(
        D2D1::SizeU(D, D), px.data(), D * 4,
        D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f),
        bitmap.GetAddressOf());
    return bitmap;
}

// The pictures around the selected one (nearest first) are read on a thread;
// the far ones are let go.
void SpiralRequest() {
    CarouselState& C = g_car;
    const int n = CarCount();
    const int center = CarIndex(C.target);
    auto* job = new ThumbJob{C.hwnd, {}, C.spThumb, C.generation, true};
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
    g_threads++;
    HANDLE thread = CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0,
                                 nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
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

constexpr float kFishPeak = 1.38f;   // size of the tile at the focus
constexpr float kFishRadius = 1.7f;  // reach of the swelling, in tiles
constexpr float kFishRows = 6.0f;    // rows that fit in view, unmagnified
constexpr float kFishAspect = 1.6f;  // tile width / height

constexpr float kTunK = 0.55f;      // perspective: scale = 1 / (1 + k * depth)
constexpr float kTunSpan = 1.3f;    // a frame's length along the wall (places)
constexpr float kTunReach = 10.0f;  // frames ahead that show
constexpr int kTunSlices = 8;       // slices of a skewed frame

float FishGauss(float d) {
    const float sigma = kFishRadius * 0.5f;
    return std::exp(-d * d / (2 * sigma * sigma));
}

// A picture cut to a rounded rectangle of W x H (soft edge), baked once.
ComPtr<ID2D1Bitmap> RoundBake(ID2D1RenderTarget* target,
                              IWICImagingFactory* wic,
                              IWICBitmapSource* source,
                              UINT W,
                              UINT H,
                              float radius) {
    UINT sw = 0, sh = 0;
    if (!target || !wic || !source || W < 4 || H < 4 ||
        FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
        return nullptr;
    }
    const double k = std::max((double)W / sw, (double)H / sh);
    const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
    const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
    const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2),
                       (INT)W, (INT)H};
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
                                   (BYTE*)px.data()))) {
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
            const float dist =
                std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f)) +
                std::min(std::max(qx, qy), 0.0f) - radius;
            const float cover = std::clamp(0.5f - dist, 0.0f, 1.0f);
            if (cover >= 1.0f) {
                continue;
            }
            uint32_t& p = px[(size_t)y * W + x];
            auto scaleChannel = [&](int shift) {
                return (uint32_t)std::lround(((p >> shift) & 255) * cover)
                       << shift;
            };
            p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
                scaleChannel(0);
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    target->CreateBitmap(
        D2D1::SizeU(W, H), px.data(), W * 4,
        D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f),
        bitmap.GetAddressOf());
    return bitmap;
}

void FishSetup() {
    CarouselState& C = g_car;
    const float monitorW = (float)(C.monitor.right - C.monitor.left);
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    const float s = C.scale;
    const float height = std::round(monitorH * 0.92f);
    C.fxSize = {(LONG)monitorW, (LONG)height};
    C.fxPosition = {C.monitor.left,
                    C.monitor.top + (LONG)((monitorH - height) / 2)};
    C.fishGap = std::round(10 * s);
    const float labelH = std::round(122 * s);
    const float area = height - labelH - std::round(24 * s);
    const float sigma = kFishRadius * 0.5f;
    const float extra = (kFishPeak - 1.0f) * sigma * 2.5066f;  // extra tiles
    C.fishTH = std::floor((area - 4 * C.fishGap) / kFishRows);
    C.fishTW = std::floor(C.fishTH * kFishAspect);
    const int cols = (int)std::floor(
        (monitorW - 2 * std::round(24 * s) + C.fishGap) /
            (C.fishTW + C.fishGap) -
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
    CarouselState& C = g_car;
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
        C.fishW[c] = C.fishTW * (1.0f + peak * FishGauss((float)(c - fc)) *
                                            FishGauss(rMin));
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
        C.fishH[r] = C.fishTH * (1.0f + peak * FishGauss((float)(r - fr)) *
                                            FishGauss(cMin));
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
    const CarouselState& C = g_car;
    if ((int)C.fishX.size() != C.fishCols ||
        (int)C.fishY.size() != C.fishRows) {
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
void FishFocusGoal(double* gc, double* gr) {
    const CarouselState& C = g_car;
    const int cols = C.fishCols, rows = C.fishRows;
    *gc = C.target % cols;
    *gr = C.target / cols;
    if (!C.fishMouse || C.fishMouseAt.x < 0 || (int)C.fishX.size() != cols ||
        (int)C.fishY.size() != rows) {
        return;
    }
    const float mx = (float)C.fishMouseAt.x, my = (float)C.fishMouseAt.y;
    const float half = C.fishGap / 2;
    double fc = mx < C.fishX[0] ? 0.0 : (double)(cols - 1);
    for (int c = 0; c < cols; c++) {
        if (mx >= C.fishX[c] - half && mx < C.fishX[c] + C.fishW[c] + half) {
            fc = c + (mx - (C.fishX[c] + C.fishW[c] / 2)) /
                         (C.fishW[c] + C.fishGap);
            break;
        }
    }
    double fr = my < C.fishY[0] ? 0.0 : (double)(rows - 1);
    for (int r = 0; r < rows; r++) {
        if (my >= C.fishY[r] - half && my < C.fishY[r] + C.fishH[r] + half) {
            fr = r + (my - (C.fishY[r] + C.fishH[r] / 2)) /
                         (C.fishH[r] + C.fishGap);
            break;
        }
    }
    // Snap to whole tiles: the swelling glides from tile to tile (the spring
    // smooths it) instead of wobbling with every pixel of the mouse.
    double snapC = std::clamp(std::round(fc), 0.0, (double)(cols - 1));
    const double snapR = std::clamp(std::round(fr), 0.0, (double)(rows - 1));
    if ((int)snapR * cols + (int)snapC >= CarCount()) {
        snapC = (double)((CarCount() - 1) % cols);  // (the last row may be short)
    }
    *gc = snapC;
    *gr = snapR;
}

void FishSelect(int index, bool reveal) {
    CarouselState& C = g_car;
    index = std::clamp(index, 0, CarCount() - 1);
    C.target = index;
    C.scroll = index;
    if (reveal) {
        C.fishScrollTarget =
            std::clamp(index / C.fishCols, 0, C.fishRows - 1);
    }
    CarRequest();
    CarKick();
}

// The pictures of the rows around the middle, nearest first, are read on a
// thread; the far ones are let go.
void FishRequest() {
    CarouselState& C = g_car;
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
    auto* job = new ThumbJob{C.hwnd, {}, C.fishThumb, C.generation, true};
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
    g_threads++;
    HANDLE thread =
        CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}

bool TunValid(int v) {
    return g_car.tunWrap || (v >= 0 && v < CarCount());
}

int TunIndex(int v) {
    const int n = CarCount();
    return g_car.tunWrap ? ((v % n) + n) % n : v;
}

void TunnelSetup() {
    CarouselState& C = g_car;
    const float monitorW = (float)(C.monitor.right - C.monitor.left);
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    const float height = std::round(monitorH * 0.92f);
    C.fxSize = {(LONG)monitorW, (LONG)height};
    C.fxPosition = {C.monitor.left,
                    C.monitor.top + (LONG)((monitorH - height) / 2)};
    C.tunHeroH = std::round(std::min(height * 0.50f, monitorW * 0.44f / 1.6f));
    C.tunHeroW = std::round(C.tunHeroH * 1.6f);
    C.tunVx = monitorW * 0.5f;
    C.tunVy = std::round(height * 0.42f);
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
bool TunnelPose(int v, float d, TunQuad* q) {
    const CarouselState& C = g_car;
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
        w.xL = xn; w.xR = xf;
        w.tL = cn - hn; w.bL = cn + hn; w.tR = cf - hf; w.bR = cf + hf;
    } else {
        w.xL = xf; w.xR = xn;
        w.tL = cf - hf; w.bL = cf + hf; w.tR = cn - hn; w.bR = cn + hn;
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
void TunnelEdge(int v,
                float d,
                float u,
                float hero,
                float* x,
                float* top,
                float* bottom) {
    const CarouselState& C = g_car;
    const float side = (((v % 2) + 2) % 2) ? 1.0f : -1.0f;
    const float half = kTunSpan * 0.5f;
    const float z = side < 0 ? (d - half) + u * kTunSpan
                             : (d + half) - u * kTunSpan;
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
bool TunnelHit(float x, float y, int* hit) {
    const CarouselState& C = g_car;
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
        if (!TunnelPose(v, d, &q) || q.alpha < 0.3f || x < q.xL ||
            x > q.xR || q.xR - q.xL < 1.0f) {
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
    CarouselState& C = g_car;
    const int n = CarCount();
    const int center = CarIndex(C.target);
    auto* job = new ThumbJob{C.hwnd, {}, C.tunThumb, C.generation, true};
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
    g_threads++;
    HANDLE thread =
        CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}
// the far ones are let go.
void CarRequest() {
    CarouselState& C = g_car;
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
    auto* job = new ThumbJob{C.hwnd,
                             {},
                             C.rad ? C.radThumb : C.thumbSize,
                             C.generation};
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
        if (C.wrap || C.rad) {
            distance = std::min(distance, n - distance);
        }
        if (distance > 4) {  // colour copies are only needed near the middle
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
    g_threads++;
    HANDLE thread = CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0,
                                 nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}

// ---- Colour filter: the palette (drawn where the key guide is) ----
extern int g_colorFilter;  // (defined with the filtering code)
std::vector<std::wstring> CarColorSource();
void CarColorCounts(int out[CfColorCount]);

bool g_palOpen = false;
bool g_palMouseOn = false;  // the mouse is over the palette
int g_palFocus = 0;         // 0 = All, 1.. = CfColor + 1
int g_palCounts[CfColorCount] = {};
int g_palTotal = 0;
bool g_palDirty = false;
unsigned g_palGen = 0;      // the list the counts belong to (0 = none)
D2D1_RECT_F g_palRects[CfColorCount + 1] = {};
D2D1_RECT_F g_palPill{};

bool CfPalVisible() {
    return !g_car.wh && !g_car.mixed &&
           (g_cfg.colorBar || g_palOpen || g_colorFilter >= 0);
}

void CfPalReset() {
    g_palOpen = g_palMouseOn = g_palDirty = false;
    g_palFocus = 0;
    g_palGen = 0;
    g_palPill = {0, 0, 0, 0};
}

// The indexer made progress.
void CfPalRefresh() {
    if (g_car.hwnd) {
        g_palDirty = true;
        CarKick();
    }
}

void CfPalUpdateCounts() {
    const unsigned generation = g_car.generation;
    if (!g_palDirty && g_palGen == generation) {
        return;
    }
    const std::vector<std::wstring> source = CarColorSource();
    if (g_palGen != generation && (g_palOpen || g_cfg.colorBar)) {
        ColorIndexStart(source);  // another list: read its colours too
    }
    g_palGen = generation;
    g_palDirty = false;
    g_palTotal = (int)source.size();
    CarColorCounts(g_palCounts);
}

void CfPalText(ID2D1DCRenderTarget* target,
               ID2D1SolidColorBrush* brush,
               const std::wstring& text,
               float cx,
               float cy,
               float alpha,
               bool backed) {
    CarouselState& C = g_car;
    ComPtr<IDWriteTextLayout> layout;
    if (!C.chipSmall ||
        FAILED(C.dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(),
                                          C.chipSmall.Get(), 1000.0f, 100.0f,
                                          layout.GetAddressOf()))) {
        return;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    const float x = cx - m.width / 2 - m.left;
    const float y = cy - m.height / 2;
    if (backed) {
        const float pad = std::round(8 * C.scale);
        const D2D1_RECT_F r{cx - m.width / 2 - pad, y,
                            cx + m.width / 2 + pad, y + m.height};
        brush->SetColor(D2D1::ColorF(0, 0, 0, 0.6f * alpha));
        target->FillRoundedRectangle({r, m.height / 2, m.height / 2}, brush);
    }
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f * alpha));
    target->DrawTextLayout({x, y}, layout.Get(), brush);
}

// Returns where the palette (with its line of text) ends.
float CfDrawPalette(ID2D1DCRenderTarget* target,
                    ID2D1SolidColorBrush* brush,
                    float y,
                    float alpha) {
    CarouselState& C = g_car;
    CfPalUpdateCounts();
    const float s = C.scale;
    const float d = std::round(18 * s);    // swatch
    const float gap = std::round(9 * s);
    const float allW = std::round(38 * s);
    const float padX = std::round(12 * s);
    const float h = std::round(30 * s);
    const float capW = std::round(125 * s);  // name / count, inside the bar
    const float w =
        2 * padX + allW + (float)CfColorCount * (d + gap) + capW;
    const float x0 = std::round((C.size.cx - w) / 2);
    const float cy = y + h / 2;
    g_palPill = {x0, y, x0 + w, y + h};
    brush->SetColor(D2D1::ColorF(0, 0, 0, 0.6f * alpha));
    target->FillRoundedRectangle({g_palPill, h / 2, h / 2}, brush);

    const bool showFocus = g_palOpen || g_palMouseOn;
    const D2D1_COLOR_F icy = D2D1::ColorF(0.55f, 0.85f, 1.0f, alpha);

    // The "All" chip.
    float x = x0 + padX;
    const D2D1_RECT_F all{x, cy - d / 2, x + allW, cy + d / 2};
    g_palRects[0] = {x - gap / 2, y, x + allW + gap / 2, y + h};
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f * alpha));
    target->FillRoundedRectangle({all, d / 2, d / 2}, brush);
    CfPalText(target, brush, L"All", x + allW / 2, cy, alpha, false);
    const bool allFocus = showFocus && g_palFocus == 0;
    if (allFocus || g_colorFilter < 0) {
        brush->SetColor(allFocus ? icy : D2D1::ColorF(1, 1, 1, alpha));
        target->DrawRoundedRectangle({all, d / 2, d / 2}, brush, 2 * s);
    }
    x += allW + gap;

    for (int i = 0; i < CfColorCount; i++) {
        const CfCategory& cat = kCfCategories[i];
        const float a = g_palCounts[i] ? alpha : 0.25f * alpha;
        const bool focus =
            showFocus && g_palFocus == i + 1 && g_palCounts[i] > 0;
        const float r = d / 2 + (focus ? 2 * s : 0);
        const D2D1_POINT_2F mid{x + d / 2, cy};
        g_palRects[i + 1] = {x - gap / 2, y, x + d + gap / 2, y + h};
        brush->SetColor(
            D2D1::ColorF(cat.r / 255.0f, cat.g / 255.0f, cat.b / 255.0f, a));
        target->FillEllipse({mid, r, r}, brush);
        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.45f * a));
        target->DrawEllipse({mid, r, r}, brush, 1.0f);
        if (g_colorFilter == i) {
            brush->SetColor(D2D1::ColorF(1, 1, 1, alpha));
            target->DrawEllipse({mid, r + 2 * s, r + 2 * s}, brush, 2 * s);
        }
        if (focus) {
            brush->SetColor(icy);
            const float ring = r + (g_colorFilter == i ? 4 : 2) * s;
            target->DrawEllipse({mid, ring, ring}, brush, 2 * s);
        }
        x += d + gap;
    }

    int done = 0, total = 0;
    ColorIndexProgress(&done, &total);
    std::wstring line;
    if (done < total) {
        line = L"Indexing " + std::to_wstring(done) + L"/" +
               std::to_wstring(total);
    } else {
        const int item = showFocus ? g_palFocus : g_colorFilter + 1;
        line = item == 0 ? L"All  \u00B7  " + std::to_wstring(g_palTotal)
                         : std::wstring(kCfCategories[item - 1].name) +
                               L"  \u00B7  " +
                               std::to_wstring(g_palCounts[item - 1]);
    }
    CfPalText(target, brush, line, x0 + w - padX - capW / 2, cy, alpha, false);
    return y + h;
}

// Small sharp-cornered search field under the key guide.
void CarSearchBox(ID2D1DCRenderTarget* target,
                  ID2D1SolidColorBrush* brush,
                  float y,
                  float alpha) {
    CarouselState& C = g_car;
    C.searchRect = {0, 0, 0, 0};
    if (!C.chipSmall || alpha <= 0.02f || (C.wh && C.whGallery)) {
        return;
    }
    const bool whBox = C.wh;
    const std::wstring& query = whBox ? g_whTyped : g_searchQuery;
    const float s = C.scale;
    const bool typing = C.searching;
    const bool active = typing || (!whBox && !g_searchQuery.empty());
    if (!active) {
        return;  // hidden until you press /
    }
    const bool placeholder = query.empty();
    const bool caretOn = ((int)(NowSeconds() / 0.4)) % 2 == 0;
    const std::wstring body =
        placeholder ? std::wstring(whBox ? L"type, Enter to search Wallhaven"
                                         : (C.we ? L"type a name or tag"
                                                 : L"type to search"))
                    : query;
    std::wstring tail;
    if (!whBox && !g_searchQuery.empty()) {
        tail = L"   \u00B7   " +
               std::to_wstring(g_searchNoMatch ? 0 : CarCount());
    }
    const std::wstring sizing = body + (typing ? L"_" : L"") + tail;
    const std::wstring shown =
        body + (typing ? (caretOn ? L"_" : L" ") : L"") + tail;
    const float maxW = C.size.cx * 0.5f;
    ComPtr<IDWriteTextLayout> measure, layout;
    if (FAILED(C.dwrite->CreateTextLayout(sizing.c_str(), (UINT32)sizing.size(),
                                          C.chipSmall.Get(), maxW, 100.0f,
                                          measure.GetAddressOf())) ||
        FAILED(C.dwrite->CreateTextLayout(shown.c_str(), (UINT32)shown.size(),
                                          C.chipSmall.Get(), maxW, 100.0f,
                                          layout.GetAddressOf()))) {
        return;
    }
    DWRITE_TEXT_METRICS mm{};
    measure->GetMetrics(&mm);
    const float padX = std::round(12 * s), padY = std::round(4 * s);
    const float w = std::max(std::round(96 * s), mm.width + 2 * padX);
    const float h = mm.height + 2 * padY;
    const float x = std::round((C.size.cx - w) / 2);
    const D2D1_RECT_F r{x, y, x + w, y + h};
    brush->SetColor(D2D1::ColorF(0, 0, 0, 0.6f * alpha));
    target->FillRoundedRectangle({r, h / 2, h / 2}, brush);
    if (g_searchNoMatch) {
        brush->SetColor(D2D1::ColorF(1.0f, 0.72f, 0.45f, 0.95f * alpha));
    } else {
        brush->SetColor(D2D1::ColorF(1, 1, 1, (placeholder ? 0.5f : 0.95f) * alpha));
    }
    target->DrawTextLayout({x + padX, y + padY}, layout.Get(), brush);
    C.searchRect = r;
}

// Draws a pill with a line of text, centered; returns where it ends.
float CarPill(ID2D1DCRenderTarget* target,
              ID2D1SolidColorBrush* brush,
              const std::wstring& text,
              IDWriteTextFormat* format,
              float y,
              float padX,
              float padY,
              float backAlpha,
              float textAlpha,
              float maxWidth) {
    CarouselState& C = g_car;
    // The key guide is the only pill drawn with the hint format.
    const bool isHint = format == C.hintFormat.Get();
    if (isHint && !C.searching && CfPalVisible()) {
        // The colour bar goes first; the key guide (if on) moves under it.
        y = CfDrawPalette(target, brush, y,
                          std::min(1.0f, textAlpha / 0.7f)) +
            std::round(4 * C.scale);
    }
    if (isHint && !g_cfg.showHints) {
        CarSearchBox(target, brush, y, std::min(1.0f, textAlpha / 0.7f));
        return y;
    }
    ComPtr<IDWriteTextLayout> layout;
    std::wstring shown = text;
    if (isHint && !C.wh && !C.mixed) {
        shown += L"     K color";
    }
    if (format == C.labelFormat.Get()) {
        shown = CarVideoLabel(shown);  // videos get "▶ ... · VIDEO"
        const std::wstring status = CarStatusText();
        if (!status.empty()) {
            shown = status + L"   \u00B7   " + shown;
        }
    }
    if (!format ||
        FAILED(C.dwrite->CreateTextLayout(shown.c_str(), (UINT32)shown.size(),
                                          format, maxWidth, 1000.0f,
                                          layout.GetAddressOf()))) {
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
    if (isHint) {
        CarSearchBox(target, brush, rect.bottom + std::round(6 * C.scale),
                     std::min(1.0f, textAlpha / 0.7f));
    }
    return rect.bottom;
}

// Reads what the chip shows for a picture (once per picture): its size in
// pixels (only the file's header is read), file size, name and type.
void CarLoadInfo(int index) {
    CarouselState& C = g_car;
    if (C.infoIndex == index) {
        return;
    }
    C.infoIndex = index;
    const std::wstring& path = C.paths[index];
    C.infoName = CarName(index, true);
    PCWSTR ext = PathFindExtension(path.c_str());
    C.infoType = ext && *ext ? ext + 1 : L"";
    for (auto& ch : C.infoType) {
        ch = (wchar_t)towupper(ch);
    }
    C.infoSize.clear();
    C.infoDims.clear();
    WIN32_FILE_ATTRIBUTE_DATA attr{};
    if (GetFileAttributesEx(path.c_str(), GetFileExInfoStandard, &attr)) {
        const unsigned long long bytes =
            ((unsigned long long)attr.nFileSizeHigh << 32) |
            attr.nFileSizeLow;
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
    if (C.wic) {
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        UINT w = 0, h = 0;
        if (SUCCEEDED(C.wic->CreateDecoderFromFilename(
                path.c_str(), nullptr, GENERIC_READ,
                WICDecodeMetadataCacheOnDemand, decoder.GetAddressOf())) &&
            SUCCEEDED(decoder->GetFrame(0, frame.GetAddressOf())) &&
            SUCCEEDED(frame->GetSize(&w, &h))) {
            C.infoDims = std::to_wstring(w) + L" \u00D7 " + std::to_wstring(h);
        }
    }
}

// Cards style: a small box in the corner of the middle card with the
// picture's size in pixels, its file size, its name and a badge with its type.
void CarChip(ID2D1DCRenderTarget* target,
             ID2D1SolidColorBrush* brush,
             const D2D1_RECT_F& card,
             int index,
             float alpha) {
    CarouselState& C = g_car;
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
    auto make = [&](const std::wstring& text, IDWriteTextFormat* format,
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
    const float nameW = std::min(nm.width, maxInner - (badge ? badgeW + badgeGap : 0));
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
        if (C.infoType == L"PNG") {
            cr = 0.96f, cg = 0.42f, cb = 0.46f;
        } else if (C.infoType == L"JPG" || C.infoType == L"JPEG" ||
                   C.infoType == L"JFIF") {
            cr = 0.40f, cg = 0.70f, cb = 0.98f;
        } else if (C.infoType == L"WEBP") {
            cr = 0.45f, cg = 0.88f, cb = 0.58f;
        }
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

void CarKick();  // (defined further down; the hexagon code below uses it)

// ---------------------------------------------------------------------------
// The hexagon style: where a hexagon is, drawing, and the mouse
// ---------------------------------------------------------------------------

// The middle of picture `i` on the screen. Columns are fixed to the scrolling
// track; odd columns sit half a pitch lower so the honeycomb interlocks.
void HexCenter(int i, float* cx, float* cy) {
    const CarouselState& C = g_car;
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
    const CarouselState& C = g_car;
    const float half = C.size.cx / 2.0f;
    const float d = std::fabs(cx - half);
    const float outer = half * 0.97f;
    const float inner = std::min(C.hexPitchX * kHexActiveCols, outer * 0.6f);
    const float t =
        std::clamp((d - inner) / std::max(1.0f, outer - inner), 0.0f, 1.0f);
    const float e = t * t * (3 - 2 * t);  // smoothstep
    return {1.0f - e, 1.0f - e};
}

// The columns that can be on the screen now.
void HexColRange(int* first, int* last) {
    const CarouselState& C = g_car;
    const int span = (int)std::ceil(C.size.cx / 2.0f / C.hexPitchX) + 1;
    *first = std::max(0, (int)std::floor(C.hexScroll) - span);
    *last = std::min(C.hexCols - 1, (int)std::ceil(C.hexScroll) + span);
}

// The picture under a point of the window, or -1.
int HexAt(float x, float y) {
    CarouselState& C = g_car;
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
            if (dx <= hw && dy <= hh &&
                1.7320508f * dx + dy <= 1.7320508f * hw) {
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
    CarouselState& C = g_car;
    index = std::clamp(index, 0, CarCount() - 1);
    if (index == C.target) {
        return;
    }
    C.target = index;
    C.scroll = index;  // (the strip's own scroll isn't used in the grid)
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

constexpr float kAmbAlpha = 0.92f;     // opacity of the backdrop window
constexpr float kAmbVignette = 0.55f;  // darkness at the edges
constexpr double kAmbFade = 0.25;      // cross-fade (seconds)

// Bakes the backdrop pixels of a thumbnail (once, on arrival).
void AmbientStore(int index, IWICBitmapSource* source) {
    CarouselState& C = g_car;
    const UINT W = (UINT)C.ambW, H = (UINT)C.ambH;
    UINT sw = 0, sh = 0;
    if (!g_cfg.ambient || !C.wic || !source || W < 8 || H < 8 ||
        FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
        return;
    }
    const double k = std::max((double)W / sw, (double)H / sh);
    const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
    const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
    const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2),
                       (INT)W, (INT)H};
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
                                   (BYTE*)a.data()))) {
        return;
    }
    for (int pass = 0; pass < 2; pass++) {
        FrostBlurLines(a.data(), b.data(), (int)H, (int)W, 1, (size_t)W, 5);
        FrostBlurLines(b.data(), a.data(), (int)W, (int)H, (size_t)W, 1, 5);
    }
    for (uint32_t& c : a) {  // about 60% darker
        c = 0xFF000000u | (((((c >> 16) & 255) * 100) >> 8) << 16) |
            (((((c >> 8) & 255) * 100) >> 8) << 8) | (((c & 255) * 100) >> 8);
    }
    C.items[index].ambPx = std::move(a);
    // Let go of the pixels of pictures that were dropped.
    for (CarouselItem& it : C.items) {
        if (it.state != 2 && !it.ambPx.empty()) {
            it.ambPx.clear();
            it.ambPx.shrink_to_fit();
        }
    }
}

// The cached backdrop bitmap of a picture (made from its pixels when needed).
ID2D1Bitmap* AmbientGet(int index) {
    CarouselState& C = g_car;
    if (index < 0 || index >= CarCount() || !C.dimCanvas.target) {
        return nullptr;
    }
    for (auto& e : C.ambCache) {
        if (e.index == index && e.bmp) {
            e.used = NowSeconds();
            return e.bmp.Get();
        }
    }
    CarouselItem& item = C.items[index];
    if (item.ambPx.empty() ||
        item.ambPx.size() != (size_t)C.ambW * (size_t)C.ambH) {
        return nullptr;
    }
    int slot = -1;
    for (int i = 0; i < 4; i++) {
        const auto& e = C.ambCache[i];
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
    auto& e = C.ambCache[slot];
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
    CarouselState& C = g_car;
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
            ID2D1DCRenderTarget* t = C.dimCanvas.target.Get();
            const D2D1_RECT_F full{0, 0, (float)sz.cx, (float)sz.cy};
            ID2D1Bitmap* to = AmbientGet(C.ambTo);
            ID2D1Bitmap* from = fading ? AmbientGet(C.ambFrom) : nullptr;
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
                const D2D1_POINT_2F mid =
                    D2D1::Point2F(sz.cx * 0.5f, sz.cy * 0.5f);
                const float reach = std::hypot(mid.x, mid.y);
                if (SUCCEEDED(t->CreateGradientStopCollection(
                        stops, 3, collection.GetAddressOf())) &&
                    SUCCEEDED(t->CreateRadialGradientBrush(
                        D2D1::RadialGradientBrushProperties(
                            mid, D2D1::Point2F(0, 0), reach, reach),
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
        C.ambAlpha = -1;  // present again
    }
    C.ambBusy = fading;  // (one more frame after it ends)
    const int a = (int)std::lround(std::clamp(opacity, 0.0f, 1.0f) *
                                   kAmbAlpha * 255.0f);
    if (a != C.ambAlpha && C.dimCanvas.dib) {
        C.ambAlpha = a;
        SIZE s = C.dimCanvas.size;
        POINT src{0, 0};
        POINT pos{C.monitor.left, C.monitor.top};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)a, AC_SRC_ALPHA};
        UpdateLayeredWindow(C.dimHwnd, nullptr, &pos, &s, C.dimCanvas.dc,
                            &src, 0, &blend, ULW_ALPHA);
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
    CarouselState& C = g_car;
    if (!C.dimHwnd) {
        return;
    }
    if (C.ambOn) {
        AmbientRender(opacity);
        return;
    }
    const int alpha = (int)std::lround(std::clamp(opacity, 0.0f, 1.0f) *
                                       kHexBackdrop * 255.0f);
    if (alpha == C.dimAlpha) {
        return;
    }
    C.dimAlpha = alpha;
    SetLayeredWindowAttributes(C.dimHwnd, 0, (BYTE)alpha, LWA_ALPHA);
}

// Shows (under the picker) or hides the dimmed desktop.
void HexShowDim(bool on) {
    CarouselState& C = g_car;
    if (on) {
        if (!g_dimClassRegistered) {
            WNDCLASS wc{};
            wc.lpfnWndProc = DimProc;
            wc.hInstance = GetModuleHandle(nullptr);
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
                WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                    WS_EX_NOACTIVATE,
                kDimClass, L"", WS_POPUP, C.monitor.left, C.monitor.top, w, h,
                nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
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
            SetWindowPos(C.dimHwnd, HWND_TOPMOST, C.monitor.left,
                         C.monitor.top, w, h,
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
void HexBadge(ID2D1DCRenderTarget* target,
              ID2D1SolidColorBrush* brush,
              int index,
              float alpha) {
    CarouselState& C = g_car;
    if (alpha <= 0.02f || !C.chipSans) {
        return;
    }
    CarouselItem& item = C.items[index];
    if (item.badge.empty()) {
        item.badge = CarName(index, false);
    }
    const float s = C.scale;
    const float maxW = C.hexW * 0.46f;
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(C.dwrite->CreateTextLayout(
            item.badge.c_str(), (UINT32)item.badge.size(), C.chipSans.Get(),
            maxW, 100.0f, layout.GetAddressOf()))) {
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
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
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
            cells.push_back({i, cx, cy, f.scale, f.alpha, C.hexAmt[i],
                             C.hexShow[i]});
        }
    }
    // The lit ones last, so they are over their neighbours.
    std::sort(cells.begin(), cells.end(),
              [](const Cell& a, const Cell& b) { return a.amt < b.amt; });

    for (const Cell& v : cells) {
        CarouselItem& item = C.items[v.index];
        const float ease = 1.0f - std::pow(1.0f - v.show, 3.0f);
        const float pop =
            v.scale * (1.0f + kHexPop * v.amt) * (0.7f + 0.3f * ease);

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
                target->SetTransform(
                    D2D1::Matrix3x2F::Scale(grow, grow) *
                    D2D1::Matrix3x2F::Translation(v.cx, v.cy + 6 * s));
                brush->SetColor(D2D1::ColorF(0, 0, 0, 0.10f * v.amt * a));
                target->FillGeometry(C.hexGeom.Get(), brush.Get());
            }
        }

        target->SetTransform(D2D1::Matrix3x2F::Scale(pop, pop) *
                             D2D1::Matrix3x2F::Translation(v.cx, v.cy));
        const D2D1_SIZE_F size = item.hexBmp->GetSize();
        target->DrawBitmap(item.hexBmp.Get(),
                           {-size.width / 2, -size.height / 2, size.width / 2,
                            size.height / 2},
                           a, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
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
        // Video: a play badge in the middle of the hexagon.
        if (ease > 0.3f && v.scale > 0.35f && CarShowVideoBadge(v.index)) {
            float vx = 0.0f, vy = 0.0f;
            if (g_vwBadge.load() == 1) {
                // Corner badge: keep it inside the hexagon's slanted corner.
                const float vr = std::clamp(C.hexH * 0.09f, 9.0f * s, 15.0f * s);
                const float vin = vr + std::max(6.0f * s, C.hexH * 0.03f);
                vx = (0.5f * C.hexR - 0.6f * vr) - C.hexH / 2 + vin;
                vy = (-C.hexH / 2 + vr + 8.0f * s) + C.hexH / 2 - vin;
            }
            CarVideoMark(target, brush.Get(), vx, vy, C.hexH, C.hexH, a);
        }
        // Favorite: a small star at the top of the hexagon.
        if (ease > 0.3f && v.scale > 0.35f && CarIsFav(v.index)) {
            CarFavStar(target, brush.Get(), 0.0f,
                       -C.hexH / 2 + std::round(20 * s), std::round(10 * s), a);
        }
        // The name pill (not on the tiny ones at the edges).
        if (ease > 0.3f && v.scale > 0.45f) {
            HexBadge(target, brush.Get(), v.index, a);
        }
        target->SetTransform(none);
    }

    // The name, the place in the folder, and the keys.
    const int index = C.target;
    const std::wstring name = CarName(index, false);
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(n);
    const std::wstring hint =
        std::wstring(L"hover or \u2190 \u2191 \u2193 \u2192 browse     wheel / "
                     L"drag scroll     Enter / click set     T transition: ") +
        kTransitionNames[CarTransition()] +
        (UsesSubject(CarTransition())
             ? L"     U subject     Del forget"
             : L"") +
        L"     W mode: " + CarModeName() +
        L"     H next full-screen style     S normal styles     F folder     Tab folders     "
        L"Esc close";
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.hexLabelY, std::round(16 * s), std::round(6 * s), 0.6f,
                      0.95f, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.8f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// The picture under a point of the window: its place in the row.
bool SpiralHit(float x, float y, int* hit) {
    CarouselState& C = g_car;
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
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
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
                D2D1::RadialGradientBrushProperties(
                    mid, D2D1::Point2F(0, 0), rg, rg),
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
                brush->SetColor(
                    D2D1::ColorF(0.75f, 0.88f, 1.0f, 0.20f * p.alpha));
                target->DrawLine(last, pt, brush.Get(),
                                 std::max(1.0f, 1.3f * s));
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
              [](const Entry& a, const Entry& b) { return a.p.d < b.p.d; });

    for (const Entry& e : entries) {
        const SpiralSpot& p = e.p;
        CarouselItem& item = C.items[SpiralIndex(e.v)];
        const float rad = p.d / 2;
        const D2D1_POINT_2F c = D2D1::Point2F(p.x, p.y);

        // A soft shadow.
        for (int i = 3; i >= 1; i--) {
            const float g = rad + i * (0.035f * p.d + 1.5f * s);
            brush->SetColor(D2D1::ColorF(0, 0, 0, 0.08f * p.alpha));
            target->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(p.x, p.y + 0.05f * p.d + 3 * s),
                              g, g),
                brush.Get());
        }

        // The picture (the smaller copy for the small circles), or a dark
        // disc while it is being read.
        ID2D1Bitmap* bmp = item.spBmp.Get();
        if (item.spMip && p.d < 0.8f * C.spBig) {
            bmp = item.spMip.Get();
        }
        if (bmp) {
            const D2D1_RECT_F rect{p.x - rad, p.y - rad, p.x + rad,
                                   p.y + rad};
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

        if (p.d >= 26.0f * s && CarIsVideo(SpiralIndex(e.v))) {
            CarVideoMark(target, brush.Get(), p.x, p.y, p.d, p.d,
                         p.alpha * (0.6f + 0.4f * p.close));
        }
        // A hairline on all of them, a lit ring on the selected one.
        brush->SetColor(
            D2D1::ColorF(1, 1, 1, (0.10f + 0.10f * p.close) * p.alpha));
        target->DrawEllipse(D2D1::Ellipse(c, rad - 0.5f, rad - 0.5f),
                            brush.Get(), 1.0f);
        if (p.close > 0.02f) {
            const float k = p.close * p.alpha;
            const float w = std::max(2.0f, 3.0f * s);
            brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * k));
            target->DrawEllipse(D2D1::Ellipse(c, rad + w, rad + w),
                                brush.Get(), w * 4.0f);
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
    const std::wstring name = CarName(index, false);
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(CarCount());
    const std::wstring hint =
        std::wstring(L"\u2190 \u2191 \u2193 \u2192 browse     wheel scroll     "
                     L"Enter / click set     T transition: ") +
        kTransitionNames[CarTransition()] +
        (UsesSubject(CarTransition())
             ? L"     U subject     Del forget"
             : L"") +
        L"     W mode: " + CarModeName() +
        L"     H next full-screen style     S normal styles     F folder     "
        L"Esc close";
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.spLabelY, std::round(16 * s), std::round(6 * s), 0.6f,
                      0.95f, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.9f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// Switches the window between the band (strip, fan, slant, cards) and the
// full-screen styles: 1 = the hexagon grid (a band of its own, with the dimmed
// desktop behind it), 2 = the spiral. This is instant; CarSwitchMode does it
// while nothing shows.
void CarSetMode(int mode) {
    CarouselState& C = g_car;
    const int now = CarMode();
    if (!C.hwnd || now == mode) {
        return;
    }
    if (C.rad && CarCount() > 0) {  // leaving the fan: back to a real index
        C.target = ((C.target % CarCount()) + CarCount()) % CarCount();
    }
    C.hex = mode == 1;
    C.spiral = mode == 2;
    C.fish = mode == 3;
    C.tun = mode == 4;
    C.rad = mode == 5;
    C.target = CarIndex(C.target);
    C.scroll = C.target;
    C.lqVel = 0;
    // (The pictures being read were for the other layout: drop them.)
    C.generation = ++g_carouselGeneration;
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    if (mode == 1) {
        C.hexAmt.assign(CarCount(), 0.0f);
        C.hexShow.assign(CarCount(), 0.0f);  // every tile pops in again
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
        C.spClock = 0;  // the bloom plays again
        HexShowDim(true);
    } else if (mode == 3) {
        FishSetup();
        C.size = C.fxSize;
        C.position = C.fxPosition;
        const double row = std::clamp(C.target / C.fishCols, 0, C.fishRows - 1);
        C.fishScroll = C.fishScrollTarget = row;
        C.fishVel = 0;
        C.fishClock = 0;
        C.fishFc = C.target % C.fishCols;
        C.fishFr = C.target / C.fishCols;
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
        C.tunClock = 0;  // the fly-in plays again
        HexShowDim(true);
    } else if (mode == 5) {
        // Slightly smaller than the monitor, so Wallpaper Engine doesn't
        // treat the picker as a full-screen app and pause the wallpaper.
        // One pixel short at the bottom: not "full-screen" for Wallpaper
        // Engine, but the gap is invisible.
        C.size = {C.monitor.right - C.monitor.left,
                  C.monitor.bottom - C.monitor.top - 1};
        C.position = {C.monitor.left, C.monitor.top};
        C.radHub = std::round(std::min(C.size.cx, C.size.cy) * 0.11f);
        if (g_cfg.radHiQ) {
            // Sharp pictures for the big wedges (capped so 4K stays reasonable).
            C.radThumb = {std::min<LONG>(C.size.cx, 2560),
                          std::min<LONG>(C.size.cy, 1440)};
        } else {
            C.radThumb = {C.size.cx / 3, C.size.cy / 3};
        }
        C.radScroll = C.target;
        C.radVel = 0;
        for (CarouselItem& it : C.items) {  // read again at the bigger size
            it.bitmap.Reset();
            it.state = 0;
        }
        C.radOpenT = C.radLoadWait = 0;
        C.radClosing = false;
        HexShowDim(false);
    } else {
        C.size = C.bandSize;
        C.position = C.bandPosition;
        C.ambBusy = false;
        HexShowDim(false);
    }
    // Pictures read for another layout don't have the bitmap this one needs:
    // read them again.
    for (CarouselItem& it : C.items) {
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
    CarouselState& C = g_car;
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
std::wstring CarHint(PCWSTR keys) {
    return std::wstring(keys) + L"     T transition: " +
           kTransitionNames[CarTransition()] +
           (UsesSubject(CarTransition())
                ? L"     U subject     Del forget"
                : L"") +
           L"     W mode: " + CarModeName() +
           L"     H next full-screen style     S normal styles     F folder     Tab folders"
           L"     Esc close";
}

// The name pill at the bottom of a tile.
void FishBadge(ID2D1DCRenderTarget* target,
               ID2D1SolidColorBrush* brush,
               int index,
               float cx,
               float bottom,
               float maxW,
               float alpha) {
    CarouselState& C = g_car;
    if (alpha <= 0.02f || !C.chipSans) {
        return;
    }
    CarouselItem& item = C.items[index];
    if (item.badge.empty()) {
        item.badge = CarName(index, false);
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
    target->DrawTextLayout({cx - w / 2, bottom - h + padY}, layout.Get(),
                           brush);
}

// The fisheye grid: a tidy grid; tiles near the focus swell and push the
// others apart.
void CarDrawFish(float opacity) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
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
    for (int pass = 0; pass < 2; pass++) {  // the selected one last
        for (int r = 0; r < C.fishRows; r++) {
            const float cellH = C.fishH[r];
            const float cy = C.fishY[r] + cellH / 2;
            const float edge = std::clamp(
                std::min(cy, C.fishLabelY - cy) / fadeZone, 0.0f, 1.0f);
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
                                           C.fishW[c] / C.fishTW,
                                           cellH / C.fishTH});
                CarouselItem& item = C.items[i];
                const float ease = 1.0f - std::pow(1.0f - C.fishShow[i], 3.0f);
                const float pop = sc * (0.93f + 0.07f * ease);
                const float w = C.fishTW * pop, h = C.fishTH * pop;
                const float a = edge * ease;
                const D2D1_RECT_F rect{cx - w / 2, cy - h / 2, cx + w / 2,
                                       cy + h / 2};
                const float rad = cornerR * (w / (float)C.fishBake.cx);
                if (!item.fishBmp || ease < 0.99f) {
                    // The empty slot, until the picture pops in.
                    const float ws = C.fishTW * sc, hs = C.fishTH * sc;
                    brush->SetColor(D2D1::ColorF(
                        0.03f, 0.04f, 0.08f,
                        0.40f * edge * (1.0f - 0.6f * ease)));
                    target->FillRoundedRectangle(
                        {{cx - ws / 2, cy - hs / 2, cx + ws / 2, cy + hs / 2},
                         rad, rad},
                        brush.Get());
                }
                if (!item.fishBmp || ease < 0.01f) {
                    continue;
                }
                const float lift = std::clamp((sc - 1.1f) / peak, 0.0f, 1.0f);
                if (lift > 0.02f) {
                    for (int k = 3; k >= 1; k--) {
                        const float g = k * 4 * s;
                        brush->SetColor(
                            D2D1::ColorF(0, 0, 0, 0.10f * lift * a));
                        target->FillRoundedRectangle(
                            {{rect.left - g, rect.top - g + 6 * s,
                              rect.right + g, rect.bottom + g + 6 * s},
                             rad + g, rad + g},
                            brush.Get());
                    }
                }
                ID2D1Bitmap* bmp = item.fishBmp.Get();
                if (item.fishMip && sc / kFishPeak < 0.6f) {
                    bmp = item.fishMip.Get();
                }
                target->DrawBitmap(bmp, rect, a,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                const float dark =
                    0.30f * (1.0f - std::clamp((sc - 1.0f) / peak, 0.0f, 1.0f)) *
                    a;
                if (dark > 0.005f) {
                    brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
                    target->FillRoundedRectangle({rect, rad, rad}, brush.Get());
                }
                if (w >= 40.0f * s && CarIsVideo(i)) {
                    CarVideoMark(target, brush.Get(), cx, cy, w, h, a);
                }
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.10f * a));
                target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                             1.0f);
                if (i == C.target) {
                    const float w2 = std::max(2.0f, 3.0f * s);
                    brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * a));
                    target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                                 w2 * 4.0f);
                    brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * a));
                    target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                                 w2 * 2.2f);
                    brush->SetColor(D2D1::ColorF(1, 1, 1, a));
                    target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                                 w2);
                    FishBadge(target, brush.Get(), i, cx,
                              rect.bottom - std::round(12 * s), w * 0.8f, a);
                }
            }
        }
    }
    const int index = C.target;
    const std::wstring name = CarName(index, false);
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(n);
    const std::wstring hint = CarHint(
        L"\u2190 \u2191 \u2193 \u2192 select     wheel / drag scroll     "
        L"hover swell     Enter / click set");
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.fishLabelY, std::round(16 * s), std::round(6 * s),
                      0.6f, 0.95f, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.9f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// The depth tunnel: frames on the walls of a corridor, the camera flies
// along it; the selected frame faces you at the end.
void CarDrawTunnel(float opacity) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<ID2D1Layer> layer;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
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
                const D2D1_POINT_2F end =
                    D2D1::Point2F(vp.x + sx * C.tunWall * 1.25f,
                                  vp.y + sy * C.tunWallHH * 1.25f);
                ComPtr<ID2D1LinearGradientBrush> lg;
                if (SUCCEEDED(target->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(vp, end),
                        collection.Get(), lg.GetAddressOf()))) {
                    lg->SetOpacity(0.30f * open);
                    target->DrawLine(vp, end, lg.Get(),
                                     std::max(4.0f, 7.0f * s));
                    lg->SetOpacity(open);
                    target->DrawLine(vp, end, lg.Get(),
                                     std::max(1.0f, 1.4f * s));
                }
            }
        }
    }

    const int base = (int)std::floor(C.tunScroll);
    for (int v = base + (int)kTunReach + 2; v >= base - 2; v--) {  // far to near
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
        if (right < -20 || left > C.size.cx + 20 || bottom < 0 ||
            top > C.size.cy) {
            continue;
        }
        CarouselItem& item = C.items[TunIndex(v)];
        ID2D1Bitmap* bmp = item.tunBmp.Get();
        if (item.tunMip && (q.xR - q.xL) < 0.5f * C.tunHeroW) {
            bmp = item.tunMip.Get();
        }
        ComPtr<ID2D1PathGeometry> poly;
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(C.d2d->CreatePathGeometry(poly.GetAddressOf())) &&
            SUCCEEDED(poly->Open(sink.GetAddressOf()))) {
            sink->BeginFigure(D2D1::Point2F(q.xL, q.tL),
                              D2D1_FIGURE_BEGIN_FILLED);
            const D2D1_POINT_2F pts[3] = {{q.xR, q.tR}, {q.xR, q.bR},
                                          {q.xL, q.bL}};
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
                nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                D2D1::IdentityMatrix(), q.alpha),
            layer.Get());
        if (bmp) {
            const D2D1_SIZE_F bs = bmp->GetSize();
            const bool flat = q.hero > 0.999f;
            // Thin slices (about 3 px) with a perspective-correct picture, so
            // the sloped frame reads as one continuous surface, not steps.
            const int N =
                flat ? 1
                     : std::clamp((int)std::ceil((right - left) / 3.0f), 4,
                                  220);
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
                    const float uo =
                        std::min(1.0f, u1 + (u1 - u0) * over / w);
                    target->SetTransform(D2D1::Matrix3x2F(
                        1.0f, sh, 0.0f, 1.0f, 0.0f, -sh * xm));
                    const D2D1_RECT_F dst{x0, cm - hm * 0.5f, x1 + over,
                                          cm + hm * 0.5f};
                    const D2D1_RECT_F src{u0 * bs.width, 0, uo * bs.width,
                                          bs.height};
                    target->DrawBitmap(bmp, dst, 1.0f,
                                       D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                       &src);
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
            if (q.dark > 0.01f) {  // fog
                brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, q.dark));
                target->FillGeometry(poly.Get(), brush.Get());
            }
            brush->SetColor(
                D2D1::ColorF(0.75f, 0.9f, 1.0f, 0.16f * (1.0f - q.hero)));
            target->DrawGeometry(poly.Get(), brush.Get(), 1.0f);
        }
        {
            const float mw = q.xR - q.xL;
            if (mw >= 60.0f * s && CarIsVideo(TunIndex(v))) {
                const float mh = ((q.bL - q.tL) + (q.bR - q.tR)) * 0.5f;
                CarVideoMark(target, brush.Get(), (q.xL + q.xR) * 0.5f,
                             (q.tL + q.tR + q.bL + q.bR) * 0.25f, mw, mh,
                             1.0f);
            }
        }
        const float ringK = q.hero * q.hero * q.hero * q.hero;
        if (ringK > 0.02f) {  // the lit ring of the selected frame
            const D2D1_RECT_F rc{q.xL, q.tL, q.xR, q.bL};
            const float w2 = std::max(2.0f, 3.0f * s);
            brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * ringK));
            target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                         w2 * 4.0f);
            brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * ringK));
            target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                         w2 * 2.2f);
            brush->SetColor(D2D1::ColorF(1, 1, 1, ringK));
            target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                         w2);
        }
        target->PopLayer();
    }

    const int index = CarIndex(C.target);
    const std::wstring name = CarName(index, false);
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(CarCount());
    const std::wstring hint = CarHint(
        L"\u2190 \u2191 \u2193 \u2192 / wheel fly     click a frame to "
        L"select, again to set     Enter set");
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.tunLabelY, std::round(16 * s), std::round(6 * s),
                      0.6f, 0.95f * open, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f * open,
            C.size.cx * 0.9f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// ---------------------------------------------------------------------------
// Radial fan: wedges fan left from a pivot on the right edge (middle).
// ---------------------------------------------------------------------------

constexpr float kRadHalf = 5.5f;   // border place (each side) that reaches 90 deg
constexpr float kRadCurve = 2.7f;  // fisheye falloff (higher = fatter middle wedge)
// Open: line + hub, a beat, burst (seconds).
constexpr double kRadLine = 0.20, kRadHold = 0.09, kRadBurst = 0.38;
constexpr double kRadOpenEnd = kRadLine + kRadHold + kRadBurst;
// Close: wind-up (wallpaper applies underneath), then the sweep.
constexpr double kRadLead = 0.28, kRadSweep = 0.68;
constexpr double kRadSettle = 0.14;  // after the apply, before revealing
constexpr float kRadTurn = 182.0f;   // sweep, degrees
constexpr float kRadDip = 3.5f;      // wind-up, degrees

// ---------------------------------------------------------------------------
// Radial fan: live previews of Wallpaper Engine wallpapers.
//
// Only the middle wedge and the ones +-kRlWindow places away play. Video
// wallpapers play their real file (Media Foundation media engine, muted, one
// engine per wedge, frames copied into a Direct2D bitmap). The others play
// their preview.gif (decoded with WIC, frame by frame). Everything else
// stays a still thumbnail. A wedge that leaves the window is released.
// ---------------------------------------------------------------------------

constexpr int kRlWindow = 2;           // live wedges: the middle +- this many
constexpr double kRlFarDelay = 0.15;   // 2 places away: wait this long after the last step
constexpr double kRlBudget = 0.008;    // seconds of preview work per tick

struct RlSrc {
    int kind = 0;  // 0 still, 1 video file, 2 animated gif
    std::wstring path;
};

struct RlGifState {
    ComPtr<IWICBitmapDecoder> decoder;
    UINT frames = 0, next = 0, w = 0, h = 0;
    std::vector<uint32_t> canvas, saved, px;
    int prevDisposal = 0;
    RECT prevRect{};
    double nextAt = 0;
};

struct RlSlot {
    int index = -1;
    int kind = 0;
    std::wstring json, path;
    ComPtr<ID2D1Bitmap> bmp;
    bool hasFrame = false;
    // video
    ComPtr<IMFMediaEngine> engine;
    std::shared_ptr<std::atomic<int>> state;  // 0 loading, 1 can play, 2 error
    ComPtr<ID3D11Texture2D> target, staging;
    bool playing = false;
    double lastFrameAt = 0;
    // gif
    std::unique_ptr<RlGifState> gif;
};

struct RlState {
    std::vector<std::unique_ptr<RlSlot>> slots;
    std::unordered_map<std::wstring, RlSrc> sources;
    std::vector<uint32_t> scratch;
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IMFDXGIDeviceManager> mgr;
    UINT token = 0;
    bool mfOn = false, deviceFailed = false;
    bool haveTarget = false;
    int lastTarget = 0;
    double moveAt = 0;
    size_t rr = 0;
    bool dirty = true;  // something asked for a redraw
};
[[clang::no_destroy]] RlState g_rl;

class RlNotify : public IMFMediaEngineNotify {
public:
    explicit RlNotify(std::shared_ptr<std::atomic<int>> s)
        : refs(1), st(std::move(s)) {}
    virtual ~RlNotify() = default;
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == IID_IUnknown || riid == __uuidof(IMFMediaEngineNotify)) {
            *ppv = static_cast<IMFMediaEngineNotify*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&refs); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG c = InterlockedDecrement(&refs);
        if (c == 0) {
            delete this;
        }
        return c;
    }
    STDMETHODIMP EventNotify(DWORD event, DWORD_PTR, DWORD) override {
        if (event == MF_MEDIA_ENGINE_EVENT_CANPLAY) {
            int zero = 0;
            st->compare_exchange_strong(zero, 1);
        } else if (event == MF_MEDIA_ENGINE_EVENT_ERROR) {
            st->store(2);
        }
        return S_OK;
    }

private:
    volatile LONG refs;
    std::shared_ptr<std::atomic<int>> st;
};

UINT RlMetaUInt(IWICMetadataQueryReader* q, PCWSTR name, UINT def) {
    PROPVARIANT v;
    PropVariantInit(&v);
    UINT out = def;
    if (q && SUCCEEDED(q->GetMetadataByName(name, &v))) {
        if (v.vt == VT_UI1) {
            out = v.bVal;
        } else if (v.vt == VT_UI2) {
            out = v.uiVal;
        } else if (v.vt == VT_UI4) {
            out = v.ulVal;
        }
    }
    PropVariantClear(&v);
    return out;
}

// `s` over `d`, both premultiplied; the result stays opaque.
inline uint32_t RlOver(uint32_t s, uint32_t d) {
    const uint32_t a = s >> 24;
    if (a == 255) {
        return s;
    }
    if (a == 0) {
        return d;
    }
    const uint32_t k = 255 - a;
    auto ch = [&](int sh) {
        return std::min(255u, ((s >> sh) & 255u) +
                                  ((((d >> sh) & 255u) * k + 127u) / 255u));
    };
    return 0xFF000000u | (ch(16) << 16) | (ch(8) << 8) | ch(0);
}

// What a Wallpaper Engine wallpaper can show live (read once, cached).
const RlSrc& RlSourceFor(const std::wstring& json) {
    auto it = g_rl.sources.find(json);
    if (it != g_rl.sources.end()) {
        return it->second;
    }
    RlSrc src;
    // Custom thumbnail first: it stays a still picture. Live first: the
    // video or gif plays and the custom thumbnail is the still under it.
    if (!g_cfg.radCustomFirst || WeCustomThumb(json).empty()) {
        const std::wstring text = WeReadFile(json, 1 << 20);
        std::wstring dir = json;
        const size_t slash = dir.find_last_of(L'\\');
        if (slash != std::wstring::npos) {
            dir.resize(slash);
        }
        auto resolve = [&](PCWSTR key) {
            std::wstring v = WeJsonString(text, key);
            for (auto& ch : v) {
                if (ch == L'/') ch = L'\\';
            }
            if (v.empty() || v.find(L"..") != std::wstring::npos ||
                v.find(L':') != std::wstring::npos) {
                return std::wstring();
            }
            const std::wstring p = dir + L"\\" + v;
            return PathFileExists(p.c_str()) ? p : std::wstring();
        };
        const std::wstring file = resolve(L"file");
        if (!file.empty() && VwIsVideoFile(file)) {
            src = {1, file};
        } else {
            const std::wstring pv = resolve(L"preview");
            PCWSTR ext = PathFindExtension(pv.c_str());
            if (!pv.empty() && ext && _wcsicmp(ext, L".gif") == 0) {
                src = {2, pv};
            }
        }
    }
    return g_rl.sources.emplace(json, src).first->second;
}

bool RlEnsureDevice() {
    RlState& R = g_rl;
    if (R.dev && R.mgr && R.mfOn) {
        return true;
    }
    if (R.deviceFailed) {
        return false;
    }
    if (!R.mfOn) {
        if (FAILED(MFStartup(MF_VERSION, MFSTARTUP_FULL))) {
            R.deviceFailed = true;
            return false;
        }
        R.mfOn = true;
    }
    D3D_FEATURE_LEVEL level;
    HRESULT hr = E_FAIL;
    for (UINT flags : {(UINT)(D3D11_CREATE_DEVICE_BGRA_SUPPORT |
                              D3D11_CREATE_DEVICE_VIDEO_SUPPORT),
                       (UINT)D3D11_CREATE_DEVICE_BGRA_SUPPORT}) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
                               nullptr, 0, D3D11_SDK_VERSION,
                               R.dev.ReleaseAndGetAddressOf(), &level,
                               R.ctx.ReleaseAndGetAddressOf());
        if (SUCCEEDED(hr)) {
            break;
        }
    }
    if (SUCCEEDED(hr)) {
        ComPtr<ID3D10Multithread> multithread;
        if (SUCCEEDED(R.dev->QueryInterface(
                __uuidof(ID3D10Multithread), (void**)multithread.GetAddressOf()))) {
            multithread->SetMultithreadProtected(TRUE);
        }
        if (FAILED(MFCreateDXGIDeviceManager(&R.token,
                                             R.mgr.ReleaseAndGetAddressOf())) ||
            FAILED(R.mgr->ResetDevice(R.dev.Get(), R.token))) {
            hr = E_FAIL;
        }
    }
    if (FAILED(hr)) {
        Wh_Log(L"Radial live previews: no video device");
        R.mgr.Reset();
        R.ctx.Reset();
        R.dev.Reset();
        R.deviceFailed = true;
        return false;
    }
    return true;
}

bool RlMakeBitmap(RlSlot& s, UINT w, UINT h) {
    ID2D1DCRenderTarget* rt = g_car.canvas.target.Get();
    if (!rt || !w || !h) {
        return false;
    }
    return SUCCEEDED(rt->CreateBitmap(
               D2D1::SizeU(w, h), nullptr, 0,
               D2D1::BitmapProperties(D2D1::PixelFormat(
                   DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
               s.bmp.ReleaseAndGetAddressOf())) &&
           s.bmp;
}

// Copies a frame into the wedge's bitmap (alpha forced opaque).
void RlUpload(RlSlot& s, const void* data, UINT pitch) {
    const D2D1_SIZE_U sz = s.bmp->GetPixelSize();
    std::vector<uint32_t>& tmp = g_rl.scratch;
    tmp.resize((size_t)sz.width * sz.height);
    for (UINT y = 0; y < sz.height; y++) {
        const uint32_t* in =
            (const uint32_t*)((const BYTE*)data + (size_t)y * pitch);
        uint32_t* out = tmp.data() + (size_t)y * sz.width;
        for (UINT x = 0; x < sz.width; x++) {
            out[x] = in[x] | 0xFF000000u;
        }
    }
    s.bmp->CopyFromMemory(nullptr, tmp.data(), sz.width * 4);
}

void RlFree(RlSlot& s) {
    if (s.engine) {
        s.engine->Pause();
        s.engine->Shutdown();
        s.engine.Reset();
    }
    s.target.Reset();
    s.staging.Reset();
    s.bmp.Reset();
    s.gif.reset();
    s.hasFrame = false;
    s.playing = false;
}

void RlReleaseAll() {
    for (auto& up : g_rl.slots) {
        RlFree(*up);
    }
    g_rl.slots.clear();
}

// Picker closing: every decoder, the video device and Media Foundation go.
void RlShutdown() {
    RlState& R = g_rl;
    RlReleaseAll();
    R.sources.clear();
    R.scratch.clear();
    R.scratch.shrink_to_fit();
    if (R.ctx) {
        R.ctx->ClearState();
        R.ctx->Flush();
    }
    R.ctx.Reset();
    R.mgr.Reset();
    R.dev.Reset();
    if (R.mfOn) {
        MFShutdown();
        R.mfOn = false;
    }
    R.deviceFailed = false;
    R.haveTarget = false;
    R.dirty = true;
}

bool RlOpenVideo(RlSlot& s) {
    RlState& R = g_rl;
    const CarouselState& C = g_car;
    if (!RlEnsureDevice() || C.size.cx <= 0 || C.size.cy <= 0) {
        return false;
    }
    // Half the screen's size (at most 1024 wide): light to copy, still sharp
    // enough for the wedges.
    const UINT w = (UINT)std::min<LONG>(C.size.cx / 2, 1024) & ~1u;
    const UINT h = (UINT)((unsigned long long)w * C.size.cy / C.size.cx) & ~1u;
    if (w < 64 || h < 36) {
        return false;
    }
    D3D11_TEXTURE2D_DESC td{};
    td.Width = w;
    td.Height = h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_RENDER_TARGET;
    if (FAILED(R.dev->CreateTexture2D(&td, nullptr, s.target.GetAddressOf()))) {
        return false;
    }
    td.Usage = D3D11_USAGE_STAGING;
    td.BindFlags = 0;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    if (FAILED(R.dev->CreateTexture2D(&td, nullptr, s.staging.GetAddressOf())) ||
        !RlMakeBitmap(s, w, h)) {
        return false;
    }
    s.state = std::make_shared<std::atomic<int>>(0);
    ComPtr<IMFAttributes> attrs;
    ComPtr<RlNotify> notify;
    ComPtr<IMFMediaEngineClassFactory> factory;
    if (FAILED(MFCreateAttributes(attrs.GetAddressOf(), 3))) {
        return false;
    }
    notify.Attach(new RlNotify(s.state));
    if (FAILED(attrs->SetUnknown(MF_MEDIA_ENGINE_CALLBACK, notify.Get())) ||
        FAILED(attrs->SetUnknown(MF_MEDIA_ENGINE_DXGI_MANAGER, R.mgr.Get())) ||
        FAILED(attrs->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT,
                                DXGI_FORMAT_B8G8R8A8_UNORM)) ||
        FAILED(CoCreateInstance(CLSID_MFMediaEngineClassFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.GetAddressOf()))) ||
        FAILED(factory->CreateInstance(0, attrs.Get(),
                                       s.engine.ReleaseAndGetAddressOf()))) {
        return false;
    }
    s.engine->SetLoop(TRUE);
    s.engine->SetMuted(TRUE);
    s.engine->SetVolume(0.0);
    BSTR url = SysAllocString(VwUrl(s.path).c_str());
    if (!url) {
        return false;
    }
    const HRESULT hr = s.engine->SetSource(url);
    SysFreeString(url);
    return SUCCEEDED(hr);
}

bool RlTickVideo(RlSlot& s, double now, double gap) {
    RlState& R = g_rl;
    if (!s.engine || !s.state) {
        return false;
    }
    const int st = s.state->load();
    if (st == 2) {
        return false;  // the codec isn't supported: the still stays
    }
    if (st == 1 && !s.playing) {
        s.engine->Play();
        s.playing = true;
    }
    if (!s.playing || now - s.lastFrameAt < gap) {
        return false;
    }
    LONGLONG pts = 0;
    if (s.engine->OnVideoStreamTick(&pts) != S_OK) {
        return false;  // no new frame yet
    }
    s.lastFrameAt = now;
    const D2D1_SIZE_U sz = s.bmp->GetPixelSize();
    // Cut to fill, like the stills: the video stays the screen's shape.
    MFVideoNormalizedRect src = {0.0f, 0.0f, 1.0f, 1.0f};
    bool crop = false;
    DWORD vw = 0, vh = 0;
    if (SUCCEEDED(s.engine->GetNativeVideoSize(&vw, &vh)) && vw && vh) {
        const float va = (float)vw / (float)vh;
        const float wa = (float)sz.width / (float)sz.height;
        if (va > wa + 0.001f) {
            const float cw = wa / va;
            src.left = (1.0f - cw) / 2.0f;
            src.right = src.left + cw;
            crop = true;
        } else if (va < wa - 0.001f) {
            const float ch = va / wa;
            src.top = (1.0f - ch) / 2.0f;
            src.bottom = src.top + ch;
            crop = true;
        }
    }
    const RECT dest = {0, 0, (LONG)sz.width, (LONG)sz.height};
    static const MFARGB kBorder = {0, 0, 0, 0xFF};
    if (FAILED(s.engine->TransferVideoFrame(s.target.Get(),
                                            crop ? &src : nullptr, &dest,
                                            &kBorder))) {
        return false;
    }
    R.ctx->CopyResource(s.staging.Get(), s.target.Get());
    D3D11_MAPPED_SUBRESOURCE m{};
    if (FAILED(R.ctx->Map(s.staging.Get(), 0, D3D11_MAP_READ, 0, &m))) {
        return false;
    }
    RlUpload(s, m.pData, m.RowPitch);
    R.ctx->Unmap(s.staging.Get(), 0);
    s.hasFrame = true;
    return true;
}

// Draws the next gif frame onto the canvas (disposal handled). Returns how
// long it stays, in seconds.
double RlGifAdvance(RlGifState& g, IWICImagingFactory* wic) {
    if (g.next == 0) {
        std::fill(g.canvas.begin(), g.canvas.end(), 0xFF000000u);
        g.prevDisposal = 0;
    }
    if (g.prevDisposal == 2) {
        for (LONG y = std::max<LONG>(0, g.prevRect.top);
             y < std::min<LONG>((LONG)g.h, g.prevRect.bottom); y++) {
            for (LONG x = std::max<LONG>(0, g.prevRect.left);
                 x < std::min<LONG>((LONG)g.w, g.prevRect.right); x++) {
                g.canvas[(size_t)y * g.w + x] = 0xFF000000u;
            }
        }
    } else if (g.prevDisposal == 3 && g.saved.size() == g.canvas.size()) {
        g.canvas = g.saved;
    }
    const UINT index = g.next;
    g.next = (g.next + 1) % g.frames;
    g.prevDisposal = 0;
    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(g.decoder->GetFrame(index, frame.GetAddressOf()))) {
        return 0.1;
    }
    ComPtr<IWICMetadataQueryReader> q;
    frame->GetMetadataQueryReader(q.GetAddressOf());
    const UINT delay = RlMetaUInt(q.Get(), L"/grctlext/Delay", 10);
    const UINT disposal = RlMetaUInt(q.Get(), L"/grctlext/Disposal", 0);
    const UINT left = RlMetaUInt(q.Get(), L"/imgdesc/Left", 0);
    const UINT top = RlMetaUInt(q.Get(), L"/imgdesc/Top", 0);
    UINT fw = 0, fh = 0;
    ComPtr<IWICFormatConverter> conv;
    if (FAILED(frame->GetSize(&fw, &fh)) || !fw || !fh ||
        (size_t)fw * fh > (size_t)g.w * g.h * 4 ||
        FAILED(wic->CreateFormatConverter(conv.GetAddressOf())) ||
        FAILED(conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA,
                                WICBitmapDitherTypeNone, nullptr, 0,
                                WICBitmapPaletteTypeMedianCut))) {
        return 0.1;
    }
    g.px.resize((size_t)fw * fh);
    if (FAILED(conv->CopyPixels(nullptr, fw * 4, (UINT)(g.px.size() * 4),
                                (BYTE*)g.px.data()))) {
        return 0.1;
    }
    if (disposal == 3) {
        g.saved = g.canvas;  // "restore to previous" after this frame
    }
    for (UINT y = 0; y < fh && y + top < g.h; y++) {
        for (UINT x = 0; x < fw && x + left < g.w; x++) {
            uint32_t& d = g.canvas[(size_t)(y + top) * g.w + (x + left)];
            d = RlOver(g.px[(size_t)y * fw + x], d);
        }
    }
    g.prevDisposal = (int)disposal;
    g.prevRect = {(LONG)left, (LONG)top, (LONG)(left + fw), (LONG)(top + fh)};
    return delay <= 1 ? 0.1 : delay * 0.01;
}

bool RlOpenGif(RlSlot& s) {
    IWICImagingFactory* wic = g_car.wic.Get();
    if (!wic) {
        return false;
    }
    auto g = std::make_unique<RlGifState>();
    if (FAILED(wic->CreateDecoderFromFilename(s.path.c_str(), nullptr,
                                              GENERIC_READ,
                                              WICDecodeMetadataCacheOnDemand,
                                              g->decoder.GetAddressOf())) ||
        FAILED(g->decoder->GetFrameCount(&g->frames)) || g->frames < 2) {
        return false;  // not animated: the still stays
    }
    ComPtr<IWICMetadataQueryReader> q;
    g->decoder->GetMetadataQueryReader(q.GetAddressOf());
    g->w = RlMetaUInt(q.Get(), L"/logscrdesc/Width", 0);
    g->h = RlMetaUInt(q.Get(), L"/logscrdesc/Height", 0);
    if (!g->w || !g->h) {
        ComPtr<IWICBitmapFrameDecode> f0;
        if (FAILED(g->decoder->GetFrame(0, f0.GetAddressOf())) ||
            FAILED(f0->GetSize(&g->w, &g->h))) {
            return false;
        }
    }
    if (g->w < 8 || g->h < 8 || (size_t)g->w * g->h > 1920u * 1080u) {
        return false;  // too big to animate cheaply
    }
    g->canvas.assign((size_t)g->w * g->h, 0xFF000000u);
    g->nextAt = NowSeconds();
    if (!RlMakeBitmap(s, g->w, g->h)) {
        return false;
    }
    s.gif = std::move(g);
    return true;
}

bool RlTickGif(RlSlot& s, double now) {
    if (!s.gif || !s.bmp || !g_car.wic || now < s.gif->nextAt) {
        return false;
    }
    RlGifState& g = *s.gif;
    int steps = 0;
    while (now >= g.nextAt && steps < 3) {
        g.nextAt += RlGifAdvance(g, g_car.wic.Get());
        steps++;
    }
    if (g.nextAt < now) {
        g.nextAt = now;  // too slow to keep up: plays a little slower
    }
    RlUpload(s, g.canvas.data(), g.w * 4);
    s.hasFrame = true;
    return true;
}

// Keeps the playing wedges to the middle one and the ones next to it. New
// ones start nearest first, one per tick; the ones that leave are released.
void RlSync(double now) {
    RlState& R = g_rl;
    CarouselState& C = g_car;
    const int n = CarCount();
    if (!C.rad || !C.we || !g_cfg.radLive || n <= 0 ||
        (int)C.jsons.size() != n || !C.canvas.target) {
        RlReleaseAll();
        return;
    }
    if (!R.haveTarget || R.lastTarget != C.target) {
        R.haveTarget = true;
        R.lastTarget = C.target;
        R.moveAt = now;
    }
    std::vector<std::pair<int, int>> want;  // (picture, places from the middle)
    for (int d = 0; d <= kRlWindow; d++) {
        for (int sign : {1, -1}) {
            if (d == 0 && sign < 0) {
                continue;
            }
            const int idx = CarIndex(C.target + sign * d);
            bool dup = false;
            for (const auto& w : want) {
                dup = dup || w.first == idx;
            }
            if (!dup) {
                want.push_back({idx, d});
            }
        }
    }
    for (size_t i = R.slots.size(); i-- > 0;) {
        RlSlot& s = *R.slots[i];
        bool keep = false;
        for (const auto& w : want) {
            keep = keep || (w.first == s.index && s.index < n &&
                            C.jsons[s.index] == s.json);
        }
        if (!keep) {
            RlFree(s);
            R.slots.erase(R.slots.begin() + i);
        }
    }
    for (const auto& w : want) {
        // While the row is racing, the far ones wait until it calms a little.
        if (w.second >= 2 && now - R.moveAt < kRlFarDelay) {
            continue;
        }
        bool have = false;
        for (const auto& up : R.slots) {
            have = have || up->index == w.first;
        }
        if (have) {
            continue;
        }
        const std::wstring json = C.jsons[w.first];
        const RlSrc src = RlSourceFor(json);
        if (!src.kind) {
            continue;
        }
        auto s = std::make_unique<RlSlot>();
        s->index = w.first;
        s->kind = src.kind;
        s->json = json;
        s->path = src.path;
        const bool ok = src.kind == 1 ? RlOpenVideo(*s) : RlOpenGif(*s);
        if (ok) {
            R.slots.push_back(std::move(s));
        } else {
            RlFree(*s);
            R.sources[json].kind = 0;  // don't try this one again
        }
        break;
    }
}

// Once per tick. True when at least one wedge got a new picture.
bool RlTick(double now) {
    RlState& R = g_rl;
    RlSync(now);
    if (R.slots.empty()) {
        return false;
    }
    const double gap = 1.0 / std::clamp(g_cfg.radLiveFps, 10, 60) - 0.003;
    const double t0 = NowSeconds();
    const size_t n = R.slots.size();
    bool any = false;
    for (size_t k = 0; k < n; k++) {
        RlSlot& s = *R.slots[(R.rr + k) % n];
        if (any && NowSeconds() - t0 > kRlBudget) {
            break;
        }
        const bool got = s.kind == 1 ? RlTickVideo(s, now, gap)
                                     : RlTickGif(s, now);
        any = any || got;
    }
    R.rr++;
    return any;
}

// Is anything still loading or playing (the timer must keep running)?
bool RlActive() {
    for (const auto& up : g_rl.slots) {
        if (up->kind == 2 || !up->state || up->state->load() != 2) {
            return true;
        }
    }
    return false;
}

// The live picture of a wedge, or null (the still thumbnail is drawn).
ID2D1Bitmap* RlFrameFor(int index) {
    for (const auto& up : g_rl.slots) {
        if (up->index == index && up->hasFrame && up->bmp) {
            return up->bmp.Get();
        }
    }
    return nullptr;
}

// The opening bursts once the middle wedge has its first live frame (it
// still can't wait more than the existing 0.4 s).
bool RlCenterReady() {
    const CarouselState& C = g_car;
    if (!C.we || !g_cfg.radLive || C.jsons.empty()) {
        return true;
    }
    const int idx = CarIndex(C.target);
    if (idx < 0 || idx >= (int)C.jsons.size() ||
        !RlSourceFor(C.jsons[idx]).kind) {
        return true;
    }
    for (const auto& up : g_rl.slots) {
        if (up->index == idx) {
            return up->hasFrame ||
                   (up->state && up->state->load() == 2);
        }
    }
    return false;
}

inline float RadSmooth(double v) {
    const float t = (float)std::clamp(v, 0.0, 1.0);
    return t * t * (3 - 2 * t);
}
inline float RadOut(double v) {
    const float t = 1.0f - (float)std::clamp(v, 0.0, 1.0);
    return 1.0f - t * t * t;
}

// Angle in degrees of the border `b` places from the middle
// (0 = straight left, + = down, - = up).
float RadAngle(float b) {
    const float a = std::min(std::fabs(b) / kRadHalf, 1.0f);
    return (b < 0 ? -90.0f : 90.0f) * (1.0f - std::pow(1.0f - a, kRadCurve));
}

// The wedge under a point: its absolute place in the row.
bool RadHit(float x, float y, int* hit) {
    const CarouselState& C = g_car;
    const float dx = (float)C.size.cx - x, dy = y - C.size.cy * 0.5f;
    if (dx < 0 || std::hypot(dx, dy) < C.radHub) {
        return false;
    }
    const float phi = std::atan2(dy, dx) * 180.0f / kPi;
    const int base = (int)std::lround(C.radScroll);
    for (int k = -6; k <= 6; k++) {
        const float u = (float)(base + k - C.radScroll);
        if (phi >= RadAngle(u - 0.5f) && phi <= RadAngle(u + 0.5f)) {
            *hit = base + k;
            return true;
        }
    }
    return false;
}

void CarDrawRad(float opacity) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
    if (!brush || CarCount() <= 0) {
        C.canvas.End(C.hwnd, C.position, 0);
        return;
    }
    const float s = C.scale, W = (float)C.size.cx, H = (float)C.size.cy;
    const D2D1_POINT_2F P = D2D1::Point2F(W, H * 0.5f);
    const float L = std::hypot(W, H) * 1.15f, R = C.radHub;

    const bool closing = C.radClosing;
    const float slideIn = RadOut(C.radOpenT / kRadLine);
    const float burst =
        RadOut((C.radOpenT - kRadLine - kRadHold) / kRadBurst);
    const float wind =
        closing ? RadSmooth(C.radCloseT / (kRadLead * 0.8)) : 0.0f;
    const double q =
        closing ? std::clamp((C.radCloseT - kRadLead) / kRadSweep, 0.0, 1.0)
                : 0.0;
    // Sine in-out: the gentlest curve, no speed spike.
    const float rot = kRadTurn * (0.5f - 0.5f * (float)std::cos(kPi * q));
    const float dip = kRadDip * wind * (1.0f - RadSmooth(q * 3.0));

    auto at = [](D2D1_POINT_2F o, float deg, float r) {
        const float a = deg * kPi / 180.0f;
        return D2D1::Point2F(o.x - r * std::cos(a), o.y + r * std::sin(a));
    };
    // Screen angle of the border `b` places from the middle, right now.
    auto border = [&](float b) {
        const float n = b / kRadHalf;
        const float d = dip * std::max(0.0f, 1.0f - n * n);
        return std::clamp(RadAngle(b) * burst + d - rot, -90.0f, 90.0f);
    };
    const int base = (int)std::lround(C.radScroll);

    // Wedges. Nothing is spawned behind the last one, so the desktop shows.
    for (int k = -6; k <= 6; k++) {
        const int v = base + k;
        const float u = (float)(v - C.radScroll);
        const float a0 = border(u - 0.5f), a1 = border(u + 0.5f);
        if (a1 - a0 < 0.05f) {
            continue;
        }
        ComPtr<ID2D1PathGeometry> tri;
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(C.d2d->CreatePathGeometry(tri.GetAddressOf())) ||
            FAILED(tri->Open(sink.GetAddressOf()))) {
            continue;
        }
        sink->BeginFigure(P, D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(at(P, a0, L));
        sink->AddLine(at(P, a1, L));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();

        // A bitmap brush is much lighter than a clip layer per wedge.
        CarouselItem& item = C.items[CarIndex(v)];
        ID2D1Bitmap* wedgeBmp = RlFrameFor(CarIndex(v));
        if (!wedgeBmp) {
            wedgeBmp = item.bitmap.Get();
        }
        ComPtr<ID2D1BitmapBrush> pic;
        if (wedgeBmp && SUCCEEDED(target->CreateBitmapBrush(
                            wedgeBmp, pic.GetAddressOf()))) {
            const D2D1_SIZE_F bs = wedgeBmp->GetSize();
            const float f = std::max(W / bs.width, H / bs.height);
            const float shift =
                0.3f * H * std::sin(0.5f * (a0 + a1) * kPi / 180.0f);
            pic->SetExtendModeX(D2D1_EXTEND_MODE_CLAMP);
            pic->SetExtendModeY(D2D1_EXTEND_MODE_CLAMP);
            pic->SetTransform(D2D1::Matrix3x2F::Scale(f, f) *
                              D2D1::Matrix3x2F::Translation(
                                  (W - bs.width * f) / 2,
                                  (H - bs.height * f) / 2 + shift));
            target->FillGeometry(tri.Get(), pic.Get());
        } else {
            brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 1));
            target->FillGeometry(tri.Get(), brush.Get());
        }
        const float dark =
            (0.38f + 0.22f * wind) * std::min(1.0f, std::fabs(u));
        if (dark > 0.005f) {
            brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
            target->FillGeometry(tri.Get(), brush.Get());
        }
    }

    // Dividers (the outer ones are bright leading / trailing edges).
    if (burst > 0.001f) {
        for (int k = -6; k <= 7; k++) {
            const float b = (float)(base + k - C.radScroll) - 0.5f;
            const float a = border(b);
            if (std::fabs(a) >= 89.9f) {
                continue;
            }
            const bool edge = closing && b >= kRadHalf - 0.5f;
            brush->SetColor(D2D1::ColorF(
                1, 1, 1, edge ? 0.9f : 0.95f - 0.57f * burst));
            target->DrawLine(P, at(P, a, L), brush.Get(),
                             std::max(1.0f, (edge ? 1.8f : 1.0f) * s));
        }
    } else if (slideIn > 0.0f) {
        // The opening hairline, right to left.
        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f));
        target->DrawLine(P, D2D1::Point2F(W - W * slideIn, P.y), brush.Get(),
                         std::max(1.0f, 1.5f * s));
    }

    // Wind-up: the chosen wedge's edges light up.
    if (wind > 0.01f && q < 1.0) {
        const float u = (float)(C.target - C.radScroll);
        brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f,
                                     0.9f * wind * (1.0f - (float)q)));
        for (float b : {u - 0.5f, u + 0.5f}) {
            const float a = border(b);
            if (std::fabs(a) < 89.9f) {
                target->DrawLine(P, at(P, a, L), brush.Get(), 2.0f * s);
            }
        }
    }

    // Hub: slides in, and out again once the trailing edge is in the top half.
    const float away = R + 20 * s;
    const float out = RadSmooth((rot - 95.0f) / 85.0f);
    const D2D1_POINT_2F HP =
        D2D1::Point2F(W + away * (1.0f - slideIn + out), P.y);
    const float info = 1.0f - RadSmooth((rot - 90.0f) / 10.0f);

    const double fl = std::floor(C.radScroll);
    const float turn = (float)(C.radScroll - fl) * 6.0f + std::fmod(rot, 6.0f);
    for (int t = -18; t <= 18; t++) {
        const bool major = ((((t + (int)fl) % 5) + 5) % 5) == 0;
        const float ang = t * 6.0f - turn;
        brush->SetColor(
            D2D1::ColorF(1, 1, 1, (major ? 0.45f : 0.22f) * info));
        target->DrawLine(at(HP, ang, R + 7 * s),
                         at(HP, ang, R + (major ? 16 : 11) * s), brush.Get(),
                         std::max(1.0f, s));
    }
    if (closing && C.radCloseT < kRadLead) {  // pulse ring
        const float p = (float)(C.radCloseT / kRadLead);
        brush->SetColor(
            D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.55f * (1.0f - p)));
        target->DrawEllipse(
            D2D1::Ellipse(HP, R * (1.0f + 0.6f * p), R * (1.0f + 0.6f * p)),
            brush.Get(), 2.0f * s);
    }
    brush->SetColor(D2D1::ColorF(0.035f, 0.04f, 0.055f, 0.97f));
    target->FillEllipse(D2D1::Ellipse(HP, R, R), brush.Get());
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.40f));
    target->DrawEllipse(D2D1::Ellipse(HP, R, R), brush.Get(),
                        std::max(1.5f, 1.5f * s));

    // The number is locked to the chosen picture while closing.
    const int idx =
        CarIndex(closing ? C.target : (int)std::lround(C.radScroll));
    if (!C.radBig) {
        C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                                   DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                   DWRITE_FONT_STYLE_NORMAL,
                                   DWRITE_FONT_STRETCH_NORMAL, 34 * s, L"",
                                   C.radBig.GetAddressOf());
        C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                                   DWRITE_FONT_WEIGHT_NORMAL,
                                   DWRITE_FONT_STYLE_NORMAL,
                                   DWRITE_FONT_STRETCH_NORMAL, 11 * s, L"",
                                   C.radSmall.GetAddressOf());
    }
    auto text = [&](const std::wstring& str, IDWriteTextFormat* fmt, float cy,
                    float alpha) {
        ComPtr<IDWriteTextLayout> lay;
        const float bw = R, bh = 48 * s, cx = HP.x - R * 0.5f;
        if (alpha <= 0.01f || !fmt ||
            FAILED(C.dwrite->CreateTextLayout(str.c_str(), (UINT32)str.size(),
                                              fmt, bw, bh,
                                              lay.GetAddressOf()))) {
            return;
        }
        lay->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        lay->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        brush->SetColor(D2D1::ColorF(1, 1, 1, alpha));
        target->DrawTextLayout({cx - bw / 2, cy - bh / 2}, lay.Get(),
                               brush.Get());
    };
    text(std::to_wstring(idx + 1), C.radBig.Get(), P.y - 8 * s, info);
    text(std::to_wstring(CarCount()), C.radSmall.Get(), P.y + 24 * s,
         0.55f * info);

    const float ui = burst * burst * (1.0f - wind);
    if (ui > 0.02f) {
        if (CarIsVideo(idx)) {
            CarVideoMark(target, brush.Get(), W * 0.5f, H * 0.5f, W * 0.3f,
                         H * 0.3f, 0.9f * ui);
        }
        const std::wstring label = CarName(idx, false) + L"   \u00B7   " +
                                   std::to_wstring(idx + 1) + L" / " +
                                   std::to_wstring(CarCount());
        const std::wstring hint = CarHint(
            L"\u2190 \u2192 \u2191 \u2193 / wheel scroll     click a slice "
            L"to select, again to set     Enter set");
        float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                          H - std::round(104 * s), std::round(16 * s),
                          std::round(6 * s), 0.6f * ui, 0.95f * ui,
                          W * 0.55f) +
                  std::round(8 * s);
        CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
                std::round(14 * s), std::round(4 * s), 0.45f * ui, 0.7f * ui,
                W * 0.8f);
    }
    const float op = (closing || burst < 1.0f) ? 1.0f : opacity;
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(op * 255, 0.0f, 255.0f));
}

constexpr float kCoverSlicePx = 4.5f;  // a slice's width (smaller = smoother, heavier)
constexpr float kCoverRefl = 0.42f;    // reflection height (share of the card's)

// A card of the Coverflow style (also while another style changes into it):
// turned about its vertical axis with true perspective, drawn in thin slices,
// with its reflection on the floor under it. It is all drawn in the card's own
// frame and then moved by `turn` (the fan's tilt, the slant's lean), so it
// blends with the other styles.
void CarCoverCard(ID2D1DCRenderTarget* target,
                  ID2D1SolidColorBrush* brush,
                  ID2D1Layer* layer,
                  const CarouselItem& item,
                  const CardPose& pose,
                  const D2D1::Matrix3x2F& turn,
                  float radius,
                  float frameW,
                  float glow,
                  float slant,
                  float places) {
    CarouselState& C = g_car;
    const float cf = (float)C.cfMix;
    const float hw = pose.w / 2, hh = pose.h / 2;
    const float hz = C.cvCy;          // the horizon (eye level)
    const float offY = pose.cy - hz;  // the card's middle, below it
    const float cosY = std::cos(pose.yaw), sinY = std::sin(pose.yaw);
    const float F = 2.4f * C.cvW;  // camera distance
    const D2D1::Matrix3x2F none = D2D1::Matrix3x2F::Identity();
    // A point of the card (x across, y down, from its middle) on the screen.
    auto place = [&](float x, float y, float* sx, float* sy) {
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
            place(cxs * (hw - r) + r * std::cos(a),
                  cys * (hh - r) + r * std::sin(a), &px, &py);
            if (first) {
                sink->BeginFigure(D2D1::Point2F(px, py),
                                  D2D1_FIGURE_BEGIN_FILLED);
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
            : std::clamp((int)std::ceil(pose.w * std::fabs(cosY) /
                                        kCoverSlicePx),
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
                    m = D2D1::Matrix3x2F::Scale(1.0f, -1.0f,
                                                D2D1::Point2F(xm, yBot)) *
                        m;
                }
                target->SetTransform(m * turn);
                const D2D1_RECT_F dst{x0, yTop, x1 + over, yBot};
                const D2D1_RECT_F src{srcX + u0 * srcW, sY0,
                                      srcX + uo * srcW, srcY + srcH};
                target->DrawBitmap(item.bitmap.Get(), dst, 1.0f,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                   &src);
            }
            x0 = x1;
            t0 = t1;
            b0 = b1;
        }
        target->SetTransform(none);
    };

    // The card.
    target->SetTransform(none);
    target->PushLayer(
        D2D1::LayerParameters(D2D1::InfiniteRect(), clip.Get(),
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
        const float sideShade =
            (0.35f + 0.2f * slant) * (1.0f - cf) + 0.18f * cf;
        const float base = (1.0f - pose.closeness) * sideShade;
        const float k = std::min(1.0f, std::fabs(sinY) * 1.2f);
        const float nearA = base * (1.0f - 0.3f * k);
        const float farA = std::min(0.8f, base + 0.30f * std::fabs(sinY));
        const float aL = pose.yaw > 0 ? nearA : farA;
        const float aR = pose.yaw > 0 ? farA : nearA;
        if (aL > 0.005f || aR > 0.005f) {
            const D2D1_GRADIENT_STOP stops[2] = {
                {0.0f, D2D1::ColorF(0.01f * slant, 0.02f * slant,
                                    0.05f * slant, aL)},
                {1.0f, D2D1::ColorF(0.01f * slant, 0.02f * slant,
                                    0.05f * slant, aR)}};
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
            brush->SetColor(
                D2D1::ColorF(cr, cg, 1, 0.22f * glow * pose.closeness));
            target->DrawGeometry(path.Get(), brush, frameW * 7.0f);
        }
        brush->SetColor(
            D2D1::ColorF(cr, cg, 1, pose.closeness * pose.closeness));
        target->DrawGeometry(path.Get(), brush, frameW * 2.0f);
        target->SetTransform(none);
    }
    target->PopLayer();

    // The reflection: the bottom of the picture, flipped, fading away down.
    const float refl = cf * pose.alpha * (0.45f + 0.55f * pose.closeness) *
                       0.42f * std::clamp((4.5f - places) / 2.0f, 0.0f, 1.0f);
    if (refl > 0.01f && item.bitmap) {
        const float yb = hz + offY + hh;  // the bottom edge, at the middle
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
            target->PushLayer(
                D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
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
void LqBakeChannels(CarouselItem& item, IWICBitmapSource* source) {
    CarouselState& C = g_car;
    UINT w = 0, h = 0;
    if (!C.canvas.target || !source || FAILED(source->GetSize(&w, &h)) ||
        !w || !h) {
        return;
    }
    std::vector<uint32_t> px((size_t)w * h);
    if (FAILED(source->CopyPixels(nullptr, w * 4, (UINT)(px.size() * 4),
                                  (BYTE*)px.data()))) {
        return;
    }
    ComPtr<ID2D1Bitmap>* outs[3] = {&item.lqB, &item.lqG, &item.lqR};
    std::vector<uint32_t> ch(px.size());
    for (int k = 0; k < 3; k++) {
        const int shift = k * 8;  // B, G, R of a BGRA pixel
        for (size_t i = 0; i < px.size(); i++) {
            ch[i] = px[i] & (0xFFu << shift);
        }
        outs[k]->Reset();
        C.canvas.target->CreateBitmap(
            D2D1::SizeU(w, h), ch.data(), w * 4,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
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
void LqDrawCard(ID2D1DCRenderTarget* target,
                ID2D1SolidColorBrush* brush,
                ID2D1Layer* layer,
                CarouselItem& item,
                int index,
                const CardPose& pose,
                float d,
                float flatRadius,
                float slant,
                float deck,
                float gk) {
    CarouselState& C = g_car;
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
    const D2D1::Matrix3x2F rot = D2D1::Matrix3x2F::Rotation(
        pose.angle, D2D1::Point2F(pose.cx, pose.cy));

    // Speed (clamped) -> one smooth C-curve, a barrel pinch, a border fade
    // and the RGB dispersion (all fade out with the style, all 0 when the
    // row is still).
    const float vel = (float)C.lqVel;
    const float velC = std::clamp(vel, -kLqVelMax, kLqVelMax);
    const float bendN = std::tanh(velC / 5.0f) * lm;
    const float chromN = std::min(1.0f, std::fabs(velC) / kLqVelRef) * lm;
    const float chromaPx =
        (velC < 0 ? -1.0f : 1.0f) * chromN * kLqSplit * s;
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
        pts.push_back({top + r * (1.0f - std::cos(th)),
                       r * (1.0f - std::sin(th))});
    }
    for (int k = 1; k < N; k++) {
        const float y = yb[(size_t)k];
        if (y > top + r + 0.5f && y < bottom - r - 0.5f) {
            pts.push_back({y, 0.0f});
        }
    }
    for (int i = arc; i >= 0; i--) {
        const float th = kPi * 0.5f * (float)i / (float)arc;
        pts.push_back({bottom - r * (1.0f - std::cos(th)),
                       r * (1.0f - std::sin(th))});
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
        const float q =
            std::min(1.0f, std::fabs(xn - halfScreen) / halfScreen);
        return cy + (y - cy) * (1.0f - pinchK * q * q);
    };
    const float ua = r / W, ub = 1.0f - r / W;
    const int M = (pinchK > 0.004f && ub > ua)
                      ? std::clamp((int)(W / 40.0f), 2, 10)
                      : 0;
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
    for (int k = 1; k < M; k++) {  // bottom edge, left to right
        const float xn = xlBase + (ua + (ub - ua) * (float)k / M) * W;
        const float yy = squeeze(xn, bottom);
        sink->AddLine(D2D1::Point2F(xn + shiftAt(yy), yy));
    }
    for (size_t i = pts.size(); i-- > 0;) {
        const float yy = squeeze(xrBase - pts[i].inset, pts[i].y);
        sink->AddLine(D2D1::Point2F(
            xrBase + shiftAt(yy) - pts[i].inset, yy));
    }
    for (int k = M - 1; k >= 1; k--) {  // top edge, right to left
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

    ID2D1Bitmap* img = item.bitmap.Get();
    const bool split = img && std::fabs(d) < 2.6f &&
                       std::fabs(chromaPx) >= 0.6f && item.lqR && item.lqG &&
                       item.lqB;

    // The card.
    target->SetTransform(none);
    target->PushLayer(
        D2D1::LayerParameters(D2D1::InfiniteRect(), clip.Get(),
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
        ID2D1Bitmap* chans[3] = {item.lqR.Get(), item.lqG.Get(),
                                 item.lqB.Get()};
        for (int k = 0; k < N; k++) {
            const float y0 = yb[(size_t)k], y1 = yb[(size_t)k + 1];
            const float S0 = shiftAt(y0), S1 = shiftAt(y1);
            const float sh = (S1 - S0) / (y1 - y0);
            target->SetTransform(
                D2D1::Matrix3x2F(1.0f, 0.0f, sh, 1.0f, S0 - sh * y0, 0.0f) *
                rot);
            const float sy0 =
                std::clamp(bs.height * 0.5f + (y0 - cy) / f, 0.0f, bs.height);
            const float sy1 =
                std::clamp(bs.height * 0.5f + (y1 - cy) / f, 0.0f, bs.height);
            if (sy1 - sy0 < 0.01f) {
                continue;
            }
            const D2D1_RECT_F src{sx0, sy0, sx1, sy1};
            if (!split) {
                target->DrawBitmap(img,
                                   D2D1::RectF(xlBase, y0, xrBase, y1), 1.0f,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                   &src);
            } else {
                // The offset follows the arc's slope (steepest near the top
                // and bottom, where the edges bend most) and the lens factor,
                // so the fringe curves with the card and is 0 when still.
                const float vm = std::clamp(
                    ((y0 + y1) * 0.5f - curveTop) / C.lqH, 0.0f, 1.0f);
                const float o =
                    chromaPx * (0.30f + 0.70f * std::fabs(std::cos(kPi * vm))) *
                    lensK;
                const float offs[3] = {-o, 0.0f, o};
                for (int j = 0; j < 3; j++) {
                    target->DrawBitmap(
                        chans[j],
                        D2D1::RectF(xlBase + offs[j], y0, xrBase + offs[j], y1),
                        1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
                }
            }
        }
    }
    // The side cards are darker.
    {
        const float depth = std::clamp(std::fabs(d) - 1.0f, 0.0f, 4.0f);
        const float darkA = std::min(
            0.85f, (1.0f - pose.closeness) *
                           (0.35f * (1.0f - lm) + 0.50f * lm + 0.2f * slant) +
                       0.10f * deck * depth);
        if (darkA > 0.005f) {
            target->SetTransform(rot);
            brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, darkA));
            target->FillGeometry(poly.Get(), brush);
        }
    }
    target->SetTransform(none);
    target->PopLayer();

    // Video marker (follows the card's bend).
    if (CarShowVideoBadge(index) && pose.alpha > 0.02f) {
        target->SetTransform(rot);
        CarVideoMark(target, brush, pose.cx + shiftAt(cy), cy, W, H,
                     pose.alpha * (0.7f + 0.3f * pose.closeness));
        target->SetTransform(none);
    }

    // Favorite: a star in the top-right corner, following the card's bend.
    if (pose.alpha > 0.02f && CarIsFav(index)) {
        const float side = std::min(W, H);
        if (side >= 40.0f * s) {
            const float fr = std::clamp(side * 0.07f, 8.0f * s, 14.0f * s);
            const float inset = fr + std::max(8.0f * s, side * 0.03f);
            const float sx = xrBase - inset;
            const float sy = squeeze(sx, top + inset);
            target->SetTransform(rot);
            CarFavStar(target, brush, sx + shiftAt(sy), sy, fr, pose.alpha);
            target->SetTransform(none);
        }
    }

    // The thin frame of the middle card.
    if (pose.closeness > 0.05f) {
        // The border fades out while the row whips and returns as it settles.
        const float vf = std::min(1.0f, std::fabs(vel) / kLqBorderVel);
        const float borderK = 1.0f - lm * vf * vf * (3.0f - 2.0f * vf);
        const float k =
            pose.closeness * pose.closeness * pose.alpha * borderK;
        const float flatFrame = std::max(
            2.0f - 0.5f * slant, std::round(3 * s * (1.0f - 0.5f * slant)));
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
        const std::wstring& path = C.paths[index];
        const std::wstring name = CarName(index, true);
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
                                 px0 + std::min(tm.width, maxTextW) + 2 * padX,
                                 py1};
            brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.03f, 0.62f * la));
            target->FillRoundedRectangle({rc, ph / 2, ph / 2}, brush);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f * la));
            target->DrawTextLayout({px0 + padX, py1 - ph + padY}, nameL.Get(),
                                   brush);
        }
        PCWSTR dot = PathFindExtension(path.c_str());
        std::wstring ext = dot && *dot ? dot + 1 : L"";
        for (auto& ch : ext) {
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
            if (ext == L"PNG") {
                cr = 0.96f, cg = 0.42f, cb = 0.46f;
            } else if (ext == L"JPG" || ext == L"JPEG" || ext == L"JFIF") {
                cr = 0.40f, cg = 0.70f, cb = 0.98f;
            } else if (ext == L"WEBP") {
                cr = 0.45f, cg = 0.88f, cb = 0.58f;
            }
            const float bpx = std::round(6 * s), bpy = std::round(2 * s);
            const float bh = tm.height + 2 * bpy;
            const float by = top + mg;
            const float bx = xlBase + shiftAt(by + bh * 0.5f) + mg;
            const D2D1_RECT_F rc{bx, by, bx + tm.width + 2 * bpx, by + bh};
            brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.03f, 0.55f * la));
            target->FillRoundedRectangle(
                {rc, std::round(4 * s), std::round(4 * s)}, brush);
            brush->SetColor(D2D1::ColorF(cr, cg, cb, la));
            target->DrawTextLayout({bx + bpx, by + bpy}, extL.Get(), brush);
        }
        target->SetTransform(none);
    }
}

// One Orbit card: upright, with a contact shadow on the front card and the
// picture counter-panned inside it by its place (the "lens" feel).
void OrbDrawCard(ID2D1DCRenderTarget* target,
                 ID2D1SolidColorBrush* brush,
                 ID2D1Layer* layer,
                 CarouselItem& item,
                 const CardPose& pose,
                 float d,
                 float radius) {
    CarouselState& C = g_car;
    const float om = (float)C.orMix;
    const float s = C.scale;
    const D2D1_RECT_F rect{pose.cx - pose.w / 2, pose.cy - pose.h / 2,
                           pose.cx + pose.w / 2, pose.cy + pose.h / 2};

    // Tight drop shadow along the left / right edges of the front card.
    const float front = 1.0f - std::clamp(std::fabs(d) / 0.5f, 0.0f, 1.0f);
    const float shadowA = 0.36f * AnimeSS(0.0f, 1.0f, front) * pose.alpha * om;
    if (shadowA > 0.005f) {
        const float spread = std::round(16 * s);
        const D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, D2D1::ColorF(0, 0, 0, shadowA)},
            {1.0f, D2D1::ColorF(0, 0, 0, 0.0f)}};
        ComPtr<ID2D1GradientStopCollection> coll;
        if (SUCCEEDED(target->CreateGradientStopCollection(
                stops, 2, coll.GetAddressOf()))) {
            ComPtr<ID2D1LinearGradientBrush> gl, gr;
            target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(rect.left, 0),
                    D2D1::Point2F(rect.left - spread, 0)),
                coll.Get(), gl.GetAddressOf());
            target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(rect.right, 0),
                    D2D1::Point2F(rect.right + spread, 0)),
                coll.Get(), gr.GetAddressOf());
            if (gl) {
                target->FillRectangle(
                    {rect.left - spread, rect.top, rect.left, rect.bottom},
                    gl.Get());
            }
            if (gr) {
                target->FillRectangle(
                    {rect.right, rect.top, rect.right + spread, rect.bottom},
                    gr.Get());
            }
        }
    }

    // The card: square (the corners of the other styles fade out), opacity
    // through the layer.
    const float r = radius * (1.0f - om);
    ComPtr<ID2D1RoundedRectangleGeometry> clip;
    if (r > 0.5f) {
        C.d2d->CreateRoundedRectangleGeometry({rect, r, r},
                                              clip.GetAddressOf());
    }
    target->PushLayer(
        D2D1::LayerParameters(D2D1::InfiniteRect(), clip.Get(),
                              D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                              D2D1::IdentityMatrix(), pose.alpha),
        layer);
    brush->SetColor(D2D1::ColorF(0.1f, 0.1f, 0.12f, 1));
    target->FillRectangle(rect, brush);
    if (item.bitmap) {
        const D2D1_SIZE_F bs = item.bitmap->GetSize();
        const float aspect = pose.w / pose.h;
        float srcW, srcH;
        if (bs.width / bs.height > aspect) {
            srcH = bs.height;
            srcW = srcH * aspect;
        } else {
            srcW = bs.width;
            srcH = srcW / aspect;
        }
        // Crop centre follows d: the picture lags behind the card's motion.
        const float cropCx =
            0.5f + std::clamp(d, -1.5f, 1.5f) * kOrbParallax * om;
        const float cx = std::clamp(bs.width * cropCx, srcW / 2,
                                    std::max(srcW / 2, bs.width - srcW / 2));
        const D2D1_RECT_F src{cx - srcW / 2, (bs.height - srcH) / 2,
                              cx + srcW / 2, (bs.height + srcH) / 2};
        target->DrawBitmap(item.bitmap.Get(), rect, 1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
    }
    // Depth dimming: brightness = lerp(0.76, 1, tDepth).
    const float dim = (0.24f * (1.0f - pose.closeness) +
                       0.21f * AnimeSS(1.0f, 2.0f, std::fabs(d))) * om;
    if (dim > 0.004f) {
        brush->SetColor(D2D1::ColorF(0, 0, 0, dim));
        target->FillRectangle(rect, brush);
    }
    target->PopLayer();
}

void CarDraw(float opacity) {
    CarouselState& C = g_car;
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
    if (C.rad) {
        CarDrawRad(opacity);
        return;
    }
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<ID2D1Layer> layer;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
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
                D2D1::RadialGradientBrushProperties(
                    mid, D2D1::Point2F(0, 0), rx, ry),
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
              [](const auto& a, const auto& b) { return a.first > b.first; });

    // Liquid: the whole row fades out toward the left / right edges (the fade
    // grows with the style, so changing style stays smooth).
    ComPtr<ID2D1Layer> edgeLayer;
    ComPtr<ID2D1GradientStopCollection> edgeStops;
    ComPtr<ID2D1LinearGradientBrush> edgeBrush;
    bool edgeFade = false;
    if (C.lqMix > 0.01) {
        const float ea = 1.0f - (float)C.lqMix;
        const D2D1_GRADIENT_STOP stops[6] = {
            {0.0f, D2D1::ColorF(0, 0, 0, ea)},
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
            SUCCEEDED(target->CreateLayer(nullptr,
                                          edgeLayer.GetAddressOf()))) {
            target->PushLayer(
                D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                      D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                      D2D1::IdentityMatrix(), 1.0f,
                                      edgeBrush.Get()),
                edgeLayer.Get());
            edgeFade = true;
        }
    }
    for (const auto& entry : order) {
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
        CarouselItem& item = C.items[CarIndex(v)];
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
        const D2D1::Matrix3x2F straight = D2D1::Matrix3x2F::Rotation(
            pose.angle, D2D1::Point2F(pose.cx, pose.cy));
        const D2D1_MATRIX_3X2_F turn = lean * straight;

        // A soft shadow under the card (fan and deck).
        const float shadowK = std::max({m, deck, flow});
        if (shadowK > 0.01f) {
            target->SetTransform(turn);
            for (int i = 3; i >= 1; i--) {
                const float grow = i * 4 * s;
                brush->SetColor(
                    D2D1::ColorF(0, 0, 0, 0.10f * shadowK * pose.alpha));
                target->FillRoundedRectangle(
                    {{rect.left - grow, rect.top - grow + 6 * s,
                      rect.right + grow, rect.bottom + grow + 6 * s},
                     radius + grow,
                     radius + grow},
                    brush.Get());
            }
            target->SetTransform(none);
        }

        // Coverflow (or on its way): the card turned in perspective, with its
        // reflection.
        const bool persp = C.cfMix > 0.002 || std::fabs(pose.yaw) > 0.002f;
        const bool orbitDraw = C.orMix > 0.002 && C.orMix >= C.cfMix &&
                               C.orMix >= C.lqMix;
        if (orbitDraw) {
            OrbDrawCard(target, brush.Get(), layer.Get(), item, pose,
                        (float)(v - C.scroll), radius);
        } else if (persp) {
            CarCoverCard(target, brush.Get(), layer.Get(), item, pose,
                         lean * straight, radius,
                         std::max(2.0f - 0.5f * slant,
                                  std::round(3 * s * (1.0f - 0.5f * slant))),
                         std::max(m, (float)C.cfMix), slant,
                         (float)std::fabs(v - C.scroll));
        } else if (C.lqMix > 0.002) {
            // Liquid (or on its way): bends and splits with the scroll's speed.
            LqDrawCard(target, brush.Get(), layer.Get(), item, CarIndex(v),
                       pose, (float)(v - C.scroll), radius, slant, deck,
                       std::max({m, deck, flow}));
        } else {
        // The card, cut to its rounded (and turned) shape.
        ComPtr<ID2D1RoundedRectangleGeometry> clip;
        ComPtr<ID2D1TransformedGeometry> clipTurned;
        if (FAILED(C.d2d->CreateRoundedRectangleGeometry(
                rounded, clip.GetAddressOf())) ||
            FAILED(C.d2d->CreateTransformedGeometry(
                clip.Get(), &turn, clipTurned.GetAddressOf()))) {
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
            const float scale = std::max(reachW / size.width,
                                         pose.h / size.height);
            const float w = size.width * scale;
            const float h = size.height * scale;
            target->SetTransform(straight);
            target->DrawBitmap(item.bitmap.Get(),
                               {pose.cx - w / 2, pose.cy - h / 2,
                                pose.cx + w / 2, pose.cy + h / 2},
                               1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            target->SetTransform(turn);
        }
        // The ones at the sides are a bit darker (in the deck, the deeper in
        // the stack, the darker).
        if (pose.closeness < 1) {
            const float depth = std::clamp(
                (float)std::fabs(v - C.scroll) - 1.0f, 0.0f, 4.0f);
            brush->SetColor(D2D1::ColorF(
                0.01f * slant, 0.02f * slant, 0.06f * slant,
                std::min(0.85f, (1 - pose.closeness) *
                                        (0.35f + 0.2f * slant) +
                                    0.10f * deck * depth)));
            target->FillRectangle(rect, brush.Get());
        }
        if (deck > 0.01f) {
            // A glassy highlight along the top, and a fine light edge.
            const D2D1_GRADIENT_STOP gs[2] = {
                {0.0f, D2D1::ColorF(1, 1, 1, 0.13f * deck *
                                                 (0.6f + 0.4f * pose.closeness))},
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
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f * deck *
                                                      (1 - pose.closeness)));
            target->DrawRoundedRectangle({rect, radius, radius}, brush.Get(),
                                         1.0f);
        }
        // The middle one has a frame (white in the strip, icy blue in the
        // fan, with a soft glow).
        if (pose.closeness > 0.05f) {
            const float frame = std::max(
                2.0f - 0.5f * slant,
                std::round(3 * s * (1.0f - 0.5f * slant)));
            const D2D1_RECT_F inner{rect.left + frame / 2, rect.top + frame / 2,
                                    rect.right - frame / 2,
                                    rect.bottom - frame / 2};
            const float gk = std::max({m, deck, flow});
            const float cr = 1 + (0.55f - 1) * gk;
            const float cg = 1 + (0.85f - 1) * gk;
            if (gk > 0.01f) {
                brush->SetColor(D2D1::ColorF(cr, cg, 1,
                                             0.22f * gk * pose.closeness));
                target->DrawRoundedRectangle({inner, radius, radius},
                                             brush.Get(), frame * 3.5f);
            }
            brush->SetColor(D2D1::ColorF(cr, cg, 1,
                                         pose.closeness * pose.closeness));
            target->DrawRoundedRectangle({inner, radius, radius}, brush.Get(),
                                         frame);
        }
        target->SetTransform(none);
        target->PopLayer();
        }  // (the flat card)
        // Favorite: a small gold star in the corner of the card.
        if (C.lqMix <= 0.002 && std::fabs(pose.yaw) < 0.05f &&
            pose.alpha > 0.02f && CarIsFav(CarIndex(v))) {
            target->SetTransform(straight);
            CarFavMark(target, brush.Get(), pose.cx, pose.cy, pose.w, pose.h,
                       pose.alpha, pose.skew);
            target->SetTransform(none);
        }
        // Wallpaper Engine mode: the wallpaper's type, top-right.
        if (C.we && C.lqMix <= 0.002 && std::fabs(pose.yaw) < 0.05f &&
            pose.alpha > 0.02f) {
            target->SetTransform(straight);
            CarTypeMark(target, brush.Get(), CarIndex(v), pose.cx, pose.cy,
                        pose.w, pose.h,
                        pose.alpha * (0.6f + 0.4f * pose.closeness),
                        pose.skew);
            target->SetTransform(none);
        }
        // Cards style: the file info sits on the card that is in the middle.
        if (cardsK > 0.01f && pose.closeness > 0.5f) {
            const float c = (pose.closeness - 0.5f) * 2.0f;
            CarChip(target, brush.Get(), rect, CarIndex(v),
                    cardsK * pose.alpha * c * c);
        }
        // Video: a play badge in the middle of the card.
        if ((persp || C.lqMix <= 0.002) && pose.alpha > 0.02f &&
            CarShowVideoBadge(CarIndex(v))) {
            target->SetTransform(
                D2D1::Matrix3x2F::Scale(std::max(0.25f, std::cos(pose.yaw)),
                                        1.0f,
                                        D2D1::Point2F(pose.cx, pose.cy)) *
                straight);
            CarVideoMark(target, brush.Get(), pose.cx, pose.cy, pose.w, pose.h,
                         pose.alpha * (0.7f + 0.3f * pose.closeness));
            target->SetTransform(none);
        }
    }

    if (edgeFade) {
        target->PopLayer();
    }
    // The name and the place in the row, and the keys.
    const int index = CarIndex(C.target);
    const std::wstring name = CarName(index, false);
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(CarCount());
    const std::wstring hint =
        std::wstring(L"\u2190 \u2192 browse     Enter set     T transition: ") +
        kTransitionNames[CarTransition()] +
        (UsesSubject(CarTransition())
             ? L"     U subject     Del forget"
             : L"") +
        L"     S style: " + kPickerStyleNames[g_cfg.pickerStyle] +
        L"     W mode: " + CarModeName() +
        L"     V favorite     Q favorites only     H full-screen styles     F folder     Tab folders     Esc close";
    const float stripY = C.centerY + C.bigH / 2 + std::round(14 * s);
    float y = stripY + (C.fanLabelY - stripY) * m;
    y += (C.dkLabelY - y) * (float)C.dkMix;  // Deck: just under the stack
    y += (C.cvLabelY - y) * (float)C.cfMix;  // Coverflow: under the reflection
    y += (C.lqLabelY - y) * (float)C.lqMix;
    y += (C.orLabelY - y) * (float)C.orMix;  // Liquid: under the big card
    y = CarPill(target, brush.Get(), label, C.labelFormat.Get(), y,
                std::round(16 * s), std::round(6 * s), 0.6f, 0.95f,
                C.size.cx * 0.55f) +
        std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.8f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// While the picker had the focus, Wallpaper Engine may have paused itself
// ("other application focused"). When the picker goes, Windows can leave NO
// window focused, and WE never sees a change back to the desktop.
// 0 = no window has the focus, 1 = desktop / taskbar, 2 = a real window.
static int DesktopFocusState(std::wstring* clsOut = nullptr) {
    HWND fg = GetForegroundWindow();
    if (!fg) {
        return 0;
    }
    wchar_t cls[80] = {};
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    if (clsOut) {
        *clsOut = cls;
    }
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Shell_TrayWnd") ||
        !wcscmp(cls, L"Shell_SecondaryTrayWnd")) {
        return 1;
    }
    if (VwIsShellWindow(fg)) {  // start menu, tray overflow, the picker's own leftovers...
        return 1;
    }
    HWND root = GetAncestor(fg, GA_ROOT);
    if (!root) {
        root = fg;
    }
    DWORD cloaked = 0;
    if (!IsWindowVisible(root) ||
        (SUCCEEDED(DwmGetWindowAttribute(root, DWMWA_CLOAKED, &cloaked,
                                         sizeof(cloaked))) &&
         cloaked)) {
        return 0;  // a ghost: nothing really has the focus
    }
    return 2;  // any visible window, this mod's own dialogs included
}

static void FocusDesktop() {
    HWND shell = GetShellWindow();
    if (!shell) {
        return;
    }
    INPUT input{};
    SendInput(1, &input, sizeof(INPUT));  // lets SetForegroundWindow succeed
    SetForegroundWindow(shell);
}

struct WePlayJob {
    std::wstring exe;
    int monitor;
};

DWORD WINAPI WePlayThread(LPVOID parameter) {
    std::unique_ptr<WePlayJob> job((WePlayJob*)parameter);
    auto nap = [](DWORD ms) {  // false = the mod is stopping
        return WaitForSingleObject(g_stop, ms) != WAIT_OBJECT_0;
    };
    // A transition still running (picker closed before it): wait for it.
    for (int i = 0; i < 100 && g_busy > 0 && !g_unloading; i++) {
        if (!nap(100)) break;
    }
    if (nap(250)) {  // let the picker window really disappear first
        const double t0 = NowSeconds();
        int sent = 0, lastState = -1;
        std::wstring lastCls;
        // Watch for 4 s: komorebi / Windows may move the focus a bit later.
        while (!g_unloading && NowSeconds() - t0 < 4.0) {
            std::wstring cls;
            int state = DesktopFocusState(&cls);
            if (state == 0 && !g_dialogPending) {
                FocusDesktop();  // a real focus change for WE and komorebi
                if (!nap(120)) break;
                state = DesktopFocusState(&cls);
            }
            if (state != lastState || cls != lastCls) {
                Wh_Log(L"After picker (%.2f s): focus state %d (%s)",
                       NowSeconds() - t0, state, cls.c_str());
                lastState = state;
                lastCls = cls;
            }
            // Only when no real app has the focus (so your pause rule stays).
            if (state == 1 && sent < 4 && !VwIsActive() && WeProcessRunning()) {
                WeLaunch(job->exe, L"play", nullptr, job->monitor);
                sent++;
                if (!nap(600)) break;  // give WE time to react
                continue;
            }
            if (!nap(150)) break;
        }
    }
    g_threads--;
    return 0;
}

void WePlayAfterPicker(int monitor) {
    if (g_unloading) {
        return;
    }
    g_threads++;
    auto* job = new WePlayJob{g_cfg.weExe, monitor};
    HANDLE thread = CreateThread(nullptr, 0, WePlayThread, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        delete job;
    }
}

// Moving, fading in: drawn at each tick of the timer until it settles.
void CarTick() {
    CarouselState& C = g_car;
    if (!C.hwnd) {
        return;
    }
    const double now = NowSeconds();
    const double dt = std::min(0.05, now - C.lastTick);
    C.lastTick = now;
    const double diff = C.target - C.scroll;
    bool moving = std::fabs(diff) > 0.002;
    if (C.orTarget > 0.5 && C.lqMix <= 0.01) {
        // Orbit: critically damped spring (no overshoot), then a hard snap.
        SpringStep(C.scroll, C.orVel, (double)C.target, 10.0, dt);
        if (std::fabs((double)C.target - C.scroll) < 0.0005 &&
            std::fabs(C.orVel) < 0.01) {
            C.scroll = C.target;
            C.orVel = 0;
            moving = false;
        } else {
            moving = true;
        }
    } else if (C.lqTarget > 0.5 || C.lqMix > 0.01) {
        // Liquid: an elastic spring (a little under-damped, so it settles with
        // a small overshoot). Its speed bends the cards and splits the colours.
        const double omega = 13.0, zeta = 0.72;
        const int steps = 4;
        const double h = dt / steps;
        for (int k = 0; k < steps; k++) {
            const double accel =
                omega * omega * ((double)C.target - C.scroll) -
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
    // Changing to / from Orbit: the layout and the slanted window glide.
    const double orDiff = C.orTarget - C.orMix;
    const bool orbiting = std::fabs(orDiff) > 0.002;
    if (orbiting) {
        C.orMix += orDiff * (1 - std::exp(-dt * 8));
    } else {
        C.orMix = C.orTarget;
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
                const int hit =
                    HexAt((float)C.mouseLast.x, (float)C.mouseLast.y);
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
        for (int i = 0; i < (int)C.hexAmt.size() &&
                        i < (int)C.hexShow.size(); i++) {
            const float goal = i == C.target ? 1.0f : 0.0f;
            float& a = C.hexAmt[i];
            if (std::fabs(goal - a) > 0.004f) {
                a += (goal - a) * k;
                hexBusy = true;
            } else {
                a = goal;
            }
            float& sh = C.hexShow[i];
            if (C.items[i].hexBmp) {
                // Ripple out from the middle: farther columns pop in later.
                const float delay = std::min(
                    0.8f, (float)(std::fabs(i / perCol - C.hexScroll) * 0.05) +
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
        const double omega = 11.0;  // higher = snappier
        const int steps = 3;
        const double h = dt / steps;
        for (int k = 0; k < steps; k++) {
            const double accel =
                omega * omega * ((double)C.target - C.spScroll) -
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
        for (int i = 0; i < (int)C.fishShow.size() &&
                        i < (int)C.items.size(); i++) {
            float& sh = C.fishShow[i];
            if (C.items[i].fishBmp) {
                const float delay = std::min(
                    0.8f, (float)(std::fabs(i / perRow - C.fishScroll) * 0.06) +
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
    // The radial fan, live previews: keeps the playing wedges up to date.
    bool radLiveFrame = false;
    bool radLiveOn = false;
    if (C.rad) {
        radLiveFrame = RlTick(now);
        radLiveOn = RlActive();
    } else {
        RlReleaseAll();
    }
    // The radial fan: a spring that keeps its speed when steps are chained.
    if (C.rad) {
        C.radScroll = std::clamp(C.radScroll, (double)C.target - 12.0,
                                 (double)C.target + 12.0);
        SpringStep(C.radScroll, C.radVel, (double)C.target, 18.0, dt);
        if (SpringSettled(C.radScroll, C.radVel, (double)C.target)) {
            C.radScroll = C.target;
            C.radVel = 0;
        } else {
            hexBusy = true;
        }
        const double step = std::min(dt, 1.0 / 30);  // a stall never skips
        if (C.radClosing) {
            // Images: ready once the new picture covers the desktop.
            // Wallpaper Engine / video: when the apply is done, as before.
            const bool applied = (g_radCoverUp || g_busy == 0) &&
                                 !g_applyPending && g_whInstantId.empty();
            C.radReadyFor = applied ? C.radReadyFor + step : 0;
            C.radWaited += dt;
            const bool go =
                C.radReadyFor >= kRadSettle ||
                C.radWaited >= (g_whInstantId.empty() ? 6.0 : 12.0);
            double next = C.radCloseT + step;
            if (!go && C.radCloseT <= kRadLead) {
                next = std::min(next, kRadLead);  // wait for the wallpaper
            }
            C.radCloseT = next;
            if (next >= kRadLead + kRadSweep) {
                DestroyWindow(C.hwnd);  // (its WM_DESTROY settles focus / WE)
                return;
            }
            hexBusy = true;
        } else if (C.radOpenT < kRadOpenEnd) {
            bool loaded = true;
            for (int k = -5; k <= 5; k++) {
                loaded = loaded && C.items[CarIndex(C.target + k)].state == 2;
            }
            loaded = loaded && RlCenterReady();
            const double beat = kRadLine + kRadHold;
            double next = C.radOpenT + step;
            if (!loaded && next > beat && C.radOpenT <= beat &&
                C.radLoadWait < 0.4) {
                next = beat;  // hold the line until the pictures are in
                C.radLoadWait += dt;
            }
            C.radOpenT = next;
            hexBusy = true;
        }
    }
    const double p = std::clamp((now - C.openStart) / C.openLen, 0.0, 1.0);
    // Live radial fan: with nothing moving, a frame is only drawn when a
    // preview made a new picture (or something asked for a redraw).
    const bool radQuiet = C.rad && radLiveOn && !radLiveFrame &&
                          !g_rl.dirty && !moving && !hexBusy && !switching &&
                          !mixing && p >= 1;
    if (!radQuiet) {
        g_rl.dirty = false;
        CarDraw((float)(1 - std::pow(1 - p, 3)) * fadeOut);
    }
    if (!moving && !mixing && !slanting && !leaning && !covering &&
        !decking && !flowing && !liquidMix && !orbiting && !hexBusy &&
        !C.ambBusy &&
        !switching && p >= 1 && !radLiveOn) {
        KillTimer(C.hwnd, 1);
        C.timer = false;
    }
}

void CarKick() {
    CarouselState& C = g_car;
    g_rl.dirty = true;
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
    CarouselState& C = g_car;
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
        C.spScroll = std::clamp(C.spScroll, (double)target - 12.0,
                                (double)target + 12.0);
        CarRequest();
        CarKick();
        return;
    }
    if (C.fish) {
        C.fishMouse = false;  // the keyboard takes the focus back
        FishSelect(C.target + delta, true);
        return;
    }
    if (C.rad) {
        C.target += delta;  // endless: never clamped, never wrapped
        C.scroll = C.target;
        CarRequest();
        CarKick();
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
        C.tunScroll = std::clamp(C.tunScroll, (double)tt - 12.0,
                                 (double)tt + 12.0);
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
    if (C.lqTarget > 0.5 || C.orTarget > 0.5) {
        C.scroll = std::clamp(C.scroll, (double)target - 12.0,
                              (double)target + 12.0);
    }
    CarRequest();
    CarKick();
}

// The middle picture comes in as the wallpaper. With the ink transition it
// uses the subject remembered for it, or asks for one (`chooseSubject`: asks
// even if there is one).
// Radial: apply at once with "None", keep the fan up and sweep it away.
void RadStartClose() {
    CarouselState& C = g_car;
    const int i = CarIndex(C.target);
    const std::wstring path = C.paths[i];
    const std::wstring weJson = (C.we || C.mixed) && i < (int)C.jsons.size()
                                    ? C.jsons[i]
                                    : std::wstring();
    C.radClosing = true;
    C.radOpenT = kRadOpenEnd;
    C.radCloseT = C.radReadyFor = C.radWaited = 0;
    g_weSwitchPending = g_whSwitchPending = g_whSwapWanted = false;
    g_whInstantId.clear();
    g_radCoverUp = false;
    SetWindowLongPtr(C.hwnd, GWL_EXSTYLE,
                     GetWindowLongPtr(C.hwnd, GWL_EXSTYLE) |
                         WS_EX_TRANSPARENT);
    // Live wallpapers screenshot the desktop: keep the fan out of it.
    if (!weJson.empty() || VwIsVideoFile(path)) {
        SetWindowDisplayAffinity(C.hwnd, WDA_EXCLUDEFROMCAPTURE);
    }
    if (C.wh && i < (int)C.whItems.size()) {
        const WhItem item = C.whItems[i];
        const std::wstring local = WhLocalPath(item);
        if (WhFileOk(local)) {
            g_lastWhId = item.id;
            UserSetString(L"lastWh", item.id.c_str());
            g_instantApply = true;
            RequestWallpaper(local);
        } else {
            g_whInstantId = item.id;
            WhStartApply(item, L"");
        }
    } else {
        g_instantApply = true;
        RequestWallpaper(path, L"", weJson);
    }
    CarKick();
}

void CarApply(bool chooseSubject = false) {
    if (g_car.rad && !chooseSubject) {
        if (g_car.switchTo < 0 &&
            g_car.radOpenT >= kRadLine + kRadHold + kRadBurst * 0.7) {
            RadStartClose();
        }
        return;
    }
    const int applyIndex = CarIndex(g_car.target);
    const std::wstring path = g_car.paths[applyIndex];
    const std::wstring weJson =
        (g_car.we || g_car.mixed) && applyIndex < (int)g_car.jsons.size()
            ? g_car.jsons[applyIndex]
            : std::wstring();
    if (g_car.wh && applyIndex < (int)g_car.whItems.size()) {
        const WhItem whItem = g_car.whItems[applyIndex];
        const std::wstring whLocal = WhLocalPath(whItem);
        const bool whSubject = UsesSubject(CarTransition());
        if (whSubject && chooseSubject) {
            g_dialogPending = true;
        }
        ClosePanel();
        if (whSubject && chooseSubject) {
            g_pendingWallpaper = whLocal;
            g_pendingWhItem = whItem;
            g_pendingWhActive = true;
            PostMessage(g_hwnd, WM_APP_PICKSUBJECT, 0, 0);
            return;
        }
        WhStartApply(whItem,
                     whSubject ? InkSubjectFor(whLocal) : std::wstring());
        return;
    }
    std::wstring subject;
    if (UsesSubject(CarTransition())) {
        // Enter never asks: it uses the remembered subject, or ink drops.
        // The dialog only opens when you press U.
        if (!chooseSubject) {
            subject = InkSubjectFor(path);
        }
        if (chooseSubject) {
            // (The file dialog takes the focus: the picker closes first.)
            g_dialogPending = true;
            ClosePanel();
            g_pendingWallpaper = path;
            g_pendingWeJson = weJson;
            PostMessage(g_hwnd, WM_APP_PICKSUBJECT, 0, 0);
            return;
        }
    }
    ClosePanel();
    RequestWallpaper(path, subject, weJson);
}

// The last non-hexagon style, so H / S can come back to it from the grid
// (main thread only).
int g_bandStyle = 0;
int g_fullStyle = (int)PickerStyle::Hex;

// Applies a picker style (0 strip, 1 fan, 2 slant, 3 cards, 4 hex).
void CarSetStyle(int style) {
    CarouselState& C = g_car;
    g_cfg.pickerStyle = style;
    UserSetInt(L"pickedStyle", style);
    C.mixTarget = style == (int)PickerStyle::Fan ? 1.0 : 0.0;
    C.slantTarget = style == (int)PickerStyle::Slant ||
                            style == (int)PickerStyle::Cards
                        ? 1.0
                        : 0.0;
    C.leanTarget = style == (int)PickerStyle::Slant ? 1.0 : 0.0;
    C.cfTarget = style == (int)PickerStyle::Coverflow ? 1.0 : 0.0;
    C.dkTarget = style == (int)PickerStyle::Deck ? 1.0 : 0.0;
    C.flTarget = style == (int)PickerStyle::Flow ? 1.0 : 0.0;
    C.lqTarget = style == (int)PickerStyle::Liquid ? 1.0 : 0.0;
    C.orTarget = style == (int)PickerStyle::Orbit ? 1.0 : 0.0;
    C.orVel = 0;
    if (style == (int)PickerStyle::Liquid) {
        CarRequest();  // (the pictures already read get their colour copies)
    }
    CarSwitchMode(style == (int)PickerStyle::Hex       ? 1
                  : style == (int)PickerStyle::Spiral  ? 2
                  : style == (int)PickerStyle::Fisheye ? 3
                  : style == (int)PickerStyle::Tunnel  ? 4
                  : style == (int)PickerStyle::Radial  ? 5
                                                       : 0);
    CarKick();
}

// ---- Wallhaven inside the open picker: batches and downloaded pictures ----

// Puts a Wallhaven list (an online batch or the downloaded pictures) into the
// open picker without closing it.
void CarInstallWh(std::vector<WhItem> items, bool gallery, int start) {
    CarouselState& C = g_car;
    if (!C.hwnd || items.empty()) {
        return;
    }
    std::vector<std::wstring> paths, names;
    for (const auto& it : items) {
        paths.push_back(it.thumb);
        names.push_back(it.title);
    }
    C.generation = ++g_carouselGeneration;
    C.we = false;
    C.wh = true;
    C.mixed = false;
    C.whGallery = gallery;
    C.whItems = std::move(items);
    C.paths = std::move(paths);
    C.names = std::move(names);
    C.jsons.clear();
    C.items.assign(C.paths.size(), CarouselItem{});
    C.infoIndex = -1;
    for (auto& e : C.ambCache) {
        e.bmp.Reset();
        e.index = -1;
    }
    C.ambFrom = C.ambTo = -1;
    C.ambDrawnTo = -2;
    C.ambAlpha = -1;
    C.wrap = CarCount() >= 9;
    C.target = std::clamp(start, 0, CarCount() - 1);
    C.scroll = C.target;
    C.lqVel = 0;

    HexSetup();
    C.hexClock = 0;
    C.hexDrag = C.hexDragMoved = false;
    HexReveal(true);
    if (C.spiral) {
        SpiralSetup();
        C.spScroll = C.target;
        C.spVel = 0;
        C.spClock = 0;
    }
    if (C.fish) {
        FishSetup();
        const double row = std::clamp(C.target / C.fishCols, 0, C.fishRows - 1);
        C.fishScroll = C.fishScrollTarget = row;
        C.fishVel = 0;
        C.fishClock = 0;
        C.fishFc = C.target % C.fishCols;
        C.fishFr = C.target / C.fishCols;
        C.fishFcV = C.fishFrV = 0;
        C.fishDrag = C.fishDragMoved = false;
    }
    if (C.tun) {
        TunnelSetup();
        C.tunScroll = C.target;
        C.tunVel = 0;
        C.tunClock = 0;
    }
    C.openStart = NowSeconds();  // a short fade-in
    C.openLen = 0.18;
    CarRequest();
    CarKick();
}

// A new online batch arrived: show it in the open picker.
void CarWhRefresh() {
    std::vector<WhItem> list;
    if (WhSnapshot(&list) && !list.empty()) {
        CarInstallWh(std::move(list), false, 0);
    }
}

// The pictures already downloaded, newest first.
std::vector<WhItem> WhListDownloaded() {
    struct Entry {
        std::wstring path, name, ext;
        ULONGLONG t;
    };
    std::vector<Entry> files;
    const std::wstring base = WhDownloadFolder() + L"\\";
    WIN32_FIND_DATA data;
    HANDLE find = FindFirstFileEx((base + L"*").c_str(), FindExInfoBasic, &data,
                                  FindExSearchNameMatch, nullptr,
                                  FIND_FIRST_EX_LARGE_FETCH);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                continue;
            }
            PCWSTR ext = PathFindExtension(data.cFileName);
            bool ok = false;
            for (PCWSTR type : kWallpaperTypes) {
                if (_wcsicmp(ext, type) == 0) {
                    ok = true;
                    break;
                }
            }
            if (!ok) {
                continue;
            }
            std::wstring name = data.cFileName;
            name.resize((size_t)(ext - data.cFileName));
            files.push_back({base + data.cFileName, name, ext,
                             WhFt(data.ftLastWriteTime)});
        } while (files.size() < kWallpaperMax && FindNextFile(find, &data));
        FindClose(find);
    }
    std::sort(files.begin(), files.end(),
              [](const Entry& a, const Entry& b) { return a.t > b.t; });
    std::vector<WhItem> out;
    for (const Entry& e : files) {
        WhItem it;
        it.local = e.path;
        it.thumb = e.path;
        it.ext = e.ext;
        it.id = e.name.rfind(L"wallhaven-", 0) == 0 ? e.name.substr(10) : e.name;
        it.title = it.id;
        out.push_back(std::move(it));
    }
    return out;
}

// R / B: next / previous batch. The picker stays open; the new batch replaces
// the list when it is ready (instantly if it is cached).
void WhBatchGo(int dir) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.wh || C.whGallery || !WhAvailable()) {
        return;
    }
    if (g_whScanning) {
        Wh_Log(L"Wallhaven: still loading a batch");
        return;
    }
    const int pages = std::max(1, g_cfg.wh.pages);
    const int cur = g_whPage, last = g_whLast;
    int target;
    if (dir > 0) {
        target = cur + pages;
        if (target > last) {
            target = 1;
        }
    } else {
        target = cur - pages;
        if (target < 1) {
            target = ((last - 1) / pages) * pages + 1;
        }
    }
    if (target == cur) {
        g_whNote = L"only one batch";
        CarKick();
        return;
    }
    g_whNote.clear();
    g_whSwapWanted = true;
    g_whNavSerial = g_whSerial;
    WhStartScan(target);
    CarKick();
}

// G: downloaded pictures <-> the online batch.
void WhToggleGallery() {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.wh || C.switchTo >= 0) {
        return;
    }
    if (!C.whGallery) {
        std::vector<WhItem> list = WhListDownloaded();
        if (list.empty()) {
            g_whNote = L"nothing downloaded yet";
            Wh_Log(L"Wallhaven: no pictures in %s", WhDownloadFolder().c_str());
            CarKick();
            return;
        }
        const std::wstring cur = CurrentWallpaperPath(C.monitor);
        int start = 0;
        for (size_t i = 0; i < list.size(); i++) {
            if (_wcsicmp(list[i].local.c_str(), cur.c_str()) == 0) {
                start = (int)i;
                break;
            }
        }
        g_whNote.clear();
        CarInstallWh(std::move(list), true, start);
    } else {
        std::vector<WhItem> list;
        if (!WhSnapshot(&list) || list.empty()) {
            g_whNote = L"no online batch loaded";
            CarKick();
            return;
        }
        const int start = std::max(0, WhCurrentIndex(list, C.monitor));
        g_whNote.clear();
        CarInstallWh(std::move(list), false, start);
    }
}

// ---- Colour filter: the picker's side (main thread only) ----
int g_colorFilter = -1;   // a CfColor, -1 = none
std::wstring g_cfKeep;    // picture to stay on across a reload

// Keeps the pictures that have the colour, best match first. The four lists
// stay lined up (empty ones stay empty). False (nothing changed) if none has.
bool CfFilterLists(std::vector<std::wstring>* paths,
                   std::vector<std::wstring>* names,
                   std::vector<std::wstring>* jsons,
                   std::vector<std::wstring>* types) {
    std::vector<std::pair<float, size_t>> hits;
    for (size_t i = 0; i < paths->size(); i++) {
        CfPalette palette;
        if (!ColorIndexGet((*paths)[i], &palette)) {
            continue;
        }
        const float score = CfMatchScore(palette, (CfColor)g_colorFilter);
        if (score >= 0) {
            hits.push_back({score, i});
        }
    }
    if (hits.empty()) {
        return false;
    }
    std::stable_sort(hits.begin(), hits.end(),
                     [](const auto& a, const auto& b) {
                         return a.first < b.first;
                     });
    const size_t n = paths->size();
    for (auto* list : {paths, names, jsons, types}) {
        if (list->size() != n) {
            continue;
        }
        std::vector<std::wstring> kept;
        for (const auto& hit : hits) {
            kept.push_back(std::move((*list)[hit.second]));
        }
        *list = std::move(kept);
    }
    return true;
}

// The current source's pictures after the type and search filters, before the
// colour filter (Images and Wallpaper Engine only).
std::vector<std::wstring> CarColorSource() {
    std::vector<std::wstring> out;
    if (!g_car.hwnd || g_car.wh || g_car.mixed) {
        return out;
    }
    if (g_car.we) {
        std::vector<WeItem> list;
        if (WeSnapshot(&list)) {
            WeApplyTypeFilter(&list);
            for (const auto& it : list) {
                if (SearchMatch(it.title + L" " + it.tags)) {
                    out.push_back(it.preview);
                }
            }
        }
        return out;
    }
    for (const auto& p : ListWallpapers(g_cfg.folder)) {
        std::wstring n = PathFindFileName(p.c_str());
        const size_t dot = n.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0) {
            n.resize(dot);
        }
        if (SearchMatch(n)) {
            out.push_back(p);
        }
    }
    return out;
}

// W: switch the picker between Images, Wallpaper Engine and Wallhaven in
// place. `only` >= 0 goes to that mode only (0 images, 1 WE, 2 Wallhaven).
void CarToggleMode(int only = -1) {
    CarouselState& C = g_car;
    if (!C.hwnd || C.switchTo >= 0) {
        return;
    }
    const int curMode = C.wh ? 2 : C.we ? 1 : 0;
    if (only < 0) {  // W pressed by the user: leave the search
        g_searchQuery.clear();
        g_searchNoMatch = false;
        C.searching = false;
    }
    const int step = GetKeyState(VK_SHIFT) < 0 ? 2 : 1;  // Shift+W = back
    int cand[2] = {(curMode + step) % 3, (curMode + 2 * step) % 3};
    if (only < 0 && (g_whSwitchPending || g_weSwitchPending)) {
        // W pressed again while a mode is still loading: stop waiting for it
        // and go on to the next mode.
        const int skipped = g_whSwitchPending ? 2 : 1;
        g_whSwitchPending = false;
        g_weSwitchPending = false;
        cand[0] = (skipped + step) % 3;
        cand[1] = (skipped + 2 * step) % 3;
        SetSwitchNote(skipped == 2
                          ? L"Wallhaven skipped (it keeps loading in the background)"
                          : L"Wallpaper Engine skipped (it keeps scanning in the background)");
    }
    const int candCount = only >= 0 ? 1 : 2;
    if (only >= 0) {
        cand[0] = only;
    }
    int want = -1;
    std::wstring why;  // why a mode was skipped (shown in the picker)
    std::vector<std::wstring> paths, names, jsons, types;
    std::vector<WhItem> whItems;
    for (int ci = 0; ci < candCount && want < 0; ci++) {
        const int m = cand[ci];
        if (only < 0 && m == curMode) {
            continue;
        }
        paths.clear();
        names.clear();
        jsons.clear();
        types.clear();
        whItems.clear();
        if (m == 1) {
            WeRefreshIfStale();
            std::vector<WeItem> list;
            if (!WeSnapshot(&list)) {
                Wh_Log(L"Wallpaper Engine list is still being scanned");
                g_weSwitchPending = true;  // switches when the scan is done
                WeStartScan();
                CarKick();  // shows "Scanning Wallpaper Engine..." at once
                return;
            }
            if (list.empty()) {
                Wh_Log(L"No Wallpaper Engine wallpapers found");
                why = L"No Wallpaper Engine wallpapers found";
                continue;
            }
            WeApplyTypeFilter(&list);
            for (const auto& it : list) {
                // The search looks at the title and at the tags.
                if (!SearchMatch(it.title + L" " + it.tags)) {
                    continue;
                }
                paths.push_back(it.preview);
                names.push_back(it.title);
                jsons.push_back(it.json);
                types.push_back(it.type);
            }
            if (paths.empty()) {
                g_searchNoMatch = true;
                why = L"No match";
                continue;
            }
            want = 1;
        } else if (m == 2) {
            if (!WhAvailable()) {
                Wh_Log(L"Wallhaven: set an API key in the settings to unlock this mode");
                why = L"Wallhaven needs an API key (see the mod settings)";
                continue;
            }
            if (!WhSnapshot(&whItems)) {
                Wh_Log(L"Wallhaven list is still loading");
                g_whSwitchPending = true;  // switches when the search is done
                if (!g_whScanning) {
                    WhStartScan(1);
                }
                CarKick();  // shows "Loading Wallhaven..." at once
                return;
            }
            if (whItems.empty()) {
                Wh_Log(L"No Wallhaven results (check the API key, the filters and the log)");
                why = g_whFailed ? WhErrorText()
                                 : std::wstring(L"Wallhaven found no pictures for these filters");
                if (only < 0 && !g_whScanning) {
                    WhStartScan(1);  // try again for the next press
                }
                continue;
            }
            for (const auto& it : whItems) {
                paths.push_back(it.thumb);
                names.push_back(it.title);
            }
            want = 2;
        } else {
            paths = ListWallpapers(g_cfg.folder);
            if (paths.empty()) {
                Wh_Log(L"No images in the folder");
                why = L"No images in the folder";
                continue;
            }
            if (!g_searchQuery.empty()) {
                std::vector<std::wstring> kept;
                for (const auto& p : paths) {
                    std::wstring n = PathFindFileName(p.c_str());
                    const size_t dot = n.find_last_of(L'.');
                    if (dot != std::wstring::npos && dot > 0) {
                        n.resize(dot);
                    }
                    if (SearchMatch(n)) {
                        kept.push_back(p);
                    }
                }
                if (kept.empty()) {
                    g_searchNoMatch = true;
                    why = L"No match";
                    continue;
                }
                paths = std::move(kept);
            }
            want = 0;
        }
    }
    if (want == 2) {
        g_colorFilter = -1;
    } else if (want >= 0 && g_colorFilter >= 0) {
        ColorIndexStart(paths);
        if (!CfFilterLists(&paths, &names, &jsons, &types)) {
            why = std::wstring(L"No ") + kCfCategories[g_colorFilter].name +
                  L" wallpapers";
            if (want == curMode && !C.mixed) {  // keep the list and filter
                g_searchNoMatch = !g_searchQuery.empty();
                want = -1;
            } else {
                why += L"  \u00B7  colour filter off";
                g_colorFilter = -1;
            }
        }
    }
    if (!why.empty()) {
        SetSwitchNote(why);
    }
    if (want < 0) {
        CarKick();
        return;
    }
    g_weSwitchPending = false;
    g_whSwitchPending = false;
    g_weMode = want == 1;
    g_whMode = want == 2;
    UserSetInt(L"pickedWeMode", want);

    // Drop what the other list was loading, and start clean.
    C.generation = ++g_carouselGeneration;
    C.we = want == 1;
    C.wh = want == 2;
    C.mixed = false;
    C.whGallery = false;
    C.whItems = std::move(whItems);
    C.paths = std::move(paths);
    C.names = std::move(names);
    C.jsons = std::move(jsons);
    C.weTypes = std::move(types);
    C.items.assign(C.paths.size(), CarouselItem{});
    C.infoIndex = -1;
    for (auto& e : C.ambCache) {
        e.bmp.Reset();
        e.index = -1;
    }
    C.ambFrom = C.ambTo = -1;
    C.ambDrawnTo = -2;
    C.ambAlpha = -1;
    C.wrap = CarCount() >= 9;

    // Start at the wallpaper that is active now, if it is in the list.
    int start = -1;
    if (want == 1) {
        start = WeCurrentIndex(C.jsons);
    } else if (want == 2) {
        start = WhCurrentIndex(C.whItems, C.monitor);
    } else {
        start = IndexOfPath(C.paths, SelectedPathFor(C.monitor));
        if (start < 0) start = IndexOfPath(C.paths, g_lastPath);
    }
    if (!g_cfKeep.empty()) {
        start = IndexOfPath(C.paths, g_cfKeep);
    }
    C.target = g_searchReload ? 0 : std::max(0, start);
    C.scroll = C.target;
    C.lqVel = 0;

    // Per-style sizes and positions for the new count.
    HexSetup();
    C.hexClock = 0;
    C.hexDrag = C.hexDragMoved = false;
    HexReveal(true);
    if (C.spiral) {
        SpiralSetup();
        C.spScroll = C.target;
        C.spVel = 0;
        C.spClock = 0;
    }
    if (C.fish) {
        FishSetup();
        const double row = std::clamp(C.target / C.fishCols, 0, C.fishRows - 1);
        C.fishScroll = C.fishScrollTarget = row;
        C.fishVel = 0;
        C.fishClock = 0;
        C.fishFc = C.target % C.fishCols;
        C.fishFr = C.target / C.fishCols;
        C.fishFcV = C.fishFrV = 0;
        C.fishDrag = C.fishDragMoved = false;
    }
    if (C.tun) {
        TunnelSetup();
        C.tunScroll = C.target;
        C.tunVel = 0;
        C.tunClock = 0;
    }
    C.openStart = NowSeconds();  // a short fade-in
    C.openLen = 0.18;
    CarRequest();
    CarKick();
}


// ---------------------------------------------------------------------------
// Saved folders: Tab in the picker opens a small list of the folders you have
// used. 1-9 jumps to one, the cross removes it from the list.
// ---------------------------------------------------------------------------

std::vector<std::wstring> FolderHistoryLoad();  // (defined further down)

// Favorites from every saved folder + Wallpaper Engine, as one list.
// The three vectors line up: for an image, name and json are empty; for a
// Wallpaper Engine wallpaper, path = its preview, name = title, json =
// project.json. Returns false (and touches nothing) if there are none.
bool FavAllBuild(std::vector<std::wstring>* outPaths,
                 std::vector<std::wstring>* outNames,
                 std::vector<std::wstring>* outJsons) {
    std::vector<std::wstring> paths, names, jsons;
    std::unordered_map<std::wstring, bool> seen;
    auto lower = [](std::wstring s) {
        for (auto& ch : s) {
            ch = (wchar_t)towlower(ch);
        }
        return s;
    };

    std::vector<std::wstring> folders = FolderHistoryLoad();
    if (!g_cfg.folder.empty()) {
        bool have = false;
        for (const auto& f : folders) {
            have = have || _wcsicmp(f.c_str(), g_cfg.folder.c_str()) == 0;
        }
        if (!have) {
            folders.push_back(g_cfg.folder);
        }
    }
    for (const auto& folder : folders) {
        if (!PathFileExists(folder.c_str())) {
            continue;
        }
        for (const auto& p : ListWallpapersUncached(folder)) {
            if (!IsFavorite(p) || !seen.emplace(lower(p), true).second) {
                continue;
            }
            paths.push_back(p);
            names.push_back(L"");
            jsons.push_back(L"");
        }
    }

    WeRefreshIfStale();
    std::vector<WeItem> we;
    if (WeSnapshot(&we)) {
        for (const auto& it : we) {
            if (!IsFavorite(it.json) || !seen.emplace(lower(it.json), true).second) {
                continue;
            }
            paths.push_back(it.preview);
            names.push_back(it.title);
            jsons.push_back(it.json);
        }
    }
    if (paths.empty()) {
        return false;
    }
    *outPaths = std::move(paths);
    *outNames = std::move(names);
    *outJsons = std::move(jsons);
    return true;
}

// Puts the combined favorites list into the open picker without closing it.
void CarInstallMixed(std::vector<std::wstring> paths,
                     std::vector<std::wstring> names,
                     std::vector<std::wstring> jsons) {
    CarouselState& C = g_car;
    if (!C.hwnd || paths.empty()) {
        return;
    }
    g_searchQuery.clear();
    g_searchNoMatch = false;
    C.searching = false;
    C.generation = ++g_carouselGeneration;
    C.we = false;
    C.wh = false;
    C.whGallery = false;
    C.mixed = true;
    g_colorFilter = -1;
    C.whItems.clear();
    C.paths = std::move(paths);
    C.names = std::move(names);
    C.jsons = std::move(jsons);
    C.items.assign(C.paths.size(), CarouselItem{});
    C.infoIndex = -1;
    for (auto& e : C.ambCache) {
        e.bmp.Reset();
        e.index = -1;
    }
    C.ambFrom = C.ambTo = -1;
    C.ambDrawnTo = -2;
    C.ambAlpha = -1;
    C.wrap = CarCount() >= 9;

    int start = IndexOfPath(C.paths, SelectedPathFor(C.monitor));
    if (start < 0) {
        start = WeCurrentIndex(C.jsons);
    }
    if (start < 0) {
        start = IndexOfPath(C.paths, g_lastPath);
    }
    C.target = std::max(0, start);
    C.scroll = C.target;
    C.lqVel = 0;

    HexSetup();
    C.hexClock = 0;
    C.hexDrag = C.hexDragMoved = false;
    HexReveal(true);
    if (C.spiral) {
        SpiralSetup();
        C.spScroll = C.target;
        C.spVel = 0;
        C.spClock = 0;
    }
    if (C.fish) {
        FishSetup();
        const double row = std::clamp(C.target / C.fishCols, 0, C.fishRows - 1);
        C.fishScroll = C.fishScrollTarget = row;
        C.fishVel = 0;
        C.fishClock = 0;
        C.fishFc = C.target % C.fishCols;
        C.fishFr = C.target / C.fishCols;
        C.fishFcV = C.fishFrV = 0;
        C.fishDrag = C.fishDragMoved = false;
    }
    if (C.tun) {
        TunnelSetup();
        C.tunScroll = C.target;
        C.tunVel = 0;
        C.tunClock = 0;
    }
    C.openStart = NowSeconds();  // a short fade-in
    C.openLen = 0.18;
    CarRequest();
    CarKick();
}

// Q with the "Favorites from everywhere" setting on.
void CarToggleFavAll() {
    CarouselState& C = g_car;
    if (C.mixed) {
        g_favOnly = false;
        UserSetInt(L"favOnly", 0);
        SetSwitchNote(L"All wallpapers", 2.0);
        CarToggleMode(0);
        return;
    }
    std::vector<std::wstring> paths, names, jsons;
    if (!FavAllBuild(&paths, &names, &jsons)) {
        SetSwitchNote(L"No favorites yet  \u00B7  press V on a wallpaper", 3.0);
        CarKick();
        return;
    }
    g_favOnly = true;
    UserSetInt(L"favOnly", 1);
    g_weMode = false;
    g_whMode = false;
    g_weSwitchPending = false;
    g_whSwitchPending = false;
    UserSetInt(L"pickedWeMode", 0);
    CarInstallMixed(std::move(paths), std::move(names), std::move(jsons));
    SetSwitchNote(L"Favorites from all folders + Wallpaper Engine", 2.5);
}

// V: star / unstar the selected wallpaper.
void CarToggleFavorite() {
    CarouselState& C = g_car;
    if (!C.hwnd || CarCount() == 0 || C.switchTo >= 0) {
        return;
    }
    const std::wstring key = CarFavPath(CarIndex(C.target));
    if (key.empty()) {
        return;
    }
    const bool now = !IsFavorite(key);
    SetFavorite(key, now);
    SetSwitchNote(now ? L"\u2605 Added to favorites"
                      : L"Removed from favorites",
                  2.0);
    CarKick();
}

// Q: show only the starred wallpapers of the folder (Images mode).
void CarToggleFavOnly() {
    CarouselState& C = g_car;
    if (!C.hwnd || C.switchTo >= 0) {
        return;
    }
    if (g_cfg.favAll) {
        CarToggleFavAll();
        return;
    }
    if (C.we || C.wh) {
        SetSwitchNote(L"The favorites filter works in Images mode", 3.0);
        CarKick();
        return;
    }
    if (!g_favOnly) {
        bool any = false;
        for (const auto& p : ListWallpapersAll(g_cfg.folder)) {
            if (IsFavorite(p)) {
                any = true;
                break;
            }
        }
        if (!any) {
            SetSwitchNote(L"No favorites in this folder yet  \u00B7  press V on a wallpaper", 3.0);
            CarKick();
            return;
        }
    }
    g_favOnly = !g_favOnly;
    UserSetInt(L"favOnly", g_favOnly ? 1 : 0);
    SetSwitchNote(g_favOnly ? L"Favorites only" : L"All wallpapers", 2.0);
    const unsigned generation = C.generation;
    CarToggleMode(0);  // reloads the picker in place with the new list
    if (C.generation == generation && g_colorFilter >= 0) {
        g_favOnly = !g_favOnly;  // no such colour there: stay as it was
        UserSetInt(L"favOnly", g_favOnly ? 1 : 0);
    }
}

// How many of the current source's pictures have each colour.
void CarColorCounts(int out[CfColorCount]) {
    std::fill(out, out + CfColorCount, 0);
    for (const auto& path : CarColorSource()) {
        CfPalette palette;
        if (!ColorIndexGet(path, &palette)) {
            continue;
        }
        for (int c = 0; c < CfColorCount; c++) {
            if (CfMatchScore(palette, (CfColor)c) >= 0) {
                out[c]++;
            }
        }
    }
}

// Picks a colour filter; picking the active one again clears it.
void CarSetColor(int color) {
    CarouselState& C = g_car;
    if (!C.hwnd || C.radClosing || C.switchTo >= 0 || color < 0 ||
        color >= CfColorCount) {
        return;
    }
    if (C.wh || C.mixed) {
        SetSwitchNote(L"The colour filter works in Images and Wallpaper Engine modes",
                      3.0);
        CarKick();
        return;
    }
    const int next = color == g_colorFilter ? -1 : color;
    ColorIndexStart(CarColorSource());
    if (next >= 0) {
        int counts[CfColorCount];
        CarColorCounts(counts);
        if (!counts[next]) {
            SetSwitchNote(std::wstring(L"No ") + kCfCategories[next].name +
                              L" wallpapers",
                          3.0);
            CarKick();
            return;
        }
    } else if (CarCount() > 0) {
        g_cfKeep = C.paths[CarIndex(C.target)];
    }
    const int previous = g_colorFilter;
    const unsigned generation = C.generation;
    g_colorFilter = next;
    g_searchReload = next >= 0;  // a new filter starts at the best match
    CarToggleMode(C.we ? 1 : 0);
    g_searchReload = false;
    g_cfKeep.clear();
    if (C.generation == generation) {  // the list couldn't be reloaded
        g_colorFilter = previous;
        return;
    }
    C.openStart = NowSeconds() - 1.0;  // no fade-in
    C.openLen = 0.16;
    SetSwitchNote(next < 0 ? std::wstring(L"Colour filter off")
                           : std::wstring(L"Colour: ") +
                                 kCfCategories[next].name + L"  (" +
                                 std::to_wstring(CarCount()) + L")",
                  2.5);
    CarKick();
}

// Applies a palette item (0 = All). Empty colours do nothing.
void CfPalApply(int item) {
    if (item > 0 && g_palCounts[item - 1] <= 0) {
        return;  // empty colour: stay open
    }
    g_palOpen = false;  // the arrows browse the wallpapers again
    if (item > 0) {
        CarSetColor(item - 1);
    } else if (g_colorFilter >= 0) {
        CarSetColor(g_colorFilter);  // picking it again clears it
    }
    CarKick();
}

// The palette's keys. True when the key was used.
bool CfPalKey(WPARAM vk) {
    CarouselState& C = g_car;
    if (C.searching || GetKeyState(VK_CONTROL) < 0) {
        return false;
    }
    if (vk == 'K') {
        if (C.wh || C.mixed) {
            SetSwitchNote(L"The colour filter works in Images and Wallpaper Engine modes",
                          3.0);
        } else if (GetKeyState(VK_SHIFT) < 0) {
            if (g_colorFilter >= 0) {
                CarSetColor(g_colorFilter);
            }
        } else {
            g_palOpen = !g_palOpen;
            if (g_palOpen) {
                ColorIndexStart(CarColorSource());
                g_palFocus = g_colorFilter + 1;
                g_palDirty = true;
            }
        }
        CarKick();
        return true;
    }
    if (!CfPalVisible()) {
        return false;
    }
    if (vk == VK_ESCAPE) {
        if (g_palOpen) {
            g_palOpen = false;
            CarKick();
            return true;
        }
        if (g_colorFilter < 0) {
            return false;  // nothing to clear: Esc closes the picker
        }
        CarSetColor(g_colorFilter);
        return g_colorFilter < 0;  // couldn't clear: Esc closes the picker
    }
    if (!g_palOpen) {
        return false;
    }
    int step = 0;
    switch (vk) {
        case VK_LEFT:
        case 'A':
            step = CfColorCount;  // one back, modulo the item count
            break;
        case VK_RIGHT:
        case 'D':
            step = 1;
            break;
        case VK_RETURN:
        case VK_SPACE:
            CfPalUpdateCounts();
            CfPalApply(g_palFocus);
            return true;
        default:
            return false;
    }
    CfPalUpdateCounts();
    do {
        g_palFocus = (g_palFocus + step) % (CfColorCount + 1);
    } while (g_palFocus && !g_palCounts[g_palFocus - 1]);
    CarKick();
    return true;
}

bool CfPalContains(const D2D1_RECT_F& r, float x, float y) {
    return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
}

// Mouse moved. True when it is over the palette.
bool CfPalHover(float x, float y) {
    CarouselState& C = g_car;
    const bool on = CfPalVisible() && !C.searching && !C.hexDrag &&
                    !C.fishDrag && CfPalContains(g_palPill, x, y);
    bool changed = on != g_palMouseOn;
    g_palMouseOn = on;
    if (on) {
        for (int i = 0; i <= CfColorCount; i++) {
            if (CfPalContains(g_palRects[i], x, y) &&
                (!i || g_palCounts[i - 1]) && g_palFocus != i) {
                g_palFocus = i;
                changed = true;
            }
        }
    }
    if (changed) {
        CarKick();
    }
    return on;
}

// Button released. True when it was on the palette: the click ends here.
bool CfPalClick(float x, float y) {
    CarouselState& C = g_car;
    if (!CfPalVisible() || C.searching || !CfPalContains(g_palPill, x, y)) {
        return false;
    }
    const bool wasDrag = C.hexDragMoved || C.fishDragMoved;
    if (C.hexDrag || C.fishDrag) {
        C.hexDrag = C.fishDrag = false;
        ReleaseCapture();
    }
    C.hexDragMoved = C.fishDragMoved = false;
    if (!wasDrag) {
        for (int i = 0; i <= CfColorCount; i++) {
            if (CfPalContains(g_palRects[i], x, y)) {
                CfPalApply(i);
                break;
            }
        }
    }
    return true;
}

// Y: Wallpaper Engine mode only. Cycles All > Scene > Video > Web > Application
// (types you have none of are skipped) and reloads the picker in place.
void CarCycleWeType(bool backwards) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.we || C.switchTo >= 0 || C.radClosing) {
        return;
    }
    std::vector<WeItem> all;
    if (!WeSnapshot(&all)) {
        return;
    }
    int next = g_weTypeFilter;
    for (int i = 0; i < kWeTypeCount; i++) {
        next = (next + (backwards ? kWeTypeCount - 1 : 1)) % kWeTypeCount;
        if (next == 0) {
            break;  // "All" always works
        }
        bool any = false;
        for (const WeItem& it : all) {
            any = any || it.type == kWeTypeKeys[next];
        }
        if (any) {
            break;
        }
    }
    if (next == g_weTypeFilter) {
        SetSwitchNote(L"No other wallpaper types", 2.5);
        CarKick();
        return;
    }
    const int previousType = g_weTypeFilter;
    const unsigned generation = C.generation;
    g_weTypeFilter = next;
    UserSetInt(L"weTypeFilter", next);
    g_searchReload = true;  // start at the first wallpaper of the new list
    CarToggleMode(1);
    g_searchReload = false;
    if (C.generation == generation && g_colorFilter >= 0) {
        g_weTypeFilter = previousType;  // no such colour in that type
        UserSetInt(L"weTypeFilter", previousType);
        return;
    }
    C.openStart = NowSeconds() - 1.0;  // no fade-in
    C.openLen = 0.16;
    SetSwitchNote(std::wstring(L"Type: ") + kWeTypeNames[next] + L"  (" +
                      std::to_wstring(CarCount()) + L")",
                  2.5);
    CarKick();
}

// ---- Search on wallhaven.cc (Enter only, never while typing) ----

// True while the picker shows something other than your settings (a search or another sorting).
bool WhViewCustom() {
    return g_whSearchActive || g_cfg.wh.sorting != g_whSettingsSorting ||
           g_cfg.wh.order != g_whSettingsOrder;
}

// Searches wallhaven.cc for `text`, sorted by Relevance like the website.
void WhSearchGo(const std::wstring& text) {
    if (g_whScanning) {
        g_whNote = L"still loading, try again";
        CarKick();
        return;
    }
    if (!WhViewCustom()) {
        // Keep the list on screen, so Esc can bring it back without a reload.
        AcquireSRWLockShared(&g_whLock);
        g_whSavedList = g_whList;
        ReleaseSRWLockShared(&g_whLock);
        g_whSavedPage = g_whPage;
        g_whSavedLast = g_whLast;
        g_whHaveSaved = true;
    }
    g_whPrevQuery = g_cfg.wh.query;
    g_whPrevSorting = g_cfg.wh.sorting;
    g_whPrevOrder = g_cfg.wh.order;
    g_whPrevSig = g_whSigNow;
    g_whPrevActive = g_whSearchActive;
    g_whSearchText = text;
    g_cfg.wh.query = text;
    g_cfg.wh.sorting = L"relevance";  // toplist / date filters hide most results
    g_cfg.wh.order = L"desc";
    g_whSearchActive = true;
    g_whSearchPending = true;
    UserSetInt(L"lastWhPage", 1);
    g_whNote.clear();
    g_whSwapWanted = true;
    g_whNavSerial = g_whSerial;
    ++g_whGen;
    g_whSigNow = WhSig(g_cfg.wh);
    WhStartScan(1);
    CarKick();
}

// Esc: back to the settings search and the list you had (no reload, no network).
void WhSearchRestore() {
    if (g_whScanning) {
        g_whNote = L"still loading, try again";
        CarKick();
        return;
    }
    g_cfg.wh.query = g_whSettingsQuery;
    g_cfg.wh.sorting = g_whSettingsSorting;
    g_cfg.wh.order = g_whSettingsOrder;
    g_whSearchActive = false;
    g_whSearchPending = false;
    g_whSigNow = WhSig(g_cfg.wh);
    g_whNote.clear();
    ++g_whGen;
    if (g_whHaveSaved && !g_whSavedList.empty()) {
        AcquireSRWLockExclusive(&g_whLock);
        g_whList = g_whSavedList;
        ReleaseSRWLockExclusive(&g_whLock);
        g_whPage = g_whSavedPage;
        g_whLast = g_whSavedLast;
        ++g_whSerial;
        UserSetInt(L"lastWhPage", g_whSavedPage);
        g_whHaveSaved = false;
        g_whSavedList.clear();
        CarWhRefresh();
        CarKick();
        return;
    }
    // Fallback (nothing saved): load the settings search again, from the cache if it is there.
    g_whSwapWanted = true;
    g_whNavSerial = g_whSerial;
    WhStartScan(std::max(1, UserGetInt(L"lastWhPage", 1)));
    CarKick();
}

// L: find pictures like the selected one (Wallhaven's like:<id> search).
void WhSearchLike() {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.wh || C.switchTo >= 0 || !WhAvailable()) {
        return;
    }
    if (C.whGallery) {
        g_whNote = L"Similar search works on the online batch (press G to go back)";
        CarKick();
        return;
    }
    const int i = CarIndex(C.target);
    if (i < 0 || i >= (int)C.whItems.size()) {
        return;
    }
    WhSearchGo(L"like:" + C.whItems[i].id);
}

// O: next sorting (Toplist, Latest, Random, Relevance). Same flow as R / B.
void WhSortNext() {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.wh || C.switchTo >= 0 || !WhAvailable()) {
        return;
    }
    if (C.whGallery) {
        g_whNote = L"Sorting works on the online batch (press G to go back)";
        CarKick();
        return;
    }
    if (g_whScanning) {
        g_whNote = L"still loading, try again";
        CarKick();
        return;
    }
    // Relevance only works with search words (without them Wallhaven returns
    // nothing), so Hot takes its place when there are none.
    static const PCWSTR kSortsPlain[] = {L"toplist", L"date_added", L"random",
                                         L"hot"};
    static const PCWSTR kSortsQuery[] = {L"relevance", L"toplist",
                                         L"date_added", L"random"};
    const PCWSTR* kSorts = g_cfg.wh.query.empty() ? kSortsPlain : kSortsQuery;
    int next = 0;
    for (int i = 0; i < 4; i++) {
        if (g_cfg.wh.sorting == kSorts[i]) {
            next = (i + 1) % 4;
            break;
        }
    }
    if (!WhViewCustom()) {
        // Keep the list on screen, so Esc can bring it back without a reload.
        AcquireSRWLockShared(&g_whLock);
        g_whSavedList = g_whList;
        ReleaseSRWLockShared(&g_whLock);
        g_whSavedPage = g_whPage;
        g_whSavedLast = g_whLast;
        g_whHaveSaved = true;
    }
    g_whPrevQuery = g_cfg.wh.query;
    g_whPrevSorting = g_cfg.wh.sorting;
    g_whPrevOrder = g_cfg.wh.order;
    g_whPrevSig = g_whSigNow;
    g_whPrevActive = g_whSearchActive;
    g_whSearchText.clear();
    g_cfg.wh.sorting = kSorts[next];
    g_cfg.wh.order = g_cfg.wh.sorting == g_whSettingsSorting
                         ? g_whSettingsOrder
                         : std::wstring(L"desc");
    g_whSearchPending = true;  // if nothing comes back, the old view returns
    UserSetInt(L"lastWhPage", 1);
    g_whNote.clear();
    g_whSwapWanted = true;
    g_whNavSerial = g_whSerial;
    ++g_whGen;
    g_whSigNow = WhSig(g_cfg.wh);
    WhStartScan(1);
    CarKick();
}

bool WhSearchKey(WPARAM vk) {
    CarouselState& C = g_car;
    switch (vk) {
        case VK_ESCAPE:
            C.searching = false;
            CarKick();
            return true;
        case VK_RETURN: {
            std::wstring text = g_whTyped;
            while (!text.empty() && iswspace(text.front())) text.erase(0, 1);
            while (!text.empty() && iswspace(text.back())) text.pop_back();
            if (text.empty()) {
                C.searching = false;
                CarKick();
                return true;
            }
            if (g_whScanning) {
                g_whNote = L"still loading, try again";
                CarKick();
                return true;
            }
            C.searching = false;
            WhSearchGo(text);
            return true;
        }
        case VK_BACK:
            if (!g_whTyped.empty()) {
                g_whTyped.pop_back();
                CarKick();
            }
            return true;
        case VK_LEFT:
        case VK_RIGHT:
        case VK_UP:
        case VK_DOWN:
        case VK_PRIOR:
        case VK_NEXT:
            return false;  // browsing still works
    }
    return true;  // everything else is text
}

// ---- Search: name filter for Images and Wallpaper Engine ----

void CarSearchApply() {
    CarouselState& C = g_car;
    g_searchNoMatch = false;
    g_searchReload = true;
    CarToggleMode(C.we ? 1 : 0);  // reloads the picker in place, filtered
    g_searchReload = false;
    C.openStart = NowSeconds() - 1.0;  // no fade-in on every key
    C.openLen = 0.16;
    CarKick();
}

void CarSearchBegin() {
    CarouselState& C = g_car;
    if (!C.hwnd || C.switchTo >= 0 || C.radClosing) {
        return;
    }
    if (C.wh && C.whGallery) {
        SetSwitchNote(L"Search works on the online batch (press G to go back)", 3.0);
        CarKick();
        return;
    }
    if (C.mixed) {
        SetSwitchNote(L"Search works in Images, Wallpaper Engine and Wallhaven modes", 3.0);
        CarKick();
        return;
    }
    if (C.wh && !C.searching) {
        g_whTyped.clear();
    }
    C.searching = true;
    CarKick();
}

// While typing. Returns true when the key was used (so no shortcut fires).
bool CarSearchKey(WPARAM vk) {
    CarouselState& C = g_car;
    if (C.wh) {
        return WhSearchKey(vk);
    }
    switch (vk) {
        case VK_ESCAPE:
            C.searching = false;
            if (!g_searchQuery.empty()) {
                g_searchQuery.clear();
                CarSearchApply();
            } else {
                CarKick();
            }
            return true;
        case VK_RETURN:
            C.searching = false;
            CarKick();
            return true;
        case VK_BACK:
            if (!g_searchQuery.empty()) {
                g_searchQuery.pop_back();
                CarSearchApply();
            }
            return true;
        case VK_LEFT:
        case VK_RIGHT:
        case VK_UP:
        case VK_DOWN:
        case VK_PRIOR:
        case VK_NEXT:
            return false;  // browsing still works
    }
    return true;  // everything else is text
}

constexpr size_t kFolderMax = 9;
constexpr PCWSTR kFolderClass = L"FastWallpaperSwitcherFolders";
bool g_folderClassRegistered = false;

std::wstring FolderNormalize(std::wstring p) {
    while (p.size() > 3 && (p.back() == L'\\' || p.back() == L'/')) {
        p.pop_back();
    }
    return p;
}

std::vector<std::wstring> FolderHistoryLoad() {
    const std::wstring raw = GetStoredString(L"folderHistory");
    std::vector<std::wstring> out;
    size_t start = 0;
    while (start <= raw.size() && out.size() < kFolderMax) {
        size_t end = raw.find(L'|', start);
        if (end == std::wstring::npos) {
            end = raw.size();
        }
        const std::wstring p = FolderNormalize(raw.substr(start, end - start));
        start = end + 1;
        if (p.empty()) {
            continue;
        }
        bool dup = false;
        for (const auto& o : out) {
            dup = dup || _wcsicmp(o.c_str(), p.c_str()) == 0;
        }
        if (!dup) {
            out.push_back(p);
        }
    }
    return out;
}

void FolderHistorySave(const std::vector<std::wstring>& list) {
    std::wstring s;
    for (const auto& p : list) {
        s += (s.empty() ? L"" : L"|") + p;
    }
    UserSetString(L"folderHistory", s.c_str());
}

void FolderHistoryAdd(const std::wstring& folder) {
    const std::wstring p = FolderNormalize(folder);
    if (p.empty() || !PathFileExists(p.c_str())) {
        return;
    }
    std::vector<std::wstring> list = FolderHistoryLoad();
    for (const auto& o : list) {
        if (_wcsicmp(o.c_str(), p.c_str()) == 0) {
            return;
        }
    }
    list.push_back(p);
    while (list.size() > kFolderMax) {
        list.erase(list.begin());
    }
    FolderHistorySave(list);
}

struct FolderRow {
    std::wstring path, name, dir;
    bool exists = true, current = false;
};

struct FolderOverlay {
    HWND hwnd = nullptr;
    LayeredCanvas canvas;
    std::vector<FolderRow> rows;
    int sel = 0;  // rows.size() = the "Add folder" row
    int hoverCross = -1;
    bool tracking = false, timer = false;
    float s = 1, margin = 0, width = 0, height = 0, rowH = 0, headerH = 0,
          footerH = 0, pad = 0, sepGap = 0;
    float hiY = 0;  // top of the sliding highlight
    SIZE size{};
    POINT pos{};
    RECT monitor{};
    double openStart = 0, lastTick = 0;
    std::wstring note;
    ComPtr<IDWriteTextFormat> fHead, fName, fPath;
};
FolderOverlay g_fo;

void FoClose() {
    HWND h = g_fo.hwnd;
    if (!h) {
        return;
    }
    g_fo.hwnd = nullptr;  // (messages sent while it is destroyed see no window)
    DestroyWindow(h);
    g_fo.canvas.Destroy();
    g_fo = FolderOverlay();
}

// ---- Geometry ----

float FoRowTop(int i) {
    const FolderOverlay& F = g_fo;
    const bool add = i == (int)F.rows.size();
    return F.margin + F.headerH + i * F.rowH + (add ? F.sepGap : 0.0f);
}

D2D1_RECT_F FoRowRect(int i) {
    const FolderOverlay& F = g_fo;
    const float top = FoRowTop(i);
    return {F.margin + F.pad, top, F.margin + F.width - F.pad, top + F.rowH};
}

D2D1_RECT_F FoCrossRect(int i) {
    const D2D1_RECT_F r = FoRowRect(i);
    const float d = std::round(22 * g_fo.s);
    const float cy = (r.top + r.bottom) / 2;
    const float right = r.right - std::round(10 * g_fo.s);
    return {right - d, cy - d / 2, right, cy + d / 2};
}

int FoRowAt(float x, float y) {
    const int n = (int)g_fo.rows.size();
    for (int i = 0; i <= n; i++) {
        const D2D1_RECT_F r = FoRowRect(i);
        if (x >= r.left && x <= r.right && y >= r.top && y < r.bottom) {
            return i;
        }
    }
    return -1;
}

bool FoOnCross(int i, float x, float y) {
    if (i < 0 || i >= (int)g_fo.rows.size()) {
        return false;
    }
    const D2D1_RECT_F c = FoCrossRect(i);
    const float pad = 4 * g_fo.s;
    return x >= c.left - pad && x <= c.right + pad && y >= c.top - pad &&
           y <= c.bottom + pad;
}

void FoLayout() {
    FolderOverlay& F = g_fo;
    const float s = F.s;
    const int n = (int)F.rows.size();
    const float mw = (float)(F.monitor.right - F.monitor.left);
    const float mh = (float)(F.monitor.bottom - F.monitor.top);
    F.margin = std::round(40 * s);
    F.width = std::round(std::min(440 * s, mw * 0.9f - 2 * F.margin));
    F.pad = std::round(8 * s);
    F.headerH = std::round(50 * s);
    F.footerH = std::round(42 * s);
    F.sepGap = std::round(10 * s);
    const float room =
        mh * 0.9f - 2 * F.margin - F.headerH - F.footerH - F.sepGap;
    F.rowH = std::clamp(std::floor(room / (float)(n + 1)), std::round(36 * s),
                        std::round(54 * s));
    F.height = F.headerH + (n + 1) * F.rowH + F.sepGap + F.footerH;
    F.size = {(LONG)(F.width + 2 * F.margin), (LONG)(F.height + 2 * F.margin)};
    F.pos = {F.monitor.left + (LONG)((mw - F.size.cx) / 2),
             F.monitor.top + (LONG)((mh - F.size.cy) / 2)};
}

void FoBuildRows() {
    FolderOverlay& F = g_fo;
    F.rows.clear();
    const std::wstring inUse = FolderNormalize(g_cfg.folder);
    for (const std::wstring& p : FolderHistoryLoad()) {
        FolderRow r;
        r.path = p;
        const size_t cut = p.find_last_of(L'\\');
        if (p.size() <= 3 || cut == std::wstring::npos || cut + 1 >= p.size()) {
            r.name = p;
            r.dir = L"Drive root";
        } else {
            r.name = p.substr(cut + 1);
            r.dir = p.substr(0, cut);
            if (r.dir.size() == 2) {
                r.dir += L'\\';
            }
        }
        r.exists = PathFileExists(p.c_str()) != FALSE;
        r.current = !g_car.we && !g_car.wh &&
                    _wcsicmp(inUse.c_str(), p.c_str()) == 0;
        F.rows.push_back(std::move(r));
    }
}

// ---- Drawing ----

ComPtr<IDWriteTextFormat> FoFormat(DWRITE_FONT_WEIGHT weight, float size) {
    ComPtr<IDWriteTextFormat> f;
    g_car.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr, weight,
                                   DWRITE_FONT_STYLE_NORMAL,
                                   DWRITE_FONT_STRETCH_NORMAL, size, L"",
                                   f.GetAddressOf());
    if (f) {
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(g_car.dwrite->CreateEllipsisTrimmingSign(
                f.Get(), ellipsis.GetAddressOf()))) {
            const DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER,
                                           0, 0};
            f->SetTrimming(&trimming, ellipsis.Get());
        }
    }
    return f;
}

// A line of text in a box, centered vertically (trimmed with "..." if long).
void FoText(ID2D1DCRenderTarget* t,
            ID2D1SolidColorBrush* brush,
            const std::wstring& str,
            IDWriteTextFormat* fmt,
            float x,
            float y,
            float w,
            float h,
            const D2D1_COLOR_F& col,
            DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING) {
    ComPtr<IDWriteTextLayout> layout;
    if (!fmt || FAILED(g_car.dwrite->CreateTextLayout(
                    str.c_str(), (UINT32)str.size(), fmt, std::max(1.0f, w),
                    std::max(1.0f, h), layout.GetAddressOf()))) {
        return;
    }
    layout->SetTextAlignment(align);
    layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    brush->SetColor(col);
    t->DrawTextLayout(D2D1::Point2F(x, y), layout.Get(), brush);
}

void FoDraw() {
    FolderOverlay& F = g_fo;
    if (!F.hwnd || !F.canvas.Begin(F.size)) {
        return;
    }
    ID2D1DCRenderTarget* t = F.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brushPtr;
    t->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brushPtr.GetAddressOf());
    if (!brushPtr) {
        F.canvas.End(F.hwnd, F.pos, 0);
        return;
    }
    ID2D1SolidColorBrush* b = brushPtr.Get();
    const float s = F.s;
    const int n = (int)F.rows.size();
    const double now = NowSeconds();
    const float p = (float)std::clamp((now - F.openStart) / 0.16, 0.0, 1.0);
    const float e = 1.0f - std::pow(1.0f - p, 3.0f);  // fade + a small rise
    t->SetTransform(D2D1::Matrix3x2F::Translation(0.0f, (1.0f - e) * 8.0f * s));

    // Panel: one soft shadow, the glass, a hairline edge.
    const float M = F.margin;
    const D2D1_RECT_F panel{M, M, M + F.width, M + F.height};
    const float R = std::round(16 * s);
    for (int i = 4; i >= 1; i--) {
        const float g = i * 5 * s;
        b->SetColor(D2D1::ColorF(0, 0, 0, 0.05f));
        t->FillRoundedRectangle({{panel.left - g, panel.top - g + 8 * s,
                                  panel.right + g, panel.bottom + g + 8 * s},
                                 R + g, R + g},
                                b);
    }
    b->SetColor(D2D1::ColorF(0.07f, 0.075f, 0.09f, 0.94f));
    t->FillRoundedRectangle({panel, R, R}, b);
    b->SetColor(D2D1::ColorF(1, 1, 1, 0.08f));
    t->DrawRoundedRectangle({panel, R, R}, b, 1.0f);

    // Title.
    FoText(t, b, L"Folders", F.fHead.Get(), panel.left + F.pad + 10 * s,
           M + 14 * s, F.width * 0.5f, 22 * s, D2D1::ColorF(1, 1, 1, 0.45f));

    // The highlight slides between rows.
    {
        const D2D1_RECT_F r = FoRowRect(0);
        const float in = 2 * s, rr = std::round(10 * s);
        b->SetColor(D2D1::ColorF(1, 1, 1, 0.07f));
        t->FillRoundedRectangle({{r.left, F.hiY + in, r.right, F.hiY + F.rowH - in},
                                 rr, rr},
                                b);
    }

    // A hairline above "Add folder".
    {
        const D2D1_RECT_F r = FoRowRect(n);
        b->SetColor(D2D1::ColorF(1, 1, 1, 0.06f));
        t->DrawLine(D2D1::Point2F(r.left + 10 * s, r.top - F.sepGap / 2),
                    D2D1::Point2F(r.right - 10 * s, r.top - F.sepGap / 2), b,
                    1.0f);
    }

    for (int i = 0; i <= n; i++) {
        const D2D1_RECT_F r = FoRowRect(i);
        const float cy = (r.top + r.bottom) / 2;
        const bool add = i == n;
        const bool sel = F.sel == i;
        const bool ok = add || F.rows[i].exists;
        const float numX = r.left + 8 * s, numW = 28 * s;
        const float tx = r.left + std::round(46 * s);
        float textRight = r.right - std::round(14 * s);

        if (add) {
            // A plus in the number column.
            const float px = numX + numW / 2, a = 5 * s;
            b->SetColor(D2D1::ColorF(1, 1, 1, sel ? 0.8f : 0.45f));
            t->DrawLine(D2D1::Point2F(px - a, cy), D2D1::Point2F(px + a, cy), b,
                        std::max(1.2f, 1.5f * s));
            t->DrawLine(D2D1::Point2F(px, cy - a), D2D1::Point2F(px, cy + a), b,
                        std::max(1.2f, 1.5f * s));
            FoText(t, b, L"F", F.fPath.Get(), r.right - 36 * s, r.top, 22 * s,
                   F.rowH, D2D1::ColorF(1, 1, 1, 0.28f),
                   DWRITE_TEXT_ALIGNMENT_TRAILING);
            textRight = r.right - 44 * s;
            FoText(t, b, L"Add folder\u2026", F.fName.Get(), tx, r.top,
                   std::max(20.0f, textRight - tx), F.rowH,
                   D2D1::ColorF(1, 1, 1, sel ? 0.95f : 0.60f));
            continue;
        }

        // The folder in use: a thin accent bar on the left edge.
        if (F.rows[i].current) {
            b->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.95f));
            t->FillRoundedRectangle(
                {{r.left + 3 * s, cy - 8 * s, r.left + 5.5f * s, cy + 8 * s},
                 1.5f * s, 1.5f * s},
                b);
        }

        FoText(t, b, std::to_wstring(i + 1), F.fHead.Get(), numX, r.top, numW,
               F.rowH, D2D1::ColorF(1, 1, 1, sel ? 0.75f : 0.35f),
               DWRITE_TEXT_ALIGNMENT_CENTER);

        // The cross: faint on every row, brighter on the selected one.
        const D2D1_RECT_F c = FoCrossRect(i);
        const float ccx = (c.left + c.right) / 2, ccy = (c.top + c.bottom) / 2;
        const bool hov = F.hoverCross == i;
        if (hov) {
            b->SetColor(D2D1::ColorF(1, 1, 1, 0.10f));
            t->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ccx, ccy),
                                         (c.right - c.left) / 2,
                                         (c.bottom - c.top) / 2),
                           b);
        }
        b->SetColor(D2D1::ColorF(1, 1, 1, hov ? 0.9f : sel ? 0.5f : 0.2f));
        const float a = 3.6f * s, lw = std::max(1.2f, 1.3f * s);
        t->DrawLine(D2D1::Point2F(ccx - a, ccy - a),
                    D2D1::Point2F(ccx + a, ccy + a), b, lw);
        t->DrawLine(D2D1::Point2F(ccx - a, ccy + a),
                    D2D1::Point2F(ccx + a, ccy - a), b, lw);
        textRight = c.left - 8 * s;

        const float tw = std::max(20.0f, textRight - tx);
        FoText(t, b, F.rows[i].name, F.fName.Get(), tx, cy - 18 * s, tw, 17 * s,
               D2D1::ColorF(1, 1, 1, ok ? 0.92f : 0.40f));
        FoText(t, b, ok ? F.rows[i].dir : std::wstring(L"Folder not found"),
               F.fPath.Get(), tx, cy + 1 * s, tw, 15 * s,
               ok ? D2D1::ColorF(1, 1, 1, 0.38f)
                  : D2D1::ColorF(1.0f, 0.72f, 0.45f, 0.85f));
    }

    // Footer: the keys, or a short message.
    const bool noteOn = !F.note.empty();
    FoText(t, b,
           noteOn ? F.note
                  : std::wstring(L"1\u20139 open     \u2191\u2193 move     "
                                 L"Del remove     Esc close"),
           F.fPath.Get(), panel.left, panel.bottom - F.footerH, F.width,
           F.footerH - 6 * s,
           noteOn ? D2D1::ColorF(1.0f, 0.72f, 0.45f, 0.95f)
                  : D2D1::ColorF(1, 1, 1, 0.30f),
           DWRITE_TEXT_ALIGNMENT_CENTER);

    t->SetTransform(D2D1::Matrix3x2F::Identity());
    F.canvas.End(F.hwnd, F.pos, (BYTE)std::clamp(e * 255.0f, 0.0f, 255.0f));
}

// Runs the 10 ms timer while something moves (the opening, the highlight).
void FoTick() {
    FolderOverlay& F = g_fo;
    if (!F.hwnd) {
        return;
    }
    const double now = NowSeconds();
    const double dt = std::min(0.05, now - F.lastTick);
    F.lastTick = now;
    const float goal = FoRowTop(F.sel);
    const bool gliding = std::fabs(goal - F.hiY) > 0.4f;
    F.hiY = gliding ? F.hiY + (goal - F.hiY) * (float)(1 - std::exp(-dt * 24))
                    : goal;
    FoDraw();
    if (!gliding && now - F.openStart >= 0.2) {
        KillTimer(F.hwnd, 1);
        F.timer = false;
    }
}

void FoKick() {
    FolderOverlay& F = g_fo;
    if (F.hwnd && !F.timer) {
        F.timer = true;
        F.lastTick = NowSeconds();
        SetTimer(F.hwnd, 1, 10, nullptr);
    }
}

// ---- Actions ----

void FoNote(const std::wstring& msg) {
    FolderOverlay& F = g_fo;
    if (!F.hwnd) {
        return;
    }
    F.note = msg;
    SetTimer(F.hwnd, 2, 2600, nullptr);  // (clears the message afterwards)
    FoKick();
}

void FoRemove(int i) {
    FolderOverlay& F = g_fo;
    if (!F.hwnd || i < 0 || i >= (int)F.rows.size()) {
        return;
    }
    F.rows.erase(F.rows.begin() + i);
    std::vector<std::wstring> keep;
    for (const FolderRow& r : F.rows) {
        keep.push_back(r.path);
    }
    FolderHistorySave(keep);
    F.sel = std::min(F.sel, (int)F.rows.size());
    F.hoverCross = -1;
    FoLayout();
    SetWindowPos(F.hwnd, HWND_TOPMOST, F.pos.x, F.pos.y, F.size.cx, F.size.cy,
                 SWP_NOACTIVATE);
    FoKick();
}

void FoAddFolder() {
    HWND picker = g_car.hwnd;
    FoClose();
    g_dialogPending = true;
    if (picker) {
        DestroyWindow(picker);
    }
    PostMessage(g_hwnd, WM_APP_PICKFOLDER, 0, 0);
}

void FoSwitch(int i) {
    FolderOverlay& F = g_fo;
    if (!F.hwnd || i < 0 || i >= (int)F.rows.size() || g_car.switchTo >= 0) {
        return;
    }
    const std::wstring path = F.rows[i].path;
    if (F.rows[i].current) {
        FoClose();  // already this one
        return;
    }
    if (!PathFileExists(path.c_str())) {
        FoNote(L"Folder not found  \u00B7  Del removes it from the list");
        return;
    }
    if (ListWallpapers(path).empty()) {
        FoNote(L"No pictures in this folder");
        return;
    }
    g_cfg.folder = path;
    UserSetString(L"pickedFolder", path.c_str());
    FoClose();
    g_colorFilter = -1;  // the new folder starts unfiltered
    CarToggleMode(0);  // reloads the picker in place with the new folder
}

void FoKey(WPARAM vk) {
    FolderOverlay& F = g_fo;
    const int n = (int)F.rows.size();
    if (vk == VK_ESCAPE || vk == VK_TAB) {
        FoClose();
        return;
    }
    int digit = -1;
    if (vk >= '1' && vk <= '9') {
        digit = (int)(vk - '1');
    } else if (vk >= VK_NUMPAD1 && vk <= VK_NUMPAD9) {
        digit = (int)(vk - VK_NUMPAD1);
    }
    if (digit >= 0) {
        if (digit < n) {
            FoSwitch(digit);
        }
        return;
    }
    switch (vk) {
        case VK_UP:
        case VK_DOWN:
            F.sel = (F.sel + (vk == VK_UP ? n : 1)) % (n + 1);
            F.hoverCross = -1;
            FoKick();
            break;
        case VK_RETURN:
        case VK_SPACE:
            if (F.sel == n) {
                FoAddFolder();
            } else {
                FoSwitch(F.sel);
            }
            break;
        case VK_DELETE:
            FoRemove(F.sel);
            break;
        case 'F':
            FoAddFolder();
            break;
    }
}

LRESULT CALLBACK FoProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    FolderOverlay& F = g_fo;
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;  // the picker keeps the keyboard
        case WM_MOUSEWHEEL:
            return 0;
        case WM_TIMER:
            if (wParam == 2) {
                KillTimer(hwnd, 2);
                F.note.clear();
                FoKick();
            } else {
                FoTick();
            }
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT && F.hwnd) {
                POINT pt{};
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);
                if (FoRowAt((float)pt.x, (float)pt.y) >= 0) {
                    SetCursor(LoadCursor(nullptr, IDC_HAND));
                    return TRUE;
                }
            }
            break;
        case WM_MOUSEMOVE: {
            if (!F.hwnd) {
                return 0;
            }
            if (!F.tracking) {
                TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&te);
                F.tracking = true;
            }
            const float x = (float)GET_X_LPARAM(lParam);
            const float y = (float)GET_Y_LPARAM(lParam);
            const int row = FoRowAt(x, y);
            const int cross = FoOnCross(row, x, y) ? row : -1;
            if ((row >= 0 && row != F.sel) || cross != F.hoverCross) {
                if (row >= 0) {
                    F.sel = row;
                }
                F.hoverCross = cross;
                FoKick();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            F.tracking = false;
            if (F.hwnd && F.hoverCross >= 0) {
                F.hoverCross = -1;
                FoKick();
            }
            return 0;
        case WM_LBUTTONUP: {
            if (!F.hwnd) {
                return 0;
            }
            const float x = (float)GET_X_LPARAM(lParam);
            const float y = (float)GET_Y_LPARAM(lParam);
            const int row = FoRowAt(x, y);
            if (row < 0) {
                const bool inPanel = x >= F.margin && x <= F.margin + F.width &&
                                     y >= F.margin && y <= F.margin + F.height;
                if (!inPanel) {
                    FoClose();
                }
            } else if (row == (int)F.rows.size()) {
                FoAddFolder();
            } else if (FoOnCross(row, x, y)) {
                FoRemove(row);
            } else {
                FoSwitch(row);
            }
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void FoOpen() {
    CarouselState& C = g_car;
    FolderOverlay& F = g_fo;
    if (F.hwnd) {
        FoClose();
        return;
    }
    if (!C.hwnd || !C.d2d || !C.dwrite) {
        return;
    }
    if (!g_folderClassRegistered) {
        WNDCLASS wc{};
        wc.lpfnWndProc = FoProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = kFolderClass;
        if (!RegisterClass(&wc)) {
            return;
        }
        g_folderClassRegistered = true;
    }
    if (!g_cfg.folder.empty()) {
        FolderHistoryAdd(g_cfg.folder);  // the folder in use is always listed
    }
    F = FolderOverlay();
    F.s = C.scale;
    F.monitor = C.monitor;
    FoBuildRows();
    for (size_t i = 0; i < F.rows.size(); i++) {
        if (F.rows[i].current) {
            F.sel = (int)i;
            break;
        }
    }
    FoLayout();
    F.hwnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        kFolderClass, L"", WS_POPUP, F.pos.x, F.pos.y, F.size.cx, F.size.cy,
        nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!F.hwnd) {
        return;
    }
    if (!F.canvas.Create(C.d2d.Get())) {
        DestroyWindow(F.hwnd);
        F.hwnd = nullptr;
        return;
    }
    F.canvas.target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
    F.fHead = FoFormat(DWRITE_FONT_WEIGHT_SEMI_BOLD, 12 * F.s);
    F.fName = FoFormat(DWRITE_FONT_WEIGHT_SEMI_BOLD, 13.5f * F.s);
    F.fPath = FoFormat(DWRITE_FONT_WEIGHT_NORMAL, 11 * F.s);
    F.hiY = FoRowTop(F.sel);
    F.openStart = NowSeconds();
    FoDraw();
    ShowWindow(F.hwnd, SW_SHOWNOACTIVATE);
    SetWindowPos(F.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    FoKick();
}

LRESULT CALLBACK CarouselProc(HWND hwnd,
                              UINT msg,
                              WPARAM wParam,
                              LPARAM lParam) {
    CarouselState& C = g_car;
    if (C.radClosing &&
        ((msg >= WM_KEYFIRST && msg <= WM_KEYLAST) ||
         (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) ||
         msg == WM_ACTIVATE)) {
        return 0;
    }
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER:
            if (wParam == 3) {
                // Slow tick: keeps the loading line up to date (seconds,
                // counters) and clears it when it is over.
                const bool show = !CarStatusText().empty() || C.searching;
                if (show || C.statusShown) {
                    C.statusShown = show;
                    CarKick();
                }
                return 0;
            }
            CarTick();
            // Wait for the screen's next refresh, so frames are evenly spaced.
            if (C.timer) {
                DwmFlush();
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                DestroyWindow(hwnd);
            }
            return 0;
        case WM_MOUSEWHEEL: {
            if (g_fo.hwnd) {
                return 0;
            }
            const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (C.fish) {
                C.fishScrollTarget = std::clamp(
                    C.fishScrollTarget - (double)delta / WHEEL_DELTA, 0.0,
                    (double)(C.fishRows - 1));
                CarRequest();
                CarKick();
                return 0;
            }
            if (C.hex) {
                // Horizontal, smooth scrolling (one notch = one column;
                // touchpads scroll in proportion to their small deltas).
                const double cols = -(double)delta / WHEEL_DELTA;
                C.hexScrollTarget = std::clamp(
                    C.hexScrollTarget + cols, 0.0,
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
            if (g_fo.hwnd) {
                return 0;
            }
            if (CfPalHover((float)GET_X_LPARAM(lParam),
                           (float)GET_Y_LPARAM(lParam))) {
                return 0;
            }
            if (C.fish) {
                const POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (C.fishDrag) {
                    if (!C.fishDragMoved &&
                        std::fabs((float)p.y - C.fishDragY) > 6.0f) {
                        C.fishDragMoved = true;
                    }
                    if (C.fishDragMoved) {
                        C.fishScrollTarget = std::clamp(
                            C.fishDragScroll -
                                (double)(p.y - C.fishDragY) /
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
                    if (!C.hexDragMoved &&
                        std::fabs((float)p.x - C.hexDragX) > 6.0f) {
                        C.hexDragMoved = true;
                    }
                    if (C.hexDragMoved) {
                        C.hexScrollTarget = std::clamp(
                            C.hexDragScroll -
                                (double)(p.x - C.hexDragX) / C.hexPitchX,
                            0.0, (double)std::max(0, C.hexCols - 1));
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
            if (g_fo.hwnd) {
                FoKey(wParam);  // the folder list is open: it takes the keys
                return 0;
            }
            if (C.searching && CarSearchKey(wParam)) {
                return 0;
            }
            if (CfPalKey(wParam)) {
                return 0;
            }
            if (wParam == VK_OEM_2 ||
                (wParam == 'F' && GetKeyState(VK_CONTROL) < 0)) {
                CarSearchBegin();
                return 0;
            }
            if (wParam == VK_TAB) {
                FoOpen();
                return 0;
            }
            switch (wParam) {
                case VK_ESCAPE:
                    if (C.wh && !C.whGallery && WhViewCustom()) {
                        WhSearchRestore();
                    } else {
                        DestroyWindow(hwnd);
                    }
                    break;
                case VK_RIGHT:
                case 'D':
                    CarMove(C.hex ? C.hexPerCol : 1);  // next column, same slot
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
                    } else if (C.spiral || C.tun || C.rad) {
                        CarMove(1);
                    } else if (C.fish) {
                        CarMove(C.fishCols);
                    }
                    break;
                case VK_UP:
                    if (C.hex && C.target % C.hexPerCol > 0) {
                        CarMove(-1);
                    } else if (C.spiral || C.tun || C.rad) {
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
                case VK_SPACE:
                    CarApply();
                    break;
                case 'U':
                    if (UsesSubject(CarTransition())) {
                        CarApply(true);
                    }
                    break;
                case VK_DELETE:
                    if (UsesSubject(CarTransition())) {
                        const int di = CarIndex(C.target);
                        UserDeleteValue(
                            InkSubjectKey(C.wh && di < (int)C.whItems.size()
                                              ? WhLocalPath(C.whItems[di])
                                              : C.paths[di])
                                .c_str());
                    }
                    break;
                case 'T': {
                    CarTransition() = NextTransition(
                        CarTransition(), GetKeyState(VK_SHIFT) < 0);
                    UserSetInt(CarItemIsWe(C.target) ? L"pickedWeTransition"
                                        : L"pickedTransition",
                                   CarTransition());
                    CarKick();
                    break;
                }
                case 'S': {
                    // Cycles Strip, Fan, Slant, Cards only (never a
                    // full-screen style). From a full-screen style it goes
                    // back to the last of those.
                    int next;
                    const int count = (int)PickerStyle::Hex;
                    if (IsFullStyle(g_cfg.pickerStyle)) {
                        next = g_styleHidden[g_bandStyle]
                                   ? StepStyle(g_bandStyle, 0, count, false)
                                   : g_bandStyle;
                    } else {
                        next = StepStyle(g_cfg.pickerStyle, 0, count,
                                         GetKeyState(VK_SHIFT) < 0);
                    }
                    g_bandStyle = next;
                    CarSetStyle(next);
                    break;
                }
                case 'H': {
                    // Full-screen styles: each press goes to the next one
                    // (Hexagons, Spiral, ...). From a normal style it goes
                    // to the last full-screen one used.
                    int next;
                    const int firstFull = (int)PickerStyle::Hex;
                    const int count = (int)PickerStyle::Count - firstFull;
                    if (IsFullStyle(g_cfg.pickerStyle)) {
                        next = StepStyle(g_cfg.pickerStyle, firstFull, count,
                                         GetKeyState(VK_SHIFT) < 0);
                    } else {
                        g_bandStyle = g_cfg.pickerStyle;
                        next = g_styleHidden[g_fullStyle]
                                   ? StepStyle(g_fullStyle, firstFull, count,
                                               false)
                                   : g_fullStyle;
                    }
                    g_fullStyle = next;
                    CarSetStyle(next);
                    break;
                }
                case 'W':
                    CarToggleMode();
                    break;
                case 'Y':
                    CarCycleWeType(GetKeyState(VK_SHIFT) < 0);  // Wallpaper Engine: filter by type
                    break;
                case 'V':
                    CarToggleFavorite();
                    break;
                case 'Q':
                    CarToggleFavOnly();
                    break;
                case 'R':
                    WhBatchGo(+1);  // Wallhaven: next batch (the picker stays open)
                    break;
                case 'B':
                    WhBatchGo(-1);  // Wallhaven: previous batch
                    break;
                case 'G':
                    WhToggleGallery();  // Wallhaven: downloaded pictures <-> online batch
                    break;
                case 'L':
                    WhSearchLike();  // Wallhaven: pictures like this one
                    break;
                case 'O':
                    WhSortNext();  // Wallhaven: next sorting
                    break;
                case 'C': {
                    // Wallpaper Engine mode only: C = choose a custom
                    // thumbnail, Shift+C = back to the Steam one.
                    if (C.we || CarItemIsWe(C.target)) {
                        const int ci = CarIndex(C.target);
                        if (ci >= 0 && ci < (int)C.jsons.size()) {
                            g_pendingThumbJson = C.jsons[ci];
                            const bool reset = GetKeyState(VK_SHIFT) < 0;
                            if (!reset) {
                                g_dialogPending = true;
                            }
                            DestroyWindow(hwnd);
                            PostMessage(g_hwnd, WM_APP_WETHUMB, reset ? 1 : 0,
                                        0);
                        }
                    }
                    break;
                }
                case 'F':
                    g_dialogPending = true;
                    DestroyWindow(hwnd);
                    PostMessage(g_hwnd, WM_APP_PICKFOLDER, 0, 0);
                    break;
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (g_fo.hwnd) {
                return 0;
            }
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
            if (g_fo.hwnd) {
                FoClose();  // a click outside the list just closes it
                return 0;
            }
            // The nearest to the middle of the pictures under the mouse.
            const float x = (float)GET_X_LPARAM(lParam);
            const float y = (float)GET_Y_LPARAM(lParam);
            if (CfPalClick(x, y)) {
                return 0;
            }
            if (C.searchRect.right > C.searchRect.left &&
                x >= C.searchRect.left && x <= C.searchRect.right &&
                y >= C.searchRect.top && y <= C.searchRect.bottom) {
                if (C.hexDrag || C.fishDrag) {
                    C.hexDrag = C.fishDrag = false;
                    C.hexDragMoved = C.fishDragMoved = false;
                    ReleaseCapture();
                }
                CarSearchBegin();
                return 0;
            }
            if (C.hex) {
                const bool wasDrag = C.hexDragMoved;
                if (C.hexDrag) {
                    C.hexDrag = false;
                    ReleaseCapture();
                }
                C.hexDragMoved = false;
                if (wasDrag) {
                    return 0;  // it was a drag, not a click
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
            if (C.rad) {
                int hit = 0;
                if (RadHit(x, y, &hit)) {
                    if (hit == C.target) {
                        CarApply();
                    } else {
                        CarMove(hit - C.target);
                    }
                } else if ((float)C.size.cx - x > C.radHub ||
                           std::fabs(y - C.size.cy * 0.5f) > C.radHub) {
                    DestroyWindow(hwnd);  // a click on nothing closes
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
                if (pose.alpha > 0.2f && CarPoseHit(pose, x, y) &&
                    distance < best) {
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
        case WM_CHAR:
            if (C.searching && C.wh) {
                if (wParam >= 32 && wParam != 127 && wParam != '/' &&
                    g_whTyped.size() < 80 &&
                    !(wParam == ' ' && g_whTyped.empty())) {
                    g_whTyped += (wchar_t)wParam;
                    CarKick();
                }
                return 0;
            }
            if (C.searching && wParam >= 32 && wParam != 127 && wParam != '/' &&
                g_searchQuery.size() < 40 &&
                !(wParam == ' ' && g_searchQuery.empty())) {
                g_searchQuery += (wchar_t)wParam;
                CarSearchApply();
            }
            return 0;
        case WM_APP_THUMB: {
            std::unique_ptr<ThumbResult> result((ThumbResult*)lParam);
            const bool ok = result->generation == C.generation &&
                            result->index >= 0 && result->index < CarCount();
            if (!ok) {
                if (result->bitmap) {
                    DeleteObject(result->bitmap);
                }
                return 0;
            }
            CarouselItem& item = C.items[result->index];
            item.state = 2;
            if (result->bitmap) {
                ComPtr<IWICBitmap> wicBitmap;
                ComPtr<IWICFormatConverter> converter;
                if (C.wic &&
                    SUCCEEDED(C.wic->CreateBitmapFromHBITMAP(
                        result->bitmap, nullptr, WICBitmapIgnoreAlpha,
                        wicBitmap.GetAddressOf())) &&
                    SUCCEEDED(C.wic->CreateFormatConverter(
                        converter.GetAddressOf())) &&
                    SUCCEEDED(converter->Initialize(
                        wicBitmap.Get(), GUID_WICPixelFormat32bppPBGRA,
                        WICBitmapDitherTypeNone, nullptr, 0,
                        WICBitmapPaletteTypeMedianCut)) &&
                    C.canvas.target) {
                    AmbientStore(result->index, converter.Get());
                    if (C.fish) {
                        item.fishBmp = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.fishBake.cx,
                            (UINT)C.fishBake.cy, std::round(14 * C.scale));
                        item.fishMip = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.fishBake.cx / 2,
                            (UINT)C.fishBake.cy / 2, std::round(7 * C.scale));
                    } else if (C.tun) {
                        item.tunBmp = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.tunBake.cx,
                            (UINT)C.tunBake.cy, std::round(10 * C.scale));
                        item.tunMip = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.tunBake.cx / 2,
                            (UINT)C.tunBake.cy / 2, std::round(5 * C.scale));
                    } else if (C.rad) {
                        C.canvas.target->CreateBitmapFromWicBitmap(
                            converter.Get(), nullptr,
                            item.bitmap.ReleaseAndGetAddressOf());
                    } else if (C.spiral) {
                        item.spBmp = SpiralBake(C.canvas.target.Get(),
                                                C.wic.Get(), converter.Get(),
                                                (UINT)std::lround(C.spBig));
                        item.spMip = SpiralBake(
                            C.canvas.target.Get(), C.wic.Get(), converter.Get(),
                            (UINT)std::lround(C.spBig * 0.6f));
                    } else {
                        if (!C.hex) {
                            C.canvas.target->CreateBitmapFromWicBitmap(
                                converter.Get(), nullptr,
                                item.bitmap.ReleaseAndGetAddressOf());
                        }
                        item.hexBmp = HexBake(C.canvas.target.Get(),
                                              C.wic.Get(), converter.Get());
                        if (!C.hex && C.lqTarget > 0.5) {
                            const int cnt = CarCount();
                            int dist =
                                std::abs(result->index - CarIndex(C.target));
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
            const int closedMonitor = MonitorIndexOf(C.monitor);
            KillTimer(hwnd, 1);
            KillTimer(hwnd, 3);
            g_searchQuery.clear();
            g_searchNoMatch = false;
            g_colorFilter = -1;
            CfPalReset();
            g_whTyped.clear();
            RlShutdown();
            // A picker that is gone no longer waits for a mode to load.
            g_whSwitchPending = false;
            g_weSwitchPending = false;
            FoClose();
            // The picture threads are told to stop; what they posted to this
            // window, about to go, is freed here.
            g_carouselGeneration++;
            MSG pending;
            while (PeekMessage(&pending, hwnd, WM_APP_THUMB, WM_APP_THUMB,
                               PM_REMOVE)) {
                std::unique_ptr<ThumbResult> result(
                    (ThumbResult*)pending.lParam);
                if (result->bitmap) {
                    DeleteObject(result->bitmap);
                }
            }
            if (C.dimHwnd) {
                DestroyWindow(C.dimHwnd);
                C.dimHwnd = nullptr;
            }
            for (auto& e : C.ambCache) {
                e.bmp.Reset();
            }
            C.dimCanvas.Destroy();
            C.items.clear();
            C.canvas.Destroy();
            g_car = CarouselState();
            TrimMemory();
            g_dialogMonitor = closedMonitor;
            if (!g_dialogPending) {
                WePlayAfterPicker(closedMonitor);
            }
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void BringToFront(HWND hwnd) {
    // An empty input event lets SetForegroundWindow succeed when this process
    // didn't receive the last input (for example, a named event started it).
    INPUT input{};
    SendInput(1, &input, sizeof(INPUT));
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
}

void OpenPanel() {
    if (g_car.hwnd) {
        ClosePanel();
        return;
    }
    if (g_weMode) {
        WeRefreshIfStale();
    }
    std::vector<std::wstring> paths, weNames, weJsons, weTypes;
    std::vector<WhItem> whItems;
    bool useWe = false;
    bool useWh = false;
    if (g_weMode) {
        std::vector<WeItem> list;
        if (WeSnapshot(&list)) {
            WeApplyTypeFilter(&list);
        }
        if (!list.empty()) {
            for (const auto& it : list) {
                paths.push_back(it.preview);
                weNames.push_back(it.title);
                weJsons.push_back(it.json);
                weTypes.push_back(it.type);
            }
            useWe = true;
        } else {
            Wh_Log(L"Wallpaper Engine list not available: opening Images");
        }
    }
    if (!useWe && g_whMode) {
        if (WhSnapshot(&whItems)) {
            if (!whItems.empty()) {
                for (const auto& it : whItems) {
                    paths.push_back(it.thumb);
                    weNames.push_back(it.title);
                }
                useWh = true;
            } else {
                Wh_Log(L"No Wallhaven results: opening Images");
            }
        } else {
            // Still loading: the picker opens as soon as the list arrives.
            g_whReopen = true;
            g_whReopenAt = NowSeconds();
            if (!g_whScanning) {
                WhStartScan(1);
            }
            return;
        }
    }
    bool useMix = false;
    if (!useWe && !useWh) {
        if (g_cfg.favAll && g_favOnly &&
            FavAllBuild(&paths, &weNames, &weJsons)) {
            useMix = true;
        } else {
            paths = ListWallpapers(g_cfg.folder);
            if (paths.empty()) {
                // No folder (or no pictures in it): ask for one.
                PostMessage(g_hwnd, WM_APP_PICKFOLDER, 0, 0);
                return;
            }
        }
    }
    if (!g_panelClassRegistered) {
        WNDCLASS wc{};
        wc.lpfnWndProc = CarouselProc;
        wc.hInstance = GetModuleHandle(nullptr);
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
    CarouselState& C = g_car;
    C.paths = std::move(paths);
    C.we = useWe;
    C.wh = useWh;
    C.mixed = useMix;
    C.whItems = std::move(whItems);
    C.names = std::move(weNames);
    C.jsons = std::move(weJsons);
    C.weTypes = std::move(weTypes);
    C.items.assign(C.paths.size(), CarouselItem{});
    C.monitor = info.rcMonitor;
    C.wrap = CarCount() >= 9;
    C.generation = ++g_carouselGeneration;
    C.hwnd = CreateWindowEx(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                            kPanelClass, L"Wallpapers", WS_POPUP,
                            C.monitor.left, C.monitor.top, 100, 100, nullptr,
                            nullptr, GetModuleHandle(nullptr), nullptr);
    if (!C.hwnd) {
        g_car = CarouselState();
        return;
    }
    C.scale = GetDpiForWindow(C.hwnd) / 96.0f;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     IID_PPV_ARGS(C.wic.GetAddressOf()));
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, C.d2d.GetAddressOf());
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                        (IUnknown**)C.dwrite.GetAddressOf());
    if (!C.d2d || !C.dwrite || !C.canvas.Create(C.d2d.Get())) {
        DestroyWindow(C.hwnd);
        return;
    }
    C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                               DWRITE_FONT_WEIGHT_SEMI_BOLD,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 15 * C.scale, L"",
                               C.labelFormat.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                               DWRITE_FONT_WEIGHT_NORMAL,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 12 * C.scale, L"",
                               C.hintFormat.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Consolas", nullptr, DWRITE_FONT_WEIGHT_BOLD,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 13 * C.scale, L"",
                               C.chipMono.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Consolas", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 10.5f * C.scale, L"",
                               C.chipSmall.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                               DWRITE_FONT_WEIGHT_SEMI_BOLD,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 11.5f * C.scale, L"",
                               C.chipSans.GetAddressOf());
    for (IDWriteTextFormat* format :
         {C.labelFormat.Get(), C.hintFormat.Get(), C.chipMono.Get(),
          C.chipSmall.Get(), C.chipSans.Get()}) {
        if (!format) {
            continue;
        }
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(C.dwrite->CreateEllipsisTrimmingSign(
                format, ellipsis.GetAddressOf()))) {
            const DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER,
                                           0, 0};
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
    C.slantSmallW = std::round(C.bigW * 0.17f);  // the narrow side slices
    C.slantGap = std::round(10 * C.scale);
    const float margin = std::round(12 * C.scale);
    const float stripBand = C.bigH + margin * 2 + std::round(130 * C.scale);

    // The fan: portrait cards on a big circle.
    C.fanH = std::round(std::min(monitorH * 0.42f, monitorW * 0.55f));
    C.fanW = std::round(C.fanH * 0.66f);
    C.fanRadius = C.fanH * kFanRadiusK;
    C.fanCenterY = margin + C.fanH * kFanLift + C.fanH / 2;
    C.size = {(LONG)monitorW, 100};  // (the width is what the fan reads)
    C.spread = 1;
    float fanBottom = 0;
    for (int i = 0; i <= 24; i++) {
        const CardPose p = FanPose(i * 0.25f, 1.0f);
        if (p.alpha < 0.02f) {
            continue;
        }
        const float r = p.angle * kPi / 180;
        fanBottom = std::max(fanBottom,
                             p.cy + std::fabs(p.w / 2 * std::sin(r)) +
                                 std::fabs(p.h / 2 * std::cos(r)));
    }
    C.fanLabelY = fanBottom + std::round(14 * C.scale);
    const float fanBand = C.fanLabelY + std::round(116 * C.scale);

    // Liquid: the middle card is half the monitor's width.
    C.lqW = std::round(monitorW * kLqActiveK);
    C.lqH = std::round(std::min(C.lqW * 0.5625f, monitorH * 0.5f));
    const float lqBand = C.lqH + margin * 2 + std::round(130 * C.scale);
    // Orbit: tall portrait cards (~0.52 aspect) inside a slanted window whose
    // horizontal width makes the middle card about 53% of it.
    C.orH = std::round(std::min(monitorH * 0.55f, monitorW * 0.5f));
    C.orW = std::round(C.orH * 0.52f);
    C.orWinH = std::round(C.orH * 1.22f);
    C.orWinW = std::round(C.orW / 0.53f);
    C.orR = (C.orW * 0.5f) / std::sin(0.5f * kOrbStep);
    const float orBand = C.orWinH + margin * 2 + std::round(130 * C.scale);
    const float bandH = std::max({stripBand, fanBand, lqBand, orBand});
    C.orCy = (bandH - orBand) / 2 + margin + C.orWinH / 2;
    C.orLabelY = C.orCy + C.orWinH / 2 + std::round(14 * C.scale);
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
    C.cvLabelY = C.cvCy + C.cvH / 2 + std::round(0.20f * C.cvH) +
                 std::round(8 * C.scale);
    // Deck: the middle card on top of the stack, the name just under it.
    C.dkW = std::round(C.bigW * 0.90f);
    C.dkH = std::round(C.bigH * 0.90f);
    C.dkCy = C.centerY - std::round(C.bigH * 0.02f);
    C.dkLabelY = C.dkCy + C.dkH / 2 + std::round(22 * C.scale);
    C.thumbSize = {(LONG)std::ceil(std::max({C.bigW, C.fanH * 1.8f, C.lqW,
                                             C.orH * 1.8f})),
                   (LONG)std::ceil(std::max({C.bigH, C.fanH, C.lqH, C.orH}))};
    C.position = {C.monitor.left,
                  C.monitor.top + (LONG)((monitorH - bandH) / 2)};
    C.bandSize = C.size;
    C.bandPosition = C.position;
    C.ambW = std::max(16, (int)(monitorW / 8));
    C.ambH = std::max(16, (int)(monitorH / 8));
    HexSetup();
    // It starts at the picture now the wallpaper.
    int start;
    if (C.we) {
        start = -1;
        if (!g_openAtWeJson.empty()) {
            for (size_t i = 0; i < C.jsons.size(); i++) {
                if (_wcsicmp(C.jsons[i].c_str(), g_openAtWeJson.c_str()) == 0) {
                    start = (int)i;
                    break;
                }
            }
        }
        if (start < 0) {
            start = WeCurrentIndex(C.jsons);
        }
    } else {
        start = IndexOfPath(C.paths, SelectedPathFor(C.monitor));
        if (start < 0) {
            start = IndexOfPath(C.paths, g_lastPath);
        }
    }
    if (C.wh) {
        start = WhCurrentIndex(C.whItems, C.monitor);
    }
    g_openAtWeJson.clear();
    if (g_cfg.weLive) {
        StartStillPrewarm(C.monitor);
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
    C.orMix = C.orTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Orbit ? 1.0 : 0.0;
    C.orVel = 0;
    C.lqVel = 0;
    C.lqClock = 0;
    C.openLen = C.mixTarget > 0.5 ? 0.38
                : (C.cfTarget > 0.5 || C.flTarget > 0.5) ? 0.30
                                   : 0.16;  // the fan, Coverflow and Drum open slower
    C.openStart = NowSeconds();
    if (IsFullStyle(g_cfg.pickerStyle)) {
        g_fullStyle = g_cfg.pickerStyle;
        // (The window changes to the full-screen layout.)
        CarSetMode(g_cfg.pickerStyle == (int)PickerStyle::Hex       ? 1
                   : g_cfg.pickerStyle == (int)PickerStyle::Spiral  ? 2
                   : g_cfg.pickerStyle == (int)PickerStyle::Fisheye ? 3
                   : g_cfg.pickerStyle == (int)PickerStyle::Radial  ? 5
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
    SetTimer(C.hwnd, 3, 400, nullptr);  // slow tick for the loading line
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
    if (g_unloading) {
        return result;
    }
    g_openDialog = dialog.Get();
    const HRESULT shown = dialog->Show(owner);
    g_openDialog = nullptr;
    if (FAILED(shown)) {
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
    if (g_unloading) {
        return result;
    }
    g_openDialog = dialog.Get();
    const HRESULT shown = dialog->Show(owner);
    g_openDialog = nullptr;
    if (FAILED(shown)) {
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

// A custom thumbnail for a Wallpaper Engine wallpaper. Cancel = no change.
std::wstring PickThumbnail(HWND owner) {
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
        {L"Pictures", L"*.png;*.jpg;*.jpeg;*.jfif;*.bmp;*.webp"}};
    dialog->SetFileTypes(ARRAYSIZE(filters), filters);
    dialog->SetTitle(
        L"Custom thumbnail for this Wallpaper Engine wallpaper (used in the "
        L"picker and the transition)");
    if (g_unloading) {
        return result;
    }
    g_openDialog = dialog.Get();
    const HRESULT shown = dialog->Show(owner);
    g_openDialog = nullptr;
    if (FAILED(shown)) {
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

// ---------------------------------------------------------------------------
// The mod's thread: hidden window (hotkeys), named events, message loop
// ---------------------------------------------------------------------------

constexpr UINT_PTR kAutoTimer = 2;
constexpr UINT kAutoRetryMs = 20000;

// (Main thread.) Starts, restarts or stops the auto-change timer.
void ApplyAutoTimer() {
    if (!g_hwnd) {
        return;
    }
    KillTimer(g_hwnd, kAutoTimer);
    if (g_cfg.autoMinutes > 0) {
        SetTimer(g_hwnd, kAutoTimer, (UINT)g_cfg.autoMinutes * 60000u, nullptr);
    }
}

// (Main thread.) One tick of the auto-change timer.
void AutoChangeTick() {
    if (g_unloading || g_cfg.autoMinutes <= 0) {
        KillTimer(g_hwnd, kAutoTimer);
        return;
    }
    bool locked = false;
    if (HDESK desktop = OpenInputDesktop(0, FALSE, DESKTOP_SWITCHDESKTOP)) {
        CloseDesktop(desktop);
    } else {
        locked = true;
    }
    QUERY_USER_NOTIFICATION_STATE notify = QUNS_ACCEPTS_NOTIFICATIONS;
    const bool fullscreen =
        SUCCEEDED(SHQueryUserNotificationState(&notify)) &&
        (notify == QUNS_BUSY || notify == QUNS_RUNNING_D3D_FULL_SCREEN ||
         notify == QUNS_PRESENTATION_MODE);
    if (g_busy > 0 || g_applyPending || g_stepPending || g_car.hwnd ||
        g_fo.hwnd || g_dialogPending || locked || fullscreen) {
        // Not a good moment: look again soon.
        SetTimer(g_hwnd, kAutoTimer, kAutoRetryMs, nullptr);
        return;
    }
    SetTimer(g_hwnd, kAutoTimer, (UINT)g_cfg.autoMinutes * 60000u, nullptr);

    const bool usesFolder = g_cfg.autoFolderOnly || (!g_weMode && !g_whMode);
    if (usesFolder && ListWallpapers(g_cfg.folder).empty()) {
        return;  // no folder / no pictures: never pop up a dialog by itself
    }
    const bool savedWe = g_weMode, savedWh = g_whMode;
    if (g_cfg.autoFolderOnly) {
        g_weMode = false;
        g_whMode = false;
    }
    StepWallpaper(g_cfg.autoRandom ? 0 : 1);
    g_weMode = savedWe;
    g_whMode = savedWh;
}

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

LRESULT CALLBACK MessageProc(HWND hwnd,
                             UINT msg,
                             WPARAM wParam,
                             LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY:
            if (wParam >= 1 && wParam <= 4) {
                RunAction((int)wParam - 1);
            }
            return 0;
        case WM_APP_RELOAD:
            LoadConfig();
            RegisterHotkeys();
            ApplyAutoTimer();
            g_listValid = false;  // (the video setting changes what is listed)
            VwSettingsChanged();
            if (g_weScanning) {
                g_weRescan = true;
            } else {
                WeStartScan();
            }
            WhApplySettings();
            return 0;
        case WM_APP_WESCAN:
            if (g_weRescan && !g_unloading) {
                g_weRescan = false;
                WeStartScan();
            } else if (g_weSwitchPending) {
                g_weSwitchPending = false;
                if (g_car.hwnd && !g_car.we) {
                    CarToggleMode(1);
                }
            }
            return 0;
        case WM_APP_COLORS:
            CfPalRefresh();
            return 0;
        case WM_APP_STEPDONE:
            if (g_busy == 0 && !g_unloading) {
                if (g_applyPending) {
                    g_applyPending = false;
                    g_stepPending = false;
                    ApplyWallpaper(g_pendingApplyPath, true,
                                   g_pendingApplySubject, g_pendingApplyWe);
                } else if (g_stepPending) {
                    g_stepPending = false;
                    StepWallpaper(g_pendingStep);
                }
            }
            return 0;
        case WM_TIMER:
            if (wParam == kAutoTimer) {
                AutoChangeTick();
                return 0;
            }
            if (wParam == kHotkeyRetryTimer) {
                const bool last = --g_hotkeyRetries <= 0;
                if (TryRegisterHotkeys(last) == 0 || last) {
                    KillTimer(hwnd, kHotkeyRetryTimer);
                }
            }
            return 0;
        case WM_APP_PICKFOLDER: {
            const std::wstring folder = PickFolder(hwnd);
            g_dialogPending = false;
            if (!folder.empty()) {
                // Remember it, and the one we are leaving, for the Tab list.
                if (!g_cfg.folder.empty()) {
                    FolderHistoryAdd(g_cfg.folder);
                }
                FolderHistoryAdd(folder);
                UserSetString(L"pickedFolder", folder.c_str());
                g_cfg.folder = folder;
                // (Only with pictures in it, or it would ask again and
                // again.)
                if (!ListWallpapers(folder).empty()) {
                    OpenPanel();
                }
            }
            if (!g_car.hwnd) {
                WePlayAfterPicker(g_dialogMonitor);
            }
            return 0;
        }
        case WM_APP_PICKSUBJECT: {
            const std::wstring wallpaper = g_pendingWallpaper;
            const std::wstring pendingWe = g_pendingWeJson;
            g_pendingWallpaper.clear();
            g_pendingWeJson.clear();
            if (wallpaper.empty()) {
                return 0;
            }
            const std::wstring subject = PickSubject(hwnd);
            g_dialogPending = false;
            if (!subject.empty()) {
                UserSetString(InkSubjectKey(wallpaper).c_str(),
                                  subject.c_str());
            }
            if (g_pendingWhActive) {
                g_pendingWhActive = false;
                WhStartApply(g_pendingWhItem, subject);
            } else {
                RequestWallpaper(wallpaper, subject, pendingWe);
            }
            WePlayAfterPicker(g_dialogMonitor);
            return 0;
        }
        case WM_APP_WETHUMB: {
            // wParam 0 = choose a custom thumbnail, 1 = remove it.
            const std::wstring json = g_pendingThumbJson;
            g_pendingThumbJson.clear();
            if (json.empty() || g_unloading) {
                return 0;
            }
            if (wParam == 1) {
                UserDeleteValue(WeThumbKey(json).c_str());
                g_weThumbCache[json] = L"";
            } else {
                const std::wstring image = PickThumbnail(hwnd);
                if (!image.empty()) {
                    UserSetString(WeThumbKey(json).c_str(), image.c_str());
                    g_weThumbCache[json] = image;
                }
            }
            g_dialogPending = false;
            // Back to the picker, on the same wallpaper.
            g_openAtWeJson = json;
            OpenPanel();
            return 0;
        }
        case WM_APP_WHSCAN:
            if (g_unloading) {
                return 0;
            }
            if (g_whRescan) {
                g_whRescan = false;
                if (g_whMode || g_whSwitchPending || g_whReopen ||
                    g_whSwapWanted) {
                    WhStartScan(1);
                }
            } else {
                UserSetInt(L"lastWhPage", g_whPage);  // remember the batch
                bool whSearchRejected = false;
                if (g_whSearchPending) {
                    g_whSearchPending = false;
                    if (g_whSerial == g_whNavSerial) {
                        // Nothing new arrived: keep the old list, go back.
                        whSearchRejected = true;
                        g_cfg.wh.query = g_whPrevQuery;
                        g_cfg.wh.sorting = g_whPrevSorting;
                        g_cfg.wh.order = g_whPrevOrder;
                        g_whSigNow = g_whPrevSig;
                        g_whSearchActive = g_whPrevActive;
                        g_whNote = g_whNoResults.load()
                                       ? (g_whSearchText.empty()
                                              ? std::wstring(L"No results with this sorting")
                                              : std::wstring(L"No results for \"") +
                                                    g_whSearchText + L"\"")
                                       : WhErrorText();
                        if (g_car.hwnd) {
                            CarKick();
                        }
                    }
                }
                if (g_whSwapWanted) {
                    g_whSwapWanted = false;
                    if (g_car.hwnd && g_car.wh && !g_car.whGallery) {
                        if (g_whSerial != g_whNavSerial) {
                            CarWhRefresh();
                        }
                        if (!whSearchRejected) {
                            g_whNote = !g_whFailed ? std::wstring()
                                       : g_whNoResults.load()
                                           ? std::wstring(L"no results")
                                           : WhErrorText();
                        }
                        CarKick();
                    }
                }
                if (g_whSwitchPending) {
                    g_whSwitchPending = false;
                    if (g_car.hwnd && !g_car.wh) {
                        CarToggleMode(2);
                    }
                }
                if (g_whReopen) {
                    g_whReopen = false;
                    // (Not if it took long: it would look like it opened by itself.)
                    if (!g_car.hwnd && NowSeconds() - g_whReopenAt < 8.0) {
                        OpenPanel();
                    }
                }
            }
            return 0;
        case WM_APP_WHAPPLY: {
            std::unique_ptr<WhApplied> done((WhApplied*)lParam);
            if (done && !g_unloading) {
                g_lastWhId = done->id;
                UserSetString(L"lastWh", done->id.c_str());
                if (done->id == g_whInstantId) {
                    g_instantApply = true;
                    g_whInstantId.clear();
                }
                RequestWallpaper(done->file, done->subject);
            }
            return 0;
        }
        case WM_APP_CLOSEDIALOG:
            if (g_openDialog) {
                g_openDialog->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));
            }
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

DWORD WINAPI MainThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    HINSTANCE instance = GetModuleHandle(nullptr);
    WNDCLASS wc{};
    wc.lpfnWndProc = MessageProc;
    wc.hInstance = instance;
    wc.lpszClassName = kMessageClass;
    RegisterClass(&wc);
    WNDCLASS tc{};
    tc.lpfnWndProc = DefWindowProc;
    tc.hInstance = instance;
    tc.lpszClassName = kTransitionClass;
    RegisterClass(&tc);
    HWND hwnd = CreateWindowEx(WS_EX_TOOLWINDOW, kMessageClass, L"", WS_POPUP,
                               0, 0, 0, 0, nullptr, nullptr, instance, nullptr);
    g_hwnd = hwnd;
    if (hwnd && !g_unloading) {
        LoadConfig();
        g_lastPath = GetStoredString(L"lastPath");
        g_lastWeJson = GetStoredString(L"lastWe");
        g_lastWhId = GetStoredString(L"lastWh");
        g_favOnly = UserGetInt(L"favOnly", 0) != 0;
        g_weTypeFilter =
            std::clamp(UserGetInt(L"weTypeFilter", 0), 0, kWeTypeCount - 1);
        g_whSigNow = WhSig(g_cfg.wh);
        {
            const int savedMode = UserGetInt(L"pickedWeMode", 0);
            g_weMode = savedMode == 1;
            g_whMode = savedMode == 2 && WhAvailable();
        }
        WeStartScan();  // in the background: the first W press is instant
        if (g_whMode) {
            WhStartScan(1);  // Wallhaven is only searched when you use it
        }
        RegisterHotkeys();
        ApplyAutoTimer();
        ListWallpapers(g_cfg.folder);  // warm the disk and the list for the first press
        VwRestore();  // nothing happens unless a video was playing last time
        HANDLE handles[5] = {g_events[0], g_events[1], g_events[2],
                             g_events[3], g_stop};
        bool running = true;
        while (running) {
            const DWORD wait = MsgWaitForMultipleObjects(5, handles, FALSE,
                                                         INFINITE, QS_ALLINPUT);
            if (wait < WAIT_OBJECT_0 + 4) {
                RunAction((int)(wait - WAIT_OBJECT_0));
                continue;
            }
            if (wait == WAIT_OBJECT_0 + 4) {
                break;  // stop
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
    }
    ClosePanel();
    if (hwnd) {
        DestroyWindow(hwnd);
    }
    g_hwnd = nullptr;
    UnregisterClass(kMessageClass, instance);
    UnregisterClass(kTransitionClass, instance);
    if (g_panelClassRegistered) {
        UnregisterClass(kPanelClass, instance);
        g_panelClassRegistered = false;
    }
    if (g_dimClassRegistered) {
        UnregisterClass(kDimClass, instance);
        g_dimClassRegistered = false;
    }
    if (g_folderClassRegistered) {
        UnregisterClass(kFolderClass, instance);
        g_folderClassRegistered = false;
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    g_unloading = false;
    g_stop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_events[ActionPicker] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Picker");
    g_events[ActionNext] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Next");
    g_events[ActionPrev] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Prev");
    g_events[ActionRandom] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Random");
    if (!g_stop || !g_events[0] || !g_events[1] || !g_events[2] ||
        !g_events[3]) {
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, MainThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    // What the settings page says wins over what the picker chose.
    UserDeleteValue(L"pickedFolder");
    UserDeleteValue(L"pickedTransition");
    UserDeleteValue(L"pickedWeTransition");
    UserDeleteValue(L"pickedStyle");
    if (g_hwnd) {
        PostMessage(g_hwnd, WM_APP_RELOAD, 0, 0);
    }
}

void WhTool_ModUninit() {
    g_unloading = true;
    VwShutdown();
    if (g_thread) {
        SetEvent(g_stop);
        // Ends an open file dialog (its message loop runs on that thread).
        if (HWND hwnd = g_hwnd) {
            PostMessage(hwnd, WM_APP_CLOSEDIALOG, 0, 0);
        }
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    // The transitions and picture threads: wait until each one has really
    // exited, not just counted itself out.
    for (;;) {
        HANDLE worker = nullptr;
        AcquireSRWLockExclusive(&g_workersLock);
        if (!g_workers.empty()) {
            worker = g_workers.back();
            g_workers.pop_back();
        }
        ReleaseSRWLockExclusive(&g_workersLock);
        if (!worker) {
            break;
        }
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
    // (The scan thread is one of the tracked workers waited for above.)
    AcquireSRWLockExclusive(&g_weLock);
    g_weList.clear();
    g_weList.shrink_to_fit();
    g_weReady = false;
    ReleaseSRWLockExclusive(&g_weLock);
    for (HANDLE& handle : g_events) {
        if (handle) {
            CloseHandle(handle);
            handle = nullptr;
        }
    }
    if (g_stop) {
        CloseHandle(g_stop);
        g_stop = nullptr;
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

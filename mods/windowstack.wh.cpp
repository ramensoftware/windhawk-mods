// ==WindhawkMod==
// @id              windowstack
// @name            WindowStack
// @description     Pin windows on top, keep them in order from a small glass pill, tile them in collage layouts, and reopen them where you left them
// @version         1.3.0
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -ldwmapi -luser32 -lshell32 -lshcore -ladvapi32 -lversion -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# WindowStack

![WindowStack in action](https://i.imgur.com/CZREiUc.png)

**Keep the windows you care about on top, in the order you like, without hunting
for them.**

WindowStack stays out of your way until you need it. Pin a window with one
click, and a small glass pill appears at the edge of your screen to keep all
your pinned windows together. Bring one forward, drag it up or down in the list,
or scroll from one to the next. If you want, WindowStack can also remember where
your windows were and put them back next time.

## Getting started

1. Click the pin button in a window's title bar. The window stays on top.
2. Pin a second window. The pill slides in at the edge of the screen.
3. Use the small arrow above the dots to open the list. Hover or click it,
depending on your settings. Click a row to bring that window forward, or scroll
over the dots to cycle through them.

That is all you need. The rest of this page explains the details.

## What you can do

### Pin any window on top
A small pin button appears next to the minimize, maximize and close buttons of
your windows. Click it and the window stays above everything else. Click again
to unpin. The same thing works from the keyboard (see Hotkeys).

### The pill
* It stays out of sight until you pin a **second** window, then slides in at the
edge of your screen.
* **Collapsed**, it is a tiny handle with one dot for each pinned window.
* **Expanded**, it lists your pinned windows. Click a row to bring that window
forward, click the pin icon on a row to unpin it, or drag a row up or down to
change the order. The window at the top of the list is the one on top of the
others.
* Drag the handle or the header up and down to move the pill. Your position is
remembered for each monitor.
* Click the **gear** (or right-click the header) for quick options: display
style, screen edge, theme, monitor, reset position, unpin everything, and clear
saved window positions.

### Choose how the list looks
* **Icon + application name** for a compact list, or
* **Application name + thumbnail** for a small live preview of each window.

### Switch windows with the mouse wheel
Put the cursor on the dots of the collapsed pill and scroll. Each notch brings
the next (or previous) pinned window to the front and shows its name. The wheel
is only captured while your cursor is on the pill, so scrolling anywhere else is
never affected.

### Open the pill on hover
With "Open the pill by" set to Hover, a small chevron button sits above the
dots. Rest the cursor on that button to expand the pill. Resting on the dots
never expands it, so the mouse wheel stays free there.

### Keep your windows where you put them
WindowStack can save where each window is: its position, size, maximized state,
monitor, and whether it was pinned. Turn on "Put windows back where they were"
and windows reopen in that spot. If a monitor is unplugged, restored windows
come back on a visible part of your main screen instead of off-screen. Restoring
is off by default because moving a window right after it opens can look like a
jump.

### How it compares to similar mods
- **Always On Top Windows** pins and unpins the active window with a hotkey,
draws a highlight border and offers opacity shortcuts. WindowStack adds the
title-bar pin button, the glass pill that lists, reorders and cycles pinned
windows, and mouse-wheel cycling.
- **Where I Left It** remembers position and size for an opt-in list of apps.
WindowStack has one switch for every app and also restores the pinned state and
order. If you use that mod, turn off "Remember where windows were" here so both
mods do not save the same window.
- **Window Rules** has a per-app "keep on top" rule, which overlaps with
pinning.
- **Tiling Helper** tiles the windows on the current monitor in a Master+Stack
layout with adjustable ratios and hotkeys. WindowStack's collage is different:
it arranges only the pinned windows, offers preset layouts per window count,
and adds on-screen dividers and a layout panel. Collage is also temporary and
can be turned off to put the windows back.

WindowStack is a separate mod because the pill-based stack manager (the list,
drag reordering, live previews and wheel cycling) is not available in those
mods, and the pin button needs its own per-window overlay. The position memory
belongs here because it also restores which windows were pinned and their order,
which the other mods do not track. The collage is built around the pinned set
and the pill, not as a general desktop tiler.

### Made for Windows
Real Windows glass (the same system blur Windows uses) with a tint, soft light
along the edge, a gentle shadow, rounded corners, and spring animations that run
at your monitor's refresh rate. Dark and light themes, optional extra blur and
color boost, and it respects Windows' "reduce animations" and "transparency
effects" settings.

## Shortcuts at a glance

### Keyboard
Set or clear every hotkey in the mod settings. Each one needs at least one of
Ctrl, Alt, Shift or Win, plus a key (letters, numbers, F1 to F24, arrows, Home,
End, PageUp, PageDown, Space or Tab). Leave a box empty to turn that hotkey off.

| Default | What it does |
|---|---|
| Ctrl+Alt+Shift+P | Pin or unpin the window you are using |
| Ctrl+Alt+Shift+W | Show or hide the pill |
| (not set) | Bring the next pinned window forward |
| (not set) | Bring the previous pinned window forward |
| Ctrl+Alt+Shift+C | Arrange the pinned windows in a collage, or go back to normal |
| Ctrl+Alt+Shift+L | Open or close the collage panel |
| (not set) | Switch to the next collage layout (and arrange if needed) |

**AltGr note:** Windows reports AltGr as Ctrl+Alt (and AltGr+Shift as
Ctrl+Alt+Shift). On layouts where that combination types a character (for
example AltGr+Shift+W types `Å` on US-International, and AltGr+W types `|`
on Czech and Hungarian keyboards), a hotkey using the same combination can
block that character. Pick different combinations if this affects you. If a
hotkey does nothing, another program probably owns it.

### Mouse
| Where | Action | Result |
|---|---|---|
| Pin button on a window | Click | Pin or unpin that window |
| Collapsed pill, dots | Scroll the wheel | Bring the next or previous pinned window forward |
| Collapsed pill, expand button | Rest the cursor on it (hover mode) | Open the pill |
| Collapsed pill | Click | Open the pill |
| Collapsed pill or header | Drag up or down | Move the pill along the edge |
| Expanded pill, a row | Click | Bring that window forward |
| Expanded pill, pin icon on a row | Click | Unpin that window |
| Expanded pill, a row | Drag up or down | Change the order and the stacking |
| Expanded pill | Scroll the wheel | Scroll a long list, or cycle windows if the list fits |
| Header, arrow button | Click | Collapse the pill |
| Header, layout button | Click | Open or close the collage panel |
| Header, gear (or right-click the header) | Click | Open the quick menu |
| Tiled window's title bar | Drag onto another tile | Swap the two windows |
| Divider between tiles | Drag | Resize the windows on both sides |

## The quick menu (the gear)
The gear opens a compact menu next to the pill. It has two columns, so every
option fits on screen. Click an option to apply it, click outside the menu to
close it. Choices from this menu are applied immediately and take priority over
the same setting in Windhawk until you change that setting in Windhawk again.

* **Display** - list windows as icon and name, or as name and thumbnail.
* **Dock to** - left edge or right edge of the screen.
* **Theme** - Follow Windows, Glass (the dark look) or Light.
* **Show on** - the main monitor, or the monitor of the window you are using.
* **Open the pill by** - hovering the expand button, or clicking only.
* **Window previews** - live previews, snapshots, or off.
* **Collage** - Arrange windows (or Back to normal), Open collage panel,
  Include minimized windows, Re-flow when a window is minimized.
* **Reset pill position** - puts the pill back at its default height on the
  monitor it is on.
* **Unpin all windows** - unpins everything at once.
* **Clear saved window positions** - forgets every saved window position. See
  "Remember where windows were" below.

## Collage layouts
Press the collage hotkey (or click the layout button in the pill header) and
your pinned windows tile themselves across the screen. Press it again and every
window goes back exactly where it was.

* **Layouts for every count.** Each number of pinned windows has its own set of
  layouts, for example four columns, a 2x2 grid, or one big window with three
  beside it. Counts from 2 to 8 have several presets, counts from 9 to 12 use an
  automatic grid. Pick a layout in the collage panel, or step through them with
  the "Next collage layout" hotkey. WindowStack remembers your choice for each
  count.
* **Magnetic dividers.** Thin handles sit between the tiled windows. Drag one to
  resize the windows on both sides together. It snaps to halves, thirds and
  quarters when you get close. Sizes are remembered for each layout, and "Reset
  sizes" in the panel brings back the preset sizes.
* **Swap windows.** Drag a tiled window by its title bar onto another tile, or
  drag the tiles in the panel. Swapping also reorders the list in the pill. Drop
  a window anywhere else and it snaps back to its tile.
* **The panel.** Opens in its own glass window with a miniature of your screen,
  the layouts for your window count, an Arrange button and a Reset sizes button.
  Changes show up on your real windows as you make them. Click outside the panel
  to close it.
* **Keeps up with you.** Pin, unpin, minimize or close a window and the collage
  re-flows to fit.
* **Minimized windows.** "Include minimized windows" gives a minimized window
  its own tile, shows it in the panel and brings it back when you arrange. If it
  is off, a minimized window leaves the layout. "Re-flow when a window is
  minimized" then decides what the others do: rearrange into the layout for the
  smaller number of windows (on), or stay where they are and leave the tile
  empty until the window returns (off).

**Limits of the collage**
* At most 12 windows are tiled. It needs at least two.
* The collage fills the monitor the pill is on. Pinned windows on other monitors
  are not moved.
* A window with a minimum size larger than its tile is centered in the tile, so
  it can overlap a neighbour a little. Windows that cannot be resized are
  centered at their own size.
* Windows running as administrator are skipped.
* While a collage is arranged, saved positions are not updated, and clicking or
  cycling to a window does not change its place in the list.

## Settings reference
Everything below is in the mod settings. Defaults are shown in brackets.

### Pin button and pill
* **Show a pin button on windows** [on] - Adds the small pin button next to the
  minimize, maximize and close buttons. *Limits:* Windows has no way to add a
  real title-bar button to another program, so this is a small overlay placed
  where the standard buttons usually are. Apps with their own custom title bar
  can put the overlay in the wrong spot. It hides for minimized, full-screen and
  very narrow windows, and never appears on windows running as administrator.
* **Windows without the pin button** [empty] - A list of exe names or window
  classes (for example `chrome.exe;WindowsTerminal`), separated by commas or
  semicolons, that should not get the pin button. Not case sensitive. *Limits:*
  it only hides the button. You can still pin those windows with the hotkey or
  from the pill.
* **Show the pill automatically** [on] - The pill appears by itself when two or
  more windows are pinned. If off, use the show or hide hotkey. *Limits:* the
  pill never shows for fewer than two pinned windows.
* **Screen edge** [right] - The left or right edge of the screen. The vertical
  position is set by dragging.
* **Show the pill on** [main monitor] - Always the main monitor, or the monitor
  of the window you are using. *Limits:* when following your window the pill
  waits about a third of a second before moving, so a quick Alt+Tab does not make
  it hop. It hides while a full-screen app is active on its monitor.
* **Open the pill by** [hovering the expand button] - Hover shows a small
  expand button above the dots, and resting the cursor on it opens the pill. The
  dots stay free for the mouse wheel. Click only opens it when you click.
  *Limits:* in hover mode, scrolling on the button cancels the opening for a
  moment so the wheel keeps cycling.
* **Close the pill by itself** [on] - Collapses the pill after you stop using
  it. If off, it stays open until you click the arrow. *Limits:* it never closes
  while you are dragging or while the quick menu is open.
* **Close delay for click mode** [4 seconds, 1 to 60] - How long to wait before
  closing when you opened the pill by clicking. In hover mode the pill closes
  shortly after the cursor leaves, whatever this says.
* **Clicked windows move to the top of the list** [on] - Bringing a pinned
  window forward also makes it first in the list. Turn it off to keep exactly the
  order you set by dragging. *Limits:* ignored while a collage is arranged,
  because the order decides each window's tile.
* **How to list pinned windows** [icon and name] - A compact icon-and-name list,
  or names with a small preview.
* **Window previews** [live] - Used when the list shows previews. Live is
  smooth but uses a little more power. Snapshots refresh about every four
  seconds. Off shows icons only. *Limits:* minimized windows always show their
  icon. Some windows (for example games or video players) can show blank
  previews, and snapshots can be blank for windows that draw on the GPU.

### Look and feel
* **Color theme** [follow Windows] - Follow your Windows setting, Glass (dark)
  or Light.
* **Smooth animations** [on] - Slides, springs and fades. Turn off for instant
  changes. Windows' own "reduce animations" setting is always respected.
* **Glass blur effect** [on] - Blurs what is behind the pill like frosted glass.
  *Limits:* it turns itself off, and a solid color is used instead, when Windows
  has "Transparency effects" turned off or Energy saver is on. It needs a
  recent Windows 10 or Windows 11.
* **Glass tint strength** [60, 5 to 95] - How much color is laid over the glass.
  Lower is clearer, higher is more solid and easier to read over busy
  backgrounds.
* **Extra blur** [0, 0 to 100] - Adds more blur on top of Windows' own. 0 keeps
  the standard Windows blur. *Limits:* needs glass. If Windows refuses the
  effect, the standard blur is used and the Windhawk log says so.
* **Glass color boost** [100, 100 to 200] - Makes the colors showing through the
  glass more vivid. 100 is natural.
* **Soft shadow** [on] - A gentle shadow around the pill, menu and panel.
  *Limits:* drawn with the glass, so it disappears when glass is off.

### Remembering windows
* **Remember where windows were** [on] - Saves each window's position, size,
  maximized state, monitor and pinned state so they can be restored later.
  *Limits:* windows are matched by program, window class and a hash of the
  title. If two windows look the same and could be confused, WindowStack does not
  guess. Positions are saved in pixels and are not rescaled if you move between
  monitors with different scaling. Saving pauses for a few seconds after a
  monitor or power change, so unplugging a screen does not overwrite your
  layout. About the last 400 windows are kept. Windows running as administrator
  are not saved. Only hashes of titles are stored, never the titles.
* **Put windows back where they were** [off] - When an app opens, move it back
  to its saved spot. *Limits:* off by default because moving a window right
  after it opens can look like a jump. It only affects windows that open after
  WindowStack started, and it only does this once per window. Windows that
  cannot be resized are moved but not resized. If a saved monitor is gone, the
  window is placed on a visible part of your main screen.
* **Restore maximized windows** [on] - Reopen windows maximized if they were
  maximized last time. The window is placed first and then maximized, so it
  maximizes on the right monitor.
* **Restore pinned windows** [on] - Pin windows again automatically, in the
  same order, if they were pinned last time. *Limits:* when the mod is turned off
  or reloaded, windows are unpinned, and pinned again when it starts.
* **Clear saved window positions** (quick menu) - Forgets all saved positions,
  writes the change straight away and shows a message. What is pinned right now
  stays pinned. Windows that are open start being remembered again the next time
  you move or resize them.

### Collage
* **Space between tiled windows** [8 pixels, 0 to 40] - The gap around and
  between windows. The dividers sit in this gap. It scales with display scaling.
* **Include minimized windows in the collage** [off] - Minimized pinned windows
  keep a tile and show in the panel (dimmed, marked Minimized). They are brought
  back when you arrange, and minimized again when you go back to normal if they
  were minimized before.
* **Re-flow the collage when a window is minimized** [on] - When a window in the
  collage is minimized, the others rearrange into the layout for the smaller
  number of windows. If off, the others stay put and its tile stays empty until
  it returns. *Limits:* only applies when minimized windows are not included.

### Hotkeys
* **Hotkey - show or hide the pill** [Ctrl+Alt+Shift+W]
* **Hotkey - pin or unpin the active window** [Ctrl+Alt+Shift+P] - *Limits:*
  it does nothing on the taskbar, desktop and similar shell windows, and shows a
  message for windows running as administrator.
* **Hotkey - next pinned window** [empty] and **previous pinned window** [empty]
  - Cycle with the keyboard. Repeated presses within about two seconds walk
  through the list in order, even though each selected window moves to the top.
* **Hotkey - arrange in a collage, or back to normal** [Ctrl+Alt+Shift+C]
* **Hotkey - open the collage panel** [Ctrl+Alt+Shift+L]
* **Hotkey - next collage layout** [empty] - Steps through the layouts for your
  current number of pinned windows, and arranges them if they are not arranged
  yet.

## Good to know
* Windows that run **as administrator** cannot be pinned, moved or tiled.
  Windows blocks this on purpose, and you will see a short message if you try.
* Some apps draw their own title bar. The pin button is placed where the
  standard buttons usually are. If it covers the app's own buttons, add the
  app's exe name to "Windows without the pin button", or use the hotkey or the
  pill instead.
* The pill hides itself while a full-screen app is active on its monitor.
* Quick settings you change from the pill's gear menu win over the same setting
  in Windhawk until you change that setting in Windhawk again.
* Your saved positions and choices live in Windhawk's per-mod storage folder,
  which Windhawk removes when you uninstall the mod. Only hashes of window
  titles are stored there, never the titles themselves.

## Troubleshooting
* **No glass, just a flat color** - check Windows Settings > Personalization >
  Colors > Transparency effects, and that "Glass blur effect" is on in the mod
  settings. The Windhawk log says why glass could not start.
* **A window will not pin** - it is probably running as administrator.
* **A hotkey does nothing** - another program may already own it. Pick a
  different combination.
* **Tiled windows overlap a little** - the app has a minimum size larger than
  its tile. Choose a layout with bigger tiles or pin fewer windows.
* **Windows did not go back to their places** - turn on "Put windows back where
  they were". It is off by default.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- pinOverlay: true
  $name: Show a pin button on windows
  $description: Adds a small pin button next to the minimize, maximize and close
    buttons. Click it to keep that window on top.
- excludePinButton: ""
  $name: Windows without the pin button
  $description: Apps that draw their own title bar can put their own buttons
    where the pin button would appear. List exe names or window classes here to
    hide the pin button for them, separated by commas or semicolons. Example
    chrome.exe;WindowsTerminal. Leave empty to show it everywhere.
- autoShowPill: true
  $name: Show the pill automatically
  $description: The pill appears by itself once two or more windows are pinned.
    If off, use the show or hide hotkey instead.
- positionMemory: true
  $name: Remember where windows were
  $description: Saves where each window is, so WindowStack can put it back the
    next time it opens.
- displayMode: icon
  $name: How to list pinned windows
  $description: Choose a compact list of icons and names, or names with a small
    preview of each window.
  $options:
  - icon: Icon and application name
  - thumb: Application name and thumbnail
- theme: system
  $name: Color theme
  $description: Follow your Windows setting, or force the pill to dark or light.
  $options:
  - system: Follow Windows
  - dark: Glass (dark)
  - light: Light
- animations: true
  $name: Smooth animations
  $description: Slides, springs and fades. Turn off for instant changes.
    Windows' "reduce animations" setting is always respected.
- blur: true
  $name: Glass blur effect
  $description: Blurs what is behind the pill like frosted glass. If off, or if
    Windows has transparency effects turned off, a solid color is used instead.
- opacity: 60
  $name: Glass tint strength (5 to 95)
  $description: How much color is laid over the glass. Lower is clearer, higher
    is more solid and easier to read over busy backgrounds.
- blurStrength: 0
  $name: Extra blur (0 to 100)
  $description: Adds more blur on top of Windows' own. 0 keeps the standard
    Windows blur.
- glassSaturation: 100
  $name: Glass color boost (100 to 200)
  $description: Makes the colors showing through the glass more vivid. 100 is
    natural.
- shadow: true
  $name: Soft shadow
  $description: A gentle shadow around the pill and its menu so they lift off
    the desktop.
- pillSide: right
  $name: Screen edge
  $description: Which side of the screen the pill sits on.
  $options:
  - left: Left edge
  - right: Right edge
- pillMonitor: primary
  $name: Show the pill on
  $description: Always on your main monitor, or follow the monitor you are
    working on. When following, the pill moves after you stay on another monitor
    for a moment.
  $options:
  - primary: Main monitor
  - active: Monitor of the active window
- expandMode: hover
  $name: Open the pill by
  $description: Hover shows a small expand button above the dots; rest the
    cursor on it to open the pill. The dots stay free for the mouse wheel. Click
    only opens the pill when you click it.
  $options:
  - hover: Hovering the expand button
  - click: Clicking only
- autoCollapse: true
  $name: Close the pill by itself
  $description: Collapses the pill back to its handle after you stop using it.
    If off, it stays open until you close it with the arrow.
- autoCollapseSeconds: 4
  $name: Close delay for click mode (1 to 60 seconds)
  $description: How long to wait before closing when the pill was opened by
    clicking. In hover mode it closes shortly after the cursor leaves.
- activateReorders: true
  $name: Clicked windows move to the top of the list
  $description: When you bring a pinned window forward, it also becomes first in
    the list. Turn off to keep exactly the order you set by dragging.
- thumbnails: live
  $name: Window previews
  $description: Used when the list shows previews. Live is smooth but uses a
    little more power. Snapshots refresh every few seconds, and off shows icons
    only.
  $options:
  - live: Live previews
  - static: Snapshots
  - off: Off
- restorePositions: false
  $name: Put windows back where they were
  $description: When an app opens, move it back to its saved spot. Off by
    default because the move can look like a jump.
- restoreMaximized: true
  $name: Restore maximized windows
  $description: Reopen windows maximized if they were maximized last time.
- restorePinned: true
  $name: Restore pinned windows
  $description: Pin windows again automatically if they were pinned last time,
    in the same order.
- collageGap: 8
  $name: Space between tiled windows (0 to 40 pixels)
  $description: The gap left around and between windows when they are arranged
    in a collage. The dividers sit in this gap.
- collageIncludeMinimized: false
  $name: Include minimized windows in the collage
  $description: Minimized pinned windows keep a tile and show up in the collage panel. They are brought back when you arrange. If off, minimized windows are left out of the layout.
- collageReflow: true
  $name: Re-flow the collage when a window is minimized
  $description: When a window in the collage is minimized, the others rearrange into the layout for the smaller number of windows. If off, the others stay put and its tile stays empty until it returns. Only applies when minimized windows are not included.
- hotkeyTogglePill: Ctrl+Alt+Shift+W
  $name: Hotkey - show or hide the pill
  $description: Example Ctrl+Alt+Shift+W. Use Ctrl, Alt, Shift or Win plus a key
    (letters, numbers, F1 to F24, arrows, Home, End, PageUp, PageDown, Space,
    Tab). Leave empty to disable.
- hotkeyTogglePin: Ctrl+Alt+Shift+P
  $name: Hotkey - pin or unpin the active window
  $description: Pins the window you are using, or unpins it if it is already
    pinned. Leave empty to disable.
- hotkeyNext: ""
  $name: Hotkey - next pinned window
  $description: Brings the next pinned window to the front. Leave empty to
    disable.
- hotkeyPrev: ""
  $name: Hotkey - previous pinned window
  $description: Brings the previous pinned window to the front. Leave empty to
    disable.
- hotkeyCollage: Ctrl+Alt+Shift+C
  $name: Hotkey - arrange in a collage, or back to normal
  $description: Tiles your pinned windows in the chosen layout. Press it again
    to put every window back. Leave empty to disable.
- hotkeyCollagePanel: Ctrl+Alt+Shift+L
  $name: Hotkey - open the collage panel
  $description: Opens the panel where you choose a layout, swap windows and
    adjust sizes. Leave empty to disable.
- hotkeyCollageLayout: ""
  $name: Hotkey - next collage layout
  $description: Switches to the next layout for your current number of pinned
    windows, and arranges them if they are not arranged yet. Leave empty to
    disable.
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <sddl.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <windhawk_utils.h>
#include <memory>
#include <map>
#include <windows.h>
#include <windowsx.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include <unordered_map>
#include <vector>
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
#include <dispatcherqueue.h>
#undef GetCurrentTime
// Windows.UI.Composition: the compositor that draws the glass (see the Glass
// section).
#include <gdiplus.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.h>
namespace gp = Gdiplus;

// The mod's own image, used for window classes and hooks so they are tied to
// this module rather than to windhawk.exe.
EXTERN_C IMAGE_DOS_HEADER __ImageBase;

// ===================================================================
// Constants, small helpers
// ===================================================================
enum : UINT { WM_WS_RELOAD = WM_APP + 1, WM_WS_QUIT, WM_WS_WHEEL };
enum : UINT_PTR {
    T_RECONCILE = 1,
    T_ANIM = 2,
    T_PENDING = 3,
    T_ZCHECK = 4
};  // controller timers
enum { HK_PILL = 1, HK_PIN, HK_NEXT, HK_PREV, HK_COLL, HK_PANEL, HK_COLLNEXT };
enum {
    DWA_TRANSITIONS_OFF = 3,
    DWA_CAPTION_BTN_BOUNDS = 5,
    DWA_FRAME_BOUNDS = 9,
    DWA_CLOAKED = 14,
    DWA_DARK = 20
};

static inline int imin(int a, int b) {
    return a < b ? a : b;
}
static inline int imax(int a, int b) {
    return a > b ? a : b;
}
static inline int iclamp(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
static inline float Clamp01(float v) {
    return v < 0 ? 0 : (v > 1 ? 1 : v);
}
static inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}
static inline float Ease(float t) {
    t = Clamp01(t);
    float u = 1 - t;
    return 1 - u * u * u;
}

static std::string ToUtf8(const std::wstring& s) {
    if (s.empty())
        return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0,
                                nullptr, nullptr);
    std::string o(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), &o[0], n, nullptr,
                        nullptr);
    return o;
}
static std::wstring FromUtf8(const std::string& s) {
    if (s.empty())
        return {};
    int n =
        MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring o(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &o[0], n);
    return o;
}
static std::wstring Lower(std::wstring s) {
    for (auto& c : s)
        c = (wchar_t)towlower(c);
    return s;
}
static gp::Color C(int a, int r, int g, int b) {
    return gp::Color((BYTE)a, (BYTE)r, (BYTE)g, (BYTE)b);
}
static gp::Color Ca(gp::Color c, float a) {
    return gp::Color((BYTE)(c.GetA() * Clamp01(a)), c.GetR(), c.GetG(),
                     c.GetB());
}

// ===================================================================
// Settings (Windhawk schema + quick-menu overrides stored in the state file)
// ===================================================================
struct Cfg {
    bool pinOverlay = true, autoShow = true, posMemory = true;
    bool thumbMode = false;
    int theme = 0;  // 0 system, 1 dark, 2 light
    int opacity = 60;
    bool blur = true, anim = true, shadow = true;
    int blurStrength = 0, glassSat = 100, pillMon = 0;
    bool sideRight = true, hoverExpand = true, autoCollapse = true;
    int collapseSec = 2;
    bool activateReorders = true;
    int thumbs = 0;  // 0 live, 1 static, 2 off
    bool restorePos = false, restoreMax = true, restorePin = true;
    std::vector<std::wstring> pinExclude;
    int collageGap = 8;
    bool colIncludeMin = false, colReflow = true;
    std::wstring hk[7];
};
static Cfg g_cfg;
static std::unordered_map<std::wstring, std::wstring>
    g_prefs;  // user overrides from the quick menu
static std::unordered_map<std::wstring, std::wstring>
    g_schemaSnap;  // last schema values (to drop stale overrides)

static std::wstring GetStr(const wchar_t* name) {
    return WindhawkUtils::StringSetting::make(name).get();
}
static std::vector<std::wstring> SplitList(const std::wstring& s) {
    std::vector<std::wstring> out;
    size_t p = 0;
    while (p <= s.size()) {
        size_t q = s.find_first_of(L",;\n", p);
        if (q == std::wstring::npos)
            q = s.size();
        size_t a = p, b = q;
        while (a < b && (s[a] == L' ' || s[a] == L'\t' || s[a] == L'\r'))
            a++;
        while (b > a &&
               (s[b - 1] == L' ' || s[b - 1] == L'\t' || s[b - 1] == L'\r'))
            b--;
        if (b > a)
            out.push_back(Lower(s.substr(a, b - a)));
        if (q == s.size())
            break;
        p = q + 1;
    }
    return out;
}

// Window titles can contain document names and private-browsing page titles, so
// only an irreversible hash is written to disk. Matching compares the hashes,
// which keeps the same behavior without storing the text.
static uint64_t HashTitle(const std::wstring& s) {
    if (s.empty())
        return 0;
    uint64_t h = 14695981039346656037ULL;
    for (wchar_t c : s) {
        h ^= (uint64_t)(unsigned short)c;
        h *= 1099511628211ULL;
    }
    return h;
}
static std::wstring Hex64(uint64_t v) {
    wchar_t b[24];
    swprintf(b, 24, L"%016llx", (unsigned long long)v);
    return b;
}
static uint64_t ParseHex64(const std::wstring& s) {
    return s.empty() ? 0 : wcstoull(s.c_str(), nullptr, 16);
}

// ===================================================================
// Persistent store: JSON Lines (one flat JSON object per line), atomic writes
// ===================================================================
struct Rec {
    std::wstring exe, cls, monDev;
    uint64_t titleHash = 0, suffixHash = 0;
    int rx = 0, ry = 0, w = 0,
        h = 0;  // normal rect, relative to the monitor origin
    int monW = 0, monH = 0;
    bool maximized = false, pinned = false;
    int order = 0;
    long long ts = 0;
    HWND owner =
        nullptr;  // runtime only: window currently claiming this record
};
static std::vector<Rec> g_recs;
static bool g_storeDirty = false;
static DWORD g_storeDirtyTick = 0;

typedef std::vector<std::pair<std::wstring, std::wstring>> KV;
static void JsonEsc(std::string& out, const std::wstring& v) {
    for (unsigned char c : ToUtf8(v)) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += (char)c;
        } else if (c < 0x20) {
            char b[8];
            snprintf(b, sizeof b, "\\u%04x", c);
            out += b;
        } else
            out += (char)c;
    }
}
static std::string JsonLine(const KV& kv) {
    std::string o = "{";
    for (size_t i = 0; i < kv.size(); i++) {
        if (i)
            o += ',';
        o += '"';
        o += ToUtf8(kv[i].first);
        o += "\":\"";
        JsonEsc(o, kv[i].second);
        o += '"';
    }
    return o + "}";
}
// Parses one flat object whose values are all strings (the only thing we
// write).
static bool JsonParseLine(const std::string& s, KV& kv) {
    size_t i = 0, n = s.size();
    auto skip = [&] {
        while (i < n && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r'))
            i++;
    };
    auto rd = [&](std::string& out) -> bool {
        if (i >= n || s[i] != '"')
            return false;
        i++;
        while (i < n && s[i] != '"') {
            if (s[i] == '\\' && i + 1 < n) {
                i++;
                if (s[i] == 'u' && i + 4 < n) {
                    unsigned v = (unsigned)strtoul(s.substr(i + 1, 4).c_str(),
                                                   nullptr, 16);
                    out += (char)(v < 0x80 ? v : '?');
                    i += 4;
                } else
                    out += s[i];
                i++;
            } else
                out += s[i++];
        }
        if (i >= n)
            return false;
        i++;
        return true;
    };
    skip();
    if (i >= n || s[i] != '{')
        return false;
    i++;
    for (;;) {
        skip();
        if (i < n && s[i] == '}')
            return true;
        std::string k, v;
        if (!rd(k))
            return false;
        skip();
        if (i >= n || s[i] != ':')
            return false;
        i++;
        skip();
        if (!rd(v))
            return false;
        kv.push_back({FromUtf8(k), FromUtf8(v)});
        skip();
        if (i < n && s[i] == ',')
            i++;
    }
}
static std::wstring KvGet(const KV& kv, const wchar_t* k) {
    for (auto& p : kv)
        if (p.first == k)
            return p.second;
    return L"";
}
static std::wstring StoreDir() {
    wchar_t b[MAX_PATH];
    if (!Wh_GetModStoragePath(b, ARRAYSIZE(b)))
        return L"";
    return b;
}
static std::wstring StoreFile() {
    std::wstring dir = StoreDir();
    if (dir.empty())
        return L"";
    std::wstring sid;
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        DWORD len = 0;
        GetTokenInformation(token, TokenUser, nullptr, 0, &len);
        if (len > 0) {
            std::vector<BYTE> buf(len);
            if (GetTokenInformation(token, TokenUser, buf.data(), len, &len)) {
                LPWSTR str = nullptr;
                if (ConvertSidToStringSidW(((TOKEN_USER*)buf.data())->User.Sid,
                                           &str)) {
                    sid = str;
                    LocalFree(str);
                }
            }
        }
        CloseHandle(token);
    }
    // Include the user SID so fast-user-switching sessions don't share state.
    // Fall back to a shared name only if the SID can't be read.
    std::wstring name =
        sid.empty() ? L"state.jsonl" : (L"state-" + sid + L".jsonl");
    return dir + L"\\" + name;
}
static void MarkDirty() {
    g_storeDirty = true;
    g_storeDirtyTick = GetTickCount();
}

static void LoadStore() {
    std::wstring path = StoreFile();
    if (path.empty())
        return;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return;
    LARGE_INTEGER sz{};
    GetFileSizeEx(f, &sz);
    std::string data;
    if (sz.QuadPart > 0 && sz.QuadPart < (16 << 20)) {
        data.resize((size_t)sz.QuadPart);
        DWORD got = 0;
        if (!ReadFile(f, &data[0], (DWORD)data.size(), &got, nullptr))
            got = 0;
        data.resize(got);
    }
    CloseHandle(f);
    size_t pos = 0;
    while (pos < data.size()) {
        size_t e = data.find('\n', pos);
        if (e == std::string::npos)
            e = data.size();
        std::string line = data.substr(pos, e - pos);
        pos = e + 1;
        KV kv;
        if (!JsonParseLine(line, kv))
            continue;  // a corrupt line only loses itself
        std::wstring t = KvGet(kv, L"t");
        if (t == L"pref")
            g_prefs[KvGet(kv, L"k")] = KvGet(kv, L"v");
        else if (t == L"win") {
            Rec r;
            r.exe = KvGet(kv, L"exe");
            r.cls = KvGet(kv, L"cls");
            r.titleHash = ParseHex64(KvGet(kv, L"th"));
            r.suffixHash = ParseHex64(KvGet(kv, L"hs"));
            r.monDev = KvGet(kv, L"mon");
            r.rx = _wtoi(KvGet(kv, L"rx").c_str());
            r.ry = _wtoi(KvGet(kv, L"ry").c_str());
            r.w = _wtoi(KvGet(kv, L"w").c_str());
            r.h = _wtoi(KvGet(kv, L"h").c_str());
            r.monW = _wtoi(KvGet(kv, L"mw").c_str());
            r.monH = _wtoi(KvGet(kv, L"mh").c_str());
            r.maximized = KvGet(kv, L"max") == L"1";
            r.pinned = KvGet(kv, L"pin") == L"1";
            r.order = _wtoi(KvGet(kv, L"ord").c_str());
            r.ts = _wtoi64(KvGet(kv, L"ts").c_str());
            if (!r.exe.empty() && r.w > 0 && r.h > 0)
                g_recs.push_back(r);
            else if (!r.exe.empty() && r.pinned)
                g_recs.push_back(r);
        }
    }
}
static void SaveStore(bool force) {
    if (!g_storeDirty && !force)
        return;
    std::wstring fin = StoreFile();
    if (fin.empty())
        return;
    CreateDirectoryW(StoreDir().c_str(), nullptr);
    std::string out;
    for (auto& p : g_prefs)
        out += JsonLine({{L"t", L"pref"}, {L"k", p.first}, {L"v", p.second}}) +
               "\n";
    for (auto& r : g_recs) {
        out += JsonLine({{L"t", L"win"},
                         {L"exe", r.exe},
                         {L"cls", r.cls},
                         {L"th", Hex64(r.titleHash)},
                         {L"hs", Hex64(r.suffixHash)},
                         {L"mon", r.monDev},
                         {L"rx", std::to_wstring(r.rx)},
                         {L"ry", std::to_wstring(r.ry)},
                         {L"w", std::to_wstring(r.w)},
                         {L"h", std::to_wstring(r.h)},
                         {L"mw", std::to_wstring(r.monW)},
                         {L"mh", std::to_wstring(r.monH)},
                         {L"max", r.maximized ? L"1" : L"0"},
                         {L"pin", r.pinned ? L"1" : L"0"},
                         {L"ord", std::to_wstring(r.order)},
                         {L"ts", std::to_wstring(r.ts)}}) +
               "\n";
    }
    // Write to a temp file, flush, then atomically replace: a crash never
    // leaves a half-written state file.
    std::wstring tmp = fin + L".tmp";
    HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return;
    DWORD wr = 0;
    bool ok = WriteFile(f, out.data(), (DWORD)out.size(), &wr, nullptr) &&
              wr == out.size() && FlushFileBuffers(f);
    CloseHandle(f);
    if (ok && MoveFileExW(tmp.c_str(), fin.c_str(),
                          MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        g_storeDirty = false;
    else
        DeleteFileW(tmp.c_str());
}

static void LoadSettings(bool fromWindhawk) {
    Cfg c;
    c.pinOverlay = Wh_GetIntSetting(L"pinOverlay") != 0;
    c.pinExclude = SplitList(GetStr(L"excludePinButton"));
    c.autoShow = Wh_GetIntSetting(L"autoShowPill") != 0;
    c.posMemory = Wh_GetIntSetting(L"positionMemory") != 0;
    c.opacity = iclamp(Wh_GetIntSetting(L"opacity"), 5, 95);
    c.blur = Wh_GetIntSetting(L"blur") != 0;
    c.shadow = Wh_GetIntSetting(L"shadow") != 0;
    c.blurStrength = iclamp(Wh_GetIntSetting(L"blurStrength"), 0, 100);
    c.glassSat = iclamp(Wh_GetIntSetting(L"glassSaturation"), 100, 200);
    c.anim = Wh_GetIntSetting(L"animations") != 0;
    c.autoCollapse = Wh_GetIntSetting(L"autoCollapse") != 0;
    c.collapseSec = iclamp(Wh_GetIntSetting(L"autoCollapseSeconds"), 1, 60);
    c.activateReorders = Wh_GetIntSetting(L"activateReorders") != 0;
    c.restorePos = Wh_GetIntSetting(L"restorePositions") != 0;
    c.restoreMax = Wh_GetIntSetting(L"restoreMaximized") != 0;
    c.restorePin = Wh_GetIntSetting(L"restorePinned") != 0;
    c.hk[0] = GetStr(L"hotkeyTogglePill");
    c.hk[1] = GetStr(L"hotkeyTogglePin");
    c.hk[2] = GetStr(L"hotkeyNext");
    c.hk[3] = GetStr(L"hotkeyPrev");
    c.hk[4] = GetStr(L"hotkeyCollage");
    c.hk[5] = GetStr(L"hotkeyCollagePanel");
    c.hk[6] = GetStr(L"hotkeyCollageLayout");
    c.collageGap = iclamp(Wh_GetIntSetting(L"collageGap"), 0, 40);
    // Yes/no options that the gear menu can override, like the choice lists below.
    auto resolveBool = [&](const wchar_t* key) {
        std::wstring v = Wh_GetIntSetting(key) != 0 ? L"1" : L"0";
        if (fromWindhawk && g_schemaSnap.count(key) && g_schemaSnap[key] != v) {
            g_prefs.erase(key);
            MarkDirty();
        }
        g_schemaSnap[key] = v;
        if (g_prefs.count(key))
            v = g_prefs[key];
        return v == L"1";
    };
    c.colIncludeMin = resolveBool(L"collageIncludeMinimized");
    c.colReflow = resolveBool(L"collageReflow");
    const wchar_t* keys[6] = {L"displayMode", L"pillSide",   L"theme",
                              L"pillMonitor", L"expandMode", L"thumbnails"};
    std::wstring val[6] = {GetStr(keys[0]), GetStr(keys[1]), GetStr(keys[2]),
                           GetStr(keys[3]), GetStr(keys[4]), GetStr(keys[5])};
    for (int i = 0; i < 6; i++) {
        // If the user changed the value in Windhawk's settings, that wins over
        // an older quick-menu override.
        if (fromWindhawk && g_schemaSnap.count(keys[i]) &&
            g_schemaSnap[keys[i]] != val[i]) {
            g_prefs.erase(keys[i]);
            MarkDirty();
        }
        g_schemaSnap[keys[i]] = val[i];
        if (g_prefs.count(keys[i]))
            val[i] = g_prefs[keys[i]];
    }
    c.thumbMode = val[0] == L"thumb";
    c.sideRight = val[1] != L"left";
    c.theme = val[2] == L"dark" ? 1 : (val[2] == L"light" ? 2 : 0);
    c.pillMon = val[3] == L"active" ? 1 : 0;
    c.hoverExpand = val[4] == L"hover";
    c.thumbs = val[5] == L"static" ? 1 : (val[5] == L"off" ? 2 : 0);
    g_cfg = c;
}
static void SetPref(const wchar_t* k, const wchar_t* v) {
    g_prefs[k] = v;
    MarkDirty();
}

// ===================================================================
// Forward declarations & global state
// ===================================================================
struct Win;
static Win* FindWin(HWND h);
static void OnPinnedChanged();
static void UpdateOverlay(Win* w);
static void UpdateAllOverlays();
static void KickAnim();
struct Glass;
static bool PinWindow(HWND h, bool pin, bool restoring);
static void RefreshRows();
static void PillApply();
static void PillInvalidate();
static void UpdatePillTarget();
static void RaiseOwn();
static void ApplyZOrder();
static void ThumbDropAll();
static void UpdateThumbs();
static void HideToast();
static void ShowToast(const std::wstring& text,
                      gp::Image* icon,
                      RECT anchor,
                      int placement,
                      DWORD durMs);
static void CycleStep(int dir);
static void ApplySettings();
static void RegisterHotkeys();
static bool MenuStep(double dt);
static void CloseMenu();
static bool PanelStep(double dt);
static bool IsPanelOpen();
static bool CollageStep(double dt);
static void ToggleCollage();
static void TogglePanel();
static void CollageSync();
static void CollageRaise(int stage);
static void CollageOnMoveEnd(HWND h);
static void CollageAbort();
static void CollageNextLayout(int dir);
static bool g_collageOn = false;  // a collage is arranged: position memory
                                  // pauses, clicks do not reorder

static HWND g_ctl = nullptr;
static HANDLE g_thread = nullptr, g_stopEvent = nullptr;
static HINSTANCE g_inst = nullptr;
static float g_scale = 1.0f;
static bool g_sysLight = false, g_blurSupported = false,
            g_reducedMotion = false;
static DWORD g_noCaptureUntil = 0;
static gp::FontFamily* g_ffText = nullptr;
static gp::FontFamily* g_ffIcon = nullptr;
static ULONG_PTR g_gdipToken = 0;
static int Sc(float v) {
    return (int)lroundf(v * g_scale);
}

static void ToastAtCursor(const std::wstring& text);

// ===================================================================
// Canvas: 32-bit premultiplied DIB + GDI+ Graphics (per-pixel alpha drawing)
// ===================================================================
struct Canvas {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr, old = nullptr;
    void* bits = nullptr;
    int w = 0, h = 0;
    gp::Bitmap* gb = nullptr;
    gp::Graphics* g = nullptr;
    void Free() {
        delete g;
        g = nullptr;
        delete gb;
        gb = nullptr;
        if (dc) {
            if (old)
                SelectObject(dc, old);
            DeleteObject(bmp);
            DeleteDC(dc);
        }
        dc = nullptr;
        bmp = nullptr;
        old = nullptr;
        bits = nullptr;
        w = h = 0;
    }
    ~Canvas() { Free(); }
    bool Ensure(int W, int H, bool exact) {
        W = imax(W, 1);
        H = imax(H, 1);
        if (bmp && (exact ? (W == w && H == h) : (W <= w && H <= h)))
            return true;
        if (!exact) {
            W = imax(W, w);
            H = imax(H, h);
        }
        Free();
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = W;
        bi.bmiHeader.biHeight = -H;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bmp)
            return false;
        dc = CreateCompatibleDC(nullptr);
        old = (HBITMAP)SelectObject(dc, bmp);
        gb = new gp::Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        g = new gp::Graphics(gb);
        g->SetSmoothingMode(gp::SmoothingModeAntiAlias);
        g->SetPixelOffsetMode(gp::PixelOffsetModeHighQuality);
        g->SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);
        g->SetTextRenderingHint(
            gp::TextRenderingHintAntiAlias);  // grayscale AA: correct on alpha
                                              // surfaces
        w = W;
        h = H;
        return true;
    }
    void Clear(int W, int H) {
        g->SetClip(gp::Rect(0, 0, W, H));
        g->Clear(gp::Color(0, 0, 0, 0));
        g->ResetClip();
    }
};

static void RoundPath(gp::GraphicsPath& p,
                      float x,
                      float y,
                      float w,
                      float h,
                      float r) {
    if (r > w / 2)
        r = w / 2;
    if (r > h / 2)
        r = h / 2;
    float d = r * 2;
    if (d < 0.5f) {
        p.AddRectangle(gp::RectF(x, y, w, h));
        return;
    }
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}
static void FillRound(gp::Graphics& g,
                      gp::Color c,
                      float x,
                      float y,
                      float w,
                      float h,
                      float r) {
    gp::GraphicsPath p;
    RoundPath(p, x, y, w, h, r);
    gp::SolidBrush b(c);
    g.FillPath(&b, &p);
}
static void StrokeRound(gp::Graphics& g,
                        gp::Color c,
                        float x,
                        float y,
                        float w,
                        float h,
                        float r,
                        float t = 1.f) {
    gp::GraphicsPath p;
    RoundPath(p, x, y, w, h, r);
    gp::Pen pen(c, t);
    g.DrawPath(&pen, &p);
}
static void DrawTxt(gp::Graphics& g,
                    const std::wstring& s,
                    float px,
                    bool bold,
                    gp::Color col,
                    gp::RectF r,
                    gp::StringAlignment al = gp::StringAlignmentNear) {
    if (s.empty())
        return;
    gp::Font f(g_ffText, px, bold ? gp::FontStyleBold : gp::FontStyleRegular,
               gp::UnitPixel);
    gp::StringFormat sf;
    sf.SetAlignment(al);
    sf.SetLineAlignment(gp::StringAlignmentCenter);
    sf.SetFormatFlags(gp::StringFormatFlagsNoWrap);
    sf.SetTrimming(gp::StringTrimmingEllipsisCharacter);
    gp::SolidBrush b(col);
    g.DrawString(s.c_str(), (INT)s.size(), &f, r, &sf, &b);
}
static void DrawGlyph(gp::Graphics& g,
                      wchar_t glyph,
                      float px,
                      gp::Color col,
                      gp::RectF r) {
    gp::Font f(g_ffIcon, px, gp::FontStyleRegular, gp::UnitPixel);
    gp::StringFormat sf;
    sf.SetAlignment(gp::StringAlignmentCenter);
    sf.SetLineAlignment(gp::StringAlignmentCenter);
    sf.SetFormatFlags(gp::StringFormatFlagsNoWrap);
    gp::SolidBrush b(col);
    wchar_t s[2] = {glyph, 0};
    g.DrawString(s, 1, &f, r, &sf, &b);
}
static void DrawIconImg(gp::Graphics& g,
                        gp::Image* img,
                        gp::Rect dst,
                        float alpha) {
    if (!img)
        return;
    gp::ColorMatrix cm = {{{1, 0, 0, 0, 0},
                           {0, 1, 0, 0, 0},
                           {0, 0, 1, 0, 0},
                           {0, 0, 0, alpha, 0},
                           {0, 0, 0, 0, 1}}};
    gp::ImageAttributes ia;
    ia.SetColorMatrix(&cm);
    g.DrawImage(img, dst, 0, 0, (INT)img->GetWidth(), (INT)img->GetHeight(),
                gp::UnitPixel, &ia);
}

// ===================================================================
// Theme & acrylic
// ===================================================================
struct Theme {
    bool dark;
    gp::Color fg, muted, hover, active, border, accent, solid;
    COLORREF tint;
};
static gp::Color AccentColor(bool dark) {
    DWORD c = 0;
    BOOL op = FALSE;
    if (FAILED(DwmGetColorizationColor(&c, &op)))
        c = 0xFF4CA6E8;
    int r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
    if (dark) {
        r = (r * 6 + 255 * 4) / 10;
        g = (g * 6 + 255 * 4) / 10;
        b = (b * 6 + 255 * 4) / 10;
    } else {
        r = r * 85 / 100;
        g = g * 85 / 100;
        b = b * 85 / 100;
    }
    return C(255, r, g, b);
}
static Theme CurTheme() {
    Theme t;
    t.dark = g_cfg.theme == 1 || (g_cfg.theme == 0 && !g_sysLight);
    if (t.dark) {
        t.fg = C(240, 255, 255, 255);
        t.muted = C(150, 255, 255, 255);
        t.hover = C(22, 255, 255, 255);
        t.active = C(40, 255, 255, 255);
        t.border = C(48, 255, 255, 255);
        t.solid = C(255, 36, 36, 38);
        t.tint = RGB(32, 32, 32);
    } else {
        t.fg = C(235, 0, 0, 0);
        t.muted = C(140, 0, 0, 0);
        t.hover = C(14, 0, 0, 0);
        t.active = C(28, 0, 0, 0);
        t.border = C(44, 0, 0, 0);
        t.solid = C(255, 243, 243, 245);
        t.tint = RGB(243, 243, 243);
    }
    t.accent = AccentColor(t.dark);
    return t;
}
static bool g_transparencyOn = true, g_energySaver = false,
            g_glassFailed = false;
static bool g_wheelRouting =
    true;  // Windows routes the wheel to the hovered window
// Glass shows only when enabled, supported, and Windows' own transparency
// effects / energy saver allow it.
static bool BlurActive() {
    return g_cfg.blur && g_blurSupported && g_transparencyOn &&
           !g_energySaver && !g_glassFailed;
}
// Modern 1px edge: bright at the top, fading toward the bottom (reads as light
// catching the glass).
static void StrokeEdge(gp::Graphics& g,
                       const Theme& th,
                       float x,
                       float y,
                       float w,
                       float h,
                       float r,
                       float a = 1.f) {
    gp::GraphicsPath p;
    RoundPath(p, x, y, w, h, r);
    gp::Color top = th.dark ? C(96, 255, 255, 255) : C(170, 255, 255, 255);
    gp::Color bot = th.dark ? C(28, 255, 255, 255) : C(52, 0, 0, 0);
    gp::LinearGradientBrush lg(gp::PointF(0, y), gp::PointF(0, y + h + 1),
                               Ca(top, a), Ca(bot, a));
    gp::Pen pen(&lg, 1.f);
    g.DrawPath(&pen, &p);
}

static void NoTransitions(HWND h) {
    BOOL v = TRUE;
    DwmSetWindowAttribute(h, DWA_TRANSITIONS_OFF, &v, sizeof v);
}

// ===================================================================
// Window information & eligibility
// ===================================================================
static std::wstring ClsOf(HWND h) {
    wchar_t b[256];
    int n = GetClassNameW(h, b, 256);
    return std::wstring(b, n > 0 ? n : 0);
}
static std::wstring TitleOf(HWND h) {
    int n = GetWindowTextLengthW(h);
    if (n <= 0)
        return L"";
    std::wstring s(n + 1, L'\0');
    int got = GetWindowTextW(h, &s[0], n + 1);
    s.resize(got > 0 ? got : 0);
    return s;
}
static bool IsCloaked(HWND h) {
    DWORD c = 0;
    return SUCCEEDED(DwmGetWindowAttribute(h, DWA_CLOAKED, &c, sizeof c)) && c;
}
static bool Blacklisted(const std::wstring& c) {
    static const wchar_t* bl[] = {L"Shell_TrayWnd",
                                  L"Shell_SecondaryTrayWnd",
                                  L"Progman",
                                  L"WorkerW",
                                  L"NotifyIconOverflowWindow",
                                  L"TopLevelWindowForOverflowXamlIsland",
                                  L"Windows.UI.Core.CoreWindow",
                                  L"XamlExplorerHostIslandWindow",
                                  L"ForegroundStaging",
                                  L"MultitaskingViewFrame",
                                  L"TaskListThumbnailWnd",
                                  L"TaskListOverlayWnd",
                                  L"#32768",
                                  L"tooltips_class32",
                                  L"Shell_InputSwitchTopLevelWindow"};
    if (c.compare(0, 11, L"WindowStack") == 0)
        return true;
    for (auto b : bl)
        if (c == b)
            return true;
    return false;
}
static bool IsEligible(HWND h) {
    if (!IsWindow(h) || !IsWindowVisible(h))
        return false;
    if (GetAncestor(h, GA_ROOT) != h || GetWindow(h, GW_OWNER))
        return false;
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE), st = GetWindowLongW(h, GWL_STYLE);
    if ((ex & WS_EX_TOOLWINDOW) ||
        ((ex & WS_EX_NOACTIVATE) && !(ex & WS_EX_APPWINDOW)))
        return false;
    if (st & WS_CHILD)
        return false;
    // Standard caption, or a resizable frame (custom-drawn title bars such as
    // Electron), or an explicit app window.
    if (!((st & WS_CAPTION) == WS_CAPTION || (st & WS_THICKFRAME) ||
          (ex & WS_EX_APPWINDOW)))
        return false;
    if (IsCloaked(h) || Blacklisted(ClsOf(h)))
        return false;
    if (!IsIconic(h)) {
        RECT r;
        GetWindowRect(h, &r);
        if (r.right - r.left < 160 || r.bottom - r.top < 80)
            return false;
    }
    return GetWindowTextLengthW(h) > 0;
}
static bool IsFullscreenWin(HWND h) {
    RECT r;
    if (!GetWindowRect(h, &r))
        return false;
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi))
        return false;
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
           r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

struct Win {
    HWND h = nullptr;
    DWORD pid = 0;
    std::wstring exe, cls, title, appName;
    int rec = -1;
    DWORD firstSeen = 0;
    bool initial = false, processed = false, pinned = false, noAccess = false;
    HWND ov = nullptr;
    gp::Bitmap* icon = nullptr;
    DWORD iconTick = 0;
    gp::Bitmap* snap = nullptr;
    DWORD snapTick = 0;
};
static std::unordered_map<HWND, Win*> g_wins;
static std::unordered_map<HWND, DWORD>
    g_ignore;  // negative cache for windows we cannot track
static std::vector<HWND> g_pinned;  // index 0 = top of the pinned stack
static Win* FindWin(HWND h) {
    auto it = g_wins.find(h);
    return it == g_wins.end() ? nullptr : it->second;
}

static std::unordered_map<std::wstring, std::wstring> g_nameCache;
// Windhawk 1.7.3 runs tool mods as 32-bit. Under WOW64, %windir%\System32 is
// redirected to SysWOW64, so the name or icon of a 64-bit-only tool would fall
// back to the file name or a generic icon. Map System32 paths to Sysnative
// instead of turning off file-system redirection on the thread (disabling
// redirection breaks DLL loading).
static std::wstring NativePath(const std::wstring& path) {
    BOOL wow64 = FALSE;
    WCHAR sys[MAX_PATH] = {}, win[MAX_PATH] = {};
    if (!IsWow64Process(GetCurrentProcess(), &wow64) || !wow64 ||
        !GetSystemDirectoryW(sys, ARRAYSIZE(sys)) ||
        !GetSystemWindowsDirectoryW(win, ARRAYSIZE(win)))
        return path;
    size_t n = wcslen(sys);
    if (path.size() <= n || _wcsnicmp(path.c_str(), sys, n) != 0 ||
        path[n] != L'\\')
        return path;
    return std::wstring(win) + L"\\Sysnative" + path.substr(n);
}
static std::wstring AppDisplayName(const Win* w) {
    std::wstring le = Lower(w->exe);
    if (le.size() >= 12 && le.compare(le.size() - 12, 12, L"explorer.exe") == 0)
        return L"File Explorer";
    if (le.empty() ||
        le.find(L"applicationframehost.exe") != std::wstring::npos)
        return w->title;
    auto it = g_nameCache.find(le);
    if (it != g_nameCache.end())
        return it->second;
    std::wstring name;
    std::wstring exePath = NativePath(w->exe);
    DWORD dummy = 0, sz = GetFileVersionInfoSizeW(exePath.c_str(), &dummy);
    if (sz) {
        std::vector<BYTE> buf(sz);
        if (GetFileVersionInfoW(exePath.c_str(), 0, sz, buf.data())) {
            struct LT {
                WORD l, c;
            };
            LT* tr = nullptr;
            UINT len = 0;
            if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                               (LPVOID*)&tr, &len) &&
                len >= sizeof(LT)) {
                wchar_t q[96];
                wchar_t* d = nullptr;
                UINT dl = 0;
                swprintf(q, 96, L"\\StringFileInfo\\%04x%04x\\FileDescription",
                         tr->l, tr->c);
                if (VerQueryValueW(buf.data(), q, (LPVOID*)&d, &dl) && d &&
                    dl > 1)
                    name = d;
            }
        }
    }
    if (name.empty()) {
        size_t s = w->exe.find_last_of(L'\\');
        name = w->exe.substr(s == std::wstring::npos ? 0 : s + 1);
        if (name.size() > 4)
            name.resize(name.size() - 4);
    }
    g_nameCache[le] = name;
    return name;
}
static bool FillProcInfo(Win* w) {
    GetWindowThreadProcessId(w->h, &w->pid);
    DWORD pid = w->pid;
    if (w->cls ==
        L"ApplicationFrameWindow") {  // packaged apps: identify the hosted app,
                                      // not the frame host
        HWND core = FindWindowExW(w->h, nullptr, L"Windows.UI.Core.CoreWindow",
                                  nullptr);
        DWORD p2 = 0;
        if (core)
            GetWindowThreadProcessId(core, &p2);
        if (p2)
            pid = p2;
    }
    HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hp)
        return false;
    wchar_t buf[2 * MAX_PATH];
    DWORD n = ARRAYSIZE(buf);
    bool ok = QueryFullProcessImageNameW(hp, 0, buf, &n) != 0;
    CloseHandle(hp);
    if (!ok)
        return false;
    w->exe = buf;
    // Elevated processes deny OpenProcessToken to a non-elevated Explorer: UIPI
    // would block SetWindowPos anyway.
    HANDLE hw = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, w->pid),
           tok = nullptr;
    if (hw) {
        if (!OpenProcessToken(hw, TOKEN_QUERY, &tok)) {
            if (GetLastError() == ERROR_ACCESS_DENIED)
                ok = false;
        } else
            CloseHandle(tok);
        CloseHandle(hw);
    }
    return ok;
}
// Gdiplus::Bitmap::FromHICON drops the alpha channel of 32-bpp icons, which
// leaves black or jagged edges. Drawing the icon into a zeroed 32-bpp DIB keeps
// the alpha and gives a premultiplied bitmap.
static gp::Bitmap* IconBitmap(HICON ic) {
    int w = GetSystemMetrics(SM_CXICON), h = GetSystemMetrics(SM_CYICON);
    if (w < 8 || h < 8)
        w = h = 32;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp)
        return nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, bmp);
    memset(bits, 0, (size_t)w * h * 4);
    DrawIconEx(dc, 0, 0, ic, w, h, 0, nullptr, DI_NORMAL);
    SelectObject(dc, old);
    DeleteDC(dc);
    // Detect mask-based icons (no alpha written).
    bool hasAlpha = false;
    const BYTE* p = (const BYTE*)bits;
    for (int i = 0, n = w * h; i < n; i++) {
        if (p[i * 4 + 3] != 0) {
            hasAlpha = true;
            break;
        }
    }
    gp::Bitmap* out = nullptr;
    if (hasAlpha) {
        // Pixels from DrawIconEx into a 32-bpp DIB are premultiplied.
        gp::Bitmap tmp(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        out = tmp.Clone(0, 0, w, h, PixelFormat32bppPARGB);
    } else {
        out = gp::Bitmap::FromHICON(ic);
    }
    DeleteObject(bmp);
    return out;
}
static gp::Bitmap* LoadIconBitmap(Win* w) {
    HICON ic = nullptr;
    DWORD_PTR r = 0;
    bool own = false;
    const WPARAM kinds[3] = {ICON_BIG, ICON_SMALL2, ICON_SMALL};
    for (WPARAM k : kinds) {
        r = 0;
        if (SendMessageTimeoutW(w->h, WM_GETICON, k, 0,
                                SMTO_ABORTIFHUNG | SMTO_BLOCK, 60, &r) &&
            r) {
            ic = (HICON)r;
            break;
        }
    }
    if (!ic)
        ic = (HICON)GetClassLongPtrW(w->h, GCLP_HICON);
    if (!ic)
        ic = (HICON)GetClassLongPtrW(w->h, GCLP_HICONSM);
    if (!ic) {
        std::wstring exePath = NativePath(w->exe);
        SHFILEINFOW sfi{};
        if (SHGetFileInfoW(exePath.c_str(), 0, &sfi, sizeof sfi,
                           SHGFI_ICON | SHGFI_LARGEICON)) {
            ic = sfi.hIcon;
            own = true;
        }
    }
    if (!ic)
        return nullptr;
    gp::Bitmap* b = IconBitmap(ic);
    if (own)
        DestroyIcon(ic);
    return b;
}
static gp::Bitmap* IconOf(Win* w) {
    DWORD now = GetTickCount();
    if (!w->icon || now - w->iconTick > 30000) {
        gp::Bitmap* b = LoadIconBitmap(w);
        if (b) {
            delete w->icon;
            w->icon = b;
        }
        w->iconTick = now;
    }
    return w->icon;
}

// ===================================================================
// Monitors & position memory
// ===================================================================
struct Mon {
    HMONITOR h;
    RECT rc, work;
    wchar_t dev[CCHDEVICENAME];
    bool primary;
};
static std::vector<Mon> g_mons;
static BOOL CALLBACK MonEnumProc(HMONITOR m, HDC, LPRECT, LPARAM lp) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    if (GetMonitorInfoW(m, &mi)) {
        Mon x{};
        x.h = m;
        x.rc = mi.rcMonitor;
        x.work = mi.rcWork;
        wcsncpy(x.dev, mi.szDevice, CCHDEVICENAME - 1);
        x.primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
        ((std::vector<Mon>*)lp)->push_back(x);
    }
    return TRUE;
}
static void RefreshMonitors() {
    g_mons.clear();
    EnumDisplayMonitors(nullptr, nullptr, MonEnumProc, (LPARAM)&g_mons);
}
static std::wstring TitleSuffix(const std::wstring& t) {
    size_t p = std::wstring::npos;
    for (const wchar_t* sep : {L" - ", L" \u2014 ", L" \u2013 "}) {
        size_t q = t.rfind(sep);
        if (q != std::wstring::npos && (p == std::wstring::npos || q > p))
            p = q;
    }
    return p == std::wstring::npos ? L"" : t.substr(p + 3);
}
// Identity = exe path + window class, then title. Weak matches are rejected
// when they would be ambiguous.
static int MatchRec(Win* w) {
    uint64_t th = HashTitle(w->title);
    uint64_t suf = HashTitle(TitleSuffix(w->title));
    int same = 0, best = -1, bestScore = 0, atBest = 0;
    long long bestTs = -1;
    for (size_t i = 0; i < g_recs.size(); i++) {
        Rec& r = g_recs[i];
        if (_wcsicmp(r.exe.c_str(), w->exe.c_str()) != 0 || r.cls != w->cls)
            continue;
        same++;
        if (r.owner)
            continue;
        int sc = 1;
        if (r.titleHash == th)
            sc = 3;
        else if (suf && r.suffixHash == suf)
            sc = 2;
        if (sc > bestScore) {
            bestScore = sc;
            best = (int)i;
            bestTs = r.ts;
            atBest = 1;
        } else if (sc == bestScore) {
            atBest++;
            if (r.ts > bestTs) {
                best = (int)i;
                bestTs = r.ts;
            }
        }
    }
    if (best < 0)
        return -1;
    if (bestScore == 3)
        return best;
    if (bestScore == 2 && atBest == 1)
        return best;
    if (bestScore == 1 && same == 1)
        return best;
    return -1;
}
static void CompactRecs() {
    const size_t cap = 400;
    std::vector<size_t> unc;
    size_t claimed = 0;
    for (size_t i = 0; i < g_recs.size(); i++) {
        if (g_recs[i].owner || g_recs[i].pinned)
            claimed++;
        else
            unc.push_back(i);
    }
    std::sort(unc.begin(), unc.end(),
              [](size_t a, size_t b) { return g_recs[a].ts > g_recs[b].ts; });
    size_t keepN = cap > claimed ? cap - claimed : 0;
    std::vector<bool> keep(g_recs.size(), false);
    for (size_t i = 0; i < g_recs.size(); i++)
        if (g_recs[i].owner || g_recs[i].pinned)
            keep[i] = true;
    for (size_t k = 0; k < unc.size() && k < keepN; k++)
        keep[unc[k]] = true;
    std::vector<Rec> nv;
    for (size_t i = 0; i < g_recs.size(); i++)
        if (keep[i])
            nv.push_back(g_recs[i]);
    g_recs.swap(nv);
    for (auto& p : g_wins)
        p.second->rec = -1;
    for (size_t i = 0; i < g_recs.size(); i++)
        if (g_recs[i].owner) {
            Win* w = FindWin(g_recs[i].owner);
            if (w)
                w->rec = (int)i;
        }
    MarkDirty();
}
static void EnsureRec(Win* w) {
    if (w->rec >= 0)
        return;
    Rec r;
    r.exe = w->exe;
    r.cls = w->cls;
    r.titleHash = HashTitle(w->title);
    r.suffixHash = HashTitle(TitleSuffix(w->title));
    r.owner = w->h;
    r.ts = (long long)time(nullptr);
    g_recs.push_back(r);
    w->rec = (int)g_recs.size() - 1;
    MarkDirty();
    if (g_recs.size() > 500)
        CompactRecs();
}
static void CaptureGeometry(Win* w) {
    if (!g_cfg.posMemory || w->rec < 0 || g_mons.empty() || g_collageOn)
        return;
    if (GetTickCount() < g_noCaptureUntil)
        return;  // monitor layout is changing: do not overwrite saved positions
    WINDOWPLACEMENT wp{};
    wp.length = sizeof wp;
    if (!GetWindowPlacement(w->h, &wp))
        return;
    // rcNormalPosition is in workspace coordinates: shift by the primary
    // monitor's taskbar offset to get screen coords.
    int ox = 0, oy = 0;
    for (auto& m : g_mons)
        if (m.primary) {
            ox = m.work.left - m.rc.left;
            oy = m.work.top - m.rc.top;
        }
    RECT n = wp.rcNormalPosition;
    OffsetRect(&n, ox, oy);
    if (n.right - n.left < 50 || n.bottom - n.top < 30)
        return;
    HMONITOR hm = MonitorFromRect(&n, MONITOR_DEFAULTTONEAREST);
    const Mon* mm = nullptr;
    for (auto& m : g_mons)
        if (m.h == hm)
            mm = &m;
    if (!mm)
        return;
    Rec& r = g_recs[w->rec];
    bool mx =
        wp.showCmd == SW_SHOWMAXIMIZED || (wp.flags & WPF_RESTORETOMAXIMIZED);
    int rx = n.left - mm->rc.left, ry = n.top - mm->rc.top,
        ww = n.right - n.left, hh = n.bottom - n.top;
    uint64_t th = HashTitle(w->title), sh = HashTitle(TitleSuffix(w->title));
    bool geometryChanged = rx != r.rx || ry != r.ry || ww != r.w || hh != r.h ||
                           mx != r.maximized || r.monDev != mm->dev;
    bool titleChanged = r.titleHash != th || r.suffixHash != sh;
    if (!geometryChanged && !titleChanged)
        return;
    r.titleHash = th;
    r.suffixHash = sh;
    if (!geometryChanged)
        return;  // title changes stay in memory; they are saved with the next
                 // geometry change
    r.rx = rx;
    r.ry = ry;
    r.w = ww;
    r.h = hh;
    r.maximized = mx;
    r.monDev = mm->dev;
    r.monW = mm->rc.right - mm->rc.left;
    r.monH = mm->rc.bottom - mm->rc.top;
    r.ts = (long long)time(nullptr);
    MarkDirty();
}
static void RestoreWindow(Win* w, const Rec& r) {
    if (r.w <= 0 || r.h <= 0 || !IsWindow(w->h) || IsIconic(w->h) ||
        g_mons.empty())
        return;
    const Mon* m = nullptr;
    for (auto& x : g_mons)
        if (!_wcsicmp(x.dev, r.monDev.c_str()))
            m = &x;
    bool found = m != nullptr;
    if (!m)
        for (auto& x : g_mons)
            if (x.primary)
                m = &x;
    if (!m)
        m = &g_mons[0];
    int ww = m->work.right - m->work.left, wh = m->work.bottom - m->work.top;
    int w2 = imin(r.w, ww), h2 = imin(r.h, wh);
    int x, y;
    if (found) {  // same monitor still present: keep the saved offset, but keep
                  // part of the window reachable
        x = iclamp(m->rc.left + r.rx, m->work.left - (w2 - 120),
                   m->work.right - 120);
        y = iclamp(m->rc.top + r.ry, m->work.top, m->work.bottom - 48);
    } else {  // monitor was disconnected: fall back to a fully visible spot on
              // the primary work area
        x = m->work.left + iclamp(r.rx, 0, imax(0, ww - w2));
        y = m->work.top + iclamp(r.ry, 0, imax(0, wh - h2));
    }
    LONG st = GetWindowLongW(w->h, GWL_STYLE);
    if (st & WS_MAXIMIZE)
        ShowWindow(w->h, SW_RESTORE);
    UINT fl = SWP_NOZORDER | SWP_NOACTIVATE;
    if (!(st & WS_THICKFRAME))
        fl |= SWP_NOSIZE;
    SetWindowPos(w->h, nullptr, x, y, w2, h2, fl);
    // Maximize *after* placing the normal rect so Windows maximizes on the
    // right monitor and remembers the rect.
    if (r.maximized && g_cfg.restoreMax)
        ShowWindow(w->h, SW_MAXIMIZE);
}
static void StartPending() {
    SetTimer(g_ctl, T_PENDING, 120, nullptr);
}
static void ProcessWin(Win* w) {
    w->processed = true;
    w->title = TitleOf(w->h);
    w->appName = AppDisplayName(w);
    if (!(g_cfg.posMemory || g_cfg.restorePin))
        return;
    int r = MatchRec(w);
    if (r >= 0) {
        g_recs[r].owner = w->h;
        w->rec = r;
        if (!w->initial && g_cfg.posMemory && g_cfg.restorePos)
            RestoreWindow(w, g_recs[r]);  // never restore twice
        if (g_cfg.restorePin && g_recs[r].pinned)
            PinWindow(w->h, true, true);
    } else {
        EnsureRec(w);
        CaptureGeometry(w);
    }
}
static void ProcessPending() {
    std::vector<HWND> todo;
    DWORD now = GetTickCount();
    bool left = false;
    for (auto& p : g_wins) {
        if (p.second->processed)
            continue;
        if (now - p.second->firstSeen >= 150)
            todo.push_back(p.first);
        else
            left = true;
    }
    for (HWND h : todo)
        if (Win* w = FindWin(h))
            ProcessWin(w);
    if (!left)
        KillTimer(g_ctl, T_PENDING);
}

static void ConsiderWindow(HWND h, bool initial) {
    if (g_wins.count(h))
        return;
    auto ig = g_ignore.find(h);
    if (ig != g_ignore.end() && GetTickCount() - ig->second < 10000)
        return;
    if (!IsEligible(h))
        return;
    Win* w = new Win;
    w->h = h;
    w->cls = ClsOf(h);
    w->title = TitleOf(h);
    w->firstSeen = GetTickCount();
    w->initial = initial;
    if (!FillProcInfo(w)) {
        delete w;
        g_ignore[h] = GetTickCount();
        return;
    }
    g_wins[h] = w;
    w->appName = AppDisplayName(w);
    StartPending();
    UpdateOverlay(w);
}
static void RemoveWin(HWND h) {
    auto it = g_wins.find(h);
    if (it == g_wins.end())
        return;
    Win* w = it->second;
    if (w->pinned) {  // closed while pinned: leave rec.pinned set so it is
                      // re-pinned when reopened
        g_pinned.erase(std::remove(g_pinned.begin(), g_pinned.end(), h),
                       g_pinned.end());
    }
    if (w->rec >= 0 && w->rec < (int)g_recs.size())
        g_recs[w->rec].owner = nullptr;
    if (w->ov)
        DestroyWindow(w->ov);
    delete w->icon;
    delete w->snap;
    g_wins.erase(it);
    delete w;
    OnPinnedChanged();
}

// ===================================================================
// Pin manager & Z-order
// ===================================================================
static bool IsPinned(HWND h) {
    return std::find(g_pinned.begin(), g_pinned.end(), h) != g_pinned.end();
}
static std::vector<HWND> VisiblePinned() {
    std::vector<HWND> v;
    for (HWND h : g_pinned)
        if (IsWindow(h) && (IsWindowVisible(h) || IsIconic(h)) && !IsCloaked(h))
            v.push_back(h);
    return v;
}
static void SaveOrders() {
    for (size_t i = 0; i < g_pinned.size(); i++) {
        Win* w = FindWin(g_pinned[i]);
        if (w && w->rec >= 0)
            g_recs[w->rec].order = (int)i;
    }
    MarkDirty();
}
static void MoveToFront(HWND h) {
    auto it = std::find(g_pinned.begin(), g_pinned.end(), h);
    if (it == g_pinned.end() || it == g_pinned.begin())
        return;
    std::rotate(g_pinned.begin(), it, it + 1);
    SaveOrders();
}
// All pinned windows live in the topmost band. Re-issuing HWND_TOPMOST from the
// bottom of the list upward puts each window above the previous one, so the
// final stack equals the list order (index 0 on top).
static void ApplyZOrder() {
    for (int i = (int)g_pinned.size() - 1; i >= 0; i--)
        if (IsWindow(g_pinned[i]))
            SetWindowPos(
                g_pinned[i], HWND_TOPMOST, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    RaiseOwn();  // our own pill/toast/overlays must stay above the pinned
                 // windows
}
static bool PinWindow(HWND h, bool pin, bool restoring) {
    Win* w = FindWin(h);
    if (!w) {
        if (!pin)
            return false;
        g_ignore.erase(h);
        ConsiderWindow(h, false);
        w = FindWin(h);
        if (!w) {
            ToastAtCursor(L"This window can't be pinned");
            return false;
        }
    }
    if (pin) {
        if (w->pinned)
            return true;
        if (!SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                          SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE)) {
            if (!restoring)
                ToastAtCursor(L"Windows refused to pin this window");
            return false;
        }
        size_t pos = 0;
        if (restoring && w->rec >= 0) {
            int ord = g_recs[w->rec].order;
            while (pos < g_pinned.size()) {
                Win* o = FindWin(g_pinned[pos]);
                if (o && o->rec >= 0 && g_recs[o->rec].order > ord)
                    break;
                pos++;
            }
        }
        g_pinned.insert(g_pinned.begin() + pos, h);
        w->pinned = true;
    } else {
        if (!w->pinned)
            return true;
        SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        g_pinned.erase(std::remove(g_pinned.begin(), g_pinned.end(), h),
                       g_pinned.end());
        w->pinned = false;
    }
    if (g_cfg.posMemory || g_cfg.restorePin) {
        EnsureRec(w);
        g_recs[w->rec].pinned = pin;
    }
    SaveOrders();
    ApplyZOrder();
    UpdateOverlay(w);
    OnPinnedChanged();
    return true;
}
static void ActivateWindow(HWND h) {
    if (!IsWindow(h))
        return;
    if (IsIconic(h))
        ShowWindow(h,
                   SW_RESTORE);  // restore minimized windows before activating
    // Called after input the mod handled itself (a pill click, a hotkey or a
    // swallowed wheel event): an empty SendInput makes SetForegroundWindow
    // succeed without attaching to the foreground app's input queue.
    INPUT input{};
    SendInput(1, &input, sizeof(INPUT));
    SetForegroundWindow(h);
}

// ===================================================================
// Animation clock: springs + frame pacing (learned from Mac Island & Dock)
// ===================================================================
static double NowSec() {
    static LARGE_INTEGER f = {};
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}
// Moves `value` toward `target` like a damped spring over about `seconds`.
// damping 1 settles with no overshoot; lower values bounce a little. Integrated
// in fixed sub-steps so it stays stable at any frame rate. Returns true while
// still moving. With animations off (or reduced motion) it jumps straight
// there.
static bool SpringTowards(double& value,
                          double& velocity,
                          double target,
                          double seconds,
                          double dt,
                          double damping = 1.0) {
    auto bad = [](double v) { return !std::isfinite(v); };
    if (bad(value) || bad(velocity) || bad(target) || bad(seconds) ||
        bad(dt) || bad(damping) || seconds <= 0.0) {
        value = bad(target) ? 0.0 : target;
        velocity = 0;
        return false;
    }
    if (!(g_cfg.anim && !g_reducedMotion)) {
        bool jumped = value != target || velocity != 0;
        value = target;
        velocity = 0;
        return jumped;
    }
    const double omega = 8.0 / seconds, kStep = 1.0 / 480;
    for (double remaining = dt; remaining > 0; remaining -= kStep) {
        double h = remaining < kStep ? remaining : kStep;
        velocity += (omega * omega * (target - value) -
                     2 * damping * omega * velocity) *
                    h;
        value += velocity * h;
        if (bad(value) || bad(velocity)) {
            value = target;
            velocity = 0;
            return false;
        }
    }
    if (fabs(target - value) < 0.001 && fabs(velocity) < 0.01) {
        value = target;
        velocity = 0;
        return false;
    }
    return true;
}
// Frames are paced by a high-resolution waitable timer set to the monitor's
// refresh interval, not WM_TIMER (15.6 ms granularity, low priority). A frame
// running late starts the next interval from now.
static HANDLE g_frameTimer = nullptr;
static bool g_animOn = false;
static double g_frameNext = 0, g_rate = 60, g_rateAt = -100, g_lastAnimSec = 0;
static bool AnimStep();
static bool AnimTick() {
    bool busy = AnimStep();
    if (!busy)
        g_animOn = false;
    return busy;
}
static void ArmFrame() {
    if (!g_frameTimer)
        g_frameTimer = CreateWaitableTimerExW(
            nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            TIMER_MODIFY_STATE | SYNCHRONIZE);
    double now = NowSec();
    if (now - g_rateAt > 5) {
        g_rateAt = now;
        DWM_TIMING_INFO t{};
        t.cbSize = sizeof t;
        if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &t)) &&
            t.rateRefresh.uiDenominator && t.rateRefresh.uiNumerator)
            g_rate =
                (double)t.rateRefresh.uiNumerator / t.rateRefresh.uiDenominator;
    }
    double interval = 1.0 / fmax(30.0, fmin(g_rate, 240.0));
    g_frameNext = fmax(g_frameNext + interval, now);
    double wait = fmax(g_frameNext - now, 0.0005);
    LARGE_INTEGER due;
    due.QuadPart = -(LONGLONG)(wait * 10000000.0);
    if (!g_frameTimer ||
        !SetWaitableTimer(g_frameTimer, &due, 0, nullptr, nullptr, FALSE))
        SetTimer(
            g_ctl, T_ANIM, 16,
            nullptr);  // fallback on systems without high-resolution timers
}
static void KickAnim() {
    if (!g_ctl || g_animOn)
        return;
    g_animOn = true;
    g_lastAnimSec = NowSec();
    g_frameNext = 0;
    ArmFrame();
}
static bool
PresentLayered(HWND h, Canvas& c, int x, int y, int w, int hh, float opacity) {
    POINT pos = {x, y}, src = {0, 0};
    SIZE sz = {w, hh};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0,
                        (BYTE)iclamp((int)(opacity * 255 + 0.5f), 0, 255),
                        AC_SRC_ALPHA};
    return UpdateLayeredWindow(h, nullptr, &pos, &sz, c.dc, &src, 0, &bf,
                               ULW_ALPHA) != 0;
}

// ===================================================================
// Glass: Windows' real backdrop blur, drawn by the system compositor.
// Content lives on a per-pixel-alpha layered window; a second
// no-redirection-bitmap window sits directly BEHIND it and carries a
// Windows.UI.Composition tree: host-backdrop blur (the system acrylic), a tint,
// a top sheen, a gradient rim, all clipped to a rounded shape on the GPU, plus
// layered soft shadows around it. Nothing is redrawn by us per frame for the
// glass itself, and screenshots/recordings see it.
// ===================================================================
namespace comp = winrt::Windows::UI::Composition;
constexpr DWORD kDwmUseHostBackdropBrush = 17;
struct ICompositorDesktopInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall CreateDesktopWindowTarget(HWND window,
                                                        BOOL isTopmost,
                                                        void** target) = 0;
    virtual HRESULT __stdcall EnsureOnThread(DWORD threadId) = 0;
};
template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<ICompositorDesktopInteropLocal>{
        0x29E691FA,
        0x4567,
        0x4DCA,
        {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};

struct GlassParts {
    winrt::Windows::System::DispatcherQueueController queue{nullptr};
    comp::Compositor compositor{nullptr};
    comp::CompositionBackdropBrush backdrop{nullptr};
};
static GlassParts* g_gparts = nullptr;
static winrt::Windows::UI::Color WColor(int a, int r, int g, int b) {
    return winrt::Windows::UI::Color{(uint8_t)a, (uint8_t)r, (uint8_t)g,
                                     (uint8_t)b};
}
static GlassParts* GlassPartsGet() {
    if (g_gparts)
        return g_gparts;
    if (g_glassFailed)
        return nullptr;
    typedef HRESULT(WINAPI * CreateController_t)(DispatcherQueueOptions,
                                                 void**);
    static const HMODULE messaging = LoadLibraryExW(
        L"CoreMessaging.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    CreateController_t create =
        messaging ? (CreateController_t)GetProcAddress(
                        messaging, "CreateDispatcherQueueController")
                  : nullptr;
    const DispatcherQueueOptions opt{sizeof(DispatcherQueueOptions),
                                     DQTYPE_THREAD_CURRENT, DQTAT_COM_STA};
    GlassParts* p = new GlassParts;
    HRESULT hr = E_NOTIMPL;
    try {
        if (!create || FAILED(hr = create(opt, winrt::put_abi(p->queue)))) {
            Wh_Log(L"Glass unavailable (dispatcher queue): %08X",
                   (unsigned)hr);
            g_glassFailed = true;
            delete p;
            return nullptr;
        }
        p->compositor = comp::Compositor();
        p->backdrop =
            p->compositor.CreateHostBackdropBrush();  // Windows' own blur of
                                                      // what is behind
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Glass unavailable: %08X", (unsigned)e.code());
        g_glassFailed = true;
        delete p;
        return nullptr;
    }
    g_gparts = p;
    return p;
}

// ---- Extra blur and saturation: a custom effect over Windows' backdrop (the
// way the taskbar styler's WindhawkBlur / TranslucentTB do it).
// Windows.UI.Composition takes Direct2D's effects through this interop.
struct IGraphicsEffectD2D1InteropLocal : ::IUnknown {
    virtual HRESULT __stdcall GetEffectId(GUID* id) = 0;
    virtual HRESULT __stdcall GetNamedPropertyMapping(LPCWSTR name,
                                                      UINT* index,
                                                      int* mapping) = 0;
    virtual HRESULT __stdcall GetPropertyCount(UINT* count) = 0;
    virtual HRESULT __stdcall GetProperty(UINT index, void** value) = 0;
    virtual HRESULT __stdcall GetSource(UINT index, void** source) = 0;
    virtual HRESULT __stdcall GetSourceCount(UINT* count) = 0;
};
template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<IGraphicsEffectD2D1InteropLocal>{
        0x2FC57384,
        0xA068,
        0x44D7,
        {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};
// CLSID_D2D1GaussianBlur and CLSID_D2D1ColorMatrix (d2d1effects.h).
constexpr GUID kD2DGaussianBlur{
    0x1FEB6D69,
    0x2FE6,
    0x4AC9,
    {0x8C, 0x58, 0x1D, 0x7F, 0x93, 0xE7, 0xA6, 0xA5}};
constexpr GUID kD2DColorMatrix{
    0x921F03D6,
    0x641C,
    0x47DF,
    {0x85, 0x2D, 0xB4, 0xBB, 0x61, 0x53, 0xAE, 0x11}};

// One effect: a Gaussian blur ("BlurAmount" can change on the brush) or a color
// matrix (livelier colors).
struct GlassEffect
    : winrt::implements<
          GlassEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
          IGraphicsEffectD2D1InteropLocal> {
    bool blurs = true;
    float blur = 0;
    float matrix[20] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0,
                        1, 0, 0, 0, 0, 1, 0, 0, 0, 0};
    winrt::Windows::Graphics::Effects::IGraphicsEffectSource input{nullptr};
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }
    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id)
            return E_INVALIDARG;
        *id = blurs ? kD2DGaussianBlur : kD2DColorMatrix;
        return S_OK;
    }
    HRESULT __stdcall GetNamedPropertyMapping(LPCWSTR name,
                                              UINT* index,
                                              int* mapping) noexcept override {
        if (!name || !index || !mapping)
            return E_INVALIDARG;
        if (blurs && wcscmp(name, L"BlurAmount") == 0) {
            *index = 0;
            *mapping = 1; /* DIRECT */
            return S_OK;
        }
        return E_INVALIDARG;
    }
    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count)
            return E_INVALIDARG;
        *count = 3;
        return S_OK;
    }
    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value)
            return E_INVALIDARG;
        try {
            namespace F = winrt::Windows::Foundation;
            F::IInspectable property{nullptr};
            if (index == 0) {
                property = blurs ? F::PropertyValue::CreateSingle(blur)
                                 : F::PropertyValue::CreateSingleArray(
                                       winrt::array_view<const float>(
                                           matrix, matrix + 20));
            } else if (index == 1) {
                property = F::PropertyValue::CreateUInt32(
                    1);  // balanced optimization / premultiplied alpha
            } else if (index == 2) {
                property = blurs ? F::PropertyValue::CreateUInt32(1)
                                 : F::PropertyValue::CreateBoolean(
                                       false);  // hard border / no clamp
            } else
                return E_BOUNDS;
            *value = winrt::detach_abi(property.as<F::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source)
            return E_INVALIDARG;
        if (index != 0 || !input)
            return E_BOUNDS;
        *source = nullptr;
        winrt::copy_to_abi(input, *source);
        return S_OK;
    }
    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count)
            return E_INVALIDARG;
        *count = 1;
        return S_OK;
    }

   private:
    winrt::hstring m_name;
};

struct Glass {
    HWND hwnd = nullptr;
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget target{
        nullptr};
    comp::ContainerVisual root{nullptr}, container{nullptr};
    comp::SpriteVisual backdrop{nullptr}, tint{nullptr}, sheen{nullptr};
    comp::ShapeVisual rim{nullptr}, shadow{nullptr};
    comp::CompositionColorBrush tintBrush{nullptr};
    comp::CompositionLinearGradientBrush sheenBrush{nullptr}, rimBrush{nullptr};
    comp::CompositionSpriteShape rimShape{nullptr};
    comp::CompositionRoundedRectangleGeometry fill{nullptr}, edge{nullptr};
    comp::CompositionEffectBrush effect{
        nullptr};  // extra blur / saturation over Windows' backdrop
    std::vector<comp::CompositionColorGradientStop> sheenStops, rimStops;
    bool effFailed = false;
    int effSat = -1, brushMode = -1, darkKey = -1;
    float effBlur = -1;
    struct Layer {
        comp::CompositionRoundedRectangleGeometry geo{nullptr};
        comp::CompositionColorBrush brush{nullptr};
    };
    std::vector<Layer> layers;
    bool ok = false,
         placed = false;  // ok: the glass is showing, so content may leave its
                          // background clear
    double refusedAt =
        -100;  // Windows refused the blur: retry later, plain color meanwhile
    int W = 0, H = 0, cw = 0, ch = 0, M = 0, px = 0, py = 0;
    float rad = -1, shOpacity = -1;
    unsigned tintKey = 0;
    bool shOn = false;
};
static LRESULT CALLBACK GlassProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_NCHITTEST)
        return HTTRANSPARENT;  // the mouse goes through the glass to the
                               // content above it
    return DefWindowProcW(h, m, w, l);
}
static void GlassHide(Glass& gl) {
    if (gl.hwnd && IsWindowVisible(gl.hwnd))
        ShowWindow(gl.hwnd, SW_HIDE);
    gl.ok = false;
    gl.placed = false;
}
static void GlassDestroy(Glass& gl) {
    gl.layers.clear();
    gl.shadow = nullptr;
    gl.rim = nullptr;
    gl.rimShape = nullptr;
    gl.rimBrush = nullptr;
    gl.sheen = nullptr;
    gl.sheenBrush = nullptr;
    gl.tint = nullptr;
    gl.tintBrush = nullptr;
    gl.backdrop = nullptr;
    gl.fill = nullptr;
    gl.edge = nullptr;
    gl.container = nullptr;
    gl.root = nullptr;
    gl.target = nullptr;
    gl.effect = nullptr;
    gl.sheenStops.clear();
    gl.rimStops.clear();
    gl.effSat = -1;
    gl.effBlur = -1;
    gl.brushMode = -1;
    gl.darkKey = -1;
    if (gl.hwnd) {
        DestroyWindow(gl.hwnd);
        gl.hwnd = nullptr;
    }
    gl.ok = false;
    gl.placed = false;
    gl.W = gl.H = gl.cw = gl.ch = 0;
    gl.rad = -1;
    gl.shOpacity = -1;
    gl.tintKey = 0;
}
// Theme tuning: dark glass gets white light (sheen and rim); light glass needs
// a stronger sheen and a rim that is white on top but dark at the sides and
// bottom, or the edge disappears against a light desktop.
static void GlassApplyTheme(Glass& gl, bool dark) {
    if (gl.sheenStops.size() == 2) {
        gl.sheenStops[0].Color(WColor(dark ? 0x22 : 0x58, 255, 255, 255));
        gl.sheenStops[1].Color(WColor(0, 255, 255, 255));
    }
    if (gl.rimStops.size() == 4) {
        if (dark) {
            const int a[4] = {0x88, 0x24, 0x12, 0x4C};
            for (int i = 0; i < 4; i++)
                gl.rimStops[i].Color(WColor(a[i], 255, 255, 255));
        } else {
            gl.rimStops[0].Color(WColor(0xE0, 255, 255, 255));
            gl.rimStops[1].Color(WColor(0x1C, 0, 0, 0));
            gl.rimStops[2].Color(WColor(0x18, 0, 0, 0));
            gl.rimStops[3].Color(WColor(0x3C, 0, 0, 0));
        }
    }
}
// Which brush fills the backdrop: Windows' own blur, or an effect on top of it
// (more blur and/or livelier colors).
static void GlassBackdropUpdate(Glass& gl,
                                GlassParts& P,
                                float blur,
                                float sat) {
    const bool lively = sat > 1.005f;
    if ((blur <= 0.01f && !lively) || gl.effFailed) {
        if (gl.brushMode != 0) {
            gl.backdrop.Brush(P.backdrop);
            gl.brushMode = 0;
        }
        return;
    }
    try {
        const int satKey = (int)lroundf(sat * 100);
        if (!gl.effect || gl.effSat != satKey) {
            auto blurred = winrt::make_self<GlassEffect>();
            blurred->Name(L"Blur");
            blurred->input =
                comp::CompositionEffectSourceParameter(L"backdrop");
            winrt::Windows::Graphics::Effects::IGraphicsEffect top =
                blurred
                    .as<winrt::Windows::Graphics::Effects::IGraphicsEffect>();
            if (sat > 1.005f) {  // saturation as a color matrix (Rec. 709 luma)
                auto live = winrt::make_self<GlassEffect>();
                live->Name(L"Lively");
                live->blurs = false;
                const float luma[3] = {0.2126f * (1 - sat), 0.7152f * (1 - sat),
                                       0.0722f * (1 - sat)};
                for (int row = 0; row < 3; row++)
                    for (int col = 0; col < 3; col++)
                        live->matrix[row * 4 + col] =
                            luma[row] + (row == col ? sat : 0.f);
                live->input = blurred.as<
                    winrt::Windows::Graphics::Effects::IGraphicsEffectSource>();
                top = live.as<
                    winrt::Windows::Graphics::Effects::IGraphicsEffect>();
            }
            const auto factory = P.compositor.CreateEffectFactory(
                top, winrt::single_threaded_vector<winrt::hstring>(
                         {L"Blur.BlurAmount"}));
            gl.effect = factory.CreateBrush();
            gl.effect.SetSourceParameter(L"backdrop", P.backdrop);
            gl.effSat = satKey;
            gl.effBlur = -1;
            gl.brushMode = -1;
        }
        if (blur != gl.effBlur) {
            gl.effect.Properties().InsertScalar(L"Blur.BlurAmount", blur);
            gl.effBlur = blur;
        }
        if (gl.brushMode != 1) {
            gl.backdrop.Brush(gl.effect);
            gl.brushMode = 1;
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Glass effect failed, using Windows' blur: %08X",
               (unsigned)e.code());
        gl.effect = nullptr;
        gl.effFailed = true;
        gl.backdrop.Brush(P.backdrop);
        gl.brushMode = 0;
    }
}
static bool GlassBuild(Glass& gl, GlassParts& P) {
    gl.hwnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED |
                                  WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                                  WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                              L"WindowStackGlass", L"", WS_POPUP, 0, 0, 0, 0,
                              nullptr, nullptr, g_inst, nullptr);
    if (!gl.hwnd)
        return false;
    SetLayeredWindowAttributes(gl.hwnd, 0, 255, LWA_ALPHA);
    // An app that is not from the Store gets Windows' blur of what is behind it
    // only with this attribute.
    BOOL hostBackdrop = TRUE;
    if (FAILED(DwmSetWindowAttribute(gl.hwnd, kDwmUseHostBackdropBrush,
                                     &hostBackdrop, sizeof hostBackdrop)))
        return false;
    NoTransitions(gl.hwnd);
    const comp::Compositor& c = P.compositor;
    auto interop = c.as<ICompositorDesktopInteropLocal>();
    winrt::check_hresult(interop->CreateDesktopWindowTarget(
        gl.hwnd, TRUE, winrt::put_abi(gl.target)));
    gl.root = c.CreateContainerVisual();
    gl.target.Root(gl.root);
    gl.container = c.CreateContainerVisual();
    gl.backdrop = c.CreateSpriteVisual();
    gl.backdrop.Brush(P.backdrop);
    gl.tintBrush = c.CreateColorBrush();
    gl.tint = c.CreateSpriteVisual();
    gl.tint.Brush(gl.tintBrush);
    // Sheen: a soft light over the upper half.
    gl.sheenBrush = c.CreateLinearGradientBrush();
    gl.sheenBrush.MappingMode(comp::CompositionMappingMode::Absolute);
    for (float o : {0.f, 1.f}) {  // colors are set per theme (GlassApplyTheme)
        auto st = c.CreateColorGradientStop(o, WColor(0, 255, 255, 255));
        gl.sheenBrush.ColorStops().Append(st);
        gl.sheenStops.push_back(st);
    }
    gl.sheen = c.CreateSpriteVisual();
    gl.sheen.Brush(gl.sheenBrush);
    // Rim: bright at the top, faint on the sides, a little again at the bottom.
    gl.rimBrush = c.CreateLinearGradientBrush();
    gl.rimBrush.MappingMode(comp::CompositionMappingMode::Absolute);
    for (float o : {0.f, 0.35f, 0.7f, 1.f}) {
        auto st = c.CreateColorGradientStop(o, WColor(0, 255, 255, 255));
        gl.rimBrush.ColorStops().Append(st);
        gl.rimStops.push_back(st);
    }
    gl.rimShape = c.CreateSpriteShape();
    gl.rimShape.StrokeBrush(gl.rimBrush);
    gl.rimShape.StrokeThickness(1);
    gl.rim = c.CreateShapeVisual();
    gl.rim.Shapes().Append(gl.rimShape);
    gl.fill = c.CreateRoundedRectangleGeometry();
    gl.edge = c.CreateRoundedRectangleGeometry();
    gl.rimShape.Geometry(gl.edge);
    for (const comp::SpriteVisual& sv : {gl.backdrop, gl.tint, gl.sheen})
        sv.Clip(c.CreateGeometricClip(gl.fill));  // GPU rounded cut
    for (const comp::Visual& v :
         {gl.backdrop.as<comp::Visual>(), gl.tint.as<comp::Visual>(),
          gl.sheen.as<comp::Visual>(), gl.rim.as<comp::Visual>()})
        gl.container.Children().InsertAtTop(v);
    // Shadow: layers of the same shape growing out and fading, under the glass.
    gl.shadow = c.CreateShapeVisual();
    for (int i = 0; i < 6; i++) {
        Glass::Layer ly;
        ly.geo = c.CreateRoundedRectangleGeometry();
        ly.brush = c.CreateColorBrush();
        auto sp = c.CreateSpriteShape(ly.geo);
        sp.FillBrush(ly.brush);
        gl.shadow.Shapes().Append(sp);
        gl.layers.push_back(ly);
    }
    gl.root.Children().InsertAtTop(gl.shadow);
    gl.root.Children().InsertAtTop(gl.container);
    gl.brushMode = 0;
    return true;
}
// Puts the glass behind `content` (a screen rect) as a rounded shape. Cheap
// when nothing changed.
static void GlassUpdate(Glass& gl,
                        HWND content,
                        const RECT& rc,
                        float radius,
                        float opacity,
                        float tintA,
                        const Theme& th,
                        bool shadowOn) {
    if (!BlurActive()) {
        GlassHide(gl);
        return;
    }
    GlassParts* P = GlassPartsGet();
    if (!P) {
        GlassHide(gl);
        return;
    }
    try {
        if (!gl.hwnd) {
            if (NowSec() - gl.refusedAt < 5) {
                gl.ok = false;
                return;
            }
            if (!GlassBuild(gl, *P)) {
                gl.refusedAt = NowSec();
                GlassDestroy(gl);
                return;
            }
        }
        GlassBackdropUpdate(gl, *P, 20.f * g_cfg.blurStrength / 100.f,
                            g_cfg.glassSat / 100.f);
        const int dk = th.dark ? 1 : 0;
        if (gl.darkKey != dk) {
            GlassApplyTheme(gl, th.dark);
            gl.darkKey = dk;
            gl.shOpacity = -1;
        }
        const float s = g_scale;
        const int M = Sc(20);
        const int cw = rc.right - rc.left, ch = rc.bottom - rc.top,
                  W = cw + 2 * M, H = ch + 2 * M;
        if (W != gl.W || H != gl.H) {
            winrt::Windows::Foundation::Numerics::float2 whole{(float)W,
                                                               (float)H};
            gl.backdrop.Size(whole);
            gl.tint.Size(whole);
            gl.sheen.Size(whole);
            gl.rim.Size(whole);
            gl.shadow.Size(whole);
            gl.W = W;
            gl.H = H;
        }
        if (cw != gl.cw || ch != gl.ch || M != gl.M ||
            fabsf(radius - gl.rad) > 0.05f) {
            gl.fill.Offset({(float)M, (float)M});
            gl.fill.Size({(float)cw, (float)ch});
            gl.fill.CornerRadius({radius, radius});
            float er = fmaxf(0.f, radius - 0.5f);
            gl.edge.Offset({M + 0.5f, M + 0.5f});
            gl.edge.Size({cw - 1.f, ch - 1.f});
            gl.edge.CornerRadius({er, er});
            gl.sheenBrush.StartPoint({0, (float)M});
            gl.sheenBrush.EndPoint(
                {0, M + fmaxf(1.f, fminf(ch * 0.5f, 40 * s))});
            gl.rimBrush.StartPoint({0, (float)M});
            gl.rimBrush.EndPoint({0, (float)(M + ch)});
            gl.rimShape.StrokeThickness(fmaxf(1.f, s));
            gl.cw = cw;
            gl.ch = ch;
            gl.M = M;
            gl.rad = radius;
            gl.shOpacity = -1;  // the shadow follows the shape
        }
        gl.container.Opacity(Clamp01(opacity));
        unsigned key = ((unsigned)(Clamp01(tintA) * 255) << 24) |
                       (unsigned)(th.tint & 0xFFFFFF);
        if (key != gl.tintKey) {
            gl.tintBrush.Color(WColor((int)(Clamp01(tintA) * 255),
                                      GetRValue(th.tint), GetGValue(th.tint),
                                      GetBValue(th.tint)));
            gl.tintKey = key;
        }
        // Shadow: depends on the glass size (small handle: close and light; a
        // panel: wider and deeper) and on opacity.
        float so = shadowOn ? Clamp01(opacity) : 0.f;
        if (fabsf(so - gl.shOpacity) > 0.04f ||
            (so > 0.01f) != (gl.shOpacity > 0.01f) || gl.shOn != shadowOn) {
            gl.shOpacity = so;
            gl.shOn = shadowOn;
            const float size = Clamp01(fminf((float)cw, (float)ch) / (140 * s));
            const float spread = (4 + (9.5f - 4) * size) * s,
                        drop = (1.5f + (2.5f - 1.5f) * size) * s;
            const float strength =
                0.11f * (0.35f + 0.65f * size) * so *
                (th.dark ? 1.f : 0.7f);  // lighter shadow on light themes
            const int L = (int)gl.layers.size();
            for (int i = 1; i <= L; i++) {
                Glass::Layer& ly = gl.layers[i - 1];
                float grown = spread * i / L;
                ly.geo.Offset({M - grown, M - grown + drop});
                ly.geo.Size({cw + grown * 2, ch + grown * 2});
                float corner = fmaxf(0.f, radius) + grown;
                ly.geo.CornerRadius({corner, corner});
                float weight =
                    2.0f * (L + 1 - i) /
                    (float)(L *
                            (L + 1));  // lighter further out; weights sum to 1
                ly.brush.Color(
                    WColor((int)lroundf(255 * strength * weight), 0, 0, 0));
            }
        }
        bool moved = !gl.placed || rc.left != gl.px || rc.top != gl.py;
        if (moved || !IsWindowVisible(gl.hwnd) ||
            GetWindow(content, GW_HWNDNEXT) != gl.hwnd) {
            SetWindowPos(gl.hwnd, content, rc.left - M, rc.top - M, W, H,
                         SWP_NOACTIVATE |
                             SWP_SHOWWINDOW);  // directly behind the content
            gl.px = rc.left;
            gl.py = rc.top;
            gl.placed = true;
        }
        gl.ok = true;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Glass refused: %08X", (unsigned)e.code());
        gl.refusedAt = NowSec();
        GlassDestroy(gl);
    }
}
static void GlassFollow(Glass& gl, HWND content) {
    if (gl.hwnd && gl.ok && IsWindowVisible(gl.hwnd) &&
        GetWindow(content, GW_HWNDNEXT) != gl.hwnd)
        SetWindowPos(gl.hwnd, content, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}
static void GlassRelease() {
    if (!g_gparts) {
        g_glassFailed = false;
        return;
    }
    auto queue = std::move(g_gparts->queue);
    delete g_gparts;
    g_gparts = nullptr;
    if (queue) {
        try {
            auto done = queue.ShutdownQueueAsync();
            for (int i = 0;
                 i < 100 &&
                 done.Status() ==
                     winrt::Windows::Foundation::AsyncStatus::Started;
                 i++) {
                MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
                    DispatchMessageW(&msg);
            }
        } catch (winrt::hresult_error const&) {
        }
    }
    g_glassFailed = false;
}

// ===================================================================
// Toast (cycling feedback + tooltips): one reusable acrylic window
// ===================================================================
struct ToastState {
    HWND hwnd = nullptr;
    Canvas cv;
    std::wstring text;
    gp::Image* icon = nullptr;
    double alpha = 0, vel = 0;
    float target = 0;
    int W = 0, H = 0, x = 0, y = 0;
    float r = 10;
    Glass glass;
} g_toast;
static float TintAlphaF() {
    return Clamp01(g_cfg.opacity / 100.f) * 0.9f;
}

// Timer IDs used by the toast window.
enum : UINT_PTR { T_TOAST_HIDE = 1 };
static void HideToast() {
    if (g_toast.hwnd)
        KillTimer(g_toast.hwnd, T_TOAST_HIDE);
    g_toast.target = 0;
    KickAnim();
}
static void ToastPresent() {
    if (!g_toast.hwnd || g_toast.W < 2)
        return;
    float a = (float)Clamp01((float)g_toast.alpha);
    if (a <= 0.001f && g_toast.target <= 0) {
        if (IsWindowVisible(g_toast.hwnd))
            ShowWindow(g_toast.hwnd, SW_HIDE);
        GlassHide(g_toast.glass);
        return;
    }
    if (!IsWindowVisible(g_toast.hwnd))
        ShowWindow(g_toast.hwnd, SW_SHOWNOACTIVATE);
    Theme th = CurTheme();
    RECT rc = {g_toast.x, g_toast.y, g_toast.x + g_toast.W,
               g_toast.y + g_toast.H};
    GlassUpdate(g_toast.glass, g_toast.hwnd, rc, g_toast.r, a, TintAlphaF(), th,
                g_cfg.shadow);
    int W = g_toast.W, H = g_toast.H;
    if (!g_toast.cv.Ensure(W, H, false))
        return;
    Canvas& c = g_toast.cv;
    c.Clear(W, H);
    gp::Graphics& g = *c.g;
    if (!g_toast.glass.ok) {
        FillRound(g, th.solid, 0, 0, (float)W, (float)H, g_toast.r);
        StrokeEdge(g, th, 0.5f, 0.5f, W - 1.f, H - 1.f, g_toast.r);
    }
    float x = (float)Sc(12);
    if (g_toast.icon) {
        DrawIconImg(g, g_toast.icon,
                    gp::Rect((int)x, (H - Sc(20)) / 2, Sc(20), Sc(20)), 1.f);
        x += Sc(28);
    }
    DrawTxt(g, g_toast.text, (float)Sc(13), false, th.fg,
            gp::RectF(x, 0, W - x - Sc(8), (float)H));
    PresentLayered(g_toast.hwnd, c, g_toast.x, g_toast.y, W, H,
                   a);  // content fades together with the glass
}
static void ShowToast(const std::wstring& text,
                      gp::Image* icon,
                      RECT a,
                      int placement,
                      DWORD durMs) {
    if (!g_toast.hwnd)
        return;
    delete g_toast.icon;
    g_toast.icon = icon ? icon->Clone() : nullptr;
    g_toast.text = text;
    int H = Sc(36), pad = Sc(12), isz = icon ? Sc(28) : 0;
    g_toast.cv.Ensure(Sc(320), Sc(48), false);
    gp::Font f(g_ffText, (float)Sc(13), gp::FontStyleRegular, gp::UnitPixel);
    gp::RectF box;
    g_toast.cv.g->MeasureString(text.c_str(), (INT)text.size(), &f,
                                gp::RectF(0, 0, (float)Sc(280), (float)H),
                                &box);
    int W = imin(pad * 2 + isz + (int)ceilf(box.Width) + Sc(4), Sc(320));
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(MonitorFromRect(&a, MONITOR_DEFAULTTONEAREST), &mi);
    int gap = Sc(8), x, y;
    if (placement == 0) {
        x = a.left - gap - W;
        y = (a.top + a.bottom) / 2 - H / 2;
    } else if (placement == 1) {
        x = a.right + gap;
        y = (a.top + a.bottom) / 2 - H / 2;
    } else if (placement == 2) {
        x = (a.left + a.right) / 2 - W / 2;
        y = a.bottom + gap;
    } else {
        x = (a.left + a.right) / 2 - W / 2;
        y = a.top - gap - H;
    }
    g_toast.x =
        iclamp(x, mi.rcWork.left, imax(mi.rcWork.left, mi.rcWork.right - W));
    g_toast.y =
        iclamp(y, mi.rcWork.top, imax(mi.rcWork.top, mi.rcWork.bottom - H));
    g_toast.W = W;
    g_toast.H = H;
    g_toast.r = (float)Sc(12);
    g_toast.target = 1;
    KillTimer(g_toast.hwnd, T_TOAST_HIDE);
    if (durMs)
        SetTimer(g_toast.hwnd, T_TOAST_HIDE, durMs, nullptr);
    if (!(g_cfg.anim && !g_reducedMotion))
        g_toast.alpha = 1;
    ToastPresent();
    KickAnim();
}
static void ToastAtCursor(const std::wstring& text) {
    POINT p;
    GetCursorPos(&p);
    RECT r = {p.x - 1, p.y - 1, p.x + 1, p.y + 1};
    ShowToast(text, nullptr, r, 2, 2200);
}
static bool ToastStep(double dt) {
    if (!g_toast.hwnd ||
        (!IsWindowVisible(g_toast.hwnd) && g_toast.target <= 0))
        return false;
    bool moving = SpringTowards(g_toast.alpha, g_toast.vel, g_toast.target,
                                0.22, dt, 1.0);
    ToastPresent();
    return moving || (g_toast.target <= 0 && g_toast.alpha > 0.002);
}
static LRESULT CALLBACK ToastProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            return 0;  // layered window: content is pushed with
                       // UpdateLayeredWindow
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_TIMER:
            if (w == T_TOAST_HIDE) {
                KillTimer(h, T_TOAST_HIDE);
                HideToast();
                return 0;
            }
            break;
    }
    return DefWindowProcW(h, m, w, l);
}

// ===================================================================
// Pin overlay: tiny per-pixel-alpha layered window glued to a title bar
// ===================================================================
struct Ov {
    HWND self = nullptr, target = nullptr;
    Canvas cv;
    bool hover = false, down = false, pinned = false, dark = true,
         needsDraw = true;
    DWORD pulse = 0;
    int W = 0, H = 0;
    RECT rc{};
    float sc = 1;
};
static Ov* OvOf(HWND h) {
    return (Ov*)GetWindowLongPtrW(h, GWLP_USERDATA);
}
static void OvRedraw(Ov* o) {
    if (o->W < 2 || !o->cv.Ensure(o->W, o->H, true))
        return;
    Canvas& c = o->cv;
    c.Clear(o->W, o->H);
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    float s = o->sc;
    gp::Color base = o->dark ? C(255, 255, 255, 255) : C(255, 0, 0, 0);
    // Alpha 1 background keeps the whole button hit-testable without being
    // visible.
    FillRound(g, C(1, 0, 0, 0), 0, 0, (float)o->W, (float)o->H, 6 * s);
    if (o->hover || o->down)
        FillRound(g, Ca(base, o->down ? 0.16f : 0.11f), 1, 1, o->W - 2.f,
                  o->H - 2.f, 6 * s);
    else if (o->pinned)
        FillRound(g, Ca(th.accent, 0.22f), 1, 1, o->W - 2.f, o->H - 2.f, 6 * s);
    gp::Color gc = o->pinned ? th.accent : Ca(base, o->hover ? 0.92f : 0.62f);
    float ang = 0, scl = 1;
    if (o->pulse) {  // short toggle animation: spin + pop
        float t = (GetTickCount() - o->pulse) / 200.f;
        if (t >= 1) {
            o->pulse = 0;
            KillTimer(o->self, 2);
        } else {
            float e = Ease(t);
            ang = (1 - e) * -40.f;
            scl = 1 + 0.25f * sinf(t * 3.14159f);
        }
    }
    gp::GraphicsState st = g.Save();
    g.TranslateTransform(o->W / 2.f, o->H / 2.f);
    g.RotateTransform(ang);
    g.ScaleTransform(scl, scl);
    DrawGlyph(g, o->pinned ? 0xE842 : 0xE718, 13 * s, gc,
              gp::RectF(-o->W / 2.f, -o->H / 2.f, (float)o->W, (float)o->H));
    g.Restore(st);
    POINT src = {0, 0};
    SIZE sz = {o->W, o->H};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(o->self, nullptr, nullptr, &sz, c.dc, &src, 0, &bf,
                        ULW_ALPHA);
    o->needsDraw = false;
}
static void OvTip(Ov* o) {
    RECT r;
    GetWindowRect(o->self, &r);
    ShowToast(o->pinned ? L"Unpin window" : L"Pin window on top", nullptr, r, 2,
              0);
}
static LRESULT CALLBACK OvProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    Ov* o = OvOf(h);
    switch (m) {
        case WM_NCCREATE:
            SetWindowLongPtrW(h, GWLP_USERDATA,
                              (LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;  // clicking the button never steals focus
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_MOUSEMOVE:
            if (o && !o->hover) {
                o->hover = true;
                TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                SetTimer(h, 1, 500, nullptr);
                OvRedraw(o);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (o) {
                o->hover = false;
                o->down = false;
                KillTimer(h, 1);
                HideToast();
                OvRedraw(o);
            }
            return 0;
        case WM_TIMER:
            if (o && w == 1) {
                KillTimer(h, 1);
                OvTip(o);
            } else if (o && w == 2)
                OvRedraw(o);
            return 0;
        case WM_LBUTTONDOWN:
            if (o) {
                o->down = true;
                SetCapture(h);
                OvRedraw(o);
            }
            return 0;
        case WM_LBUTTONUP:
            if (o && o->down) {
                o->down = false;
                ReleaseCapture();
                POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
                RECT rc = {0, 0, o->W, o->H};
                HWND t = o->target;
                if (PtInRect(&rc, p)) {
                    bool np = !IsPinned(t);
                    if (PinWindow(t, np, false)) {
                        Ov* o2 = FindWin(t) ? OvOf(FindWin(t)->ov) : nullptr;
                        if (o2) {
                            o2->pulse = GetTickCount();
                            SetTimer(o2->self, 2, 16, nullptr);
                        }
                        HideToast();
                    }
                }
                OvRedraw(o);
            }
            return 0;
        case WM_NCDESTROY:
            delete o;
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, m, w, l);
}
static bool PinExcluded(const Win* w) {
    if (g_cfg.pinExclude.empty())
        return false;
    std::wstring exe = Lower(w->exe);
    size_t slash = exe.find_last_of(L"\\/");
    std::wstring base =
        slash == std::wstring::npos ? exe : exe.substr(slash + 1);
    std::wstring cls = Lower(w->cls);
    for (auto& x : g_cfg.pinExclude)
        if (x == base || x == exe || x == cls)
            return true;
    return false;
}
// A real title-bar button cannot be injected into other processes' non-client
// area, so the button is a no-activate overlay placed left of the caption
// buttons and z-ordered directly above its target window.
static void UpdateOverlay(Win* w) {
    HWND t = w->h;
    bool want = g_cfg.pinOverlay && !PinExcluded(w) && IsWindowVisible(t) &&
                !IsIconic(t) && !IsCloaked(t) && !IsFullscreenWin(t);
    RECT wr{}, eb{}, cb{};
    if (want) {
        GetWindowRect(t, &wr);
        if (FAILED(DwmGetWindowAttribute(t, DWA_FRAME_BOUNDS, &eb, sizeof eb)))
            eb = wr;
    }
    float sc = 1.f;
    int x = 0, y = 0, W = 0, H = 0;
    if (want) {
        sc = GetDpiForWindow(t) / 96.f;
        LONG st = GetWindowLongW(t, GWL_STYLE);
        bool hasCb = SUCCEEDED(DwmGetWindowAttribute(t, DWA_CAPTION_BTN_BOUNDS,
                                                     &cb, sizeof cb)) &&
                     cb.right > cb.left;
        int btnLeft, capH;
        if (hasCb) {
            btnLeft = wr.left + cb.left;
            capH = cb.bottom - cb.top;
        } else {  // custom-drawn title bar: assume the standard caption button
                  // strip
            int n = 1 + ((st & WS_MINIMIZEBOX) ? 1 : 0) +
                    ((st & WS_MAXIMIZEBOX) ? 1 : 0);
            btnLeft = eb.right - (int)(n * 46 * sc);
            capH = (int)(32 * sc);
        }
        W = (int)(30 * sc);
        H = (int)(24 * sc);
        x = btnLeft - W - (int)(6 * sc);
        y = eb.top + (capH - H) / 2;
        if (x < eb.left + (int)(120 * sc))
            want = false;  // window too narrow
    }
    if (!want) {
        if (w->ov && IsWindowVisible(w->ov))
            ShowWindow(w->ov, SW_HIDE);
        return;
    }
    if (!w->ov) {
        Ov* o = new Ov;
        o->target = t;
        w->ov =
            CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                            L"WindowStackPin", L"", WS_POPUP, 0, 0, 1, 1,
                            nullptr, nullptr, g_inst, o);
        if (!w->ov) {
            delete o;
            return;
        }
        o->self = w->ov;
        NoTransitions(w->ov);
    }
    Ov* o = OvOf(w->ov);
    if (!o)
        return;
    BOOL dk = FALSE;
    bool dark = SUCCEEDED(DwmGetWindowAttribute(t, DWA_DARK, &dk, sizeof dk))
                    ? dk != 0
                    : CurTheme().dark;
    if (o->W != W || o->H != H || o->pinned != w->pinned || o->dark != dark ||
        o->sc != sc)
        o->needsDraw = true;
    o->W = W;
    o->H = H;
    o->pinned = w->pinned;
    o->dark = dark;
    o->sc = sc;
    if (o->needsDraw)
        OvRedraw(o);
    HWND prev = GetWindow(t, GW_HWNDPREV);
    while (prev == o->self)
        prev = GetWindow(prev, GW_HWNDPREV);
    bool above = GetWindow(t, GW_HWNDPREV) == o->self;
    HWND after = prev ? prev : HWND_TOPMOST;
    RECT now = {x, y, x + W, y + H};
    UINT fl = SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER;
    if (above)
        fl |= SWP_NOZORDER;
    if (!above || !EqualRect(&now, &o->rc) || !IsWindowVisible(o->self)) {
        SetWindowPos(o->self, after, x, y, W, H, fl);
        o->rc = now;
    }
}
static void UpdateAllOverlays() {
    for (auto& p : g_wins)
        UpdateOverlay(p.second);
}

// ===================================================================
// Thumbnails: live (DWM) and static (PrintWindow) support
// ===================================================================
// Live thumbnails need a NON-layered top-level destination window, so each one
// gets a tiny host window placed over its row (also gives the thumbnail rounded
// corners through a window region).
struct ThumbHost {
    HWND host = nullptr;
    HTHUMBNAIL t = nullptr;
    RECT rc{};
    int rw = 0, rh = 0;
    bool full = false;
};
static std::unordered_map<HWND, ThumbHost> g_thumbs;
static std::unordered_map<HWND, DWORD> g_thumbFail;
static void ThumbDrop(HWND h) {
    auto it = g_thumbs.find(h);
    if (it == g_thumbs.end())
        return;
    if (it->second.t)
        DwmUnregisterThumbnail(it->second.t);
    if (it->second.host)
        DestroyWindow(it->second.host);
    g_thumbs.erase(it);
}
static void ThumbDropAll() {
    for (auto& p : g_thumbs) {
        if (p.second.t)
            DwmUnregisterThumbnail(p.second.t);
        if (p.second.host)
            DestroyWindow(p.second.host);
    }
    g_thumbs.clear();
}
static LRESULT CALLBACK ThumbProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;  // clicks fall through to the pill underneath
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND: {
            RECT r;
            GetClientRect(h, &r);
            FillRect((HDC)w, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
            return 1;
        }
    }
    return DefWindowProcW(h, m, w, l);
}
static void CaptureSnap(Win* w) {
    w->snapTick = GetTickCount();
    if (IsIconic(w->h) || IsHungAppWindow(w->h))
        return;
    RECT r;
    GetWindowRect(w->h, &r);
    int sw = r.right - r.left, sh = r.bottom - r.top;
    if (sw < 8 || sh < 8)
        return;
    HDC sdc = GetDC(nullptr), mdc = CreateCompatibleDC(sdc),
        d2 = CreateCompatibleDC(sdc);
    HBITMAP hb = CreateCompatibleBitmap(sdc, sw, sh);
    float k = fminf((float)Sc(84) * 2 / sw, (float)Sc(52) * 2 / sh);
    int tw = imax(1, (int)(sw * k)), th = imax(1, (int)(sh * k));
    HBITMAP hb2 = CreateCompatibleBitmap(sdc, tw, th);
    HGDIOBJ o1 = SelectObject(mdc, hb), o2 = SelectObject(d2, hb2);
    if (PrintWindow(w->h, mdc, 2 /*PW_RENDERFULLCONTENT*/)) {
        SetStretchBltMode(d2, HALFTONE);
        StretchBlt(d2, 0, 0, tw, th, mdc, 0, 0, sw, sh, SRCCOPY);
        SelectObject(d2, o2);
        gp::Bitmap* tmp = gp::Bitmap::FromHBITMAP(hb2, nullptr);
        if (tmp) {
            gp::Bitmap* nb =
                tmp->Clone(0, 0, (INT)tmp->GetWidth(), (INT)tmp->GetHeight(),
                           PixelFormat32bppPARGB);
            delete tmp;
            if (nb) {
                delete w->snap;
                w->snap = nb;
            }
        }
    }
    SelectObject(mdc, o1);
    DeleteObject(hb);
    DeleteObject(hb2);
    DeleteDC(mdc);
    DeleteDC(d2);
    ReleaseDC(nullptr, sdc);
}

// ===================================================================
// Compact side pill
// ===================================================================
struct Row {
    HWND h;
    float y;
    float vy = 0;
};
static std::vector<Row>
    g_rows;  // display order == pinned order (visible windows only)
enum {
    H_NONE,
    H_HANDLE,
    H_HEADER,
    H_CHEV,
    H_GEAR,
    H_ROW,
    H_PIN,
    H_EXPAND,
    H_COLL
};
struct Hit {
    int k;
    int idx;
};
struct PillState {
    HWND hwnd = nullptr;
    Canvas cv;
    float appear = 0, expand = 0;
    double appearV = 0, expandV = 0;
    bool wantAppear = false, wantExpand = false;
    int x = 0, y = 0;
    float radius = 0;
    bool dirty = false;
    Glass glass;
    float yFrac = 0.4f;
    int scroll = 0, curW = 0, curH = 0;
    int hoverRow = -1;
    bool hoverPin = false, tracking = false;
    DWORD lastInteract = 0, suppressUntil = 0;
    bool pressed = false;
    Hit pressHit{H_NONE, -1};
    POINT pressPt{};
    bool dragRow = false, dragPill = false;
    int dragIdx = -1, dragInsert = 0;
    float dragGrab = 0;
    int grabOff = 0;
    bool menuOpen = false, menuWasOpen = false, hoverPill = false,
         hoverTimer = false;
    int hoverBtn = 0;
    HHOOK hook = nullptr;
} g_pill;
static bool g_pillToggled = false, g_fsSuppress = false;

#define WM_WS_MENUCLOSE (WM_APP + 4)
struct MenuItem {
    int id;
    std::wstring text;
    bool checked;
    int kind;
};  // kind: 0 item, 1 section header, 2 separator
struct MenuState {
    HWND hwnd = nullptr;
    Canvas cv;
    std::vector<MenuItem> items;
    std::vector<RECT> rects;
    int col2x = 0;
    int hover = -1, press = -1, W = 0, H = 0, x = 0, y = 0;
    float r = 16, target = 0;
    double alpha = 0, vel = 0;
    bool dirty = false;
    Glass glass;
} g_menu;
static HHOOK g_menuHook = nullptr;
static bool IsMenuOpen() {
    return g_menu.hwnd && g_menu.target > 0;
}
// Collage panel state (the panel itself is built in the Collage section).
enum { PK_NONE, PK_CLOSE, PK_TOGGLE, PK_RESET, PK_PICK, PK_CELL, PK_DIV };
struct PHit {
    int k, i;
};
#define WM_WS_PANELCLOSE (WM_APP + 5)
struct PanelState {
    HWND hwnd = nullptr;
    Canvas cv;
    Glass glass;
    int W = 0, H = 0, x = 0, y = 0;
    float r = 20, target = 0;
    double alpha = 0, vel = 0;
    bool dirty = false, dragCell = false, dragDiv = false;
    PHit hot{PK_NONE, -1}, press{PK_NONE, -1};
    POINT pressPt{}, cur{};
} g_panel;
static HHOOK g_panelHook = nullptr;

// The monitor the pill lives on: the primary one, or the one holding the active
// window (see UpdatePillMonitor).
static HMONITOR g_pillMon = nullptr, g_pendingMon = nullptr;
static DWORD g_pendingTick = 0;
static std::wstring g_pillDev;
static HMONITOR PrimaryMon() {
    POINT o{0, 0};
    return MonitorFromPoint(o, MONITOR_DEFAULTTOPRIMARY);
}
static HMONITOR PillMonitor() {
    return g_pillMon ? g_pillMon : PrimaryMon();
}
static void UpdateScale() {  // cached: this runs every frame
    static HMONITOR cm = nullptr;
    static DWORD ct = 0;
    static float cs = 1.f;
    HMONITOR m = PillMonitor();
    DWORD now = GetTickCount();
    if (m == cm && now - ct < 1000) {
        g_scale = cs;
        return;
    }
    UINT dx = 96, dy = 96;
    if (SUCCEEDED(GetDpiForMonitor(m, MDT_EFFECTIVE_DPI, &dx, &dy)))
        g_scale = dx / 96.f;
    cm = m;
    ct = now;
    cs = g_scale;
}
struct Geo {
    int hw, hh, ew, eh, hdr, rowH, pad, margin, thW, thH;
    RECT work;
};
static Geo GeoNow() {
    Geo g{};
    static HMONITOR cm = nullptr;  // the work area is cached: this runs many times per frame
    static DWORD ct = 0;
    static RECT cw{};
    HMONITOR pm = PillMonitor();
    DWORD now = GetTickCount();
    if (pm != cm || now - ct > 500) {
        MONITORINFO mi{};
        mi.cbSize = sizeof mi;
        GetMonitorInfoW(pm, &mi);
        cw = mi.rcWork;
        cm = pm;
        ct = now;
    }
    g.work = cw;
    g.margin = Sc(8);
    g.hw = Sc(g_cfg.hoverExpand ? 20 : 12);
    g.hh = Sc(g_cfg.hoverExpand ? 82 : 54);
    g.hdr = Sc(46);
    g.pad = Sc(8);
    g.rowH = Sc(g_cfg.thumbMode ? 76 : 48);
    g.ew = Sc(g_cfg.thumbMode ? 284 : 248);
    g.thW = Sc(84);
    g.thH = Sc(52);
    int maxH = (g.work.bottom - g.work.top) - Sc(48);
    g.eh = imin(g.hdr + g.pad * 2 + (int)g_rows.size() * g.rowH, maxH);
    return g;
}
static float RowBase(const Geo& g) {
    return (float)(g.hdr + g.pad);
}
static int MaxScroll(const Geo& g) {
    return imax(0, (int)g_rows.size() * g.rowH - (g.eh - g.hdr - 2 * g.pad));
}
static float TargetY(const Geo& g, int i) {
    int pos = i;
    if (g_pill.dragRow && g_pill.dragIdx >= 0) {
        if (i == g_pill.dragIdx)
            return g_rows[i].y;
        int o = i - (i > g_pill.dragIdx ? 1 : 0);
        pos = o + (o >= g_pill.dragInsert
                       ? 1
                       : 0);  // open a gap at the insertion slot
    }
    return RowBase(g) + pos * g.rowH - g_pill.scroll;
}
static RECT RowRectI(const Geo& g, int W, float y) {
    RECT r = {g.pad, (int)y, W - g.pad, (int)y + g.rowH - Sc(4)};
    return r;
}
static RECT ThumbRectOf(const Geo& g, const RECT& r) {
    int x = r.left + Sc(10), y = r.top + ((r.bottom - r.top) - g.thH) / 2;
    RECT t = {x, y, x + g.thW, y + g.thH};
    return t;
}
static RECT PinRectOf(const RECT& r) {
    int s = Sc(22), x = r.right - s - Sc(6),
        y = g_cfg.thumbMode ? r.top + Sc(8)
                            : r.top + ((r.bottom - r.top) - s) / 2;
    RECT p = {x, y, x + s, y + s};
    return p;
}
static RECT ChevRect(const Geo& g, int W) {
    int s = Sc(30);
    RECT r = {W - Sc(12) - s, (g.hdr - s) / 2, W - Sc(12), (g.hdr - s) / 2 + s};
    return r;
}
// Hover mode: a dedicated expand button at the top of the collapsed handle,
// above the dots. Only it expands the pill on hover, so resting the cursor on
// the dots (to use the mouse wheel) never opens it.
static RECT ExpandBtnRect(const Geo&, int W) {
    int s = Sc(16);
    RECT r = {(W - s) / 2, Sc(6), (W - s) / 2 + s, Sc(6) + s};
    return r;
}
static RECT GearRect(const Geo& g, int W) {
    RECT r = ChevRect(g, W);
    OffsetRect(&r, -Sc(32), 0);
    return r;
}
static RECT CollRect(const Geo& g,
                     int W) {  // the collage panel button, left of the gear
    RECT r = ChevRect(g, W);
    OffsetRect(&r, -Sc(64), 0);
    return r;
}

struct PR {
    int x, y, w, h;
    float r;
};
static PR PillRect() {
    Geo g = GeoNow();
    float e = fmaxf(0.f, g_pill.expand),
          a = g_pill.appear;  // raw spring values: a little overshoot reads as
                              // a settle
    PR p;
    p.w = (int)Lerp((float)g.hw, (float)g.ew, e);
    p.h = (int)Lerp((float)g.hh, (float)g.eh, e);
    int wh = g.work.bottom - g.work.top,
        cy = g.work.top + (int)(g_pill.yFrac * wh);
    p.y = iclamp(cy - p.h / 2, g.work.top + g.margin,
                 imax(g.work.top + g.margin, g.work.bottom - g.margin - p.h));
    int slide = (int)((1 - a) * (p.w + g.margin));
    p.x = g_cfg.sideRight ? g.work.right - g.margin - p.w + slide
                          : g.work.left + g.margin - slide;
    p.r =
        fminf(Lerp(g.hw / 2.f, (float)Sc(22), e), fminf(p.w / 2.f, p.h / 2.f));
    return p;
}

static void RenderRow(gp::Graphics& g,
                      const Theme& th,
                      const Geo& geo,
                      int W,
                      int i,
                      float ca,
                      bool elev) {
    Row& row = g_rows[i];
    Win* w = FindWin(row.h);
    if (!w)
        return;
    RECT rc = RowRectI(geo, W, row.y);
    float x = (float)rc.left, y = (float)rc.top,
          rw = (float)(rc.right - rc.left), rh = (float)(rc.bottom - rc.top);
    bool hov = g_pill.hoverRow == i && !g_pill.dragRow,
         fg = GetForegroundWindow() == row.h;
    float rr = (float)Sc(12);
    if (elev) {  // lifted row: soft layered shadow + opaque surface
        for (int k = 5; k >= 1; k--)
            FillRound(g, C(8, 0, 0, 0), x - k, y - k + 4, rw + k * 2.f,
                      rh + k * 2.f, rr + k);
        FillRound(g, th.solid, x, y, rw, rh, rr);
        FillRound(g, th.active, x, y, rw, rh, rr);
        StrokeRound(g, Ca(th.accent, 0.85f), x + 0.5f, y + 0.5f, rw - 1, rh - 1,
                    rr);
    } else if (hov)
        FillRound(g, Ca(th.active, ca), x, y, rw, rh, rr);
    else if (fg)
        FillRound(g, Ca(th.accent, 0.13f * ca), x, y, rw, rh, rr);
    if (fg && !elev)
        FillRound(g, Ca(th.accent, ca), x + Sc(3), y + rh / 2 - Sc(9),
                  (float)Sc(3), (float)Sc(18), 1.5f);
    gp::Color fgc = Ca(th.fg, ca), mut = Ca(th.muted, ca);
    RECT pr = PinRectOf(rc);
    bool hp = hov && g_pill.hoverPin;
    if (hp)
        FillRound(g, Ca(th.active, ca), (float)pr.left, (float)pr.top,
                  (float)(pr.right - pr.left), (float)(pr.bottom - pr.top),
                  (float)Sc(7));
    DrawGlyph(
        g, hp ? 0xE77A : 0xE842, (float)Sc(12), hp ? fgc : Ca(th.accent, ca),
        gp::RectF((float)pr.left, (float)pr.top, (float)(pr.right - pr.left),
                  (float)(pr.bottom - pr.top)));
    float tx;
    if (!g_cfg.thumbMode) {
        int plate = Sc(34), isz = Sc(24), px = rc.left + Sc(10),
            py = rc.top + ((rc.bottom - rc.top) - plate) / 2;
        FillRound(g, Ca(th.hover, ca), (float)px, (float)py, (float)plate,
                  (float)plate, (float)Sc(9));
        DrawIconImg(
            g, IconOf(w),
            gp::Rect(px + (plate - isz) / 2, py + (plate - isz) / 2, isz, isz),
            ca);
        tx = (float)(px + plate + Sc(12));
        DrawTxt(g, w->appName, (float)Sc(13.5f), false, fgc,
                gp::RectF(tx, y, (float)pr.left - tx - Sc(2), rh));
    } else {
        RECT tr = ThumbRectOf(geo, rc);
        float tx0 = (float)tr.left, ty0 = (float)tr.top,
              tw = (float)(tr.right - tr.left),
              th2 = (float)(tr.bottom - tr.top);
        FillRound(g, Ca(th.hover, ca), tx0, ty0, tw, th2, (float)Sc(7));
        gp::GraphicsState st = g.Save();
        gp::GraphicsPath cp;
        RoundPath(cp, tx0, ty0, tw, th2, (float)Sc(7));
        g.SetClip(&cp, gp::CombineModeIntersect);
        if (w->snap)
            g.DrawImage(w->snap,
                        gp::RectF(tx0, ty0, tw,
                                  th2));  // static fallback; the DWM thumbnail
                                          // covers it when live
        else
            DrawIconImg(g, IconOf(w),
                        gp::Rect((int)(tx0 + tw / 2 - Sc(14)),
                                 (int)(ty0 + th2 / 2 - Sc(14)), Sc(28), Sc(28)),
                        ca);
        g.Restore(st);
        StrokeRound(g, Ca(th.border, ca), tx0 - 0.5f, ty0 - 0.5f, tw + 1,
                    th2 + 1, (float)Sc(7));
        tx = tx0 + tw + Sc(12);
        DrawTxt(g, w->appName, (float)Sc(13.5f), true, fgc,
                gp::RectF(tx, y + Sc(12), (float)pr.left - tx - Sc(2),
                          (float)Sc(20)));
        DrawTxt(g, w->title, (float)Sc(11.5f), false, mut,
                gp::RectF(tx, y + Sc(34), (float)rc.right - tx - Sc(10),
                          (float)Sc(18)));
    }
}
static void RenderPill(int W, int H, float r) {
    Canvas& c = g_pill.cv;
    if (!c.Ensure(W, H, false))
        return;
    c.Clear(W, H);
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    Geo geo = GeoNow();
    float e = g_pill.expand;
    bool gl = g_pill.glass.ok;
    // With glass behind, the background stays clear (alpha 2 keeps it
    // hit-testable); otherwise a solid surface.
    if (!gl)
        FillRound(g, th.solid, 0, 0, (float)W, (float)H, r);
    else
        FillRound(g, C(2, 0, 0, 0), 0, 0, (float)W, (float)H, r);
    bool hotHandle = g_pill.hoverPill && e < 0.5f;
    if (hotHandle)
        FillRound(g, th.hover, 0, 0, (float)W, (float)H, r);
    if (!gl)
        StrokeEdge(g, th, 0.5f, 0.5f, W - 1.f, H - 1.f,
                   r);  // glass draws its own rim
    if (hotHandle)
        StrokeRound(g, Ca(th.accent, 0.7f), 0.5f, 0.5f, W - 1.f, H - 1.f, r);
    float ha = 1 - Clamp01(e / 0.35f);
    if (ha > 0) {  // collapsed handle: one accent dot per pinned window (max 4)
        float cy = H / 2.f;
        if (g_cfg.hoverExpand) {
            RECT br = ExpandBtnRect(geo, W);
            bool hb = g_pill.hoverBtn == H_EXPAND;
            FillRound(g, Ca(hb ? th.active : th.hover, ha), (float)br.left,
                      (float)br.top, (float)(br.right - br.left),
                      (float)(br.bottom - br.top), (br.right - br.left) / 2.f);
            if (hb)
                StrokeRound(g, Ca(th.accent, 0.8f * ha), br.left + 0.5f,
                            br.top + 0.5f, (float)(br.right - br.left) - 1,
                            (float)(br.bottom - br.top) - 1,
                            (br.right - br.left) / 2.f);
            DrawGlyph(g, g_cfg.sideRight ? 0xE76B : 0xE76C, (float)Sc(10),
                      hb ? Ca(th.accent, ha) : Ca(th.fg, 0.85f * ha),
                      gp::RectF((float)br.left, (float)br.top,
                                (float)(br.right - br.left),
                                (float)(br.bottom - br.top)));
            float top = (float)(br.bottom + Sc(6));
            cy = top + (H - Sc(6) - top) /
                           2.f;  // the dots sit in the space below the button
        }
        int n = imin((int)g_rows.size(), 4);
        float d = (float)Sc(hotHandle ? 5 : 4), gap = (float)Sc(5),
              tot = n * d + (n - 1) * gap;
        gp::SolidBrush b(Ca(th.accent, ha));
        for (int i = 0; i < n; i++)
            g.FillEllipse(&b, W / 2.f - d / 2, cy - tot / 2 + i * (d + gap), d,
                          d);
    }
    float ca = Clamp01((e - 0.5f) / 0.5f);
    if (ca <= 0)
        return;
    // header: pin glyph, title, count badge, gear + collapse buttons
    DrawGlyph(g, 0xE718, (float)Sc(14), Ca(th.accent, ca),
              gp::RectF((float)Sc(12), 0, (float)Sc(24), (float)geo.hdr));
    DrawTxt(g, L"Pinned", (float)Sc(14), true, Ca(th.fg, ca),
            gp::RectF((float)Sc(38), 0, (float)Sc(70), (float)geo.hdr));
    float bx = (float)Sc(96), by = (geo.hdr - Sc(20)) / 2.f;
    FillRound(g, Ca(th.accent, 0.22f * ca), bx, by, (float)Sc(24),
              (float)Sc(20), (float)Sc(10));
    DrawTxt(g, std::to_wstring(g_rows.size()), (float)Sc(12), true,
            Ca(th.accent, ca), gp::RectF(bx, by, (float)Sc(24), (float)Sc(20)),
            gp::StringAlignmentCenter);
    RECT cr = ChevRect(geo, W), gr = GearRect(geo, W), co = CollRect(geo, W);
    if (g_pill.hoverBtn == H_CHEV)
        FillRound(g, Ca(th.active, ca), (float)cr.left, (float)cr.top,
                  (float)(cr.right - cr.left), (float)(cr.bottom - cr.top),
                  (float)Sc(9));
    if (g_pill.hoverBtn == H_GEAR || IsMenuOpen())
        FillRound(g, Ca(th.active, ca), (float)gr.left, (float)gr.top,
                  (float)(gr.right - gr.left), (float)(gr.bottom - gr.top),
                  (float)Sc(9));
    DrawGlyph(
        g, g_cfg.sideRight ? 0xE76C : 0xE76B, (float)Sc(12),
        Ca(th.fg, ca * 0.8f),
        gp::RectF((float)cr.left, (float)cr.top, (float)(cr.right - cr.left),
                  (float)(cr.bottom - cr.top)));
    DrawGlyph(
        g, 0xE713, (float)Sc(14), Ca(th.fg, ca * 0.8f),
        gp::RectF((float)gr.left, (float)gr.top, (float)(gr.right - gr.left),
                  (float)(gr.bottom - gr.top)));
    if (g_pill.hoverBtn == H_COLL || IsPanelOpen())
        FillRound(g, Ca(th.active, ca), (float)co.left, (float)co.top,
                  (float)(co.right - co.left), (float)(co.bottom - co.top),
                  (float)Sc(9));
    DrawGlyph(
        g, 0xE80A, (float)Sc(14),
        g_collageOn ? Ca(th.accent, ca) : Ca(th.fg, ca * 0.8f),
        gp::RectF((float)co.left, (float)co.top, (float)(co.right - co.left),
                  (float)(co.bottom - co.top)));
    FillRound(g, Ca(th.border, 0.7f * ca), (float)geo.pad + Sc(4),
              (float)geo.hdr - 1, (float)(W - 2 * geo.pad - Sc(8)), 1.f, 0.5f);
    g.SetClip(gp::RectF(0, (float)geo.hdr, (float)W, (float)(H - geo.hdr)));
    if (g_pill.dragRow) {  // insertion indicator: ghost slot + accent edge
        float sy = RowBase(geo) + g_pill.dragInsert * geo.rowH - g_pill.scroll;
        FillRound(g, Ca(th.accent, 0.10f * ca), (float)geo.pad, sy,
                  (float)(W - 2 * geo.pad), (float)(geo.rowH - Sc(4)),
                  (float)Sc(12));
        FillRound(g, th.accent, (float)geo.pad + Sc(8), sy - 1,
                  (float)(W - 2 * geo.pad - Sc(16)), 2.f, 1.f);
    }
    for (int i = 0; i < (int)g_rows.size(); i++) {
        if (i == g_pill.dragIdx && g_pill.dragRow)
            continue;
        if (g_rows[i].y + geo.rowH < geo.hdr || g_rows[i].y > H)
            continue;
        RenderRow(g, th, geo, W, i, ca, false);
    }
    if (g_pill.dragRow && g_pill.dragIdx >= 0 &&
        g_pill.dragIdx < (int)g_rows.size())
        RenderRow(g, th, geo, W, g_pill.dragIdx, ca, true);
    int ms = MaxScroll(geo);
    if (ms > 0) {
        float vh = (float)(H - geo.hdr - 2 * geo.pad),
              th2 = fmaxf(vh * vh / (vh + ms), (float)Sc(24));
        FillRound(g, Ca(th.muted, 0.6f * ca), (float)(W - Sc(5)),
                  geo.hdr + geo.pad + (vh - th2) * g_pill.scroll / ms,
                  (float)Sc(2), th2, 1.f);
    }
    g.ResetClip();
}
static void PillInvalidate() {
    g_pill.dirty = true;
    KickAnim();
}
static void PillApply() {
    if (!g_pill.hwnd)
        return;
    UpdateScale();
    Geo geo = GeoNow();
    int oldScroll = g_pill.scroll;
    g_pill.scroll = iclamp(g_pill.scroll, 0, MaxScroll(geo));
    PR p = PillRect();
    // Setting the same geometry every frame must not queue a full GDI+ repaint.
    bool changed = p.x != g_pill.x || p.y != g_pill.y || p.w != g_pill.curW ||
                   p.h != g_pill.curH || p.r != g_pill.radius ||
                   oldScroll != g_pill.scroll;
    g_pill.x = p.x;
    g_pill.y = p.y;
    g_pill.curW = p.w;
    g_pill.curH = p.h;
    g_pill.radius = p.r;
    if (changed)
        g_pill.dirty = true;
    KickAnim();
}
static void RenderPill(int W, int H, float r);
// One frame of the pill: glass first (so the content knows whether it may leave
// its background clear), then the content pushed as a per-pixel-alpha layered
// bitmap.
static void PillPresent() {
    g_pill.dirty = false;
    bool want = g_pill.appear > 0.001f || g_pill.wantAppear;
    if (!g_pill.hwnd || !want || g_pill.curW < 2) {
        if (g_pill.hwnd && IsWindowVisible(g_pill.hwnd))
            ShowWindow(g_pill.hwnd, SW_HIDE);
        GlassHide(g_pill.glass);
        return;
    }
    if (!IsWindowVisible(g_pill.hwnd))
        SetWindowPos(g_pill.hwnd, HWND_TOPMOST, g_pill.x, g_pill.y, g_pill.curW,
                     g_pill.curH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    Theme th = CurTheme();
    RECT rc = {g_pill.x, g_pill.y, g_pill.x + g_pill.curW,
               g_pill.y + g_pill.curH};
    GlassUpdate(g_pill.glass, g_pill.hwnd, rc, g_pill.radius, 1.f, TintAlphaF(),
                th, g_cfg.shadow);
    RenderPill(g_pill.curW, g_pill.curH, g_pill.radius);
    PresentLayered(g_pill.hwnd, g_pill.cv, g_pill.x, g_pill.y, g_pill.curW,
                   g_pill.curH, 1.f);
}
static void ApplyPillAccent() {
    g_pill.dirty = g_menu.dirty = true;
    KickAnim();
}

static Hit PillHit(POINT p) {
    Geo g = GeoNow();
    int W = g_pill.curW;
    if (g_pill.expand < 0.9f) {
        if (g_cfg.hoverExpand) {
            RECT b = ExpandBtnRect(g, W);
            InflateRect(&b, Sc(2), Sc(3));
            if (PtInRect(&b, p))
                return {H_EXPAND, -1};
        }
        return {H_HANDLE, -1};
    }
    if (p.y < g.hdr) {
        RECT c = ChevRect(g, W), ge = GearRect(g, W), cl = CollRect(g, W);
        if (PtInRect(&cl, p))
            return {H_COLL, -1};
        if (PtInRect(&c, p))
            return {H_CHEV, -1};
        if (PtInRect(&ge, p))
            return {H_GEAR, -1};
        return {H_HEADER, -1};
    }
    for (int i = 0; i < (int)g_rows.size(); i++) {
        RECT r = RowRectI(g, W, g_rows[i].y);
        if (PtInRect(&r, p)) {
            RECT pr = PinRectOf(r);
            return {PtInRect(&pr, p) ? H_PIN : H_ROW, i};
        }
    }
    return {H_NONE, -1};
}

// Live thumbnails: one DWM registration + host window per row, released as soon
// as a row leaves the list.
static void UpdateThumbs() {
    bool want = g_cfg.thumbMode && g_cfg.thumbs == 0 &&
                g_pill.expand >= 0.99f && g_pill.hwnd &&
                IsWindowVisible(g_pill.hwnd) && g_pill.curW > 0;
    if (!want) {
        ThumbDropAll();
        return;
    }
    Geo geo = GeoNow();
    int W = g_pill.curW, H = g_pill.curH;
    RECT vp = {0, geo.hdr, W, H - Sc(2)};
    std::vector<HWND> keep;
    bool created = false;
    for (auto& row : g_rows) {
        keep.push_back(row.h);
        RECT rc = RowRectI(geo, W, row.y), tr = ThumbRectOf(geo, rc);
        auto it = g_thumbs.find(row.h);
        if (IsIconic(row.h)) {
            if (it != g_thumbs.end())
                ThumbDrop(row.h);
            continue;
        }  // icon fallback is drawn instead
        if (it == g_thumbs.end()) {
            auto f = g_thumbFail.find(row.h);
            if (f != g_thumbFail.end() && GetTickCount() - f->second < 5000)
                continue;
            HWND host = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                L"WindowStackThumb", L"", WS_POPUP, 0, 0, 1, 1, nullptr,
                nullptr, g_inst, nullptr);
            HTHUMBNAIL t = nullptr;
            if (!host || FAILED(DwmRegisterThumbnail(host, row.h, &t)) || !t) {
                if (host)
                    DestroyWindow(host);
                g_thumbFail[row.h] = GetTickCount();
                continue;
            }
            ThumbHost th;
            th.host = host;
            th.t = t;
            it = g_thumbs.emplace(row.h, th).first;
            created = true;
        }
        ThumbHost& th = it->second;
        SIZE ss{};
        if (FAILED(DwmQueryThumbnailSourceSize(th.t, &ss)) || ss.cx < 1 ||
            ss.cy < 1)
            continue;
        float k = fminf((float)(tr.right - tr.left) / ss.cx,
                        (float)(tr.bottom - tr.top) / ss.cy);
        int dw = imax(1, (int)(ss.cx * k)), dh = imax(1, (int)(ss.cy * k));
        RECT d = {tr.left + ((tr.right - tr.left) - dw) / 2,
                  tr.top + ((tr.bottom - tr.top) - dh) / 2, 0, 0};
        d.right = d.left + dw;
        d.bottom = d.top + dh;
        RECT v;
        bool vis = IntersectRect(&v, &d, &vp) != 0;
        if (!vis) {
            if (IsWindowVisible(th.host))
                ShowWindow(th.host, SW_HIDE);
            continue;
        }
        int vw = v.right - v.left, vh = v.bottom - v.top;
        RECT scr = {g_pill.x + v.left, g_pill.y + v.top, g_pill.x + v.right,
                    g_pill.y + v.bottom};
        bool full = EqualRect(&v, &d) != 0;
        if (!EqualRect(&scr, &th.rc) || !IsWindowVisible(th.host)) {
            SetWindowPos(th.host, nullptr, scr.left, scr.top, vw, vh,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            if (vw != th.rw || vh != th.rh || full != th.full) {
                if (full)
                    SetWindowRgn(th.host,
                                 CreateRoundRectRgn(0, 0, vw + 1, vh + 1,
                                                    Sc(12), Sc(12)),
                                 FALSE);  // rounded thumbnail
                else
                    SetWindowRgn(th.host, nullptr, FALSE);
                th.rw = vw;
                th.rh = vh;
                th.full = full;
            }
            th.rc = scr;
        }
        DWM_THUMBNAIL_PROPERTIES pr{};
        pr.dwFlags = DWM_TNP_VISIBLE | DWM_TNP_OPACITY |
                     DWM_TNP_SOURCECLIENTAREAONLY | DWM_TNP_RECTDESTINATION |
                     DWM_TNP_RECTSOURCE;
        pr.fVisible = TRUE;
        pr.opacity = 255;
        pr.fSourceClientAreaOnly = FALSE;
        pr.rcDestination = {0, 0, vw, vh};
        pr.rcSource = {(LONG)((v.left - d.left) * ss.cx / dw),
                       (LONG)((v.top - d.top) * ss.cy / dh),
                       (LONG)((v.right - d.left) * ss.cx / dw),
                       (LONG)((v.bottom - d.top) * ss.cy / dh)};
        DwmUpdateThumbnailProperties(th.t, &pr);
    }
    std::vector<HWND> gone;
    for (auto& p : g_thumbs)
        if (std::find(keep.begin(), keep.end(), p.first) == keep.end())
            gone.push_back(p.first);
    for (HWND h : gone)
        ThumbDrop(h);
    if (created)
        RaiseOwn();  // hosts must sit above the pill and below the flyout/toast
}

static void RefreshRows() {
    std::vector<HWND> vis = VisiblePinned();
    std::unordered_map<HWND, float> old;
    for (auto& r : g_rows)
        old[r.h] = r.y;
    Geo geo = GeoNow();
    g_rows.clear();
    for (size_t i = 0; i < vis.size(); i++) {
        auto it = old.find(vis[i]);
        g_rows.push_back(
            {vis[i], it != old.end()
                         ? it->second
                         : RowBase(geo) + (float)i * geo.rowH - g_pill.scroll});
    }
    if (g_pill.dragRow &&
        (g_pill.dragIdx < 0 || g_pill.dragIdx >= (int)g_rows.size()))
        g_pill.dragRow = false;
    if (g_cfg.thumbMode && g_cfg.thumbs == 1)
        for (auto& r : g_rows) {
            Win* w = FindWin(r.h);
            if (w && !w->snap)
                CaptureSnap(w);
        }
    if (g_pill.hoverRow >= (int)g_rows.size())
        g_pill.hoverRow = -1;
}
static void UpdatePillTarget() {
    int n = (int)VisiblePinned().size();
    if (n < 2)
        g_pillToggled = false;
    bool show = n >= 2 && !g_fsSuppress &&
                (g_cfg.autoShow ? !g_pillToggled : g_pillToggled);
    if (show == g_pill.wantAppear)
        return;
    g_pill.wantAppear = show;
    if (!show) {
        g_pill.wantExpand = false;
        HideToast();
    } else
        PillApply();
    KickAnim();
}
static void OnPinnedChanged() {
    RefreshRows();
    UpdatePillTarget();
    CollageSync();  // a tiled set re-flows when windows come and go
    g_panel.dirty = true;
    PillInvalidate();
    KickAnim();
}
static void RaiseOwn() {
    for (HWND h : g_pinned)
        if (Win* w = FindWin(h))
            UpdateOverlay(w);
    UINT fl = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    CollageRaise(
        0);  // tile dividers sit above the tiled windows and below the pill
    // Stack, top to bottom: toast, flyout (+glass), thumbnail hosts, pill
    // (+glass). Each raise lands on top of the last.
    if (g_pill.hwnd && IsWindowVisible(g_pill.hwnd)) {
        SetWindowPos(g_pill.hwnd, HWND_TOPMOST, 0, 0, 0, 0, fl);
        GlassFollow(g_pill.glass, g_pill.hwnd);
    }
    for (auto& p : g_thumbs)
        if (p.second.host && IsWindowVisible(p.second.host))
            SetWindowPos(p.second.host, HWND_TOPMOST, 0, 0, 0, 0, fl);
    CollageRaise(1);  // the collage panel
    if (g_menu.hwnd && IsWindowVisible(g_menu.hwnd)) {
        SetWindowPos(g_menu.hwnd, HWND_TOPMOST, 0, 0, 0, 0, fl);
        GlassFollow(g_menu.glass, g_menu.hwnd);
    }
    if (g_toast.hwnd && IsWindowVisible(g_toast.hwnd)) {
        SetWindowPos(g_toast.hwnd, HWND_TOPMOST, 0, 0, 0, 0, fl);
        GlassFollow(g_toast.glass, g_toast.hwnd);
    }
}
// A pinned window can be raised above the pill by Windows or by the app itself
// (no event tells us). Walk the windows above the pill and, if any pinned one
// is there, put our surfaces back on top.
static void KeepOwnOnTop() {
    if (!g_pill.hwnd || !IsWindowVisible(g_pill.hwnd))
        return;
    static DWORD last = 0;
    DWORD now = GetTickCount();
    if (now - last < 30)
        return;
    last = now;
    for (HWND h = GetWindow(g_pill.hwnd, GW_HWNDPREV); h;
         h = GetWindow(h, GW_HWNDPREV))
        if (IsPinned(h)) {
            RaiseOwn();
            return;
        }
}
static void SetExpanded(bool e) {
    if (g_pill.wantExpand == e || !g_pill.wantAppear)
        return;
    g_pill.wantExpand = e;
    g_pill.lastInteract = GetTickCount();
    if (e)
        SetTimer(g_pill.hwnd, 13, 200, nullptr);
    else {
        KillTimer(g_pill.hwnd, 13);
        HideToast();
        CloseMenu();
        g_pill.scroll = 0;
    }
    KickAnim();
}

// Mouse-wheel over the collapsed handle: a low-level hook exists ONLY while the
// cursor is over the handle, so wheel input is never intercepted anywhere else.
static LRESULT CALLBACK LowLevelMouse(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && wp == WM_MOUSEWHEEL && g_pill.hwnd &&
        g_pill.expand < 0.05f && g_pill.appear > 0.9f) {
        MSLLHOOKSTRUCT* ms = (MSLLHOOKSTRUCT*)lp;
        RECT r;
        if (GetWindowRect(g_pill.hwnd, &r) && PtInRect(&r, ms->pt)) {
            PostMessageW(g_pill.hwnd, WM_WS_WHEEL,
                         (short)HIWORD(ms->mouseData) < 0 ? 1 : 0, 0);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
static void WheelHook(bool on) {
    if (on && g_wheelRouting)
        return;  // Windows already sends WM_MOUSEWHEEL to the hovered pill
    if (on && !g_pill.hook)
        g_pill.hook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouse, g_inst, 0);
    else if (!on && g_pill.hook) {
        UnhookWindowsHookEx(g_pill.hook);
        g_pill.hook = nullptr;
    }
}

static bool AnimStep() {
    double now = NowSec(), dt = now - g_lastAnimSec;
    g_lastAnimSec = now;
    dt = dt < 0.001 ? 0.001 : (dt > 0.05 ? 0.05 : dt);
    bool busy = false;
    {  // The pill slides in and out, and opens, on springs (a slight bounce,
       // like the iPhone's Dynamic Island).
        double v = g_pill.appear, vel = g_pill.appearV;
        if (SpringTowards(v, vel, g_pill.wantAppear ? 1.0 : 0.0, 0.42, dt,
                          0.82))
            busy = true;
        g_pill.appear = (float)v;
        g_pill.appearV = vel;
        v = g_pill.expand;
        vel = g_pill.expandV;
        if (SpringTowards(v, vel, g_pill.wantExpand ? 1.0 : 0.0, 0.34, dt,
                          0.80))
            busy = true;
        g_pill.expand = (float)v;
        g_pill.expandV = vel;
    }
    Geo geo = GeoNow();
    if (g_pill.dragRow && g_pill.dragIdx >= 0 &&
        g_pill.dragIdx < (int)g_rows.size()) {
        POINT p;
        GetCursorPos(&p);
        ScreenToClient(g_pill.hwnd, &p);
        int step = (int)lround(Sc(8) * dt * 60);
        if (p.y < geo.hdr + Sc(14))
            g_pill.scroll -= step;
        else if (p.y > g_pill.curH - Sc(14))
            g_pill.scroll += step;
        g_pill.scroll = iclamp(g_pill.scroll, 0, MaxScroll(geo));
        float top = p.y - g_pill.dragGrab;
        {  // the dragged row follows the cursor on a quick spring, which smooths out jitter
            double yy = g_rows[g_pill.dragIdx].y, vv = g_rows[g_pill.dragIdx].vy;
            SpringTowards(yy, vv, top, 0.045, dt, 1.0);
            g_rows[g_pill.dragIdx].y = (float)yy;
            g_rows[g_pill.dragIdx].vy = (float)vv;
        }
        g_pill.dragInsert =
            iclamp((int)floorf(
                       (top + geo.rowH / 2.f - (RowBase(geo) - g_pill.scroll)) /
                       geo.rowH),
                   0, (int)g_rows.size() - 1);
        busy = true;
    }
    bool rowsMoved = g_pill.dragRow;  // the dragged row moves every frame
    for (int i = 0; i < (int)g_rows.size(); i++) {
        if (g_pill.dragRow && i == g_pill.dragIdx)
            continue;
        double y = g_rows[i].y, vy = g_rows[i].vy;
        if (SpringTowards(y, vy, TargetY(geo, i), 0.22, dt, 1.0)) {
            busy = true;  // neighbouring rows glide aside
            rowsMoved = true;
        }
        g_rows[i].y = (float)y;
        g_rows[i].vy = (float)vy;
    }
    PillApply();
    // PillApply only repaints when the pill itself changed size or place. Rows
    // sliding or being dragged inside it do not change that, so ask for the
    // frame here, or the drag would never be drawn.
    if (rowsMoved)
        g_pill.dirty = true;
    if (g_pill.expand >= 0.99f)
        UpdateThumbs();
    else
        ThumbDropAll();
    if (!g_pill.wantAppear && g_pill.appear <= 0.001f && g_pill.hwnd &&
        IsWindowVisible(g_pill.hwnd)) {
        ThumbDropAll();
        WheelHook(false);
        g_pill.curW = 0;
    }
    if (IsMenuOpen() && (g_pill.expand < 0.5f || !g_pill.wantAppear))
        CloseMenu();
    bool tb = ToastStep(dt), mb = MenuStep(dt), pb = PanelStep(dt),
         cb = CollageStep(dt);
    if (g_pill.dirty)
        PillPresent();
    return busy || tb || mb || pb || cb || g_pill.dragRow || g_pill.dragPill;
}

static void CommitDrag() {
    if (g_pill.dragIdx < 0 || g_pill.dragIdx >= (int)g_rows.size()) {
        g_pill.dragRow = false;
        return;
    }
    std::vector<HWND> order;
    for (auto& r : g_rows)
        order.push_back(r.h);
    HWND d = order[g_pill.dragIdx];
    order.erase(order.begin() + g_pill.dragIdx);
    order.insert(
        order.begin() + iclamp(g_pill.dragInsert, 0, (int)order.size()), d);
    for (HWND h : g_pinned)
        if (std::find(order.begin(), order.end(), h) == order.end())
            order.push_back(h);  // hidden pins keep trailing slots
    g_pinned = order;
    g_pill.dragRow = false;
    g_pill.dragIdx = -1;
    SaveOrders();
    ApplyZOrder();  // the real windows now follow the list order
    std::vector<HWND> vis = VisiblePinned();
    std::vector<Row> nr;
    for (HWND h : vis) {
        float y = 0;
        for (auto& r : g_rows)
            if (r.h == h)
                y = r.y;
        nr.push_back({h, y});
    }
    g_rows = nr;
    KickAnim();
}
// ---- Settings flyout: a rounded acrylic window docked OUTSIDE the pill (never
// over or under it) ----
enum {
    MID_DI = 100,
    MID_DT,
    MID_SL,
    MID_SR,
    MID_TS,
    MID_TD,
    MID_TL,
    MID_MP,
    MID_MA,
    MID_RESET,
    MID_UNPIN,
    MID_CLEAR,
    MID_COLL,
    MID_PANEL,
    MID_OH,
    MID_OC,
    MID_PL,
    MID_PS,
    MID_PO,
    MID_CMIN,
    MID_CRF
};
// The flyout is compact and has two columns. Each column is as wide as its longest line, so no text is cut
// short. Item kinds: 0 option, 1 section title, 2 separator, 3 start of the next column.
static int MenuKindH(int kind) {
    return Sc(kind == 0 ? 28 : (kind == 1 ? 24 : 7));
}
static float MenuTextW(const std::wstring& t, float px, bool bold) {
    if (t.empty() || !g_menu.cv.Ensure(Sc(64), Sc(32), false))
        return 0;
    gp::Font f(g_ffText, px, bold ? gp::FontStyleBold : gp::FontStyleRegular,
               gp::UnitPixel);
    gp::RectF box;
    g_menu.cv.g->MeasureString(t.c_str(), (INT)t.size(), &f,
                               gp::RectF(0, 0, 10000.f, 100.f), &box);
    return box.Width;
}
static void MenuLayout() {
    const int pad = Sc(6);
    std::vector<int> colW(1, Sc(160));
    int col = 0;
    for (auto& it : g_menu.items) {
        if (it.kind == 3) {
            col++;
            colW.push_back(Sc(160));
            continue;
        }
        float w = it.kind == 0 ? MenuTextW(it.text, (float)Sc(12.5f), false) + Sc(52)
                  : it.kind == 1 ? MenuTextW(it.text, (float)Sc(10.5f), true) + Sc(40)
                                 : 0.f;
        colW[col] = imax(colW[col], (int)ceilf(w));
    }
    g_menu.rects.assign(g_menu.items.size(), RECT{});
    g_menu.col2x = 0;
    col = 0;
    int x = 0, y = pad, tallest = 0;
    for (size_t i = 0; i < g_menu.items.size(); i++) {
        if (g_menu.items[i].kind == 3) {
            tallest = imax(tallest, y);
            x += colW[col];
            col++;
            if (!g_menu.col2x)
                g_menu.col2x = x;
            y = pad;
            continue;
        }
        int h = MenuKindH(g_menu.items[i].kind);
        g_menu.rects[i] = {x, y, x + colW[col], y + h};
        y += h;
    }
    tallest = imax(tallest, y);
    g_menu.W = x + colW[col];
    g_menu.H = tallest + pad;
}
static int MenuHit(POINT p) {
    for (int i = 0; i < (int)g_menu.items.size(); i++)
        if (g_menu.items[i].kind == 0 && PtInRect(&g_menu.rects[i], p))
            return i;
    return -1;
}
static void RenderMenu() {
    int W = g_menu.W, H = g_menu.H;
    if (W < 2 || !g_menu.cv.Ensure(W, H, false))
        return;
    Canvas& c = g_menu.cv;
    c.Clear(W, H);
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    bool gl = g_menu.glass.ok;
    if (!gl) {
        FillRound(g, th.solid, 0, 0, (float)W, (float)H, g_menu.r);
        StrokeEdge(g, th, 0.5f, 0.5f, W - 1.f, H - 1.f, g_menu.r);
    } else
        FillRound(g, C(2, 0, 0, 0), 0, 0, (float)W, (float)H, g_menu.r);
    if (g_menu.col2x > 0)  // thin divider between the two columns
        FillRound(g, Ca(th.border, 0.6f), (float)g_menu.col2x, (float)Sc(10), 1.f,
                  (float)(H - Sc(20)), 0.5f);
    for (int i = 0; i < (int)g_menu.items.size(); i++) {
        MenuItem& it = g_menu.items[i];
        const RECT& r = g_menu.rects[i];
        float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left),
              h = (float)(r.bottom - r.top);
        if (it.kind == 1)
            DrawTxt(g, it.text, (float)Sc(10.5f), true, th.muted,
                    gp::RectF(x + Sc(16), y + Sc(3), w - Sc(24), h - Sc(3)));
        else if (it.kind == 2)
            FillRound(g, Ca(th.border, 0.8f), x + Sc(12), y + h / 2.f, w - Sc(24),
                      1.f, 0.5f);
        else if (it.kind == 0) {
            if (i == g_menu.hover)
                FillRound(g, th.active, x + Sc(4), y, w - Sc(8), h, (float)Sc(8));
            if (it.checked)
                DrawGlyph(g, 0xE73E, (float)Sc(12), th.accent,
                          gp::RectF(x + Sc(10), y, (float)Sc(20), h));
            DrawTxt(g, it.text, (float)Sc(12.5f), false, th.fg,
                    gp::RectF(x + Sc(32), y, w - Sc(36), h));
        }
    }
}
static LRESULT CALLBACK MenuMouseHook(int code, WPARAM wp, LPARAM lp) {
    // Installed only while the flyout is open: a click anywhere outside the
    // flyout and the pill dismisses it.
    if (code == HC_ACTION && IsMenuOpen() &&
        (wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN ||
         wp == WM_MBUTTONDOWN)) {
        MSLLHOOKSTRUCT* ms = (MSLLHOOKSTRUCT*)lp;
        RECT a, b;
        GetWindowRect(g_menu.hwnd, &a);
        GetWindowRect(g_pill.hwnd, &b);
        if (!PtInRect(&a, ms->pt) && !PtInRect(&b, ms->pt))
            PostMessageW(g_menu.hwnd, WM_WS_MENUCLOSE, 0, 0);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
static void MenuHook(bool on) {
    if (on && !g_menuHook)
        g_menuHook = SetWindowsHookExW(WH_MOUSE_LL, MenuMouseHook, g_inst, 0);
    else if (!on && g_menuHook) {
        UnhookWindowsHookEx(g_menuHook);
        g_menuHook = nullptr;
    }
}
static void CloseMenu() {
    if (!g_menu.hwnd || g_menu.target <= 0)
        return;
    g_menu.target = 0;
    g_pill.menuOpen = false;
    g_pill.lastInteract = GetTickCount();
    MenuHook(false);
    if (!(g_cfg.anim && !g_reducedMotion))
        g_menu.alpha = 0;
    g_menu.dirty = true;
    PillInvalidate();
    KickAnim();
}
static void OpenMenu() {
    if (!g_menu.hwnd || IsMenuOpen())
        return;
    HideToast();
    auto I = [](int id, const wchar_t* t, bool chk) {
        return MenuItem{id, t, chk, 0};
    };
    g_menu.items = {
        {0, L"Display", false, 1},
        I(MID_DI, L"Icon + application name", !g_cfg.thumbMode),
        I(MID_DT, L"Application name + thumbnail", g_cfg.thumbMode),
        {0, L"", false, 2},
        {0, L"Dock to", false, 1},
        I(MID_SL, L"Left edge", !g_cfg.sideRight),
        I(MID_SR, L"Right edge", g_cfg.sideRight),
        {0, L"", false, 2},
        {0, L"Theme", false, 1},
        I(MID_TS, L"Follow Windows", g_cfg.theme == 0),
        I(MID_TD, L"Glass", g_cfg.theme == 1),
        I(MID_TL, L"Light", g_cfg.theme == 2),
        {0, L"", false, 2},
        {0, L"Show on", false, 1},
        I(MID_MP, L"Primary monitor", g_cfg.pillMon == 0),
        I(MID_MA, L"Active window's monitor", g_cfg.pillMon == 1),
        {0, L"", false, 3},  // ---- second column ----
        {0, L"Open the pill by", false, 1},
        I(MID_OH, L"Hovering the expand button", g_cfg.hoverExpand),
        I(MID_OC, L"Clicking only", !g_cfg.hoverExpand),
        {0, L"", false, 2},
        {0, L"Window previews", false, 1},
        I(MID_PL, L"Live previews", g_cfg.thumbs == 0),
        I(MID_PS, L"Snapshots", g_cfg.thumbs == 1),
        I(MID_PO, L"Off", g_cfg.thumbs == 2),
        {0, L"", false, 2},
        {0, L"Collage", false, 1},
        I(MID_COLL, g_collageOn ? L"Back to normal" : L"Arrange windows", false),
        I(MID_PANEL, L"Open collage panel", false),
        I(MID_CMIN, L"Include minimized windows", g_cfg.colIncludeMin),
        I(MID_CRF, L"Re-flow when a window is minimized", g_cfg.colReflow),
        {0, L"", false, 2},
        I(MID_RESET, L"Reset pill position", false),
        I(MID_UNPIN, L"Unpin all windows", false),
        I(MID_CLEAR, L"Clear saved window positions", false)};
    MenuLayout();
    int W = g_menu.W, H = g_menu.H;
    RECT pr;
    GetWindowRect(g_pill.hwnd, &pr);
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(MonitorFromRect(&pr, MONITOR_DEFAULTTONEAREST), &mi);
    W = imin(W, (mi.rcWork.right - mi.rcWork.left) - Sc(24));
    int gap = Sc(14);  // room for the pill's shadow too
    int x = g_cfg.sideRight ? pr.left - gap - W : pr.right + gap;  // beside the pill, on its inner side
    int y = iclamp(pr.top, mi.rcWork.top + Sc(8),
                   imax(mi.rcWork.top + Sc(8), mi.rcWork.bottom - Sc(8) - H));
    x = iclamp(x, mi.rcWork.left, imax(mi.rcWork.left, mi.rcWork.right - W));
    g_menu.W = W;
    g_menu.H = H;
    g_menu.x = x;
    g_menu.y = y;
    g_menu.r = (float)Sc(16);
    g_menu.hover = g_menu.press = -1;
    g_menu.target = 1;
    g_menu.vel = 0;
    g_menu.alpha = (g_cfg.anim && !g_reducedMotion) ? 0.0 : 1.0;
    g_pill.menuOpen = true;
    g_menu.dirty = true;
    MenuHook(true);
    PillInvalidate();
    KickAnim();
}
// One frame of the flyout: it glides out from the pill on a spring while the
// glass and content fade as one.
static bool MenuStep(double dt) {
    if (!g_menu.hwnd)
        return false;
    bool open = g_menu.target > 0, shown = IsWindowVisible(g_menu.hwnd) != 0;
    if (!open && !shown)
        return false;
    bool moving =
        SpringTowards(g_menu.alpha, g_menu.vel, g_menu.target, 0.30, dt, 0.78);
    if (!moving && !g_menu.dirty && shown)
        return false;
    g_menu.dirty = false;
    float a = Clamp01((float)g_menu.alpha);
    if (!open && g_menu.alpha <= 0.002) {
        ShowWindow(g_menu.hwnd, SW_HIDE);
        GlassHide(g_menu.glass);
        return false;
    }
    int off = (int)((1 - g_menu.alpha) * Sc(18)) *
              (g_cfg.sideRight ? 1 : -1);  // toward the pill while closed
    int x = g_menu.x + off, y = g_menu.y;
    if (!shown)
        ShowWindow(g_menu.hwnd, SW_SHOWNOACTIVATE);
    Theme th = CurTheme();
    RECT rc = {x, y, x + g_menu.W, y + g_menu.H};
    GlassUpdate(g_menu.glass, g_menu.hwnd, rc, g_menu.r, a, TintAlphaF(), th,
                g_cfg.shadow);
    RenderMenu();
    PresentLayered(g_menu.hwnd, g_menu.cv, x, y, g_menu.W, g_menu.H, a);
    if (!shown)
        RaiseOwn();
    return moving || open;
}
// Forgets every saved window position (what is pinned right now stays pinned), writes the file immediately,
// and says so. Windows that are open start remembering again the next time you move or resize them.
static void ClearSavedPositions() {
    size_t count = g_recs.size();
    g_recs.clear();
    for (auto& p : g_wins)
        p.second->rec = -1;
    for (HWND h : g_pinned)
        if (Win* w = FindWin(h)) {
            EnsureRec(w);
            g_recs[w->rec].pinned = true;
        }
    SaveOrders();
    SaveStore(true);
    RECT r{};
    GetWindowRect(g_pill.hwnd, &r);
    ShowToast(count ? L"Saved window positions cleared"
                    : L"There were no saved positions",
              nullptr, r, g_cfg.sideRight ? 0 : 1, 1800);
}
static void MenuExec(int id) {
    switch (id) {
        case MID_DI:
            SetPref(L"displayMode", L"icon");
            break;
        case MID_DT:
            SetPref(L"displayMode", L"thumb");
            break;
        case MID_SL:
            SetPref(L"pillSide", L"left");
            break;
        case MID_SR:
            SetPref(L"pillSide", L"right");
            break;
        case MID_TS:
            SetPref(L"theme", L"system");
            break;
        case MID_TD:
            SetPref(L"theme", L"dark");
            break;
        case MID_TL:
            SetPref(L"theme", L"light");
            break;
        case MID_MP:
            SetPref(L"pillMonitor", L"primary");
            break;
        case MID_MA:
            SetPref(L"pillMonitor", L"active");
            break;
        case MID_RESET:
            g_pill.yFrac = 0.4f;
            g_prefs.erase(L"pillY:" + g_pillDev);
            if (g_pillMon == PrimaryMon())
                g_prefs.erase(L"pillY");
            MarkDirty();
            break;
        case MID_OH:
            SetPref(L"expandMode", L"hover");
            break;
        case MID_OC:
            SetPref(L"expandMode", L"click");
            break;
        case MID_PL:
            SetPref(L"thumbnails", L"live");
            break;
        case MID_PS:
            SetPref(L"thumbnails", L"static");
            break;
        case MID_PO:
            SetPref(L"thumbnails", L"off");
            break;
        case MID_CMIN:
            SetPref(L"collageIncludeMinimized", g_cfg.colIncludeMin ? L"0" : L"1");
            break;
        case MID_CRF:
            SetPref(L"collageReflow", g_cfg.colReflow ? L"0" : L"1");
            break;
        case MID_COLL:
            ToggleCollage();
            break;
        case MID_PANEL:
            TogglePanel();
            break;
        case MID_UNPIN: {
            std::vector<HWND> v = g_pinned;
            for (HWND h : v)
                PinWindow(h, false, false);
            break;
        }
        case MID_CLEAR:
            ClearSavedPositions();
            break;
    }
    if ((id >= MID_DI && id <= MID_MA) || (id >= MID_OH && id <= MID_CRF)) {
        LoadSettings(false);
        ApplySettings();
    }
    if (id == MID_CMIN || id == MID_CRF) {  // the tiled set may change
        CollageSync();
        g_panel.dirty = true;
    }
    PillApply();
    KickAnim();
}
static LRESULT CALLBACK MenuProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
        case WM_MOUSEMOVE: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            int i = MenuHit(p);
            if (i != g_menu.hover) {
                g_menu.hover = i;
                g_menu.dirty = true;
                KickAnim();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_menu.hover = -1;
            g_menu.dirty = true;
            KickAnim();
            return 0;
        case WM_LBUTTONDOWN: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_menu.press = MenuHit(p);
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            int i = MenuHit(p);
            if (i >= 0 && i == g_menu.press) {
                int id = g_menu.items[i].id;
                CloseMenu();
                MenuExec(id);
            }
            g_menu.press = -1;
            return 0;
        }
        case WM_WS_MENUCLOSE:
            CloseMenu();
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void ClickHit(Hit h) {
    switch (h.k) {
        case H_HANDLE:
        case H_EXPAND:
            SetExpanded(true);
            break;  // a click always opens it
        case H_CHEV:
            SetExpanded(false);
            break;
        case H_GEAR:
            if (!g_pill.menuWasOpen)
                OpenMenu();
            break;  // a second click on the gear closes it
        case H_COLL:
            TogglePanel();
            break;
        case H_ROW:
            if (h.idx >= 0 && h.idx < (int)g_rows.size()) {
                HWND t = g_rows[h.idx].h;
                ActivateWindow(t);
                if (!g_collageOn)  // the order decides each window's tile
                    MoveToFront(t);
                ApplyZOrder();
                RefreshRows();
                KickAnim();
            }
            break;
        case H_PIN:
            if (h.idx >= 0 && h.idx < (int)g_rows.size())
                PinWindow(g_rows[h.idx].h, false, false);
            break;
    }
}
// Vertical position is remembered per monitor (keyed by its device name).
static void SavePillY() {
    g_prefs[L"pillY:" + g_pillDev] =
        std::to_wstring((int)(g_pill.yFrac * 1000));
    MarkDirty();
}
static void LoadPillY() {
    auto it = g_prefs.find(L"pillY:" + g_pillDev);
    if (it == g_prefs.end() && g_pillMon == PrimaryMon())
        it = g_prefs.find(L"pillY");  // older single position
    g_pill.yFrac = (it != g_prefs.end())
                       ? iclamp(_wtoi(it->second.c_str()), 50, 950) / 1000.f
                       : 0.4f;
}
static std::wstring MonDev(HMONITOR m) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    return GetMonitorInfoW(m, (MONITORINFO*)&mi) ? std::wstring(mi.szDevice)
                                                 : std::wstring();
}
// Chooses the pill's monitor. Following the active window is debounced (350 ms)
// so Alt-Tab or a passing focus change does not make the pill hop around; a hop
// collapses the pill and slides it in on the new monitor.
static void UpdatePillMonitor(bool force) {
    HMONITOR primary = PrimaryMon(), want = primary;
    if (g_cfg.pillMon == 1) {
        HWND fg = GetForegroundWindow();
        if (fg && fg != g_pill.hwnd && !Blacklisted(ClsOf(fg)))
            want = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
        else
            want = g_pillMon ? g_pillMon : primary;
    }
    bool valid = g_mons.empty();
    for (auto& m : g_mons)
        if (m.h == want)
            valid = true;
    if (!valid)
        want = primary;
    if (want == g_pillMon) {
        g_pendingMon = nullptr;
        return;
    }
    DWORD now = GetTickCount();
    if (!force && g_pillMon) {
        if (want != g_pendingMon) {
            g_pendingMon = want;
            g_pendingTick = now;
            return;
        }
        if (now - g_pendingTick < 350)
            return;
    }
    g_pendingMon = nullptr;
    bool had = g_pillMon != nullptr;
    g_pillMon = want;
    g_pillDev = MonDev(want);
    UpdateScale();
    LoadPillY();
    if (had && g_pill.hwnd && IsWindowVisible(g_pill.hwnd)) {
        CloseMenu();
        ThumbDropAll();
        HideToast();
        g_pill.wantExpand = false;
        g_pill.expand = 0;
        g_pill.expandV = 0;
        g_pill.appear = 0;
        g_pill.appearV = 0;
        KillTimer(g_pill.hwnd, 13);
    }
    PillApply();
    KickAnim();
}

static void BeginRowDrag(int idx, float grab) {
    g_pill.dragRow = true;
    g_pill.dragIdx = idx;
    g_pill.dragGrab = grab;
    g_pill.dragInsert = idx;
    KickAnim();
}
static LRESULT CALLBACK PillProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, g_pill.dragPill || g_pill.dragRow
                                               ? IDC_SIZENS
                                               : IDC_ARROW));
            return TRUE;
        case WM_MOUSEMOVE: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_pill.lastInteract = GetTickCount();
            if (!g_pill.tracking) {
                TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                g_pill.tracking = true;
            }
            if (!g_pill.hoverPill) {
                g_pill.hoverPill = true;
                PillInvalidate();
            }
            if (g_pill.pressed) {
                int dx = abs(p.x - g_pill.pressPt.x),
                    dy = abs(p.y - g_pill.pressPt.y);
                Geo geo = GeoNow();
                if ((g_pill.pressHit.k == H_HANDLE ||
                     g_pill.pressHit.k == H_EXPAND ||
                     g_pill.pressHit.k == H_HEADER) &&
                    (g_pill.dragPill || dy > Sc(4) || dx > Sc(4))) {
                    if (!g_pill.dragPill) {
                        g_pill.dragPill = true;
                        POINT c;
                        GetCursorPos(&c);
                        RECT r;
                        GetWindowRect(h, &r);
                        g_pill.grabOff = c.y - (r.top + r.bottom) / 2;
                        CloseMenu();
                    }
                    POINT c;
                    GetCursorPos(&c);
                    int wh = geo.work.bottom - geo.work.top;
                    g_pill.yFrac =
                        fminf(0.95f, fmaxf(0.05f, (float)(c.y - g_pill.grabOff -
                                                          geo.work.top) /
                                                      wh));
                    PillApply();
                } else if (g_pill.pressHit.k == H_ROW && !g_pill.dragRow &&
                           dy > Sc(4)) {
                    BeginRowDrag(g_pill.pressHit.idx,
                                 p.y - g_rows[g_pill.pressHit.idx].y);
                }
                return 0;
            }
            if (g_pill.expand < 0.5f) {
                if (g_pill.appear > 0.9f) {
                    WheelHook(true);
                    // Hover-to-expand only counts on the dedicated button; the
                    // dots below it stay free for the mouse wheel.
                    Hit ht = PillHit(p);
                    int hb = ht.k == H_EXPAND ? H_EXPAND : 0;
                    if (hb != g_pill.hoverBtn) {
                        g_pill.hoverBtn = hb;
                        PillInvalidate();
                    }
                    if (g_cfg.hoverExpand) {
                        if (ht.k == H_EXPAND) {
                            if (!g_pill.wantExpand && !g_pill.hoverTimer &&
                                GetTickCount() >= g_pill.suppressUntil) {
                                g_pill.hoverTimer = true;
                                SetTimer(h, 11, 180, nullptr);
                            }
                        } else if (g_pill.hoverTimer) {
                            KillTimer(h, 11);
                            g_pill.hoverTimer = false;
                        }
                    }
                }
            } else {
                Hit ht = PillHit(p);
                int hr = (ht.k == H_ROW || ht.k == H_PIN) ? ht.idx : -1,
                    hb = (ht.k == H_CHEV || ht.k == H_GEAR || ht.k == H_COLL)
                             ? ht.k
                             : 0;
                bool hp = ht.k == H_PIN;
                if (hr != g_pill.hoverRow || hp != g_pill.hoverPin ||
                    hb != g_pill.hoverBtn) {
                    g_pill.hoverRow = hr;
                    g_pill.hoverPin = hp;
                    g_pill.hoverBtn = hb;
                    HideToast();
                    KillTimer(h, 12);
                    if (hr >= 0)
                        SetTimer(h, 12, 600, nullptr);
                    PillInvalidate();
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_pill.tracking = false;
            g_pill.hoverRow = -1;
            g_pill.hoverPin = false;
            g_pill.hoverBtn = 0;
            g_pill.hoverPill = false;
            g_pill.hoverTimer = false;
            KillTimer(h, 11);
            KillTimer(h, 12);
            HideToast();
            if (!g_pill.pressed)
                WheelHook(false);
            PillInvalidate();
            return 0;
        case WM_LBUTTONDOWN: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_pill.menuWasOpen = IsMenuOpen();
            if (g_pill.menuWasOpen)
                CloseMenu();
            g_pill.pressed = true;
            g_pill.pressPt = p;
            g_pill.pressHit = PillHit(p);
            g_pill.lastInteract = GetTickCount();
            g_pill.dragPill = g_pill.dragRow = false;
            SetCapture(h);
            HideToast();
            if (g_pill.pressHit.k == H_ROW)
                SetTimer(h, 10, 170,
                         nullptr);  // press-and-hold also starts a drag
            return 0;
        }
        case WM_LBUTTONUP: {
            if (!g_pill.pressed)
                return 0;
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            bool dr = g_pill.dragRow, dp = g_pill.dragPill;
            Hit pr = g_pill.pressHit;
            g_pill.pressed = false;
            KillTimer(h, 10);
            ReleaseCapture();
            if (dr)
                CommitDrag();
            else if (dp) {
                g_pill.dragPill = false;
                SavePillY();
            } else {
                Hit now = PillHit(p);
                if (now.k == pr.k && now.idx == pr.idx)
                    ClickHit(now);
            }
            PillInvalidate();
            return 0;
        }
        case WM_CAPTURECHANGED:
            g_pill.pressed = false;
            g_pill.dragPill = false;
            if (g_pill.dragRow) {
                g_pill.dragRow = false;
                RefreshRows();
            }
            KillTimer(h, 10);
            return 0;
        case WM_RBUTTONUP: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (g_pill.expand > 0.9f && p.y < GeoNow().hdr && !IsMenuOpen())
                OpenMenu();
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int d = GET_WHEEL_DELTA_WPARAM(w);
            Geo geo = GeoNow();
            if (g_pill.expand > 0.9f &&
                MaxScroll(geo) > 0) {  // long list: scroll it
                g_pill.scroll =
                    iclamp(g_pill.scroll - d * Sc(40) / 120, 0, MaxScroll(geo));
                for (int i = 0; i < (int)g_rows.size(); i++)
                    g_rows[i].y = TargetY(geo, i);
                g_pill.lastInteract = GetTickCount();
                PillInvalidate();
                UpdateThumbs();
            } else {  // short list / collapsed: cycle windows
                g_pill.suppressUntil = GetTickCount() + 1500;
                g_pill.lastInteract = GetTickCount();
                KillTimer(h, 11);
                g_pill.hoverTimer = false;
                CycleStep(d < 0 ? 1 : -1);
            }
            return 0;
        }
        case WM_WS_WHEEL:
            g_pill.suppressUntil = GetTickCount() + 1500;
            KillTimer(h, 11);
            g_pill.hoverTimer = false;
            CycleStep(w ? 1 : -1);
            return 0;
        case WM_TIMER:
            if (w == 10) {
                KillTimer(h, 10);
                if (g_pill.pressed && g_pill.pressHit.k == H_ROW &&
                    !g_pill.dragRow && g_pill.pressHit.idx < (int)g_rows.size())
                    BeginRowDrag(
                        g_pill.pressHit.idx,
                        g_pill.pressPt.y - g_rows[g_pill.pressHit.idx].y);
            } else if (w == 11) {
                KillTimer(h, 11);
                g_pill.hoverTimer = false;
                POINT c;
                GetCursorPos(&c);
                ScreenToClient(h, &c);
                if (PillHit(c).k == H_EXPAND &&
                    GetTickCount() >= g_pill.suppressUntil)
                    SetExpanded(true);
            } else if (w == 12) {
                KillTimer(h, 12);
                if (g_pill.hoverRow >= 0 &&
                    g_pill.hoverRow < (int)g_rows.size()) {
                    Win* ww = FindWin(g_rows[g_pill.hoverRow].h);
                    if (ww) {
                        Geo geo = GeoNow();
                        RECT rc = RowRectI(geo, g_pill.curW,
                                           g_rows[g_pill.hoverRow].y);
                        MapWindowPoints(h, nullptr, (POINT*)&rc, 2);
                        ShowToast(ww->title, nullptr, rc,
                                  g_cfg.sideRight ? 0 : 1, 0);
                    }
                }
            } else if (w == 13) {
                POINT c;
                GetCursorPos(&c);
                RECT r;
                GetWindowRect(h, &r);
                DWORD delay = g_cfg.hoverExpand
                                  ? 800
                                  : (DWORD)g_cfg.collapseSec *
                                        1000;  // hover mode collapses shortly
                                               // after the cursor leaves
                if (g_cfg.autoCollapse && !g_pill.pressed && !g_pill.menuOpen &&
                    !PtInRect(&r, c) &&
                    GetTickCount() - g_pill.lastInteract > delay)
                    SetExpanded(false);
            }
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// ===================================================================
// Collage: tile the pinned windows in a chosen layout, with magnetic dividers
// and a layout panel
// ===================================================================
// A layout is a tree of splits. (V r a b) cuts left|right at ratio r, (H r a b)
// cuts top|bottom, and a number is a cell. Dragging a divider changes one
// ratio, which moves every window touching it.
struct LNode {
    int leaf = -1;
    bool vert = false;
    float ratio = 0.5f;
    int a = -1, b = -1;
};
struct LTree {
    std::vector<LNode> n;
    int leaves = 0;
};
struct LayoutDef {
    std::wstring name, spec;
};
static int ParseLNode(const wchar_t*& p, LTree& t) {
    while (*p == L' ')
        p++;
    LNode nd;
    if (*p == L'(') {
        p++;
        while (*p == L' ')
            p++;
        nd.vert = (*p == L'V');
        p++;
        wchar_t* e = nullptr;
        nd.ratio = (float)wcstod(p, &e);
        p = e;
        int idx = (int)t.n.size();
        t.n.push_back(nd);
        int a = ParseLNode(p, t), b = ParseLNode(p, t);
        while (*p == L' ')
            p++;
        if (*p == L')')
            p++;
        t.n[idx].a = a;
        t.n[idx].b = b;
        return idx;
    }
    wchar_t* e = nullptr;
    nd.leaf = (int)wcstol(p, &e, 10);
    p = e;
    t.leaves++;
    t.n.push_back(nd);
    return (int)t.n.size() - 1;
}
static const LTree& TreeFor(const std::wstring& spec) {
    // std::map keeps element addresses stable (no rehash), so g_sel.tree stays valid.
    static std::map<std::wstring, LTree> cache;
    auto it = cache.find(spec);
    if (it != cache.end())
        return it->second;
    LTree t;
    const wchar_t* p = spec.c_str();
    ParseLNode(p, t);
    return cache.emplace(spec, std::move(t)).first->second;
}
static std::wstring ChainSpec(wchar_t dir,
                              const std::vector<std::wstring>& it,
                              size_t from) {
    if (from + 1 >= it.size())
        return it[from];
    wchar_t r[32];
    swprintf(r, 32, L"%.4f", 1.0 / (double)(it.size() - from));
    return std::wstring(L"(") + dir + L" " + r + L" " + it[from] + L" " +
           ChainSpec(dir, it, from + 1) + L")";
}
// A balanced grid for any number of windows (used above 8 windows).
static std::wstring AutoSpec(int n) {
    int rows = (int)ceil(sqrt((double)(n < 1 ? 1 : n)));
    int leaf = 0;
    std::vector<std::wstring> rs;
    for (int r = 0; r < rows; r++) {
        int cnt = n / rows + (r < n % rows ? 1 : 0);
        std::vector<std::wstring> items;
        for (int c = 0; c < cnt; c++)
            items.push_back(std::to_wstring(leaf++));
        if (!items.empty())
            rs.push_back(ChainSpec(L'V', items, 0));
    }
    if (rs.empty())
        rs.push_back(L"0");
    return ChainSpec(L'H', rs, 0);
}
static std::vector<LayoutDef> LayoutsFor(int n) {
    static const LayoutDef k2[] = {{L"Side by side", L"(V .5 0 1)"},
                                   {L"Stacked", L"(H .5 0 1)"},
                                   {L"Wide left", L"(V .66 0 1)"},
                                   {L"Wide right", L"(V .34 0 1)"}};
    static const LayoutDef k3[] = {{L"Columns", L"(V .333 0 (V .5 1 2))"},
                                   {L"Big left", L"(V .6 0 (H .5 1 2))"},
                                   {L"Big top", L"(H .6 0 (V .5 1 2))"},
                                   {L"Rows", L"(H .333 0 (H .5 1 2))"}};
    static const LayoutDef k4[] = {
        {L"Grid", L"(H .5 (V .5 0 1) (V .5 2 3))"},
        {L"Big left", L"(V .55 0 (H .333 1 (H .5 2 3)))"},
        {L"Big top", L"(H .58 0 (V .333 1 (V .5 2 3)))"},
        {L"Columns", L"(V .25 0 (V .333 1 (V .5 2 3)))"}};
    static const LayoutDef k5[] = {
        {L"Big left + grid", L"(V .5 0 (H .5 (V .5 1 2) (V .5 3 4)))"},
        {L"Two over three", L"(H .5 (V .5 0 1) (V .333 2 (V .5 3 4)))"},
        {L"Centered", L"(V .25 (H .5 0 1) (V .667 2 (H .5 3 4)))"},
        {L"Big top", L"(H .55 0 (V .25 1 (V .333 2 (V .5 3 4))))"}};
    static const LayoutDef k6[] = {
        {L"Grid 3x2", L"(H .5 (V .333 0 (V .5 1 2)) (V .333 3 (V .5 4 5)))"},
        {L"Grid 2x3", L"(V .5 (H .333 0 (H .5 1 2)) (H .333 3 (H .5 4 5)))"},
        {L"Big left", L"(V .5 0 (H .2 1 (H .25 2 (H .333 3 (H .5 4 5)))))"}};
    static const LayoutDef k7[] = {
        {L"Four over three",
         L"(H .5 (V .25 0 (V .333 1 (V .5 2 3))) (V .333 4 (V .5 5 6)))"},
        {L"Big left",
         L"(V .4 0 (H .333 (V .5 1 2) (H .5 (V .5 3 4) (V .5 5 6))))"}};
    static const LayoutDef k8[] = {
        {L"Grid 4x2",
         L"(H .5 (V .25 0 (V .333 1 (V .5 2 3))) (V .25 4 (V .333 5 (V .5 6 "
         L"7))))"},
        {L"Grid 2x4",
         L"(V .5 (H .25 0 (H .333 1 (H .5 2 3))) (H .25 4 (H .333 5 (H .5 6 "
         L"7))))"}};
    const LayoutDef* a = nullptr;
    size_t c = 0;
    switch (n) {
        case 2:
            a = k2;
            c = ARRAYSIZE(k2);
            break;
        case 3:
            a = k3;
            c = ARRAYSIZE(k3);
            break;
        case 4:
            a = k4;
            c = ARRAYSIZE(k4);
            break;
        case 5:
            a = k5;
            c = ARRAYSIZE(k5);
            break;
        case 6:
            a = k6;
            c = ARRAYSIZE(k6);
            break;
        case 7:
            a = k7;
            c = ARRAYSIZE(k7);
            break;
        case 8:
            a = k8;
            c = ARRAYSIZE(k8);
            break;
    }
    std::vector<LayoutDef> v;
    for (size_t i = 0; i < c; i++)
        v.push_back(a[i]);
    if (v.empty())
        v.push_back({n <= 1 ? L"Full screen" : L"Auto grid", AutoSpec(n)});
    return v;
}

// The layout chosen for the current window count, and its (adjustable) split
// ratios.
struct ColSel {
    int n = 0, idx = 0;
    std::vector<LayoutDef> defs;
    const LTree* tree = nullptr;
    std::vector<float> ratios;
} g_sel;
static std::wstring PrefKeyL(int n) {
    return L"colLayout:" + std::to_wstring(n);
}
static std::wstring PrefKeyR(int n, int i) {
    return L"colRatios:" + std::to_wstring(n) + L":" + std::to_wstring(i);
}
static void ColSelect(int n) {
    g_sel.n = n;
    g_sel.defs = LayoutsFor(n);
    int idx = 0;
    auto it = g_prefs.find(PrefKeyL(n));
    if (it != g_prefs.end())
        idx = _wtoi(it->second.c_str());
    g_sel.idx = iclamp(idx, 0, (int)g_sel.defs.size() - 1);
    g_sel.tree = &TreeFor(g_sel.defs[g_sel.idx].spec);
    g_sel.ratios.assign(g_sel.tree->n.size(), 0.5f);
    for (size_t i = 0; i < g_sel.tree->n.size(); i++)
        g_sel.ratios[i] = g_sel.tree->n[i].ratio;
    auto rt = g_prefs.find(PrefKeyR(n, g_sel.idx));
    if (rt != g_prefs.end()) {
        const wchar_t* p = rt->second.c_str();
        size_t k = 0;
        while (*p && k < g_sel.ratios.size()) {
            wchar_t* e = nullptr;
            long v = wcstol(p, &e, 10);
            if (e == p)
                break;
            if (v >= 100 && v <= 900)
                g_sel.ratios[k] = v / 1000.f;
            k++;
            p = e;
            if (*p == L',')
                p++;
        }
    }
}
static void ColSaveRatios() {
    std::wstring s;
    for (size_t i = 0; i < g_sel.ratios.size(); i++) {
        if (i)
            s += L",";
        s += std::to_wstring((int)lroundf(g_sel.ratios[i] * 1000));
    }
    g_prefs[PrefKeyR(g_sel.n, g_sel.idx)] = s;
    MarkDirty();
}
static void ColResetRatios() {
    g_prefs.erase(PrefKeyR(g_sel.n, g_sel.idx));
    MarkDirty();
    ColSelect(g_sel.n);
}
// Dividers snap to useful ratios (quarters, thirds, halves) when you get close:
// the "magnetic" feel.
static float SnapRatio(float r, bool* snapped) {
    static const float pts[] = {0.25f, 1.f / 3, 0.5f, 2.f / 3, 0.75f};
    r = fminf(0.85f, fmaxf(0.15f, r));
    for (float p : pts)
        if (fabsf(r - p) < 0.022f) {
            if (snapped)
                *snapped = true;
            return p;
        }
    if (snapped)
        *snapped = false;
    return r;
}
struct DivInfo {
    int node;
    bool vert;
    RECT bar, region;
};
static void LayoutCells(const LTree& t,
                        const std::vector<float>& ratios,
                        int ni,
                        RECT rc,
                        int gap,
                        int hit,
                        std::vector<RECT>& cells,
                        std::vector<DivInfo>* divs,
                        int depth = 0) {
    if (depth > 64 || ni < 0 || ni >= (int)t.n.size())
        return;
    const LNode& nd = t.n[ni];
    if (nd.leaf >= 0) {
        if (nd.leaf < (int)cells.size())
            cells[nd.leaf] = rc;
        return;
    }
    if (nd.a < 0 || nd.b < 0 || nd.a >= (int)t.n.size() || nd.b >= (int)t.n.size())
        return;
    float r = (ni < (int)ratios.size()) ? ratios[ni] : 0.5f;
    if (!std::isfinite(r)) r = 0.5f;
    r = fminf(0.85f, fmaxf(0.15f, r));
    RECT A = rc, B = rc;
    int half = gap / 2;
    if (nd.vert) {
        int x = rc.left + (int)lroundf((rc.right - rc.left) * r);
        A.right = x - half;
        B.left = x + (gap - half);
        if (divs)
            divs->push_back(
                {ni,
                 true,
                 {x - hit / 2, rc.top, x - hit / 2 + hit, rc.bottom},
                 rc});
    } else {
        int y = rc.top + (int)lroundf((rc.bottom - rc.top) * r);
        A.bottom = y - half;
        B.top = y + (gap - half);
        if (divs)
            divs->push_back(
                {ni,
                 false,
                 {rc.left, y - hit / 2, rc.right, y - hit / 2 + hit},
                 rc});
    }
    LayoutCells(t, ratios, nd.a, A, gap, hit, cells, divs, depth + 1);
    LayoutCells(t, ratios, nd.b, B, gap, hit, cells, divs, depth + 1);
}

// ---- Collage state ----
struct CWin {
    HWND h = nullptr;
    RECT orig{}, ins{}, cell{}, target{}, last{};
    bool origMax = false, origMin = false, wasIconic = false, resizable = true,
         fixed = false, verified = false;
    int retries = 0;
    DWORD sentTick = 0;
    double x = 0, y = 0, w = 0, hh = 0, vx = 0, vy = 0, vw = 0, vh = 0;
};
struct DivW {
    HWND self = nullptr;
    Canvas cv;
    int node = -1;
    bool vert = true, hover = false, drag = false, snapped = false;
    RECT bar{}, region{};
};
struct Collage {
    bool active = false, leaving = false, instant = false;
    std::vector<CWin> wins;
    std::vector<DivW*> divs;
} g_col;

// The windows the collage tiles, in pinned order (so cell 1 is the top of the pill's list).
// A minimized window is left out, unless "Include minimized windows" is on, or re-flow is off and it was already
// a member (then its tile is held for it).
static std::vector<HWND> CollageSet() {
    std::vector<HWND> v;
    HMONITOR mon = PillMonitor();
    for (HWND h : VisiblePinned()) {
        if (MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST) != mon)
            continue;
        Win* w = FindWin(h);
        if (!w || w->noAccess)
            continue;
        if (IsIconic(h) && !g_cfg.colIncludeMin) {
            bool holds = false;
            if (!g_cfg.colReflow && g_col.active && !g_col.leaving)
                for (auto& c : g_col.wins)
                    if (c.h == h)
                        holds = true;
            if (!holds)
                continue;
        }
        v.push_back(h);
        if (v.size() >= 12)
            break;
    }
    return v;
}
static void FrameInsets(HWND h, RECT* ins) {
    RECT wr{}, eb{};
    GetWindowRect(h, &wr);
    if (FAILED(DwmGetWindowAttribute(h, DWA_FRAME_BOUNDS, &eb, sizeof eb)))
        eb = wr;
    ins->left = eb.left - wr.left;
    ins->top = eb.top - wr.top;
    ins->right = wr.right - eb.right;
    ins->bottom = wr.bottom - eb.bottom;
}
// The window's normal (not maximized, not minimized) rect in screen coordinates.
static RECT NormalRect(HWND h, bool* maxed, bool* minimized) {
    RECT r{};
    GetWindowRect(h, &r);
    *maxed = false;
    *minimized = IsIconic(h) != 0;
    if (IsZoomed(h) || *minimized) {
        WINDOWPLACEMENT wp{};
        wp.length = sizeof wp;
        if (GetWindowPlacement(h, &wp)) {
            int ox = 0, oy = 0;
            for (auto& m : g_mons)
                if (m.primary) {
                    ox = m.work.left - m.rc.left;
                    oy = m.work.top - m.rc.top;
                }
            r = wp.rcNormalPosition;
            OffsetRect(&r, ox, oy);
            *maxed = IsZoomed(h) || (wp.flags & WPF_RESTORETOMAXIMIZED) != 0;
        }
    }
    return r;
}
static CWin MakeCWin(HWND h) {
    CWin c;
    c.h = h;
    c.orig = NormalRect(h, &c.origMax, &c.origMin);
    if (c.origMin)
        ShowWindow(h, SW_SHOWNOACTIVATE);  // an included minimized window gets its tile: bring it back
    if (IsZoomed(h))
        ShowWindow(h, SW_RESTORE);
    RECT cur{};
    GetWindowRect(h, &cur);
    c.x = cur.left;
    c.y = cur.top;
    c.w = cur.right - cur.left;
    c.hh = cur.bottom - cur.top;
    c.last = cur;
    c.resizable = (GetWindowLongW(h, GWL_STYLE) & WS_THICKFRAME) != 0;
    return c;
}
static void CollageRelease(const CWin& c) {  // put a window back where it was
    if (!IsWindow(c.h))
        return;
    if (IsIconic(c.h)) {  // minimized meanwhile: set where it reopens, leave the icon alone
        WINDOWPLACEMENT wp{};
        wp.length = sizeof wp;
        if (GetWindowPlacement(c.h, &wp)) {
            int ox = 0, oy = 0;
            for (auto& m : g_mons)
                if (m.primary) {
                    ox = m.work.left - m.rc.left;
                    oy = m.work.top - m.rc.top;
                }
            RECT r = c.orig;
            OffsetRect(&r, -ox, -oy);
            wp.rcNormalPosition = r;
            SetWindowPlacement(c.h, &wp);
        }
        return;
    }
    SetWindowPos(c.h, nullptr, c.orig.left, c.orig.top,
                 c.orig.right - c.orig.left, c.orig.bottom - c.orig.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    if (c.origMax)
        ShowWindowAsync(c.h, SW_MAXIMIZE);
    if (c.origMin)
        ShowWindowAsync(c.h, SW_MINIMIZE);
}
static int
PillReserve() {  // keep tiled windows out from under the collapsed pill
    if (!g_pill.wantAppear)
        return 0;
    return Sc(g_cfg.hoverExpand ? 20 : 12) + Sc(8) * 2;
}
static RECT CollageArea() {
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(PillMonitor(), &mi);
    RECT rc = mi.rcWork;
    int res = PillReserve();
    if (g_cfg.sideRight)
        rc.right -= res;
    else
        rc.left += res;
    int gap = Sc((float)g_cfg.collageGap);
    InflateRect(&rc, -gap, -gap);
    return rc;
}

// ---- On-screen magnetic dividers (thin glass handles in the gaps) ----
static void DivRender(DivW* d) {
    int W = d->bar.right - d->bar.left, H = d->bar.bottom - d->bar.top;
    if (W < 1 || H < 1 || !d->cv.Ensure(W, H, false))
        return;
    Canvas& c = d->cv;
    c.Clear(W, H);
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    FillRound(g, C(2, 0, 0, 0), 0, 0, (float)W, (float)H, 0);  // hit-testable
    bool hot = d->hover || d->drag;
    float len = (float)Sc(hot ? 56 : 44), thick = (float)Sc(hot ? 6 : 4);
    float gw = d->vert ? thick : len, gh = d->vert ? len : thick;
    gp::Color col =
        (d->drag || d->snapped) ? th.accent : Ca(th.fg, hot ? 0.9f : 0.35f);
    FillRound(g, col, (W - gw) / 2, (H - gh) / 2, gw, gh, fminf(gw, gh) / 2);
}
static void DivPlace(DivW* d) {
    DivRender(d);
    SetWindowPos(d->self, HWND_TOPMOST, d->bar.left, d->bar.top,
                 d->bar.right - d->bar.left, d->bar.bottom - d->bar.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    PresentLayered(d->self, d->cv, d->bar.left, d->bar.top,
                   d->bar.right - d->bar.left, d->bar.bottom - d->bar.top, 1.f);
}
static void CollageRetarget();
static LRESULT CALLBACK DivProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    DivW* d = (DivW*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (m) {
        case WM_NCCREATE:
            SetWindowLongPtrW(h, GWLP_USERDATA,
                              (LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_SETCURSOR:
            SetCursor(
                LoadCursorW(nullptr, d && d->vert ? IDC_SIZEWE : IDC_SIZENS));
            return TRUE;
        case WM_MOUSEMOVE:
            if (d && d->drag) {
                POINT c;
                GetCursorPos(&c);
                float r = d->vert
                              ? (float)(c.x - d->region.left) /
                                    (float)(d->region.right - d->region.left)
                              : (float)(c.y - d->region.top) /
                                    (float)(d->region.bottom - d->region.top);
                bool sn = false;
                r = SnapRatio(r, &sn);
                d->snapped = sn;
                if (d->node >= 0 && d->node < (int)g_sel.ratios.size() &&
                    fabsf(g_sel.ratios[d->node] - r) > 0.0005f) {
                    g_sel.ratios[d->node] = r;
                    g_col.instant = true;  // follow the cursor without gliding
                    CollageRetarget();
                    g_panel.dirty = true;
                    KickAnim();
                }
            } else if (d && !d->hover) {
                d->hover = true;
                TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                DivRender(d);
                PresentLayered(h, d->cv, d->bar.left, d->bar.top,
                               d->bar.right - d->bar.left,
                               d->bar.bottom - d->bar.top, 1.f);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (d && !d->drag) {
                d->hover = false;
                DivRender(d);
                PresentLayered(h, d->cv, d->bar.left, d->bar.top,
                               d->bar.right - d->bar.left,
                               d->bar.bottom - d->bar.top, 1.f);
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (d) {
                d->drag = true;
                SetCapture(h);
            }
            return 0;
        case WM_LBUTTONUP:
            if (d && d->drag) {
                d->drag = false;
                d->snapped = false;
                ReleaseCapture();
                g_col.instant = false;
                ColSaveRatios();
                CollageRetarget();
                g_panel.dirty = true;
                KickAnim();
            }
            return 0;
        case WM_NCDESTROY:
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, m, w, l);
}
static void DivClear() {
    for (DivW* d : g_col.divs) {
        if (d->self)
            DestroyWindow(d->self);
        d->cv.Free();
        delete d;
    }
    g_col.divs.clear();
}
static void DivSync(const std::vector<DivInfo>& infos) {
    while (g_col.divs.size() > infos.size()) {
        DivW* d = g_col.divs.back();
        g_col.divs.pop_back();
        if (d->self)
            DestroyWindow(d->self);
        d->cv.Free();
        delete d;
    }
    while (g_col.divs.size() < infos.size()) {
        DivW* d = new DivW;
        d->self = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
            L"WindowStackDiv", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
            g_inst, d);
        g_col.divs.push_back(d);
    }
    for (size_t i = 0; i < infos.size(); i++) {
        DivW* d = g_col.divs[i];
        d->node = infos[i].node;
        d->vert = infos[i].vert;
        d->bar = infos[i].bar;
        d->region = infos[i].region;
        if (d->self)
            DivPlace(d);
    }
}

// ---- Arranging ----
// A window's target rect: its cell grown by the window's invisible frame (measured now, not when it was
// maximized), or, for a fixed-size window, its own size centered in the cell.
static void CollageSetTarget(CWin& c) {
    if (IsIconic(c.h))
        return;
    FrameInsets(c.h, &c.ins);
    RECT wr{};
    GetWindowRect(c.h, &wr);
    if (c.resizable) {
        c.target = {c.cell.left - c.ins.left, c.cell.top - c.ins.top,
                    c.cell.right + c.ins.right, c.cell.bottom + c.ins.bottom};
    } else {
        int ww = wr.right - wr.left, hh = wr.bottom - wr.top;
        int vw = ww - c.ins.left - c.ins.right, vh = hh - c.ins.top - c.ins.bottom;
        int x = c.cell.left + ((c.cell.right - c.cell.left) - vw) / 2 - c.ins.left;
        int y = c.cell.top + ((c.cell.bottom - c.cell.top) - vh) / 2 - c.ins.top;
        c.target = {x, y, x + ww, y + hh};
    }
}
// Computes every window's cell and its target rect (the cell grown by the
// window's invisible frame), and moves the dividers. Windows then glide there
// on springs (CollageStep).
static void CollageRetarget() {
    int n = (int)g_col.wins.size();
    if (n < 1)
        return;
    if (n != g_sel.n || !g_sel.tree)
        ColSelect(n);
    std::vector<RECT> cells(n);
    std::vector<DivInfo> divs;
    int gap = Sc((float)g_cfg.collageGap), hit = imax(gap, Sc(12));
    LayoutCells(*g_sel.tree, g_sel.ratios, 0, CollageArea(), gap, hit, cells,
                &divs);
    for (int i = 0; i < n; i++) {
        CWin& c = g_col.wins[i];
        if (!IsWindow(c.h))
            continue;
        c.cell = cells[i];
        c.resizable = (GetWindowLongW(c.h, GWL_STYLE) & WS_THICKFRAME) != 0;
        CollageSetTarget(c);
        c.fixed = false;
        c.verified = false;
        c.retries = 0;
        c.last = {-32000, -32000, -32000,
                  -32000};  // always send the first frame, even if the model
                            // thinks it is there
    }
    if (!g_col.leaving)
        DivSync(divs);
    KickAnim();
}
static void CollageFinish() {
    for (auto& c : g_col.wins)
        if (IsWindow(c.h) && !IsIconic(c.h)) {
            if (c.origMax)
                ShowWindowAsync(c.h, SW_MAXIMIZE);
            if (c.origMin)
                ShowWindowAsync(c.h, SW_MINIMIZE);
        }
    g_col.wins.clear();
    g_col.active = g_col.leaving = g_col.instant = false;
    g_collageOn = false;
    DivClear();
    g_panel.dirty = true;
    PillInvalidate();
}
static void CollageEnter() {
    std::vector<HWND> set = CollageSet();
    if (set.size() < 2) {
        ToastAtCursor(L"Pin at least two windows to arrange them");
        return;
    }
    if (g_col.active && g_col.leaving) {  // changed our mind mid-way
        g_col.leaving = false;
    } else {
        g_col.wins.clear();
        for (HWND h : set)
            g_col.wins.push_back(MakeCWin(h));
    }
    g_col.active = true;
    g_collageOn = true;
    ColSelect((int)g_col.wins.size());
    CollageRetarget();
    ApplyZOrder();
    ShowToast(
        g_sel.defs[g_sel.idx].name, nullptr,
        [] {
            RECT r{};
            GetWindowRect(g_pill.hwnd, &r);
            return r;
        }(),
        g_cfg.sideRight ? 0 : 1, 1100);
    g_panel.dirty = true;
    PillInvalidate();
}
static void CollageExit(bool instant) {
    if (!g_col.active)
        return;
    DivClear();
    g_col.leaving = true;
    for (auto& c : g_col.wins) {
        c.target = c.orig;
        if (instant || !(g_cfg.anim && !g_reducedMotion))
            CollageRelease(c);
    }
    if (instant || !(g_cfg.anim && !g_reducedMotion)) {
        g_col.wins.clear();
        g_col.active = g_col.leaving = false;
        g_collageOn = false;
        return;
    }
    KickAnim();
    g_panel.dirty = true;
    PillInvalidate();
}
static void ToggleCollage() {
    if (g_col.active && !g_col.leaving)
        CollageExit(false);
    else
        CollageEnter();
}
static void CollageNextLayout(int dir) {
    int n = (int)CollageSet().size();
    if (n < 2) {
        ToastAtCursor(L"Pin at least two windows first");
        return;
    }
    ColSelect(n);
    int cnt = (int)g_sel.defs.size();
    g_prefs[PrefKeyL(n)] = std::to_wstring((g_sel.idx + dir + cnt) % cnt);
    MarkDirty();
    ColSelect(n);
    if (g_col.active && !g_col.leaving)
        CollageRetarget();
    else
        CollageEnter();  // a layout hotkey also arranges
    RECT r{};
    GetWindowRect(g_pill.hwnd, &r);
    ShowToast(g_sel.defs[g_sel.idx].name, nullptr, r, g_cfg.sideRight ? 0 : 1,
              1100);
    g_panel.dirty = true;
    KickAnim();
}
// Keeps the tiled set in step with the pinned list (pin, unpin, close,
// minimize, reorder).
static void CollageSync() {
    if (!g_col.active || g_col.leaving)
        return;
    std::vector<HWND> set = CollageSet();
    if (set.size() < 2) {
        CollageExit(false);
        return;
    }
    bool same = set.size() == g_col.wins.size();
    for (size_t i = 0; same && i < set.size(); i++)
        same = set[i] == g_col.wins[i].h;
    if (same) {  // same windows: only react when one was minimized or restored
        for (auto& c : g_col.wins)
            if (c.wasIconic != (IsIconic(c.h) != 0)) {
                KickAnim();
                break;
            }
        return;
    }
    std::vector<CWin> nw;
    for (HWND h : set) {
        bool found = false;
        for (auto& c : g_col.wins)
            if (c.h == h) {
                nw.push_back(c);
                found = true;
                break;
            }
        if (!found)
            nw.push_back(MakeCWin(h));
    }
    for (auto& c : g_col.wins) {
        bool kept = false;
        for (auto& k : nw)
            if (k.h == c.h)
                kept = true;
        if (!kept)
            CollageRelease(c);
    }
    g_col.wins.swap(nw);
    ColSelect((int)g_col.wins.size());
    CollageRetarget();
}
static void SwapPinned(HWND a, HWND b) {
    auto ia = std::find(g_pinned.begin(), g_pinned.end(), a);
    auto ib = std::find(g_pinned.begin(), g_pinned.end(), b);
    if (ia == g_pinned.end() || ib == g_pinned.end())
        return;
    std::iter_swap(ia, ib);
    SaveOrders();
    ApplyZOrder();
    RefreshRows();
    CollageSync();
    g_panel.dirty = true;
    PillInvalidate();
}
// Dropping a tiled window on another cell swaps them; dropping it anywhere else
// snaps it back.
static void CollageOnMoveEnd(HWND h) {
    if (!g_col.active || g_col.leaving)
        return;
    int i = -1, j = -1;
    POINT p;
    GetCursorPos(&p);
    for (int k = 0; k < (int)g_col.wins.size(); k++) {
        if (g_col.wins[k].h == h)
            i = k;
        if (PtInRect(&g_col.wins[k].cell, p))
            j = k;
    }
    if (i < 0)
        return;
    {  // the user moved this window: resync our idea of where it is, or nothing
       // would ever be sent to snap it back
        RECT wr{};
        GetWindowRect(h, &wr);
        CWin& m = g_col.wins[i];
        m.x = wr.left;
        m.y = wr.top;
        m.w = wr.right - wr.left;
        m.hh = wr.bottom - wr.top;
        m.vx = m.vy = m.vw = m.vh = 0;
    }
    if (j >= 0 && j != i)
        SwapPinned(g_col.wins[i].h, g_col.wins[j].h);
    else
        CollageRetarget();
}
// One frame: windows glide to their cells together (batched, async so a slow
// app cannot stall us).
static bool CollageStep(double dt) {
    if (!g_col.active || g_col.wins.empty())
        return false;
    bool moving = false;
    bool anim = g_cfg.anim && !g_reducedMotion && !g_col.instant;
    for (auto& c : g_col.wins) {
        if (!IsWindow(c.h))
            continue;
        if (IsIconic(c.h)) {  // minimized: its tile stays reserved, nothing to move
            c.wasIconic = true;
            continue;
        }
        if (c.wasIconic) {  // it came back: send it to its tile
            c.wasIconic = false;
            RECT cur{};
            GetWindowRect(c.h, &cur);
            c.x = cur.left;
            c.y = cur.top;
            c.w = cur.right - cur.left;
            c.hh = cur.bottom - cur.top;
            c.vx = c.vy = c.vw = c.vh = 0;
            c.last = {-32000, -32000, -32000, -32000};
            c.verified = false;
            c.retries = 0;
            c.resizable = (GetWindowLongW(c.h, GWL_STYLE) & WS_THICKFRAME) != 0;
            CollageSetTarget(c);
        }
        if (!anim) {
            c.x = c.target.left;
            c.y = c.target.top;
            c.w = c.target.right - c.target.left;
            c.hh = c.target.bottom - c.target.top;
            c.vx = c.vy = c.vw = c.vh = 0;
        } else {  // critically damped: no overshoot, so windows never ride over
                  // their neighbours
            moving |= SpringTowards(c.x, c.vx, c.target.left, 0.28, dt, 1.0);
            moving |= SpringTowards(c.y, c.vy, c.target.top, 0.28, dt, 1.0);
            moving |= SpringTowards(c.w, c.vw, c.target.right - c.target.left,
                                    0.28, dt, 1.0);
            moving |= SpringTowards(c.hh, c.vh, c.target.bottom - c.target.top,
                                    0.28, dt, 1.0);
        }
        RECT want = {(LONG)lround(c.x), (LONG)lround(c.y),
                     (LONG)lround(c.x + c.w), (LONG)lround(c.y + c.hh)};
        if (EqualRect(&want, &c.last))
            continue;
        UINT fl = SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;
        if (!c.resizable)
            fl |= SWP_NOSIZE;
        // One call per window (a batch is thrown away entirely if a single
        // window refuses it).
        SetWindowPos(c.h, nullptr, want.left, want.top, want.right - want.left,
                     want.bottom - want.top, fl);
        c.last = want;
        c.sentTick = GetTickCount();
    }
    if (moving)
        return true;
    if (g_col.leaving) {
        CollageFinish();
        return false;
    }
    if (g_col.instant)
        return false;
    // Everything has glided into place. Some apps ignore a resize while they
    // are busy, so check each window's real bounds and ask again
    // (synchronously) if it did not take; at last center any that are still too
    // big.
    bool again = false;
    DWORD now = GetTickCount();
    for (auto& c : g_col.wins) {
        if (c.verified || !IsWindow(c.h) || IsIconic(c.h))
            continue;
        if (IsHungAppWindow(c.h)) {
            c.verified = true;
            continue;
        }
        if (now - c.sentTick <
            160) {  // give the app a moment to apply the last request
            again = true;
            continue;
        }
        RECT eb{}, wr{};
        GetWindowRect(c.h, &wr);
        if (FAILED(
                DwmGetWindowAttribute(c.h, DWA_FRAME_BOUNDS, &eb, sizeof eb)))
            eb = wr;
        auto off = [](LONG a, LONG b) { return abs((int)(a - b)) > 2; };
        bool fits =
            !c.resizable ||
            !(off(eb.left, c.cell.left) || off(eb.top, c.cell.top) ||
              off(eb.right, c.cell.right) || off(eb.bottom, c.cell.bottom));
        if (!fits && c.retries < 4) {
            c.retries++;
            CollageSetTarget(c);  // measure the frame again: it differs between maximized and normal windows
            UINT fl =
                SWP_NOZORDER | SWP_NOACTIVATE | (c.resizable ? 0 : SWP_NOSIZE);
            SetWindowPos(c.h, nullptr, c.target.left, c.target.top,
                         c.target.right - c.target.left,
                         c.target.bottom - c.target.top, fl);
            c.x = c.target.left;
            c.y = c.target.top;
            c.w = c.target.right - c.target.left;
            c.hh = c.target.bottom - c.target.top;
            c.last = c.target;
            c.sentTick = now;
            again = true;
            continue;
        }
        c.verified = true;
        int cw = c.cell.right - c.cell.left, ch = c.cell.bottom - c.cell.top;
        int ew = eb.right - eb.left, eh = eb.bottom - eb.top;
        if (ew > cw + 2 || eh > ch + 2) {  // an app minimum size: center it so
                                           // the overlap is shared evenly
            int x = c.cell.left + (cw - ew) / 2 - (eb.left - wr.left);
            int y = c.cell.top + (ch - eh) / 2 - (eb.top - wr.top);
            SetWindowPos(c.h, nullptr, x, y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
    return again;
}

// ---- Collage panel: a separate glass window to pick a layout, swap apps and
// adjust sizes ----
static bool IsPanelOpen() {
    return g_panel.hwnd && g_panel.target > 0;
}
struct PGeo {
    RECT close{}, toggle{}, reset{}, prev{}, inner{};
    std::vector<RECT> pick, cells;
    std::vector<DivInfo> divs;
};
static std::vector<float> DefaultRatios(const LTree& t) {
    std::vector<float> r(t.n.size(), 0.5f);
    for (size_t i = 0; i < t.n.size(); i++)
        r[i] = t.n[i].ratio;
    return r;
}
static PGeo PanelGeometry(int n) {
    PGeo g;
    int W = g_panel.W, H = g_panel.H, pad = Sc(22);
    g.close = {W - pad - Sc(32), Sc(16), W - pad, Sc(16) + Sc(32)};
    g.toggle = {g.close.left - Sc(12) - Sc(176), Sc(16), g.close.left - Sc(12),
                Sc(16) + Sc(32)};
    if (n >= 2 && g_sel.n == n) {
        int px = pad;
        for (size_t i = 0; i < g_sel.defs.size(); i++) {
            g.pick.push_back({px, Sc(108), px + Sc(88), Sc(108) + Sc(56)});
            px += Sc(100);
        }
    }
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(PillMonitor(), &mi);
    float aw = (float)(mi.rcWork.right - mi.rcWork.left),
          ah = (float)(mi.rcWork.bottom - mi.rcWork.top);
    if (aw < 1.f) aw = 16.f;
    if (ah < 1.f) ah = 9.f;
    int top = Sc(184), bottom = H - Sc(66), ph = bottom - top;
    if (ph < 40) ph = 40;
    int pw = (int)(ph * aw / ah);
    int maxPw = W - 2 * pad;
    if (maxPw < 40) maxPw = 40;
    if (pw > maxPw) {
        pw = maxPw;
        ph = (int)(pw * ah / aw);
    }
    if (ph < 40) ph = 40;
    if (pw < 40) pw = 40;
    int pl = (W - pw) / 2, pt = top + ((bottom - top) - ph) / 2;
    g.prev = {pl, pt, pl + pw, pt + ph};
    g.inner = g.prev;
    InflateRect(&g.inner, -Sc(6), -Sc(6));
    if (n >= 2 && g_sel.n == n && g_sel.tree && !g_sel.tree->n.empty()) {
        std::vector<float> ratios = g_sel.ratios;
        if (ratios.size() < g_sel.tree->n.size())
            ratios.resize(g_sel.tree->n.size(), 0.5f);
        g.cells.assign(n, RECT{});
        LayoutCells(*g_sel.tree, ratios, 0, g.inner, Sc(5), Sc(14),
                    g.cells, &g.divs);
    }
    g.reset = {W - pad - Sc(128), H - Sc(48), W - pad, H - Sc(48) + Sc(32)};
    return g;
}
// Smooth motion in the panel: every tile belongs to a window and glides to wherever the layout puts it (so a swap
// or a layout change animates), the dragged tile follows the cursor on a quick spring, and resizing by a divider
// follows the cursor exactly.
struct PAnim {
    double x = 0, y = 0, w = 0, h = 0, vx = 0, vy = 0, vw = 0, vh = 0;
    bool init = false;
};
static std::unordered_map<HWND, PAnim> g_panelAnim;
static struct {
    double x = 0, y = 0, vx = 0, vy = 0;
    bool init = false;
} g_panelGhost;
static bool g_panelAnimating = false;
static RECT AnimCell(HWND h, const RECT& fallback) {
    auto it = g_panelAnim.find(h);
    if (it == g_panelAnim.end() || !it->second.init)
        return fallback;
    const PAnim& a = it->second;
    if (!std::isfinite(a.x) || !std::isfinite(a.y) || !std::isfinite(a.w) ||
        !std::isfinite(a.h))
        return fallback;
    return {(LONG)lround(a.x), (LONG)lround(a.y), (LONG)lround(a.x + a.w),
            (LONG)lround(a.y + a.h)};
}
static bool PanelAnimate(const std::vector<HWND>& set, double dt) {
    int n = (int)set.size();
    PGeo pg = PanelGeometry(n);
    for (auto it = g_panelAnim.begin(); it != g_panelAnim.end();) {
        if (std::find(set.begin(), set.end(), it->first) == set.end())
            it = g_panelAnim.erase(it);
        else
            ++it;
    }
    bool moving = false;
    const bool direct = g_panel.dragDiv || g_col.instant;
    for (int i = 0; i < (int)pg.cells.size() && i < n; i++) {
        HWND hw = set[i];
        auto itA = g_panelAnim.find(hw);
        if (itA == g_panelAnim.end())
            itA = g_panelAnim.emplace(hw, PAnim{}).first;
        PAnim a = itA->second; // copy: avoid reference invalidation on rehash
        const RECT& t = pg.cells[i];
        double tx = t.left, ty = t.top, tw = t.right - t.left, th = t.bottom - t.top;
        if (!std::isfinite(tx) || !std::isfinite(ty) || !std::isfinite(tw) ||
            !std::isfinite(th)) {
            a = {};
            g_panelAnim[hw] = a;
            continue;
        }
        if (!a.init || direct) {
            a.x = tx; a.y = ty; a.w = tw; a.h = th;
            a.vx = a.vy = a.vw = a.vh = 0;
            a.init = true;
            g_panelAnim[hw] = a;
            continue;
        }
        moving |= SpringTowards(a.x, a.vx, tx, 0.16, dt, 1.0);
        moving |= SpringTowards(a.y, a.vy, ty, 0.16, dt, 1.0);
        moving |= SpringTowards(a.w, a.vw, tw, 0.16, dt, 1.0);
        moving |= SpringTowards(a.h, a.vh, th, 0.16, dt, 1.0);
        g_panelAnim[hw] = a;
    }
    if (g_panel.dragCell && g_panel.press.i >= 0 && g_panel.press.i < n) {
        if (!g_panelGhost.init) {
            g_panelGhost.x = g_panel.cur.x;
            g_panelGhost.y = g_panel.cur.y;
            g_panelGhost.vx = g_panelGhost.vy = 0;
            g_panelGhost.init = true;
        }
        moving |= SpringTowards(g_panelGhost.x, g_panelGhost.vx, (double)g_panel.cur.x, 0.05, dt, 1.0);
        moving |= SpringTowards(g_panelGhost.y, g_panelGhost.vy, (double)g_panel.cur.y, 0.05, dt, 1.0);
    } else
        g_panelGhost.init = false;
    return moving;
}
static PHit PanelHit(POINT p, int n) {
    PGeo g = PanelGeometry(n);
    if (PtInRect(&g.close, p))
        return {PK_CLOSE, 0};
    if (PtInRect(&g.toggle, p))
        return {PK_TOGGLE, 0};
    if (PtInRect(&g.reset, p))
        return {PK_RESET, 0};
    for (int i = 0; i < (int)g.pick.size(); i++)
        if (PtInRect(&g.pick[i], p))
            return {PK_PICK, i};
    for (int i = 0; i < (int)g.divs.size(); i++)
        if (PtInRect(&g.divs[i].bar, p))
            return {PK_DIV, i};
    for (int i = 0; i < (int)g.cells.size(); i++)
        if (PtInRect(&g.cells[i], p))
            return {PK_CELL, i};
    return {PK_NONE, -1};
}
static void DrawLayoutMini(gp::Graphics& g,
                           const Theme& th,
                           const LTree& t,
                           RECT r,
                           bool sel,
                           bool hot) {
    FillRound(g, hot ? th.active : th.hover, (float)r.left, (float)r.top,
              (float)(r.right - r.left), (float)(r.bottom - r.top),
              (float)Sc(10));
    RECT in = r;
    InflateRect(&in, -Sc(6), -Sc(6));
    std::vector<RECT> cells(t.leaves);
    LayoutCells(t, DefaultRatios(t), 0, in, Sc(2), 0, cells, nullptr);
    for (auto& c : cells)
        FillRound(g, sel ? Ca(th.accent, 0.75f) : Ca(th.fg, 0.28f),
                  (float)c.left, (float)c.top, (float)(c.right - c.left),
                  (float)(c.bottom - c.top), (float)Sc(2.5f));
    if (sel)
        StrokeRound(g, th.accent, r.left + 0.5f, r.top + 0.5f,
                    (float)(r.right - r.left) - 1,
                    (float)(r.bottom - r.top) - 1, (float)Sc(10), 1.5f);
}
static void RenderPanel(const std::vector<HWND>& set) {
    int W = g_panel.W, H = g_panel.H, pad = Sc(22), n = (int)set.size();
    if (W < 2 || H < 2 || !g_panel.cv.Ensure(W, H, false))
        return;
    Canvas& c = g_panel.cv;
    c.Clear(W, H);
    if (!c.g)
        return;
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    bool gl = g_panel.glass.ok;
    if (!gl) {
        FillRound(g, th.solid, 0, 0, (float)W, (float)H, g_panel.r);
        StrokeEdge(g, th, 0.5f, 0.5f, W - 1.f, H - 1.f, g_panel.r);
    } else
        FillRound(g, C(2, 0, 0, 0), 0, 0, (float)W, (float)H, g_panel.r);
    PGeo pg = PanelGeometry(n);
    bool active = g_col.active && !g_col.leaving;
    DrawTxt(
        g, L"Collage", (float)Sc(19), true, th.fg,
        gp::RectF((float)pad, (float)Sc(12), (float)Sc(200), (float)Sc(28)));
    DrawTxt(
        g,
        n >= 2 ? std::to_wstring(n) + L" pinned windows"
               : std::wstring(L"Pin two or more windows to use layouts"),
        (float)Sc(12.5f), false, th.muted,
        gp::RectF((float)pad, (float)Sc(42), (float)Sc(330), (float)Sc(20)));
    // close
    bool hc = g_panel.hot.k == PK_CLOSE;
    if (hc)
        FillRound(g, th.active, (float)pg.close.left, (float)pg.close.top,
                  (float)Sc(32), (float)Sc(32), (float)Sc(10));
    DrawGlyph(g, 0xE711, (float)Sc(12), th.fg,
              gp::RectF((float)pg.close.left, (float)pg.close.top,
                        (float)Sc(32), (float)Sc(32)));
    // arrange / back to normal
    bool ht = g_panel.hot.k == PK_TOGGLE;
    float tw = (float)(pg.toggle.right - pg.toggle.left),
          thh = (float)(pg.toggle.bottom - pg.toggle.top);
    if (active) {
        FillRound(g, ht ? th.active : th.hover, (float)pg.toggle.left,
                  (float)pg.toggle.top, tw, thh, (float)Sc(10));
        StrokeRound(g, Ca(th.accent, 0.9f), pg.toggle.left + 0.5f,
                    pg.toggle.top + 0.5f, tw - 1, thh - 1, (float)Sc(10));
    } else
        FillRound(g, Ca(th.accent, ht ? 1.f : 0.85f), (float)pg.toggle.left,
                  (float)pg.toggle.top, tw, thh, (float)Sc(10));
    DrawTxt(g, active ? L"Back to normal" : L"Arrange windows",
            (float)Sc(13.5f), true, active ? th.fg : C(255, 255, 255, 255),
            gp::RectF((float)pg.toggle.left, (float)pg.toggle.top, tw, thh),
            gp::StringAlignmentCenter);
    if (n < 2) {
        DrawTxt(g, L"Pin another window and its layouts appear here.",
                (float)Sc(14), false, th.muted,
                gp::RectF((float)pad, (float)Sc(180), (float)(W - 2 * pad),
                          (float)Sc(40)),
                gp::StringAlignmentCenter);
        return;
    }
    // layouts for this count
    DrawTxt(
        g, L"Layouts for " + std::to_wstring(n) + L" windows", (float)Sc(12),
        true, th.muted,
        gp::RectF((float)pad, (float)Sc(82), (float)Sc(300), (float)Sc(20)));
    for (int i = 0; i < (int)pg.pick.size(); i++) {
        DrawLayoutMini(g, th, TreeFor(g_sel.defs[i].spec), pg.pick[i],
                       i == g_sel.idx,
                       g_panel.hot.k == PK_PICK && g_panel.hot.i == i);
        DrawTxt(g, g_sel.defs[i].name, (float)Sc(11), false,
                i == g_sel.idx ? th.fg : th.muted,
                gp::RectF((float)pg.pick[i].left - Sc(4),
                          (float)pg.pick[i].bottom + Sc(1),
                          (float)(pg.pick[i].right - pg.pick[i].left + Sc(8)),
                          (float)Sc(16)),
                gp::StringAlignmentCenter);
    }
    // the monitor, with one cell per window
    FillRound(g, Ca(th.fg, 0.06f), (float)pg.prev.left, (float)pg.prev.top,
              (float)(pg.prev.right - pg.prev.left),
              (float)(pg.prev.bottom - pg.prev.top), (float)Sc(12));
    StrokeRound(g, th.border, pg.prev.left + 0.5f, pg.prev.top + 0.5f,
                (float)(pg.prev.right - pg.prev.left) - 1,
                (float)(pg.prev.bottom - pg.prev.top) - 1, (float)Sc(12));
    int drop = -1;
    if (g_panel.dragCell)
        for (int i = 0; i < (int)pg.cells.size(); i++)
            if (PtInRect(&pg.cells[i], g_panel.cur) && i != g_panel.press.i)
                drop = i;
    for (int i = 0; i < (int)pg.cells.size() && i < n; i++) {
        if (g_panel.dragCell && i == g_panel.press.i) {  // an outline marks where the dragged tile came from
            RECT ph = pg.cells[i];
            StrokeRound(g, Ca(th.fg, 0.25f), ph.left + 0.5f, ph.top + 0.5f,
                        (float)(ph.right - ph.left) - 1, (float)(ph.bottom - ph.top) - 1,
                        (float)Sc(8));
            continue;
        }
        RECT rc = AnimCell(set[i], pg.cells[i]);
        float x = (float)rc.left, y = (float)rc.top,
              w = (float)(rc.right - rc.left), h = (float)(rc.bottom - rc.top);
        bool hot =
            (g_panel.hot.k == PK_CELL && g_panel.hot.i == i) || i == drop;
        FillRound(g, hot ? th.active : Ca(th.fg, 0.14f), x, y, w, h,
                  (float)Sc(8));
        StrokeRound(g, i == drop ? th.accent : th.border, x + 0.5f, y + 0.5f,
                    w - 1, h - 1, (float)Sc(8), i == drop ? 2.f : 1.f);
        Win* wn = FindWin(set[i]);
        float md = fminf(w, h);
        if (wn && md > Sc(40)) {
            int isz = (int)fminf((float)Sc(34), md * 0.4f);
            DrawIconImg(
                g, IconOf(wn),
                gp::Rect((int)(x + (w - isz) / 2.f),
                         (int)(y + (h - isz) / 2.f - (h > Sc(76) ? Sc(8) : 0)),
                         isz, isz),
                IsIconic(set[i]) ? 0.45f : 1.f);
            if (h > Sc(76))
                DrawTxt(g, wn->appName, (float)Sc(11), false, th.fg,
                        gp::RectF(x + 4, y + (h + isz) / 2.f - Sc(2), w - 8,
                                  (float)Sc(18)),
                        gp::StringAlignmentCenter);
        }
        if (IsIconic(set[i]) && h > Sc(50))
            DrawTxt(g, L"Minimized", (float)Sc(10.5f), false, th.muted,
                    gp::RectF(x + 4, y + h - Sc(22), w - 8, (float)Sc(18)), gp::StringAlignmentCenter);
        FillRound(g, Ca(th.accent, 0.9f), x + Sc(5), y + Sc(5), (float)Sc(17),
                  (float)Sc(17), (float)Sc(8.5f));
        DrawTxt(g, std::to_wstring(i + 1), (float)Sc(10.5f), true,
                C(255, 255, 255, 255),
                gp::RectF(x + Sc(5), y + Sc(5), (float)Sc(17), (float)Sc(17)),
                gp::StringAlignmentCenter);
    }
    for (int i = 0; i < (int)pg.divs.size(); i++) {  // draggable dividers
        bool hv = (g_panel.hot.k == PK_DIV && g_panel.hot.i == i) ||
                  (g_panel.dragDiv && g_panel.press.i == i);
        RECT b = pg.divs[i].bar;
        float gw = pg.divs[i].vert ? (float)Sc(hv ? 5 : 3) : (float)Sc(34),
              gh = pg.divs[i].vert ? (float)Sc(34) : (float)Sc(hv ? 5 : 3);
        FillRound(g, hv ? th.accent : Ca(th.fg, 0.45f),
                  (b.left + b.right - gw) / 2, (b.top + b.bottom - gh) / 2, gw,
                  gh, 2.f);
    }
    if (g_panel.dragCell && g_panel.press.i >= 0 &&
        g_panel.press.i < (int)pg.cells.size() &&
        g_panel.press.i < (int)set.size()) {  // the dragged cell follows the cursor
        RECT rc = pg.cells[g_panel.press.i];
        float w = (float)(rc.right - rc.left), h = (float)(rc.bottom - rc.top);
        float x = (float)g_panelGhost.x - w / 2, y = (float)g_panelGhost.y - h / 2;
        for (int k = 4; k >= 1; k--)
            FillRound(g, C(8, 0, 0, 0), x - k, y - k + 3, w + k * 2.f,
                      h + k * 2.f, (float)Sc(8) + k);
        FillRound(g, th.solid, x, y, w, h, (float)Sc(8));
        FillRound(g, th.active, x, y, w, h, (float)Sc(8));
        StrokeRound(g, th.accent, x + 0.5f, y + 0.5f, w - 1, h - 1,
                    (float)Sc(8), 1.5f);
        if (Win* wn = FindWin(set[g_panel.press.i]))
            DrawIconImg(g, IconOf(wn),
                        gp::Rect((int)(x + w / 2 - Sc(16)),
                                 (int)(y + h / 2 - Sc(16)), Sc(32), Sc(32)),
                        1.f);
    }
    // footer
    DrawTxt(g,
            L"Drag a window onto another to swap  -  drag a divider to resize",
            (float)Sc(11.5f), false, th.muted,
            gp::RectF((float)pad, (float)(H - Sc(48)),
                      (float)(W - pad * 2 - Sc(140)), (float)Sc(32)));
    bool hr = g_panel.hot.k == PK_RESET;
    FillRound(g, hr ? th.active : th.hover, (float)pg.reset.left,
              (float)pg.reset.top, (float)Sc(128), (float)Sc(32),
              (float)Sc(10));
    DrawTxt(g, L"Reset sizes", (float)Sc(12.5f), false, th.fg,
            gp::RectF((float)pg.reset.left, (float)pg.reset.top, (float)Sc(128),
                      (float)Sc(32)),
            gp::StringAlignmentCenter);
}
static LRESULT CALLBACK PanelMouseHook(int code, WPARAM wp, LPARAM lp) {
    // Installed only while the panel is open: a click outside the panel and the
    // pill closes it.
    if (code == HC_ACTION && IsPanelOpen() &&
        (wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN ||
         wp == WM_MBUTTONDOWN)) {
        MSLLHOOKSTRUCT* ms = (MSLLHOOKSTRUCT*)lp;
        RECT a, b;
        GetWindowRect(g_panel.hwnd, &a);
        GetWindowRect(g_pill.hwnd, &b);
        bool onDiv = false;
        for (DivW* d : g_col.divs) {
            RECT r;
            if (d->self && GetWindowRect(d->self, &r) && PtInRect(&r, ms->pt))
                onDiv = true;
        }
        if (!PtInRect(&a, ms->pt) && !PtInRect(&b, ms->pt) && !onDiv)
            PostMessageW(g_panel.hwnd, WM_WS_PANELCLOSE, 0, 0);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
static void PanelHook(bool on) {
    if (on && !g_panelHook)
        g_panelHook = SetWindowsHookExW(WH_MOUSE_LL, PanelMouseHook, g_inst, 0);
    else if (!on && g_panelHook) {
        UnhookWindowsHookEx(g_panelHook);
        g_panelHook = nullptr;
    }
}
static void ClosePanel() {
    if (!g_panel.hwnd || g_panel.target <= 0)
        return;
    g_panel.target = 0;
    PanelHook(false);
    g_panel.dragCell = g_panel.dragDiv = false;
    if (!(g_cfg.anim && !g_reducedMotion))
        g_panel.alpha = 0;
    g_panel.dirty = true;
    KickAnim();
}
static void OpenPanel() {
    if (!g_panel.hwnd || IsPanelOpen())
        return;
    HideToast();
    CloseMenu();
    int n = (int)CollageSet().size();
    if (n >= 2)
        ColSelect(n);
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(PillMonitor(), &mi);
    int workW = mi.rcWork.right - mi.rcWork.left;
    int workH = mi.rcWork.bottom - mi.rcWork.top;
    if (workW < 200) workW = 800;
    if (workH < 200) workH = 600;
    int W = Sc(720), H = Sc(520);
    W = imin(W, workW - Sc(40));
    H = imin(H, workH - Sc(40));
    W = iclamp(W, Sc(360), workW);
    H = iclamp(H, Sc(260), workH);
    g_panel.W = W;
    g_panel.H = H;
    g_panel.x = (mi.rcWork.left + mi.rcWork.right - W) / 2;
    g_panel.y = (mi.rcWork.top + mi.rcWork.bottom - H) / 2;
    g_panel.r = (float)Sc(22);
    if (g_panel.W < 40 || g_panel.H < 40)
        return;
    g_panel.hot = g_panel.press = {PK_NONE, -1};
    g_panelAnim.clear();
    g_panelAnimating = false;
    g_panelGhost.init = false;
    g_panel.dragCell = g_panel.dragDiv = false;
    g_panel.target = 1;
    g_panel.vel = 0;
    g_panel.alpha = (g_cfg.anim && !g_reducedMotion) ? 0.0 : 1.0;
    g_panel.dirty = true;
    PanelHook(true);
    KickAnim();
}
static void TogglePanel() {
    if (IsPanelOpen())
        ClosePanel();
    else
        OpenPanel();
}
// One frame of the panel: it rises into place on a spring while the glass and
// content fade as one.
static bool PanelStep(double dt) {
    if (!g_panel.hwnd)
        return false;
    bool open = g_panel.target > 0, shown = IsWindowVisible(g_panel.hwnd) != 0;
    if (!open && !shown)
        return false;
    if (g_panel.W < 40 || g_panel.H < 40) {
        g_panel.target = 0;
        g_panel.alpha = 0;
        g_panel.vel = 0;
        g_panelAnimating = false;
        ShowWindow(g_panel.hwnd, SW_HIDE);
        GlassHide(g_panel.glass);
        return false;
    }
    bool moving = SpringTowards(g_panel.alpha, g_panel.vel, g_panel.target,
                                0.34, dt, 0.8);
    if (!moving && !g_panel.dirty && !g_panelAnimating && shown)
        return false;
    g_panel.dirty = false;
    float a = Clamp01((float)g_panel.alpha);
    if (!open && g_panel.alpha <= 0.002) {
        ShowWindow(g_panel.hwnd, SW_HIDE);
        GlassHide(g_panel.glass);
        return false;
    }
    std::vector<HWND> set = CollageSet();
    int n = (int)set.size();
    if (n >= 2 && (g_sel.n != n || !g_sel.tree))
        ColSelect(n);
    bool am = PanelAnimate(set, dt);
    g_panelAnimating = am;
    int y = g_panel.y + (int)((1 - g_panel.alpha) * Sc(28));
    if (!shown)
        ShowWindow(g_panel.hwnd, SW_SHOWNOACTIVATE);
    Theme th = CurTheme();
    RECT rc = {g_panel.x, y, g_panel.x + g_panel.W, y + g_panel.H};
    GlassUpdate(g_panel.glass, g_panel.hwnd, rc, g_panel.r, a, TintAlphaF(), th,
                g_cfg.shadow);
    RenderPanel(set);
    PresentLayered(g_panel.hwnd, g_panel.cv, g_panel.x, y, g_panel.W, g_panel.H,
                   a);
    if (!shown)
        RaiseOwn();
    return moving || am;
}
static void ColSetLayout(int idx) {
    int n = g_sel.n;
    if (n < 2)
        return;
    g_prefs[PrefKeyL(n)] = std::to_wstring(idx);
    MarkDirty();
    ColSelect(n);
    if (g_col.active && !g_col.leaving)
        CollageRetarget();
    g_panel.dirty = true;
    KickAnim();
}
static LRESULT CALLBACK PanelProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    int n = (int)CollageSet().size();
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_SETCURSOR: {
            POINT c;
            GetCursorPos(&c);
            ScreenToClient(h, &c);
            PHit ht = g_panel.dragDiv ? g_panel.press : PanelHit(c, n);
            LPCWSTR cur = IDC_ARROW;
            if (ht.k == PK_DIV) {
                PGeo g = PanelGeometry(n);
                cur = (ht.i >= 0 && ht.i < (int)g.divs.size() &&
                       g.divs[ht.i].vert)
                          ? IDC_SIZEWE
                          : IDC_SIZENS;
            } else if (ht.k == PK_CLOSE || ht.k == PK_TOGGLE ||
                       ht.k == PK_RESET || ht.k == PK_PICK)
                cur = IDC_HAND;
            else if (g_panel.dragCell)
                cur = IDC_SIZEALL;
            SetCursor(LoadCursorW(nullptr, cur));
            return TRUE;
        }
        case WM_MOUSEMOVE: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            g_panel.cur = p;
            if (g_panel.dragDiv) {
                PGeo g = PanelGeometry(n);
                int i = g_panel.press.i;
                if (i >= 0 && i < (int)g.divs.size()) {
                    const DivInfo& d = g.divs[i];
                    float r = d.vert
                                  ? (float)(p.x - d.region.left) /
                                        (float)(d.region.right - d.region.left)
                                  : (float)(p.y - d.region.top) /
                                        (float)(d.region.bottom - d.region.top);
                    r = SnapRatio(r, nullptr);
                    if (d.node < (int)g_sel.ratios.size() &&
                        fabsf(g_sel.ratios[d.node] - r) > 0.0005f) {
                        g_sel.ratios[d.node] = r;
                        if (g_col.active && !g_col.leaving) {
                            g_col.instant = true;
                            CollageRetarget();
                        }
                    }
                }
                g_panel.dirty = true;
                KickAnim();
            } else if (g_panel.press.k == PK_CELL) {
                if (!g_panel.dragCell &&
                    (abs(p.x - g_panel.pressPt.x) > Sc(5) ||
                     abs(p.y - g_panel.pressPt.y) > Sc(5)))
                    g_panel.dragCell = true;
                g_panel.dirty = true;
                KickAnim();
            } else {
                PHit ht = PanelHit(p, n);
                if (ht.k != g_panel.hot.k || ht.i != g_panel.hot.i) {
                    g_panel.hot = ht;
                    g_panel.dirty = true;
                    KickAnim();
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_panel.hot = {PK_NONE, -1};
            g_panel.dirty = true;
            KickAnim();
            return 0;
        case WM_LBUTTONDOWN: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_panel.press = PanelHit(p, n);
            g_panel.pressPt = g_panel.cur = p;
            g_panel.dragCell = false;
            g_panel.dragDiv = g_panel.press.k == PK_DIV;
            if (g_panel.press.k == PK_DIV || g_panel.press.k == PK_CELL)
                SetCapture(h);
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            PHit pr = g_panel.press;
            bool dc = g_panel.dragCell, dd = g_panel.dragDiv;
            g_panel.press = {PK_NONE, -1};
            g_panel.dragCell = g_panel.dragDiv = false;
            if (GetCapture() == h)
                ReleaseCapture();
            std::vector<HWND> set = CollageSet();
            if (dd) {
                ColSaveRatios();
                g_col.instant = false;
                if (g_col.active && !g_col.leaving)
                    CollageRetarget();
            } else if (dc) {
                PHit to = PanelHit(p, n);
                if (to.k == PK_CELL && to.i != pr.i && pr.i >= 0 &&
                    pr.i < (int)set.size() && to.i < (int)set.size())
                    SwapPinned(set[pr.i],
                               set[to.i]);  // swapping cells reorders the
                                            // pinned list too
            } else {
                PHit up = PanelHit(p, n);
                if (up.k == pr.k && up.i == pr.i) {
                    switch (pr.k) {
                        case PK_CLOSE:
                            ClosePanel();
                            break;
                        case PK_TOGGLE:
                            ToggleCollage();
                            break;
                        case PK_RESET:
                            ColResetRatios();
                            if (g_col.active && !g_col.leaving)
                                CollageRetarget();
                            break;
                        case PK_PICK:
                            ColSetLayout(pr.i);
                            break;
                        case PK_CELL:
                            if (pr.i < (int)set.size())
                                ActivateWindow(set[pr.i]);
                            break;
                    }
                }
            }
            g_panel.dirty = true;
            KickAnim();
            return 0;
        }
        case WM_CAPTURECHANGED:
            g_panel.dragCell = g_panel.dragDiv = false;
            g_col.instant = false;
            return 0;
        case WM_WS_PANELCLOSE:
            ClosePanel();
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
// Called from RaiseOwn: stage 0 raises the dividers (below the pill), stage 1
// the panel (above the pill).
static void CollageRaise(int stage) {
    UINT fl = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    if (stage == 0) {
        for (DivW* d : g_col.divs)
            if (d->self && IsWindowVisible(d->self))
                SetWindowPos(d->self, HWND_TOPMOST, 0, 0, 0, 0, fl);
    } else if (g_panel.hwnd && IsWindowVisible(g_panel.hwnd)) {
        SetWindowPos(g_panel.hwnd, HWND_TOPMOST, 0, 0, 0, 0, fl);
        GlassFollow(g_panel.glass, g_panel.hwnd);
    }
}
// Shutdown: put every tiled window back and drop the panel.
static void CollageAbort() {
    PanelHook(false);
    if (g_col.active)
        CollageExit(true);
    DivClear();
    GlassDestroy(g_panel.glass);
    if (g_panel.hwnd)
        DestroyWindow(g_panel.hwnd);
    g_panel.hwnd = nullptr;
    g_panel.cv.Free();
}

// ===================================================================
// Hotkeys, cycling, event tracking, reconciliation
// ===================================================================
static bool SystemAppsLight() {
    DWORD v = 1, sz = sizeof v;
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz);
    return v != 0;
}
// Windows' own "transparency effects" switch and the energy saver turn glass
// off system-wide: show the solid look then.
static void RefreshSystemFlags() {
    DWORD on = 1, sz = sizeof on;
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &on, &sz);
    SYSTEM_POWER_STATUS sp{};
    bool saver = GetSystemPowerStatus(&sp) && sp.SystemStatusFlag == 1;
    DWORD routing = 0;
    if (!SystemParametersInfoW(SPI_GETMOUSEWHEELROUTING, 0, &routing, 0))
        routing = 0;
    bool changed = (on != 0) != g_transparencyOn || saver != g_energySaver;
    g_transparencyOn = on != 0;
    g_energySaver = saver;
    // 2 = mouse position (MOUSEWHEEL_ROUTING_MOUSE_POS): the wheel goes to the
    // window under the cursor. Hybrid (1) still follows focus, so keep the hook.
    g_wheelRouting = (routing == 2);
    if (g_wheelRouting)
        WheelHook(false);  // the pill gets WM_MOUSEWHEEL directly
    if (changed) {
        g_pill.dirty = g_menu.dirty = true;
        KickAnim();
    }
}
// A glass made as Windows starts or resumes may never get the blur: build them
// again.
static void GlassRenewAll() {
    GlassDestroy(g_pill.glass);
    GlassDestroy(g_menu.glass);
    GlassDestroy(g_toast.glass);
    GlassDestroy(g_panel.glass);
    g_pill.dirty = g_menu.dirty = g_panel.dirty = true;
    KickAnim();
}
static DWORD OsBuild() {
    typedef LONG(WINAPI * Fn)(OSVERSIONINFOW*);
    Fn f = (Fn)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
    OSVERSIONINFOW v{};
    v.dwOSVersionInfoSize = sizeof v;
    return (f && f(&v) == 0) ? v.dwBuildNumber : 0;
}
static bool ParseHotkey(const std::wstring& s, UINT& mods, UINT& vk) {
    mods = 0;
    vk = 0;
    std::wstring tmp = s + L"+", tok;
    std::vector<std::wstring> t;
    for (wchar_t ch : tmp) {
        if (ch == L'+') {
            if (!tok.empty()) {
                t.push_back(Lower(tok));
                tok.clear();
            }
        } else if (ch != L' ')
            tok += ch;
    }
    for (auto& k : t) {
        if (k == L"ctrl" || k == L"control")
            mods |= MOD_CONTROL;
        else if (k == L"alt")
            mods |= MOD_ALT;
        else if (k == L"shift")
            mods |= MOD_SHIFT;
        else if (k == L"win")
            mods |= MOD_WIN;
        else if (k.size() == 1 && iswalnum(k[0]))
            vk = (UINT)towupper(k[0]);
        else if (k == L"up")
            vk = VK_UP;
        else if (k == L"down")
            vk = VK_DOWN;
        else if (k == L"left")
            vk = VK_LEFT;
        else if (k == L"right")
            vk = VK_RIGHT;
        else if (k == L"home")
            vk = VK_HOME;
        else if (k == L"end")
            vk = VK_END;
        else if (k == L"pageup")
            vk = VK_PRIOR;
        else if (k == L"pagedown")
            vk = VK_NEXT;
        else if (k == L"space")
            vk = VK_SPACE;
        else if (k == L"tab")
            vk = VK_TAB;
        else if (k.size() >= 2 && k[0] == L'f') {
            int n = _wtoi(k.c_str() + 1);
            if (n >= 1 && n <= 24)
                vk = VK_F1 + n - 1;
        }
    }
    return mods &&
           vk;  // a modifier is mandatory so a bare key is never hijacked
}
static void RegisterHotkeys() {
    for (int i = HK_PILL; i <= HK_COLLNEXT; i++)
        UnregisterHotKey(g_ctl, i);
    for (int i = 0; i < 7; i++) {
        UINT mods, vk;
        if (g_cfg.hk[i].empty() || !ParseHotkey(g_cfg.hk[i], mods, vk))
            continue;
        if (!RegisterHotKey(g_ctl, HK_PILL + i, mods | MOD_NOREPEAT, vk))
            Wh_Log(L"Hotkey %d is already in use", i);
    }
}

static std::vector<HWND> g_cycleList;
static int g_cycleIdx = 0;
static DWORD g_cycleTick = 0;
// A cycling "session" snapshots the order so Chrome -> VS Code -> Explorer ->
// Chrome works even though every selection is moved to the top of the real
// pinned order.
static void CycleStep(int dir) {
    std::vector<HWND> vis = VisiblePinned();
    if (vis.size() < 2)
        return;
    DWORD now = GetTickCount();
    if (g_cycleList.empty() || now - g_cycleTick > 2000) {
        g_cycleList = vis;
        g_cycleIdx = 0;
    }
    g_cycleList.erase(std::remove_if(g_cycleList.begin(), g_cycleList.end(),
                                     [&](HWND h) {
                                         return std::find(vis.begin(),
                                                          vis.end(),
                                                          h) == vis.end();
                                     }),
                      g_cycleList.end());  // skip stale handles
    if (g_cycleList.empty())
        return;
    int n = (int)g_cycleList.size();
    g_cycleIdx = iclamp(g_cycleIdx, 0, n - 1);
    HWND sel = nullptr;
    for (int k = 0; k < n && !sel; k++) {
        g_cycleIdx = (g_cycleIdx + dir + n) % n;
        HWND c = g_cycleList[g_cycleIdx];
        if (IsWindow(c) && (IsWindowVisible(c) || IsIconic(c)) && !IsCloaked(c))
            sel = c;
    }
    if (!sel)
        return;
    g_cycleTick = now;
    ActivateWindow(sel);
    if (!g_collageOn)
        MoveToFront(sel);
    ApplyZOrder();
    RefreshRows();
    Win* w = FindWin(sel);
    if (w) {
        RECT r;
        GetWindowRect(g_pill.hwnd, &r);
        ShowToast(w->appName, IconOf(w), r, g_cfg.sideRight ? 0 : 1, 1100);
    }
    PillInvalidate();
    KickAnim();
}

static HWND g_prevFg = nullptr;
static void OnForeground(HWND hwnd) {
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (!root)
        root = hwnd;
    ConsiderWindow(root, false);
    if (IsPinned(root)) {
        if (g_cfg.activateReorders && !g_collageOn) {
            MoveToFront(root);
            RefreshRows();
        } else
            ApplyZOrder();
    }
    if (Win* w = FindWin(root))
        UpdateOverlay(w);
    if (g_prevFg && g_prevFg != root)
        if (Win* p = FindWin(g_prevFg))
            UpdateOverlay(p);
    g_prevFg = root;
    UpdatePillMonitor(false);
    RaiseOwn();  // an activated topmost window would otherwise cover the pill
    PillInvalidate();
}
static void CALLBACK WinEventProc(HWINEVENTHOOK,
                                  DWORD ev,
                                  HWND hwnd,
                                  LONG idObj,
                                  LONG idChild,
                                  DWORD,
                                  DWORD) {
    if (!hwnd || idObj != OBJID_WINDOW || idChild != CHILDID_SELF)
        return;
    Win* w = FindWin(hwnd);
    switch (ev) {
        case EVENT_SYSTEM_FOREGROUND:
            OnForeground(hwnd);
            break;
        case EVENT_OBJECT_DESTROY:
            if (w)
                RemoveWin(hwnd);
            g_ignore.erase(hwnd);
            break;
        case EVENT_OBJECT_SHOW:
        case EVENT_OBJECT_UNCLOAKED:
            if (!w)
                ConsiderWindow(hwnd, false);
            else {
                UpdateOverlay(w);
                OnPinnedChanged();
                if (w->pinned)
                    KeepOwnOnTop();
            }
            break;
        case EVENT_OBJECT_HIDE:
        case EVENT_OBJECT_CLOAKED:
            if (w) {
                UpdateOverlay(w);
                OnPinnedChanged();
            }
            break;
        case EVENT_OBJECT_LOCATIONCHANGE:
            if (w) {
                UpdateOverlay(w);
                CaptureGeometry(w);
                if (w->pinned)
                    KeepOwnOnTop();
            }
            break;
        case EVENT_SYSTEM_MOVESIZEEND:
            if (w) {
                if (w->rec < 0 && g_cfg.posMemory && w->processed)
                    EnsureRec(w);  // starts remembering again after a clear
                CaptureGeometry(w);
                UpdateOverlay(w);
                CollageOnMoveEnd(hwnd);  // swap tiles, or snap back
            }
            break;
        case EVENT_SYSTEM_MINIMIZESTART:
        case EVENT_SYSTEM_MINIMIZEEND:
            if (w) {
                UpdateOverlay(w);
                OnPinnedChanged();
                if (w->pinned)
                    KeepOwnOnTop();
            } else
                ConsiderWindow(hwnd, false);
            break;
        case EVENT_OBJECT_NAMECHANGE:
            if (w) {
                w->title = TitleOf(hwnd);
                if (w->exe.find(L"ApplicationFrameHost") != std::wstring::npos)
                    w->appName = w->title;
                CaptureGeometry(w);
                PillInvalidate();
            } else
                ConsiderWindow(hwnd, false);
            break;
    }
}
static HWINEVENTHOOK g_hooks[6];
static void InstallHooks() {
    const DWORD r[6][2] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_NAMECHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED}};
    for (int i = 0; i < 6; i++)
        g_hooks[i] = SetWinEventHook(r[i][0], r[i][1], nullptr, WinEventProc, 0,
                                     0, WINEVENT_OUTOFCONTEXT);
}
static BOOL CALLBACK EnumProc(HWND h, LPARAM lp) {
    if (IsWindowVisible(h))
        ConsiderWindow(h, lp != 0);
    return TRUE;
}

// Low-frequency safety net behind the event hooks (missed events, apps changing
// their own topmost state).
static void Reconcile() {
    DWORD now = GetTickCount();
    std::vector<HWND> dead;
    for (auto& p : g_wins)
        if (!IsWindow(p.first))
            dead.push_back(p.first);
    for (HWND h : dead)
        RemoveWin(h);
    EnumWindows(EnumProc,
                1);  // windows found this way are never repositioned (they
                     // already existed)
    bool re = false;
    for (HWND h : g_pinned)
        if (IsWindow(h) && !IsIconic(h) &&
            !(GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            re = true;
        }
    if (re)
        ApplyZOrder();
    UpdateAllOverlays();
    HWND fg = GetForegroundWindow();
    bool fs = false;
    if (fg && fg != g_pill.hwnd && !Blacklisted(ClsOf(fg)))
        fs = IsFullscreenWin(fg) &&
             MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST) ==
                 PillMonitor();  // only on the pill's own monitor
    if (fs != g_fsSuppress) {
        g_fsSuppress = fs;
        UpdatePillTarget();
    }
    if (g_cfg.thumbMode && g_cfg.thumbs == 1 && g_pill.expand > 0.9f) {
        for (auto& r : g_rows)
            if (Win* w = FindWin(r.h))
                if (now - w->snapTick > 4000)
                    CaptureSnap(w);
        PillInvalidate();
    }
    for (auto it = g_ignore.begin(); it != g_ignore.end();)
        it = (now - it->second > 60000) ? g_ignore.erase(it) : std::next(it);
    if (g_storeDirty && now - g_storeDirtyTick > 3000)
        SaveStore(false);  // debounced, atomic
}
static void ApplySettings() {
    g_sysLight = SystemAppsLight();
    RefreshSystemFlags();
    BOOL ca = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &ca, 0);
    g_reducedMotion = !ca;
    RegisterHotkeys();
    ApplyPillAccent();
    UpdatePillMonitor(true);
    EnumWindows(EnumProc, 1);
    if (g_cfg.restorePin) {
        std::vector<std::pair<int, HWND>> want;
        for (auto& p : g_wins)
            if (p.second->processed && p.second->rec >= 0 &&
                g_recs[p.second->rec].pinned && !p.second->pinned)
                want.push_back({g_recs[p.second->rec].order, p.first});
        std::sort(want.begin(), want.end());
        for (auto& q : want)
            PinWindow(q.second, true, true);
    }
    for (auto& p : g_wins)
        UpdateOverlay(p.second);
    ThumbDropAll();
    RefreshRows();
    UpdatePillTarget();
    PillApply();
    PillInvalidate();
    KickAnim();
}

static LRESULT CALLBACK CtlProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            if (w == T_RECONCILE)
                Reconcile();
            else if (w == T_ANIM) {
                if (!AnimTick())
                    KillTimer(h, T_ANIM);
            } else if (w == T_PENDING)
                ProcessPending();
            else if (w == T_ZCHECK) {
                UpdatePillMonitor(false);
                KeepOwnOnTop();
            }
            return 0;
        case WM_HOTKEY:
            if (w == HK_PILL) {
                g_pillToggled = !g_pillToggled;
                UpdatePillTarget();
            } else if (w == HK_PIN) {
                HWND fg = GetForegroundWindow(),
                     root = fg ? GetAncestor(fg, GA_ROOT) : nullptr;
                if (!root || Blacklisted(ClsOf(root)))
                    ToastAtCursor(L"No window to pin");
                else
                    PinWindow(root, !IsPinned(root), false);
            } else if (w == HK_NEXT)
                CycleStep(1);
            else if (w == HK_PREV)
                CycleStep(-1);
            else if (w == HK_COLL)
                ToggleCollage();
            else if (w == HK_PANEL)
                TogglePanel();
            else if (w == HK_COLLNEXT)
                CollageNextLayout(1);
            return 0;
        case WM_SETTINGCHANGE:
            g_sysLight = SystemAppsLight();
            {
                BOOL ca = TRUE;
                SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &ca, 0);
                g_reducedMotion = !ca;
            }
            RefreshSystemFlags();
            ApplyPillAccent();
            UpdateAllOverlays();
            PillInvalidate();
            return 0;
        case WM_DISPLAYCHANGE:
            g_noCaptureUntil =
                GetTickCount() + 6000;  // windows are being shuffled by
                                        // Windows: do not overwrite saved spots
            RefreshMonitors();
            g_pillMon = nullptr;
            UpdatePillMonitor(true);
            ThumbDropAll();
            GlassRenewAll();
            PillApply();
            KickAnim();
            return 0;
        case WM_POWERBROADCAST:
            if (w == PBT_APMPOWERSTATUSCHANGE)
                RefreshSystemFlags();
            if (w == PBT_APMSUSPEND || w == PBT_APMRESUMEAUTOMATIC ||
                w == PBT_APMRESUMESUSPEND) {
                g_noCaptureUntil = GetTickCount() + 6000;
                ThumbDropAll();
                RefreshMonitors();
                GlassRenewAll();
            }
            return TRUE;
        case WM_WS_RELOAD:
            LoadSettings(true);
            ApplySettings();
            return 0;
        case WM_WS_QUIT:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void Shutdown() {
    KillTimer(g_ctl, T_RECONCILE);
    KillTimer(g_ctl, T_ANIM);
    KillTimer(g_ctl, T_PENDING);
    KillTimer(g_ctl, T_ZCHECK);
    CollageAbort();  // tiled windows go back to where they were
    WheelHook(false);
    MenuHook(false);
    for (int i = 0; i < 6; i++)
        if (g_hooks[i])
            UnhookWinEvent(g_hooks[i]);
    for (int i = HK_PILL; i <= HK_COLLNEXT; i++)
        UnregisterHotKey(g_ctl, i);
    for (auto& p : g_wins)
        CaptureGeometry(p.second);
    SaveStore(
        true);  // pinned flags + order stay saved so a reload restores them
    ThumbDropAll();
    for (HWND h : g_pinned)
        if (IsWindow(h))
            SetWindowPos(
                h, HWND_NOTOPMOST, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    for (auto& p : g_wins) {
        if (p.second->ov)
            DestroyWindow(p.second->ov);
        delete p.second->icon;
        delete p.second->snap;
        delete p.second;
    }
    g_wins.clear();
    g_pinned.clear();
    g_rows.clear();
    GlassDestroy(g_pill.glass);
    GlassDestroy(g_menu.glass);
    GlassDestroy(g_toast.glass);
    if (g_pill.hwnd)
        DestroyWindow(g_pill.hwnd);
    if (g_toast.hwnd)
        DestroyWindow(g_toast.hwnd);
    if (g_menu.hwnd)
        DestroyWindow(g_menu.hwnd);
    DestroyWindow(g_ctl);
    g_pill.cv.Free();
    g_toast.cv.Free();
    g_menu.cv.Free();
    g_menu.hwnd = nullptr;
    GlassRelease();
    if (g_frameTimer) {
        CloseHandle(g_frameTimer);
        g_frameTimer = nullptr;
    }
    g_animOn = false;
    delete g_toast.icon;
    g_toast.icon = nullptr;
    g_pill.hwnd = g_toast.hwnd = g_ctl = nullptr;
    UnregisterClassW(L"WindowStackCtl", g_inst);
    UnregisterClassW(L"WindowStackPill", g_inst);
    UnregisterClassW(L"WindowStackToast", g_inst);
    UnregisterClassW(L"WindowStackMenu", g_inst);
    UnregisterClassW(L"WindowStackGlass", g_inst);
    UnregisterClassW(L"WindowStackThumb", g_inst);
    UnregisterClassW(L"WindowStackDiv", g_inst);
    UnregisterClassW(L"WindowStackPanel", g_inst);
    UnregisterClassW(L"WindowStackPin", g_inst);
    delete g_ffText;
    delete g_ffIcon;
    g_ffText = g_ffIcon = nullptr;
    gp::GdiplusShutdown(g_gdipToken);
}
static DWORD WINAPI UiThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    gp::GdiplusStartupInput in;
    gp::GdiplusStartup(&g_gdipToken, &in, nullptr);
    g_ffText = new gp::FontFamily(L"Segoe UI Variable Text");
    if (!g_ffText->IsAvailable()) {
        delete g_ffText;
        g_ffText = new gp::FontFamily(L"Segoe UI");
    }
    g_ffIcon = new gp::FontFamily(L"Segoe Fluent Icons");
    if (!g_ffIcon->IsAvailable()) {
        delete g_ffIcon;
        g_ffIcon = new gp::FontFamily(L"Segoe MDL2 Assets");
    }
    g_blurSupported = OsBuild() >= 17134;
    g_frameTimer = CreateWaitableTimerExW(nullptr, nullptr,
                                          CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                          TIMER_MODIFY_STATE | SYNCHRONIZE);
    g_inst = (HINSTANCE)&__ImageBase;
    struct {
        const wchar_t* n;
        WNDPROC p;
    } cls[9] = {
        {L"WindowStackCtl", CtlProc},     {L"WindowStackPill", PillProc},
        {L"WindowStackToast", ToastProc}, {L"WindowStackPin", OvProc},
        {L"WindowStackMenu", MenuProc},   {L"WindowStackGlass", GlassProc},
        {L"WindowStackThumb", ThumbProc}, {L"WindowStackDiv", DivProc},
        {L"WindowStackPanel", PanelProc}};
    bool classesOk = true;
    for (auto& c : cls) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof wc;
        wc.lpfnWndProc = c.p;
        wc.hInstance = g_inst;
        wc.lpszClassName = c.n;
        if (!RegisterClassExW(&wc)) {
            Wh_Log(L"RegisterClassExW(%s) failed: %lu", c.n,
                   GetLastError());
            classesOk = false;
            break;
        }
    }
    if (!classesOk) {
        // Never create windows from a class registered by an older image.
        for (auto& c : cls)
            UnregisterClassW(c.n, g_inst);
        if (g_frameTimer) {
            CloseHandle(g_frameTimer);
            g_frameTimer = nullptr;
        }
        delete g_ffText;
        delete g_ffIcon;
        g_ffText = g_ffIcon = nullptr;
        gp::GdiplusShutdown(g_gdipToken);
        g_inst = nullptr;
        return 0;
    }
    g_ctl = CreateWindowExW(WS_EX_TOOLWINDOW, L"WindowStackCtl", L"", WS_POPUP,
                            0, 0, 0, 0, nullptr, nullptr, g_inst, nullptr);
    const DWORD ex = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST |
                     WS_EX_LAYERED;  // content windows: per-pixel alpha
    g_pill.hwnd = CreateWindowExW(ex, L"WindowStackPill", L"", WS_POPUP, 0, 0,
                                  1, 1, nullptr, nullptr, g_inst, nullptr);
    g_toast.hwnd = CreateWindowExW(ex | WS_EX_TRANSPARENT, L"WindowStackToast",
                                   L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                   g_inst, nullptr);
    g_menu.hwnd = CreateWindowExW(ex, L"WindowStackMenu", L"", WS_POPUP, 0, 0,
                                  1, 1, nullptr, nullptr, g_inst, nullptr);
    g_panel.hwnd = CreateWindowExW(ex, L"WindowStackPanel", L"", WS_POPUP, 0, 0,
                                   1, 1, nullptr, nullptr, g_inst, nullptr);
    if (g_panel.hwnd)
        NoTransitions(g_panel.hwnd);
    if (g_menu.hwnd)
        NoTransitions(g_menu.hwnd);
    if (g_pill.hwnd)
        NoTransitions(g_pill.hwnd);
    if (g_toast.hwnd)
        NoTransitions(g_toast.hwnd);
    LoadStore();
    LoadSettings(false);
    RefreshMonitors();
    UpdateScale();
    InstallHooks();
    SetTimer(g_ctl, T_RECONCILE, 1000, nullptr);
    SetTimer(g_ctl, T_ZCHECK, 250, nullptr);
    ApplySettings();
    // Message loop that also wakes on the frame timer, so animation frames land
    // on the monitor's refresh interval, and on the stop event, so
    // WhTool_ModUninit can always join this thread.
    for (;;) {
        HANDLE hs[2] = {g_stopEvent, g_frameTimer};
        DWORD n = g_frameTimer ? 2 : 1;
        DWORD r = MsgWaitForMultipleObjectsEx(n, hs, INFINITE, QS_ALLINPUT,
                                              MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0 || r == WAIT_FAILED)
            break;
        if (n == 2 && r == WAIT_OBJECT_0 + 1 && g_animOn) {
            if (AnimTick())
                ArmFrame();
        }
        MSG msg;
        bool quit = false;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit)
            break;
    }
    Shutdown();
    return 0;
}

// ===================================================================
// Tool mod entry points
// ===================================================================
BOOL WhTool_ModInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent)
        return FALSE;
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}
void WhTool_ModSettingsChanged() {
    if (g_ctl)
        PostMessageW(g_ctl, WM_WS_RELOAD, 0, 0);
}
void WhTool_ModUninit() {
    if (g_thread) {
        if (g_stopEvent)
            SetEvent(g_stopEvent);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

// clang-format off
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
// clang-format on
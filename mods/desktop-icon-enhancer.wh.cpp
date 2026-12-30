// ==WindhawkMod==
// @id              desktop-icon-enhancer
// @name            Desktop Icon Enhancer: Grid, Halo, Card Effect, Badges & Gamepad
// @description     Desktop icons on a constant grid, drawn by the mod: rounded corners, a halo per icon, a card effect on hover, Dim Lights on inactivity, live drag push, a zoom clamp, discreet shortcut arrow and UAC shield badges, and gamepad control (XInput)
// @version         1.0.0
// @author          r4ndomico
// @github          https://github.com/r4ndomico
// @donateUrl       https://ko-fi.com/r4ndomico
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -O3 -lgdi32 -luser32 -lshell32 -lcomctl32 -luxtheme -lole32 -loleaut32 -luuid -lmsimg32 -lshlwapi -lwindowscodecs -ldwmapi -lgdiplus -lwinmm -lmfplat -lmfreadwrite -lmfuuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Icon Enhancer

1. **Constant grid**: the gap between two icons is `icon_gap` pixels, across and down, at every
   zoom level. `hide_labels` draws nothing outside the halo square (no name), so the grid is square;
   with the names shown, `reserve_label_space` keeps room for them under the icon.
2. **The mod draws the icon and the halo**: the icon is resampled to its cell with an area filter
   and masked with an antialiased rounded rectangle (`corner_radius`). The hover/selection halo is
   the same rounded box around every icon (`selection_padding`, `selection_opacity`), concentric
   with the icon corners, and it never reaches the halo of the next icon.
3. **Single-line labels without ellipsis** (`single_line_label`, `remove_ellipsis`).
4. **Dim Lights**: the icons fade after `dim_inactivity_seconds` without activity.
5. **Zoom clamp**: Ctrl + wheel never pushes icons off the screen. When a setting change makes the
   grid overflow the screen, the icons get smaller until they fit; the mod never makes them larger.
   Windows saves the icon size, so the smaller size stays after the mod is turned off.
6. **Layout memory**: the cell of each icon is saved in `layout.txt` in the storage folder of the mod
   and put back after the shell arranges the grid, after a zoom and after an Explorer restart.
   **Icon cache**: the drawn icons of the sizes used last are kept in the `icon_cache` folder of the
   storage folder (at most 6 sizes and 64 MB, the two newest always), so a zoom step does not wait
   for Windows to build them again. Turning the mod off leaves the folder; it can be deleted.
7. **Drag** (the desktop is in auto-arrange):
   - The dragged icon is drawn by its own window under the cursor, and lands in its cell when
     let go.
   - `drag_swap` (on by default, with `live_drag_push`): a drop on an icon swaps the two, and no
     other icon moves. Off: the drop inserts the icon between two others, as Windows does.
   - `block_drag_open_with`: during a drag that starts on the desktop, a shortcut or a program
     is never a drop target, so the shell never runs it with the dragged icon ("Open with...").
     Folders and the Recycle Bin still take drops.
   - `live_drag_push`: the white insertion line is hidden and the icons show where the drop goes,
     on an ease-out curve (`drag_slide_ms`). With `drag_swap`, the target slides to the place of the
     dragged icon; without it, the other icons slide aside, following the insertion point of the
     shell, so the drop puts the icon where the preview shows it.
8. Log: with `log_file` on, `debug.log` in the storage folder of the mod (kept under 1 MB, the
   previous part goes to `debug.old.log`).

### Badges (shortcut arrow and UAC shield)
On by default.
* Built-in theme **Principal**: a discreet arrow (dark by default, or light) and a
  quartered shield. A custom transparent PNG can replace either image; its empty
  border is trimmed when it is loaded.
* Both badges have the same size and margin, mirrored: size and margin are
  relative to the cell the shell draws the arrow in (48 px at 100% scaling). The
  shell pastes the elevation shield into the bottom-right quarter of program
  icons itself; the shield is rendered for that quarter from the desktop icon size.
* The system image list slots are replaced in place (originals backed up and
  restored when the mod unloads); `SHIL_JUMBO` and the stock shield functions are
  hooked. No F5: the association-change notification makes the shell fetch the
  item images again, so the icons keep their places.
* A change of a badge setting reloads the mod; the other settings apply live.

### Gamepad (XInput)
On by default (`Gamepad` group). The mod reads the controller itself; the
*Universal Gamepad Shortcuts* mod (a separate submission) adds the volume,
mute, live view and FPS overlay shortcuts. Everything works while the desktop or one of its icons has
the focus:
* D-pad or left stick: move the selection along the grid (the first press
  selects the icon nearest to the mouse cursor). Never wraps at the borders.
* Start: open the icon under the mouse cursor (after the mouse moved) or the
  selected one, with a press animation.
* Right stick: tilt the selected icon (card effect). LT / RT: spin it.
* Select + LB / RB: icons smaller / larger (never pushed off the screen).
* Guide + B: Win + D (show the desktop, or the windows again). The Guide
  button needs a driver that reports it (XInputGetStateEx).
* While L3, R3 or Guide is held the D-pad and the sticks do nothing here: those
  combos belong to Universal Gamepad Shortcuts.
* Secret sequence (off by default, `Secret sequence` setting): Up, Up, Down,
  Down, Left, Right, Left, Right, B, A plays a short chime and spins the first
  two rows of icons in a short wave (with fewer icons, back and forth). It also
  works on the keyboard, with the desktop focused: the arrow keys, then the B
  and A keys.
* Controller: automatic (the first connected) or slot 1 to 4. XInput sees Xbox
  controllers; a PlayStation controller works through Steam Input or DS4Windows.

### Compared with other desktop icon mods
* [Force Desktop Icon Spacing](https://windhawk.net/mods/force-desktop-icon-spacing) sets the grid
  spacing; here the gap stays the same at every zoom level and the halo is sized to it.
* [Desktop & Explorer Selection Style](https://windhawk.net/mods/desktop-icon-selection-style)
  restyles the theme highlight; here the mod draws the icon itself (resampled, rounded corners) and
  the halo follows the icon corners, with the card tilt, spin and press animations on top.
* [Hide Desktop Icon Text and Shortcut Arrows](https://windhawk.net/mods/hide-desktop-icon-text) and
  [Remove Shortcut Arrow Icons](https://windhawk.net/mods/remove-shortcut-arrows) hide the names or
  the arrow; here the arrow and the UAC shield are replaced by smaller badges (or your own PNG). The
  badges replace the system image list slots, so they show in File Explorer windows too.
* [Flashlight Desktop Icons](https://windhawk.net/mods/flashlight-desktop-icons),
  [Desktop Icons Transparency](https://windhawk.net/mods/desktop-icons-transparency) and
  [Desktop Icon Section Auto-Hide](https://windhawk.net/mods/desktop-icon-section-autohide) fade the
  icons; Dim Lights here is drawn by the mod, so HDR screens do not wash it out.
* [Desktop Icon Arrangement](https://windhawk.net/mods/desktop-icon-arrangement) keeps the icon
  positions; here the layout memory works with the constant grid and the live drag push preview.

---

*Feito com carinho no Brasil/RJ* 🇧🇷

If this mod helps you, consider [buying me a coffee on Ko-fi](https://ko-fi.com/r4ndomico) ☕
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- icon_gap: 12
  $name: Gap Between Icons (Pixels)
  $description: "Empty space between two icons, across and down, at every zoom level."
- hide_labels: true
  $name: Hide the Names
  $description: "Nothing is drawn outside the halo square of each icon: no name, no focus box. The grid is then square."
- hide_infotips: true
  $name: Hide the Hover Tooltip
  $description: "No tooltip with the name, the type and the path of an item when the cursor rests on an icon."
- ignore_fake_zoom: true
  $name: Ignore Zoom Without the Ctrl Key
  $description: "A Ctrl + wheel that another program posts to the desktop (the Ctrl key is not held) does not change the icon size. Wallpaper Engine posts them in bursts and shrinks the icons."
- reserve_label_space: true
  $name: Reserve Space for the Name
  $description: "Keeps one text line under each icon when the names are shown."
- single_line_label: true
  $name: Single-Line Text Labels
  $description: "Locks icon labels to 1 line, also on hover and selection."
- remove_ellipsis: true
  $name: Remove Ellipsis (...)
  $description: "Removes the trailing '...' of long names."
- corner_radius: 8
  $name: Icon Corner Radius (Pixels at 64 px)
  $description: "Antialiased rounded corners of the icon (0 = square), in pixels for a 64 px icon: it scales with the icon, so a small icon keeps the same shape and never turns into a circle. The halo uses the same curve, plus its padding."
- icon_padding: 0
  $name: Icon Padding (Pixels)
  $description: "Makes the icon smaller inside its cell."
- selection_padding: 4
  $name: Halo Padding (Pixels)
  $description: "Distance between the icon and the edge of the hover/selection halo. Limited to half of the gap, so two halos never touch."
- selection_opacity: 45
  $name: Halo Opacity (Percent)
  $description: "Opacity of the selection halo. Hover uses half of it. 0 = no halo."
- selection_glide_ms: 140
  $name: Selection Glide (Milliseconds)
  $description: "When the selection moves to a neighbor icon (keyboard or gamepad), the halo glides there with a quick motion blur. 0 = off, up to 400."
- halo_color_mode: system
  $name: Halo Color
  $description: "Color of the selection halo."
  $options:
  - system: The accent color of Windows
  - custom: The custom color below
  - icon: The main color of each icon
  - wallpaper: The main color of the Windows wallpaper
- halo_custom_color: "#3A8DFF"
  $name: Halo Custom Color
  $description: "#RRGGBB, used when Halo Color is the custom color."
- halo_hover_base: auto
  $name: Hover Halo Color
  $description: "Color of the halo under the cursor (an icon that is not selected)."
  $options:
  - auto: Black in the dark theme of Windows, white in the light theme
  - white: White
  - black: Black
  - same: The halo color
  - mix: Between the halo color and the theme color (black or white)
- halo_brightness: 40
  $name: Halo Brightness (Percent)
  $description: "Makes the halo, hover and selection rectangle colors brighter and more vivid (0 = the color as it is)."
- marquee_colors: true
  $name: Selection Rectangle in the Halo Color
  $description: "The rectangle drawn while selecting with the mouse uses the halo color (inside and border)."
- selection_rectangle: false
  $name: Selection Rectangle
  $description: "Dragging the mouse on empty desktop space draws a rectangle that selects the icons inside it. Off: a click on empty space only clears the selection, and Ctrl or Shift + click select several icons."
- fast_marquee: true
  $name: Fast Selection Rectangle
  $description: "The mod draws the selection rectangle itself, so only the icons that enter or leave the selection are painted again. The rectangle of Windows paints its whole area again on every mouse move, which is slow with many or large icons."
- color_key_mode: always
  $name: Transparent Color
  $description: "One color of the icons turns transparent, with a tolerance and a soft edge."
  $options:
  - off: Off
  - always: Always
  - dim: Only while Dim Lights is on
- color_key_color: "#000000"
  $name: Transparent Color Value
  $description: "#RRGGBB of the color that turns transparent."
- color_key_tolerance: 1
  $name: Transparent Color Tolerance (Percent)
  $description: "How far from the color a pixel is fully transparent (0 = only the exact color)."
- color_key_softness: 70
  $name: Transparent Color Soft Edge (Percent)
  $description: "Beyond the tolerance, pixels fade back to opaque over this distance (0 = hard edge)."
- color_key_strength: 22
  $name: Transparent Color Strength (Percent)
  $description: "How transparent the color becomes (100 = invisible, 50 = half)."
- color_key_focus_reveal: 80
  $name: Transparent Color Fades on Focus (Percent)
  $description: "Under the cursor or selected, the transparent color fades out by this much (with the ambient darkness transition). 0 = it stays."
- tint_mode: off
  $name: Icon Tint
  $description: "A light color over all icons."
  $options:
  - off: Off
  - custom: The tint color below
  - wallpaper: A second color of the Windows wallpaper (not the one of the halo)
- tint_color: "#FFB070"
  $name: Icon Tint Color
  $description: "#RRGGBB, used when Icon Tint is the tint color."
- tint_strength: 15
  $name: Icon Tint Strength (Percent)
  $description: "How much of the tint color the icons take (the brightness of each pixel is kept)."
- fix_small_icon_bug: true
  $name: Fill the Cell with Small Icons
  $description: "An icon whose art is a small square inside a larger transparent image is cropped to the art, so it fills the cell."
- enable_dim_lights: false
  $name: Enable Dim Lights on Inactivity
  $description: "Fades the desktop icons when there is no activity; any activity brings them back."
- dim_inactivity_seconds: 10
  $name: Dim Inactivity Delay (Seconds)
  $description: "Seconds without activity before the icons fade (3 to 300)."
- dim_opacity: 60
  $name: Dim Darkness Percentage
  $description: "How much the icons fade (5 to 95)."
- focus_dim: 30
  $name: Ambient Darkness of the Other Icons (Percent)
  $description: "Every icon that is not under the cursor and not selected is drawn darker, for a calmer desktop. 0 = off."
- focus_fade_ms: 220
  $name: Ambient Darkness Transition (Milliseconds)
  $description: "How long an icon takes to light up or go dark (0 = at once, up to 1000)."
- tazo_enable: true
  $name: Card Effect on Hover
  $description: "The icon under the cursor reacts to it like a trading card: it tilts toward the cursor and a light follows it."
- tazo_tilt: 10
  $name: Card Effect Tilt (Degrees)
  $description: "How far the icon tilts in perspective: the side under the cursor goes back (0 = no tilt, up to 15)."
- tazo_shine: 35
  $name: Card Effect Light (Percent)
  $description: "Strength of the light on the raised side of the tilted icon, and of the shadow on the side that goes back (0 = none)."
- tazo_spin: true
  $name: Card Effect Spin (Alt + Mouse)
  $description: "Holding Alt and moving the mouse sideways over an icon spins it around like a card, in the direction of the movement (each icon width more over it, one more turn). The icons it passed finish their turn, up to 6 at a time. The back is the same picture, mirrored and darker."
- tazo_spin_ms: 700
  $name: Card Effect Spin Duration (Milliseconds)
  $description: "How long one turn takes (200 to 2000)."
- tazo_spin_blur: 60
  $name: Spin motion blur
  $description: Horizontal blur of a spinning icon, by its speed (0 = off, 100 = strong).
- anim_fps: 45
  $name: Animation frame rate
  $description: Repaints per second of every animation (hover tilt, spin, focus fade). Lower is lighter on the CPU. 10 to 60.
- debug_perf: false
  $name: Performance log
  $description: Measure the paint work of the desktop and write it to the log every 2 s while it is heavy. For troubleshooting only; off costs nothing.
- log_file: false
  $name: Log file
  $description: Also write the log to debug.log in the storage folder of the mod (kept under 1 MB). For troubleshooting.
- tazo_light: pearl
  $name: Card Effect Light Color
  $description: "Color of the light."
  $options:
  - pearl: Pearl (a soft rainbow that shifts with the angle)
  - white: White
  - icon: The main color of the icon
- dim_style: darken
  $name: Dim Style
  $description: "How the icons fade. The mod draws both (no transparent window), so HDR screens do not wash them out."
  $options:
  - darken: Darker (toward black)
  - fade: More transparent (toward the wallpaper)
- clamp_zoom: true
  $name: Clamp Maximum Zoom
  $description: "Ctrl + wheel never makes the icons so large that some leave the screen."
- manual_max_icon_size: 0
  $name: Manual Max Icon Size (Pixels)
  $description: "0 = computed from the screen; another value is a fixed maximum."
- zoom_transition: true
  $name: Smooth Zoom
  $description: "Ctrl + wheel: the icons glide to their new size and place while Windows builds the icons of the new size, instead of the desktop freezing half drawn."
- zoom_gpu: false
  $name: Smooth Zoom on the Graphics Card (Experimental)
  $description: "The glide of Smooth Zoom is played by the graphics card (DirectComposition), so it stays smooth while Windows is busy building the new icons. Off: drawn by the processor."
- min_icon_size: 57
  $name: Minimum Icon Size (Pixels)
  $description: "Ctrl + wheel never makes the icons smaller than this (0 = no minimum). Only when the icons would not fit on the screen does the mod go below it."
- live_drag_push: true
  $name: Live Drag Push
  $description: "Hides the white insertion line and shows the other icons moving aside while dragging."
- drag_swap: true
  $name: Drag Swaps Icons
  $description: "Dropping an icon on another one swaps the two: only the icon under the cursor moves, to the place the dragged icon came from. Off: the icons in between move one place along, as Windows does in auto-arrange."
- drag_swap_delay_ms: 500
  $name: Swap Preview Delay (Milliseconds)
  $description: "With Drag Swaps Icons, the icon under the cursor slides to the place of the dragged icon only once the cursor has stayed on it this long: passing over icons moves none of them. A drop swaps at once either way. 0 = no delay."
- drag_slide_ms: 180
  $name: Drag Slide Duration (Milliseconds)
  $description: "How long the icons take to slide aside while dragging (0 = no animation, up to 600)."
- block_drag_open_with: true
  $name: Block "Open With" While Dragging
  $description: "A shortcut dropped on another shortcut is moved, never opened with it."
- badges:
  - size: 32
    $name: "Size (%)"
    $description: "Size of the visible image, relative to the cell the shell draws the shortcut arrow in (48 px at 100% display scaling). 5 to 100"
  - padding: 8
    $name: "Margin from the corner (%)"
    $description: "Relative to the same cell. 0 to 50"
  - opacity: 100
    $name: "Opacity (%)"
    $description: "5 to 100"
  - brightness: 100
    $name: "Brightness (%)"
    $description: "100 = the image's own colors; lower values darken it (0 = black)"
  $name: "Badges: both"
- shortcut:
  - enabled: true
    $name: "Replace the shortcut arrow"
  - style: dark
    $name: "Style"
    $description: "Dark: a discreet dark gray arrow (80% opacity, 35% brightness). Light: the opacity and brightness of both badges"
    $options:
      - dark: "Dark"
      - light: "Light"
  - image: ""
    $name: "Image"
    $description: "Empty = built-in theme (Principal). Or the full path of a transparent PNG; its empty border is trimmed"
  - position: bottom_left
    $name: "Position"
    $options:
      - bottom_left: "Bottom-left"
      - bottom_right: "Bottom-right"
      - top_left: "Top-left"
      - top_right: "Top-right"
      - top_center: "Top-center"
      - bottom_center: "Bottom-center"
  - rotation: 0
    $name: "Rotation (degrees)"
  $name: "Badges: shortcut arrow"
- shield:
  - enabled: true
    $name: "Replace the UAC shield"
  - image: ""
    $name: "Image"
    $description: "Empty = built-in theme (Principal). Or the full path of a transparent PNG; its empty border is trimmed"
  - position: bottom_right
    $name: "Position"
    $description: "On program icons the shell keeps the shield in the bottom-right quarter: the position moves it inside that quarter"
    $options:
      - bottom_left: "Bottom-left"
      - bottom_right: "Bottom-right"
      - top_left: "Top-left"
      - top_right: "Top-right"
      - top_center: "Top-center"
      - bottom_center: "Bottom-center"
  - rotation: 0
    $name: "Rotation (degrees)"
  - same_size: true
    $name: "Same size and margin as the shortcut arrow"
  - size: 32
    $name: "Own size (%)"
    $description: "Used only when the option above is off"
  - padding: 8
    $name: "Own margin (%)"
    $description: "Used only when the option above is off"
  $name: "Badges: UAC shield"
- badges_advanced:
  - check_interval_minutes: 120
    $name: "Self-healing interval (minutes)"
    $description: "Checks and reapplies the overlays periodically. 0 = off"
  - reapply_on_refresh: true
    $name: "Reapply on shell image changes"
    $description: "Reapply (debounced, 400 ms) after a file association change or a global system image list update"
  - debug_log: false
    $name: "Debug log file"
    $description: "Writes diagnostic lines to badges.log in the storage folder of the mod"
  $name: "Badges: advanced"
- gamepad:
  - enabled: true
    $name: "Gamepad on the desktop"
    $description: "D-pad or left stick move the selection, Start opens the icon, the right stick tilts it, LT / RT spin it, Select + LB / RB change the icon size, Guide + B shows the desktop (Win + D). Works while the desktop has the focus"
  - controller: auto
    $name: "Controller"
    $description: "XInput controllers (Xbox; PlayStation through Steam Input or DS4Windows)"
    $options:
      - auto: "Automatic (first connected)"
      - slot1: "Controller 1"
      - slot2: "Controller 2"
      - slot3: "Controller 3"
      - slot4: "Controller 4"
  - poll_interval_ms: 40
    $name: "Poll interval (ms)"
    $description: "How often the controller is read. 10 to 500"
  - repeat_ms: 150
    $name: "D-pad repeat (ms)"
    $description: "Held D-pad or stick: one step every this many milliseconds. 40 to 2000"
  - stick_tilt: true
    $name: "Right stick tilts the selected icon"
    $description: "Needs the card effect on"
  - toast: true
    $name: "Show toast messages"
    $description: "A small message for the icon size and for Guide + B"
  - easter_egg: false
    $name: "Secret sequence"
    $description: "Up, Up, Down, Down, Left, Right, Left, Right, B, A plays a short chime and spins the first two rows of icons in a short wave. On the keyboard too, with the desktop focused: the arrow keys, then B and A"
  $name: "Gamepad"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commoncontrols.h>
#include <shellapi.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <shlobj.h>
#include <exdisp.h>
#include <windhawk_utils.h>
#include <atomic>
#include <cmath>
#include <string>
#include <dwmapi.h>
#include <unordered_map>
#include <vector>
#include <fstream>
#include <mutex>
#include <algorithm>
#include <shlwapi.h>
#include <wincodec.h>
#include <gdiplus.h>
#include <cstdarg>
#include <cstddef>
#include <cstring>
#include <cstdint>
#include <mmsystem.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <d3d11.h>
#include <dcomp.h>

#define TIMER_INACTIVITY_POLL 2001
#define TIMER_DIM_FADE        2003
#define TIMER_INIT_DEFER      2006
#define TIMER_DRAG_VISUAL     2005
#define TIMER_LAYOUT_WATCH    2007
#define TIMER_LAYOUT_SAVE     2008
#define TIMER_LAYOUT_RESTORE  2009
#define TIMER_DRAG_ANIM       2010
#define TIMER_SWAP_STEP       2011
#define TIMER_SWAP_ARM        2012

struct Settings {
    int  icon_gap;
    bool hide_labels;
    bool hide_infotips;
    bool ignore_fake_zoom;
    bool reserve_label_space;
    bool single_line_label;
    bool remove_ellipsis;
    int  corner_radius;
    int  icon_padding;
    int  selection_padding;
    int  selection_opacity;
    int  selection_glide_ms;
    int  halo_color_mode;       // 0 system, 1 custom, 2 icon, 3 wallpaper
    COLORREF halo_custom_color;
    int  halo_hover_base;       // 0 auto, 1 white, 2 black, 3 same, 4 mix
    bool marquee_colors;
    bool selection_rectangle;
    bool fast_marquee;
    int  color_key_mode;        // 0 off, 1 always, 2 dim
    COLORREF color_key_color;
    int  color_key_tolerance;
    int  color_key_softness;
    int  color_key_strength;
    int  color_key_focus_reveal;
    int  tint_mode;             // 0 off, 1 custom, 2 wallpaper
    COLORREF tint_color;
    int  tint_strength;
    int  halo_brightness;
    int  dim_style;             // 0 darken, 1 fade
    int  focus_dim;
    int  focus_fade_ms;
    bool tazo_enable;
    int  tazo_shine;
    int  tazo_tilt;
    int  tazo_light;            // 0 pearl, 1 white, 2 icon
    bool tazo_spin;
    int  tazo_spin_ms;
    int  tazo_spin_blur;
    int  anim_fps;
    bool debug_perf;
    bool fix_small_icon_bug;
    bool enable_dim_lights;
    int  dim_inactivity_seconds;
    int  dim_opacity;
    bool clamp_zoom;
    int  manual_max_icon_size;
    int  min_icon_size;
    bool zoom_transition;
    bool zoom_gpu;
    bool live_drag_push;
    bool drag_swap;
    int drag_swap_delay_ms;
    int  drag_slide_ms;
    bool block_drag_open_with;
} g_settings;

// Window tracking
static HWND g_hwndShellView = NULL;
static HWND g_hwndListView  = NULL;

// Live Drag Push state (visual-grid-sorted, event-driven, 0% idle CPU)
static int  g_dragItemIdx = -1;
static int  g_dragVisSlot = -1;
static int  g_lastDragTargetVisSlot = -1;
// Swap mode: the target shows the swap (it slides, the shadow goes to it) only
// once the cursor has stayed on it for drag_swap_delay_ms.
static bool g_swapPreviewArmed = false;
// The insertion point of the shell in this drag (LVM_SETINSERTMARK): the
// preview follows it; without it the nearest slot under the cursor is used.
static bool g_sawInsertMark = false;
static int g_dragCellCx = 0, g_dragCellCy = 0;     // grid cell at the start of the drag
// Fast icon lookup (see GetRenderedIcon).
struct FastIconEntry { IImageList* pil; int index; int side; unsigned long long key; double validatedMs; };
static std::vector<FastIconEntry> g_fastIcons;

static std::vector<POINT> g_dragOrigPos;     // indexed by item index
static std::vector<int>   g_visualOrder;     // visual slot -> item index
static std::atomic<bool> g_isDimmed{false};
static std::atomic<bool> g_isDragging{false};
static POINT g_dimmedMousePos = {0, 0};
static POINT g_lastDesktopMousePos = {0, 0};
static DWORD g_lastDesktopActivityTick = 0;
static int   g_currentAlpha = 255;
static int   g_targetAlpha  = 255;
static thread_local bool t_isDrawingDesktopListView = false;
static thread_local int  t_desktopListViewDepth = 0;
// The image rectangle of the item that the ListView is painting (client
// coordinates of the ListView = logical coordinates of its paint DC).
static thread_local RECT t_currentItemIconRect = {};
static thread_local bool t_hasCurrentItemIconRect = false;
static thread_local int  t_currentItemIndex = -1;
static thread_local bool t_currentItemFocused = false;   // under the cursor or selected
static thread_local bool t_currentItemHot = false;       // under the cursor
// The shell draws an item from its own image list (not LVSIL_NORMAL): the
// first Draw of the item paint is the icon, the next one the shortcut arrow.
static thread_local bool t_itemImageSeen = false;     // ListView index of the item that is painted
static thread_local int  t_savedItemDC = 0;          // SaveDC of the halo clip (hide_labels)
// Diagnosis of the paint of one item: which draw calls came, why the mod did
// not draw the image (logged once per item and render generation).
static thread_local unsigned t_diagCalls = 0;
static thread_local int      t_diagReason = 0;
static thread_local bool     t_inModBlit = false;
static thread_local POINT t_savedViewportOrg = {};
static thread_local bool t_hasSavedViewportOrg = false;
static bool g_inModInit = false;

// Settings changes come from another thread: the paint thread drops its icon
// cache when this number changes.
static std::atomic<int> g_renderGeneration{0};

struct DesktopDepthScope {
    DesktopDepthScope() { t_desktopListViewDepth++; }
    ~DesktopDepthScope() { t_desktopListViewDepth--; }
};

// Dedicated Thread-Safe Disk Logging (kept under 1 MB)
static std::mutex g_logMutex;
static wchar_t g_logPath[MAX_PATH] = L"";
static wchar_t g_logOldPath[MAX_PATH] = L"";
static std::atomic<bool> g_logToFile{false};
// The log files go to the storage folder of the mod, which Windhawk removes
// with the mod.
static wchar_t g_badgesLogPath[MAX_PATH] = L"";
static void InitLogPath() {
    wchar_t dir[MAX_PATH] = L"";
    size_t n = Wh_GetModStoragePath(dir, ARRAYSIZE(dir));
    if (n == 0 || n + 20 >= ARRAYSIZE(dir)) return;
    CreateDirectoryW(dir, NULL);
    swprintf_s(g_logPath, L"%s\\debug.log", dir);
    swprintf_s(g_logOldPath, L"%s\\debug.old.log", dir);
    swprintf_s(g_badgesLogPath, L"%s\\badges.log", dir);
}
static const LONGLONG kLogMaxBytes = 1024 * 1024;

static void FileLog(const wchar_t* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    WCHAR buf[1024] = {};
    _vsnwprintf_s(buf, _countof(buf), _TRUNCATE, fmt, args);
    va_end(args);

    Wh_Log(L"%s", buf);
    if (!g_logToFile.load() || !g_logPath[0]) return;

    SYSTEMTIME st = {};
    GetLocalTime(&st);

    std::lock_guard<std::mutex> lock(g_logMutex);
    WIN32_FILE_ATTRIBUTE_DATA fad = {};
    if (GetFileAttributesExW(g_logPath, GetFileExInfoStandard, &fad)) {
        LONGLONG size = ((LONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
        if (size > kLogMaxBytes) {
            MoveFileExW(g_logPath, g_logOldPath, MOVEFILE_REPLACE_EXISTING);
        }
    }
    std::wofstream f(g_logPath, std::ios::app);
    if (f.is_open()) {
        WCHAR timeStr[64] = {};
        swprintf_s(timeStr, L"[%02d:%02d:%02d.%03d] [TID:%u] ",
                   st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, GetCurrentThreadId());
        f << timeStr << buf << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Forward declarations & Prototypes
// ---------------------------------------------------------------------------
LRESULT CALLBACK DesktopListViewSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
LRESULT CALLBACK DesktopShellViewSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
BOOL    CALLBACK EnumDesktopWindowsProc(HWND, LPARAM);
static void ClearIconCache();
static void DispCacheClear();
static void StartZoomSettle(HWND hwndLV);
static bool ItemPaintRect(HWND hwnd, int idx, int extra, RECT* out);
// Paints one item square at once. Two squares invalidated in the same frame
// (a spinning icon and the icon under the cursor) would be painted as one
// rectangle around both, so every icon between them would be drawn again.
static void PaintItemNow(HWND hwnd, int idx, int extra);
static int FrameMs();
static void RequestFrame();
static void FrameTick(HWND hwnd);
static bool g_tiltPending = false;   // the hover tilt is still easing
static void StopSlide();
static void SlideStep();
static void StartLift(HWND lv, int idx);
static void StopLift();
static void LiftTick();
static bool g_liftShown = false;            // the dragged icon is drawn by its own window
static int  g_liftIdx = -1;
static bool g_liftFly = false;              // the lifted icon flies to its slot after the drop
static bool g_liftParked = false;           // landed for a swap: it stays on its cell until the swap is painted
static RECT g_flyDestBounds = {};           // bounds of the slot it lands in (that item is not drawn meanwhile)
static bool g_dropToShell = false;          // the drop went to a folder or the Recycle Bin
static bool LandLift(int slot);

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t Real_CreateWindowExW = nullptr;

using DrawThemeTextEx_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCWSTR, int, DWORD, LPRECT, const DTTOPTS*);
DrawThemeTextEx_t Real_DrawThemeTextEx = nullptr;

using DrawThemeText_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCWSTR, int, DWORD, DWORD, LPCRECT);
DrawThemeText_t Real_DrawThemeText = nullptr;

using DrawThemeBackground_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, LPCRECT);
DrawThemeBackground_t Real_DrawThemeBackground = nullptr;

using DrawTextExW_t = int(WINAPI*)(HDC, LPWSTR, int, LPRECT, UINT, LPDRAWTEXTPARAMS);
DrawTextExW_t Real_DrawTextExW = nullptr;

using DrawTextW_t = int(WINAPI*)(HDC, LPCWSTR, int, LPRECT, UINT);
DrawTextW_t Real_DrawTextW = nullptr;



using DoDragDrop_t = HRESULT(WINAPI*)(IDataObject*, IDropSource*, DWORD, DWORD*);
DoDragDrop_t Real_DoDragDrop = nullptr;



// ---------------------------------------------------------------------------
// Settings Loader
// ---------------------------------------------------------------------------
static int ClampInt(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

static std::wstring ReadStringSetting(const wchar_t* name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring out = v ? v : L"";
    if (v) Wh_FreeStringSetting(v);
    return out;
}
static int ReadChoice(const wchar_t* name, std::initializer_list<const wchar_t*> options) {
    std::wstring v = ReadStringSetting(name);
    int i = 0;
    for (const wchar_t* o : options) {
        if (_wcsicmp(v.c_str(), o) == 0) return i;
        i++;
    }
    return 0;
}
static COLORREF ParseHexColor(const std::wstring& text, COLORREF fallback) {
    std::wstring t = text;
    while (!t.empty() && (t[0] == L'#' || t[0] == L' ')) t.erase(0, 1);
    if (t.size() < 6) return fallback;
    wchar_t* end = nullptr;
    unsigned long v = wcstoul(t.substr(0, 6).c_str(), &end, 16);
    if (!end || *end) return fallback;
    return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
}

static void LoadSettings() {
    g_settings.icon_gap               = ClampInt(Wh_GetIntSetting(L"icon_gap"), 0, 200);
    g_settings.hide_labels            = Wh_GetIntSetting(L"hide_labels") != 0;
    g_settings.hide_infotips          = Wh_GetIntSetting(L"hide_infotips") != 0;
    g_settings.ignore_fake_zoom       = Wh_GetIntSetting(L"ignore_fake_zoom") != 0;
    g_settings.reserve_label_space    = Wh_GetIntSetting(L"reserve_label_space") != 0;
    g_settings.single_line_label      = Wh_GetIntSetting(L"single_line_label") != 0;
    g_settings.remove_ellipsis        = Wh_GetIntSetting(L"remove_ellipsis") != 0;
    g_settings.corner_radius          = ClampInt(Wh_GetIntSetting(L"corner_radius"), 0, 256);
    g_settings.icon_padding           = ClampInt(Wh_GetIntSetting(L"icon_padding"), 0, 48);
    g_settings.selection_padding      = ClampInt(Wh_GetIntSetting(L"selection_padding"), 0, 32);
    g_settings.selection_opacity      = ClampInt(Wh_GetIntSetting(L"selection_opacity"), 0, 100);
    g_settings.selection_glide_ms     = ClampInt(Wh_GetIntSetting(L"selection_glide_ms"), 0, 400);
    g_settings.halo_color_mode        = ReadChoice(L"halo_color_mode", { L"system", L"custom", L"icon", L"wallpaper" });
    g_settings.halo_custom_color      = ParseHexColor(ReadStringSetting(L"halo_custom_color"), RGB(0x3A, 0x8D, 0xFF));
    g_settings.halo_hover_base        = ReadChoice(L"halo_hover_base", { L"auto", L"white", L"black", L"same", L"mix" });
    g_settings.marquee_colors         = Wh_GetIntSetting(L"marquee_colors") != 0;
    g_settings.selection_rectangle    = Wh_GetIntSetting(L"selection_rectangle") != 0;
    g_settings.fast_marquee           = Wh_GetIntSetting(L"fast_marquee") != 0;
    g_settings.color_key_mode         = ReadChoice(L"color_key_mode", { L"off", L"always", L"dim" });
    g_settings.color_key_color        = ParseHexColor(ReadStringSetting(L"color_key_color"), RGB(0, 0, 0));
    g_settings.color_key_tolerance    = ClampInt(Wh_GetIntSetting(L"color_key_tolerance"), 0, 100);
    g_settings.color_key_softness     = ClampInt(Wh_GetIntSetting(L"color_key_softness"), 0, 100);
    g_settings.color_key_strength     = ClampInt(Wh_GetIntSetting(L"color_key_strength"), 0, 100);
    g_settings.color_key_focus_reveal = ClampInt(Wh_GetIntSetting(L"color_key_focus_reveal"), 0, 100);
    g_settings.tint_mode              = ReadChoice(L"tint_mode", { L"off", L"custom", L"wallpaper" });
    g_settings.tint_color             = ParseHexColor(ReadStringSetting(L"tint_color"), RGB(0xFF, 0xB0, 0x70));
    g_settings.tint_strength          = ClampInt(Wh_GetIntSetting(L"tint_strength"), 0, 100);
    g_settings.halo_brightness        = ClampInt(Wh_GetIntSetting(L"halo_brightness"), 0, 100);
    g_settings.dim_style              = ReadChoice(L"dim_style", { L"darken", L"fade" });
    g_settings.focus_dim              = ClampInt(Wh_GetIntSetting(L"focus_dim"), 0, 95);
    g_settings.focus_fade_ms          = ClampInt(Wh_GetIntSetting(L"focus_fade_ms"), 0, 1000);
    g_settings.tazo_enable            = Wh_GetIntSetting(L"tazo_enable") != 0;
    g_settings.tazo_shine             = ClampInt(Wh_GetIntSetting(L"tazo_shine"), 0, 100);
    g_settings.tazo_tilt              = ClampInt(Wh_GetIntSetting(L"tazo_tilt"), 0, 15);
    g_settings.tazo_light             = ReadChoice(L"tazo_light", { L"pearl", L"white", L"icon" });
    g_settings.tazo_spin              = Wh_GetIntSetting(L"tazo_spin") != 0;
    g_settings.tazo_spin_ms           = ClampInt(Wh_GetIntSetting(L"tazo_spin_ms"), 200, 2000);
    g_settings.tazo_spin_blur         = ClampInt(Wh_GetIntSetting(L"tazo_spin_blur"), 0, 100);
    g_settings.anim_fps               = ClampInt(Wh_GetIntSetting(L"anim_fps"), 10, 60);
    g_settings.debug_perf             = Wh_GetIntSetting(L"debug_perf") != 0;
    g_logToFile = Wh_GetIntSetting(L"log_file") != 0;
    g_settings.fix_small_icon_bug     = Wh_GetIntSetting(L"fix_small_icon_bug") != 0;
    g_settings.enable_dim_lights      = Wh_GetIntSetting(L"enable_dim_lights") != 0;
    g_settings.dim_inactivity_seconds = ClampInt(Wh_GetIntSetting(L"dim_inactivity_seconds"), 3, 300);
    g_settings.dim_opacity            = ClampInt(Wh_GetIntSetting(L"dim_opacity"), 5, 95);
    g_settings.clamp_zoom             = Wh_GetIntSetting(L"clamp_zoom") != 0;
    g_settings.manual_max_icon_size   = ClampInt(Wh_GetIntSetting(L"manual_max_icon_size"), 0, 512);
    g_settings.min_icon_size          = ClampInt(Wh_GetIntSetting(L"min_icon_size"), 0, 256);
    g_settings.zoom_transition        = Wh_GetIntSetting(L"zoom_transition") != 0;
    g_settings.zoom_gpu               = Wh_GetIntSetting(L"zoom_gpu") != 0;
    g_settings.live_drag_push         = Wh_GetIntSetting(L"live_drag_push") != 0;
    g_settings.drag_swap              = Wh_GetIntSetting(L"drag_swap") != 0;
    g_settings.drag_swap_delay_ms     = ClampInt(Wh_GetIntSetting(L"drag_swap_delay_ms"), 0, 3000);
    g_settings.drag_slide_ms          = ClampInt(Wh_GetIntSetting(L"drag_slide_ms"), 0, 600);
    g_settings.block_drag_open_with   = Wh_GetIntSetting(L"block_drag_open_with") != 0;
    g_renderGeneration++;

    FileLog(L"[DesktopEnhancer] Settings loaded: gap=%d, hideNames=%d, labelSpace=%d, singleLine=%d, noDots=%d, radius=%d, iconPad=%d, haloPad=%d, haloOpacity=%d, fillSmall=%d, dim=%d (%ds, %d%%), clampZoom=%d, maxIcon=%d, dragPush=%d, blockOpenWith=%d",
            g_settings.icon_gap, g_settings.hide_labels, g_settings.reserve_label_space, g_settings.single_line_label,
            g_settings.remove_ellipsis, g_settings.corner_radius, g_settings.icon_padding,
            g_settings.selection_padding, g_settings.selection_opacity, g_settings.fix_small_icon_bug,
            g_settings.enable_dim_lights, g_settings.dim_inactivity_seconds, g_settings.dim_opacity,
            g_settings.clamp_zoom, g_settings.manual_max_icon_size, g_settings.live_drag_push,
            g_settings.block_drag_open_with);
    FileLog(L"[DesktopEnhancer] Minimum icon size %d", g_settings.min_icon_size);
    FileLog(L"[DesktopEnhancer] Colors: halo=%d custom=%06X hover=%d bright=%d key=%d color=%06X tol=%d soft=%d strength=%d tint=%d %06X %d%% dimStyle=%d",
            g_settings.halo_color_mode, (unsigned)g_settings.halo_custom_color, g_settings.halo_hover_base,
            g_settings.halo_brightness, g_settings.color_key_mode, (unsigned)g_settings.color_key_color,
            g_settings.color_key_tolerance, g_settings.color_key_softness, g_settings.color_key_strength,
            g_settings.tint_mode, (unsigned)g_settings.tint_color, g_settings.tint_strength, g_settings.dim_style);
}

// ---------------------------------------------------------------------------
// Helpers: Window Identification
// ---------------------------------------------------------------------------
static bool IsDesktopFolderView(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) return false;
    WCHAR buf[64] = {};
    if (!GetClassNameW(hWnd, buf, ARRAYSIZE(buf)) || _wcsicmp(buf, L"SysListView32") != 0) return false;
    HWND defView = GetAncestor(hWnd, GA_PARENT);
    if (!defView) return false;
    if (!GetClassNameW(defView, buf, ARRAYSIZE(buf)) || _wcsicmp(buf, L"SHELLDLL_DefView") != 0) return false;
    HWND top = GetAncestor(defView, GA_PARENT);
    if (!top) return false;
    if (!GetClassNameW(top, buf, ARRAYSIZE(buf))) return false;
    if (_wcsicmp(buf, L"Progman") != 0 && _wcsicmp(buf, L"WorkerW") != 0 && top != GetShellWindow()) return false;
    return true;
}

// ---------------------------------------------------------------------------
// Helpers: Layout, Spacing, and Zoom Math
// ---------------------------------------------------------------------------
static int GetCurrentDesktopIconSize(HWND hwndLV) {
    if (!hwndLV || !IsWindow(hwndLV)) return 72;

    // 1. Try to get the actual icon bounding box of item 0
    RECT rcIcon = {};
    rcIcon.left = LVIR_ICON;
    if (SendMessageW(hwndLV, LVM_GETITEMRECT, 0, (LPARAM)&rcIcon)) {
        int h = rcIcon.bottom - rcIcon.top;
        if (h >= 16 && h <= 256) return h;
    }

    // 2. Try ImageList if available
    HIMAGELIST himl = (HIMAGELIST)SendMessageW(hwndLV, LVM_GETIMAGELIST, LVSIL_NORMAL, 0);
    if (himl) {
        int cx = 0, cy = 0;
        if (ImageList_GetIconSize(himl, &cx, &cy) && cy >= 16 && cy <= 256) {
            return cy;
        }
    }

    // 3. Fallback from spacing
    LRESULT spacing = SendMessageW(hwndLV, LVM_GETITEMSPACING, FALSE, 0);
    int cy = HIWORD(spacing);
    if (cy > 30) return cy - 30;

    return 72;
}

// ---------------------------------------------------------------------------
// Layout memory: the arrangement of the user survives a resolution change and
// an Explorer restart.
// ---------------------------------------------------------------------------
// The shell arranges the desktop icons again when the resolution changes and
// when Explorer starts, and it uses its own grid: the arrangement of the user
// is lost. The mod saves the grid cell (column, row) of each icon by name and
// puts the icons back in these cells after the shell or the mod arranged the
// grid.
static const wchar_t* kLayoutFileName = L"layout.txt";

struct SavedIconCell {
    std::wstring name;
    int col = 0;
    int row = 0;
};

static std::vector<SavedIconCell> g_savedLayout;
static bool  g_layoutLoaded = false;
static int   g_layoutRestorePasses = 0;
static DWORD g_lastLayoutSaveTick = 0;

// True while the zoom clamp of this mod sends its own Ctrl + wheel.
static std::atomic<bool> g_selfZoom{false};

static bool BuildLayoutPath(WCHAR* outPath, size_t outChars) {
    if (!outPath || outChars == 0) return false;
    WCHAR dir[MAX_PATH] = {};
    size_t n = Wh_GetModStoragePath(dir, ARRAYSIZE(dir));
    if (n == 0 || n >= ARRAYSIZE(dir)) return false;
    CreateDirectoryW(dir, NULL);
    return swprintf_s(outPath, outChars, L"%s\\%s", dir, kLayoutFileName) > 0;
}

static bool GetDesktopItemName(HWND hwndLV, int index, std::wstring* outName) {
    if (!outName) return false;
    WCHAR buf[260] = {};
    LVITEMW item = {};
    item.iSubItem = 0;
    item.pszText = buf;
    item.cchTextMax = ARRAYSIZE(buf) - 1;
    if (SendMessageW(hwndLV, LVM_GETITEMTEXTW, (WPARAM)index, (LPARAM)&item) <= 0) return false;
    outName->assign(buf);
    return !outName->empty();
}

// The file is UTF-16LE with the WCHAR units of the desktop item names, so an
// icon name with any character (accented letters, CJK, emoji) round-trips.
static void LoadLayoutFromDisk() {
    g_savedLayout.clear();
    g_layoutLoaded = true;
    WCHAR path[MAX_PATH] = {};
    if (!BuildLayoutPath(path, ARRAYSIZE(path))) return;
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return;
    LARGE_INTEGER size = {};
    if (!GetFileSizeEx(h, &size) || size.QuadPart < (LONGLONG)sizeof(WCHAR) ||
        size.QuadPart > 4 * 1024 * 1024) {
        CloseHandle(h);
        return;
    }
    std::vector<WCHAR> data((size_t)(size.QuadPart / sizeof(WCHAR)) + 1, L'\0');
    DWORD read = 0;
    BOOL ok = ReadFile(h, data.data(), (DWORD)size.QuadPart, &read, NULL);
    CloseHandle(h);
    if (!ok || read < sizeof(WCHAR)) return;
    const size_t chars = read / sizeof(WCHAR);
    data[chars] = L'\0';

    // Line: column, tab, row, tab, name, CRLF.
    size_t pos = 0;
    while (pos < chars) {
        size_t end = pos;
        while (end < chars && data[end] != L'\n') end++;
        size_t lineEnd = end;
        if (lineEnd > pos && data[lineEnd - 1] == L'\r') lineEnd--;
        size_t tab1 = pos;
        while (tab1 < lineEnd && data[tab1] != L'\t') tab1++;
        size_t tab2 = tab1 + 1;
        while (tab2 < lineEnd && data[tab2] != L'\t') tab2++;
        if (tab1 < lineEnd && tab2 < lineEnd) {
            SavedIconCell cell;
            cell.col = _wtoi(std::wstring(data.data() + pos, tab1 - pos).c_str());
            cell.row = _wtoi(std::wstring(data.data() + tab1 + 1, tab2 - tab1 - 1).c_str());
            cell.name.assign(data.data() + tab2 + 1, lineEnd - tab2 - 1);
            if (cell.col < 0) cell.col = 0;
            if (cell.row < 0) cell.row = 0;
            if (!cell.name.empty()) g_savedLayout.push_back(cell);
        }
        pos = end + 1;
    }
    FileLog(L"[DesktopEnhancer] Layout loaded from the disk: %d icon(s)", (int)g_savedLayout.size());
}

static void SaveLayoutToDisk(HWND hwndLV) {
    if (!hwndLV || !IsWindow(hwndLV)) return;
    LRESULT spacing = SendMessageW(hwndLV, LVM_GETITEMSPACING, FALSE, 0);
    int cellCx = LOWORD(spacing);
    int cellCy = HIWORD(spacing);
    if (cellCx <= 0 || cellCy <= 0) return;
    int count = (int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0) return;

    std::vector<SavedIconCell> cells;
    cells.reserve((size_t)count);
    for (int i = 0; i < count; i++) {
        POINT pt = {};
        if (!SendMessageW(hwndLV, LVM_GETITEMPOSITION, i, (LPARAM)&pt)) continue;
        std::wstring name;
        if (!GetDesktopItemName(hwndLV, i, &name)) continue;
        SavedIconCell cell;
        cell.name = name;
        cell.col = (pt.x + cellCx / 2) / cellCx;
        cell.row = (pt.y + cellCy / 2) / cellCy;
        cells.push_back(cell);
    }
    if (cells.empty()) return;

    WCHAR path[MAX_PATH] = {};
    if (!BuildLayoutPath(path, ARRAYSIZE(path))) return;
    std::wstring text;
    text.reserve(cells.size() * 32);
    for (size_t i = 0; i < cells.size(); i++) {
        text += std::to_wstring(cells[i].col);
        text += L'\t';
        text += std::to_wstring(cells[i].row);
        text += L'\t';
        text += cells[i].name;
        text += L"\r\n";
    }
    HANDLE h = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(h, text.data(), (DWORD)(text.size() * sizeof(WCHAR)), &written, NULL);
    CloseHandle(h);
    g_savedLayout = cells;
    g_layoutLoaded = true;
    g_lastLayoutSaveTick = GetTickCount();
    FileLog(L"[DesktopEnhancer] Layout saved: %d icon(s), cell=%dx%d", (int)cells.size(), cellCx, cellCy);
}

// The cell that one icon (its index in the ListView) goes back to.
struct LayoutTarget { int index; int col; int row; };
static bool g_layoutReorderPending = false;     // the order could not go back yet: no shell view
static int g_layoutReorderRetries = 0;
static int ReorderByShellView(HWND hwndLV, std::vector<LayoutTarget>& targets, int cellCx, int cellCy);
static bool QueueSwapByShellView(HWND hwndLV, int idxA, int colA, int rowA, int idxB, int colB, int rowB, int cellCx, int cellCy);
static void SwapStep(HWND hwndShellView);
static bool SwapPending();
static int QueueRepairSwaps(HWND hwndLV, const std::vector<LayoutTarget>& targets, int rows, int cellCx, int cellCy);
static void SwapClear();

// The saved order laid out on the grid of now: the saved icons in their saved
// order (down each column), each to the cell of its place in that order, with as
// many rows as the arrange has now. The saved cells themselves are a grid of the
// size and the screen of the save: after a zoom or a resolution change the
// columns are another height, and the same cells are another order. An icon the
// save does not know (a new one) keeps its place in the list. Returns false
// when the names cannot be read.
static bool BuildOrderTargets(HWND hwndLV, int cellCy, std::vector<LayoutTarget>* out, int* outRows) {
    out->clear();
    int count = (int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0 || cellCy <= 0 || g_savedLayout.empty()) return false;
    RECT client = {};
    GetClientRect(hwndLV, &client);
    int rowsGeom = std::max(1, (int)(client.bottom / cellCy));
    POINT p0 = {};
    SendMessageW(hwndLV, LVM_GETITEMPOSITION, 0, (LPARAM)&p0);
    std::vector<std::wstring> names((size_t)count);
    int rowsSeen = 0;
    for (int i = 0; i < count; i++) {
        POINT p = {};
        if (SendMessageW(hwndLV, LVM_GETITEMPOSITION, i, (LPARAM)&p) && p.x == p0.x) rowsSeen++;
        if (!GetDesktopItemName(hwndLV, i, &names[(size_t)i])) return false;
    }
    // The rows of the arrange: the icons of the first column (all of them fit
    // in one column when there are fewer), else the height of the list.
    int rows = (count > rowsSeen && rowsSeen >= 1 && rowsSeen <= rowsGeom) ? rowsSeen : rowsGeom;
    std::vector<const SavedIconCell*> saved;
    for (const SavedIconCell& c : g_savedLayout) saved.push_back(&c);
    std::stable_sort(saved.begin(), saved.end(), [](const SavedIconCell* a, const SavedIconCell* b) {
        return a->col != b->col ? a->col < b->col : a->row < b->row;
    });
    // The places of the known icons, in the list now, and the same icons in the
    // saved order: the k-th place gets the k-th icon.
    std::vector<int> places, known;
    std::vector<char> taken((size_t)count, 0);
    for (const SavedIconCell* c : saved) {
        for (int i = 0; i < count; i++) {
            if (!taken[(size_t)i] && names[(size_t)i] == c->name) { taken[(size_t)i] = 1; known.push_back(i); break; }
        }
    }
    for (int i = 0; i < count; i++) if (taken[(size_t)i]) places.push_back(i);
    std::vector<int> final((size_t)count);
    for (int i = 0; i < count; i++) final[(size_t)i] = i;
    for (size_t k = 0; k < places.size(); k++) final[(size_t)places[k]] = known[k];
    for (int slot = 0; slot < count; slot++) out->push_back({ final[(size_t)slot], slot / rows, slot % rows });
    if (outRows) *outRows = rows;
    return true;
}

// Returns the number of icons that the mod put back in their saved cell. A cell
// that the screen cannot hold (a smaller resolution) or that another icon
// already has goes to the first free cell of the visible desktop.
// The ListView of the desktop is owner data: it lays the icons out in the
// order of the shell view and keeps no position of its own, so with reorder
// the order goes back through the shell view (after an Explorer start, which
// brings back the order that the shell saved last). Without it (a new grid of
// the same icons), the positions are only set again.
static int RestoreLayout(HWND hwndLV, int cellCx, int cellCy, bool reorder = false) {
    if (g_savedLayout.empty() || cellCx <= 0 || cellCy <= 0) return 0;
    if (!hwndLV || !IsWindow(hwndLV)) return 0;
    RECT client = {};
    if (!GetClientRect(hwndLV, &client)) return 0;
    int maxCols = client.right > 1 ? (int)((client.right - 1) / cellCx) : 0;
    int maxRows = client.bottom > 1 ? (int)((client.bottom - 1) / cellCy) : 0;
    if (maxCols < 0) maxCols = 0;
    if (maxRows < 0) maxRows = 0;

    int count = (int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0) return 0;

    if (reorder) {
        // Swaps under way (a drop, or a reorder put back as swaps): look again later.
        if (SwapPending()) {
            g_layoutRestorePasses = std::max(g_layoutRestorePasses, 1);
            return 0;
        }
        std::vector<LayoutTarget> targets;
        int rows = 0;
        if (!BuildOrderTargets(hwndLV, cellCy, &targets, &rows) || targets.empty()) return 0;
        // A few icons out of place: swaps, the desktop not frozen meanwhile.
        int swaps = QueueRepairSwaps(hwndLV, targets, rows, cellCx, cellCy);
        if (swaps >= 0) {
            g_layoutReorderPending = false;
            g_layoutReorderRetries = 0;
            if (swaps > 0) {
                g_layoutRestorePasses = std::max(g_layoutRestorePasses, 1);
                FileLog(L"[DesktopEnhancer] Layout order put back by %d swap(s) through the shell view (%d rows)", swaps, rows);
            }
            return swaps;
        }
        ULONGLONG t0 = GetTickCount64();
        int shifted = ReorderByShellView(hwndLV, targets, cellCx, cellCy);
        g_layoutReorderPending = shifted < 0;
        if (shifted >= 0) g_layoutReorderRetries = 0;
        if (shifted > 0) {
            // The shell lays its saved order out again a few seconds after it
            // starts: two more checks (they call nothing when all is in place).
            g_layoutRestorePasses = std::max(g_layoutRestorePasses, 2);
            FileLog(L"[DesktopEnhancer] Layout order put back through the shell view: %d icon(s) moved (%d rows) in %llu ms",
                    shifted, rows, GetTickCount64() - t0);
            InvalidateRect(hwndLV, NULL, TRUE);
        }
        if (shifted >= 0) return shifted > 0 ? shifted : 0;
        // No shell view: the positions, the old way (below).
    }

    const int stride = maxCols + 1;
    std::vector<bool> used((size_t)stride * (size_t)(maxRows + 1), false);
    int moved = 0;
    for (int i = 0; i < count; i++) {
        std::wstring name;
        if (!GetDesktopItemName(hwndLV, i, &name)) continue;
        const SavedIconCell* found = NULL;
        for (size_t k = 0; k < g_savedLayout.size(); k++) {
            if (g_savedLayout[k].name == name) { found = &g_savedLayout[k]; break; }
        }
        if (!found) continue;                       // A new icon: the shell placed it.
        int col = found->col > maxCols ? maxCols : found->col;
        int row = found->row > maxRows ? maxRows : found->row;
        size_t slot = (size_t)row * (size_t)stride + (size_t)col;
        if (used[slot]) {
            bool placed = false;
            for (int r = 0; r <= maxRows && !placed; r++) {
                for (int c = 0; c <= maxCols; c++) {
                    size_t s = (size_t)r * (size_t)stride + (size_t)c;
                    if (!used[s]) { col = c; row = r; slot = s; placed = true; break; }
                }
            }
            if (!placed) continue;                  // The grid is full: keep the place.
        }
        used[slot] = true;
        SendMessageW(hwndLV, LVM_SETITEMPOSITION, (WPARAM)i, MAKELPARAM(col * cellCx, row * cellCy));
        moved++;
    }
    if (moved > 0) InvalidateRect(hwndLV, NULL, TRUE);
    return moved;
}

// Height of one label line of the desktop ListView (its font) plus the margin
// that the ListView keeps between the icon and the text.
static int GetLabelHeight(HWND hwndLV) {
    int h = 0;
    HDC dc = GetDC(hwndLV);
    if (dc) {
        HFONT font = (HFONT)SendMessageW(hwndLV, WM_GETFONT, 0, 0);
        HGDIOBJ old = font ? SelectObject(dc, font) : NULL;
        TEXTMETRICW tm = {};
        if (GetTextMetricsW(dc, &tm)) h = tm.tmHeight + tm.tmExternalLeading;
        if (old) SelectObject(dc, old);
        ReleaseDC(hwndLV, dc);
    }
    if (h <= 0) h = 18;
    return h + 6;
}

// The grid cell for an icon side: the gap is the same across and down, at every
// zoom level. The shell keeps a cell of its own (the horizontal gap was whatever
// the shell left, 0 to 14 px, and the label height was a fixed 22 px).
static void ComputeCell(HWND hwndLV, int side, int* outCx, int* outCy) {
    int gap = g_settings.icon_gap;
    *outCx = side + gap;
    bool label = g_settings.reserve_label_space && !g_settings.hide_labels;
    *outCy = side + gap + (label ? GetLabelHeight(hwndLV) : 0);
}

static int g_gridIconSide = 0;      // icon side of the last applied grid

static void ApplyVerticalSpacing(HWND hwndLV) {
    if (!hwndLV || !IsWindow(hwndLV)) return;

    int iconSize = GetCurrentDesktopIconSize(hwndLV);
    int cellCx = 0, cellCy = 0;
    ComputeCell(hwndLV, iconSize, &cellCx, &cellCy);

    LRESULT curSpacing = SendMessageW(hwndLV, LVM_GETITEMSPACING, FALSE, 0);
    if (LOWORD(curSpacing) == cellCx && HIWORD(curSpacing) == cellCy && g_gridIconSide == iconSize) {
        return; // Already at target spacing, avoid redundant arrange/redraw spam
    }
    if (g_gridIconSide != iconSize) {
        bool zoomed = g_gridIconSide != 0;  // the first grid (start of the mod) is not a zoom
        g_gridIconSide = iconSize;
        // A zoom keeps the finished icons of every side (the cache is keyed by
        // the side): a size seen before draws at once, without new resampling.
        if (zoomed) StartZoomSettle(hwndLV);
        else g_renderGeneration++;
    }

    SendMessageW(hwndLV, LVM_SETICONSPACING, 0, MAKELPARAM(cellCx, cellCy));

    // The spacing changed, so the cells have new sizes. The icons go back to
    // the cell of the saved layout: the arrangement of the user does not need
    // the column-major arrange of the ListView. An icon without a saved cell
    // (a new icon) and the first run use the arrange.
    if (!g_layoutLoaded) LoadLayoutFromDisk();
    int count = (int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0);
    int restored = RestoreLayout(hwndLV, cellCx, cellCy);
    if (restored < count || g_savedLayout.empty()) {
        SendMessageW(hwndLV, LVM_ARRANGE, LVA_SNAPTOGRID, 0);
        if (g_savedLayout.empty()) {
            SaveLayoutToDisk(hwndLV);   // The first arrangement is the memory.
        } else {
            RestoreLayout(hwndLV, cellCx, cellCy);
        }
    }
    InvalidateRect(hwndLV, NULL, TRUE);

    FileLog(L"[DesktopEnhancer] Grid: icon=%d gap=%d label=%d -> cell=%dx%d (restored=%d/%d)",
            iconSize, g_settings.icon_gap, cellCy - iconSize - g_settings.icon_gap,
            cellCx, cellCy, restored, count);
}

// Does a grid with this icon side hold every icon inside the work area?
static bool GridOverflowsAt(HWND hwndLV, int side) {
    if (g_settings.manual_max_icon_size > 0 && side > g_settings.manual_max_icon_size) return true;
    int count = (int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0) return false;
    RECT rcWork = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);
    int availW = (rcWork.right - rcWork.left) - 16;
    int availH = (rcWork.bottom - rcWork.top) - 16;
    if (availW <= 0 || availH <= 0) return false;   // the work area is not known yet
    int cellCx = 0, cellCy = 0;
    ComputeCell(hwndLV, side, &cellCx, &cellCy);
    int cols = availW / cellCx, rows = availH / cellCy;
    if (cols < 1) cols = 1;
    if (rows < 1) rows = 1;
    return cols * rows < count;
}

// The zoom steps of the shell grow about 10% each (24, 27, 29 ... 102, 113, 125).
static bool WouldNextZoomOverflow(HWND hwndLV) {
    if (!hwndLV || !IsWindow(hwndLV)) return false;
    int cur = GetCurrentDesktopIconSize(hwndLV);
    int next = (cur * 111 + 50) / 100;
    if (next < cur + 2) next = cur + 2;
    bool over = GridOverflowsAt(hwndLV, next);
    if (over) FileLog(L"[DesktopEnhancer] Zoom clamp: the next size %d would not fit", next);
    return over;
}

static bool WouldCurrentZoomOverflow(HWND hwndLV) {
    if (!hwndLV || !IsWindow(hwndLV)) return false;
    return GridOverflowsAt(hwndLV, GetCurrentDesktopIconSize(hwndLV));
}

// The minimum icon size (min_icon_size), read and set through the shell view
// (IFolderView2: the size of the shell, the IconSize of the desktop bag). The
// icon rectangle of the ListView is a few pixels off it, and a wheel step back
// up is posted by the shell and lost. Ctrl + wheel down stops at the minimum;
// a step that lands below it is set to the minimum exactly. The zoom of the
// mod itself (g_selfZoom, the overflow clamp) is not stopped.
static IDropTarget* g_desktopDropTarget = nullptr;   // the shell view (its drop target)
static void EnsureDesktopDropHook();
// The shell view is used on the thread of the desktop window only: from another
// thread (the mod init) COM hands out a proxy, and the drop hooks must be set on
// the object itself.
static bool OnDesktopThread(HWND hwndLV) {
    return hwndLV && GetWindowThreadProcessId(hwndLV, nullptr) == GetCurrentThreadId();
}
// Puts every icon in its cell with one call to the shell view, as a drop of
// all of them, given in the order of their cells (one icon at a time takes
// about 2 s each, and the indices of the ListView change under the calls).
// Nothing is called when every icon is in its cell already. Returns the icons
// that were out of their cell, or -1 without the shell view (another thread,
// or the desktop not ready yet).
// The point of a cell for the shell view: in the middle of the cell, a quarter
// down. The shell puts an icon before the icon under the point; at the corner of
// a cell that icon is ambiguous (at the top row the corner of a column is taken
// for the top of the column before), and the order comes out shifted.
static POINT ShellCellPoint(int col, int row, int cellCx, int cellCy) {
    return { col * cellCx + cellCx / 2, row * cellCy + cellCy / 4 };
}

static int ReorderByShellView(HWND hwndLV, std::vector<LayoutTarget>& targets, int cellCx, int cellCy) {
    if (!OnDesktopThread(hwndLV) || cellCx <= 0 || cellCy <= 0) return -1;
    if (!g_desktopDropTarget) EnsureDesktopDropHook();
    IFolderView* fv = nullptr;
    if (!g_desktopDropTarget || FAILED(g_desktopDropTarget->QueryInterface(IID_PPV_ARGS(&fv))) || !fv) return -1;
    // The shell places the icons of the call in turn: in the order of their
    // cells (down each column, as the arrange), each lands in its own cell.
    std::sort(targets.begin(), targets.end(), [](const LayoutTarget& a, const LayoutTarget& b) {
        return a.col != b.col ? a.col < b.col : a.row < b.row;
    });
    std::vector<PITEMID_CHILD> pidls;
    std::vector<POINT> cells;
    int away = 0;
    for (const LayoutTarget& t : targets) {
        PITEMID_CHILD pidl = nullptr;
        if (FAILED(fv->Item(t.index, &pidl)) || !pidl) continue;
        // In its cell = at the corner of the cell, give or take an eighth: an
        // icon a part of a cell off (a layout the shell saved with another
        // offset) is out of place too, not only one in another cell.
        POINT pt = {};
        if (SUCCEEDED(fv->GetItemPosition(pidl, &pt)) &&
            (std::abs(pt.x - t.col * cellCx) > cellCx / 8 || std::abs(pt.y - t.row * cellCy) > cellCy / 8))
            away++;
        pidls.push_back(pidl);
        cells.push_back(ShellCellPoint(t.col, t.row, cellCx, cellCy));
    }
    if (away > 0) {
        std::vector<PCUITEMID_CHILD> items(pidls.begin(), pidls.end());
        if (FAILED(fv->SelectAndPositionItems((UINT)items.size(), items.data(), cells.data(), SVSI_POSITIONITEM))) away = -1;
    }
    for (PITEMID_CHILD pidl : pidls) CoTaskMemFree(pidl);
    fv->Release();
    return away;
}
// Swap two icons through the shell view: two single moves, about a tenth of the
// time of a call with every icon. The shell puts a moved icon before the icon at
// its point, so a move forward lands one place short: the earlier icon (A) goes
// first, to just before the later one, then the later icon (B) back to the
// earlier cell, which pushes A into the later cell. The moves run after the drop,
// one per timer tick (inside the drop the shell moves the dragged icon only), and
// after the landing of the lifted icon. Until then the two icons are drawn
// traded (an offset of the paint), and the list view does not paint between the
// two moves (the icons in between are a place off there): the screen shows the
// swap from the drop on.
static int EffectiveHaloPad();
struct SwapPair {
    PITEMID_CHILD a = nullptr, b = nullptr;
    int colA = 0, rowA = 0, colB = 0, rowB = 0;
};
struct PendingSwap {
    PITEMID_CHILD a = nullptr, b = nullptr;
    std::vector<SwapPair> more;              // the next swaps (a reorder put back as swaps)
    bool fromDrop = false;                   // a drop of the user: its order is saved
    int idxA = -1, idxB = -1;                // drawn traded while the swap is pending
    int colA = 0, rowA = 0, colB = 0, rowB = 0, cellCx = 0, cellCy = 0;
    HWND lv = nullptr;
    bool frozen = false;                     // painting off between the moves
    int step = 0;
    int waits = 0;
    double startMs = 0;
};
static PendingSwap g_swap;

// The offset item idx is drawn at while a swap is pending.
static bool SwapHoldOffset(int idx, int* dx, int* dy) {
    if (g_swap.idxA < 0 || (idx != g_swap.idxA && idx != g_swap.idxB)) return false;
    int ox = (g_swap.colB - g_swap.colA) * g_swap.cellCx, oy = (g_swap.rowB - g_swap.rowA) * g_swap.cellCy;
    *dx = idx == g_swap.idxA ? ox : -ox;
    *dy = idx == g_swap.idxA ? oy : -oy;
    return true;
}

static bool SwapPending() { return g_swap.a != nullptr; }

static void SwapInvalidateCells() {
    if (!g_swap.lv || !IsWindow(g_swap.lv)) return;
    int pad = EffectiveHaloPad() + 4;
    POINT origin = {};
    SendMessageW(g_swap.lv, LVM_GETORIGIN, 0, (LPARAM)&origin);
    for (int k = 0; k < 2; k++) {
        int c = k ? g_swap.colB : g_swap.colA, r = k ? g_swap.rowB : g_swap.rowA;
        RECT rc = { c * g_swap.cellCx - origin.x - pad, r * g_swap.cellCy - origin.y - pad,
                    (c + 1) * g_swap.cellCx - origin.x + pad, (r + 1) * g_swap.cellCy - origin.y + pad };
        InvalidateRect(g_swap.lv, &rc, FALSE);
    }
}

static void SwapClear() {
    if (g_swap.frozen && g_swap.lv && IsWindow(g_swap.lv)) SendMessageW(g_swap.lv, WM_SETREDRAW, TRUE, 0);
    bool held = g_swap.idxA >= 0;
    g_swap.idxA = g_swap.idxB = -1;          // drawn where they are from now on
    if (held || g_swap.frozen) SwapInvalidateCells();
    if (g_swap.frozen && g_swap.lv && IsWindow(g_swap.lv)) RedrawWindow(g_swap.lv, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
    if (g_liftParked) {
        // The icon that landed covered its cell while the shell moved the two:
        // the ListView paints the cell now, then the window goes.
        if (g_swap.lv && IsWindow(g_swap.lv)) UpdateWindow(g_swap.lv);
        StopLift();
    }
    if (g_swap.a) CoTaskMemFree(g_swap.a);
    if (g_swap.b) CoTaskMemFree(g_swap.b);
    for (SwapPair& p : g_swap.more) {
        if (p.a) CoTaskMemFree(p.a);
        if (p.b) CoTaskMemFree(p.b);
    }
    g_swap = PendingSwap{};
}

static bool QueueSwapByShellView(HWND hwndLV, int idxA, int colA, int rowA, int idxB, int colB, int rowB, int cellCx, int cellCy) {
    if (!OnDesktopThread(hwndLV) || cellCx <= 0 || cellCy <= 0 || !g_hwndShellView) return false;
    if (!g_desktopDropTarget) EnsureDesktopDropHook();
    IFolderView* fv = nullptr;
    if (!g_desktopDropTarget || FAILED(g_desktopDropTarget->QueryInterface(IID_PPV_ARGS(&fv))) || !fv) return false;
    SwapClear();
    bool ok = SUCCEEDED(fv->Item(idxA, &g_swap.a)) && g_swap.a && SUCCEEDED(fv->Item(idxB, &g_swap.b)) && g_swap.b;
    fv->Release();
    if (!ok) { SwapClear(); return false; }
    g_swap.colA = colA; g_swap.rowA = rowA; g_swap.colB = colB; g_swap.rowB = rowB;
    g_swap.cellCx = cellCx; g_swap.cellCy = cellCy;
    g_swap.lv = hwndLV;
    g_swap.fromDrop = true;
    g_swap.idxA = idxA; g_swap.idxB = idxB;
    g_swap.startMs = (double)GetTickCount64();
    SwapInvalidateCells();
    SetTimer(g_hwndShellView, TIMER_SWAP_STEP, 15, NULL);
    return true;
}

static void SwapStep(HWND hwndShellView) {
    KillTimer(hwndShellView, TIMER_SWAP_STEP);
    // The lifted icon is still landing (it is drawn in the list view): wait.
    if (g_swap.step == 0 && g_liftFly && g_swap.waits < 60) {
        g_swap.waits++;
        SetTimer(hwndShellView, TIMER_SWAP_STEP, 15, NULL);
        return;
    }
    IFolderView* fv = nullptr;
    if (!g_swap.a || !g_desktopDropTarget || FAILED(g_desktopDropTarget->QueryInterface(IID_PPV_ARGS(&fv))) || !fv) {
        SwapClear();
        return;
    }
    const int cx = g_swap.cellCx, cy = g_swap.cellCy;
    if (g_swap.step < 2) {
        bool first = g_swap.step == 0;
        if (first && g_swap.lv && IsWindow(g_swap.lv)) {
            UpdateWindow(g_swap.lv);             // the traded icons on the screen, then no paint
            SendMessageW(g_swap.lv, WM_SETREDRAW, FALSE, 0);
            g_swap.frozen = true;
        }
        PCUITEMID_CHILD one = first ? g_swap.a : g_swap.b;
        POINT to = first ? ShellCellPoint(g_swap.colB, g_swap.rowB, cx, cy) : ShellCellPoint(g_swap.colA, g_swap.rowA, cx, cy);
        HRESULT hr = fv->SelectAndPositionItems(1, &one, &to, SVSI_POSITIONITEM);
        fv->Release();
        if (FAILED(hr)) {
            FileLog(L"[DesktopEnhancer] Swap: move %d failed, hr 0x%08X", g_swap.step + 1, (unsigned)hr);
            SwapClear();
            return;
        }
        g_swap.step++;
        SetTimer(hwndShellView, TIMER_SWAP_STEP, 1, NULL);
        return;
    }
    // Both moved: check the two cells, and save the order.
    int away = 0;
    POINT pt = {};
    if (FAILED(fv->GetItemPosition(g_swap.a, &pt)) || std::abs(pt.x - g_swap.colB * cx) > cx / 8 || std::abs(pt.y - g_swap.rowB * cy) > cy / 8) away++;
    if (FAILED(fv->GetItemPosition(g_swap.b, &pt)) || std::abs(pt.x - g_swap.colA * cx) > cx / 8 || std::abs(pt.y - g_swap.rowA * cy) > cy / 8) away++;
    fv->Release();
    FileLog(L"[DesktopEnhancer] Swap: cells %d,%d <-> %d,%d done in %.0f ms (%d tick(s) for the landing), %d icon(s) out of their cell",
            g_swap.colA, g_swap.rowA, g_swap.colB, g_swap.rowB, (double)GetTickCount64() - g_swap.startMs, g_swap.waits, away);
    bool fromDrop = g_swap.fromDrop;
    std::vector<SwapPair> more = std::move(g_swap.more);
    g_swap.more.clear();
    HWND lv = g_swap.lv;
    int cellCx = g_swap.cellCx, cellCy = g_swap.cellCy;
    SwapClear();                                 // painting back, the two cells repainted
    if (!more.empty()) {                         // the next swap of a reorder
        SwapPair next = more.front();
        more.erase(more.begin());
        g_swap.a = next.a; g_swap.b = next.b;
        g_swap.colA = next.colA; g_swap.rowA = next.rowA; g_swap.colB = next.colB; g_swap.rowB = next.rowB;
        g_swap.cellCx = cellCx; g_swap.cellCy = cellCy;
        g_swap.lv = lv;
        g_swap.more = std::move(more);
        g_swap.startMs = (double)GetTickCount64();
        SetTimer(hwndShellView, TIMER_SWAP_STEP, 1, NULL);
        return;
    }
    if (fromDrop) SetTimer(hwndShellView, TIMER_LAYOUT_SAVE, 300, NULL);
}

// A small reorder (the order of the targets against the order now) goes back as
// swaps of two icons, through the steps of the swap above: a few single moves of
// about 70 ms each, between which the desktop keeps working (the call with every
// icon froze it for up to 2 s to put two icons back). The order now is the order
// of the list (slot s holds item s); each swap puts the right icon in the first
// wrong slot, so it needs at most one swap per icon out of place. Returns the
// swaps queued (0: all in place), or -1 for the call with every icon: more than 8
// swaps, an icon off its cell (another grid), or no shell view.
static int QueueRepairSwaps(HWND hwndLV, const std::vector<LayoutTarget>& targets, int rows, int cellCx, int cellCy) {
    const int n = (int)targets.size();
    if (n <= 0 || rows <= 0 || cellCx <= 0 || cellCy <= 0 || !g_hwndShellView || SwapPending()) return -1;
    if ((int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0) != n) return -1;
    for (int i = 0; i < n; i++) {
        POINT pt = {};
        if (!SendMessageW(hwndLV, LVM_GETITEMPOSITION, i, (LPARAM)&pt)) return -1;
        if (std::abs(pt.x - (i / rows) * cellCx) > cellCx / 8 || std::abs(pt.y - (i % rows) * cellCy) > cellCy / 8) return -1;
    }
    std::vector<int> cur((size_t)n), where((size_t)n);
    for (int i = 0; i < n; i++) { cur[(size_t)i] = i; where[(size_t)i] = i; }
    struct Plan { int slotA, idxA, slotB, idxB; };
    std::vector<Plan> plans;
    for (int slot = 0; slot < n; slot++) {
        int want = targets[(size_t)slot].index;
        if (want < 0 || want >= n) return -1;
        if (cur[(size_t)slot] == want) continue;
        int j = where[(size_t)want];
        plans.push_back({ slot, cur[(size_t)slot], j, want });
        if ((int)plans.size() > 8) return -1;
        int moved = cur[(size_t)slot];
        cur[(size_t)slot] = want; where[(size_t)want] = slot;
        cur[(size_t)j] = moved; where[(size_t)moved] = j;
    }
    if (plans.empty()) return 0;
    if (!OnDesktopThread(hwndLV)) return -1;
    if (!g_desktopDropTarget) EnsureDesktopDropHook();
    IFolderView* fv = nullptr;
    if (!g_desktopDropTarget || FAILED(g_desktopDropTarget->QueryInterface(IID_PPV_ARGS(&fv))) || !fv) return -1;
    // The items by their index now: a swap keeps every other icon in its slot,
    // so the items of the later swaps are known before the first one.
    std::vector<SwapPair> pairs;
    bool ok = true;
    for (const Plan& p : plans) {
        SwapPair sp;
        sp.colA = p.slotA / rows; sp.rowA = p.slotA % rows;
        sp.colB = p.slotB / rows; sp.rowB = p.slotB % rows;
        if (FAILED(fv->Item(p.idxA, &sp.a)) || !sp.a || FAILED(fv->Item(p.idxB, &sp.b)) || !sp.b) ok = false;
        pairs.push_back(sp);
        if (!ok) break;
    }
    fv->Release();
    if (!ok) {
        for (SwapPair& p : pairs) { if (p.a) CoTaskMemFree(p.a); if (p.b) CoTaskMemFree(p.b); }
        return -1;
    }
    SwapClear();
    SwapPair first = pairs.front();
    g_swap.a = first.a; g_swap.b = first.b;
    g_swap.colA = first.colA; g_swap.rowA = first.rowA; g_swap.colB = first.colB; g_swap.rowB = first.rowB;
    g_swap.cellCx = cellCx; g_swap.cellCy = cellCy;
    g_swap.lv = hwndLV;
    g_swap.more.assign(pairs.begin() + 1, pairs.end());
    g_swap.startMs = (double)GetTickCount64();
    SetTimer(g_hwndShellView, TIMER_SWAP_STEP, 1, NULL);
    return (int)pairs.size();
}

static int ShellIconSize(HWND hwndLV) {
    if (!OnDesktopThread(hwndLV)) return GetCurrentDesktopIconSize(hwndLV);
    if (!g_desktopDropTarget) EnsureDesktopDropHook();     // the shell view, before any drag
    int size = 0;
    IFolderView2* fv = nullptr;
    if (g_desktopDropTarget && SUCCEEDED(g_desktopDropTarget->QueryInterface(IID_PPV_ARGS(&fv))) && fv) {
        FOLDERVIEWMODE mode = FVM_AUTO;
        if (FAILED(fv->GetViewModeAndIconSize(&mode, &size))) size = 0;
        fv->Release();
    }
    return size > 0 ? size : GetCurrentDesktopIconSize(hwndLV);
}

static bool ZoomDownBlockedAtMin(HWND hwndLV, WPARAM wParam) {
    if (g_settings.min_icon_size <= 0 || g_selfZoom.load()) return false;
    if (!(wParam & MK_CONTROL) || (short)HIWORD(wParam) >= 0) return false;
    if (!hwndLV || !IsWindow(hwndLV)) return false;
    int cur = ShellIconSize(hwndLV);
    if (cur > g_settings.min_icon_size) return false;
    FileLog(L"[DesktopEnhancer] Zoom: size %d is the minimum (%d)", cur, g_settings.min_icon_size);
    return true;
}

static void GrowToMinIconSize(HWND hwndLV) {
    const int want = g_settings.min_icon_size;
    if (want <= 0 || g_selfZoom.load()) return;
    if (!hwndLV || !IsWindow(hwndLV)) return;
    if (!OnDesktopThread(hwndLV)) {                  // the mod init: done on the desktop thread
        static const UINT kGrowMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.GrowToMin");
        if (kGrowMsg) PostMessageW(hwndLV, kGrowMsg, 0, 0);
        return;
    }
    int cur = ShellIconSize(hwndLV);
    if (cur >= want) return;
    if (GridOverflowsAt(hwndLV, want)) {            // all icons on the screen wins
        FileLog(L"[DesktopEnhancer] Size %d is below the minimum %d, which would not fit", cur, want);
        return;
    }
    IFolderView2* fv = nullptr;
    if (!g_desktopDropTarget || FAILED(g_desktopDropTarget->QueryInterface(IID_PPV_ARGS(&fv))) || !fv) {
        FileLog(L"[DesktopEnhancer] Size %d is below the minimum %d: no shell view to set it", cur, want);
        return;
    }
    FOLDERVIEWMODE mode = FVM_ICON;
    int dummy = 0;
    fv->GetViewModeAndIconSize(&mode, &dummy);
    g_selfZoom.store(true);
    HRESULT hr = fv->SetViewModeAndIconSize(mode, want);
    g_selfZoom.store(false);
    fv->Release();
    FileLog(L"[DesktopEnhancer] Size %d is below the minimum: set to %d (hr %08X)", cur, want, (unsigned)hr);
    ApplyVerticalSpacing(hwndLV);
}

static void ClampInitialZoomIfOverflow(HWND hwndLV) {
    if (!g_settings.clamp_zoom || !hwndLV || !IsWindow(hwndLV) || !IsWindowVisible(hwndLV)) return;

    int count = (int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0) return; // Never zoom an empty / still-initializing ListView!

    // Only smaller: when the grid overflows the screen (a larger gap, fewer
    // rows), one size down until it fits. The mod never makes icons larger.
    for (int step = 0; step < 15; step++) {
        if (!WouldCurrentZoomOverflow(hwndLV)) break;
        int prevSize = GetCurrentDesktopIconSize(hwndLV);
        FileLog(L"[DesktopEnhancer] The grid overflows the screen (size %d): one size down", prevSize);
        g_selfZoom.store(true);
        SendMessageW(hwndLV, WM_MOUSEWHEEL, MAKEWPARAM(MK_CONTROL, (WORD)(short)-WHEEL_DELTA), 0);
        g_selfZoom.store(false);
        int newSize = GetCurrentDesktopIconSize(hwndLV);
        if (newSize >= prevSize) break;
    }
    GrowToMinIconSize(hwndLV);
}

// ---------------------------------------------------------------------------
// Clean Layered Dim Lights Engine (Desktop-Only Activity, Smooth Fade)
// ---------------------------------------------------------------------------
static void SetDesktopDimmed(bool dim);

static bool IsCursorOverDesktop(POINT* outPt = nullptr) {
    POINT pt = {};
    if (!GetCursorPos(&pt)) return false;
    if (outPt) *outPt = pt;

    HWND hUnder = WindowFromPoint(pt);
    if (!hUnder) return false;
    if (hUnder == g_hwndListView || hUnder == g_hwndShellView) return true;

    WCHAR cls[64] = {};
    if (GetClassNameW(hUnder, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0) return true;
    }
    return false;
}

static void RecordDesktopActivity() {
    g_lastDesktopActivityTick = GetTickCount();
    GetCursorPos(&g_lastDesktopMousePos);
    if (g_isDimmed.load()) {
        SetDesktopDimmed(false);
    }
}

static bool IsFullscreenWindowActive() {
    QUERY_USER_NOTIFICATION_STATE state;
    if (FAILED(SHQueryUserNotificationState(&state))) return false;
    return state == QUNS_NOT_PRESENT || state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN;
}

// Dim Lights is drawn by the mod: each icon and halo is drawn darker or more
// transparent at the level g_currentAlpha (255 = normal). A layered window
// (the old way) is composed by DWM in SDR, so an HDR screen washes it out.
static void ApplyListViewAlpha(int alpha) {
    (void)alpha;                            // the paint reads g_currentAlpha
    if (!g_hwndListView || !IsWindow(g_hwndListView)) return;
    RedrawWindow(g_hwndListView, NULL, NULL, RDW_INVALIDATE | RDW_ERASE);
}

static void SetDesktopDimmed(bool dim) {
    if (!g_hwndListView || !IsWindow(g_hwndListView)) return;
    if (dim && !IsWindowVisible(g_hwndListView)) return;

    bool wasDimmed = g_isDimmed.exchange(dim);
    if (wasDimmed == dim) return;
    if (g_settings.color_key_mode == 2) g_renderGeneration++;   // the transparent color follows Dim Lights

    if (dim) {
        GetCursorPos(&g_dimmedMousePos);
        int remainingOpacity = 100 - g_settings.dim_opacity;
        if (remainingOpacity < 10) remainingOpacity = 10;
        g_targetAlpha = (remainingOpacity * 255) / 100;
        FileLog(L"[DesktopEnhancer] Dim Lights FADING IN (targetAlpha=%d, opacity=%d%%)", g_targetAlpha, remainingOpacity);
    } else {
        g_targetAlpha = 255;
        FileLog(L"[DesktopEnhancer] Dim Lights FADING OUT to full brightness");
    }

    if (g_hwndShellView && IsWindow(g_hwndShellView)) {
        SetTimer(g_hwndShellView, TIMER_DIM_FADE, 16, NULL);
    } else {
        g_currentAlpha = g_targetAlpha;
        ApplyListViewAlpha(g_currentAlpha);
    }
}

static void ScheduleInactivityTimer(HWND hwndShell) {
    if (!hwndShell || !IsWindow(hwndShell)) return;
    if (!g_settings.enable_dim_lights) {
        KillTimer(hwndShell, TIMER_INACTIVITY_POLL);
        return;
    }
    SetTimer(hwndShell, TIMER_INACTIVITY_POLL, 500, NULL);
}

// ---------------------------------------------------------------------------
// Text Sanitization Hook (Single-Line & No Ellipsis)
// ---------------------------------------------------------------------------
static std::wstring SanitizeTextBuffer(LPCWSTR text, int cchText) {
    if (!text) return L"";
    std::wstring s = (cchText > 0) ? std::wstring(text, cchText) : std::wstring(text);

    if (g_settings.remove_ellipsis) {
        while (!s.empty() && (s.back() == L' ' || s.back() == L'\t')) s.pop_back();
        if (s.size() >= 3 && s.substr(s.size() - 3) == L"...") {
            s.erase(s.size() - 3);
        } else if (!s.empty() && s.back() == 0x2026) {
            s.pop_back();
        }
        while (!s.empty() && (s.back() == L' ' || s.back() == L'\t')) s.pop_back();
    }
    return s;
}

// ---------------------------------------------------------------------------
// UxTheme Hooks: DrawThemeTextEx, DrawThemeText, DrawThemeBackground
// ---------------------------------------------------------------------------
// With hide_labels the label of an item painted now is clipped away: it is not
// drawn at all (the measuring calls, DT_CALCRECT, still go through).
static int g_textSkips = 0;
static bool SkipHiddenLabel(bool isCalc) {
    if (isCalc || !g_settings.hide_labels || t_desktopListViewDepth <= 0 || !t_hasCurrentItemIconRect) return false;
    g_textSkips++;
    return true;
}
HRESULT WINAPI Hook_DrawThemeTextEx(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
    LPCWSTR pszText, int cchText, DWORD dwTextFlags,
    LPRECT pRect, const DTTOPTS *pOptions
) {
    if (SkipHiddenLabel((dwTextFlags & DT_CALCRECT) || (pOptions && (pOptions->dwFlags & DTT_CALCRECT)))) return S_OK;
    if (t_desktopListViewDepth > 0 && pszText) {
        if (g_settings.single_line_label) {
            dwTextFlags &= ~DT_WORDBREAK;
            dwTextFlags |= DT_SINGLELINE;
        }
        if (g_settings.remove_ellipsis) {
            dwTextFlags &= ~(DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | DT_WORD_ELLIPSIS);
        }

        std::wstring clean = SanitizeTextBuffer(pszText, cchText);
        bool isCalc = (dwTextFlags & DT_CALCRECT) || (pOptions && (pOptions->dwFlags & DTT_CALCRECT));

        HRESULT hr = Real_DrawThemeTextEx(hTheme, hdc, iPartId, iStateId, clean.c_str(), (int)clean.length(), dwTextFlags, pRect, pOptions);

        if (isCalc && g_settings.single_line_label && pRect) {
            TEXTMETRICW tm = {};
            if (GetTextMetricsW(hdc, &tm) && tm.tmHeight > 0) {
                int lineH = tm.tmHeight + tm.tmExternalLeading;
                if ((pRect->bottom - pRect->top) > lineH) {
                    pRect->bottom = pRect->top + lineH;
                }
            }
        }
        return hr;
    }
    return Real_DrawThemeTextEx(hTheme, hdc, iPartId, iStateId, pszText, cchText, dwTextFlags, pRect, pOptions);
}

HRESULT WINAPI Hook_DrawThemeText(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
    LPCWSTR pszText, int cchText, DWORD dwTextFlags, DWORD dwTextFlags2,
    LPCRECT pRect
) {
    if (SkipHiddenLabel((dwTextFlags & DT_CALCRECT) != 0)) return S_OK;
    if (t_desktopListViewDepth > 0 && pszText) {
        if (g_settings.single_line_label) {
            dwTextFlags &= ~DT_WORDBREAK;
            dwTextFlags |= DT_SINGLELINE;
        }
        if (g_settings.remove_ellipsis) {
            dwTextFlags &= ~(DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | DT_WORD_ELLIPSIS);
        }

        std::wstring clean = SanitizeTextBuffer(pszText, cchText);
        return Real_DrawThemeText(hTheme, hdc, iPartId, iStateId, clean.c_str(), (int)clean.length(), dwTextFlags, dwTextFlags2, pRect);
    }
    return Real_DrawThemeText(hTheme, hdc, iPartId, iStateId, pszText, cchText, dwTextFlags, dwTextFlags2, pRect);
}

// ---------------------------------------------------------------------------
// Rendering: the mod draws the icon and the hover/selection halo
// ---------------------------------------------------------------------------
// The shell draws the selection with the theme (one box over the icon and the
// label, as wide as the label) and the icon with the image list. The old mod
// clipped both with GDI regions: a region has no antialiasing, and
// CreateRoundRectRgn rounds the right and bottom edges one pixel off the left
// and top ones (the corners were jagged and uneven, worse with a larger radius),
// and the box followed each label (every halo of a Ctrl+A was different).
// Now the mod draws, in the logical coordinates of the paint DC:
//  - the icon: resampled to the image side with an area filter (bilinear when
//    it grows) and multiplied by an antialiased rounded rectangle;
//  - the halo: the same rounded box around every icon, concentric with the icon
//    corners (radius + padding), never wider than half of the gap.

// Coverage (0..1) of the pixel (x, y) of a w x h box by the rounded rectangle
// that fills the box with radius r. Signed distance at the pixel centre around
// the exact centre of the box: the four corners are mirror images.
static inline float RoundRectCoverage(int x, int y, int w, int h, float r) {
    float px = fabsf((float)x + 0.5f - (float)w * 0.5f);
    float py = fabsf((float)y + 0.5f - (float)h * 0.5f);
    float qx = px - ((float)w * 0.5f - r);
    float qy = py - ((float)h * 0.5f - r);
    float ox = qx > 0.0f ? qx : 0.0f;
    float oy = qy > 0.0f ? qy : 0.0f;
    float inside = qx > qy ? qx : qy;
    if (inside > 0.0f) inside = 0.0f;
    float d = sqrtf(ox * ox + oy * oy) + inside - r;
    float c = 0.5f - d;
    return c < 0.0f ? 0.0f : (c > 1.0f ? 1.0f : c);
}

static int EffectiveHaloPad() {
    int pad = g_settings.selection_padding;
    int maxPad = g_settings.icon_gap / 2 - 1;      // two halos never touch
    if (pad > maxPad) pad = maxPad;
    return pad < 0 ? 0 : pad;
}

// corner_radius is in pixels for a 64 px icon and scales with the side, so
// every size has the same shape: a fixed radius made small icons round, up to
// a circle that cut the corners of the picture.
static int EffectiveRadius(int side) {
    int r = (g_settings.corner_radius * side + 32) / 64;
    if (r * 2 > side) r = side / 2;
    return r < 0 ? 0 : r;
}

// The image square of an item: the side of its icon rectangle (LVIR_ICON) minus
// icon_padding, centred in it. Every item gets the same square.
static bool ImageRectFromIconRect(const RECT& rcIcon, RECT* out) {
    int w = rcIcon.right - rcIcon.left;
    int h = rcIcon.bottom - rcIcon.top;
    if (w <= 0 || h <= 0) return false;
    int side = w < h ? w : h;
    int pad = g_settings.icon_padding;
    if (pad > side / 2 - 4) pad = side / 2 - 4;
    if (pad > 0) side -= 2 * pad;
    if (side < 4) return false;
    out->left = rcIcon.left + (w - side) / 2;
    out->top = rcIcon.top + (h - side) / 2;
    out->right = out->left + side;
    out->bottom = out->top + side;
    return true;
}

// 32-bit premultiplied BGRA pixels, top-down.
struct PixelBuffer {
    int w = 0, h = 0;
    std::vector<DWORD> px;
};

// Reads an icon as premultiplied pixels. An icon without alpha (the shape is in
// the AND mask, 1 = transparent) takes its alpha from the mask.
static bool ReadIconPixels(HICON hIcon, PixelBuffer* out) {
    ICONINFO ii = {};
    if (!GetIconInfo(hIcon, &ii)) return false;
    bool ok = false;
    BITMAP bm = {};
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm) == sizeof(bm) &&
        bm.bmWidth > 0 && bm.bmHeight > 0 && bm.bmWidth <= 1024 && bm.bmHeight <= 1024) {
        const int w = bm.bmWidth, h = bm.bmHeight;
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        out->w = w;
        out->h = h;
        out->px.assign((size_t)w * (size_t)h, 0);
        HDC dc = CreateCompatibleDC(NULL);
        if (dc) {
            ok = GetDIBits(dc, ii.hbmColor, 0, (UINT)h, out->px.data(), &bi, DIB_RGB_COLORS) == h;
            bool anyAlpha = false;
            if (ok) {
                for (size_t k = 0; k < out->px.size(); k++) {
                    if (out->px[k] >> 24) { anyAlpha = true; break; }
                }
            }
            if (ok && !anyAlpha && ii.hbmMask) {
                std::vector<DWORD> mask((size_t)w * (size_t)h, 0);
                if (GetDIBits(dc, ii.hbmMask, 0, (UINT)h, mask.data(), &bi, DIB_RGB_COLORS) == h) {
                    for (size_t k = 0; k < mask.size(); k++) {
                        out->px[k] = (mask[k] & 0x00FFFFFF) ? 0 : (out->px[k] | 0xFF000000);
                    }
                } else {
                    ok = false;
                }
            } else if (ok) {
                for (size_t k = 0; k < out->px.size(); k++) {
                    DWORD p = out->px[k];
                    DWORD a = p >> 24;
                    if (a == 255) continue;
                    DWORD r = ((p >> 16) & 0xFF) * a / 255;
                    DWORD g = ((p >> 8) & 0xFF) * a / 255;
                    DWORD b = (p & 0xFF) * a / 255;
                    out->px[k] = (a << 24) | (r << 16) | (g << 8) | b;
                }
            }
            DeleteDC(dc);
        }
    }
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return ok;
}

// The square of the art: the alpha bounds when the art is clearly smaller than
// the image (an old 48 px icon inside a 256 px entry), else the whole image.
static void ArtSquare(const PixelBuffer& src, int* outX, int* outY, int* outSide) {
    int side = src.w < src.h ? src.w : src.h;
    *outX = (src.w - side) / 2;
    *outY = (src.h - side) / 2;
    *outSide = side;
    if (!g_settings.fix_small_icon_bug) return;
    int minX = src.w, minY = src.h, maxX = -1, maxY = -1;
    for (int y = 0; y < src.h; y++) {
        const DWORD* row = src.px.data() + (size_t)y * (size_t)src.w;
        for (int x = 0; x < src.w; x++) {
            if ((row[x] >> 24) > 8) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }
        }
    }
    if (maxX < minX || maxY < minY) return;
    int artW = maxX - minX + 1, artH = maxY - minY + 1;
    int longest = artW > artH ? artW : artH;
    if (longest >= side - 8) return;
    int left = minX - (longest - artW) / 2;
    int top = minY - (longest - artH) / 2;
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (left + longest > src.w) left = src.w - longest;
    if (top + longest > src.h) top = src.h - longest;
    *outX = left;
    *outY = top;
    *outSide = longest;
}

// The small image of the cache bug of Windows, found by its look and not by
// its size (at small icon sizes the art is more than 3/4 of the image): a
// faint frame on the edge of the image (the translucent dark square drawn by
// the shell) and a transparent ring between it and the opaque art. True with
// the square of the art.
static bool HasCacheBugFrame(const PixelBuffer& src, int* outX, int* outY, int* outSide) {
    int w = src.w, h = src.h;
    if (w < 24 || h < 24) return false;
    auto alpha = [&](int x, int y) -> int { return (int)(src.px[(size_t)y * (size_t)w + (size_t)x] >> 24); };
    int minX = w, minY = h, maxX = -1, maxY = -1;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (alpha(x, y) >= 240) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }
        }
    }
    if (maxX < 0 || minX < 4 || minY < 4 || maxX > w - 5 || maxY > h - 5) return false;
    int edge = 0, faint = 0;
    auto edgePx = [&](int x, int y) { int a = alpha(x, y); edge++; if (a > 0 && a < 160) faint++; };
    for (int x = 0; x < w; x++) { edgePx(x, 0); edgePx(x, h - 1); }
    for (int y = 1; y < h - 1; y++) { edgePx(0, y); edgePx(w - 1, y); }
    if (faint * 2 < edge) return false;
    int gx0 = minX - 2, gy0 = minY - 2, gx1 = maxX + 2, gy1 = maxY + 2;
    int ring = 0, clear = 0;
    auto ringPx = [&](int x, int y) { ring++; if (alpha(x, y) <= 8) clear++; };
    for (int x = gx0; x <= gx1; x++) { ringPx(x, gy0); ringPx(x, gy1); }
    for (int y = gy0 + 1; y < gy1; y++) { ringPx(gx0, y); ringPx(gx1, y); }
    if (clear * 10 < ring * 9) return false;
    int artW = maxX - minX + 1, artH = maxY - minY + 1;
    int side = artW > artH ? artW : artH;
    int left = minX - (side - artW) / 2, top = minY - (side - artH) / 2;
    if (left + side > w) left = w - side;
    if (top + side > h) top = h - side;
    *outX = left < 0 ? 0 : left;
    *outY = top < 0 ? 0 : top;
    *outSide = side;
    return true;
}

// The longest side of the box of the pixels with at least this alpha (0 = none).
static int OpaqueArtSide(const PixelBuffer& src, DWORD alphaMin) {
    int minX = src.w, minY = src.h, maxX = -1, maxY = -1;
    for (int y = 0; y < src.h; y++) {
        const DWORD* row = src.px.data() + (size_t)y * (size_t)src.w;
        for (int x = 0; x < src.w; x++) {
            if ((row[x] >> 24) >= alphaMin) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }
        }
    }
    if (maxX < minX) return 0;
    int w = maxX - minX + 1, h = maxY - minY + 1;
    return w > h ? w : h;
}

// Weights of the source pixels for each destination pixel of one axis: an area
// filter when the image shrinks, a tent (bilinear) when it grows.
struct AxisWeights {
    std::vector<int> first;
    std::vector<int> count;
    std::vector<float> w;     // count[i] weights per destination pixel, packed
    std::vector<int> offset;
};

static AxisWeights BuildAxisWeights(int srcLen, int dstLen) {
    AxisWeights aw;
    aw.first.resize(dstLen);
    aw.count.resize(dstLen);
    aw.offset.resize(dstLen);
    double scale = (double)dstLen / (double)srcLen;
    for (int i = 0; i < dstLen; i++) {
        double center = ((double)i + 0.5) / scale;
        double radius = scale < 1.0 ? 0.5 / scale : 1.0;
        int lo = (int)floor(center - radius);
        int hi = (int)ceil(center + radius);
        if (lo < 0) lo = 0;
        if (hi > srcLen) hi = srcLen;
        aw.first[i] = lo;
        aw.offset[i] = (int)aw.w.size();
        double sum = 0.0;
        int n = 0;
        for (int sIdx = lo; sIdx < hi; sIdx++) {
            double wt;
            if (scale < 1.0) {
                double a = (double)sIdx > center - radius ? (double)sIdx : center - radius;
                double b = (double)sIdx + 1.0 < center + radius ? (double)sIdx + 1.0 : center + radius;
                wt = b > a ? b - a : 0.0;
            } else {
                double d = fabs((double)sIdx + 0.5 - center);
                wt = d < 1.0 ? 1.0 - d : 0.0;
            }
            aw.w.push_back((float)wt);
            sum += wt;
            n++;
        }
        if (sum <= 0.0) {
            int c = (int)center;
            if (c < 0) c = 0;
            if (c >= srcLen) c = srcLen - 1;
            aw.first[i] = c;
            aw.w.resize(aw.offset[i]);
            aw.w.push_back(1.0f);
            n = 1;
        } else {
            for (int k = 0; k < n; k++) aw.w[aw.offset[i] + k] = (float)(aw.w[aw.offset[i] + k] / sum);
        }
        aw.count[i] = n;
    }
    return aw;
}

// Resamples the square (sx, sy, sSide) of src to side x side, then multiplies it
// by the rounded mask of radius r. The result is premultiplied BGRA.
static void ResampleRounded(const PixelBuffer& src, int sx, int sy, int sSide, int side, int r,
                            std::vector<DWORD>* out) {
    AxisWeights ax = BuildAxisWeights(sSide, side);
    std::vector<float> tmp((size_t)sSide * (size_t)side * 4, 0.0f);   // sSide rows x side cols
    for (int y = 0; y < sSide; y++) {
        const DWORD* row = src.px.data() + (size_t)(sy + y) * (size_t)src.w + sx;
        float* trow = tmp.data() + (size_t)y * (size_t)side * 4;
        for (int x = 0; x < side; x++) {
            float acc0 = 0, acc1 = 0, acc2 = 0, acc3 = 0;
            const float* wt = ax.w.data() + ax.offset[x];
            for (int k = 0; k < ax.count[x]; k++) {
                DWORD p = row[ax.first[x] + k];
                float f = wt[k];
                acc0 += (float)(p & 0xFF) * f;
                acc1 += (float)((p >> 8) & 0xFF) * f;
                acc2 += (float)((p >> 16) & 0xFF) * f;
                acc3 += (float)(p >> 24) * f;
            }
            trow[x * 4 + 0] = acc0;
            trow[x * 4 + 1] = acc1;
            trow[x * 4 + 2] = acc2;
            trow[x * 4 + 3] = acc3;
        }
    }
    AxisWeights ay = BuildAxisWeights(sSide, side);
    out->assign((size_t)side * (size_t)side, 0);
    const float rf = (float)r;
    for (int y = 0; y < side; y++) {
        const float* wt = ay.w.data() + ay.offset[y];
        for (int x = 0; x < side; x++) {
            float acc0 = 0, acc1 = 0, acc2 = 0, acc3 = 0;
            for (int k = 0; k < ay.count[y]; k++) {
                const float* t = tmp.data() + ((size_t)(ay.first[y] + k) * (size_t)side + (size_t)x) * 4;
                float f = wt[k];
                acc0 += t[0] * f;
                acc1 += t[1] * f;
                acc2 += t[2] * f;
                acc3 += t[3] * f;
            }
            float cov = r > 0 ? RoundRectCoverage(x, y, side, side, rf) : 1.0f;
            int a = (int)(acc3 * cov + 0.5f);
            int b = (int)(acc0 * cov + 0.5f);
            int g = (int)(acc1 * cov + 0.5f);
            int rr = (int)(acc2 * cov + 0.5f);
            if (a > 255) a = 255;
            if (b > a) b = a;
            if (g > a) g = a;
            if (rr > a) rr = a;
            (*out)[(size_t)y * (size_t)side + (size_t)x] =
                ((DWORD)a << 24) | ((DWORD)rr << 16) | ((DWORD)g << 8) | (DWORD)b;
        }
    }
}

// Ready icons, keyed by the pixels of the source, the side and the radius: an
// image list entry that the shell replaces (a new .ico on the same index) gets
// a new key, so the cache never shows an old icon.
struct CachedIcon {
    unsigned long long key = 0;
    HBITMAP bmp = nullptr;
    int side = 0;
    unsigned long long lastUse = 0;
    COLORREF color = CLR_INVALID;          // main color of the art (halo of the icon color)
    HBITMAP shade = nullptr;               // the same shape in black (darkness), made on first use
};
static std::vector<CachedIcon> g_iconCache;     // paint thread only
static unsigned long long g_iconCacheClock = 0;
static int g_iconCacheGeneration = -1;
static const size_t kIconCacheMax = 700;     // about 4 zoom sizes of a full desktop

// A Ctrl + wheel posted to the desktop while the Ctrl key is up: another
// program made it (Wallpaper Engine posts bursts of them). A wheel sent by a
// thread of Explorer, and the zoom clamp of this mod (g_selfZoom), are kept.
static DWORD g_lastUserZoomTick = 0;
static bool g_repairSinceWheel = false;          // a repair refresh ran since the last wheel step of the user
static bool IsFakeZoomWheel(WPARAM wParam, const wchar_t* where) {
    if (!(wParam & MK_CONTROL)) return false;
    if (g_selfZoom.load()) return false;
    DWORD ism = InSendMessageEx(NULL);
    bool sent = (ism & ISMEX_SEND) != 0;
    bool ctrlDown = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    bool fake = !sent && !ctrlDown && g_settings.ignore_fake_zoom;
    FileLog(L"[DesktopEnhancer] Zoom wheel on %s: delta=%d %s, Ctrl key %s%s", where, (int)(short)HIWORD(wParam),
            sent ? L"SENT by a program" : L"posted", ctrlDown ? L"down" : L"up",
            fake ? L" -> ignored" : L"");
    if (!fake) { g_lastUserZoomTick = GetTickCount(); g_repairSinceWheel = false; }
    return fake;
}

// The shell fills a new image list entry after a zoom: until then the entry
// reads as an opaque black square. Such an entry is not drawn nor cached; the
// ListView is repainted a little later, a limited number of times.
static int g_blankRetries = 0;
static const int kBlankRetryMax = 30;
static const UINT_PTR kBlankRetryTimer = 0xB1A7;
static void CALLBACK BlankRetryTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    InvalidateRect(hwnd, NULL, FALSE);
}
static bool IsBlankImage(const PixelBuffer& pb) {
    bool allClear = true, allBlack = true;
    for (size_t k = 0; k < pb.px.size(); k++) {
        DWORD p = pb.px[k];
        if (p >> 24) allClear = false;
        if (p != 0xFF000000) allBlack = false;
        if (!allClear && !allBlack) return false;
    }
    return true;
}

static void FreeScratchDibs();
static void ClearHaloCache();
// Finished icons by item name, side and look (transparent color, tint). While the image list of a new zoom size is being built (it can read
// blank, at the old size or with parts of its neighbors) the icon is drawn from
// here without reading the entry; after the settle every draw reads the entry
// again and corrects it. Kept on disk per side (icon_cache), so a size seen
// before is ready at once, after a restart of Explorer too.
struct IconIdentity { std::wstring name; int side; unsigned long long variant; unsigned long long key; };
static std::unordered_map<std::wstring, IconIdentity> g_iconIdentity;   // paint thread only
// The same by item index, for a draw while the shell gives no name (during its
// refresh); cleared when items are inserted or deleted (the indexes move).
static std::unordered_map<unsigned long long, unsigned long long> g_indexIdentity;
static int g_settleNameHits = 0, g_settleIndexHits = 0, g_settleMisses = 0;
static unsigned long long IndexIdentityKey(int index, int side, unsigned long long variant) {
    return ((unsigned long long)(unsigned)index << 40) ^ ((unsigned long long)(unsigned)side << 24) ^ (variant * 0x9E3779B1ULL);
}
static std::vector<int> g_diskLoadedSides;
static std::vector<int> g_diskDirtySides;
static void ClearIconCache() {
    g_iconIdentity.clear();
    g_indexIdentity.clear();
    g_diskLoadedSides.clear();
    g_diskDirtySides.clear();
    DispCacheClear();
    ClearHaloCache();
    g_blankRetries = 0;
    FreeScratchDibs();
    // Called from the paint thread (zoom) or with the paint thread idle
    // (uninit). A settings change only bumps g_renderGeneration.
    for (size_t k = 0; k < g_iconCache.size(); k++) {
        if (g_iconCache[k].bmp) DeleteObject(g_iconCache[k].bmp);
        if (g_iconCache[k].shade) DeleteObject(g_iconCache[k].shade);
    }
    g_iconCache.clear();
    g_fastIcons.clear();
}

static unsigned long long HashPixels(const PixelBuffer& pb, int side, int r, bool trim) {
    unsigned long long h = 1469598103934665603ULL;
    auto mix = [&](unsigned long long v) { h ^= v; h *= 1099511628211ULL; };
    mix((unsigned long long)pb.w);
    mix((unsigned long long)pb.h);
    mix((unsigned long long)side);
    mix((unsigned long long)r);
    mix(trim ? 1ULL : 0ULL);
    for (size_t k = 0; k < pb.px.size(); k++) mix(pb.px[k]);
    return h;
}

// Fast lookup: (image list, index, side) -> key of the finished icon. Reading
// and hashing the image costs more than drawing it, and the drag animation
// paints every icon about 60 times a second. An entry is trusted for
// kFastIconTrustMs, then the image is read again (the shell may have replaced
// it, e.g. after an icon change).
static const double kFastIconTrustMs = 1500.0;
static double NowMs();

// After a zoom the shell builds the image list of the new size over a second
// or two: an entry can read blank until the shell fills it. Until the list
// settles every draw reads the entry again (no fast lookup), and the ListView
// is repainted a few times, because the shell does not repaint every entry it
// fills.
static double g_zoomSettleUntil = 0;
static int g_zoomSettleStep = 0;
static int CountBlankItems(HWND lv, int* total);
// While a zoom settles the image list of the shell is suspect: every icon is
// drawn from the cache by its item (name, or index), and an icon read from the
// list is not remembered for its item.
static bool g_zoomListSuspect = false;
static bool g_forceZoomRefresh = false;
static int g_blankBeforeZoom = 0;                 // items drawn without their image when the zoom began
static void RequestZoomRefresh(HWND lv, const wchar_t* why);
static const UINT_PTR kZoomSettleTimer = 0x2005;
static const UINT kZoomSettleDelays[] = { 250, 350, 500, 800, 1200 };
// After the settle every item is painted once more, read from the shell: an
// icon the settle drew from the cache for the wrong item is replaced (it
// stayed until something repainted the item, a hover for example).
static const UINT_PTR kZoomHealTimer = 0x200D;
static void CALLBACK ZoomHealTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    if (g_zoomListSuspect || NowMs() < g_zoomSettleUntil) return;   // another zoom began
    g_fastIcons.clear();
    InvalidateRect(hwnd, NULL, FALSE);
}
static void CALLBACK ZoomSettleTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    g_fastIcons.clear();
    InvalidateRect(hwnd, NULL, FALSE);
    if (++g_zoomSettleStep < (int)ARRAYSIZE(kZoomSettleDelays)) {
        SetTimer(hwnd, id, kZoomSettleDelays[g_zoomSettleStep], ZoomSettleTimerProc);
    } else {
        UpdateWindow(hwnd);                     // the paint of this step, then the count
        int total = 0, blank = CountBlankItems(hwnd, &total);
        if (g_settings.debug_perf) {
            FileLog(L"[DesktopEnhancer] Zoom settle: icons by name %d, by index %d, read from the shell %d; "
                    L"health: %d of %d items drawn without their image",
                    g_settleNameHits, g_settleIndexHits, g_settleMisses, blank, total);
        }
        // The list of the new size is whole: its icons are trusted again. More
        // items drawn without their image than before the zoom get the refresh
        // (F5) as a repair, once per wheel step of the user: an icon blank of
        // its own, or a refresh that bounces the size, never makes a loop.
        // The shell lays the list out again at a zoom, and the order can come out
        // changed (pairs of icons traded when the columns change height): put
        // the saved order back on the grid of the new size.
        if (!g_isDragging.load() && !SwapPending()) {
            LRESULT sp = SendMessageW(hwnd, LVM_GETITEMSPACING, FALSE, 0);
            int moved = RestoreLayout(hwnd, LOWORD(sp), HIWORD(sp), true);
            if (moved > 0) FileLog(L"[DesktopEnhancer] Zoom settle: order put back, %d icon(s)", moved);
        }
        if (blank > g_blankBeforeZoom && !g_repairSinceWheel) {
            RequestZoomRefresh(hwnd, L"items drawn without their image");
        } else {
            g_zoomListSuspect = false;
            double wait = g_zoomSettleUntil - NowMs() + 50.0;
            SetTimer(hwnd, kZoomHealTimer, wait < 10.0 ? 10u : (UINT)wait, ZoomHealTimerProc);
        }
    }
}
// 700 ms after the last step of a zoom (a run of wheel steps counts once). A
// zoom needs no refresh: the image list of the new size is whole once the shell
// fills it. It looked broken (blank entries, the old size, strips of the
// neighbors) only while the mod drew icons into it (IsImageListStrip), and an
// F5 after every zoom cost as much as the zoom itself: a second freeze, more
// CPU and a new layout. The refresh is now the repair for an item still drawn
// without its image when the zoom settles (RequestZoomRefresh).
static const UINT_PTR kZoomRefreshTimer = 0x2006;
static DWORD g_lastZoomRefreshTick = 0;
static bool g_zoomRefreshPending = false;       // the zoom glide waits for the refresh
static double g_zoomRefreshPostedMs = -1e9;
static void CALLBACK ZoomRefreshTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    g_zoomRefreshPending = false;
    bool force = g_forceZoomRefresh;
    g_forceZoomRefresh = false;
    if (!force) {
        if (g_settings.debug_perf) FileLog(L"[DesktopEnhancer] Zoom settled: no refresh (%d icons read from the shell)", g_settleMisses);
        return;
    }
    // The refresh itself can bounce the size once: no second refresh for it,
    // unless a wheel step came after the last one (a new zoom).
    bool wheelSince = g_lastUserZoomTick && (int)(g_lastUserZoomTick - g_lastZoomRefreshTick) > 0;
    HWND shellView = GetParent(hwnd);
    if (!shellView || (g_lastZoomRefreshTick && GetTickCount() - g_lastZoomRefreshTick < 3000 && !wheelSince)) {
        g_zoomListSuspect = false;              // no refresh: the list is trusted as it is
        return;
    }
    g_lastZoomRefreshTick = GetTickCount();
    g_repairSinceWheel = true;
    FileLog(L"[DesktopEnhancer] Zoom settled: refreshing the desktop (F5)");
    g_zoomRefreshPostedMs = NowMs();
    g_zoomListSuspect = false;
    PostMessageW(shellView, WM_COMMAND, 28931 /* refresh */, 0);
}
// The suspect list needs the refresh after all (an item drawn without its
// image when the zoom settles): soon, never under a drag.
static const UINT_PTR kZoomRefreshAfterDragTimer = 0x200C;   // 0x200A is the frame timer
static void RequestZoomRefresh(HWND lv, const wchar_t* why);
static void CALLBACK ZoomRefreshAfterDragTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    RequestZoomRefresh(hwnd, L"after a drag");
}
static void RequestZoomRefresh(HWND lv, const wchar_t* why) {
    if (!g_zoomListSuspect || g_zoomRefreshPending || !lv) return;
    if (g_liftShown) {                      // not under a drag: the refresh lays the items out again
        SetTimer(lv, kZoomRefreshAfterDragTimer, 500, ZoomRefreshAfterDragTimerProc);
        return;
    }
    if (g_settings.debug_perf) FileLog(L"[DesktopEnhancer] Zoom: refresh after all (%s)", why);
    g_forceZoomRefresh = true;
    g_zoomRefreshPending = true;
    SetTimer(lv, kZoomRefreshTimer, 150, ZoomRefreshTimerProc);
}
static void StartZoomSettle(HWND hwndLV) {
    g_fastIcons.clear();
    // The icon of an item by its number is known only for the numbering of
    // now: the shell renumbers the items without a message (a drop, the view
    // it rebuilds), so a number from the last visit to this size can be
    // another item. The first paint of the zoom finds each item by its name.
    g_indexIdentity.clear();
    g_settleNameHits = g_settleIndexHits = g_settleMisses = 0;
    g_blankRetries = 0;
    g_zoomRefreshPending = true;
    g_zoomListSuspect = true;
    g_forceZoomRefresh = false;
    { int total = 0; g_blankBeforeZoom = CountBlankItems(hwndLV, &total); }
    SetTimer(hwndLV, kZoomRefreshTimer, 700, ZoomRefreshTimerProc);
    double total = 0;
    for (size_t k = 0; k < ARRAYSIZE(kZoomSettleDelays); k++) total += kZoomSettleDelays[k];
    g_zoomSettleUntil = NowMs() + total + 300;
    g_zoomSettleStep = 0;
    SetTimer(hwndLV, kZoomSettleTimer, kZoomSettleDelays[0], ZoomSettleTimerProc);
}

static HBITMAP CreatePremultipliedDib(int w, int h, const DWORD* pixels) {
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (bmp && bits) memcpy(bits, pixels, (size_t)w * (size_t)h * sizeof(DWORD));
    return bmp;
}

// Reused square bitmaps for the drawings made on every frame of an animation
// (tilt, spin, light, the darkness of a tilted icon), so a frame allocates
// nothing. Paint thread only. 0: tilted icon, 1: tilted icon without the
// transparent color, 2: light, 3: darkness of a tilted icon.
struct ScratchDibSlot { HBITMAP bmp = nullptr; DWORD* bits = nullptr; int side = 0; };
static ScratchDibSlot g_scratchDibs[4];
static HBITMAP ScratchDib(int slot, int side, DWORD** bits) {
    ScratchDibSlot& d = g_scratchDibs[slot];
    if (!d.bmp || d.side != side) {
        if (d.bmp) DeleteObject(d.bmp);
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = side;
        bi.bmiHeader.biHeight = -side;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* b = nullptr;
        d.bmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &b, NULL, 0);
        d.bits = (DWORD*)b;
        d.side = d.bmp ? side : 0;
    } else {
        GdiFlush();                         // the last blit of this bitmap is done
    }
    *bits = d.bits;
    return d.bits ? d.bmp : nullptr;
}
static void FreeScratchDibs() {
    for (auto& d : g_scratchDibs) {
        if (d.bmp) DeleteObject(d.bmp);
        d = ScratchDibSlot();
    }
}

// The icon of a desktop item read from its own file (the IconFile of a .url,
// the icon of an .exe, ...), at 256 px. The image list of the shell comes from
// the icon cache of Windows, which sometimes keeps a small old image for a
// file (the known cache bug); the file itself has the large image.
static bool ExtractSourcePixels(int index, PixelBuffer* out) {
    static const GUID kIIDExtractIconW = { 0x000214FA, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
    if (index < 0 || !g_hwndListView) return false;
    // The item is found by its name among the items of the desktop (the
    // desktop folder merges the Desktop of the user and the public one).
    WCHAR lvName[260] = {};
    LVITEMW it = {};
    it.pszText = lvName;
    it.cchTextMax = ARRAYSIZE(lvName);
    SendMessageW(g_hwndListView, LVM_GETITEMTEXTW, (WPARAM)index, (LPARAM)&it);
    if (!lvName[0]) return false;
    IShellFolder* desk = nullptr;
    if (FAILED(SHGetDesktopFolder(&desk)) || !desk) return false;
    bool ok = false;
    int stage = 1;
    IEnumIDList* en = nullptr;
    if (SUCCEEDED(desk->EnumObjects(NULL, SHCONTF_FOLDERS | SHCONTF_NONFOLDERS | SHCONTF_INCLUDEHIDDEN, &en)) && en) {
        stage = 2;
        PITEMID_CHILD pidl = nullptr;
        while (!ok && en->Next(1, &pidl, NULL) == S_OK) {
            STRRET sr = {};
            WCHAR name[260] = {};
            bool same = SUCCEEDED(desk->GetDisplayNameOf(pidl, SHGDN_NORMAL, &sr)) &&
                        SUCCEEDED(StrRetToBufW(&sr, pidl, name, ARRAYSIZE(name))) &&
                        wcscmp(name, lvName) == 0;
            if (same) {
                stage = 3;
                IExtractIconW* ei = nullptr;
                LPCITEMIDLIST child = pidl;
                if (SUCCEEDED(desk->GetUIObjectOf(NULL, 1, &child, kIIDExtractIconW, NULL, (void**)&ei)) && ei) {
                    stage = 4;
                    WCHAR loc[MAX_PATH] = {};
                    int iconIndex = 0;
                    UINT flags = 0;
                    if (SUCCEEDED(ei->GetIconLocation(GIL_FORSHELL, loc, MAX_PATH, &iconIndex, &flags)) && loc[0]) {
                        stage = 5;
                        HICON big = nullptr;
                        // A .url gives its IconFile as a file:/// URL.
                        if (_wcsnicmp(loc, L"file:", 5) == 0) {
                            WCHAR path[MAX_PATH] = {};
                            DWORD len = MAX_PATH;
                            if (SUCCEEDED(PathCreateFromUrlW(loc, path, &len, 0))) {
                                wcscpy_s(loc, path);
                                flags &= ~GIL_NOTFILENAME;
                                SHDefExtractIconW(loc, iconIndex, 0, &big, NULL, MAKELONG(256, 16));
                            }
                        }
                        HRESULT hr = big ? S_OK : ei->Extract(loc, (UINT)iconIndex, &big, NULL, MAKELONG(256, 16));
                        if (hr != S_OK || !big) {
                            if (big) { DestroyIcon(big); big = nullptr; }
                            if (!(flags & GIL_NOTFILENAME)) {
                                SHDefExtractIconW(loc, iconIndex, 0, &big, NULL, MAKELONG(256, 16));
                            }
                        }
                        if (big) {
                            ok = ReadIconPixels(big, out);
                            DestroyIcon(big);
                        }
                        FileLog(L"[DesktopEnhancer] Source icon of item %d: %s,%d -> %dx%d %s",
                                index, loc, iconIndex, ok ? out->w : 0, ok ? out->h : 0, ok ? L"read" : L"FAILED");
                    }
                    ei->Release();
                }
            }
            CoTaskMemFree(pidl);
            pidl = nullptr;
            if (same) break;
        }
        en->Release();
    }
    desk->Release();
    if (stage < 5) FileLog(L"[DesktopEnhancer] Source icon of item %d: stopped at stage %d", index, stage);
    return ok;
}

// ---------------------------------------------------------------------------
// Colors: transparent color, main color of an image, accent, wallpaper
// ---------------------------------------------------------------------------
static thread_local bool t_suppressKey = false;   // render the icon without the transparent color
static bool ColorKeyActive() {
    if (t_suppressKey) return false;
    return g_settings.color_key_mode == 1 || (g_settings.color_key_mode == 2 && g_isDimmed.load());
}

// Pixels near the key color lose their opacity: fully transparent within the
// tolerance, back to opaque over the soft edge. Distances are RGB distances
// as a percentage of black to white.
static void ApplyColorKey(PixelBuffer& pb) {
    const float full = 441.67f;
    float tol = full * (float)g_settings.color_key_tolerance / 100.0f;
    float soft = full * (float)g_settings.color_key_softness / 100.0f;
    float strength = (float)g_settings.color_key_strength / 100.0f;
    int kr = GetRValue(g_settings.color_key_color), kg = GetGValue(g_settings.color_key_color), kb = GetBValue(g_settings.color_key_color);
    for (size_t k = 0; k < pb.px.size(); k++) {
        DWORD p = pb.px[k];
        DWORD a = p >> 24;
        if (!a) continue;
        int r = (int)(((p >> 16) & 0xFF) * 255 / a), g = (int)(((p >> 8) & 0xFF) * 255 / a), b = (int)((p & 0xFF) * 255 / a);
        float dr = (float)(r - kr), dg = (float)(g - kg), db = (float)(b - kb);
        float d = sqrtf(dr * dr + dg * dg + db * db);
        float f;
        if (d <= tol) f = 0.0f;
        else if (soft > 0.0f && d < tol + soft) f = (d - tol) / soft;
        else continue;
        f = 1.0f - strength * (1.0f - f);   // strength 0.5: the color is half transparent
        DWORD na = (DWORD)((float)a * f + 0.5f);
        if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255;
        pb.px[k] = (na << 24) | ((DWORD)(r * na / 255) << 16) | ((DWORD)(g * na / 255) << 8) | (DWORD)(b * na / 255);
    }
}

// The main color of an image: the hue with the most saturated, bright pixels,
// as the average of those pixels, brightened so a halo of it is visible.
static COLORREF RotateHue(COLORREF c, double degrees) {
    double r = GetRValue(c) / 255.0, g = GetGValue(c) / 255.0, b = GetBValue(c) / 255.0;
    double mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b)), d = mx - mn;
    double h = 0;
    if (d > 0) {
        if (mx == r) h = fmod((g - b) / d, 6.0);
        else if (mx == g) h = (b - r) / d + 2.0;
        else h = (r - g) / d + 4.0;
        h *= 60.0;
        if (h < 0) h += 360.0;
    }
    double sat = mx > 0 ? d / mx : 0, v = mx;
    if (sat < 0.35) sat = 0.35;
    h = fmod(h + degrees, 360.0);
    double cc = v * sat, x = cc * (1 - fabs(fmod(h / 60.0, 2.0) - 1)), m = v - cc;
    double rr = 0, gg = 0, bb = 0;
    if (h < 60) { rr = cc; gg = x; } else if (h < 120) { rr = x; gg = cc; } else if (h < 180) { gg = cc; bb = x; }
    else if (h < 240) { gg = x; bb = cc; } else if (h < 300) { rr = x; bb = cc; } else { rr = cc; bb = x; }
    return RGB((int)((rr + m) * 255 + 0.5), (int)((gg + m) * 255 + 0.5), (int)((bb + m) * 255 + 0.5));
}

static COLORREF DominantColor(const PixelBuffer& pb, COLORREF* second = nullptr) {
    const int kBins = 24;
    double w[kBins] = {}, sr[kBins] = {}, sg[kBins] = {}, sb[kBins] = {};
    double ar = 0, ag = 0, ab = 0, aw = 0;
    size_t n = pb.px.size();
    size_t step = n > 16384 ? n / 16384 : 1;
    for (size_t k = 0; k < n; k += step) {
        DWORD p = pb.px[k];
        DWORD a = p >> 24;
        if (a < 128) continue;
        double r = (double)((p >> 16) & 0xFF) * 255.0 / a / 255.0;
        double g = (double)((p >> 8) & 0xFF) * 255.0 / a / 255.0;
        double b = (double)(p & 0xFF) * 255.0 / a / 255.0;
        double mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b));
        ar += r; ag += g; ab += b; aw += 1;
        if (mx < 0.15) continue;
        double sat = mx > 0 ? (mx - mn) / mx : 0;
        double weight = sat * mx;
        if (weight < 0.05) continue;
        double h;
        double c = mx - mn;
        if (c <= 0) continue;
        if (mx == r) h = fmod((g - b) / c, 6.0);
        else if (mx == g) h = (b - r) / c + 2.0;
        else h = (r - g) / c + 4.0;
        if (h < 0) h += 6.0;
        int bin = (int)(h / 6.0 * kBins) % kBins;
        w[bin] += weight; sr[bin] += r * weight; sg[bin] += g * weight; sb[bin] += b * weight;
    }
    int best = -1;
    for (int i = 0; i < kBins; i++) if (w[i] > 0 && (best < 0 || w[i] > w[best])) best = i;
    auto to8b = [](double v) { int i = (int)(v * 255.0 + 0.5); return i < 0 ? 0 : (i > 255 ? 255 : i); };
    auto bright = [&](double r, double g, double b) {
        double mx = std::max(r, std::max(g, b));
        if (mx > 0 && mx < 0.75) { double f = 0.75 / mx; r *= f; g *= f; b *= f; }
        return RGB(to8b(r), to8b(g), to8b(b));
    };
    int best2 = -1;
    if (second && best >= 0) {
        for (int i = 0; i < kBins; i++) {
            int dist = abs(i - best);
            if (dist > kBins / 2) dist = kBins - dist;
            if (dist < 4 || w[i] <= 0.5) continue;      // another hue (60 degrees away or more)
            if (best2 < 0 || w[i] > w[best2]) best2 = i;
        }
    }
    double r, g, b;
    if (best >= 0 && w[best] > 0.5) { r = sr[best] / w[best]; g = sg[best] / w[best]; b = sb[best] / w[best]; }
    else if (aw > 0) { r = ar / aw; g = ag / aw; b = ab / aw; }
    else return CLR_INVALID;
    if (second) {
        *second = best2 >= 0 ? bright(sr[best2] / w[best2], sg[best2] / w[best2], sb[best2] / w[best2])
                             : RotateHue(bright(r, g, b), 150.0);
    }
    double mx = std::max(r, std::max(g, b));
    if (mx > 0 && mx < 0.75) { double f = 0.75 / mx; r *= f; g *= f; b *= f; }
    auto to8 = [](double v) { int i = (int)(v * 255.0 + 0.5); return i < 0 ? 0 : (i > 255 ? 255 : i); };
    return RGB(to8(r), to8(g), to8(b));
}

// The main color of each item, by item index, from its rendered icon.
static std::vector<COLORREF> g_itemColors;
static COLORREF ItemColor(int index) {
    if (index < 0 || index >= (int)g_itemColors.size()) return CLR_INVALID;
    return g_itemColors[(size_t)index];
}
static void SetItemColor(int index, COLORREF c) {
    if (index < 0 || index > 4096) return;
    if (index >= (int)g_itemColors.size()) g_itemColors.resize((size_t)index + 1, CLR_INVALID);
    g_itemColors[(size_t)index] = c;
}

// The accent color of Windows (DWM AccentColor, 0xAABBGGRR), else the
// highlight color.
static COLORREF AccentColor() {
    DWORD v = 0, size = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                     RRF_RT_REG_DWORD, NULL, &v, &size) == ERROR_SUCCESS) {
        return (COLORREF)(v & 0x00FFFFFF);
    }
    return GetSysColor(COLOR_HIGHLIGHT);
}

// The wallpaper of Windows read small (64 px wide) through WIC.
static bool LoadImageSmall(const wchar_t* path, int width, PixelBuffer* out) {
    IWICImagingFactory* f = nullptr;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory, (void**)&f)) || !f) return false;
    bool ok = false;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* fr = nullptr;
    IWICBitmapScaler* sc = nullptr;
    IWICFormatConverter* cv = nullptr;
    UINT w = 0, h = 0;
    if (SUCCEEDED(f->CreateDecoderFromFilename(path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec)) &&
        SUCCEEDED(dec->GetFrame(0, &fr)) && SUCCEEDED(fr->GetSize(&w, &h)) && w && h) {
        UINT tw = (UINT)width, th = (UINT)((double)h * width / w);
        if (th < 1) th = 1;
        if (SUCCEEDED(f->CreateBitmapScaler(&sc)) && SUCCEEDED(sc->Initialize(fr, tw, th, WICBitmapInterpolationModeFant)) &&
            SUCCEEDED(f->CreateFormatConverter(&cv)) &&
            SUCCEEDED(cv->Initialize(sc, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0, WICBitmapPaletteTypeCustom))) {
            out->w = (int)tw;
            out->h = (int)th;
            out->px.assign((size_t)tw * th, 0);
            ok = SUCCEEDED(cv->CopyPixels(NULL, tw * 4, tw * th * 4, (BYTE*)out->px.data()));
        }
    }
    if (cv) cv->Release();
    if (sc) sc->Release();
    if (fr) fr->Release();
    if (dec) dec->Release();
    f->Release();
    return ok;
}

// The main color of the Windows wallpaper (Wallpaper Engine saves a picture of
// the animated wallpaper as the Windows wallpaper). The file is checked at
// most every 5 s and read again when it changes.
static COLORREF g_wallColor = CLR_INVALID;
static COLORREF g_wallColor2 = CLR_INVALID;
static std::wstring g_wallPath;
static FILETIME g_wallTime = {};
static DWORD g_wallCheckTick = 0;
static COLORREF WallpaperColor() {
    DWORD now = GetTickCount();
    if (g_wallCheckTick && now - g_wallCheckTick < 5000) return g_wallColor;
    g_wallCheckTick = now;
    wchar_t path[MAX_PATH] = {};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, path, 0) || !path[0]) return g_wallColor;
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &fa)) return g_wallColor;
    if (g_wallColor != CLR_INVALID && g_wallPath == path && CompareFileTime(&fa.ftLastWriteTime, &g_wallTime) == 0) return g_wallColor;
    PixelBuffer pb;
    if (LoadImageSmall(path, 64, &pb)) {
        COLORREF old2 = g_wallColor2;
        g_wallColor = DominantColor(pb, &g_wallColor2);
        FileLog(L"[DesktopEnhancer] Wallpaper colors %06X / %06X from %s", (unsigned)g_wallColor, (unsigned)g_wallColor2, path);
        if (g_settings.tint_mode == 2 && old2 != g_wallColor2 && old2 != CLR_INVALID) {
            g_renderGeneration++;               // the icons take the new tint
            if (g_hwndListView) InvalidateRect(g_hwndListView, NULL, FALSE);
        }
    } else {
        FileLog(L"[DesktopEnhancer] Wallpaper color: could not read %s", path);
    }
    g_wallPath = path;
    g_wallTime = fa.ftLastWriteTime;
    return g_wallColor;
}

// Black in the dark theme of Windows (apps), white in the light theme. The
// registry is read at most every 2 s.
static COLORREF ThemeBaseColor() {
    static DWORD s_tick = 0;
    static COLORREF s_color = RGB(0, 0, 0);
    DWORD now = GetTickCount();
    if (s_tick && now - s_tick < 2000) return s_color;
    s_tick = now;
    DWORD v = 0, size = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, NULL, &v, &size) == ERROR_SUCCESS) {
        s_color = v ? RGB(255, 255, 255) : RGB(0, 0, 0);
    }
    return s_color;
}

static COLORREF MixColor(COLORREF a, COLORREF b, int percentB) {
    return RGB((GetRValue(a) * (100 - percentB) + GetRValue(b) * percentB) / 100,
               (GetGValue(a) * (100 - percentB) + GetGValue(b) * percentB) / 100,
               (GetBValue(a) * (100 - percentB) + GetBValue(b) * percentB) / 100);
}

// The tint color of the icons, CLR_INVALID when the tint is off.
static COLORREF TintColor() {
    if (g_settings.tint_mode == 0 || g_settings.tint_strength <= 0) return CLR_INVALID;
    if (g_settings.tint_mode == 1) return g_settings.tint_color;
    WallpaperColor();
    return g_wallColor2;
}

// The tint keeps the brightness of each pixel and moves its color toward the
// tint color by the strength.
static void ApplyTint(PixelBuffer& pb, COLORREF tint) {
    float s = (float)g_settings.tint_strength / 100.0f;
    float tr = GetRValue(tint), tg = GetGValue(tint), tb = GetBValue(tint);
    float tl = 0.299f * tr + 0.587f * tg + 0.114f * tb;
    if (tl < 1.0f) tl = 1.0f;
    for (size_t k = 0; k < pb.px.size(); k++) {
        DWORD p = pb.px[k];
        DWORD a = p >> 24;
        if (!a) continue;
        float r = (float)((p >> 16) & 0xFF) * 255.0f / a, g = (float)((p >> 8) & 0xFF) * 255.0f / a, b = (float)(p & 0xFF) * 255.0f / a;
        float l = (0.299f * r + 0.587f * g + 0.114f * b) / tl;
        float cr = tr * l, cg = tg * l, cb = tb * l;
        r += (cr - r) * s; g += (cg - g) * s; b += (cb - b) * s;
        auto c8 = [&](float v) { int i = (int)(v * a / 255.0f + 0.5f); return (DWORD)(i < 0 ? 0 : (i > (int)a ? (int)a : i)); };
        pb.px[k] = (a << 24) | (c8(r) << 16) | (c8(g) << 8) | c8(b);
    }
}

// A brighter, more vivid color: the largest channel goes to full, then part of
// the way to white.
static COLORREF Brighten(COLORREF c, int percent) {
    if (percent <= 0) return c;
    int r = GetRValue(c), g = GetGValue(c), b = GetBValue(c);
    int mx = std::max(r, std::max(g, b));
    float k = (float)percent / 100.0f;
    if (mx > 0) {
        float f = 1.0f + (255.0f / mx - 1.0f) * k;
        r = (int)(r * f); g = (int)(g * f); b = (int)(b * f);
    }
    float wmix = 0.35f * k;
    r = (int)(r + (255 - r) * wmix); g = (int)(g + (255 - g) * wmix); b = (int)(b + (255 - b) * wmix);
    return RGB(r > 255 ? 255 : r, g > 255 ? 255 : g, b > 255 ? 255 : b);
}

static COLORREF HaloSelectionColor() {
    COLORREF c = CLR_INVALID;
    switch (g_settings.halo_color_mode) {
        case 1: c = g_settings.halo_custom_color; break;
        case 2: c = ItemColor(t_currentItemIndex); break;
        case 3: c = WallpaperColor(); break;
        default: break;
    }
    return Brighten(c == CLR_INVALID ? AccentColor() : c, g_settings.halo_brightness);
}

static void AddToIconCache(unsigned long long key, int side, HBITMAP bmp, COLORREF color) {
    if (g_iconCache.size() >= kIconCacheMax) {
        size_t oldest = 0;
        for (size_t k = 1; k < g_iconCache.size(); k++) {
            if (g_iconCache[k].lastUse < g_iconCache[oldest].lastUse) oldest = k;
        }
        DeleteObject(g_iconCache[oldest].bmp);
        if (g_iconCache[oldest].shade) DeleteObject(g_iconCache[oldest].shade);
        g_iconCache.erase(g_iconCache.begin() + (long long)oldest);
    }
    CachedIcon ci;
    ci.key = key;
    ci.bmp = bmp;
    ci.side = side;
    ci.lastUse = ++g_iconCacheClock;
    ci.color = color;
    g_iconCache.push_back(ci);
}

static CachedIcon* FindCachedIcon(unsigned long long key, int side) {
    for (size_t k = 0; k < g_iconCache.size(); k++) {
        if (g_iconCache[k].key == key && g_iconCache[k].side == side) return &g_iconCache[k];
    }
    return nullptr;
}

static std::wstring IdentityKey(const std::wstring& name, int side, unsigned long long variant) {
    return name + L'\x1f' + std::to_wstring(side) + L'\x1f' + std::to_wstring(variant);
}
// The look of a finished icon besides its side (as in the key of the cache).
static unsigned long long IconVariant(COLORREF tint) {
    unsigned long long v = t_suppressKey ? 1ULL : 0ULL;
    if (ColorKeyActive()) v |= 2ULL;
    if (tint != CLR_INVALID) v ^= 0x9E3779B97F4A7C15ULL * ((unsigned long long)tint + 1);
    return v;
}

// The disk file of one side: the settings that change the pixels are in its name.
static const UINT kIconCacheFormat = 4;
static unsigned IconCacheSignature() {
    unsigned long long h = 1469598103934665603ULL;
    auto mix = [&](unsigned long long v) { h ^= v; h *= 1099511628211ULL; };
    mix(kIconCacheFormat);
    mix((unsigned)g_settings.corner_radius);
    mix(g_settings.fix_small_icon_bug ? 1 : 0);
    mix((unsigned)g_settings.color_key_color);       // what the transparent color does
    mix((unsigned)g_settings.color_key_tolerance);
    mix((unsigned)g_settings.color_key_softness);
    mix((unsigned)g_settings.color_key_strength);
    mix((unsigned)g_settings.tint_strength);
    return (unsigned)(h ^ (h >> 32));
}
static bool IconCachePath(int side, WCHAR* out, size_t chars) {
    WCHAR dir[MAX_PATH] = {};
    size_t n = Wh_GetModStoragePath(dir, ARRAYSIZE(dir));
    if (n == 0 || n >= ARRAYSIZE(dir)) return false;
    CreateDirectoryW(dir, NULL);
    WCHAR sub[MAX_PATH] = {};
    if (swprintf_s(sub, L"%s\\icon_cache", dir) <= 0) return false;
    CreateDirectoryW(sub, NULL);
    return swprintf_s(out, chars, L"%s\\%08X_%d.bin", sub, IconCacheSignature(), side) > 0;
}

// The disk cache keeps the sides used last (read or saved), those of the
// current settings first: at most kDiskSidesMax files and kDiskBytesMax bytes,
// but always the two first (a side at 4K is over 20 MB). A file of other
// settings or of an old format ages out after them.
static const size_t kDiskSidesMax = 6;
static const unsigned long long kDiskBytesMax = 64ULL << 20;
static void PruneIconCache() {
    WCHAR dir[MAX_PATH] = {}, pat[MAX_PATH * 2] = {};
    size_t n = Wh_GetModStoragePath(dir, ARRAYSIZE(dir));
    if (n == 0 || n >= ARRAYSIZE(dir) || swprintf_s(pat, L"%s\\icon_cache\\*.bin*", dir) <= 0) return;   // pat: 2 x MAX_PATH
    struct DiskFile { std::wstring name; unsigned long long time, size; bool bin, current; };
    WCHAR sig[16] = {};
    swprintf_s(sig, L"%08X_", IconCacheSignature());
    std::vector<DiskFile> files;
    WIN32_FIND_DATAW fd = {};
    HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        size_t len = wcslen(fd.cFileName);
        bool bin = len > 4 && _wcsicmp(fd.cFileName + len - 4, L".bin") == 0;
        bool tmp = len > 8 && _wcsicmp(fd.cFileName + len - 8, L".bin.tmp") == 0;   // a save that did not finish
        if ((!bin && !tmp) || len > 40) continue;     // only names of the cache (XXXXXXXX_<side>.bin)
        files.push_back(DiskFile{ fd.cFileName,
                                  ((unsigned long long)fd.ftLastWriteTime.dwHighDateTime << 32) | fd.ftLastWriteTime.dwLowDateTime,
                                  ((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow, bin,
                                  _wcsnicmp(fd.cFileName, sig, 9) == 0 });
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    std::sort(files.begin(), files.end(), [](const DiskFile& a, const DiskFile& b) {
        return a.current != b.current ? a.current : a.time > b.time;
    });
    size_t kept = 0, removed = 0;
    unsigned long long bytes = 0, freed = 0;
    for (const DiskFile& f : files) {
        if (f.bin && kept < kDiskSidesMax && (kept < 2 || bytes + f.size <= kDiskBytesMax)) {
            kept++;
            bytes += f.size;
            continue;
        }
        WCHAR path[MAX_PATH * 2] = {};
        if (swprintf_s(path, L"%s\\icon_cache\\%s", dir, f.name.c_str()) > 0 && DeleteFileW(path)) {
            removed++;
            freed += f.size;
        }
    }
    if (removed) {
        FileLog(L"[DesktopEnhancer] Icon cache: %u file(s) removed (%u KB), %u kept (%u KB)", (unsigned)removed,
                (unsigned)(freed / 1024), (unsigned)kept, (unsigned)(bytes / 1024));
    }
}

static const UINT_PTR kIconSaveTimer = 0x2007;
static void SaveIconSide(int side) {
    WCHAR path[MAX_PATH] = {}, tmp[MAX_PATH] = {};
    if (!IconCachePath(side, path, ARRAYSIZE(path)) || swprintf_s(tmp, L"%s.tmp", path) <= 0) return;
    std::vector<BYTE> out;
    auto put = [&](const void* p, size_t n) { out.insert(out.end(), (const BYTE*)p, (const BYTE*)p + n); };
    UINT head[3] = { 0x32434944u /* DIC2 */, (UINT)side, 0 };
    put(head, sizeof(head));
    UINT count = 0;
    GdiFlush();
    for (auto& kv : g_iconIdentity) {
        const IconIdentity& id = kv.second;
        if (id.side != side || id.name.size() > 260) continue;
        CachedIcon* c = FindCachedIcon(id.key, side);
        DIBSECTION ds = {};
        if (!c || GetObjectW(c->bmp, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits ||
            ds.dsBm.bmWidth != side || abs(ds.dsBm.bmHeight) != side) continue;
        unsigned short len = (unsigned short)id.name.size();
        put(&len, sizeof(len));
        put(id.name.data(), len * sizeof(WCHAR));
        put(&id.variant, sizeof(id.variant));
        put(&id.key, sizeof(id.key));
        DWORD color = (DWORD)c->color;
        put(&color, sizeof(color));
        put(ds.dsBm.bmBits, (size_t)side * (size_t)side * 4);
        count++;
    }
    memcpy(out.data() + 8, &count, sizeof(count));
    HANDLE f = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD wrote = 0;
    BOOL ok = WriteFile(f, out.data(), (DWORD)out.size(), &wrote, NULL) && wrote == out.size();
    CloseHandle(f);
    if (ok) ok = MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING);
    if (!ok) DeleteFileW(tmp);
    FileLog(L"[DesktopEnhancer] Icon cache: side %d, %u icons saved (%u KB)%s", side, count,
            (unsigned)(out.size() / 1024), ok ? L"" : L" FAILED");
}
static void CALLBACK IconSaveTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    if (NowMs() < g_zoomSettleUntil) { SetTimer(hwnd, id, 2000, IconSaveTimerProc); return; }
    for (int side : g_diskDirtySides) SaveIconSide(side);
    g_diskDirtySides.clear();
    PruneIconCache();
}
static void IdentityPut(const std::wstring& name, int side, unsigned long long variant, unsigned long long key) {
    IconIdentity& id = g_iconIdentity[IdentityKey(name, side, variant)];
    if (id.key == key && id.side == side && id.variant == variant) return;
    id = IconIdentity{ name, side, variant, key };
    if (std::find(g_diskDirtySides.begin(), g_diskDirtySides.end(), side) == g_diskDirtySides.end()) {
        g_diskDirtySides.push_back(side);
    }
    if (g_hwndListView) SetTimer(g_hwndListView, kIconSaveTimer, 4000, IconSaveTimerProc);
}

static void EnsureDiskSide(int side) {
    if (std::find(g_diskLoadedSides.begin(), g_diskLoadedSides.end(), side) != g_diskLoadedSides.end()) return;
    g_diskLoadedSides.push_back(side);
    WCHAR path[MAX_PATH] = {};
    if (!IconCachePath(side, path, ARRAYSIZE(path))) return;
    HANDLE f = CreateFileW(path, GENERIC_READ | FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f != INVALID_HANDLE_VALUE) {
        FILETIME used = {};
        GetSystemTimeAsFileTime(&used);
        SetFileTime(f, NULL, NULL, &used);             // read now: one of the sides used last
    } else {
        f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    }
    // Once a session, after this side is marked (and open): never the side about to be read.
    static bool s_pruned = false;
    if (!s_pruned) { s_pruned = true; PruneIconCache(); }
    if (f == INVALID_HANDLE_VALUE) return;
    double t0 = NowMs();
    LARGE_INTEGER size = {};
    std::vector<BYTE> in;
    if (GetFileSizeEx(f, &size) && size.QuadPart > 12 && size.QuadPart < (64LL << 20)) {
        in.resize((size_t)size.QuadPart);
        DWORD got = 0;
        if (!ReadFile(f, in.data(), (DWORD)in.size(), &got, NULL) || got != in.size()) in.clear();
    }
    CloseHandle(f);
    size_t at = 12, loaded = 0;
    UINT head[3] = {};
    if (in.size() >= 12) memcpy(head, in.data(), 12);
    if (head[0] != 0x32434944u || (int)head[1] != side) return;
    const size_t px = (size_t)side * (size_t)side * 4;
    for (UINT e = 0; e < head[2]; e++) {
        unsigned short len = 0;
        if (at + 2 > in.size()) break;
        memcpy(&len, in.data() + at, 2); at += 2;
        if (len > 260 || at + len * 2 + 20 + px > in.size()) break;
        std::wstring name((const WCHAR*)(in.data() + at), len); at += len * 2;
        unsigned long long variant = 0; memcpy(&variant, in.data() + at, 8); at += 8;
        unsigned long long key = 0; memcpy(&key, in.data() + at, 8); at += 8;
        DWORD color = 0; memcpy(&color, in.data() + at, 4); at += 4;
        const DWORD* pixels = (const DWORD*)(in.data() + at); at += px;
        if (!FindCachedIcon(key, side)) {
            HBITMAP bmp = CreatePremultipliedDib(side, side, pixels);
            if (!bmp) break;
            AddToIconCache(key, side, bmp, (COLORREF)color);
        }
        g_iconIdentity[IdentityKey(name, side, variant)] = IconIdentity{ name, side, variant, key };
        loaded++;
    }
    FileLog(L"[DesktopEnhancer] Icon cache: side %d, %u icons read from disk in %.1f ms", side, (unsigned)loaded, NowMs() - t0);
}

// The finished icon of an image list entry, side x side with rounded corners.
static thread_local bool t_inOverlayDraw = false;

static HBITMAP GetRenderedIconInner(IImageList* pil, int index, int side) {
    int gen = g_renderGeneration.load();
    if (gen != g_iconCacheGeneration) {
        ClearIconCache();
        g_iconCacheGeneration = gen;
    }
    double now = NowMs();
    const bool plain = g_hwndListView && t_currentItemIndex >= 0;     // the item is known by its name
    const unsigned long long variant = IconVariant(TintColor());
    const bool settling = now < g_zoomSettleUntil || g_zoomListSuspect;
    std::wstring itemName;
    bool haveName = false;
    if (plain) {
        EnsureDiskSide(side);
        if (settling) {
            unsigned long long found = 0;
            bool have = false;
            {
                auto it = g_indexIdentity.find(IndexIdentityKey(t_currentItemIndex, side, variant));
                if (it != g_indexIdentity.end()) { found = it->second; have = true; g_settleIndexHits++; }
            }
            if (!have) {
                haveName = GetDesktopItemName(g_hwndListView, t_currentItemIndex, &itemName) && !itemName.empty();
                if (haveName) {
                    auto it = g_iconIdentity.find(IdentityKey(itemName, side, variant));
                    if (it != g_iconIdentity.end()) { found = it->second.key; have = true; g_settleNameHits++; }
                }
            }
            if (have) {
                if (CachedIcon* c = FindCachedIcon(found, side)) {
                    c->lastUse = ++g_iconCacheClock;
                    if (haveName) g_indexIdentity[IndexIdentityKey(t_currentItemIndex, side, variant)] = found;
                    return c->bmp;
                }
            }
            // The icon without the transparent color (the focus reveal) is
            // left out until the list settles: no read of the suspect list.
            if (t_suppressKey && g_zoomListSuspect) { t_diagReason = 11; return nullptr; }
            g_settleMisses++;
        }
    }
    // A key read from a sound list is the icon of the item at this side: not
    // while the list is suspect or its refresh is due, nor in the first
    // 600 ms of that refresh (it empties and fills the list again).
    const bool listSound = !g_zoomListSuspect && !g_zoomRefreshPending &&
                           (now >= g_zoomSettleUntil || now - g_zoomRefreshPostedMs >= 600.0);
    auto rememberName = [&](unsigned long long key) {
        if (!plain || !listSound) return;
        if (!haveName) haveName = GetDesktopItemName(g_hwndListView, t_currentItemIndex, &itemName) && !itemName.empty();
        if (haveName) IdentityPut(itemName, side, variant, key);
        g_indexIdentity[IndexIdentityKey(t_currentItemIndex, side, variant)] = key;
    };
    int fastIndex = t_suppressKey ? (index | 0x40000000) : index;   // the version without the key
    FastIconEntry* fast = nullptr;
    for (size_t k = 0; k < g_fastIcons.size(); k++) {
        FastIconEntry& e = g_fastIcons[k];
        if (e.pil == pil && e.index == fastIndex && e.side == side) { fast = &e; break; }
    }
    if (fast && !settling && now - fast->validatedMs < kFastIconTrustMs) {
        for (size_t k = 0; k < g_iconCache.size(); k++) {
            if (g_iconCache[k].key == fast->key && g_iconCache[k].side == side) {
                g_iconCache[k].lastUse = ++g_iconCacheClock;
                return g_iconCache[k].bmp;
            }
        }
    }
    auto remember = [&](unsigned long long key) {
        if (fast) {
            fast->key = key;
            fast->validatedMs = now;
        } else {
            if (g_fastIcons.size() >= kIconCacheMax) g_fastIcons.erase(g_fastIcons.begin());
            g_fastIcons.push_back(FastIconEntry{ pil, fastIndex, side, key, now });
        }
    };

    HICON hIcon = nullptr;
    t_inOverlayDraw = true;                 // GetIcon may draw through the hooked Draw
    HRESULT hrIcon = pil->GetIcon(index, ILD_TRANSPARENT, &hIcon);
    t_inOverlayDraw = false;
    if (FAILED(hrIcon) || !hIcon) { t_diagReason = 5; return nullptr; }
    PixelBuffer pb;
    bool ok = ReadIconPixels(hIcon, &pb);
    DestroyIcon(hIcon);
    if (!ok || pb.w <= 0 || pb.h <= 0) { t_diagReason = 6; return nullptr; }
    if (IsBlankImage(pb)) {
        t_diagReason = 10;
        if (g_blankRetries < kBlankRetryMax && g_hwndListView) {
            if (g_blankRetries == 0) FileLog(L"[DesktopEnhancer] Blank image list entry (item %d): waiting for the shell", t_currentItemIndex);
            g_blankRetries++;
            SetTimer(g_hwndListView, kBlankRetryTimer, 300, BlankRetryTimerProc);
        }
        return nullptr;
    }

    int r = EffectiveRadius(side);
    unsigned long long key = HashPixels(pb, side, r, g_settings.fix_small_icon_bug);
    if (ColorKeyActive()) key ^= 0x5BD1E9955BD1E995ULL;    // the transparent color makes another image
    COLORREF tint = TintColor();
    if (tint != CLR_INVALID) key ^= 0x9E3779B97F4A7C15ULL * ((unsigned long long)tint + 1);
    for (size_t k = 0; k < g_iconCache.size(); k++) {
        if (g_iconCache[k].key == key && g_iconCache[k].side == side) {
            g_iconCache[k].lastUse = ++g_iconCacheClock;
            remember(key);
            rememberName(key);
            return g_iconCache[k].bmp;
        }
    }

    int sx = 0, sy = 0, sSide = 0;
    ArtSquare(pb, &sx, &sy, &sSide);
    if (sSide <= 0) { t_diagReason = 7; return nullptr; }
    // The art of the cached image is small (an old 48 px image inside the
    // entry, or the cache bug of Windows): the file of the item may have a
    // larger image, which is used when its art is larger.
    const PixelBuffer* use = &pb;
    PixelBuffer srcPb;
    int full = pb.w > pb.h ? pb.w : pb.h;
    // The small image of the cache bug sits on a translucent dark square with
    // a light edge (drawn by the shell), so the art is found by its opaque
    // pixels.
    int opaque = g_settings.fix_small_icon_bug ? OpaqueArtSide(pb, 240) : full;
    int art = opaque < sSide ? opaque : sSide;
    int bx = 0, by = 0, bSide = 0;
    bool bugFrame = g_settings.fix_small_icon_bug && HasCacheBugFrame(pb, &bx, &by, &bSide);
    if (g_settings.fix_small_icon_bug && art > 0 && (art * 4 < full * 3 || bugFrame)) {
        int x2 = 0, y2 = 0, s2 = 0;
        if (ExtractSourcePixels(t_currentItemIndex, &srcPb)) {
            ArtSquare(srcPb, &x2, &y2, &s2);
            if (s2 > art) { use = &srcPb; sx = x2; sy = y2; sSide = s2; }
        }
        // No larger file: at least the art without the frame of the shell.
        if (use != &srcPb && bugFrame) { sx = bx; sy = by; sSide = bSide; }
        FileLog(L"[DesktopEnhancer] Small art: item %d list image %dx%d, art %d px -> %s",
                t_currentItemIndex, pb.w, pb.h, art, use == &srcPb ? L"the file of the item" : L"kept");
    }
    COLORREF artColor = DominantColor(*use);
    PixelBuffer keyed;
    if (ColorKeyActive() || tint != CLR_INVALID) {
        keyed = *use;
        if (tint != CLR_INVALID) ApplyTint(keyed, tint);
        if (ColorKeyActive()) ApplyColorKey(keyed);
        use = &keyed;
    }
    std::vector<DWORD> outPx;
    ResampleRounded(*use, sx, sy, sSide, side, r, &outPx);
    HBITMAP bmp = CreatePremultipliedDib(side, side, outPx.data());
    if (!bmp) { t_diagReason = 8; return nullptr; }

    AddToIconCache(key, side, bmp, artColor);
    remember(key);
    rememberName(key);
    return bmp;
}

// The rendered icon, and the main color of the item for its halo.
static HBITMAP GetRenderedIcon(IImageList* pil, int index, int side) {
    HBITMAP bmp = GetRenderedIconInner(pil, index, side);
    if (bmp) {
        for (size_t k = 0; k < g_iconCache.size(); k++) {
            if (g_iconCache[k].bmp == bmp) { SetItemColor(t_currentItemIndex, g_iconCache[k].color); break; }
        }
    }
    return bmp;
}

static bool BlitPremultiplied(HDC hdc, int x, int y, int w, int h, HBITMAP bmp, BYTE constantAlpha) {
    HDC mem = CreateCompatibleDC(hdc);
    if (!mem) return false;
    HGDIOBJ old = SelectObject(mem, bmp);
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, constantAlpha, AC_SRC_ALPHA };
    BOOL ok = AlphaBlend(hdc, x, y, w, h, mem, 0, 0, w, h, bf);
    SelectObject(mem, old);
    DeleteDC(mem);
    return ok != FALSE;
}

// IImageList::Draw of the comctl32 v6 that owns the desktop ListView: the
// ListView draws its images through this method, never through the exports
// (ImageList_DrawIndirect and the others are never called for the desktop).
using IImageList_Draw_t = HRESULT(STDMETHODCALLTYPE*)(IImageList*, IMAGELISTDRAWPARAMS*);
IImageList_Draw_t Real_IImageList_Draw = nullptr;
static std::atomic<bool> g_ilDrawHooked{false};
using HimlQueryInterface_t = HRESULT(WINAPI*)(HIMAGELIST, REFIID, void**);
static HimlQueryInterface_t g_pfnHimlQI = nullptr;
// IID_IImageList is not in the libraries of the Windhawk compiler.
static const GUID kIIDImageList = { 0x46EB5926, 0x582E, 0x4017, { 0x9F, 0xDF, 0xE8, 0x99, 0x8D, 0xAA, 0x09, 0x50 } };

// The overlay of an item (the shortcut arrow, the UAC shield) over the icon,
// scaled to the image square.
static void DrawItemOverlay(IImageList* pil, UINT fStyle, HDC hdc, const RECT& rc) {
    int overlay = (int)((fStyle & ILD_OVERLAYMASK) >> 8);
    if (overlay <= 0 || !Real_IImageList_Draw) return;
    int overlayIndex = -1;
    if (FAILED(pil->GetOverlayImage(overlay, &overlayIndex)) || overlayIndex < 0) return;
    IMAGELISTDRAWPARAMS d = {};
    d.cbSize = sizeof(d);
    d.himl = (HIMAGELIST)pil;
    d.i = overlayIndex;
    d.hdcDst = hdc;
    d.x = rc.left;
    d.y = rc.top;
    d.cx = rc.right - rc.left;
    d.cy = rc.bottom - rc.top;
    d.rgbBk = CLR_NONE;
    d.rgbFg = CLR_NONE;
    d.fStyle = ILD_TRANSPARENT | ILD_SCALE;
    t_inOverlayDraw = true;
    Real_IImageList_Draw(pil, &d);
    t_inOverlayDraw = false;
}

// The IImageList of an image list, as one pointer to compare (QueryInterface
// gives the same pointer for the same object).
static IImageList* CanonicalImageList(IUnknown* unk) {
    if (!unk) return nullptr;
    IImageList* out = nullptr;
    if (FAILED(unk->QueryInterface(kIIDImageList, (void**)&out)) || !out) return nullptr;
    out->Release();                         // the ListView keeps the list alive
    return out;
}

// Ambient darkness: each item has a light level (1 = focused, 0 = dark) that
// moves to its target in focus_fade_ms. Items still moving are repainted by
// the frame clock (see FrameTick).
struct FocusLight { float level = -1.0f; double lastMs = 0; };
static std::vector<FocusLight> g_focusLights;
static std::vector<int> g_focusMoving;
// The light level of the item painted now, moved toward its target.
static float FocusLevel(int idx, bool focused) {
    if (idx < 0 || idx > 4096) return 1.0f;
    if (idx >= (int)g_focusLights.size()) g_focusLights.resize((size_t)idx + 1);
    FocusLight& f = g_focusLights[(size_t)idx];
    float target = focused ? 1.0f : 0.0f;
    double now = NowMs();
    if (f.level < 0.0f || g_settings.focus_fade_ms <= 0) {
        f.level = target;
    } else if (f.level != target) {
        float step = (float)((now - f.lastMs) / (double)g_settings.focus_fade_ms);
        if (step <= 0.0f) step = 0.0f;
        if (f.level < target) f.level = std::min(target, f.level + step);
        else f.level = std::max(target, f.level - step);
    }
    f.lastMs = now;
    if (f.level != target && g_hwndListView) {
        if (std::find(g_focusMoving.begin(), g_focusMoving.end(), idx) == g_focusMoving.end()) g_focusMoving.push_back(idx);
        RequestFrame();
    }
    return f.level;
}

// The darkness bitmap of an icon: its alpha in black. Cached with the icon; a
// tilted icon (not cached) uses a scratch bitmap.
static HBITMAP ShadeOf(HBITMAP bmp, int side) {
    DIBSECTION ds = {};
    if (GetObjectW(bmp, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits) return nullptr;
    const DWORD* src = (const DWORD*)ds.dsBm.bmBits;
    for (size_t k = 0; k < g_iconCache.size(); k++) {
        if (g_iconCache[k].bmp != bmp) continue;
        if (!g_iconCache[k].shade) {
            std::vector<DWORD> shade((size_t)side * (size_t)side);
            for (size_t i = 0; i < shade.size(); i++) shade[i] = src[i] & 0xFF000000;
            g_iconCache[k].shade = CreatePremultipliedDib(side, side, shade.data());
        }
        return g_iconCache[k].shade;
    }
    DWORD* bits = nullptr;
    HBITMAP sb = ScratchDib(3, side, &bits);
    if (!sb) return nullptr;
    for (size_t i = 0; i < (size_t)side * (size_t)side; i++) bits[i] = src[i] & 0xFF000000;
    return sb;
}

// One frame clock for every animation: item squares asked for during a frame
// are painted together when it ticks (each square on its own, overlapping ones
// merged), at most anim_fps times a second.
static std::vector<RECT> g_pendingPaint;
static double g_lastFrameMs = 0;
static bool g_frameArmed = false;
static const UINT_PTR kFrameTimer = 0x200A;
static int FrameMs() { return 1000 / (g_settings.anim_fps > 0 ? g_settings.anim_fps : 45); }
static void CALLBACK FrameTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    FrameTick(hwnd);
}
// The frame thread waits for a request, then for the screen refresh (DwmFlush,
// once per refresh, refresh / anim_fps times) and posts the frame message to
// the ListView: every frame is painted right after a refresh, at an even pace.
static HANDLE g_frameEvent = NULL, g_frameThread = NULL;
static std::atomic<bool> g_frameStop{false};
static UINT g_frameMsg = 0;
static int VsyncsPerFrame(double* periodMs) {
    static double s_refresh = 60.0;
    static double s_readMs = -1e9;
    double now = NowMs();
    if (now - s_readMs > 5000) {
        s_readMs = now;
        DWM_TIMING_INFO ti = {};
        ti.cbSize = sizeof(ti);
        if (SUCCEEDED(DwmGetCompositionTimingInfo(NULL, &ti)) && ti.rateRefresh.uiDenominator && ti.rateRefresh.uiNumerator) {
            s_refresh = (double)ti.rateRefresh.uiNumerator / (double)ti.rateRefresh.uiDenominator;
        }
    }
    int fps = g_settings.anim_fps > 0 ? g_settings.anim_fps : 45;
    int n = (int)(s_refresh / (double)fps + 0.5);
    if (n < 1) n = 1;
    *periodMs = 1000.0 * (double)n / s_refresh;
    return n;
}
static DWORD WINAPI FrameThreadProc(LPVOID) {
    HANDLE wt = CreateWaitableTimerExW(NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    double last = 0;
    while (!g_frameStop.load()) {
        WaitForSingleObject(g_frameEvent, INFINITE);
        if (g_frameStop.load()) break;
        double period = 16.7;
        int n = VsyncsPerFrame(&period);
        for (int k = 0; k < n; k++) DwmFlush();
        // DwmFlush returns at once when nothing is composed: keep the pace.
        double wait = period * 0.9 - (NowMs() - last);
        if (wait > 0.5 && wt) {
            LARGE_INTEGER due;
            due.QuadPart = -(LONGLONG)(wait * 10000.0);
            if (SetWaitableTimer(wt, &due, 0, NULL, NULL, FALSE)) WaitForSingleObject(wt, 100);
        }
        last = NowMs();
        HWND lv = g_hwndListView;
        if (lv && g_frameMsg) PostMessageW(lv, g_frameMsg, 0, 0);
    }
    if (wt) CloseHandle(wt);
    return 0;
}
static void StartFrameThread() {
    if (g_frameThread) return;
    g_frameMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Frame");
    g_frameEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
    g_frameStop.store(false);
    if (g_frameEvent) g_frameThread = CreateThread(NULL, 0, FrameThreadProc, NULL, 0, NULL);
    FileLog(L"[DesktopEnhancer] Frame thread %s", g_frameThread ? L"started (DWM paced)" : L"FAILED (timer fallback)");
}
static void StopFrameThread() {
    if (!g_frameThread) return;
    g_frameStop.store(true);
    SetEvent(g_frameEvent);
    WaitForSingleObject(g_frameThread, INFINITE);   // it only posts messages
    CloseHandle(g_frameThread);
    CloseHandle(g_frameEvent);
    g_frameThread = NULL;
    g_frameEvent = NULL;
}
static void RequestFrame() {
    if (g_frameArmed || !g_hwndListView) return;
    g_frameArmed = true;
    if (g_frameThread) { SetEvent(g_frameEvent); return; }
    double wait = (double)FrameMs() - (NowMs() - g_lastFrameMs);
    SetTimer(g_hwndListView, kFrameTimer, wait < 1.0 ? 1u : (UINT)wait, FrameTimerProc);
}
static void QueuePaintRect(const RECT& rc) {
    bool merged = false;
    for (RECT& r : g_pendingPaint) {
        RECT x;
        if (IntersectRect(&x, &r, &rc)) { UnionRect(&r, &r, &rc); merged = true; break; }
    }
    if (!merged) g_pendingPaint.push_back(rc);
    RequestFrame();
}
static void PaintItemNow(HWND hwnd, int idx, int extra) {
    RECT rc = {};
    if (!ItemPaintRect(hwnd, idx, extra, &rc)) return;
    bool merged = false;
    for (RECT& r : g_pendingPaint) {
        RECT x;
        if (IntersectRect(&x, &r, &rc)) { UnionRect(&r, &r, &rc); merged = true; break; }
    }
    if (!merged) g_pendingPaint.push_back(rc);
    RequestFrame();
}

// The area to repaint for an item: its image square plus the halo padding
// (not the whole item bounds, which reach into the next row).
static bool ItemPaintRect(HWND hwnd, int idx, int extra, RECT* out) {
    RECT rc = {};
    rc.left = LVIR_ICON;
    if (!SendMessageW(hwnd, LVM_GETITEMRECT, idx, (LPARAM)&rc)) return false;
    RECT img = {};
    if (!ImageRectFromIconRect(rc, &img)) img = rc;
    int pad = EffectiveHaloPad() + extra;
    InflateRect(&img, pad, pad);
    *out = img;
    return true;
}

// ---------------------------------------------------------------------------
// Card effect (hover): a light that follows the cursor over the icon
// ---------------------------------------------------------------------------
// The cursor in ListView client coordinates (the space of the item rects).
static POINT g_tazoCursor = { -10000, -10000 };
static DWORD g_tazoLastPaint = 0;
static void InvalidateHotItem(HWND hwnd) {
    int hot = (int)SendMessageW(hwnd, LVM_GETHOTITEM, 0, 0);
    if (hot < 0) return;
    g_tazoLastPaint = GetTickCount();
    PaintItemNow(hwnd, hot, 1);
}
// A cursor move repaints the icon under it at the next frame (the frame
// clock paces it, see FrameTick).
static void TazoOnMouseMove(HWND hwnd, LPARAM lParam) {
    if (!g_settings.tazo_enable) return;
    g_tazoCursor.x = GET_X_LPARAM(lParam);
    g_tazoCursor.y = GET_Y_LPARAM(lParam);
    InvalidateHotItem(hwnd);           // painted at the next frame
}
// The light and shadow of the tilted card. The side that comes forward (away
// from the cursor) catches the light, toward its corner; the side that goes
// back gets a softer shadow. Both grow with the tilt. The light color is
// white, the main color of the icon, or pearl: a soft rainbow whose hue moves
// across the icon and with the tilt angle, like a holographic card.
static COLORREF HsvColor(float h, float sat, float v) {
    h = fmodf(h, 360.0f);
    if (h < 0) h += 360.0f;
    float c = v * sat, x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f)), m = v - c;
    float r = 0, g = 0, b = 0;
    if (h < 60) { r = c; g = x; } else if (h < 120) { r = x; g = c; } else if (h < 180) { g = c; b = x; }
    else if (h < 240) { g = x; b = c; } else if (h < 300) { r = x; b = c; } else { r = c; b = x; }
    return RGB((int)((r + m) * 255.0f + 0.5f), (int)((g + m) * 255.0f + 0.5f), (int)((b + m) * 255.0f + 0.5f));
}
static void DrawTazoShine(HDC hdc, const RECT& rc, int side, HBITMAP iconBmp, float lit, BYTE constantAlpha,
                          float tiltAx, float tiltAy) {
    if (g_settings.tazo_shine <= 0 || lit <= 0.0f) return;
    DIBSECTION ds = {};
    if (GetObjectW(iconBmp, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits) return;
    const DWORD* src = (const DWORD*)ds.dsBm.bmBits;
    float half = (float)side / 2.0f;
    // The direction of the raised side, length 0..1 with the tilt.
    float dx, dy;
    if (g_settings.tazo_tilt > 0) {
        float maxRad = (float)g_settings.tazo_tilt * 3.14159265f / 180.0f;
        dx = tiltAy / maxRad;
        dy = -tiltAx / maxRad;
    } else {
        dx = -((float)(g_tazoCursor.x - rc.left) - half) / half * lit;
        dy = -((float)(g_tazoCursor.y - rc.top) - half) / half * lit;
    }
    float mag = sqrtf(dx * dx + dy * dy);
    if (mag > 1.0f) { dx /= mag; dy /= mag; mag = 1.0f; }
    if (mag < 0.02f) return;
    float lx = half + dx * (float)side * 0.6f, ly = half + dy * (float)side * 0.6f;   // light center
    float sx = half - dx * (float)side * 0.6f, sy = half - dy * (float)side * 0.6f;   // shadow center
    float reach = (float)side * 0.95f;
    float peak = 255.0f * (float)g_settings.tazo_shine / 100.0f * powf(mag, 0.7f);
    float shadePeak = peak * 0.5f;
    float angleHue = atan2f(dy, dx) * 57.2958f;
    COLORREF iconColor = g_settings.tazo_light == 2 ? ItemColor(t_currentItemIndex) : CLR_INVALID;
    if (g_settings.tazo_light == 2 && iconColor == CLR_INVALID) iconColor = RGB(255, 255, 255);
    DWORD* pxs = nullptr;
    HBITMAP sb = ScratchDib(2, side, &pxs);
    if (!sb) return;
    memset(pxs, 0, (size_t)side * (size_t)side * sizeof(DWORD));
    for (int y = 0; y < side; y++) {
        for (int x = 0; x < side; x++) {
            DWORD ma = src[(size_t)y * (size_t)side + (size_t)x] >> 24;
            if (!ma) continue;
            float fx = (float)x + 0.5f, fy = (float)y + 0.5f;
            float dl = sqrtf((fx - lx) * (fx - lx) + (fy - ly) * (fy - ly)) / reach;
            float ds2 = sqrtf((fx - sx) * (fx - sx) + (fy - sy) * (fy - sy)) / reach;
            float la = dl < 1.0f ? peak * (1.0f - dl) * (1.0f - dl) : 0.0f;
            float sa = ds2 < 1.0f ? shadePeak * (1.0f - ds2) * (1.0f - ds2) : 0.0f;
            float m = (float)ma / 255.0f;
            la *= m; sa *= m;
            if (la < 0.5f && sa < 0.5f) continue;
            COLORREF lc;
            if (g_settings.tazo_light == 1) lc = RGB(255, 255, 255);
            else if (g_settings.tazo_light == 2) lc = iconColor;
            else lc = HsvColor(angleHue + (fx + fy) / (float)side * 140.0f, 0.38f, 1.0f);
            // light over shadow (premultiplied "over")
            float a = la + sa * (1.0f - la / 255.0f);
            DWORD A = (DWORD)(a + 0.5f);
            if (A > 255) A = 255;
            DWORD R = (DWORD)(GetRValue(lc) * la / 255.0f + 0.5f);
            DWORD G = (DWORD)(GetGValue(lc) * la / 255.0f + 0.5f);
            DWORD B = (DWORD)(GetBValue(lc) * la / 255.0f + 0.5f);
            pxs[(size_t)y * (size_t)side + (size_t)x] = (A << 24) | (R << 16) | (G << 8) | B;
        }
    }
    BlitPremultiplied(hdc, rc.left, rc.top, side, side, sb, constantAlpha);
}

// The tilt of the icon under the cursor (radians): the side under the cursor
// goes back. It follows the cursor with a short spring (70 ms), and on leaving
// it flattens with the focus light.
static float g_tiltAx = 0.0f, g_tiltAy = 0.0f;
static int g_tiltItem = -1;
static double g_tiltMs = 0;
// The gamepad code tilts the selected icon with the right stick
// ("DesktopIconEnhancer.Tilt"): the stick takes the place of the cursor over
// that icon. Released (0, 0) or silent for 600 ms, the icon goes back flat and
// the stick lets the icon go.
static int g_stickTiltItem = -1;
// Selection glide: when the selection moves to a neighbor, a copy of the halo
// travels from the old icon to the new one (ease-out) with a motion blur, under
// the icons; the halo of the new icon fades in as the copy arrives.
static int g_glideTo = -1, g_lastSelected = -1;
static RECT g_glideA = {}, g_glideB = {}, g_glideDrawn = {};
static double g_glideStart = 0;
static float g_glideE = 0.0f, g_glidePrevE = 0.0f;   // eased progress now / at the frame before
static bool GlideActive() { return g_glideTo >= 0; }
static void GlideTick(HWND hwnd);
static float g_stickNx = 0.0f, g_stickNy = 0.0f;
static double g_stickTiltMs = 0;
static bool StickTiltHeld() {
    return g_stickTiltItem >= 0 && (g_stickNx != 0.0f || g_stickNy != 0.0f) && NowMs() - g_stickTiltMs < 600.0;
}
static bool TazoTilt(int idx, bool hot, const RECT& rc, int side, float lit, float* ax, float* ay) {
    if (!g_settings.tazo_enable || g_settings.tazo_tilt <= 0 || lit <= 0.0f) return false;
    double now = NowMs();
    bool byStick = idx == g_stickTiltItem;
    if (hot) {
        if (idx != g_tiltItem) { g_tiltItem = idx; g_tiltAx = g_tiltAy = 0.0f; g_tiltMs = now; }
        float half = (float)side / 2.0f;
        float nx = ((float)(g_tazoCursor.x - rc.left) - half) / half;
        float ny = ((float)(g_tazoCursor.y - rc.top) - half) / half;
        if (byStick) {
            bool held = StickTiltHeld();
            nx = held ? g_stickNx : 0.0f;
            ny = held ? g_stickNy : 0.0f;
        }
        nx = nx < -1 ? -1 : (nx > 1 ? 1 : nx);
        ny = ny < -1 ? -1 : (ny > 1 ? 1 : ny);
        float maxRad = (float)g_settings.tazo_tilt * 3.14159265f / 180.0f;
        float tAy = -nx * maxRad, tAx = ny * maxRad;
        float dt = (float)(now - g_tiltMs);
        g_tiltMs = now;
        // The stick moves in steps of the poll (40 ms): a longer spring hides them.
        float k = 1.0f - expf(-dt / (byStick ? 110.0f : 70.0f));
        g_tiltAx += (tAx - g_tiltAx) * k;
        g_tiltAy += (tAy - g_tiltAy) * k;
        if (fabsf(tAx - g_tiltAx) > 0.0015f || fabsf(tAy - g_tiltAy) > 0.0015f) {
            g_tiltPending = true; RequestFrame();
        } else if (byStick && !StickTiltHeld()) {
            // Flat again: the stick lets the icon go (one more paint, without
            // the light).
            g_tiltAx = g_tiltAy = 0.0f;
            g_stickTiltItem = -1;
            PaintItemNow(g_hwndListView, idx, 1);
        }
    } else if (idx != g_tiltItem) {
        return false;
    }
    *ax = g_tiltAx * lit;
    *ay = g_tiltAy * lit;
    return fabsf(*ax) > 0.0005f || fabsf(*ay) > 0.0005f;
}

// The icon drawn on a plane turned by ax (around the horizontal axis) and ay
// (around the vertical axis), seen in perspective from 2.5 sides away, and a
// little smaller so the near side stays inside the square. Each pixel of the
// result is traced back to the plane and read with a bilinear filter.
// Horizontal box blur in place (premultiplied pixels): the motion blur of a
// spinning icon. A running sum per row, so the cost does not grow with radius.
static void BlurRowsH(HBITMAP bmp, int side, int radius) {
    if (radius < 1) return;
    DIBSECTION ds = {};
    if (GetObjectW(bmp, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits) return;
    DWORD* px = (DWORD*)ds.dsBm.bmBits;
    static std::vector<DWORD> row;
    row.resize((size_t)side);
    int win = radius * 2 + 1;
    for (int y = 0; y < side; y++) {
        DWORD* r = px + (size_t)y * (size_t)side;
        memcpy(row.data(), r, (size_t)side * sizeof(DWORD));
        unsigned sa = 0, sr = 0, sg = 0, sb = 0;
        for (int k = -radius; k <= radius; k++) {
            if (k < 0 || k >= side) continue;
            DWORD c = row[(size_t)k];
            sa += c >> 24; sr += (c >> 16) & 0xFF; sg += (c >> 8) & 0xFF; sb += c & 0xFF;
        }
        for (int x = 0; x < side; x++) {
            r[x] = ((sa / win) << 24) | ((sr / win) << 16) | ((sg / win) << 8) | (sb / win);
            int out = x - radius, in = x + radius + 1;
            if (out >= 0) { DWORD c = row[(size_t)out]; sa -= c >> 24; sr -= (c >> 16) & 0xFF; sg -= (c >> 8) & 0xFF; sb -= c & 0xFF; }
            if (in < side) { DWORD c = row[(size_t)in]; sa += c >> 24; sr += (c >> 16) & 0xFF; sg += (c >> 8) & 0xFF; sb += c & 0xFF; }
        }
    }
}
static HBITMAP WarpTilt(HBITMAP srcBmp, int side, float ax, float ay, float fixedScale = 0.0f, int slot = 0) {
    DIBSECTION ds = {};
    if (GetObjectW(srcBmp, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits) return nullptr;
    const DWORD* src = (const DWORD*)ds.dsBm.bmBits;
    DWORD* out = nullptr;
    HBITMAP ob = ScratchDib(slot, side, &out);
    if (!ob) return nullptr;
    float sx = sinf(ax), cxr = cosf(ax), sy = sinf(ay), cyr = cosf(ay);
    // R = Ry * Rx: its columns are the plane axes, the third is the normal.
    float exx = cyr, exz = -sy;
    float eyx = sy * sx, eyy = cxr, eyz = cyr * sx;
    float nx = sy * cxr, ny = -sx, nz = cyr * cxr;
    float D = (float)side * 2.5f;
    float c = (float)side / 2.0f;
    float scale = fixedScale > 0.0f ? fixedScale : 1.0f - 0.5f * (fabsf(ax) + fabsf(ay));
    float inv = 1.0f / scale;
    // Screen point (u, v) to plane point (lx, ly) in source pixels.
    auto mapPt = [&](float u, float v, float* lx, float* ly) -> bool {
        float denom = nx * u + ny * v + nz * D;
        if (fabsf(denom) < 1e-4f) return false;
        float t = nz * D / denom;
        float qx = t * u, qy = t * v, qz = -D + t * D;
        *lx = qx * exx + qz * exz + c - 0.5f;
        *ly = qx * eyx + qy * eyy + qz * eyz + c - 0.5f;
        return true;
    };
    // Bilinear read, transparent outside the source.
    auto sample = [&](float lx, float ly, float acc[4]) {
        if (lx <= -1.0f || ly <= -1.0f || lx >= (float)side || ly >= (float)side) return;
        int x0 = (int)floorf(lx), y0 = (int)floorf(ly);
        float fx = lx - (float)x0, fy = ly - (float)y0;
        for (int j = 0; j < 2; j++) {
            int yy = y0 + j;
            if (yy < 0 || yy >= side) continue;
            float wy = j ? fy : 1.0f - fy;
            const DWORD* row = src + (size_t)yy * (size_t)side;
            for (int i = 0; i < 2; i++) {
                int xx = x0 + i;
                if (xx < 0 || xx >= side) continue;
                float w = wy * (i ? fx : 1.0f - fx);
                DWORD p = row[xx];
                acc[0] += w * (float)(p >> 24);
                acc[1] += w * (float)((p >> 16) & 0xFF);
                acc[2] += w * (float)((p >> 8) & 0xFF);
                acc[3] += w * (float)(p & 0xFF);
            }
        }
    };
    auto b8 = [](float f) { int i = (int)(f + 0.5f); return (DWORD)(i < 0 ? 0 : (i > 255 ? 255 : i)); };
    static const float kOff[4][2] = { { -0.25f, -0.25f }, { 0.25f, -0.25f }, { -0.25f, 0.25f }, { 0.25f, 0.25f } };
    if (ax == 0.0f) {
        // Around the vertical axis only (a spin, the wave): the source column
        // and the vertical scale depend on the screen column alone, so they
        // are found once per column, and a column outside the picture is left
        // transparent. Same samples as the general path below.
        auto colMap = [&](float u, float* lx, float* t) -> bool {
            float denom = nx * u + nz * D;
            if (fabsf(denom) < 1e-4f) return false;
            *t = nz * D / denom;
            *lx = (*t * u) * exx + (-D + *t * D) * exz + c - 0.5f;
            return true;
        };
        for (int x = 0; x < side; x++) {
            float u = ((float)x + 0.5f - c) * inv;
            float lx = 0, t = 0, lxL = 0, lxR = 0, tt = 0, lx2 = 0;
            bool ok = colMap(u, &lx, &t);
            bool edgesOk = colMap(u - 0.5f * inv, &lxL, &tt) && colMap(u + 0.5f * inv, &lxR, &tt);
            DWORD* col = out + x;
            if (ok && edgesOk && ((lxL <= -1.0f && lxR <= -1.0f) || (lxL >= (float)side && lxR >= (float)side))) {
                for (int y = 0; y < side; y++) col[(size_t)y * (size_t)side] = 0;
                continue;
            }
            bool fineCol = ok && colMap(u + inv, &lx2, &tt) && fabsf(lx2 - lx) < 1.4f &&
                           lx > 0.5f && lx < (float)side - 1.5f;
            for (int y = 0; y < side; y++) {
                float v = ((float)y + 0.5f - c) * inv;
                float acc[4] = { 0, 0, 0, 0 };
                float ly = t * v + c - 0.5f;
                if (fineCol && ly > 0.5f && ly < (float)side - 1.5f) {
                    sample(lx, ly, acc);
                } else if (ok && (ly <= -1.5f || ly >= (float)side + 0.5f) && fabsf(t * inv) < 2.0f) {
                    col[(size_t)y * (size_t)side] = 0;
                    continue;
                } else {
                    for (int k = 0; k < 4; k++) {
                        float a, b;
                        if (mapPt(u + kOff[k][0] * inv, v + kOff[k][1] * inv, &a, &b)) sample(a, b, acc);
                    }
                    acc[0] *= 0.25f; acc[1] *= 0.25f; acc[2] *= 0.25f; acc[3] *= 0.25f;
                }
                col[(size_t)y * (size_t)side] = (b8(acc[0]) << 24) | (b8(acc[1]) << 16) | (b8(acc[2]) << 8) | b8(acc[3]);
            }
        }
        return ob;
    }
    for (int y = 0; y < side; y++) {
        float v = ((float)y + 0.5f - c) * inv;
        for (int x = 0; x < side; x++) {
            float u = ((float)x + 0.5f - c) * inv;
            float acc[4] = { 0, 0, 0, 0 };
            float lx, ly, lx2, ly2;
            bool okc = mapPt(u, v, &lx, &ly);
            // 2 x 2 samples where one sample per pixel is not enough: the
            // picture is squeezed (near edge-on) or the pixel is on its edge.
            bool fine = okc && mapPt(u + inv, v, &lx2, &ly2) &&
                        fabsf(lx2 - lx) + fabsf(ly2 - ly) < 1.4f &&
                        lx > 0.5f && ly > 0.5f && lx < (float)side - 1.5f && ly < (float)side - 1.5f;
            if (fine) {
                sample(lx, ly, acc);
            } else {
                for (int k = 0; k < 4; k++) {
                    float a, b;
                    if (mapPt(u + kOff[k][0] * inv, v + kOff[k][1] * inv, &a, &b)) sample(a, b, acc);
                }
                acc[0] *= 0.25f; acc[1] *= 0.25f; acc[2] *= 0.25f; acc[3] *= 0.25f;
            }
            out[(size_t)y * (size_t)side + (size_t)x] = (b8(acc[0]) << 24) | (b8(acc[1]) << 16) | (b8(acc[2]) << 8) | b8(acc[3]);
        }
    }
    return ob;
}

// Press: the icon that is opened (the gamepad code posts
// "DesktopIconEnhancer.Press" on Start) goes away and comes back, like a card
// pushed into the table: smaller and a little darker, then its size again.
static int g_pressItem = -1;
static double g_pressStart = 0;
static const double kPressMs = 260.0;
// 0 (at rest) .. 1 (farthest): a quick push and a softer return.
static float PressDepthNow(bool* done) {
    double t = (NowMs() - g_pressStart) / kPressMs;
    if (t >= 1.0) { *done = true; return 0.0f; }
    *done = false;
    const double split = 0.38;              // the push takes 38 % of the time
    if (t < split) {
        double u = t / split;               // ease-out push
        return (float)(1.0 - (1.0 - u) * (1.0 - u));
    }
    double u = (t - split) / (1.0 - split); // smooth return
    return (float)(1.0 - u * u * (3.0 - 2.0 * u));
}
static void PressTick(HWND hwnd) {
    if (g_pressItem < 0) return;
    bool done = false;
    PressDepthNow(&done);
    PaintItemNow(hwnd, g_pressItem, 1);     // the last paint draws it at rest
    if (done) g_pressItem = -1;
}
static void StartPress(HWND hwnd, int item) {
    if (g_pressItem >= 0 && g_pressItem != item) PaintItemNow(hwnd, g_pressItem, 1);
    g_pressItem = item;
    g_pressStart = NowMs();
    PaintItemNow(hwnd, item, 1);
}

// Spin: the wheel over an icon turns it around its vertical axis, one turn
// per notch, easing out. A notch during a spin adds a turn from where it is.
static int g_spinItem = -1;
static float g_spinFrom = 0.0f, g_spinTo = 0.0f;
static double g_spinStart = 0, g_spinDur = 0;
static float SpinAngleNow(bool* done) {
    double t = g_spinDur > 0 ? (NowMs() - g_spinStart) / g_spinDur : 1.0;
    if (t >= 1.0) { *done = true; return g_spinTo; }
    *done = false;
    float e = 1.0f - powf(1.0f - (float)t, 3.0f);     // ease-out cubic
    return g_spinFrom + (g_spinTo - g_spinFrom) * e;
}
// The turning speed now, in radians per millisecond (the derivative of the ease).
static float SpinSpeedNow() {
    if (g_spinDur <= 0) return 0.0f;
    double t = (NowMs() - g_spinStart) / g_spinDur;
    if (t >= 1.0) return 0.0f;
    float u = 1.0f - (float)t;
    return fabsf(g_spinTo - g_spinFrom) * 3.0f * u * u / (float)g_spinDur;
}
// After the turn the icon settles: it grows back from the spin size to its
// own size (and the light comes back) over this time, instead of at once.
static double SpinSettleMs() {
    double ms = (double)g_settings.tazo_spin_ms * 0.4;
    return ms < 180.0 ? 180.0 : (ms > 350.0 ? 350.0 : ms);
}
// 0 while turning, then 0..1 (eased) while settling; false when all is over.
static bool SpinSettleNow(float* k) {
    double t = NowMs() - g_spinStart - g_spinDur;
    if (t < 0.0) { *k = 0.0f; return true; }
    double st = SpinSettleMs();
    if (t >= st) { *k = 1.0f; return false; }
    float u = (float)(t / st);
    *k = 1.0f - (1.0f - u) * (1.0f - u) * (1.0f - u);   // ease-out cubic, like the turn
    return true;
}
// The icons a spin left (the cursor moved on to another icon): each finishes
// the turn it is in and settles, up to kSpinTrailMax at a time.
struct SpinTrail { int item; float from, to; double start, dur; };
static std::vector<SpinTrail> g_spinTrail;
static const size_t kSpinTrailMax = 6;
// Angle (ease-out cubic), speed and settle of a trail icon; false once settled.
static bool TrailPose(const SpinTrail& s, float* angle, bool* done, float* settle, float* speed) {
    double now = NowMs();
    double t = s.dur > 0 ? (now - s.start) / s.dur : 1.0;
    if (t < 1.0) {
        float u = 1.0f - (float)t;
        *angle = s.from + (s.to - s.from) * (1.0f - u * u * u);
        *speed = fabsf(s.to - s.from) * 3.0f * u * u / (float)s.dur;
        *done = false;
        *settle = 0.0f;
        return true;
    }
    *angle = s.to;
    *speed = 0.0f;
    *done = true;
    double st = SpinSettleMs(), e = now - s.start - s.dur;
    if (e >= st) { *settle = 1.0f; return false; }
    float v = 1.0f - (float)(e / st);
    *settle = 1.0f - v * v * v;
    return true;
}
static void PushSpinTrail(HWND hwnd, const SpinTrail& s) {
    for (size_t i = 0; i < g_spinTrail.size(); i++) {
        if (g_spinTrail[i].item == s.item) { g_spinTrail.erase(g_spinTrail.begin() + (ptrdiff_t)i); break; }
    }
    g_spinTrail.push_back(s);
    while (g_spinTrail.size() > kSpinTrailMax) {
        int old = g_spinTrail.front().item;
        g_spinTrail.erase(g_spinTrail.begin());
        PaintItemNow(hwnd, old, 4);              // the oldest is drawn flat at once
    }
}
// The next whole turn from angle a in its direction (the end of the turn it is in).
static float NextWholeTurn(float a, float dir) {
    const float T = 6.2831853f;
    float n = a / T;
    return (dir > 0 ? floorf(n + 1e-4f) + 1.0f : ceilf(n - 1e-4f) - 1.0f) * T;
}
static void InvalidateSpinItem(HWND hwnd) {
    if (g_spinItem < 0) return;
    PaintItemNow(hwnd, g_spinItem, 4);
}
static void SpinTick(HWND hwnd) {
    // The trail: repainted until settled (the last paint draws the icon flat).
    for (size_t i = 0; i < g_spinTrail.size();) {
        float a = 0.0f, settle = 0.0f, speed = 0.0f;
        bool done = false;
        int item = g_spinTrail[i].item;
        if (TrailPose(g_spinTrail[i], &a, &done, &settle, &speed)) i++;
        else g_spinTrail.erase(g_spinTrail.begin() + (ptrdiff_t)i);
        PaintItemNow(hwnd, item, 4);
    }
    if (g_spinItem < 0) return;
    float settle = 0.0f;
    bool running = SpinSettleNow(&settle);
    InvalidateSpinItem(hwnd);
    if (!running) {
        int last = g_spinItem;
        g_spinItem = -1;                    // drawn flat again
        PaintItemNow(hwnd, last, 4);
    }
}
// Wave: the first two rows of icons: the first turns to the right and ripples
// from left to right, the second turns to the left and ripples back; each icon
// starts a moment after its neighbor. It lasts half the main sound (at least
// 600 ms). The time comes with DesktopIconEnhancer.Wave (wParam: low 16 bits =
// the main sound, next 16 bits = a delay before the first icon, both in
// milliseconds). With few icons, the turn passes along them and back again
// for the whole time.
struct WaveIcon { int item; double delay; int dir; bool done; int next; };  // next: the item's next turn, -1 = none
static constexpr size_t kWaveFewIcons = 6;
static std::vector<WaveIcon> g_wave;
static std::vector<int> g_waveSlot;                  // index in g_wave of each item, -1 = none
static double g_waveStart = 0, g_waveItemMs = 0, g_waveEnd = 0, g_waveDrawMs = 0;
static int g_waveFrames = 0;
static double QpcMs();
static bool WavePhase(int item, float* t, int* dir) {
    if (g_wave.empty() || item < 0 || item >= (int)g_waveSlot.size()) return false;
    for (int i = g_waveSlot[item]; i >= 0; i = g_wave[(size_t)i].next) {
        const WaveIcon& w = g_wave[(size_t)i];
        double local = NowMs() - g_waveStart - w.delay;
        if (local <= 0.0 || local >= g_waveItemMs) continue;
        *t = (float)(local / g_waveItemMs);
        *dir = w.dir;
        return true;
    }
    return false;
}
static void StartWave(HWND hwnd, int totalMs, int leadMs) {
    if (!g_wave.empty()) return;                     // one at a time
    int count = (int)SendMessageW(hwnd, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0) return;
    struct Pos { LONG x, y; int item; };
    std::vector<Pos> pos;
    std::vector<LONG> ws;
    for (int i = 0; i < count; i++) {
        RECT rc = {};
        rc.left = LVIR_ICON;
        if (!SendMessageW(hwnd, LVM_GETITEMRECT, i, (LPARAM)&rc) || rc.right <= rc.left) continue;
        pos.push_back({ (rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2, i });
        ws.push_back(rc.right - rc.left);
    }
    if (pos.empty()) return;
    // Rows by the centre y, half an icon apart counting as one (icons are square).
    std::sort(pos.begin(), pos.end(), [](const Pos& p, const Pos& q) { return p.y < q.y; });
    std::sort(ws.begin(), ws.end());
    LONG tol = std::max(1L, ws[ws.size() / 2] / 2);
    std::vector<std::vector<Pos>> rows;
    LONG ref = 0;
    for (const Pos& p : pos) {
        if (rows.empty() || p.y - ref > tol) { ref = p.y; rows.emplace_back(); }
        rows.back().push_back(p);
    }
    // The first two rows, top to bottom (one when there is one).
    int n = std::min(2, (int)rows.size());
    // Half the main sound, at least 600 ms (totalMs is 500 or more).
    double total = std::clamp((double)totalMs / 2.0, std::min(600.0, (double)totalMs), (double)totalMs);
    // Each row takes span ms (half of it overlapping the next one), each icon
    // turns in itemMs and starts stagger ms after its neighbor.
    double span = n > 1 ? total * 1.5 / n : total;
    double step = n > 1 ? (total - span) / (n - 1) : 0.0;
    size_t widest = 1;
    for (int k = 0; k < n; k++) widest = std::max(widest, rows[(size_t)k].size());
    double itemMs = std::min(span, std::max(span * 0.55, 300.0));
    double stagger = widest > 1 ? (span - itemMs) / (double)(widest - 1) : 0.0;
    g_wave.clear();
    g_waveSlot.assign(count, -1);
    static const int kDir[2] = { 1, -1 };
    for (int k = 0; k < n; k++) {
        std::vector<Pos>& row = rows[(size_t)k];
        bool right = (k % 2) == 0;                    // the first ripples to the right, the second back
        std::sort(row.begin(), row.end(), [right](const Pos& p, const Pos& q) { return right ? p.x < q.x : p.x > q.x; });
        for (size_t j = 0; j < row.size(); j++) {
            g_waveSlot[row[j].item] = (int)g_wave.size();
            g_wave.push_back({ row[j].item, k * step + (double)j * stagger, kDir[k], false, -1 });
        }
    }
    if (g_wave.size() < kWaveFewIcons) {
        // Few icons: the same order, forward and back, until the time ends;
        // each turn starts halfway through the previous one.
        std::vector<int> seq;
        for (const WaveIcon& w : g_wave) seq.push_back(w.item);
        g_wave.clear();
        g_waveSlot.assign(count, -1);
        int m = (int)seq.size();
        itemMs = std::min(total, 600.0);
        double stepMs = m > 1 ? itemMs / 2.0 : itemMs;
        int cycle = m > 1 ? 2 * m - 2 : 1;
        for (int p = 0; (double)p * stepMs + itemMs <= total; p++) {
            int q = p % cycle;
            int idx = q < m ? q : cycle - q;
            int item = seq[(size_t)idx];
            g_wave.push_back({ item, (double)p * stepMs, (m == 1 || q < m - 1) ? 1 : -1, false, g_waveSlot[item] });
            g_waveSlot[item] = (int)g_wave.size() - 1;
        }
        stagger = stepMs;
    }
    g_waveItemMs = itemMs;
    g_waveEnd = 0;
    for (const WaveIcon& w : g_wave) g_waveEnd = std::max(g_waveEnd, w.delay + itemMs);
    g_waveFrames = 0;
    g_waveDrawMs = 0;
    g_waveStart = NowMs() + (double)leadMs;
    FileLog(L"[DesktopEnhancer] Wave: first %d of %d rows, %d icons, %.0f ms each, %.0f ms apart, ends at %.0f of %.0f ms (sound %d ms), after %d ms",
            n, (int)rows.size(),
            (int)g_wave.size(), itemMs, stagger, g_waveEnd, total, totalMs, leadMs);
    RequestFrame();
}
static void WaveTick(HWND hwnd) {
    if (g_wave.empty()) return;
    double el = NowMs() - g_waveStart;
    bool pending = false;
    for (WaveIcon& w : g_wave) {
        if (w.done) continue;
        double local = el - w.delay;
        if (local < 0.0) { pending = true; continue; }
        PaintItemNow(hwnd, w.item, 4);
        if (local >= g_waveItemMs) w.done = true;     // this paint draws it flat
        else pending = true;
    }
    g_waveFrames++;
    if (pending) { RequestFrame(); return; }
    FileLog(L"[DesktopEnhancer] Wave done: %d frames in %.0f ms (%.1f fps), painting %.0f ms (%.2f ms per frame)",
            g_waveFrames, el, el > 0 ? g_waveFrames * 1000.0 / el : 0.0, g_waveDrawMs,
            g_waveFrames ? g_waveDrawMs / g_waveFrames : 0.0);
    g_wave.clear();
    g_waveSlot.clear();
}
static void StartSpin(HWND hwnd, int item, int direction);
// One frame: every running animation adds its squares, then they are painted.
// Drag frames (debug_perf): logged at the end of each drag.
static int g_dragPerfPaints = 0, g_dragPerfItems = 0;
static double g_dragPerfStart = 0, g_dragPerfLast = 0, g_dragPerfMaxGap = 0, g_dragPerfPaintMs = 0;
static std::vector<double> g_dragPerfGaps;
static std::vector<std::pair<double, double>> g_dragPerfGapAt;   // (gap, ms after the first paint)
static void DragPerfPaint(double ms, int items) {
    if (!g_settings.debug_perf) return;
    double now = NowMs();
    if (g_dragPerfStart == 0) g_dragPerfStart = now;
    if (g_dragPerfLast > 0) {
        double gap = now - g_dragPerfLast;
        if (gap > g_dragPerfMaxGap) g_dragPerfMaxGap = gap;
        g_dragPerfGaps.push_back(gap);
        g_dragPerfGapAt.push_back({ gap, g_dragPerfLast - g_dragPerfStart });
    }
    g_dragPerfLast = now;
    g_dragPerfPaints++;
    g_dragPerfItems += items;
    g_dragPerfPaintMs += ms;
}
static void DragPerfReport() {
    if (g_settings.debug_perf && g_dragPerfPaints > 1) {
        double span = g_dragPerfLast - g_dragPerfStart;
        std::vector<double> g = g_dragPerfGaps;
        std::sort(g.begin(), g.end());
        double p50 = g.empty() ? 0 : g[g.size() / 2], p95 = g.empty() ? 0 : g[(size_t)(g.size() * 0.95)];
        FileLog(L"[DesktopEnhancer] Drag perf: %d paints in %.0f ms (%.1f fps), gap p50 %.1f p95 %.1f max %.0f ms, %.1f ms painting (%.2f per paint), %.1f items per paint",
                g_dragPerfPaints, span, span > 0 ? (g_dragPerfPaints - 1) * 1000.0 / span : 0.0, p50, p95, g_dragPerfMaxGap,
                g_dragPerfPaintMs, g_dragPerfPaintMs / g_dragPerfPaints, (double)g_dragPerfItems / g_dragPerfPaints);
        std::vector<std::pair<double, double>> at = g_dragPerfGapAt;
        std::sort(at.begin(), at.end(), [](const std::pair<double, double>& a, const std::pair<double, double>& b) { return a.first > b.first; });
        WCHAR top[160] = L"";
        for (size_t k = 0; k < at.size() && k < 3; k++) {
            WCHAR one[48];
            swprintf_s(one, L" %.0f ms at +%.0f", at[k].first, at[k].second);
            wcscat_s(top, one);
        }
        FileLog(L"[DesktopEnhancer] Drag perf: longest gaps%s", top);
    }
    g_dragPerfGapAt.clear();
    g_dragPerfPaints = g_dragPerfItems = 0;
    g_dragPerfStart = g_dragPerfLast = g_dragPerfMaxGap = g_dragPerfPaintMs = 0;
    g_dragPerfGaps.clear();
}
static void FrameTick(HWND hwnd) {
    g_frameArmed = false;
    LiftTick();
    SpinTick(hwnd);
    WaveTick(hwnd);
    PressTick(hwnd);
    if (!g_focusMoving.empty()) {
        std::vector<int> moving;
        moving.swap(g_focusMoving);         // the paint adds back the ones still moving
        for (int idx : moving) PaintItemNow(hwnd, idx, 1);
    }
    if (g_tiltPending) {
        g_tiltPending = false;
        // The icon the stick tilts is not the hot item: it is repainted itself.
        if (g_stickTiltItem >= 0) PaintItemNow(hwnd, g_stickTiltItem, 1);
        else InvalidateHotItem(hwnd);
    }
    GlideTick(hwnd);
    SlideStep();
    std::vector<RECT> rects;
    rects.swap(g_pendingPaint);
    g_lastFrameMs = NowMs();
    double waveT0 = !g_wave.empty() ? QpcMs() : 0.0;
    if (rects.size() == 1) {
        RedrawWindow(hwnd, &rects[0], NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOCHILDREN);
    } else if (!rects.empty()) {
        // One paint for the whole frame (the paint skips the items outside
        // the region): every moving icon changes on the same screen refresh.
        HRGN rgn = CreateRectRgn(0, 0, 0, 0);
        for (const RECT& r : rects) {
            HRGN part = CreateRectRgnIndirect(&r);
            if (rgn && part) CombineRgn(rgn, rgn, part, RGN_OR);
            if (part) DeleteObject(part);
        }
        if (rgn) {
            RedrawWindow(hwnd, NULL, rgn, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOCHILDREN);
            DeleteObject(rgn);
        } else {
            for (const RECT& r : rects) RedrawWindow(hwnd, &r, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOCHILDREN);
        }
    }
    if (waveT0 > 0.0) g_waveDrawMs += QpcMs() - waveT0;
}
static void StartSpin(HWND hwnd, int item, int direction) {
    const float turn = 6.2831853f * (float)direction;
    if (g_spinItem == item) {
        bool done = false;
        float cur = SpinAngleNow(&done);
        g_spinFrom = cur;
        g_spinTo += turn;
    } else {
        if (g_spinItem >= 0) {
            // The icon left behind finishes the turn it is in (or its settle).
            bool done = false;
            float cur = SpinAngleNow(&done);
            SpinTrail s = { g_spinItem, g_spinFrom, g_spinTo, g_spinStart, g_spinDur };
            if (!done) {
                float dir = g_spinTo >= g_spinFrom ? 1.0f : -1.0f;
                float to = NextWholeTurn(cur, dir);
                s = { g_spinItem, cur, to, NowMs(),
                      (double)g_settings.tazo_spin_ms * std::max(0.25f, fabsf(to - cur) / 6.2831853f) };
            }
            PushSpinTrail(hwnd, s);
        }
        // An icon of the trail goes on from where it is.
        float from = 0.0f;
        for (size_t i = 0; i < g_spinTrail.size(); i++) {
            if (g_spinTrail[i].item != item) continue;
            float a = 0.0f, settle = 0.0f, speed = 0.0f;
            bool done = false;
            TrailPose(g_spinTrail[i], &a, &done, &settle, &speed);
            from = done ? 0.0f : a;
            g_spinTrail.erase(g_spinTrail.begin() + (ptrdiff_t)i);
            break;
        }
        g_spinItem = item;
        g_spinFrom = from;
        g_spinTo = NextWholeTurn(from, (float)direction);
        if (fabsf(g_spinTo - from) < 3.1415927f) g_spinTo += turn;   // at least half a turn
    }
    float turns = fabsf(g_spinTo - g_spinFrom) / 6.2831853f;
    g_spinDur = (double)g_settings.tazo_spin_ms * (turns < 1.0f ? 1.0f : (turns > 3.0f ? 3.0f : turns));
    g_spinStart = NowMs();
    RequestFrame();
}

// Alt + moving the mouse sideways over an icon spins it in the direction of
// the movement; each icon width more over the same icon adds a turn. The icons
// left behind finish their turn (the spin trail).
static int g_altSpinItem = -1;
static int g_altSpinLastX = INT_MIN;
static int g_altSpinTravel = 0;
static void AltSpinMouseMove(HWND lv, LPARAM lParam) {
    if (!g_settings.tazo_enable || !g_settings.tazo_spin || g_isDragging.load()) return;
    int x = GET_X_LPARAM(lParam), y = GET_Y_LPARAM(lParam);
    if (!(GetAsyncKeyState(VK_MENU) & 0x8000)) {      // the desktop may not have the focus
        g_altSpinItem = -1;
        g_altSpinLastX = INT_MIN;
        return;
    }
    int dx = g_altSpinLastX == INT_MIN ? 0 : x - g_altSpinLastX;
    g_altSpinLastX = x;
    if (dx == 0) return;
    LVHITTESTINFO ht = {};
    ht.pt = { x, y };
    int item = (int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&ht);
    if (item < 0 || !(ht.flags & LVHT_ONITEM)) {
        g_altSpinItem = -1;
        return;
    }
    int dir = dx > 0 ? 1 : -1;
    if (item != g_altSpinItem) {
        g_altSpinItem = item;
        g_altSpinTravel = 0;
        StartSpin(lv, item, dir);
        return;
    }
    if ((g_altSpinTravel > 0) != (dx > 0)) g_altSpinTravel = 0;   // turned back: count again
    g_altSpinTravel += dx;
    RECT rc = {};
    rc.left = LVIR_ICON;
    int w = SendMessageW(lv, LVM_GETITEMRECT, item, (LPARAM)&rc) ? (int)(rc.right - rc.left) : 64;
    if (abs(g_altSpinTravel) >= std::max(16, w)) {
        g_altSpinTravel = 0;
        StartSpin(lv, item, dir);
    }
}

// The mod draws the image of a desktop item: true when it was drawn.
// Paint load, logged every 2 s while it is above 100 ms: how many item
// images were drawn and how long they took (the warp of tilt and spin apart).
static double g_loadDrawMs = 0, g_loadWarpMs = 0, g_loadWindowStart = 0;
static double g_loadHaloMs = 0;
static int g_loadHalos = 0;
static int g_loadDraws = 0, g_loadWarps = 0, g_loadSkips = 0, g_dispHits = 0, g_dispMisses = 0;
// The whole message handling of the ListView and of its parent, the paints of
// the ListView and their area (pixels), in the same 2 s window.
static double g_loadLvMs = 0, g_loadSvMs = 0, g_loadPaintMs = 0, g_loadPaintArea = 0;
static int g_loadPaints = 0, g_loadLvMsgs = 0, g_loadSvMsgs = 0;
// Which messages: id (WM_NOTIFY as 0x10000 + its code & 0xFFFF) and count.
static std::vector<std::pair<unsigned, int>> g_loadLvHist, g_loadSvHist;
static void CountMsg(std::vector<std::pair<unsigned, int>>& h, unsigned id) {
    for (auto& e : h) if (e.first == id) { e.second++; return; }
    if (h.size() < 64) h.push_back({ id, 1 });
}
static std::wstring TopMsgs(std::vector<std::pair<unsigned, int>>& h) {
    std::sort(h.begin(), h.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    std::wstring out;
    for (size_t i = 0; i < h.size() && i < 6; i++) {
        wchar_t b[48];
        swprintf(b, 48, L"%X:%d ", h[i].first, h[i].second);
        out += b;
    }
    return out;
}
static double QpcMs() {
    static LARGE_INTEGER f = {};
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
}
static bool DrawDesktopItemImageInner(IImageList* pil, int index, HDC hdc, UINT fStyle, BYTE constantAlpha);
static bool DrawDesktopItemImage(IImageList* pil, int index, HDC hdc, UINT fStyle, BYTE constantAlpha) {
    if (!g_settings.debug_perf) return DrawDesktopItemImageInner(pil, index, hdc, fStyle, constantAlpha);
    double t0 = QpcMs();
    bool r = DrawDesktopItemImageInner(pil, index, hdc, fStyle, constantAlpha);
    double t1 = QpcMs();
    g_loadDrawMs += t1 - t0;
    g_loadDraws++;
    if (g_loadWindowStart == 0) g_loadWindowStart = t1;
    if (t1 - g_loadWindowStart >= 2000.0) {
        if (g_loadDrawMs >= 100.0 || g_loadLvMs + g_loadSvMs >= 100.0) {
            FileLog(L"[DesktopEnhancer] Paint load: %d item draws in %.0f ms, %.0f ms drawing (%d warps, %.0f ms); %d paints %.0f ms, avg %.0f px; ListView %d msgs %.0f ms; ShellView %d msgs %.0f ms; %d items skipped; dispinfo %d cached %d asked; %d labels skipped",
                    g_loadDraws, t1 - g_loadWindowStart, g_loadDrawMs, g_loadWarps, g_loadWarpMs,
                    g_loadPaints, g_loadPaintMs, g_loadPaints ? g_loadPaintArea / g_loadPaints : 0.0,
                    g_loadLvMsgs, g_loadLvMs, g_loadSvMsgs, g_loadSvMs, g_loadSkips, g_dispHits, g_dispMisses, g_textSkips);
            FileLog(L"[DesktopEnhancer] Top ListView: %s| ShellView: %s", TopMsgs(g_loadLvHist).c_str(), TopMsgs(g_loadSvHist).c_str());
            FileLog(L"[DesktopEnhancer] Halos: %d in %.1f ms", g_loadHalos, g_loadHaloMs);
        }
        g_loadLvHist.clear();
        g_loadSvHist.clear();
        g_loadDrawMs = g_loadWarpMs = g_loadHaloMs = 0;
        g_loadHalos = 0;
        g_loadSkips = 0; g_dispHits = 0; g_dispMisses = 0; g_textSkips = 0;
            g_loadDraws = g_loadWarps = 0;
        g_loadLvMs = g_loadSvMs = g_loadPaintMs = g_loadPaintArea = 0;
        g_loadPaints = g_loadLvMsgs = g_loadSvMsgs = 0;
        g_loadWindowStart = t1;
    }
    return r;
}
// The finished icon last drawn for each item (by index), for the zoom glide.
static std::vector<HBITMAP> g_drawnIcon;
static std::atomic<int> g_zgItemDraws{0};          // item images the ListView drew
static std::vector<int> g_drawnSide;
// Per item: its last draw had no image, only the arrow (the image list entry
// of the shell was blank). Counted at the end of a zoom settle (debug_perf).
static std::vector<char> g_drawnBlank;
static void MarkDrawnBlank(int index, bool blank) {
    if (index < 0 || index >= 100000) return;
    if ((size_t)index >= g_drawnBlank.size()) g_drawnBlank.resize((size_t)index + 1, 0);
    g_drawnBlank[(size_t)index] = blank ? 1 : 0;
}
static int CountBlankItems(HWND lv, int* total) {
    int n = lv ? (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0) : 0;
    if (total) *total = n;
    int blank = 0;
    for (int i = 0; i < n && i < (int)g_drawnBlank.size(); i++) if (g_drawnBlank[(size_t)i]) blank++;
    return blank;
}
static bool DrawDesktopItemImageInner(IImageList* pil, int index, HDC hdc, UINT fStyle, BYTE constantAlpha) {
    if (t_inOverlayDraw) return false;     // the overlay draw goes back through the hooks
    if (!t_isDrawingDesktopListView || !t_hasCurrentItemIconRect || !pil || index < 0 || !hdc) { t_diagReason = 2; return false; }
    if (t_itemImageSeen) { if (!t_diagReason) t_diagReason = 3; return false; }   // the arrow, not the icon
    t_itemImageSeen = true;
    const RECT rc = t_currentItemIconRect;
    int side = rc.right - rc.left;
    if (side <= 0) { t_diagReason = 4; return false; }
    HBITMAP bmp = GetRenderedIcon(pil, index, side);
    if (!bmp && t_diagReason == 10) {       // not filled yet: no black square, only the arrow
        t_diagCalls |= 0x100;
        MarkDrawnBlank(t_currentItemIndex, true);
        DrawItemOverlay(pil, fStyle, hdc, rc);
        return true;
    }
    if (!bmp) return false;                 // GetRenderedIcon set the reason
    MarkDrawnBlank(t_currentItemIndex, false);
    if (t_currentItemIndex >= 0 && t_currentItemIndex < 100000) {
        if ((size_t)t_currentItemIndex >= g_drawnIcon.size()) {
            g_drawnIcon.resize((size_t)t_currentItemIndex + 1, nullptr);
            g_drawnSide.resize((size_t)t_currentItemIndex + 1, 0);
        }
        // Another icon than the last draw of this item, in a paint that covers
        // only part of it: the rest would keep the old icon (one cell with two
        // pictures), so the whole item is painted again.
        HBITMAP before = g_drawnIcon[(size_t)t_currentItemIndex];
        if (before && before != bmp && g_hwndListView) {
            RECT clip = {}, both = {};
            if (GetClipBox(hdc, &clip) != NULLREGION && (!IntersectRect(&both, &clip, &rc) || !EqualRect(&both, &rc))) {
                PaintItemNow(g_hwndListView, t_currentItemIndex, 2);
            }
        }
        g_drawnIcon[(size_t)t_currentItemIndex] = bmp;
        g_drawnSide[(size_t)t_currentItemIndex] = side;
    }
    g_zgItemDraws.fetch_add(1);
    if (fStyle & (ILD_BLEND25 | ILD_BLEND50)) constantAlpha = (BYTE)(constantAlpha / 2);   // cut/hidden items
    int dimLevel = g_currentAlpha;          // Dim Lights, drawn here
    BYTE iconAlpha = constantAlpha;
    if (dimLevel < 255 && g_settings.dim_style == 1) iconAlpha = (BYTE)(constantAlpha * dimLevel / 255);
    bool keyOn = ColorKeyActive();
    bool useFocus = g_settings.focus_dim > 0 || g_settings.tazo_enable || (keyOn && g_settings.color_key_focus_reveal > 0);
    float lit = useFocus ? FocusLevel(t_currentItemIndex, t_currentItemFocused) : 0.0f;
    // Card effect: the icon under the cursor drawn tilted (a new bitmap that
    // this draw owns; the cached one stays flat).
    float tiltAx = 0.0f, tiltAy = 0.0f;
    bool tilted = TazoTilt(t_currentItemIndex, t_currentItemHot, rc, side, lit, &tiltAx, &tiltAy);
    // Spin: the turn is added to the tilt; past a quarter turn the back shows
    // (the warp mirrors it by itself) and is drawn darker.
    float warpScale = 0.0f;
    float settleK = 0.0f;                   // 0..1 while the spun icon settles
    bool backSide = false;
    int blurRadius = 0;
    // The spin under the cursor, or an icon of the trail it left.
    bool spun = false, spinDone = false, spinSettling = false;
    float spinA = 0.0f, spinSettle = 0.0f, spinSpeed = 0.0f;
    if (g_spinItem >= 0 && g_spinItem == t_currentItemIndex) {
        spun = true;
        spinA = SpinAngleNow(&spinDone);
        spinSettling = spinDone && SpinSettleNow(&spinSettle);
        spinSpeed = SpinSpeedNow();
    } else {
        for (const SpinTrail& s : g_spinTrail) {
            if (s.item != t_currentItemIndex) continue;
            spun = true;
            spinSettling = TrailPose(s, &spinA, &spinDone, &spinSettle, &spinSpeed) && spinDone;
            break;
        }
    }
    if (spun) {
        if (spinSettling) {
            // From the spin size to the size of the tilt now (1 when flat).
            float natural = 1.0f - 0.5f * (fabsf(tiltAx) + fabsf(tiltAy));
            warpScale = 0.82f + (natural - 0.82f) * spinSettle;
            settleK = spinSettle > 0.001f ? spinSettle : 0.001f;
            tilted = true;
        }
        if (!spinDone) {
            tiltAy += spinA;
            tilted = true;
            warpScale = 0.82f;              // the near edge stays inside the square
            backSide = cosf(tiltAy) < 0.0f;
            // Motion blur: about the distance the edge travels in one frame,
            // by the strength setting, at most a sixth of the icon.
            if (g_settings.tazo_spin_blur > 0) {
                float travel = spinSpeed * (float)FrameMs() * (float)side * 0.5f * fabsf(sinf(tiltAy) * 0.6f + 0.4f);
                blurRadius = (int)(travel * 0.5f * (float)g_settings.tazo_spin_blur / 100.0f);
                blurRadius = std::min(blurRadius, side / 6);
            }
        }
    }
    float waveT = 0.0f;
    int waveDir = 1;
    if (!spun && WavePhase(t_currentItemIndex, &waveT, &waveDir)) {
        // One turn, easing in and out; a little smaller while it turns.
        float e = waveT < 0.5f ? 4.0f * waveT * waveT * waveT : 1.0f - powf(-2.0f * waveT + 2.0f, 3.0f) / 2.0f;
        tiltAy += 6.2831853f * e * (float)waveDir;
        tilted = true;
        warpScale = 1.0f - 0.18f * sinf(3.1415927f * waveT);
        backSide = cosf(tiltAy) < 0.0f;
    }
    float pressDepth = 0.0f;
    if (g_pressItem >= 0 && g_pressItem == t_currentItemIndex) {
        bool done = false;
        pressDepth = PressDepthNow(&done);
        if (pressDepth > 0.001f) {
            float base = warpScale > 0.0f ? warpScale : 1.0f - 0.5f * (fabsf(tiltAx) + fabsf(tiltAy));
            warpScale = base * (1.0f - 0.24f * pressDepth);
            tilted = true;
        }
    }
    bool timeWarp = tilted && g_settings.debug_perf;
    double tw0 = timeWarp ? QpcMs() : 0;
    HBITMAP tiltBmp = tilted ? WarpTilt(bmp, side, tiltAx, tiltAy, warpScale) : nullptr;
    if (tiltBmp && blurRadius > 0) BlurRowsH(tiltBmp, side, blurRadius);
    if (timeWarp) { g_loadWarpMs += QpcMs() - tw0; g_loadWarps++; }
    if (tiltBmp) bmp = tiltBmp;
    t_inModBlit = true;
    bool ok = BlitPremultiplied(hdc, rc.left, rc.top, side, side, bmp, iconAlpha);
    // Focused: the icon without the transparent color over it, by the reveal
    // percentage, so the transparent color fades out.
    if (ok && keyOn && g_settings.color_key_focus_reveal > 0 && lit > 0.0f) {
        t_suppressKey = true;
        HBITMAP fullBmp = GetRenderedIcon(pil, index, side);
        t_suppressKey = false;
        if (fullBmp) {
            HBITMAP fullTilt = tilted ? WarpTilt(fullBmp, side, tiltAx, tiltAy, warpScale, 1) : nullptr;
            if (fullTilt && blurRadius > 0) BlurRowsH(fullTilt, side, blurRadius);
            float k = lit * (float)g_settings.color_key_focus_reveal / 100.0f;
            BlitPremultiplied(hdc, rc.left, rc.top, side, side, fullTilt ? fullTilt : fullBmp, (BYTE)(k * iconAlpha + 0.5f));
        }
    }
    // Darkness: Dim Lights (darker style) and the ambient darkness of the
    // icons out of focus, combined; drawn as the same shape in black.
    if (ok && g_settings.tazo_enable && t_currentItemHot && (warpScale == 0.0f || settleK > 0.0f)) {
        DrawTazoShine(hdc, rc, side, bmp, settleK > 0.0f ? lit * settleK : lit, iconAlpha, tiltAx, tiltAy);
    }
    float dark = 0.0f;
    if (dimLevel < 255 && g_settings.dim_style == 0) dark = (float)(255 - dimLevel) / 255.0f;
    if (g_settings.focus_dim > 0) {
        float amb = (float)g_settings.focus_dim / 100.0f * (1.0f - lit);
        dark = 1.0f - (1.0f - dark) * (1.0f - amb);
    }
    if (backSide) dark = 1.0f - (1.0f - dark) * 0.5f;   // the back of the card, half dark
    if (pressDepth > 0.0f) dark = 1.0f - (1.0f - dark) * (1.0f - 0.30f * pressDepth);   // farther, darker
    if (ok && dark > 0.004f) {
        // Darker: the same shape in black over the icon (its alpha, no color).
        HBITMAP sb = ShadeOf(bmp, side);
        if (sb) BlitPremultiplied(hdc, rc.left, rc.top, side, side, sb, (BYTE)(dark * constantAlpha + 0.5f));
    }
    t_inModBlit = false;
    if (!ok) { t_diagReason = 9; return false; }
    t_diagCalls |= 0x100;                   // drawn by the mod
    t_diagReason = 0;
    DrawItemOverlay(pil, fStyle, hdc, rc);
    return true;
}

// While the ListView draws an item, the shell can copy an image into an image
// list (a strip one image wide): that draw is not the item's. Taken for the
// icon, it put the icon inside the image list of the shell and left the item
// to the shell's own image (blank after a zoom: only the arrow showed).
static bool IsImageListStrip(HDC hdc) {
    HGDIOBJ bmp = hdc ? GetCurrentObject(hdc, OBJ_BITMAP) : nullptr;
    BITMAP bm = {};
    if (!bmp || GetObjectW(bmp, sizeof(bm), &bm) != (int)sizeof(bm)) return false;
    return bm.bmWidth > 0 && bm.bmHeight >= bm.bmWidth * 8;
}

HRESULT STDMETHODCALLTYPE Hook_IImageList_Draw(IImageList* self, IMAGELISTDRAWPARAMS* p) {
    if (p && self && t_isDrawingDesktopListView && t_hasCurrentItemIconRect && !t_inOverlayDraw && !IsImageListStrip(p->hdcDst)) {
        t_diagCalls |= 0x80;
        BYTE alpha = 255;
        if ((p->fState & ILS_ALPHA) && p->Frame < 255) alpha = (BYTE)p->Frame;
        if (DrawDesktopItemImage(self, p->i, p->hdcDst, p->fStyle, alpha)) return S_OK;
    }
    return Real_IImageList_Draw(self, p);
}

// The Draw of IImageList2 when it is a separate thunk (this adjusted).
IImageList_Draw_t Real_IImageList2_Draw = nullptr;
HRESULT STDMETHODCALLTYPE Hook_IImageList2_Draw(IImageList* self, IMAGELISTDRAWPARAMS* p) {
    if (p && self && t_isDrawingDesktopListView && t_hasCurrentItemIconRect && !t_inOverlayDraw && !IsImageListStrip(p->hdcDst)) {
        t_diagCalls |= 0x200;
        BYTE alpha = 255;
        if ((p->fState & ILS_ALPHA) && p->Frame < 255) alpha = (BYTE)p->Frame;
        IUnknown* unk = (IUnknown*)self;
        IImageList* pil = CanonicalImageList(unk);
        if (pil && DrawDesktopItemImage(pil, p->i, p->hdcDst, p->fStyle, alpha)) return S_OK;
    }
    return Real_IImageList2_Draw(self, p);
}

// Hooks IImageList::Draw of the comctl32 that registered the desktop ListView
// class (explorer.exe also has the old comctl32 5.8 loaded, and
// GetModuleHandle(L"comctl32.dll") can name that one).
static void EnsureImageListDrawHook(HWND hwndLV) {
    if (g_ilDrawHooked.load() || !hwndLV) return;
    HMODULE cc = (HMODULE)GetClassLongPtrW(hwndLV, GCLP_HMODULE);
    if (!cc) return;
    WCHAR path[MAX_PATH] = {};
    GetModuleFileNameW(cc, path, MAX_PATH);
    using Create_t = HIMAGELIST(WINAPI*)(int, int, UINT, int, int);
    using Destroy_t = BOOL(WINAPI*)(HIMAGELIST);
    auto pCreate = (Create_t)GetProcAddress(cc, "ImageList_Create");
    auto pDestroy = (Destroy_t)GetProcAddress(cc, "ImageList_Destroy");
    auto pQI = (HimlQueryInterface_t)GetProcAddress(cc, "HIMAGELIST_QueryInterface");
    if (!pCreate || !pDestroy || !pQI) {
        FileLog(L"[DesktopEnhancer] Image list hook: %s has no v6 image list API", path);
        return;
    }
    HIMAGELIST tmp = pCreate(16, 16, ILC_COLOR32, 1, 1);
    if (!tmp) return;
    IImageList* pil = nullptr;
    void* drawFn = nullptr;
    void* drawFn2 = nullptr;
    if (SUCCEEDED(pQI(tmp, kIIDImageList, (void**)&pil)) && pil) {
        void** vtbl = *(void***)pil;
        drawFn = vtbl[8];                   // IUnknown (3), Add, ReplaceIcon, SetOverlayImage, Replace, AddMasked, Draw
        static const GUID kIIDImageList2 = { 0x192b9d83, 0x50fc, 0x457b, { 0x90, 0xa0, 0x2b, 0x82, 0xa8, 0xb5, 0xda, 0xe1 } };
        IUnknown* il2 = nullptr;
        if (SUCCEEDED(pil->QueryInterface(kIIDImageList2, (void**)&il2)) && il2) {
            void* f2 = (*(void***)il2)[8];      // IImageList2 derives from IImageList: the same slot
            if (f2 != drawFn) drawFn2 = f2;
            FileLog(L"[DesktopEnhancer] Image list hook: IImageList=%p IImageList2=%p Draw2=%p", pil, il2, f2);
            il2->Release();
        }
        pil->Release();
    }
    pDestroy(tmp);
    if (!drawFn) return;
    if (g_ilDrawHooked.exchange(true)) return;
    g_pfnHimlQI = pQI;
    BOOL set = Wh_SetFunctionHook(drawFn, (void*)Hook_IImageList_Draw, (void**)&Real_IImageList_Draw);
    if (drawFn2) Wh_SetFunctionHook(drawFn2, (void*)Hook_IImageList2_Draw, (void**)&Real_IImageList2_Draw);
    if (set && !g_inModInit) set = Wh_ApplyHookOperations();
    g_renderGeneration++;                   // the diagnosis logs again after the hook
    FileLog(L"[DesktopEnhancer] Image list hook: IImageList::Draw=%p in %s -> %s",
            drawFn, path, set ? L"hooked" : L"FAILED");
}

// One line per item and render generation for an item whose image the mod did
// not draw: the draw calls that came (bits) and the reason.
// The hooks are applied after Wh_ModInit returns: the paints before that are
// not diagnosed (set by the repaint thread of Wh_ModInit).
static std::atomic<bool> g_hooksLive{false};
static std::vector<int> g_diagLoggedGen;
static int g_diagLinesThisGen = 0;
static int g_diagGen = -1;
static void LogItemDiagnosis(int idx) {
    // calls == 0: the ListView painted the item without its image (the image
    // was outside the invalid region), nothing to report.
    if ((t_diagCalls & 0x100) || t_diagCalls == 0 || !g_hooksLive.load()) return;
    int gen = g_renderGeneration.load();
    if (gen != g_diagGen) { g_diagGen = gen; g_diagLinesThisGen = 0; }
    if (idx < 0 || idx > 4096 || g_diagLinesThisGen >= 150) return;
    if ((int)g_diagLoggedGen.size() <= idx) g_diagLoggedGen.resize((size_t)idx + 1, -1);
    if (g_diagLoggedGen[(size_t)idx] == gen) return;
    g_diagLoggedGen[(size_t)idx] = gen;
    g_diagLinesThisGen++;
    WCHAR name[128] = {};
    LVITEMW it = {};
    it.iSubItem = 0;
    it.pszText = name;
    it.cchTextMax = ARRAYSIZE(name);
    SendMessageW(g_hwndListView, LVM_GETITEMTEXTW, (WPARAM)idx, (LPARAM)&it);
    for (int k = 0; name[k]; k++) if (name[k] < 32 || name[k] > 126) name[k] = L'?';
    LVITEMW li = {};
    li.mask = LVIF_IMAGE;
    li.iItem = idx;
    SendMessageW(g_hwndListView, LVM_GETITEMW, 0, (LPARAM)&li);
    FileLog(L"[DesktopEnhancer] Diag item %d '%s' image=%d: calls=0x%X reason=%d (not drawn by the mod)",
            idx, name, li.iImage, t_diagCalls, t_diagReason);
}

// The halo square (w x w) with rounded corners, premultiplied.
static HBITMAP BuildHaloBitmap(int w, float radius, COLORREF color, int alpha) {
    std::vector<DWORD> px((size_t)w * (size_t)w, 0);
    for (int y = 0; y < w; y++) {
        for (int x = 0; x < w; x++) {
            float cov = RoundRectCoverage(x, y, w, w, radius);
            if (cov <= 0.0f) continue;
            int a = (int)((float)alpha * cov + 0.5f);
            DWORD pr = (DWORD)(GetRValue(color) * a / 255);
            DWORD pg = (DWORD)(GetGValue(color) * a / 255);
            DWORD pb = (DWORD)(GetBValue(color) * a / 255);
            px[(size_t)y * (size_t)w + (size_t)x] = ((DWORD)a << 24) | (pr << 16) | (pg << 8) | pb;
        }
    }
    return CreatePremultipliedDib(w, w, px.data());
}

// The halos in use (selected, hover, selected without focus...): a selection
// rectangle that covers many icons repaints them on every mouse move, and they
// all share a few bitmaps. Used on the desktop thread only.
struct HaloCacheEntry {
    HBITMAP bmp;
    int w;
    int radius100;
    COLORREF color;
    int alpha;
    unsigned long long used;
};
static HaloCacheEntry g_haloCache[8] = {};
static unsigned long long g_haloCacheClock = 0;
static HBITMAP CachedHaloBitmap(int w, float radius, COLORREF color, int alpha) {
    int r100 = (int)lroundf(radius * 100.0f);
    HaloCacheEntry* victim = &g_haloCache[0];
    for (HaloCacheEntry& e : g_haloCache) {
        if (e.bmp && e.w == w && e.radius100 == r100 && e.color == color && e.alpha == alpha) {
            e.used = ++g_haloCacheClock;
            return e.bmp;
        }
        if (e.used < victim->used) victim = &e;   // an empty entry has used == 0
    }
    HBITMAP bmp = BuildHaloBitmap(w, radius, color, alpha);
    if (!bmp) return nullptr;
    if (victim->bmp) DeleteObject(victim->bmp);
    *victim = HaloCacheEntry{ bmp, w, r100, color, alpha, ++g_haloCacheClock };
    return bmp;
}
static void ClearHaloCache() {
    for (HaloCacheEntry& e : g_haloCache) {
        if (e.bmp) DeleteObject(e.bmp);
        e = HaloCacheEntry{};
    }
}

// The halo of the item that is painted: the image square plus the padding,
// radius = icon radius + padding (concentric corners). Selected: the accent
// color of Windows at selection_opacity; hover: white at half of it.
static void DrawItemHalo(HDC hdc, int stateId) {
    if (g_settings.selection_opacity <= 0 || !t_hasCurrentItemIconRect) return;
    const RECT img = t_currentItemIconRect;
    int side = img.right - img.left;
    int pad = EffectiveHaloPad();
    int w = side + 2 * pad, h = w;
    float radius = (float)(EffectiveRadius(side) + pad);

    COLORREF color = HaloSelectionColor();
    int opacity = g_settings.selection_opacity;
    if (stateId == LISS_HOT) {
        switch (g_settings.halo_hover_base) {
            case 0: color = ThemeBaseColor(); break;
            case 1: color = RGB(255, 255, 255); break;
            case 2: color = RGB(0, 0, 0); break;
            case 4: color = MixColor(color, ThemeBaseColor(), 50); break;
            default: break;                 // 3: the halo color
        }
        opacity = opacity / 2;
    } else if (stateId == LISS_SELECTEDNOTFOCUS) {
        opacity = opacity * 3 / 4;
    } else if (stateId == LISS_HOTSELECTED) {
        opacity = opacity + 10 > 100 ? 100 : opacity + 10;
    }
    int alpha = opacity * 255 / 100 * g_currentAlpha / 255;   // Dim Lights fades the halo too
    if (GlideActive() && t_currentItemIndex == g_glideTo && stateId != LISS_HOT)
        alpha = (int)((float)alpha * g_glideE * g_glideE);
    if (alpha <= 0) return;

    double t0 = g_settings.debug_perf ? QpcMs() : 0;
    // The glide changes the opacity of one halo on every frame: built for
    // that frame only, so it does not push the others out of the cache.
    bool gliding = GlideActive() && t_currentItemIndex == g_glideTo && stateId != LISS_HOT;
    HBITMAP bmp = gliding ? BuildHaloBitmap(w, radius, color, alpha) : CachedHaloBitmap(w, radius, color, alpha);
    if (bmp) BlitPremultiplied(hdc, img.left - pad, img.top - pad, w, h, bmp, 255);
    if (gliding && bmp) DeleteObject(bmp);
    if (g_settings.debug_perf) { g_loadHaloMs += QpcMs() - t0; g_loadHalos++; }
}

// The halo of a selected icon as one bitmap (w x w), for the glide copy.
static HBITMAP g_glideBmp = nullptr;
static int g_glideBmpW = 0, g_glideBmpA = -1;
static COLORREF g_glideBmpC = 0;
static HBITMAP GlideHalo(int w) {
    int pad = EffectiveHaloPad();
    int side = w - 2 * pad;
    int alpha = g_settings.selection_opacity * 255 / 100 * g_currentAlpha / 255;
    if (alpha <= 0 || side <= 0) return nullptr;
    COLORREF color = HaloSelectionColor();
    if (g_glideBmp && g_glideBmpW == w && g_glideBmpC == color && g_glideBmpA == alpha) return g_glideBmp;
    if (g_glideBmp) { DeleteObject(g_glideBmp); g_glideBmp = nullptr; }
    float radius = (float)(EffectiveRadius(side) + pad);
    std::vector<DWORD> px((size_t)w * (size_t)w, 0);
    for (int y = 0; y < w; y++) {
        for (int x = 0; x < w; x++) {
            float cov = RoundRectCoverage(x, y, w, w, radius);
            if (cov <= 0.0f) continue;
            int a = (int)((float)alpha * cov + 0.5f);
            px[(size_t)y * (size_t)w + (size_t)x] = ((DWORD)a << 24) | ((DWORD)(GetRValue(color) * a / 255) << 16) |
                                                    ((DWORD)(GetGValue(color) * a / 255) << 8) | (DWORD)(GetBValue(color) * a / 255);
        }
    }
    g_glideBmp = CreatePremultipliedDib(w, w, px.data());
    g_glideBmpW = w; g_glideBmpC = color; g_glideBmpA = alpha;
    return g_glideBmp;
}
static RECT GlideRectAt(float e) {
    RECT r;
    r.left = g_glideA.left + (LONG)lroundf((float)(g_glideB.left - g_glideA.left) * e);
    r.top = g_glideA.top + (LONG)lroundf((float)(g_glideB.top - g_glideA.top) * e);
    r.right = r.left + (g_glideA.right - g_glideA.left);
    r.bottom = r.top + (g_glideA.bottom - g_glideA.top);
    return r;
}
// Drawn at the start of a ListView paint (under the icons): copies of the halo
// spread over the way it went since the frame before, so a fast step blurs
// and the slow end is sharp. It fades out as the halo of the new icon fades in.
static void DrawGlide(HDC hdc) {
    if (!GlideActive()) return;
    int w = g_glideA.right - g_glideA.left;
    HBITMAP bmp = GlideHalo(w);
    if (!bmp) return;
    const int K = 6;
    const float a0 = 1.0f - powf(0.1f, 1.0f / (float)K);   // K copies on one spot: 90 %
    float fade = 1.0f - g_glideE * g_glideE;
    BYTE a = (BYTE)(255.0f * a0 * fade + 0.5f);
    if (!a) return;
    for (int k = 0; k < K; k++) {
        float e = g_glidePrevE + (g_glideE - g_glidePrevE) * (float)(k + 1) / (float)K;
        RECT r = GlideRectAt(e);
        BlitPremultiplied(hdc, r.left, r.top, w, w, bmp, a);
    }
}
static void GlideTick(HWND hwnd) {
    if (!GlideActive()) return;
    double dur = (double)g_settings.selection_glide_ms;
    float p = dur > 0.0 ? (float)((NowMs() - g_glideStart) / dur) : 1.0f;
    if (p > 1.0f) p = 1.0f;
    g_glidePrevE = g_glideE;
    float q = 1.0f - p;
    g_glideE = 1.0f - q * q * q;
    RECT a = GlideRectAt(g_glidePrevE), b = GlideRectAt(g_glideE), u, all;
    UnionRect(&u, &a, &b);
    InflateRect(&u, 2, 2);
    UnionRect(&all, &u, &g_glideDrawn);
    g_glideDrawn = u;
    if (p >= 1.0f) g_glideTo = -1;          // this frame paints the halo of the new icon alone
    QueuePaintRect(all);
}

HRESULT WINAPI Hook_DrawThemeBackground(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
    LPCRECT pRect, LPCRECT pClipRect
) {
    // Strictly scoped to the desktop ListView while it paints an item: the
    // theme box (icon + label, as wide as the label) is replaced by the halo.
    if (t_desktopListViewDepth > 0 && t_isDrawingDesktopListView && t_hasCurrentItemIconRect &&
        pRect && iPartId == LVP_LISTITEM &&
        (iStateId == LISS_HOT || iStateId == LISS_SELECTED ||
         iStateId == LISS_SELECTEDNOTFOCUS || iStateId == LISS_HOTSELECTED)) {
        DrawItemHalo(hdc, iStateId);
        return S_OK;
    }
    return Real_DrawThemeBackground(hTheme, hdc, iPartId, iStateId, pRect, pClipRect);
}

// ---------------------------------------------------------------------------
// GDI Hooks: DrawTextExW, DrawTextW (Fallback)
// ---------------------------------------------------------------------------
int WINAPI Hook_DrawTextExW(HDC hdc, LPWSTR lpchText, int cchText, LPRECT lprc, UINT format, LPDRAWTEXTPARAMS lpdtp) {
    if (SkipHiddenLabel((format & DT_CALCRECT) != 0)) return lprc && lprc->bottom > lprc->top ? lprc->bottom - lprc->top : 1;
    if (t_desktopListViewDepth > 0 && lpchText && lprc) {
        if (g_settings.single_line_label) {
            format &= ~DT_WORDBREAK;
            format |= DT_SINGLELINE;
        }
        if (g_settings.remove_ellipsis) {
            format &= ~(DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | DT_WORD_ELLIPSIS);
        }

        std::wstring clean = SanitizeTextBuffer(lpchText, cchText);

        if (format & DT_CALCRECT) {
            int res = Real_DrawTextExW(hdc, (LPWSTR)clean.c_str(), (int)clean.length(), lprc, format, lpdtp);
            if (g_settings.single_line_label) {
                TEXTMETRICW tm = {};
                if (GetTextMetricsW(hdc, &tm) && tm.tmHeight > 0) {
                    int lineH = tm.tmHeight + tm.tmExternalLeading;
                    if ((lprc->bottom - lprc->top) > lineH) {
                        lprc->bottom = lprc->top + lineH;
                    }
                }
            }
            return res;
        }

        return Real_DrawTextExW(hdc, (LPWSTR)clean.c_str(), (int)clean.length(), lprc, format, lpdtp);
    }
    return Real_DrawTextExW(hdc, lpchText, cchText, lprc, format, lpdtp);
}

int WINAPI Hook_DrawTextW(HDC hdc, LPCWSTR lpchText, int cchText, LPRECT lprc, UINT format) {
    if (SkipHiddenLabel((format & DT_CALCRECT) != 0)) return lprc && lprc->bottom > lprc->top ? lprc->bottom - lprc->top : 1;
    if (t_desktopListViewDepth > 0 && lpchText && lprc) {
        if (g_settings.single_line_label) {
            format &= ~DT_WORDBREAK;
            format |= DT_SINGLELINE;
        }
        if (g_settings.remove_ellipsis) {
            format &= ~(DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | DT_WORD_ELLIPSIS);
        }

        std::wstring clean = SanitizeTextBuffer(lpchText, cchText);

        if (format & DT_CALCRECT) {
            int res = Real_DrawTextW(hdc, clean.c_str(), (int)clean.length(), lprc, format);
            if (g_settings.single_line_label) {
                TEXTMETRICW tm = {};
                if (GetTextMetricsW(hdc, &tm) && tm.tmHeight > 0) {
                    int lineH = tm.tmHeight + tm.tmExternalLeading;
                    if ((lprc->bottom - lprc->top) > lineH) {
                        lprc->bottom = lprc->top + lineH;
                    }
                }
            }
            return res;
        }

        return Real_DrawTextW(hdc, clean.c_str(), (int)clean.length(), lprc, format);
    }
    return Real_DrawTextW(hdc, lpchText, cchText, lprc, format);
}

// The selection rectangle (marquee) of the ListView: the inside is one
// premultiplied pixel of the highlight color stretched with AlphaBlend, the
// border four 1 px lines of the opaque highlight color. The same calls are
// drawn with the halo color, at the opacity of the original pixel.
using GdiAlphaBlend_t = BOOL(WINAPI*)(HDC, int, int, int, int, HDC, int, int, int, int, BLENDFUNCTION);
GdiAlphaBlend_t Real_GdiAlphaBlend = nullptr;
static COLORREF MarqueeColor() {
    if (g_settings.halo_color_mode == 2) return Brighten(AccentColor(), g_settings.halo_brightness);   // no single icon
    return HaloSelectionColor();
}
BOOL WINAPI Hook_GdiAlphaBlend(HDC d, int xd, int yd, int wd, int hd, HDC s, int xs, int ys, int ws, int hs, BLENDFUNCTION bf) {
    if (g_settings.marquee_colors && t_desktopListViewDepth > 0 && !t_hasCurrentItemIconRect && !t_inModBlit &&
        ws == 1 && hs == 1 && (bf.AlphaFormat & AC_SRC_ALPHA)) {
        COLORREF src = GetPixel(s, xs, ys);
        COLORREF hl = GetSysColor(COLOR_HIGHLIGHT);
        int ms = std::max((int)GetRValue(src), std::max((int)GetGValue(src), (int)GetBValue(src)));
        int mh = std::max((int)GetRValue(hl), std::max((int)GetGValue(hl), (int)GetBValue(hl)));
        if (src != CLR_INVALID && mh > 0) {
            int a = ms * 255 / mh;
            if (a > 255) a = 255;
            COLORREF c = MarqueeColor();
            DWORD px = ((DWORD)a << 24) | ((DWORD)(GetRValue(c) * a / 255) << 16) |
                       ((DWORD)(GetGValue(c) * a / 255) << 8) | (DWORD)(GetBValue(c) * a / 255);
            HBITMAP bmp = CreatePremultipliedDib(1, 1, &px);
            HDC mem = bmp ? CreateCompatibleDC(d) : NULL;
            if (mem) {
                HGDIOBJ old = SelectObject(mem, bmp);
                BOOL ok = Real_GdiAlphaBlend(d, xd, yd, wd, hd, mem, 0, 0, 1, 1, bf);
                SelectObject(mem, old);
                DeleteDC(mem);
                DeleteObject(bmp);
                if (ok) return TRUE;
            } else if (bmp) {
                DeleteObject(bmp);
            }
        }
    }
    return Real_GdiAlphaBlend(d, xd, yd, wd, hd, s, xs, ys, ws, hs, bf);
}

// ---------------------------------------------------------------------------
// Live drag push ("Bejeweled" preview)
// ---------------------------------------------------------------------------
// At the start of a drag the positions of all icons are saved and sorted in
// the visual order of the auto-arranged desktop (column by column, top to
// bottom). The target slot is where the dragged icon will land; while it is
// not the slot of origin, the custom draw paints every icon between the two
// slots one slot further (a viewport offset, see CDDS_ITEMPREPAINT): nothing
// moves for real until the shell handles the drop.
static POINT g_dragGrab = { 0, 0 };          // cursor minus the item position at the start of the drag
static void BeginVisualDragPush(HWND hwndLV, int dragItem) {
    if (!hwndLV || !IsWindow(hwndLV) || dragItem < 0) return;
    g_sawInsertMark = false;
    StopSlide();
    int count = (int)SendMessageW(hwndLV, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 1 || dragItem >= count) return;

    g_dragItemIdx = dragItem;
    g_dragOrigPos.resize(count);
    g_visualOrder.resize(count);
    for (int i = 0; i < count; i++) {
        SendMessageW(hwndLV, LVM_GETITEMPOSITION, i, (LPARAM)&g_dragOrigPos[i]);
        g_visualOrder[i] = i;
    }

    LRESULT spacing = SendMessageW(hwndLV, LVM_GETITEMSPACING, FALSE, 0);
    int cellCx = LOWORD(spacing);
    if (cellCx <= 20) cellCx = 120;
    int colHalf = cellCx / 2;
    g_dragCellCx = cellCx;
    g_dragCellCy = HIWORD(spacing) > 20 ? HIWORD(spacing) : cellCx;

    std::sort(g_visualOrder.begin(), g_visualOrder.end(), [&](int a, int b) {
        int colA = (g_dragOrigPos[a].x + colHalf) / cellCx;
        int colB = (g_dragOrigPos[b].x + colHalf) / cellCx;
        if (colA != colB) return colA < colB;
        return g_dragOrigPos[a].y < g_dragOrigPos[b].y;
    });

    g_dragVisSlot = -1;
    for (int s = 0; s < count; s++) {
        if (g_visualOrder[s] == dragItem) {
            g_dragVisSlot = s;
            break;
        }
    }
    g_lastDragTargetVisSlot = g_dragVisSlot;
    // The cursor holds the centre of the icon (the drag image is centred on
    // it, see DI_GETDRAGIMAGE): the target is the slot whose icon centre is
    // nearest to the cursor.
    g_dragGrab = { g_dragCellCx / 2, g_dragCellCy / 2 };
    RECT ic = {}, im = {};
    ic.left = LVIR_ICON;
    if (SendMessageW(hwndLV, LVM_GETITEMRECT, dragItem, (LPARAM)&ic) && ImageRectFromIconRect(ic, &im)) {
        g_dragGrab = { (im.left + im.right) / 2 - g_dragOrigPos[dragItem].x,
                       (im.top + im.bottom) / 2 - g_dragOrigPos[dragItem].y };
    }
    StartLift(hwndLV, dragItem);
}

// --- The drop follows the preview -------------------------------------------
// The shell places the dropped icon by its own rule (it does not ask the
// ListView by message). At the drop the mod puts every icon where the preview
// showed it: the order of the preview in the slots of the start of the drag.
struct DropPlan {
    std::vector<int> order;                 // item index by slot
    std::vector<POINT> pos;                 // position of each slot
    std::vector<std::wstring> names;        // name of the item of each slot (indexes can change)
    int count = 0;
    int from = -1, to = -1;
    bool valid = false;
};
static DropPlan g_dropPlan;
static double g_dropMs = -1e9;              // time of the last drop (paint diagnosis)
static bool GetDesktopItemName(HWND hwndLV, int idx, std::wstring* out);
static void CaptureDropPlan(HWND hwndLV) {
    g_dropPlan.valid = false;
    int count = (int)g_visualOrder.size();
    if (!hwndLV || g_dragItemIdx < 0 || g_dragVisSlot < 0 || count < 2 || (int)g_dragOrigPos.size() != count) return;
    if (!IsCursorOverDesktop()) return;     // dropped in a window or on the taskbar: not a move on the desktop
    int t = g_lastDragTargetVisSlot;
    if (t < 0 || t >= count) t = g_dragVisSlot;
    DropPlan plan;
    plan.order = g_visualOrder;
    if (g_settings.drag_swap) {
        // Swap: the dragged icon and the icon of the target trade places.
        std::swap(plan.order[(size_t)g_dragVisSlot], plan.order[(size_t)t]);
    } else {
        plan.order.erase(plan.order.begin() + g_dragVisSlot);
        plan.order.insert(plan.order.begin() + t, g_dragItemIdx);
    }
    plan.pos.resize((size_t)count);
    plan.names.resize((size_t)count);
    for (int k = 0; k < count; k++) {
        plan.pos[(size_t)k] = g_dragOrigPos[(size_t)g_visualOrder[(size_t)k]];
        if (!GetDesktopItemName(hwndLV, plan.order[(size_t)k], &plan.names[(size_t)k])) return;
    }
    plan.count = count;
    plan.from = g_dragVisSlot;
    plan.to = t;
    plan.valid = true;
    g_dropPlan = std::move(plan);
}
static void DispCacheClear();

// The drop of a drag on the desktop itself is done by the mod: the drop target
// of the desktop (IDropTarget::Drop) is not called, so the shell does not
// place the icons by its own rule a moment later (it undid the placement of
// the preview). A drop on a folder or on the Recycle Bin, or from another
// window, goes to the shell as before.
static int g_dropHilite = -1;               // item highlighted as a drop target now
static int g_refusedHilite = -1;            // highlighted by the shell for a point on its hidden name only
static void DispCacheDrag(bool on);
static void UpdateVisualDragSlotFromPoint(HWND hwndLV, POINTL ptScreen);
using DropTargetDrop_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*, IDataObject*, DWORD, POINTL, DWORD*);
DropTargetDrop_t Real_DropTargetDrop = nullptr;
// The desktop arranges its icons by their order (auto arrange): only the
// shell's drop changes that order, a position set by the mod is undone. So the
// shell drops, at a point where its own rule (before or after the item under
// the point, by its half) gives the slot that the preview shows.
static thread_local bool t_nativeInsertHit = false;
static bool InsertMarkForSlot(int t, LVINSERTMARK* m);
static bool AltInsertMarkForSlot(int t, LVINSERTMARK* m);
// With the names hidden, the (invisible) name of an icon still takes a drop:
// it reaches into the top of the icon of the next row, so a drop there went
// into a folder above. A point on a hidden name only (not on any icon) is not
// a drop point, and the shell does not light a folder for it.
static thread_local bool t_nativeHitTest = false;
static bool OnHiddenNameOnly(HWND lv, POINT ptClient, int* item) {
    if (!g_settings.hide_labels) return false;
    LVHITTESTINFO ht = {};
    ht.pt = ptClient;
    t_nativeHitTest = true;
    int a = (int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&ht);
    t_nativeHitTest = false;
    if (item) *item = a;
    return a >= 0 && (ht.flags & LVHT_ONITEMLABEL) && !(ht.flags & LVHT_ONITEMICON);
}
// The point that the shell gets for a drag over the desktop: on a hidden name
// only, it goes to the free part of the icon that is really under the cursor
// (its bottom: the name of the icon above covers its top), or just below the
// name when no icon is there. A folder takes a drop on its icon again, and a
// name never takes one.
static POINTL RemapHiddenNameDragPoint(POINTL p) {
    HWND lv = g_hwndListView;
    if (!g_settings.hide_labels || !lv || !IsWindow(lv)) return p;
    POINT c = { p.x, p.y };
    ScreenToClient(lv, &c);
    int a = -1;
    if (!OnHiddenNameOnly(lv, c, &a)) return p;
    auto toScreen = [&](POINT q) { ClientToScreen(lv, &q); POINTL r = { q.x, q.y }; return r; };
    int count = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    for (int i = 0; i < count; i++) {
        if (i == a) continue;
        RECT ic = {};
        ic.left = LVIR_ICON;
        if (!SendMessageW(lv, LVM_GETITEMRECT, i, (LPARAM)&ic) || !PtInRect(&ic, c)) continue;
        for (int y = ic.bottom - 2; y > ic.top; y -= 3) {
            POINT q = { c.x, y };
            LVHITTESTINFO ht = {};
            ht.pt = q;
            t_nativeHitTest = true;
            int h = (int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&ht);
            t_nativeHitTest = false;
            if (h == i && (ht.flags & LVHT_ONITEMICON)) return toScreen(q);
        }
        break;
    }
    RECT b = {};
    b.left = LVIR_BOUNDS;
    if (a >= 0 && SendMessageW(lv, LVM_GETITEMRECT, a, (LPARAM)&b)) {
        POINT q = { c.x, b.bottom + 1 };
        LVHITTESTINFO ht = {};
        ht.pt = q;
        t_nativeHitTest = true;
        int h = (int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&ht);
        t_nativeHitTest = false;
        if (h < 0) return toScreen(q);
    }
    return p;
}
using DropTargetDragOver_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*, DWORD, POINTL, DWORD*);
DropTargetDragOver_t Real_DropTargetDragOver = nullptr;
static bool g_dragOverHookSet = false;
static void RetargetSlide();
static void RepaintSlide(HWND hwndLV);
HRESULT STDMETHODCALLTYPE Hook_DesktopDragOver(IDropTarget* self, DWORD keys, POINTL pt, DWORD* effect) {
    bool desk = self && self == g_desktopDropTarget;
    POINTL cursor = pt;
    if (desk) pt = RemapHiddenNameDragPoint(pt);
    HRESULT hr = Real_DropTargetDragOver(self, keys, pt, effect);
    // The shell lit a folder while the cursor was on its hidden name only (the
    // mod refused it) and it does not light it again: the cursor on its icon
    // now makes it the drop target (the push pauses).
    HWND lv = g_hwndListView;
    if (desk && g_refusedHilite >= 0 && g_dropHilite < 0 && lv && g_isDragging.load()) {
        POINT c = { cursor.x, cursor.y };
        ScreenToClient(lv, &c);
        RECT ic = {};
        ic.left = LVIR_ICON;
        if (SendMessageW(lv, LVM_GETITEMRECT, g_refusedHilite, (LPARAM)&ic) && PtInRect(&ic, c)) {
            g_dropHilite = g_refusedHilite;
            g_refusedHilite = -1;
            if (g_dragItemIdx >= 0) {
                RetargetSlide();
                RepaintSlide(lv);
            }
        }
    }
    return hr;
}
static void HookDesktopDragOver(IDropTarget* target) {
    if (g_dragOverHookSet || !target) return;
    void* fn = (*(void***)target)[4];       // IUnknown (3), DragEnter, DragOver
    g_dragOverHookSet = Wh_SetFunctionHook(fn, (void*)Hook_DesktopDragOver, (void**)&Real_DropTargetDragOver) != FALSE;
}
static double NowMs();
static bool MarkAt(HWND lv, POINT q, const LVINSERTMARK& want) {
    LVINSERTMARK m = {};
    m.cbSize = sizeof(m);
    m.iItem = -1;
    t_nativeInsertHit = true;
    BOOL ok = (BOOL)SendMessageW(lv, LVM_INSERTMARKHITTEST, (WPARAM)&q, (LPARAM)&m);
    t_nativeInsertHit = false;
    return ok && m.iItem == want.iItem && ((m.dwFlags & LVIM_AFTER) != 0) == ((want.dwFlags & LVIM_AFTER) != 0);
}
// Sample points of a rectangle, the nearest to its centre first.
static std::vector<POINT> PointsByDistance(const RECT& r, int n) {
    std::vector<POINT> v;
    v.reserve((size_t)n * (size_t)n);
    for (int yi = 0; yi < n; yi++)
        for (int xi = 0; xi < n; xi++)
            v.push_back({ r.left + (r.right - r.left) * (2 * xi + 1) / (2 * n),
                          r.top + (r.bottom - r.top) * (2 * yi + 1) / (2 * n) });
    POINT c = { (r.left + r.right) / 2, (r.top + r.bottom) / 2 };
    auto d2 = [&](const POINT& p) { long long dx = p.x - c.x, dy = p.y - c.y; return dx * dx + dy * dy; };
    std::stable_sort(v.begin(), v.end(), [&](const POINT& p, const POINT& q) { return d2(p) < d2(q); });
    return v;
}
// The native hit test: the item under a point of the client area, or -1.
static int NativeItemAt(HWND lv, POINT q) {
    LVHITTESTINFO ht = {};
    ht.pt = q;
    t_nativeHitTest = true;
    int a = (int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&ht);
    t_nativeHitTest = false;
    return a;
}
// Does a drop on this item go into it? The rule of the "Open with" block
// (Hook_GetUIObjectOf): a folder, the Recycle Bin or a zip keeps its drop
// target, any other item has none during a drag from the desktop. The item
// comes from the folder view of the desktop (the shell view object, whose
// drop target the mod holds; its indexes are the ListView's). Unknown counts
// as yes.
static bool DropGoesIntoItem(HWND lv, int idx) {
    (void)lv;
    if (!g_desktopDropTarget) return true;
    bool into = true;
    {
        IFolderView* fv = nullptr;
        if (SUCCEEDED(g_desktopDropTarget->QueryInterface(IID_PPV_ARGS(&fv))) && fv) {
            PITEMID_CHILD child = nullptr;
            IShellFolder* sf = nullptr;
            if (SUCCEEDED(fv->Item(idx, &child)) && child && SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&sf))) && sf) {
                SFGAOF attr = SFGAO_FOLDER;
                PCUITEMID_CHILD c = child;
                if (SUCCEEDED(sf->GetAttributesOf(1, &c, &attr))) into = (attr & SFGAO_FOLDER) != 0;
                sf->Release();
            }
            if (child) CoTaskMemFree(child);
            fv->Release();
        }
    }
    return into;
}
// A point of the client area where the ListView gives the insert mark
// `want` (the shell places the dropped icon by it). Best on no item; else on
// the icon of an item that takes no drop into it (a folder would take the
// icon); never on a hidden name (the shell places the icon by the point
// there). Nearest to the item first, within a time limit: the drop waits.
static bool FindPointForMark(HWND lv, const LVINSERTMARK& want, POINT* out) {
    const double start = NowMs();
    RECT b = {};
    b.left = LVIR_BOUNDS;
    if (!SendMessageW(lv, LVM_GETITEMRECT, want.iItem, (LPARAM)&b)) return false;
    int w = b.right - b.left, h = b.bottom - b.top;
    RECT area = { b.left - w / 2, b.top - h / 2, b.right + w / 2, b.bottom + h / 2 };
    std::vector<signed char> into;          // by item: -1 not asked yet
    bool second = false;
    POINT onIcon = {};
    for (int n : { 15, 31 }) {
        for (const POINT& q : PointsByDistance(area, n)) {
            if (NowMs() - start > (second ? 40.0 : 150.0)) break;   // with an icon point, a short look for better
            if (!MarkAt(lv, q, want)) continue;
            int a = NativeItemAt(lv, q);
            if (a < 0) { *out = q; return true; }
            if (second || OnHiddenNameOnly(lv, q, nullptr)) continue;
            if ((size_t)a >= into.size()) into.resize((size_t)a + 1, -1);
            if (into[(size_t)a] < 0) into[(size_t)a] = DropGoesIntoItem(lv, a) ? 1 : 0;
            if (!into[(size_t)a]) { second = true; onIcon = q; }
        }
    }
    if (second) *out = onIcon;
    return second;
}
using DropTargetOver_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*, DWORD, POINTL, DWORD*);
static void DispCacheDropStarts();
static double NowMs();
HRESULT STDMETHODCALLTYPE Hook_DesktopDrop(IDropTarget* self, IDataObject* obj, DWORD keys, POINTL pt, DWORD* effect) {
    // The point search below asks the ListView many hit tests, and each one
    // asks the names of all items: the display cache stays on until the drop
    // is handed to the shell (the shell renumbers the items from there).
    const bool planned = self && self == g_desktopDropTarget && effect && g_settings.live_drag_push && g_isDragging.load() &&
        g_dragItemIdx >= 0 && g_dropHilite < 0 && g_hwndListView && IsWindow(g_hwndListView);
    // Why a drop on the desktop goes to the shell as it is (logged after the
    // drop, not to slow it): the rare drop of an icon one slot off leaves no
    // "Drop: slot" line, and this one tells which condition failed.
    const bool wasDragging = g_isDragging.load();
    const int hiliteAtDrop = g_dropHilite, dragItemAtDrop = g_dragItemIdx;
    if (g_isDragging.load() && !planned) DispCacheDropStarts();
    if (self && self == g_desktopDropTarget && g_dropHilite >= 0) g_dropToShell = true;
    if (g_isDragging.load() && self != g_desktopDropTarget) {
        static int s_otherLogs = 0;
        if (s_otherLogs < 3) { s_otherLogs++; FileLog(L"[DesktopEnhancer] Drop on %p, the desktop target is %p", self, g_desktopDropTarget); }
    }
    if (planned) {
        HWND lv = g_hwndListView;
        UpdateVisualDragSlotFromPoint(lv, pt);   // the slot at the drop point
        CaptureDropPlan(lv);
        if (g_dropPlan.valid && g_dropPlan.to == g_dropPlan.from) {
            self->DragLeave();               // the preview shows no move: nothing moves
            *effect = DROPEFFECT_NONE;
            FileLog(L"[DesktopEnhancer] Drop: same slot %d, no move", g_dropPlan.from);
            return S_OK;
        }
        if (g_settings.drag_swap && g_dropPlan.valid) {
            // Swap: the two icons trade cells through the shell view (the shell
            // has no swap: its drop is an insertion that moves the icons in
            // between). The drop is not handed to the shell.
            int cx = g_dragCellCx, cy = g_dragCellCy;
            int lo = std::min(g_dropPlan.from, g_dropPlan.to), hi = std::max(g_dropPlan.from, g_dropPlan.to);
            const POINT& pl = g_dropPlan.pos[(size_t)lo];
            const POINT& ph = g_dropPlan.pos[(size_t)hi];
            // The plan has them swapped already: the icon now planned for the
            // later slot is the one from the earlier slot.
            bool queued = QueueSwapByShellView(lv, g_dropPlan.order[(size_t)hi], (pl.x + cx / 2) / cx, (pl.y + cy / 2) / cy,
                                               g_dropPlan.order[(size_t)lo], (ph.x + cx / 2) / cx, (ph.y + cy / 2) / cy, cx, cy);
            FileLog(L"[DesktopEnhancer] Drop: swap slot %d <-> %d, %s", g_dropPlan.from, g_dropPlan.to,
                    queued ? L"moved by the shell view after the drop" : L"no shell view");
            if (queued) {
                self->DragLeave();
                *effect = DROPEFFECT_NONE;
                return S_OK;
            }
            // No shell view: the insertion of the shell below.
        }
        LVINSERTMARK want = {};
        want.cbSize = sizeof(want);
        POINT q = {};
        double searchStart = NowMs();
        bool foundPoint = g_dropPlan.valid && InsertMarkForSlot(g_dropPlan.to, &want) && FindPointForMark(lv, want, &q);
        if (!foundPoint && g_dropPlan.valid && AltInsertMarkForSlot(g_dropPlan.to, &want))
            foundPoint = FindPointForMark(lv, want, &q);
        double searchMs = NowMs() - searchStart;
        if (foundPoint) {
            POINT sq = q;
            ClientToScreen(lv, &sq);
            POINTL np = { sq.x, sq.y };
            DWORD e = *effect;
            DispCacheDropStarts();
            ((DropTargetOver_t)(*(void***)self)[4])(self, keys, np, &e);   // DragOver there first
            double shellStart = NowMs();
            HRESULT hr = Real_DropTargetDrop(self, obj, keys, np, effect);
            FileLog(L"[DesktopEnhancer] Drop: slot %d -> %d, dropped at %d,%d (item %d %s) instead of %d,%d; point %.1f ms, shell %.0f ms",
                    g_dropPlan.from, g_dropPlan.to, q.x, q.y, want.iItem, (want.dwFlags & LVIM_AFTER) ? L"after" : L"before",
                    pt.x, pt.y, searchMs, NowMs() - shellStart);
            return hr;
        }
        if (g_dropPlan.valid) {
            // No point found in time: the drop is not handed to the shell at
            // the cursor (it may be on a folder, or give another slot); the
            // icon goes back to its place.
            self->DragLeave();
            *effect = DROPEFFECT_NONE;
            FileLog(L"[DesktopEnhancer] Drop: slot %d -> %d, no point found (%.1f ms): no move", g_dropPlan.from, g_dropPlan.to, searchMs);
            return S_OK;
        }
    }
    if (self && self == g_desktopDropTarget) pt = RemapHiddenNameDragPoint(pt);
    if (planned) DispCacheDropStarts();
    HRESULT hr = Real_DropTargetDrop(self, obj, keys, pt, effect);
    if (self && self == g_desktopDropTarget)
        FileLog(L"[DesktopEnhancer] Drop: to the shell at %d,%d (planned %d, dragging %d, highlighted item %d, drag item %d, push %d)",
                pt.x, pt.y, (int)planned, (int)wasDragging, hiliteAtDrop, dragItemAtDrop, (int)g_settings.live_drag_push);
    return hr;
}
static bool g_dropHookSet = false;
static bool IsDesktopViewWindow(HWND w) {
    WCHAR cls[64] = {};
    if (!w || !GetClassNameW(w, cls, ARRAYSIZE(cls))) return false;
    HWND defView = nullptr;
    if (_wcsicmp(cls, L"SysListView32") == 0) defView = GetParent(w);
    else if (_wcsicmp(cls, L"SHELLDLL_DefView") == 0) defView = w;
    if (!defView || !GetClassNameW(defView, cls, ARRAYSIZE(cls)) || _wcsicmp(cls, L"SHELLDLL_DefView") != 0) return false;
    HWND top = GetParent(defView);
    return top && GetClassNameW(top, cls, ARRAYSIZE(cls)) && (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0);
}
using RegisterDragDrop_t = HRESULT(WINAPI*)(HWND, IDropTarget*);
RegisterDragDrop_t Real_RegisterDragDrop = nullptr;
HRESULT WINAPI Hook_RegisterDragDrop(HWND hwnd, IDropTarget* target) {
    HRESULT hr = Real_RegisterDragDrop(hwnd, target);
    static int s_regLogs = 0;
    if (s_regLogs < 12) {
        s_regLogs++;
        WCHAR cls[64] = {}, pcls[64] = {};
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        GetClassNameW(GetParent(hwnd), pcls, ARRAYSIZE(pcls));
        FileLog(L"[DesktopEnhancer] RegisterDragDrop(%p %s, parent %s) hr=0x%08X", hwnd, cls, pcls, (unsigned)hr);
    }
    if (SUCCEEDED(hr) && target && IsDesktopViewWindow(hwnd)) {
        g_desktopDropTarget = target;
        if (!g_dropHookSet) {
            void* fn = (*(void***)target)[6];   // IUnknown (3), DragEnter, DragOver, DragLeave, Drop
            g_dropHookSet = Wh_SetFunctionHook(fn, (void*)Hook_DesktopDrop, (void**)&Real_DropTargetDrop) != FALSE;
            HookDesktopDragOver(target);
            if (g_dropHookSet && !g_inModInit) Wh_ApplyHookOperations();
        }
        FileLog(L"[DesktopEnhancer] Desktop drop target %p registered: Drop %s", target, g_dropHookSet ? L"hooked" : L"NOT hooked");
    }
    return hr;
}
static void EnsureDesktopDropHook() {
    // After an Explorer start the mod comes first: the shell view is not there
    // yet (E_FAIL), so it is asked again later, not only once.
    static int s_tries = 0;
    static DWORD s_lastTry = 0;
    if (g_desktopDropTarget || s_tries >= 10) return;
    if (s_tries > 0 && GetTickCount() - s_lastTry < 1000) return;
    s_tries++;
    s_lastTry = GetTickCount();
    static const CLSID kCLSID_ShellWindows = { 0x9BA05972, 0xF6A8, 0x11CF, { 0xA4, 0x42, 0x00, 0xA0, 0xC9, 0x0A, 0x8F, 0x39 } };
    static const IID kIID_IShellWindows = { 0x85CB6900, 0x4D95, 0x11CF, { 0x96, 0x0C, 0x00, 0x80, 0xC7, 0xF4, 0xEE, 0x85 } };
    static const GUID kSID_STopLevelBrowser = { 0x4C96BE40, 0x915C, 0x11CF, { 0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37 } };
    static const IID kIID_IShellBrowser = { 0x000214E2, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
    static const IID kIID_IServiceProvider = { 0x6D5140C1, 0x7436, 0x11CE, { 0x80, 0x34, 0x00, 0xAA, 0x00, 0x60, 0x09, 0xFA } };
    static const IID kIID_IDropTarget = { 0x00000122, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
    IShellWindows* sw = nullptr;
    IDispatch* disp = nullptr;
    IServiceProvider* sp = nullptr;
    IShellBrowser* browser = nullptr;
    IShellView* view = nullptr;
    IDropTarget* dt = nullptr;
    HRESULT hr = E_FAIL;
    // The browser of the desktop window, asked directly (WM_GETISHELLBROWSER,
    // on its own thread; the pointer is not AddRef'd): it is there at once
    // after an Explorer start, before the desktop joins the shell windows list
    // (that list can take seconds, and the order restore waits for the view).
    HWND browserWnd = g_hwndShellView ? GetParent(g_hwndShellView) : nullptr;
    if (browserWnd && GetWindowThreadProcessId(browserWnd, nullptr) == GetCurrentThreadId()) {
        IShellBrowser* direct = (IShellBrowser*)SendMessageW(browserWnd, WM_USER + 7, 0, 0);
        if (direct && SUCCEEDED(direct->QueryActiveShellView(&view)) && view)
            hr = view->QueryInterface(kIID_IDropTarget, (void**)&dt);
        if (!dt && view) { view->Release(); view = nullptr; }
    }
    if (!dt) hr = CoCreateInstance(kCLSID_ShellWindows, NULL, CLSCTX_ALL, kIID_IShellWindows, (void**)&sw);
    if (!dt && SUCCEEDED(hr)) {
        VARIANT loc; VariantInit(&loc); loc.vt = VT_I4; loc.lVal = CSIDL_DESKTOP;
        VARIANT root; VariantInit(&root);
        long hw = 0;
        hr = sw->FindWindowSW(&loc, &root, SWC_DESKTOP, &hw, SWFO_NEEDDISPATCH, &disp);
        if (hr == S_OK && disp) hr = disp->QueryInterface(kIID_IServiceProvider, (void**)&sp);
        else if (SUCCEEDED(hr)) hr = E_FAIL;
        if (SUCCEEDED(hr)) hr = sp->QueryService(kSID_STopLevelBrowser, kIID_IShellBrowser, (void**)&browser);
        if (SUCCEEDED(hr)) hr = browser->QueryActiveShellView(&view);
        if (SUCCEEDED(hr) && view) hr = view->QueryInterface(kIID_IDropTarget, (void**)&dt);
    }
    if (SUCCEEDED(hr) && dt) {
        g_desktopDropTarget = dt;           // lives as long as the desktop view
        if (!g_dropHookSet) {
            void* fn = (*(void***)dt)[6];
            g_dropHookSet = Wh_SetFunctionHook(fn, (void*)Hook_DesktopDrop, (void**)&Real_DropTargetDrop) != FALSE;
            HookDesktopDragOver(dt);
            if (g_dropHookSet) Wh_ApplyHookOperations();
        }
    }
    FileLog(L"[DesktopEnhancer] Desktop drop target from the shell view: %p hr=0x%08X, Drop %s, DragOver %s", dt, (unsigned)hr,
            g_dropHookSet ? L"hooked" : L"NOT hooked", g_dragOverHookSet ? L"hooked" : L"NOT hooked");
    if (dt) dt->Release();
    if (view) view->Release();
    if (browser) browser->Release();
    if (sp) sp->Release();
    if (disp) disp->Release();
    if (sw) sw->Release();
}
static void HookRegisterDragDrop() {
    HMODULE ole = GetModuleHandleW(L"ole32.dll");
    void* fn = ole ? (void*)GetProcAddress(ole, "RegisterDragDrop") : nullptr;
    BOOL ok = fn && Wh_SetFunctionHook(fn, (void*)Hook_RegisterDragDrop, (void**)&Real_RegisterDragDrop);
    FileLog(L"[DesktopEnhancer] RegisterDragDrop %s", ok ? L"hooked (the desktop drop is taken at its registration)" : L"NOT hooked");
}

// The slot nearest to the dragged icon when the cursor is at pt (client).
static int DragSlotForCursor(POINT pt) {
    int count = (int)g_visualOrder.size();
    if (count <= 0 || (int)g_dragOrigPos.size() != count) return -1;
    long long ix = pt.x - g_dragGrab.x, iy = pt.y - g_dragGrab.y;   // where the icon is drawn
    int best = -1;
    long long bestD = 0x7FFFFFFFFFFFFFFFLL;
    for (int s = 0; s < count; s++) {
        const POINT& o = g_dragOrigPos[g_visualOrder[s]];
        long long dx = ix - o.x, dy = iy - o.y;
        long long d = dx * dx + dy * dy;
        if (d < bestD) { bestD = d; best = s; }
    }
    return best;
}
// The insertion mark that puts the dragged icon in target slot t (slots counted
// with the icon in its place of origin, as UpdateDragSlotFromInsertMark reads it).
static bool InsertMarkForSlot(int t, LVINSERTMARK* m) {
    int count = (int)g_visualOrder.size();
    if (t < 0 || t >= count || count < 2 || g_dragVisSlot < 0) return false;
    if (t == count - 1) {
        int last = g_visualOrder[count - 1];
        m->iItem = last == g_dragItemIdx ? g_visualOrder[count - 2] : last;
        m->dwFlags = LVIM_AFTER;
    } else {
        m->iItem = g_visualOrder[t < g_dragVisSlot ? t : t + 1];
        m->dwFlags = 0;
    }
    return true;
}

// The same insertion as InsertMarkForSlot, said the other way: after the
// item before it (the mark before an item can have no point off a folder).
static bool AltInsertMarkForSlot(int t, LVINSERTMARK* m) {
    int count = (int)g_visualOrder.size();
    if (t < 0 || t >= count - 1 || count < 2 || g_dragVisSlot < 0) return false;
    int p = (t < g_dragVisSlot ? t : t + 1) - 1;
    if (p == g_dragVisSlot) p--;
    if (p < 0) return false;
    m->iItem = g_visualOrder[(size_t)p];
    m->dwFlags = LVIM_AFTER;
    return true;
}

// --- Slide animation ------------------------------------------------------
// Each item has a drawn offset (from its real position) on a spring toward the
// offset of the target slot: a new target keeps the speed it has (no restart),
// a little past the slot and back. The frame clock moves the springs and
// repaints the places they leave and reach; nothing runs once they rest.
struct SlideState { float x, y, vx, vy, tx, ty; };
static std::vector<SlideState> g_slide;     // by item index (main thread only)
static double g_slideLastMs = 0.0;
static bool   g_slideRunning = false;

static double g_noSkipUntil = 0;           // no item skipped in a paint before this time
static double NowMs();
// After a drop: everything painted again, background included, and no item
// skipped for a moment, so no piece of an icon drawn at a slide offset stays.
static void RepaintAfterDrop(HWND hwndLV, double noSkipMs) {
    if (!hwndLV || !IsWindow(hwndLV)) return;
    double until = NowMs() + noSkipMs;
    if (until > g_noSkipUntil) g_noSkipUntil = until;
    RedrawWindow(hwndLV, NULL, NULL, RDW_INVALIDATE | RDW_ERASE);
}
static double NowMs() {
    static LARGE_INTEGER freq = {};
    if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)freq.QuadPart;
}

// The offset that puts item idx in its slot of the preview: the dragged icon
// goes to the target slot, the icons between the two slots move one slot
// toward the slot of origin.
static void TargetSlideOffset(int idx, int* dx, int* dy) {
    *dx = 0;
    *dy = 0;
    if (g_dragVisSlot < 0 || g_lastDragTargetVisSlot < 0 || g_lastDragTargetVisSlot == g_dragVisSlot ||
        idx < 0 || idx >= (int)g_dragOrigPos.size()) return;
    // Over a folder or the Recycle Bin the drop is the shell's (it moves the
    // file there, see Hook_DesktopDrop): the other icons go back to their
    // places, the dragged icon stays on the folder under the cursor.
    if (g_dropHilite >= 0 && idx != g_dragItemIdx) return;
    int count = (int)g_visualOrder.size();
    int visSlot = -1;
    for (int s = 0; s < count; s++) {
        if (g_visualOrder[s] == idx) { visSlot = s; break; }
    }
    if (visSlot < 0) return;
    int newSlot = visSlot;
    if (idx == g_dragItemIdx) {
        newSlot = g_lastDragTargetVisSlot;
    } else if (g_settings.drag_swap) {
        // Swap: only the icon of the target moves, to the place of origin,
        // once the cursor has stayed on it.
        if (visSlot == g_lastDragTargetVisSlot && g_swapPreviewArmed) newSlot = g_dragVisSlot;
    } else if (g_dragVisSlot < g_lastDragTargetVisSlot) {
        if (visSlot > g_dragVisSlot && visSlot <= g_lastDragTargetVisSlot) newSlot = visSlot - 1;
    } else {
        if (visSlot >= g_lastDragTargetVisSlot && visSlot < g_dragVisSlot) newSlot = visSlot + 1;
    }
    if (newSlot == visSlot) return;
    int owner = g_visualOrder[newSlot];
    *dx = g_dragOrigPos[owner].x - g_dragOrigPos[idx].x;
    *dy = g_dragOrigPos[owner].y - g_dragOrigPos[idx].y;
}

static void CurrentSlideOffset(int idx, double now, int* dx, int* dy) {
    (void)now;
    *dx = 0;
    *dy = 0;
    if (idx < 0 || idx >= (int)g_slide.size()) return;
    const SlideState& st = g_slide[(size_t)idx];
    *dx = (int)lroundf(st.x);
    *dy = (int)lroundf(st.y);
}

// The client area of item i drawn at offset (dx, dy), with the halo.
static RECT SlideItemRect(size_t i, int dx, int dy) {
    const int margin = 8;                   // the halo reaches a little past the cell
    const POINT& o = g_dragOrigPos[i];
    RECT r = { o.x + dx - margin, o.y + dy - margin, o.x + dx + g_dragCellCx + margin, o.y + dy + g_dragCellCy + margin };
    return r;
}

static void QueuePaintRect(const RECT& rc);
static void RequestFrame();
// The target slot changed: every spring gets its new target.
static void RetargetSlide() {
    size_t n = g_dragOrigPos.size();
    if (g_slide.size() != n) g_slide.assign(n, SlideState{ 0, 0, 0, 0, 0, 0 });
    bool snap = g_settings.drag_slide_ms <= 0;
    bool any = false;
    for (size_t i = 0; i < n; i++) {
        int tx = 0, ty = 0;
        TargetSlideOffset((int)i, &tx, &ty);
        SlideState& st = g_slide[i];
        st.tx = (float)tx;
        st.ty = (float)ty;
        if (snap && (st.x != st.tx || st.y != st.ty)) {
            RECT a = SlideItemRect(i, (int)lroundf(st.x), (int)lroundf(st.y)), b = SlideItemRect(i, tx, ty), u;
            UnionRect(&u, &a, &b);
            QueuePaintRect(u);
            st.x = st.tx; st.y = st.ty; st.vx = st.vy = 0;
        }
        if (st.x != st.tx || st.y != st.ty || st.vx != 0 || st.vy != 0) any = true;
    }
    if (!g_slideRunning) g_slideLastMs = NowMs();
    g_slideRunning = any && !snap;
    RequestFrame();
}

// One frame of the slide (called by FrameTick before it paints).
static void SlideStep() {
    if (!g_slideRunning || g_slide.empty() || g_dragOrigPos.size() != g_slide.size()) return;
    double now = NowMs();
    double dt = (now - g_slideLastMs) / 1000.0;
    g_slideLastMs = now;
    if (dt > 0.05) dt = 0.05;
    if (dt <= 0) { RequestFrame(); return; }
    // Ease-out toward the new place (first order: no overshoot, one step a
    // frame); drag_slide_ms is about the time to get there (95 %).
    float tau = (float)(g_settings.drag_slide_ms < 40 ? 40 : g_settings.drag_slide_ms) / 3.0f;
    float k = 1.0f - expf(-(float)(dt * 1000.0) / tau);
    bool moving = false;
    for (size_t i = 0; i < g_slide.size(); i++) {
        SlideState& st = g_slide[i];
        if (st.x == st.tx && st.y == st.ty && st.vx == 0 && st.vy == 0) continue;
        int px = (int)lroundf(st.x), py = (int)lroundf(st.y);
        st.x += (st.tx - st.x) * k;
        st.y += (st.ty - st.y) * k;
        if (fabsf(st.x - st.tx) < 0.5f && fabsf(st.y - st.ty) < 0.5f) {
            st.x = st.tx; st.y = st.ty; st.vx = st.vy = 0;
        } else {
            moving = true;
        }
        int nx = (int)lroundf(st.x), ny = (int)lroundf(st.y);
        if (nx != px || ny != py) {
            RECT a = SlideItemRect(i, px, py), b = SlideItemRect(i, nx, ny), u;
            UnionRect(&u, &a, &b);
            QueuePaintRect(u);
        }
    }
    g_slideRunning = moving;
    if (moving) RequestFrame();
}

// The springs paint at the next frame, right after a screen refresh (no tearing).
static void RepaintSlide(HWND hwndLV) {
    (void)hwndLV;
    RequestFrame();
}

static void StopSlide() {
    g_slide.clear();
    g_slideRunning = false;
    if (g_hwndShellView && IsWindow(g_hwndShellView)) KillTimer(g_hwndShellView, TIMER_DRAG_ANIM);
}

static void SetDragTargetSlot(HWND hwndLV, int slot) {
    if (slot >= 0 && slot != g_lastDragTargetVisSlot) {
        g_lastDragTargetVisSlot = slot;
        if (g_settings.drag_swap) {
            // Passing over an icon moves nothing: the target slides after the
            // cursor stays on it (TIMER_SWAP_ARM), or right away with no delay.
            g_swapPreviewArmed = g_settings.drag_swap_delay_ms <= 0;
            if (!g_swapPreviewArmed && g_hwndShellView)
                SetTimer(g_hwndShellView, TIMER_SWAP_ARM, (UINT)g_settings.drag_swap_delay_ms, NULL);
        }
        RetargetSlide();
        RepaintSlide(hwndLV);
    }
}

// The target slot from the insertion mark of the shell: the dragged icon goes
// before item iItem, or after it with LVIM_AFTER. The slots are counted with
// the dragged icon still in its place of origin.
static void UpdateDragSlotFromInsertMark(HWND hwndLV, int iItem, DWORD flags) {
    if (g_dragItemIdx < 0 || g_dragVisSlot < 0 || iItem < 0) return;
    int count = (int)g_visualOrder.size();
    int k = -1;
    for (int s = 0; s < count; s++) {
        if (g_visualOrder[s] == iItem) { k = s; break; }
    }
    if (k < 0) return;
    int insertAt = (flags & LVIM_AFTER) ? k + 1 : k;      // slot index before the removal
    int target = insertAt > g_dragVisSlot ? insertAt - 1 : insertAt;
    if (target >= count) target = count - 1;
    SetDragTargetSlot(hwndLV, target);
}

// The target slot under the cursor. The shell drops the icon at the insertion
// point that the ListView computes for the cursor (before or after the item
// under it, depending on the side of that item where the cursor is), so the
// preview asks the ListView the same question (LVM_INSERTMARKHITTEST): the
// icon then lands where the preview shows it. The nearest slot is the
// fallback when the ListView has no answer.
static void UpdateVisualDragSlotFromPoint(HWND hwndLV, POINTL ptScreen) {
    if (g_dragItemIdx < 0 || g_dragVisSlot < 0 || !hwndLV || !IsWindow(hwndLV) || g_dragOrigPos.empty()) return;
    POINT pt = { ptScreen.x, ptScreen.y };
    ScreenToClient(hwndLV, &pt);
    // The slot whose icon centre is nearest to the cursor (the cursor holds
    // the centre of the dragged icon). The ListView rule (before or after the
    // item under the cursor, by its half) is not used: it made the icon land
    // one slot short unless it was pushed past the half of the next icon.
    int t = DragSlotForCursor(pt);
    if (t >= 0) SetDragTargetSlot(hwndLV, t);
}

static void EndVisualDragPush() {
    DragPerfReport();
    // The lifted icon lands: in the slot of the drop, or back in its own slot
    // when the drag was cancelled on the desktop. A drop into a folder or into
    // another window has no slot: the icon goes away.
    // The end of a drag can come twice (DoDragDrop and LVN_BEGINDRAG): the
    // second one leaves a landing in flight alone.
    if (!g_liftFly) {
        int landing = -1;
        if (g_liftShown && !g_dropToShell) {
            if (g_dropPlan.valid) landing = g_dropPlan.to;
            else if (IsCursorOverDesktop()) landing = g_dragVisSlot;
        }
        if (landing < 0 || !LandLift(landing)) StopLift();
        static int s_landLogs = 0;
        if (s_landLogs < 6) {
            s_landLogs++;
            FileLog(L"[DesktopEnhancer] Lift: landing slot %d (%s)", landing, g_liftFly ? L"flying" : L"no flight");
        }
    }
    StopSlide();
    g_dragItemIdx = -1;
    g_dragVisSlot = -1;
    g_lastDragTargetVisSlot = -1;
    g_swapPreviewArmed = false;
    if (g_hwndShellView) KillTimer(g_hwndShellView, TIMER_SWAP_ARM);
    g_dragOrigPos.clear();
    g_visualOrder.clear();
}

// The desktop drag state for the whole OLE loop. The shell view usually gets
// LVN_BEGINDRAG first (see WM_NOTIFY), which already set the state and the
// dragged item; this hook covers the drags that start without it.
static HRESULT WINAPI Hook_DoDragDrop(IDataObject* pDataObject, IDropSource* pDropSource,
                                      DWORD dwOKEffect, DWORD* pdwEffect) {
    bool desktopDrag = false;
    POINT pt = {};
    if (g_hwndListView && IsWindow(g_hwndListView) && GetCursorPos(&pt)) {
        HWND under = WindowFromPoint(pt);
        if (under == g_hwndListView || under == g_hwndShellView ||
            (under && IsDesktopFolderView(under))) {
            desktopDrag = true;
        }
    }
    if (desktopDrag) {
        int item = -1;
        POINT client = pt;
        if (ScreenToClient(g_hwndListView, &client)) {
            LVHITTESTINFO ht = {};
            ht.pt = client;
            item = (int)SendMessageW(g_hwndListView, LVM_HITTEST, 0, (LPARAM)&ht);
            if (item < 0) item = -1;
        }
        bool started = g_dragItemIdx >= 0;  // LVN_BEGINDRAG came first
        FileLog(L"[DesktopEnhancer] DoDragDrop: desktop drag, item=%d%s", started ? g_dragItemIdx : item,
                started ? L" (from LVN_BEGINDRAG)" : L"");
        g_isDragging.store(true);
        DispCacheDrag(true);
        if (!started) BeginVisualDragPush(g_hwndListView, item);
        if (g_hwndShellView && IsWindow(g_hwndShellView)) {
            SetTimer(g_hwndShellView, TIMER_DRAG_VISUAL, 30, NULL);
        }
    }
    HRESULT hr = Real_DoDragDrop(pDataObject, pDropSource, dwOKEffect, pdwEffect);
    if (desktopDrag) {
        if (g_hwndShellView && IsWindow(g_hwndShellView)) {
            KillTimer(g_hwndShellView, TIMER_DRAG_VISUAL);
        }
        if (hr == DRAGDROP_S_DROP) { if (!g_dropPlan.valid) CaptureDropPlan(g_hwndListView); }
        else g_dropPlan.valid = false;
        g_dropHilite = -1;
        g_refusedHilite = -1;
        EndVisualDragPush();
        g_isDragging.store(false);
        DispCacheDrag(false);
        if (g_hwndListView && IsWindow(g_hwndListView)) {
            g_dropMs = NowMs();
            RepaintAfterDrop(g_hwndListView, 2000);
            if (g_hwndShellView && IsWindow(g_hwndShellView)) {
                SetTimer(g_hwndShellView, TIMER_LAYOUT_SAVE, 500, NULL);
            }
        }
        FileLog(L"[DesktopEnhancer] DoDragDrop: desktop drag ended hr=0x%08X", (unsigned)hr);
    }
    return hr;
}

// ---------------------------------------------------------------------------
// "Open with" block: IShellFolder::GetUIObjectOf of the desktop folder
// ---------------------------------------------------------------------------
// The shell asks the folder of an item for its IDropTarget when the cursor of a
// drag is over that item; a shortcut or a program answers with a target that
// runs the program with the dropped files ("Open with ..."). During a drag that
// started on the desktop, an item that is not a folder gets no drop target, so
// the shell inserts the dragged icon instead. Folders and the Recycle Bin keep
// their target (moving an icon into them still works).
using GetUIObjectOf_t = HRESULT(STDMETHODCALLTYPE*)(IShellFolder*, HWND, UINT, PCUITEMID_CHILD_ARRAY, REFIID, UINT*, void**);
GetUIObjectOf_t Real_GetUIObjectOf = nullptr;
static const GUID kIIDDropTarget = { 0x00000122, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };

HRESULT STDMETHODCALLTYPE Hook_GetUIObjectOf(IShellFolder* self, HWND hwnd, UINT cidl, PCUITEMID_CHILD_ARRAY apidl,
                                            REFIID riid, UINT* reserved, void** ppv) {
    if (g_settings.block_drag_open_with && g_isDragging.load() && cidl == 1 && apidl && ppv &&
        IsEqualGUID(riid, kIIDDropTarget)) {
        SFGAOF attr = SFGAO_FOLDER;
        if (SUCCEEDED(self->GetAttributesOf(1, apidl, &attr)) && !(attr & SFGAO_FOLDER)) {
            static int s_logged = 0;
            if (s_logged < 20) {
                s_logged++;
                FileLog(L"[DesktopEnhancer] Drag: drop on an item blocked (no \"Open with\")");
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
    }
    return Real_GetUIObjectOf(self, hwnd, cidl, apidl, riid, reserved, ppv);
}

static void HookDesktopFolderUIObject() {
    IShellFolder* desk = nullptr;
    if (FAILED(SHGetDesktopFolder(&desk)) || !desk) {
        FileLog(L"[DesktopEnhancer] Open-with block: no desktop folder");
        return;
    }
    void* fn = (*(void***)desk)[10];        // IUnknown (3), ParseDisplayName, EnumObjects, BindToObject,
                                            // BindToStorage, CompareIDs, CreateViewObject, GetAttributesOf, GetUIObjectOf
    desk->Release();
    BOOL ok = Wh_SetFunctionHook(fn, (void*)Hook_GetUIObjectOf, (void**)&Real_GetUIObjectOf);
    FileLog(L"[DesktopEnhancer] Open-with block: desktop GetUIObjectOf=%p %s", fn, ok ? L"hooked" : L"FAILED");
}

// ---------------------------------------------------------------------------
// Subclass Proc: SysListView32 (Desktop ListView)
// ---------------------------------------------------------------------------
static LRESULT DesktopListViewSubclassInner(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
static LRESULT DesktopListViewSubclassInner2(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
static void DispCacheClear();
static RECT g_lvPaintRect = {};          // update rect of the ListView paint in progress (empty outside)
// The update region of that paint, when it is more than one rectangle (the
// held marquee paints): an item in the rect but not in the region is skipped.
static HRGN g_lvPaintRgn = nullptr;
static bool g_lvPaintRgnValid = false;
static int g_paintHot = -1;               // hot item, read once per paint

// Selection rectangle (marquee): the ListView paints on every mouse move, a
// few times per move, up to hundreds of paints a second with a fast mouse.
// While it runs, a paint that comes less than one frame after the last one
// is held: its area is kept and painted with the next one (at most one paint
// per frame). Desktop thread only.
static bool g_marqueeActive = false;
static double g_marqueeLastPaint = 0;
static HRGN g_marqueePending = nullptr;
static const UINT_PTR kMarqueePaintTimer = 0x200B;
static const double kMarqueeFrameMs = 16.0;
static void FlushMarqueePaint(HWND hWnd) {
    KillTimer(hWnd, kMarqueePaintTimer);
    if (g_marqueePending) {
        InvalidateRgn(hWnd, g_marqueePending, FALSE);
        DeleteObject(g_marqueePending);
        g_marqueePending = nullptr;
    }
}
static void CALLBACK MarqueePaintTimerProc(HWND hWnd, UINT, UINT_PTR, DWORD) {
    FlushMarqueePaint(hWnd);
}
// True: the paint is held (its area validated and kept for the next frame).
static bool HoldMarqueePaint(HWND hWnd) {
    double now = NowMs();
    double wait = kMarqueeFrameMs - (now - g_marqueeLastPaint);
    if (wait <= 0.0) {
        g_marqueeLastPaint = now;
        FlushMarqueePaint(hWnd);            // the held areas join this paint
        return false;
    }
    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    if (!rgn) return false;
    if (GetUpdateRgn(hWnd, rgn, FALSE) == ERROR) {
        DeleteObject(rgn);
        return false;
    }
    ValidateRgn(hWnd, rgn);
    if (g_marqueePending) {
        CombineRgn(g_marqueePending, g_marqueePending, rgn, RGN_OR);
        DeleteObject(rgn);
    } else {
        g_marqueePending = rgn;
    }
    SetTimer(hWnd, kMarqueePaintTimer, (UINT)wait + 1, MarqueePaintTimerProc);
    return true;
}
static void EndMarquee(HWND hWnd) {
    if (!g_marqueeActive) return;
    g_marqueeActive = false;
    FlushMarqueePaint(hWnd);
}


// Fast selection rectangle: a press on the empty desktop is handled here, not
// by the ListView. The rectangle is a translucent child window over the
// ListView (composed by DWM, the icons under it are not painted again), and
// only the icons whose selection changes are set, so only they are painted.
// A click without a drag is given back to the ListView (it clears the
// selection). Ctrl toggles the icons the rectangle touches, Shift adds them.
extern "C" IMAGE_DOS_HEADER __ImageBase;
struct OwnMarquee {
    bool pending = false;                 // the button is down on the empty desktop
    bool active = false;                  // it moved past the drag distance
    POINT anchor = {};
    WPARAM downW = 0;
    std::vector<BYTE> initial;            // the selection before, per item
    std::vector<BYTE> current;            // the selection set by the rectangle, per item
    HWND overlay = nullptr;
};
static OwnMarquee g_om;
static const wchar_t kMarqueeClass[] = L"DesktopIconEnhancerSelection";
static bool g_marqueeClassRegistered = false;

static LRESULT CALLBACK MarqueeOverlayProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_NCHITTEST) return HTTRANSPARENT;
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

// A top-level popup owned by the desktop window, so it stays just above it
// and below every other window. A child window of the ListView would make the
// ListView paint the area it leaves on every move.
static bool EnsureMarqueeClass() {
    if (g_marqueeClassRegistered) return true;
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MarqueeOverlayProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = kMarqueeClass;
    if (!RegisterClassExW(&wc)) {
        // A class of the same name and instance left by an earlier load would
        // send its messages into the unloaded image: it goes, and is made
        // again. While windows of it remain, it cannot go, and the mod's
        // windows are not made (the native rectangle and drag image are used).
        if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS || !UnregisterClassW(wc.lpszClassName, wc.hInstance) ||
            !RegisterClassExW(&wc)) return false;
    }
    g_marqueeClassRegistered = true;
    return true;
}
static HWND EnsureMarqueeOverlay(HWND lv) {
    if (g_om.overlay && IsWindow(g_om.overlay)) return g_om.overlay;
    HINSTANCE inst = (HINSTANCE)&__ImageBase;
    if (!EnsureMarqueeClass()) return nullptr;
    g_om.overlay = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                                   kMarqueeClass, L"", WS_POPUP, 0, 0, 0, 0,
                                   GetAncestor(lv, GA_ROOT), NULL, inst, NULL);
    if (!g_om.overlay) FileLog(L"[DesktopEnhancer] Selection rectangle window failed: %u", GetLastError());
    return g_om.overlay;
}

// The pixels of the rectangle: the inside at 30 %, a 1 px border at 100 %
// (premultiplied), redrawn into one reused DIB.
static HDC g_omDC = nullptr;
static HBITMAP g_omBmp = nullptr;
static HGDIOBJ g_omOldBmp = nullptr;
static DWORD* g_omBits = nullptr;
static int g_omCapW = 0, g_omCapH = 0;
static void FreeMarqueeBitmap() {
    if (g_omDC) {
        if (g_omOldBmp) SelectObject(g_omDC, g_omOldBmp);
        DeleteDC(g_omDC);
    }
    if (g_omBmp) DeleteObject(g_omBmp);
    g_omDC = nullptr;
    g_omBmp = nullptr;
    g_omOldBmp = nullptr;
    g_omBits = nullptr;
    g_omCapW = g_omCapH = 0;
}
static void ShowMarqueeRect(HWND lv, const RECT& client) {
    HWND ov = g_om.overlay;
    int w = client.right - client.left, h = client.bottom - client.top;
    if (!ov || w <= 0 || h <= 0) return;
    if (w > g_omCapW || h > g_omCapH) {
        int cw = std::max(w, g_omCapW), ch = std::max(h, g_omCapH);
        FreeMarqueeBitmap();
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = cw;
        bi.bmiHeader.biHeight = -ch;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        void* bits = nullptr;
        g_omBmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
        if (!g_omBmp) return;
        g_omDC = CreateCompatibleDC(NULL);
        g_omOldBmp = SelectObject(g_omDC, g_omBmp);
        g_omBits = (DWORD*)bits;
        g_omCapW = cw;
        g_omCapH = ch;
    }
    COLORREF c = g_settings.marquee_colors ? MarqueeColor() : GetSysColor(COLOR_HIGHLIGHT);
    COLORREF e = MixColor(c, RGB(255, 255, 255), 45);
    auto premul = [](COLORREF col, int a) -> DWORD {
        return ((DWORD)a << 24) | ((DWORD)(GetRValue(col) * a / 255) << 16) |
               ((DWORD)(GetGValue(col) * a / 255) << 8) | (DWORD)(GetBValue(col) * a / 255);
    };
    DWORD inside = premul(c, 77), border = premul(e, 255);
    for (int y = 0; y < h; y++) {
        DWORD* row = g_omBits + (size_t)y * (size_t)g_omCapW;
        if (y == 0 || y == h - 1) {
            for (int x = 0; x < w; x++) row[x] = border;
        } else {
            row[0] = border;
            for (int x = 1; x < w - 1; x++) row[x] = inside;
            row[w - 1] = border;
        }
    }
    POINT dst = { client.left, client.top };
    ClientToScreen(lv, &dst);
    SIZE size = { w, h };
    POINT src = { 0, 0 };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    UpdateLayeredWindow(ov, NULL, &dst, &size, g_omDC, &src, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(ov)) {
        // just above the desktop window: below the window that is above it
        HWND root = GetAncestor(lv, GA_ROOT);
        HWND above = root ? GetWindow(root, GW_HWNDPREV) : NULL;
        while (above == ov) above = GetWindow(above, GW_HWNDPREV);
        SetWindowPos(ov, above ? above : HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

// --- The lifted icon ---------------------------------------------------------
// While an icon is dragged on the desktop it is drawn by a window of its own
// (the selection rectangle class), centred on the cursor and moved on every
// frame: above every icon of the desktop (the ListView draws its items in index
// order, so an icon drawn there would pass under the icons after it), and
// held in the middle of the cursor. The ListView does not draw it meanwhile:
// its slot in the preview stays empty. At the drop it flies to its slot on a
// spring (a little past it and back), blurred along its motion.
static const int kLiftMargin = 28;          // room for the motion blur around the icon
static HWND g_liftWnd = nullptr;
static HDC g_liftDC = nullptr;
static HBITMAP g_liftBmp = nullptr;
static HGDIOBJ g_liftOldBmp = nullptr;
static DWORD* g_liftBits = nullptr;
static std::vector<DWORD> g_liftSrc;        // the icon and its halo, premultiplied, w x w
static int g_liftW = 0, g_liftC = 0;        // icon box side, canvas side (box + margins)
static int g_liftPad = 0;
static POINT g_liftImgOff = { 0, 0 };       // image square minus item position, client
static POINT g_liftPos = { -100000, -100000 };   // window position now
static int g_liftBlurX = -1, g_liftBlurY = -1;
static float g_flyX = 0, g_flyY = 0, g_flyVx = 0, g_flyVy = 0;   // box top-left, screen
static float g_flyToX = 0, g_flyToY = 0;
static const float kLandTauMs = 45.0f;        // the landing ease (95 % of the way in 3 of these)
static double g_flyLast = 0, g_flyStart = 0;
static void FreeLiftBitmap() {
    if (g_liftDC) {
        if (g_liftOldBmp) SelectObject(g_liftDC, g_liftOldBmp);
        DeleteDC(g_liftDC);
    }
    if (g_liftBmp) DeleteObject(g_liftBmp);
    g_liftDC = nullptr;
    g_liftBmp = nullptr;
    g_liftOldBmp = nullptr;
    g_liftBits = nullptr;
    g_liftSrc.clear();
}
// --- The shadow of the hole ---------------------------------------------------
// Under the lifted icon, in the slot where it will land: a rounded square of
// the size of the icon and its halo, drawn as a sticker with its corner
// folded over: dark glass tinted by the halo colour, a light outline. It
// slides to a new slot on a spring, hides over a folder (the drop goes into
// it), and fades out as soon as the icon is let go (80 ms), before it lands.
static HWND g_holeWnd = nullptr;
static HDC g_holeDC = nullptr;
static HBITMAP g_holeBmp = nullptr;
static HGDIOBJ g_holeOldBmp = nullptr;
static int g_holeW = 0;
static bool g_holeShown = false;
static POINT g_holePos = { -100000, -100000 };   // window position now
static float g_holeX = 0, g_holeY = 0, g_holeVx = 0, g_holeVy = 0;
static double g_holeLast = 0;
// The drop: the shadow fades out where it is, from this time (0 = not fading).
static double g_holeFadeStart = 0;
static const double kHoleFadeMs = 80.0;
static void FreeHoleBitmap() {
    if (g_holeDC) {
        if (g_holeOldBmp) SelectObject(g_holeDC, g_holeOldBmp);
        DeleteDC(g_holeDC);
    }
    if (g_holeBmp) DeleteObject(g_holeBmp);
    g_holeDC = nullptr;
    g_holeBmp = nullptr;
    g_holeOldBmp = nullptr;
    g_holeW = 0;
}
static void HideHole() {
    g_holeShown = false;
    g_holeFadeStart = 0;
    if (g_holeWnd && IsWindow(g_holeWnd)) ShowWindow(g_holeWnd, SW_HIDE);
}
static bool BuildHoleBitmap(int w, float radius, int inset) {
    FreeHoleBitmap();
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -w;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    g_holeBmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!g_holeBmp) return false;
    g_holeDC = CreateCompatibleDC(NULL);
    g_holeOldBmp = SelectObject(g_holeDC, g_holeBmp);
    DWORD* px = (DWORD*)bits;
    // The whole hole is a sticker: its top right corner folded over, corners
    // a little less round than the halo, dark glass tinted by the halo
    // colour, a light outline and a lighter flap.
    COLORREF hc = HaloSelectionColor();
    float hr = (float)GetRValue(hc), hg = (float)GetGValue(hc), hb = (float)GetBValue(hc);
    auto light = [](float c, float k) { return c + (255.0f - c) * k; };
    auto clamp01 = [](float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); };
    // "over" of a straight colour (r, g, b) at alpha a onto a premultiplied pixel
    auto over = [](float* p, float r, float g, float b, float a) {
        p[0] = a + p[0] * (1.0f - a / 255.0f);
        p[1] = r * a / 255.0f + p[1] * (1.0f - a / 255.0f);
        p[2] = g * a / 255.0f + p[2] * (1.0f - a / 255.0f);
        p[3] = b * a / 255.0f + p[3] * (1.0f - a / 255.0f);
    };
    // The sticker is inset from the window (the halo pad and 3 px more): the
    // landing icon covers it whole, no rim shows around it.
    const int ins = std::max(0, std::min(inset, w / 4));
    const int S = w - 2 * ins;
    const float W = (float)S;
    const float rs = std::max(2.0f, (radius - (float)ins) * 0.55f);
    const float f = std::max(6.0f, W * 0.24f);     // folded corner
    for (int y = 0; y < w; y++) {
        for (int x = 0; x < w; x++) {
            int lx = x - ins, ly = y - ins;          // sticker coordinates
            float fx = (float)lx + 0.5f, fy = (float)ly + 0.5f;
            float d = (fx - fy - (W - f)) * 0.70710678f;            // > 0: past the fold
            float body = RoundRectCoverage(lx, ly, S, S, rs) * clamp01(0.5f - d);
            float flap = std::min(std::min(clamp01(fx - (W - f) + 0.5f), clamp01(f - fy + 0.5f)), clamp01(0.5f - d));
            if (body <= 0.0f && flap <= 0.0f) { px[(size_t)y * w + x] = 0; continue; }
            float bodyIn = RoundRectCoverage(lx - 1, ly - 1, S - 2, S - 2, rs - 1.0f) * clamp01(0.5f - (d + 1.0f));
            if (bodyIn > body) bodyIn = body;
            float flapIn = std::min(std::min(clamp01(fx - (W - f) - 0.5f), clamp01(f - fy - 0.5f)), clamp01(-0.5f - d));
            if (flapIn > flap) flapIn = flap;
            float depth = clamp01(1.0f - (float)(ly - 1) / 7.0f);  // a little deeper at the top
            // Under the flap the sticker is in its shadow, darker near the fold.
            float shade = d < 0.0f ? clamp01(1.0f + d / 5.0f) * clamp01(fx - (W - f) + 3.0f) * clamp01(f + 3.0f - fy) : 0.0f;
            float p[4] = { 0, 0, 0, 0 };            // a, r, g, b premultiplied
            over(p, 12.0f, 12.0f, 14.0f, (140.0f + 60.0f * depth) * bodyIn);
            over(p, hr, hg, hb, 46.0f * bodyIn);
            over(p, light(hr, 0.45f), light(hg, 0.45f), light(hb, 0.45f), 170.0f * (body - bodyIn));
            if (shade > 0.0f && flap <= 0.0f) over(p, 0.0f, 0.0f, 0.0f, 70.0f * shade * bodyIn);
            if (flap > 0.0f) {
                over(p, light(hr, 0.62f), light(hg, 0.62f), light(hb, 0.62f), 165.0f * flapIn);
                over(p, light(hr, 0.85f), light(hg, 0.85f), light(hb, 0.85f), 200.0f * (flap - flapIn));
            }
            int A = (int)(p[0] + 0.5f), R = (int)(p[1] + 0.5f), G = (int)(p[2] + 0.5f), Bc = (int)(p[3] + 0.5f);
            if (A > 255) A = 255;
            if (R > A) R = A;
            if (G > A) G = A;
            if (Bc > A) Bc = A;
            px[(size_t)y * w + x] = ((DWORD)A << 24) | ((DWORD)R << 16) | ((DWORD)G << 8) | (DWORD)Bc;
        }
    }
    g_holeW = w;
    return true;
}
// The icon box of slot (the slots of the start of the drag), in screen coordinates.
static bool SlotBoxScreen(int slot, POINT* out);
static void PlaceHole(HWND lv, int x, int y) {
    if (!g_holeWnd || !g_holeDC) return;
    POINT dst = { x, y };
    if (g_holeShown) {
        if (x != g_holePos.x || y != g_holePos.y)
            SetWindowPos(g_holeWnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
        g_holePos = dst;
        return;
    }
    SIZE size = { g_holeW, g_holeW };
    POINT src = { 0, 0 };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    UpdateLayeredWindow(g_holeWnd, NULL, &dst, &size, g_holeDC, &src, 0, &bf, ULW_ALPHA);
    // Right under the lifted icon.
    SetWindowPos(g_holeWnd, g_liftWnd ? g_liftWnd : HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_holeShown = true;
    g_holePos = dst;
    (void)lv;
}
// The shadow eases toward a point (screen, window origin).
static void HoleSpringTo(HWND lv, POINT to) {
    double now = NowMs();
    if (!g_holeShown || g_settings.drag_slide_ms <= 0) {
        g_holeX = (float)to.x; g_holeY = (float)to.y; g_holeVx = g_holeVy = 0;
    } else {
        // First order (no overshoot): drag_slide_ms is about the time to get there.
        double dt = now - g_holeLast;
        if (dt > 50.0) dt = 50.0;
        float tau = (float)(g_settings.drag_slide_ms < 40 ? 40 : g_settings.drag_slide_ms) / 3.0f;
        float k = 1.0f - expf(-(float)dt / tau);
        g_holeX += ((float)to.x - g_holeX) * k;
        g_holeY += ((float)to.y - g_holeY) * k;
    }
    g_holeLast = now;
    PlaceHole(lv, (int)lroundf(g_holeX), (int)lroundf(g_holeY));
}
// Every frame of a drag: the shadow goes to the target slot on a spring.
static void HoleTick(HWND lv) {
    if (!g_holeWnd || !g_holeDC) return;
    POINT to;
    int slot = g_settings.drag_swap && !g_swapPreviewArmed ? g_dragVisSlot : g_lastDragTargetVisSlot;
    if (g_dropHilite >= 0 || !g_liftWnd || !IsWindowVisible(g_liftWnd) || !SlotBoxScreen(slot, &to)) {
        if (g_holeShown) HideHole();
        return;
    }
    HoleSpringTo(lv, to);
}

static void StopLift() {
    g_liftParked = false;
    HideHole();
    FreeHoleBitmap();
    bool was = g_liftShown;
    g_liftShown = false;
    g_liftFly = false;
    if (g_liftWnd && IsWindow(g_liftWnd)) ShowWindow(g_liftWnd, SW_HIDE);
    FreeLiftBitmap();
    if (was && g_hwndListView && g_liftIdx >= 0) {
        RECT pr;
        if (ItemPaintRect(g_hwndListView, g_liftIdx, 2, &pr)) QueuePaintRect(pr);
    }
    g_liftIdx = -1;
}
static void DestroyLiftWindow() {
    StopLift();
    if (g_holeWnd) DestroyWindow(g_holeWnd);
    g_holeWnd = nullptr;
    if (g_liftWnd) DestroyWindow(g_liftWnd);
    g_liftWnd = nullptr;
}
// A box blur of radius r along one axis of the canvas (premultiplied pixels).
static void BlurLiftAxis(int r, bool horizontal) {
    if (r <= 0 || !g_liftBits) return;
    int C = g_liftC;
    std::vector<DWORD> line((size_t)C);
    int n = 2 * r + 1;
    for (int j = 0; j < C; j++) {
        for (int i = 0; i < C; i++) line[(size_t)i] = horizontal ? g_liftBits[(size_t)j * C + i] : g_liftBits[(size_t)i * C + j];
        unsigned sa = 0, sr = 0, sg = 0, sb = 0;
        auto add = [&](int i, int sign) {
            if (i < 0 || i >= C) return;
            DWORD p = line[(size_t)i];
            sa += sign * (p >> 24); sr += sign * ((p >> 16) & 0xFF); sg += sign * ((p >> 8) & 0xFF); sb += sign * (p & 0xFF);
        };
        for (int i = -r; i <= r; i++) add(i, 1);
        for (int i = 0; i < C; i++) {
            DWORD v = ((sa / n) << 24) | ((sr / n) << 16) | ((sg / n) << 8) | (sb / n);
            if (horizontal) g_liftBits[(size_t)j * C + i] = v; else g_liftBits[(size_t)i * C + j] = v;
            add(i - r, -1);
            add(i + r + 1, 1);
        }
    }
}
// The canvas: the icon in the middle, blurred by (bx, by).
static void RenderLift(int bx, int by) {
    if (!g_liftBits || g_liftSrc.empty()) return;
    int C = g_liftC, w = g_liftW, M = kLiftMargin;
    memset(g_liftBits, 0, (size_t)C * (size_t)C * 4);
    for (int y = 0; y < w; y++) memcpy(g_liftBits + (size_t)(y + M) * C + M, g_liftSrc.data() + (size_t)y * w, (size_t)w * 4);
    BlurLiftAxis(bx, true);
    BlurLiftAxis(by, false);
    g_liftBlurX = bx;
    g_liftBlurY = by;
}
// Puts the window with its icon box at (x, y), screen; new pixels when the blur changed.
static void PlaceLift(HWND lv, int x, int y, int bx, int by) {
    if (!g_liftWnd || !g_liftDC) return;
    POINT dst = { x - kLiftMargin, y - kLiftMargin };
    bool visible = IsWindowVisible(g_liftWnd) != FALSE;
    bool redraw = bx != g_liftBlurX || by != g_liftBlurY;
    if (redraw) RenderLift(bx, by);
    if (visible && !redraw) {
        if (dst.x != g_liftPos.x || dst.y != g_liftPos.y)
            SetWindowPos(g_liftWnd, NULL, dst.x, dst.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        g_liftPos = dst;
        return;
    }
    g_liftPos = dst;
    SIZE size = { g_liftC, g_liftC };
    POINT src = { 0, 0 };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    UpdateLayeredWindow(g_liftWnd, NULL, &dst, &size, g_liftDC, &src, 0, &bf, ULW_ALPHA);
    if (!visible) {
        HWND root = GetAncestor(lv, GA_ROOT);
        HWND above = root ? GetWindow(root, GW_HWNDPREV) : NULL;
        while (above && (above == g_liftWnd || above == g_om.overlay)) above = GetWindow(above, GW_HWNDPREV);
        SetWindowPos(g_liftWnd, above ? above : HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}
static void StartLift(HWND lv, int idx) {
    StopLift();
    g_dropToShell = false;
    if (!g_settings.live_drag_push || !lv || idx < 0) return;
    RECT ic = {}, img = {};
    ic.left = LVIR_ICON;
    if (!SendMessageW(lv, LVM_GETITEMRECT, idx, (LPARAM)&ic) || !ImageRectFromIconRect(ic, &img)) return;
    POINT pos = {};
    SendMessageW(lv, LVM_GETITEMPOSITION, idx, (LPARAM)&pos);
    int side = img.right - img.left;
    HIMAGELIST himl = (HIMAGELIST)SendMessageW(lv, LVM_GETIMAGELIST, LVSIL_NORMAL, 0);
    LVITEMW it = {};
    it.mask = LVIF_IMAGE;
    it.iItem = idx;
    if (side <= 0 || !himl || !SendMessageW(lv, LVM_GETITEMW, 0, (LPARAM)&it) || it.iImage < 0) return;
    IImageList* pil = nullptr;
    if (!g_pfnHimlQI || FAILED(g_pfnHimlQI(himl, kIIDImageList, (void**)&pil)) || !pil) {
        FileLog(L"[DesktopEnhancer] Lift: no image list interface");
        return;
    }
    int savedIdx = t_currentItemIndex;
    t_currentItemIndex = idx;
    HBITMAP icon = GetRenderedIcon(pil, it.iImage, side);     // owned by the icon cache
    t_currentItemIndex = savedIdx;
    pil->Release();
    if (!icon) {
        FileLog(L"[DesktopEnhancer] Lift: icon of item %d not ready (reason %d)", idx, t_diagReason);
        return;
    }
    int pad = EffectiveHaloPad();
    int w = side + 2 * pad;
    int C = w + 2 * kLiftMargin;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = C;
    bi.bmiHeader.biHeight = -C;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    g_liftBmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!g_liftBmp) return;
    g_liftDC = CreateCompatibleDC(NULL);
    g_liftOldBmp = SelectObject(g_liftDC, g_liftBmp);
    g_liftBits = (DWORD*)bits;
    memset(bits, 0, (size_t)C * (size_t)C * 4);
    // The icon and its halo drawn once into the canvas, kept as the source.
    if (g_settings.selection_opacity > 0) {
        float radius = (float)(EffectiveRadius(side) + pad);
        int alpha = g_settings.selection_opacity * 255 / 100;
        HBITMAP halo = CachedHaloBitmap(w, radius, HaloSelectionColor(), alpha);
        if (halo) BlitPremultiplied(g_liftDC, kLiftMargin, kLiftMargin, w, w, halo, 255);
    }
    BlitPremultiplied(g_liftDC, kLiftMargin + pad, kLiftMargin + pad, side, side, icon, 255);
    GdiFlush();
    g_liftSrc.assign((size_t)w * (size_t)w, 0);
    for (int y = 0; y < w; y++) memcpy(g_liftSrc.data() + (size_t)y * w, g_liftBits + (size_t)(y + kLiftMargin) * C + kLiftMargin, (size_t)w * 4);
    g_liftW = w;
    g_liftC = C;
    g_liftPad = pad;
    g_liftImgOff = { img.left - pos.x, img.top - pos.y };
    g_liftBlurX = g_liftBlurY = 0;          // the canvas holds the sharp icon
    if (!g_liftWnd || !IsWindow(g_liftWnd)) {
        HWND om = g_om.overlay;
        g_om.overlay = nullptr;             // EnsureMarqueeOverlay makes a new window of the class
        g_liftWnd = EnsureMarqueeOverlay(lv);
        g_om.overlay = om;
    }
    if (!g_liftWnd) { FreeLiftBitmap(); return; }
    if (!g_holeWnd || !IsWindow(g_holeWnd)) {
        HWND om = g_om.overlay;
        g_om.overlay = nullptr;
        g_holeWnd = EnsureMarqueeOverlay(lv);
        g_om.overlay = om;
    }
    if (g_holeWnd) BuildHoleBitmap(w, (float)(EffectiveRadius(side) + pad), pad + 3);
    g_liftIdx = idx;
    g_liftShown = true;
    g_liftFly = false;
    g_liftParked = false;
    g_liftPos = { -100000, -100000 };
    POINT pt;
    if (GetCursorPos(&pt)) PlaceLift(lv, pt.x - w / 2, pt.y - w / 2, 0, 0);
    RECT pr;
    if (ItemPaintRect(lv, idx, 2, &pr)) QueuePaintRect(pr);   // the ListView stops drawing it
    RequestFrame();
}
// The drop: the icon flies from where it is to slot (the slots of the start of
// the drag). False when it cannot (then the caller stops the lift).
static bool SlotBoxScreen(int slot, POINT* out) {
    HWND lv = g_hwndListView;
    if (!lv || slot < 0 || slot >= (int)g_visualOrder.size() || g_dragOrigPos.size() != g_visualOrder.size()) return false;
    int owner = g_visualOrder[(size_t)slot];
    POINT p = { g_dragOrigPos[(size_t)owner].x + g_liftImgOff.x - g_liftPad,
                g_dragOrigPos[(size_t)owner].y + g_liftImgOff.y - g_liftPad };
    ClientToScreen(lv, &p);
    *out = p;
    return true;
}
static bool LandLift(int slot) {
    HWND lv = g_hwndListView;
    if (!g_liftShown || !g_liftWnd || !lv || !IsWindowVisible(g_liftWnd) ||
        slot < 0 || slot >= (int)g_visualOrder.size() || (int)g_dragOrigPos.size() != (int)g_visualOrder.size()) return false;
    int owner = g_visualOrder[(size_t)slot];
    POINT to = { g_dragOrigPos[(size_t)owner].x + g_liftImgOff.x - g_liftPad,
                 g_dragOrigPos[(size_t)owner].y + g_liftImgOff.y - g_liftPad };
    ClientToScreen(lv, &to);
    RECT b = {};
    b.left = LVIR_BOUNDS;
    if (!SendMessageW(lv, LVM_GETITEMRECT, owner, (LPARAM)&b)) return false;
    g_flyDestBounds = b;
    g_flyX = (float)(g_liftPos.x + kLiftMargin);
    g_flyY = (float)(g_liftPos.y + kLiftMargin);
    g_flyVx = g_flyVy = 0;
    g_flyToX = (float)to.x;
    g_flyToY = (float)to.y;
    g_flyStart = g_flyLast = NowMs();
    g_liftFly = true;
    if (g_holeShown) g_holeFadeStart = g_flyStart;   // the shadow goes at once, not with the landing
    g_liftIdx = -1;                         // the indexes change with the drop
    RequestFrame();
    return true;
}
static void FlyStep() {
    HWND lv = g_hwndListView;
    double now = NowMs();
    double dt = (now - g_flyLast) / 1000.0;
    g_flyLast = now;
    if (dt > 0.05) dt = 0.05;
    // Ease-out to the slot (first order: no overshoot, no blur), most of the
    // way in about 0.15 s.
    float k = 1.0f - expf(-(float)(dt * 1000.0) / kLandTauMs);
    g_flyX += (g_flyToX - g_flyX) * k;
    g_flyY += (g_flyToY - g_flyY) * k;
    if (g_holeShown && g_holeDC) {
        // The shadow fades out in kHoleFadeMs where it is, under the flying icon.
        double a = g_holeFadeStart > 0 ? 1.0 - (now - g_holeFadeStart) / kHoleFadeMs : 0.0;
        if (a <= 0.0) {
            HideHole();
        } else {
            SIZE size = { g_holeW, g_holeW };
            POINT src = { 0, 0 };
            BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)lround(255.0 * a), AC_SRC_ALPHA };
            UpdateLayeredWindow(g_holeWnd, NULL, NULL, &size, g_holeDC, &src, 0, &bf, ULW_ALPHA);
        }
    }
    float dist = fabsf(g_flyX - g_flyToX) + fabsf(g_flyY - g_flyToY);
    if (dist < 0.8f || now - g_flyStart > 600.0) {
        // Landed: the ListView draws the icon again, in the same frame the window goes.
        g_liftFly = false;
        if (SwapPending()) {
            // A swap: the shell moves the two icons now, and while it does the
            // ListView shows the cell empty (for about 300 ms). The window stays
            // on the cell until SwapClear has the ListView paint it.
            g_liftParked = true;
            PlaceLift(lv, (int)lroundf(g_flyToX), (int)lroundf(g_flyToY), 0, 0);
            HideHole();
            return;
        }
        if (lv) {
            RECT r = g_flyDestBounds;
            InflateRect(&r, g_liftPad + 4, g_liftPad + 4);
            RedrawWindow(lv, &r, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOCHILDREN);
        }
        StopLift();
        return;
    }
    PlaceLift(lv, (int)lroundf(g_flyX), (int)lroundf(g_flyY), 0, 0);
}
// Every frame while lifted: the window goes to the cursor (hidden while the
// cursor is over another window: a drop there is not on the desktop), or
// flies to its slot after the drop.
static void LiftTick() {
    if (!g_liftShown || !g_liftWnd || !g_hwndListView || g_liftParked) return;
    if (g_liftFly) {
        FlyStep();
        if (g_liftShown) RequestFrame();
        return;
    }
    POINT pt;
    if (GetCursorPos(&pt)) {
        HWND under = WindowFromPoint(pt);
        bool over = under == g_liftWnd || IsCursorOverDesktop();
        if (over) PlaceLift(g_hwndListView, pt.x - g_liftW / 2, pt.y - g_liftW / 2, 0, 0);
        else if (IsWindowVisible(g_liftWnd)) ShowWindow(g_liftWnd, SW_HIDE);
        HoleTick(g_hwndListView);
    }
    RequestFrame();
}

static void SetItemSelected(HWND lv, int idx, bool on) {
    LVITEMW it = {};
    it.stateMask = LVIS_SELECTED;
    it.state = on ? LVIS_SELECTED : 0;
    SendMessageW(lv, LVM_SETITEMSTATE, (WPARAM)idx, (LPARAM)&it);
}

static void StartOwnMarquee(HWND lv) {
    int n = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    g_om.initial.assign((size_t)n, 0);
    if (g_om.downW & (MK_CONTROL | MK_SHIFT)) {
        for (int i = 0; i < n; i++)
            g_om.initial[(size_t)i] = SendMessageW(lv, LVM_GETITEMSTATE, i, LVIS_SELECTED) ? 1 : 0;
    } else {
        SetItemSelected(lv, -1, false);
    }
    g_om.current = g_om.initial;
    g_om.active = true;
    g_marqueeActive = true;                 // no halo glide, at most one paint per frame
    g_marqueeLastPaint = 0;
    EnsureMarqueeOverlay(lv);
}

static void MoveOwnMarquee(HWND lv, POINT pt) {
    RECT r = { std::min(g_om.anchor.x, pt.x), std::min(g_om.anchor.y, pt.y),
               std::max(g_om.anchor.x, pt.x) + 1, std::max(g_om.anchor.y, pt.y) + 1 };
    ShowMarqueeRect(lv, r);
    int n = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    if ((size_t)n != g_om.current.size()) return;   // the desktop changed meanwhile
    bool ctrl = (g_om.downW & MK_CONTROL) != 0, shift = (g_om.downW & MK_SHIFT) != 0;
    for (int i = 0; i < n; i++) {
        RECT b = {};
        b.left = g_settings.hide_labels ? LVIR_ICON : LVIR_SELECTBOUNDS;
        RECT x;
        bool hit = SendMessageW(lv, LVM_GETITEMRECT, i, (LPARAM)&b) && IntersectRect(&x, &b, &r);
        bool was = g_om.initial[(size_t)i] != 0;
        bool want = ctrl ? (was != hit) : (shift ? (was || hit) : hit);
        if ((g_om.current[(size_t)i] != 0) != want) {
            SetItemSelected(lv, i, want);
            g_om.current[(size_t)i] = want ? 1 : 0;
        }
    }
}

static void EndOwnMarquee(HWND lv) {
    if (!g_om.pending) return;
    g_om.pending = false;
    g_om.active = false;
    if (g_om.overlay) ShowWindow(g_om.overlay, SW_HIDE);
    if (GetCapture() == lv) ReleaseCapture();
    EndMarquee(lv);
}

// The secret sequence on the keyboard (defined with the gamepad).
namespace pad {
static bool KeySequence(HWND lv, WPARAM vk, LPARAM lParam);
static bool KeySequenceEatsChar(WPARAM ch);
}

// True: the message was handled here (*res is its result).
static bool OwnMarqueeMessage(HWND lv, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* res) {
    switch (uMsg) {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            // The mod takes the press for its own rectangle, or to give no
            // rectangle at all when the selection rectangle is off.
            if ((g_settings.selection_rectangle && !g_settings.fast_marquee) || g_isDragging.load() ||
                (wParam & (MK_RBUTTON | MK_MBUTTON))) return false;
            LVHITTESTINFO ht = {};
            ht.pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            if ((int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&ht) >= 0) return false;   // on an icon: the ListView
            if (SendMessageW(lv, LVM_GETEDITCONTROL, 0, 0)) return false;   // a rename: the ListView ends it (and keeps the name)
            SetFocus(lv);
            HWND overlay = g_om.overlay;
            g_om = OwnMarquee{};
            g_om.overlay = overlay;
            g_om.pending = true;
            g_om.anchor = ht.pt;
            g_om.downW = wParam;
            SetCapture(lv);
            *res = 0;
            return true;
        }
        case WM_MOUSEMOVE: {
            if (!g_om.pending) return false;
            POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            if (!g_om.active) {
                if (!g_settings.selection_rectangle ||
                    (abs(pt.x - g_om.anchor.x) < GetSystemMetrics(SM_CXDRAG) &&
                     abs(pt.y - g_om.anchor.y) < GetSystemMetrics(SM_CYDRAG))) {
                    *res = 0;
                    return true;
                }
                StartOwnMarquee(lv);
            }
            MoveOwnMarquee(lv, pt);
            *res = 0;
            return true;
        }
        case WM_LBUTTONUP: {
            if (!g_om.pending) return false;
            bool dragged = g_om.active;
            WPARAM dw = g_om.downW;
            EndOwnMarquee(lv);
            // A click on the empty desktop clears the selection (Ctrl or Shift
            // keep it), as the ListView does. Given to the ListView, the press
            // would start its own rectangle, which then waits for a release
            // that already happened.
            if (!dragged && !(dw & (MK_CONTROL | MK_SHIFT))) SetItemSelected(lv, -1, false);
            *res = 0;
            return true;
        }
        case WM_CAPTURECHANGED:
        case WM_CANCELMODE:
            if (g_om.pending && (uMsg == WM_CANCELMODE || (HWND)lParam != lv)) EndOwnMarquee(lv);
            return false;
    }
    return false;
}

// During a drag the ListView paints an item only when its real place is in
// the update region, but the preview draws it somewhere else: a repaint of a
// thin area (the insertion mark of the shell, a slide frame) would erase an
// icon drawn there without drawing it again (the top of the icon cut). Before
// the paint, the region grows by the real and the drawn places of every
// moving icon it touches, until no more icon is touched.
static int g_dragPerfItemsNow = 0;          // items drawn (debug_perf)
static void ExpandDragPaint(HWND lv) {
    if (!(g_settings.live_drag_push && g_isDragging.load()) || g_slide.empty()) return;
    HRGN upd = CreateRectRgn(0, 0, 0, 0);
    if (!upd) return;
    if (GetUpdateRgn(lv, upd, FALSE) <= NULLREGION) { DeleteObject(upd); return; }
    double now = NowMs();
    size_t n = g_slide.size() < g_dragOrigPos.size() ? g_slide.size() : g_dragOrigPos.size();
    int reach = EffectiveHaloPad() + 4;
    std::vector<RECT> paths;
    for (size_t i = 0; i < n; i++) {
        int dx = 0, dy = 0;
        CurrentSlideOffset((int)i, now, &dx, &dy);
        if (dx == 0 && dy == 0) continue;
        RECT b = {};
        b.left = LVIR_BOUNDS;
        if (!SendMessageW(lv, LVM_GETITEMRECT, i, (LPARAM)&b)) continue;
        RECT d = b, u = {};
        OffsetRect(&d, dx, dy);
        UnionRect(&u, &b, &d);
        InflateRect(&u, reach, reach);
        paths.push_back(u);
    }
    std::vector<char> in(paths.size(), 0);
    bool grew = true, any = false;
    for (int pass = 0; grew && pass < 8; pass++) {
        grew = false;
        for (size_t k = 0; k < paths.size(); k++) {
            if (in[k] || !RectInRegion(upd, &paths[k])) continue;
            HRGN p = CreateRectRgnIndirect(&paths[k]);
            if (p) { CombineRgn(upd, upd, p, RGN_OR); DeleteObject(p); }
            in[k] = 1;
            grew = any = true;
        }
    }
    if (any) InvalidateRgn(lv, upd, FALSE);
    DeleteObject(upd);
}

// ---------------------------------------------------------------------------
// Zoom glide: at Ctrl + wheel the icons glide from their old rectangles to the
// new ones on a layered window just above the desktop, drawn by a thread of its
// own, so the motion goes on while the shell builds the image list of the new
// size (the desktop thread stops for a second or more). The ListView draws no
// item during the glide. The refresh after the zoom (F5) can lay the icons out
// again: each one then glides, by its name, to where the refresh put it. Then
// the ListView draws the icons under the window, which fades out once they are
// drawn. The window never moves or resizes during a glide, so the thread's
// UpdateLayeredWindow sends nothing to the desktop thread.
// ---------------------------------------------------------------------------
struct ZoomGlideItem { RECT from, to; HBITMAP bmp; int side; std::wstring name; };
static SRWLOCK g_zgLock = SRWLOCK_INIT;           // g_zgItems, g_zgStart
static SRWLOCK g_zgDrawLock = SRWLOCK_INIT;       // the canvas
static std::vector<ZoomGlideItem> g_zgItems;
static std::vector<ZoomGlideItem> g_zgBefore;     // desktop thread
static int g_zgBeforeSide = 0;
static double g_zgStart = 0;
static std::atomic<int> g_zgState{0};             // 0 idle, 1 gliding, 2 waiting for the paint, 3 fading
static std::atomic<bool> g_zgSecond{false};       // the glide to where the refresh put the icons
static std::atomic<bool> g_zgHideItems{false};
static std::atomic<bool> g_zgPainted{false};
static std::atomic<bool> g_zgStop{false};
static HWND g_zgWnd = nullptr;
static HWND g_zgListView = nullptr;
static HANDLE g_zgThread = nullptr, g_zgEvent = nullptr;
static HDC g_zgDC = nullptr, g_zgSrcDC = nullptr;
static HBITMAP g_zgBmp = nullptr;
static HGDIOBJ g_zgOldBmp = nullptr;
static DWORD* g_zgBits = nullptr;
static RECT g_zgScreen = {};
static UINT g_zgMsg = 0;                          // to the ListView: 1 glide done, 2 faded out, 3 second glide done
static const double kZoomGlideMs = 260.0, kZoomFadeMs = 140.0, kZoomWaitMaxMs = 4500.0;
// The refresh after a zoom (F5) empties the desktop and fills it again: the
// window stays until the items are all back and the list is still.
static const UINT_PTR kZoomRevealTimer = 0x2008;
static int g_zgCount = 0;
static double g_zgGlideDoneMs = 0;
static double g_zgLastItemChangeMs = -1e9;      // an item inserted, deleted or moved, or redraw switched
static const UINT_PTR kZoomPaintTimer = 0x2009;
static int g_zgDrawsAtReveal = 0;
static double g_zgRevealMs = 0;

static float ZoomGlideK(double t) {
    float x = (float)(t / kZoomGlideMs);
    if (x <= 0.0f) return 0.0f;
    if (x >= 1.0f) return 1.0f;
    float u = 1.0f - x;
    return 1.0f - u * u * u;                // ease out
}
static RECT LerpRect(const RECT& a, const RECT& b, float k) {
    auto l = [k](LONG x, LONG y) { return (LONG)lroundf((float)x + ((float)y - (float)x) * k); };
    RECT r = { l(a.left, b.left), l(a.top, b.top), 0, 0 };
    LONG w = l(a.right - a.left, b.right - b.left), h = l(a.bottom - a.top, b.bottom - b.top);
    r.right = r.left + w;
    r.bottom = r.top + h;
    return r;
}
static bool ItemImageScreenRect(HWND lv, int i, RECT* out) {
    RECT ic = {}, img = {};
    ic.left = LVIR_ICON;
    if (!SendMessageW(lv, LVM_GETITEMRECT, i, (LPARAM)&ic) || !ImageRectFromIconRect(ic, &img)) return false;
    MapWindowPoints(lv, NULL, (POINT*)&img, 2);
    *out = img;
    return true;
}
static HBITMAP CopyIconDib(HBITMAP src, int side) {
    DIBSECTION ds = {};
    if (!src || side <= 0 || GetObjectW(src, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits ||
        ds.dsBm.bmWidth != side || abs(ds.dsBm.bmHeight) != side) return nullptr;
    GdiFlush();
    return CreatePremultipliedDib(side, side, (const DWORD*)ds.dsBm.bmBits);
}
static void FreeGlideItems(std::vector<ZoomGlideItem>& v) {
    for (auto& it : v) if (it.bmp) DeleteObject(it.bmp);
    v.clear();
}

// The glide on the graphics card (zoom_gpu): each icon is a DirectComposition
// visual whose place and size are animations that the compositor plays on its
// own, so the glide stays smooth while the shell fills the CPU (the GDI glide
// draws ~4 ms a frame, but its thread waits up to 50 ms for the CPU then). A
// failure falls back to the GDI glide for the session. Used under
// g_zgDrawLock: a glide is built by the desktop thread (or the glide thread),
// and faded by the glide thread.
static std::atomic<bool> g_zgGpu{false};          // the window of the glide is a DirectComposition one
static std::atomic<bool> g_gpuBuild{false};       // the items changed: build the visuals again
static std::atomic<bool> g_gpuBroken{false};
static BYTE g_gpuAlpha = 255;                     // the opacity last committed
static HMODULE g_gpuD3DModule = nullptr, g_gpuDCompModule = nullptr;
static ID3D11Device* g_gpuD3D = nullptr;
static ID3D11DeviceContext* g_gpuCtx = nullptr;
static IDCompositionDevice* g_gpuDev = nullptr;
static IDCompositionTarget* g_gpuTarget = nullptr;
static IDCompositionVisual* g_gpuRoot = nullptr;
static IDCompositionEffectGroup* g_gpuFx = nullptr;
static std::vector<IUnknown*> g_gpuParts;         // the visuals, surfaces, transforms and animations of a glide

template <class T> static void GpuRelease(T*& p) { if (p) { p->Release(); p = nullptr; } }
static void GpuFreeParts() {
    if (g_gpuRoot) g_gpuRoot->RemoveAllVisuals();
    for (IUnknown* u : g_gpuParts) u->Release();
    g_gpuParts.clear();
}
static void GpuShutdown() {
    GpuFreeParts();
    GpuRelease(g_gpuFx);
    GpuRelease(g_gpuRoot);
    GpuRelease(g_gpuTarget);
    GpuRelease(g_gpuDev);
    GpuRelease(g_gpuCtx);
    GpuRelease(g_gpuD3D);
    if (g_gpuDCompModule) { FreeLibrary(g_gpuDCompModule); g_gpuDCompModule = nullptr; }
    if (g_gpuD3DModule) { FreeLibrary(g_gpuD3DModule); g_gpuD3DModule = nullptr; }
}
static void GpuFail(const wchar_t* what, HRESULT hr) {
    FileLog(L"[DesktopEnhancer] Zoom glide on the graphics card: %s failed (0x%08X), drawn by the processor from now on",
            what, (unsigned)hr);
    g_gpuBroken = true;
}
// The devices and the target of the window (desktop thread, window just made).
static bool GpuInit(HWND wnd) {
    typedef HRESULT (WINAPI* D3D11CreateDevice_t)(IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL*,
                                                  UINT, UINT, ID3D11Device**, D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);
    typedef HRESULT (WINAPI* DCompositionCreateDevice_t)(IDXGIDevice*, REFIID, void**);
    g_gpuD3DModule = LoadLibraryW(L"d3d11.dll");
    g_gpuDCompModule = LoadLibraryW(L"dcomp.dll");
    auto createD3D = g_gpuD3DModule ? (D3D11CreateDevice_t)(void*)GetProcAddress(g_gpuD3DModule, "D3D11CreateDevice") : nullptr;
    auto createDComp = g_gpuDCompModule ? (DCompositionCreateDevice_t)(void*)GetProcAddress(g_gpuDCompModule, "DCompositionCreateDevice") : nullptr;
    HRESULT hr = (createD3D && createDComp) ? S_OK : E_NOINTERFACE;
    if (SUCCEEDED(hr)) hr = createD3D(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                      nullptr, 0, D3D11_SDK_VERSION, &g_gpuD3D, nullptr, &g_gpuCtx);
    IDXGIDevice* dxgi = nullptr;
    if (SUCCEEDED(hr)) hr = g_gpuD3D->QueryInterface(__uuidof(IDXGIDevice), (void**)&dxgi);
    if (SUCCEEDED(hr)) hr = createDComp(dxgi, __uuidof(IDCompositionDevice), (void**)&g_gpuDev);
    if (dxgi) dxgi->Release();
    if (SUCCEEDED(hr)) hr = g_gpuDev->CreateTargetForHwnd(wnd, TRUE, &g_gpuTarget);
    if (SUCCEEDED(hr)) hr = g_gpuDev->CreateVisual(&g_gpuRoot);
    if (SUCCEEDED(hr)) hr = g_gpuDev->CreateEffectGroup(&g_gpuFx);
    if (SUCCEEDED(hr)) hr = g_gpuRoot->SetEffect(g_gpuFx);
    if (SUCCEEDED(hr)) hr = g_gpuTarget->SetRoot(g_gpuRoot);
    if (FAILED(hr)) {
        GpuFail(L"starting DirectComposition", hr);
        GpuShutdown();
        return false;
    }
    return true;
}
// a to b in the time of the glide, eased out like ZoomGlideK: 1 - (1 - x)^3.
static IDCompositionAnimation* GpuEaseOut(float a, float b) {
    IDCompositionAnimation* an = nullptr;
    if (FAILED(g_gpuDev->CreateAnimation(&an))) return nullptr;
    g_gpuParts.push_back(an);
    const double T = kZoomGlideMs / 1000.0, d = (double)b - (double)a;
    an->AddCubic(0.0, a, (float)(3.0 * d / T), (float)(-3.0 * d / (T * T)), (float)(d / (T * T * T)));
    an->End(T, b);
    return an;
}
// One visual per icon: its picture, and its place and size from where it
// starts to where it ends.
static bool GpuBuild() {
    GpuFreeParts();
    HRESULT hr = S_OK;
    int built = 0;
    GdiFlush();
    AcquireSRWLockShared(&g_zgLock);
    for (const ZoomGlideItem& it : g_zgItems) {
        DIBSECTION ds = {};
        if (!it.bmp || it.side <= 0 || GetObjectW(it.bmp, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits) continue;
        IDCompositionSurface* surf = nullptr;
        hr = g_gpuDev->CreateSurface(it.side, it.side, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &surf);
        if (FAILED(hr)) break;
        g_gpuParts.push_back(surf);
        ID3D11Texture2D* tex = nullptr;
        POINT at = {};
        hr = surf->BeginDraw(nullptr, __uuidof(ID3D11Texture2D), (void**)&tex, &at);
        if (FAILED(hr)) break;
        D3D11_BOX box = { (UINT)at.x, (UINT)at.y, 0, (UINT)(at.x + it.side), (UINT)(at.y + it.side), 1 };
        g_gpuCtx->UpdateSubresource(tex, 0, &box, ds.dsBm.bmBits, (UINT)it.side * 4, 0);   // premultiplied, top-down
        tex->Release();
        hr = surf->EndDraw();
        if (FAILED(hr)) break;
        IDCompositionVisual* v = nullptr;
        IDCompositionScaleTransform* scale = nullptr;
        hr = g_gpuDev->CreateVisual(&v);
        if (FAILED(hr)) break;
        g_gpuParts.push_back(v);
        hr = g_gpuDev->CreateScaleTransform(&scale);
        if (FAILED(hr)) break;
        g_gpuParts.push_back(scale);
        IDCompositionAnimation* ax = GpuEaseOut((float)(it.from.left - g_zgScreen.left), (float)(it.to.left - g_zgScreen.left));
        IDCompositionAnimation* ay = GpuEaseOut((float)(it.from.top - g_zgScreen.top), (float)(it.to.top - g_zgScreen.top));
        IDCompositionAnimation* as = GpuEaseOut((float)(it.from.right - it.from.left) / (float)it.side,
                                                (float)(it.to.right - it.to.left) / (float)it.side);
        if (!ax || !ay || !as) { hr = E_OUTOFMEMORY; break; }
        scale->SetScaleX(as);
        scale->SetScaleY(as);
        v->SetContent(surf);
        v->SetTransform(scale);
        v->SetOffsetX(ax);
        v->SetOffsetY(ay);
        v->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR);
        hr = g_gpuRoot->AddVisual(v, TRUE, nullptr);   // on top: the later items over the earlier, as in GDI
        if (FAILED(hr)) break;
        built++;
    }
    ReleaseSRWLockShared(&g_zgLock);
    if (SUCCEEDED(hr)) hr = g_gpuFx->SetOpacity(1.0f);
    if (SUCCEEDED(hr)) hr = g_gpuDev->Commit();
    if (SUCCEEDED(hr)) hr = g_gpuDev->WaitForCommitCompletion();   // on the screen before the window shows
    if (SUCCEEDED(hr)) {
        g_gpuAlpha = 255;
        AcquireSRWLockExclusive(&g_zgLock);
        g_zgStart = NowMs();                        // the compositor starts the motion now
        ReleaseSRWLockExclusive(&g_zgLock);
    }
    if (FAILED(hr)) {
        GpuFail(L"building the glide", hr);
        return false;
    }
    return built > 0;
}
static void GpuRender(BYTE alpha) {
    if (!g_gpuDev || g_gpuBroken.load()) return;
    if (g_gpuBuild.exchange(false) && !GpuBuild()) return;
    // The compositor plays the glide; only the opacity of the fade is set
    // here, and set again after a fade a new glide interrupted.
    if (alpha == g_gpuAlpha) return;
    if (SUCCEEDED(g_gpuFx->SetOpacity(alpha / 255.0f)) && SUCCEEDED(g_gpuDev->Commit())) g_gpuAlpha = alpha;
}

// The icon src (side x side, premultiplied BGRA, top-down) scaled to the
// rectangle (x, y, w, h) of the canvas (W x H, top-down), bilinear, drawn over
// it. AlphaBlend scales by the nearest pixel, and the icons looked pixelated
// while they glided; this costs about the same (two pixel lanes per multiply).
static inline DWORD LerpPx(DWORD a, DWORD b, DWORD w) {        // w: 0..256, the share of b
    DWORD rb = (((a & 0xFF00FFu) * (256u - w) + (b & 0xFF00FFu) * w) >> 8) & 0xFF00FFu;
    DWORD ag = (((a >> 8) & 0xFF00FFu) * (256u - w) + ((b >> 8) & 0xFF00FFu) * w) & 0xFF00FF00u;
    return rb | ag;
}
static void BlendScaledBilinear(DWORD* dst, int W, int H, int x, int y, int w, int h, const DWORD* srcPx, int side) {
    if (!dst || !srcPx || w <= 0 || h <= 0 || side <= 0) return;
    int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
    int x1 = x + w > W ? W : x + w, y1 = y + h > H ? H : y + h;
    if (x0 >= x1 || y0 >= y1) return;
    // 16.16 source coordinate of each destination pixel centre
    const long long stepX = ((long long)side << 16) / w, stepY = ((long long)side << 16) / h;
    static thread_local std::vector<int> colIdx, colW;
    colIdx.resize((size_t)(x1 - x0));
    colW.resize((size_t)(x1 - x0));
    for (int dx = x0; dx < x1; dx++) {
        long long f = (long long)(dx - x) * stepX + stepX / 2 - 32768;
        if (f < 0) f = 0;
        int i = (int)(f >> 16);
        if (i >= side - 1) { i = side - 1; f = (long long)i << 16; }
        colIdx[(size_t)(dx - x0)] = i;
        colW[(size_t)(dx - x0)] = (int)((f >> 8) & 255);
    }
    for (int dy = y0; dy < y1; dy++) {
        long long f = (long long)(dy - y) * stepY + stepY / 2 - 32768;
        if (f < 0) f = 0;
        int iy = (int)(f >> 16);
        if (iy >= side - 1) { iy = side - 1; f = (long long)iy << 16; }
        DWORD wy = (DWORD)((f >> 8) & 255);
        const DWORD* r0 = srcPx + (size_t)iy * side;
        const DWORD* r1 = srcPx + (size_t)(iy + 1 < side ? iy + 1 : iy) * side;
        DWORD* out = dst + (size_t)dy * W;
        for (int dx = x0; dx < x1; dx++) {
            int i = colIdx[(size_t)(dx - x0)];
            DWORD wx = (DWORD)colW[(size_t)(dx - x0)];
            int i1 = i + 1 < side ? i + 1 : i;
            DWORD top = LerpPx(r0[i], r0[i1], wx), bot = LerpPx(r1[i], r1[i1], wx);
            DWORD s = LerpPx(top, bot, wy);
            DWORD sa = s >> 24;
            if (sa == 0) continue;
            DWORD& d = out[dx];
            if (sa == 255 || d == 0) { d = s; continue; }
            DWORD k = 255u - sa;
            DWORD rb = (((d & 0xFF00FFu) * k + 0x800080u) >> 8) & 0xFF00FFu;
            DWORD ag = (((d >> 8) & 0xFF00FFu) * k + 0x800080u) & 0xFF00FF00u;
            d = s + (rb | ag);
        }
    }
}

// Draws the frame of now into the canvas and puts it on the window
// (g_zgDrawLock held).
static BYTE g_zgLastAlpha = 255;
static void ZoomGlideDrawLocked(BYTE alpha) {
    if (!g_zgDC || !g_zgBits || !g_zgSrcDC || !g_zgWnd) return;
    g_zgLastAlpha = alpha;
    {
        int W = g_zgScreen.right - g_zgScreen.left, H = g_zgScreen.bottom - g_zgScreen.top;
        memset(g_zgBits, 0, (size_t)W * (size_t)H * 4);
        AcquireSRWLockShared(&g_zgLock);
        float k = ZoomGlideK(NowMs() - g_zgStart);
        BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
        for (const ZoomGlideItem& it : g_zgItems) {
            if (!it.bmp) continue;
            RECT r = LerpRect(it.from, it.to, k);
            DIBSECTION ds = {};
            if (GetObjectW(it.bmp, sizeof(ds), &ds) == sizeof(ds) && ds.dsBm.bmBits && ds.dsBmih.biHeight < 0 &&
                ds.dsBm.bmWidth == it.side && -ds.dsBmih.biHeight == it.side) {
                BlendScaledBilinear(g_zgBits, W, H, r.left - g_zgScreen.left, r.top - g_zgScreen.top,
                                    r.right - r.left, r.bottom - r.top, (const DWORD*)ds.dsBm.bmBits, it.side);
                continue;
            }
            HGDIOBJ old = SelectObject(g_zgSrcDC, it.bmp);
            AlphaBlend(g_zgDC, r.left - g_zgScreen.left, r.top - g_zgScreen.top, r.right - r.left, r.bottom - r.top,
                       g_zgSrcDC, 0, 0, it.side, it.side, bf);
            SelectObject(g_zgSrcDC, old);
        }
        ReleaseSRWLockShared(&g_zgLock);
        GdiFlush();
        POINT dst = { g_zgScreen.left, g_zgScreen.top };
        SIZE size = { W, H };
        POINT src = { 0, 0 };
        BLENDFUNCTION wb = { AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA };
        static int s_fails = 0;
        // The same position and size on every frame: without them the window
        // keeps showing its first frame (the call succeeds, nothing changes).
        if (!UpdateLayeredWindow(g_zgWnd, NULL, &dst, &size, g_zgDC, &src, 0, &wb, ULW_ALPHA) && s_fails++ < 3) {
            FileLog(L"[DesktopEnhancer] Zoom glide: UpdateLayeredWindow failed (%u)", GetLastError());
        }
    }
}
static void ZoomGlideRender(BYTE alpha) {
    AcquireSRWLockExclusive(&g_zgDrawLock);
    if (g_zgGpu.load()) GpuRender(alpha);
    else ZoomGlideDrawLocked(alpha);
    ReleaseSRWLockExclusive(&g_zgDrawLock);
}

static DWORD WINAPI ZoomGlideThreadProc(LPVOID) {
    while (!g_zgStop.load()) {
        WaitForSingleObject(g_zgEvent, INFINITE);
        double waitStart = NowMs(), fadeStart = 0;
        int frames = 0;
        double first = NowMs(), worst = 0, prev = first, drawWorst = 0, drawSum = 0;
        int kW = 0, kH = 0;
        while (!g_zgStop.load()) {
            int st = g_zgState.load();
            if (st == 0) break;
            double now = NowMs();
            if (st == 1) {
                double d0 = NowMs();
                ZoomGlideRender(255);
                double d = NowMs() - d0;
                drawSum += d;
                if (d > drawWorst) drawWorst = d;
                kW = g_zgScreen.right - g_zgScreen.left; kH = g_zgScreen.bottom - g_zgScreen.top;
                frames++;
                double t;
                AcquireSRWLockShared(&g_zgLock);
                t = now - g_zgStart;
                ReleaseSRWLockShared(&g_zgLock);
                if (t >= kZoomGlideMs) {
                    int expect = 1;
                    if (g_zgState.compare_exchange_strong(expect, 2)) {
                        waitStart = now;
                        PostMessageW(g_zgListView, g_zgMsg, g_zgSecond.load() ? 3 : 1, 0);
                    }
                }
            } else if (st == 2) {
                if (g_zgPainted.load() || now - waitStart > kZoomWaitMaxMs) {
                    int expect = 2;
                    if (g_zgState.compare_exchange_strong(expect, 3)) fadeStart = now;
                }
            } else if (st == 3) {
                double a = 1.0 - (now - fadeStart) / kZoomFadeMs;
                if (a <= 0.0) {
                    ZoomGlideRender(0);
                    int expect = 3;
                    if (g_zgState.compare_exchange_strong(expect, 0)) {
                        PostMessageW(g_zgListView, g_zgMsg, 2, 0);
                        if (g_settings.debug_perf) {
                            FileLog(L"[DesktopEnhancer] Zoom glide: %d frames, worst gap while moving %.0f ms, "
                                    L"drawing %.1f ms a frame (worst %.1f), canvas %dx%d, %.0f ms in all%s",
                                    frames, worst, frames ? drawSum / frames : 0.0, drawWorst, kW, kH, now - first,
                                    g_zgGpu.load() ? L" (graphics card)" : L"");
                        }
                    }
                    break;
                }
                ZoomGlideRender((BYTE)(a * 255.0));
                frames++;
            }
            double gap = now - prev;
            if (st != 2 && gap > worst) worst = gap;
            prev = now;
            double before = NowMs();
            if (FAILED(DwmFlush()) || NowMs() - before < 3.0) Sleep(8);
        }
    }
    return 0;
}

// The rectangle the icons cover, from where they start to where they end (a
// few pixels more for the rounding of the motion).
static RECT GlideBounds(const std::vector<ZoomGlideItem>& items) {
    RECT u = {};
    for (const ZoomGlideItem& it : items) {
        if (!it.bmp) continue;
        RECT a = it.from, b = it.to;
        if (IsRectEmpty(&u)) u = a; else UnionRect(&u, &u, &a);
        UnionRect(&u, &u, &b);
    }
    InflateRect(&u, 4, 4);
    return u;
}

// The window and its canvas cover only the rectangle of the icons (want),
// inside the ListView: at 4K a canvas of the whole screen was 33 MB a frame.
static bool EnsureZoomGlideWindow(HWND lv, const RECT& want) {
    RECT lr = {}, wr = {};
    GetWindowRect(lv, &lr);
    if (!IntersectRect(&wr, &want, &lr)) return false;
    int W = wr.right - wr.left, H = wr.bottom - wr.top;
    if (W <= 0 || H <= 0) return false;
    // A switch of zoom_gpu takes a new window (between glides).
    bool wantGpu = g_settings.zoom_gpu && !g_gpuBroken;
    if (g_zgWnd && IsWindow(g_zgWnd) && wantGpu != g_zgGpu.load() && g_zgState.load() == 0) {
        AcquireSRWLockExclusive(&g_zgDrawLock);
        GpuShutdown();
        g_zgGpu.store(false);
        ReleaseSRWLockExclusive(&g_zgDrawLock);
        DestroyWindow(g_zgWnd);
        g_zgWnd = nullptr;
    }
    if (!g_zgWnd || !IsWindow(g_zgWnd)) {
        if (wantGpu && EnsureMarqueeClass()) {
            // No redirection bitmap: the window shows only its visuals.
            g_zgWnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                                      kMarqueeClass, L"", WS_POPUP, 0, 0, 0, 0, GetAncestor(lv, GA_ROOT), NULL,
                                      (HINSTANCE)&__ImageBase, NULL);
            if (g_zgWnd && GpuInit(g_zgWnd)) {
                g_zgGpu.store(true);
            } else if (g_zgWnd) {
                DestroyWindow(g_zgWnd);
                g_zgWnd = nullptr;
            }
        }
        if (!g_zgWnd) {
            HWND om = g_om.overlay;
            g_om.overlay = nullptr;         // EnsureMarqueeOverlay makes a new window of the class
            g_zgWnd = EnsureMarqueeOverlay(lv);
            g_om.overlay = om;
        }
        if (!g_zgWnd) return false;
    }
    if (g_zgGpu.load()) {
        // The window of the visuals covers the whole ListView and does not
        // move with the glide (with no redirection bitmap its size costs
        // nothing), so no visual shows against another origin; no canvas.
        AcquireSRWLockExclusive(&g_zgDrawLock);
        bool place = !EqualRect(&lr, &g_zgScreen);
        g_zgScreen = lr;
        ReleaseSRWLockExclusive(&g_zgDrawLock);
        if (place) SetWindowPos(g_zgWnd, NULL, lr.left, lr.top, lr.right - lr.left, lr.bottom - lr.top, SWP_NOZORDER | SWP_NOACTIVATE);
    } else {
        AcquireSRWLockExclusive(&g_zgDrawLock);
        if (!g_zgSrcDC) g_zgSrcDC = CreateCompatibleDC(NULL);
        if (!g_zgBmp || !EqualRect(&wr, &g_zgScreen)) {
            if (g_zgDC) { SelectObject(g_zgDC, g_zgOldBmp); DeleteDC(g_zgDC); g_zgDC = nullptr; }
            if (g_zgBmp) { DeleteObject(g_zgBmp); g_zgBmp = nullptr; }
            BITMAPINFO bi = {};
            bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
            bi.bmiHeader.biWidth = W;
            bi.bmiHeader.biHeight = -H;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            void* bits = nullptr;
            g_zgBmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
            if (g_zgBmp) {
                g_zgDC = CreateCompatibleDC(NULL);
                g_zgOldBmp = SelectObject(g_zgDC, g_zgBmp);
                g_zgBits = (DWORD*)bits;
                g_zgScreen = wr;
                // The new place goes to the window here, on the desktop thread:
                // moved by the glide thread, the window would wait for this
                // thread (WM_WINDOWPOSCHANGING) while that thread holds the lock
                // this one waits for.
                ZoomGlideDrawLocked(g_zgLastAlpha);
            }
        }
        bool ok = g_zgBmp && g_zgDC && g_zgSrcDC;
        ReleaseSRWLockExclusive(&g_zgDrawLock);
        if (!ok) return false;
    }
    if (!g_zgMsg) g_zgMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.ZoomGlide");
    if (!g_zgThread) {
        g_zgStop.store(false);
        g_zgEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
        if (g_zgEvent) g_zgThread = CreateThread(NULL, 0, ZoomGlideThreadProc, NULL, 0, NULL);
        if (!g_zgThread) return false;
        // A frame takes a few ms, but the threads of the shell fill the CPU
        // while it builds the image list of the new size: the glide goes first.
        SetThreadPriority(g_zgThread, THREAD_PRIORITY_HIGHEST);
    }
    return true;
}

// Before the zoom (desktop thread): the icons where they are now. A zoom during
// a glide goes on from where the gliding icons are.
static void ZoomGlideCapture(HWND lv) {
    FreeGlideItems(g_zgBefore);
    g_zgBeforeSide = 0;
    if (!g_settings.zoom_transition || !lv) return;
    g_zgBeforeSide = GetCurrentDesktopIconSize(lv);
    if (g_zgState.load() != 0) {
        double now = NowMs();
        AcquireSRWLockShared(&g_zgLock);
        float k = ZoomGlideK(now - g_zgStart);
        for (const ZoomGlideItem& it : g_zgItems) {
            ZoomGlideItem b = it;
            b.from = LerpRect(it.from, it.to, k);
            b.bmp = CopyIconDib(it.bmp, it.side);
            g_zgBefore.push_back(b);
        }
        ReleaseSRWLockShared(&g_zgLock);
        return;
    }
    int n = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    for (int i = 0; i < n; i++) {
        ZoomGlideItem b = {};
        HBITMAP src = i < (int)g_drawnIcon.size() ? g_drawnIcon[(size_t)i] : nullptr;
        bool alive = false;
        if (src) for (const CachedIcon& c : g_iconCache) if (c.bmp == src) { alive = true; break; }
        if (alive && ItemImageScreenRect(lv, i, &b.from)) {
            b.side = g_drawnSide[(size_t)i];
            b.bmp = CopyIconDib(src, b.side);
            GetDesktopItemName(lv, i, &b.name);
        }
        g_zgBefore.push_back(b);            // one per index, empty when not known
    }
}

// After the zoom (desktop thread): the new rectangles, then the glide.
// The icon layer: the DefView, a layered child window over the wallpaper (its
// own window, behind). Made transparent while the glide shows the icons, the
// old icons leave at once and the wallpaper, live, shows in their place; it is
// a change of the compositor, so no paint is needed (the shell holds the paint
// of the ListView while it rebuilds the view, 200-400 ms). Never left hidden:
// shown when the ListView draws the icons again, at the end of the glide, at
// unload, and at most 6 s later by a timer.
static HWND g_zgLayerWnd = nullptr;
static COLORREF g_zgLayerKey = 0;
static BYTE g_zgLayerAlpha = 255;
static DWORD g_zgLayerFlags = 0;
static const UINT_PTR kZoomLayerTimer = 0x200E;
static void ZoomLayerShow() {
    HWND dv = g_zgLayerWnd;
    if (!dv) return;
    g_zgLayerWnd = nullptr;
    if (g_hwndListView) KillTimer(g_hwndListView, kZoomLayerTimer);
    COLORREF key = 0;
    BYTE a = 0;
    DWORD fl = 0;
    // Put back only the value the mod set (the shell may have set its own).
    if (IsWindow(dv) && GetLayeredWindowAttributes(dv, &key, &a, &fl) && a == 0)
        SetLayeredWindowAttributes(dv, g_zgLayerKey, g_zgLayerAlpha, g_zgLayerFlags);
}
static void CALLBACK ZoomLayerTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    ZoomLayerShow();
}
static void ZoomLayerHide(HWND lv) {
    if (g_zgLayerWnd || !lv) return;
    HWND dv = GetParent(lv);
    COLORREF key = 0;
    BYTE a = 0;
    DWORD fl = 0;
    // Only a layer by alpha (Windows 11): elsewhere the ghost stays as it was.
    if (!dv || !(GetWindowLongW(dv, GWL_EXSTYLE) & WS_EX_LAYERED)) return;
    if (!GetLayeredWindowAttributes(dv, &key, &a, &fl) || !(fl & LWA_ALPHA) || a == 0) return;
    if (!SetLayeredWindowAttributes(dv, key, 0, fl)) return;
    g_zgLayerWnd = dv;
    g_zgLayerKey = key;
    g_zgLayerAlpha = a;
    g_zgLayerFlags = fl;
    SetTimer(lv, kZoomLayerTimer, 6000, ZoomLayerTimerProc);
}
static void ZoomGlideStart(HWND lv) {
    if (g_zgBefore.empty()) return;
    int side = GetCurrentDesktopIconSize(lv);
    if (side == g_zgBeforeSide) { FreeGlideItems(g_zgBefore); return; }
    std::vector<ZoomGlideItem> items;
    for (size_t i = 0; i < g_zgBefore.size(); i++) {
        ZoomGlideItem b = g_zgBefore[i];
        if (b.bmp && ItemImageScreenRect(lv, (int)i, &b.to)) items.push_back(b);
        else if (b.bmp) DeleteObject(b.bmp);
    }
    g_zgBefore.clear();
    if (items.empty() || !EnsureZoomGlideWindow(lv, GlideBounds(items))) { FreeGlideItems(items); return; }
    g_zgListView = lv;
    g_zgCount = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    AcquireSRWLockExclusive(&g_zgLock);
    FreeGlideItems(g_zgItems);
    g_zgItems.swap(items);
    g_zgStart = NowMs();
    ReleaseSRWLockExclusive(&g_zgLock);
    g_zgPainted.store(false);
    g_zgSecond.store(false);
    KillTimer(lv, kZoomPaintTimer);
    g_zgHideItems.store(true);
    bool wasIdle = g_zgState.exchange(1) == 0;
    g_gpuBuild.store(true);
    ZoomGlideRender(255);                   // the first frame (and the new place) from this thread
    if (g_zgGpu.load() && g_gpuBroken.load()) {
        // The graphics card failed: no glide this time, the processor draws
        // the next one (the window is switched while no glide runs).
        g_zgState.store(0);
        g_zgHideItems.store(false);
        ShowWindow(g_zgWnd, SW_HIDE);
        InvalidateRect(lv, NULL, TRUE);
        return;
    }
    if (wasIdle || !IsWindowVisible(g_zgWnd)) {
        HWND root = GetAncestor(lv, GA_ROOT);
        HWND above = root ? GetWindow(root, GW_HWNDPREV) : NULL;
        while (above && (above == g_zgWnd || above == g_liftWnd || above == g_om.overlay)) above = GetWindow(above, GW_HWNDPREV);
        SetWindowPos(g_zgWnd, above ? above : HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    // The old icons leave at once (no ghost under the glide): the layer of
    // the icons is transparent until the ListView draws them again.
    ZoomLayerHide(lv);
    SetEvent(g_zgEvent);
    InvalidateRect(lv, NULL, TRUE);
}

static void CALLBACK ZoomGlideRevealTimerProc(HWND hwnd, UINT, UINT_PTR, DWORD);

// The refresh can put the icons in other places: each one glides, by its name,
// from where the first glide left it to where it is now. True if one moves.
static bool ZoomGlideRetarget(HWND lv) {
    // An auto-arranged list lays the items out when it paints: a paint first
    // (the items still hidden), then the rectangles are the ones it will draw.
    InvalidateRect(lv, NULL, TRUE);
    UpdateWindow(lv);
    int n = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    std::unordered_map<std::wstring, std::vector<int>> byName;
    for (int i = n - 1; i >= 0; i--) {
        std::wstring name;
        if (GetDesktopItemName(lv, i, &name) && !name.empty()) byName[name].push_back(i);
    }
    bool moved = false;
    AcquireSRWLockExclusive(&g_zgLock);
    for (ZoomGlideItem& it : g_zgItems) {
        it.from = it.to;
        auto f = byName.find(it.name);
        if (it.name.empty() || f == byName.end() || f->second.empty()) continue;
        int i = f->second.back();
        f->second.pop_back();
        RECT nr = {};
        if (!ItemImageScreenRect(lv, i, &nr)) continue;
        if (!EqualRect(&nr, &it.from)) moved = true;
        it.to = nr;
    }
    RECT need = GlideBounds(g_zgItems);
    if (moved) g_zgStart = NowMs();
    ReleaseSRWLockExclusive(&g_zgLock);
    // Only while the glide waits for the paint: a window already fading is not
    // made opaque again (the switch back to gliding fails then anyway).
    if (!moved || g_zgState.load() != 2) return moved;
    g_gpuBuild.store(true);                     // new paths for the visuals
    RECT lr = {}, both = {};
    GetWindowRect(lv, &lr);
    IntersectRect(&need, &need, &lr);
    UnionRect(&both, &need, &g_zgScreen);
    if (!EqualRect(&both, &g_zgScreen) && EnsureZoomGlideWindow(lv, both)) {
        ZoomGlideRender(255);               // the larger window placed from this thread (the glide thread waits)
    }
    return moved;
}

static void CALLBACK ZoomGlidePaintTimerProc(HWND hwnd, UINT, UINT_PTR, DWORD);
// The ListView draws the icons again under the window, which fades once the
// icons are drawn (or at most 1.5 s later).
static void ZoomGlideUnhide(HWND lv) {
    ZoomLayerShow();                        // under the window, which fades once the icons are drawn
    g_zgHideItems.store(false);
    g_zgDrawsAtReveal = g_zgItemDraws.load();
    g_zgRevealMs = NowMs();
    InvalidateRect(lv, NULL, TRUE);
    UpdateWindow(lv);
    SetTimer(lv, kZoomPaintTimer, 30, ZoomGlidePaintTimerProc);
}
static void CALLBACK ZoomGlidePaintTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    if (g_zgState.load() != 2) { KillTimer(hwnd, id); return; }
    int draws = g_zgItemDraws.load() - g_zgDrawsAtReveal;
    double waited = NowMs() - g_zgRevealMs;
    if (draws < g_zgCount * 9 / 10 && waited < 1500.0) return;
    KillTimer(hwnd, id);
    g_zgPainted.store(true);
}

// The glide is done: the ListView draws the icons again once the refresh of
// the zoom has emptied and filled the desktop (or at most 3.5 s later).
static void ZoomGlideTryReveal(HWND lv) {
    KillTimer(lv, kZoomRevealTimer);
    if (g_zgState.load() != 2) return;      // a new zoom started another glide
    double now = NowMs();
    int n = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    bool refreshed = g_zoomRefreshPostedMs < g_zgStart - 50.0 ||          // no refresh for this zoom
                     now - g_zoomRefreshPostedMs > 150.0;                // handled before this timer
    bool ready = !g_zoomRefreshPending && refreshed && n == g_zgCount && now - g_zgLastItemChangeMs > 300.0;
    if (!ready && now - g_zgGlideDoneMs >= 3500.0) {
        FileLog(L"[DesktopEnhancer] Zoom glide: not ready (pending %d, refresh %.0f ms ago, items %d of %d, last change %.0f ms ago)",
                g_zoomRefreshPending ? 1 : 0, now - g_zoomRefreshPostedMs, n, g_zgCount, now - g_zgLastItemChangeMs);
    }
    if (!ready && now - g_zgGlideDoneMs < 3500.0) {
        SetTimer(lv, kZoomRevealTimer, 60, ZoomGlideRevealTimerProc);
        return;
    }
    bool moved = ZoomGlideRetarget(lv);
    int expect = 2;
    if (moved) {
        g_zgSecond.store(true);
        if (g_zgState.compare_exchange_strong(expect, 1)) return;   // the thread glides on
        g_zgSecond.store(false);
    }
    ZoomGlideUnhide(lv);
}
static void CALLBACK ZoomGlideRevealTimerProc(HWND hwnd, UINT, UINT_PTR, DWORD) { ZoomGlideTryReveal(hwnd); }

// The messages of the glide thread, on the desktop thread.
static void ZoomGlideMessage(HWND lv, WPARAM step) {
    if (step == 1) {
        if (g_zgState.load() != 2) return;   // a new zoom started another glide
        g_zgGlideDoneMs = NowMs();
        ZoomGlideTryReveal(lv);
        return;
    }
    if (step == 3) {
        if (g_zgState.load() != 2 || !g_zgSecond.load()) return;
        g_zgSecond.store(false);
        ZoomGlideUnhide(lv);
        return;
    }
    if (step == 2) {
        if (g_zgState.load() != 0) return;
        ZoomLayerShow();
        g_zgHideItems.store(false);
        if (g_zgWnd) ShowWindow(g_zgWnd, SW_HIDE);
        AcquireSRWLockExclusive(&g_zgLock);
        FreeGlideItems(g_zgItems);
        ReleaseSRWLockExclusive(&g_zgLock);
    }
}

static void ZoomGlideTeardown() {
    if (g_zgThread) {
        g_zgState.store(0);
        g_zgStop.store(true);
        SetEvent(g_zgEvent);
        WaitForSingleObject(g_zgThread, INFINITE);
        CloseHandle(g_zgThread);
        CloseHandle(g_zgEvent);
        g_zgThread = nullptr;
        g_zgEvent = nullptr;
    }
    g_zgHideItems.store(false);
    ZoomLayerShow();
    GpuShutdown();
    g_zgGpu.store(false);
    if (g_zgWnd) { DestroyWindow(g_zgWnd); g_zgWnd = nullptr; }
    FreeGlideItems(g_zgItems);
    FreeGlideItems(g_zgBefore);
    if (g_zgDC) { SelectObject(g_zgDC, g_zgOldBmp); DeleteDC(g_zgDC); g_zgDC = nullptr; }
    if (g_zgBmp) { DeleteObject(g_zgBmp); g_zgBmp = nullptr; }
    if (g_zgSrcDC) { DeleteDC(g_zgSrcDC); g_zgSrcDC = nullptr; }
    g_zgBits = nullptr;
    SetRectEmpty(&g_zgScreen);
}

LRESULT CALLBACK DesktopListViewSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (uMsg == LVM_INSERTITEMW || uMsg == LVM_INSERTITEMA || uMsg == LVM_DELETEITEM || uMsg == LVM_DELETEALLITEMS) {
        g_zgLastItemChangeMs = NowMs();
        g_indexIdentity.clear();
        g_drawnBlank.clear();                   // the indexes change
    } else if (uMsg == WM_SETREDRAW || uMsg == LVM_SETITEMPOSITION || uMsg == LVM_SETITEMPOSITION32) {
        g_zgLastItemChangeMs = NowMs();
    }
    if (g_zoomListSuspect && NowMs() >= g_zoomSettleUntil && g_zoomSettleStep >= (int)ARRAYSIZE(kZoomSettleDelays)) {
        bool image = uMsg == LVM_INSERTITEMW || uMsg == LVM_INSERTITEMA || uMsg == LVM_UPDATE || uMsg == LVM_REDRAWITEMS;
        if ((uMsg == LVM_SETITEMW || uMsg == LVM_SETITEMA) && lParam && (((const LVITEMW*)lParam)->mask & LVIF_IMAGE)) image = true;
        if (image) RequestZoomRefresh(hWnd, L"an item changed");
    }    switch (uMsg) {
        case LVM_SETITEMW: case LVM_SETITEMA: case LVM_SETITEMTEXTW: case LVM_SETITEMTEXTA:
        case LVM_INSERTITEMW: case LVM_INSERTITEMA: case LVM_DELETEITEM: case LVM_DELETEALLITEMS:
        case LVM_SETIMAGELIST: case LVM_UPDATE: case LVM_REDRAWITEMS: case LVM_SETITEMCOUNT:
        case LVM_SORTITEMS: case LVM_SORTITEMSEX: case LVM_SETITEMSTATE: case LVM_SETCALLBACKMASK:
        case WM_SETTINGCHANGE: case WM_SETFONT: case WM_DPICHANGED_AFTERPARENT:
            DispCacheClear();
            break;
    }
    {
        LRESULT res = 0;
        if (OwnMarqueeMessage(hWnd, uMsg, wParam, lParam, &res)) return res;
    }
    if (g_marqueeActive) {
        if (uMsg == WM_PAINT && HoldMarqueePaint(hWnd)) return 0;
        if (uMsg == WM_LBUTTONUP || uMsg == WM_RBUTTONUP || uMsg == WM_CAPTURECHANGED) EndMarquee(hWnd);
    }
    const bool perf = g_settings.debug_perf;
    double t0 = perf ? QpcMs() : 0;
    RECT ur = {};
    if (uMsg == WM_PAINT) ExpandDragPaint(hWnd);
    bool paint = uMsg == WM_PAINT && GetUpdateRect(hWnd, &ur, FALSE);
    RECT prevPaint = g_lvPaintRect;
    bool prevRgnValid = g_lvPaintRgnValid;
    bool print = uMsg == WM_PRINTCLIENT;
    if (paint) {
        g_lvPaintRect = ur;
        if (!g_lvPaintRgn) g_lvPaintRgn = CreateRectRgn(0, 0, 0, 0);
        g_lvPaintRgnValid = g_lvPaintRgn && GetUpdateRgn(hWnd, g_lvPaintRgn, FALSE) == COMPLEXREGION;
    } else if (print) {
        g_lvPaintRect = RECT{};   // a buffer of any area: no item is skipped
        g_lvPaintRgnValid = false;
    }
    if ((paint || print) && NowMs() - g_dropMs < 4000.0) {
        static int s_dropPaintLogs = 0;
        if (s_dropPaintLogs < 40) {
            s_dropPaintLogs++;
            FileLog(L"[DesktopEnhancer] After drop +%.0f ms: %s %d,%d-%d,%d", NowMs() - g_dropMs,
                    paint ? L"WM_PAINT" : L"WM_PRINTCLIENT", ur.left, ur.top, ur.right, ur.bottom);
        }
    }
    bool dragPerf = paint && g_settings.debug_perf && g_isDragging.load();
    double dp0 = dragPerf ? QpcMs() : 0;
    int items0 = g_dragPerfItemsNow;
    LRESULT r = DesktopListViewSubclassInner(hWnd, uMsg, wParam, lParam);
    if (dragPerf) DragPerfPaint(QpcMs() - dp0, g_dragPerfItemsNow - items0);
    if (paint || print) {
        g_lvPaintRect = prevPaint;
        g_lvPaintRgnValid = false;              // a nested paint changed the region: not reused
        (void)prevRgnValid;
    }
    if (!perf) return r;
    double dt = QpcMs() - t0;
    g_loadLvMs += dt;
    g_loadLvMsgs++;
    CountMsg(g_loadLvHist, uMsg == WM_NOTIFY && lParam ? 0x10000u + (((LPNMHDR)lParam)->code & 0xFFFF) : uMsg);
    if (paint) {
        g_loadPaints++;
        g_loadPaintMs += dt;
        g_loadPaintArea += (double)(ur.right - ur.left) * (double)(ur.bottom - ur.top);
    }
    return r;
}
// With the names hidden, the (invisible) name of an icon still takes the
// mouse, and it reaches into the top of the icon of the next row. A mouse
// message whose point is on a name only is moved just below the bounds of
// that icon when the icon below is there: the hover, the click and the slow
// double click (rename) then go to the icon under the cursor.
static LPARAM RemapHiddenNamePoint(HWND lv, LPARAM lParam) {
    if (!g_settings.hide_labels || g_isDragging.load()) return lParam;
    LVHITTESTINFO ht = {};
    ht.pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
    int a = (int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&ht);
    if (a < 0 || !(ht.flags & LVHT_ONITEMLABEL) || (ht.flags & LVHT_ONITEMICON)) return lParam;
    RECT b = {};
    b.left = LVIR_BOUNDS;
    if (!SendMessageW(lv, LVM_GETITEMRECT, a, (LPARAM)&b) || b.bottom - ht.pt.y > 24) return lParam;
    LVHITTESTINFO h2 = {};
    h2.pt = { ht.pt.x, b.bottom + 1 };
    int below = (int)SendMessageW(lv, LVM_HITTEST, 0, (LPARAM)&h2);
    if (below < 0 || below == a || !(h2.flags & LVHT_ONITEMICON)) return lParam;
    return MAKELPARAM(h2.pt.x, h2.pt.y);
}
static LRESULT DesktopListViewSubclassInner(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        // The dotted focus rectangle of the keyboard: a key on the desktop (an
        // arrow, Alt, the Win + D of the gamepad code) asks Windows to
        // show the focus cues. The halo shows the selection, so the cues of the
        // focus stay hidden.
        case WM_UPDATEUISTATE:
        case WM_CHANGEUISTATE: {
            WORD action = LOWORD(wParam), flags = HIWORD(wParam);
            if (action == UIS_CLEAR && (flags & UISF_HIDEFOCUS)) {
                flags &= ~UISF_HIDEFOCUS;
                if (!flags) return 0;
                wParam = MAKEWPARAM(action, flags);
            } else if (action == UIS_INITIALIZE) {
                LRESULT r = DesktopListViewSubclassInner2(hWnd, uMsg, wParam, lParam);
                DefSubclassProc(hWnd, WM_UPDATEUISTATE, MAKEWPARAM(UIS_SET, UISF_HIDEFOCUS), 0);
                return r;
            }
            return DesktopListViewSubclassInner2(hWnd, uMsg, wParam, lParam);
        }
        case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_RBUTTONDBLCLK:
        case WM_MBUTTONDOWN: case WM_MBUTTONUP: case WM_MOUSEHOVER: {
            LPARAM moved = RemapHiddenNamePoint(hWnd, lParam);
            if (moved != lParam) {
                // The rest of the handling sees the moved point (below, then the ListView).
                return DesktopListViewSubclassInner2(hWnd, uMsg, wParam, moved);
            }
            break;
        }
    }
    return DesktopListViewSubclassInner2(hWnd, uMsg, wParam, lParam);
}
static LRESULT DesktopListViewSubclassInner2(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    // "DesktopIconEnhancer.Spin" (wParam = +1 / -1), posted by the gamepad code
    // (LT / RT): spins the icon under the cursor, else the focused icon.
    if (g_frameMsg && uMsg == g_frameMsg) { FrameTick(hWnd); return 0; }
    // The drag image of the shell (IDragSourceHelper::InitializeFromWindow):
    // centred on the cursor, so the cursor holds the centre of the icon.
    static const UINT kDragImageMsg = RegisterWindowMessageW(L"ShellGetDragImage");
    if (kDragImageMsg && uMsg == kDragImageMsg && lParam && g_settings.live_drag_push) {
        LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        SHDRAGIMAGE* di = (SHDRAGIMAGE*)lParam;
        static int s_logs = 0;
        if (s_logs < 3) {
            s_logs++;
            FileLog(L"[DesktopEnhancer] Drag image %dx%d, cursor at %d,%d -> centre", di->sizeDragImage.cx, di->sizeDragImage.cy,
                    di->ptOffset.x, di->ptOffset.y);
        }
        if (di->sizeDragImage.cx > 0 && di->sizeDragImage.cy > 0) {
            // The image is the item bounds: the cursor goes on the centre of
            // the icon square in it (the grab point of DragSlotForCursor).
            LONG ox = di->sizeDragImage.cx / 2, oy = di->sizeDragImage.cy / 2;
            RECT b = {}, ic = {}, im = {};
            b.left = LVIR_BOUNDS;
            ic.left = LVIR_ICON;
            if (g_dragItemIdx >= 0 && SendMessageW(hWnd, LVM_GETITEMRECT, g_dragItemIdx, (LPARAM)&b) &&
                SendMessageW(hWnd, LVM_GETITEMRECT, g_dragItemIdx, (LPARAM)&ic) && ImageRectFromIconRect(ic, &im)) {
                ox = (im.left + im.right) / 2 - b.left;
                oy = (im.top + im.bottom) / 2 - b.top;
            }
            di->ptOffset.x = std::max(0L, std::min(ox, (LONG)di->sizeDragImage.cx - 1));
            di->ptOffset.y = std::max(0L, std::min(oy, (LONG)di->sizeDragImage.cy - 1));
        }
        return res;
    }
    // "DesktopIconEnhancer.Tilt" (wParam = MAKEWPARAM(x, y), each -1000..1000,
    // y positive is up), posted by the gamepad code (right stick): tilts the
    // selected icon; 0, 0 lets it go back flat.
    static const UINT kTiltMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Tilt");
    if (uMsg == kTiltMsg && kTiltMsg) {
        if (!g_settings.tazo_enable || g_settings.tazo_tilt <= 0) return 0;
        float x = (float)(SHORT)LOWORD(wParam) / 1000.0f, y = (float)(SHORT)HIWORD(wParam) / 1000.0f;
        x = std::max(-1.0f, std::min(1.0f, x));
        y = std::max(-1.0f, std::min(1.0f, y));
        int item = (int)SendMessageW(hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED);
        if (item < 0) item = (int)SendMessageW(hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        bool held = x != 0.0f || y != 0.0f;
        if (held && item >= 0 && item != g_stickTiltItem) {
            if (g_stickTiltItem >= 0) PaintItemNow(hWnd, g_stickTiltItem, 1);
            g_stickTiltItem = item;
        }
        // The stick is the side that goes back: right pushes the right side
        // back, like the cursor on the right of the icon.
        g_stickNx = held ? x : 0.0f;
        g_stickNy = held ? -y : 0.0f;
        g_stickTiltMs = NowMs();
        if (g_stickTiltItem >= 0) PaintItemNow(hWnd, g_stickTiltItem, 1);
        return 1;
    }
    // "DesktopIconEnhancer.ColorsChanged", posted by the color watch: the accent
    // color, the wallpaper or the theme changed. The wallpaper is read again,
    // the finished icons (their tint) are made again and every halo is drawn
    // with the new color.
    static const UINT kColorsChangedMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.ColorsChanged");
    if (uMsg == kColorsChangedMsg && kColorsChangedMsg) {
        g_wallCheckTick = 0;
        g_renderGeneration.fetch_add(1);
        InvalidateRect(hWnd, NULL, FALSE);
        FileLog(L"[DesktopEnhancer] Colors changed: accent %06X, icons drawn again", (unsigned)AccentColor());
        return 1;
    }
    // "DesktopIconEnhancer.ImagesChanged", posted by a mod that changed what
    // the image list draws (the badges): the finished icons are
    // made again, without an F5 that would make the shell reorder the items.
    static const UINT kGrowMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.GrowToMin");
    if (uMsg == kGrowMsg && kGrowMsg) {
        GrowToMinIconSize(hWnd);
        return 0;
    }
    if (g_zgMsg && uMsg == g_zgMsg) {
        ZoomGlideMessage(hWnd, wParam);
        return 0;
    }
    static const UINT kImagesChangedMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.ImagesChanged");
    if (uMsg == kImagesChangedMsg && kImagesChangedMsg) {
        g_renderGeneration.fetch_add(1);
        InvalidateRect(hWnd, NULL, FALSE);
        FileLog(L"[DesktopEnhancer] Images changed: finished icons made again");
        return 1;
    }
    // "DesktopIconEnhancer.Press" (wParam = the item, or -1 for the focused
    // one), posted by the gamepad code on Start: the icon goes away and back.
    static const UINT kPressMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Press");
    if (uMsg == kPressMsg && kPressMsg) {
        int item = (int)(INT_PTR)wParam;
        int count = (int)SendMessageW(hWnd, LVM_GETITEMCOUNT, 0, 0);
        if (item < 0 || item >= count) item = (int)SendMessageW(hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED);
        if (item >= 0) StartPress(hWnd, item);
        return 1;
    }
    static const UINT kWaveMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Wave");
    if (uMsg == kWaveMsg && kWaveMsg) {
        StartWave(hWnd, std::clamp((int)(wParam & 0xFFFF), 500, 20000), (int)((wParam >> 16) & 0xFFFF));
        return 1;
    }
    static const UINT kSpinMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Spin");
    if (uMsg == kSpinMsg && kSpinMsg) {
        if (!g_settings.tazo_enable || !g_settings.tazo_spin) return 0;
        int item = (int)SendMessageW(hWnd, LVM_GETHOTITEM, 0, 0);
        if (item < 0) item = (int)SendMessageW(hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED);
        if (item < 0) item = (int)SendMessageW(hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        if (item >= 0) StartSpin(hWnd, item, (int)(INT_PTR)wParam < 0 ? -1 : 1);
        return 1;
    }
    DesktopDepthScope scope;

    switch (uMsg) {
        case WM_PAINT: {
            if (g_settings.live_drag_push && g_isDragging.load()) {
                struct { UINT cbSize; DWORD dwFlags; int iItem; DWORD dwReserved; } savedMark = { 16, 0, -1, 0 };
                DefSubclassProc(hWnd, LVM_GETINSERTMARK, 0, (LPARAM)&savedMark);
                if (savedMark.iItem >= 0) {
                    struct { UINT cbSize; DWORD dwFlags; int iItem; DWORD dwReserved; } emptyMark = { 16, 0, -1, 0 };
                    DefSubclassProc(hWnd, LVM_SETINSERTMARK, 0, (LPARAM)&emptyMark);
                    t_isDrawingDesktopListView = true;
                    LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                    t_isDrawingDesktopListView = false;
                    DefSubclassProc(hWnd, LVM_SETINSERTMARK, 0, (LPARAM)&savedMark);
                    ValidateRect(hWnd, NULL);
                    return res;
                }
            }
            t_isDrawingDesktopListView = true;
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            t_isDrawingDesktopListView = false;
            return res;
        }

        case WM_PRINTCLIENT: {
            // Buffered and animated paints go through WM_PRINTCLIENT: the icons
            // must have the same look there.
            t_isDrawingDesktopListView = true;
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            t_isDrawingDesktopListView = false;
            return res;
        }

        case LVM_HITTEST: {
            if (t_nativeHitTest) break;
            if (g_settings.block_drag_open_with && g_isDragging.load() && lParam) {
                LPLVHITTESTINFO pht = (LPLVHITTESTINFO)lParam;
                pht->iItem = -1;
                pht->flags = LVHT_NOWHERE;
                return -1; // Block "Open with..." drop target highlight on other icons
            }
            break;
        }

        case LVM_SETITEMSTATE: {
            if (g_isDragging.load() && lParam) {
                // The shell highlights the item under the cursor only when it
                // takes a drop (a folder, the Recycle Bin): a drop there is the
                // shell's (see Hook_DesktopDrop).
                LPLVITEM hi = (LPLVITEM)lParam;
                if ((hi->stateMask & LVIS_DROPHILITED) && (hi->state & LVIS_DROPHILITED) && (int)wParam >= 0) {
                    POINT cp;
                    int under = -1;
                    if (GetCursorPos(&cp) && ScreenToClient(hWnd, &cp) && OnHiddenNameOnly(hWnd, cp, &under) && under == (int)wParam) {
                        hi->state &= ~LVIS_DROPHILITED;      // not a drop into it: the push goes on
                        hi->stateMask &= ~LVIS_DROPHILITED;
                        g_refusedHilite = (int)wParam;       // taken when the cursor reaches its icon
                    }
                }
                if ((hi->stateMask & LVIS_DROPHILITED) && !(hi->state & LVIS_DROPHILITED) &&
                    ((int)wParam == g_refusedHilite || (int)wParam == -1)) {
                    g_refusedHilite = -1;
                }
                if (hi->stateMask & LVIS_DROPHILITED) {
                    int before = g_dropHilite;
                    if (hi->state & LVIS_DROPHILITED) g_dropHilite = (int)wParam;
                    else if ((int)wParam == g_dropHilite || (int)wParam == -1) g_dropHilite = -1;
                    if ((before >= 0) != (g_dropHilite >= 0) && g_dragItemIdx >= 0) {
                        RetargetSlide();          // the push pauses or comes back
                        RepaintSlide(hWnd);
                    }
                }
            }
            if (g_settings.block_drag_open_with && g_isDragging.load() && lParam) {
                LPLVITEM pItem = (LPLVITEM)lParam;
                if (pItem->stateMask & LVIS_DROPHILITED) {
                    pItem->state &= ~LVIS_DROPHILITED;
                }
            }
            break;
        }

        case LVM_INSERTMARKHITTEST: {
            // During a drag the insertion point is the slot nearest to the
            // dragged icon (see DragSlotForCursor). The shell asks this when it
            // moves the mark and drops the icon there, so the preview and the
            // drop agree.
            if (!t_nativeInsertHit && g_settings.live_drag_push && g_isDragging.load() && g_dragItemIdx >= 0 && wParam && lParam) {
                LVINSERTMARK* m = (LVINSERTMARK*)lParam;
                int t = DragSlotForCursor(*(const POINT*)wParam);
                if (InsertMarkForSlot(t, m)) {
                    static bool s_logged = false;
                    if (!s_logged) {
                        s_logged = true;
                        FileLog(L"[DesktopEnhancer] Drag: the shell asks the insertion point; answered by the icon centre (slot %d)", t);
                    }
                    return TRUE;
                }
            }
            break;
        }

        case LVM_SETINSERTMARK: {
            // The shell keeps its insertion point in the ListView and drops the
            // icon there, so the mark must be stored (the paint above hides the
            // white line). The preview follows it.
            if (g_settings.live_drag_push && g_isDragging.load() && lParam) {
                const LVINSERTMARK* mark = (const LVINSERTMARK*)lParam;
                if (mark->iItem >= 0) {
                    if (!g_sawInsertMark) {
                        FileLog(L"[DesktopEnhancer] Drag: the shell sets an insertion mark (item %d%s)",
                                mark->iItem, (mark->dwFlags & LVIM_AFTER) ? L", after" : L"");
                    }
                    g_sawInsertMark = true;
                    UpdateDragSlotFromInsertMark(hWnd, mark->iItem, mark->dwFlags);
                }
            }
            break;
        }

        case WM_SHOWWINDOW:
        case WM_DISPLAYCHANGE: {
            g_isDimmed.store(false);
            g_currentAlpha = 255;
            g_targetAlpha = 255;
            ApplyListViewAlpha(255);
            g_lastDesktopActivityTick = GetTickCount();
            // The shell arranges the desktop icons again after a resolution
            // change: put the arrangement of the user back (see RestoreLayout).
            if (g_hwndListView && IsWindow(g_hwndListView)) {
                g_layoutRestorePasses = 2;
                if (g_hwndShellView) SetTimer(g_hwndShellView, TIMER_LAYOUT_RESTORE, 900, NULL);
            }
            break;
        }

        case WM_MOUSEMOVE: {
            POINT pt = {};
            if (GetCursorPos(&pt) && (pt.x != g_lastDesktopMousePos.x || pt.y != g_lastDesktopMousePos.y)) {
                g_lastDesktopMousePos = pt;
                g_lastDesktopActivityTick = GetTickCount();
                if (g_isDimmed.load() && (pt.x != g_dimmedMousePos.x || pt.y != g_dimmedMousePos.y)) {
                    SetDesktopDimmed(false);
                }
            }
            TazoOnMouseMove(hWnd, lParam);
            AltSpinMouseMove(hWnd, lParam);
            {
                LPARAM moved = RemapHiddenNamePoint(hWnd, lParam);
                if (moved != lParam) return DefSubclassProc(hWnd, uMsg, wParam, moved);
            }
            break;
        }

        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_KEYDOWN: {
            RecordDesktopActivity();
            // The B and A that end the secret sequence do not reach the
            // ListView (it would select an icon by its first letter).
            if (uMsg == WM_KEYDOWN && pad::KeySequence(hWnd, wParam, lParam)) return 0;
            break;
        }

        case WM_CHAR:
            if (pad::KeySequenceEatsChar(wParam)) return 0;
            break;

        case WM_MOUSEWHEEL: {
            if (IsFakeZoomWheel(wParam, L"ListView")) return 0;
            if ((wParam & MK_CONTROL) && g_settings.clamp_zoom) {
                short zDelta = (short)HIWORD(wParam);
                if (zDelta > 0 && WouldNextZoomOverflow(hWnd)) {
                    return 0; // Clamped! Suppress zoom expansion
                }
            }
            if (ZoomDownBlockedAtMin(hWnd, wParam)) return 0;
            bool glide = (wParam & MK_CONTROL) && !g_selfZoom.load();
            if (glide) ZoomGlideCapture(hWnd);

            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);

            // The grid of the new icon size (the gap stays the same)
            if (wParam & MK_CONTROL) {
                ApplyVerticalSpacing(hWnd);
                GrowToMinIconSize(hWnd);
                if (glide) ZoomGlideStart(hWnd);
            }
            return res;
        }

        default:
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Subclass Proc: SHELLDLL_DefView (Parent View)
// ---------------------------------------------------------------------------
static LRESULT DesktopShellViewSubclassInner(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
// Display info cache: the ListView asks the shell for the name, icon and state
// of every item on every paint (LVN_GETDISPINFO), even of items it then skips.
// Answers are kept for a short while and dropped whenever the ListView items
// change, so an animation repaint does not query the shell ~80 times.
struct DispEntry { double ms; std::wstring text; int image; UINT state; int indent; };
static std::unordered_map<unsigned long long, DispEntry> g_dispCache;
static const double kDispTtlMs = 400.0;
static const UINT kDispMask = LVIF_TEXT | LVIF_IMAGE | LVIF_STATE | LVIF_INDENT;
// The key is the item index (the shell gives no item identity: lParam is 0).
// The shell renumbers the items when it places a drop, without a message the
// cache would see: from the drop until a moment after it the cache is off and
// empty (see DispCacheOff), so an index never gives the picture of another
// icon. Before the drop the indexes do not change: the cache works during the
// drag, where the slide repaints the most.
static double g_dispOffUntil = 0;
static bool g_dispOffDrag = false;          // off from the drop to the end of the drag
static unsigned long long DispKey(const LVITEMW& it) {
    return ((unsigned long long)(unsigned)it.iItem << 32) ^ ((unsigned long long)(it.iSubItem & 0xFF) << 24) ^
           ((unsigned long long)(it.mask & 0xFFF) << 12) ^ (unsigned long long)(it.stateMask & 0xFFF);
}
static bool DispCacheOff() { return g_dispOffDrag || NowMs() < g_dispOffUntil; }
static void DropSettled() {
    double soon = NowMs() + 100.0;
    if (g_dispOffUntil > soon) g_dispOffUntil = soon;
    if (g_noSkipUntil > soon) g_noSkipUntil = soon;
}
static bool DispCacheGet(NMLVDISPINFOW* di) {
    LVITEMW& it = di->item;
    if (DispCacheOff()) return false;
    if ((it.mask & ~kDispMask) != 0) return false;
    if ((it.mask & LVIF_TEXT) && (!it.pszText || it.cchTextMax <= 0)) return false;
    auto f = g_dispCache.find(DispKey(it));
    if (f == g_dispCache.end() || NowMs() - f->second.ms > kDispTtlMs) return false;
    const DispEntry& e = f->second;
    if (it.mask & LVIF_TEXT) wcsncpy_s(it.pszText, (size_t)it.cchTextMax, e.text.c_str(), _TRUNCATE);
    if (it.mask & LVIF_IMAGE) it.iImage = e.image;
    if (it.mask & LVIF_STATE) it.state = (it.state & ~it.stateMask) | (e.state & it.stateMask);
    if (it.mask & LVIF_INDENT) it.iIndent = e.indent;
    return true;
}
static void DispCachePut(const LVITEMW& asked, const NMLVDISPINFOW* di) {
    if (DispCacheOff() || (asked.mask & ~kDispMask) != 0) return;
    const LVITEMW& it = di->item;
    DispEntry e;
    e.ms = NowMs();
    if (asked.mask & LVIF_TEXT) {
        if (!it.pszText || it.pszText == LPSTR_TEXTCALLBACKW) return;
        e.text = it.pszText;
    }
    e.image = it.iImage;
    e.state = it.state;
    e.indent = it.iIndent;
    if (g_dispCache.size() > 4096) g_dispCache.clear();
    g_dispCache[DispKey(asked)] = std::move(e);
}
static void DispCacheClear() { g_dispCache.clear(); }
// Called at the start of a drag (on = true) and at its end (on = false).
static void DispCacheDrag(bool on) {
    g_dispCache.clear();
    g_dispOffDrag = false;
    if (!on) g_dispOffUntil = NowMs() + 2000.0;    // the shell places the drop a moment later
    g_lastSelected = -1;                           // the indexes change with a drop
}
// Called when a drop starts: the shell renumbers the items from here on.
static void DispCacheDropStarts() {
    g_dispCache.clear();
    // (The map item number -> icon needs no clear here: it is read only while
    // a zoom settles, and a zoom clears it when it starts.)
    g_dispOffDrag = true;
}
// A new selection: the glide starts when it is a neighbor of the selection
// before (one cell away, diagonals too), never around a drag.
static void StartGlide(HWND lv, int from, int to) {
    if (g_settings.selection_glide_ms <= 0 || from < 0 || to < 0 || from == to) return;
    if (g_isDragging.load() || DispCacheOff() || NowMs() < g_noSkipUntil) return;
    RECT a = {}, b = {};
    if (!ItemPaintRect(lv, from, 0, &a) || !ItemPaintRect(lv, to, 0, &b)) return;
    int w = a.right - a.left;
    if (w <= 0 || w != b.right - b.left) return;
    int dx = abs(b.left - a.left), dy = abs(b.top - a.top);
    if ((dx == 0 && dy == 0) || dx > w * 9 / 5 || dy > w * 9 / 5) return;
    if (GlideActive()) {
        QueuePaintRect(g_glideDrawn);
        g_glideA = GlideRectAt(g_glideE);   // from where the copy is now
    } else {
        g_glideA = a;
    }
    g_glideB = b;
    g_glideTo = to;
    g_glideStart = NowMs();
    g_glideE = g_glidePrevE = 0.0f;
    g_glideDrawn = g_glideA;
    QueuePaintRect(a);
    QueuePaintRect(b);
}
LRESULT CALLBACK DesktopShellViewSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (uMsg == WM_NOTIFY && lParam && g_hwndListView &&
        ((LPNMHDR)lParam)->hwndFrom == g_hwndListView && ((LPNMHDR)lParam)->code == LVN_GETDISPINFOW) {
        NMLVDISPINFOW* di = (NMLVDISPINFOW*)lParam;
        if (DispCacheGet(di)) { g_dispHits++; return 0; }
        g_dispMisses++;
        LVITEMW asked = di->item;
        LRESULT rr = DesktopShellViewSubclassInner(hWnd, uMsg, wParam, lParam);
        DispCachePut(asked, di);
        return rr;
    }
    if (uMsg == WM_SETTINGCHANGE || uMsg == WM_DISPLAYCHANGE || (uMsg >= WM_USER && uMsg < 0xC000)) DispCacheClear();
    if (!g_settings.debug_perf) return DesktopShellViewSubclassInner(hWnd, uMsg, wParam, lParam);
    double t0 = QpcMs();
    LRESULT r = DesktopShellViewSubclassInner(hWnd, uMsg, wParam, lParam);
    g_loadSvMs += QpcMs() - t0;
    g_loadSvMsgs++;
    unsigned id = uMsg;
    if (uMsg == WM_NOTIFY && lParam) {
        LPNMHDR h = (LPNMHDR)lParam;
        id = 0x10000u + (h->code & 0xFFFF);
        if (h->code == NM_CUSTOMDRAW) id = 0x20000u + (((LPNMCUSTOMDRAW)lParam)->dwDrawStage & 0xFFFF);
    }
    CountMsg(g_loadSvHist, id);
    return r;
}
static LRESULT DesktopShellViewSubclassInner(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_TIMER: {
            if (wParam == TIMER_INIT_DEFER) {
                KillTimer(hWnd, TIMER_INIT_DEFER);
                HWND hwndLV = FindWindowExW(hWnd, NULL, L"SysListView32", L"FolderView");
                if (!hwndLV) hwndLV = FindWindowExW(hWnd, NULL, L"SysListView32", NULL);
                if (hwndLV && IsDesktopFolderView(hwndLV)) {
                    g_hwndListView = hwndLV;
                    ApplyVerticalSpacing(hwndLV);
                    ClampInitialZoomIfOverflow(hwndLV);
                    // The shell can still finish its own layout after the defer.
                    g_layoutRestorePasses = 1;
                    SetTimer(hWnd, TIMER_LAYOUT_RESTORE, 1500, NULL);
                    SetTimer(hWnd, TIMER_LAYOUT_WATCH, 1500, NULL);
                }
                return 0;
            }
            if (wParam == TIMER_DRAG_ANIM) {     // the springs run on the frame clock
                KillTimer(hWnd, TIMER_DRAG_ANIM);
                return 0;
            }
            if (wParam == TIMER_DRAG_VISUAL) {
                if (g_isDragging.load() && g_settings.live_drag_push && g_hwndListView) {
                    POINT pt = {};
                    if (GetCursorPos(&pt)) {
                        if (g_dropHilite >= 0) {
                            // The shell may leave a folder without clearing its
                            // highlight here: the cursor outside it ends the pause.
                            RECT hb = {};
                            hb.left = LVIR_BOUNDS;
                            POINT cp = pt;
                            ScreenToClient(g_hwndListView, &cp);
                            if (SendMessageW(g_hwndListView, LVM_GETITEMRECT, g_dropHilite, (LPARAM)&hb) && !PtInRect(&hb, cp)) {
                                static int s_leftLogs = 0;
                                if (s_leftLogs < 3) { s_leftLogs++; FileLog(L"[DesktopEnhancer] Drag: the cursor left item %d, the push comes back", g_dropHilite); }
                                g_dropHilite = -1;
                                RetargetSlide();
                                RepaintSlide(g_hwndListView);
                            }
                        }
                        UpdateVisualDragSlotFromPoint(g_hwndListView, { pt.x, pt.y });
                    }
                }
                return 0;
            }
            if (wParam == TIMER_DIM_FADE) {
                if (g_currentAlpha == g_targetAlpha) {
                    KillTimer(hWnd, TIMER_DIM_FADE);
                    return 0;
                }
                const int step = 16;
                if (g_currentAlpha < g_targetAlpha) {
                    g_currentAlpha += step;
                    if (g_currentAlpha > g_targetAlpha) g_currentAlpha = g_targetAlpha;
                } else {
                    g_currentAlpha -= step;
                    if (g_currentAlpha < g_targetAlpha) g_currentAlpha = g_targetAlpha;
                }
                ApplyListViewAlpha(g_currentAlpha);
                if (g_currentAlpha == g_targetAlpha) {
                    KillTimer(hWnd, TIMER_DIM_FADE);
                }
                return 0;
            }
            if (wParam == TIMER_INACTIVITY_POLL) {
                if (!g_settings.enable_dim_lights) {
                    SetDesktopDimmed(false);
                    return 0;
                }

                DWORD now = GetTickCount();
                if (g_lastDesktopActivityTick == 0) g_lastDesktopActivityTick = now;

                POINT pt = {};
                if (IsCursorOverDesktop(&pt) && (pt.x != g_lastDesktopMousePos.x || pt.y != g_lastDesktopMousePos.y)) {
                    g_lastDesktopMousePos = pt;
                    g_lastDesktopActivityTick = now;
                    SetDesktopDimmed(false);
                    return 0;
                }

                DWORD idleMs = now - g_lastDesktopActivityTick;
                DWORD thresholdMs = (DWORD)g_settings.dim_inactivity_seconds * 1000;

                if (idleMs >= thresholdMs && !IsFullscreenWindowActive()) {
                    SetDesktopDimmed(true);
                } else if (idleMs < thresholdMs) {
                    SetDesktopDimmed(false);
                }
                return 0;
            }
            if (wParam == TIMER_LAYOUT_WATCH) {
                // The shell resets the spacing of the ListView when it arranges
                // the icons again (resolution change, Explorer restart). This
                // call returns at once when the spacing is correct.
                if (g_hwndListView && IsWindow(g_hwndListView)) {
                    ApplyVerticalSpacing(g_hwndListView);
                }
                return 0;
            }
            if (wParam == TIMER_LAYOUT_SAVE) {
                KillTimer(hWnd, TIMER_LAYOUT_SAVE);
                // The shell finishes the reorder after the drop: save the
                // arrangement that the user made.
                if (g_hwndListView && IsWindow(g_hwndListView)) {
                    g_dropPlan.valid = false;
                    SaveLayoutToDisk(g_hwndListView);
                }
                // The shell has placed the drop (the layout above is its
                // final order): the display info cache and the region skip
                // come back now, not 2 s after the drop, so a drag right
                // after a drop is as light as the first.
                DropSettled();
                return 0;
            }
            if (wParam == TIMER_SWAP_STEP) {
                SwapStep(hWnd);
                return 0;
            }
            if (wParam == TIMER_SWAP_ARM) {
                KillTimer(hWnd, TIMER_SWAP_ARM);
                // The cursor stayed on the target: it slides to the place of origin.
                if (g_isDragging.load() && g_dragVisSlot >= 0 && !g_swapPreviewArmed) {
                    g_swapPreviewArmed = true;
                    RetargetSlide();
                    RepaintSlide(g_hwndListView);
                }
                return 0;
            }
            if (wParam == TIMER_LAYOUT_RESTORE) {
                KillTimer(hWnd, TIMER_LAYOUT_RESTORE);
                // The shell arranged the icons again (resolution change, DPI
                // change, Explorer start): apply the spacing and put the icons
                // back in the cells of the saved layout.
                if (g_hwndListView && IsWindow(g_hwndListView)) {
                    ApplyVerticalSpacing(g_hwndListView);
                    LRESULT spacing = SendMessageW(g_hwndListView, LVM_GETITEMSPACING, FALSE, 0);
                    int cellCx = LOWORD(spacing);
                    int cellCy = HIWORD(spacing);
                    if (cellCx > 0 && cellCy > 0) {
                        int moved = RestoreLayout(g_hwndListView, cellCx, cellCy, true);
                        if (moved > 0) {
                            FileLog(L"[DesktopEnhancer] Layout restored after the shell arrange: %d icon(s)", moved);
                        }
                    }
                }
                // No shell view yet (an Explorer start): try again, up to 30 s.
                if (g_layoutReorderPending && g_layoutReorderRetries < 20) {
                    g_layoutReorderRetries++;
                    SetTimer(hWnd, TIMER_LAYOUT_RESTORE, 1500, NULL);
                    return 0;
                }
                if (g_layoutRestorePasses > 0) {
                    g_layoutRestorePasses--;
                    SetTimer(hWnd, TIMER_LAYOUT_RESTORE, 1500, NULL);
                }
                return 0;
            }
            break;
        }

        case WM_MOUSEWHEEL: {
            if (IsFakeZoomWheel(wParam, L"ShellView")) return 0;
            if ((wParam & MK_CONTROL) && g_settings.clamp_zoom) {
                short zDelta = (short)HIWORD(wParam);
                HWND hwndLV = FindWindowExW(hWnd, NULL, L"SysListView32", NULL);
                if (zDelta > 0 && hwndLV && WouldNextZoomOverflow(hwndLV)) {
                    return 0; // Clamped!
                }
            }
            if (wParam & MK_CONTROL) {
                HWND hwndLV = FindWindowExW(hWnd, NULL, L"SysListView32", NULL);
                if (ZoomDownBlockedAtMin(hwndLV, wParam)) return 0;
            }
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (wParam & MK_CONTROL) {
                HWND hwndLV = FindWindowExW(hWnd, NULL, L"SysListView32", NULL);
                if (hwndLV) {
                    ApplyVerticalSpacing(hwndLV);
                    GrowToMinIconSize(hwndLV);
                }
            }
            return res;
        }

        case WM_NOTIFY: {
            LPNMHDR lpnm = (LPNMHDR)lParam;
            if (lpnm && lpnm->hwndFrom == g_hwndListView && lpnm->code == LVN_MARQUEEBEGIN) {
                g_marqueeActive = true;
                g_marqueeLastPaint = 0;

            }
            if (lpnm && lpnm->hwndFrom == g_hwndListView && lpnm->code == LVN_ITEMCHANGED) {
                NMLISTVIEW* nv = (NMLISTVIEW*)lParam;
                if ((nv->uChanged & LVIF_STATE) && nv->iItem >= 0 &&
                    (nv->uNewState & LVIS_SELECTED) && !(nv->uOldState & LVIS_SELECTED)) {
                    if (!g_marqueeActive) StartGlide(g_hwndListView, g_lastSelected, nv->iItem);
                    g_lastSelected = nv->iItem;
                }
            }
            // The hover tooltip of an item: the ListView asks the shell view
            // for its text (LVN_GETINFOTIP); an empty text shows no tooltip.
            if (g_settings.hide_infotips && lpnm && lpnm->hwndFrom == g_hwndListView &&
                (lpnm->code == LVN_GETINFOTIPW || lpnm->code == LVN_GETINFOTIPA)) {
                if (lpnm->code == LVN_GETINFOTIPW) {
                    NMLVGETINFOTIPW* tip = (NMLVGETINFOTIPW*)lParam;
                    if (tip->pszText && tip->cchTextMax > 0) tip->pszText[0] = L'\0';
                } else {
                    NMLVGETINFOTIPA* tip = (NMLVGETINFOTIPA*)lParam;
                    if (tip->pszText && tip->cchTextMax > 0) tip->pszText[0] = '\0';
                }
                return 0;
            }
            if ((g_settings.live_drag_push || g_settings.block_drag_open_with) &&
                lpnm && lpnm->hwndFrom == g_hwndListView && lpnm->code == LVN_BEGINDRAG) {
                LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
                if (g_settings.live_drag_push) EnsureDesktopDropHook();
                DispCacheDrag(true);
                g_isDragging.store(true);
                BeginVisualDragPush(g_hwndListView, pnmv->iItem);
                SetTimer(hWnd, TIMER_DRAG_VISUAL, 30, NULL);
                LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                KillTimer(hWnd, TIMER_DRAG_VISUAL);
                if (g_dragItemIdx >= 0 && !g_dropPlan.valid) CaptureDropPlan(g_hwndListView);
                EndVisualDragPush();
                g_isDragging.store(false);
                DispCacheDrag(false);
                RepaintAfterDrop(g_hwndListView, 2000);
                // The shell finishes the reorder of the drop a moment later.
                SetTimer(hWnd, TIMER_LAYOUT_SAVE, 500, NULL);
                return res;
            }
            if (lpnm && lpnm->hwndFrom == g_hwndListView && lpnm->code == NM_CUSTOMDRAW) {
                LPNMLVCUSTOMDRAW lplvcd = (LPNMLVCUSTOMDRAW)lParam;
                if (lplvcd->nmcd.dwDrawStage == CDDS_PREPAINT) {
                    g_paintHot = (int)SendMessageW(g_hwndListView, LVM_GETHOTITEM, 0, 0);
                    DrawGlide(lplvcd->nmcd.hdc);
                    return CDRF_NOTIFYITEMDRAW;
                }
                if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    int idx = (int)lplvcd->nmcd.dwItemSpec;
                    if (g_zgHideItems.load()) return CDRF_SKIPDEFAULT;     // the zoom glide draws them
                    if (g_liftShown && idx == g_liftIdx && g_isDragging.load()) return CDRF_SKIPDEFAULT;
                    int holdDx = 0, holdDy = 0;
                    bool held = SwapHoldOffset(idx, &holdDx, &holdDy);     // a swap after the drop: drawn traded
                    if (g_liftFly) {
                        RECT drawn = lplvcd->nmcd.rc;
                        if (held) OffsetRect(&drawn, holdDx, holdDy);
                        if (EqualRect(&drawn, &g_flyDestBounds)) return CDRF_SKIPDEFAULT;
                    }

                    // An item outside the area being painted is not drawn at all
                    // (the ListView asks for every item on every paint).
                    if (!IsRectEmpty(&g_lvPaintRect) && !IsRectEmpty(&lplvcd->nmcd.rc) && NowMs() >= g_noSkipUntil) {
                        // The icon and its halo can reach past the bounds of the item:
                        // an item counts by its bounds plus the halo. During a drag
                        // the item counts where it is drawn (its slide offset).
                        RECT x, tr = lplvcd->nmcd.rc;
                        if (g_settings.live_drag_push && g_isDragging.load() && !g_slide.empty()) {
                            int sdx = 0, sdy = 0;
                            CurrentSlideOffset(idx, NowMs(), &sdx, &sdy);
                            OffsetRect(&tr, sdx, sdy);
                        }
                        if (held) OffsetRect(&tr, holdDx, holdDy);
                        int reach = EffectiveHaloPad() + 2;
                        InflateRect(&tr, reach, reach);
                        static int s_reachLogged = 0;
                        if (s_reachLogged < 1) {
                            s_reachLogged++;
                            RECT ic = {}, im = {};
                            ic.left = LVIR_ICON;
                            if (SendMessageW(g_hwndListView, LVM_GETITEMRECT, idx, (LPARAM)&ic) && ImageRectFromIconRect(ic, &im))
                                FileLog(L"[DesktopEnhancer] Skip test: item %d bounds %d,%d-%d,%d, image %d,%d-%d,%d, halo %d",
                                        idx, lplvcd->nmcd.rc.left, lplvcd->nmcd.rc.top, lplvcd->nmcd.rc.right, lplvcd->nmcd.rc.bottom,
                                        im.left, im.top, im.right, im.bottom, EffectiveHaloPad());
                        }
                        if (!IntersectRect(&x, &g_lvPaintRect, &tr)) { g_loadSkips++; return CDRF_SKIPDEFAULT; }
                        if (g_lvPaintRgnValid && !RectInRegion(g_lvPaintRgn, &tr)) { g_loadSkips++; return CDRF_SKIPDEFAULT; }
                    }

                    // Live drag push: the item is drawn at its animated offset
                    // (a viewport offset of the paint DC; LVS_AUTOARRANGE and the
                    // real positions are never touched).
                    t_hasSavedViewportOrg = false;
                    if (g_settings.live_drag_push && g_isDragging.load() && !g_slide.empty()) {
                        int dx = 0, dy = 0;
                        CurrentSlideOffset(idx, NowMs(), &dx, &dy);
                        if (dx != 0 || dy != 0) {
                            OffsetViewportOrgEx(lplvcd->nmcd.hdc, dx, dy, &t_savedViewportOrg);
                            t_hasSavedViewportOrg = true;
                        }
                    }
                    if (held && !t_hasSavedViewportOrg && (holdDx != 0 || holdDy != 0)) {
                        OffsetViewportOrgEx(lplvcd->nmcd.hdc, holdDx, holdDy, &t_savedViewportOrg);
                        t_hasSavedViewportOrg = true;
                    }

                    // The image square of the item, in client coordinates (the
                    // logical coordinates of the paint DC, so the drag offset
                    // above moves it too). The image list and theme hooks draw
                    // the icon and the halo in it; no clip region is used.
                    RECT rcIcon = {};
                    rcIcon.left = LVIR_ICON;
                    RECT img = {};
                    t_diagCalls = 0;
                    t_diagReason = 0;
                    if (g_settings.debug_perf) g_dragPerfItemsNow++;
                    t_currentItemIndex = idx;
                    // A traded icon is drawn away from its place: the cursor over its
                    // place does not make it hot (it lit up across the screen).
                    t_currentItemHot = held ? false : g_stickTiltItem >= 0 ? idx == g_stickTiltItem
                        : ((lplvcd->nmcd.uItemState & CDIS_HOT) != 0 || g_paintHot == idx);
                    t_currentItemFocused = t_currentItemHot ||
                        (SendMessageW(g_hwndListView, LVM_GETITEMSTATE, idx, LVIS_SELECTED) & LVIS_SELECTED) != 0;
                    t_itemImageSeen = false;
                    if (SendMessageW(g_hwndListView, LVM_GETITEMRECT, idx, (LPARAM)&rcIcon) &&
                        ImageRectFromIconRect(rcIcon, &img)) {
                        t_currentItemIconRect = img;
                        t_hasCurrentItemIconRect = true;
                        if (g_settings.hide_labels) {
                            // A rectangle clip (no region edge, so nothing jagged):
                            // the name and the focus box stay outside it.
                            int pad = EffectiveHaloPad();
                            t_savedItemDC = SaveDC(lplvcd->nmcd.hdc);
                            IntersectClipRect(lplvcd->nmcd.hdc, img.left - pad, img.top - pad,
                                              img.right + pad, img.bottom + pad);
                        }
                        return CDRF_NOTIFYPOSTPAINT;
                    }
                    t_hasCurrentItemIconRect = false;
                    return t_hasSavedViewportOrg ? CDRF_NOTIFYPOSTPAINT : CDRF_DODEFAULT;
                }
                if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPOSTPAINT) {
                    if (t_hasCurrentItemIconRect) LogItemDiagnosis((int)lplvcd->nmcd.dwItemSpec);
                    t_hasCurrentItemIconRect = false;
                    if (t_savedItemDC != 0) {
                        RestoreDC(lplvcd->nmcd.hdc, t_savedItemDC);
                        t_savedItemDC = 0;
                    }
                    if (t_hasSavedViewportOrg) {
                        SetViewportOrgEx(lplvcd->nmcd.hdc, t_savedViewportOrg.x, t_savedViewportOrg.y, NULL);
                        t_hasSavedViewportOrg = false;
                    }
                    return CDRF_DODEFAULT;
                }
            }
            break;
        }

        case WM_COMMAND: {
            HWND hwndLV = FindWindowExW(hWnd, NULL, L"SysListView32", NULL);
            if (hwndLV) {
                ApplyVerticalSpacing(hwndLV);
            }
            break;
        }

        case WM_SHOWWINDOW:
        case WM_DISPLAYCHANGE: {
            g_isDimmed.store(false);
            g_currentAlpha = 255;
            g_targetAlpha = 255;
            ApplyListViewAlpha(255);
            g_lastDesktopActivityTick = GetTickCount();
            // The shell arranges the desktop icons again after a resolution
            // change: put the arrangement of the user back (see RestoreLayout).
            if (g_hwndListView && IsWindow(g_hwndListView)) {
                g_layoutRestorePasses = 2;
                SetTimer(hWnd, TIMER_LAYOUT_RESTORE, 900, NULL);
            }
            break;
        }

        case WM_MOUSEMOVE: {
            POINT pt = {};
            if (GetCursorPos(&pt) && (pt.x != g_lastDesktopMousePos.x || pt.y != g_lastDesktopMousePos.y)) {
                g_lastDesktopMousePos = pt;
                g_lastDesktopActivityTick = GetTickCount();
                if (g_isDimmed.load() && (pt.x != g_dimmedMousePos.x || pt.y != g_dimmedMousePos.y)) {
                    SetDesktopDimmed(false);
                }
            }
            break;
        }

        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            RecordDesktopActivity();
            break;
        }

        default:
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Window Enumeration & Dynamic Attachment
// ---------------------------------------------------------------------------
static bool g_turnedOnDoubleBuffer = false;
static bool IsDesktopShellView(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) return false;
    // Only a window of this process: messages with pointers to a list view of
    // another process make its comctl32 read this process's addresses.
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) return false;
    WCHAR buf[64] = {};
    if (!GetClassNameW(hWnd, buf, ARRAYSIZE(buf)) || _wcsicmp(buf, L"SHELLDLL_DefView") != 0) return false;
    HWND top = GetAncestor(hWnd, GA_PARENT);
    if (!top) return false;
    if (!GetClassNameW(top, buf, ARRAYSIZE(buf))) return false;
    return (_wcsicmp(buf, L"Progman") == 0 || _wcsicmp(buf, L"WorkerW") == 0 || top == GetShellWindow());
}

BOOL CALLBACK EnumDesktopWindowsProc(HWND hWnd, LPARAM) {
    WCHAR className[256] = {};
    if (!GetClassNameW(hWnd, className, 256)) return TRUE;

    if (wcscmp(className, L"WorkerW") == 0 || wcscmp(className, L"Progman") == 0) {
        HWND hwndShell = FindWindowExW(hWnd, NULL, L"SHELLDLL_DefView", NULL);
        if (hwndShell && IsDesktopShellView(hwndShell)) {
            HWND hwndListView = FindWindowExW(hwndShell, NULL, L"SysListView32", L"FolderView");
            if (!hwndListView) hwndListView = FindWindowExW(hwndShell, NULL, L"SysListView32", NULL);
            if (hwndListView && IsDesktopFolderView(hwndListView)) {
                g_hwndShellView = hwndShell;
                FileLog(L"[DesktopEnhancer] Found Desktop ShellView=%p (parent=%s)", hwndShell, className);
                WindhawkUtils::SetWindowSubclassFromAnyThread(hwndShell, DesktopShellViewSubclassProc, 0);
                ScheduleInactivityTimer(hwndShell);
                SetTimer(hwndShell, TIMER_LAYOUT_WATCH, 1500, NULL);

                g_hwndListView = hwndListView;
                FileLog(L"[DesktopEnhancer] Found Desktop ListView=%p (auto-arrange=%d)", hwndListView,
                        (GetWindowLongPtrW(hwndListView, GWL_STYLE) & LVS_AUTOARRANGE) ? 1 : 0);
                // Double buffering: a paint reaches the screen as one copy, so
                // the halo, the icon and its layers never show half drawn.
                {
                    DWORD ex = (DWORD)SendMessageW(hwndListView, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
                    if (!(ex & LVS_EX_DOUBLEBUFFER)) {
                        SendMessageW(hwndListView, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_DOUBLEBUFFER, LVS_EX_DOUBLEBUFFER);
                        g_turnedOnDoubleBuffer = true;   // turned off again at unload
                    }
                    DWORD ex2 = (DWORD)SendMessageW(hwndListView, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
                    FileLog(L"[DesktopEnhancer] ListView extended style 0x%08X -> 0x%08X (double buffer %s)", ex, ex2,
                            (ex & LVS_EX_DOUBLEBUFFER) ? L"was on" : ((ex2 & LVS_EX_DOUBLEBUFFER) ? L"turned on" : L"refused"));
                }
                if (!g_inModInit) EnsureImageListDrawHook(hwndListView);
                WindhawkUtils::SetWindowSubclassFromAnyThread(hwndListView, DesktopListViewSubclassProc, 0);
            // A focus rectangle that is already shown goes away.
            PostMessageW(hwndListView, WM_UPDATEUISTATE, MAKEWPARAM(UIS_SET, UISF_HIDEFOCUS), 0);
                StartFrameThread();
                ApplyVerticalSpacing(hwndListView);
                ClampInitialZoomIfOverflow(hwndListView);
            }
        }
    }
    return TRUE;
}

HWND WINAPI Hook_CreateWindowExW(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName,
    DWORD dwStyle, int X, int Y, int nWidth, int nHeight,
    HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam
) {
    HWND hWnd = Real_CreateWindowExW(dwExStyle, lpClassName, lpWindowName,
        dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);

    if (hWnd && lpClassName && !IS_INTRESOURCE(lpClassName)) {
        if (wcscmp(lpClassName, L"SHELLDLL_DefView") == 0 && IsDesktopShellView(hWnd)) {
            g_hwndShellView = hWnd;
            FileLog(L"[DesktopEnhancer] Hook_CreateWindowExW: Desktop ShellView=%p", hWnd);
            WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, DesktopShellViewSubclassProc, 0);
            ScheduleInactivityTimer(hWnd);
            SetTimer(hWnd, TIMER_LAYOUT_WATCH, 1500, NULL);
        } else if (wcscmp(lpClassName, L"SysListView32") == 0 && IsDesktopFolderView(hWnd)) {
            g_hwndListView = hWnd;
            FileLog(L"[DesktopEnhancer] Hook_CreateWindowExW: Desktop ListView=%p (deferring layout)", hWnd);
            EnsureImageListDrawHook(hWnd);
            WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, DesktopListViewSubclassProc, 0);
        PostMessageW(hWnd, WM_UPDATEUISTATE, MAKEWPARAM(UIS_SET, UISF_HIDEFOCUS), 0);
            if (hWndParent && IsDesktopShellView(hWndParent)) {
                // Defer spacing & zoom clamp until CDefView finishes constructing items (prevents SHELL32.dll crash on startup!)
                SetTimer(hWndParent, TIMER_INIT_DEFER, 1000, NULL);
            }
        }
    }
    return hWnd;
}

// ===== BADGES BEGIN ==========================================================
// The shortcut arrow and the UAC shield, in their own namespace.
namespace badges {

#ifndef IDO_SHGIOI_LINK
#define IDO_SHGIOI_LINK 0x0FFFFFFE
#endif


#ifndef ILD_OVERLAYMASK
#define ILD_OVERLAYMASK 0x00000F00
#endif

// All timers belong to the worker thread's message-only window.
#define WORKER_TIMER_HEAL       1
#define WORKER_TIMER_DEBOUNCE   2
#define WORKER_TIMER_SHELLWAIT  3
#define WM_APP_REQUEST_REAPPLY  (WM_APP + 1)

static const UINT   kDebounceMs          = 400;
static const UINT   kShellWaitMs         = 1000;
static const int    kShellWaitMaxTries   = 120;   // give up after about 2 minutes
static const size_t kMaxCacheEntries     = 16;
static const int    kMaxOverlaySize      = 1024;
static const int    kMaxSharedIcons      = 8;
static const WCHAR  kWorkerClassName[]   = L"DesktopIconEnhancerBadgeWorker";

// ---------------------------------------------------------------------------
// Settings and State
// ---------------------------------------------------------------------------
enum class BadgePosition {
    BottomLeft,
    BottomRight,
    TopLeft,
    TopRight,
    TopCenter,
    BottomCenter,
    RawCentered
};

struct OverlayConfig {
    bool enabled = true;
    std::wstring path;
    float opacity = 0.50f;
    bool dim = false;
    float brightness = 1.0f;
    BadgePosition position = BadgePosition::BottomLeft;
    float scale = 0.45f;
    int rotation = 0;       // 0 to 359 degrees
    float padding = 0.0f;   // 0.0 to 0.50 (0% to 50%)
};

struct Settings {
    OverlayConfig shortcut;
    OverlayConfig shield;
    DWORD interval_ms = 120 * 60 * 1000; // 120 minutes (2 hours), 0 = off
    bool reapply_on_refresh = true;
    bool debug_log = false;
    bool match_sizes = true;   // shield.same_size
} g_settings;

// ---------------------------------------------------------------------------
// Logging: debug.log is written only when the debug_log setting is on.
// Never called per icon request.
// ---------------------------------------------------------------------------
static void DebugLog(const wchar_t* fmt, ...) {
    if (!g_settings.debug_log) return;

    WCHAR msg[1024] = {};
    va_list args;
    va_start(args, fmt);
    _vsnwprintf_s(msg, _countof(msg), _TRUNCATE, fmt, args);
    va_end(args);

    SYSTEMTIME st = {};
    GetLocalTime(&st);
    WCHAR line[1200] = {};
    _snwprintf_s(line, _countof(line), _TRUNCATE, L"[%02u:%02u:%02u.%03u] [PID:%lu TID:%lu] %ls\r\n",
                 (unsigned)st.wHour, (unsigned)st.wMinute, (unsigned)st.wSecond, (unsigned)st.wMilliseconds,
                 GetCurrentProcessId(), GetCurrentThreadId(), msg);

    char utf8[3700];
    int len = WideCharToMultiByte(CP_UTF8, 0, line, (int)wcslen(line), utf8, (int)sizeof(utf8), nullptr, nullptr);
    if (len <= 0) return;

    if (!g_badgesLogPath[0]) return;
    HANDLE h = CreateFileW(g_badgesLogPath, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(h, utf8, (DWORD)len, &written, nullptr);
    CloseHandle(h);
}

// Rare lifecycle lines: Windhawk log always, debug.log only with debug_log on.
#define LOG_LIFECYCLE(...) do { Wh_Log(__VA_ARGS__); DebugLog(__VA_ARGS__); } while (0)

static ULONG_PTR g_gdiplusToken = 0;
static std::atomic<bool> g_active{false};        // hooks do custom work only while true
static std::atomic<bool> g_hooksLive{false};     // hook trampolines usable (AfterInit .. BeforeUninit)
static std::atomic<bool> g_isReapplying{false};
static std::atomic<bool> g_imageListHooked{false};
static std::atomic<bool> g_lastApplyOk{false};
static std::atomic<long> g_applyCount{0};
static bool g_inModInit = false;
static int g_linkOverlayId = -1;
static int g_shieldOverlayId = -1;
static int g_shieldStockId = -1;

// Shell process detection: -1 = not known yet, 0 = not the shell process, 1 = shell process
static std::atomic<int> g_shellState{-1};

// Set while the mod itself calls SHChangeNotify, so its own hook ignores the call
static thread_local bool t_selfNotify = false;
static std::atomic<int> g_selfNotifyDepth{0};

// Set while the overlay cache lock is held by this thread (re-entrancy guard for icon hooks)
static thread_local bool t_inOverlayRender = false;

// Exact stock shield location, captured once from the ORIGINAL SHGetStockIconInfo
static bool  g_shieldLocValid = false;
static WCHAR g_shieldLocPath[MAX_PATH] = {};
static WCHAR g_shieldLocFile[MAX_PATH] = {};   // file name part, e.g. imageres.dll
static int   g_shieldLocIndex = 0;             // e.g. -78
static int   g_shieldResId = 0;                // e.g. 78

// Decoded source images (0 = shortcut, 1 = shield). Freed on unload/reload.
static Gdiplus::Bitmap* g_srcImage[2] = {nullptr, nullptr};

// Rendered overlay cache per (kind, size)
enum OverlayKind {
    kKindShortcutBadge = 0,
    kKindShieldBadge = 1,
    kKindShieldStock = 2,
    // The stock shield as the shell pastes it on the icon of a program that asks
    // for elevation: it takes the stock image (IImageList::GetIcon of the stock
    // slot, from shell32) and scales it into the bottom-right quarter of the
    // icon. The shortcut arrow, instead, comes from the 48 px list at 48 px. So
    // both look alike, the shield is rendered for the same 48 px cell: its size
    // and padding are converted from 48 px to the quarter of the desktop icon.
    kKindShieldComposite = 3
};

struct CachedOverlay {
    int kind;
    int cx;
    int cy;
    HBITMAP hDib;   // premultiplied 32-bit DIB (for AlphaBlend)
    HICON hIcon;    // icon built from the same pixels
};

// The cell the shortcut arrow is drawn in on an icon (SHIL_EXTRALARGE).
static const int kBadgeCellPx = 48;
// SHIL_EXTRALARGE size at the current display scaling (60 px at 125%).
static std::atomic<int> g_badgeCellPx{kBadgeCellPx};
static const float kShieldExtraInsetPx = 2.0f;
// Size of the desktop icons (0 = not known), read by the shell process.
static std::atomic<int> g_desktopIconPx{0};

static SRWLOCK g_cacheLock = SRWLOCK_INIT;
static std::vector<CachedOverlay> g_cache;

// Icons handed out for LoadImageW(LR_SHARED): the caller never destroys them,
// so they are created at most once per size (bounded) and intentionally never destroyed.
struct SharedIcon {
    int cx;
    int cy;
    HICON hIcon;
};
static SharedIcon g_sharedShieldIcons[kMaxSharedIcons] = {};
static int g_sharedShieldCount = 0;

// Preserved original image indexes and backup icons for each size
// 0: SHIL_SMALL, 1: SHIL_LARGE, 2: SHIL_EXTRALARGE, 3: SHIL_SYSSMALL, 4: SHIL_JUMBO
static int   g_origLinkOverlayIndices[5] = {-1, -1, -1, -1, -1};
static HICON g_hOrigLinkIcons[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};

static int   g_origShieldOverlayIndices[5] = {-1, -1, -1, -1, -1};
static HICON g_hOrigShieldIcons[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};

static int   g_origStockIndices[5] = {-1, -1, -1, -1, -1};
static HICON g_hOrigStockIcons[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};

// Worker thread
static HANDLE g_workerThread = nullptr;
static DWORD g_workerThreadId = 0;
static std::atomic<HWND> g_workerWnd{nullptr};
static int g_shellWaitTries = 0;   // worker thread only

static const GUID kIID_IImageList =
    {0x46eb5926, 0x582e, 0x4017, {0x9f, 0xdf, 0xe8, 0x99, 0x8d, 0xaa, 0x09, 0x50}};

// Real (unhooked) entry points, resolved in Wh_ModInit before the hooks are applied
using PrivateExtractIconsW_t = UINT(WINAPI*)(LPCWSTR, int, int, int, HICON*, UINT*, UINT, UINT);
using LoadImageW_t = HANDLE(WINAPI*)(HINSTANCE, LPCWSTR, UINT, int, int, UINT);
using SHGetStockIconInfo_t = HRESULT(WINAPI*)(SHSTOCKICONID, UINT, SHSTOCKICONINFO*);
using LoadIconWithScaleDown_t = HRESULT(WINAPI*)(HINSTANCE, PCWSTR, int, int, HICON*);
using SHChangeNotify_t = decltype(&SHChangeNotify);

static PrivateExtractIconsW_t g_pfnRealPrivateExtractIconsW = nullptr;
static SHGetStockIconInfo_t g_pfnRealSHGetStockIconInfo = nullptr;

PrivateExtractIconsW_t PrivateExtractIconsW_Original = nullptr;
LoadImageW_t LoadImageW_Original = nullptr;
SHGetStockIconInfo_t SHGetStockIconInfo_Original = nullptr;
LoadIconWithScaleDown_t LoadIconWithScaleDown_Original = nullptr;
SHChangeNotify_t SHChangeNotify_Original = nullptr;

// ---------------------------------------------------------------------------
// Settings Loader
// ---------------------------------------------------------------------------
static BadgePosition ParsePosition(PCWSTR pPos, BadgePosition def) {
    if (!pPos) return def;
    if (wcscmp(pPos, L"bottom_right") == 0) return BadgePosition::BottomRight;
    if (wcscmp(pPos, L"bottom_left") == 0) return BadgePosition::BottomLeft;
    if (wcscmp(pPos, L"top_left") == 0) return BadgePosition::TopLeft;
    if (wcscmp(pPos, L"top_right") == 0) return BadgePosition::TopRight;
    if (wcscmp(pPos, L"top_center") == 0) return BadgePosition::TopCenter;
    if (wcscmp(pPos, L"bottom_center") == 0) return BadgePosition::BottomCenter;
    if (wcscmp(pPos, L"center") == 0) return BadgePosition::TopCenter;
    if (wcscmp(pPos, L"full") == 0) return BadgePosition::BottomRight;
    return def;
}

static int IntSetting(PCWSTR name, int lo, int hi, int def) {
    int v = Wh_GetIntSetting(name);
    return (v < lo || v > hi) ? def : v;
}

static std::wstring StringSetting(PCWSTR name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring out = (v && *v) ? v : L"";
    if (v) Wh_FreeStringSetting(v);
    return out;
}

static BadgePosition PositionSetting(PCWSTR name, BadgePosition def) {
    PCWSTR v = Wh_GetStringSetting(name);
    BadgePosition pos = ParsePosition(v, def);
    if (v) Wh_FreeStringSetting(v);
    return pos;
}

// The dark style of the shortcut arrow.
static const float kDarkArrowOpacity = 0.80f;
static const float kDarkArrowBrightness = 0.35f;

// Both badges share the look (size, margin, opacity, brightness); the shield can
// have its own size and margin. The arrow's dark style has its own look.
static void LoadSettings() {
    float size = (float)IntSetting(L"badges.size", 5, 100, 32) / 100.0f;
    float padding = (float)IntSetting(L"badges.padding", 0, 50, 8) / 100.0f;
    float opacity = (float)IntSetting(L"badges.opacity", 5, 100, 100) / 100.0f;
    int brightness = IntSetting(L"badges.brightness", 0, 100, 100);

    for (int i = 0; i < 2; i++) {
        OverlayConfig& c = i == 0 ? g_settings.shortcut : g_settings.shield;
        const wchar_t* group = i == 0 ? L"shortcut" : L"shield";
        WCHAR key[64];
        _snwprintf_s(key, _countof(key), _TRUNCATE, L"%ls.enabled", group);
        c.enabled = Wh_GetIntSetting(key) != 0;
        _snwprintf_s(key, _countof(key), _TRUNCATE, L"%ls.image", group);
        c.path = StringSetting(key);
        _snwprintf_s(key, _countof(key), _TRUNCATE, L"%ls.position", group);
        c.position = PositionSetting(key, i == 0 ? BadgePosition::BottomLeft : BadgePosition::BottomRight);
        _snwprintf_s(key, _countof(key), _TRUNCATE, L"%ls.rotation", group);
        c.rotation = IntSetting(key, 0, 100000, 0) % 360;
        c.opacity = opacity;
        c.dim = brightness < 100;
        c.brightness = (float)brightness / 100.0f;
        c.scale = size;
        c.padding = padding;
    }
    // Dark arrow (default): discreet dark gray, whatever the shared look.
    PCWSTR style = Wh_GetStringSetting(L"shortcut.style");
    bool light = style && wcscmp(style, L"light") == 0;
    if (style) Wh_FreeStringSetting(style);
    if (!light) {
        g_settings.shortcut.opacity = kDarkArrowOpacity;
        g_settings.shortcut.dim = true;
        g_settings.shortcut.brightness = kDarkArrowBrightness;
    }

    g_settings.match_sizes = Wh_GetIntSetting(L"shield.same_size") != 0;
    if (!g_settings.match_sizes) {
        g_settings.shield.scale = (float)IntSetting(L"shield.size", 5, 100, 32) / 100.0f;
        g_settings.shield.padding = (float)IntSetting(L"shield.padding", 0, 50, 8) / 100.0f;
    }

    int minutes = IntSetting(L"badges_advanced.check_interval_minutes", 0, 35000, 120);  // below USER_TIMER_MAXIMUM
    g_settings.interval_ms = (DWORD)minutes * 60u * 1000u;
    g_settings.reapply_on_refresh = Wh_GetIntSetting(L"badges_advanced.reapply_on_refresh") != 0;
    g_settings.debug_log = Wh_GetIntSetting(L"badges_advanced.debug_log") != 0;
}


// ---------------------------------------------------------------------------
// Built-in theme "Principal": the shortcut arrow and the shield, PNG (palette
// with alpha), borders already trimmed, 256 px on the long side. Used when the
// image path setting is empty or the file cannot be read.
// ---------------------------------------------------------------------------
static const char kPrincipalShortcutPng[] =
    "iVBORw0KGgoAAAANSUhEUgAAAMEAAAEACAMAAAA9X+ILAAADAFBMVEXKysoAAADR0dH////JyclLS0u2traXl5e0tLTFxcWJiYl+fn6UlJSnp6"
    "dTU1OUlJR3d3eWlpa2trZoaGi3t7eIiIioqKi2trY3NzfBwcGqqqpoaGgoKCimpqaoqKh3d3dLS0sZGRmHh4erq6vBwcGamppcXFzBwcGPj4+x"
    "sbGPj4+7u7vAwMBjY2O/v78xMTErKyseHh4AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAADBnGDYAAABAHRSTlP+AP4B"
    "yxm1HMa3KQQrcBlzL0ySLXRJkFMMlQMZEkw0RCQOGahViShmdheALTFF4CkjIgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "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";
static const char kPrincipalShieldPng[] =
    "iVBORw0KGgoAAAANSUhEUgAAAPMAAAEACAMAAABRWbAOAAADAFBMVEV6k7jy0XMAAADxznOFl6t2jKzkzYm1sZX114X///9/f3/awXmqqqqEm8"
    "J5iaRpdo3//6tpdo3YvXj//3/NuHlVqqraxYS4pnBzg5ppeY+qqlX84YmrmWtVVap/f/9MV2p8lMF1hJdZZXb/qqp///9qe5J3h6O2pXH//wB0"
    "hJvRunpWZHTcxoOtmWmWhVZ0g5m5p3C/v3+GeFFXV1Wqqv//f3/ItHnDrHQzN0ovNTcnKC/NuYSBjqxQXGzWwnm2rpYUGBT/qlWUh1p/fwAAAP"
    "8XJixzaU5zg5zRuoNDSFhpdIcA///Fs4L/AADaxYgAf384KhXZvoKjjmrGt304RlA8SllJNzOIlJdUSS364HnkyYZrWUanl3BjbYTYw4aLfU+Y"
    "i2jPtolbSjMAAH/CqnJWZX1ebYTjyYxoVjVzXkyaimOAjKn/v39qepB/f78SFih6iaW+qHJ4iaZtXj44OlF4h6KIoMG9rYV1g5Y5UFU/f39GOB"
    "xCTGJbVjnFrYR4dVLZwn5ca4PZyn3Is3mHe1duYjtwZ0mxqHzErncbJDhiZ39haXtjanFka313Z0tjbIT//1VsYDJka4RvX29lb4eWln/MmZl/"
    "fz9jTSxVqv+BiZdfcIJfcH2Wf2F6cD+yn2KfkG4VKhVbZG2ciX/FrHGXkXlRXGhSWV+/snjgyX5/v7/Cq4FLS1qZmZmWjoGXoqSPjZd+kamtoo"
    "K7pYOqVVXBupq/f38vNz/BtqMqLz+ijGeikFYqFRXAqHOlmXIaNTUAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEX8z6AAABAHRSTlP+/gD+"
    "/vn9/v4BAvED/9RRA23wArAD0m+xjwP/TgMCLv+VTQMCrrBQAcnJL+lrUGyMBC4FAwKOkBgPD5P2R9P+DAM1AgESJOWzJDQBcwG2AhDGM0wXJx"
    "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"
    "8+/hOVe2QfEAAAAASUVORK5CYII=";

static std::vector<BYTE> DecodeBase64(const char* text) {
    static const signed char map[128] = {
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1,
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
        -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1 };
    std::vector<BYTE> out;
    unsigned acc = 0;
    int bits = 0;
    for (const char* c = text; *c; c++) {
        unsigned char ch = (unsigned char)*c;
        if (ch >= 128 || map[ch] < 0) continue;   // '=' and anything else end nothing: skipped
        acc = (acc << 6) | (unsigned)map[ch];
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back((BYTE)((acc >> bits) & 0xFF));
        }
    }
    return out;
}

// ---------------------------------------------------------------------------
// Source image decoding: once per settings load, file not kept open
// ---------------------------------------------------------------------------
// The box of the pixels that are not fully transparent (alpha > 8), so the
// scale and the padding apply to what is seen, whatever empty border the image
// file has. Empty box: the whole image.
static Gdiplus::Rect OpaqueBounds(Gdiplus::Bitmap* bmp) {
    INT w = (INT)bmp->GetWidth(), h = (INT)bmp->GetHeight();
    Gdiplus::Rect all(0, 0, w, h);
    Gdiplus::BitmapData bd = {};
    if (bmp->LockBits(&all, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bd) != Gdiplus::Ok) return all;
    INT x0 = w, y0 = h, x1 = -1, y1 = -1;
    for (INT y = 0; y < h; y++) {
        const DWORD* row = (const DWORD*)((const BYTE*)bd.Scan0 + (size_t)y * bd.Stride);
        for (INT x = 0; x < w; x++) {
            if ((row[x] >> 24) > 8) {
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
        }
    }
    bmp->UnlockBits(&bd);
    if (x1 < x0 || y1 < y0) return all;
    return Gdiplus::Rect(x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

// A 32-bit copy of the decoded image, trimmed to its visible pixels.
static Gdiplus::Bitmap* CopyTrimmed(Gdiplus::Bitmap* decoded) {
    if (!decoded || decoded->GetLastStatus() != Gdiplus::Ok) return nullptr;
    UINT w = decoded->GetWidth();
    UINT h = decoded->GetHeight();
    if (w == 0 || h == 0 || w > 8192 || h > 8192) return nullptr;
    Gdiplus::Bitmap full((INT)w, (INT)h, PixelFormat32bppARGB);
    if (full.GetLastStatus() != Gdiplus::Ok) return nullptr;
    {
        Gdiplus::Graphics g(&full);
        g.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
        if (g.DrawImage(decoded, Gdiplus::Rect(0, 0, (INT)w, (INT)h), 0, 0, (INT)w, (INT)h,
                        Gdiplus::UnitPixel) != Gdiplus::Ok) {
            return nullptr;
        }
    }
    Gdiplus::Rect r = OpaqueBounds(&full);
    Gdiplus::Bitmap* mem = new Gdiplus::Bitmap(r.Width, r.Height, PixelFormat32bppARGB);
    if (!mem || mem->GetLastStatus() != Gdiplus::Ok) {
        delete mem;
        return nullptr;
    }
    {
        Gdiplus::Graphics g(mem);
        g.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
        if (g.DrawImage(&full, Gdiplus::Rect(0, 0, r.Width, r.Height), r.X, r.Y, r.Width, r.Height,
                        Gdiplus::UnitPixel) != Gdiplus::Ok) {
            delete mem;
            return nullptr;
        }
    }
    return mem;
}

static Gdiplus::Bitmap* DecodeImageToMemory(const std::wstring& path) {
    if (path.empty()) return nullptr;
    Gdiplus::Bitmap* fileBmp = Gdiplus::Bitmap::FromFile(path.c_str());
    if (!fileBmp) return nullptr;
    Gdiplus::Bitmap* mem = CopyTrimmed(fileBmp);
    delete fileBmp;  // releases the file
    return mem;
}

static Gdiplus::Bitmap* DecodeBuiltInImage(bool shortcut) {
    std::vector<BYTE> png = DecodeBase64(shortcut ? kPrincipalShortcutPng : kPrincipalShieldPng);
    if (png.empty()) return nullptr;
    IStream* stream = SHCreateMemStream(png.data(), (UINT)png.size());
    if (!stream) return nullptr;
    Gdiplus::Bitmap* decoded = Gdiplus::Bitmap::FromStream(stream);
    Gdiplus::Bitmap* mem = CopyTrimmed(decoded);
    delete decoded;
    stream->Release();
    return mem;
}

// The custom file when the path is set and readable, else the built-in theme.
static Gdiplus::Bitmap* LoadSourceImage(bool shortcut, const std::wstring& path) {
    if (Gdiplus::Bitmap* fromFile = DecodeImageToMemory(path)) return fromFile;
    if (!path.empty()) LOG_LIFECYCLE(L"Badges: could not load %ls, using the built-in image", path.c_str());
    return DecodeBuiltInImage(shortcut);
}

static void FreeSourceImages() {
    for (auto& p : g_srcImage) {
        if (p) {
            delete p;
            p = nullptr;
        }
    }
}

// ---------------------------------------------------------------------------
// Icon Generation: 32-bit Premultiplied ARGB DIBSection with 0x00 Mask
// Renders from an already decoded bitmap. If outDib is given, the DIB section
// (premultiplied pixels) is returned to the caller instead of being deleted.
// ---------------------------------------------------------------------------
static HICON CreateCustomOverlayIcon(
    int cx, int cy,
    Gdiplus::Bitmap* pSrc,
    float opacity,
    BadgePosition pos,
    float scale,
    float brightness = 1.0f,
    int rotation = 0,
    float padding = 0.0f,
    HBITMAP* outDib = nullptr
) {
    if (outDib) *outDib = nullptr;
    if (cx <= 0 || cy <= 0 || !pSrc) return nullptr;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth       = cx;
    bi.bmiHeader.biHeight      = -cy; // top-down
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hColor = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hColor || !bits) {
        if (hColor) DeleteObject(hColor);
        return nullptr;
    }

    memset(bits, 0, (size_t)cx * cy * 4);

    if (pSrc->GetWidth() > 0 && pSrc->GetHeight() > 0) {
        Gdiplus::Bitmap target(cx, cy, cx * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Gdiplus::Graphics g(&target);

        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

        // Opacity & Brightness/Dim Color Matrix
        Gdiplus::ColorMatrix cm = {{
            {brightness, 0.0f, 0.0f, 0.0f, 0.0f},
            {0.0f, brightness, 0.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, brightness, 0.0f, 0.0f},
            {0.0f, 0.0f, 0.0f, opacity, 0.0f},
            {0.0f, 0.0f, 0.0f, 0.0f, 1.0f}
        }};
        Gdiplus::ImageAttributes ia;
        ia.SetColorMatrix(&cm, Gdiplus::ColorMatrixFlagsDefault, Gdiplus::ColorAdjustTypeBitmap);
        ia.SetWrapMode(Gdiplus::WrapModeTileFlipXY);

        int maxTargetW = (pos == BadgePosition::RawCentered) ? cx : (int)roundf((float)cx * scale);
        int maxTargetH = (pos == BadgePosition::RawCentered) ? cy : (int)roundf((float)cy * scale);
        if (maxTargetW < 1) maxTargetW = 1;
        if (maxTargetH < 1) maxTargetH = 1;

        float srcAspect = (float)pSrc->GetWidth() / (float)pSrc->GetHeight();
        float targetAspect = (float)maxTargetW / (float)maxTargetH;

        int dstW = 0, dstH = 0;
        if (srcAspect > targetAspect) {
            dstW = maxTargetW;
            dstH = (int)roundf((float)maxTargetW / srcAspect);
        } else {
            dstH = maxTargetH;
            dstW = (int)roundf((float)maxTargetH * srcAspect);
        }
        if (dstW < 1) dstW = 1;
        if (dstH < 1) dstH = 1;

        // Apply fine rotation bounding-box fit to prevent clipping
        int normRot = ((rotation % 360) + 360) % 360;
        if (normRot != 0) {
            float rad = (float)normRot * 3.14159265358979323846f / 180.0f;
            float cosA = fabsf(cosf(rad));
            float sinA = fabsf(sinf(rad));
            float boundingW = (float)dstW * cosA + (float)dstH * sinA;
            float boundingH = (float)dstW * sinA + (float)dstH * cosA;
            float fitScale = 1.0f;
            if (boundingW > (float)dstW || boundingH > (float)dstH) {
                float sW = (float)dstW / boundingW;
                float sH = (float)dstH / boundingH;
                fitScale = (sW < sH) ? sW : sH;
            }
            dstW = (int)roundf((float)dstW * fitScale);
            dstH = (int)roundf((float)dstH * fitScale);
            if (dstW < 1) dstW = 1;
            if (dstH < 1) dstH = 1;
        }

        // Apply edge padding
        int padX = (int)roundf((float)cx * padding);
        int padY = (int)roundf((float)cy * padding);

        int dstX = 0, dstY = 0;
        switch (pos) {
            case BadgePosition::BottomLeft:
                dstX = padX;
                dstY = cy - dstH - padY;
                break;
            case BadgePosition::BottomRight:
                dstX = cx - dstW - padX;
                dstY = cy - dstH - padY;
                break;
            case BadgePosition::TopLeft:
                dstX = padX;
                dstY = padY;
                break;
            case BadgePosition::TopRight:
                dstX = cx - dstW - padX;
                dstY = padY;
                break;
            case BadgePosition::TopCenter:
                dstX = (cx - dstW) / 2;
                dstY = padY;
                break;
            case BadgePosition::BottomCenter:
                dstX = (cx - dstW) / 2;
                dstY = cy - dstH - padY;
                break;
            case BadgePosition::RawCentered:
            default:
                dstX = (cx - dstW) / 2;
                dstY = (cy - dstH) / 2;
                break;
        }

        // Clamping to guarantee badge never overflows icon bounds
        if (dstX < 0) dstX = 0;
        if (dstX > cx - dstW) dstX = cx - dstW;
        if (dstY < 0) dstY = 0;
        if (dstY > cy - dstH) dstY = cy - dstH;

        // Render with rotation around badge center
        float centerX = (float)dstX + (float)dstW / 2.0f;
        float centerY = (float)dstY + (float)dstH / 2.0f;
        if (normRot != 0) {
            g.TranslateTransform(centerX, centerY);
            g.RotateTransform((float)normRot);
            g.TranslateTransform(-centerX, -centerY);
        }

        g.DrawImage(pSrc, Gdiplus::Rect(dstX, dstY, dstW, dstH),
                    0, 0, pSrc->GetWidth(), pSrc->GetHeight(),
                    Gdiplus::UnitPixel, &ia);

        if (normRot != 0) {
            g.ResetTransform();
        }
    }

    // 1-bit mask: MUST BE 0x00 so the 32-bit ARGB alpha channel governs all transparency
    int rowBytes = ((cx + 15) / 16) * 2;
    std::vector<BYTE> maskBits((size_t)rowBytes * cy, 0x00);
    HBITMAP hMask = CreateBitmap(cx, cy, 1, 1, maskBits.data());

    ICONINFO ii = {};
    ii.fIcon    = TRUE;
    ii.hbmColor = hColor;
    ii.hbmMask  = hMask;
    HICON hIcon = CreateIconIndirect(&ii);

    if (hMask) DeleteObject(hMask);
    if (outDib && hIcon) {
        *outDib = hColor;
    } else {
        DeleteObject(hColor);
    }

    return hIcon;
}

// ---------------------------------------------------------------------------
// Rendered overlay cache (bounded, LRU, cleared on settings change/unload)
// All access under g_cacheLock (exclusive): it also serializes GDI+ use of the
// shared decoded source bitmaps.
// ---------------------------------------------------------------------------
static void FreeCacheEntry(CachedOverlay& e) {
    if (e.hIcon) DestroyIcon(e.hIcon);
    if (e.hDib) DeleteObject(e.hDib);
    e.hIcon = nullptr;
    e.hDib = nullptr;
}

static void ClearOverlayCacheLocked() {
    for (auto& e : g_cache) FreeCacheEntry(e);
    g_cache.clear();
}

static CachedOverlay* FindOrCreateCachedLocked(int kind, int cx, int cy) {
    if (cx <= 0 || cy <= 0 || cx > kMaxOverlaySize || cy > kMaxOverlaySize) return nullptr;

    for (size_t i = 0; i < g_cache.size(); i++) {
        if (g_cache[i].kind == kind && g_cache[i].cx == cx && g_cache[i].cy == cy) {
            if (i + 1 != g_cache.size()) {
                CachedOverlay e = g_cache[i];
                g_cache.erase(g_cache.begin() + i);
                g_cache.push_back(e);
            }
            return &g_cache.back();
        }
    }

    if (!g_gdiplusToken) return nullptr;
    const bool isShortcut = (kind == kKindShortcutBadge);
    Gdiplus::Bitmap* src = g_srcImage[isShortcut ? 0 : 1];
    if (!src) return nullptr;
    const OverlayConfig& c = isShortcut ? g_settings.shortcut : g_settings.shield;
    BadgePosition pos = (kind == kKindShieldStock) ? BadgePosition::RawCentered : c.position;
    float pad = (kind == kKindShieldStock) ? 0.0f : c.padding;
    float scale = c.scale;
    if (kind == kKindShieldComposite) {
        int icon = g_desktopIconPx.load();
        float cell = (float)g_badgeCellPx.load();
        // The arrow cell on a desktop icon is at most half the icon (measured:
        // the arrow keeps the same share of the icon at every size up to 2x the
        // cell): the shield uses the same cell, or it is twice the arrow.
        if (icon > 0 && (float)icon / 2.0f < cell) cell = (float)icon / 2.0f;
        float quarter = icon > 0 ? (float)icon / 2.0f : cell;
        float k = cell / quarter;
        scale = c.scale * k > 1.0f ? 1.0f : c.scale * k;
        // The shell sets the 48 px arrow cell about 2 px further in from the
        // corner than the quarter (measured at 121 px icons): same inset here,
        // so both badges have the same margin, mirrored.
        pad = c.padding * k + kShieldExtraInsetPx / quarter;
        if (pad > 0.5f) pad = 0.5f;
    }

    HBITMAP hDib = nullptr;
    HICON hIcon = CreateCustomOverlayIcon(cx, cy, src, c.opacity, pos, scale,
                                          c.brightness, c.rotation, pad, &hDib);
    if (!hIcon || !hDib) {
        if (hIcon) DestroyIcon(hIcon);
        if (hDib) DeleteObject(hDib);
        return nullptr;
    }

    if (g_cache.size() >= kMaxCacheEntries) {
        FreeCacheEntry(g_cache.front());
        g_cache.erase(g_cache.begin());
    }
    g_cache.push_back(CachedOverlay{kind, cx, cy, hDib, hIcon});
    return &g_cache.back();
}

// Returns a new icon handle owned by the caller (or nullptr).
static HICON GetOverlayIconCopy(int kind, int cx, int cy) {
    HICON hCopy = nullptr;
    AcquireSRWLockExclusive(&g_cacheLock);
    t_inOverlayRender = true;
    if (CachedOverlay* e = FindOrCreateCachedLocked(kind, cx, cy)) {
        hCopy = CopyIcon(e->hIcon);
    }
    t_inOverlayRender = false;
    ReleaseSRWLockExclusive(&g_cacheLock);
    return hCopy;
}

// Shared (never destroyed) shield icon for LoadImageW(LR_SHARED) callers.
static HICON GetSharedShieldIcon(int cx, int cy) {
    HICON hIcon = nullptr;
    AcquireSRWLockExclusive(&g_cacheLock);
    t_inOverlayRender = true;
    for (int i = 0; i < g_sharedShieldCount; i++) {
        if (g_sharedShieldIcons[i].cx == cx && g_sharedShieldIcons[i].cy == cy) {
            hIcon = g_sharedShieldIcons[i].hIcon;
            break;
        }
    }
    if (!hIcon && g_sharedShieldCount < kMaxSharedIcons) {
        if (CachedOverlay* e = FindOrCreateCachedLocked(kKindShieldStock, cx, cy)) {
            hIcon = CopyIcon(e->hIcon);
            if (hIcon) {
                g_sharedShieldIcons[g_sharedShieldCount++] = SharedIcon{cx, cy, hIcon};
            }
        }
    }
    t_inOverlayRender = false;
    ReleaseSRWLockExclusive(&g_cacheLock);
    return hIcon;
}

// Alpha-blends the cached premultiplied overlay at (x, y, w, h).
static bool DrawOverlayBlended(HDC hdcDst, int x, int y, int w, int h, int kind, BYTE alpha) {
    if (alpha == 0) return true;
    bool ok = false;
    AcquireSRWLockExclusive(&g_cacheLock);
    t_inOverlayRender = true;
    if (CachedOverlay* e = FindOrCreateCachedLocked(kind, w, h)) {
        HDC memDC = CreateCompatibleDC(nullptr);
        if (memDC) {
            HGDIOBJ old = SelectObject(memDC, e->hDib);
            if (old) {
                BLENDFUNCTION bf = {};
                bf.BlendOp = AC_SRC_OVER;
                bf.BlendFlags = 0;
                bf.SourceConstantAlpha = alpha;
                bf.AlphaFormat = AC_SRC_ALPHA;
                ok = AlphaBlend(hdcDst, x, y, w, h, memDC, 0, 0, w, h, bf) != FALSE;
                SelectObject(memDC, old);
            }
            DeleteDC(memDC);
        }
    }
    t_inOverlayRender = false;
    ReleaseSRWLockExclusive(&g_cacheLock);
    return ok;
}

// ---------------------------------------------------------------------------
// Shell process detection and desktop refresh (shell process only)
// ---------------------------------------------------------------------------
static int QueryShellState() {
    HWND hShell = GetShellWindow();
    if (!hShell) return -1;
    DWORD pid = 0;
    GetWindowThreadProcessId(hShell, &pid);
    return (pid == GetCurrentProcessId()) ? 1 : 0;
}

static bool IsShellProcess() {
    return g_shellState.load() == 1;
}

static HWND GetDesktopDefView() {
    HWND hDefView = nullptr;
    if (HWND hShell = GetShellWindow()) {
        hDefView = FindWindowExW(hShell, nullptr, L"SHELLDLL_DefView", nullptr);
    }
    if (!hDefView) {
        HWND hProgman = FindWindowW(L"Progman", L"Program Manager");
        hDefView = FindWindowExW(hProgman, nullptr, L"SHELLDLL_DefView", nullptr);
        if (!hDefView) {
            HWND hWorker = nullptr;
            while ((hWorker = FindWindowExW(nullptr, hWorker, L"WorkerW", nullptr)) != nullptr) {
                hDefView = FindWindowExW(hWorker, nullptr, L"SHELLDLL_DefView", nullptr);
                if (hDefView) break;
            }
        }
    }
    return hDefView;
}

static HWND GetDesktopFolderView() {
    HWND hDefView = GetDesktopDefView();
    if (hDefView) {
        HWND lv = FindWindowExW(hDefView, nullptr, L"SysListView32", L"FolderView");
        if (!lv) lv = FindWindowExW(hDefView, nullptr, nullptr, nullptr);
        return lv;
    }
    return nullptr;
}

// Size of the desktop ListView's icons, through the comctl32 v6 that registered
// its class (explorer.exe also has the old 5.8 loaded).
static int QueryDesktopIconPx(HWND lv) {
    DWORD_PTR r = 0;
    if (!SendMessageTimeoutW(lv, LVM_GETIMAGELIST, LVSIL_NORMAL, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &r) || !r) {
        return 0;
    }
    HMODULE cc = (HMODULE)GetClassLongPtrW(lv, GCLP_HMODULE);
    using HimlQI_t = HRESULT(WINAPI*)(HIMAGELIST, REFIID, void**);
    auto pQI = cc ? (HimlQI_t)GetProcAddress(cc, "HIMAGELIST_QueryInterface") : nullptr;
    IImageList* p = nullptr;
    if (!pQI || FAILED(pQI((HIMAGELIST)r, kIID_IImageList, (void**)&p)) || !p) return 0;
    int cx = 0, cy = 0;
    p->GetIconSize(&cx, &cy);
    p->Release();
    return cx > 0 && cx <= 1024 ? cx : 0;
}

// fullRefresh = false: repaint the desktop list view only.
// fullRefresh = true : also tell the shell that the associations changed (ignored
//                      by this mod's own hook). At a zoom size that is none of the
//                      system sizes the desktop bakes the overlays into each item's
//                      image when it fills the view; this makes it fetch the item
//                      images again, here and in open folder windows, in place.
// Never F5 (FCIDM_SHVIEW_REFRESH): the desktop then enumerates its items again
// and icons that share a sort position swap places on every load.
static void RedrawDesktop(bool fullRefresh) {
    if (!IsShellProcess()) return;

    if (HWND hDesktop = GetDesktopFolderView()) {
        int px = QueryDesktopIconPx(hDesktop);
        if (px > 0 && px != g_desktopIconPx.exchange(px)) {
            AcquireSRWLockExclusive(&g_cacheLock);
            ClearOverlayCacheLocked();      // the shield is rendered for the icon size
            ReleaseSRWLockExclusive(&g_cacheLock);
            DebugLog(L"Badges: desktop icons are %d px", px);
        }
        // The desktop icon enhancer keeps finished icons (badges included):
        // ask it to make them again, then repaint.
        static const UINT kImagesChangedMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.ImagesChanged");
        if (kImagesChangedMsg) PostMessageW(hDesktop, kImagesChangedMsg, 0, 0);
        InvalidateRect(hDesktop, nullptr, TRUE);
    }
    if (!fullRefresh) {
        DebugLog(L"Badges: desktop repainted (no F5)");
        return;
    }

    t_selfNotify = true;
    g_selfNotifyDepth.fetch_add(1);
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST | SHCNF_FLUSHNOWAIT, nullptr, nullptr);
    g_selfNotifyDepth.fetch_sub(1);
    t_selfNotify = false;

    DebugLog(L"Badges: desktop repainted, association change notified (no F5)");
}

// ---------------------------------------------------------------------------
// Exact UAC shield matching (location reported by the original SHGetStockIconInfo)
// ---------------------------------------------------------------------------
static LPCWSTR FileNamePart(LPCWSTR path) {
    LPCWSTR name = path;
    for (LPCWSTR p = path; *p; p++) {
        if (*p == L'\\' || *p == L'/') name = p + 1;
    }
    return name;
}

static HRESULT CallStockIconInfo(SHSTOCKICONID siid, UINT flags, SHSTOCKICONINFO* psii) {
    SHGetStockIconInfo_t pfn = (g_hooksLive.load() && SHGetStockIconInfo_Original)
        ? SHGetStockIconInfo_Original : g_pfnRealSHGetStockIconInfo;
    return pfn ? pfn(siid, flags, psii) : E_FAIL;
}

// Called once in Wh_ModInit, before the hooks are applied: g_pfnRealSHGetStockIconInfo
// is the original function, not this mod's hook.
static void CaptureShieldLocation() {
    g_shieldLocValid = false;
    if (!g_pfnRealSHGetStockIconInfo) return;
    SHSTOCKICONINFO sii = {};
    sii.cbSize = sizeof(sii);
    if (SUCCEEDED(g_pfnRealSHGetStockIconInfo(SIID_SHIELD, SHGSI_ICONLOCATION, &sii)) && sii.szPath[0]) {
        wcsncpy_s(g_shieldLocPath, sii.szPath, _TRUNCATE);
        wcsncpy_s(g_shieldLocFile, FileNamePart(sii.szPath), _TRUNCATE);
        g_shieldLocIndex = sii.iIcon;
        if (sii.iIcon < 0) {
            g_shieldResId = -sii.iIcon;
        } else {
            g_shieldResId = (_wcsicmp(g_shieldLocFile, L"imageres.dll") == 0) ? 78 : 0;
        }
        g_shieldLocValid = (g_shieldLocFile[0] != L'\0');
    }
}

static bool IsShieldFileName(LPCWSTR path) {
    if (!g_shieldLocValid || !path) return false;
    LPCWSTR name = FileNamePart(path);
    if (_wcsicmp(name, g_shieldLocFile) == 0) return true;
    size_t n = wcslen(g_shieldLocFile);
    return _wcsnicmp(name, g_shieldLocFile, n) == 0 && _wcsicmp(name + n, L".mun") == 0;
}

static bool IsShieldRequest(LPCWSTR szFileName, int nIconIndex) {
    return g_shieldLocValid && nIconIndex == g_shieldLocIndex && IsShieldFileName(szFileName);
}

static bool IsShieldResource(HINSTANCE hInst, ULONG_PTR resId) {
    if (!g_shieldLocValid || g_shieldResId <= 0 || resId != (ULONG_PTR)g_shieldResId || !hInst) {
        return false;
    }
    WCHAR modName[MAX_PATH] = {};
    DWORD n = GetModuleFileNameW(hInst, modName, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return false;
    return IsShieldFileName(modName);
}

static bool GetIconPixelSize(HICON hIcon, int* cx, int* cy) {
    ICONINFO ii = {};
    if (!hIcon || !GetIconInfo(hIcon, &ii)) return false;
    BITMAP bm = {};
    bool ok = false;
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm)) {
        *cx = bm.bmWidth;
        *cy = bm.bmHeight;
        ok = true;
    } else if (ii.hbmMask && GetObjectW(ii.hbmMask, sizeof(bm), &bm)) {
        *cx = bm.bmWidth;
        *cy = bm.bmHeight / 2;
        ok = true;
    }
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return ok && *cx > 0 && *cy > 0;
}

// ---------------------------------------------------------------------------
// Shell & User32 Hooks for the stock shield (exact location only, no logging)
// ---------------------------------------------------------------------------


// 1. PrivateExtractIconsW (windows.storage.dll / Explorer extraction from imageres.dll)
UINT WINAPI PrivateExtractIconsW_Hook(LPCWSTR szFileName, int nIconIndex, int cxIcon, int cyIcon,
                                      HICON* phicon, UINT* piconid, UINT nIcons, UINT flags) {
    // phicon == NULL is a count query: always answered by the original.
    if (phicon && g_active.load(std::memory_order_relaxed) && !t_inOverlayRender &&
        g_settings.shield.enabled && IsShieldRequest(szFileName, nIconIndex)) {
        const bool pair = (HIWORD(cxIcon) != 0);
        if (nIcons == 1 || (nIcons == 2 && pair)) {
            int cxLarge = LOWORD(cxIcon);
            int cyLarge = LOWORD(cyIcon);
            int cxSmall = HIWORD(cxIcon);
            int cySmall = HIWORD(cyIcon);
            if (cxLarge <= 0) cxLarge = GetSystemMetrics(SM_CXICON);
            if (cyLarge <= 0) cyLarge = GetSystemMetrics(SM_CYICON);
            if (cxSmall <= 0) cxSmall = GetSystemMetrics(SM_CXSMICON);
            if (cySmall <= 0) cySmall = GetSystemMetrics(SM_CYSMICON);

            HICON h0 = GetOverlayIconCopy(kKindShieldStock, cxLarge, cyLarge);
            HICON h1 = (nIcons == 2) ? GetOverlayIconCopy(kKindShieldStock, cxSmall, cySmall) : nullptr;
            if (h0 && (nIcons == 1 || h1)) {
                phicon[0] = h0;
                if (piconid) piconid[0] = (UINT)g_shieldResId;
                if (nIcons == 2) {
                    phicon[1] = h1;
                    if (piconid) piconid[1] = (UINT)g_shieldResId;
                }
                return nIcons;
            }
            if (h0) DestroyIcon(h0);
            if (h1) DestroyIcon(h1);
        }
    }
    return PrivateExtractIconsW_Original(szFileName, nIconIndex, cxIcon, cyIcon, phicon, piconid, nIcons, flags);
}

// 2. LoadImageW (shell dialogs and controls loading the shield resource)
HANDLE WINAPI LoadImageW_Hook(HINSTANCE hInst, LPCWSTR name, UINT type, int cx, int cy, UINT fuLoad) {
    if (type == IMAGE_ICON && IS_INTRESOURCE(name) && hInst &&
        g_active.load(std::memory_order_relaxed) && !t_inOverlayRender &&
        g_settings.shield.enabled && IsShieldResource(hInst, (ULONG_PTR)name)) {
        int w = cx > 0 ? cx : GetSystemMetrics(SM_CXICON);
        int h = cy > 0 ? cy : GetSystemMetrics(SM_CYICON);
        HICON hIcon = (fuLoad & LR_SHARED) ? GetSharedShieldIcon(w, h)
                                           : GetOverlayIconCopy(kKindShieldStock, w, h);
        if (hIcon) return hIcon;
    }
    return LoadImageW_Original(hInst, name, type, cx, cy, fuLoad);
}

// 3. SHGetStockIconInfo (modern shell and TwinUI, SIID_SHIELD with SHGSI_ICON)
HRESULT WINAPI SHGetStockIconInfo_Hook(SHSTOCKICONID siid, UINT uFlags, SHSTOCKICONINFO* psii) {
    HRESULT hr = SHGetStockIconInfo_Original(siid, uFlags, psii);
    if (SUCCEEDED(hr) && siid == SIID_SHIELD && psii && (uFlags & SHGSI_ICON) && psii->hIcon &&
        g_active.load(std::memory_order_relaxed) && !t_inOverlayRender && g_settings.shield.enabled) {
        int cx = 0, cy = 0;
        if (!GetIconPixelSize(psii->hIcon, &cx, &cy)) {
            cx = cy = (uFlags & SHGSI_SMALLICON) ? GetSystemMetrics(SM_CXSMICON) : GetSystemMetrics(SM_CXICON);
        }
        HICON hCustom = GetOverlayIconCopy(kKindShieldStock, cx, cy);
        if (hCustom) {
            DestroyIcon(psii->hIcon);
            psii->hIcon = hCustom;
        }
    }
    return hr;
}

// 4. LoadIconWithScaleDown (comctl32, used by the Windows 11 shell for imageres.dll icons)
HRESULT WINAPI LoadIconWithScaleDown_Hook(HINSTANCE hinst, PCWSTR pszName, int cx, int cy, HICON* phico) {
    if (phico && IS_INTRESOURCE(pszName) && g_active.load(std::memory_order_relaxed) && !t_inOverlayRender &&
        g_settings.shield.enabled && IsShieldResource(hinst, (ULONG_PTR)pszName)) {
        HICON hCustom = GetOverlayIconCopy(kKindShieldStock, cx > 0 ? cx : 48, cy > 0 ? cy : 48);
        if (hCustom) {
            *phico = hCustom;
            return S_OK;
        }
    }
    return LoadIconWithScaleDown_Original(hinst, pszName, cx, cy, phico);
}

// ---------------------------------------------------------------------------
// IImageList::Draw & GetIcon Hooks (CSparseImageList / SHIL_JUMBO)
// ---------------------------------------------------------------------------
using ImageList_Draw_t = HRESULT(STDMETHODCALLTYPE*)(IImageList*, IMAGELISTDRAWPARAMS*);
ImageList_Draw_t Real_ImageList_Draw = nullptr;

using ImageList_GetIcon_t = HRESULT(STDMETHODCALLTYPE*)(IImageList*, int, UINT, HICON*);
ImageList_GetIcon_t Real_ImageList_GetIcon = nullptr;

static thread_local bool t_inImageListHook = false;

static bool IsKnownLinkSlot(int idx) {
    if (idx <= 0) return false;
    for (int i = 0; i < 5; i++) {
        if (g_origLinkOverlayIndices[i] == idx) return true;
    }
    return false;
}

static bool IsKnownShieldSlot(int idx) {
    if (idx <= 0) return false;
    for (int i = 0; i < 5; i++) {
        if (g_origShieldOverlayIndices[i] == idx) return true;
    }
    return false;
}

// Decides what custom image (if any) replaces a draw of image `idx` with overlay `overlayIdx`.
// Returns the kind or -1; *direct = true when the image itself is an overlay/stock slot.
static int ClassifyImageRequest(int idx, int overlayIdx, bool* direct) {
    *direct = false;
    if (g_settings.shield.enabled && idx > 0 && (idx == g_shieldStockId || IsKnownShieldSlot(idx))) {
        *direct = true;
        return (idx == g_shieldStockId) ? kKindShieldStock : kKindShieldBadge;
    }
    if (g_settings.shortcut.enabled && IsKnownLinkSlot(idx)) {
        *direct = true;
        return kKindShortcutBadge;
    }
    if (g_settings.shortcut.enabled && g_linkOverlayId > 0 && overlayIdx == g_linkOverlayId) {
        return kKindShortcutBadge;
    }
    if (g_settings.shield.enabled && g_shieldOverlayId > 0 && overlayIdx == g_shieldOverlayId) {
        return kKindShieldBadge;
    }
    return -1;
}

// Constant alpha for the overlay: the draw's own transparency (ILS_ALPHA + Frame),
// approximately reduced for the blend styles (ILD_BLEND50 = ILD_SELECTED: half,
// ILD_BLEND25 = ILD_FOCUS: three quarters).
static BYTE ComputeDrawAlpha(const IMAGELISTDRAWPARAMS* p) {
    UINT alpha = 255;
    const size_t needed = offsetof(IMAGELISTDRAWPARAMS, Frame) + sizeof(p->Frame);
    if (p->cbSize >= needed && (p->fState & ILS_ALPHA)) {
        alpha = p->Frame & 0xFF;
    }
    if (p->fStyle & ILD_BLEND50) {
        alpha = alpha / 2;
    } else if (p->fStyle & ILD_BLEND25) {
        alpha = (alpha * 3) / 4;
    }
    return (BYTE)alpha;
}

HRESULT STDMETHODCALLTYPE Hook_ImageList_Draw(IImageList* pThis, IMAGELISTDRAWPARAMS* pimldp) {
    if (t_inImageListHook || !g_active.load(std::memory_order_relaxed) || !pThis || !pimldp || !pimldp->hdcDst) {
        return Real_ImageList_Draw(pThis, pimldp);
    }

    bool direct = false;
    int overlayIdx = (int)((pimldp->fStyle & ILD_OVERLAYMASK) >> 8);
    int kind = ClassifyImageRequest(pimldp->i, overlayIdx, &direct);
    if (kind < 0) {
        return Real_ImageList_Draw(pThis, pimldp);
    }

    t_inImageListHook = true;
    int drawW = pimldp->cx;
    int drawH = pimldp->cy;
    if (drawW <= 0 || drawH <= 0) {
        int ilCx = 0, ilCy = 0;
        pThis->GetIconSize(&ilCx, &ilCy);
        if (drawW <= 0) drawW = ilCx;
        if (drawH <= 0) drawH = ilCy;
    }
    BYTE alpha = ComputeDrawAlpha(pimldp);

    HRESULT hr;
    if (direct) {
        if (drawW > 0 && drawH > 0 &&
            DrawOverlayBlended(pimldp->hdcDst, pimldp->x, pimldp->y, drawW, drawH, kind, alpha)) {
            hr = S_OK;
        } else {
            hr = Real_ImageList_Draw(pThis, pimldp);
        }
    } else {
        // Base icon without the stock overlay, then the custom overlay on top
        IMAGELISTDRAWPARAMS base = {};
        size_t copySize = (pimldp->cbSize < sizeof(base)) ? pimldp->cbSize : sizeof(base);
        memcpy(&base, pimldp, copySize);
        base.fStyle &= ~ILD_OVERLAYMASK;
        hr = Real_ImageList_Draw(pThis, &base);
        if (SUCCEEDED(hr) && drawW > 0 && drawH > 0) {
            DrawOverlayBlended(pimldp->hdcDst, pimldp->x, pimldp->y, drawW, drawH, kind, alpha);
        }
    }
    t_inImageListHook = false;
    return hr;
}

static HICON ComposeIconWithOverlay(HICON hBase, int kind, int cx, int cy) {
    HICON hOverlay = GetOverlayIconCopy(kind, cx, cy);
    if (!hOverlay) return nullptr;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = cx;
    bi.bmiHeader.biHeight = -cy;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HDC memDC = CreateCompatibleDC(nullptr);
    HICON hCombined = nullptr;
    if (hBmp && bits && memDC) {
        memset(bits, 0, (size_t)cx * cy * 4);
        HGDIOBJ old = SelectObject(memDC, hBmp);
        DrawIconEx(memDC, 0, 0, hBase, cx, cy, 0, nullptr, DI_NORMAL);
        DrawIconEx(memDC, 0, 0, hOverlay, cx, cy, 0, nullptr, DI_NORMAL);
        SelectObject(memDC, old);

        int rowBytes = ((cx + 15) / 16) * 2;
        std::vector<BYTE> maskBits((size_t)rowBytes * cy, 0x00);
        HBITMAP hMask = CreateBitmap(cx, cy, 1, 1, maskBits.data());
        ICONINFO ii = {};
        ii.fIcon = TRUE;
        ii.hbmColor = hBmp;
        ii.hbmMask = hMask;
        hCombined = CreateIconIndirect(&ii);
        if (hMask) DeleteObject(hMask);
    }
    if (memDC) DeleteDC(memDC);
    if (hBmp) DeleteObject(hBmp);
    DestroyIcon(hOverlay);
    return hCombined;
}

// true when the address is in shell32.dll (the elevation shield compositing).
static bool IsShell32Caller(void* ret) {
    static HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    HMODULE m = nullptr;
    return shell32 && GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                         (LPCWSTR)ret, &m) && m == shell32;
}

HRESULT STDMETHODCALLTYPE Hook_ImageList_GetIcon(IImageList* pThis, int i, UINT flags, HICON* picon) {
    if (t_inImageListHook || !g_active.load(std::memory_order_relaxed) || !pThis || !picon) {
        return Real_ImageList_GetIcon(pThis, i, flags, picon);
    }

    bool direct = false;
    int overlayIdx = (int)((flags & ILD_OVERLAYMASK) >> 8);
    int kind = ClassifyImageRequest(i, overlayIdx, &direct);
    if (kind < 0) {
        return Real_ImageList_GetIcon(pThis, i, flags, picon);
    }

    if (kind == kKindShieldStock && IsShell32Caller(__builtin_return_address(0))) {
        kind = kKindShieldComposite;
    }

    t_inImageListHook = true;
    int ilCx = 0, ilCy = 0;
    pThis->GetIconSize(&ilCx, &ilCy);

    HRESULT hr;
    if (direct) {
        HICON hCustom = (ilCx > 0 && ilCy > 0) ? GetOverlayIconCopy(kind, ilCx, ilCy) : nullptr;
        if (hCustom) {
            *picon = hCustom;
            hr = S_OK;
        } else {
            hr = Real_ImageList_GetIcon(pThis, i, flags, picon);
        }
    } else {
        HICON hBase = nullptr;
        hr = Real_ImageList_GetIcon(pThis, i, flags & ~ILD_OVERLAYMASK, &hBase);
        if (SUCCEEDED(hr) && hBase && ilCx > 0 && ilCy > 0) {
            if (HICON hCombined = ComposeIconWithOverlay(hBase, kind, ilCx, ilCy)) {
                DestroyIcon(hBase);
                hBase = hCombined;
            }
        }
        *picon = hBase;
    }
    t_inImageListHook = false;
    return hr;
}

// Installed once. Wh_ApplyHookOperations only outside Wh_ModInit.
static void EnsureImageListVtableHooked(IImageList* piml) {
    if (g_imageListHooked.load() || !piml) return;
    void** vtable = *(void***)piml;
    if (!vtable) return;
    if (!g_imageListHooked.exchange(true)) {
        Wh_SetFunctionHook(vtable[8], (void*)Hook_ImageList_Draw, (void**)&Real_ImageList_Draw);
        Wh_SetFunctionHook(vtable[10], (void*)Hook_ImageList_GetIcon, (void**)&Real_ImageList_GetIcon);
        if (!g_inModInit) {
            Wh_ApplyHookOperations();
        }
        DebugLog(L"Badges: hooked CSparseImageList Draw(vtable[8]) and GetIcon(vtable[10])");
    }
}

// ---------------------------------------------------------------------------
// Overlay Application Engine (Shortcut & UAC Shield)
// ---------------------------------------------------------------------------
static bool BackupImageListIcon(IImageList* piml, int index, HICON* out) {
    if (!piml || index < 0 || !out) return false;
    bool prev = t_inImageListHook;
    t_inImageListHook = true;   // read the real slot, never this mod's replacement
    HICON h = nullptr;
    HRESULT hr = piml->GetIcon(index, ILD_TRANSPARENT, &h);
    t_inImageListHook = prev;
    if (SUCCEEDED(hr) && h) {
        *out = h;
        return true;
    }
    return false;
}

// Original stock shield at the given size, extracted from its file (not from the
// image list, which may still hold an image left by an older version of the mod).
static HICON ExtractOriginalShieldIcon(int cx, int cy) {
    if (!g_shieldLocValid || !g_shieldLocPath[0]) return nullptr;
    PrivateExtractIconsW_t pfn = (g_hooksLive.load() && PrivateExtractIconsW_Original)
        ? PrivateExtractIconsW_Original : g_pfnRealPrivateExtractIconsW;
    if (!pfn) return nullptr;
    HICON h = nullptr;
    UINT id = 0;
    UINT n = pfn(g_shieldLocPath, g_shieldLocIndex, cx, cy, &h, &id, 1, 0);
    if (n == 0 || n == 0xFFFFFFFF || !h) return nullptr;
    return h;
}

static bool ApplyCustomOverlays(const WCHAR* reason) {
    if (g_isReapplying.exchange(true)) {
        return false; // Guard against concurrent/recursive execution
    }

    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    auto pSHGetImageList = hShell32 ? (HRESULT(WINAPI*)(int, REFIID, void**))
        GetProcAddress(hShell32, "SHGetImageList") : nullptr;
    auto pSHGetIconOverlayIndex = hShell32 ? (int(WINAPI*)(LPCWSTR, int))
        GetProcAddress(hShell32, "SHGetIconOverlayIndexW") : nullptr;

    if (!pSHGetImageList || !pSHGetIconOverlayIndex) {
        g_isReapplying.store(false);
        DebugLog(L"Badges: apply (%ls) skipped, shell32 not ready", reason);
        return false;
    }

    int linkOverlay = pSHGetIconOverlayIndex(nullptr, IDO_SHGIOI_LINK);

    int shieldOverlay = -1;
    int shieldStockIndex = -1;
    SHSTOCKICONINFO sii = {};
    sii.cbSize = sizeof(sii);
    if (SUCCEEDED(CallStockIconInfo(SIID_SHIELD, SHGSI_SYSICONINDEX | SHGSI_ICONLOCATION, &sii))) {
        shieldOverlay = pSHGetIconOverlayIndex(sii.szPath, sii.iIcon);
        shieldStockIndex = sii.iSysImageIndex;
    }
    if (shieldOverlay <= 0) shieldOverlay = 14;

    g_linkOverlayId = linkOverlay;
    g_shieldOverlayId = shieldOverlay;
    g_shieldStockId = shieldStockIndex;

    // The arrow cell at this display scaling: the shield is rendered for it.
    {
        IImageList* xl = nullptr;
        int cx = 0, cy = 0;
        if (SUCCEEDED(pSHGetImageList(2, kIID_IImageList, (void**)&xl)) && xl) {
            xl->GetIconSize(&cx, &cy);
            xl->Release();
        }
        if (cx > 0 && cx <= 512 && cx != g_badgeCellPx.exchange(cx)) {
            AcquireSRWLockExclusive(&g_cacheLock);
            ClearOverlayCacheLocked();
            ReleaseSRWLockExclusive(&g_cacheLock);
            DebugLog(L"Badges: arrow cell is %d px", cx);
        }
    }

    bool ok = false;
    const int sizes[] = { 4, 2, 0, 1, 3 }; // SHIL_JUMBO first (hooks), then the others in place
    int jumboCount = 0;

    for (int shil : sizes) {
        IImageList* piml = nullptr;
        if (FAILED(pSHGetImageList(shil, kIID_IImageList, (void**)&piml)) || !piml) {
            continue;
        }
        int cx = 0, cy = 0;
        int imgCount = 0;
        piml->GetImageCount(&imgCount);
        if (shil == 4) {
            jumboCount = imgCount;
            EnsureImageListVtableHooked(piml);
        }

        if (SUCCEEDED(piml->GetIconSize(&cx, &cy)) && cx > 0 && cy > 0) {
            if (shil != 4) ok = true;

            // 1. Shortcut arrow overlay: always replace curLinkIdx in place (never append slots)
            if (g_settings.shortcut.enabled && linkOverlay > 0) {
                int curLinkIdx = -1;
                piml->GetOverlayImage(linkOverlay, &curLinkIdx);

                if (g_origLinkOverlayIndices[shil] < 0 && curLinkIdx >= 0) {
                    g_origLinkOverlayIndices[shil] = curLinkIdx;
                    BackupImageListIcon(piml, curLinkIdx, &g_hOrigLinkIcons[shil]);
                }

                // If an older run bumped curLinkIdx past SHIL_JUMBO's bounds, point it back
                if (shil != 4 && g_origLinkOverlayIndices[4] > 0 && jumboCount > 0 && curLinkIdx >= jumboCount) {
                    piml->SetOverlayImage(g_origLinkOverlayIndices[4], linkOverlay);
                    curLinkIdx = g_origLinkOverlayIndices[4];
                }

                if (shil != 4 && curLinkIdx > 0) {
                    if (HICON hShortcut = GetOverlayIconCopy(kKindShortcutBadge, cx, cy)) {
                        int dummy = -1;
                        piml->ReplaceIcon(curLinkIdx, hShortcut, &dummy);
                        DestroyIcon(hShortcut);
                    }
                }
            }

            // 2. UAC shield: stock image slot and overlay slot (shil 0..3 in place;
            //    shil 4 is drawn by Hook_ImageList_Draw/GetIcon)
            if (g_settings.shield.enabled) {
                if (shil != 4 && shieldStockIndex > 0 && shieldStockIndex < imgCount) {
                    if (g_origStockIndices[shil] != shieldStockIndex) {
                        if (g_hOrigStockIcons[shil]) {
                            DestroyIcon(g_hOrigStockIcons[shil]);
                            g_hOrigStockIcons[shil] = nullptr;
                        }
                        HICON hOrig = ExtractOriginalShieldIcon(cx, cy);
                        if (!hOrig) BackupImageListIcon(piml, shieldStockIndex, &hOrig);
                        g_hOrigStockIcons[shil] = hOrig;
                        g_origStockIndices[shil] = shieldStockIndex;
                    }
                    if (HICON hStockShield = GetOverlayIconCopy(kKindShieldStock, cx, cy)) {
                        int dummy = -1;
                        piml->ReplaceIcon(shieldStockIndex, hStockShield, &dummy);
                        DestroyIcon(hStockShield);
                    }
                }

                if (shieldOverlay > 0) {
                    int curShieldIdx = -1;
                    piml->GetOverlayImage(shieldOverlay, &curShieldIdx);

                    if (g_origShieldOverlayIndices[shil] < 0 && curShieldIdx >= 0) {
                        g_origShieldOverlayIndices[shil] = curShieldIdx;
                        BackupImageListIcon(piml, curShieldIdx, &g_hOrigShieldIcons[shil]);
                    }

                    if (shil != 4 && curShieldIdx > 0) {
                        if (HICON hShieldBadge = GetOverlayIconCopy(kKindShieldBadge, cx, cy)) {
                            int dummy = -1;
                            piml->ReplaceIcon(curShieldIdx, hShieldBadge, &dummy);
                            DestroyIcon(hShieldBadge);
                        }
                    }
                }
            }
        }
        piml->Release();
    }

    g_lastApplyOk.store(ok);
    long n = g_applyCount.fetch_add(1) + 1;
    g_isReapplying.store(false);

    DebugLog(L"Badges: apply #%ld (%ls) ok=%d linkOverlay=%d shieldOverlay=%d shieldStockIndex=%d",
             n, reason, ok ? 1 : 0, linkOverlay, shieldOverlay, shieldStockIndex);
    return ok;
}

// ---------------------------------------------------------------------------
// Restore Original Overlays on Mod Uninit
// ---------------------------------------------------------------------------
static void FreeBackups() {
    for (int i = 0; i < 5; i++) {
        if (g_hOrigLinkIcons[i]) { DestroyIcon(g_hOrigLinkIcons[i]); g_hOrigLinkIcons[i] = nullptr; }
        if (g_hOrigShieldIcons[i]) { DestroyIcon(g_hOrigShieldIcons[i]); g_hOrigShieldIcons[i] = nullptr; }
        if (g_hOrigStockIcons[i]) { DestroyIcon(g_hOrigStockIcons[i]); g_hOrigStockIcons[i] = nullptr; }
        g_origLinkOverlayIndices[i] = -1;
        g_origShieldOverlayIndices[i] = -1;
        g_origStockIndices[i] = -1;
    }
}

static void RestoreOriginalOverlays() {
    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    auto pSHGetImageList = hShell32 ? (HRESULT(WINAPI*)(int, REFIID, void**))
        GetProcAddress(hShell32, "SHGetImageList") : nullptr;
    auto pSHGetIconOverlayIndex = hShell32 ? (int(WINAPI*)(LPCWSTR, int))
        GetProcAddress(hShell32, "SHGetIconOverlayIndexW") : nullptr;

    if (pSHGetImageList && pSHGetIconOverlayIndex) {
        int linkOverlay = pSHGetIconOverlayIndex(nullptr, IDO_SHGIOI_LINK);

        int shieldOverlay = -1;
        int stockIndex = -1;
        SHSTOCKICONINFO sii = {};
        sii.cbSize = sizeof(sii);
        if (SUCCEEDED(CallStockIconInfo(SIID_SHIELD, SHGSI_SYSICONINDEX | SHGSI_ICONLOCATION, &sii))) {
            shieldOverlay = pSHGetIconOverlayIndex(sii.szPath, sii.iIcon);
            stockIndex = sii.iSysImageIndex;
        }
        if (shieldOverlay <= 0) shieldOverlay = 14;

        const int sizes[] = { 1, 0, 2, 3, 4 };
        for (int shil : sizes) {
            IImageList* piml = nullptr;
            if (FAILED(pSHGetImageList(shil, kIID_IImageList, (void**)&piml)) || !piml) {
                continue;
            }
            if (linkOverlay > 0 && g_origLinkOverlayIndices[shil] >= 0) {
                if (g_hOrigLinkIcons[shil]) {
                    int dummy = -1;
                    piml->ReplaceIcon(g_origLinkOverlayIndices[shil], g_hOrigLinkIcons[shil], &dummy);
                }
                piml->SetOverlayImage(g_origLinkOverlayIndices[shil], linkOverlay);
            }
            if (shieldOverlay > 0 && g_origShieldOverlayIndices[shil] >= 0) {
                if (g_hOrigShieldIcons[shil]) {
                    int dummy = -1;
                    piml->ReplaceIcon(g_origShieldOverlayIndices[shil], g_hOrigShieldIcons[shil], &dummy);
                }
                piml->SetOverlayImage(g_origShieldOverlayIndices[shil], shieldOverlay);
            }
            if (shil != 4 && g_hOrigStockIcons[shil] && g_origStockIndices[shil] > 0 &&
                g_origStockIndices[shil] == stockIndex) {
                int imgCount = 0;
                piml->GetImageCount(&imgCount);
                if (stockIndex < imgCount) {
                    int dummy = -1;
                    piml->ReplaceIcon(stockIndex, g_hOrigStockIcons[shil], &dummy);
                }
            }
            piml->Release();
        }
    }

    FreeBackups();
    RedrawDesktop(true);
}

// ---------------------------------------------------------------------------
// Worker thread: owns every timer (periodic heal, debounced reapply, shell wait)
// ---------------------------------------------------------------------------
static void FinishShellDetection(int state, bool waited) {
    if (state < 0) state = 0;  // gave up waiting: never touch the desktop
    g_shellState.store(state);
    LOG_LIFECYCLE(L"Badges: shell process = %ls (waited %d s)",
                  state == 1 ? L"yes" : L"no", waited ? (int)(g_shellWaitTries * kShellWaitMs / 1000) : 0);

    // Apply again only if the load-time apply did not succeed, or the desktop was
    // created after the load (fresh Explorer start).
    if (!g_lastApplyOk.load() || (state == 1 && waited)) {
        ApplyCustomOverlays(waited ? L"shell-ready" : L"retry");
    }
    if (state == 1) {
        RedrawDesktop(true);
    }
}

static void OnWorkerTimer(HWND hWnd, UINT_PTR id) {
    switch (id) {
        case WORKER_TIMER_DEBOUNCE:
            KillTimer(hWnd, WORKER_TIMER_DEBOUNCE);
            ApplyCustomOverlays(L"shell-change");
            RedrawDesktop(false);
            break;
        case WORKER_TIMER_HEAL:
            ApplyCustomOverlays(L"periodic");
            RedrawDesktop(false);
            break;
        case WORKER_TIMER_SHELLWAIT: {
            g_shellWaitTries++;
            int state = QueryShellState();
            if (state >= 0 || g_shellWaitTries >= kShellWaitMaxTries) {
                KillTimer(hWnd, WORKER_TIMER_SHELLWAIT);
                FinishShellDetection(state, true);
            }
            break;
        }
    }
}

static LRESULT CALLBACK WorkerWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_REQUEST_REAPPLY:
            // Re-arming the same timer id restarts the 400 ms window (debounce)
            SetTimer(hWnd, WORKER_TIMER_DEBOUNCE, kDebounceMs, nullptr);
            return 0;
        case WM_TIMER:
            OnWorkerTimer(hWnd, (UINT_PTR)wParam);
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

static DWORD WINAPI WorkerThreadProc(LPVOID) {
    HMODULE hModule = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&WorkerWndProc, &hModule);
    HINSTANCE hInst = (HINSTANCE)hModule;

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WorkerWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kWorkerClassName;
    ATOM atom = RegisterClassW(&wc);
    HWND hWnd = atom ? CreateWindowExW(0, kWorkerClassName, L"", 0, 0, 0, 0, 0,
                                       HWND_MESSAGE, nullptr, hInst, nullptr) : nullptr;
    if (!hWnd) {
        LOG_LIFECYCLE(L"Badges: worker window creation failed (error %lu)", GetLastError());
        if (atom) UnregisterClassW(kWorkerClassName, hInst);
        return 1;
    }
    g_workerWnd.store(hWnd);
    LOG_LIFECYCLE(L"Badges: worker thread started (heal interval %lu ms)", g_settings.interval_ms);

    if (g_settings.interval_ms > 0) {
        SetTimer(hWnd, WORKER_TIMER_HEAL, g_settings.interval_ms, nullptr);
    }

    int state = QueryShellState();
    if (state >= 0) {
        FinishShellDetection(state, false);
    } else {
        g_shellWaitTries = 0;
        SetTimer(hWnd, WORKER_TIMER_SHELLWAIT, kShellWaitMs, nullptr);
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }

    g_workerWnd.store(nullptr);
    KillTimer(hWnd, WORKER_TIMER_HEAL);
    KillTimer(hWnd, WORKER_TIMER_DEBOUNCE);
    KillTimer(hWnd, WORKER_TIMER_SHELLWAIT);
    DestroyWindow(hWnd);
    UnregisterClassW(kWorkerClassName, hInst);
    LOG_LIFECYCLE(L"Badges: worker thread stopped");
    return 0;
}

static void StartWorker() {
    if (g_workerThread) return;
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, &g_workerThreadId);
    if (!g_workerThread) {
        LOG_LIFECYCLE(L"Badges: could not start the worker thread (error %lu)", GetLastError());
    }
}

// Posts WM_QUIT and joins the worker. No timer survives this call.
static void StopWorker() {
    if (!g_workerThread) return;
    for (int i = 0; i < 100; i++) {
        if (PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0)) break;
        if (WaitForSingleObject(g_workerThread, 20) == WAIT_OBJECT_0) break;  // queue not created yet / already gone
    }
    // The worker only uses SendMessageTimeout and SHChangeNotify(SHCNF_FLUSHNOWAIT).
    WaitForSingleObject(g_workerThread, INFINITE);
    CloseHandle(g_workerThread);
    g_workerThread = nullptr;
    g_workerThreadId = 0;
}

// ---------------------------------------------------------------------------
// SHChangeNotify hook: only posts a request to the worker (never applies here)
// ---------------------------------------------------------------------------
void WINAPI SHChangeNotify_Hook(LONG wEventId, UINT uFlags, LPCVOID dwItem1, LPCVOID dwItem2) {
    SHChangeNotify_Original(wEventId, uFlags, dwItem1, dwItem2);

    if (t_selfNotify || g_selfNotifyDepth.load(std::memory_order_relaxed) > 0) return;
    if (!g_active.load(std::memory_order_relaxed) || !g_settings.reapply_on_refresh) return;

    bool relevant = false;
    if (wEventId & SHCNE_ASSOCCHANGED) {
        relevant = true;
    } else if ((wEventId & SHCNE_UPDATEIMAGE) && (uFlags & SHCNF_TYPE) == SHCNF_DWORD &&
               (DWORD)(ULONG_PTR)dwItem1 == (DWORD)-1) {
        relevant = true;  // global "all images changed" update
    }
    if (!relevant) return;

    if (HWND hWorker = g_workerWnd.load()) {
        PostMessageW(hWorker, WM_APP_REQUEST_REAPPLY, 0, 0);
    }
}

// Every badge setting in one string: a change of any of them reloads the mod
// (the badges are applied once per load; the enhancer's own settings apply live).
static std::wstring SettingsSignature() {
    static const wchar_t* const kInts[] = {
        L"badges.size", L"badges.padding", L"badges.opacity", L"badges.brightness",
        L"shortcut.enabled", L"shortcut.rotation", L"shield.enabled", L"shield.rotation",
        L"shield.same_size", L"shield.size", L"shield.padding",
        L"badges_advanced.check_interval_minutes", L"badges_advanced.reapply_on_refresh",
        L"badges_advanced.debug_log" };
    static const wchar_t* const kStrings[] = {
        L"shortcut.image", L"shortcut.position", L"shortcut.style", L"shield.image", L"shield.position" };
    std::wstring sig;
    for (const wchar_t* k : kInts) {
        sig += std::to_wstring(Wh_GetIntSetting(k));
        sig += L'|';
    }
    for (const wchar_t* k : kStrings) {
        PCWSTR v = Wh_GetStringSetting(k);
        if (v) {
            sig += v;
            Wh_FreeStringSetting(v);
        }
        sig += L'|';
    }
    return sig;
}
static std::wstring g_signature;

static BOOL Init() {
    g_inModInit = true;
    LoadSettings();
    g_signature = SettingsSignature();
    LOG_LIFECYCLE(L"Badges: Init (pid %lu)", GetCurrentProcessId());

    Gdiplus::GdiplusStartupInput gsi;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &gsi, NULL) != Gdiplus::Ok) {
        g_gdiplusToken = 0;
        LOG_LIFECYCLE(L"Badges: GdiplusStartup failed");
        g_inModInit = false;
        return FALSE;
    }

    // Decode each PNG once for this settings load
    if (g_settings.shortcut.enabled) {
        g_srcImage[0] = LoadSourceImage(true, g_settings.shortcut.path);
        if (!g_srcImage[0]) LOG_LIFECYCLE(L"Badges: no shortcut image");
    }
    if (g_settings.shield.enabled) {
        g_srcImage[1] = LoadSourceImage(false, g_settings.shield.path);
        if (!g_srcImage[1]) LOG_LIFECYCLE(L"Badges: no shield image");
    }

    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    if (hUser32) {
        g_pfnRealPrivateExtractIconsW = (PrivateExtractIconsW_t)GetProcAddress(hUser32, "PrivateExtractIconsW");
    }
    if (hShell32) {
        g_pfnRealSHGetStockIconInfo = (SHGetStockIconInfo_t)GetProcAddress(hShell32, "SHGetStockIconInfo");
    }

    // Exact shield location from the original function (hooks are not applied yet)
    CaptureShieldLocation();
    DebugLog(L"Badges: shield location %ls,%d (resource %d, valid=%d)",
             g_shieldLocPath, g_shieldLocIndex, g_shieldResId, g_shieldLocValid ? 1 : 0);

    // Hooks: user32 (PrivateExtractIconsW, LoadImageW), comctl32 (LoadIconWithScaleDown),
    // shell32 (SHGetStockIconInfo, SHChangeNotify)
    if (hUser32) {
        if (g_pfnRealPrivateExtractIconsW) {
            Wh_SetFunctionHook((void*)g_pfnRealPrivateExtractIconsW, (void*)PrivateExtractIconsW_Hook,
                               (void**)&PrivateExtractIconsW_Original);
        }
        if (auto pFunc = (LoadImageW_t)GetProcAddress(hUser32, "LoadImageW")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)LoadImageW_Hook, (void**)&LoadImageW_Original);
        }
    }
    if (HMODULE hComCtl = GetModuleHandleW(L"comctl32.dll")) {
        if (auto pFunc = (LoadIconWithScaleDown_t)GetProcAddress(hComCtl, "LoadIconWithScaleDown")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)LoadIconWithScaleDown_Hook, (void**)&LoadIconWithScaleDown_Original);
        }
    }
    if (hShell32) {
        if (g_pfnRealSHGetStockIconInfo) {
            Wh_SetFunctionHook((void*)g_pfnRealSHGetStockIconInfo, (void*)SHGetStockIconInfo_Hook,
                               (void**)&SHGetStockIconInfo_Original);
        }
        if (auto pFunc = (SHChangeNotify_t)GetProcAddress(hShell32, "SHChangeNotify")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)SHChangeNotify_Hook, (void**)&SHChangeNotify_Original);
        }
    }

    g_active.store(true);

    // One apply at load (image lists only; the desktop is refreshed by the worker,
    // and only in the shell process)
    ApplyCustomOverlays(L"load");

    g_inModInit = false;
    return TRUE;
}

static void AfterInit() {
    g_hooksLive.store(true);
    StartWorker();
}

static void BeforeUninit() {
    LOG_LIFECYCLE(L"Badges: Wh_ModBeforeUninit");
    g_active.store(false);
    StopWorker();
    g_hooksLive.store(false);
}

static void Uninit() {
    g_active.store(false);
    StopWorker();          // normally already stopped in Wh_ModBeforeUninit
    g_hooksLive.store(false);

    RestoreOriginalOverlays();

    AcquireSRWLockExclusive(&g_cacheLock);
    ClearOverlayCacheLocked();
    FreeSourceImages();
    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
    ReleaseSRWLockExclusive(&g_cacheLock);

    LOG_LIFECYCLE(L"Badges: Wh_ModUninit done, originals restored (applies this load: %ld)",
                  g_applyCount.load());
}

}  // namespace badges
// ===== BADGES END ============================================================

// ===== COLOR WATCH ===========================================================
// The accent color, the wallpaper and the theme are read when an icon is drawn,
// but nothing draws the icons again when Windows changes them (a new wallpaper
// can change the accent color too). A thread waits on the three registry keys
// and posts DesktopIconEnhancer.ColorsChanged to the desktop ListView, 300 ms
// after the last change.
// ---------------------------------------------------------------------------
namespace colorwatch {

static HANDLE g_thread = NULL;
static HANDLE g_stop = NULL;

static DWORD WINAPI WatchProc(LPVOID) {
    static const wchar_t* const kKeys[3] = {
        L"Software\\Microsoft\\Windows\\DWM",
        L"Control Panel\\Desktop",
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize" };
    HKEY keys[4] = {};                       // keys[k] belongs to events[k]
    HANDLE events[4] = { g_stop, NULL, NULL, NULL };
    int n = 1;
    for (int i = 0; i < 3; i++) {
        HKEY hk = NULL;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, kKeys[i], 0, KEY_NOTIFY, &hk) != ERROR_SUCCESS) continue;
        HANDLE ev = CreateEventW(NULL, FALSE, FALSE, NULL);
        if (!ev || RegNotifyChangeKeyValue(hk, FALSE, REG_NOTIFY_CHANGE_LAST_SET, ev, TRUE) != ERROR_SUCCESS) {
            if (ev) CloseHandle(ev);
            RegCloseKey(hk);
            continue;
        }
        keys[n] = hk;
        events[n] = ev;
        n++;
    }
    static const UINT kMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.ColorsChanged");
    FileLog(L"[DesktopEnhancer] Color watch: %d registry keys", n - 1);
    bool pending = false;
    for (;;) {
        DWORD w = WaitForMultipleObjects((DWORD)n, events, FALSE, pending ? 300 : INFINITE);
        if (w == WAIT_OBJECT_0) break;
        if (w == WAIT_TIMEOUT) {
            pending = false;
            HWND lv = g_hwndListView;
            if (lv && IsWindow(lv)) PostMessageW(lv, kMsg, 0, 0);
            else FileLog(L"[DesktopEnhancer] Color watch: no desktop ListView");
            continue;
        }
        if (w > WAIT_OBJECT_0 && w < WAIT_OBJECT_0 + (DWORD)n) {
            int k = (int)(w - WAIT_OBJECT_0);
            RegNotifyChangeKeyValue(keys[k], FALSE, REG_NOTIFY_CHANGE_LAST_SET, events[k], TRUE);
            pending = true;                  // wait for the burst of changes to end
            continue;
        }
        FileLog(L"[DesktopEnhancer] Color watch: wait %lu (error %lu), stopped", w, GetLastError());
        break;                               // WAIT_FAILED
    }
    for (int k = 1; k < n; k++) {
        CloseHandle(events[k]);
        RegCloseKey(keys[k]);
    }
    return 0;
}

static void Start() {
    if (g_thread) return;
    g_stop = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_stop) return;
    g_thread = CreateThread(NULL, 0, WatchProc, NULL, 0, NULL);
    if (!g_thread) { CloseHandle(g_stop); g_stop = NULL; }
}

static void Stop() {
    if (!g_thread) return;
    SetEvent(g_stop);
    WaitForSingleObject(g_thread, INFINITE);   // it only waits and posts
    CloseHandle(g_thread);
    CloseHandle(g_stop);
    g_thread = NULL;
    g_stop = NULL;
}

}  // namespace colorwatch
// ===== COLOR WATCH END =======================================================

// ===== GAMEPAD BEGIN =========================================================
// The gamepad on the desktop (XInput): D-pad / left stick navigation, Start opens, right stick tilts,
// LT / RT spin, Select + LB / RB zoom, Guide + B (Win + D). A worker thread of
// this mod reads the controller, so the desktop controls work without the
// gamepad code; the drawing parts go to the ListView as the registered messages
// DesktopIconEnhancer.Tilt / .Press / .Spin (handled in the ListView subclass).
// ---------------------------------------------------------------------------
namespace pad {

static void PadLog(const wchar_t* fmt, ...) {
    wchar_t msg[1000];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(msg, _countof(msg), _TRUNCATE, fmt, ap);
    va_end(ap);
    FileLog(L"[Gamepad] %s", msg);
}

static constexpr ULONGLONG kToastDurationMs = 900;
static constexpr DWORD kTimerIntervalMs = 10;
// Without a controller the slots are read once a second, not at every poll.
static constexpr ULONGLONG kRescanMs = 1000;

// XInput button flags
static constexpr WORD kPadDpadUp = 0x0001;
static constexpr WORD kPadDpadDown = 0x0002;
static constexpr WORD kPadDpadLeft = 0x0004;
static constexpr WORD kPadDpadRight = 0x0008;
static constexpr WORD kPadStart = 0x0010;
static constexpr WORD kPadBack = 0x0020;          // Select (View) button
static constexpr WORD kPadLeftThumb = 0x0040;
static constexpr WORD kPadRightThumb = 0x0080;
static constexpr WORD kPadLeftShoulder = 0x0100;
static constexpr WORD kPadRightShoulder = 0x0200;
static constexpr WORD kPadGuide = 0x0400;
static constexpr WORD kPadA = 0x1000;
static constexpr WORD kPadB = 0x2000;
static constexpr WORD kPadX = 0x4000;
static constexpr WORD kPadY = 0x8000;

struct XInputGamepad {
    WORD buttons;
    BYTE leftTrigger;
    BYTE rightTrigger;
    SHORT thumbLX;
    SHORT thumbLY;
    SHORT thumbRX;
    SHORT thumbRY;
    DWORD reserved;  // XInputGetStateEx (ordinal 100) writes past XINPUT_GAMEPAD
};
struct XInputState {
    DWORD packetNumber;
    XInputGamepad gamepad;
};
typedef DWORD (WINAPI *XInputGetStateFn)(DWORD dwUserIndex, XInputState* pState);

static HMODULE g_hXInput = NULL;
static XInputGetStateFn g_xinputRead = NULL;
static bool g_usingGetStateEx = false;
static WCHAR g_xinputDllName[32] = L"";

struct PadSettings {
    bool enabled = true;
    int controller = -1;          // -1 = automatic (the first connected), else 0..3
    DWORD pollIntervalMs = 40;
    DWORD repeatMs = 150;
    bool stickTilt = true;
    bool toast = true;
    bool easterEgg = false;
};
static PadSettings g_pad;

static void LoadSettings() {
    g_pad.enabled = Wh_GetIntSetting(L"gamepad.enabled") != 0;
    g_pad.easterEgg = Wh_GetIntSetting(L"gamepad.easter_egg") != 0;
    int idx = -1;
    PCWSTR c = Wh_GetStringSetting(L"gamepad.controller");
    if (c && wcsncmp(c, L"slot", 4) == 0 && c[4] >= L'1' && c[4] <= L'4' && c[5] == L'\0') idx = c[4] - L'1';
    if (c) Wh_FreeStringSetting(c);
    g_pad.controller = idx;
    g_pad.pollIntervalMs = (DWORD)std::clamp(Wh_GetIntSetting(L"gamepad.poll_interval_ms"), 10, 500);
    g_pad.repeatMs = (DWORD)std::clamp(Wh_GetIntSetting(L"gamepad.repeat_ms"), 40, 2000);
    g_pad.stickTilt = Wh_GetIntSetting(L"gamepad.stick_tilt") != 0;
    g_pad.toast = Wh_GetIntSetting(L"gamepad.toast") != 0;
    PadLog(L"Settings: enabled=%d controller=%d (-1 = automatic) poll=%u repeat=%u tilt=%d toast=%d",
           (int)g_pad.enabled, g_pad.controller, g_pad.pollIntervalMs, g_pad.repeatMs,
           (int)g_pad.stickTilt, (int)g_pad.toast);
}

static HANDLE g_hWorker = NULL;
static HANDLE g_stopEvent = NULL;
static ULONGLONG g_lastPollTick = 0;
static bool g_padWasConnected = false;
static int g_activeIndex = 0;                 // the slot read now
static ULONGLONG g_lastScanTick = 0;
static WORD g_prevButtons = 0;

// The sticks: the left one is a second D-pad, the right one tilts the
// selected icon.
static SHORT g_stickX = 0, g_stickY = 0;          // left
static SHORT g_rStickX = 0, g_rStickY = 0;        // right
static bool g_stickDpadOn = false;                // left stick past its threshold
static WORD g_stickDpadBit = 0;                   // the D-pad bit it gives
static int g_tiltSentX = 0, g_tiltSentY = 0;      // last tilt posted (-1000..1000)
static ULONGLONG g_tiltSentTick = 0;
// Triggers (LT / RT): the last sample and whether a pull was already used.
static BYTE g_leftTrigger = 0, g_rightTrigger = 0;
static bool g_ltArmed = true, g_rtArmed = true;

// Toast state
static HWND g_toastHwnd = NULL;
static WCHAR g_toastText[256] = L"";

static void PollSequence(WORD b, ULONGLONG now, HWND hwndLV);

static const WCHAR* const kToastWindowClass = L"DesktopIconEnhancerGamepadToast";
static HINSTANCE g_toastClassModule = NULL;

static LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            HBRUSH bg = CreateSolidBrush(RGB(255, 255, 225));
            FillRect(hdc, &rc, bg);
            DeleteObject(bg);
            FrameRect(hdc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
            SetBkMode(hdc, TRANSPARENT);
            HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
            HFONT oldFont = (HFONT)SelectObject(hdc, font);
            RECT textRc = rc;
            InflateRect(&textRc, -6, 0);
            DrawTextW(hdc, g_toastText, -1, &textRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(hdc, oldFont);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (wParam == 1) {
                KillTimer(hwnd, 1);
                ShowWindow(hwnd, SW_HIDE);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// The window class belongs to the mod DLL. Windows does not unregister the
// classes of a DLL when the DLL unloads, so UninitToastWindow unregisters it;
// a class left by an earlier load would point into a freed image, so a failed
// registration means no toast.
extern "C" IMAGE_DOS_HEADER __ImageBase;

static bool InitToastWindow() {
    HINSTANCE module = (HINSTANCE)&__ImageBase;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ToastWndProc;
    wc.hInstance = module;
    wc.lpszClassName = kToastWindowClass;
    if (!RegisterClassExW(&wc)) {
        PadLog(L"Toast: RegisterClassExW failed (error %lu), no toast", GetLastError());
        return false;
    }
    g_toastClassModule = module;

    g_toastHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kToastWindowClass, L"", WS_POPUP, 0, 0, 10, 10, NULL, NULL, module, NULL);
    if (!g_toastHwnd) {
        UnregisterClassW(kToastWindowClass, module);
        g_toastClassModule = NULL;
        return false;
    }
    return true;
}

static void UninitToastWindow() {
    if (g_toastHwnd) {
        KillTimer(g_toastHwnd, 1);
        DestroyWindow(g_toastHwnd);
        g_toastHwnd = NULL;
    }
    if (g_toastClassModule) {
        UnregisterClassW(kToastWindowClass, g_toastClassModule);
        g_toastClassModule = NULL;
    }
}

static void ToastShow(const WCHAR* text) {
    if (!g_pad.toast) return;
    if (!text || !*text) return;
    if (!g_toastHwnd && !InitToastWindow()) return;

    wcsncpy(g_toastText, text, ARRAYSIZE(g_toastText) - 1);
    g_toastText[ARRAYSIZE(g_toastText) - 1] = L'\0';

    HDC hdc = GetDC(NULL);
    HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HFONT oldFont = (HFONT)SelectObject(hdc, font);
    RECT rc = {0, 0, 0, 0};
    DrawTextW(hdc, g_toastText, -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(hdc, oldFont);
    ReleaseDC(NULL, hdc);

    int w = (rc.right - rc.left) + 14;
    int h = (rc.bottom - rc.top) + 10;

    POINT pt = {};
    GetCursorPos(&pt);
    int x = pt.x + 16;
    int y = pt.y + 16;
    RECT work = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    if (x + w > work.right) x = work.right - w;
    if (y + h > work.bottom) y = work.bottom - h;
    if (x < work.left) x = work.left;
    if (y < work.top) y = work.top;

    SetWindowPos(g_toastHwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_toastHwnd, NULL, TRUE);
    UpdateWindow(g_toastHwnd);
    KillTimer(g_toastHwnd, 1);
    SetTimer(g_toastHwnd, 1, (UINT)kToastDurationMs, NULL);
}

static void ToastFmt(const WCHAR* fmt, ...) {
    WCHAR buffer[256] = L"";
    va_list args;
    va_start(args, fmt);
    _vsnwprintf(buffer, ARRAYSIZE(buffer) - 1, fmt, args);
    va_end(args);
    buffer[ARRAYSIZE(buffer) - 1] = L'\0';
    ToastShow(buffer);
}

// Win + D makes the shell show the desktop. The desktop icons and the sticks
// mouse need the desktop in front, so Guide + B sends this combination. On the
// desktop the same combination shows the windows again. The keys are released
// in the reverse order.
static void SendShowDesktop() {
    INPUT inputs[4] = {};
    const WORD keys[2] = {VK_LWIN, (WORD)L'D'};

    // The Windows key is an extended key (E0 scan code).
    for (int i = 0; i < 2; ++i) {
        UINT sc = MapVirtualKeyW(keys[i], MAPVK_VK_TO_VSC_EX);
        inputs[i].type = INPUT_KEYBOARD;
        inputs[i].ki.wVk = keys[i];
        inputs[i].ki.wScan = (WORD)(sc & 0xFF);
        inputs[i].ki.dwFlags = (sc & 0xFF00) == 0xE000 ? KEYEVENTF_EXTENDEDKEY : 0;
    }
    for (int i = 0; i < 2; ++i) {
        inputs[3 - i] = inputs[i];
        inputs[3 - i].ki.dwFlags |= KEYEVENTF_KEYUP;
    }

    SendInput(4, inputs, sizeof(INPUT));
}

// ---------------------------------------------------------------------------
// Desktop: D-pad / Left Stick Icon Navigation, Right Stick Tilt, Guide + B (Win + D)
//
// The block below mirrors the DesktopControls test model. The mod reads
// and changes the desktop SysListView32 through LVM_* messages, so it does not
// depend on the keyboard focus. A wallpaper tool that recreates WorkerW is
// supported: the window handles are found again when they are not valid any
// more. There is no mode: the sticks, the D-pad, Start and Select + LB/RB
// work at the same time while the desktop or one of its icons has the focus.
// The mod does not touch the cursor shape and does not subclass a window.
// ---------------------------------------------------------------------------
struct DesktopWindows {
    HWND topLevel = NULL;    // Progman or WorkerW: the window that hosts the icons
    HWND shellView = NULL;   // SHELLDLL_DefView
    HWND listView = NULL;    // SysListView32 (FolderView)
};

struct DesktopItem {
    int index;
    RECT bounds;             // icon rectangle in ListView client pixels
    int col;                 // grid column, see AssignDesktopGrid
    int row;                 // grid row, see AssignDesktopGrid
};

enum class NavDirection { None, Up, Down, Left, Right };

static DesktopWindows g_desktop = {};
static bool g_desktopNavActive = false;   // the desktop or an icon has the focus

static bool g_desktopNavArmed = false;
static NavDirection g_desktopLastDirection = NavDirection::None;
static ULONGLONG g_desktopLastNavTick = 0;
static bool g_desktopToggleWasActive = false;
static bool g_desktopStartWasActive = false;
static bool g_desktopZoomWasActive = false;

// Start opens the icon under the mouse cursor when the cursor was the last
// pointer that the user moved (the mouse): the user points the cursor at
// an icon and presses Start. A D-pad press makes the selected icon the target
// until the cursor moves again, so the D-pad walk then Start opens the icon
// that the user selected.
static bool g_desktopCursorIsPointer = true;
static POINT g_desktopCursorPos = {};


// The desktop view is a child of Progman, or of a WorkerW when a wallpaper
// tool is active. The ListView is a child of SHELLDLL_DefView.
static bool IsDesktopShellViewWindow(HWND hWnd) {
    if (!hWnd) return false;
    WCHAR className[64] = {};
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
        _wcsicmp(className, L"SHELLDLL_DefView") != 0) {
        return false;
    }
    HWND top = GetAncestor(hWnd, GA_PARENT);
    if (!top) return false;
    if (!GetClassNameW(top, className, ARRAYSIZE(className))) return false;
    return _wcsicmp(className, L"Progman") == 0 ||
           _wcsicmp(className, L"WorkerW") == 0 ||
           top == GetShellWindow();
}

static bool IsDesktopFolderViewWindow(HWND hWnd) {
    if (!hWnd) return false;
    WCHAR className[64] = {};
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
        _wcsicmp(className, L"SysListView32") != 0) {
        return false;
    }
    return IsDesktopShellViewWindow(GetAncestor(hWnd, GA_PARENT));
}

struct DesktopSearch {
    HWND topLevel = NULL;
    HWND shellView = NULL;
    HWND listView = NULL;
};

static bool IsWindowOfThisProcess(HWND hWnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    return pid == GetCurrentProcessId();
}

static BOOL CALLBACK EnumDesktopTopLevelProc(HWND hWnd, LPARAM lParam) {
    if (!IsWindowOfThisProcess(hWnd)) return TRUE;
    HWND shellView = FindWindowExW(hWnd, NULL, L"SHELLDLL_DefView", NULL);
    if (!shellView || !IsDesktopShellViewWindow(shellView)) return TRUE;

    HWND listView = FindWindowExW(shellView, NULL, L"SysListView32", L"FolderView");
    if (!listView) listView = FindWindowExW(shellView, NULL, L"SysListView32", NULL);
    if (!listView || !IsDesktopFolderViewWindow(listView)) return TRUE;

    DesktopSearch* search = (DesktopSearch*)lParam;
    search->topLevel = hWnd;
    search->shellView = shellView;
    search->listView = listView;
    return FALSE;   // Stop the enumeration: there is one desktop ListView.
}

// Finds the desktop windows. The function keeps the handles while they are
// valid, so a wallpaper tool that recreates WorkerW is handled without a mod
// reload.
static bool EnsureDesktopWindows() {
    if (g_desktop.listView && IsWindow(g_desktop.listView) &&
        g_desktop.shellView && IsWindow(g_desktop.shellView) &&
        g_desktop.topLevel && IsWindow(g_desktop.topLevel)) {
        return true;
    }
    DesktopSearch search = {};
    EnumWindows(EnumDesktopTopLevelProc, (LPARAM)&search);
    if (!search.listView) {
        g_desktop = {};
        return false;
    }
    g_desktop.topLevel = search.topLevel;
    g_desktop.shellView = search.shellView;
    g_desktop.listView = search.listView;
    PadLog(L"Desktop windows: top=%p (pid=%u) shellView=%p listView=%p",
           g_desktop.topLevel, GetCurrentProcessId(),
           g_desktop.shellView, g_desktop.listView);
    return true;
}

// The desktop icons and the sticks run only while the desktop is in front.
// After Win+D the foreground window can be the desktop window itself or no
// window.
static bool IsDesktopForeground() {
    HWND fg = GetForegroundWindow();
    if (!fg) return true;
    if (fg == g_desktop.topLevel || fg == g_desktop.shellView ||
        fg == g_desktop.listView || fg == GetShellWindow()) {
        return true;
    }
    WCHAR className[64] = {};
    if (GetClassNameW(fg, className, ARRAYSIZE(className)) &&
        (_wcsicmp(className, L"Progman") == 0 || _wcsicmp(className, L"WorkerW") == 0)) {
        return true;
    }
    return false;
}

// The sticks and the D-pad work only while the desktop or one of its icons
// has the focus. The desktop has the focus when it is the foreground
// window. An icon has the focus when the desktop ListView owns the keyboard
// focus (GetGUIThreadInfo of the explorer user interface thread).
static bool IsDesktopOrIconFocused() {
    if (IsDesktopForeground()) return true;
    if (!EnsureDesktopWindows()) return false;
    GUITHREADINFO info = {};
    info.cbSize = sizeof(info);
    DWORD tid = GetWindowThreadProcessId(g_desktop.listView, NULL);
    if (tid == 0 || !GetGUIThreadInfo(tid, &info) || !info.hwndFocus) return false;
    return info.hwndFocus == g_desktop.listView || IsChild(g_desktop.listView, info.hwndFocus);
}

// SendMessageTimeoutW keeps the worker thread free when the explorer user
// interface thread is busy. A failed send returns false.
static bool SendListViewMessage(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, LRESULT* out) {
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(hWnd, msg, wParam, lParam, SMTO_ABORTIFHUNG, 200, &result)) {
        if (out) *out = 0;
        return false;
    }
    if (out) *out = (LRESULT)result;
    return true;
}

static long long ItemCenterX(const RECT& rc) {
    return ((long long)rc.left + rc.right) / 2;
}

static long long ItemCenterY(const RECT& rc) {
    return ((long long)rc.top + rc.bottom) / 2;
}

static long long AbsValue(long long value) {
    return value < 0 ? -value : value;
}

// The desktop puts its icons on a grid of columns and rows. The rectangles
// are not always equal: an icon can be off the grid when the user moves it
// with "Align icons to grid" off, and the item bounds grow with a long label.
// This function finds the cell of each item from the sorted centers, with
// half of the median item size as the tolerance. The navigation uses the
// cells (see StepDesktopItem), so the selection moves in a straight line and
// does not jump to the other side.
static void AssignDesktopGrid(std::vector<DesktopItem>* items) {
    const size_t count = items->size();
    if (count == 0) return;

    std::vector<int> widths;
    std::vector<int> heights;
    widths.reserve(count);
    heights.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        widths.push_back((int)((*items)[i].bounds.right - (*items)[i].bounds.left));
        heights.push_back((int)((*items)[i].bounds.bottom - (*items)[i].bounds.top));
    }
    std::sort(widths.begin(), widths.end());
    std::sort(heights.begin(), heights.end());
    long long toleranceX = widths[count / 2] / 2;
    long long toleranceY = heights[count / 2] / 2;
    if (toleranceX < 1) toleranceX = 1;
    if (toleranceY < 1) toleranceY = 1;

    std::vector<size_t> order(count);
    for (size_t i = 0; i < count; ++i) order[i] = i;

    std::sort(order.begin(), order.end(), [items](size_t a, size_t b) {
        return ItemCenterX((*items)[a].bounds) < ItemCenterX((*items)[b].bounds);
    });
    int cell = -1;
    long long reference = 0;
    for (size_t k = 0; k < count; ++k) {
        long long value = ItemCenterX((*items)[order[k]].bounds);
        if (cell < 0 || value - reference > toleranceX) {
            ++cell;
            reference = value;
        }
        (*items)[order[k]].col = cell;
    }

    std::sort(order.begin(), order.end(), [items](size_t a, size_t b) {
        return ItemCenterY((*items)[a].bounds) < ItemCenterY((*items)[b].bounds);
    });
    cell = -1;
    reference = 0;
    for (size_t k = 0; k < count; ++k) {
        long long value = ItemCenterY((*items)[order[k]].bounds);
        if (cell < 0 || value - reference > toleranceY) {
            ++cell;
            reference = value;
        }
        (*items)[order[k]].row = cell;
    }
}

static int ReadDesktopItems(HWND hwndLV, std::vector<DesktopItem>* out) {
    out->clear();
    LRESULT count = 0;
    if (!SendListViewMessage(hwndLV, LVM_GETITEMCOUNT, 0, 0, &count) || count <= 0) return 0;
    out->reserve((size_t)count);
    for (int i = 0; i < (int)count; ++i) {
        RECT rc = {};
        rc.left = LVIR_ICON;
        LRESULT ok = 0;
        if (!SendListViewMessage(hwndLV, LVM_GETITEMRECT, (WPARAM)i, (LPARAM)&rc, &ok) || !ok ||
            rc.right <= rc.left || rc.bottom <= rc.top) {
            // The icon rectangle has the same size for each item, so it gives
            // the exact grid. The item bounds are the second choice: a long
            // label makes an item wider and taller.
            rc = {};
            rc.left = LVIR_BOUNDS;
            ok = 0;
            if (!SendListViewMessage(hwndLV, LVM_GETITEMRECT, (WPARAM)i, (LPARAM)&rc, &ok) || !ok) continue;
            if (rc.right <= rc.left || rc.bottom <= rc.top) continue;
        }
        DesktopItem item = {};
        item.index = i;
        item.bounds = rc;
        out->push_back(item);
    }
    AssignDesktopGrid(out);
    return (int)out->size();
}

// The desktop icons must not be pushed off the screen. The size of the next
// zoom step belongs to the desktop and to the Desktop Icon Enhancer, so the mod
// does not calculate it: it applies the step, it measures the result, and it
// applies the opposite step when an icon rectangle is outside the client
// rectangle of the ListView (the visible desktop).
static bool DesktopLayoutFits(HWND hwndLV) {
    RECT client = {};
    if (!GetClientRect(hwndLV, &client)) return true;
    std::vector<DesktopItem> items;
    if (ReadDesktopItems(hwndLV, &items) == 0) return true;
    for (size_t i = 0; i < items.size(); ++i) {
        const RECT& rc = items[i].bounds;
        if (rc.right > client.right || rc.bottom > client.bottom ||
            rc.left < client.left || rc.top < client.top) {
            return false;
        }
    }
    return true;
}

static int GetDesktopFocusedItem(HWND hwndLV) {
    LRESULT index = -1;
    if (SendListViewMessage(hwndLV, LVM_GETNEXTITEM, (WPARAM)-1,
                            LVNI_FOCUSED | LVNI_SELECTED, &index) && index >= 0) {
        return (int)index;
    }
    if (SendListViewMessage(hwndLV, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED, &index) &&
        index >= 0) {
        return (int)index;
    }
    return -1;
}

// Returns the item whose icon rectangle contains the mouse cursor, or -1 when
// the cursor is over the empty desktop. The mouse moves the cursor, so the
// cursor is the pointer of the user (see g_desktopCursorIsPointer).
static int DesktopItemAtCursor(HWND hwndLV, const std::vector<DesktopItem>& items) {
    POINT cursor = {};
    if (!GetCursorPos(&cursor)) return -1;
    if (!ScreenToClient(hwndLV, &cursor)) return -1;
    for (size_t i = 0; i < items.size(); ++i) {
        const RECT& rc = items[i].bounds;
        if (cursor.x >= rc.left && cursor.x < rc.right &&
            cursor.y >= rc.top && cursor.y < rc.bottom) {
            return items[i].index;
        }
    }
    return -1;
}

// The desktop infotip (the name and the target of a shortcut) is a tooltip
// window (tooltips_class32) of the shell that the ListView shows while an item
// is under the mouse or has the keyboard focus. The ListView keeps the hover
// state until it receives a mouse movement, so the mod clears the hover state
// and hides the tooltip window after each change of the selection. The infotip
// then never covers the icon names while the D-pad moves the selection, and it
// does not appear in one step and stay away in the next one.
static void ClearDesktopHover(HWND hwndLV) {
    SendListViewMessage(hwndLV, WM_MOUSEMOVE, 0, MAKELPARAM(-1, -1), NULL);
}

static bool IsDesktopTooltipWindow(HWND hWnd) {
    WCHAR className[64] = {};
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
        _wcsicmp(className, L"tooltips_class32") != 0) {
        return false;
    }
    HWND shell = GetShellWindow();
    HWND owner = GetWindow(hWnd, GW_OWNER);
    for (int depth = 0; owner && depth < 8; ++depth) {
        if (owner == g_desktop.listView || owner == g_desktop.shellView ||
            owner == g_desktop.topLevel || owner == shell) {
            return true;
        }
        owner = GetWindow(owner, GW_OWNER);
    }
    return false;
}

static BOOL CALLBACK EnumDesktopTooltipProc(HWND hWnd, LPARAM lParam) {
    if (!IsWindowOfThisProcess(hWnd)) return TRUE;
    if (!IsWindowVisible(hWnd) || !IsDesktopTooltipWindow(hWnd)) return TRUE;
    ShowWindowAsync(hWnd, SW_HIDE);
    int* hidden = (int*)lParam;
    if (hidden) ++(*hidden);
    return TRUE;
}

static void ClearDesktopTooltip(HWND hwndLV, const WCHAR* reason) {
    ClearDesktopHover(hwndLV);
    int hidden = 0;
    EnumWindows(EnumDesktopTooltipProc, (LPARAM)&hidden);
    if (hidden > 0) {
        PadLog(L"Desktop icons: infotip hidden (%d window(s), %s)", hidden, reason);
    }
}

static void SetDesktopSelection(HWND hwndLV, int index) {
    LVITEMW item = {};
    item.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
    item.state = 0;
    SendListViewMessage(hwndLV, LVM_SETITEMSTATE, (WPARAM)-1, (LPARAM)&item, NULL);
    item.state = LVIS_SELECTED | LVIS_FOCUSED;
    SendListViewMessage(hwndLV, LVM_SETITEMSTATE, (WPARAM)index, (LPARAM)&item, NULL);
    // The new focus can show the infotip of the item: clear the hover state
    // again and hide a tooltip window that is visible now.
    ClearDesktopTooltip(hwndLV, L"selection");
}

// Opens the selected item: the ListView notification of an activation
// (LVN_ITEMACTIVATE, the one of Enter and of a double click) goes to the shell
// view, which opens the selection. No mouse message and no key: the press
// animation is not drawn on the icon under the mouse cursor, and the keyboard
// focus cues stay hidden. The mod runs in the explorer process, so the
// notification structure is valid in the shell view.
static bool OpenDesktopItem(HWND hwndLV, int index) {
    RECT rc = {};
    rc.left = LVIR_ICON;
    LRESULT ok = 0;
    if (!SendListViewMessage(hwndLV, LVM_GETITEMRECT, (WPARAM)index, (LPARAM)&rc, &ok) || !ok) {
        return false;
    }
    if (rc.right <= rc.left || rc.bottom <= rc.top) return false;
    HWND shellView = GetParent(hwndLV);
    if (!shellView) return false;
    NMITEMACTIVATE nm = {};
    nm.hdr.hwndFrom = hwndLV;
    nm.hdr.idFrom = (UINT_PTR)GetDlgCtrlID(hwndLV);
    nm.hdr.code = LVN_ITEMACTIVATE;
    nm.iItem = index;
    nm.ptAction.x = (rc.left + rc.right) / 2;
    nm.ptAction.y = (rc.top + rc.bottom) / 2;
    DWORD_PTR result = 0;
    return SendMessageTimeoutW(shellView, WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm,
                               SMTO_ABORTIFHUNG, 2000, &result) != 0;
}

static NavDirection DpadDirection(WORD buttons) {
    if (buttons & kPadDpadUp) return NavDirection::Up;
    if (buttons & kPadDpadDown) return NavDirection::Down;
    if (buttons & kPadDpadLeft) return NavDirection::Left;
    if (buttons & kPadDpadRight) return NavDirection::Right;
    return NavDirection::None;
}

static const WCHAR* DirectionName(NavDirection dir) {
    switch (dir) {
        case NavDirection::Up: return L"up";
        case NavDirection::Down: return L"down";
        case NavDirection::Left: return L"left";
        case NavDirection::Right: return L"right";
        default: return L"none";
    }
}

static int NearestDesktopItem(const std::vector<DesktopItem>& items, POINT pt) {
    int best = -1;
    long long bestDistance = 0;
    for (size_t i = 0; i < items.size(); ++i) {
        long long dx = ItemCenterX(items[i].bounds) - pt.x;
        long long dy = ItemCenterY(items[i].bounds) - pt.y;
        long long distance = dx * dx + dy * dy;
        if (best < 0 || distance < bestDistance) {
            best = (int)i;
            bestDistance = distance;
        }
    }
    return best;
}

// One step of the selection. The step uses the grid cells: a horizontal
// direction moves to the nearest column on that side and keeps the row when
// it can, a vertical direction moves to the nearest row on that side and
// keeps the column when it can. The distance in pixels is the last tie-break.
// The selection never wraps at the borders.
static int StepDesktopItem(const std::vector<DesktopItem>& items, int currentPos, NavDirection dir) {
    if (currentPos < 0 || currentPos >= (int)items.size()) return -1;
    const DesktopItem& cur = items[currentPos];
    long long curCx = ItemCenterX(cur.bounds);
    long long curCy = ItemCenterY(cur.bounds);
    int best = -1;
    long long bestPrimary = 0;
    long long bestSecondary = 0;
    long long bestOffset = 0;
    for (size_t i = 0; i < items.size(); ++i) {
        if ((int)i == currentPos) continue;
        const DesktopItem& item = items[i];
        long long primary = 0;
        long long secondary = 0;
        long long offset = 0;
        switch (dir) {
            case NavDirection::Right:
                primary = item.col - cur.col;
                secondary = AbsValue(item.row - cur.row);
                offset = AbsValue(ItemCenterX(item.bounds) - curCx);
                break;
            case NavDirection::Left:
                primary = cur.col - item.col;
                secondary = AbsValue(item.row - cur.row);
                offset = AbsValue(ItemCenterX(item.bounds) - curCx);
                break;
            case NavDirection::Down:
                primary = item.row - cur.row;
                secondary = AbsValue(item.col - cur.col);
                offset = AbsValue(ItemCenterY(item.bounds) - curCy);
                break;
            case NavDirection::Up:
                primary = cur.row - item.row;
                secondary = AbsValue(item.col - cur.col);
                offset = AbsValue(ItemCenterY(item.bounds) - curCy);
                break;
            default: return -1;
        }
        if (primary <= 0) continue;   // The selection never wraps at the borders.
        bool better = best < 0 || primary < bestPrimary ||
                      (primary == bestPrimary && (secondary < bestSecondary ||
                       (secondary == bestSecondary && offset < bestOffset)));
        if (better) {
            best = (int)i;
            bestPrimary = primary;
            bestSecondary = secondary;
            bestOffset = offset;
        }
    }
    return best;
}

// The desktop icons have one state: ON while the desktop or one of its icons
// has the focus. There is no mode to start or to stop (see PollDesktopControls).
static void LeaveDesktopIcons(const WCHAR* reason) {
    if (!g_desktopNavActive) return;
    g_desktopNavActive = false;
    g_desktopNavArmed = false;
    g_desktopLastDirection = NavDirection::None;
    g_desktopLastNavTick = 0;
    PadLog(L"Desktop icons: OFF (%s)", reason);
}

static void EnterDesktopIcons() {
    if (g_desktopNavActive) return;
    HWND hwndLV = g_desktop.listView;
    std::vector<DesktopItem> items;
    ReadDesktopItems(hwndLV, &items);
    int columns = 0;
    int rows = 0;
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].col + 1 > columns) columns = items[i].col + 1;
        if (items[i].row + 1 > rows) rows = items[i].row + 1;
    }

    POINT cursor = {};
    if (!GetCursorPos(&cursor)) cursor = {};
    g_desktopNavArmed = false;
    g_desktopLastDirection = NavDirection::None;
    g_desktopLastNavTick = 0;
    g_desktopNavActive = true;
    // A new session: the cursor is the pointer of the user until a D-pad press.
    g_desktopCursorIsPointer = true;
    g_desktopCursorPos = {};

    // No infotip stays on the screen when the navigation starts.
    ClearDesktopTooltip(hwndLV, L"start");
    PadLog(L"Desktop icons: ON (icons=%d grid=%dx%d cursor=%ld,%ld top=%p shellView=%p listView=%p)",
           (int)items.size(), columns, rows, cursor.x, cursor.y,
           g_desktop.topLevel, g_desktop.shellView, g_desktop.listView);
}

// Guide + B sends Win + D. With another window in front the desktop comes to the
// front, and the sticks and the D-pad control the desktop at once. When the
// desktop is the foreground window, Win + D shows the windows again.
static void ToggleShowDesktop() {
    EnsureDesktopWindows();   // The handles give IsDesktopForeground its names.
    bool desktopInFront = IsDesktopForeground();
    SendShowDesktop();
    if (desktopInFront) {
        ToastShow(L"Desktop: show the windows");
        PadLog(L"Guide + B: Win + D (the desktop is in front: show the windows)");
    } else {
        ToastShow(L"Desktop: icons");
        PadLog(L"Guide + B: Win + D (show the desktop)");
    }
}

static void NavigateDesktop(HWND hwndLV, NavDirection dir) {
    std::vector<DesktopItem> items;
    if (ReadDesktopItems(hwndLV, &items) == 0) return;

    // The D-pad owns the target of Start now; the cursor takes it back when the
    // user moves the cursor again (see PollDesktopControls).
    g_desktopCursorIsPointer = false;

    int focused = GetDesktopFocusedItem(hwndLV);
    int focusedPos = -1;
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].index == focused) {
            focusedPos = (int)i;
            break;
        }
    }

    if (!g_desktopNavArmed) {
        // The first D-pad press only selects the icon nearest to the cursor.
        g_desktopNavArmed = true;
        {
            // The icon rectangles and the grid cells show the layout of the
            // desktop. Use these lines when the selection moves in a
            // direction that the user does not expect.
            for (size_t i = 0; i < items.size(); ++i) {
                PadLog(L"Desktop icons: item index=%d rect=%ld,%ld,%ld,%ld col=%d row=%d",
                       items[i].index, items[i].bounds.left, items[i].bounds.top,
                       items[i].bounds.right, items[i].bounds.bottom,
                       items[i].col, items[i].row);
            }
        }
        if (focusedPos >= 0) return;   // Keep the current selection.
        POINT client = {};
        if (!GetCursorPos(&client)) return;
        ScreenToClient(hwndLV, &client);
        int nearest = NearestDesktopItem(items, client);
        if (nearest >= 0) {
            SetDesktopSelection(hwndLV, items[nearest].index);
            PadLog(L"Desktop icons: nearest icon selected (index=%d col=%d row=%d)",
                   items[nearest].index, items[nearest].col, items[nearest].row);
        }
        return;
    }

    if (focusedPos < 0) return;        // No selection: nothing to move from.
    int next = StepDesktopItem(items, focusedPos, dir);
    if (next < 0) return;              // Border: the selection does not wrap.
    SetDesktopSelection(hwndLV, items[next].index);
    PadLog(L"Desktop icons: selection %d -> %d (%s, col %d -> %d, row %d -> %d)",
           focused, items[next].index, DirectionName(dir),
           items[focusedPos].col, items[next].col,
           items[focusedPos].row, items[next].row);
}

// The left stick as a second D-pad: the direction of its larger axis past 50 %
// of the deflection, released below 35 % (no flicker at the threshold).
static WORD StickDpadBit(SHORT rawX, SHORT rawY) {
    float fx = (float)rawX / 32768.0f, fy = (float)rawY / 32768.0f;   // XInput: positive is up
    float mag = sqrtf(fx * fx + fy * fy);
    if (g_stickDpadOn ? mag < 0.35f : mag < 0.50f) {
        g_stickDpadOn = false;
        g_stickDpadBit = 0;
        return 0;
    }
    WORD bit = fabsf(fx) > fabsf(fy) ? (fx > 0 ? kPadDpadRight : kPadDpadLeft)
                                     : (fy > 0 ? kPadDpadUp : kPadDpadDown);
    // Near the diagonal the axis keeps the direction it had (no flicker).
    // Only a neighbor direction is kept: never the opposite one.
    WORD opposite = bit == kPadDpadUp ? kPadDpadDown : bit == kPadDpadDown ? kPadDpadUp
                  : bit == kPadDpadLeft ? kPadDpadRight : kPadDpadLeft;
    if (g_stickDpadOn && g_stickDpadBit && g_stickDpadBit != opposite &&
        fabsf(fabsf(fx) - fabsf(fy)) < 0.12f * mag) bit = g_stickDpadBit;
    g_stickDpadOn = true;
    g_stickDpadBit = bit;
    return bit;
}

// The right stick tilts the selected icon: DesktopIconEnhancer.Tilt with
// wParam = MAKEWPARAM(x, y), each -1000..1000 (y positive is up), and 0, 0
// to let the icon go flat. Sent on a change, and every 200 ms while the stick
// is held (the enhancer lets the icon go flat when no message comes).
static void PostStickTilt(HWND hwndLV, int x, int y, ULONGLONG now) {
    static const UINT kTiltMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Tilt");
    if (!kTiltMsg || !hwndLV) return;
    bool held = x != 0 || y != 0;
    bool changed = abs(x - g_tiltSentX) >= 8 || abs(y - g_tiltSentY) >= 8 ||
                   (!held && (g_tiltSentX != 0 || g_tiltSentY != 0));
    if (!changed && !(held && now - g_tiltSentTick >= 200)) return;
    PostMessageW(hwndLV, kTiltMsg, MAKEWPARAM((WORD)(SHORT)x, (WORD)(SHORT)y), 0);
    g_tiltSentX = x;
    g_tiltSentY = y;
    g_tiltSentTick = now;
}
static void StickTiltValue(SHORT rawX, SHORT rawY, int* outX, int* outY) {
    const float dead = 0.15f;
    float fx = (float)rawX / 32768.0f, fy = (float)rawY / 32768.0f;
    float mag = sqrtf(fx * fx + fy * fy);
    if (mag <= dead) { *outX = *outY = 0; return; }
    float t = (std::min(mag, 1.0f) - dead) / (1.0f - dead);
    *outX = (int)(fx / mag * t * 1000.0f);
    *outY = (int)(fy / mag * t * 1000.0f);
}
static void ReleaseStickTilt(ULONGLONG now) {
    if ((g_tiltSentX != 0 || g_tiltSentY != 0) && g_desktop.listView) PostStickTilt(g_desktop.listView, 0, 0, now);
}

static void PollDesktopControls(WORD b, ULONGLONG now) {
    if (!g_pad.enabled) {
        ReleaseStickTilt(now);
        LeaveDesktopIcons(L"setting off");
        g_desktopToggleWasActive = false;
        return;
    }

    bool guide = (b & kPadGuide) != 0;
    bool bDown = (b & kPadB) != 0;

    // Guide + B: Win + D. Show the desktop from another window, show the
    // windows again from the desktop. There is no mode: the sticks and the
    // D-pad work as soon as the desktop has the focus.
    bool toggleActive = g_usingGetStateEx && guide && bDown;
    if (toggleActive && !g_desktopToggleWasActive) {
        ToggleShowDesktop();
    }
    g_desktopToggleWasActive = toggleActive;

    // The desktop icons need the focus of the desktop or of one of the icons.
    if (!IsDesktopOrIconFocused()) {
        ReleaseStickTilt(now);
        g_stickDpadOn = false;
        g_stickDpadBit = 0;
        LeaveDesktopIcons(L"the desktop is not focused");
        return;
    }
    // A wallpaper tool can recreate WorkerW. The handles are found again.
    if (!EnsureDesktopWindows()) {
        LeaveDesktopIcons(L"the desktop windows were not found");
        return;
    }
    EnterDesktopIcons();
    HWND hwndLV = g_desktop.listView;
    if (g_pad.easterEgg) PollSequence(b, now, hwndLV);

    // LT / RT: spin an icon (Desktop Icon Enhancer), one turn for each pull.
    static const UINT kSpinMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Spin");
    const BYTE kPull = 153, kRelease = 64;
    if (g_leftTrigger < kRelease) g_ltArmed = true;
    if (g_rightTrigger < kRelease) g_rtArmed = true;
    if (kSpinMsg && g_ltArmed && g_leftTrigger >= kPull) {
        g_ltArmed = false;
        PostMessageW(hwndLV, kSpinMsg, (WPARAM)(INT_PTR)-1, 0);
        PadLog(L"Desktop: LT spin");
    }
    if (kSpinMsg && g_rtArmed && g_rightTrigger >= kPull) {
        g_rtArmed = false;
        PostMessageW(hwndLV, kSpinMsg, (WPARAM)1, 0);
        PadLog(L"Desktop: RT spin");
    }

    // The cursor is the pointer of the user: a movement of more than 4 pixels
    // (the mouse) makes the icon under the cursor the target of Start
    // again, after a D-pad navigation (see EnterDesktopIcons).
    POINT cursor = {};
    if (GetCursorPos(&cursor)) {
        long long moved = AbsValue((long long)cursor.x - g_desktopCursorPos.x) +
                          AbsValue((long long)cursor.y - g_desktopCursorPos.y);
        if (moved > 4) {
            g_desktopCursorPos = cursor;
            g_desktopCursorIsPointer = true;
        }
    }

    // Select + LB/RB: desktop icon zoom (Ctrl + Wheel), one step for each press.
    // A larger step must not push the icons off the screen: the mod measures
    // the result and applies the opposite step when the icons do not fit.
    bool zoomActive = (b & kPadBack) && (b & (kPadLeftShoulder | kPadRightShoulder));
    if (zoomActive && !g_desktopZoomWasActive) {
        bool larger = (b & kPadRightShoulder) != 0;
        WORD delta = (WORD)(larger ? WHEEL_DELTA : -WHEEL_DELTA);
        SendListViewMessage(hwndLV, WM_MOUSEWHEEL, MAKEWPARAM(MK_CONTROL, delta), 0, NULL);
        if (larger && !DesktopLayoutFits(hwndLV)) {
            WORD back = (WORD)(-WHEEL_DELTA);
            SendListViewMessage(hwndLV, WM_MOUSEWHEEL, MAKEWPARAM(MK_CONTROL, back), 0, NULL);
            ToastShow(L"Desktop icons: limit");
            PadLog(L"Desktop icons: zoom larger refused (the icons do not fit)");
        } else {
            ToastShow(larger ? L"Desktop icons: larger" : L"Desktop icons: smaller");
            PadLog(L"Desktop icons: zoom %s", larger ? L"larger" : L"smaller");
        }
    }
    g_desktopZoomWasActive = zoomActive;

    // Start: open the icon under the cursor when the cursor was the last
    // pointer (the mouse), or the icon that the D-pad selected. The
    // desktop keeps the focus, so the navigation stays available.
    bool startActive = (b & kPadStart) != 0;
    if (startActive && !g_desktopStartWasActive) {
        int target = -1;
        if (g_desktopCursorIsPointer) {
            std::vector<DesktopItem> items;
            if (ReadDesktopItems(hwndLV, &items) > 0) {
                target = DesktopItemAtCursor(hwndLV, items);
            }
        }
        if (target < 0) target = GetDesktopFocusedItem(hwndLV);
        if (target >= 0 && target != GetDesktopFocusedItem(hwndLV)) {
            // The selection follows the icon that Start opens.
            SetDesktopSelection(hwndLV, target);
        }
        if (target >= 0) {
            // Desktop Icon Enhancer: the icon goes away and comes back.
            static const UINT kPressMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Press");
            if (kPressMsg) PostMessageW(hwndLV, kPressMsg, (WPARAM)(INT_PTR)target, 0);
        }
        if (target >= 0 && OpenDesktopItem(hwndLV, target)) {
            ClearDesktopTooltip(hwndLV, L"start");
            PadLog(L"Desktop icons: opened index=%d", target);
        } else {
            PadLog(L"Desktop icons: Start with no icon under the cursor or selected");
        }
    }
    g_desktopStartWasActive = startActive;

    // The L3 and R3 combos belong to the volume shortcuts of Universal Gamepad Shortcuts,
    // Guide to its own combos: the D-pad and the sticks stay out of them.
    if (b & (kPadLeftThumb | kPadRightThumb | kPadGuide)) {
        ReleaseStickTilt(now);
        g_stickDpadOn = false;
        g_stickDpadBit = 0;
        g_desktopLastDirection = NavDirection::None;
        return;
    }

    // Right stick: tilt the selected icon.
    int tx = 0, ty = 0;
    if (g_pad.stickTilt) StickTiltValue(g_rStickX, g_rStickY, &tx, &ty);
    PostStickTilt(hwndLV, tx, ty, now);

    // The left stick is a second D-pad (the D-pad itself wins).
    WORD pad = b & (kPadDpadUp | kPadDpadDown | kPadDpadLeft | kPadDpadRight);
    if (!pad) pad = StickDpadBit(g_stickX, g_stickY);
    else { g_stickDpadOn = false; g_stickDpadBit = 0; }
    NavDirection dir = DpadDirection(pad);
    if (dir == NavDirection::None) {
        g_desktopLastDirection = NavDirection::None;
        return;
    }
    bool fresh = (dir != g_desktopLastDirection);
    g_desktopLastDirection = dir;
    if (!fresh && (now - g_desktopLastNavTick) < g_pad.repeatMs) return;
    g_desktopLastNavTick = now;
    NavigateDesktop(hwndLV, dir);
}

static bool InitXInput() {
    const WCHAR* dllList[] = {L"xinput1_4.dll", L"xinput1_3.dll", L"xinput9_1_0.dll"};

    for (size_t i = 0; i < ARRAYSIZE(dllList); ++i) {
        HMODULE hDll = LoadLibraryExW(dllList[i], NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!hDll) continue;

        // XInputGetStateEx (Guide button) is exported by ordinal 100 only.
        XInputGetStateFn pEx = (XInputGetStateFn)GetProcAddress(hDll, MAKEINTRESOURCEA(100));
        XInputGetStateFn pPlain = (XInputGetStateFn)GetProcAddress(hDll, "XInputGetState");

        if (pEx) {
            g_xinputRead = pEx;
            g_usingGetStateEx = true;
        } else if (pPlain) {
            g_xinputRead = pPlain;
            g_usingGetStateEx = false;
        }

        if (g_xinputRead) {
            g_hXInput = hDll;
            wcsncpy(g_xinputDllName, dllList[i], ARRAYSIZE(g_xinputDllName) - 1);
            g_xinputDllName[ARRAYSIZE(g_xinputDllName) - 1] = L'\0';
            return true;
        }
        FreeLibrary(hDll);
    }
    return false;
}

static const char kChime[] =
    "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";

static std::vector<BYTE> g_chimeWav;
static DWORD g_chimeMs = 0;
static DWORD g_chimeLeadMs = 0;      // time before the main sound
static DWORD g_chimeSoundMs = 0;     // length of the main sound (no low tail)

// The clip (AAC in MP4) to PCM 16 bit through the Media Foundation source
// reader, at half amplitude, as a WAV in memory for PlaySound.
static bool DecodeChime() {
    if (!g_chimeWav.empty()) return true;
    std::vector<BYTE> m4a = badges::DecodeBase64(kChime);
    if (m4a.empty()) return false;
    if (FAILED(MFStartup(MF_VERSION, MFSTARTUP_LITE))) return false;
    bool ok = false;
    IStream* stream = SHCreateMemStream(m4a.data(), (UINT)m4a.size());
    IMFByteStream* bs = NULL;
    IMFSourceReader* reader = NULL;
    IMFMediaType* want = NULL;
    IMFMediaType* got = NULL;
    const DWORD kAudio = (DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM;
    // Not declared by the compiler headers: taken from mfplat.dll (Windows 7+).
    typedef HRESULT (WINAPI *CreateOnStreamFn)(IUnknown*, IMFByteStream**);
    HMODULE mfplat = GetModuleHandleW(L"mfplat.dll");
    CreateOnStreamFn createOnStream = mfplat ? (CreateOnStreamFn)GetProcAddress(mfplat, "MFCreateMFByteStreamOnStream") : NULL;
    if (stream && createOnStream && SUCCEEDED(createOnStream(stream, &bs)) &&
        SUCCEEDED(MFCreateSourceReaderFromByteStream(bs, NULL, &reader)) &&
        SUCCEEDED(MFCreateMediaType(&want))) {
        reader->SetStreamSelection((DWORD)MF_SOURCE_READER_ALL_STREAMS, FALSE);
        reader->SetStreamSelection(kAudio, TRUE);
        want->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
        want->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
        want->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
        if (SUCCEEDED(reader->SetCurrentMediaType(kAudio, NULL, want)) &&
            SUCCEEDED(reader->GetCurrentMediaType(kAudio, &got))) {
            UINT32 ch = MFGetAttributeUINT32(got, MF_MT_AUDIO_NUM_CHANNELS, 2);
            UINT32 rate = MFGetAttributeUINT32(got, MF_MT_AUDIO_SAMPLES_PER_SECOND, 44100);
            std::vector<BYTE> pcm;
            for (;;) {
                DWORD flags = 0;
                IMFSample* sample = NULL;
                if (FAILED(reader->ReadSample(kAudio, 0, NULL, &flags, NULL, &sample))) break;
                if (sample) {
                    IMFMediaBuffer* buf = NULL;
                    if (SUCCEEDED(sample->ConvertToContiguousBuffer(&buf))) {
                        BYTE* p = NULL;
                        DWORD len = 0;
                        if (SUCCEEDED(buf->Lock(&p, NULL, &len))) {
                            pcm.insert(pcm.end(), p, p + len);
                            buf->Unlock();
                        }
                        buf->Release();
                    }
                    sample->Release();
                }
                if (flags & MF_SOURCE_READERF_ENDOFSTREAM) break;
            }
            if (pcm.size() >= 4 && ch > 0 && ch <= 8 && rate > 0) {
                pcm.resize(pcm.size() & ~(size_t)1);
                int16_t* s = (int16_t*)pcm.data();
                for (size_t i = 0, n = pcm.size() / 2; i < n; i++) s[i] = (int16_t)(s[i] / 2);
                DWORD dataBytes = (DWORD)pcm.size();
                WORD blockAlign = (WORD)(ch * 2);
                DWORD byteRate = rate * blockAlign;
                std::vector<BYTE> wav(44 + dataBytes);
                BYTE* w = wav.data();
                auto put32 = [](BYTE* d, DWORD v) { memcpy(d, &v, 4); };
                auto put16 = [](BYTE* d, WORD v) { memcpy(d, &v, 2); };
                memcpy(w, "RIFF", 4); put32(w + 4, 36 + dataBytes); memcpy(w + 8, "WAVE", 4);
                memcpy(w + 12, "fmt ", 4); put32(w + 16, 16); put16(w + 20, 1); put16(w + 22, (WORD)ch);
                put32(w + 24, rate); put32(w + 28, byteRate); put16(w + 32, blockAlign); put16(w + 34, 16);
                memcpy(w + 36, "data", 4); put32(w + 40, dataBytes);
                memcpy(w + 44, pcm.data(), dataBytes);
                size_t frames = dataBytes / blockAlign;
                g_chimeMs = (DWORD)((unsigned long long)frames * 1000ULL / rate);
                // The main sound: 100 ms windows (RMS); from the first one within
                // 30 dB of the loudest to the last one within 12 dB of it. The
                // low tail of the clip after that is not part of it.
                size_t win = std::max<size_t>(1, rate / 10);
                std::vector<double> ms2;
                for (size_t f0 = 0; f0 < frames; f0 += win) {
                    size_t f1 = std::min(frames, f0 + win);
                    double sum = 0;
                    for (size_t i = f0 * ch; i < f1 * ch; i++) sum += (double)s[i] * (double)s[i];
                    ms2.push_back(sum / (double)((f1 - f0) * ch));
                }
                double loud = 0;
                for (double v : ms2) loud = std::max(loud, v);
                size_t first = frames, last = 0;
                for (size_t w = 0; w < ms2.size(); w++) {
                    if (first == frames && ms2[w] > loud * 0.001) first = w * win;          // -30 dB
                    if (ms2[w] > loud * 0.0631) last = std::min(frames, (w + 1) * win) - 1; // -12 dB
                }
                if (first < frames && last > first) {
                    g_chimeLeadMs = (DWORD)((unsigned long long)first * 1000ULL / rate);
                    g_chimeSoundMs = (DWORD)((unsigned long long)(last - first + 1) * 1000ULL / rate);
                } else {
                    g_chimeLeadMs = 0;
                    g_chimeSoundMs = g_chimeMs;
                }
                g_chimeWav.swap(wav);
                ok = true;
            }
        }
    }
    if (got) got->Release();
    if (want) want->Release();
    if (reader) reader->Release();
    if (bs) bs->Release();
    if (stream) stream->Release();
    MFShutdown();
    return ok;
}

static void StartChime(HWND hwndLV) {
    static const UINT kWaveMsg = RegisterWindowMessageW(L"DesktopIconEnhancer.Wave");
    ULONGLONG t0 = GetTickCount64();
    bool ok = DecodeChime();
    DWORD ms = ok && g_chimeSoundMs > 0 ? g_chimeSoundMs : 4575;
    DWORD lead = ok ? std::min<DWORD>(g_chimeLeadMs, 5000) : 0;
    bool played = ok && PlaySoundW((LPCWSTR)g_chimeWav.data(), NULL, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
    if (kWaveMsg && hwndLV) PostMessageW(hwndLV, kWaveMsg, (WPARAM)((lead << 16) | std::min<DWORD>(ms, 0xFFFF)), 0);
    PadLog(L"Sequence: %u ms of sound after %u ms, clip %u ms (sound %s, ready in %llu ms)", ms, lead, g_chimeMs,
           played ? L"playing" : (ok ? L"refused" : L"not decoded"), GetTickCount64() - t0);
}

static const WORD kSeq[10] = {kPadDpadUp, kPadDpadUp, kPadDpadDown, kPadDpadDown, kPadDpadLeft,
                              kPadDpadRight, kPadDpadLeft, kPadDpadRight, kPadB, kPadA};
static int g_seqPos = 0;
static ULONGLONG g_seqTick = 0;

// The presses in order, each within 1.5 s of the previous one; another button
// starts over.
static void PollSequence(WORD b, ULONGLONG now, HWND hwndLV) {
    const WORD watched = kPadDpadUp | kPadDpadDown | kPadDpadLeft | kPadDpadRight | kPadA | kPadB |
                         kPadX | kPadY | kPadStart | kPadBack | kPadLeftShoulder | kPadRightShoulder;
    WORD pressed = (WORD)(b & ~g_prevButtons & watched);
    if (!pressed) return;
    if (g_seqPos > 0 && now - g_seqTick > 1500) g_seqPos = 0;
    g_seqTick = now;
    if (pressed == kSeq[g_seqPos]) ++g_seqPos;
    else g_seqPos = pressed == kSeq[0] ? (g_seqPos == 2 ? 2 : 1) : 0;
    if (g_seqPos == 10) {
        g_seqPos = 0;
        StartChime(hwndLV);
    }
}

// The same sequence on the keyboard, with the desktop focused: the arrow keys,
// then the letters B and A. It is read on the desktop thread; the chime is
// played by the gamepad thread, as for the pad (decoding the sound takes a
// moment, and the sound buffer is used by one thread only).
static const UINT kMsgKeyChime = WM_APP + 0x31;
static std::atomic<DWORD> g_workerTid{0};
static const WPARAM kKeySeq[10] = {VK_UP, VK_UP, VK_DOWN, VK_DOWN, VK_LEFT,
                                   VK_RIGHT, VK_LEFT, VK_RIGHT, 'B', 'A'};
static int g_keySeqPos = 0;
static ULONGLONG g_keySeqTick = 0;
static WPARAM g_keyEatChar = 0;

// True: the key is taken here (the B and A of the sequence).
static bool KeySequence(HWND lv, WPARAM vk, LPARAM lParam) {
    if (!g_pad.easterEgg || (lParam & (1 << 30))) return false;     // a held key repeats: not a press
    if (GetKeyState(VK_CONTROL) < 0 || GetKeyState(VK_MENU) < 0) {
        g_keySeqPos = 0;
        return false;
    }
    ULONGLONG now = GetTickCount64();
    if (g_keySeqPos > 0 && now - g_keySeqTick > 1500) g_keySeqPos = 0;
    g_keySeqTick = now;
    if (vk != kKeySeq[g_keySeqPos]) {
        g_keySeqPos = vk == kKeySeq[0] ? (g_keySeqPos == 2 ? 2 : 1) : 0;
        return false;
    }
    bool letter = ++g_keySeqPos > 8;
    if (g_keySeqPos == 10) {
        g_keySeqPos = 0;
        DWORD tid = g_workerTid.load();
        if (!tid || !PostThreadMessageW(tid, kMsgKeyChime, (WPARAM)lv, 0))
            PadLog(L"Sequence (keyboard): no gamepad thread to play the chime");
    }
    if (letter) g_keyEatChar = vk;
    return letter;
}

// True: the character of a taken B or A (it follows its key press).
static bool KeySequenceEatsChar(WPARAM ch) {
    if (!g_keyEatChar) return false;
    bool eat = (WPARAM)towupper((wint_t)ch) == g_keyEatChar;
    g_keyEatChar = 0;
    return eat;
}

// The slot of the setting, or (automatic) the slot that answered last and,
// when it does not answer, the first connected one. Without a controller the
// slots are read once a second.
static bool ReadPad(XInputState* st, ULONGLONG now) {
    if (!g_padWasConnected && now - g_lastScanTick < kRescanMs) return false;
    if (g_pad.controller >= 0) {
        g_activeIndex = g_pad.controller;
        bool ok = g_xinputRead((DWORD)g_activeIndex, st) == ERROR_SUCCESS;
        if (!ok) g_lastScanTick = now;
        return ok;
    }
    if (g_xinputRead((DWORD)g_activeIndex, st) == ERROR_SUCCESS) return true;
    for (int i = 0; i < 4; i++) {
        if (i != g_activeIndex && g_xinputRead((DWORD)i, st) == ERROR_SUCCESS) {
            g_activeIndex = i;
            return true;
        }
    }
    g_lastScanTick = now;
    return false;
}

static void PollGamepad() {
    if (!g_xinputRead) return;
    ULONGLONG now = GetTickCount64();
    if (!g_pad.enabled) {
        PollDesktopControls(0, now);            // lets a tilted icon go flat, once
        g_padWasConnected = false;
        g_prevButtons = 0;
        return;
    }
    XInputState state = {};
    if (!ReadPad(&state, now)) {
        if (g_padWasConnected) {
            g_padWasConnected = false;
            PadLog(L"Controller %d disconnected", g_activeIndex + 1);
            ReleaseStickTilt(now);              // the icon goes back flat
            g_stickDpadOn = false;
            g_stickDpadBit = 0;
            g_desktopToggleWasActive = false;
            g_prevButtons = 0;
            g_seqPos = 0;
            LeaveDesktopIcons(L"controller disconnected");
        }
        return;
    }
    if (!g_padWasConnected) {
        g_padWasConnected = true;
        PadLog(L"Controller %d connected (dll=%s GetStateEx=%d)", g_activeIndex + 1, g_xinputDllName, (int)g_usingGetStateEx);
    }
    WORD b = state.gamepad.buttons;
    g_stickX = state.gamepad.thumbLX;
    g_stickY = state.gamepad.thumbLY;
    g_rStickX = state.gamepad.thumbRX;
    g_rStickY = state.gamepad.thumbRY;
    g_leftTrigger = state.gamepad.leftTrigger;
    g_rightTrigger = state.gamepad.rightTrigger;
    PollDesktopControls(b, now);
    g_prevButtons = b;
}

// The mod runs in every explorer.exe process. Only the shell process owns the
// desktop windows: the other processes do not read the controller.
static bool IsShellProcess() {
    HWND shell = GetShellWindow();
    if (!shell) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(shell, &pid);
    return pid != 0 && pid == GetCurrentProcessId();
}

static DWORD WINAPI WorkerProc(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, NULL, 0, 0, PM_NOREMOVE);       // the queue of the toast window
    // At sign-in the mod loads before the shell creates its desktop window.
    ULONGLONG start = GetTickCount64();
    while (!GetShellWindow()) {
        if (WaitForSingleObject(g_stopEvent, 250) == WAIT_OBJECT_0) return 0;
        if (GetTickCount64() - start > 300000) {
            PadLog(L"No shell window after 5 min: the gamepad stays off");
            return 0;
        }
    }
    if (!IsShellProcess()) return 0;
    HRESULT hrCo = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (!InitXInput()) {
        PadLog(L"No XInput DLL (xinput1_4/1_3/9_1_0): the gamepad stays off");
        if (SUCCEEDED(hrCo)) CoUninitialize();
        return 1;
    }
    PadLog(L"XInput loaded from %s (GetStateEx=%d)", g_xinputDllName, (int)g_usingGetStateEx);
    g_workerTid.store(GetCurrentThreadId());
    for (;;) {
        // Without a controller (or with the gamepad off) the loop wakes 4 times a
        // second, not every 10 ms, so the CPU can idle.
        DWORD waitMs = (g_padWasConnected && g_pad.enabled) ? (DWORD)kTimerIntervalMs : 250;
        DWORD w = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, waitMs, QS_ALLINPUT);
        if (w == WAIT_OBJECT_0) break;
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (!msg.hwnd && msg.message == kMsgKeyChime) {        // the keyboard sequence
                StartChime((HWND)msg.wParam);
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        ULONGLONG now = GetTickCount64();
        if (now - g_lastPollTick >= g_pad.pollIntervalMs) {
            g_lastPollTick = now;
            PollGamepad();
            ULONGLONG took = GetTickCount64() - now;
            if (took >= 200) PadLog(L"Slow poll: %llu ms", took);
        }
    }
    g_workerTid.store(0);
    ReleaseStickTilt(GetTickCount64());       // a tilted icon goes back flat
    g_desktopNavActive = false;
    PlaySoundW(NULL, NULL, 0);                // before the WAV buffer goes away
    UninitToastWindow();
    if (g_hXInput) {
        FreeLibrary(g_hXInput);
        g_hXInput = NULL;
        g_xinputRead = NULL;
    }
    if (SUCCEEDED(hrCo)) CoUninitialize();
    return 0;
}

static void Start() {
    if (g_hWorker) return;
    g_stopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_stopEvent) return;
    g_hWorker = CreateThread(NULL, 0, WorkerProc, NULL, 0, NULL);
    if (!g_hWorker) {
        CloseHandle(g_stopEvent);
        g_stopEvent = NULL;
    }
}

static void Stop() {
    if (!g_hWorker) return;
    SetEvent(g_stopEvent);
    // The image is unmapped after Wh_ModUninit: the worker must be gone first.
    WaitForSingleObject(g_hWorker, INFINITE);
    CloseHandle(g_hWorker);
    CloseHandle(g_stopEvent);
    g_hWorker = NULL;
    g_stopEvent = NULL;
}

}  // namespace pad
// ===== GAMEPAD END ===========================================================

// ---------------------------------------------------------------------------
// Mod Lifecycle: Wh_ModInit, Wh_ModUninit, Wh_ModSettingsChanged
// ---------------------------------------------------------------------------
// Another explorer.exe process (a folder window process, the /factory COM
// server, an "explorer.exe shell:..." launcher) can load the mod while the
// shell runs elsewhere. The mod runs only in the process that owns the shell.
static bool AnotherProcessOwnsTheShell() {
    HWND shell = GetShellWindow();
    DWORD pid = 0;
    if (shell) GetWindowThreadProcessId(shell, &pid);
    return pid != 0 && pid != GetCurrentProcessId();
}

BOOL Wh_ModInit() {
    if (AnotherProcessOwnsTheShell()) {
        Wh_Log(L"Desktop Icon Enhancer: not the shell process (pid %u), the mod does not load", GetCurrentProcessId());
        return FALSE;
    }
    g_inModInit = true;
    InitLogPath();
    g_logToFile = Wh_GetIntSetting(L"log_file") != 0;
    FileLog(L"[DesktopEnhancer] Wh_ModInit starting");
    LoadSettings();
    LoadLayoutFromDisk();

    // Hook uxtheme.dll for modern Windows 11 icon labels
    HMODULE hUxTheme = GetModuleHandleW(L"uxtheme.dll");
    if (!hUxTheme) hUxTheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (hUxTheme) {
        if (auto pFunc = (DrawThemeTextEx_t)GetProcAddress(hUxTheme, "DrawThemeTextEx")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)Hook_DrawThemeTextEx, (void**)&Real_DrawThemeTextEx);
        }
        if (auto pFunc = (DrawThemeText_t)GetProcAddress(hUxTheme, "DrawThemeText")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)Hook_DrawThemeText, (void**)&Real_DrawThemeText);
        }
        if (auto pFunc = (DrawThemeBackground_t)GetProcAddress(hUxTheme, "DrawThemeBackground")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)Hook_DrawThemeBackground, (void**)&Real_DrawThemeBackground);
        }
    }

    // Hook ole32.dll: DoDragDrop marks the desktop drag state (the shell drop
    // target is NOT hooked: see HookDropTargetInterface).
    HMODULE hOle32 = GetModuleHandleW(L"ole32.dll");
    if (hOle32) {
        if (auto pFunc = (DoDragDrop_t)GetProcAddress(hOle32, "DoDragDrop")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)Hook_DoDragDrop, (void**)&Real_DoDragDrop);
        }
    }

    // Hook user32.dll for window creation and text formatting fallback
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        if (auto pFunc = (CreateWindowExW_t)GetProcAddress(hUser32, "CreateWindowExW")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)Hook_CreateWindowExW, (void**)&Real_CreateWindowExW);
        }
        if (auto pFunc = (DrawTextExW_t)GetProcAddress(hUser32, "DrawTextExW")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)Hook_DrawTextExW, (void**)&Real_DrawTextExW);
        }
        if (auto pFunc = (DrawTextW_t)GetProcAddress(hUser32, "DrawTextW")) {
            Wh_SetFunctionHook((void*)pFunc, (void*)Hook_DrawTextW, (void**)&Real_DrawTextW);
        }
        if (HMODULE hGdi = GetModuleHandleW(L"gdi32.dll")) {
            if (auto pFunc = (GdiAlphaBlend_t)GetProcAddress(hGdi, "GdiAlphaBlend")) {
                Wh_SetFunctionHook((void*)pFunc, (void*)Hook_GdiAlphaBlend, (void**)&Real_GdiAlphaBlend);
            }
        }

    }

    HookDesktopFolderUIObject();
    HookRegisterDragDrop();

    // Attach to active running desktop windows
    EnumWindows(EnumDesktopWindowsProc, 0);
    EnsureImageListDrawHook(g_hwndListView);

    // The badges (shortcut arrow, UAC shield): their hooks are set here too.
    if (!badges::Init()) FileLog(L"[DesktopEnhancer] Badges: not started (GDI+)");
    pad::LoadSettings();

    g_inModInit = false;
    return TRUE;
}

void Wh_ModAfterInit() {
    // The hooks are live now: one more paint draws the icons through them.
    g_hooksLive.store(true);
    if (g_hwndListView && IsWindow(g_hwndListView)) InvalidateRect(g_hwndListView, NULL, TRUE);
    badges::AfterInit();
    pad::Start();
    colorwatch::Start();
}

void Wh_ModBeforeUninit() {
    colorwatch::Stop();
    pad::Stop();
    badges::BeforeUninit();
}

// Runs proc on the thread of hWnd (the RunFromWindowThread of taskbar-labels).
using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);
static bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

// Undoes everything on the desktop windows from their own thread: nothing
// else runs there in between, so no timer of the mod is armed again after
// it is killed, and no subclass procedure runs after it is removed.
static void WINAPI TeardownDesktopWindows(PVOID param) {
    HWND hwndShell = (HWND)param;
    static const UINT_PTR kShellTimers[] = {
        TIMER_INACTIVITY_POLL, TIMER_DIM_FADE, TIMER_INIT_DEFER, TIMER_DRAG_VISUAL,
        TIMER_LAYOUT_WATCH, TIMER_LAYOUT_SAVE, TIMER_LAYOUT_RESTORE, TIMER_DRAG_ANIM, TIMER_SWAP_STEP, TIMER_SWAP_ARM,
    };
    for (UINT_PTR id : kShellTimers) KillTimer(hwndShell, id);
    SwapClear();
    HWND lv = FindWindowExW(hwndShell, NULL, L"SysListView32", NULL);
    if (lv) {
        static const UINT_PTR kListViewTimers[] = {
            kBlankRetryTimer, kZoomSettleTimer, kZoomHealTimer, kZoomLayerTimer, kZoomRefreshTimer, kFrameTimer, TIMER_LAYOUT_RESTORE,
            kMarqueePaintTimer, kIconSaveTimer, kZoomRevealTimer, kZoomPaintTimer, kZoomRefreshAfterDragTimer,
        };
        for (UINT_PTR id : kListViewTimers) KillTimer(lv, id);
        g_marqueeActive = false;
        EndOwnMarquee(lv);
        if (g_om.overlay) {
            DestroyWindow(g_om.overlay);
            g_om.overlay = nullptr;
        }
        FreeMarqueeBitmap();
        ZoomGlideTeardown();
        DestroyLiftWindow();
        if (g_marqueeClassRegistered) {
            UnregisterClassW(kMarqueeClass, (HINSTANCE)&__ImageBase);
            g_marqueeClassRegistered = false;
        }
        if (g_lvPaintRgn) {
            DeleteObject(g_lvPaintRgn);
            g_lvPaintRgn = nullptr;
            g_lvPaintRgnValid = false;
        }
        if (g_marqueePending) {
            InvalidateRgn(lv, g_marqueePending, FALSE);
            DeleteObject(g_marqueePending);
            g_marqueePending = nullptr;
        }
        // The arrangement of the user is the memory for the next start.
        SaveLayoutToDisk(lv);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(lv, DesktopListViewSubclassProc);
        if (g_turnedOnDoubleBuffer) {
            SendMessageW(lv, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_DOUBLEBUFFER, 0);
            g_turnedOnDoubleBuffer = false;
        }
        SendMessageW(lv, LVM_SETICONSPACING, 0, MAKELPARAM(-1, -1));
        SendMessageW(lv, LVM_ARRANGE, LVA_SNAPTOGRID, 0);
        InvalidateRect(lv, NULL, TRUE);
    }
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwndShell, DesktopShellViewSubclassProc);
}

void Wh_ModUninit() {
    FileLog(L"[DesktopEnhancer] Wh_ModUninit");
    colorwatch::Stop();
    pad::Stop();           // normally already stopped in Wh_ModBeforeUninit
    badges::Uninit();      // the original badges back, while the ListView is still ours

    SetDesktopDimmed(false);

    auto CleanupWindow = [](HWND hwndShell) {
        if (hwndShell) RunFromWindowThread(hwndShell, TeardownDesktopWindows, hwndShell);
    };

    // The view the mod subclassed, wherever a wallpaper tool may have moved it;
    // a search only when that window is gone.
    if (g_hwndShellView && IsWindow(g_hwndShellView)) {
        CleanupWindow(g_hwndShellView);
    } else {
        HWND hwndProgman = FindWindowW(L"Progman", L"Program Manager");
        if (hwndProgman) CleanupWindow(FindWindowExW(hwndProgman, NULL, L"SHELLDLL_DefView", NULL));
        HWND hwndWorkerW = NULL;
        while ((hwndWorkerW = FindWindowExW(NULL, hwndWorkerW, L"WorkerW", NULL)) != NULL) {
            CleanupWindow(FindWindowExW(hwndWorkerW, NULL, L"SHELLDLL_DefView", NULL));
        }
    }

    g_hwndShellView = NULL;
    g_hwndListView  = NULL;
    StopFrameThread();     // after the subclasses are gone: no frame is asked for any more
    // Also when the teardown did not reach the ListView: no class of the mod
    // outlives its image (its windows are gone by now, with their owner or the teardown).
    UnregisterClassW(kMarqueeClass, (HINSTANCE)&__ImageBase);
    ClearIconCache();
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    FileLog(L"[DesktopEnhancer] Wh_ModSettingsChanged");
    if (badges::SettingsSignature() != badges::g_signature) {
        *bReload = TRUE;      // a badge setting: they are applied once per load
        return TRUE;
    }
    LoadSettings();
    pad::LoadSettings();

    if (g_hwndListView && IsWindow(g_hwndListView)) {
        ApplyVerticalSpacing(g_hwndListView);
        ClampInitialZoomIfOverflow(g_hwndListView);
        InvalidateRect(g_hwndListView, NULL, TRUE);   // new radius, padding or halo
    } else {
        EnumWindows(EnumDesktopWindowsProc, 0);
    }

    if (g_hwndShellView && IsWindow(g_hwndShellView)) {
        ScheduleInactivityTimer(g_hwndShellView);
    }
    return TRUE;
}

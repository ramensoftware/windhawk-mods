// ==WindhawkMod==
// @id           windows-11-native-four-column-snap-layout
// @name         Windows 11 Native Custom Snap Layouts
// @description  Native Custom Snap Layouts with a built-in layout editor
// @version      2.0.0
// @author       Hoffelhas
// @github       https://github.com/Hoffelhas
// @license      MIT
// @include      explorer.exe
// @architecture x86-64
// @compilerOptions -lruntimeobject -lgdi32 -ldwmapi -ladvapi32 -lole32 -loleaut32 -luxtheme -lcomctl32
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# ![Custom Snap Logo](https://raw.githubusercontent.com/Hoffelhas/Windows-11-Native-Custom-Snap-Layouts/refs/heads/main/snap-pad6-right3.png) Windows 11 Native Custom Snap Layouts

With version 2.0.0 the mod has been rebuilt from the ground up. The four-column layout is now one
of the nine layouts switched on by default, next to Windows' own six, and you can also:

- **Create any rectangular layout**, with up to sixteen zones each, including zones that touch no
  screen edge at all.
- **Add up to twenty-four layouts** active at once, in an order you choose.
- **Create layouts with a built-in editor.** Paint a layout by dragging across it, or type it as text.
- Natively use **Win+Z**, **maximize-button hover**, and the **Snap Bar**.
- Use Windows' native Snap Layout model, so **Snap Assist** and **Snap Groups** still work.

**Requires Windows 11 with the November 2026 update or later, and Windhawk 1.7.3 or later**,
including Windhawk 2.0. On an older Windows build the mod stays off, and Windows snaps as it does
without the mod until you update. It is x64 only: on an ARM64 device it switches itself off at start.

**This version is still in development.** It works, but it has been tested on one Windows build by
one person. Please report any bug you find. **Reporting a problem** below explains how.

![Windows 11 Native Custom Snap Layouts](https://raw.githubusercontent.com/Hoffelhas/Windows-11-Native-Custom-Snap-Layouts/refs/heads/main/mod_preview.png)

![Snap layouts](https://raw.githubusercontent.com/Hoffelhas/Windows-11-Native-Custom-Snap-Layouts/refs/heads/main/editor_preview.png)

## Getting started

1. Press **Win+Shift+Z**. The layout editor opens.
2. The list already holds **nine layouts**, which include all six of Windows' own, so there is
   something to try straight away.
3. **Nine more elaborate ones** come included but switched off. Play around with them to see what
   the mod can actually do.
4. **Drag rows** to set the order that Win+Z, the maximize hover and the Snap Bar follow.
5. **Double-click a layout** (or select it and press Enter) to edit it.
6. **Save.** The change applies immediately. No restart required.

## Editing a layout

A layout can be painted on a grid, or typed as text. Both views are the same layout, so you can
start with one and finish with the other. **Tip:** right-click any layout in Win+Z or the maximize
hover to open the editor straight onto it.

### Painting

Set columns and rows to define the grid the layout is drawn on. Then:

- **Drag across cells** to draw a zone. Any zone you draw over is replaced, or split if you cover
  only part of it, so you can shape the layout like you want.
- **Drag a line between two zones** to move the edge they share. Both zones resize together and the
  layout stays a set of rectangles.
- **Undo** and **Redo** step through your changes. 
- **Done** keeps the layout, **Cancel** drops it.

### Typing

One line per row, one character per cell, rows separated by `/`. Cells with the same character are
one zone, and a zone must be a filled rectangle. Zones are numbered `1` to `9`, then `A` to `G` for
ten to sixteen. Those are also the keys you press in Win+Z, so a layout's text is also its keyboard
map.

- `12` gives two halves, side by side.
- `12/34` gives four quarters.
- `111/234/555` gives a band across the top, three columns, and a band across the bottom. The middle
  column touches no screen edge at all, which is the kind Windows cannot do. It is one of the nine
  that ship switched off, so turn it on to try it.

## Settings

Five, all described where they appear: the layout editor shortcut, right-click a layout to edit it,
hiding the suggested app groups to leave more room for your own layouts, whether to offer finishing
a snap natively, and detailed logging for bug reports.

## Reporting a problem

Mod problems are reported on the Windhawk mods issue tracker:
**https://github.com/ramensoftware/windhawk-mods/issues**

Please:

1. Put the **mod name in the title** and tag the author, **@Hoffelhas**, in the report.
2. Say which **Windows build** you are on (Settings > System > About, or `winver`).
3. Turn on **Detailed logging for bug reports** on the mod's **Settings** tab. That decides what
   the mod writes.
4. Turn on Windhawk's own logging as well. It is a separate switch and it starts at **None**, so
   until you change it the log stays empty no matter how the mod is set. On the mod's **Advanced**
   tab, set **Debug logging** to **Detailed debug logs** and click **Show log output**.
5. With the log window open, disable and re-enable the mod on its **Details** tab. The mod reports
   what it found on your build only while starting up, and those lines are usually the ones that
   explain the problem.
6. Reproduce the problem, then copy the log and attach it. Neither switch changes what the mod
   does, so it reproduces the same way with both on. Set **Debug logging** back to **None**
   afterwards, because the trace is large.
7. Describe what you expected and what happened instead. A short screen recording is worth a lot
   here, because most of what this mod does has to do with movement.

## Limits worth knowing

**Layouts are shared by everyone who uses this PC.** In a regular Windhawk install the mod's
storage is machine-wide, so every account that signs in sees the same layouts, and a change saved
by one account applies to all of them.

**The Snap Bar needs one click to snap natively.** Windows rules make it impossible to get correct
placement, automatic snapping and Snap Assist all in one go for a custom zone. A window released
over a Snap Bar zone is therefore placed by the mod, but Windows only records it as *snapped* if the
code follows its own native path, which is also what Snap Assist needs in order to activate. The
only available workaround is a small button, which appears on the zone you just released over,
already under the pointer. Click it and Windows finishes the snap natively, giving you Snap Assist
and a Snap Group for any zone shape. Ignore it and it fades after six seconds, with the window
placed where you wanted it but without Snap Assist. The setting "Offer to finish the snap natively"
controls this.

**Windows that run as administrator cannot skip that click.** Dragging an elevated window such as
the Windhawk editor itself, Task Manager or an admin terminal works as usual, and the zone lights up
under the pointer as it should. Windows does not let the mod move such a window at all, though, so
the button described above is not an offer here but the only way the window reaches the zone. It
reads **Snap window**, and it appears even if you have turned "Offer to finish the snap natively"
off. One click, already under the pointer. Again a Windows rule rather than a choice.

**The Snap Bar leaves some layouts out.** A layout reaches the bar only if every row has four zones
or fewer side by side, and the layout has nine zones or fewer in total. Past either limit the Snap
Bar skips it and the editor marks which ones, while the layout still appears in Win+Z, in the
maximize hover and in Snap Assist. The cause is that Windows reserves room for each card from the
number of zones standing side by side but then always draws the card at one size, so a crowded
layout gets more room than its card uses. Neighbouring cards are pushed apart, and past a point the
card is drawn beside the strip that responds to the mouse rather than on top of it. Windows draws
the bar and this mod cannot change that, so those layouts are kept off it rather than shown broken.
Rows are not limited the same way. Every card is the same height, so extra rows only make the zones
inside it shorter.

**The Snap Bar also fits only so many.** It shows as many layouts as fit your screen width,
counting from the top of your list, and leaves a little room at each end so that reaching for the
first or last card does not hand the drag to Windows' own edge snapping. On a 1920-wide screen at
100% that is sixteen cards in total, and Windows' own suggested app groups are cards too, so with
those switched on you see fewer of your own. A wider screen fits more, a higher display scaling
fewer. Drag a layout higher up the list to make sure it reaches the bar. **Twenty-two is the most
it will ever show**, however wide the screen, because Explorer will crash if more cards than that
are put on the bar. That crash comes from Windows code this mod cannot reach.

**Win+Z and the maximize hover fit only so many too.** That list grows downwards instead of
sideways, so what limits it is your screen height rather than its width, and it is generous: on a
1080p screen up to eighteen layouts at 125% scaling, up to fourteen at 150%, and more on a taller
screen or at 100%. It also depends on where the window is, because the list opens from the
window's maximize button and can only use the room above or below it: a window sitting low on the
screen leaves less space than one at the top. Past what fits, the list is cut from the bottom of
your order, for the same reason as the bar - the panel would otherwise run off the screen, and
Windows gives it no way to scroll. Drag a layout higher up the list to make sure it is shown, or
move the window up. Twenty-four is the most in any case.

**Very thin zones are flagged.** A layout with a zone less than about a sixth of the screen height
still works. It reaches the Snap Bar and Win+Z, and windows snap into its zones normally, provided
they can be resized that small. Snap Assist does not come up afterwards, though. This is a Windows
rule rather than a choice, and the editor warns about such a zone rather than letting it fail
quietly. You can still save the layout and use it.

**The editor runs as a second Windows Explorer.** The mod starts it in the background, in a copy of
explorer.exe of its own, so the editor never runs inside the process that draws your taskbar. Task
Manager therefore lists Windows Explorer twice while the mod is on. Ending the second one switches
the editor's shortcut off until something starts it again: a right-click on a layout in Win+Z, or
the next time Explorer or the mod starts.

**Security software can take the Snap Bar away.** Dragging onto a custom zone needs the mod to
notice the moment you let go of the mouse, and some security software stops it watching for that.
When that happens the Snap Bar shows Windows' own layouts and nothing else, rather than offering a
zone it cannot finish placing a window into. Win+Z, the maximize hover and the editor are not
affected. The editor says so when it happens. The mod only watches the mouse and keyboard while a
window is being dragged and for about ten seconds after, so the Snap Assist button can tell a real click.
It never stores what you type.

**Windows updates may break it.** The mod relies on internals of two Windows files that have no
documented layout. It does not depend on where that code sits in the file: every time it loads, it
looks each piece up by name and checks that it still does what the mod expects, so an update that
only moves code around changes nothing. An update that changes the code itself can still take a
feature away. Anything it cannot verify is switched off rather than left to misbehave, and the
editor tells you which. If the things it cannot work without are unavailable it switches itself off
completely, and snapping behaves exactly as it does without the mod. Your layouts are kept either
way and come back when a supported build arrives.

Checked against Microsoft's own copies of both files from September 2025 to December 2026, it finds
everything it needs in the 10 November, 19 November and December 2026 updates. Builds from before
November lack code it depends on, so on those it stays off.

## Recent changes

v2.0.0: Rebuilt as Windows 11 Native Custom Snap Layouts. Any rectangular layout, up to
twenty-four at once, with a built-in editor. The four-column layout is one of the defaults.

v1.2: Windows 11 Native Four Column Snap Layout, one extra four-column layout.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- EditorHotkey: winshiftz
  $name: Layout editor shortcut
  $description: Opens the layout editor, where you create, order, enable and remove custom layouts. Layouts are stored by the mod itself, not in these settings.
  $options:
  - winshiftz: Win+Shift+Z
  - ctrlwinaltz: Ctrl+Win+Alt+Z
  - ctrlwinz: Ctrl+Win+Z
  - ctrlaltz: Ctrl+Alt+Z
  - none: No shortcut
- EditEntry: true
  $name: Right-click a layout to edit it
  $description: Right-click a layout in Win+Z or the maximize hover to open the editor on that layout, ready to redesign. Turning this off affects layouts shown afterwards.
- HideSuggestions: false
  $name: Hide suggested app groups in Win+Z, maximize hover and Snap Bar
  $description: Hide the cards with app icons. This is separate from built-in layouts. Snap Assist and taskbar groups remain enabled. Save outside a drag with the picker closed.
- SnapUpgrade: offer
  $name: Offer to finish the snap natively
  $description: A window placed instantly sits in the right zone, but Windows does not record it as snapped, so there is no Snap Assist and no snap group. With "offer" a small button appears on the zone you released over, already under the pointer. Click it and Windows finishes the snap properly, for any zone shape. Ignore it and it disappears after six seconds with the window already in place. Note that a zone you never finish stays empty as far as Windows is concerned, so if you finish a later window natively, Snap Assist can offer you a zone that already holds an instantly placed one. Finishing every window, or none, avoids that.
  $options:
  - offer: Offer the confirmation button
  - off: Never offer it
- DiagnosticLogging: false
  $name: Detailed logging for bug reports
  $description: Turn this on only when you are reproducing a problem to report. It makes the mod write a detailed trace of each drag to the Windhawk log, which is otherwise kept short. On its own it shows you nothing, because Windhawk's own Debug logging, on the Advanced tab, starts at None and has to be set to Detailed debug logs before any of it is visible. See Reporting a problem in the description for the full steps. It changes no behaviour, so a bug reproduces the same way with it on or off, and with it off the tracing does not run at all. Switching it restarts the mod for a moment. Turn it off again afterwards; the detailed trace is large.
*/
// ==/WindhawkModSettings==
// clang-format on

// Where the mod runs. Everything that changes Snap runs inside Explorer. The layout editor runs in
// a process of its own, so a fault in it can never take the taskbar down with it: a copy of
// explorer.exe that the mod starts with "-tool-mod <id>", the convention of Windhawk's tool-mod
// snippet (wiki: "Mods as tools: Running mods in a dedicated process"). Windhawk 1.7.3 loads the
// mod into that copy like into any explorer.exe; Windhawk 2.0 recognises the flag and treats the
// copy as a dedicated host, with no other mod loaded into it. See HOST016 for the details.
//
// Why a copy of explorer.exe and not of windhawk.exe, which the snippet uses: the editor is a XAML
// Island, and Windows creates one only in a process whose manifest declares maxversiontested.
// windhawk.exe does not declare it (checked on the installed Windhawk, 22 December), while
// explorer.exe hosts Windows' own XAML, the Snap picker among it. The wiki allows exactly this:
// the target can be explorer.exe when a specific process is required.
//
// One build runs on every Windhawk version. Nothing below depends on which Windhawk compiled it,
// so installing on 1.7.3 and updating to 2.0 later changes nothing.
//
// The mod reads x64 machine code: byte patterns, unwind tables, register conventions. None of
// that means anything on another architecture. @architecture x86-64 is the 64-bit build, and on
// an ARM64 device that is the ARM64 build, which the repository's compatibility check compiles
// too. So the source compiles for ARM64 without an #if: the unwind tables are read by their x64
// layout (X64Entry below), and Wh_ModInit stops any build where RUNTIME_FUNCTION has another
// layout before it does anything. Version 1.2 refused ARM64 the same way, at init. amd64 would
// say x64 only in the metadata, but the validator sends it to manual review. Up to build 15 the
// mod could not declare an architecture at all, because Windhawk 2.0 does not allow @architecture
// on a tool mod (one that targets windhawk.exe), and the file had to carry its own
// guard instead. Targeting only explorer.exe ends that.

#include <windhawk_utils.h>

#include <windows.h>
#include <dwmapi.h>
#include <commctrl.h>  // SetWindowSubclass (the confirm button)
#include <unknwn.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/base.h>

#include <atomic>
#include <cstring>
#include <climits>
#include <cmath>
#include <cwchar>
#include <limits>
#include <algorithm>
#include <string>
#include <vector>

void MaybeApply(bool dragStart = false);
// v0.2.175 "Edit layouts" entry on Win+Z cards (defined after the XAML headers).
// `number` is the card's own number in the picker, or 0 when it cannot name one of our rows.
void AttachEditEntry(void* element, unsigned number);
bool DetachEditEntries();
extern std::atomic<bool> g_editEntry;

namespace {
// v0.2.211: the DiagnosticLogging setting, for traces that are not the census.
std::atomic<bool> g_diagLogging{false};
// Wh_Log evaluates its arguments only while Windhawk's own logging is on (windhawk_api.h), so
// the log CALLS were already free with it off - but the helpers around them were not. They ran
// EnumWindows per drag, DWM round trips per window, and GetModuleFileNameW (which takes the
// loader lock) on drag getters, all to produce text nobody had asked for. Every trace helper
// returns here first.
inline bool Diag() {
    return g_diagLogging.load(std::memory_order_relaxed);
}
// Build 18: a trace line. Written, and its arguments evaluated, only while the DiagnosticLogging
// setting is on: many of them read native memory or make extra Win32 calls just to have
// something to print. Plain Wh_Log is kept for the startup report, warnings and the decisions a
// drag or a load makes, so a log taken with the setting off still says what the mod did.
#define WCSL_TRACE(...)          \
    do {                         \
        if (Diag())              \
            Wh_Log(__VA_ARGS__); \
    } while (0)
// Build 18: the Prototype and META lines describe every layout and zone each time Win+Z or the
// Snap Bar builds its list - the same text on every load until the layouts change (2531 of the
// 9689 lines in a 70-second test). They are written for the first picker load and the first Bar
// load after startup or a layout change, and skipped after that: nothing is lost, it is the same
// text. Layouts_Hook decides per load; everything it calls runs on that thread.
std::atomic<unsigned> g_layoutsPublished{0};
std::atomic<unsigned> g_layoutDetailPicker{~0u}, g_layoutDetailBar{~0u};
thread_local bool g_layoutDetail = false;
#define WCSL_LAYOUT_TRACE(...)        \
    do {                              \
        if (Diag() && g_layoutDetail) \
            Wh_Log(__VA_ARGS__);      \
    } while (0)
unsigned long long Utc() {
    FILETIME stamp{};
    GetSystemTimePreciseAsFileTime(&stamp);
    return (static_cast<unsigned long long>(stamp.dwHighDateTime) << 32) |
           stamp.dwLowDateTime;
}

// Observation only. Preferences do not establish which transitions DWM uses.
bool Motion(unsigned gen) {
    BOOL client = FALSE;
    ANIMATIONINFO info{};
    info.cbSize = sizeof(info);
    const int ca =
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &client, 0)
            ? int(client != FALSE)
            : -1;
    const int mm =
        SystemParametersInfoW(SPI_GETANIMATION, sizeof(info), &info, 0)
            ? int(info.iMinAnimate != 0)
            : -1;
    WCSL_TRACE(L"MOTION103 gen=%u client=%d minmax=%d utc100ns=%llu", gen, ca,
               mm, Utc());
    return ca == 0 && mm == 0;
}

constexpr SIZE_T kSnapLayoutSize = 0x50;
constexpr SIZE_T kSnapZoneSize = 0x38;
// These two are this build's object sizes, and they are used as the stride for native vector
// arithmetic. A wrong stride is caught before anything is constructed: GetVectorCount refuses a
// byte span that does not divide by it, and the quadrant source must yield exactly four zones.
//
// The sizes below are what the temporary buffers are allocated with, and they are deliberately
// larger. The stride checks catch a size change only when the new size fails to divide the span
// evenly; a size that happens to divide it could reach a native constructor, and that constructor
// writes sizeof(the real object) bytes wherever it is pointed. Sizing the buffers for growth means
// the worst case is a wrong-looking layout that the geometry checks then reject, rather than a
// write past a stack buffer in Explorer. Growth beyond these would have to be extraordinary; if it
// ever happens the stride checks are what stop it.
constexpr SIZE_T kSnapLayoutSizeMax = 0x200;
constexpr SIZE_T kSnapZoneSizeMax = 0x100;
static_assert(kSnapLayoutSizeMax >= kSnapLayoutSize);
static_assert(kSnapZoneSizeMax >= kSnapZoneSize);
// v0.2.215: the geometry and zone-order experiment ladders are gone. Sixteen hard-coded
// prototype grids and a column-major reordering were how this mod found its geometry before
// layouts came from the user's store; the shipped values were 16 ("use kGrid") and 0
// ("keep the authored order"), and every zone now comes from g_grid in the authored order.
struct PrototypeGeometry {
    unsigned int column, row, columnSpan, rowSpan;
};
// Grid IDs are one-based and determine the picker and Assist order.
// v0.2.175: zones 1-9 then A-G (10-16). Native zone keys 10-16 become A-G.
constexpr SIZE_T kCapacity = 16;
static_assert(kCapacity < sizeof(unsigned) * 8);
// The Snap Bar keeps the Windows-tested range of up to nine zones. Larger
// grids are picker, maximize-hover and Assist only.
constexpr SIZE_T kBarCapacity = 9;
constexpr bool BarEligible(SIZE_T n) {
    return n >= 2 && n <= kBarCapacity;
}
// Active picker layouts (v0.2.209.9; eighteen before, twelve before that, six before that). The ceiling is not this
// constant: kMaxReasonableLayoutCount rejects a list of 32 or more, so with six native layouts
// at most 25 custom ones can survive, and card keys run 1-9, 0, A-Z for 36. What actually binds
// is picker height - PickerHeight_Hook adds kAdditionalLayoutRowHeight per extra row, two items
// per row on a standard screen and three on an ultrawide, so eighteen is nine rows at 1920 and
// six at 5120. Raise it further only against a measured flyout, never on arithmetic alone.
constexpr unsigned kActive = 24;
// Zone characters: 1-9, then A-G (lower case accepted on input).
constexpr unsigned ZoneId(wchar_t c) {
    return c >= L'1' && c <= L'9' ? unsigned(c - L'0')
           : c >= L'A' && c < L'A' + wchar_t(kCapacity - 9)
               ? unsigned(c - L'A') + 10
           : c >= L'a' && c < L'a' + wchar_t(kCapacity - 9)
               ? unsigned(c - L'a') + 10
               : 0;
}
constexpr wchar_t ZoneChar(unsigned id) {
    return id >= 1 && id <= 9            ? wchar_t(L'0' + id)
           : id >= 10 && id <= kCapacity ? wchar_t(L'A' + (id - 10))
                                         : L'?';
}
static_assert(ZoneId(L'G') == 16 && ZoneId(L'g') == 16 && ZoneId(L'H') == 0 &&
              ZoneId(L'0') == 0 && ZoneChar(10) == L'A' &&
              ZoneChar(16) == L'G');
struct Grid153 {
    unsigned columns{}, rows{}, count{};
    PrototypeGeometry zones[kCapacity]{};
    bool valid{};
};
template <SIZE_T Rows, SIZE_T Columns>
constexpr Grid153 BuildGrid(const unsigned (&cells)[Rows][Columns]) {
    Grid153 grid{};
    grid.columns = Columns;
    grid.rows = Rows;
    unsigned area[kCapacity]{};
    for (unsigned y = 0; y < Rows; ++y)
        for (unsigned x = 0; x < Columns; ++x) {
            const unsigned id = cells[y][x];
            if (!id || id > kCapacity)
                return {};
            if (id > grid.count)
                grid.count = id;
            auto& z = grid.zones[id - 1];
            if (!area[id - 1]++)
                z = {x, y, 1, 1};
            else {
                if (x < z.column)
                    return {};  // a filled rectangle starts at its upper left
                if (x >= z.column + z.columnSpan)
                    z.columnSpan = x - z.column + 1;
                z.rowSpan = y - z.row + 1;
            }
        }
    if (grid.count < 2)
        return {};
    for (unsigned i = 0; i < grid.count; ++i) {
        auto z = grid.zones[i];
        if (!area[i] || area[i] != z.columnSpan * z.rowSpan)
            return {};
    }
    grid.valid = true;
    return grid;
}
constexpr unsigned kCells[][4] = {{1, 2, 2, 3}, {1, 4, 4, 3}};
constexpr auto kGrid = BuildGrid(kCells);
static_assert(kGrid.valid,
              "Grid IDs must be contiguous, rectangular and start at 1");

// These three track g_grid and are reassigned by Publish161 on every store change; the
// initialisers only describe the state before the first layout list is published.
SIZE_T kPrototypeZoneCount = kGrid.count;
// Immutable layouts per mod load. Keep bounded storage separate
// from the active zone count. Validate before publication.
Grid153 Parse(const wchar_t* text) {
    if (!text)
        return {};
    unsigned cells[8][8]{}, x = 0, y = 0, width = 0, highest = 0;
    for (unsigned i = 0; i < 128; ++i) {
        const wchar_t c = text[i];
        if (c == L' ' || c == L'\t')
            continue;
        if (c == L'/' || !c) {
            if (!x || (width && x != width))
                return {};
            width = x;
            if (!c) {
                Grid153 result{};
                result.columns = width;
                result.rows = y + 1;
                result.count = highest;
                if (highest < 2)
                    return {};
                for (unsigned id = 1; id <= highest; ++id) {
                    unsigned l = width, r = 0, t = y + 1, b = 0, n = 0;
                    for (unsigned j = 0; j <= y; ++j)
                        for (unsigned k = 0; k < width; ++k)
                            if (cells[j][k] == id) {
                                if (k < l)
                                    l = k;
                                if (k + 1 > r)
                                    r = k + 1;
                                if (j < t)
                                    t = j;
                                b = j + 1;
                                ++n;
                            }
                    if (!n || n != (r - l) * (b - t))
                        return {};
                    result.zones[id - 1] = {l, t, r - l, b - t};
                }
                result.valid = true;
                return result;
            }
            if (++y >= 8)
                return {};
            x = 0;
        } else {
            const unsigned id = ZoneId(c);
            if (!id || x >= 8)
                return {};
            if (id > highest)
                highest = id;
            cells[y][x++] = id;
        }
    }
    return {};
}
Grid153 g_grid = kGrid;
Grid153 g_second{};
constexpr unsigned kExtras = kActive - 2;
struct Extras {
    Grid153 grids[kExtras]{};
    unsigned count = 0;
};
Extras g_extra{};
const Grid153& Additional159(unsigned slot) {
    // Slot 0 uses the original geometry helpers. Slot 1 is the saved second grid.
    return slot == 1 ? g_second : g_extra.grids[slot - 2];
}
struct Order160 {
    unsigned slots[kActive]{0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11,
                            12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23};
};
static_assert(kActive == 24, "Order160 initializer lists every slot");
Order160 g_order{};
bool g_enabled = true;
bool g_hide = false;
bool g_hideSuggestions = false;
bool Partial(const Grid153& grid, unsigned i) {
    if (i >= grid.count)
        return false;
    const auto z = grid.zones[i];
    const bool x = !z.column || z.column + z.columnSpan == grid.columns;
    const bool y = !z.row || z.row + z.rowSpan == grid.rows;
    return !(x && y) && z.columnSpan != grid.columns && z.rowSpan != grid.rows;
}
bool HasPartial158(const Grid153& grid) {
    for (unsigned i = 0; i < grid.count; ++i)
        if (Partial(grid, i))
            return true;
    return false;
}
Grid153 Secondary156(const Grid153& first, const Grid153& second) {
    if (!second.valid || second.count < 2 || second.count > kCapacity)
        return {};
    bool duplicate = first.count == second.count;
    for (unsigned i = 0; i < second.count; ++i) {
        const auto z = second.zones[i];
        bool same = false;
        for (unsigned j = 0; j < first.count; ++j) {
            const auto v = first.zones[j];
            if (z.column * first.columns == v.column * second.columns &&
                z.columnSpan * first.columns == v.columnSpan * second.columns &&
                z.row * first.rows == v.row * second.rows &&
                z.rowSpan * first.rows == v.rowSpan * second.rows)
                same = true;
        }
        duplicate = duplicate && same;
    }
    return duplicate ? Grid153{} : second;
}
unsigned int kPrototypeColumns = kGrid.columns;
unsigned int kPrototypeRows = kGrid.rows;
// Zone i of the primary layout. The caller is responsible for i < kPrototypeZoneCount;
// g_grid.zones is kCapacity long and zeroed, so an out-of-range id reads an empty zone
// rather than running off the end.
PrototypeGeometry GetPrototypeGeometry(unsigned int i) {
    return g_grid.zones[i];
}
bool PrototypeTilesGrid() {
    unsigned int occupied[8][8]{};
    if (!kPrototypeRows || !kPrototypeColumns || kPrototypeRows > 8 ||
        kPrototypeColumns > 8)
        return false;
    for (unsigned int i = 0; i < kPrototypeZoneCount; ++i) {
        auto g = GetPrototypeGeometry(i);
        if (!g.columnSpan || !g.rowSpan ||
            g.column + g.columnSpan > kPrototypeColumns ||
            g.row + g.rowSpan > kPrototypeRows)
            return false;
        for (unsigned int y = g.row; y < g.row + g.rowSpan; ++y)
            for (unsigned int x = g.column; x < g.column + g.columnSpan; ++x)
                if (++occupied[y][x] != 1)
                    return false;
    }
    for (unsigned int y = 0; y < kPrototypeRows; ++y)
        for (unsigned int x = 0; x < kPrototypeColumns; ++x)
            if (occupied[y][x] != 1)
                return false;
    return true;
}

bool PartialZone(unsigned int i) {
    if (i >= kPrototypeZoneCount)
        return false;
    auto z = GetPrototypeGeometry(i);
    const bool xEdge =
        z.column == 0 || z.column + z.columnSpan == kPrototypeColumns;
    const bool yEdge = z.row == 0 || z.row + z.rowSpan == kPrototypeRows;
    return !(xEdge && yEdge) && z.columnSpan != kPrototypeColumns &&
           z.rowSpan != kPrototypeRows;
}
// Enable only the audited default ordering. A native-only tiling needs no custom dispatch.
bool HasPartial154() {
    if (!PrototypeTilesGrid())
        return false;
    for (unsigned i = 0; i < kPrototypeZoneCount; ++i)
        if (PartialZone(i))
            return true;
    return false;
}
bool kReleaseGrid = HasPartial154();

constexpr bool kTraceActivation = true;
constexpr bool kTraceBarSelection = true;

constexpr bool kTraceShellGeometry = true;
constexpr bool kTraceShellClassification = true;
constexpr bool kTraceShellAssist = true;
// v0.2.15: geometry-matched guided session and independently switchable occupancy experiment.
constexpr bool kExperimentAllowCustomRegionZero = true;
constexpr bool kExperimentRecognizeCustomSnappedWindow = true;
constexpr bool kTraceCustomOccupancy = true;
constexpr bool kTraceShellCallers = true;
constexpr bool kTraceShellDragGetters = true;
// Read-only trace of the native drag arrangement response on the matching build.
constexpr bool kTraceArrangementResponse = true;
constexpr bool kTraceDragLifecycle = true;
// THE CORE MECHANISM, not a diagnostic. Windows decides a snap action for the window being
// dragged; for a custom zone that decision is always wrong, because the zone is not one Windows
// knows about. This substitutes it: the native action is cleared and the mod supplies the
// geometry instead. Without it there are no custom zones at all. The comment that stood here
// until v0.1.0 called this a diagnostic, left over from the experiment it grew out of, and was
// simply wrong about the most important flag in the file.
constexpr bool kExperimentArrangementSubstitution = true;
// Interior zones - those touching no screen edge - are released by the mod rather than by
// Windows, which has no action that expresses them.
constexpr bool kReleaseMiddleZones = true;
constexpr bool kTracePositionFailure = true;

constexpr bool kTraceShellGuidedStart = true;

constexpr SIZE_T kMaxReasonableLayoutCount = 32;
constexpr SIZE_T kMaxReasonableZoneCount = 16;

// One additional visible picker row requires 78 logical units on the tested
// build. get_PickerHeight returned the same native values at 100% and 150%
// display scaling, so this behaves as a logical/DIP-like layout value.
constexpr int kAdditionalLayoutRowHeight = 78;

struct RawVector {
    void* first;
    void* last;
    void* end;
};

thread_local bool g_inSnapBarLoad = false;
thread_local bool g_snapBarLayoutAppended = false;
thread_local unsigned int g_snapBarLayoutCalls = 0;
thread_local unsigned int g_snapBarDragDepth = 0;
thread_local unsigned int g_snapBarDragSequence = 0;
thread_local bool g_arrangementProbeActive = false;
thread_local bool g_arrangementSawBarHit = false;

thread_local SIZE_T g_flyoutLayoutsBefore = 0;
thread_local SIZE_T g_flyoutLayoutsAfter = 0;

// The picker exposes its combined LayoutsAndSuggestions collection as
// IVector<IInspectable>. Since the IVector<IInspectable>::get_Size symbol is
// generic, remember the exact vector pointer returned by this picker and only
// accept size queries for that object.
// Non-owning identities only; these pointers are never dereferenced.
thread_local void* g_pickerViewModel = nullptr;
thread_local void* g_layoutsAndSuggestionsVector = nullptr;
thread_local int g_layoutsAndSuggestionsCount = -1;

// The picker numbers its cards in the order SnapModel::Layouts() returned them, after the
// suggested app groups (see the access-key hook). Those numbers can only name our rows when the
// vector held our layouts and nothing else, which is true after a picker load in which Windows'
// own layouts were removed. Set by every picker load, read when the cards get their keys.
std::atomic<bool> g_pickerOursOnly{false};

std::atomic<bool> g_snapLayoutHookClaimed{false};

// -----------------------------------------------------------------------------
// Native SnapLayout.dll functions
// -----------------------------------------------------------------------------

using Layouts_t = RawVector*(__cdecl*)(void* thisPtr, RawVector* returnBuffer);
Layouts_t Layouts_Original = nullptr;
Layouts_t Suggested163_Original = nullptr;
std::atomic<ULONG_PTR> g_pickerCaller{0}, g_barSuggestions{0};

using EmplaceLayout_t = void*(__cdecl*)(void* vectorThis,
                                        const void* sourceLayout);
EmplaceLayout_t EmplaceLayout_Original = nullptr;

// Resolve-only native object-management functions. These signatures model
// the observed MSVC x64 ABI; constructor return value (this) is unused.
using CopyLayout_t = void(__cdecl*)(void* destination, const void* source);
CopyLayout_t CopyLayout_Original = nullptr;
using DestroyLayout_t = void(__cdecl*)(void* layout);
DestroyLayout_t DestroyLayout_Original = nullptr;
using MoveLayout162_t = void(__cdecl*)(void*, void*);
MoveLayout162_t MoveLayout162_Original = nullptr;
using Policy169_t = bool(__cdecl*)(void*, const void*);
Policy169_t Policy169_Original = nullptr;
std::atomic<ULONG_PTR> g_barCaller{0};
// Resolve-only. Never called and never hooked: each is a function the load-time search looks
// inside for a call the mod recognises. void, because nothing about their signatures is used.
void* SetUpGrid_Original = nullptr;
void* CardBindingsUpdate_Original = nullptr;
void* PickerGroupSuggestions_Original = nullptr;
void* BarGroupSuggestions_Original = nullptr;
std::atomic<bool> g_moveReady{false};
using AssignZones_t = void(__cdecl*)(void* vectorThis,
                                     void* first,
                                     SIZE_T count);
AssignZones_t AssignZones_Original = nullptr;

// Native constructor: (const std::wstring&, const Origin&, const Span&,
// GridUnitType). Pass references to the original native zone's subobjects
// rather than constructing an MSVC std::wstring in the mod's STL.
using ConstructZone_t = void(__cdecl*)(void* destination,
                                       const void* name,
                                       const void* origin,
                                       const void* span,
                                       int gridUnitType);
ConstructZone_t ConstructZone_Original = nullptr;
using DestroyZone_t = void(__cdecl*)(void* zone);
DestroyZone_t DestroyZone_Original = nullptr;

// The picker's own height, in XAML DIPs, through the view model's property getter. The value is
// read and adjusted in place; the HRESULT and the native object are left alone.
using PickerHeight_t = HRESULT(__cdecl*)(void* thisPtr, int* value);
PickerHeight_t PickerHeight_Original = nullptr;

using LayoutsAndSuggestions_t = HRESULT(__cdecl*)(void* thisPtr, void** value);
LayoutsAndSuggestions_t LayoutsAndSuggestions_Original = nullptr;

using InspectableVectorSize_t = HRESULT(__cdecl*)(void* thisPtr,
                                                  unsigned int* value);
InspectableVectorSize_t InspectableVectorSize_Original = nullptr;

// The first double is unnamed in the symbol. v0.2.209.3 logged it and v0.2.209.4 confirms from
// a capture: it is the DPI scale, 1.000 at 100% and 1.500 at 150%. Not a width.
using SnapBarLoadLayouts_t = void(__cdecl*)(void* thisPtr,
                                            double scale,
                                            int options,
                                            bool flag);
SnapBarLoadLayouts_t SnapBarLoadLayouts_Original = nullptr;

// Diagnostic-only hooks. C++ references are passed as pointers on x64;
// do not dereference the private WinRT or native argument objects.
using SnapBarDrag_t = void(__cdecl*)(void*, const void*);
SnapBarDrag_t SnapBarDrag_Original = nullptr;
SnapBarDrag_t SnapBarHostDrag_Original = nullptr;
using SnapBarHitTest_t = void(__cdecl*)(void*,
                                        const void*,
                                        const void*,
                                        const void*);
SnapBarHitTest_t SnapBarHitTest_Original = nullptr;
using SnapBarClearHover_t = void(__cdecl*)(void*);
SnapBarClearHover_t SnapBarClearHover_Original = nullptr;

// MSVC x64: nontrivial by-value vector argument is passed indirectly.
// Forward the exact native argument; do not copy, destroy or retain it.
using ActivateZone_t = void(__cdecl*)(void*,
                                      unsigned long long,
                                      const void*,
                                      void*);
ActivateZone_t ActivateZone_Original = nullptr;
// Member function with nontrivial return: this, hidden return storage, refs.
using TryGetZoneButton_t = void*(__cdecl*)(void*,
                                           void*,
                                           const void*,
                                           const void*);
TryGetZoneButton_t TryGetZoneButton_Original = nullptr;

struct TraceRect {
    float x, y, width, height;
};
struct TracePoint {
    float x, y;
};
static_assert(sizeof(TraceRect) == 16);
static_assert(sizeof(TracePoint) == 8);

bool TraceRead(const void* address, void* dest, SIZE_T length) {
    SIZE_T read = 0;
    return address &&
           ReadProcessMemory(GetCurrentProcess(), address, dest, length,
                             &read) &&
           read == length;
}
// v0.2.216: the compatibility model.
//
// Every coupling to a Windows binary belongs to exactly one capability: a symbol it names, or a
// code site found inside such a symbol's function (see "How the mod finds the native code").
// What a capability adds is that a missing coupling is never SILENT. Without them the mod would
// load, verify nothing to the user, and quietly do a fraction of its job.
//
// Two capabilities are CORE. Without them the mod has nothing to offer, so it switches itself
// off in Explorer - no layouts injected, no built-ins hidden, Windows behaves exactly as if the
// mod were disabled - instead of leaving a half-working picker the user would have to debug.
// The editor still runs, so the layouts stay editable and the reason stays readable.
//
// The rest degrade: the feature goes, the mod stays, and the capability word says which.
enum Capability : unsigned {
    kCapLayouts =
        1u
        << 0,  // CORE - the native layout vector parses and takes our layouts
    kCapDragZones =
        1u << 1,  // CORE - custom zone preview and placement during a drag
    kCapHideBuiltIns =
        1u << 2,  // Compact162: Windows' own six layouts can be removed
    kCapBarCards = 1u << 3,  // CARD166: which Snap Bar card the pointer is over
    kCapCardKeys =
        1u << 4,  // picker access keys 10-36, and right-click to edit
    kCapZoneKeys = 1u << 5,     // zone keys 10-16 shown as A-G
    kCapSuggestions = 1u << 6,  // "hide suggested groups" can take effect
    kCapPickerOrder = 1u << 7,  // picker load attribution
    kCapBarOrder = 1u << 8,     // Snap Bar load attribution
    kCapOccupancy = 1u << 9,  // Snap Assist skips zones that are already filled
    kCapSnapGroups =
        1u << 10,  // the drop commit: upgrade button and native snap groups
    kCapCallerIdentity =
        1u << 11,  // v0.2.217: which function a return address came from
    kCapDropObserver =
        1u
        << 12,  // the low-level hooks that detect a drag release are installed
};
constexpr unsigned kCapCore = kCapLayouts | kCapDragZones;
constexpr unsigned kCapAll = (1u << 13) - 1u;
// Granted and evaluated are separate: a capability nobody has looked at yet is not a failure.
// Both modules report late (SnapLayout.dll loads on first use), so the core test has to be
// "checked and denied", never "not yet granted".
std::atomic<unsigned> g_caps{0};
std::atomic<unsigned> g_capsChecked{0};
const wchar_t* CapName(unsigned bit) {
    switch (bit) {
        case kCapLayouts:
            return L"layouts";
        case kCapDragZones:
            return L"drag-zones";
        case kCapHideBuiltIns:
            return L"hide-built-ins";
        case kCapBarCards:
            return L"bar-cards";
        case kCapCardKeys:
            return L"card-keys";
        case kCapZoneKeys:
            return L"zone-keys";
        case kCapSuggestions:
            return L"suggestions";
        case kCapPickerOrder:
            return L"picker-order";
        case kCapBarOrder:
            return L"bar-order";
        case kCapOccupancy:
            return L"occupancy";
        case kCapSnapGroups:
            return L"snap-groups";
        case kCapCallerIdentity:
            return L"caller-identity";
        case kCapDropObserver:
            return L"drop-observer";
        default:
            return L"?";
    }
}
// v0.2.216: Explorer owns the verdict; the editor process shows it. Two words, because
// "not granted" and "not looked at" mean different things and the editor must not report a
// capability as broken when SnapLayout.dll has simply not loaded yet.
void PublishCaps() {
    static std::atomic<unsigned> last{~0u};
    const unsigned caps = g_caps.load(), checked = g_capsChecked.load();
    const unsigned word = (checked << 16) | (caps & 0xFFFFu);
    if (last.exchange(word) == word)
        return;
    Wh_SetIntValue(L"Compat216", int(word));
}
// Records one capability's verdict, and logs only when the verdict is new. Called on every
// append for kCapLayouts, so the unchanged case must cost nothing beyond two atomic loads.
//
// A GRANT IS STICKY. If the structure parsed once it parses; a later failure is far more
// likely to be an empty or filtered vector than a binary that changed under us, and turning
// the mod off on a working build is a worse failure than any it is meant to catch.
void ReportCap(unsigned bit, bool granted) {
    const unsigned checked = g_capsChecked.load(), caps = g_caps.load();
    if ((checked & bit) && (((caps & bit) != 0) == granted || (caps & bit)))
        return;
    if (granted)
        g_caps.fetch_or(bit);
    else
        g_caps.fetch_and(~bit);
    g_capsChecked.fetch_or(bit);
    Wh_Log(L"COMPAT216 %s=%d", CapName(bit), int(granted));
    PublishCaps();
}
// A mis-parse of the native layout vector. Two in a row denies the core capability; one does
// not, because a single filtered or empty vector is not evidence that the structure changed.
// The counter resets on any successful parse, so this never accumulates across a long session.
constexpr unsigned kLayoutParseEvidence = 2;
std::atomic<unsigned> g_layoutParseFails{0};
void LayoutParseFailed() {
    if (g_caps.load() & kCapLayouts)
        return;  // already proven good; a grant is sticky
    const unsigned n = g_layoutParseFails.fetch_add(1) + 1;
    Wh_Log(L"COMPAT216 layout parse failed %u/%u", n, kLayoutParseEvidence);
    if (n >= kLayoutParseEvidence)
        ReportCap(kCapLayouts, false);
}
// True once a CORE capability has been evaluated and failed. Not "not yet granted": during
// startup neither module has reported and the mod must behave normally until one of them does.
// Says so once per session - the caller is on the picker's hot path and must not log per call.
bool CoreDenied() {
    const bool denied = (g_capsChecked.load() & kCapCore & ~g_caps.load()) != 0;
    static std::atomic<bool> said{false};
    if (denied && !said.exchange(true))
        Wh_Log(
            L"COMPAT216 core capability unavailable: injecting nothing on this build");
    return denied;
}
// v0.2.221: Explorer cannot always read the mouse button.
//
// Dragging an ELEVATED window (Windhawk's own editor, Task Manager, an admin terminal) made the
// mod fall back to native snapping, which cannot place an interior zone. The capture that found
// it is unambiguous: across 31 consecutive samples of one drag, GetCursorPos returned 31
// distinct moving points while GetAsyncKeyState(VK_LBUTTON) returned 0 every time. Explorer runs
// at medium integrity; a higher-integrity window owning the input blocks the key-state read but
// not the cursor read. Dragging Notepad in the same session reported the button down 27 times.
//
// So a zero from GetAsyncKeyState means "up" OR "not allowed to know", and the two had been
// treated as the same thing. Two separate consequences, and the second is the worse one:
//   - checks that require the button DOWN fail closed - the mod does nothing. The visible bug.
//   - checks that require modifiers UP fail OPEN - Ctrl, Shift, Escape and Win all read as
//     released, so vetoes meant to stop a placement silently pass.
//
// The window manager still answers a question that is not about input state: is this thread in
// a move/size modal loop? That is exactly "a drag is in progress", it comes from USER32 rather
// than from the input queue, and it needs no privilege over the other process.
bool MoveLoopActive(DWORD tid, DWORD* flagsOut = nullptr) {
    GUITHREADINFO info{};
    info.cbSize = sizeof(info);
    if (!tid || !GetGUIThreadInfo(tid, &info))
        return false;
    if (flagsOut)
        *flagsOut = info.flags;
    return (info.flags & GUI_INMOVESIZE) != 0;
}
// A build fingerprint that does not need version.lib: the PE timestamp and image size together
// identify a build exactly, and both are already mapped. Logged so a bug report from another
// Windows build can be matched against the RVAs this source was verified on.
void LogModuleBuild(const wchar_t* name, HMODULE module) {
    if (!module)
        return;
    IMAGE_DOS_HEADER dos{};
    if (!TraceRead(module, &dos, sizeof(dos)) ||
        dos.e_magic != IMAGE_DOS_SIGNATURE)
        return;
    IMAGE_NT_HEADERS nt{};
    if (!TraceRead(reinterpret_cast<const BYTE*>(module) + dos.e_lfanew, &nt,
                   sizeof(nt)) ||
        nt.Signature != IMAGE_NT_SIGNATURE)
        return;
    Wh_Log(L"COMPAT216 module=%s timestamp=0x%08lX size=0x%lX", name,
           static_cast<unsigned long>(nt.FileHeader.TimeDateStamp),
           static_cast<unsigned long>(nt.OptionalHeader.SizeOfImage));
}
// How the mod finds the native code it depends on.
//
// Nothing is located by a fixed address. A fixed RVA breaks whenever anything earlier in the DLL
// changes size, which is nearly every Windows update, and a rel32 operand inside a pattern breaks
// even when the instruction survives, because it encodes the distance to a callee that also moved.
// Both are facts about one build rather than about how the shell behaves.
//
// Instead every site is anchored on a FUNCTION that the DLL's own public symbol names, and is
// found by searching that function's .pdata range for an instruction sequence with every relative
// operand wildcarded. What has to stay true is only that the function still contains the sequence
// the mod depends on, which survives an update that merely moves code. When Windows changes the
// sequence itself the search finds nothing, and the feature that needed it switches off.
//
// A match must be UNIQUE within the function. A pattern that occurs twice anchors nothing, and
// treating a coincidence as confirmation is worse than failing.
//
// The same search gives the return addresses the hooks recognise their callers by: a hook that
// must know "was I called from AdvanceGuidedSnapAssist?" compares its return address with the one
// found here at load time, exactly, instead of with a constant.
//
// Offline evidence for all of this: tests/site010offline replays the searches against Microsoft's
// own builds of both DLLs and compares the code around every match with the current build.
constexpr unsigned short kAnyByte = 0x100;
// A site that is a direct CALL can be named by WHERE IT GOES instead of by more bytes around it.
// That is a stronger anchor than length: the landing address is the function the mod already
// resolved by symbol, so it survives a rebuild that moves instructions, and it involves no stack
// offsets or source line numbers - lengthening assist-trigger far enough to be unique would have
// had to include a line number passed to Windows' error handler, which is exactly the kind of
// incidental byte that changes for unrelated reasons.
constexpr SIZE_T kNoCall = SIZE_T(-1);

// Everything from here to the end of FunctionRange reads x64 unwind tables, and the byte
// patterns it serves are x64 machine code, so there is nothing for it to find anywhere else.
// On another architecture it reports no range rather than being absent: every site then logs
// norange, the capabilities that need a site are denied, and the mod behaves as it does on an
// unrecognised Windows build.

// An x64 RUNTIME_FUNCTION, read by its layout: three RVAs. The SDK's struct is per architecture
// (ARM64's is two DWORDs with no EndAddress), so naming its members would not compile there.
// Where RUNTIME_FUNCTION is not this layout, ReadEntry reports nothing.
struct X64Entry {
    DWORD begin = 0, end = 0, unwind = 0;
};
constexpr bool kX64Unwind = sizeof(RUNTIME_FUNCTION) == sizeof(X64Entry);
bool ReadEntry(const void* entry, X64Entry* out) {
    if (!kX64Unwind || !entry)
        return false;
    memcpy(out, entry, sizeof(*out));
    return true;
}

// True when a RUNTIME_FUNCTION is a continuation of the function starting at primaryBegin.
// A PGO build splits a function into fragments whose UNWIND_INFO carries UNW_FLAG_CHAININFO
// and points back at the primary entry; an unrelated function that merely happens to sit at
// the next byte does not. Adjacency alone would absorb that neighbour, so it is not enough.
bool ChainsTo(const void* entry, DWORD64 imageBase, DWORD primaryBegin) {
    X64Entry e;
    if (!ReadEntry(entry, &e))
        return false;
    const DWORD unwindRva = e.unwind;
    if (!unwindRva)
        return false;
    const BYTE* info = reinterpret_cast<const BYTE*>(imageBase) + unwindRva;
    BYTE head[4]{};
    if (!TraceRead(info, head, sizeof(head)))
        return false;
    const BYTE flags = BYTE(head[0] >> 3);
    if (!(flags & 0x4))
        return false;  // UNW_FLAG_CHAININFO
    const BYTE codes = head[2];
    const SIZE_T chainAt = 4 + SIZE_T((codes + 1) & ~1) * 2;
    DWORD chained[3]{};
    if (!TraceRead(info + chainAt, chained, sizeof(chained)))
        return false;
    return chained[0] == primaryBegin;
}

// The address range of a function, following fragments that a PGO build may have split it into.
// Fragments are adjacent AND chain back to the primary; both are required. Bounded both ways.
bool FunctionRange(const void* fn, const BYTE** beginOut, const BYTE** endOut) {
    if (!fn)
        return false;
    DWORD64 imageBase = 0;
    X64Entry entry;
    if (!ReadEntry(RtlLookupFunctionEntry(reinterpret_cast<DWORD64>(fn),
                                          &imageBase, nullptr),
                   &entry) ||
        !imageBase)
        return false;
    const BYTE* begin = reinterpret_cast<const BYTE*>(imageBase) + entry.begin;
    const BYTE* end = reinterpret_cast<const BYTE*>(imageBase) + entry.end;
    if (end <= begin)
        return false;
    for (unsigned hop = 0; hop < 8; ++hop) {
        DWORD64 nextBase = 0;
        const auto* next = RtlLookupFunctionEntry(
            reinterpret_cast<DWORD64>(end), &nextBase, nullptr);
        X64Entry nextEntry;
        if (!ReadEntry(next, &nextEntry) || nextBase != imageBase)
            break;
        const BYTE* nextBegin =
            reinterpret_cast<const BYTE*>(imageBase) + nextEntry.begin;
        const BYTE* nextEnd =
            reinterpret_cast<const BYTE*>(imageBase) + nextEntry.end;
        if (nextBegin != end || nextEnd <= nextBegin)
            break;
        if (!ChainsTo(next, imageBase, entry.begin))
            break;
        end = nextEnd;
    }
    if (SIZE_T(end - begin) > 0x20000)
        return false;  // not a function; refuse rather than scan it
    *beginOut = begin;
    *endOut = end;
    return true;
}

// How a pattern fared inside the function its symbol resolves to. A bare yes/no cannot say
// why a pattern failed, and absent and ambiguous call for opposite repairs: absent means the
// bytes moved, ambiguous means the pattern is too short to name one site. The capture has to
// distinguish them or it cannot be acted on.
enum SiteFit {
    kSiteNoRange = 0,
    kSiteAbsent = 1,
    kSiteAmbiguous = 2,
    kSiteUnique = 3
};

// offsetOut receives the offset from the function's start, which is what a later version can
// publish instead of an RVA; beginOut receives the function's start, so the caller can check
// the offset against the address the fixed-RVA table uses. hitsOut counts every match, so an
// ambiguous pattern reports how far off being unique it is.
SiteFit SiteInFunction(const void* fn,
                       const unsigned short* sig,
                       SIZE_T length,
                       SIZE_T* offsetOut,
                       const BYTE** beginOut = nullptr,
                       SIZE_T* hitsOut = nullptr,
                       const void* callee = nullptr,
                       SIZE_T callAt = kNoCall) {
    const BYTE* begin = nullptr;
    const BYTE* end = nullptr;
    // A site that asks for a landing address and cannot be given one reports no range rather
    // than falling back to the bytes alone: a match that is unique by chance is not evidence.
    if (callAt != kNoCall &&
        (!callee || callAt + 5 > length || sig[callAt] != 0xE8))
        return kSiteNoRange;
    if (!sig || !length || length > 64 || !FunctionRange(fn, &begin, &end))
        return kSiteNoRange;
    if (beginOut)
        *beginOut = begin;
    const SIZE_T span = SIZE_T(end - begin);
    if (span < length)
        return kSiteNoRange;
    std::vector<BYTE> body(span);
    if (!TraceRead(begin, body.data(), span))
        return kSiteNoRange;
    SIZE_T first = 0, hits = 0;
    for (SIZE_T i = 0; i + length <= span; ++i) {
        SIZE_T k = 0;
        while (k < length &&
               (sig[k] > 0xFF || body[i + k] == static_cast<BYTE>(sig[k])))
            ++k;
        if (k != length)
            continue;
        if (callAt != kNoCall) {
            // rel32 is measured from the end of the five-byte instruction
            INT32 rel = 0;
            memcpy(&rel, &body[i + callAt + 1], sizeof(rel));
            const ULONG_PTR dest = reinterpret_cast<ULONG_PTR>(begin) + i +
                                   callAt + 5 + ULONG_PTR(LONG_PTR(rel));
            if (dest != reinterpret_cast<ULONG_PTR>(callee))
                continue;  // a call, but not that one
        }
        if (!hits)
            first = i;
        ++hits;
    }
    if (hitsOut)
        *hitsOut = hits;
    if (!hits)
        return kSiteAbsent;
    if (offsetOut)
        *offsetOut = first;
    return hits == 1 ? kSiteUnique : kSiteAmbiguous;
}
const unsigned short sigValidation[] = {
    0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0x8B,    0xC8,
    0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0x84,    0xC0,
    0x0F, 0x84,     kAnyByte, kAnyByte, kAnyByte, kAnyByte};
const unsigned short sigTrigger[] = {0x49,     0x8B,     0xCF,     0xE8,
                                     kAnyByte, kAnyByte, kAnyByte, kAnyByte};
const unsigned short sigAdvanceAdjust[] = {0x4C, 0x8D, 0x7F, 0xD8};
const unsigned short sigEventAdjust[] = {0x48, 0x8D, 0x4B, 0x28};
// IsSnappedWindow: the view call and the decision that follows it are adjacent, so they are
// one sequence here. Checked separately they were two bare CALLs, which anchor nothing.
// expectedOccHwnd, a third bare CALL in the same function, is dropped for the same reason.
const unsigned short sigOccCall[] = {
    0xE8,     kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0x8B, 0xC8, 0xE8,
    kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0x84,     0xC0, 0x74, kAnyByte};
const unsigned short sigEnd[] = {0x48, 0x8B, 0xC4, 0x4C, 0x89,
                                 0x40, 0x18, 0x89, 0x50, 0x10};
const unsigned short sigBarCall[] = {0x48,     0x8B,     0xCE,     0xE8,
                                     kAnyByte, kAnyByte, kAnyByte, kAnyByte};
const unsigned short sigInitialId[] = {0x48, 0x63, 0xD6};
const unsigned short sigZOrderId[] = {0x48, 0x63, 0xF2, 0x49, 0x63, 0xC8};
const unsigned short sigArrAction[] = {0x89, 0x46, 0x10, 0x83,
                                       0xF8, 0x01, 0x75, kAnyByte};
const unsigned short sigArrTarget[] = {0x89, 0x46, 0x14, 0xF3, 0x0F,
                                       0x2C, 0xC3, 0x89, 0x46, 0x18};
const unsigned short sigArrBoundary[] = {0x89, 0x46, 0x28, 0xF3, 0x0F,
                                         0x2C, 0xC3, 0x89, 0x46, 0x2C};
const unsigned short sigArrDispatch[] = {
    0x48, 0x8D, 0x57,     0x10,     0x48,     0x8B,
    0xCE, 0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte};
const unsigned short sigArrHit[] = {0xE8, kAnyByte, kAnyByte, kAnyByte,
                                    kAnyByte};
const unsigned short sigControlTest[] = {
    0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0x84, 0xC0, 0x74, kAnyByte};
const unsigned short sigControlDelay[] = {
    0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0xC7, 0x46,
    0x38, 0xFA,     0x00,     0x00,     0x00,     0xEB, kAnyByte};
const unsigned short sigControlStore[] = {0x48, 0x89, 0x46, 0x40,
                                          0x48, 0x8D, 0x54, 0x24};
const unsigned short sigLifeEnd[] = {0x40, 0x53, 0x48, 0x83, 0xEC,
                                     0x20, 0x48, 0x8B, 0xD9};
const unsigned short sigLifeReset[] = {0x0F, 0xBF, 0x42, 0x0A,
                                       0x66, 0x0F, 0x6E, 0xC8};
const unsigned short sigLifeShellReset[] = {0x40, 0x53, 0x48, 0x83, 0xEC,
                                            0x20, 0x48, 0x83, 0xB9};
const unsigned short sigLifeDrag[] = {0x41, 0x83, 0x78, 0x08, 0x02, 0x49,
                                      0x8B, 0xF0, 0x49, 0x8B, 0x28};
const unsigned short sigLifeEvent[] = {0x4D, 0x8B, 0xF0, 0x48, 0x8B,
                                       0xD9, 0x4D, 0x8D, 0x60, 0x10,
                                       0x4D, 0x8D, 0x68, 0x08};
// Caller-identity sites. Each pattern ENDS at the return address of the call it names, so the
// return address a hook will see is match + pattern length.
//
// A direct call is named by where it lands: one E8 whose target is the hooked function's own
// resolved start, inside the function that makes the call. No surrounding bytes are needed, and
// any update that keeps the call keeps the site.
const unsigned short sigCallOnly[] = {0xE8, kAnyByte, kAnyByte, kAnyByte,
                                      kAnyByte};
// A call through a vtable lands on the CFG dispatch thunk instead, so it cannot be named by its
// target. These are named by the vtable slot they load, which belongs to the interface, not to
// one build. SnapWindowWithGuidedSnapAssist: slot 6 (+0x30) is StartGuidedSnapAssist, slot 3
// (+0x18) of IPriviledgedPositioner is SnapWindow.
const unsigned short sigGuidedStartCall[] = {
    0x48, 0x8B, 0x01,     0x48,     0x8B,     0x40,
    0x30, 0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte};
const unsigned short sigGuidedWindowCall[] = {
    0x48, 0x8B, 0x01,     0x48,     0x8B,     0x40,
    0x18, 0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte};
// CShellSnapComponent::SnapWindow calling the privileged ShellSetWindowPos through r10.
const unsigned short sigServiceCall[] = {0x48,     0x8B,     0xD6,    0x49,
                                         0x8B,     0xC2,     0xE8,    kAnyByte,
                                         kAnyByte, kAnyByte, kAnyByte};
// HandleHotkey calling SnapWindow for a keyboard snap.
const unsigned short sigHotkeyCall[] = {
    0x49, 0x8B, 0x4E, 0x10, 0x48,     0x8B,     0x01,     0x45,    0x33,
    0xC9, 0x4C, 0x8D, 0x45, 0xE0,     0x48,     0x8B,     0xD6,    0x48,
    0x8B, 0x40, 0x18, 0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte};
// The native SnapWindows dispatcher loop. It lives in a lambda whose mangled name embeds a
// compiler hash, so no symbol names it on another build; it is recognised at the return address
// instead. The 29 fixed bytes are unique in .text on all seven builds tested offline.
const unsigned short sigBatchCall[] = {
    0x41, 0x83, 0xE0,     0x04,     0x41,     0x83,    0xC0, 0x04, 0x44,
    0x89, 0x44, 0x24,     0x20,     0x4C,     0x8D,    0x4C, 0x24, 0x30,
    0x4C, 0x8B, 0xC6,     0x48,     0x8B,     0xCB,    0x48, 0x8B, 0x40,
    0x38, 0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte};
// DesktopSnapLayoutManager::SnapWindow copying the zones out of its array_view<Rect>: the data
// pointer and the count, and the count shifted by 4, which is 16-byte elements.
const unsigned short sigDropArrayCopy[] = {0x48, 0x8B, 0x1F, 0x8B, 0x7F,
                                           0x08, 0x48, 0xC1, 0xE7, 0x04};
// SnapLayout.dll. FillInHitTestDataForZoneButton asks GetRectForZone for every zone of the card
// under the pointer: for each OTHER zone the result is read straight back into rdx, for the CHOSEN
// zone it is stored. A third call, for the card itself, does neither.
const unsigned short sigCardOther[] = {
    0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0x48, 0x8B, 0x55, kAnyByte};
const unsigned short sigCardChosen[] = {
    0xE8, kAnyByte, kAnyByte, kAnyByte, kAnyByte, 0x48, 0x89, 0x45, kAnyByte};
// SnapBarViewModel::LoadLayouts calls SnapModel::Layouts twice. The bar's own load is the one
// followed by a nop; the other reads the result at once. The policy check that consumes the list
// is the one call to IsLayoutAllowedByPolicy, whose answer is tested immediately.
const unsigned short sigBarLayouts[] = {0xE8,     kAnyByte, kAnyByte,
                                        kAnyByte, kAnyByte, 0x90};
const unsigned short sigBarPolicy[] = {0xE8,     kAnyByte, kAnyByte, kAnyByte,
                                       kAnyByte, 0x84,     0xC0};
// True when the bytes that END at `at` match the pattern. For a return address this asks "was the
// instruction just before it this call?", which needs no search and no address of ours.
bool EndsWith(const void* at, const unsigned short* sig, SIZE_T length) {
    if (!at || !sig || !length || length > 64)
        return false;
    BYTE bytes[64]{};
    const auto* start = static_cast<const BYTE*>(at) - length;
    if (!TraceRead(start, bytes, length))
        return false;
    for (SIZE_T i = 0; i < length; ++i)
        if (sig[i] <= 0xFF && bytes[i] != static_cast<BYTE>(sig[i]))
            return false;
    return true;
}
// A function split across fragments (PGO does this) is reached through a chained unwind info,
// whose BeginAddress is the fragment's, not the function's. Walk the chain to the primary.
ULONG_PTR ContainingFunction(const void* address) {
    DWORD64 imageBase = 0;
    X64Entry fn;
    if (!ReadEntry(RtlLookupFunctionEntry(reinterpret_cast<DWORD64>(address),
                                          &imageBase, nullptr),
                   &fn) ||
        !imageBase)
        return 0;
    for (unsigned hop = 0; hop < 8; ++hop) {
        // UNWIND_INFO: Version:3|Flags:5, SizeOfProlog, CountOfCodes, Frame. UNW_FLAG_CHAININFO
        // (0x4) means a RUNTIME_FUNCTION for the primary follows the (padded) unwind codes.
        // The third RVA is what mingw calls UnwindData and MSVC UnwindInfoAddress.
        const auto* info = reinterpret_cast<const BYTE*>(imageBase + fn.unwind);
        BYTE header[4]{};
        if (!TraceRead(info, header, sizeof(header)))
            return 0;
        if (!((header[0] >> 3) & 0x4))
            break;
        // A local copy, never a function-local static: two threads walking a chain at once
        // overwrote each other's entry when it was one.
        X64Entry chained;
        const SIZE_T codes = ((SIZE_T(header[2]) + 1) & ~SIZE_T(1)) * 2;
        if (!TraceRead(info + 4 + codes, &chained, sizeof(chained)))
            return 0;
        fn = chained;
    }
    return ULONG_PTR(imageBase) + fn.begin;
}
// The functions the identity sites are searched in. Snapshotted from the resolved symbols before
// any hook is set, because Windhawk repoints a hooked *_Original at a trampoline once hooks are
// applied and a trampoline is not in the module's .pdata. Each snapshot is then checked against
// the exception directory: if it is not a function start in this module, the snapshot is wrong
// and caller identity is unavailable rather than quietly mismatching.
struct CallerFns {
    ULONG_PTR isSnapped = 0, snapWindow = 0, guidedSnap = 0, trigger = 0,
              assistTriggered = 0, advance = 0, determineRegion = 0,
              arrangementEvent = 0, hotkey = 0;
};
CallerFns g_fn;
// The return addresses the hooks recognise, found once at load by SiteInFunction. Zero means the
// site was not found uniquely on this build, and a zero site never matches. Written before
// g_identityReady is published and never again.
struct CallerSites {
    ULONG_PTR determineView = 0, viewWindow = 0, validFromSnapped = 0,
              validFromAssist = 0, assistFromAdvance = 0, assistFromTrigger = 0,
              activeFromEvent = 0, regionFromMonitor = 0, guidedStart = 0,
              guidedWindow = 0, serviceFromWindow = 0, hotkeyWindow = 0;
};
CallerSites g_ret;
std::atomic<bool> g_identityReady{false};
// Exact identity: the return address is the one found for that call at load time.
bool ShellCaller(const void* caller, ULONG_PTR site) {
    return caller && site && g_identityReady.load() &&
           reinterpret_cast<ULONG_PTR>(caller) == site;
}
// The return address of the one call that `sig` names inside `fn`, or 0 when the call is absent
// or ambiguous, or when `fn` is not a function start in its module (a hook trampoline would not
// be, so a pointer taken too late fails here instead of searching the wrong bytes). returnAt is
// where the return address falls inside the match: the pattern length when the pattern ends at
// the call, callAt + 5 when it goes on to name the instruction after it.
ULONG_PTR FindReturnSite(const wchar_t* name,
                         const void* fn,
                         const unsigned short* sig,
                         SIZE_T length,
                         const void* callee,
                         SIZE_T callAt,
                         SIZE_T returnAt) {
    SIZE_T offset = 0, hits = 0;
    const BYTE* begin = nullptr;
    SiteFit fit = kSiteNoRange;
    if (fn && ContainingFunction(fn) == reinterpret_cast<ULONG_PTR>(fn))
        fit = SiteInFunction(fn, sig, length, &offset, &begin, &hits, callee,
                             callAt);
    Wh_Log(L"SITE015 %s fit=%d hits=%zu offset=0x%zX", name, int(fit), hits,
           offset);
    return fit == kSiteUnique && begin
               ? reinterpret_cast<ULONG_PTR>(begin) + offset + returnAt
               : 0;
}
// True when section `name` of the loaded image contains `data`. The bounds come from the image's
// own section table, so the scan stays inside memory the loader mapped.
bool SectionContains(HMODULE module,
                     const char* name,
                     const void* data,
                     SIZE_T length) {
    if (!module || !name || !data || !length)
        return false;
    const auto* base = reinterpret_cast<const BYTE*>(module);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE)
        return false;
    const auto* nt =
        reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE)
        return false;
    const auto* section = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section) {
        if (std::strncmp(reinterpret_cast<const char*>(section->Name), name,
                         IMAGE_SIZEOF_SHORT_NAME) != 0)
            continue;
        const BYTE* first = base + section->VirtualAddress;
        const SIZE_T size = section->Misc.VirtualSize;
        const BYTE lead = *static_cast<const BYTE*>(data);
        for (SIZE_T at = 0; at + length <= size;) {
            const void* hit =
                std::memchr(first + at, lead, size - length + 1 - at);
            if (!hit)
                break;
            at = SIZE_T(static_cast<const BYTE*>(hit) - first);
            if (std::memcmp(first + at, data, length) == 0)
                return true;
            ++at;
        }
        return false;
    }
    return false;
}

// Query-local geometry observation only. No shell references survive a call.
struct Card166 {
    TraceRect target{}, others[kCapacity - 1]{};
    unsigned hits = 0, count = 0;
    bool selected = false, bad = false;
};
thread_local Card166* g_card = nullptr;
thread_local Card166* g_fill = nullptr;
struct CardScope {
    Card166*& ref;
    Card166* saved;
    CardScope(Card166*& r, Card166* now) : ref(r), saved(r) { ref = now; }
    ~CardScope() { ref = saved; }
};
using ZoneRect166_t = void*(__cdecl*)(void*, void*, const void*);
ZoneRect166_t ZoneRect166_Original = nullptr;
// Non-zero once both GetRectForZone calls in FillInHitTestDataForZoneButton were found. Holds the
// SnapLayout.dll base, because a few consumers only ask "is the card evidence available".
std::atomic<ULONG_PTR> g_image{0};
// FillInHitTestDataForZoneButton calls GetRectForZone three times. Two of them matter: one for
// each OTHER zone of the card under the pointer (its result is read back into rdx), and one for
// the CHOSEN zone (its result is stored). These are their return addresses, found at load time.
std::atomic<ULONG_PTR> g_cardOtherReturn{0}, g_cardChosenReturn{0};
void Collect(Card166& card,
             ULONG_PTR caller,
             const void* result,
             const void* out) {
    const ULONG_PTR other = g_cardOtherReturn.load(),
                    chosen = g_cardChosenReturn.load();
    if (!other || !chosen || (caller != other && caller != chosen))
        return;
    if (card.bad || card.selected || result != out || !out) {
        card.bad = true;
        return;
    }
    const bool target = caller == chosen;
    if (!target && card.count >= kCapacity - 1) {
        card.bad = true;
        return;
    }
    TraceRect rect{};
    if (!TraceRead(out, &rect, sizeof(rect))) {
        card.bad = true;
        return;
    }
    if (target) {
        card.target = rect;
        card.selected = true;
    } else
        card.others[card.count++] = rect;
}
void* __cdecl ZoneRect166_Hook(void* self, void* out, const void* zone) {
    const auto caller =
        reinterpret_cast<ULONG_PTR>(__builtin_return_address(0));
    void* result = ZoneRect166_Original(self, out, zone);
    if (g_fill && g_fill == g_card) {
        const DWORD saved = GetLastError();
        if (g_image.load())
            Collect(*g_fill, caller, result, out);
        SetLastError(saved);
    }
    return result;
}

void LogTraceRect(const wchar_t* kind, unsigned int i, const TraceRect& r) {
    if (!Diag())
        return;  // trace only (build 18)
    WCSL_TRACE(L"ACT %s[%u] x=%.2f y=%.2f w=%.2f h=%.2f", kind, i,
               static_cast<double>(r.x), static_cast<double>(r.y),
               static_cast<double>(r.width), static_cast<double>(r.height));
}

// Observe the foreground owner at the UI boundary without requesting activation.
HWND ShellIdToHwnd(unsigned long long id);
// Class is a delivery-time observation. Never query titles or activate windows.
void TraceClass(const wchar_t* stage, HWND w) {
    if (!Diag())
        return;  // trace only (build 18)
    const DWORD saved = GetLastError();
    DWORD pid = 0;
    const DWORD tid = w ? GetWindowThreadProcessId(w, &pid) : 0;
    wchar_t name[128]{};
    const int n =
        tid && pid == GetCurrentProcessId() ? GetClassNameW(w, name, 128) : 0;
    WCSL_TRACE(
        L"CLASS107 stage=%ls tick=%llu hwnd=%p pid=%lu tid=%lu shellClass=%ls",
        stage, GetTickCount64(), w, pid, tid, n > 0 ? name : L"-");
    SetLastError(saved);
}
void TraceInputOwner(const wchar_t* stage, HWND target) {
    if (!Diag())
        return;  // trace only (build 18)
    DWORD saved = GetLastError(), pid = 0;
    HWND fg = GetForegroundWindow();
    DWORD tid = fg ? GetWindowThreadProcessId(fg, &pid) : 0;
    TraceClass(stage, fg);
    INPUT_MESSAGE_SOURCE input{};
    BOOL known = GetCurrentInputMessageSource(&input);
    DWORD sent = InSendMessageEx(nullptr);
    GUITHREADINFO gui{};
    gui.cbSize = sizeof(gui);
    BOOL haveGui = GetGUIThreadInfo(GetCurrentThreadId(), &gui);
    WCSL_TRACE(
        L"INPUT stage=%ls tid=%lu target=%p targetForeground=%d known=%d device=%u origin=%u sendFlags=0x%lX gui=%d active=%p capture=%p",
        stage, GetCurrentThreadId(), target, target && target == fg, known,
        static_cast<unsigned>(input.deviceType),
        static_cast<unsigned>(input.originId), sent, haveGui, gui.hwndActive,
        gui.hwndCapture);
    WCSL_TRACE(
        L"OWNER stage=%ls tick=%llu foreground=%p pid=%lu tid=%lu explorer=%d",
        stage, GetTickCount64(), fg, pid, tid, pid == GetCurrentProcessId());
    SetLastError(saved);
}
// Synchronous attribution only. Never retain or reuse a native manager.
struct Source {
    unsigned long long id;
    const wchar_t* route;
    const Source* prior;
    static thread_local const Source* current;
    Source(unsigned long long value, const wchar_t* label)
        : id(value), route(label), prior(current) {
        current = this;
    }
    ~Source() { current = prior; }
};
thread_local const Source* Source::current = nullptr;
void __cdecl ActivateZone_Hook(void* self,
                               unsigned long long value,
                               const void* target,
                               void* companions) {
    TraceInputOwner(L"activate-zone", ShellIdToHwnd(value));
    WCSL_TRACE(L"ACT enter tid=%lu this=%p arg0=%llu target=%p companions=%p",
               GetCurrentThreadId(), self, value, target, companions);
    TraceRect rect{};
    if (TraceRead(target, &rect, sizeof(rect))) {
        LogTraceRect(L"target", 0, rect);
    } else {
        WCSL_TRACE(L"ACT target unreadable");
    }
    RawVector v{};
    if (TraceRead(companions, &v, sizeof(v))) {
        const auto first = reinterpret_cast<ULONG_PTR>(v.first);
        const auto last = reinterpret_cast<ULONG_PTR>(v.last);
        const auto end = reinterpret_cast<ULONG_PTR>(v.end);
        if (first <= last && last <= end &&
            (last - first) % sizeof(TraceRect) == 0 &&
            (end - first) % sizeof(TraceRect) == 0 &&
            (first || (!last && !end)) &&
            (end - first) / sizeof(TraceRect) <= 256) {
            const SIZE_T count = (last - first) / sizeof(TraceRect);
            WCSL_TRACE(L"ACT companion count=%llu",
                       static_cast<unsigned long long>(count));
            for (SIZE_T i = 0; i < count && i < 32; ++i) {
                if (TraceRead(
                        reinterpret_cast<const void*>(first + i * sizeof(rect)),
                        &rect, sizeof(rect))) {
                    LogTraceRect(L"companion", static_cast<unsigned int>(i),
                                 rect);
                } else {
                    WCSL_TRACE(L"ACT companion unreadable");
                    break;
                }
            }
        } else {
            WCSL_TRACE(L"ACT companion vector header unexpected");
        }
    } else {
        WCSL_TRACE(L"ACT companion vector unreadable");
    }
    {
        Source trace138(value, L"picker");
        ActivateZone_Original(self, value, target, companions);
    }
    // Native by-value argument may already be destroyed. Do not read it again.
    WCSL_TRACE(L"ACT exit tid=%lu", GetCurrentThreadId());
}

void* __cdecl TryGetZoneButton_Hook(void* self,
                                    void* result,
                                    const void* arithmetic,
                                    const void* point) {
    const bool diag = Diag();
    TracePoint p{};
    if (diag && TraceRead(point, &p, sizeof(p))) {
        WCSL_TRACE(L"BAR FindZone enter seq=%u x=%.2f y=%.2f",
                   g_snapBarDragSequence, static_cast<double>(p.x),
                   static_cast<double>(p.y));
    }
    void* returned = TryGetZoneButton_Original(self, result, arithmetic, point);
    void* tag = nullptr;
    if (diag) {
        if (returned == result && TraceRead(result, &tag, sizeof(tag)))
            WCSL_TRACE(L"BAR FindZone exit seq=%u tag=%p",
                       g_snapBarDragSequence, tag);
        else
            WCSL_TRACE(L"BAR FindZone exit seq=%u return storage unexpected",
                       g_snapBarDragSequence);
    }
    return returned;
}

using UIElementAccessKey_t = void(__cdecl*)(void* thisPtr,
                                            const winrt::param::hstring& value);
UIElementAccessKey_t UIElementAccessKey_Original = nullptr;
// v0.2.175: zone buttons (SnapLayoutControl::SetUpGrid) use the Button
// specialization; its only caller passes std::to_string(zoneIndex+1).
UIElementAccessKey_t ButtonAccessKey175_Original = nullptr;
std::atomic<ULONG_PTR> g_zoneKeyCaller{0};
// SnapLayoutControl binding update that assigns the card key (verified bytes).
std::atomic<ULONG_PTR> g_cardKeyCaller{0};

// -----------------------------------------------------------------------------
// kernelbase!LoadLibraryExW
// -----------------------------------------------------------------------------

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

// -----------------------------------------------------------------------------
// Snap Bar state
// -----------------------------------------------------------------------------

// SnapModel::Layouts() is used by both the flyout and Snap Bar. The Snap Bar
// can call it more than once during one LoadLayouts() operation, so keep
// thread-local state for the duration of that call to append the custom layout
// only once and to avoid applying flyout-specific logic to the Snap Bar path.
class ScopedSnapBarState {
   public:
    ScopedSnapBarState()
        : previousInSnapBarLoad_(g_inSnapBarLoad),
          previousLayoutAppended_(g_snapBarLayoutAppended),
          previousLayoutCalls_(g_snapBarLayoutCalls) {
        g_inSnapBarLoad = true;
        g_snapBarLayoutAppended = false;
        g_snapBarLayoutCalls = 0;
    }

    ~ScopedSnapBarState() {
        g_inSnapBarLoad = previousInSnapBarLoad_;
        g_snapBarLayoutAppended = previousLayoutAppended_;
        g_snapBarLayoutCalls = previousLayoutCalls_;
    }

    ScopedSnapBarState(const ScopedSnapBarState&) = delete;
    ScopedSnapBarState& operator=(const ScopedSnapBarState&) = delete;

   private:
    bool previousInSnapBarLoad_;
    bool previousLayoutAppended_;
    unsigned int previousLayoutCalls_;
};

// -----------------------------------------------------------------------------
// Raw vector helpers
// -----------------------------------------------------------------------------

SIZE_T GetVectorCount(const RawVector* vec, SIZE_T elementSize) {
    if (!vec || !vec->first || !vec->last || !vec->end) {
        return 0;
    }

    const auto* first = reinterpret_cast<const BYTE*>(vec->first);
    const auto* last = reinterpret_cast<const BYTE*>(vec->last);
    const auto* end = reinterpret_cast<const BYTE*>(vec->end);

    if (last < first || end < last) {
        return 0;
    }

    const SIZE_T sizeBytes = static_cast<SIZE_T>(last - first);
    const SIZE_T capacityBytes = static_cast<SIZE_T>(end - first);

    if (sizeBytes % elementSize != 0 || capacityBytes % elementSize != 0) {
        return 0;
    }

    return sizeBytes / elementSize;
}

bool GetZoneVector(const void* layout, BYTE** firstOut, SIZE_T* countOut) {
    if (!layout || !firstOut || !countOut) {
        return false;
    }

    // SnapLayout:
    // +0x28 = std::vector<SnapZone>::begin
    // +0x30 = std::vector<SnapZone>::end
    // +0x38 = std::vector<SnapZone>::capacity end
    RawVector zones{};

    const BYTE* layoutBytes = reinterpret_cast<const BYTE*>(layout);

    memcpy(&zones.first, layoutBytes + 0x28, sizeof(zones.first));

    memcpy(&zones.last, layoutBytes + 0x30, sizeof(zones.last));

    memcpy(&zones.end, layoutBytes + 0x38, sizeof(zones.end));

    const SIZE_T count = GetVectorCount(&zones, kSnapZoneSize);

    if (count == 0 || count > kMaxReasonableZoneCount) {
        return false;
    }

    *firstOut = reinterpret_cast<BYTE*>(zones.first);

    *countOut = count;

    return true;
}

unsigned int ReadU32(const void* base, SIZE_T offset) {
    unsigned int value = 0;

    memcpy(&value, reinterpret_cast<const BYTE*>(base) + offset, sizeof(value));

    return value;
}

void WriteU32(void* base, SIZE_T offset, unsigned int value) {
    memcpy(reinterpret_cast<BYTE*>(base) + offset, &value, sizeof(value));
}

// Diagnostic interpretation of the observed MSVC x64 std::wstring layout:
// 16-byte inline buffer/pointer, size at +0x10, capacity at +0x18.
// ReadProcessMemory bounds the diagnostic reads even if the hypothesis is wrong.
// Never dereference a string's heap pointer directly or modify its header.
constexpr SIZE_T kNameLogLimit = 256;

bool ReadNativeName(const void* object, wchar_t (&out)[kNameLogLimit + 1]) {
    BYTE header[0x20]{};
    SIZE_T bytesRead = 0;
    out[0] = L'\0';
    if (!object ||
        !ReadProcessMemory(GetCurrentProcess(), object, header, sizeof(header),
                           &bytesRead) ||
        bytesRead != sizeof(header)) {
        return false;
    }
    SIZE_T size = 0, capacity = 0;
    memcpy(&size, header + 0x10, sizeof(size));
    memcpy(&capacity, header + 0x18, sizeof(capacity));
    if (size > kNameLogLimit || size > capacity || capacity < 7) {
        return false;
    }
    if (capacity == 7) {
        memcpy(out, header, (size + 1) * sizeof(wchar_t));
    } else {
        const void* data = nullptr;
        memcpy(&data, header, sizeof(data));
        const SIZE_T bytes = (size + 1) * sizeof(wchar_t);
        if (!data ||
            !ReadProcessMemory(GetCurrentProcess(), data, out, bytes,
                               &bytesRead) ||
            bytesRead != bytes) {
            out[0] = L'\0';
            return false;
        }
    }
    if (out[size] != L'\0') {
        out[0] = L'\0';
        return false;
    }
    return true;
}

void LogNativeLayout(const wchar_t* kind, SIZE_T index, const void* layout) {
    // v0.2.212: this emits one line per layout plus one per zone. On a 24-layout bar that
    // is the bulk of the append cost, so it follows DiagnosticLogging rather than Windhawk's
    // own logging toggle - a user capturing a log for an unrelated bug should not pay for it.
    // Build 18: and only on the first load of each kind after the layouts change.
    if (!Diag() || !g_layoutDetail)
        return;
    wchar_t name[kNameLogLimit + 1]{};
    const bool validName = ReadNativeName(layout, name);
    WCSL_LAYOUT_TRACE(
        L"META %s layout=%zu name='%s' grid=%ux%u fields40=%u fields44=%u fields48=%u",
        kind, index, validName ? name : L"<unreadable>", ReadU32(layout, 0x20),
        ReadU32(layout, 0x24), ReadU32(layout, 0x40), ReadU32(layout, 0x44),
        ReadU32(layout, 0x48));
    BYTE* zones = nullptr;
    SIZE_T count = 0;
    if (!GetZoneVector(layout, &zones, &count)) {
        Wh_Log(L"META %s layout=%zu invalid zone vector", kind, index);
        return;
    }
    for (SIZE_T i = 0; i < count; ++i) {
        const BYTE* zone = zones + i * kSnapZoneSize;
        const bool valid = ReadNativeName(zone, name);
        WCSL_LAYOUT_TRACE(
            L"META %s layout=%zu zone=%zu name='%s' origin=(%u,%u) span=(%u,%u) unit=%u",
            kind, index, i + 1, valid ? name : L"<unreadable>",
            ReadU32(zone, 0x20), ReadU32(zone, 0x24), ReadU32(zone, 0x28),
            ReadU32(zone, 0x2C), ReadU32(zone, 0x30));
    }
}

// -----------------------------------------------------------------------------
// Identify native 2x2 four-quadrant layout
// -----------------------------------------------------------------------------

bool IsNativeQuadrantLayout(const void* layout) {
    if (!layout) {
        return false;
    }

    // SnapLayout:
    // +0x20 = column count
    // +0x24 = row count
    if (ReadU32(layout, 0x20) != 2 || ReadU32(layout, 0x24) != 2) {
        return false;
    }

    BYTE* zoneFirst = nullptr;
    SIZE_T zoneCount = 0;

    if (!GetZoneVector(layout, &zoneFirst, &zoneCount) || zoneCount != 4) {
        return false;
    }

    bool found[2][2] = {};

    for (SIZE_T i = 0; i < zoneCount; i++) {
        const BYTE* zone = zoneFirst + i * kSnapZoneSize;

        // SnapZone:
        // +0x20 = OriginColumn
        // +0x24 = OriginRow
        // +0x28 = ColumnSpan
        // +0x2C = RowSpan
        // +0x30 = GridUnitType, preserved from the native source layout.
        const unsigned int originColumn = ReadU32(zone, 0x20);

        const unsigned int originRow = ReadU32(zone, 0x24);

        const unsigned int columnSpan = ReadU32(zone, 0x28);

        const unsigned int rowSpan = ReadU32(zone, 0x2C);

        if (originColumn >= 2 || originRow >= 2 || columnSpan != 1 ||
            rowSpan != 1 || found[originRow][originColumn]) {
            return false;
        }

        found[originRow][originColumn] = true;
    }

    return found[0][0] && found[0][1] && found[1][0] && found[1][1];
}

// -----------------------------------------------------------------------------
// Phase 1: construct and resize a temporary native layout
// -----------------------------------------------------------------------------

// Storage is not a C++ SnapLayout object until its native copy constructor
// succeeds. The native destructor releases the native owning fields.
class TemporaryLayout {
   public:
    explicit TemporaryLayout(const void* source) {
        CopyLayout_Original(storage_, source);
    }
    ~TemporaryLayout() { DestroyLayout_Original(storage_); }
    TemporaryLayout(const TemporaryLayout&) = delete;
    TemporaryLayout& operator=(const TemporaryLayout&) = delete;
    void* get() { return storage_; }

   private:
    // Sized for growth, not for this build's size. CopyLayout_Original writes
    // sizeof(the real SnapLayout) bytes here, which is only kSnapLayoutSize on
    // the builds the stride checks have confirmed.
    alignas(8) BYTE storage_[kSnapLayoutSizeMax]{};
};

// Each slot becomes a native SnapZone only after its constructor returns.
// Destroy only successfully constructed slots, in reverse order. No owning
// C++ object is copied with memcpy or freed using the mod's allocator.
class TemporaryZones {
   public:
    TemporaryZones() = default;
    ~TemporaryZones() {
        while (constructed_ != 0) {
            --constructed_;
            DestroyZone_Original(storage_ + constructed_ * kSnapZoneSize);
        }
    }
    TemporaryZones(const TemporaryZones&) = delete;
    TemporaryZones& operator=(const TemporaryZones&) = delete;

    BYTE* appendFrom(const BYTE* sourceZone) {
        if (constructed_ >= kCapacity) {
            return nullptr;
        }
        BYTE* destination = storage_ + constructed_ * kSnapZoneSize;
        // Experimental private ABI: +0x00 name, +0x20 Origin, +0x28 Span,
        // +0x30 GridUnitType. Geometry offsets were validated in v0.1.
        // The name/constructor argument interpretation is still a hypothesis.
        ConstructZone_Original(destination, sourceZone, sourceZone + 0x20,
                               sourceZone + 0x28,
                               static_cast<int>(ReadU32(sourceZone, 0x30)));
        ++constructed_;
        return destination;
    }
    BYTE* get() { return storage_; }

   private:
    // Zones are placed at the native stride, because the vector handed back to
    // Windows has to be contiguous at that stride. The extra slot at the end is
    // so that a constructor writing a larger object than this build's cannot run
    // past the buffer; a stride that wrong is rejected before we get here.
    alignas(8) BYTE storage_[kCapacity * kSnapZoneSize + kSnapZoneSizeMax]{};
    SIZE_T constructed_ = 0;
};

bool BuildPrototypeLayout(void* layout,
                          const void* source,
                          const Grid153* extra) {
    const SIZE_T active = extra ? extra->count : kPrototypeZoneCount;
    BYTE* sourceZones = nullptr;
    SIZE_T sourceCount = 0;
    if (!IsNativeQuadrantLayout(layout) ||
        !GetZoneVector(source, &sourceZones, &sourceCount) ||
        sourceCount != 4) {
        Wh_Log(L"Prototype: incompatible source or copied layout");
        return false;
    }

    BYTE* copiedZones = nullptr;
    SIZE_T copiedCount = 0;
    if (!GetZoneVector(layout, &copiedZones, &copiedCount) ||
        copiedCount != 4 || copiedZones == sourceZones) {
        Wh_Log(
            L"Prototype: native copy did not yield an independent zone vector");
        return false;
    }

    TemporaryZones temporary;
    for (unsigned int i = 0; i < active; ++i) {
        // Reuse native names and unit types. The final universal mod must investigate
        // unique layout/zone identities. v0.2.215: zone i is built from source zone i;
        // the reordering this index used to carry went with kZoneOrderExperiment.
        const BYTE* sourceZone =
            sourceZones + (i % sourceCount) * kSnapZoneSize;
        WCSL_LAYOUT_TRACE(
            L"Prototype: constructing temporary zone %u from source %zu", i,
            static_cast<SIZE_T>(i) % sourceCount);
        BYTE* zone = temporary.appendFrom(sourceZone);
        if (!zone) {
            return false;
        }
        // Check the constructor reproduced the source geometry before patching.
        for (SIZE_T offset = 0x20; offset <= 0x30; offset += 4) {
            if (ReadU32(zone, offset) != ReadU32(sourceZone, offset)) {
                Wh_Log(
                    L"Prototype: zone constructor geometry mismatch at +0x%zx",
                    offset);
                return false;
            }
        }
        const auto g = extra ? extra->zones[i] : GetPrototypeGeometry(i);
        WriteU32(zone, 0x20, g.column);
        WriteU32(zone, 0x24, g.row);
        WriteU32(zone, 0x28, g.columnSpan);
        WriteU32(zone, 0x2C, g.rowSpan);
        WCSL_LAYOUT_TRACE(
            L"Prototype: constructed zone %u origin=(%u,%u) span=(%u,%u) unit=%u",
            i, g.column, g.row, g.columnSpan, g.rowSpan, ReadU32(zone, 0x30));
    }

    // Assign a separate, contiguous array of live native SnapZone objects.
    // The destination owns its allocation; the source stays live until after
    // native assignment has completed. Native assignment may reallocate.
    void* zoneVector = reinterpret_cast<BYTE*>(layout) + 0x28;
    WCSL_LAYOUT_TRACE(
        L"Prototype: assigning %zu zones to temporary 4-zone layout", active);
    AssignZones_Original(zoneVector, temporary.get(), active);

    BYTE* zones = nullptr;
    SIZE_T zoneCount = 0;
    if (!GetZoneVector(layout, &zones, &zoneCount) || zoneCount != active ||
        zones == sourceZones || zones == temporary.get()) {
        Wh_Log(L"Prototype: unexpected zone vector after assignment");
        return false;
    }

    for (unsigned int i = 0; i < active; ++i) {
        const BYTE* zone = zones + i * kSnapZoneSize;
        const auto g = extra ? extra->zones[i] : GetPrototypeGeometry(i);
        if (ReadU32(zone, 0x20) != g.column || ReadU32(zone, 0x24) != g.row ||
            ReadU32(zone, 0x28) != g.columnSpan ||
            ReadU32(zone, 0x2C) != g.rowSpan ||
            ReadU32(zone, 0x30) !=
                ReadU32(temporary.get() + i * kSnapZoneSize, 0x30)) {
            Wh_Log(L"Prototype: assigned zone %u failed validation", i);
            return false;
        }
    }
    WriteU32(layout, 0x20, extra ? extra->columns : kPrototypeColumns);
    WriteU32(layout, 0x24, extra ? extra->rows : kPrototypeRows);
    WCSL_LAYOUT_TRACE(L"META fields40=%u fields44=%u fields48=%u",
                      ReadU32(layout, 0x40), ReadU32(layout, 0x44),
                      ReadU32(layout, 0x48));
    WCSL_LAYOUT_TRACE(
        L"Prototype: zone vector resized 4 -> %zu; destroying temporary zones",
        zoneCount);
    return true;
}

// v0.2.209.10: the scan below used to walk and log the WHOLE vector on every append, so building
// a bar of N layouts cost O(N^2) log lines. Measured on the user's 24-layout run: 49 lines and
// 13 ms for the second card, 186 lines and 46 ms for the twenty-fourth, 669 ms for the bar. The
// inventory is the same on every append within one Layouts() call, so it is logged once per call
// and the scan stops at the layout it is actually looking for.
std::atomic<bool> g_logNativeInventory{false};
bool CloneAndAppendCustomLayout(RawVector* vec, const Grid153* extra) {
    const SIZE_T active = extra ? extra->count : kPrototypeZoneCount;
    if (!vec || !EmplaceLayout_Original || !CopyLayout_Original ||
        !DestroyLayout_Original || !AssignZones_Original ||
        !ConstructZone_Original || !DestroyZone_Original) {
        return false;
    }

    const SIZE_T count = GetVectorCount(vec, kSnapLayoutSize);
    if (count == 0 || count >= kMaxReasonableLayoutCount) {
        Wh_Log(L"Prototype: invalid native layout count %zu", count);
        // v0.2.216: which failures are evidence that kSnapLayoutSize is not this build's?
        //   - a non-empty byte span that does not divide by the stride. Nothing legitimate
        //     produces that; a real vector of real objects always divides by its own stride.
        //   - an absurd count, which is what a too-small stride yields.
        // NOT evidence: an empty vector (last==first), which is a legitimate state and reports
        // count 0 for reasons that have nothing to do with the stride.
        const auto* f = reinterpret_cast<const BYTE*>(vec->first);
        const auto* l = reinterpret_cast<const BYTE*>(vec->last);
        const bool misparse =
            count >= kMaxReasonableLayoutCount ||
            (f && l && l > f && SIZE_T(l - f) % kSnapLayoutSize != 0);
        if (misparse)
            LayoutParseFailed();
        return false;
    }

    const BYTE* first = reinterpret_cast<const BYTE*>(vec->first);
    const void* source = nullptr;
    const bool inventory = g_logNativeInventory.exchange(false);
    for (SIZE_T i = 0; i < count; ++i) {
        const BYTE* candidate = first + i * kSnapLayoutSize;
        if (inventory) {
            BYTE* zones = nullptr;
            SIZE_T zoneCount = 0;
            if (GetZoneVector(candidate, &zones, &zoneCount)) {
                LogNativeLayout(L"native", i, candidate);
                WCSL_LAYOUT_TRACE(
                    L"Prototype: native layout %zu grid=%ux%u zones=%zu", i,
                    ReadU32(candidate, 0x20), ReadU32(candidate, 0x24),
                    zoneCount);
            }
        }
        if (!source && IsNativeQuadrantLayout(candidate)) {
            source = candidate;
            if (!inventory)
                break;  // nothing further is read from the vector
        }
    }
    if (!source) {
        // Deliberately NOT core evidence. Windows' own policy filter decides which layouts a
        // display gets, and a vector it has filtered can legitimately lack the 2x2 this clone
        // needs. Latching the mod off here would disable it on a healthy build because of one
        // narrow monitor. This call appends nothing, exactly as it did before v0.2.216.
        Wh_Log(L"Prototype: no compatible quadrant source");
        return false;
    }
    g_layoutParseFails.store(0);
    ReportCap(kCapLayouts, true);

    // Complete and validate the temporary object before changing the returned
    // vector. If construction/validation fails, no duplicate is appended.
    TemporaryLayout custom(source);
    if (!BuildPrototypeLayout(custom.get(), source, extra)) {
        return false;
    }
    LogNativeLayout(L"custom", count, custom.get());
    // Native insertion deep-copies the completed temporary object. The source
    // in the original vector may be invalid after this call; do not use it.
    void* appended = EmplaceLayout_Original(vec, custom.get());
    const SIZE_T after = GetVectorCount(vec, kSnapLayoutSize);
    if (!appended || after != count + 1 ||
        appended != reinterpret_cast<BYTE*>(vec->last) - kSnapLayoutSize) {
        Wh_Log(L"Prototype: unexpected native append result");
        return false;
    }
    BYTE* appendedZones = nullptr;
    SIZE_T appendedCount = 0;
    if (!GetZoneVector(appended, &appendedZones, &appendedCount) ||
        appendedCount != active) {
        Wh_Log(L"Prototype: unexpected appended zone count");
        return false;
    }
    WCSL_LAYOUT_TRACE(
        L"Prototype: appended %zu-zone custom layout; layouts %zu -> %zu",
        active, count, after);
    return true;
}

// -----------------------------------------------------------------------------
// SuggestedLayouts returns a native vector copy. The picker enumerates
// templates before publishing its suggestion collection and computing height.
// Clear only that copy, retaining capacity for the native vector destructor.
// v0.2.214.2: suggested groups are cards on the bar too. The 22-card ceiling was measured with
// "Hide suggested groups" ON, so it was really a measurement of 22 TOTAL cards; with suggestions
// shown the user hit the same crash at 22 custom + 5 suggested. SuggestedLayouts() runs before
// Layouts() on every bar load - visible in the 26 Dec log as "SUGGEST170 bar" preceding "BAR
// Layouts enter" - so this count is always known by the time the append loop asks for a budget.
std::atomic<unsigned> g_barSuggestions2142{0};
// Suggested app groups shown in the last picker load. They share the grid with the layouts, so
// PickerBudget has to reserve their rows; shown by default, and zero once they are cleared.
std::atomic<unsigned> g_pickerSuggestions010{0};
SIZE_T FilterSuggestions(RawVector* result,
                         RawVector* buffer,
                         ULONG_PTR caller) {
    // Bind each temporary vector to its own verified consumer and load context.
    // The readme says that when the mod cannot work it "behaves
    // exactly as it does without the mod". That was false: CoreDenied() gated only the layout
    // injection, so a denied build still hid the user's suggested groups and still remapped the
    // picker's access keys - visible changes, with none of the feature they exist to serve.
    const auto expected =
        g_inSnapBarLoad ? g_barSuggestions.load() : g_pickerCaller.load();
    if (CoreDenied() || !g_hideSuggestions || !caller || caller != expected ||
        !result || result != buffer || !DestroyLayout_Original)
        return 0;
    const SIZE_T n = GetVectorCount(result, kSnapLayoutSize);
    if (!n || n > kMaxReasonableLayoutCount ||
        reinterpret_cast<ULONG_PTR>(result->first) % 8)
        return 0;
    auto first = static_cast<BYTE*>(result->first);
    for (SIZE_T i = n; i > 0; --i)
        DestroyLayout_Original(first + (i - 1) * kSnapLayoutSize);
    result->last = result->first;
    return n;
}
RawVector* __cdecl Suggested163_Hook(void* self, RawVector* buffer) {
    const auto caller =
        reinterpret_cast<ULONG_PTR>(__builtin_return_address(0));
    auto result = Suggested163_Original(self, buffer);
    const auto removed = FilterSuggestions(result, buffer, caller);
    {
        // What will actually be drawn: nothing if we cleared them, otherwise what is left.
        const SIZE_T shown =
            removed ? 0
                    : (result ? GetVectorCount(result, kSnapLayoutSize) : 0);
        const unsigned sane =
            shown > kMaxReasonableLayoutCount ? 0u : unsigned(shown);
        // The picker asks for these BEFORE it asks for the layouts - confirmed in three captures,
        // SUGGEST163 ahead of every ORDER170 - so the budget can use this load's own count.
        if (g_inSnapBarLoad)
            g_barSuggestions2142.store(sane);
        else
            g_pickerSuggestions010.store(sane);
    }
    if (g_inSnapBarLoad && g_hideSuggestions)
        Wh_Log(L"SUGGEST170 bar matched=%d templates=%zu cleared=%d",
               int(caller && caller == g_barSuggestions.load()), removed,
               int(removed != 0));
    else if (removed)
        Wh_Log(L"SUGGEST163 picker templates=%zu cleared=1", removed);
    return result;
}

// v0.2.209.6: the Snap Bar lays cards out on a fixed rhythm - measured at 5120x1440, 100%:
// 110 px pitch, 98 px card, 12 px gap, held exactly for thirteen consecutive cards. A card whose
// busiest row carries five or more tiles breaks it. Measured, same display, native-resolution
// crops: four tiles -> 98 px card and a 12 px gap; five -> 98 px but the gap jumps to 17; six ->
// the card itself grows to 131 and the gap to 34; eight (12345678/99999999) -> a 191 px hit
// region, about 1.7x its neighbours, drawn roughly 48 px right of where it is hit, which is the
// offset the user reported.
//
// It is tiles in a row, not grid columns: 12223334/12223334/52223336/52223336 and
// 11222223/44555556 are eight-column grids whose busiest rows hold four and three tiles, and both
// render correctly, while 123/456/789 carries nine zones in rows of three and is also fine.
//
// Windows draws the Bar; the mod cannot change that. So crowded layouts are kept off the Bar and
// stay in Win+Z, maximize hover and Snap Assist - the same treatment the nine-zone cap already
// gives. kBarRowTiles is the largest row that keeps the rhythm.
constexpr unsigned kBarRowTiles = 4;

// v0.2.209.8: the Snap Bar neither scrolls nor wraps - cards past the screen edge are simply cut
// off. Measured on one 5120x1440 display at three scalings, from native-resolution captures:
//
//     100%  card  98  gap 12  pitch 110
//     150%  card 147  gap 19  pitch 166
//     200%  card 196  gap 24  pitch 220
//
// Exactly linear, so the rhythm is in DIPs: 110 DIP per card, times the display scale. That
// predicts the observed limit at 1920 - floor(1920/110) = 17, with an eighteenth needing 1980 -
// which is what the user measured independently before any of this was derived.
//
// So the Bar carries as many layouts as fit, taken from the top of the list: the user chooses
// which reach it by dragging, and the list itself is never touched. Win+Z, maximize hover and
// Snap Assist still show every layout.
constexpr double kBarPitchDip = 110.0;
constexpr double kBarEdgeDip =
    20.0;  // the bar's own padding, ~10 DIP each side
// v0.2.209.9: filling the width exactly is still too many. The bar is centred, so with 17 cards
// at 1920 only ~25 px is left at each end, and dragging onto the first or last card puts the
// pointer inside the region where Windows' own edge snap takes over - the window snaps to the
// side instead of into the zone. Reserving one whole pitch keeps roughly half a card clear at
// each end and costs one card at any width: floor((1920-110)/110) = 16, which is what the user
// reached independently. This is a clearance, not a measurement of Windows' edge-snap band,
// which has not been measured; if 16 still catches, raise this.
constexpr double kBarClearDip = 90.0;
// v0.2.209.10: explorer.exe CRASHES when the Snap Bar is opened with 24 custom layouts on a
// 5120-wide display. The mod's own work completes first - the log ends with
// "HIDEBAR169 applied=1 complete=1 native=6 custom=24 final=24", both Layouts() calls returning
// and LoadLayouts exiting cleanly - and explorer dies afterwards, inside Windows' own rendering
// of the bar (the process id changes from 25976 to 8152 in logs/v0.2.209.9-crash24.txt).
// 23 opens the bar normally, and 22 was observed working at 200% scaling.
//
// The cause is in code the mod cannot see, so this is a hard ceiling with margin rather than a
// diagnosis. It applies to the Snap Bar only: Win+Z and maximize hover carry all kActive layouts
// and were not affected. Raise it only against a crash-free run on the display that produced the
// crash, and never above 23, which is the largest count observed not to crash.
constexpr unsigned kBarMaxCards = 22;
std::atomic<double> g_barScale{
    0.0};  // the double Windows passes to LoadLayouts, verified
std::atomic<long> g_barWorkWidth{0};
// work area of the display the bar is opening on
// The most cards the Bar may carry in total, built-in layouts and suggested groups included: the
// crash ceiling, or fewer when the display's width runs out first.
unsigned BarCards() {
    // The crash ceiling is unconditional: it applies even when the display cannot be measured,
    // because an unmeasured display is exactly where an unlimited bar would be built.
    unsigned limit = kBarMaxCards;
    const double scale = g_barScale.load();
    const long width = g_barWorkWidth.load();
    if (scale > 0.0 && width > 0) {
        const double pitch = kBarPitchDip * scale;
        if (pitch > 1.0) {
            const double room =
                double(width) - (kBarEdgeDip + kBarClearDip) * scale;
            const unsigned byWidth = room < pitch
                                         ? 1u
                                         : (room / pitch >= double(kActive)
                                                ? kActive
                                                : unsigned(room / pitch));
            if (byWidth < limit)
                limit = byWidth;
        }
    }
    return limit;
}
// How many custom cards to append. It assumes Windows' own layouts come off the Bar, which is
// the plan once they are seeded into the user's list (BuiltInsSeeded); TrimBar corrects the
// count afterwards whenever they stay.
unsigned BarBudget() {
    unsigned limit = BarCards();
    // Reserve the bar's own suggested-group cards out of the ceiling. If they alone would fill
    // it there is nothing to give back, but one custom layout is still offered rather than
    // reporting "everything fits", which would remove the ceiling altogether.
    const unsigned suggested = g_barSuggestions2142.load();
    limit = suggested >= limit ? 1u : limit - suggested;
    return limit >= kActive ? 0u : limit;  // 0 means "everything fits"
}
unsigned WidestRow(const Grid153& grid) {
    unsigned widest = 0;
    for (unsigned row = 0; row < grid.rows; ++row) {
        unsigned tiles = 0;
        for (unsigned i = 0; i < grid.count; ++i) {
            const auto z = grid.zones[i];
            if (row >= z.row && row < unsigned(z.row) + z.rowSpan)
                ++tiles;
        }
        if (tiles > widest)
            widest = tiles;
    }
    return widest;
}
// v0.2.212: a zone shorter than a sixth of the work area is not offered by Snap Assist after a
// drop. Measured by the user on 26 Dec: with 1122/3322/3322/3322/3322/3322/3322/3322 (zone 1 is
// one row of eight) Snap Assist never offers zone 1 after dropping into zone 2 or 3; the same
// layout at seven rows fails too, and at six rows it works. Narrow columns are unaffected - a
// 6x8 grid at its smallest column width was tested and is fine - so this is a height rule only.
//
// The threshold is therefore the measured boundary, not a guess at Windows' internal minimum:
// 1/6 works, 1/7 and 1/8 do not. Expressed as a span so that eight-row grids stay usable for
// everything except a single-row zone - two rows of eight is a quarter and passes.
//
// This also keeps zones above the height at which ordinary windows stop being resizable: a
// sixth of a 1392 px work area is 232 px, where an eighth is 174 px and below what Explorer
// will shrink to.
constexpr unsigned kMinZoneRows =
    6;  // a zone must be at least grid.rows/6 tall
bool ZoneTooShort(const Grid153& grid) {
    if (!grid.valid)
        return false;
    for (unsigned i = 0; i < grid.count; ++i)
        if (unsigned(grid.zones[i].rowSpan) * kMinZoneRows < grid.rows)
            return true;
    return false;
}
bool BarRowCrowded(const Grid153& grid) {
    return grid.valid && WidestRow(grid) > kBarRowTiles;
}
// The picker's height model, measured on the tested build (HEIGHT010, two display scales):
// a fixed chrome plus one row height per row of cards. The native arrangement is always two
// rows - four layouts in rows of two, or six in rows of three - and measures 166 DIPs, so the
// chrome is 166 - 2*78 = 10. Confirmed a second time by a capture with the suggested groups
// showing: 244 DIPs, which is the same chrome and three rows. Both figures are in DIPs and
// neither moves with display scale.
constexpr int kPickerChromeDip = 10;

// Defined with the drop observer's own state, further down, and declared here because the Snap
// Bar has to know whether the drop path can finish before it offers a card to drop on.
bool RequestInputHooks();

// The DPI the picker is laid out in. It is the MONITOR's, and the foreground window cannot be
// asked for it: GetDpiForWindow answers for the window's own awareness, so a DPI-unaware app
// returns 96 and a system-aware one returns the primary monitor's DPI whatever screen it is on.
// Either answer leaves the work area unconverted or converted wrongly, and the ceiling comes out
// larger than the screen - exactly the overflow this code exists to prevent. The picker is drawn
// by Explorer, which is per-monitor aware, so the monitor's effective DPI is the right number.
//
// GetDpiForMonitor's documentation warns against calling it from a per-monitor-aware thread and
// points to GetDpiForWindow instead. That advice is for a window asking about itself. The same
// page's table says a per-monitor-aware caller receives the real DPI the user set for that
// display, which is this case exactly: Explorer is per-monitor aware, the question is about a
// monitor rather than about a window, and GetDpiForWindow is what gave the wrong answer here.
//
// It lives in shcore.dll and is loaded rather than linked, to keep the mod's link line as it is.
// If it cannot be reached, nothing is measured and nothing is capped.
UINT MonitorDpi(HMONITOR monitor) {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static GetDpiForMonitor_t fn = [] {
        const HMODULE shcore = LoadLibraryExW(L"shcore.dll", nullptr,
                                              LOAD_LIBRARY_SEARCH_SYSTEM32);
        return shcore ? reinterpret_cast<GetDpiForMonitor_t>(
                            reinterpret_cast<void*>(
                                GetProcAddress(shcore, "GetDpiForMonitor")))
                      : nullptr;
    }();
    UINT x = 0, y = 0;
    if (!fn || !monitor ||
        FAILED(fn(monitor, 0 /*MDT_EFFECTIVE_DPI*/, &x, &y)) || !y)
        return 0;
    return y;  // the picker grows downwards, so the vertical one
}

int PickerCeiling(UINT* dpiOut, int* workOut) {
    const HWND owner = GetForegroundWindow();
    if (!owner)
        return 0;
    const HMONITOR monitor = MonitorFromWindow(owner, MONITOR_DEFAULTTONEAREST);
    const UINT dpi = MonitorDpi(monitor);  // the monitor's, never the window's
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!dpi || !GetMonitorInfoW(monitor, &mi))
        return 0;
    const int work =
        MulDiv(int(mi.rcWork.bottom - mi.rcWork.top), 96, int(dpi));
    if (work <= 0)
        return 0;
    if (dpiOut)
        *dpiOut = dpi;
    if (workOut)
        *workOut = work;
    int ceiling =
        work - work / 8;  // the picker is not the only thing on screen
    RECT wr{};
    if (GetWindowRect(owner, &wr)) {
        int anchor = MulDiv(int(wr.top - mi.rcWork.top), 96, int(dpi));
        if (anchor < 0)
            anchor = 0;
        else if (anchor > work)
            anchor = work;
        const int below = work - anchor, above = anchor;
        int room = below > above ? below : above;
        room -= room / 8;  // the same margin, measured from the anchor
        if (room > 0 && room < ceiling)
            ceiling = room;
    }
    return ceiling;
}

// How many custom cards fit in the picker on this display, or 0 when it cannot be measured.
//
// Clamping the picker's HEIGHT is not enough on its own, and the capture shows why: the flyout
// asked for 790 DIPs on a work area 672 DIPs tall. Clamped, it fits the screen but the picker
// does not reflow, so the rows past the clamp are drawn and then cut off - and a flyout that
// nearly fills its room has nowhere to open from an anchor near the middle of the screen, so it
// flips up and runs off the top instead. Both symptoms are the same cause: more cards than the
// display can show. Offering fewer is the only thing that fixes either, so the count is capped
// here and the height clamp stays behind it as a backstop.
//
// Suggested app groups sit in the same grid and are counted in the same collection, so they take
// rows away from this budget. They are shown by default. Reserving nothing for them was the
// first version's mistake: every capture that confirmed it happened to have them switched off.
//
// Unmeasurable means no cap rather than a guessed one: a wrong guess hides a layout the user
// enabled. The height clamp still bounds the result.
unsigned PickerBudget(SIZE_T before) {
    const unsigned perRow = before == 4 ? 2u : before == 6 ? 3u : 0u;
    if (!perRow)
        return 0;  // unknown native arrangement: do not guess
    const int ceiling = PickerCeiling(nullptr, nullptr);
    if (!ceiling)
        return 0;
    const int usable = ceiling - kPickerChromeDip;
    if (usable < kAdditionalLayoutRowHeight)
        return 1;
    const unsigned rows = unsigned(usable / kAdditionalLayoutRowHeight);
    // Count the CARD SLOTS the panel can hold, not the rows left over after reserving some.
    // Reserving by rows rounds twice - once for the cards that are not ours and once for the
    // ones that are - and it has to assume how many rows the native block occupies. Measured,
    // that assumption is wrong: the native height is 166 DIPs with the suggested groups hidden
    // and 244 with them showing, which is two rows and then three. Slots need no assumption.
    //
    // Everything in the panel shares the grid. Suggested groups always do. The built-in layouts
    // do too, unless they are hidden, in which case they are taken out again after the append.
    const unsigned slots = rows * perRow;
    const unsigned taken =
        g_pickerSuggestions010.load() + (g_hide ? 0u : unsigned(before));
    if (slots <= taken)
        return 1;  // no room left, but still offer one layout
    const unsigned cards = slots - taken;
    return cards > kActive ? unsigned(kActive) : cards;
}

bool AppendPair(RawVector* vec,
                bool* complete169 = nullptr,
                SIZE_T* barCount175 = nullptr,
                SIZE_T* pickerCount010 = nullptr) {
    if (complete169)
        *complete169 = false;
    if (barCount175)
        *barCount175 = 0;
    if (pickerCount010)
        *pickerCount010 = 0;
    // v0.2.216: with a core capability checked and denied the mod injects nothing at all, so
    // Explorer behaves exactly as it would with the mod switched off. Appending a layout the
    // drag path cannot then preview or place is the half-working state this gate exists to
    // prevent; a user chasing a snap that silently does nothing has no way to diagnose it.
    if (CoreDenied())
        return false;
    if (!g_enabled)
        return false;
    // One native inventory per Layouts() call, not one per appended layout (v0.2.209.10).
    g_logNativeInventory.store(true);
    if (g_inSnapBarLoad) {
        // A Snap Bar card the drop path cannot finish is worse than no card: the zone lights up,
        // Windows' own placement is cancelled, and nothing takes its place. The picker needs no
        // observer and is left alone.
        // Build 17: the Bar loads on its own thread about 15 ms after the drag starts, so it may
        // arrive while the drag's own request for the low-level hooks is still being answered.
        // It asks too, with the same bounded wait, rather than refusing a drag that is about to
        // be armed.
        if (!RequestInputHooks())
            return false;
        const bool verified168 = g_image.load() != 0;
        if (!BarEligible(kPrototypeZoneCount) ||
            (kPrototypeZoneCount > 6 && !verified168) ||
            !CloneAndAppendCustomLayout(vec, nullptr))
            return false;
        bool all169 = true;
        SIZE_T count175 = 1;
        const unsigned budget = BarBudget();
        Wh_Log(L"BARFIT2142 budget=%u suggested=%u ceiling=%u", budget,
               g_barSuggestions2142.load(), kBarMaxCards);
        // A drop rectangle alone cannot disambiguate two partial layouts.
        // Additional partial layouts require the verified companion-rectangle hook.
        // Leave the native policy filter in control of which entries appear.
        for (unsigned slot = 1; slot <= 1 + g_extra.count; ++slot) {
            const auto& grid = Additional159(slot);
            if (!grid.valid || !BarEligible(grid.count) ||
                BarRowCrowded(grid) ||
                (!verified168 && (grid.count > 6 || HasPartial158(grid)))) {
                // Grids above the Snap Bar range are left out by design (v0.2.175)
                // and do not make the Bar list incomplete.
                if ((slot != 1 || grid.valid) &&
                    !(grid.valid && grid.count > kBarCapacity) &&
                    !BarRowCrowded(grid))
                    all169 = false;
                continue;
            }
            if (budget && count175 >= budget) {
                // Out of room on this display. Left out on purpose, like a crowded layout, so
                // this does not make the Bar list incomplete.
                Wh_Log(L"BARFIT2098 stopped slot=%u shown=%zu budget=%u",
                       slot + 1, count175, budget);
                break;
            }
            const bool ok = CloneAndAppendCustomLayout(vec, &grid);
            WCSL_TRACE(L"BAR170 slot=%u zones=%u appended=%d", slot + 1,
                       grid.count, int(ok));
            // Primary was already appended. Do not retry on the telemetry read.
            if (!ok) {
                all169 = false;
                break;
            }
            ++count175;
        }
        if (complete169)
            *complete169 = all169;
        if (barCount175)
            *barCount175 = count175;
        return true;
    }
    // Only change insertion order. Guided sessions keep their configured slot.
    const unsigned budget010 = PickerBudget(g_flyoutLayoutsBefore);
    const unsigned wanted010 = 1u + unsigned(g_second.valid) + g_extra.count;
    if (budget010 && wanted010 > budget010)
        Wh_Log(
            L"PICKFIT010 budget=%u wanted=%u before=%zu hidden=%d suggested=%u",
            budget010, wanted010, g_flyoutLayoutsBefore, int(g_hide),
            g_pickerSuggestions010.load());
    unsigned added = 0;
    for (unsigned slot : g_order.slots) {
        if (slot > 1 + g_extra.count || (slot == 1 && !g_second.valid))
            continue;
        if (budget010 && added >= budget010)
            break;  // out of room on this display
        const Grid153* grid = slot ? &Additional159(slot) : nullptr;
        const bool ok = CloneAndAppendCustomLayout(vec, grid);
        WCSL_TRACE(L"ORDER170 position=%u slot=%u appended=%d", added + 1,
                   slot + 1, int(ok));
        if (!ok)
            break;
        ++added;
    }
    if (pickerCount010)
        *pickerCount010 = added;
    // Cards left out for want of room are left out on purpose, so a short list is still a
    // complete one. Compact162 is told what was actually appended, not what was wanted.
    return added ==
           (budget010 && wanted010 > budget010 ? budget010 : wanted010);
}

// The native Layouts() return buffer owns this allocation. Compact only
// after every append succeeded. Never copy a live layout as raw bytes.
bool Compact162(RawVector* vec,
                RawVector* buffer,
                SIZE_T before,
                SIZE_T expected,
                bool bar169 = false) {
    if (!g_hide || g_inSnapBarLoad != bar169 || !g_moveReady.load() ||
        !MoveLayout162_Original || !DestroyLayout_Original || !vec ||
        vec != buffer || (before != 4 && before != 6) || !expected ||
        expected > kActive ||
        GetVectorCount(vec, kSnapLayoutSize) != before + expected)
        return false;
    BYTE* base = static_cast<BYTE*>(vec->first);
    if (reinterpret_cast<ULONG_PTR>(base) % 8)
        return false;
    // Forward order ensures an overlapping destination is already moved
    // from. Each destination is destroyed before construction. The tail
    // contains only original or moved-from objects and must be destroyed.
    for (SIZE_T i = 0; i < expected; ++i) {
        auto dst = base + i * kSnapLayoutSize;
        DestroyLayout_Original(dst);
        MoveLayout162_Original(dst, base + (before + i) * kSnapLayoutSize);
    }
    for (SIZE_T i = expected; i < before + expected; ++i)
        DestroyLayout_Original(base + i * kSnapLayoutSize);
    vec->last = base + expected * kSnapLayoutSize;
    return true;
}

// Layout hook
// Limit compaction to the first display copy. Never retain the model or
// a layout address. Windows still filters every surviving card itself.
bool HideBar(RawVector* vec,
             RawVector* buffer,
             void* model,
             ULONG_PTR caller,
             unsigned call,
             bool complete,
             SIZE_T before,
             SIZE_T expected) {
    if (!g_hide || !g_inSnapBarLoad || call != 1 || !caller ||
        caller != g_barCaller.load() || !complete || !model ||
        !Policy169_Original || !vec || vec != buffer || !g_moveReady.load() ||
        (before != 4 && before != 6) || !expected || expected > kActive ||
        GetVectorCount(vec, kSnapLayoutSize) != before + expected ||
        !vec->first || reinterpret_cast<ULONG_PTR>(vec->first) % 8)
        return false;
    BYTE* base = static_cast<BYTE*>(vec->first);
    bool allowed = false;
    // No try/catch around Windows' own filter. Builds up to 16 had one, and it could never fire:
    // this toolchain's unwinder (libunwind's _GCC_specific_handler, read in the library the
    // Windhawk compiler links) handles only the two exception codes it raises itself and answers
    // ExceptionContinueSearch to everything else. A C++ exception thrown by twinui (MSVC,
    // 0xE06D7363) or a fault inside it therefore passes straight through this frame to Windows'
    // own handlers above the hook - exactly what happens to the same call without the mod.
    for (SIZE_T i = 0; i < expected; ++i) {
        if (Policy169_Original(model, base + (before + i) * kSnapLayoutSize)) {
            allowed = true;
            break;
        }
    }
    return allowed && vec->first == base &&
           Compact162(vec, buffer, before, expected, true);
}
// The append budget assumes the built-in layouts leave the Bar. They stay when HideBar declines
// (an incomplete append, a site not found, the move function missing), and before Windows' own
// layouts have been seeded into the user's list, which is what turns hiding on (g_hide comes
// from BuiltInsSeeded; there is no setting for it). Then 4 or 6 more cards share the ceiling and the width, and up to 22
// custom cards next to them would reach the card count that crashed Explorer. So the custom
// cards at the tail are cut back until every card fits: built-ins, suggested groups and custom
// together. Custom cards are always the tail, with or without the built-ins in front of them.
// One custom card is still offered when only the width is short, as BarBudget does; the crash
// ceiling is never crossed, even if that leaves none.
void TrimBar(RawVector* vec, RawVector* buffer, SIZE_T native, SIZE_T custom) {
    if (!g_inSnapBarLoad || !vec || vec != buffer || !custom ||
        custom > kActive || native > kMaxReasonableLayoutCount ||
        !DestroyLayout_Original || !vec->first ||
        reinterpret_cast<ULONG_PTR>(vec->first) % 8 ||
        GetVectorCount(vec, kSnapLayoutSize) != native + custom)
        return;
    const SIZE_T taken = native + g_barSuggestions2142.load();
    const SIZE_T cards = BarCards();
    SIZE_T keep = taken < cards ? cards - taken : 1;
    if (taken + keep > kBarMaxCards)
        keep = taken < kBarMaxCards ? kBarMaxCards - taken : 0;
    if (custom <= keep)
        return;
    BYTE* base = static_cast<BYTE*>(vec->first);
    for (SIZE_T i = native + custom; i > native + keep; --i)
        DestroyLayout_Original(base + (i - 1) * kSnapLayoutSize);
    vec->last = base + (native + keep) * kSnapLayoutSize;
    Wh_Log(L"BARFIT194 trimmed native=%zu suggested=%u custom=%zu kept=%zu",
           native, g_barSuggestions2142.load(), custom, keep);
}
// -----------------------------------------------------------------------------

RawVector* __cdecl Layouts_Hook(void* thisPtr, RawVector* returnBuffer) {
    MaybeApply();
    {
        auto& seen = g_inSnapBarLoad ? g_layoutDetailBar : g_layoutDetailPicker;
        const unsigned published = g_layoutsPublished.load();
        g_layoutDetail = Diag() && seen.exchange(published) != published;
    }
    RawVector* result = Layouts_Original(thisPtr, returnBuffer);

    if (!result) {
        if (!g_inSnapBarLoad) {
            g_flyoutLayoutsBefore = 0;
            g_flyoutLayoutsAfter = 0;
            g_layoutsAndSuggestionsCount = -1;
        }
        return result;
    }

    if (g_inSnapBarLoad) {
        const unsigned int call = ++g_snapBarLayoutCalls;
        const SIZE_T before = GetVectorCount(result, kSnapLayoutSize);
        WCSL_TRACE(
            L"BAR Layouts enter tid=%lu call=%u model=%p vector=%p data=%p count=%zu appended=%d",
            GetCurrentThreadId(), call, thisPtr, result, result->first, before,
            g_snapBarLayoutAppended ? 1 : 0);
        bool patched = false;
        // v0.2.220: kSnapBarExperiment was a three-way switch shipped at 0. Mode 1 appended on
        // every call and needed a duplicate scan so the same layout was not added twice; mode 2
        // suppressed appending to isolate a native-only control test. Neither ever ran, and the
        // duplicate scan existed only for mode 1, so it goes with them.
        if (call == 1 && !g_snapBarLayoutAppended) {
            {
                bool complete169 = false;
                SIZE_T appended175 = 0;
                patched = AppendPair(result, &complete169, &appended175);
                bool hidden = false;
                if (g_hide && call == 1) {
                    const auto caller = reinterpret_cast<ULONG_PTR>(
                        __builtin_return_address(0));
                    // Custom layouts actually on the Bar (grids above nine zones are left out).
                    const SIZE_T expected = g_enabled ? appended175 : 0u;
                    hidden =
                        HideBar(result, returnBuffer, thisPtr, caller, call,
                                patched && complete169, before, expected);
                    Wh_Log(
                        L"HIDEBAR169 applied=%d complete=%d native=%zu custom=%zu final=%zu",
                        int(hidden), int(complete169), before, expected,
                        GetVectorCount(result, kSnapLayoutSize));
                }
                if (patched)
                    TrimBar(result, returnBuffer, hidden ? 0 : before,
                            appended175);
            }
            g_snapBarLayoutAppended =
                g_snapBarLayoutAppended || patched ||
                GetVectorCount(result, kSnapLayoutSize) != before;
        }
        WCSL_TRACE(
            L"BAR Layouts exit tid=%lu call=%u count=%zu->%zu patched=%d",
            GetCurrentThreadId(), call, before,
            GetVectorCount(result, kSnapLayoutSize), patched ? 1 : 0);
        return result;
    }

    if (g_snapBarDragDepth) {
        WCSL_TRACE(
            L"BAR Layouts outside LoadLayouts during drag tid=%lu model=%p vector=%p count=%zu",
            GetCurrentThreadId(), thisPtr, result,
            GetVectorCount(result, kSnapLayoutSize));
    }

    // Don't clear g_layoutsAndSuggestionsVector here. The picker can retrieve
    // that interface before SnapModel::Layouts() is called and continue using
    // the same vector afterward.
    //
    // Reset only the count so stale data from an earlier flyout can't affect
    // the next height calculation.
    g_layoutsAndSuggestionsCount = -1;

    g_flyoutLayoutsBefore = GetVectorCount(result, kSnapLayoutSize);

    SIZE_T appendedCount010 = 0;
    const bool appended162 =
        AppendPair(result, nullptr, nullptr, &appendedCount010);
    const SIZE_T expected162 = g_enabled ? appendedCount010 : 0u;
    bool hidden = false;
    if (g_hide) {
        hidden = appended162 && Compact162(result, returnBuffer,
                                           g_flyoutLayoutsBefore, expected162);
        Wh_Log(L"HIDE162 applied=%d native=%zu custom=%zu final=%zu",
               int(hidden), g_flyoutLayoutsBefore, expected162,
               GetVectorCount(result, kSnapLayoutSize));
    }
    // Only a vector that holds our layouts alone numbers its cards the way our rows are numbered.
    g_pickerOursOnly.store(hidden);

    // Record the actual count even if the post-insertion patch failed.
    g_flyoutLayoutsAfter = GetVectorCount(result, kSnapLayoutSize);

    return result;
}

// -----------------------------------------------------------------------------
// Picker's LayoutsAndSuggestions collection
// -----------------------------------------------------------------------------

HRESULT __cdecl LayoutsAndSuggestions_Hook(void* thisPtr, void** value) {
    const HRESULT hr = LayoutsAndSuggestions_Original(thisPtr, value);

    if (!g_inSnapBarLoad) {
        void* vector = SUCCEEDED(hr) && value ? *value : nullptr;
        if (thisPtr != g_pickerViewModel ||
            vector != g_layoutsAndSuggestionsVector || !vector) {
            g_layoutsAndSuggestionsCount = -1;
        }
        g_pickerViewModel = thisPtr;
        g_layoutsAndSuggestionsVector = vector;
    }

    return hr;
}

// -----------------------------------------------------------------------------
// IVector<IInspectable>::Size
// -----------------------------------------------------------------------------

HRESULT __cdecl InspectableVectorSize_Hook(void* thisPtr, unsigned int* value) {
    const HRESULT hr = InspectableVectorSize_Original(thisPtr, value);

    if (SUCCEEDED(hr) && value && !g_inSnapBarLoad &&
        thisPtr == g_layoutsAndSuggestionsVector) {
        // Reject partial collections and counts outside the signed storage range.
        g_layoutsAndSuggestionsCount =
            *value >= g_flyoutLayoutsAfter &&
                    *value <= static_cast<unsigned int>(INT_MAX)
                ? static_cast<int>(*value)
                : -1;
    }

    return hr;
}

// -----------------------------------------------------------------------------
// Keyboard access-key registration
// -----------------------------------------------------------------------------

void __cdecl UIElementAccessKey_Hook(void* thisPtr,
                                     const winrt::param::hstring& value) {
    const auto caller175 =
        reinterpret_cast<ULONG_PTR>(__builtin_return_address(0));
    // A denied build remaps nothing. See FilterSuggestions.
    if (CoreDenied()) {
        UIElementAccessKey_Original(thisPtr, value);
        return;
    }
    // Every SnapLayoutControl gets its key through this one call: the layout cards, and also the
    // small layout drawn inside each suggested app group. Right-click tells them apart later, when
    // the card is on screen and its place in the picker can be looked up (AttachEditEntry).
    struct Entry175 {
        void* element;
        bool card;
        unsigned number = 0;
        ~Entry175() {
            if (card)
                AttachEditEntry(element, number);
        }
    } entry175{thisPtr, caller175 && caller175 == g_cardKeyCaller.load() &&
                            g_editEntry.load()};
    const winrt::hstring& key = value;
    // The key is Windows' own number for the card, "1".."9" and then "10".."36", read here before
    // this hook turns the second group into 0 and A..Z. SnapLayoutControl::AccessKeyNumber is
    // LayoutIndex() + 1, and the picker's LoadLayouts gives each entry of the layout vector the
    // index (suggested groups shown) + (its place in the vector). So the number counts the
    // suggested groups first, and right-click takes them off once it can count them. Up to build
    // 15 the number was taken as the row itself, which opened the layout three further on
    // whenever three groups were showing.
    //
    // It names one of our rows only when the vector held our layouts alone, which is the case
    // after a load in which Compact162 removed Windows' own. Otherwise the number is dropped
    // rather than guessed: 0 opens the editor on its list, the honest answer to "which one?".
    if (!g_pickerOursOnly.load()) { /* number stays 0 */
    } else if (key.size() == 1 && key.c_str()[0] >= L'1' &&
               key.c_str()[0] <= L'9')
        entry175.number = unsigned(key.c_str()[0] - L'1') + 1u;
    else if (key.size() == 2 && key.c_str()[0] >= L'1' &&
             key.c_str()[0] <= L'3' && key.c_str()[1] >= L'0' &&
             key.c_str()[1] <= L'9')
        entry175.number = 10u * unsigned(key.c_str()[0] - L'0') +
                          unsigned(key.c_str()[1] - L'0');

    // This is the UIElement specialization inside SnapLayout.dll, not the
    // system-wide XAML API. Zone buttons use a separate specialization.
    // Keep the tested digit sequence. Only canonical decimal picker ordinals
    // 10..36 are eligible. Static single-character strings outlive registration.
    if (key.size() == 2) {
        const auto* digits = key.c_str();
        if (digits[0] >= L'1' && digits[0] <= L'3' && digits[1] >= L'0' &&
            digits[1] <= L'9') {
            const unsigned ordinal =
                10u * unsigned(digits[0] - L'0') + unsigned(digits[1] - L'0');
            static constexpr wchar_t keys[][2] = {
                L"0", L"A", L"B", L"C", L"D", L"E", L"F", L"G", L"H",
                L"I", L"J", L"K", L"L", L"M", L"N", L"O", L"P", L"Q",
                L"R", L"S", L"T", L"U", L"V", L"W", L"X", L"Y", L"Z"};
            if (ordinal - 10u < sizeof(keys) / sizeof(keys[0])) {
                const auto& mapped = keys[ordinal - 10u];
                WCSL_TRACE(L"KEY157 item=%u key=%s", ordinal, mapped);
                UIElementAccessKey_Original(thisPtr, mapped);
                return;
            }
        }
    }

    UIElementAccessKey_Original(thisPtr, value);
}
// Zone keys 10-16 would be the two-character key "10".."16", which collides
// with zone 1. Map them to A-G, as in the layout text. Other keys unchanged.
void __cdecl ButtonAccessKey175_Hook(void* thisPtr,
                                     const winrt::param::hstring& value) {
    const auto caller =
        reinterpret_cast<ULONG_PTR>(__builtin_return_address(0));
    // A denied build remaps nothing. The zone keys only mean anything
    // when the layouts they belong to are there, and they are not.
    if (CoreDenied()) {
        ButtonAccessKey175_Original(thisPtr, value);
        return;
    }
    const winrt::hstring& key = value;
    if (caller && caller == g_zoneKeyCaller.load() && key.size() == 2) {
        const auto* d = key.c_str();
        if (d[0] == L'1' && d[1] >= L'0' &&
            d[1] <= L'0' + wchar_t(kCapacity - 10)) {
            static constexpr wchar_t keys[][2] = {L"A", L"B", L"C", L"D",
                                                  L"E", L"F", L"G"};
            static_assert(sizeof(keys) / sizeof(keys[0]) == kCapacity - 9);
            const unsigned zone = 10u + unsigned(d[1] - L'0');
            const auto& mapped = keys[zone - 10u];
            WCSL_TRACE(L"KEY175 zone=%u key=%s", zone, mapped);
            ButtonAccessKey175_Original(thisPtr, mapped);
            return;
        }
    }
    ButtonAccessKey175_Original(thisPtr, value);
}

// -----------------------------------------------------------------------------
// Picker height
// -----------------------------------------------------------------------------

HRESULT __cdecl PickerHeight_Hook(void* thisPtr, int* value) {
    const HRESULT hr = PickerHeight_Original(thisPtr, value);

    if (FAILED(hr) || !value || g_inSnapBarLoad ||
        thisPtr != g_pickerViewModel || g_flyoutLayoutsBefore == 0 ||
        !g_flyoutLayoutsAfter ||
        g_flyoutLayoutsAfter == g_flyoutLayoutsBefore ||
        g_flyoutLayoutsAfter > g_flyoutLayoutsBefore + 2 + kExtras ||
        g_layoutsAndSuggestionsCount <= 0) {
        return hr;
    }

    // Windows selects the native picker arrangement before the custom card is
    // appended.
    //
    // Verified on the tested build:
    //   4 native layouts -> 2 items per row
    //   6 native layouts -> 3 items per row
    //
    // Use Windows' own native layout count as the mode indicator instead of
    // checking resolution or display size directly.
    SIZE_T itemsPerRow = 0;

    if (g_flyoutLayoutsBefore == 4) {
        itemsPerRow = 2;
    } else if (g_flyoutLayoutsBefore == 6) {
        itemsPerRow = 3;
    } else {
        // Unknown future/native picker arrangement. Don't guess.
        return hr;
    }

    const SIZE_T combinedAfter =
        static_cast<SIZE_T>(g_layoutsAndSuggestionsCount);

    if (combinedAfter < g_flyoutLayoutsAfter) {
        return hr;
    }

    // Restore the original card count while preserving the suggestion count.
    const SIZE_T combinedBefore =
        combinedAfter - g_flyoutLayoutsAfter + g_flyoutLayoutsBefore;

    const SIZE_T rowsBefore = (combinedBefore + itemsPerRow - 1) / itemsPerRow;

    const SIZE_T rowsAfter = (combinedAfter + itemsPerRow - 1) / itemsPerRow;

    if (rowsAfter > rowsBefore) {
        int increase = int(rowsAfter - rowsBefore) * kAdditionalLayoutRowHeight;
        // Without a ceiling this grows the flyout by a row height per extra row. Twenty-four
        // layouts with the natives hidden adds about ten rows, which on a 1080p screen at 150%
        // scaling is taller than the work area - a picker running off the screen, with the
        // cards at the bottom unreachable.
        //
        // Two units meet here and they are not the same. *value and kAdditionalLayoutRowHeight
        // are XAML DIPs; MONITORINFO is physical pixels. Comparing them directly would clamp at
        // 150% scaling to half again the height that actually fits, which is most of the bug it
        // is meant to prevent. Convert the work area with the DPI of the window the picker
        // belongs to - that window also picks the monitor, since Win+Z can open the picker with
        // the pointer nowhere near it. If either is unreadable, leave the height alone rather
        // than guessing at it.
        UINT dpi010 = 0;
        int work = 0;
        const int ceiling = PickerCeiling(&dpi010, &work);
        if (ceiling > 0) {
            if (*value < ceiling && *value + increase > ceiling) {
                Wh_Log(
                    L"HEIGHT010 picker clamped native=%d wanted=%d ceiling=%d work=%d dpi=%u",
                    *value, *value + increase, ceiling, work, dpi010);
                increase = ceiling - *value;
            } else if (*value >= ceiling)
                increase = 0;
        }
        if (increase > 0 && *value <= INT_MAX - increase)
            *value += increase;
    } else if (rowsBefore > rowsAfter) {
        const int decrease =
            int(rowsBefore - rowsAfter) * kAdditionalLayoutRowHeight;
        if (*value > decrease)
            *value -= decrease;
    }

    return hr;
}

// -----------------------------------------------------------------------------
// Snap Bar
// -----------------------------------------------------------------------------

// A scope counter is diagnostic only and also identifies Layouts calls made
// while a native drag handler is executing. It restores on C++ unwinding.
class ScopedBarDragTrace {
   public:
    ScopedBarDragTrace() { ++g_snapBarDragDepth; }
    ~ScopedBarDragTrace() { --g_snapBarDragDepth; }
    ScopedBarDragTrace(const ScopedBarDragTrace&) = delete;
    ScopedBarDragTrace& operator=(const ScopedBarDragTrace&) = delete;
};

void __cdecl SnapBarLoadLayouts_Hook(void* thisPtr,
                                     double scale,
                                     int options,
                                     bool flag) {
    ScopedSnapBarState scopedState;
    // Record what Windows tells us, and the display the bar is opening on. Read-only.
    g_barScale.store(scale);
    POINT cursor{};
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR mon = GetCursorPos(&cursor)
                       ? MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST)
                       : nullptr;
    g_barWorkWidth.store(mon && GetMonitorInfoW(mon, &mi)
                             ? mi.rcWork.right - mi.rcWork.left
                             : 0);
    // v0.2.214.2: clear last load's suggestion count. SuggestedLayouts() has not run yet for
    // THIS load, so the figure logged here is the width-only budget; the one the append loop
    // actually uses is logged at BAR170 once the suggestions are known.
    g_barSuggestions2142.store(0);
    if (Diag()) {
        WCSL_TRACE(L"BARFIT2098 scale=%.3f work=%ld pitch=%.1f budgetWidth=%u",
                   scale, g_barWorkWidth.load(), kBarPitchDip * scale,
                   BarBudget());
        WCSL_TRACE(
            L"BAR LoadLayouts enter tid=%lu this=%p options=%d flag=%d arg=%.3f",
            GetCurrentThreadId(), thisPtr, options, flag ? 1 : 0, scale);
    }
    SnapBarLoadLayouts_Original(thisPtr, scale, options, flag);
    WCSL_TRACE(L"BAR LoadLayouts exit tid=%lu calls=%u arg=%.3f active=%u",
               GetCurrentThreadId(), g_snapBarLayoutCalls, scale,
               g_enabled ? 1u + unsigned(g_second.valid) + g_extra.count : 0u);
}

void __cdecl SnapBarHostDrag_Hook(void* thisPtr, const void* args) {
    ScopedBarDragTrace trace;
    const unsigned int seq = ++g_snapBarDragSequence;
    WCSL_TRACE(L"BAR HostDrag enter tid=%lu seq=%u this=%p",
               GetCurrentThreadId(), seq, thisPtr);
    SnapBarHostDrag_Original(thisPtr, args);
    WCSL_TRACE(L"BAR HostDrag exit tid=%lu seq=%u", GetCurrentThreadId(), seq);
}

void __cdecl SnapBarDrag_Hook(void* thisPtr, const void* args) {
    ScopedBarDragTrace trace;
    const unsigned int seq = g_snapBarDragSequence;
    // Fires on every pointer event for the whole time a window is dragged over the bar.
    WCSL_TRACE(L"BAR DragOver enter tid=%lu seq=%u this=%p",
               GetCurrentThreadId(), seq, thisPtr);
    SnapBarDrag_Original(thisPtr, args);
    WCSL_TRACE(L"BAR DragOver exit tid=%lu seq=%u", GetCurrentThreadId(), seq);
}

void __cdecl SnapBarHitTest_Hook(void* thisPtr,
                                 const void* pointArithmetic,
                                 const void* args,
                                 const void* tag) {
    const unsigned int seq = g_snapBarDragSequence;
    void* tagObject = nullptr;
    const bool tagRead = TraceRead(tag, &tagObject, sizeof(tagObject));
    WCSL_TRACE(
        L"BAR FillHitTest enter tid=%lu seq=%u this=%p tagRef=%p tagObject=%p readable=%d",
        GetCurrentThreadId(), seq, thisPtr, tag, tagObject, tagRead);
    {
        auto card = g_arrangementProbeActive && g_snapBarDragDepth && tagRead &&
                            tagObject
                        ? g_card
                        : nullptr;
        if (card && ++card->hits != 1)
            card->bad = true;
        CardScope scope166(g_fill, card);
        SnapBarHitTest_Original(thisPtr, pointArithmetic, args, tag);
    }
    if (g_arrangementProbeActive && g_snapBarDragDepth && tagRead && tagObject)
        g_arrangementSawBarHit = true;
    WCSL_TRACE(L"BAR FillHitTest exit tid=%lu seq=%u", GetCurrentThreadId(),
               seq);
}

void __cdecl SnapBarClearHover_Hook(void* thisPtr) {
    WCSL_TRACE(L"BAR ClearHover enter tid=%lu seq=%u this=%p",
               GetCurrentThreadId(), g_snapBarDragSequence, thisPtr);
    SnapBarClearHover_Original(thisPtr);
    WCSL_TRACE(L"BAR ClearHover exit tid=%lu seq=%u", GetCurrentThreadId(),
               g_snapBarDragSequence);
}

// -----------------------------------------------------------------------------
// Symbol hooks
// -----------------------------------------------------------------------------

bool HookSnapLayoutDll(HMODULE module, bool applyHookOperations) {
    if (!module) {
        return false;
    }

    bool expected = false;

    if (!g_snapLayoutHookClaimed.compare_exchange_strong(expected, true)) {
        return true;
    }

    // Symbol table: the mangled names are longer than any column limit, and reflowing them cascades the indentation.
    // clang-format off
    WindhawkUtils::SYMBOL_HOOK snapLayoutDllHooks[] = {
        // Build 18: ActivateZone, TryGetZoneButtonForPoint and ClearHoverState only observe, so
        // they are hooked only while the DiagnosticLogging setting is on (the mod reloads when
        // it changes). Their symbols are still resolved either way.
        // Entries whose hook constants are false are not requested at all.
        // Nothing installed them, but every one was still requested from Windhawk on every
        // load - five more symbols that a Windows update could rename, for no behaviour.
        {
            {LR"(public: void __cdecl SnapController::ActivateZone(unsigned __int64,struct winrt::Windows::Foundation::Rect const &,class std::vector<struct winrt::Windows::Foundation::Rect,class std::allocator<struct winrt::Windows::Foundation::Rect> >))"},
            &ActivateZone_Original,
            kTraceActivation && Diag() ? ActivateZone_Hook : nullptr,
            true,
        },
        {
            {LR"(private: struct winrt::com_ptr<struct SnapZoneButtonTag> __cdecl winrt::SnapLayout::implementation::SnapBarControl::TryGetZoneButtonForPoint(struct PointArithmetic const &,struct winrt::Windows::Foundation::Point const &))"},
            &TryGetZoneButton_Original,
            kTraceBarSelection && Diag() ? TryGetZoneButton_Hook : nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SnapLayout::implementation::SnapBarHostControl::OnWindowDragging(struct winrt::WindowsUdk::UI::Shell::WindowDraggingEventArgs const &))"},
            &SnapBarHostDrag_Original,
            SnapBarHostDrag_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SnapLayout::implementation::SnapBarControl::OnWindowDraggingOverControl(struct winrt::WindowsUdk::UI::Shell::WindowDraggingEventArgs const &))"},
            &SnapBarDrag_Original,
            SnapBarDrag_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SnapLayout::implementation::SnapBarControl::FillInHitTestDataForZoneButton(struct PointArithmetic const &,struct winrt::WindowsUdk::UI::Shell::WindowDraggingEventArgs const &,struct winrt::com_ptr<struct SnapZoneButtonTag> const &)const )"},
            &SnapBarHitTest_Original,
            SnapBarHitTest_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SnapLayout::implementation::SnapBarControl::ClearHoverState(void))"},
            &SnapBarClearHover_Original,
            Diag() ? SnapBarClearHover_Hook : nullptr,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_SnapLayout_ISnapLayoutViewModel<struct winrt::SnapLayout::ISnapLayoutViewModel>::GetRectForZone(struct winrt::SnapLayout::SnapZoneViewModel const &)const )"},
            &ZoneRect166_Original,
            ZoneRect166_Hook,
            true,
        },
        {
            {LR"(public: __cdecl SnapLayout::SnapLayout(struct SnapLayout const &))"},
            &CopyLayout_Original,
            nullptr,
        },
        {
            {LR"(public: bool __cdecl SnapModel::IsLayoutAllowedByPolicy(struct SnapLayout const &))"},
            &Policy169_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: __cdecl SnapLayout::SnapLayout(struct SnapLayout &&))"},
            &MoveLayout162_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: __cdecl SnapLayout::~SnapLayout(void))"},
            &DestroyLayout_Original,
            nullptr,
        },
        {
            {LR"(private: void __cdecl std::vector<struct SnapZone,class std::allocator<struct SnapZone> >::_Assign_counted_range<struct SnapZone *>(struct SnapZone *,unsigned __int64))"},
            &AssignZones_Original,
            nullptr,
        },
        {
            {LR"(public: __cdecl SnapZone::SnapZone(class std::basic_string<wchar_t,struct std::char_traits<wchar_t>,class std::allocator<wchar_t> > const &,struct Origin const &,struct Span const &,enum winrt::Windows::UI::Xaml::GridUnitType))"},
            &ConstructZone_Original,
            nullptr,
        },
        {
            {LR"(public: __cdecl SnapZone::~SnapZone(void))"},
            &DestroyZone_Original,
            nullptr,
        },
        {
            {
                LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement4<struct winrt::Windows::UI::Xaml::UIElement>::AccessKey(struct winrt::param::hstring const &)const )",
            },
            &UIElementAccessKey_Original,
            UIElementAccessKey_Hook,
            true,
        },
        {
            {
                LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement4<struct winrt::Windows::UI::Xaml::Controls::Button>::AccessKey(struct winrt::param::hstring const &)const )",
            },
            &ButtonAccessKey175_Original,
            ButtonAccessKey175_Hook,
            true,
        },
        {
            {LR"(public: class std::vector<struct SnapLayout,class std::allocator<struct SnapLayout> > __cdecl SnapModel::SuggestedLayouts(void)const )"},
            &Suggested163_Original,
            Suggested163_Hook,
            true,
        },
        {
            {
                LR"(public: class std::vector<struct SnapLayout,class std::allocator<struct SnapLayout> > __cdecl SnapModel::Layouts(void)const )",
            },
            &Layouts_Original,
            Layouts_Hook,
        },
        {
            {
                LR"(private: struct SnapLayout & __cdecl std::vector<struct SnapLayout,class std::allocator<struct SnapLayout> >::_Emplace_one_at_back<struct SnapLayout const &>(struct SnapLayout const &))",
            },
            &EmplaceLayout_Original,
            nullptr,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SnapLayout::implementation::SnapLayoutPickerViewModel,struct winrt::SnapLayout::ISnapLayoutPickerViewModel>::get_PickerHeight(int *))",
            },
            &PickerHeight_Original,
            PickerHeight_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SnapLayout::implementation::SnapLayoutPickerViewModel,struct winrt::SnapLayout::ISnapLayoutPickerViewModel>::get_LayoutsAndSuggestions(void * *))",
            },
            &LayoutsAndSuggestions_Original,
            LayoutsAndSuggestions_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::impl::inspectable_observable_vector<class std::vector<struct winrt::Windows::Foundation::IInspectable,class std::allocator<struct winrt::Windows::Foundation::IInspectable> >,struct winrt::impl::single_threaded_collection_base>,struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> >::get_Size(unsigned int *))",
            },
            &InspectableVectorSize_Original,
            InspectableVectorSize_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::SnapLayout::implementation::SnapBarViewModel::LoadLayouts(double,enum winrt::SnapLayout::SnapModelOptions,bool))",
            },
            &SnapBarLoadLayouts_Original,
            SnapBarLoadLayouts_Hook,
        },
        // RESOLVE ONLY. The functions that make the calls the optional features recognise; the
        // calls are found inside them by searching, so no hook is needed on any of them.
        {
            {LR"(private: void __cdecl winrt::SnapLayout::implementation::SnapLayoutControl::SetUpGrid(void))"},
            &SetUpGrid_Original,
            nullptr,
            true,
        },
        {
            {LR"(private: virtual void __cdecl winrt::SnapLayout::implementation::SnapLayoutControlT<struct winrt::SnapLayout::implementation::SnapLayoutControl>::SnapLayoutControl_obj1_Bindings::Update_(struct winrt::SnapLayout::SnapLayoutControl,int))"},
            &CardBindingsUpdate_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SnapLayout::implementation::SnapLayoutPickerViewModel::LoadWindowGroupSuggestions(double,enum winrt::SnapLayout::SnapModelOptions))"},
            &PickerGroupSuggestions_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SnapLayout::implementation::SnapBarViewModel::LoadWindowGroupSuggestions(double,enum winrt::SnapLayout::SnapModelOptions))"},
            &BarGroupSuggestions_Original,
            nullptr,
            true,
        },
    };
    // clang-format on

    if (!WindhawkUtils::HookSymbols(module, snapLayoutDllHooks,
                                    ARRAYSIZE(snapLayoutDllHooks))) {
        Wh_Log(
            L"Failed to resolve one or more required SnapLayout.dll symbols");

        // Without this the capability is never PUBLISHED, so the
        // editor's compatibility line stays empty and the readme's promise that "the editor
        // tells you which" is broken in the one case it exists for. The twinui result was
        // already published by this point, so a user whose twinui is fine would see nothing
        // at all while the mod silently did nothing.
        ReportCap(kCapLayouts, false);
        return false;
    }

    // Everything below is found by searching inside functions the symbols above name. The
    // pointers are copied now, before Windhawk applies the hooks queued by HookSymbols, because
    // a hooked *_Original becomes a trampoline once they are applied. FindReturnSite refuses a
    // pointer that is not a function start in this module, so a late copy fails closed.
    const void* hitTestFn =
        reinterpret_cast<const void*>(SnapBarHitTest_Original);
    const void* zoneRectFn =
        reinterpret_cast<const void*>(ZoneRect166_Original);
    const void* barLoadFn =
        reinterpret_cast<const void*>(SnapBarLoadLayouts_Original);
    const void* layoutsFn = reinterpret_cast<const void*>(Layouts_Original);
    const void* policyFn = reinterpret_cast<const void*>(Policy169_Original);
    const void* buttonKeyFn =
        reinterpret_cast<const void*>(ButtonAccessKey175_Original);
    const void* elementKeyFn =
        reinterpret_cast<const void*>(UIElementAccessKey_Original);
    const void* suggestedFn =
        reinterpret_cast<const void*>(Suggested163_Original);

    const ULONG_PTR cardOther =
        FindReturnSite(L"card-other", hitTestFn, sigCardOther,
                       ARRAYSIZE(sigCardOther), zoneRectFn, 0, 5);
    const ULONG_PTR cardChosen =
        FindReturnSite(L"card-chosen", hitTestFn, sigCardChosen,
                       ARRAYSIZE(sigCardChosen), zoneRectFn, 0, 5);
    const bool ready166 = cardOther && cardChosen;
    g_cardOtherReturn.store(cardOther);
    g_cardChosenReturn.store(cardChosen);
    g_image.store(ready166 ? reinterpret_cast<ULONG_PTR>(module) : 0);
    Wh_Log(L"CARD166 compatible=%d", int(ready166));
    ReportCap(kCapBarCards, ready166);
    // Removing Windows' own layouts needs nothing found by searching: the object functions it
    // calls are named by their symbols, and the symbols are the version-independent part.
    g_moveReady.store(MoveLayout162_Original && DestroyLayout_Original &&
                      CopyLayout_Original && PickerHeight_Original &&
                      LayoutsAndSuggestions_Original &&
                      InspectableVectorSize_Original);
    ReportCap(kCapHideBuiltIns, g_moveReady.load());
    // Both the vector producer and the policy consumer in LoadLayouts.
    const ULONG_PTR barLayouts =
        FindReturnSite(L"bar-layouts", barLoadFn, sigBarLayouts,
                       ARRAYSIZE(sigBarLayouts), layoutsFn, 0, 5);
    const ULONG_PTR barPolicy =
        FindReturnSite(L"bar-policy", barLoadFn, sigBarPolicy,
                       ARRAYSIZE(sigBarPolicy), policyFn, 0, 5);
    const bool ready169 =
        ready166 && g_moveReady.load() && barLayouts && barPolicy;
    g_barCaller.store(ready169 ? barLayouts : 0);
    Wh_Log(L"HIDEBAR169 compatible=%d", int(ready169));
    ReportCap(kCapBarOrder, ready169);
    // SetUpGrid gives each zone button its access key with one call to Button::AccessKey. The
    // hook reads the key string it is handed, so the call is all that has to be recognised.
    const ULONG_PTR zoneKeys =
        FindReturnSite(L"zone-keys", SetUpGrid_Original, sigCallOnly,
                       ARRAYSIZE(sigCallOnly), buttonKeyFn, 0, 5);
    const bool zoneKeys175 = zoneKeys != 0;
    g_zoneKeyCaller.store(zoneKeys);
    ReportCap(kCapZoneKeys, zoneKeys175);
    // The card element's access key, set once by the generated XAML bindings.
    const ULONG_PTR cardKeys =
        FindReturnSite(L"card-keys", CardBindingsUpdate_Original, sigCallOnly,
                       ARRAYSIZE(sigCallOnly), elementKeyFn, 0, 5);
    const bool cards175 = cardKeys != 0;
    g_cardKeyCaller.store(cardKeys);
    ReportCap(kCapCardKeys, cards175);
    Wh_Log(L"KEYS175 zoneKeys=%d editEntry=%d", int(zoneKeys175),
           int(cards175));
    // The picker and the bar each ask SnapModel::SuggestedLayouts once, from their own
    // LoadWindowGroupSuggestions, so the two calls are told apart by the function they are in.
    const ULONG_PTR pickerSuggestions =
        FindReturnSite(L"picker-suggestions", PickerGroupSuggestions_Original,
                       sigCallOnly, ARRAYSIZE(sigCallOnly), suggestedFn, 0, 5);
    const bool ready163 = g_moveReady.load() && pickerSuggestions;
    g_pickerCaller.store(ready163 ? pickerSuggestions : 0);
    ReportCap(kCapPickerOrder, ready163);
    // Hiding the bar's suggestions hands LoadWindowGroupSuggestions an empty vector: its elements
    // destroyed, last == first, storage left for the caller to free. That is a valid
    // std::vector<SnapLayout>, the return type the symbol names, so the loop that walks it simply
    // does not run; there is no native code shape to check beyond the call itself.
    const ULONG_PTR barSuggestions =
        FindReturnSite(L"bar-suggestions", BarGroupSuggestions_Original,
                       sigCallOnly, ARRAYSIZE(sigCallOnly), suggestedFn, 0, 5);
    const bool ready170 =
        SnapBarLoadLayouts_Original && g_moveReady.load() && barSuggestions;
    g_barSuggestions.store(ready170 ? barSuggestions : 0);
    Wh_Log(L"SUGGEST170 bar hide=%d compatible=%d", int(g_hideSuggestions),
           int(ready170));
    ReportCap(kCapSuggestions, ready170);
    LogModuleBuild(L"SnapLayout.dll", module);
    Wh_Log(L"SUGGEST163 hide=%d compatible=%d", int(g_hideSuggestions),
           int(ready163));
    Wh_Log(L"HIDE162 compatible=%d", int(g_moveReady.load()));
    Wh_Log(L"TEST grid=%ux%u zones=%zu", kPrototypeColumns, kPrototypeRows,
           kPrototypeZoneCount);
    Wh_Log(
        L"ACT diagnostic enabled=%d resolved=%d; BAR FindZone enabled=%d resolved=%d",
        kTraceActivation, ActivateZone_Original != nullptr, kTraceBarSelection,
        TryGetZoneButton_Original != nullptr);
    Wh_Log(
        L"BAR diagnostics resolved: host=%d drag=%d hitTest=%d clearHover=%d",
        SnapBarHostDrag_Original != nullptr, SnapBarDrag_Original != nullptr,
        SnapBarHitTest_Original != nullptr,
        SnapBarClearHover_Original != nullptr);

    if (!PickerHeight_Original) {
        Wh_Log(L"Optional symbol missing: PickerHeight");
    }
    if (!LayoutsAndSuggestions_Original) {
        Wh_Log(L"Optional symbol missing: LayoutsAndSuggestions");
    }
    if (!InspectableVectorSize_Original) {
        Wh_Log(L"Optional symbol missing: IVector<IInspectable>::get_Size");
    }
    if (!UIElementAccessKey_Original) {
        Wh_Log(
            L"Optional symbol missing: UIElement::AccessKey; keyboard remapping unavailable");
    }

    Wh_Log(L"Required SnapLayout.dll symbols resolved successfully");

    if (applyHookOperations && !Wh_ApplyHookOperations()) {
        Wh_Log(L"Failed to apply SnapLayout.dll hook operations");

        return false;
    }

    return true;
}

// -----------------------------------------------------------------------------
// Late SnapLayout.dll loading
// -----------------------------------------------------------------------------

// twinui.pcshell.dll: exact symbols from the December dump. RECT is integer
// left/top/right/bottom, unlike Windows.Foundation.Rect (float x/y/w/h).
using ShellDesktopSnap_t = void(__cdecl*)(void*,
                                          unsigned long long,
                                          const void*,
                                          const void*);
using ShellGuidedSnap_t = HRESULT(
    __cdecl*)(void*, unsigned long long, const void*, unsigned int, void*);
using ShellClassify_t = int(__cdecl*)(const void*, const void*, int);
using ShellAssist_t =
    HRESULT(__cdecl*)(void*, void*, int, const void*, unsigned int);
ShellDesktopSnap_t ShellDesktopSnap_Original = nullptr;
ShellGuidedSnap_t ShellGuidedSnap_Original = nullptr;
ShellClassify_t ShellRegion_Original = nullptr;
ShellClassify_t ShellAnchor_Original = nullptr;
ShellAssist_t ShellAssist_Original = nullptr;
// v0.2.217: resolve-only targets for caller identity. Never hooked, never called - only their
// addresses are used, and only to answer "which function did this return address come from?".
void* Advance217_Original = nullptr;
void* Region217_Original = nullptr;
void* Arrangement217_Original = nullptr;
void* Hotkey217_Original = nullptr;
std::atomic<bool> g_shellTraceClaimed{false};

void LogShellRect(const wchar_t* name, unsigned int i, const void* address) {
    if (!Diag())
        return;  // trace only (build 18)
    RECT r{};
    if (TraceRead(address, &r, sizeof(r))) {
        WCSL_TRACE(L"SHELL %s[%u] l=%ld t=%ld r=%ld b=%ld", name, i, r.left,
                   r.top, r.right, r.bottom);
    } else
        WCSL_TRACE(L"SHELL %s[%u] unreadable", name, i);
}
void LogShellFloatArray(const wchar_t* name,
                        const void* data,
                        unsigned int count) {
    if (!Diag())
        return;  // trace only (build 18)
    WCSL_TRACE(L"SHELL %s count=%u", name, count);
    TraceRect rects[32]{};
    if (count && count <= ARRAYSIZE(rects) &&
        TraceRead(data, rects, count * sizeof(TraceRect))) {
        for (unsigned int i = 0; i < count; ++i)
            LogTraceRect(name, i, rects[i]);
    }
}
// Address logging uses module-relative addresses (ASLR independent).
void LogShellCodeAddress(const wchar_t* kind,
                         unsigned int i,
                         const void* address) {
    if (!Diag())
        return;  // VirtualQuery + GetModuleFileNameW, i.e. the loader lock
    MEMORY_BASIC_INFORMATION mbi{};
    wchar_t path[MAX_PATH]{};
    if (address && VirtualQuery(address, &mbi, sizeof(mbi)) &&
        mbi.AllocationBase &&
        GetModuleFileNameW(static_cast<HMODULE>(mbi.AllocationBase), path,
                           ARRAYSIZE(path))) {
        const wchar_t* name = std::wcsrchr(path, L'\\');
        WCSL_TRACE(L"SHELL %s[%u] tid=%lu %s+0x%llX", kind, i,
                   GetCurrentThreadId(), name ? name + 1 : path,
                   static_cast<unsigned long long>(
                       reinterpret_cast<ULONG_PTR>(address) -
                       reinterpret_cast<ULONG_PTR>(mbi.AllocationBase)));
    } else
        WCSL_TRACE(L"SHELL %s[%u] tid=%lu address=%p", kind, i,
                   GetCurrentThreadId(), address);
}
std::atomic<unsigned int> g_zeroRegionStacks{0};
// v0.2.15: bounded, shell-thread-local session; no classifier mutation, no retained COM objects.
void QueueStateSample(HWND, unsigned, int, RECT, bool);
using ShellValidRegion_t = bool(__cdecl*)(int);
using ShellAssistTriggered_t = HRESULT(
    __cdecl*)(void*, const void*, void*, const void*, void*, int, int, bool*);
using ShellViewSnapped_t = bool(__cdecl*)(void*);
using ShellViewWindow_t = HWND(__cdecl*)(void*);
using ShellZOrder_t = HRESULT(
    __cdecl*)(void*, unsigned long long, unsigned long long, const void*, int);
using ShellCancel_t = HRESULT(__cdecl*)(void*);
using ShellEnd_t = void(__cdecl*)(void*, int, void*);
using ShellDetermineView_t = int(__cdecl*)(void*);
ShellValidRegion_t ShellValidRegion_Original = nullptr;
ShellAssistTriggered_t ShellAssistTriggered_Original = nullptr;
ShellViewSnapped_t ShellViewSnapped_Original = nullptr;
ShellViewWindow_t ShellViewWindow_Original = nullptr;
ShellZOrder_t ShellZOrder_Original = nullptr;
ShellCancel_t ShellCancel_Original = nullptr;
ShellEnd_t ShellEnd_Original = nullptr;
ShellDetermineView_t ShellDetermineView_Original = nullptr;
std::atomic<ULONG_PTR> g_experimentShellBase{0};
std::atomic<bool> g_occupancyReady{false};
// True when `p` is inside a function of twinui.pcshell.dll, according to that module's own
// exception directory. Used for the one caller whose function cannot be named: the native
// dispatcher is a lambda, and its mangled name embeds a compiler hash that differs per build.
bool InShellCode(const void* p) {
    const auto base = g_experimentShellBase.load();
    DWORD64 imageBase = 0;
    return base && p &&
           RtlLookupFunctionEntry(reinterpret_cast<DWORD64>(p), &imageBase,
                                  nullptr) &&
           imageBase == base;
}

struct GuidedExperimentState {
    // All grids are immutable for the lifetime of the loaded mod.
    unsigned slot159 = 0;
    unsigned zoneCount158() const {
        return slot159 ? Additional159(slot159).count
                       : unsigned(kPrototypeZoneCount);
    }
    bool partial158(unsigned i) const {
        return slot159 ? Partial(Additional159(slot159), i) : PartialZone(i);
    }
    void* controller = nullptr;
    ULONGLONG armedAt = 0;
    RECT work{};
    RECT zones[kCapacity]{};
    unsigned int remaining = 0;
    int selected = -1;
    int displayedZone = -1;
    unsigned placedMask = 0;
    void* assistOwner = nullptr;
};
thread_local GuidedExperimentState g_guidedExperiment{};
thread_local const GuidedExperimentState* g_guidedRequest = nullptr;
thread_local bool g_allowRegionZeroInTrigger = false;
thread_local bool g_triggerRectVerified = false;
thread_local const RECT* g_triggerTarget = nullptr;
thread_local const RECT* g_triggerWork = nullptr;

struct ScopedExperimentFlag {
    bool& flag;
    bool previous;
    ScopedExperimentFlag(bool& f, bool value) : flag(f), previous(f) {
        flag = value;
    }
    ~ScopedExperimentFlag() { flag = previous; }
};
template <class T>
struct ScopedValue {
    T& value;
    T old;
    ScopedValue(T& v, T next) : value(v), old(v) { value = next; }
    ~ScopedValue() { value = old; }
};
bool CloseRect(const RECT& a, const RECT& b, int tolerance = 0) {
    auto close = [tolerance](LONG x, LONG y) {
        auto d = static_cast<long long>(x) - y;
        return d >= -tolerance && d <= tolerance;
    };
    return close(a.left, b.left) && close(a.top, b.top) &&
           close(a.right, b.right) && close(a.bottom, b.bottom);
}
bool ToIntegerRect(const TraceRect& f, RECT& r) {
    const float v[] = {f.x, f.y, f.x + f.width, f.y + f.height};
    for (float x : v)
        if (!std::isfinite(x) || x < -1000000 || x > 1000000)
            return false;
    r = {static_cast<LONG>(v[0]), static_cast<LONG>(v[1]),
         static_cast<LONG>(v[2]), static_cast<LONG>(v[3])};
    return r.left < r.right && r.top < r.bottom;
}
// Exact edge mask from the verified native overlap/style model.
// Returns -1 for invalid geometry, 0 for no native style, 1/2 for left/right,
// 3 for both sides or an opposite-edge span. Not a permission check.
int Style(const RECT& w, const RECT& t) {
    if (t.left < w.left || t.right > w.right || t.top < w.top ||
        t.bottom > w.bottom || t.left >= t.right || t.top >= t.bottom)
        return -1;
    const unsigned m =
        (t.left == w.left ? 1u : 0u) | (t.top == w.top ? 2u : 0u) |
        (t.right == w.right ? 4u : 0u) | (t.bottom == w.bottom ? 8u : 0u);
    const int sides = (m & 10u) ? int(m & 1u) + int((m & 4u) >> 1) : 0;
    return sides ? sides : ((m == 5 || m == 10) ? 3 : 0);
}
// Match only partial zones of the configured grid. Outer edges must be
// exact, while internal splits may differ by one pixel due to rounding.
// v0.2.198b: the zone-index lookup. With partialOnly=true this is the old PreviewZone
// exactly; with false it also matches the zones Windows can arrange natively. The
// confirmation offer needs the shape-agnostic form both to name the zone and to
// revalidate the release, which is why an edge drop produced no button and would
// also have failed the commit preflight.
int ZoneIndexCore(const RECT& work,
                  const RECT& target,
                  unsigned slot,
                  bool partialOnly) {
    if (slot > 1 + g_extra.count || (slot && !Additional159(slot).valid))
        return -1;
    const unsigned total =
        slot ? Additional159(slot).count : unsigned(kPrototypeZoneCount);
    const unsigned cols167 =
                       slot ? Additional159(slot).columns : kPrototypeColumns,
                   rows167 = slot ? Additional159(slot).rows : kPrototypeRows;
    if (!g_enabled || !BarEligible(total))
        return -1;
    const double w = double(work.right) - work.left,
                 h = double(work.bottom) - work.top;
    if (w < 16 * cols167 || h < 16 * rows167 || target.left < work.left ||
        target.top < work.top || target.right > work.right ||
        target.bottom > work.bottom || target.left >= target.right ||
        target.top >= target.bottom)
        return -1;
    for (unsigned i = 0; i < total; ++i) {
        if (partialOnly &&
            !(slot ? Partial(Additional159(slot), i) : PartialZone(i)))
            continue;
        const auto z =
            slot ? Additional159(slot).zones[i] : GetPrototypeGeometry(i);
        RECT r{LONG(std::lround(work.left + w * z.column / cols167)),
               LONG(std::lround(work.top + h * z.row / rows167)),
               LONG(std::lround(work.left +
                                w * (z.column + z.columnSpan) / cols167)),
               LONG(std::lround(work.top + h * (z.row + z.rowSpan) / rows167))};
        if (CloseRect(r, target, 1) &&
            (r.left == work.left) == (target.left == work.left) &&
            (r.right == work.right) == (target.right == work.right) &&
            (r.top == work.top) == (target.top == work.top) &&
            (r.bottom == work.bottom) == (target.bottom == work.bottom))
            return int(i);
    }
    return -1;
}
int PreviewZone(const RECT& work, const RECT& target, unsigned slot = 0) {
    return ZoneIndexCore(work, target, slot, true);
}
int ZoneIndex(const RECT& work, const RECT& target, unsigned slot = 0) {
    return ZoneIndexCore(work, target, slot, false);
}
// v0.2.191 edge-zone probe. Like PreviewZone, but matches a configured grid zone
// that Windows arranges natively (Style!=0: touches a left/right edge or spans
// a full dimension). Returns the zone index or -1. The Style!=0 requirement
// means this never matches the enclosed/top-middle zones the partial-zone pipeline
// already handles, so the two paths stay disjoint.
int EdgeZoneIndex(const RECT& work, const RECT& target, unsigned slot = 0) {
    if (slot > 1 + g_extra.count || (slot && !Additional159(slot).valid))
        return -1;
    const unsigned total =
        slot ? Additional159(slot).count : unsigned(kPrototypeZoneCount);
    const unsigned cols167 =
                       slot ? Additional159(slot).columns : kPrototypeColumns,
                   rows167 = slot ? Additional159(slot).rows : kPrototypeRows;
    if (!g_enabled || !BarEligible(total))
        return -1;
    const double w = double(work.right) - work.left,
                 h = double(work.bottom) - work.top;
    if (w < 16 * cols167 || h < 16 * rows167 || target.left < work.left ||
        target.top < work.top || target.right > work.right ||
        target.bottom > work.bottom || target.left >= target.right ||
        target.top >= target.bottom)
        return -1;
    // v0.2.192: a target equal to the whole work area is the native maximize
    // preview (dragging a window to the top), not a Snap Bar zone. Leave maximize
    // native: never suppress its arrangement, never self-place it, and never paint
    // our overlay on top of it. Full-width / full-height strips are unaffected.
    if (CloseRect(work, target, 1))
        return -1;
    for (unsigned i = 0; i < total; ++i) {
        const auto z =
            slot ? Additional159(slot).zones[i] : GetPrototypeGeometry(i);
        RECT r{LONG(std::lround(work.left + w * z.column / cols167)),
               LONG(std::lround(work.top + h * z.row / rows167)),
               LONG(std::lround(work.left +
                                w * (z.column + z.columnSpan) / cols167)),
               LONG(std::lround(work.top + h * (z.row + z.rowSpan) / rows167))};
        if (CloseRect(r, target, 1) &&
            (r.left == work.left) == (target.left == work.left) &&
            (r.right == work.right) == (target.right == work.right) &&
            (r.top == work.top) == (target.top == work.top) &&
            (r.bottom == work.bottom) == (target.bottom == work.bottom) &&
            Style(work, r) != 0)
            return int(i);
    }
    return -1;
}
// Recovery UI is descriptive only. Revalidate the release separately on dispatch.
// v0.2.198: the label no longer requires Style==0. It was written when only middle
// zones could be confirmed, and that middle-only assumption silently cancelled the
// v197 upgrade button for every edge zone - the label returned nullptr one line before
// the window was created, which is why BUTTON196 logged but CLICK115 never showed.
// Naming a zone is descriptive; the dispatch is revalidated separately either way.
const wchar_t* RecoveryLabel(const RECT& work,
                             const RECT& target,
                             unsigned slot = 0,
                             bool upgrade = false) {
    constexpr const wchar_t* names[] = {
        L"Snap to Zone 1", L"Snap to Zone 2", L"Snap to Zone 3",
        L"Snap to Zone 4", L"Snap to Zone 5", L"Snap to Zone 6",
        L"Snap to Zone 7", L"Snap to Zone 8", L"Snap to Zone 9",
        L"Snap to Zone A", L"Snap to Zone B", L"Snap to Zone C",
        L"Snap to Zone D", L"Snap to Zone E", L"Snap to Zone F",
        L"Snap to Zone G"};
    static_assert(kCapacity <= sizeof(names) / sizeof(names[0]));
    const int i = ZoneIndex(work, target, slot);
    if (!(kReleaseGrid && i >= 0 && unsigned(i) < kCapacity))
        return nullptr;
    // v0.2.200: on the upgrade path the window is already sitting in the zone, so
    // naming the zone is misleading. The click asks Windows to record the snap,
    // and what the user sees as a result is Snap Assist offering the empty zones.
    return upgrade ? L"Show Snap Assist" : names[i];
}
int FindZone(const GuidedExperimentState& state, const RECT& r, unsigned mask) {
    for (unsigned i = 0; i < state.zoneCount158(); ++i)
        if ((mask & (1u << i)) && CloseRect(state.zones[i], r))
            return static_cast<int>(i);
    return -1;
}
// v0.2.201: requirePartial=true keeps the original rule - only layouts containing an
// enclosed zone drive the middle pipeline. The upgrade commit passes false, because a
// layout made entirely of edge-arrangeable zones is still a perfectly good upgrade
// target. That gate is why slot 4 (five zones, centre spanning full height) failed the
// audit while slot 3 succeeded - layout-dependent, not intermittent.
bool MatchCustomRequest(const void* target,
                        unsigned count,
                        const void* data,
                        GuidedExperimentState& state,
                        unsigned slot = 0,
                        bool observeDirect166 = false,
                        bool requirePartial = true) {
    if (slot > 1 + g_extra.count || (slot && !Additional159(slot).valid))
        return false;
    state.slot159 = slot;
    const unsigned total = state.zoneCount158();
    const unsigned columns =
        slot ? Additional159(slot).columns : kPrototypeColumns;
    const unsigned rows = slot ? Additional159(slot).rows : kPrototypeRows;
    // Match the entire tiling, independent of resolution, origin and rectangle order.
    // Only layouts containing a non-corner/non-full-span zone need this experiment.
    if (count != total - 1)
        return false;
    TraceRect floats[kCapacity]{};
    RECT actual[kCapacity]{};
    if (!TraceRead(target, floats, sizeof(TraceRect)) ||
        !TraceRead(data, floats + 1, count * sizeof(TraceRect)))
        return false;
    for (unsigned i = 0; i < total; ++i)
        if (!ToIntegerRect(floats[i], actual[i]))
            return false;
    RECT work = actual[0];
    for (unsigned j = 1; j < total; ++j) {
        const auto& r = actual[j];
        if (r.left < work.left)
            work.left = r.left;
        if (r.top < work.top)
            work.top = r.top;
        if (r.right > work.right)
            work.right = r.right;
        if (r.bottom > work.bottom)
            work.bottom = r.bottom;
    }
    const double w = work.right - work.left, h = work.bottom - work.top;
    if (w < columns * 16 || h < rows * 16)
        return false;
    unsigned used = 0;
    bool partial = false;
    for (unsigned i = 0; i < total; ++i) {
        const auto z =
            slot ? Additional159(slot).zones[i] : GetPrototypeGeometry(i);
        RECT expected{
            static_cast<LONG>(std::lround(work.left + w * z.column / columns)),
            static_cast<LONG>(std::lround(work.top + h * z.row / rows)),
            static_cast<LONG>(std::lround(
                work.left + w * (z.column + z.columnSpan) / columns)),
            static_cast<LONG>(
                std::lround(work.top + h * (z.row + z.rowSpan) / rows))};
        int found = -1;
        for (unsigned j = 0; j < total; ++j)
            if (!(used & (1u << j)) && CloseRect(expected, actual[j], 1)) {
                found = j;
                break;
            }
        if (found < 0)
            return false;
        used |= 1u << found;
        state.zones[i] = actual[found];
        if (found == 0)
            state.selected = i;
        partial |= state.partial158(i);
    }
    state.work = work;
    if ((requirePartial && !partial && !observeDirect166) || state.selected < 0)
        return false;
    state.remaining = ((1u << total) - 1u) & ~(1u << state.selected);
    return true;
}
// Only the guided picker supplies the complete tiling for all cards.
// Never infer a second layout from a drag target or a zone number.
bool MatchPicker(const void* target,
                 unsigned count,
                 const void* data,
                 GuidedExperimentState& out) {
    if (!g_enabled)
        return false;
    bool found = false;
    GuidedExperimentState selected{};
    for (unsigned slot = 0; slot <= 1 + g_extra.count; ++slot) {
        if (slot &&
            (!Additional159(slot).valid || !HasPartial158(Additional159(slot))))
            continue;
        GuidedExperimentState candidate{};
        if (!MatchCustomRequest(target, count, data, candidate, slot))
            continue;
        if (found)
            return false;
        selected = candidate;
        found = true;
    }
    if (found)
        out = selected;
    return found;
}
bool FreshSession() {
    return g_guidedExperiment.controller &&
           GetTickCount64() - g_guidedExperiment.armedAt <= 90000;
}
bool MatchGuidedStart(const GuidedExperimentState& request,
                      unsigned count,
                      const void* data) {
    if (count != request.zoneCount158() - 1)
        return false;
    TraceRect f[kCapacity]{};
    if (!TraceRead(data, f, count * sizeof(TraceRect)))
        return false;
    unsigned remaining = request.remaining;
    for (unsigned i = 0; i < count; ++i) {
        RECT r{};
        if (!ToIntegerRect(f[i], r))
            return false;
        int idx = FindZone(request, r, remaining);
        if (idx < 0)
            return false;
        remaining &= ~(1u << idx);
    }
    return remaining == 0;
}

// Geometry audit only. No shell object or placement authority is acquired.
// v0.2.200: partialOnly=true keeps every existing caller on the enclosed-zone lookup.
// The upgrade commit passes false, because it applies to any zone of the layout.
bool AuditDropLayout(const RECT& work,
                     const RECT& target,
                     GuidedExperimentState& result,
                     unsigned slot = 0,
                     bool partialOnly = true) {
    const int selected = ZoneIndexCore(work, target, slot, partialOnly);
    if (selected < 0)
        return false;
    GuidedExperimentState grid167{};
    grid167.slot159 = slot;
    const unsigned cols167 =
                       slot ? Additional159(slot).columns : kPrototypeColumns,
                   rows167 = slot ? Additional159(slot).rows : kPrototypeRows;
    TraceRect chosen{}, rest[kCapacity - 1]{};
    unsigned n = 0;
    const double w = double(work.right) - work.left,
                 h = double(work.bottom) - work.top;
    for (unsigned i = 0; i < grid167.zoneCount158(); ++i) {
        const auto z =
            slot ? Additional159(slot).zones[i] : GetPrototypeGeometry(i);
        const double l = std::round(work.left + w * z.column / cols167);
        const double t = std::round(work.top + h * z.row / rows167);
        const double r =
            std::round(work.left + w * (z.column + z.columnSpan) / cols167);
        const double b =
            std::round(work.top + h * (z.row + z.rowSpan) / rows167);
        TraceRect f{float(l), float(t), float(r - l), float(b - t)};
        if (int(i) == selected)
            chosen = f;
        else
            rest[n++] = f;
    }
    GuidedExperimentState check{};
    if (!MatchCustomRequest(&chosen, n, rest, check, slot, false,
                            partialOnly) ||
        check.selected != selected || !CloseRect(check.work, work) ||
        !CloseRect(check.zones[selected], target) ||
        !MatchGuidedStart(check, n, rest))
        return false;
    result = check;
    return true;
}
// Require an exact audited middle cell on the original work area.
bool MiddleReleaseMatches(const GuidedExperimentState& request,
                          const RECT& target,
                          const RECT& work) {
    if (!kReleaseGrid || !CloseRect(request.work, work, 0))
        return false;
    const int i = request.selected;
    return i >= 0 && unsigned(i) < request.zoneCount158() &&
           request.partial158(unsigned(i)) && Style(work, target) == 0 &&
           request.remaining ==
               (((1u << request.zoneCount158()) - 1u) & ~(1u << i)) &&
           CloseRect(request.zones[i], target, 0) &&
           PreviewZone(work, target, request.slot159) == i;
}
// v0.2.197: the upgrade click applies to any audited zone of our layout. Keeps
// every check MiddleReleaseMatches makes except the two that make it middle-only
// (partial158 and Style==0), because an edge zone that we self-placed is just
// as legitimate an upgrade target. Exact work area, exact rectangle, exact
// remaining mask and the preview-zone identity are all still required.
bool ZoneReleaseMatches(const GuidedExperimentState& request,
                        const RECT& target,
                        const RECT& work) {
    if (!kReleaseGrid || !CloseRect(request.work, work, 0))
        return false;
    const int i = request.selected;
    return i >= 0 && unsigned(i) < request.zoneCount158() &&
           request.remaining ==
               (((1u << request.zoneCount158()) - 1u) & ~(1u << i)) &&
           CloseRect(request.zones[i], target, 0) &&
           ZoneIndex(work, target, request.slot159) == i;
}
// Compare raw pixel values without the normal matching tolerance.
bool ExactZone(const TraceRect& f, const RECT& z) {
    return f.x == float(z.left) && f.y == float(z.top) &&
           f.width == float(z.right - z.left) &&
           f.height == float(z.bottom - z.top);
}
struct ReleaseComparison {
    bool readable = false, target = false, set = false, order = false;
};
ReleaseComparison CompareRelease(const GuidedExperimentState& a,
                                 const void* target,
                                 unsigned count,
                                 const void* data) {
    TraceRect t{}, rest[kCapacity - 1]{};
    if (a.selected < 0 || unsigned(a.selected) >= a.zoneCount158() ||
        count != a.zoneCount158() - 1 || !TraceRead(target, &t, sizeof(t)) ||
        !TraceRead(data, rest, count * sizeof(TraceRect)))
        return {};
    ReleaseComparison c{true, ExactZone(t, a.zones[a.selected]), false, true};
    unsigned mask = a.remaining;
    for (unsigned j = 0; j < count; ++j) {
        unsigned i = 0;
        while (i < a.zoneCount158() &&
               (!(mask & (1u << i)) || !ExactZone(rest[j], a.zones[i])))
            ++i;
        if (i == a.zoneCount158()) {
            c.order = false;
            return c;
        }
        if (i != j + unsigned(j >= unsigned(a.selected)))
            c.order = false;
        mask &= ~(1u << i);
    }
    c.set = mask == 0;
    return c;
}

// v52 recorded 1,2,3,4,6. The native column occupies both 2 and 5.

// Native 613182 and 6132DD sign-extend the low 32 bits of the ID before
// passing it to the native HWND-based SnapWindow path; do exactly that.
HWND ShellIdToHwnd(unsigned long long id) {
    return reinterpret_cast<HWND>(
        static_cast<INT_PTR>(static_cast<LONG>(id & 0xFFFFFFFFull)));
}
bool OccupancyArranged(HWND hwnd);
// Keep only bounded, verified placement candidates. No window API is called under the lock.
// Build 19.4: there is no destroy observer any more. Up to 19.3 an out-of-context
// EVENT_OBJECT_DESTROY hook for every process cleared entries of closed windows, for the whole
// session, to serve a table that holds entries only after a guided snap into a custom zone.
// RecognizeOccupancy, the only reader, already requires the window to exist with the thread and
// process it was recorded with, so an entry of a closed window, or of an HWND value reused by
// another window, never matches; it is cleared there, or replaced as the oldest of the sixteen.
struct OccupancyEntry {
    HWND hwnd = nullptr;
    DWORD pid = 0, tid = 0, ownerTid = 0;
    RECT target{}, work{};
    ULONGLONG stamp = 0, serial = 0;
    bool confirmed = false, reportedLong = false;
};
SRWLOCK g_occupancyLock = SRWLOCK_INIT;
struct OccupancyLock {
    OccupancyLock() { AcquireSRWLockExclusive(&g_occupancyLock); }
    ~OccupancyLock() { ReleaseSRWLockExclusive(&g_occupancyLock); }
};
OccupancyEntry g_occupancy[16]{};
ULONGLONG g_occupancySerial = 0;
void ForgetOccupancy(HWND hwnd) {
    if (!hwnd)
        return;
    OccupancyLock lock;
    for (auto& e : g_occupancy)
        if (e.hwnd == hwnd)
            e = {};
}
// v0.2.205: only windows the shell already holds in its arrangement model reach this
// table's consumer, so every entry comes from a guided path. See the v0.2.204 Windows
// result in the handover: a self-placed window is never queried, so recording one here
// could never have had any effect.
void RememberOccupancy(unsigned long long id,
                       const GuidedExperimentState& state,
                       int zone) {
    HWND hwnd = ShellIdToHwnd(id);
    ForgetOccupancy(hwnd);
    // v0.2.204: the partial-only rule dated from when edge zones were always natively
    // arranged, so Windows already knew about them. Since v198 every zone is placed by
    // us, so record every zone. In practice only interior zones reach the override - a
    // corner zone resolves to a real native region, so IsValidSnapRegion accepts it and
    // the entry is dropped unread - but the recording must not assume that. Bound the
    // index explicitly: partial158 used to do that implicitly.
    if (!g_occupancyReady || zone < 0 ||
        unsigned(zone) >= state.zoneCount158() || !IsWindow(hwnd))
        return;
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || !tid)
        return;
    const auto stamp = GetTickCount64();
    const DWORD ownerTid = GetCurrentThreadId();
    {
        OccupancyLock lock;
        auto* entry = &g_occupancy[0];
        for (auto& e : g_occupancy) {
            if (e.hwnd == hwnd) {
                entry = &e;
                break;
            }
            if (!e.hwnd || e.stamp < entry->stamp)
                entry = &e;
        }
        *entry = {hwnd,
                  pid,
                  tid,
                  ownerTid,
                  state.zones[zone],
                  state.work,
                  stamp,
                  ++g_occupancySerial,
                  false,
                  false};
    }
    if (g_diagLogging.load())
        Wh_Log(L"OCC remember id=%llu hwnd=%p zone=%d", id, hwnd, zone + 1);
}
struct OccupancyProbe {
    HWND hwnd = nullptr;
    bool observed = false;
    RECT rect{}, work{};
};
thread_local OccupancyProbe* g_occupancyProbe = nullptr;
thread_local bool g_captureViewRegion = false;
int __cdecl ShellDetermineView_Hook(void* view) {
    void* caller = __builtin_return_address(0);
    ScopedExperimentFlag scope(
        g_captureViewRegion,
        g_occupancyProbe && ShellCaller(caller, g_ret.determineView));
    if (g_captureViewRegion)
        g_occupancyProbe->observed = false;
    return ShellDetermineView_Original(view);
}
bool RecognizeOccupancy(const OccupancyProbe& p) {
    if (!p.hwnd || !p.observed)
        return false;
    OccupancyEntry copy{};
    {
        OccupancyLock lock;
        for (const auto& e : g_occupancy)
            if (e.hwnd == p.hwnd) {
                copy = e;
                break;
            }
    }
    if (!copy.hwnd)
        return false;
    const DWORD saved = GetLastError();
    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(p.hwnd, &pid);
    const auto age = GetTickCount64() - copy.stamp;
    const bool identity =
        IsWindow(p.hwnd) && tid == copy.tid && pid == copy.pid;
    const bool iconic = identity && IsIconic(p.hwnd);
    const bool zoomed = identity && !iconic && IsZoomed(p.hwnd);
    const bool work = CloseRect(p.work, copy.work, 1);
    const bool rect = CloseRect(p.rect, copy.target, 2);
    const bool arranged =
        identity && !iconic && !zoomed && OccupancyArranged(p.hwnd);
    // Retain the existing synchronous placement grace, but only confirmed
    // arranged entries can survive it. No time-based expiry of confirmed entries: the identity
    // check above is what rejects a closed window (build 19.4).
    const bool pending = !copy.confirmed && age <= 1000;
    const bool provisional = pending && copy.ownerTid == GetCurrentThreadId();
    const bool match = identity && !iconic && !zoomed && work && rect &&
                       (arranged || provisional);
    const bool retain = identity && !zoomed &&
                        (match || (iconic && (copy.confirmed || pending)) ||
                         (!iconic && work && pending));
    bool current = false, reportLong = false;
    {
        OccupancyLock lock;
        for (auto& e : g_occupancy)
            if (e.hwnd == copy.hwnd && e.serial == copy.serial) {
                current = true;
                if (!retain)
                    e = {};
                else {
                    if (match && arranged)
                        e.confirmed = true;
                    reportLong = age > 120000 && !e.reportedLong;
                    if (reportLong)
                        e.reportedLong = true;
                }
                break;
            }
    }
    if (g_diagLogging.load())
        Wh_Log(L"OCC check hwnd=%p matched=%d age=%llu", p.hwnd,
               int(match && current), age);
    if (g_diagLogging.load() &&
        (reportLong || !retain || (match && arranged && !copy.confirmed)))
        WCSL_TRACE(
            L"OCC152 hwnd=%p age=%llu identity=%d iconic=%d zoomed=%d work=%d rect=%d arranged=%d confirmed=%d pending=%d retain=%d current=%d",
            p.hwnd, age, int(identity), int(iconic), int(zoomed), int(work),
            int(rect), int(arranged), int(copy.confirmed), int(pending),
            int(retain), int(current));
    SetLastError(saved);
    return match && current;
}
bool __cdecl ShellViewSnapped_Hook(void* view) {
    OccupancyProbe probe{};
    ScopedValue<OccupancyProbe*> scope(g_occupancyProbe, &probe);
    return ShellViewSnapped_Original(view);
}
HWND __cdecl ShellViewWindow_Hook(void* view) {
    void* caller = __builtin_return_address(0);
    HWND hwnd = ShellViewWindow_Original(view);
    if (g_occupancyProbe && ShellCaller(caller, g_ret.viewWindow))
        g_occupancyProbe->hwnd = hwnd;
    return hwnd;
}
bool __cdecl ShellValidRegion_Hook(int region) {
    void* caller = __builtin_return_address(0);
    bool valid = ShellValidRegion_Original(region);
    if (g_diagLogging.load() && !valid && region == 0 && g_occupancyReady &&
        g_occupancyProbe && g_occupancyProbe->observed &&
        ShellCaller(caller, g_ret.validFromSnapped)) {
        static std::atomic<unsigned> samples{0};
        if (samples.fetch_add(1, std::memory_order_relaxed) < 100)
            WCSL_TRACE(L"OCC probe hwnd=%p rect=(%ld,%ld,%ld,%ld)",
                       g_occupancyProbe->hwnd, g_occupancyProbe->rect.left,
                       g_occupancyProbe->rect.top, g_occupancyProbe->rect.right,
                       g_occupancyProbe->rect.bottom);
    }
    if (valid && g_occupancyReady && g_occupancyProbe &&
        ShellCaller(caller, g_ret.validFromSnapped) &&
        g_occupancyProbe->observed) {
        const DWORD saved = GetLastError();
        if (!IsIconic(g_occupancyProbe->hwnd))
            ForgetOccupancy(g_occupancyProbe->hwnd);
        SetLastError(saved);
    }
    if (!valid && region == 0) {
        if (kExperimentAllowCustomRegionZero && g_allowRegionZeroInTrigger &&
            g_triggerRectVerified &&
            ShellCaller(caller, g_ret.validFromAssist)) {
            Wh_Log(
                L"FIX IsValidSnapRegion: region=0 native=0 override=1 caller=%p",
                caller);
            return true;
        }
        if (g_occupancyReady && g_occupancyProbe &&
            ShellCaller(caller, g_ret.validFromSnapped) &&
            RecognizeOccupancy(*g_occupancyProbe)) {
            Wh_Log(L"OCC region=0 override=%d hwnd=%p",
                   kExperimentRecognizeCustomSnappedWindow,
                   g_occupancyProbe->hwnd);
            return kExperimentRecognizeCustomSnappedWindow;
        }
    }
    return valid;
}
// Scoped to synchronous calls on the same thread. Never arm a picker session.
std::atomic<bool> g_barAssistSite{false};
struct RegionTrace {
    void* owner;
    unsigned count = 0;
    const RECT* regions = nullptr;
    unsigned size = 0;
    RECT anchor{}, work{};
    bool anchored = false;
};
// Never authorizes placement. A verified successful Assist pick may be remembered
// for the existing exact-window occupancy check, like a guided picker selection.
struct BarMeasurements {
    GuidedExperimentState layout{};
    ULONGLONG start = 0;
    int first = -1;
    void* owner = nullptr;
    int match(const RECT& r, void* self, ULONGLONG now) const {
        if (!self || first < 0 || now - start > 90000 ||
            (owner && owner != self))
            return -1;
        int idx = FindZone(layout, r, layout.remaining);
        return owner || idx == first ? idx : -1;
    }
};
thread_local BarMeasurements g_barMeasurements{};
thread_local unsigned long long g_barSerial = 0;
bool Occupied(const BarMeasurements& live,
              unsigned long long serial,
              unsigned long long prior,
              ULONGLONG start,
              int zone,
              const RECT& target,
              void* owner,
              ULONGLONG now,
              HRESULT result,
              unsigned windows,
              unsigned apis) {
    return result == 0 && windows == 1 && apis == 1 && serial &&
           serial == prior && start == live.start && now >= start &&
           zone >= 0 && unsigned(zone) < live.layout.zoneCount158() &&
           live.layout.partial158(zone) &&
           live.match(target, owner, now) == zone &&
           CloseRect(target, live.layout.zones[zone], 0);
}
int BarAssistZone(const RegionTrace& t,
                  const RECT& r,
                  BarMeasurements* out = nullptr) {
    if (!t.anchored || t.count != 1 || !t.regions || !t.size ||
        t.size >= kCapacity || !CloseRect(r, t.regions[0]))
        return -1;
    auto convert = [](RECT v) {
        return TraceRect{float(v.left), float(v.top),
                         float(double(v.right) - v.left),
                         float(double(v.bottom) - v.top)};
    };
    TraceRect anchor = convert(t.anchor), others[kCapacity]{};
    for (unsigned i = 0; i < t.size; ++i)
        others[i] = convert(t.regions[i]);
    GuidedExperimentState check{};
    if (!MatchPicker(&anchor, t.size, others, check) ||
        !BarEligible(check.zoneCount158()) || !CloseRect(check.work, t.work) ||
        check.partial158(check.selected))
        return -1;
    int zone = FindZone(check, r, check.remaining);
    if (out && zone >= 0)
        *out = {check, GetTickCount64(), zone, nullptr};
    return zone >= 0 && check.partial158(zone) ? zone : -1;
}
thread_local RegionTrace* g_regionTrace = nullptr;
// Diagnostic only. Keep numeric identity, never dereference a past controller.
struct Failure {
    ULONG_PTR controller{};
    ULONGLONG at{};
    int zone{};
    int consume(ULONG_PTR owner, ULONGLONG now, ULONGLONG& age) {
        const auto old = *this;
        *this = {};
        age = old.controller ? now - old.at : 0;
        if (!old.controller || age > 90000)
            return -1;
        return old.controller >= 0x28 && old.controller - 0x28 == owner ? 1 : 0;
    }
};
thread_local Failure g_failure{};
// Observe existing callbacks without consuming the next-picker correlation.
void TraceLife(const wchar_t* event, void* self, int result) {
    DWORD saved = GetLastError();
    auto copy = g_failure;
    ULONGLONG age{};
    const int same =
        copy.consume(reinterpret_cast<ULONG_PTR>(self), GetTickCount64(), age);
    WCSL_TRACE(
        L"LIFE117 event=%ls tid=%lu owner=%p result=%d priorZone=%d ageMs=%llu same=%d active=%d",
        event, GetCurrentThreadId(), self, result, g_failure.zone, age, same,
        int(FreshSession()));
    SetLastError(saved);
}

HRESULT __cdecl ShellAssistTriggered_Hook(void* self,
                                          const void* target,
                                          void* monitor,
                                          const void* windows,
                                          void* layout,
                                          int flags,
                                          int extra,
                                          bool* shown) {
    void* caller = __builtin_return_address(0);
    RECT r{};
    RegionTrace* trace = g_regionTrace;
    if (!trace) {
        const auto prev = g_failure;
        ULONGLONG age{};
        const int same = g_failure.consume(reinterpret_cast<ULONG_PTR>(self),
                                           GetTickCount64(), age);
        WCSL_TRACE(
            L"FOLLOW116 outside tid=%lu owner=%p priorZone=%d ageMs=%llu same=%d active=%d",
            GetCurrentThreadId(), self, prev.zone, age, same,
            int(FreshSession()));
        RECT dest{};
        bool ok = TraceRead(target, &dest, sizeof(dest));
        auto base = g_experimentShellBase.load();
        auto addr = reinterpret_cast<ULONG_PTR>(caller);
        WCSL_TRACE(
            L"PATH outsideRegions pickerSite=%d callerRva=%llX readable=%d rect=(%ld,%ld,%ld,%ld)",
            ShellCaller(caller, g_ret.assistFromAdvance),
            static_cast<unsigned long long>(InShellCode(caller) ? addr - base
                                                                : 0),
            ok, dest.left, dest.top, dest.right, dest.bottom);
    }
    if (trace) {
        ++trace->count;
        RECT observed{};
        bool ok = TraceRead(target, &observed, sizeof(observed));
        WCSL_TRACE(
            L"REGIONS trigger owner=%d site=%d readable=%d rect=(%ld,%ld,%ld,%ld)",
            self == trace->owner, ShellCaller(caller, g_ret.assistFromTrigger),
            ok, observed.left, observed.top, observed.right, observed.bottom);
    }
    const auto controller =
        reinterpret_cast<ULONG_PTR>(g_guidedExperiment.controller);
    const bool active =
        FreshSession() && controller >= 0x28 &&
        reinterpret_cast<ULONG_PTR>(self) == controller - 0x28 &&
        ShellCaller(caller, g_ret.assistFromAdvance);
    int index =
        active && TraceRead(target, &r, sizeof(r))
            ? FindZone(g_guidedExperiment, r, g_guidedExperiment.remaining)
            : -1;
    if (FreshSession() && !active)
        WCSL_TRACE(L"ORDER Trigger skipped controllerMatch=%d callerMatch=%d",
                   controller >= 0x28 &&
                       reinterpret_cast<ULONG_PTR>(self) == controller - 0x28,
                   ShellCaller(caller, g_ret.assistFromAdvance));
    BarMeasurements measured{};
    int bar = -1;
    if (g_enabled && BarEligible(kPrototypeZoneCount) && trace &&
        (trace->size < 6 || g_image.load()) && !active && !FreshSession() &&
        g_barAssistSite.load() && self == trace->owner &&
        ShellCaller(caller, g_ret.assistFromTrigger) &&
        TraceRead(target, &r, sizeof(r)))
        bar = BarAssistZone(*trace, r, &measured);
    // v0.2.204: any zone of the layout, for the same reason as RememberOccupancy.
    const bool allow =
        kExperimentAllowCustomRegionZero &&
        (bar >= 0 ||
         (index >= 0 && unsigned(index) < g_guidedExperiment.zoneCount158()));
    const RECT work = bar >= 0 ? trace->work : g_guidedExperiment.work;
    if (trace)
        WCSL_TRACE(L"REGIONS first zone=%d anchored=%d allow=%d", bar + 1,
                   trace->anchored, allow);
    ScopedExperimentFlag scope(g_allowRegionZeroInTrigger, allow);
    ScopedExperimentFlag verified(g_triggerRectVerified, false);
    ScopedValue<const RECT*> targetScope(g_triggerTarget, &r);
    ScopedValue<const RECT*> workScope(g_triggerWork, &work);
    if (active)
        Wh_Log(L"FIX Trigger zone=%d remaining=0x%X allow=%d utc100ns=%llu",
               index + 1, g_guidedExperiment.remaining, allow, Utc());
    const bool observe107 =
        !trace && ShellCaller(caller, g_ret.assistFromAdvance);
    if (observe107)
        TraceInputOwner(L"picker-before", nullptr);
    HRESULT hr = ShellAssistTriggered_Original(self, target, monitor, windows,
                                               layout, flags, extra, shown);
    if (observe107)
        TraceInputOwner(L"picker-after", nullptr);
    if (trace) {
        if (!FAILED(hr) && measured.first >= 0) {
            ++g_barSerial;
            g_barMeasurements = measured;
            WCSL_TRACE(L"BARFRAME armed first=%d", measured.first + 1);
        }
        bool shownValue = false;
        bool ok = shown && TraceRead(shown, &shownValue, sizeof(shownValue));
        WCSL_TRACE(L"REGIONS result hr=0x%08lX readable=%d shown=%d",
                   static_cast<unsigned long>(hr), ok, shownValue);
    }
    if (active) {
        bool displayed = false;
        bool readable = TraceRead(shown, &displayed, sizeof(displayed));
        Wh_Log(
            L"FIX Trigger exit hr=0x%08lX shownReadable=%d shown=%d utc100ns=%llu",
            static_cast<unsigned long>(hr), readable, displayed, Utc());
        if (FAILED(hr) || index < 0)
            g_guidedExperiment = {};
        else if (readable && displayed &&
                 reinterpret_cast<ULONG_PTR>(g_guidedExperiment.controller) ==
                     controller) {
            g_guidedExperiment.remaining &= ~(1u << index);
            g_guidedExperiment.displayedZone = index;
        }
    }
    return hr;
}
// Observe the decision Windows already makes, only from OnWindowArrangementEvent.
// Observe synchronous calls on this thread only. No target pointers retained.
struct Route {
    HWND hwnd{};
    unsigned windows{}, apis{};
    DWORD flags{}, state{}, options{};
    int kind{};
    bool after{};
    void window(HWND w, DWORD f) {
        if (w && w == hwnd && ++windows == 1)
            flags = f;
    }
    void api(HWND w, HWND insert, DWORD st, DWORD opt, int k) {
        if (w && w == hwnd && ++apis == 1) {
            after = insert != nullptr;
            state = st;
            options = opt;
            kind = k;
        }
    }
    void report(const wchar_t* path, int zone, int input, HRESULT hr) const {
        if (!Diag())
            return;  // trace only (build 18)
        const DWORD saved = GetLastError();
        WCSL_TRACE(
            L"PATH134 route=%ls tid=%lu hwnd=%p zone=%d input=%d windows=%u flags=0x%lX apis=%u after=%d state=%lu options=0x%lX kind=%d hr=0x%08lX",
            path, GetCurrentThreadId(), hwnd, zone, input, windows, flags, apis,
            int(after), state, options, kind, static_cast<unsigned long>(hr));
        SetLastError(saved);
    }
};
thread_local Route* g_route = nullptr;
using Active123_t = bool(__cdecl*)(void*);
Active123_t Active123_Original = nullptr;
bool __cdecl Active123_Hook(void* self) {
    void* caller = __builtin_return_address(0);
    const bool value = Active123_Original(self);
    const DWORD saved = GetLastError();
    if (ShellCaller(caller, g_ret.activeFromEvent)) {
        auto copy = g_failure;
        ULONGLONG age{};
        const int same = copy.consume(reinterpret_cast<ULONG_PTR>(self),
                                      GetTickCount64(), age);
        WCSL_TRACE(
            L"ACTIVE123 tid=%lu owner=%p native=%d priorZone=%d same=%d ageMs=%llu",
            GetCurrentThreadId(), self, int(value), g_failure.zone, same, age);
    }
    SetLastError(saved);
    return value;
}
HRESULT __cdecl ShellCancel_Hook(void* self) {
    TraceLife(L"cancel", self, 0);
    g_barMeasurements = {};
    g_guidedExperiment = {};
    const HRESULT hr117 = ShellCancel_Original(self);
    TraceLife(L"cancel-return", self, static_cast<int>(hr117));
    return hr117;
}
// EndGuidedSnapAssist receives an indirect by-value native vector in R8.
// Forward the same pointer without inspecting or destroying its contents.
// EndGuidedSnapAssist takes its vector BY VALUE and frees it itself - settled from the
// disassembly, not by experiment: the by-value vector arrives as a pointer in R8 and the
// function ends in a jump to vector<unsigned __int64>::_Tidy on it. This hook only passes the
// native pointer back through untouched, which is the one safe thing to do with it. Anything
// that ever calls this directly must hand it an all-null vector and never a mod-owned buffer,
// or Explorer frees memory it does not own.
void __cdecl ShellEnd_Hook(void* self, int result, void* nativeVector) {
    TraceLife(L"end", self, result);
    g_barMeasurements = {};
    const auto controller =
        reinterpret_cast<ULONG_PTR>(g_guidedExperiment.controller);
    if (controller >= 0x28 &&
        reinterpret_cast<ULONG_PTR>(self) == controller - 0x28) {
        Wh_Log(L"FIX session ended result=%d", result);
        g_guidedExperiment = {};
    }
    ShellEnd_Original(self, result, nativeVector);
}
// Read-only attribution of the native SnapWindows dispatcher loop: a call from twinui whose last
// 33 bytes are the dispatcher's. Its own call operand is wildcarded, because it is the distance to
// the CFG dispatch thunk and changes with every build.
bool Batch(const void* origin) {
    return InShellCode(origin) &&
           EndsWith(origin, sigBatchCall, ARRAYSIZE(sigBatchCall));
}
HRESULT __cdecl ShellZOrder_Hook(void* self,
                                 unsigned long long id,
                                 unsigned long long other,
                                 const void* target,
                                 int options) {
    // A native suggestion can overlap the last Assist layout. It owns its
    // own set of windows. Forward every call, including repeated passes.
    const DWORD entry148 = GetLastError();
    const void* origin147 = __builtin_return_address(0);
    const bool batch147 = Batch(origin147);
    const bool assist148 = !batch147;
    SetLastError(entry148);
    TraceRect f{};
    RECT r{};
    int idx = assist148 && FreshSession() && TraceRead(target, &f, sizeof(f)) &&
                      ToIntegerRect(f, r)
                  ? FindZone(g_guidedExperiment, r,
                             (1u << g_guidedExperiment.zoneCount158()) - 1)
                  : -1;
    int measuredZone = -1;
    RECT measuredRect{};
    const auto measuredStart = g_barMeasurements.start;
    const auto serial136 = g_barSerial;
    if (assist148 && !FreshSession() && kTraceShellAssist) {
        TraceRect observed{};
        RECT dest{};
        if (TraceRead(target, &observed, sizeof(observed)) &&
            ToIntegerRect(observed, dest)) {
            measuredRect = dest;
            measuredZone =
                g_barMeasurements.match(dest, self, GetTickCount64());
            WCSL_TRACE(
                L"REGIONS untracked ZOrder id=%llu rect=(%ld,%ld,%ld,%ld)", id,
                dest.left, dest.top, dest.right, dest.bottom);
        }
    }
    if (assist148 && FreshSession())
        WCSL_TRACE(
            L"ORDER Assist id=%llu targetZone=%d trackedZone=%d remaining=0x%X",
            id, idx + 1, g_guidedExperiment.displayedZone + 1,
            g_guidedExperiment.remaining);
    // The trigger may only identify the first suggestion. Subsequent
    // calls must use the same component and an unfilled session target.
    auto& session = g_guidedExperiment;
    const auto controller = session.controller;
    const auto armed = session.armedAt;
    const unsigned bit = idx >= 0 ? (1u << idx) : 0;
    const bool direct = idx >= 0 && idx == session.displayedZone;
    const bool continuation = self && self == session.assistOwner &&
                              session.placedMask && (session.remaining & bit);
    if ((!direct && !continuation) || (session.placedMask & bit) ||
        idx == session.selected)
        idx = -1;
    ForgetOccupancy(ShellIdToHwnd(id));
    // The native method converts id directly to the HWND passed to SnapWindow.
    // Register before the call to cover synchronous arrangement callbacks; roll back on failure.
    if (idx >= 0)
        RememberOccupancy(id, g_guidedExperiment, idx);
    if (g_diagLogging.load() && idx >= 0)
        WCSL_TRACE(L"OCC ZOrder id=%llu other=%llu zone=%d options=%d", id,
                   other, idx + 1, options);
    Route path134{ShellIdToHwnd(id)};
    HRESULT hr;
    {
        ScopedValue<Route*> scope134(g_route, &path134);
        hr = ShellZOrder_Original(self, id, other, target, options);
    }
    const DWORD saved147 = GetLastError();
    WCSL_TRACE(
        L"BATCH147 verified=%d shellCode=%d input=%d firstIdMatch=%d tracked=%d measured=%d",
        int(batch147), int(InShellCode(origin147)), options, int(id == other),
        idx + 1, measuredZone + 1);
    path134.report(batch147 ? L"batch147" : L"zorder",
                   (idx >= 0 ? idx : measuredZone) + 1, options, hr);
    if (batch147) {
        TraceRect native148{};
        RECT rect148{};
        const bool ok148 = TraceRead(target, &native148, sizeof(native148)) &&
                           ToIntegerRect(native148, rect148);
        WCSL_TRACE(
            L"NATIVE148 id=%llu first=%llu readable=%d rect=(%ld,%ld,%ld,%ld)",
            id, other, int(ok148), rect148.left, rect148.top, rect148.right,
            rect148.bottom);
    }
    SetLastError(saved147);
    if (!FAILED(hr) && measuredZone >= 0) {
        if (g_barSerial == serial136 &&
            g_barMeasurements.start == measuredStart &&
            g_barMeasurements.first >= 0) {
            const DWORD saved136 = GetLastError();
            if (idx < 0 && !FreshSession() &&
                Occupied(g_barMeasurements, g_barSerial, serial136,
                         measuredStart, measuredZone, measuredRect, self,
                         GetTickCount64(), hr, path134.windows, path134.apis)) {
                RememberOccupancy(id, g_barMeasurements.layout, measuredZone);
                Wh_Log(L"ASSIST136 verified zone=%d hwnd=%p", measuredZone + 1,
                       path134.hwnd);
            }
            SetLastError(saved136);
            g_barMeasurements.owner = self;
            g_barMeasurements.layout.remaining &= ~(1u << measuredZone);
        }
        WCSL_TRACE(L"BARFRAME selected zone=%d id=%llu", measuredZone + 1, id);
        QueueStateSample(ShellIdToHwnd(id), 0, measuredZone + 1, measuredRect,
                         true);
    }
    if (FAILED(hr))
        ForgetOccupancy(ShellIdToHwnd(id));
    else if (idx >= 0) {
        if (session.controller == controller && session.armedAt == armed &&
            FreshSession()) {
            session.placedMask |= bit;
            session.assistOwner = self;
            Wh_Log(L"ASSIST placed zone=%d continuation=%d mask=0x%X", idx + 1,
                   !direct, session.placedMask);
        }
        QueueStateSample(ShellIdToHwnd(id), 0, idx + 1, r, true);
    }
    return hr;
}

// Hidden return storage verified in the x64 disassembly of both projected getters.
using ShellDragGetter_t = void*(__cdecl*)(void*, void*);
using ShellGuidedStart_t = HRESULT(__cdecl*)(void*, unsigned int, void*);
ShellDragGetter_t ShellDragPosition_Original = nullptr;
ShellDragGetter_t ShellDragPositions_Original = nullptr;
ShellGuidedStart_t ShellGuidedStart_Original = nullptr;
void* __cdecl ShellDragPosition_Hook(void* self, void* storage) {
    void* caller = __builtin_return_address(0);
    void* result = ShellDragPosition_Original(self, storage);
    TraceRect r{};
    WCSL_TRACE(L"SHELL DragPosition tid=%lu self=%p storage=%p",
               GetCurrentThreadId(), self, storage);
    if (result == storage && TraceRead(storage, &r, sizeof(r)))
        LogTraceRect(L"drag-target", 0, r);
    if (kTraceShellCallers)
        LogShellCodeAddress(L"drag-target-caller", 0, caller);
    return result;
}
void* __cdecl ShellDragPositions_Hook(void* self, void* storage) {
    void* caller = __builtin_return_address(0);
    void* result = ShellDragPositions_Original(self, storage);
    struct View {
        const void* data;
        unsigned int count;
    } v{};
    WCSL_TRACE(L"SHELL DragPositions tid=%lu self=%p storage=%p",
               GetCurrentThreadId(), self, storage);
    // Native com_array owns the returned allocation. Observe only, never free or retain it.
    if (result == storage && TraceRead(storage, &v, sizeof(v)))
        LogShellFloatArray(L"drag-layout", v.data, v.count);
    if (kTraceShellCallers)
        LogShellCodeAddress(L"drag-layout-caller", 0, caller);
    return result;
}
// v0.2.16: observe the provider response and its immediate message boundary.
// Exact signatures and field offsets are derived from the December binary.
// No modifications to any native payload, result, or existing guided/occupancy path.
using ShellArrangementRects_t = void(__cdecl*)(void*, void*);
using ShellArrangementMessage_t = LRESULT(__cdecl*)(void*,
                                                    UINT,
                                                    WPARAM,
                                                    LPARAM);
using ShellTryHit_t = void*(__cdecl*)(void*, const void*);
ShellArrangementRects_t ShellArrangementRects_Original = nullptr;
ShellArrangementMessage_t ShellArrangementMessage_Original = nullptr;
ShellTryHit_t ShellTryHit_Original = nullptr;
std::atomic<unsigned> g_arrangementSamples{0}, g_arrangementMessageSamples{0};
std::atomic<unsigned> g_traceLimit{512};
// Zero means invalid to DropBeginQuery. Never emit zero, including on rollover.
unsigned Next(std::atomic<unsigned>& counter) {
    unsigned seq;
    do {
        seq = counter.fetch_add(1, std::memory_order_relaxed) + 1u;
    } while (!seq);
    return seq;
}
thread_local unsigned g_arrangementSequence = 0;
thread_local bool g_arrangementQuery = false;
std::atomic<bool> g_arrangementSubstitutionReady{false};
// v0.2.20: observational lifecycle probes. Never infer a successful drop
// from reset, key state, or an end event alone. No retained COM references.
using DragEnd_t = void(__cdecl*)(void*);
using DragReset_t = void(__cdecl*)(void*, const void*);
using ShellReset_t = HRESULT(__cdecl*)(void*);
using DragEvent_t = HRESULT(__cdecl*)(void*, void*, const void*);
DragEnd_t DragEnd_Original = nullptr;
DragReset_t DragReset_Original = nullptr;
ShellReset_t ShellReset_Original = nullptr;
DragEvent_t DragSizeEvent_Original = nullptr,
            ArrangementEvent_Original = nullptr;
std::atomic<unsigned> g_lifecycleSamples{0};

// v0.2.21/22: cross-thread drag session. No retained native object.
// A dedicated message pump owns both low-level hooks. The callbacks do no work beyond recording
// a transition. The one Wh_Log in them reports an injected release, which for anyone driving the
// pointer through SendInput - voice control and eye control do - is every release they make,
// not a rare event; it is not behind the diagnostic setting, only behind Windhawk's own logging
// for this mod. Whether a Remote Desktop session's input carries the injected flag has not been
// measured here, so nothing in this mod assumes either way.
// Only the primary button transition and cancellation indicators during a
// recognized drag are retained. The lock protects plain data, never native calls.
// One transient foreground sample under DropLock. No titles or click locations.
// Only output a category for a real move, never use the result for placement.
struct Down126 {
    HWND fg{};
    DWORD tick{};
    bool right{};
    int classify(HWND target,
                 DWORD targetPid,
                 DWORD owner,
                 DWORD shell,
                 bool swapped,
                 DWORD now) const {
        if (!fg || !target || !owner || !targetPid || !shell ||
            right != swapped || DWORD(now - tick) > 2000)
            return -1;
        if (fg == target)
            return owner == targetPid ? 1 : -1;
        if (owner == shell)
            return 2;
        return owner == targetPid ? 3 : 0;
    }
};
Down126 g_down{};
struct DropProbe {
    unsigned generation = 0, query = 0;
    HWND hwnd = nullptr;
    DWORD pid = 0, tid = 0, providerTid = 0;
    void* provider = nullptr;
    ULONGLONG start = 0, releasedAt = 0, selectedAt = 0;
    RECT target{}, boundary{};
    RECT selectedWork{};
    unsigned long long selectedMonitor = 0;
    POINT releasePoint{};
    bool active = false, pending = false, cancelled = false, released = false;
    bool releaseOver = false, phase3 = false, phase3Complete = false,
         releaseBeforePhase3 = false, nativeArrangement = false;
    bool swapped = false, sawUnsnap = false, sawCustom = false;
    bool reducedMotion104 = false;
    bool click115 = false;
    bool upgrade197 =
        false;  // v0.2.197 confirm click offered after a self-place
    // v0.2.221: set when this drag's key state cannot be read - see MoveLoopActive.
    bool keyBlind = false;
    // An injected mouse-up does not invalidate the drop. Refusing one would also refuse
    // self-place, which needs no privilege at all, and the people it would refuse are the ones
    // using voice control, eye control or remote desktop - software that produces every click
    // they make. The rule is that the MOD must not fabricate input, not that input the USER
    // produced through assistive software is worth less. So a release is accepted either way
    // and recorded here; the guided arrange still demands a physical click, which is what
    // carries the authority (ClickEdge).
    bool injectedRelease = false;
    // v0.2.221.1: where the window was when the drag began. Escape restores it there; a real
    // release leaves it where it was dropped. For a blind drag that difference is the only
    // honest way to tell the two apart, because the Escape key is unreadable too.
    RECT startRect{};
    bool startRectOk = false;
    unsigned slot167 = 0;
};
SRWLOCK g_dropLock = SRWLOCK_INIT;
struct DropLock {
    DropLock() { AcquireSRWLockExclusive(&g_dropLock); }
    ~DropLock() { ReleaseSRWLockExclusive(&g_dropLock); }
};
DropProbe g_drop{};
unsigned g_dropGeneration = 0;
// Protected by g_dropLock. Changes even after session consumption so a
// cancellation or new native event during factory acquisition vetoes commit.
unsigned long long g_dropEpoch = 0;
// One deferred request. Only plain copied state; no queued code pointers.
struct DeferredDrop {
    DropProbe probe{};
    unsigned long long epoch = 0;
    ULONGLONG due = 0;
    bool posted = false;
};
DeferredDrop g_confirmDrop{};
DeferredDrop g_pending{};  // DropLock
DeferredDrop
    g_selfPlace188Drop{};  // DropLock; v0.2.188 click-free middle-zone placement
// v0.2.188 development switch: place enclosed middle zones ourselves (no click)
// instead of the native recovery click. Edge zones are never affected.
std::atomic<bool> g_selfPlace{
    true};  // v0.2.211: ApplyProfile no longer sets it
constexpr UINT kSelfPlaceMsg = WM_APP + 0x188;
// v0.2.191 development probe: suppress the native edge-zone arrangement (action=0
// route) and self-place edge zones too, so edges are instant. Independent of
// MiddlePlacement; reuses the self-place worker path on release.
std::atomic<bool> g_edgePlace{true};
// v0.2.193 Phase 2 probe: after a self-place, ask the native guided path to raise
// Snap Assist for the zones we left empty. Window is already placed; the call is
// made only for its Assist side effect. Default off.
// v0.2.196 confirmation-button anchor. true centres the button on the Snap Bar zone
// card the window was released over, so the pointer is already inside it; false keeps
// the v115 position below the release point. Affects placement of the button only.
std::atomic<bool> g_recoveryZone{true};
// v0.2.197: after a self-place the window is already in its zone, but Windows does
// not know a snap happened. Offer the zero-travel confirm button; a real click
// carries the input attribution the drag release cannot, so the guided path can
// give the window a native arranged state, Snap Assist and a snap group.
std::atomic<bool> g_snapUpgrade{true};
// v0.2.189 instant snap: disable the DWM placement animation per-window for the
// duration of a drag, so edge-zone native snaps are as snappy as self-placement.
std::atomic<bool> g_instantSnap{
    true};  // v0.2.211: ApplyProfile no longer sets it
std::atomic<HWND> g_instantApplied{
    nullptr};  // the window we disabled transitions on
constexpr DWORD kTransitionsForceDisabled =
    3;  // DWMWA_TRANSITIONS_FORCEDISABLED
void SetInstant(HWND w, BOOL disable) {
    if (w)
        DwmSetWindowAttribute(w, kTransitionsForceDisabled, &disable,
                              sizeof(disable));
}
void ClearInstant() {
    if (HWND prev = g_instantApplied.exchange(nullptr)) {
        SetInstant(prev, FALSE);
        Wh_Log(L"INSTANT189 cleared hwnd=%p", prev);
    }
}
void ApplyInstant(HWND w) {
    if (!g_instantSnap.load() || !w)
        return;
    ClearInstant();  // re-enable the previously dragged window
    SetInstant(w, TRUE);
    g_instantApplied.store(w);
    Wh_Log(L"INSTANT189 applied hwnd=%p", w);
}
struct Click115 {
    unsigned gen{}, step{};
    RECT bounds{};
    DWORD down{}, up{};
};
Click115 g_clickState{};  // protected by DropLock
bool ClickFresh(ULONGLONG release, ULONGLONG command, ULONGLONG now) {
    return release && command >= release && now >= command &&
           now - release <= 6000 && now - command <= 750;
}
// Account only for a physical down/up pair in the displayed button.
// Both messages must also be delivered to that button's thread.
bool ClickEdge(Click115& c,
               const DropProbe& d,
               WPARAM wp,
               const MSLLHOOKSTRUCT& e) {
    if (!c.gen || c.gen != d.generation || (e.flags & LLMHF_INJECTED) ||
        !PtInRect(&c.bounds, e.pt) ||
        DWORD(e.time - DWORD(d.releasedAt)) > 6000)
        return false;
    if (!c.step && wp == (d.swapped ? WM_RBUTTONDOWN : WM_LBUTTONDOWN)) {
        c.down = e.time;
        c.step = 1;
        return true;
    }
    if (c.step == 1 && wp == (d.swapped ? WM_RBUTTONUP : WM_LBUTTONUP) &&
        DWORD(e.time - c.down) <= 750) {
        c.up = e.time;
        c.step = 2;
        return true;
    }
    return false;
}
std::atomic<DWORD> g_dropObserverTid{0};
std::atomic<UINT> g_dropDispatchMessage{0};
using DropDispatch_t = LRESULT(WINAPI*)(const MSG*);
DropDispatch_t DropDispatch_Original = nullptr;
void DropCommit(const DropProbe&, unsigned long long, ULONGLONG = 0);

std::atomic<ULONG_PTR> g_dropCommitBase{0};
// The two WinRT ABI wrappers the drop commit calls through, resolved by their symbols. The names
// carry the full signatures, GetForWorkArea(Rect, void**) and SnapWindow(UINT64, Rect, UINT,
// Rect*), so a vtable slot equal to one of these is a call the mod knows the ABI of.
std::atomic<ULONG_PTR> g_dropWorkAreaMethod{0}, g_dropSnapMethod{0};
// Resolve-only, never called directly: the wrappers above, and the static GetForWorkArea they
// forward to. Their addresses are what the load-time checks compare against.
void* DropWorkArea_Original = nullptr;
void* DropWorkAreaImpl_Original = nullptr;
void* DropSnap_Original = nullptr;
constexpr GUID kDropFactoryIid{
    0xe4056eaa,
    0x837f,
    0x542f,
    {0x93, 0x53, 0xf1, 0x11, 0x62, 0x46, 0x61, 0xd0}};
constexpr GUID kDropManagerIid{
    0xd1a3849e,
    0x34e2,
    0x5ad2,
    {0x8c, 0x7a, 0x31, 0xc9, 0x9f, 0x26, 0xde, 0x2a}};
constexpr wchar_t kDropFactoryName[] =
    L"Windows.Internal.Shell.SnapComponent.DesktopSnapLayoutManager";
std::atomic<DWORD> g_mouseError{0}, g_keyboardError{0};
// True only while both low-level hooks are installed. They are installed per drag: the
// observer thread puts them in when a drag starts and takes them out once the drop, and
// anything it offers afterwards, has settled (InputHooksIdle). Between drags this is false.
std::atomic<bool> g_dropInputReady{false};
std::atomic<bool> g_dropStopping{false};
// The startup trial installed both hooks, so Windows (or security software) allows them.
std::atomic<bool> g_inputCapable{false};
// Last drag start, release or phase 3. The hooks stay for kInputLingerMs after it.
std::atomic<ULONGLONG> g_inputNeedTick{0};
// Orders a removal against a request, so a drag that starts while the hooks are being taken out
// either sees them still in place or finds them gone and asks again.
SRWLOCK g_inputLock = SRWLOCK_INIT;
// Build 18: a request waits on this instead of polling with Sleep(1), which slept a whole timer
// tick (15.6 ms) even though the hooks were in within a millisecond. Static storage, no handle,
// so nothing can be closed under a waiter. g_inputAnswers counts install attempts, success or
// not, so a failed install wakes the waiter too.
CONDITION_VARIABLE g_inputAnswered = CONDITION_VARIABLE_INIT;
unsigned g_inputAnswers = 0;  // g_inputLock
constexpr UINT kInputInstall = WM_APP + 0x017;
constexpr ULONGLONG kInputLingerMs = 10000;
constexpr DWORD kInputRequestWaitMs = 100;
HANDLE g_dropStopEvent = nullptr, g_dropThread = nullptr;
constexpr ULONGLONG kDropMaxAge = 30000, kDropEndGrace = 1500;
bool DropFresh(const DropProbe& d, ULONGLONG now) {
    return d.active && now >= d.start && now - d.start <= kDropMaxAge;
}
void DropInvalidate(DropProbe& d) {
    d.cancelled = true;
    d.pending = false;
}
// v0.2.177: what still depends on the published layouts after a save. A live
// drag, or a released drop whose commit or recovery click is still possible
// (ClickFresh accepts a click up to 6 s after release). Diagnostic route
// tracing (30 s) does not use layouts and no longer blocks an apply.
constexpr ULONGLONG kReleaseUseMs = 6000;
bool ReleaseOpen(const DeferredDrop& q, ULONGLONG now) {
    return q.probe.generation && q.probe.releasedAt &&
           now >= q.probe.releasedAt &&
           now - q.probe.releasedAt <= kReleaseUseMs;
}
bool DropUsesLayouts() {
    const auto now = GetTickCount64();
    DropLock lock;
    return DropFresh(g_drop, now) || ReleaseOpen(g_confirmDrop, now) ||
           ReleaseOpen(g_pending, now);
}
// Observational only. Event times use the low 32 bits of system uptime.
// Publish the latest drag identity under the existing lock. Keep it through
// DropEnd because an out-of-context notification may arrive later.
std::atomic<DWORD> g_previewTid{0};
// Preview thread owns this nonactivating popup. No input replay or capture.
// v0.2.197: the confirm button now serves three callers - ClickConfirm, the
// v125 post-failure recovery, and the self-place upgrade offer.
// v0.2.202: non-zero while a confirmation button is on screen. Read on every mouse
// move, so the common case must not touch the drop lock.
std::atomic<unsigned> g_confirmShown{0};
// v0.2.221.3: an elevated window cannot be self-placed at all (UIPI refuses SetWindowPos with
// ERROR_ACCESS_DENIED), and the guided arrange needs a real click on a window Explorer owns.
//
// Why a click, and why there is no automatic substitute: Windows grants the privileged arrange
// only to a process that owns the foreground window, or that has recently received genuine user
// input for it. A drag release of ANOTHER application's window gives neither. Faking either
// would mean fabricating input, so the click is not a workaround - it is the only thing that
// carries the authority.
//
// So for a blind drag the button is the only way the window can reach its zone, and it is
// offered even when the SnapUpgrade setting is off. The setting means "I do not want to press a
// button for Snap Assist"; it was never a vote against the window being placed.
std::atomic<bool> g_blindOffer{false};
bool ConfirmUiEnabled(bool blind = false) {
    return g_snapUpgrade.load() || blind;
}
// v0.2.202's leave test, shared from v0.2.221.2 by the low-level mouse hook and by the
// preview worker's cursor poll. Clears a pending offer and nothing else: it never places,
// never cancels a drag, never touches the epoch, and a press already in progress (c.step)
// is left alone. Returns the generation it dismissed, or 0.
constexpr LONG kLeaveMargin = 24;
unsigned ConfirmLeaveAt(POINT pt, bool blindOnly) {
    unsigned gen = 0;
    {
        DropLock lock;
        const auto& c = g_clickState;
        auto& q = g_confirmDrop;
        if (!c.gen || c.step || c.bounds.right <= c.bounds.left ||
            c.bounds.bottom <= c.bounds.top)
            return 0;
        if (!q.probe.click115 || q.posted || q.probe.generation != c.gen)
            return 0;
        if (blindOnly && !q.probe.keyBlind)
            return 0;
        const RECT r{c.bounds.left - kLeaveMargin, c.bounds.top - kLeaveMargin,
                     c.bounds.right + kLeaveMargin,
                     c.bounds.bottom + kLeaveMargin};
        if (PtInRect(&r, pt))
            return 0;
        gen = c.gen;
        q = {};
        g_clickState = {};
    }
    g_confirmShown.store(0);
    g_blindOffer.store(false);
    return gen;
}
// v0.2.221.3: the offer was a bare BUTTON control with the default dialog font and square
// corners, which is what a Win32 button has looked like since 1995. These three reads give it
// the shell's own appearance instead: the message font at the monitor's DPI, the Windows 11
// small corner radius, and the dark variant of the button theme when the system is dark.
// Everything about the click path is untouched - it is still a real BUTTON, still owned by
// Explorer, and still the thing the guided arrange checks.
// Touched only from the preview worker, which is the one thread that creates the button.
HFONT g_buttonFont = nullptr;
UINT g_buttonFontDpi = 0;
HFONT ButtonFont(UINT dpi) {
    if (g_buttonFont && g_buttonFontDpi == dpi)
        return g_buttonFont;
    NONCLIENTMETRICSW ncm{};
    ncm.cbSize = sizeof(ncm);
    if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm,
                                    0, dpi))
        return nullptr;
    const HFONT made = CreateFontIndirectW(&ncm.lfMessageFont);
    if (!made)
        return nullptr;
    if (g_buttonFont)
        DeleteObject(g_buttonFont);
    g_buttonFont = made;
    g_buttonFontDpi = dpi;
    return made;
}
void ReleaseButtonFont() {
    if (g_buttonFont)
        DeleteObject(g_buttonFont);
    g_buttonFont = nullptr;
    g_buttonFontDpi = 0;
}
bool ButtonDark() {
    DWORD value = 1, size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) != ERROR_SUCCESS)
        return false;
    return value == 0;
}
// The system accent, as DWM reports it. Falls back to the Windows default blue, which is
// also the mod's own logo colour, when the call fails.
COLORREF ButtonAccent() {
    DWORD argb = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque)))
        return RGB((argb >> 16) & 0xFF, (argb >> 8) & 0xFF, argb & 0xFF);
    return RGB(0x00, 0x78, 0xD4);
}
// Rec. 709 luma, 0..255. A user can set a pale accent (yellow, light green), and white text on
// one of those is unreadable - so the label follows the fill rather than being assumed white.
int Luma(COLORREF c) {
    return (2126 * GetRValue(c) + 7152 * GetGValue(c) + 722 * GetBValue(c)) /
           10000;
}
COLORREF Darken(COLORREF c, int percent) {
    const int r = GetRValue(c) * percent / 100,
              g = GetGValue(c) * percent / 100,
              b = GetBValue(c) * percent / 100;
    return RGB(r, g, b);
}
void PaintOffer(HWND button) {
    PAINTSTRUCT ps{};
    const HDC dc = BeginPaint(button, &ps);
    if (!dc)
        return;
    RECT rc{};
    GetClientRect(button, &rc);
    const bool pressed =
        (SendMessageW(button, BM_GETSTATE, 0, 0) & BST_PUSHED) != 0;
    const COLORREF accent = ButtonAccent();
    const COLORREF fill = pressed ? Darken(accent, 82) : accent;
    if (const HBRUSH brush = CreateSolidBrush(fill)) {
        FillRect(dc, &rc, brush);
        DeleteObject(brush);
    }
    // The one-pixel darker bottom edge Windows 11 draws under a filled button. It is the only
    // thing that stops the fill reading as a flat rectangle, and it disappears when pressed.
    if (!pressed) {
        RECT edge{rc.left, rc.bottom - 1, rc.right, rc.bottom};
        if (const HBRUSH line = CreateSolidBrush(Darken(accent, 78))) {
            FillRect(dc, &edge, line);
            DeleteObject(line);
        }
    }
    const int length = GetWindowTextLengthW(button);
    if (length > 0 && length < 256) {
        wchar_t text[256]{};
        if (GetWindowTextW(button, text, 256)) {
            const HFONT font =
                reinterpret_cast<HFONT>(SendMessageW(button, WM_GETFONT, 0, 0));
            const HGDIOBJ prior = font ? SelectObject(dc, font) : nullptr;
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc,
                         Luma(fill) < 150 ? RGB(255, 255, 255) : RGB(0, 0, 0));
            DrawTextW(dc, text, -1, &rc,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            if (prior)
                SelectObject(dc, prior);
        }
    }
    EndPaint(button, &ps);
}
// Build 17: a comctl32 subclass instead of replacing the window procedure. The chain needs no
// saved original procedure, cannot be broken by another subclass added later, and is removed
// on WM_NCDESTROY as the documentation asks.
constexpr UINT_PTR kOfferSubclassId = 0x5EC0;
LRESULT CALLBACK
OfferProc(HWND h, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR) {
    if (message == WM_ERASEBKGND)
        return 1;
    if (message == WM_PAINT) {
        PaintOffer(h);
        return 0;
    }
    if (message == WM_NCDESTROY)
        RemoveWindowSubclass(h, OfferProc, id);
    return DefSubclassProc(h, message, wp, lp);
}
void DressButton(HWND button, UINT dpi) {
    if (!button)
        return;
    constexpr DWORD kCornerPreference = 33;  // DWMWA_WINDOW_CORNER_PREFERENCE
    constexpr DWORD kRoundSmall = 3;         // DWMWCP_ROUNDSMALL
    DwmSetWindowAttribute(button, kCornerPreference, &kRoundSmall,
                          sizeof(kRoundSmall));
    if (ButtonDark())
        SetWindowTheme(button, L"DarkMode_Explorer", nullptr);
    if (const HFONT font = ButtonFont(dpi))
        SendMessageW(button, WM_SETFONT, WPARAM(font), TRUE);
    // Drawing only. The window stays a real BUTTON owned by Explorer, every message it does
    // not paint goes to the button's own procedure, and the click path is untouched - which
    // matters more here than anywhere else, because the guided arrange is authorised by a
    // genuine click on an Explorer-owned window and nothing else. Called on the thread that
    // created the button, as SetWindowSubclass requires. If it fails the button still works and
    // only looks like a plain Windows button.
    if (!SetWindowSubclass(button, OfferProc, kOfferSubclassId, 0))
        Wh_Log(L"BUTTON017 subclass failed; the button keeps the plain look");
}
struct ClickButton {
    HWND w{};
    unsigned gen{};
    bool pressed{};
    void close() {
        if (w)
            DestroyWindow(w);
        w = nullptr;
        gen = 0;
        pressed = false;
        g_confirmShown.store(0);
        g_blindOffer.store(false);
    }
    ~ClickButton() { close(); }
    void cancel() {
        DropLock guard;
        if (g_confirmDrop.probe.generation == gen && !g_confirmDrop.posted)
            g_confirmDrop = {};
    }
    void refresh() {
        // v0.2.221.2: for a blind drag the low-level mouse hook receives no motion at all
        // while the higher-integrity window owns the input, so v0.2.202's pointer-leave
        // dismissal never fires and the offer sits on screen until it expires. This worker
        // already runs at 16 ms while a button is up, so poll the cursor for that case
        // alone. GetCursorPos reads across integrity levels - it is what drives the preview
        // for these same drags - and the poll clears nothing the hook would not have.
        POINT cur{};
        if (w && g_confirmShown.load() && GetCursorPos(&cur)) {
            if (const unsigned gen202 = ConfirmLeaveAt(cur, true))
                Wh_Log(L"LEAVE202 gen=%u dismissed=pointer-left-poll", gen202);
        }
        const auto now = GetTickCount64();
        const HWND fg = GetForegroundWindow();
        DropProbe d{};
        bool expired126 = false;
        {
            DropLock guard;
            auto& q = g_confirmDrop;
            if (q.probe.click115 && !q.posted) {
                if (!ConfirmUiEnabled(q.probe.keyBlind) || g_drop.active ||
                    q.epoch != g_dropEpoch ||
                    q.probe.generation != g_dropGeneration ||
                    q.probe.hwnd != fg ||
                    !ClickFresh(q.probe.releasedAt, now, now)) {
                    expired126 = q.probe.generation == gen &&
                                 now >= q.probe.releasedAt &&
                                 now - q.probe.releasedAt > 6000;
                    q = {};
                } else
                    d = q.probe;
            }
        }
        if (gen != d.generation) {
            const unsigned prior126 = gen;
            close();
            if (prior126)
                Wh_Log(L"BUTTON126 dismissed gen=%u expired=%d", prior126,
                       int(expired126));
        }
        if (!d.generation || w)
            return;
        gen = d.generation;
        const auto& r = d.selectedWork;
        // v0.2.221.3: 196x46 was a pixel count, so the offer shrank as the display scaled.
        // Build 19.4: the DPI of the monitor the zone is on. The dragged window's own DPI is 96
        // for a DPI-unaware app on any monitor, which drew the button at two thirds of its size
        // on a 150% display.
        UINT dpi196 = MonitorDpi(
            MonitorFromRect(&d.selectedWork, MONITOR_DEFAULTTONEAREST));
        if (!dpi196)
            dpi196 = GetDpiForWindow(d.hwnd);
        if (dpi196 < 96 || dpi196 > 480)
            dpi196 = 96;
        const int width = MulDiv(196, int(dpi196), 96),
                  height = MulDiv(46, int(dpi196), 96);
        // v0.2.196: anchor the button on the Snap Bar zone card the window was
        // released over. The release audit already requires the release point to lie
        // inside d.boundary, so centring there leaves the pointer inside the button and
        // the confirmation click needs no travel. Falls back to the v115 position below
        // the release point when the card rect is unusable. Placement, validation and
        // cancellation are unchanged; only where the button is drawn differs.
        const bool zone196 = g_recoveryZone.load() &&
                             d.boundary.right > d.boundary.left &&
                             d.boundary.bottom > d.boundary.top;
        long x = 0, y = 0;
        if (zone196) {
            x = (d.boundary.left + d.boundary.right) / 2 - width / 2;
            y = (d.boundary.top + d.boundary.bottom) / 2 - height / 2;
            if (x + width > r.right)
                x = r.right - width;
            if (x < r.left)
                x = r.left;
            if (y + height > r.bottom)
                y = r.bottom - height;
            if (y < r.top)
                y = r.top;
        } else {
            x = d.releasePoint.x - width / 2;
            y = d.releasePoint.y + 48;
            if (x + width > r.right)
                x = r.right - width;
            if (x < r.left)
                x = r.left;
        }
        if (y + height > r.bottom || y < r.top || x + width > r.right ||
            x < r.left) {
            cancel();
            close();
            return;
        }
        const RECT anchor196{x, y, x + width, y + height};
        WCSL_TRACE(
            L"BUTTON196 gen=%u zone=%d rect=(%ld,%ld,%ld,%ld) underCursor=%d",
            gen, int(zone196), x, y, x + width, y + height,
            int(PtInRect(&anchor196, d.releasePoint) != FALSE));
        // v0.2.221.3: with the offer turned off, a blind drag still gets a button, because it
        // is the only route to the zone - but calling it "Show Snap Assist" would describe the
        // part of the job the user opted out of. It says what it does for them instead.
        const bool blindOnly = d.keyBlind && !g_snapUpgrade.load();
        const auto label =
            blindOnly ? L"Snap window"
                      : RecoveryLabel(r, d.target, d.slot167, d.upgrade197);
        if (!label) {
            cancel();
            close();
            return;
        }
        w = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"BUTTON",
                            label, WS_POPUP | BS_PUSHBUTTON, x, y, width,
                            height, nullptr, nullptr, GetModuleHandleW(nullptr),
                            nullptr);
        DressButton(w, dpi196);
        RECT bounds{};
        if (!w ||
            !SetWindowPos(
                w, HWND_TOPMOST, 0, 0, 0, 0,
                SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW) ||
            !GetWindowRect(w, &bounds) || !IsWindowVisible(w) ||
            GetForegroundWindow() != d.hwnd) {
            Wh_Log(L"CLICK115 gen=%u show-failed", gen);
            cancel();
            close();
            return;
        }
        {
            DropLock guard;
            g_clickState = {gen, 0, bounds, 0, 0};
        }
        g_confirmShown.store(gen);
        g_blindOffer.store(d.keyBlind);
        Wh_Log(L"CLICK115 gen=%u shown hwnd=%p blind=%d offer=%d label=%ls",
               gen, w, int(d.keyBlind), int(g_snapUpgrade.load()), label);
    }
    bool handle(const MSG& msg) {
        if (!w || msg.hwnd != w ||
            (msg.message != WM_LBUTTONDOWN && msg.message != WM_LBUTTONUP))
            return false;
        const bool down = msg.message == WM_LBUTTONDOWN;
        const auto now = GetTickCount64();
        const HWND fg = GetForegroundWindow();
        DWORD tid = 0;
        bool valid = false;
        {
            DropLock guard;
            auto& q = g_confirmDrop;
            const auto& c = g_clickState;
            valid = c.gen == gen && q.probe.generation == gen &&
                    q.probe.click115 && !q.posted &&
                    ConfirmUiEnabled(q.probe.keyBlind) &&
                    !g_dropStopping.load() && !g_drop.active &&
                    q.epoch == g_dropEpoch && g_dropGeneration == gen &&
                    q.probe.hwnd == fg &&
                    ClickFresh(q.probe.releasedAt, now, now) &&
                    PtInRect(&c.bounds, msg.pt) &&
                    (down ? !pressed && c.step >= 1 && msg.time == c.down
                          : pressed && c.step == 2 && msg.time == c.up);
            if (valid && !down) {
                q.due = now;
                q.posted = true;
                tid = q.probe.providerTid;
            }
        }
        Wh_Log(L"CLICK115 gen=%u down=%d valid=%d", gen, int(down), int(valid));
        if (!valid) {
            cancel();
            close();
            return true;
        }
        if (down) {
            pressed = true;
            SendMessageW(w, BM_SETSTATE, TRUE, 0);
            return true;
        }
        const auto marker = g_dropDispatchMessage.load();
        const bool sent =
            marker && tid && PostThreadMessageW(tid, marker, gen, 1);
        if (!sent) {
            DropLock guard;
            if (g_confirmDrop.probe.generation == gen)
                g_confirmDrop = {};
        }
        Wh_Log(L"CLICK115 gen=%u posted=%d", gen, int(sent));
        close();
        return true;
    }
};

struct MoveTrace {
    HWND hwnd{};
    unsigned gen{};
    DWORD start{}, release{}, pid{}, tid{};
    bool up{};
    DWORD endedAt{};
    bool ended{};
};
MoveTrace g_moveTrace{};
bool MoveTraceMatches(const MoveTrace& m,
                      HWND hwnd,
                      DWORD eventTime,
                      DWORD now) {
    return hwnd && hwnd == m.hwnd && m.gen && DWORD(now - m.start) <= 30000u &&
           DWORD(eventTime - m.start) <= DWORD(now - m.start);
}
void CALLBACK TraceMoveEnd(HWINEVENTHOOK,
                           DWORD event,
                           HWND hwnd,
                           LONG,
                           LONG,
                           DWORD sourceTid,
                           DWORD eventTime) {
    if (event != EVENT_SYSTEM_MOVESIZEEND || !hwnd || g_dropStopping.load())
        return;
    MoveTrace m;
    {
        DropLock guard;
        m = g_moveTrace;
    }
    DWORD now = GetTickCount();
    if (!MoveTraceMatches(m, hwnd, eventTime, now))
        return;
    DWORD pid = 0;
    if (GetWindowThreadProcessId(hwnd, &pid) != m.tid || pid != m.pid)
        return;
    RECT r{};
    BOOL ok = GetWindowRect(hwnd, &r);
    WCSL_TRACE(
        L"MOVE end gen=%u eventMs=%lu receivedMs=%lu sourceTid=%lu upSeen=%d upMs=%lu rectOK=%d current=(%ld,%ld,%ld,%ld)",
        m.gen, eventTime, now, sourceTid, m.up, m.release, ok, r.left, r.top,
        r.right, r.bottom);
}
// Owned exclusively by the observer pump. A late event can describe an
// earlier position than the one returned by GetWindowRect at delivery.
constexpr UINT kLocationRefresh = WM_APP + 0x529;
struct LocationWatch {
    HWINEVENTHOOK foreground106{};
    unsigned changes106{};
    HWINEVENTHOOK hook{};
    unsigned gen{}, samples{};
    RECT last{};
    bool have{};
};
LocationWatch g_location{};
bool LocationInRange(const MoveTrace& m, DWORD stamp, DWORD now) {
    return MoveTraceMatches(m, m.hwnd, stamp, now) &&
           (!m.up || DWORD(now - m.release) <= 1000u) &&
           (!m.ended || DWORD(now - m.endedAt) <= 1000u);
}
void CALLBACK TraceLocation(HWINEVENTHOOK hook,
                            DWORD event,
                            HWND hwnd,
                            LONG object,
                            LONG child,
                            DWORD tid,
                            DWORD stamp) {
    if (!hook || hook != g_location.hook ||
        event != EVENT_OBJECT_LOCATIONCHANGE || object != OBJID_WINDOW ||
        child != 0 || !hwnd || g_dropStopping.load())
        return;
    MoveTrace m;
    {
        DropLock guard;
        m = g_moveTrace;
    }
    const DWORD now = GetTickCount();
    if (hwnd != m.hwnd || m.gen != g_location.gen || tid != m.tid ||
        !LocationInRange(m, stamp, now) || g_location.samples >= 16)
        return;
    DWORD pid = 0;
    RECT r{};
    if (GetWindowThreadProcessId(hwnd, &pid) != m.tid || pid != m.pid ||
        !GetWindowRect(hwnd, &r))
        return;
    const RECT prev = g_location.last;
    const bool resized =
        g_location.have && (prev.right - prev.left != r.right - r.left ||
                            prev.bottom - prev.top != r.bottom - r.top);
    const bool report = !g_location.have || resized || m.up;
    g_location.last = r;
    g_location.have = true;
    if (report) {
        ++g_location.samples;
        WCSL_TRACE(
            L"LOC sample gen=%u eventMs=%lu receivedMs=%lu upSeen=%d upMs=%lu resized=%d current=(%ld,%ld,%ld,%ld)",
            m.gen, stamp, now, m.up, m.release, resized, r.left, r.top, r.right,
            r.bottom);
    }
}
// Scoped to Explorer foreground events during an observed drag. No activation.
void CALLBACK Foreground106(HWINEVENTHOOK hook,
                            DWORD event,
                            HWND hwnd,
                            LONG,
                            LONG,
                            DWORD tid,
                            DWORD stamp) {
    if (!hook || hook != g_location.foreground106 ||
        event != EVENT_SYSTEM_FOREGROUND || !hwnd || g_dropStopping.load() ||
        g_location.changes106 >= 12)
        return;
    MoveTrace m;
    {
        DropLock guard;
        m = g_moveTrace;
    }
    const DWORD now = GetTickCount();
    if (m.gen != g_location.gen || !LocationInRange(m, stamp, now))
        return;
    ++g_location.changes106;
    TraceClass(L"event", hwnd);
    WCSL_TRACE(
        L"FG106 explorer gen=%u eventMs=%lu receivedMs=%lu tid=%lu hwnd=%p up=%d release=%lu",
        m.gen, stamp, now, tid, hwnd, int(m.up), m.release);
}
void StopLocationWatch() {
    auto fg = g_location.foreground106;
    if (fg)
        UnhookWinEvent(fg);
    auto hook = g_location.hook;
    g_location = {};
    if (hook)
        UnhookWinEvent(hook);
}
void RefreshLocationWatch(bool request) {
    // Build 18: the per-drag location and foreground watch is trace only (LOC, FG106).
    if (!Diag()) {
        if (g_location.gen)
            StopLocationWatch();
        return;
    }
    MoveTrace m;
    {
        DropLock guard;
        m = g_moveTrace;
    }
    const DWORD now = GetTickCount();
    const bool fresh = m.hwnd && m.pid && m.tid && LocationInRange(m, now, now);
    if (g_location.gen && (!fresh || g_location.gen != m.gen))
        StopLocationWatch();
    if (!request || !fresh || g_location.gen || m.up || g_dropStopping.load())
        return;
    g_location.gen = m.gen;
    g_location.hook = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        TraceLocation, m.pid, m.tid, WINEVENT_OUTOFCONTEXT);
    g_location.foreground106 = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        Foreground106, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    WCSL_TRACE(L"FG106 watch gen=%u ready=%d tick=%lu sourceForeground=%d",
               m.gen, int(g_location.foreground106 != nullptr), GetTickCount(),
               int(GetForegroundWindow() == m.hwnd));
    WCSL_TRACE(L"LOC watch gen=%u ready=%d tid=%lu", m.gen,
               g_location.hook != nullptr, m.tid);
}
// v0.2.202: the offer is drawn under the pointer, so moving away from it is the
// clearest signal the user has moved on - dismiss rather than leave a popup sitting
// on the Snap Bar for six seconds. A margin keeps small jitter from cancelling,
// injected motion is ignored, and a press already in progress is left alone. This
// only clears a pending offer: it never places, never cancels a drag, never touches
// the epoch, and the window is already in its zone either way.
void ObserveConfirmLeave(const MSLLHOOKSTRUCT* e) {
    if (!e || (e->flags & LLMHF_INJECTED) || !g_confirmShown.load())
        return;
    const unsigned gen = ConfirmLeaveAt(e->pt, false);
    if (!gen)
        return;
    if (const DWORD worker = g_previewTid.load())
        PostThreadMessageW(worker, WM_NULL, 0, 0);
    Wh_Log(L"LEAVE202 gen=%u dismissed=pointer-left", gen);
}
// Windows removes a low-level hook whose callback overruns the hook timeout. Nothing reports
// that, and two attempts to infer it from outside this thread produced only false positives,
// because input belonging to a higher-integrity window never reaches these callbacks while the
// session still counts it. So measure the one thing that is ours to measure: how long the
// callback itself takes. A callback that approaches the timeout is the documented cause, it
// cannot be faked by anything happening in another process, and this says so once per session
// rather than acting on it - there is nothing safe to do about it from in here anyway.
constexpr DWORD kCallbackWarnMs = 200;
std::atomic<bool> g_slowCallbackSaid{false};
struct CallbackWatch {
    const ULONGLONG start = GetTickCount64();
    const wchar_t* which;
    explicit CallbackWatch(const wchar_t* w) : which(w) {}
    ~CallbackWatch() {
        const ULONGLONG took = GetTickCount64() - start;
        if (took >= kCallbackWarnMs && !g_slowCallbackSaid.exchange(true))
            Wh_Log(
                L"SLOW010 the %s callback took %llums; Windows removes a hook that overruns "
                L"its timeout, so drop detection may fail until the next drag installs it again",
                which, took);
    }
};

LRESULT CALLBACK DropMouseProc(int code, WPARAM wp, LPARAM lp) {
    CallbackWatch watch010(L"mouse");
    bool wakeVisual = false;
    if (code == HC_ACTION && lp && wp == WM_MOUSEMOVE)
        ObserveConfirmLeave(reinterpret_cast<const MSLLHOOKSTRUCT*>(lp));
    if (code == HC_ACTION && lp && g_dropInputReady.load() &&
        (wp == WM_LBUTTONUP || wp == WM_RBUTTONUP || wp == WM_LBUTTONDOWN ||
         wp == WM_RBUTTONDOWN || wp == WM_MBUTTONDOWN ||
         wp == WM_XBUTTONDOWN)) {
        const auto* e = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        const bool press126 = (wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN) &&
                              !(e->flags & LLMHF_INJECTED);
        const HWND fg126 = press126 ? GetForegroundWindow() : nullptr;
        DropLock lock;
        g_down = {fg126, e->time, wp == WM_RBUTTONDOWN};
        auto& q115 = g_confirmDrop;
        if (q115.probe.click115 && !q115.posted) {
            if (q115.epoch == g_dropEpoch &&
                ClickEdge(g_clickState, q115.probe, wp, *e))
                q115.epoch = g_dropEpoch + 1;
            else
                q115 = {};
        }
        ++g_dropEpoch;
        auto& d = g_drop;
        const auto now = GetTickCount64();
        if (DropFresh(d, now)) {
            const WPARAM up = d.swapped ? WM_RBUTTONUP : WM_LBUTTONUP;
            const WPARAM down = d.swapped ? WM_RBUTTONDOWN : WM_LBUTTONDOWN;
            if (wp == up) {
                if (d.released || d.phase3)
                    DropInvalidate(d);
                else {
                    if (e->flags & LLMHF_INJECTED) {
                        d.injectedRelease = true;
                        Wh_Log(
                            L"INJECT010 gen=%u release was injected; self-place only, the "
                            L"guided arrange still needs a physical click",
                            d.generation);
                    }
                    if (g_moveTrace.gen == d.generation) {
                        g_moveTrace.up = true;
                        wakeVisual = true;
                        g_moveTrace.release = e->time;
                    }
                    // Before `released`: the observer reads `released` under DropLock and
                    // only then this tick, so it cannot see the one without the other.
                    g_inputNeedTick.store(now);
                    d.released = true;
                    d.releasedAt = now;
                    d.releasePoint = e->pt;
                    d.releaseOver = d.pending && PtInRect(&d.boundary, e->pt);
                }
            } else if (wp == down || wp == WM_MBUTTONDOWN ||
                       wp == WM_XBUTTONDOWN ||
                       wp == (d.swapped ? WM_LBUTTONDOWN : WM_RBUTTONDOWN)) {
                DropInvalidate(d);
            }
        }
    }
    if (wakeVisual) {
        const DWORD worker = g_previewTid.load();
        if (worker)
            PostThreadMessageW(worker, WM_NULL, 0, 0);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
// The old timer path stays off. Post once after validated drag completion.

bool CommandFresh(ULONGLONG release, ULONGLONG command, ULONGLONG now) {
    return release && command >= release && now >= command &&
           now - release <= 750;
}
// v0.2.188 click-free middle-zone placement. Runs on the preview worker thread,
// off the native drag-unwind. The target rect is the exact native zone rectangle
// the mod already computed (d.target); we move the window with a plain
// SetWindowPos, which carries no options 0x10 and so never touches the
// foreground-access safeguard (see the kernel delegation review). No native
// arranged state results, by design: Snap Assist and snap groups for these
// zones are a later phase. Elevated targets refuse the move; Phase 1 leaves them
// floating and logs it (auto-fallback to the recovery click is Phase 1b).
// v0.2.197: arm the confirm button for an already-self-placed window. Same probe,
// same validation and same six-second window as the v115 button; the only
// difference is that placement has already happened, so ignoring it costs the
// user nothing. Posted to the preview worker after the self-place message, and
// PostThreadMessage preserves order on one thread, so the move always runs first.
void ArmUpgrade(const DropProbe& d,
                unsigned long long epoch,
                ULONGLONG now,
                DWORD worker) {
    {
        DropLock lock;
        if (epoch != g_dropEpoch || g_drop.active ||
            d.generation != g_dropGeneration || g_dropStopping.load()) {
            Wh_Log(L"UPGRADE197 gen=%u armed=0 reason=stale", d.generation);
            return;
        }
        g_confirmDrop = {d, epoch, now, true};
        g_confirmDrop.probe.click115 = true;
        g_confirmDrop.probe.upgrade197 = true;
        g_confirmDrop.posted = false;
        g_clickState = {};
    }
    // v0.2.221.3: lets the preview worker reach refresh() while SnapUpgrade is off.
    g_blindOffer.store(d.keyBlind);
    if (worker && PostThreadMessageW(worker, WM_NULL, 0, 0)) {
        Wh_Log(L"UPGRADE197 gen=%u armed=1 target=(%ld,%ld,%ld,%ld)",
               d.generation, d.target.left, d.target.top, d.target.right,
               d.target.bottom);
        return;
    }
    DropLock lock;
    if (g_confirmDrop.probe.generation == d.generation)
        g_confirmDrop = {};
    Wh_Log(L"UPGRADE197 gen=%u armed=0 reason=post-failed", d.generation);
}
// v0.2.201: SetWindowPos positions the WINDOW rect, but what the user sees is the DWM
// extended frame, which excludes the invisible resize border. Native snapping sizes so
// the VISIBLE frame matches the zone, so a self-placed window sat a few pixels small on
// three sides and then grew when the upgrade arranged it. Measured on the user's machine
// at 21:58: self-placed window rect (3413,696,5120,1392) gave a visible frame of
// (3418,696,5115,1387); the native arrange used (3408,696,5125,1397) to put the visible
// frame exactly on the zone. Expanding by the border delta makes the two identical, so
// the upgrade moves nothing and tiled windows meet their zone edges exactly.
// v0.2.206.1: the drag release leaves a gap. HoldPreview requires !d.released, so the
// overlay hides the moment the pointer comes up, while SetWindowPos has not yet moved the
// window and the application has not yet painted at the new size. For one or two frames
// nothing covers the zone but an unpainted surface, which on a dark-themed window reads as
// a white flash. Measured in Recording_2026-12-25_135540.mp4 at frames 160 and 585-586:
// inside the zone the pixels go (73,73,73) -> (159,159,159) -> (81,81,81), and the bright
// frame's bounding box is x 1272..3836, y 20..1380, which is FrameAdjustedTarget's
// placed rect. So the overlay is held across the placement instead, and released once the
// window actually occupies that rect. Bounded two ways, because an overlay stuck on screen
// is far worse than the flash it hides.
constexpr bool kCoverPlacement = true;
constexpr ULONGLONG kCoverArmMs =
    120;  // release -> placement; 8 ms in the measured log
constexpr ULONGLONG kCoverMaxMs = 250;  // placement -> arrival, hard stop
constexpr ULONGLONG kCoverGraceMs =
    32;  // two frames after it does, to cover the paint
std::atomic<unsigned> g_coverGen{0};
std::atomic<ULONGLONG> g_coverUntil{0};
std::atomic<ULONGLONG> g_coverFrom{0};
// Generations whose cover has already finished. Without this the arm below fires
// again on the very next poll, because clearing resets the generation it tested,
// and the overlay is pinned for as long as the drop still reads released.
std::atomic<unsigned> g_coverDone{0};
std::atomic<ULONGLONG> g_coverGrace{0};
std::atomic<LONG> g_coverL{0}, g_coverT{0}, g_coverR{0}, g_coverB{0};
void ArmCover(unsigned gen, const RECT& placed, ULONGLONG budget) {
    if (!kCoverPlacement || !gen)
        return;
    g_coverL.store(placed.left);
    g_coverT.store(placed.top);
    g_coverR.store(placed.right);
    g_coverB.store(placed.bottom);
    g_coverGrace.store(0);
    const ULONGLONG now = GetTickCount64();
    if (g_coverGen.load() != gen)
        g_coverFrom.store(now);
    g_coverUntil.store(now + budget);
    g_coverGen.store(gen);
}
void ClearCover() {
    const unsigned gen = g_coverGen.load();
    if (gen)
        g_coverDone.store(gen);
    g_coverGen.store(0);
    g_coverUntil.store(0);
    g_coverGrace.store(0);
}
constexpr DWORD kExtendedFrameBounds = 9;  // DWMWA_EXTENDED_FRAME_BOUNDS
RECT FrameAdjustedTarget(HWND w, const RECT& target) {
    RECT wr{}, fr{};
    if (!w || !GetWindowRect(w, &wr))
        return target;
    if (FAILED(
            DwmGetWindowAttribute(w, kExtendedFrameBounds, &fr, sizeof(fr))) ||
        fr.right <= fr.left || fr.bottom <= fr.top || wr.right <= wr.left ||
        wr.bottom <= wr.top)
        return target;
    const LONG l = fr.left - wr.left, t = fr.top - wr.top,
               r = wr.right - fr.right, b = wr.bottom - fr.bottom;
    // A real invisible border is small and non-negative. Anything else, leave the target alone.
    if (l < 0 || t < 0 || r < 0 || b < 0 || l > 32 || t > 32 || r > 32 ||
        b > 32)
        return target;
    return RECT{target.left - l, target.top - t, target.right + r,
                target.bottom + b};
}
void SelfPlace(unsigned gen) {
    DropProbe p{};
    {
        DropLock lock;
        if (g_selfPlace188Drop.probe.generation != gen || g_dropStopping.load())
            return;
        p = g_selfPlace188Drop.probe;
        g_selfPlace188Drop = {};
    }
    if (!p.hwnd || !IsWindow(p.hwnd) || IsIconic(p.hwnd)) {
        Wh_Log(L"SELFPLACE188 gen=%u skipped window-gone", gen);
        return;
    }
    const RECT t = FrameAdjustedTarget(p.hwnd, p.target);
    if (memcmp(&t, &p.target, sizeof(RECT)) != 0)
        Wh_Log(
            L"FRAME201 gen=%u zone=(%ld,%ld,%ld,%ld) placed=(%ld,%ld,%ld,%ld)",
            gen, p.target.left, p.target.top, p.target.right, p.target.bottom,
            t.left, t.top, t.right, t.bottom);
    // Armed before the move, so the preview thread never observes the window mid-flight
    // with nothing held over it. Disarmed by the preview thread once the window arrives.
    ArmCover(gen, t, kCoverMaxMs);
    SetLastError(0);
    const BOOL ok = SetWindowPos(
        p.hwnd, nullptr, t.left, t.top, t.right - t.left, t.bottom - t.top,
        SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    if (!ok)
        ClearCover();
    Wh_Log(L"SELFPLACE188 gen=%u placed=%d err=%lu target=(%ld,%ld,%ld,%ld)",
           gen, int(ok), ok ? 0UL : GetLastError(), t.left, t.top, t.right,
           t.bottom);
    // v0.2.205: no occupancy entry is recorded here. The window is in its zone, but the
    // shell has no arrangement for it, so it never reaches the table's consumer. Snap
    // Assist will treat this zone as free until the user takes the optional upgrade.
}
bool PostZoneRelease(const DropProbe& d, ULONGLONG epoch, bool selfPlace) {
    auto now = GetTickCount64();
    const auto marker = g_dropDispatchMessage.load();
    if (!marker || !d.generation || !d.providerTid || !d.selectedAt ||
        d.releasedAt <
            d.selectedAt ||  // Same tick is valid if already selected at mouse-up.
        !CommandFresh(d.releasedAt, now, now) ||
        !d.pending || !d.released || !d.releaseOver || d.cancelled ||
        d.nativeArrangement || !d.phase3Complete ||
        GetForegroundWindow() != d.hwnd)
        return false;
    // v0.2.188: in self-place mode, move the window ourselves instead of arming
    // the native recovery click. Deferred to the preview worker so it runs off
    // the drag-unwind; the existing epoch/generation guards still apply.
    // v0.2.191: edge zones pass selfPlace=true regardless of the middle setting.
    if (selfPlace) {
        {
            DropLock lock;
            if (epoch != g_dropEpoch || g_drop.active ||
                d.generation != g_dropGeneration || g_dropStopping.load())
                return false;
            g_selfPlace188Drop = {d, epoch, now, true};
        }
        const DWORD worker = g_previewTid.load();
        if (worker &&
            PostThreadMessageW(worker, kSelfPlaceMsg, d.generation, 0)) {
            Wh_Log(L"SELFPLACE188 gen=%u armed target=(%ld,%ld,%ld,%ld)",
                   d.generation, d.target.left, d.target.top, d.target.right,
                   d.target.bottom);
            // v0.2.197: placement has happened; offer the native upgrade on top.
            // v0.2.221.3: a blind drag is offered the button whatever the setting says,
            // because self-place cannot move its window and the click is the only route.
            if (g_snapUpgrade.load() || d.keyBlind)
                ArmUpgrade(d, epoch, now, worker);
            return true;
        }
        DropLock lock;
        if (g_selfPlace188Drop.probe.generation == d.generation)
            g_selfPlace188Drop = {};
        return false;
    }
    {
        DropLock lock;
        if (epoch != g_dropEpoch || g_drop.active ||
            d.generation != g_dropGeneration || g_dropStopping.load())
            return false;
        g_confirmDrop = {d, epoch, now, true};
    }
    if (PostThreadMessageW(d.providerTid, marker, d.generation, 1))
        return true;
    DropLock lock;
    if (g_confirmDrop.probe.generation == d.generation)
        g_confirmDrop = {};
    return false;
}
LRESULT CALLBACK DropKeyboardProc(int code, WPARAM wp, LPARAM lp) {
    CallbackWatch watch010(L"keyboard");
    if (code == HC_ACTION && lp && g_dropInputReady.load() &&
        (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN)) {
        const auto* e = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
        {
            DropLock lock;
            g_confirmDrop = {};
            g_pending = {};
            g_selfPlace188Drop = {};
        }
        // Conservative veto: Esc, Alt, Tab, Windows key. Never store key text.
        if (e->vkCode == VK_ESCAPE || e->vkCode == VK_TAB ||
            e->vkCode == VK_MENU || e->vkCode == VK_LMENU ||
            e->vkCode == VK_RMENU || e->vkCode == VK_LWIN ||
            e->vkCode == VK_RWIN) {
            DropLock lock;
            ++g_dropEpoch;
            if (DropFresh(g_drop, GetTickCount64()))
                DropInvalidate(g_drop);
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
// Worker only posts a message. The original provider thread owns all COM calls.
// Process-local diagnostic only. No window addresses, coordinates or key data.
// DispatchMessageW has incomplete coverage (modal loops and consumed messages).
struct Up120 {
    DWORD tick{}, tid{};
    UINT kind{};
    int age(DWORD now) const {
        const DWORD elapsed = now - tick;
        return tid && elapsed <= 1000 ? int(elapsed) : -1;
    }
    bool matches(DWORD now, bool up, DWORD release) const {
        return up && age(now) >= 0 && tick == release;
    }
};
SRWLOCK g_upLock = SRWLOCK_INIT;
Up120 g_up{};
// Fixed history, protected by g_upLock. Correlation only, never gates placement.
struct History121 {
    Up120 entries[8]{};
    unsigned next{};
    void note(Up120 u) {
        entries[next] = u;
        next = (next + 1) % 8;
    }
    Up120 closest(DWORD now, DWORD release, int& delta, unsigned& count) const {
        Up120 best{};
        int distance = 501;
        count = 0;
        delta = 0;
        for (const auto& u : entries) {
            if (u.age(now) < 0)
                continue;
            const DWORD forward = u.tick - release, back = release - u.tick;
            if (forward > 500 && back > 500)
                continue;
            const int d = forward <= 500 ? int(forward) : -int(back);
            if (d < -50)
                continue;
            ++count;
            const int magnitude = d < 0 ? -d : d;
            if (magnitude < distance) {
                best = u;
                delta = d;
                distance = magnitude;
            }
        }
        return best;
    }
};
History121 g_history121{};

void ObserveUp(const MSG* msg) {
    // Read only by ReportUp and Stage, both trace (build 19.4).
    if (!msg || !msg->hwnd || !Diag())
        return;
    const UINT kind = msg->message;
    if (kind != WM_LBUTTONUP && kind != WM_RBUTTONUP &&
        kind != WM_NCLBUTTONUP && kind != WM_NCRBUTTONUP &&
        kind != WM_POINTERUP)
        return;
    const DWORD saved = GetLastError();
    if (TryAcquireSRWLockExclusive(&g_upLock)) {
        g_up = {msg->time, GetCurrentThreadId(), kind};
        g_history121.note(g_up);
        ReleaseSRWLockExclusive(&g_upLock);
    }
    SetLastError(saved);
}
void ReportUp(HWND target) {
    if (!Diag())
        return;  // trace only (build 18)
    const DWORD saved = GetLastError();
    Up120 last{};
    AcquireSRWLockShared(&g_upLock);
    last = g_up;
    ReleaseSRWLockShared(&g_upLock);
    MoveTrace m{};
    {
        DropLock guard;
        m = g_moveTrace;
    }
    const DWORD now = GetTickCount();
    const int age = last.age(now);
    const bool drag =
        m.hwnd == target && m.up && DWORD(now - m.release) <= 1000;
    WCSL_TRACE(
        L"UP120 recent=%d ageMs=%d tid=%lu kind=0x%X dragGen=%u dragAgeMs=%d tickMatch=%d",
        int(age >= 0), age, age >= 0 ? last.tid : 0UL,
        age >= 0 ? last.kind : 0u, drag ? m.gen : 0u,
        drag ? int(now - m.release) : -1,
        int(last.matches(now, drag, m.release)));
    SetLastError(saved);
}
LRESULT WINAPI DropDispatch_Hook(const MSG* msg) {
    ObserveUp(msg);
    const UINT marker = g_dropDispatchMessage.load();
    if (msg && marker && !msg->hwnd && msg->message == marker &&
        msg->lParam == 1) {
        DeferredDrop q{};
        {
            DropLock lock;
            if (g_confirmDrop.posted &&
                g_confirmDrop.probe.generation == msg->wParam &&
                g_confirmDrop.probe.providerTid == GetCurrentThreadId()) {
                q = g_confirmDrop;
                g_confirmDrop = {};
            }
        }
        if (q.probe.generation) {
            Wh_Log(L"RELEASE received gen=%u", q.probe.generation);
            DropCommit(q.probe, q.epoch, q.due);
        }
        return 0;
    }
    return DropDispatch_Original(msg);
}
void Stage(const wchar_t* stage, const MoveTrace& m) {
    if (!Diag())
        return;  // trace only (build 18)
    if (!m.gen || !m.up)
        return;
    const DWORD saved = GetLastError();
    AcquireSRWLockShared(&g_upLock);
    const auto history = g_history121;
    ReleaseSRWLockShared(&g_upLock);
    const DWORD now = GetTickCount();
    if (DWORD(now - m.release) <= 1000) {
        int delta{};
        unsigned count{};
        const auto best = history.closest(now, m.release, delta, count);
        WCSL_TRACE(
            L"ROUTE121 stage=%ls gen=%u ageMs=%lu count=%u nearestMs=%d tid=%lu kind=0x%X",
            stage, m.gen, DWORD(now - m.release), count, delta, best.tid,
            best.kind);
    }
    SetLastError(saved);
}
// Read-only, latest observed operation wins. Never use a state sample
// to authorize a placement or override a native classification.
// Diagnostic only. Match validated submissions to existing settled samples.
struct Outcome {
    unsigned gen{};
    HWND hwnd{};
    DWORD pid{}, tid{};
    int zone{}, before{-1};
    RECT target{};
    ULONGLONG sent{};
    bool click{}, returned{};
    HRESULT hr{};
    bool accepts(HWND h,
                 DWORD p,
                 DWORD t,
                 unsigned current,
                 ULONGLONG now) const {
        return gen && current == gen && h == hwnd && p == pid && t == tid &&
               now >= sent && now - sent <= 2000;
    }
};
// Fixed per-process diagnostic history. All access under DropLock except snapshots.
// No HWND, window text, coordinates or input content retained in this history.
Outcome g_out{};
int g_before = -1;  // DropLock
// Read-only correlation across reloads. Explorer creation identifies a process, not a boot.
void Session(const wchar_t* stage) {
    if (!Diag())
        return;  // trace only (build 18)
    const DWORD saved = GetLastError();
    FILETIME start{}, exitTime{}, kernel{}, user{};
    const BOOL known =
        GetProcessTimes(GetCurrentProcess(), &start, &exitTime, &kernel, &user);
    const ULONGLONG created =
        known ? ((ULONGLONG(start.dwHighDateTime) << 32) | start.dwLowDateTime)
              : 0;
    WCSL_TRACE(L"SESSION130 stage=%ls pid=%lu created100ns=%llu uptimeMs=%llu",
               stage, GetCurrentProcessId(), created, GetTickCount64());
    SetLastError(saved);
}

void Record127(HWND h, DWORD p, DWORD t, BOOL arranged) {
    Outcome r{};
    const auto now = GetTickCount64();
    {
        DropLock lock;
        if (!g_out.accepts(h, p, t, g_dropGeneration, now) || g_drop.active)
            return;
        r = g_out;
        g_out = {};
    }
    RECT frame{};
    const bool read = DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS,
                                            &frame, sizeof(frame)) == 0;
    const int exact = read ? int(CloseRect(frame, r.target, 0)) : -1;
    Session(L"settled");
    WCSL_TRACE(
        L"RESULT127 gen=%u hwnd=%p zone=%d before=%d click=%d returned=%d hr=0x%08lX arranged=%d exact=%d ageMs=%llu frame=(%ld,%ld,%ld,%ld)",
        r.gen, h, r.zone, r.before, int(r.click), int(r.returned),
        static_cast<unsigned long>(r.hr), int(arranged != 0), exact,
        now - r.sent, frame.left, frame.top, frame.right, frame.bottom);
}
using ArrangedQueryFn = BOOL(WINAPI*)(HWND);
ArrangedQueryFn g_arrangedQuery = nullptr;
bool OccupancyArranged(HWND hwnd) {
    return g_arrangedQuery && g_arrangedQuery(hwnd) != 0;
}
struct StateSample {
    HWND hwnd{};
    DWORD pid{}, tid{};
    unsigned serial{}, gen{};
    ULONGLONG due{};
    int zone{};
    RECT target{};
    bool assist{};
};
StateSample g_stateSample{};
void (*g_record)(HWND, DWORD, DWORD, BOOL) = nullptr;
unsigned g_stateSerial = 0;
void QueueStateSample(HWND hwnd,
                      unsigned gen,
                      int zone = 0,
                      RECT target = {},
                      bool assist = false) {
    // Build 18: the settle sample, the 30 s resize watch it can start and RESULT127 are trace
    // only. Nothing queued means StateWait and ResizeWait never wake the observer for them.
    if (!Diag() || !g_arrangedQuery || !hwnd || g_dropStopping.load())
        return;
    const DWORD saved = GetLastError();
    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    const DWORD worker = g_dropObserverTid.load();
    if (pid && tid && worker) {
        const auto due = GetTickCount64() + 600;
        unsigned serial;
        {
            DropLock guard;
            serial = ++g_stateSerial;
            g_stateSample = {hwnd, pid,  tid,    serial, gen,
                             due,  zone, target, assist};
        }
        BOOL posted = PostThreadMessageW(worker, WM_NULL, 0, 0);
        WCSL_TRACE(L"STATE queue serial=%u gen=%u hwnd=%p wake=%d", serial, gen,
                   hwnd, posted);
    }
    SetLastError(saved);
}
struct ResizeWatch {
    HWND hwnd{};
    DWORD pid{}, tid{};
    ULONGLONG start{}, due{};
    RECT last{};
    bool arranged{};
    ULONGLONG confirm{};
    unsigned serial{};
    int zone{};
    RECT baseline{};
};
ResizeWatch g_resizeWatch{};
// rcNormalPosition is in workspace coordinates. Do not equate it with DWM bounds.
void TraceResizePlacement(HWND hwnd, unsigned serial) {
    if (!Diag())
        return;  // trace only (build 18)
    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    if (GetWindowPlacement(hwnd, &wp)) {
        const RECT& r = wp.rcNormalPosition;
        WCSL_TRACE(
            L"RESTORE serial=%u show=%u flags=%u workspace=(%ld,%ld,%ld,%ld)",
            serial, wp.showCmd, wp.flags, r.left, r.top, r.right, r.bottom);
    }
}
DWORD ResizeWait(DWORD timeout) {
    auto& w = g_resizeWatch;
    if (!w.hwnd)
        return timeout;
    const auto now = GetTickCount64();
    DWORD pid = 0;
    unsigned current;
    {
        DropLock guard;
        current = g_stateSerial;
    }
    // v0.2.220: the serial is always set now. The other arm of this test watched for one
    // monitor-specific rectangle on the author's own display and could never fire once the
    // column diagnostics went, so it went with them.
    if (g_dropStopping.load() || !g_arrangedQuery || now - w.start > 30000 ||
        w.serial != current) {
        w = {};
        return timeout;
    }
    if (now < w.due) {
        DWORD left = static_cast<DWORD>(w.due - now);
        return left < timeout ? left : timeout;
    }
    RECT v{};
    if (GetWindowThreadProcessId(w.hwnd, &pid) != w.tid || pid != w.pid ||
        IsIconic(w.hwnd) || IsZoomed(w.hwnd) ||
        DwmGetWindowAttribute(w.hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &v,
                              sizeof(v)) != 0) {
        WCSL_TRACE(L"RESIZE stopped serial=%u", w.serial);
        w = {};
        return timeout;
    }
    const bool arranged = g_arrangedQuery(w.hwnd) != 0;
    bool changed = v.left != w.last.left || v.top != w.last.top ||
                   v.right != w.last.right || v.bottom != w.last.bottom ||
                   arranged != w.arranged;
    if (w.serial && (changed || (w.confirm && now >= w.confirm)))
        TraceResizePlacement(w.hwnd, w.serial);
    if (changed)
        w.confirm = now + 750;
    const bool repeat = w.confirm && now >= w.confirm;
    if (repeat)
        w.confirm = 0;
    if (changed || repeat || now - w.start >= 29500)
        WCSL_TRACE(
            L"RESIZE serial=%u zone=%d age=%llu repeat=%d arranged=%d visible=(%ld,%ld,%ld,%ld) delta=(%lld,%lld,%lld,%lld)",
            w.serial, w.zone, now - w.start, repeat, arranged, v.left, v.top,
            v.right, v.bottom, static_cast<long long>(v.left) - w.baseline.left,
            static_cast<long long>(v.top) - w.baseline.top,
            static_cast<long long>(v.right) - w.baseline.right,
            static_cast<long long>(v.bottom) - w.baseline.bottom);
    w.last = v;
    w.arranged = arranged;
    w.due = now + 250;
    return timeout < 250 ? timeout : 250;
}
DWORD StateWait(DWORD timeout) {
    StateSample q;
    {
        DropLock guard;
        q = g_stateSample;
    }
    if (!q.hwnd)
        return timeout;
    const auto now = GetTickCount64();
    if (now < q.due) {
        const DWORD left = static_cast<DWORD>(q.due - now);
        return left < timeout ? left : timeout;
    }
    {
        DropLock guard;
        if (g_stateSample.serial != q.serial)
            return 0;
        g_stateSample = {};
    }
    DWORD pid = 0;
    RECT r{};
    if (!g_dropStopping.load() && now - q.due <= 500 && g_arrangedQuery &&
        GetWindowThreadProcessId(q.hwnd, &pid) == q.tid && pid == q.pid &&
        GetWindowRect(q.hwnd, &r) && !IsIconic(q.hwnd) && !IsZoomed(q.hwnd)) {
        const BOOL arranged = g_arrangedQuery(q.hwnd);
        if (g_record && !q.assist)
            g_record(q.hwnd, q.pid, q.tid, arranged);
        WCSL_TRACE(
            L"STATE settled serial=%u gen=%u hwnd=%p arranged=%d rect=(%ld,%ld,%ld,%ld)",
            q.serial, q.gen, q.hwnd, arranged != 0, r.left, r.top, r.right,
            r.bottom);
        if (q.gen && !q.zone && arranged) {
            RECT v{};
            auto hr = DwmGetWindowAttribute(q.hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                            &v, sizeof(v));
            WCSL_TRACE(L"BARVISIBLE gen=%u hr=%08lX rect=(%ld,%ld,%ld,%ld)",
                       q.gen, static_cast<unsigned long>(hr), v.left, v.top,
                       v.right, v.bottom);
        }
        if (q.zone > 0) {
            RECT v{};
            const auto hr = DwmGetWindowAttribute(
                q.hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &v, sizeof(v));
            if (hr == 0) {
                if (!q.gen && !q.assist && arranged && v.left < v.right &&
                    v.top < v.bottom && q.target.left == v.left &&
                    q.target.top == v.top && q.target.right == v.right &&
                    q.target.bottom == v.bottom) {
                    g_resizeWatch = {q.hwnd,    q.pid,  q.tid, now,
                                     now + 250, v,      true,  0,
                                     q.serial,  q.zone, v};
                    WCSL_TRACE(
                        L"RESIZE guided serial=%u zone=%d duration=30000",
                        q.serial, q.zone);
                    TraceResizePlacement(q.hwnd, q.serial);
                }
                WCSL_TRACE(
                    L"FRAME serial=%u assist=%d zone=%d arranged=%d visible=(%ld,%ld,%ld,%ld) delta=(%ld,%ld,%ld,%ld)",
                    q.serial, q.assist, q.zone, arranged != 0, v.left, v.top,
                    v.right, v.bottom, v.left - q.target.left,
                    v.top - q.target.top, v.right - q.target.right,
                    v.bottom - q.target.bottom);
            } else
                WCSL_TRACE(L"FRAME unavailable serial=%u hr=%08lX", q.serial,
                           static_cast<unsigned long>(hr));
        }
    } else
        WCSL_TRACE(L"STATE skipped serial=%u", q.serial);
    return timeout;
}
// Build 17: the low-level hooks per drag. Everything from here to DropInputThread runs on the
// observer thread except RequestInputHooks, which the shell thread calls at drag start.
//
// A system-wide keyboard and mouse hook that stays in place for the whole session sees every
// keystroke and click on the machine and adds a little latency to each, to serve a drag that
// happens now and then. So they exist only from the start of a drag until everything that drag
// can still use them for has expired: the release, the confirm button (shown until clicked,
// dismissed or 6 s after the release) and a deferred commit (kDropEndGrace and the 750 ms
// command window, both counted from the release).
// Observer thread only.
HHOOK g_inputMouse = nullptr, g_inputKeyboard = nullptr;
static_assert(kInputLingerMs > kReleaseUseMs + 750 + kDropEndGrace,
              "the hooks must outlive every use a drop can make of them");
HMODULE InputModule() {
    HMODULE mod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&DropMouseProc), &mod);
    return mod;
}
void InstallInputHooks(HMODULE mod) {
    if (g_inputMouse && g_inputKeyboard) {
        // Already in (a second request for the same drag): answer it anyway, so no waiter sits
        // out its whole bound for an install that will not happen.
        AcquireSRWLockExclusive(&g_inputLock);
        ++g_inputAnswers;
        ReleaseSRWLockExclusive(&g_inputLock);
        WakeAllConditionVariable(&g_inputAnswered);
        return;
    }
    if (!mod || g_dropStopping.load())
        return;
    g_inputMouse = SetWindowsHookExW(WH_MOUSE_LL, DropMouseProc, mod, 0);
    const DWORD mouseError = g_inputMouse ? 0 : GetLastError();
    g_inputKeyboard =
        SetWindowsHookExW(WH_KEYBOARD_LL, DropKeyboardProc, mod, 0);
    const DWORD keyboardError = g_inputKeyboard ? 0 : GetLastError();
    if (!g_inputMouse || !g_inputKeyboard) {
        // Half a pair is no use: a release nobody can cancel with Escape, or the reverse.
        if (g_inputKeyboard)
            UnhookWindowsHookEx(g_inputKeyboard);
        if (g_inputMouse)
            UnhookWindowsHookEx(g_inputMouse);
        g_inputMouse = g_inputKeyboard = nullptr;
        g_mouseError = mouseError;
        g_keyboardError = keyboardError;
        Wh_Log(L"INPUT017 install failed mouseError=%lu keyboardError=%lu",
               mouseError, keyboardError);
        AcquireSRWLockExclusive(&g_inputLock);
        ++g_inputAnswers;
        ReleaseSRWLockExclusive(&g_inputLock);
        WakeAllConditionVariable(&g_inputAnswered);
        return;
    }
    AcquireSRWLockExclusive(&g_inputLock);
    g_dropInputReady = !g_dropStopping.load();
    ++g_inputAnswers;
    ReleaseSRWLockExclusive(&g_inputLock);
    WakeAllConditionVariable(&g_inputAnswered);
    Wh_Log(L"INPUT017 installed");
}
void RemoveInputHooks(const wchar_t* reason) {
    if (!g_inputMouse && !g_inputKeyboard)
        return;
    // Readers stop trusting the hooks before they go, never after.
    g_dropInputReady = false;
    if (g_inputKeyboard)
        UnhookWindowsHookEx(g_inputKeyboard);
    if (g_inputMouse)
        UnhookWindowsHookEx(g_inputMouse);
    g_inputMouse = g_inputKeyboard = nullptr;
    Wh_Log(L"INPUT017 removed reason=%s", reason);
}
bool InputNeeded(ULONGLONG now) {
    const ULONGLONG need = g_inputNeedTick.load();
    return need && now >= need && now - need < kInputLingerMs;
}
// Nothing can still use the hooks: no confirm button on screen, nothing started, released or
// ended within kInputLingerMs, and no drag in progress. A drag past kDropMaxAge is no longer
// armed (DropFresh), so it does not hold them either.
void MaybeRemoveInputHooks() {
    if (!g_inputMouse && !g_inputKeyboard)
        return;
    if (g_confirmShown.load() || InputNeeded(GetTickCount64()))
        return;
    {
        DropLock lock;
        if (DropFresh(g_drop, GetTickCount64()) && !g_drop.released &&
            !g_drop.phase3)
            return;
    }
    // A request sets the tick under this lock before it reads g_dropInputReady.
    AcquireSRWLockExclusive(&g_inputLock);
    const bool needed = InputNeeded(GetTickCount64());
    if (!needed)
        g_dropInputReady = false;
    ReleaseSRWLockExclusive(&g_inputLock);
    if (!needed)
        RemoveInputHooks(L"idle");
}
// Shell thread, at drag start. Returns whether the hooks are in place for this drag. The wait is
// bounded: if the observer cannot answer in time the drag is simply not armed, which leaves it to
// Windows as before - the same outcome as a drag that started before the observer existed.
bool RequestInputHooks() {
    AcquireSRWLockExclusive(&g_inputLock);
    g_inputNeedTick.store(GetTickCount64());
    const bool ready = g_dropInputReady.load();
    const unsigned asked = g_inputAnswers;
    ReleaseSRWLockExclusive(&g_inputLock);
    if (ready)
        return true;
    const DWORD observer = g_dropObserverTid.load();
    if (!observer || !g_inputCapable.load() || g_dropStopping.load())
        return false;
    if (!PostThreadMessageW(observer, kInputInstall, 0, 0)) {
        Wh_Log(L"INPUT017 request failed error=%lu", GetLastError());
        return false;
    }
    // Wait for the observer's answer to this request (or any later one), bounded overall.
    const ULONGLONG start = GetTickCount64();
    AcquireSRWLockExclusive(&g_inputLock);
    while (!g_dropInputReady.load() && g_inputAnswers == asked &&
           !g_dropStopping.load()) {
        const ULONGLONG spent = GetTickCount64() - start;
        if (spent >= kInputRequestWaitMs ||
            !SleepConditionVariableSRW(&g_inputAnswered, &g_inputLock,
                                       DWORD(kInputRequestWaitMs - spent), 0))
            break;
    }
    const bool now = g_dropInputReady.load();
    ReleaseSRWLockExclusive(&g_inputLock);
    Wh_Log(L"INPUT017 request ready=%d waitedMs=%llu", int(now),
           GetTickCount64() - start);
    return now;
}
DWORD WINAPI DropInputThread(void*) {
    g_record = Record127;
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    g_dropObserverTid = GetCurrentThreadId();
    const HMODULE mod = InputModule();
    // The startup trial. Security software that refuses low-level hooks refuses them here, so the
    // Snap Bar and the editor's warning can know at startup, exactly as when the hooks stayed in
    // for the session. They are taken out again straight away; a drag puts them back.
    HHOOK mouse =
        mod ? SetWindowsHookExW(WH_MOUSE_LL, DropMouseProc, mod, 0) : nullptr;
    DWORD mouseError = mouse ? 0 : GetLastError();
    HHOOK keyboard =
        mod ? SetWindowsHookExW(WH_KEYBOARD_LL, DropKeyboardProc, mod, 0)
            : nullptr;
    DWORD keyboardError = keyboard ? 0 : GetLastError();
    g_mouseError = mouseError;
    g_keyboardError = keyboardError;
    const bool capable = mouse && keyboard;
    if (keyboard)
        UnhookWindowsHookEx(keyboard);
    if (mouse)
        UnhookWindowsHookEx(mouse);
    // Build 18: MOVE end is trace only, so it is hooked only while the logging setting is on.
    // Changing the setting reloads the mod, which re-runs this.
    HWINEVENTHOOK moveEnd =
        capable && Diag()
            ? SetWinEventHook(EVENT_SYSTEM_MOVESIZEEND,
                              EVENT_SYSTEM_MOVESIZEEND, nullptr, TraceMoveEnd,
                              0, 0, WINEVENT_OUTOFCONTEXT)
            : nullptr;
    Wh_Log(L"MOVE observer ready=%d", moveEnd != nullptr);
    g_inputCapable = capable && !g_dropStopping.load();
    Wh_Log(
        L"DROP observer ready=%d mouse=%d keyboard=%d mouseError=%lu keyboardError=%lu tid=%lu",
        g_inputCapable.load(), mouse != nullptr, keyboard != nullptr,
        mouseError, keyboardError, GetCurrentThreadId());
    ReportCap(kCapDropObserver, g_inputCapable.load());
    if (capable) {
        // There is no health check here, and that is a decision rather than an omission.
        //
        // Windows can silently remove a low-level hook whose thread stalls past the hook
        // timeout, and nothing reports it. Two designs were tried to detect that. Both compared
        // when the callbacks last ran against GetLastInputInfo, on the reasoning that input
        // arriving while the callbacks stand still can only mean the hooks are gone.
        //
        // It can mean other things. Measured on Windows: 29 probes in fourteen minutes, every
        // one of them finding BOTH hooks alive - input reached the session that these callbacks
        // were never called for. The likely cause is the integrity rule this mod already
        // documents for GetAsyncKeyState (see MoveLoopActive): Explorer runs at medium
        // integrity, and input belonging to a higher-integrity window is not ours to see, while
        // GetLastInputInfo counts it regardless. That has not been proven, and it does not need
        // to be: a signal that is wrong every time it fires is not a signal, whatever the cause.
        //
        // Installing the hooks per drag makes the question moot: a hook Windows takes away costs
        // at most the drag it was installed for, and the next drag installs a fresh pair.
        while (!g_dropStopping.load()) {
            MaybeRemoveInputHooks();
            RefreshLocationWatch(false);
            DWORD timeout = ResizeWait(StateWait(INFINITE));
            if (g_location.gen && timeout > 250)
                timeout = 250;
            // While the hooks are in, wake at least once a second to see whether they can go.
            if (g_inputMouse && timeout > 1000)
                timeout = 1000;
            DWORD wait = MsgWaitForMultipleObjects(1, &g_dropStopEvent, FALSE,
                                                   timeout, QS_ALLINPUT);
            if (wait == WAIT_TIMEOUT)
                continue;
            if (wait != WAIT_OBJECT_0 + 1)
                break;
            while (!g_dropStopping.load() &&
                   PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (!msg.hwnd && msg.message == kInputInstall) {
                    InstallInputHooks(mod);
                    continue;
                }
                if (!msg.hwnd && msg.message == kLocationRefresh) {
                    RefreshLocationWatch(true);
                    continue;
                }
                if (msg.message == WM_QUIT) {
                    g_dropStopping = true;
                    break;
                }
                if (msg.message == g_dropDispatchMessage.load() && !msg.hwnd)
                    continue;
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
    }
    g_inputCapable = false;
    RemoveInputHooks(L"stop");
    g_dropInputReady = false;
    g_dropObserverTid = 0;
    StopLocationWatch();
    if (moveEnd)
        UnhookWinEvent(moveEnd);
    return 0;
}
// Preview only. Snapshot the session without holding its lock across UI calls.
// The built-in STATIC class has no callback into the mod on teardown.
constexpr bool kShowZonePreview = true;
// First approximation from two separate screen regions in the v36 capture.
// Fallback and optional early tint.
constexpr BYTE kPreviewAlpha = 39;
HANDLE g_previewThread = nullptr;
// Read-only history of action 1 results before any substitution.
struct TargetHistory {
    unsigned gen = 0, first = 0, last = 0;
    unsigned note(unsigned generation, unsigned seq) {
        if (!generation || !seq)
            return 0;
        if (gen != generation) {
            gen = generation;
            first = seq;
            last = 0;
        }
        unsigned previous = last;
        last = seq;
        return previous;
    }
};
void TraceTargetOrder(unsigned gen, unsigned seq) {
    static TargetHistory history{};
    unsigned previous, first;
    {
        DropLock lock;
        if (!gen || !seq || gen != g_drop.generation || seq != g_drop.query)
            return;
        previous = history.note(gen, seq);
        first = history.first;
    }
    WCSL_TRACE(L"ORDER gen=%u seq=%u first=%u previous=%u", gen, seq, first,
               previous);
}
std::atomic<bool> g_controlSites{false};
// Under DropLock. This marker grants no placement rights.
unsigned g_previewUpdating = 0;
struct PreviewQueryEnd {
    unsigned gen, seq;
    ~PreviewQueryEnd() {
        if (!gen || !seq)
            return;
        {
            DropLock lock;
            if (g_previewUpdating != seq || g_drop.generation != gen)
                return;
            g_previewUpdating = 0;
        }
        DWORD worker = g_previewTid.load();
        if (worker)
            PostThreadMessageW(worker, WM_NULL, 0, 0);
    }
};
struct HoverObservation {
    unsigned gen = 0, seq = 0;
    bool custom = false;
    RECT boundary{};
    HWND candidate = nullptr;
    RECT target{};
    unsigned long long showAfter98 = 0;
    unsigned long long observed132 = 0;
};
HoverObservation
    g_hoverObservation{};  // protected by DropLock, never used for placement
bool HoverCurrent(const HoverObservation& h, const DropProbe& d, POINT pt) {
    return h.gen && h.gen == d.generation && h.seq && h.seq == d.query &&
           d.active && !d.cancelled && !d.released && !d.phase3 &&
           !d.nativeArrangement && d.pending == h.custom &&
           PtInRect(&h.boundary, pt);
}
// v0.2.189 flicker fix: the generation whose overlay has been shown at least
// once. Re-entering a custom zone after a brief edge crossing then shows
// instantly instead of re-arming the native-fade wait (the boundary flicker).
std::atomic<unsigned> g_previewShown{0};
// v0.2.192: the last query of this drag that showed a NATIVE preview (a no-action
// query, or a native-valid target that is not one of our zones, such as the
// full-screen maximize preview). Used to let that preview fade before our overlay
// appears; otherwise the two translucent layers stack and read as a white flash.
std::atomic<unsigned> g_nativeHoverGen{0};
std::atomic<unsigned> g_nativeHoverSeq{0};
std::atomic<bool> g_nativeFade{true};
std::atomic<bool> g_flickerFix{true};
// User-mode observation only. A sequence gap can include unrelated calls.
unsigned HoverPair(unsigned gen,
                   unsigned seq,
                   bool custom,
                   const HoverObservation& prior) {
    if (!gen || prior.gen != gen || !prior.seq || seq <= prior.seq)
        return 0;
    return 1u + 2u * unsigned(prior.custom) +
           unsigned(custom);  // NN, NC, CN, CC
}
// Presentation only. Never postpone hit testing, release or the provider thread.
// Timestamp the provider observation for correlation with uDWM ETW, not the
// actual compositor presentation. No trace session is started by the mod.
void TraceGlass(unsigned gen,
                unsigned seq,
                unsigned actionIn,
                unsigned actionOut) {
    const auto ticks = Utc();
    WCSL_TRACE(L"GLASS100 gen=%u seq=%u in=%u out=%u utc100ns=%llu", gen, seq,
               actionIn, actionOut, ticks);
}
// v0.2.206.3: the maximize preview, and the one signal that names it. In the 25 Dec logs
// every LIFE ProviderReset payload carries a cursor at the very top of the screen - y of
// 4, 5, 4, 7, 0 and 0 across six of them - while ordinary no-action queries sit at y 115
// to 191. So a provider reset means the drag entered the region where Windows shows the
// full-screen maximize preview. That preview is Aero Snap: it never reaches the
// arrangement hook (nativeAction=0 targetOK=0 at the top), so nothing else can see it.
// v0.2.192 caught this case only by waiting after every no-action query, which cost 26 of
// 73 entries a 150 ms delay; v0.2.206.2 removed that and re-exposed the overlap measured
// at frames 498 and 537 of Recording_2026-12-25_143758.mp4. This marker is sticky rather
// than seq-windowed, because the pointer can sit at the top for seconds before moving to a
// zone, and it is cleared the first time a custom preview is actually shown - so the cost
// is at most one wait per trip to the top, and ordinary movement pays nothing.
std::atomic<unsigned> g_maxPreviewGen{0};
// v0.2.206.4 DIAGNOSTIC ONLY - read-only instrumentation, no behaviour change. The question
// it answers is whether the full-screen maximize preview is reachable from user mode at all.
// Three blind spots are opened: every message id that reaches the arrangement message hook
// (it currently returns early for anything but 0x341/0x342, so we have never seen another),
// every drag-size phase around a trip to the top, and a census of visible top-level windows
// taken while the maximize preview is up and again once it is gone. If a window appears in
// the first census and not the second, the preview is an HWND and options open. If nothing
// differs, it is composited below user mode and the honest answer is that we cannot reach it.
// v0.2.206.5: the maximize preview cannot be reached - the v0.2.206.4 census found no window
// to hide, no message to intercept and no field to rewrite, and no Windows setting disables it
// without also disabling the Snap Bar we depend on. What is left is our own overlay's arrival.
// Measured at frames 131->132 of Recording_2026-12-25_145931.mp4, the two layers swap in a
// single 33 ms step: x=200 drops 69.5->60.2 as the maximize preview goes while x=1500 jumps
// 59.5->88.6 as ours lands. Ramping our alpha in turns that cut into one motion. It runs only
// after a trip to the top, so ordinary zone-to-zone entry keeps the instant feel the user
// asked for, and it is driven by the poll the overlay already runs at 16 ms.
constexpr ULONGLONG kFadeMs = 120;
// v0.2.210: moving the pointer from one zone to another inside a single drag is its own show,
// and it gets its own ramp. Shorter than the maximize one: that ramp covers a hand-off from
// Windows' own full-screen preview and can afford to be gentle, while this one happens many
// times during an ordinary drag and has to feel immediate. Tune this, not kFadeMs.
constexpr ULONGLONG kZoneFadeMs = 70;
std::atomic<unsigned> g_fadeGen{0};
std::atomic<unsigned> g_topProbeCensus{0};
unsigned long long AcrylicDeadline(const HoverObservation& prior,
                                   unsigned gen,
                                   unsigned seq,
                                   bool custom,
                                   unsigned long long now,
                                   bool reduced = false,
                                   bool shownBefore = false,
                                   bool nativeBefore = false,
                                   bool maxPreview2063 = false) {
    if (reduced)
        return 0;
    if (!custom || !gen)
        return 0;
    // The full-screen maximize preview is still collapsing. Wait it out before our
    // overlay goes up, or the two translucent layers add and read as a white flash.
    if (maxPreview2063)
        return now + 150;
    // v0.2.206: a native preview seen since our last show is waited out first, whatever
    // else is true. v0.2.192 put this test in two places below, and both were reachable
    // only after an earlier return had already answered 0 - the v0.2.189 instant re-entry
    // for a drag whose overlay has shown once, and the prior.custom branch for a drag
    // that crossed our zones before the native preview. Dragging to the top for the
    // full-screen preview and back into a zone takes both of those routes, so the wait
    // never fired and the two translucent layers stacked. One test, before both.
    if (nativeBefore)
        return now + 150;
    // v0.2.189: the overlay is already up this drag and no native preview has appeared
    // since, so there is no fresh native ghost to wait out; show the next custom zone
    // immediately (no flicker gap when crossing from one of our zones to another).
    if (shownBefore)
        return 0;
    if (prior.gen != gen || !prior.seq || seq <= prior.seq)
        return 0;
    if (prior.custom)
        return prior.showAfter98 > now ? prior.showAfter98 : 0;
    return (seq - prior.seq == 1) ? now + 150 : 0;
}
void ObserveHover(unsigned gen,
                  unsigned seq,
                  bool custom,
                  const RECT& boundary,
                  HWND candidate,
                  const RECT& target) {
    DWORD worker = g_previewTid.load();
    if (!worker || !gen || !seq)
        return;
    // v0.2.192: did a native preview show in the last couple of queries of this drag?
    const unsigned nativeSeq192 = g_nativeHoverSeq.load();
    const bool nativeBefore192 = g_nativeFade.load() &&
                                 g_nativeHoverGen.load() == gen &&
                                 seq > nativeSeq192 && seq - nativeSeq192 <= 2;
    HoverObservation prior{};
    {
        DropLock lock;
        if (g_drop.generation != gen || g_drop.query != seq)
            return;
        prior = g_hoverObservation;
        g_previewUpdating = 0;
        const auto observed132 = GetTickCount64();
        g_hoverObservation = {
            gen,
            seq,
            custom,
            boundary,
            candidate,
            target,
            AcrylicDeadline(
                prior, gen, seq, custom, observed132, g_drop.reducedMotion104,
                g_flickerFix.load() && g_previewShown.load() == gen,
                nativeBefore192,
                g_nativeFade.load() && g_maxPreviewGen.load() == gen),
            observed132};
    }
    // A non-custom hover IS a native preview (for example the maximize preview, or a
    // native zone that is not ours). Record it so the next custom show waits for it.
    if (!custom) {
        g_nativeHoverGen.store(gen);
        g_nativeHoverSeq.store(seq);
    }
    PostThreadMessageW(worker, WM_NULL, 0, 0);
    TraceGlass(gen, seq, 1, custom ? 0u : 1u);
    const unsigned pair = HoverPair(gen, seq, custom, prior);
    if (pair && !CloseRect(prior.target, target, 0)) {
        WCSL_TRACE(
            L"SWITCH gen=%u fromSeq=%u seq=%u pair=%u gap=%u from=(%ld,%ld,%ld,%ld) to=(%ld,%ld,%ld,%ld)",
            gen, prior.seq, seq, pair, seq - prior.seq - 1, prior.target.left,
            prior.target.top, prior.target.right, prior.target.bottom,
            target.left, target.top, target.right, target.bottom);
    }
}
// A raw WindowId is only a candidate handle. Never send messages or change it.
void TraceControl(const HoverObservation& h,
                  HWND source,
                  const wchar_t* stage) {
    if (!Diag())
        return;
    HWND w = h.candidate;
    DWORD pid = 0, cloak = 0;
    DWORD tid = w ? GetWindowThreadProcessId(w, &pid) : 0;
    RECT r{};
    BOOL ok = tid && GetWindowRect(w, &r);
    HRESULT hr =
        tid ? DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloak, sizeof(cloak))
            : E_HANDLE;
    WCSL_TRACE(
        L"CONTROL seq=%u custom=%d stage=%ls candidate=%p sameSource=%d pid=%lu tid=%lu visible=%d cloakHr=%08lX cloak=%lu rectOk=%d rect=(%ld,%ld,%ld,%ld)",
        h.seq, h.custom, stage, w, w == source, pid, tid,
        tid && IsWindowVisible(w), static_cast<unsigned long>(hr), cloak, ok,
        r.left, r.top, r.right, r.bottom);
}
// Diagnostic only. Do not feed this snapshot into the occupancy cache.
struct GridSnapshot {
    HWND source, overlay;
    RECT work;
    unsigned seq, mask = 0, unreadable = 0;
};
int SnapshotZone(const RECT& work, const RECT& frame) {
    double width = double(work.right) - work.left,
           height = double(work.bottom) - work.top;
    if (width <= 0 || height <= 0)
        return -1;
    for (unsigned i = 0; i < kPrototypeZoneCount; ++i) {
        auto z = GetPrototypeGeometry(i);
        RECT r{
            LONG(std::lround(work.left + width * z.column / kPrototypeColumns)),
            LONG(std::lround(work.top + height * z.row / kPrototypeRows)),
            LONG(std::lround(work.left + width * (z.column + z.columnSpan) /
                                             kPrototypeColumns)),
            LONG(std::lround(work.top +
                             height * (z.row + z.rowSpan) / kPrototypeRows))};
        if (CloseRect(frame, r, 2))
            return int(i);
    }
    return -1;
}
BOOL CALLBACK ObserveGridWindow(HWND w, LPARAM data) {
    if (g_dropStopping.load())
        return FALSE;
    auto& q = *reinterpret_cast<GridSnapshot*>(data);
    if (w == q.source || w == q.overlay || !IsWindowVisible(w) || IsIconic(w))
        return TRUE;
    RECT r{};
    DWORD cloak = 0;
    if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                     sizeof(r)))) {
        ++q.unreadable;
        return TRUE;
    }
    int zone = SnapshotZone(q.work, r);
    if (zone < 0 ||
        FAILED(
            DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloak, sizeof(cloak))) ||
        cloak)
        return TRUE;
    q.mask |= 1u << zone;
    WCSL_TRACE(L"GRID candidate seq=%u zone=%d hwnd=%p arranged=%d", q.seq,
               zone + 1, w,
               g_arrangedQuery ? int(g_arrangedQuery(w) != 0) : -1);
    return TRUE;
}
void ObserveGrid(const HoverObservation& h, HWND source, HWND overlay) {
    // EnumWindows plus two DWM calls per window, during a drag, and its only output is the log
    // line at the end of it.
    if (!Diag())
        return;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromRect(&h.target, MONITOR_DEFAULTTONULL),
                         &mi))
        return;
    GridSnapshot q{source, overlay, mi.rcWork, h.seq};
    BOOL complete =
        EnumWindows(ObserveGridWindow, reinterpret_cast<LPARAM>(&q));
    WCSL_TRACE(L"GRID before seq=%u complete=%d mask=0x%X unreadable=%u", h.seq,
               complete != 0, q.mask, q.unreadable);
}
// Only clip the preview. Neither the destination nor the source is resized.
int PreviewDiameter(int width, int height, UINT dpi) {
    int diameter = MulDiv(16, dpi ? dpi : 96, 96);
    if (diameter > width)
        diameter = width;
    if (diameter > height)
        diameter = height;
    return diameter;
}
void TracePreviewSource(HWND hwnd,
                        unsigned gen,
                        const wchar_t* stage,
                        unsigned seq,
                        bool custom) {
    if (!Diag())
        return;
    POINT pt{};
    BOOL cursorOk = GetCursorPos(&pt);
    RECT frame{};
    DWORD cloak = 0;
    BOOL ok = GetWindowRect(hwnd, &frame);
    HRESULT hr =
        DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloak, sizeof(cloak));
    WCSL_TRACE(
        L"PREVIEW source gen=%u stage=%ls hwnd=%p visible=%d iconic=%d cloakHr=%08lX cloak=%lu rectOk=%d rect=(%ld,%ld,%ld,%ld) seq=%u custom=%d cursorOk=%d cursor=(%ld,%ld) offset=(%ld,%ld)",
        gen, stage, hwnd, IsWindowVisible(hwnd), IsIconic(hwnd),
        static_cast<unsigned long>(hr), cloak, ok, frame.left, frame.top,
        frame.right, frame.bottom, seq, custom, cursorOk, pt.x, pt.y,
        frame.left - pt.x, frame.top - pt.y);
}
// Worker only. Observe the source HWND, never infer compositor opacity from it.
// Preview worker only. Compare observed holds, never infer what DWM rendered.
struct HoverHistory {
    unsigned gen = 0, previous = 0, entries = 0, hides = 0;
    bool lastCustom = false;
    RECT lastTarget{};
    void begin(unsigned current) {
        if (gen != current) {
            *this = HoverHistory{};
            gen = current;
        }
    }
    void settle(unsigned seq, bool custom, const RECT& target) {
        previous = seq;
        lastCustom = custom;
        lastTarget = target;
        entries = 0;
        hides = 0;
    }
};
// Use the shell-provided insertion reference only for the matching hit.
// Never assign Z order to the shell or to the source window.
// Worker-local only. HWND observations cannot establish miniature visibility.
// Worker-only observation. Hit testing cannot identify compositor-only visuals.
void ProbeHit(const HoverObservation& h, const MoveTrace& m, DWORD age) {
    if (!Diag())
        return;
    const RECT& r = h.target;
    if (!m.up || !m.gen || !m.hwnd || m.gen != h.gen || !h.seq || age > 400 ||
        r.left >= r.right || r.top >= r.bottom)
        return;
    DWORD pid = 0;
    if (!m.tid || GetWindowThreadProcessId(m.hwnd, &pid) != m.tid ||
        pid != m.pid)
        return;
    const auto quarter = [](long lo, long hi) {
        return static_cast<long>(lo + (static_cast<long long>(hi) - lo) / 4);
    };
    const POINT p{quarter(r.left, r.right), quarter(r.top, r.bottom)};
    const HWND child = WindowFromPhysicalPoint(p);
    const HWND root = child ? GetAncestor(child, GA_ROOT) : nullptr;
    DWORD topPid = 0;
    const DWORD topTid = root ? GetWindowThreadProcessId(root, &topPid) : 0;
    WCSL_TRACE(
        L"HIT96 gen=%u seq=%u ageMs=%lu custom=%d pt=(%ld,%ld) root=%p source=%d bar=%d pid=%lu tid=%lu",
        m.gen, h.seq, age, int(h.custom), p.x, p.y, root,
        topTid ? int(root == m.hwnd) : -1, int(root && root == h.candidate),
        topPid, topTid);
}
struct BarTrace {
    HoverObservation hit{};
    DWORD owner = 0;
    int previous = -2;
    void bind(const HoverObservation& h, HWND source, DWORD provider) {
        *this = BarTrace{};
        DWORD pid = 0;
        if (!h.gen || !h.seq || !provider || !h.candidate ||
            h.candidate == source ||
            GetWindowThreadProcessId(h.candidate, &pid) != provider ||
            pid != GetCurrentProcessId() ||
            GetAncestor(h.candidate, GA_ROOT) != h.candidate ||
            !IsWindowVisible(h.candidate))
            return;
        hit = h;
        owner = provider;
    }
    void sample(unsigned gen, DWORD age) {
        if (!owner || gen != hit.gen || age > 400)
            return;
        DWORD pid = 0, cloak = 0;
        const HWND bar = hit.candidate;
        const bool valid = GetWindowThreadProcessId(bar, &pid) == owner &&
                           pid == GetCurrentProcessId();
        int state = -1;
        if (valid) {
            if (!IsWindowVisible(bar))
                state = 0;
            else if (FAILED(DwmGetWindowAttribute(bar, DWMWA_CLOAKED, &cloak,
                                                  sizeof(cloak))))
                state = 3;
            else
                state = cloak ? 2 : 1;
        }
        if (state != previous) {
            WCSL_TRACE(
                L"BAR95 gen=%u seq=%u custom=%d ageMs=%lu bar=%p state=%d target=(%ld,%ld,%ld,%ld)",
                gen, hit.seq, int(hit.custom), age, bar, state, hit.target.left,
                hit.target.top, hit.target.right, hit.target.bottom);
            previous = state;
        }
        if (!valid)
            owner = 0;
    }
};
HWND PreviewAnchor(const HoverObservation& h,
                   const DropProbe& d,
                   HWND tint,
                   HWND full) {
    HWND w = h.candidate;
    if (!w || w == d.hwnd || w == tint || w == full || !g_controlSites.load() ||
        !h.custom || !d.generation || !d.query || h.gen != d.generation ||
        h.seq != d.query || !CloseRect(h.target, d.target, 0) ||
        !CloseRect(h.boundary, d.boundary, 0))
        return nullptr;
    DWORD pid = 0, cloak = 0;
    RECT r{};
    const auto& b = d.boundary;
    if (!d.providerTid || GetWindowThreadProcessId(w, &pid) != d.providerTid ||
        pid != GetCurrentProcessId() || GetAncestor(w, GA_ROOT) != w ||
        !IsWindowVisible(w) || !GetWindowRect(w, &r) || b.left >= b.right ||
        b.top >= b.bottom || r.left > b.left || r.top > b.top ||
        r.right < b.right || r.bottom < b.bottom ||
        FAILED(
            DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloak, sizeof(cloak))) ||
        cloak)
        return nullptr;
    return w;
}
bool ShowPreview(HWND overlay, HWND anchor, const RECT& r) {
    return SetWindowPos(overlay, anchor ? anchor : HWND_TOPMOST, r.left, r.top,
                        r.right - r.left, r.bottom - r.top,
                        SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER) !=
           FALSE;
}
struct ReleaseFrames {
    unsigned gen = 0, count = 0;
    DWORD last = 0;
    bool due(const MoveTrace& m, DWORD now) {
        if (!m.gen || !m.up || !m.hwnd || DWORD(now - m.release) > 400u)
            return false;
        if (gen != m.gen) {
            gen = m.gen;
            count = 0;
        }
        if (count >= 26 || (count && DWORD(now - last) < 15u))
            return false;
        last = now;
        ++count;
        return true;
    }
};
bool SampleReleaseFrame(ReleaseFrames& frames,
                        const MoveTrace& m,
                        bool position = false) {
    if (!Diag())
        return false;
    const DWORD now = GetTickCount();
    if (!m.up || !m.gen || !m.hwnd || DWORD(now - m.release) > 400u)
        return false;
    if (!frames.due(m, now))
        return frames.count < 26;
    DWORD pid = 0, cloak = 0;
    if (GetWindowThreadProcessId(m.hwnd, &pid) != m.tid || pid != m.pid)
        return false;
    RECT r{};
    const auto hr = DwmGetWindowAttribute(m.hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                          &r, sizeof(r));
    const auto hc =
        DwmGetWindowAttribute(m.hwnd, DWMWA_CLOAKED, &cloak, sizeof(cloak));
    SYSTEMTIME wall{};
    GetLocalTime(&wall);
    const auto utc102 = Utc();
    WCSL_TRACE(
        L"%ls gen=%u ageMs=%lu wall=%02u.%03u visible=%d iconic=%d cloakKnown=%d cloak=%lu frameKnown=%d frame=(%ld,%ld,%ld,%ld) utc100ns=%llu",
        position ? L"POSITION" : L"TRANSITION", m.gen, DWORD(now - m.release),
        unsigned(wall.wSecond), unsigned(wall.wMilliseconds),
        IsWindowVisible(m.hwnd), IsIconic(m.hwnd), SUCCEEDED(hc), cloak,
        SUCCEEDED(hr), r.left, r.top, r.right, r.bottom, utc102);
    return frames.count < 26;
}
// Observation only. Separate sequence numbers, never used for drop eligibility.
MoveTrace g_positionSample{};
void ObservePosition(HWND hwnd, DWORD tick) {
    const DWORD worker = g_previewTid.load();
    if (!worker || !hwnd || g_dropStopping.load())
        return;
    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (!tid || !pid)
        return;
    unsigned serial;
    {
        DropLock lock;
        serial = g_positionSample.gen + 1u;
        if (!serial)
            serial = 1;
        g_positionSample = {hwnd, serial, tick, tick, pid, tid, true, 0, false};
    }
    const BOOL woke = PostThreadMessageW(worker, WM_NULL, 0, 0);
    WCSL_TRACE(L"POSITION start gen=%u hwnd=%p tick=%lu wake=%d", serial, hwnd,
               tick, int(woke));
}
// v77: match the work-edge adjustment separately from the snap destination.
RECT PreviewBounds(RECT t, const RECT& w, UINT dpi) {
    if (!dpi || dpi > 960 || t.left < w.left || t.right > w.right ||
        t.top < w.top || t.bottom > w.bottom || t.left >= t.right ||
        t.top >= t.bottom)
        return t;
    const int m = int(8u * dpi / 96u);
    const int l = t.left == w.left ? m : 0, r = t.right == w.right ? m : 0;
    const int a = t.top == w.top ? m : 0, b = t.bottom == w.bottom ? m : 0;
    if (static_cast<long long>(t.right) - t.left <= l + r ||
        static_cast<long long>(t.bottom) - t.top <= a + b)
        return t;
    return {t.left + l, t.top + a, t.right - r, t.bottom - b};
}
// Experimental user32 accent policy. Never target a dragged or shell-owned HWND.
struct AccentSurface {
    struct Policy {
        DWORD state, flags, color, animation;
    };
    struct Attribute {
        DWORD id, reserved;
        Policy* data;
        SIZE_T bytes;
    };
    static_assert(sizeof(Policy) == 16 && sizeof(Attribute) == 24);
    using Setter = BOOL(WINAPI*)(HWND, Attribute*);
    HWND window = nullptr;
    ~AccentSurface() {
        if (window)
            DestroyWindow(window);
    }
    bool prepare(Setter set, BYTE alpha) {
        if (!set)
            return false;
        window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                     WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                                 L"STATIC", L"", WS_POPUP | SS_WHITERECT, 0, 0,
                                 1, 1, nullptr, nullptr,
                                 GetModuleHandleW(nullptr), nullptr);
        if (!window || !SetLayeredWindowAttributes(window, 0, alpha, LWA_ALPHA))
            return false;
        // Diagnostic only. One green step selects the dark non-grey branch on the traced build.
        Policy blur{4, 2, 0x00545554, 0};
        Attribute request{19, 0, &blur, sizeof(blur)};
        return set(window, &request) != FALSE;
    }
};
bool PreviewCandidate(const DropProbe& d, ULONGLONG now) {
    return d.generation && d.hwnd && d.active && d.pending && !d.cancelled &&
           !d.nativeArrangement && !d.released && !d.phase3 && now >= d.start &&
           now - d.start <= 30000 && d.target.left < d.target.right &&
           d.target.top < d.target.bottom;
}
bool PreviewStillValid(const DropProbe& d, bool requireHit = true) {
    DWORD pid = 0;
    POINT pt{};
    return g_dropInputReady.load() && !g_dropStopping.load() &&
           GetWindowThreadProcessId(d.hwnd, &pid) == d.tid && pid == d.pid &&
           IsWindowVisible(d.hwnd) && !IsIconic(d.hwnd) &&
           // v0.2.221: with the key state blind the button always reads up, so the move loop is
           // the only honest answer to "is this drag still going".
           (d.keyBlind
                ? MoveLoopActive(d.tid)
                : ((GetAsyncKeyState(d.swapped ? VK_RBUTTON : VK_LBUTTON) &
                    0x8000) &&
                   !(GetAsyncKeyState(VK_ESCAPE) & 0x8000))) &&
           GetCursorPos(&pt) && (!requireHit || PtInRect(&d.boundary, pt));
}
// Retain only an already displayed surface for one worker pass during a
// provider refresh. Never show, reposition or commit from the old hit.
bool HoldPreview(const DropProbe& d,
                 unsigned updating,
                 unsigned held,
                 unsigned shown,
                 HWND source,
                 ULONGLONG now) {
    return shown && shown == d.generation && source == d.hwnd && updating &&
           updating == d.query && held != updating && !d.pending && d.active &&
           !d.cancelled && !d.nativeArrangement && !d.released && !d.phase3 &&
           now >= d.start && now - d.start <= 30000 &&
           PreviewStillValid(d, false);
}
// Final presentation check after popup preparation. Never hold the lock over a window API.
bool FreshPreview(const DropProbe& snapshot) {
    if (!PreviewStillValid(snapshot))
        return false;
    const auto now = GetTickCount64();
    DropLock lock;
    return PreviewCandidate(g_drop, now) &&
           g_drop.generation == snapshot.generation &&
           g_drop.query == snapshot.query && g_drop.hwnd == snapshot.hwnd &&
           g_drop.pid == snapshot.pid && g_drop.tid == snapshot.tid &&
           CloseRect(g_drop.target, snapshot.target, 0) &&
           CloseRect(g_drop.boundary, snapshot.boundary, 0);
}

// v0.2.206.1: true while the overlay must stay up to cover a placement in flight. Clears
// itself on arrival plus a two-frame grace, on the hard timeout, or if the window is gone,
// so no path leaves the overlay owned by a drag that has finished.
// v0.2.206.4 DIAGNOSTIC: read-only. Never changes a window, never takes a lock the shell
// holds. Bounded to 160 entries so a stuck probe cannot flood the log.
bool CoverPlacement(const DropProbe& d, unsigned shown, HWND source) {
    if (!kCoverPlacement)
        return false;
    if (!shown || shown != d.generation || source != d.hwnd)
        return false;
    unsigned gen = g_coverGen.load();
    if (gen != shown) {
        // Arm here rather than in SelfPlace. In the measured log the hide ran 8 ms
        // before the placement was even posted, so arming at the placement is too late -
        // the overlay is already down. This is the first poll that sees the release.
        if (gen || g_coverDone.load() == shown || !g_selfPlace.load())
            return false;
        if (!d.released || !d.pending || d.cancelled || d.nativeArrangement)
            return false;
        if (IsRectEmpty(&d.target))
            return false;
        ArmCover(shown, d.target, kCoverArmMs);
        Wh_Log(L"COVER2061 gen=%u armed target=(%ld,%ld,%ld,%ld)", shown,
               d.target.left, d.target.top, d.target.right, d.target.bottom);
        gen = shown;
    }
    const ULONGLONG now = GetTickCount64(), until = g_coverUntil.load();
    if (!until || now >= until) {
        Wh_Log(L"COVER2061 gen=%u released=timeout", gen);
        ClearCover();
        return false;
    }
    RECT frame{};
    if (!IsWindow(d.hwnd) || !GetWindowRect(d.hwnd, &frame)) {
        Wh_Log(L"COVER2061 gen=%u released=window-gone", gen);
        ClearCover();
        return false;
    }
    const RECT placed{g_coverL.load(), g_coverT.load(), g_coverR.load(),
                      g_coverB.load()};
    if (CloseRect(frame, placed, 2)) {
        ULONGLONG grace = g_coverGrace.load();
        if (!grace) {
            grace = now + kCoverGraceMs;
            g_coverGrace.store(grace);
        }
        if (now >= grace) {
            Wh_Log(L"COVER2061 gen=%u released=arrived heldMs=%llu", gen,
                   now - g_coverFrom.load());
            ClearCover();
            return false;
        }
    }
    return true;
}
DWORD WINAPI PreviewThread(void*) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HWND overlay = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        L"STATIC", L"", WS_POPUP | SS_WHITERECT, 0, 0, 1, 1, nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!overlay ||
        !SetLayeredWindowAttributes(overlay, 0, kPreviewAlpha, LWA_ALPHA)) {
        Wh_Log(L"PREVIEW ready=0 error=%lu", GetLastError());
        if (overlay)
            DestroyWindow(overlay);
        return 0;
    }
    const HWND tint = overlay;
    AccentSurface full;
    auto user79 = GetModuleHandleW(L"user32.dll");
    auto proc79 = user79
                      ? GetProcAddress(user79, "SetWindowCompositionAttribute")
                      : nullptr;
    const auto setter79 = reinterpret_cast<AccentSurface::Setter>(proc79);
    const bool readyFull = full.prepare(setter79, 255);
    // A window region excludes system rounding. Only opt in our own acrylic popup.
    constexpr DWORD cornerPreference94 = 33;  // DWMWA_WINDOW_CORNER_PREFERENCE
    constexpr DWORD round94 = 2;              // DWMWCP_ROUND
    const HRESULT cornerResult94 =
        readyFull ? DwmSetWindowAttribute(full.window, cornerPreference94,
                                          &round94, sizeof(round94))
                  : E_FAIL;
    const bool systemCorners94 = SUCCEEDED(cornerResult94);
    Wh_Log(L"CORNER94 ready=%d hr=0x%08X system=%d", int(readyFull),
           static_cast<unsigned>(cornerResult94), int(systemCorners94));
    Wh_Log(
        L"MATERIAL setup requested=4 flags=2 color=00545554 export=%d fullAccepted=%d",
        int(proc79 != nullptr), int(readyFull));
    const UINT systemDpi = GetDpiForSystem();
    g_previewTid = GetCurrentThreadId();
    Wh_Log(L"PREVIEW ready=1 alpha=%u", static_cast<unsigned>(kPreviewAlpha));
    unsigned shown = 0, failedAnchorSeq89 = 0, failedAnchorGen89 = 0;
    // Build 19.4: a hover the overlay could not be shown for. Up to 19.3 that ended this thread,
    // and with it the preview, the confirm button and self-placement for the rest of the
    // session. Now that one hover goes without a preview and the next one tries again.
    unsigned failedSeq194 = 0, failedGen194 = 0;
    // v0.2.206.5: the live ramp. Thread-local to the preview thread; g_fadeGen is the
    // atomic mirror the wait below reads to stay awake while one is running.
    unsigned fadeGen2065 = 0, fadeSeq2065 = 0;
    BYTE fadeTarget2065 = 0;
    ULONGLONG fadeStart2065 = 0,
              fadeMs2065 = 0;  // v0.2.210: duration is per ramp, not global
    RECT displayed{};
    ULONGLONG sampleAt = 0;
    BarTrace bar95{};
    ReleaseFrames frames{}, positionFrames{};
    unsigned sampled = 0, shownSeq = 0, held = 0;
    ClickButton button115;
    unsigned late121 = 0;
    HoverHistory history{};
    HWND source = nullptr;
    int lastWidth = 0, lastHeight = 0, lastDiameter = 0;
    while (!g_dropStopping.load()) {
        DropProbe d;
        HoverObservation h;
        MoveTrace motion{}, position84{};
        unsigned updating;
        {
            DropLock guard;
            updating = g_previewUpdating;
            d = g_drop;
            h = g_hoverObservation;
            motion = g_moveTrace;
            position84 = g_positionSample;
        }
        bool pending = PreviewCandidate(d, GetTickCount64());
        bool visible = pending && PreviewStillValid(d);
        // The cursor can cross the old boundary after the snapshot while
        // DropBeginQuery invalidates that hit. Recheck once, without waiting.
        const unsigned snapshotQuery = d.query;
        bool refreshed = false;
        if (shown && shown == d.generation && pending && !visible) {
            {
                DropLock guard;
                if (g_drop.generation == shown && g_drop.hwnd == source &&
                    g_drop.query != snapshotQuery) {
                    updating = g_previewUpdating;
                    d = g_drop;
                    h = g_hoverObservation;
                    motion = g_moveTrace;
                    refreshed = true;
                }
            }
            if (refreshed) {
                pending = PreviewCandidate(d, GetTickCount64());
                visible = pending && PreviewStillValid(d);
            }
        }
        // v0.2.206.5: advance the ramp. One SetLayeredWindowAttributes per poll, linear over
        // kFadeMs, then the exact target so the end state is identical to no fade at all.
        // v0.2.206.5: restore the overlay's own alpha and forget the ramp. Called at every
        // point the overlay goes down, so a partial alpha can never be seen by the next show.
        auto endFade2065 = [&] {
            if (!fadeGen2065)
                return;
            SetLayeredWindowAttributes(overlay, 0, fadeTarget2065, LWA_ALPHA);
            fadeGen2065 = 0;
            g_fadeGen.store(0);
        };
        if (fadeGen2065) {
            const ULONGLONG elapsed = GetTickCount64() - fadeStart2065;
            if (elapsed >= fadeMs2065 || fadeGen2065 != d.generation ||
                !shown) {
                WCSL_TRACE(L"FADE2065 gen=%u seq=%u end elapsed=%llu",
                           fadeGen2065, fadeSeq2065, elapsed);
                endFade2065();
            } else {
                const unsigned step = unsigned(fadeTarget2065) *
                                      unsigned(elapsed) / unsigned(fadeMs2065);
                SetLayeredWindowAttributes(
                    overlay, 0, BYTE(step > 8 ? step : 8), LWA_ALPHA);
            }
        }
        history.begin(d.generation);
        // v0.2.206.1: the cover is a hold of its own. It must not touch `held`, which
        // tracks the hover query a normal hold belongs to, and there is no such query here.
        const bool cover = CoverPlacement(d, shown, source);
        const bool hold = cover || HoldPreview(d, updating, held, shown, source,
                                               GetTickCount64());
        if (refreshed)
            WCSL_TRACE(
                L"REFRESH gen=%u old=%u new=%u updating=%u visible=%d hold=%d",
                shown, snapshotQuery, d.query, updating, int(visible),
                int(hold));
        if (hold && !cover) {
            held = updating;
            WCSL_TRACE(L"PREVIEW hold gen=%u seq=%u", shown, held);
        }
        // Pending candidates keep the regular 16 ms worker poll active, and the acrylic
        // deadline is preserved: nothing is shown before it.
        // v0.2.220: the early-tint branch is gone. g_earlyTint was a profile flag ReadProfile
        // never assigned, so it was always false, early133 always false and earlyAnchor133
        // always null - the branch only ever set visible=false, which is what is left.
        if (h.custom && visible && h.gen == d.generation && h.seq == d.query &&
            h.showAfter98 && GetTickCount64() < h.showAfter98)
            visible = false;
        if (shown && !hold && (!visible || shown != d.generation)) {
            if (shown == history.gen)
                ++history.hides;
            ShowWindow(overlay, SW_HIDE);
            endFade2065();
            WCSL_TRACE(
                L"PREVIEW hide gen=%u shownSeq=%u snapshot=%u query=%u updating=%u held=%u pending=%d released=%d cancelled=%d native=%d",
                shown, shownSeq, snapshotQuery, d.query, updating, held,
                int(pending), int(d.released), int(d.cancelled),
                int(d.nativeArrangement));
            TracePreviewSource(source, shown, L"hide", shownSeq, true);
            shown = 0;
        }
        if (visible && h.custom && h.gen == d.generation && h.seq == d.query &&
            !(d.generation == failedGen194 && d.query == failedSeq194) &&
            (!shown || !CloseRect(displayed, d.target) ||
             shownSeq != d.query)) {
            const HWND anchor = (d.query == failedAnchorSeq89 &&
                                 d.generation == failedAnchorGen89)
                                    ? nullptr
                                    : PreviewAnchor(h, d, tint, full.window);
            const HWND next = readyFull && anchor ? full.window : tint;
            if (next != overlay) {
                if (shown) {
                    ShowWindow(overlay, SW_HIDE);
                    endFade2065();
                }
                overlay = next;
                lastWidth = lastHeight = lastDiameter = 0;
            }
            // Build 19.4: the target monitor's DPI, as for the button. The system DPI is the
            // primary monitor's at sign-in, and the dragged window's is 96 when it is unaware.
            UINT zoneDpi = MonitorDpi(
                MonitorFromRect(&d.selectedWork, MONITOR_DEFAULTTONEAREST));
            if (!zoneDpi)
                zoneDpi = systemDpi;
            const RECT r = PreviewBounds(d.target, d.selectedWork, zoneDpi);
            const int previewWidth = r.right - r.left,
                      previewHeight = r.bottom - r.top;
            const int diameter =
                PreviewDiameter(previewWidth, previewHeight, zoneDpi);
            if (previewWidth != lastWidth || previewHeight != lastHeight ||
                diameter != lastDiameter) {
                const bool useSystem94 =
                    overlay == full.window && systemCorners94;
                if (!useSystem94) {
                    HRGN region = CreateRoundRectRgn(0, 0, previewWidth + 1,
                                                     previewHeight + 1,
                                                     diameter, diameter);
                    if (!region || !SetWindowRgn(overlay, region, TRUE)) {
                        if (region)
                            DeleteObject(region);
                        Wh_Log(L"PREVIEW region failed gen=%u seq=%u",
                               d.generation, d.query);
                        failedGen194 = d.generation;
                        failedSeq194 = d.query;
                        lastWidth = lastHeight = lastDiameter = 0;
                        if (shown) {
                            ShowWindow(overlay, SW_HIDE);
                            endFade2065();
                            shown = 0;
                        }
                        continue;
                    }
                    // Windows owns the successful region.
                }
                WCSL_TRACE(L"CORNER94 seq=%u system=%d regionDiameter=%d",
                           d.query, int(useSystem94),
                           useSystem94 ? 0 : diameter);
                lastWidth = previewWidth;
                lastHeight = previewHeight;
                lastDiameter = diameter;
            }
            // v0.2.206.5: when this show follows a trip to the top, start the overlay dim so
            // it eases in rather than replacing the maximize preview in a single frame. The
            // alpha is always restored on hide, so a show that never happens cannot leave the
            // overlay faint for the next one.
            // v0.2.210: two things now arm a ramp. The maximize hand-off, once per drag, exactly
            // as before. And a move to a different zone inside one drag: `shownSeq` is the query
            // the overlay is currently displaying, so a differing query means the preview is
            // about to jump to another zone, which is its own show and gets the shorter ramp.
            const BYTE target2065 =
                BYTE(overlay == full.window ? 255 : kPreviewAlpha);
            const bool afterMax2065 = g_maxPreviewGen.load() == d.generation &&
                                      fadeGen2065 != d.generation;
            const bool zoneMove2065 =
                shown && shown == d.generation && d.query != shownSeq;
            const ULONGLONG ms2065 = afterMax2065 ? kFadeMs : kZoneFadeMs;
            const bool armed2065 = ms2065 && (afterMax2065 || zoneMove2065);
            if (armed2065)
                SetLayeredWindowAttributes(overlay, 0, BYTE(target2065 / 8),
                                           LWA_ALPHA);
            if (!FreshPreview(d)) {
                WCSL_TRACE(L"HANDOVER99 stale gen=%u seq=%u", d.generation,
                           d.query);
                if (shown) {
                    ShowWindow(overlay, SW_HIDE);
                    endFade2065();
                    shown = 0;
                    ++history.hides;
                }
            } else if (ShowPreview(overlay, anchor, r)) {
                if (armed2065) {
                    fadeGen2065 = d.generation;
                    fadeSeq2065 = d.query;
                    fadeTarget2065 = target2065;
                    fadeStart2065 = GetTickCount64();
                    fadeMs2065 = ms2065;
                    g_fadeGen.store(
                        d.generation);  // keeps the 16 ms poll alive
                    WCSL_TRACE(
                        L"FADE2065 gen=%u seq=%u begin kind=%s target=%u ms=%llu",
                        d.generation, d.query, afterMax2065 ? L"max" : L"zone",
                        unsigned(target2065), ms2065);
                }
                source = d.hwnd;
                shownSeq = d.query;
                WCSL_TRACE(L"SHOW132 gen=%u seq=%u tick=%lu", d.generation,
                           d.query, DWORD(GetTickCount64()));
                WCSL_TRACE(L"FADE133 gen=%u seq=%u acrylic=%d due=%llu",
                           d.generation, d.query, int(overlay != tint),
                           h.showAfter98);
                if (h.showAfter98)
                    WCSL_TRACE(L"ACRYLIC98 gen=%u seq=%u due=%llu shownAt=%llu",
                               h.gen, h.seq, h.showAfter98, GetTickCount64());
                WCSL_TRACE(
                    L"STACK89 gen=%u seq=%u bar=%p anchor=%p adjacent=%d blur=%d",
                    d.generation, d.query, h.candidate, anchor,
                    int(anchor && GetWindow(overlay, GW_HWNDPREV) == anchor),
                    int(overlay != tint));
                shown = d.generation;
                g_previewShown.store(
                    d.generation);  // enable instant re-entry for this drag
                // v0.2.206.3: our overlay is up, so the maximize preview has been waited
                // out. One wait per trip to the top, never more.
                if (g_maxPreviewGen.exchange(0) == d.generation)
                    Wh_Log(L"MAXPREV2063 gen=%u cleared=shown", d.generation);
                displayed =
                    d.target;  // logical target used by HANDOFF and hover deduplication
                RECT actual{};
                const bool measured = GetWindowRect(overlay, &actual) != FALSE;
                BYTE observedAlpha = 0;
                DWORD flags = 0;
                const BOOL gotAlpha = GetLayeredWindowAttributes(
                    overlay, nullptr, &observedAlpha, &flags);
                WCSL_TRACE(
                    L"MATERIAL gen=%u seq=%u accepted=%d accent=%d alpha=%u alphaRead=%d dpi=%u visual=(%ld,%ld,%ld,%ld) boundsOK=%d",
                    shown, shownSeq, int(readyFull), overlay == tint ? 0 : 4,
                    unsigned(overlay == full.window ? 255 : kPreviewAlpha),
                    gotAlpha && (flags & LWA_ALPHA) ? int(observedAlpha) : -1,
                    systemDpi, r.left, r.top, r.right, r.bottom,
                    int(measured && CloseRect(actual, r, 0)));

                WCSL_TRACE(L"PREVIEW show gen=%u target=(%ld,%ld,%ld,%ld)",
                           shown, displayed.left, displayed.top,
                           displayed.right, displayed.bottom);
            } else {
                Wh_Log(L"PREVIEW show failed error=%lu anchor=%p",
                       GetLastError(), anchor);
                if (anchor) {
                    // Bar may have closed between validation and positioning.
                    // Retry once as tint after the next live-state check.
                    failedAnchorGen89 = d.generation;
                    failedAnchorSeq89 = d.query;
                    ShowWindow(overlay, SW_HIDE);
                    endFade2065();
                    shown = 0;
                    continue;
                }
                failedGen194 = d.generation;
                failedSeq194 = d.query;
                ShowWindow(overlay, SW_HIDE);
                endFade2065();
                shown = 0;
                continue;
            }
        }
        POINT pt{};
        DWORD pid = 0;
        if (h.seq && (sampled != h.seq || sampleAt) && GetCursorPos(&pt) &&
            HoverCurrent(h, d, pt) && d.hwnd &&
            GetWindowThreadProcessId(d.hwnd, &pid) == d.tid && pid == d.pid) {
            if (sampled != h.seq) {
                ++history.entries;
                sampled = h.seq;
                if (h.custom)
                    WCSL_TRACE(
                        L"HANDOVER99 enter gen=%u seq=%u due=%llu now=%llu",
                        h.gen, h.seq, h.showAfter98, GetTickCount64());
                bar95.bind(h, d.hwnd, d.providerTid);
                TracePreviewSource(d.hwnd, h.gen, L"enter", h.seq, h.custom);
                TraceControl(h, d.hwnd, L"enter");
                sampleAt = GetTickCount64() + 500;
            } else if (GetTickCount64() >= sampleAt) {
                TracePreviewSource(d.hwnd, h.gen, L"hold", h.seq, h.custom);
                TraceControl(h, d.hwnd, L"hold");
                if (h.custom && shown == h.gen && shownSeq == h.seq)
                    WCSL_TRACE(
                        L"STACK89 hold gen=%u seq=%u adjacent=%d blur=%d",
                        h.gen, h.seq,
                        int(h.candidate &&
                            GetWindow(overlay, GW_HWNDPREV) == h.candidate),
                        int(overlay != tint));
                WCSL_TRACE(
                    L"HANDOFF gen=%u prevSeq=%u prevCustom=%d seq=%u custom=%d sameTarget=%d entries=%u hides=%u overlayMatch=%d target=(%ld,%ld,%ld,%ld)",
                    h.gen, history.previous,
                    history.previous ? int(history.lastCustom) : -1, h.seq,
                    int(h.custom),
                    int(history.previous &&
                        CloseRect(history.lastTarget, h.target, 0)),
                    history.entries, history.hides,
                    int(shown == h.gen && CloseRect(displayed, h.target, 0)),
                    h.target.left, h.target.top, h.target.right,
                    h.target.bottom);
                history.settle(h.seq, h.custom, h.target);
                if (!h.custom)
                    ObserveGrid(h, d.hwnd, overlay);
                sampleAt = 0;
            }
        } else
            sampleAt = 0;
        const unsigned priorCount95 =
            frames.gen == motion.gen ? frames.count : 0;
        const bool sampling = SampleReleaseFrame(frames, motion);
        if (frames.gen == motion.gen && frames.count != priorCount95) {
            bar95.sample(motion.gen, DWORD(frames.last - motion.release));
            ProbeHit(bar95.hit, motion, DWORD(frames.last - motion.release));
            if (late121 != motion.gen &&
                DWORD(frames.last - motion.release) >= 300) {
                late121 = motion.gen;
                Stage(L"late", motion);
            }
        }
        const bool samplingPosition =
            SampleReleaseFrame(positionFrames, position84, true);
        if (button115.w || ConfirmUiEnabled(g_blindOffer.load()))
            button115.refresh();
        DWORD wait = MsgWaitForMultipleObjects(
            1, &g_dropStopEvent, FALSE,
            (pending || sampleAt || sampling || samplingPosition ||
             g_fadeGen.load() || hold || button115.w)
                ? 16
                : INFINITE,
            QS_ALLINPUT);
        if (wait == WAIT_TIMEOUT)
            continue;
        if (wait != WAIT_OBJECT_0 + 1)
            break;
        while (!g_dropStopping.load() &&
               PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_previewTid = 0;
                ReleaseButtonFont();
                DestroyWindow(tint);
                return 0;
            }
            if (!msg.hwnd && msg.message == kSelfPlaceMsg)
                SelfPlace(unsigned(msg.wParam));
            else if (msg.hwnd && !button115.handle(msg))
                DispatchMessageW(&msg);
        }
    }
    g_previewTid = 0;
    ReleaseButtonFont();
    DestroyWindow(tint);
    return 0;
}
void StartDropObserver() {
    if (g_dropThread)
        return;

    g_dropStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_dropStopEvent)
        g_dropThread =
            CreateThread(nullptr, 0, DropInputThread, nullptr, 0, nullptr);
    if (g_dropThread && kShowZonePreview) {
        g_previewThread =
            CreateThread(nullptr, 0, PreviewThread, nullptr, 0, nullptr);
        if (!g_previewThread)
            Wh_Log(L"PREVIEW ready=0 error=%lu", GetLastError());
    }
    if (!g_dropThread) {
        Wh_Log(L"DROP observer startup failed error=%lu", GetLastError());
        if (g_dropStopEvent)
            CloseHandle(g_dropStopEvent);
        g_dropStopEvent = nullptr;
    }
}
std::atomic<bool> g_afterInit{false}, g_shellReady{false}, g_attempt{false};
SRWLOCK g_startLock = SRWLOCK_INIT;
void EnsureObserver() {
    if (!g_afterInit.load() || !g_shellReady.load() || g_attempt.load() ||
        !TryAcquireSRWLockExclusive(&g_startLock))
        return;
    if (!g_dropStopping.load() && !g_attempt.exchange(true))
        StartDropObserver();
    ReleaseSRWLockExclusive(&g_startLock);
}
void StopDropObserver() {
    AcquireSRWLockExclusive(&g_startLock);
    g_dropStopping = true;
    ReleaseSRWLockExclusive(&g_startLock);
    g_dropCommitBase = 0;
    g_dropInputReady = false;
    WakeAllConditionVariable(
        &g_inputAnswered);  // a drag start waiting for hooks gives up
    if (g_dropStopEvent)
        SetEvent(g_dropStopEvent);
    if (g_previewThread) {
        WaitForSingleObject(g_previewThread, INFINITE);
        CloseHandle(g_previewThread);
        g_previewThread = nullptr;
    }
    // Join before module unload. The worker does not call native shell hooks.
    if (g_dropThread) {
        WaitForSingleObject(g_dropThread, INFINITE);
        CloseHandle(g_dropThread);
    }
    if (g_dropStopEvent)
        CloseHandle(g_dropStopEvent);
    g_dropThread = nullptr;
    g_dropStopEvent = nullptr;
    DropLock lock;
    ++g_dropEpoch;
    g_drop = {};
}
// Diagnostic correlation only. Never consulted by placement or eligibility.
std::atomic<HWND> g_routeWindow{nullptr};
std::atomic<unsigned> g_routeGen{0};
std::atomic<unsigned long long> g_routeStart{0};
// A Snap Bar drop route is traced for 30 s (PositionApi_Hook and the arrange
// trace ignore it afterwards). g_routeWindow itself is only replaced by the
// next drag, so readers must check the age.
constexpr unsigned long long kRouteLifetimeMs = 30000;
// -1 is unavailable. Only the live preflight sample gates submission.
int ResnapState(HWND hwnd) {
    return hwnd && g_arrangedQuery ? int(g_arrangedQuery(hwnd) != 0) : -1;
}
// Geometry only. Neither a matching cell nor a half proves layout provenance.
void TraceResnapOrigin(HWND hwnd, unsigned gen) {
    if (!Diag())
        return;  // trace only (build 18)
    RECT frame{};
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    const auto monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    if (!monitor || !GetMonitorInfoW(monitor, &mi) ||
        FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frame,
                                     sizeof(frame)))) {
        WCSL_TRACE(L"RESNAP origin gen=%u readable=0", gen);
        return;
    }
    const RECT& w = mi.rcWork;
    RECT half = w;
    half.right = LONG(std::lround((double(w.left) + w.right) / 2));
    WCSL_TRACE(
        L"RESNAP origin gen=%u readable=1 grid=%d leftHalf=%d frame=(%ld,%ld,%ld,%ld) work=(%ld,%ld,%ld,%ld)",
        gen, SnapshotZone(w, frame) + 1, CloseRect(frame, half, 2) ? 1 : 0,
        frame.left, frame.top, frame.right, frame.bottom, w.left, w.top,
        w.right, w.bottom);
}
void DropStart(HWND hwnd, unsigned detail) {
    g_barMeasurements = {};
    DWORD pid = 0;
    DWORD tid = hwnd ? GetWindowThreadProcessId(hwnd, &pid) : 0;
    bool swapped = GetSystemMetrics(SM_SWAPBUTTON) != 0;
    bool down =
        (GetAsyncKeyState(swapped ? VK_RBUTTON : VK_LBUTTON) & 0x8000) != 0;
    bool escape = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
    // Build 17: the low-level hooks go in now, for this drag, and only for a drag the mod can
    // arm (detail 2, the same test `valid` makes below) on a build where the core is on.
    // Anything else - a resize, or every drag on an unsupported build - installs nothing.
    if (!g_inputCapable.load())
        EnsureObserver();
    const bool readyAtStart140 =
        detail == 2 && !CoreDenied() && RequestInputHooks();
    WCSL_TRACE(
        L"OBSERVER140 pid=%lu init=%d shell=%d attempted=%d tid=%lu mouseError=%lu keyboardError=%lu stopping=%d readyAtStart=%d",
        GetCurrentProcessId(), int(g_afterInit.load()),
        int(g_shellReady.load()), int(g_attempt.load()),
        g_dropObserverTid.load(), g_mouseError.load(), g_keyboardError.load(),
        int(g_dropStopping.load()), int(readyAtStart140));
    // v0.2.221: `down` alone used to decide this, so an elevated window - whose button state
    // Explorer may not read - was refused outright. The window manager's move-loop flag stands
    // in when, and only when, it contradicts the key state.
    DWORD guiFlags = 0;
    const bool moveLoop = MoveLoopActive(tid, &guiFlags);
    // THE DISCRIMINATOR: if the window manager says a move loop is running for this thread, the
    // button must be down. The key state disagreeing means the key state is what is wrong, and
    // every key read for this drag is unreliable. Nothing else counts as blind - in particular a
    // button that is genuinely up, with no move loop, still means "not dragging".
    const bool blind = !down && moveLoop;
    const bool dragging = down || blind;
    bool valid = readyAtStart140 && !g_dropStopping.load() && detail == 2 &&
                 dragging && !escape && tid && pid && IsWindow(hwnd);
    // A layout saved since the last picker or Bar load applies before this
    // drag's Snap Bar loads (outside DropLock; the drop is not active yet).
    MaybeApply(true);
    unsigned gen;
    Down126 down126{};
    {
        DropLock lock;
        ++g_dropEpoch;
        g_drop = {};
        gen = ++g_dropGeneration;
        g_out = {};
        g_before = -1;
        down126 = g_down;
        g_down = {};
        g_moveTrace = {};
        g_stateSample = {};
        if (valid && g_dropInputReady.load()) {
            g_drop.generation = gen;
            g_drop.hwnd = hwnd;
            g_drop.pid = pid;
            g_drop.tid = tid;
            g_drop.swapped = swapped;
            g_drop.start = GetTickCount64();
            g_drop.active = true;
            g_drop.keyBlind = blind;
            g_drop.startRectOk =
                GetWindowRect(hwnd, &g_drop.startRect) != FALSE;
            g_moveTrace = {hwnd, gen,  DWORD(g_drop.start), 0, pid, tid, false,
                           0,    false};
        } else
            valid = false;
    }
    if (valid) {
        ApplyInstant(
            hwnd);  // instant-snap mode: suppress this window's placement animation
        const DWORD saved126 = GetLastError();
        DWORD owner126 = 0;
        if (down126.fg)
            GetWindowThreadProcessId(down126.fg, &owner126);
        const DWORD tick126 = GetTickCount();
        const int before126 = down126.classify(
            hwnd, pid, owner126, GetCurrentProcessId(), swapped, tick126);
        {
            DropLock guard;
            if (g_dropGeneration == gen)
                g_before = before126;
        }
        const HWND current126 = GetForegroundWindow();
        WCSL_TRACE(
            L"START126 gen=%u before=%d ageMs=%ld targetNow=%d", gen, before126,
            before126 < 0 ? -1L : static_cast<long>(tick126 - down126.tick),
            current126 ? int(hwnd == current126) : -1);
        SetLastError(saved126);
        const bool reduced = Motion(gen);
        if (reduced) {
            DropLock lock;
            if (g_drop.generation == gen && g_drop.active)
                g_drop.reducedMotion104 = true;
        }
        // v0.2.206.1: a cover belongs to the drag that armed it and must never outlive it.
        ClearCover();
        g_coverDone.store(0);
        g_maxPreviewGen.store(0);
        const int initial = ResnapState(hwnd);
        Wh_Log(L"RESNAP start gen=%u arranged=%d", gen, initial);
        if (initial == 1)
            TraceResnapOrigin(hwnd, gen);
    }
    const DWORD observer = g_dropObserverTid.load();
    // Build 18: the location watch is trace only; with logging off nothing is posted for it.
    if (Diag() && observer &&
        !PostThreadMessageW(observer, kLocationRefresh, 0, 0))
        WCSL_TRACE(L"LOC request failed gen=%u", gen);
    g_routeWindow.store(nullptr);
    g_routeGen.store(gen);
    g_routeStart.store(GetTickCount64());
    if (detail == 2 && tid && pid)
        g_routeWindow.store(hwnd);
    Wh_Log(L"DROP start gen=%u hwnd=%p armed=%d detail=%u down=%d observer=%d",
           gen, hwnd, valid, detail, down, g_dropInputReady.load());
    Wh_Log(
        L"BLIND221 gen=%u tid=%lu down=%d moveLoop=%d guiFlags=0x%lX blind=%d",
        gen, tid, int(down), int(moveLoop),
        static_cast<unsigned long>(guiFlags), int(blind));
}
unsigned DropBeginQuery(void* provider, unsigned seq) {
    DropLock lock;
    ++g_dropEpoch;
    if (!DropFresh(g_drop, GetTickCount64())) {
        g_drop = {};
        return 0;
    }
    if (g_drop.provider && (g_drop.provider != provider ||
                            g_drop.providerTid != GetCurrentThreadId()))
        DropInvalidate(g_drop);
    if (!seq)
        DropInvalidate(g_drop);
    g_drop.provider = provider;
    g_drop.providerTid = GetCurrentThreadId();
    g_drop.query = seq;
    g_previewUpdating = g_drop.pending ? seq : 0;
    // Invalidate the previous hit before native code runs. Release during a
    // query is deliberately inconclusive rather than using a stale selection.
    g_drop.pending = false;
    return g_drop.generation;
}
void DropSelect(unsigned gen,
                unsigned seq,
                void* provider,
                const RECT& target,
                const RECT& boundary,
                const RECT& work = RECT{},
                unsigned long long monitor = 0,
                unsigned slot = 0) {
    bool armed = false;
    {
        DropLock lock;
        auto& d = g_drop;
        if (gen && d.generation == gen && d.query == seq &&
            d.provider == provider && DropFresh(d, GetTickCount64()) &&
            !d.cancelled && !d.released && !d.phase3 && !d.nativeArrangement &&
            g_dropInputReady.load()) {
            d.slot167 = slot;
            d.selectedWork = work;
            d.selectedMonitor = monitor;
            d.selectedAt = GetTickCount64();
            d.target = target;
            d.boundary = boundary;
            d.sawCustom = true;
            d.pending = true;
            armed = true;
        }
    }
    Wh_Log(
        L"DROP select gen=%u seq=%u pending=%d layout=%u target=(%ld,%ld,%ld,%ld) boundary=(%ld,%ld,%ld,%ld)",
        gen, seq, armed, slot + 1, target.left, target.top, target.right,
        target.bottom, boundary.left, boundary.top, boundary.right,
        boundary.bottom);
}
void DropReset(void* provider) {
    DropLock lock;
    ++g_dropEpoch;
    if (g_drop.active && g_drop.provider == provider) {
        g_drop.pending = false;
        g_drop.query = 0;
    }
}
// Signed event-minus-reference interval on the wrapping input clock.
// A negative value means that the physical event predates the observation.
// v0.2.221.1: a blind drag's release, worked out from what is still visible.
//
// The mouse-up is as unreadable as the button: the v0.2.221 capture shows `upSeen=0` for the
// whole elevated drag, so `released` stayed false, phase 3 invalidated the drop and the window
// was left wherever the pointer let go. The shell still tells us the drag ENDED - that is what
// phase 3 is - so the missing fact is only whether it ended by release or by Escape.
//
// Escape does not merely end the move: Windows puts the window back where the move started.
// So with the move loop finished, a window that is NOT back at its starting rectangle was
// released. No key is read and nothing is synthesised; the window manager and the window's own
// geometry carry the whole answer.
//
// The deliberate false negative: dragging a window in a circle and releasing it exactly where
// it began reads as a cancel. The placement that would follow is a no-op in that case, so the
// cost is nothing, and erring toward "cancelled" keeps a drag that really was abandoned from
// moving a window the user did not ask to move.
bool BlindRelease(const DropProbe& d, POINT* where) {
    if (!d.keyBlind || d.released || !d.startRectOk || !d.hwnd)
        return false;
    if (MoveLoopActive(d.tid))
        return false;  // still dragging: decide nothing yet
    RECT now{};
    if (!GetWindowRect(d.hwnd, &now))
        return false;  // cannot see it: decide nothing
    if (CloseRect(now, d.startRect, 0))
        return false;  // back where it began: Escape, not a drop
    return !where || GetCursorPos(where);
}
int Delta(DWORD event, DWORD ref) {
    const DWORD forward = event - ref, backward = ref - event;
    if (forward <= 60000)
        return int(forward);
    if (backward <= 60000)
        return -int(backward);
    return -99999;
}
unsigned DropPhase3(HWND hwnd) {
    // The drag has ended; the hooks stay for the confirm button and a deferred commit.
    g_inputNeedTick.store(GetTickCount64());
    HoverObservation hover132{};
    MoveTrace motion132{};
    // These snapshots are additional vetoes, not evidence of a release.
    const bool swapped = GetSystemMetrics(SM_SWAPBUTTON) != 0;
    const bool down =
        (GetAsyncKeyState(swapped ? VK_RBUTTON : VK_LBUTTON) & 0x8000) != 0;
    const bool escape = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
    DropProbe copy{};
    {
        DropLock lock;
        ++g_dropEpoch;
        if (g_drop.active) {
            POINT at{};
            if (BlindRelease(g_drop, &at)) {
                g_drop.released = true;
                g_drop.releasedAt = GetTickCount64();
                g_drop.releasePoint = at;
                g_drop.releaseOver =
                    g_drop.pending && PtInRect(&g_drop.boundary, at) != FALSE;
                if (g_moveTrace.gen == g_drop.generation) {
                    g_moveTrace.up = true;
                    g_moveTrace.release = DWORD(g_drop.releasedAt);
                }
                Wh_Log(
                    L"BLIND221 release gen=%u at=(%ld,%ld) over=%d start=(%ld,%ld,%ld,%ld)",
                    g_drop.generation, at.x, at.y, int(g_drop.releaseOver),
                    g_drop.startRect.left, g_drop.startRect.top,
                    g_drop.startRect.right, g_drop.startRect.bottom);
            }
            // A blind drag's `down`/`escape` reads are meaningless, so they must not veto here.
            const bool keyVeto = !g_drop.keyBlind && (down || escape);
            if (g_drop.hwnd != hwnd || g_drop.phase3 ||
                swapped != g_drop.swapped || keyVeto || !g_drop.released)
                DropInvalidate(g_drop);
            g_drop.releaseBeforePhase3 = g_drop.released && !g_drop.phase3;
            g_drop.phase3 = true;
            copy = g_drop;
            hover132 = g_hoverObservation;
            motion132 = g_moveTrace;
        }
    }
    if (copy.active && copy.hwnd == hwnd && copy.released && motion132.up &&
        motion132.hwnd == hwnd && motion132.gen == copy.generation &&
        hover132.gen == copy.generation) {
        const auto& h = hover132;
        const DWORD up = motion132.release;
        const bool current = h.seq && h.seq == copy.query;
        WCSL_TRACE(
            L"EDGE132 gen=%u seq=%u query=%u current=%d custom=%d inside=%d up=%lu sinceHoverMs=%d afterDueMs=%d",
            copy.generation, h.seq, copy.query, int(current), int(h.custom),
            int(PtInRect(&h.boundary, copy.releasePoint) != FALSE), up,
            Delta(up, DWORD(h.observed132)),
            h.showAfter98 ? Delta(up, DWORD(h.showAfter98)) : -99999);
    }
    if (copy.active)
        Wh_Log(
            L"DROP phase3 gen=%u hwnd=%p released=%d releaseOver=%d cancelled=%d pending=%d releaseBeforePhase3=%d mouseDown=%d escapeDown=%d",
            copy.generation, hwnd, copy.released, copy.releaseOver,
            copy.cancelled, copy.pending, copy.releaseBeforePhase3, down,
            escape);
    return copy.active ? copy.generation : 0;
}
void DropPhase3Complete(unsigned generation, bool success) {
    if (!generation)
        return;
    {
        DropLock lock;
        if (g_drop.active && g_drop.generation == generation && g_drop.phase3) {
            if (!success)
                DropInvalidate(g_drop);
            else
                g_drop.phase3Complete = true;
        }
    }
    // Left set, the transitions attribute stays on the last window dragged until the NEXT drag
    // or until the mod unloads, so a window dragged once and then left alone would lose its
    // minimize and maximize animations indefinitely. Clearing it when the drag finishes bounds
    // the suppression to the drag it was meant for.
    //
    // Still honest about what cannot be fixed: the attribute cannot be read back, so it is
    // restored to FALSE rather than to whatever the application had set. An application that had
    // deliberately disabled its own transitions gets them re-enabled. There is no API that would
    // let the mod know the difference.
    ClearInstant();
}
// Observed phase 2 / flags 0 during pull-out. Invalidate in-flight
// hits and require a subsequent query. No event can authorize a drop.
bool DropRecordArrangement(DropProbe& d, bool pullOut) {
    d.pending = false;
    d.query = 0;
    if (pullOut && d.active && !d.sawUnsnap && !d.sawCustom &&
        !d.nativeArrangement && !d.released && !d.phase3 && !d.cancelled) {
        d.sawUnsnap = true;
        return true;
    }
    d.nativeArrangement = true;
    return false;
}
void DropNativeArrangement(unsigned id, bool pullOut) {
    unsigned gen = 0;
    bool initial = false;
    {
        DropLock lock;
        ++g_dropEpoch;
        if (g_drop.active && static_cast<unsigned>(reinterpret_cast<ULONG_PTR>(
                                 g_drop.hwnd)) == id) {
            gen = g_drop.generation;
            initial = DropRecordArrangement(g_drop, pullOut);
        }
    }
    if (gen)
        Wh_Log(L"DROP arrangement gen=%u initialUnsnap=%d nativeVeto=%d", gen,
               initial, !initial);
}
unsigned DropEndGeneration() {
    DropLock lock;
    return g_drop.active ? g_drop.generation : 0;
}
// v0.2.22: exact proof-of-concept geometry, native WinRT ABI calls only.
// DllGetActivationFactory returns an owning reference. QI selects the exact
// verified interfaces; local factory slot 7 is GetForWorkArea; manager slot 6
// is SnapWindow. The native manager copies the array and dispatches to the
// immersive shell thread. No raw controller pointer is cached or reused.
using DropGetFactory_t = HRESULT(WINAPI*)(void*, void**);
using DropGetWorkArea_t = HRESULT(WINAPI*)(void*, const TraceRect*, void**);
using DropSnapWindow_t = HRESULT(
    WINAPI*)(void*, unsigned long long, const TraceRect*, unsigned, TraceRect*);
bool DropEpochCurrent(const DropProbe& d, unsigned long long epoch) {
    DropLock lock;
    return g_dropEpoch == epoch && g_dropGeneration == d.generation &&
           !g_drop.active;
}
// Observation only. Store no shell references and consume once.
struct ReleaseSample {
    unsigned gen;
    HWND hwnd;
    DWORD pid, tid;
    ULONGLONG tick;
    GuidedExperimentState layout;
};
ReleaseSample g_releaseSample{};
// v0.2.211: this used to report the generation back to the retired cleanup path. Nothing
// consumes that now; it still pairs the release with the guided request for PAIR/pair127.
void ObserveNextGuided(HWND hwnd,
                       const void* target,
                       unsigned count,
                       const void* data,
                       unsigned& pair127) {
    ReleaseSample a{};
    {
        DropLock lock;
        if (!hwnd || hwnd != g_releaseSample.hwnd)
            return;
        a = g_releaseSample;
        g_releaseSample = {};
        if (a.gen != g_dropGeneration || g_drop.active)
            return;
    }
    DWORD pid = 0;
    auto age = GetTickCount64() - a.tick;
    if (age > 30000 || !a.tid ||
        GetWindowThreadProcessId(hwnd, &pid) != a.tid || pid != a.pid)
        return;
    auto c = CompareRelease(a.layout, target, count, data);
    WCSL_TRACE(
        L"PAIR gen=%u zone=%d age=%llu count=%u readable=%d targetExact=%d setExact=%d orderExact=%d",
        a.gen, a.layout.selected + 1, age, count, c.readable, c.target, c.set,
        c.order);
    if (age <= 750 && c.readable && c.target && c.set && c.order)
        pair127 = a.gen;
}

// The cell is determined at mouse-up, before the Snap Bar disappears.
bool ReleasePointerValid(const DropProbe& d, POINT current) {
    if (!d.released || !d.releaseOver || !PtInRect(&d.boundary, d.releasePoint))
        return false;
    const auto mon = MonitorFromPoint(d.releasePoint, MONITOR_DEFAULTTONULL);
    return mon && reinterpret_cast<ULONG_PTR>(mon) == d.selectedMonitor &&
           MonitorFromPoint(current, MONITOR_DEFAULTTONULL) == mon;
}
// Apply the same capability checks to all candidates at each preflight.
bool ReleaseWindowAllowed(HWND hwnd, const wchar_t* cls, unsigned gen) {
    const auto style = static_cast<unsigned>(GetWindowLongW(hwnd, GWL_STYLE));
    SetLastError(0);
    const auto ex = static_cast<unsigned>(GetWindowLongW(hwnd, GWL_EXSTYLE));
    const bool readOk = ex || !GetLastError();
    const bool owned = GetWindow(hwnd, GW_OWNER) != nullptr;
    constexpr unsigned required = WS_THICKFRAME | WS_MAXIMIZEBOX;
    const bool allowed =
        readOk && !owned && lstrcmpiW(cls, L"#32770") != 0 &&
        (style & required) == required && !(style & WS_CHILD) &&
        !(ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_DLGMODALFRAME));
    Wh_Log(
        L"RELEASE class gen=%u name=%ls style=0x%X ex=0x%X read=%d owned=%d allowed=%d",
        gen, cls, style, ex, readOk, owned, allowed);
    return allowed;
}
bool DropCommitStillValid(const DropProbe& d,
                          unsigned long long epoch,
                          ULONG_PTR base,
                          ULONGLONG command) {
    auto reject = [&](const wchar_t* reason) {
        Wh_Log(L"DROP validation veto gen=%u reason=%ls", d.generation, reason);
        return false;
    };
    if (!base || g_dropCommitBase.load() != base || !g_dropInputReady.load() ||
        g_dropStopping.load() || g_experimentShellBase.load() != base ||
        !g_occupancyReady.load() || !g_arrangementSubstitutionReady.load() ||
        d.providerTid != GetCurrentThreadId() || !d.phase3Complete)
        return reject(L"not-ready-or-thread");
    const auto now = GetTickCount64();
    if (!DropFresh(d, now) || !d.released ||
        !(d.click115 ? (ConfirmUiEnabled(d.keyBlind) &&
                        ClickFresh(d.releasedAt, command, now))
                     : CommandFresh(d.releasedAt, command, now)))
        return reject(L"expired");
    wchar_t cls[64]{};
    const int classLen = GetClassNameW(d.hwnd, cls, 64);
    if (GetForegroundWindow() != d.hwnd || !classLen ||
        !ReleaseWindowAllowed(d.hwnd, cls, d.generation))
        return reject(L"need-eligible-foreground-window");
    const int liveState = ResnapState(d.hwnd);
    Wh_Log(L"RESNAP preflight gen=%u arranged=%d", d.generation, liveState);
    if (liveState != 0)
        return reject(liveState < 0 ? L"state-unavailable" : L"still-arranged");
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(d.hwnd, &pid);
    if (!tid || tid != d.tid || pid != d.pid || !IsWindow(d.hwnd) ||
        !IsWindowVisible(d.hwnd) || IsIconic(d.hwnd) || IsZoomed(d.hwnd) ||
        GetAncestor(d.hwnd, GA_ROOT) != d.hwnd)
        return reject(L"window-identity-or-state");
    // Readable whether or not the key state is: it comes from the system metrics.
    if ((GetSystemMetrics(SM_SWAPBUTTON) != 0) != d.swapped)
        return reject(L"button-swap-changed");
    // v0.2.221: these vetoes are only meaningful if the key state can be read at all. When it
    // cannot - see MoveLoopActive - every one of them reads "released", so the whole group
    // would pass without having checked anything, which is the opposite of what a veto is for.
    //
    // v0.2.221.1: so they are SKIPPED rather than silently passed, and the skip is logged. Two
    // of the things they guard against are covered by evidence that is still readable: the
    // button being held is covered by the move loop having ended, and Escape by the window not
    // being back at its starting rectangle - BlindRelease requires both before a drop counts as
    // a release at all. What is genuinely lost is Ctrl, Shift, Alt, Tab and Win held at the
    // moment of release. The alternative is that the mod does nothing at all for an elevated
    // window, which is the bug this is fixing.
    if (d.keyBlind) {
        Wh_Log(
            L"BLIND221 preflight gen=%u modifier vetoes SKIPPED (key state unreadable); "
            L"release established by move-loop end and start-rect change",
            d.generation);
    } else if ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
               (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
               (GetAsyncKeyState(d.swapped ? VK_RBUTTON : VK_LBUTTON) &
                0x8000) ||
               (GetAsyncKeyState(VK_ESCAPE) & 0x8000) ||
               (GetAsyncKeyState(VK_MENU) & 0x8000) ||
               (GetAsyncKeyState(VK_TAB) & 0x8000) ||
               (GetAsyncKeyState(VK_LWIN) & 0x8000) ||
               (GetAsyncKeyState(VK_RWIN) & 0x8000))
        return reject(L"key-state");
    POINT pt{};
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetCursorPos(&pt) || !ReleasePointerValid(d, pt))
        return reject(L"release-or-monitor");
    if (!PtInRect(&d.boundary, pt))
        Wh_Log(L"POINTER preflight gen=%u outside=1", d.generation);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONULL);
    if (!mon ||
        MonitorFromPoint(d.releasePoint, MONITOR_DEFAULTTONULL) != mon ||
        MonitorFromWindow(d.hwnd, MONITOR_DEFAULTTONULL) != mon ||
        !GetMonitorInfoW(mon, &mi) ||
        reinterpret_cast<ULONG_PTR>(mon) != d.selectedMonitor ||
        !CloseRect(mi.rcWork, d.selectedWork, 0))
        return reject(L"monitor-or-work-area");
    return DropEpochCurrent(d, epoch) || reject(L"epoch-changed");
}
void DropCommit(const DropProbe& d,
                unsigned long long epoch,
                ULONGLONG command) {
    const auto base = g_dropCommitBase.load();
    if (!kReleaseMiddleZones || !command || !kReleaseGrid ||
        !DropCommitStillValid(d, epoch, base, command)) {
        Wh_Log(L"RELEASE skip gen=%u preflight", d.generation);
        return;
    }
    const auto id = static_cast<unsigned long long>(
        static_cast<unsigned>(reinterpret_cast<ULONG_PTR>(d.hwnd)));
    if (ShellIdToHwnd(id) != d.hwnd) {
        Wh_Log(L"RELEASE skip gen=%u reason=shell-id", d.generation);
        return;
    }
    const RECT& w = d.selectedWork;
    alignas(16) TraceRect work{float(w.left), float(w.top),
                               float(double(w.right) - w.left),
                               float(double(w.bottom) - w.top)};
    GuidedExperimentState request{};
    // v0.2.200: every rejection on this path logs its reason. Three versions were
    // spent guessing which silent return fired; never again.
    if (!AuditDropLayout(w, d.target, request, d.slot167, !d.upgrade197)) {
        Wh_Log(L"RELEASE skip gen=%u reason=audit upgrade=%d", d.generation,
               int(d.upgrade197));
        return;
    }
    if (!(d.upgrade197 ? ZoneReleaseMatches(request, d.target, w)
                       : MiddleReleaseMatches(request, d.target, w))) {
        Wh_Log(L"RELEASE skip gen=%u reason=zone-match upgrade=%d selected=%d",
               d.generation, int(d.upgrade197), request.selected);
        return;
    }
    alignas(16) TraceRect layout[kCapacity]{};
    for (unsigned i = 0; i < request.zoneCount158(); ++i) {
        const RECT& z = request.zones[i];
        layout[i] = {float(z.left), float(z.top), float(z.right - z.left),
                     float(z.bottom - z.top)};
    }
    alignas(16) TraceRect target = layout[request.selected];
    try {
        // Request the factory directly from the already-loaded native module.
        // No new registration, forced DLL load or private implementation cast.
        auto module = reinterpret_cast<HMODULE>(base);
        auto exportAddress = GetProcAddress(module, "DllGetActivationFactory");
        if (!exportAddress) {
            Wh_Log(L"DROP commit skip gen=%u reason=export", d.generation);
            return;
        }
        auto getFactory = reinterpret_cast<DropGetFactory_t>(exportAddress);
        winrt::hstring className{kDropFactoryName};
        winrt::com_ptr<::IUnknown> factory, statics, manager, extension;
        HRESULT hr = getFactory(winrt::get_abi(className), factory.put_void());
        Wh_Log(L"DROP factory gen=%u hr=0x%08X object=%p", d.generation,
               unsigned(hr), factory.get());
        if (FAILED(hr) || !factory)
            return;
        hr = factory->QueryInterface(kDropFactoryIid, statics.put_void());
        if (FAILED(hr) || !statics) {
            Wh_Log(L"DROP statics gen=%u hr=0x%08X", d.generation,
                   unsigned(hr));
            return;
        }
        void** table = nullptr;
        void* method = nullptr;
        // Slot 7 must be exactly the GetForWorkArea(Rect, void**) wrapper that the symbol names,
        // which is what makes calling it through DropGetWorkArea_t a verified signature.
        if (!TraceRead(statics.get(), &table, sizeof(table)) || !table ||
            !TraceRead(table + 7, &method, sizeof(method)) ||
            reinterpret_cast<ULONG_PTR>(method) !=
                g_dropWorkAreaMethod.load()) {
            Wh_Log(L"DROP commit skip gen=%u reason=factory-vtable",
                   d.generation);
            return;
        }
        auto getWorkArea = reinterpret_cast<DropGetWorkArea_t>(method);
        hr = getWorkArea(statics.get(), &work, manager.put_void());
        Wh_Log(L"DROP manager gen=%u hr=0x%08X object=%p", d.generation,
               unsigned(hr), manager.get());
        if (FAILED(hr) || !manager)
            return;
        hr = manager->QueryInterface(kDropManagerIid, extension.put_void());
        if (FAILED(hr) || !extension) {
            Wh_Log(L"DROP extension gen=%u hr=0x%08X", d.generation,
                   unsigned(hr));
            return;
        }
        table = nullptr;
        method = nullptr;
        // A marshalled interface can legitimately use a proxy vtable. QI for
        // the exact interface is the ABI contract; don't downcast its object.
        if (!TraceRead(extension.get(), &table, sizeof(table)) || !table ||
            !TraceRead(table + 6, &method, sizeof(method)) || !method) {
            Wh_Log(L"DROP commit skip gen=%u reason=manager-vtable",
                   d.generation);
            return;
        }
        const bool local =
            reinterpret_cast<ULONG_PTR>(method) == g_dropSnapMethod.load();
        if (!DropCommitStillValid(d, epoch, base, command)) {
            Wh_Log(L"DROP commit skip gen=%u reason=late-veto", d.generation);
            return;
        }
        // All session data already consumed. Do not retry even on failure.
        Wh_Log(
            L"DROP commit dispatch-ready gen=%u hwnd=%p id=%llu tid=%lu local=%d count=%u",
            d.generation, d.hwnd, id, GetCurrentThreadId(), local,
            unsigned(request.zoneCount158()));
        auto snap = reinterpret_cast<DropSnapWindow_t>(method);
        if (!DropCommitStillValid(d, epoch, base, command)) {
            Wh_Log(L"DROP commit skip gen=%u reason=final-veto", d.generation);
            return;
        }
        {
            DropLock guard;
            if (g_dropEpoch != epoch || g_dropGeneration != d.generation ||
                g_drop.active)
                return;
            g_out = {d.generation,         d.hwnd,   d.pid,    d.tid,
                     request.selected + 1, g_before, d.target, GetTickCount64(),
                     d.click115,           false,    E_PENDING};
            g_pending = {};
        }
        {
            Source trace138(id, d.click115 ? L"confirm" : L"drop");
            hr = snap(extension.get(), id, &target, request.zoneCount158(),
                      layout);
        }
        Wh_Log(L"DROP commit returned gen=%u hr=0x%08X (submission only)",
               d.generation, unsigned(hr));
    } catch (...) {
        Wh_Log(L"DROP commit exception gen=%u (no retry)", d.generation);
    }
}
// v0.2.193 Phase 2 probe. After a self-place the window already sits in its zone,
// but Windows never saw a snap, so no Snap Assist appears. Ask the native guided
// path for it: the same DesktopSnapLayoutManager entry the Win+Z picker uses, which
// is what raises Assist. We expect the PLACEMENT part to be refused for these zones
// (that is the Priority 1 boundary) and only want the Assist side effect, so a
// failing HRESULT here is still an informative result. Runs on the provider thread.
// Short drag intervals only. Signed difference across a DWORD tick wrap.
// Diagnostic only. Negative event dwell may indicate delayed input delivery.
long long DragTickDelta(DWORD later, DWORD earlier) {
    const DWORD diff = later - earlier;
    return diff <= 0x7fffffffU ? static_cast<long long>(diff)
                               : static_cast<long long>(diff) - 0x100000000LL;
}
void DropEnd(void* provider, unsigned generation) {
    DropProbe d{};
    unsigned long long epoch = 0;
    {
        DropLock lock;
        if (!generation || !g_drop.active || g_drop.generation != generation)
            return;
        d = g_drop;
        epoch = g_dropEpoch;
        g_drop = {};
    }
    if (!d.active)
        return;
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(d.hwnd, &pid);
    POINT pt{};
    const bool readablePointer = GetCursorPos(&pt);
    const bool cursor = readablePointer && PtInRect(&d.boundary, pt);
    const bool pointerOK = readablePointer && ReleasePointerValid(d, pt);
    Wh_Log(L"POINTER build=%ls gen=%u valid=%d insideNow=%d", WH_MOD_VERSION,
           generation, pointerOK, cursor);
    const auto now = GetTickCount64();
    bool identity = tid && tid == d.tid && pid == d.pid && IsWindow(d.hwnd);
    bool timing = d.released && now >= d.releasedAt &&
                  now - d.releasedAt <= kDropEndGrace;
    bool eligible = DropFresh(d, now) && g_dropInputReady.load() &&
                    d.provider == provider && d.pending && d.phase3 &&
                    d.phase3Complete && d.providerTid == GetCurrentThreadId() &&
                    d.releaseBeforePhase3 && d.released && d.releaseOver &&
                    !d.cancelled && !d.nativeArrangement && identity &&
                    timing && pointerOK;
    Wh_Log(L"RESNAP end gen=%u pullOut=%d native=%d arranged=%d", generation,
           d.sawUnsnap, d.nativeArrangement,
           identity ? ResnapState(d.hwnd) : -1);
    Wh_Log(
        L"DROP verdict gen=%u hwnd=%p eligible=%d pending=%d phase3=%d released=%d releaseBeforePhase3=%d releaseOver=%d cancelled=%d native=%d identity=%d timing=%d cursor=%d provider=%d release=(%ld,%ld) final=(%ld,%ld) commitReady=%d phase3Complete=%d providerThread=%d",
        d.generation, d.hwnd, eligible, d.pending, d.phase3, d.released,
        d.releaseBeforePhase3, d.releaseOver, d.cancelled, d.nativeArrangement,
        identity, timing, cursor, d.provider == provider, d.releasePoint.x,
        d.releasePoint.y, pt.x, pt.y, g_dropCommitBase.load() != 0,
        d.phase3Complete, d.providerTid == GetCurrentThreadId());
    MoveTrace move{};
    {
        DropLock guard;
        if (g_moveTrace.gen == generation) {
            g_moveTrace.ended = true;
            g_moveTrace.endedAt = GetTickCount();
        }
        move = g_moveTrace;
    }
    if (move.gen == generation)
        Stage(L"provider", move);
    if (move.gen == generation)
        WCSL_TRACE(L"MOVE providerEnd gen=%u upSeen=%d upMs=%lu nowMs=%lu",
                   generation, move.up, move.release, GetTickCount());
    if (move.gen == generation && move.up && d.released && d.selectedAt) {
        const auto dwell =
            DragTickDelta(DWORD(d.releasedAt), DWORD(d.selectedAt));
        WCSL_TRACE(
            L"TIMING gen=%u seq=%u eventDwellMs=%lld hookDwellMs=%lld deliveryMs=%lld below400=%d eligible=%d upTick=%lu",
            generation, d.query,
            DragTickDelta(move.release, DWORD(d.selectedAt)), dwell,
            DragTickDelta(DWORD(d.releasedAt), move.release),
            dwell >= 0 && dwell < 400, eligible, move.release);
    }
    if (identity && d.phase3Complete) {
        if (eligible) {
            TraceInputOwner(L"eligible-drop", d.hwnd);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            HMONITOR mon =
                MonitorFromPoint(d.releasePoint, MONITOR_DEFAULTTONULL);
            GuidedExperimentState layout{};
            bool same =
                mon && MonitorFromWindow(d.hwnd, MONITOR_DEFAULTTONULL) == mon;
            bool valid =
                same && GetMonitorInfoW(mon, &mi) &&
                AuditDropLayout(mi.rcWork, d.target, layout, d.slot167);
            Wh_Log(
                L"AUDIT release gen=%u sameMonitor=%d valid=%d zone=%d remaining=0x%X",
                generation, same, valid, layout.selected + 1, layout.remaining);
            if (valid) {
                DropLock lock;
                if (g_dropGeneration == generation && !g_drop.active)
                    g_releaseSample = {generation, d.hwnd,           d.pid,
                                       d.tid,      GetTickCount64(), layout};
            }
            if (valid && kReleaseMiddleZones &&
                MiddleReleaseMatches(layout, d.target, d.selectedWork) &&
                g_dropCommitBase.load() && g_dropDispatchMessage.load() &&
                DropDispatch_Original &&
                reinterpret_cast<ULONG_PTR>(mon) == d.selectedMonitor &&
                CloseRect(mi.rcWork, d.selectedWork, 0) &&
                GetForegroundWindow() == d.hwnd) {
                const bool posted =
                    PostZoneRelease(d, epoch, g_selfPlace.load());
                Wh_Log(L"RELEASE gen=%u zone=%d posted=%d dwell=%llu",
                       generation, layout.selected + 1, posted,
                       d.releasedAt >= d.selectedAt
                           ? d.releasedAt - d.selectedAt
                           : 0ULL);
            }
            // v0.2.191 edge self-place on release. 'valid'/MiddleReleaseMatches are
            // middle-only; edge zones use their own geometry recheck. Because
            // 'eligible' requires !nativeArrangement, this only fires when the
            // action=0 suppression actually kept the window floating; otherwise the
            // native edge placement stands and we add nothing.
            if (g_edgePlace.load() && eligible &&
                !(valid &&
                  MiddleReleaseMatches(layout, d.target, d.selectedWork))) {
                MONITORINFO emi{};
                emi.cbSize = sizeof(emi);
                HMONITOR emon =
                    MonitorFromPoint(d.releasePoint, MONITOR_DEFAULTTONULL);
                const bool esame =
                    emon &&
                    MonitorFromWindow(d.hwnd, MONITOR_DEFAULTTONULL) == emon;
                const int ezone =
                    (esame && GetMonitorInfoW(emon, &emi))
                        ? EdgeZoneIndex(emi.rcWork, d.target, d.slot167)
                        : -1;
                if (ezone >= 0 && g_dropCommitBase.load() &&
                    reinterpret_cast<ULONG_PTR>(emon) == d.selectedMonitor &&
                    CloseRect(emi.rcWork, d.selectedWork, 0) &&
                    GetForegroundWindow() == d.hwnd) {
                    const bool posted = PostZoneRelease(d, epoch, true);
                    Wh_Log(
                        L"EDGESUP191 release gen=%u zone=%d posted=%d target=(%ld,%ld,%ld,%ld)",
                        generation, ezone + 1, posted, d.target.left,
                        d.target.top, d.target.right, d.target.bottom);
                }
            }
            if (valid)
                for (unsigned i = 0; i < layout.zoneCount158(); ++i) {
                    const RECT& z = layout.zones[i];
                    Wh_Log(L"AUDIT zone=%u selected=%d rect=(%ld,%ld,%ld,%ld)",
                           i + 1, int(i) == layout.selected, z.left, z.top,
                           z.right, z.bottom);
                }
        }
        QueueStateSample(d.hwnd, generation);
    }
}

unsigned LifecycleSample(const wchar_t* kind, void* self, const void* caller) {
    if (!Diag())
        return 0;  // trace only (build 18)
    unsigned n = g_lifecycleSamples.fetch_add(1, std::memory_order_relaxed) + 1;
    if (n > 1024)
        return 0;
    POINT pt{};
    BOOL point = GetCursorPos(&pt);
    WCSL_TRACE(
        L"LIFE %ls sample=%u tick=%llu tid=%lu self=%p mouseDown=%d escapeDown=%d cursorOK=%d cursor=(%ld,%ld)",
        kind, n, static_cast<unsigned long long>(GetTickCount64()),
        GetCurrentThreadId(), self,
        !!(GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON
                                                            : VK_LBUTTON) &
           0x8000),
        !!(GetAsyncKeyState(VK_ESCAPE) & 0x8000), point, pt.x, pt.y);
    // v0.2.221: both signals, side by side, so one capture settles whether the move-loop flag
    // is readable where the key state is not. Diagnostic only - nothing branches on this.
    if (g_diagLogging.load()) {
        DWORD tid221 = 0;
        bool blind221 = false;
        DWORD flags221 = 0;
        {
            DropLock lock;
            tid221 = g_drop.active ? g_drop.tid : 0;
            blind221 = g_drop.keyBlind;
        }
        const bool loop221 = MoveLoopActive(tid221, &flags221);
        WCSL_TRACE(
            L"BLIND221 sample tid=%lu moveLoop=%d guiFlags=0x%lX blindAtStart=%d",
            tid221, int(loop221), static_cast<unsigned long>(flags221),
            int(blind221));
    }
    if (caller)
        LogShellCodeAddress(L"life-caller", n, caller);
    return n;
}
void __cdecl DragEnd_Hook(void* self) {
    unsigned n =
        LifecycleSample(L"ProviderEnd", self, __builtin_return_address(0));
    const unsigned dropEndGen = DropEndGeneration();
    DragEnd_Original(self);
    DropEnd(self, dropEndGen);
    if (n)
        WCSL_TRACE(L"LIFE ProviderEnd exit sample=%u", n);
}
void __cdecl DragReset_Hook(void* self, const void* payload) {
    unsigned n =
        LifecycleSample(L"ProviderReset", self, __builtin_return_address(0));
    short xy[2]{};
    if (n && payload &&
        TraceRead(static_cast<const unsigned char*>(payload) + 8, xy,
                  sizeof(xy)))
        WCSL_TRACE(L"LIFE ProviderReset payload sample=%u xy=(%d,%d)", n,
                   int(xy[0]), int(xy[1]));
    // v0.2.206.3: the drag reached the maximize region, so Windows is showing the
    // full-screen preview. Arm the one wait that covers it; see AcrylicDeadline.
    {
        unsigned gen = 0;
        {
            DropLock lock;
            if (g_drop.active)
                gen = g_drop.generation;
        }
        if (gen && g_maxPreviewGen.exchange(gen) != gen) {
            Wh_Log(L"MAXPREV2063 gen=%u armed=1", gen);
        }
    }
    DropReset(self);
    DragReset_Original(self, payload);
    if (n)
        WCSL_TRACE(L"LIFE ProviderReset exit sample=%u", n);
}
HRESULT __cdecl ShellReset_Hook(void* self) {
    unsigned n =
        LifecycleSample(L"ShellReset", self, __builtin_return_address(0));
    HRESULT hr = ShellReset_Original(self);
    if (n)
        WCSL_TRACE(L"LIFE ShellReset exit sample=%u hr=0x%08X", n,
                   unsigned(hr));
    return hr;
}
HRESULT __cdecl DragSizeEvent_Hook(void* self, void* sender, const void* args) {
    unsigned n =
        LifecycleSample(L"DragSize", self, __builtin_return_address(0));
    unsigned phase3Gen = 0;
    if (args) {
        auto b = static_cast<const unsigned char*>(args);
        HWND hwnd = nullptr;
        unsigned phase = 0, detail = 0;
        if (TraceRead(b, &hwnd, sizeof(hwnd)) &&
            TraceRead(b + 8, &phase, sizeof(phase))) {
            if (phase == 2 && TraceRead(b + 0x10, &detail, sizeof(detail)))
                DropStart(hwnd, detail);
            if (phase == 3) {
                phase3Gen = DropPhase3(hwnd);
                if (phase3Gen && hwnd) {
                    const DWORD saved122 = GetLastError();
                    WCSL_TRACE(L"HAND122 phase3Enter gen=%u arranged=%d",
                               phase3Gen, ResnapState(hwnd));
                    SetLastError(saved122);
                }
            }
        }
    }
    if (n && args) {
        auto b = static_cast<const unsigned char*>(args);
        HWND hwnd = nullptr;
        unsigned phase = 0, detail = 0;
        bool h = TraceRead(b, &hwnd, sizeof(hwnd));
        bool p = TraceRead(b + 8, &phase, sizeof(phase));
        bool d = TraceRead(b + 0x10, &detail, sizeof(detail));
        RECT r{};
        BOOL valid = h && hwnd && IsWindow(hwnd);
        BOOL rect = valid && GetWindowRect(hwnd, &r);
        WCSL_TRACE(
            L"LIFE DragSize data sample=%u hwndCandidate=%p valid=%d phase=%u phaseOK=%d detail=%u detailOK=%d rectOK=%d rect=(%ld,%ld,%ld,%ld)",
            n, hwnd, valid, phase, p, detail, d, rect, r.left, r.top, r.right,
            r.bottom);
    }
    HRESULT hr = DragSizeEvent_Original(self, sender, args);
    DropPhase3Complete(phase3Gen, SUCCEEDED(hr));
    if (n)
        WCSL_TRACE(L"LIFE DragSize exit sample=%u hr=0x%08X", n, unsigned(hr));
    return hr;
}
void TraceGuidedFrame(unsigned id) {
    if (!Diag())
        return;  // trace only (build 18)
    if (!id || !FreshSession() || !g_arrangedQuery)
        return;
    const DWORD saved = GetLastError();
    HWND w = ShellIdToHwnd(id);
    RECT v{};
    const auto hr =
        DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &v, sizeof(v));
    int idx = hr == 0 ? FindZone(g_guidedExperiment, v,
                                 (1u << g_guidedExperiment.zoneCount158()) - 1)
                      : -1;
    WCSL_TRACE(
        L"EVENTFRAME hwnd=%p zone=%d arranged=%d hr=%08lX visible=(%ld,%ld,%ld,%ld)",
        w, idx + 1, hr == 0 ? int(g_arrangedQuery(w) != 0) : -1,
        static_cast<unsigned long>(hr), v.left, v.top, v.right, v.bottom);
    SetLastError(saved);
}
HRESULT __cdecl ArrangementEvent_Hook(void* self,
                                      void* sender,
                                      const void* args) {
    unsigned n =
        LifecycleSample(L"ArrangementEvent", self, __builtin_return_address(0));
    unsigned dropId = 0, phase = 0, flags = 0;
    const auto bytes = static_cast<const unsigned char*>(args);
    bool i = args && TraceRead(bytes, &dropId, sizeof(dropId));
    bool p = args && TraceRead(bytes + 8, &phase, sizeof(phase));
    bool f = args && TraceRead(bytes + 0x10, &flags, sizeof(flags));
    if (i) {
        const int primary =
            GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
        // v0.2.221: a blind drag reports the button up for its whole life, so the key test
        // alone would never see a pull-out. The move loop answers the same question without
        // going through the input queue, and only for a drag already known to be blind.
        const bool phaseOut = p && f && phase == 2 && flags == 0;
        const bool heldDown = (GetAsyncKeyState(primary) & 0x8000) != 0 &&
                              !(GetAsyncKeyState(VK_ESCAPE) & 0x8000);
        bool blindHeld = false;
        if (phaseOut && !heldDown) {
            DWORD tid221 = 0;
            {
                DropLock lock;
                if (g_drop.active && g_drop.keyBlind)
                    tid221 = g_drop.tid;
            }
            blindHeld = tid221 && MoveLoopActive(tid221);
        }
        const bool pullOut = phaseOut && (heldDown || blindHeld);
        DropNativeArrangement(dropId, pullOut);
    }
    if (n && args)
        WCSL_TRACE(
            L"LIFE ArrangementEvent data sample=%u id32=0x%X idOK=%d phaseRaw=%u phaseOK=%d flagsRaw=0x%X flagsOK=%d",
            n, dropId, i, phase, p, flags, f);
    if (i && p && f && phase == 1 && flags == 1)
        TraceGuidedFrame(dropId);
    if (i && p && phase == 1) {
        MoveTrace m121{};
        {
            DropLock guard;
            m121 = g_moveTrace;
        }
        if (m121.hwnd && static_cast<unsigned>(
                             reinterpret_cast<ULONG_PTR>(m121.hwnd)) == dropId)
            Stage(L"arrangement", m121);
    }
    HWND observed = g_routeWindow.load();
    if (observed &&
        static_cast<unsigned>(reinterpret_cast<ULONG_PTR>(observed)) ==
            dropId &&
        GetTickCount64() - g_routeStart.load() <= kRouteLifetimeMs) {
        DWORD saved = GetLastError();
        RECT frame{};
        BOOL ok = GetWindowRect(observed, &frame);
        HWND fg = GetForegroundWindow();
        WCSL_TRACE(
            L"ROUTE arrangement gen=%u sample=%u hwnd=%p foreground=%p rectOK=%d rect=(%ld,%ld,%ld,%ld)",
            g_routeGen.load(), n, observed, fg, ok, frame.left, frame.top,
            frame.right, frame.bottom);
        SetLastError(saved);
    }
    HRESULT hr = ArrangementEvent_Original(self, sender, args);
    if (n)
        WCSL_TRACE(L"LIFE ArrangementEvent exit sample=%u hr=0x%08X", n,
                   unsigned(hr));
    return hr;
}
void* __cdecl ShellTryHit_Hook(void* storage, const void* point) {
    const unsigned seq = g_arrangementSequence;
    if (seq)
        WCSL_TRACE(L"ARR Hit enter seq=%u tid=%lu", seq, GetCurrentThreadId());
    void* result = ShellTryHit_Original(storage, point);
    if (seq) {
        void* object = nullptr;
        bool readable =
            result == storage && TraceRead(storage, &object, sizeof(object));
        WCSL_TRACE(L"ARR Hit exit seq=%u readable=%d object=%p", seq, readable,
                   object);
    }
    return result;
}
// Compare a native no-target response with our action-only substitution.
// Sequence adjacency is provider evidence, not proof of compositor state.
bool DirectNativeExit(unsigned gen,
                      unsigned seq,
                      const HoverObservation& prior) {
    return gen && prior.gen == gen && prior.seq && seq > prior.seq &&
           seq - prior.seq == 1 && !prior.custom;
}
void TraceNativeExit(unsigned gen,
                     unsigned seq,
                     bool substituted,
                     POINT pt,
                     bool widthOK,
                     unsigned width) {
    if (!gen || !seq)
        return;
    HoverObservation prior{};
    {
        DropLock lock;
        if (g_drop.generation != gen || g_drop.query != seq)
            return;
        prior = g_hoverObservation;
    }
    if (!DirectNativeExit(gen, seq, prior))
        return;
    if (!substituted)
        TraceGlass(gen, seq, 0, 0);
    WCSL_TRACE(
        L"EXIT0 gen=%u fromSeq=%u seq=%u substituted=%d point=(%ld,%ld) widthReadable=%d widthRaw=%u from=(%ld,%ld,%ld,%ld)",
        gen, prior.seq, seq, int(substituted), pt.x, pt.y, int(widthOK), width,
        prior.target.left, prior.target.top, prior.target.right,
        prior.target.bottom);
}
// Report geometry equivalence only. A matching native card may have
// identical geometry. Never arm a session or change a placement here.
int ObserveCard(const Card166& card,
                const RECT& work,
                const RECT& target,
                int& zone) {
    zone = 0;
    RECT actual{};
    if (!g_enabled || card.hits != 1 || !card.selected || card.bad ||
        !ToIntegerRect(card.target, actual) || !CloseRect(actual, target, 1))
        return -1;
    int match = 0;
    for (unsigned slot = 0; slot <= 1 + g_extra.count; ++slot) {
        GuidedExperimentState check{};
        if (!MatchCustomRequest(&card.target, card.count, card.others, check,
                                slot, true) ||
            !CloseRect(check.work, work, 1))
            continue;
        if (match) {
            zone = 0;
            return -2;
        }
        match = int(slot) + 1;
        zone = check.selected + 1;
    }
    return match;
}
void __cdecl ShellArrangementRects_Hook(void* self, void* info) {
    const unsigned seq = Next(g_arrangementSamples);
    const unsigned limit131 = g_traceLimit.load();
    const bool verbose131 = seq <= limit131;
    if (seq == limit131 + 1)
        WCSL_TRACE(L"LIMIT131 rects seq=%u query=%d", seq,
                   int(g_arrangementQuery));
    // The preview worker has to be alive for this drag to be ours to take. It is
    // what self-places the window on release, and it can leave its loop early -
    // a failed SetWindowRgn or a failed tint both end it. Without this check the
    // suppression below still cleared the native action for custom zones while
    // SelfPlace refused for want of a worker, and the window was left floating
    // until Explorer restarted. Taking dropGen to zero backs the whole custom
    // path out for this drag, so Windows arranges the window as it normally
    // would: not placing it ourselves is recoverable, suppressing without
    // placing is not.
    const bool previewAlive = g_previewTid.load() != 0;
    unsigned dropGen =
        (g_arrangementQuery && previewAlive) ? DropBeginQuery(self, seq) : 0;
    PreviewQueryEnd previewEnd{dropGen, seq};
    ScopedValue<unsigned> scope(g_arrangementSequence, verbose131 ? seq : 0u);
    ScopedValue<bool> probe(g_arrangementProbeActive,
                            seq != 0 && g_arrangementQuery);
    ScopedValue<bool> hit(g_arrangementSawBarHit, false);
    POINT p{};
    bool pointReadable = false;
    {
        pointReadable = TraceRead(info, &p, sizeof(p));
        if (verbose131)
            WCSL_TRACE(
                L"ARR Rects enter seq=%u tid=%lu self=%p pointReadable=%d x=%ld y=%ld",
                seq, GetCurrentThreadId(), self, pointReadable, p.x, p.y);
    }
    Card166 card166{};
    {
        CardScope collect(g_card,
                          g_arrangementProbeActive ? &card166 : nullptr);
        ShellArrangementRects_Original(self, info);
    }
    if (!verbose131 && !g_arrangementQuery)
        return;
    // Both branches initialize action, boundary, and +0x24; target is valid only for action 1.
    // Other fields are logged as raw values, not assumed initialized in all branches.
    auto* b = static_cast<const unsigned char*>(info);
    unsigned action = 0, field24 = 0, shrinkWidth = 0, field48 = 0;
    RECT target{}, boundary{};
    bool a = info && TraceRead(b + 0x10, &action, sizeof(action));
    bool f = info && TraceRead(b + 0x24, &field24, sizeof(field24));
    bool n = info && TraceRead(b + 0x28, &boundary, sizeof(boundary));
    bool d = info && TraceRead(b + 0x38, &shrinkWidth, sizeof(shrinkWidth));
    bool q = info && TraceRead(b + 0x48, &field48, sizeof(field48));
    bool t = a && action == 1 && TraceRead(b + 0x14, &target, sizeof(target));
    if (verbose131)
        WCSL_TRACE(
            L"ARR Rects exit seq=%u action=%u actionReadable=%d field24=%u readable24=%d shrinkWidthRaw=%u readableWidth=%d field48Raw=%u readable48=%d",
            seq, action, a, field24, f, shrinkWidth, d, field48, q);
    if (a && action == 0 && pointReadable)
        TraceNativeExit(dropGen, seq, false, p, d, shrinkWidth);
    // v0.2.206.2: the v0.2.192 marker on action==0 is gone. It rested on the belief that a
    // no-action query leaves the full-screen maximize preview on screen, and the 25 Dec
    // diagnostic disproved that - at the top of the screen the query reads
    // `nativeAction=0 targetOK=0`, because that preview is Aero Snap and never touches this
    // path. action==0 means Windows drew no preview at all, so the 150 ms wait it armed was
    // a wait for nothing, and it taxed the next zone the pointer touched. In the same trace
    // 26 of 73 entries waited, and every one of them followed a non-custom or missing hover
    // while every instant entry followed two custom ones. The marker is now set only by
    // ObserveHover's non-custom branch, which is reached with action==1 - a preview Windows
    // really did draw, for a target that is not one of our zones.
    if (a && action == 1)
        TraceTargetOrder(dropGen, seq);
    if (verbose131 && t)
        WCSL_TRACE(L"ARR Target seq=%u l=%ld t=%ld r=%ld b=%ld", seq,
                   target.left, target.top, target.right, target.bottom);
    if (verbose131 && n)
        WCSL_TRACE(L"ARR Boundary seq=%u l=%ld t=%ld r=%ld b=%ld", seq,
                   boundary.left, boundary.top, boundary.right,
                   boundary.bottom);
    if (kTraceDragLifecycle) {
        unsigned life = LifecycleSample(L"Query", self, nullptr);
        if (life)
            WCSL_TRACE(
                L"LIFE Query link sample=%u seq=%u nativeAction=%u targetOK=%d barHit=%d",
                life, seq, action, t, g_arrangementSawBarHit);
    }
    // Substitute ONLY the published target, not the hit-test object or its layout.
    // No claim that a subsequent drop will use the original rectangle.
    // v0.2.220: kArrangementVariant was an eleven-way switch shipped at 10. Variants 0-9 each
    // wrote one hard-coded rectangle from a table, all of them coordinates on one specific
    // 5120-wide display; variant 10 writes no rectangle at all and only clears the native
    // action. The table, the two expected rectangles it was compared against, and every
    // other arm are gone - this was the last of the monitor-specific scaffolding.
    // g_dropInputReady is read here and not where the substitution is armed, because the
    // observer thread starts later than that and can withdraw afterwards. Without it the drop
    // verdict refuses to self-place (DropCommit), so substituting would cancel Windows' own
    // placement and put nothing in its place - a window left floating over the zone it was
    // dropped on. Fail back to native rather than halfway.
    //
    // dropGen is required here too, for the same reason. It is zero when the
    // preview worker is gone or when no fresh drag is tracked, and in either case
    // nothing will self-place the window. Build 14 put the preview-alive check into
    // dropGen and claimed that covered every suppression; it covered only the two
    // edge-zone sites, which test dropGen themselves. The workMatch site below - the
    // main custom-zone path - did not, and still took the window from Windows with
    // nothing to put it back. Gating the whole block means every suppression
    // needs an armed drag.
    if (kExperimentArrangementSubstitution &&
        g_arrangementSubstitutionReady.load() && g_dropInputReady.load() &&
        g_arrangementQuery && dropGen && g_arrangementSawBarHit && t && n &&
        pointReadable && f && field24 == 1 && PtInRect(&boundary, p)) {
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        HMONITOR mon = MonitorFromPoint(p, MONITOR_DEFAULTTONULL);
        bool readWork = mon && GetMonitorInfoW(mon, &mi);
        const bool verified167 = g_image.load() != 0;
        int number166 = 0, slot166 = -1;
        if (readWork && verified167) {
            const DWORD error166 = GetLastError();
            slot166 = ObserveCard(card166, mi.rcWork, target, number166);
            if (card166.hits && verbose131)
                WCSL_TRACE(
                    L"CARD166 gen=%u seq=%u slot=%d zone=%d rest=%u target=%d bad=%d",
                    dropGen, seq, slot166, number166, card166.count,
                    int(card166.selected), int(card166.bad));
            // v0.2.209.5/.6 diagnostic. The pointer beside the slot: CARD166 above records
            // which card and zone Windows resolved, and this records where the pointer was, so
            // one slow drag along the Snap Bar yields every card's hit boundary. The earlier
            // card=(x,y,w,h) field is gone: ZoneRect166 collects snap-zone rectangles in work
            // area space, so their union was always the whole work area, never the thumbnail.
            if (card166.hits && verbose131)
                WCSL_TRACE(
                    L"CARDBOX2095 slot=%d zone=%d pt=(%ld,%ld) widest=%u crowded=%d",
                    slot166, number166, p.x, p.y, WidestRow(g_grid),
                    int(BarRowCrowded(g_grid)));
            SetLastError(error166);
        }
        const unsigned slot167 = slot166 > 0 ? unsigned(slot166 - 1) : 0;
        int zone =
            readWork && (verified167 ? slot166 > 0 : kPrototypeZoneCount <= 6)
                ? PreviewZone(mi.rcWork, target, slot167)
                : -1;
        if (verified167 && zone + 1 != number166)
            zone = -1;
        if (readWork && dropGen && action == 1) {
            const int style129 = Style(mi.rcWork, target);
            WCSL_TRACE(L"GEOM129 gen=%u seq=%u style=%d partialZone=%d",
                       dropGen, seq, style129, zone + 1);
            if (zone >= 0 && style129 != 0)
                zone = -1;
        }
        const bool workMatch = readWork && zone >= 0;
        HWND candidate = nullptr;
        if (readWork && d && shrinkWidth == 250 && g_controlSites.load()) {
            ULONG_PTR raw = 0;
            if (TraceRead(b + 0x40, &raw, sizeof(raw)) && raw &&
                raw <= 0xffffffffULL)
                candidate = reinterpret_cast<HWND>(raw);
        }
        // v0.2.191 edge-zone probe: a natively-arranged edge zone of our grid did
        // not match the middle pipeline (zone<0). Suppress its native arrangement
        // via action=1->0 (the same write middle zones use) and arm a self-place.
        // If the kernel still arranges despite action=0, the release-side veto
        // (nativeArrangement) backs off and the native placement stands.
        if (g_edgePlace.load() && readWork && dropGen && action == 1 &&
            zone < 0) {
            const int ezone = EdgeZoneIndex(mi.rcWork, target, slot167);
            if (ezone >= 0) {
                DropSelect(dropGen, seq, self, target, boundary, mi.rcWork,
                           reinterpret_cast<ULONG_PTR>(mon), slot167);
                ObserveHover(dropGen, seq, true, boundary, candidate, target);
                const unsigned noNativeAction = 0;
                std::memcpy(static_cast<unsigned char*>(info) + 0x10,
                            &noNativeAction, sizeof(noNativeAction));
                Wh_Log(
                    L"EDGESUP191 seq=%u gen=%u zone=%d style=%d action=1->0 target=(%ld,%ld,%ld,%ld)",
                    seq, dropGen, ezone + 1, Style(mi.rcWork, target),
                    target.left, target.top, target.right, target.bottom);
                return;
            }
        }
        if (!workMatch) {
            // v0.2.206.2: last suppression stop, and the one that makes the set complete.
            // The edge path above only fires for Style!=0, because EdgeZoneIndex ends on
            // that test; interior zones were handed to the substitution path, which is still
            // keyed on the hard-coded experiment rectangle `expected` and so matches almost
            // nothing. In the 25 Dec trace 74 of 82 hovers suppressed and the 8 that did not
            // were every one of the style=0 hovers, which is why interior zones still showed
            // Windows' own preview. ZoneIndex indexes every zone of the layout whatever
            // its style, so no zone can fall out of this path again.
            if (g_edgePlace.load() && readWork && dropGen && action == 1) {
                const int azone = ZoneIndex(mi.rcWork, target, slot167);
                if (azone >= 0) {
                    DropSelect(dropGen, seq, self, target, boundary, mi.rcWork,
                               reinterpret_cast<ULONG_PTR>(mon), slot167);
                    ObserveHover(dropGen, seq, true, boundary, candidate,
                                 target);
                    const unsigned noNativeAction = 0;
                    std::memcpy(static_cast<unsigned char*>(info) + 0x10,
                                &noNativeAction, sizeof(noNativeAction));
                    Wh_Log(
                        L"ZONESUP2062 seq=%u gen=%u zone=%d style=%d action=1->0 target=(%ld,%ld,%ld,%ld)",
                        seq, dropGen, azone + 1, Style(mi.rcWork, target),
                        target.left, target.top, target.right, target.bottom);
                    return;
                }
            }
            // Reached only when the target is genuinely not one of our zones, so Windows
            // really did draw a preview for it. That is the one case worth waiting out.
            if (readWork)
                ObserveHover(dropGen, seq, false, boundary, candidate, target);
            return;
        }
        if (workMatch) {
            // Native original has just written this caller-owned output RECT. The kernel
            // accepts action 0 for bookkeeping without entering action 1's exact-edge
            // validation. The hit-test result, destination, boundary, flags, thumbnail width
            // and insertion reference are all left unchanged.
            WCSL_TRACE(L"PREVIEW match gen=%u seq=%u zone=%d", dropGen, seq,
                       zone + 1);
            TraceNativeExit(dropGen, seq, true, p, d, shrinkWidth);
            DropSelect(dropGen, seq, self, target, boundary, mi.rcWork,
                       reinterpret_cast<ULONG_PTR>(mon), slot167);
            ObserveHover(dropGen, seq, true, boundary, candidate, target);
            const unsigned noNativeAction = 0;
            std::memcpy(static_cast<unsigned char*>(info) + 0x10,
                        &noNativeAction, sizeof(noNativeAction));
            Wh_Log(
                L"SUB no-native-action seq=%u action=1->0 target=(%ld,%ld,%ld,%ld) TRACK DROP",
                seq, target.left, target.top, target.right, target.bottom);
            return;
        }
        if (verbose131)
            Wh_Log(L"SUB skipped seq=%u workMatch=0", seq);
    }
}
LRESULT __cdecl ShellArrangementMessage_Hook(void* self,
                                             UINT message,
                                             WPARAM wp,
                                             LPARAM lp) {
    if (message != 0x341 && message != 0x342)
        return ShellArrangementMessage_Original(self, message, wp, lp);
    const unsigned messageSeq131 = Next(g_arrangementMessageSamples);
    const unsigned limit131 = g_traceLimit.load();
    const bool verbose131 = messageSeq131 <= limit131;
    if (messageSeq131 == limit131 + 1)
        WCSL_TRACE(L"LIMIT131 messages sample=%u", messageSeq131);
    unsigned phase = 0;
    bool readable =
        lp && TraceRead(reinterpret_cast<const unsigned char*>(lp) + 8, &phase,
                        sizeof(phase));
    if (verbose131)
        WCSL_TRACE(
            L"ARR Message enter sample=%u tid=%lu self=%p msg=0x%X phase=%u readable=%d",
            messageSeq131, GetCurrentThreadId(), self, message, phase,
            readable);
    // Matching binary dispatches 0x342 phase 3 to OnArrangementReset(lp+0x10).
    // Reset reads signed 16-bit coordinates at payload+8/+10. No drop inference.
    if (verbose131 && message == 0x342 && readable && phase == 3) {
        short coords[2]{};
        bool xy = TraceRead(reinterpret_cast<const unsigned char*>(lp) + 0x18,
                            coords, sizeof(coords));
        WCSL_TRACE(L"ARR Reset sample=%u readable=%d x=%d y=%d", messageSeq131,
                   xy, static_cast<int>(coords[0]),
                   static_cast<int>(coords[1]));
    }
    ScopedValue<bool> query(g_arrangementQuery,
                            message == 0x341 && readable && phase == 0);
    LRESULT result = ShellArrangementMessage_Original(self, message, wp, lp);
    if (verbose131)
        WCSL_TRACE(L"ARR Message exit sample=%u result=%lld", messageSeq131,
                   static_cast<long long>(result));
    return result;
}

HRESULT __cdecl ShellGuidedStart_Hook(void* self,
                                      unsigned int count,
                                      void* data) {
    g_barMeasurements = {};
    void* caller = __builtin_return_address(0);
    WCSL_TRACE(L"SHELL GuidedStart enter tid=%lu self=%p utc100ns=%llu",
               GetCurrentThreadId(), self, Utc());
    LogShellFloatArray(L"guided-start", data, count);
    if (kTraceShellCallers)
        LogShellCodeAddress(L"guided-start-caller", 0, caller);
    g_guidedExperiment = {};
    const bool arm = g_experimentShellBase && g_guidedRequest &&
                     ShellCaller(caller, g_ret.guidedStart) &&
                     MatchGuidedStart(*g_guidedRequest, count, data);
    HRESULT hr = ShellGuidedStart_Original(self, count, data);
    if (arm && SUCCEEDED(hr)) {
        g_guidedExperiment = *g_guidedRequest;
        g_guidedExperiment.controller = self;
        g_guidedExperiment.armedAt = GetTickCount64();
        Wh_Log(L"FIX session armed selected=%d remaining=0x%X controller=%p",
               g_guidedExperiment.selected + 1, g_guidedExperiment.remaining,
               self);
    }
    WCSL_TRACE(L"SHELL GuidedStart exit tid=%lu hr=0x%08lX utc100ns=%llu",
               GetCurrentThreadId(), static_cast<unsigned long>(hr), Utc());
    return hr;
}
// Which route reached the local desktop implementation. Observation only: the implementation's
// members are not read, because confirming their offsets took fixed addresses in twinui.
void Manager(void* self, unsigned long long id, const void* caller) {
    if (!Diag())
        return;  // trace only (build 18)
    const auto* src = Source::current;
    if (!src || src->id != id || !self)
        return;
    const DWORD saved = GetLastError();
    WCSL_TRACE(L"MANAGER138 route=%ls id=%llu tid=%lu self=%p caller=%p",
               src->route, id, GetCurrentThreadId(), self, caller);
    SetLastError(saved);
}
void __cdecl ShellDesktopSnap_Hook(void* self,
                                   unsigned long long id,
                                   const void* target,
                                   const void* view) {
    Manager(self, id, __builtin_return_address(0));
    WCSL_TRACE(L"SHELL DesktopSnap enter tid=%lu id=%llu", GetCurrentThreadId(),
               id);
    TraceRect r{};
    if (TraceRead(target, &r, sizeof(r)))
        LogTraceRect(L"shell-target", 0, r);
    struct View {
        const void* data;
        unsigned int count;
    } v{};
    if (TraceRead(view, &v, sizeof(v)))
        LogShellFloatArray(L"shell-layout", v.data, v.count);
    ShellDesktopSnap_Original(self, id, target, view);
    WCSL_TRACE(L"SHELL DesktopSnap exit tid=%lu", GetCurrentThreadId());
}

// v0.2.24: observation only, exact guided call path. Preserve last error
// around diagnostics and never change native return values or parameters.
using PositionWindow_t = HRESULT(__cdecl*)(void*, HWND, const RECT*, DWORD);
using PositionService_t =
    HRESULT(__cdecl*)(void*, HWND, HWND, RECT*, DWORD, DWORD, int);
using PositionApi_t = BOOL(WINAPI*)(HWND, HWND, RECT*, DWORD, DWORD, int);
PositionWindow_t PositionWindow_Original = nullptr;
PositionService_t PositionService_Original = nullptr;
PositionApi_t PositionApi_Original = nullptr;
thread_local HWND g_positionTraceHwnd = nullptr;

void PositionState(const wchar_t* stage, HWND hwnd) {
    if (!Diag())
        return;  // trace only (build 18)
    const DWORD saved = GetLastError();
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    GUITHREADINFO info{};
    info.cbSize = sizeof(info);
    BOOL guiOK = tid && GetGUIThreadInfo(tid, &info);
    RECT r{};
    BOOL rectOK = GetWindowRect(hwnd, &r);
    const BOOL hung = IsHungAppWindow(hwnd);
    const HWND foreground = GetForegroundWindow();
    DWORD foregroundPid = 0;
    const DWORD foregroundTid =
        foreground ? GetWindowThreadProcessId(foreground, &foregroundPid) : 0;
    GUITHREADINFO fg{};
    fg.cbSize = sizeof(fg);
    const BOOL fgOK = GetGUIThreadInfo(0, &fg);
    LASTINPUTINFO input{};
    input.cbSize = sizeof(input);
    const BOOL inputOK = GetLastInputInfo(&input);
    const DWORD inputAge = inputOK ? GetTickCount() - input.dwTime : 0;
    WCSL_TRACE(
        L"POS context %ls tick=%llu hwnd=%p foreground=%p fgPid=%lu fgTid=%lu fgOK=%d fgFlags=0x%lX fgActive=%p fgFocus=%p fgMoveSize=%p fgCapture=%p targetActive=%p targetFocus=%p inputOK=%d inputAgeMs=%lu",
        stage, GetTickCount64(), hwnd, foreground, foregroundPid, foregroundTid,
        fgOK, fg.flags, fg.hwndActive, fg.hwndFocus, fg.hwndMoveSize,
        fg.hwndCapture, info.hwndActive, info.hwndFocus, inputOK, inputAge);
    WCSL_TRACE(
        L"POS state %ls hwnd=%p pid=%lu tid=%lu hung=%d guiOK=%d guiFlags=0x%lX moveSize=%p capture=%p rectOK=%d rect=(%ld,%ld,%ld,%ld)",
        stage, hwnd, pid, tid, hung, guiOK, info.flags, info.hwndMoveSize,
        info.hwndCapture, rectOK, r.left, r.top, r.right, r.bottom);
    SetLastError(saved);
}
BOOL WINAPI PositionApi_Hook(HWND hwnd,
                             HWND after,
                             RECT* target,
                             DWORD state,
                             DWORD options,
                             int kind) {
    if (g_route)
        g_route->api(hwnd, after, state, options, kind);
    if (!g_positionTraceHwnd || hwnd != g_positionTraceHwnd) {
        if (!hwnd || hwnd != g_routeWindow.load())
            return PositionApi_Original(hwnd, after, target, state, options,
                                        kind);
        const DWORD previous = GetLastError();
        const auto age = GetTickCount64() - g_routeStart.load();
        const unsigned gen = g_routeGen.load();
        if (age > kRouteLifetimeMs || hwnd != g_routeWindow.load()) {
            SetLastError(previous);
            return PositionApi_Original(hwnd, after, target, state, options,
                                        kind);
        }
        const void* origin = __builtin_return_address(0);
        const DWORD thread = GetCurrentThreadId();
        WCSL_TRACE(
            L"ROUTE API enter gen=%u age=%llu tid=%lu hwnd=%p after=%p state=%lu options=0x%lX kind=%d",
            gen, age, thread, hwnd, after, state, options, kind);
        LogShellRect(L"route-target", 0, target);
        LogShellCodeAddress(L"route-caller", 0, origin);
        SetLastError(previous);
        const BOOL result =
            PositionApi_Original(hwnd, after, target, state, options, kind);
        const DWORD last = GetLastError();
        WCSL_TRACE(L"ROUTE API exit gen=%u tid=%lu hwnd=%p ok=%d lastError=%lu",
                   gen, thread, hwnd, result, last);
        SetLastError(last);
        return result;
    }
    const DWORD saved = GetLastError();
    WCSL_TRACE(
        L"POS API enter tick=%llu tid=%lu hwnd=%p after=%p state=%lu options=0x%lX kind=%d",
        GetTickCount64(), GetCurrentThreadId(), hwnd, after, state, options,
        kind);
    LogShellRect(L"position-api-target", 0, target);
    LARGE_INTEGER start105{}, end105{};
    const BOOL timed105 = QueryPerformanceCounter(&start105);
    SetLastError(saved);
    const BOOL ok =
        PositionApi_Original(hwnd, after, target, state, options, kind);
    const DWORD error = GetLastError();
    const BOOL finished105 = QueryPerformanceCounter(&end105);
    const DWORD sampleTick84 = GetTickCount();
    WCSL_TRACE(
        L"POS API exit tick=%llu tid=%lu hwnd=%p ok=%d lastError=%lu apiTick=%lu (error meaningful on failure)",
        GetTickCount64(), GetCurrentThreadId(), hwnd, ok, error, sampleTick84);
    WCSL_TRACE(
        L"POS105 pid=%lu tid=%lu hwnd=%p timed=%d begin=%lld end=%lld ok=%d error=%lu",
        GetCurrentProcessId(), GetCurrentThreadId(), hwnd,
        int(timed105 && finished105), start105.QuadPart, end105.QuadPart,
        int(ok), ok ? 0UL : error);
    if (ok)
        ObservePosition(hwnd, sampleTick84);
    SetLastError(error);
    return ok;
}
HRESULT __cdecl PositionService_Hook(void* self,
                                     HWND hwnd,
                                     HWND after,
                                     RECT* target,
                                     DWORD state,
                                     DWORD options,
                                     int kind) {
    const void* caller = __builtin_return_address(0);
    if (!g_positionTraceHwnd || hwnd != g_positionTraceHwnd ||
        !ShellCaller(caller, g_ret.serviceFromWindow))
        return PositionService_Original(self, hwnd, after, target, state,
                                        options, kind);
    const DWORD saved = GetLastError();
    WCSL_TRACE(
        L"POS service enter hwnd=%p after=%p state=%lu options=0x%lX kind=%d",
        hwnd, after, state, options, kind);
    LogShellRect(L"position-service-target", 0, target);
    SetLastError(saved);
    const HRESULT hr = PositionService_Original(self, hwnd, after, target,
                                                state, options, kind);
    const DWORD error = GetLastError();
    WCSL_TRACE(L"POS service exit hwnd=%p hr=0x%08lX lastError=%lu", hwnd,
               static_cast<unsigned long>(hr), error);
    SetLastError(error);
    return hr;
}
// Read-only after positioning. A new process creation time distinguishes a
// shell restart from a Windhawk reload even when a PID is reused.
void Shell(HWND target, HRESULT result) {
    if (!Diag())
        return;  // trace only (build 18)
    const DWORD saved = GetLastError();
    const HWND shell = GetShellWindow();
    DWORD owner = 0, targetPid = 0, timeout = 0;
    const DWORD shellTid = shell ? GetWindowThreadProcessId(shell, &owner) : 0;
    const DWORD targetTid =
        target ? GetWindowThreadProcessId(target, &targetPid) : 0;
    const int role = shellTid && owner && shell == GetShellWindow()
                         ? int(owner == GetCurrentProcessId())
                         : -1;
    FILETIME creation{}, exitTime{}, kernel{}, user{};
    const auto now = Utc();
    const bool known = GetProcessTimes(GetCurrentProcess(), &creation,
                                       &exitTime, &kernel, &user) != 0;
    const ULONGLONG start = known
                                ? ((ULONGLONG(creation.dwHighDateTime) << 32) |
                                   creation.dwLowDateTime)
                                : 0;
    const bool timed = start && now >= start;
    const auto uptime = GetTickCount64();
    const auto age = timed ? (now - start) / 10000ULL : 0ULL;
    const BOOL read =
        SystemParametersInfoW(SPI_GETFOREGROUNDLOCKTIMEOUT, 0, &timeout, 0);
    WCSL_TRACE(
        L"SHELL139 pid=%lu created=%llu ageKnown=%d ageMs=%llu uptimeMs=%llu shellOwner=%lu role=%d target=%p targetPid=%lu targetTid=%lu timeoutKnown=%d lockMs=%lu hr=0x%08lX",
        GetCurrentProcessId(), start, int(timed), age, uptime, owner, role,
        target, targetPid, targetTid, int(read != 0), timeout,
        static_cast<unsigned long>(result));
    SetLastError(saved);
}
// Observation only. Separate Explorer processes may share the same executable name.
// Observe the verified native keyboard caller separately from guided cleanup.
// The site was found by sigHotkeyCall, whose 22 fixed bytes are the keyboard path's own call
// sequence, so an exact match on the return address already says which call this is.
bool HotkeyCaller(const void* caller) {
    return ShellCaller(caller, g_ret.hotkeyWindow);
}
HRESULT TraceHotkey(void* self, HWND hwnd, const RECT* target, DWORD flags) {
    Route path{hwnd};
    path.window(hwnd, flags);
    ScopedValue<Route*> scope143(g_route, &path);
    const HRESULT hr = PositionWindow_Original(self, hwnd, target, flags);
    const DWORD error = GetLastError();
    path.report(L"hotkey143", 0, -1, hr);
    SetLastError(error);
    return hr;
}
void TraceProcess(HWND target) {
    if (!Diag())
        return;  // trace only (build 18)
    const DWORD saved = GetLastError();
    const DWORD pid = GetCurrentProcessId(), tid = GetCurrentThreadId();
    const HWND fg = GetForegroundWindow();
    DWORD tp = 0, fp = 0;
    const DWORD tt = target ? GetWindowThreadProcessId(target, &tp) : 0;
    const DWORD ft = fg ? GetWindowThreadProcessId(fg, &fp) : 0;
    wchar_t cls[96]{};
    if (target && !GetClassNameW(target, cls, 96))
        cls[0] = 0;
    const bool known = tt && tp && ft && fp && fg == GetForegroundWindow() &&
                       (fg != target || (tp == fp && tt == ft));
    WCSL_TRACE(
        L"PROC118 hwnd=%p class=%ls caller=%lu/%lu target=%lu/%lu fg=%lu/%lu targetFront=%d sameProcess=%d sameThread=%d fgCaller=%d",
        target, cls, pid, tid, tp, tt, fp, ft, known ? int(fg == target) : -1,
        known ? int(tp == pid) : -1, known ? int(tt == tid) : -1,
        known ? int(fp == pid) : -1);
    SetLastError(saved);
}
HRESULT __cdecl PositionWindow_Hook(void* self,
                                    HWND hwnd,
                                    const RECT* target,
                                    DWORD flags) {
    if (g_route)
        g_route->window(hwnd, flags);
    const void* caller = __builtin_return_address(0);
    if (!g_route && HotkeyCaller(caller))
        return TraceHotkey(self, hwnd, target, flags);
    if (!ShellCaller(caller, g_ret.guidedWindow))
        return PositionWindow_Original(self, hwnd, target, flags);
    const DWORD saved = GetLastError();
    ScopedValue<HWND> scope(g_positionTraceHwnd, hwnd);
    WCSL_TRACE(L"POS window enter hwnd=%p flags=0x%lX tid=%lu", hwnd, flags,
               GetCurrentThreadId());
    LogShellRect(L"position-window-target", 0, target);
    TraceInputOwner(L"position", hwnd);
    TraceProcess(hwnd);
    ReportUp(hwnd);
    MoveTrace m121{};
    {
        DropLock guard;
        m121 = g_moveTrace;
    }
    if (m121.hwnd == hwnd)
        Stage(L"position", m121);
    PositionState(L"before", hwnd);
    SetLastError(saved);
    const HRESULT hr = PositionWindow_Original(self, hwnd, target, flags);
    const DWORD error = GetLastError();
    Shell(hwnd, hr);
    WCSL_TRACE(L"POS window exit hwnd=%p hr=0x%08lX", hwnd,
               static_cast<unsigned long>(hr));
    PositionState(L"after", hwnd);
    SetLastError(error);
    return hr;
}

// The failed automatic request is consumed. Offer one separate user command.
// No posting to the provider until the existing physical click checks pass.
bool Arm125(DeferredDrop& pending,
            DeferredDrop& confirm,
            unsigned gen,
            unsigned current,
            ULONGLONG epoch,
            ULONGLONG now,
            HWND fg,
            bool ready) {
    if (!gen || pending.probe.generation != gen)
        return false;
    auto q = pending;
    pending = {};
    if (!ready || current != gen || q.epoch != epoch ||
        confirm.probe.generation || !q.probe.hwnd || q.probe.hwnd != fg ||
        q.probe.click115 || q.posted || !q.probe.releasedAt ||
        now < q.probe.releasedAt || now - q.probe.releasedAt > 750)
        return false;
    q.probe.click115 = true;
    q.due = now;
    confirm = q;
    return true;
}
HRESULT __cdecl ShellGuidedSnap_Hook(void* self,
                                     unsigned long long id,
                                     const void* target,
                                     unsigned int count,
                                     void* data) {
    TraceInputOwner(L"guided-entry", ShellIdToHwnd(id));
    WCSL_TRACE(L"SHELL GuidedSnap enter tid=%lu id=%llu utc100ns=%llu",
               GetCurrentThreadId(), id, Utc());
    TraceRect r{};
    if (TraceRead(target, &r, sizeof(r)))
        LogTraceRect(L"guided-target", 0, r);
    LogShellFloatArray(L"guided-remaining", data, count);
    unsigned pair127 = 0;
    ObserveNextGuided(ShellIdToHwnd(id), target, count, data, pair127);
    g_guidedExperiment = {};
    GuidedExperimentState request{};
    const bool matched =
        g_experimentShellBase && MatchPicker(target, count, data, request);
    if (matched)
        WCSL_TRACE(L"ROUTE170 layout=%u zone=%d remaining=0x%X",
                   request.slot159 + 1u, request.selected + 1,
                   request.remaining);
    Wh_Log(L"FIX request matched=%d id=%llu remainingCount=%u", matched, id,
           count);
    ScopedValue<const GuidedExperimentState*> scope(
        g_guidedRequest, matched ? &request : nullptr);
    ForgetOccupancy(ShellIdToHwnd(id));
    if (matched)
        RememberOccupancy(id, request, request.selected);
    g_failure = {};
    const auto start116 = GetTickCount64();
    Route path134{ShellIdToHwnd(id)};
    HRESULT hr;
    {
        ScopedValue<Route*> scope134(g_route, &path134);
        hr = ShellGuidedSnap_Original(self, id, target, count, data);
    }
    path134.report(L"guided", matched ? request.selected + 1 : 0, -1, hr);
    if (pair127) {
        const DWORD saved145 = GetLastError();
        DWORD timeout145 = 0;
        const bool known145 =
            SystemParametersInfoW(SPI_GETFOREGROUNDLOCKTIMEOUT, 0, &timeout145,
                                  0) != 0;
        SetLastError(saved145);
        DropLock guard;
        if (g_out.gen == pair127 && g_out.hwnd == ShellIdToHwnd(id)) {
            g_out.hr = hr;
            g_out.returned = true;
        }
    }
    if (FAILED(hr) && matched && g_guidedExperiment.controller &&
        g_guidedExperiment.selected == request.selected &&
        g_guidedExperiment.armedAt >= start116) {
        g_failure = {reinterpret_cast<ULONG_PTR>(g_guidedExperiment.controller),
                     GetTickCount64(), request.selected + 1};
        WCSL_TRACE(L"FOLLOW116 failed tid=%lu zone=%d controller=%p hr=0x%08lX",
                   GetCurrentThreadId(), request.selected + 1,
                   g_guidedExperiment.controller,
                   static_cast<unsigned long>(hr));
    }
    if (FAILED(hr)) {
        g_guidedExperiment = {};
        ForgetOccupancy(ShellIdToHwnd(id));
    }
    if (SUCCEEDED(hr)) {
        if (matched && request.selected >= 0 &&
            static_cast<SIZE_T>(request.selected) < request.zoneCount158())
            QueueStateSample(ShellIdToHwnd(id), 0, request.selected + 1,
                             request.zones[request.selected], false);
        else
            QueueStateSample(ShellIdToHwnd(id), 0);
    }
    Wh_Log(L"SHELL GuidedSnap exit tid=%lu hr=0x%08lX utc100ns=%llu",
           GetCurrentThreadId(), static_cast<unsigned long>(hr), Utc());
    return hr;
}
int __cdecl ShellRegion_Hook(const void* target,
                             const void* work,
                             int tolerance) {
    void* caller = __builtin_return_address(0);
    int result = ShellRegion_Original(target, work, tolerance);
    if (g_allowRegionZeroInTrigger && g_triggerTarget && g_triggerWork &&
        ShellCaller(caller, g_ret.regionFromMonitor)) {
        RECT actual{}, actualWork{};
        g_triggerRectVerified =
            TraceRead(target, &actual, sizeof(actual)) &&
            TraceRead(work, &actualWork, sizeof(actualWork)) &&
            CloseRect(actual, *g_triggerTarget) &&
            CloseRect(actualWork, *g_triggerWork, 1);
    }
    if (g_captureViewRegion && g_occupancyProbe && g_occupancyProbe->hwnd &&
        ShellCaller(caller, g_ret.regionFromMonitor)) {
        g_occupancyProbe->observed =
            TraceRead(target, &g_occupancyProbe->rect, sizeof(RECT)) &&
            TraceRead(work, &g_occupancyProbe->work, sizeof(RECT));
    }
    return result;
}
int __cdecl ShellAnchor_Hook(const void* target,
                             const void* work,
                             int tolerance) {
    LogShellRect(L"anchor-target", 0, target);
    LogShellRect(L"anchor-work", 0, work);
    int result = ShellAnchor_Original(target, work, tolerance);
    if (g_regionTrace && !g_regionTrace->count) {
        auto& t = *g_regionTrace;
        t.anchored = result != 0 &&
                     TraceRead(target, &t.anchor, sizeof(RECT)) &&
                     TraceRead(work, &t.work, sizeof(RECT));
    }
    WCSL_TRACE(L"SHELL Anchor tid=%lu tolerance=%d result=0x%X",
               GetCurrentThreadId(), tolerance,
               static_cast<unsigned int>(result));
    return result;
}
HRESULT __cdecl ShellAssist_Hook(void* self,
                                 void* view,
                                 int flags,
                                 const void* regions,
                                 unsigned int count) {
    const auto prior116 = g_failure;
    ULONGLONG age116{};
    const int same116 = g_failure.consume(reinterpret_cast<ULONG_PTR>(self),
                                          GetTickCount64(), age116);
    WCSL_TRACE(
        L"FOLLOW116 regions tid=%lu owner=%p priorZone=%d ageMs=%llu same=%d count=%u",
        GetCurrentThreadId(), self, prior116.zone, age116, same116, count);
    g_barMeasurements = {};
    WCSL_TRACE(L"SHELL Assist enter tid=%lu flags=0x%X count=%u utc100ns=%llu",
               GetCurrentThreadId(), static_cast<unsigned int>(flags), count,
               Utc());
    RegionTrace trace{self};
    RECT rects[32]{};
    if (count && count <= ARRAYSIZE(rects) &&
        TraceRead(regions, rects, count * sizeof(RECT))) {
        trace.regions = rects;
        trace.size = count;
        for (unsigned int i = 0; i < count; ++i)
            LogShellRect(L"assist-region", i, &rects[i]);
    }
    ScopedValue<RegionTrace*> scope(g_regionTrace, &trace);
    HRESULT hr = ShellAssist_Original(self, view, flags, regions, count);
    WCSL_TRACE(L"REGIONS end calls=%u count=%u", trace.count, count);
    WCSL_TRACE(L"SHELL Assist exit tid=%lu hr=0x%08lX", GetCurrentThreadId(),
               static_cast<unsigned long>(hr));
    return hr;
}
// A hook planned for twinui.pcshell.dll: set only if `want`, and only once its target resolved.
struct ShellHookPlan {
    void** original;
    void* hook;
    bool want;
};
template <typename Prototype>
ShellHookPlan PlanHook(Prototype** original,
                       std::type_identity_t<Prototype*> hook,
                       bool want) {
    return {reinterpret_cast<void**>(original), reinterpret_cast<void*>(hook),
            want};
}
void HandleShellTraceIfLoaded(bool apply) {
    if (!kTraceArrangementResponse && !kTraceShellGeometry &&
        !kTraceShellClassification && !kTraceShellAssist &&
        !kTraceShellDragGetters && !kTraceShellGuidedStart &&
        !kExperimentAllowCustomRegionZero &&
        !kExperimentRecognizeCustomSnappedWindow && !kTraceCustomOccupancy)
        return;
    HMODULE module = GetModuleHandleW(L"twinui.pcshell.dll");
    if (!module)
        return;
    bool expected = false;
    if (!g_shellTraceClaimed.compare_exchange_strong(expected, true))
        return;
    const auto base = reinterpret_cast<ULONG_PTR>(module);
    const bool needOcc =
        kExperimentRecognizeCustomSnappedWindow || kTraceCustomOccupancy;
    const bool needFix = kExperimentAllowCustomRegionZero || needOcc;
    // Resolve first, hook afterwards.
    //
    // Which hooks to set depends on what the searches below find inside the functions the
    // symbols name, so every symbol is resolved here with no hook attached. The searches then run
    // on untouched code, and each hook is set afterwards only if the sites it depends on were
    // found. Nothing in this function reads twinui at a fixed address.
    //
    // Symbol table: the mangled names are longer than any column limit, and reflowing them cascades the indentation.
    // clang-format off
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK shellHooks[] = {
        {{LR"(protected: bool __cdecl CSnapAssistControllerBase::IsGuidedSnapAssistActive(void))"}, &Active123_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl CShellSnapComponent::SnapWindow(struct HWND__ *,struct tagRECT const *,unsigned long))"}, &PositionWindow_Original, nullptr, true},
        {{LR"(private: virtual long __cdecl PrivilegedWindowingOperations::ShellSetWindowPos(struct HWND__ *,struct HWND__ *,struct tagRECT *,unsigned long,unsigned long,enum __MIDL___MIDL_itf_privilegedoperations_0000_0010_0001))"}, &PositionService_Original, nullptr, true},
        {{LR"(public: void __cdecl WindowDragInputProvider::EndWindowDrag(void))"}, &DragEnd_Original, nullptr, true},
        {{LR"(private: void __cdecl WindowDragInputProvider::OnArrangementReset(struct tagSHELL_WND_MGMT_SIMPLE_PAYLOAD const &))"}, &DragReset_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl CShellSnapComponent::OnWindowArrangementReset(void))"}, &ShellReset_Original, nullptr, true},
        {{LR"(private: long __cdecl CShellSnapComponent::OnDragSizeInfoEvent(struct Windows::Internal::Shell::WindowManagementEvents::IWindowManagementEvents2 *,struct Windows::Internal::Shell::WindowManagementEvents::DragSizeInfoEventArgs const &))"}, &DragSizeEvent_Original, nullptr, true},
        {{LR"(private: long __cdecl CShellSnapComponent::OnWindowArrangementEvent(struct Windows::Internal::Shell::WindowManagementEvents::IWindowManagementEvents2 *,struct Windows::Internal::Shell::WindowManagementEvents::WindowArrangementEventArgs const &))"}, &ArrangementEvent_Original, nullptr, true},
        {{LR"(private: void __cdecl WindowDragInputProvider::OnGetArrangementRects(struct _WINDOW_ARRANGEMENT_INFO &))"}, &ShellArrangementRects_Original, nullptr, true},
        {{LR"(private: __int64 __cdecl WindowDragInputProvider::OnWindowArrangementMessage(unsigned int,unsigned __int64,__int64))"}, &ShellArrangementMessage_Original, nullptr, true},
        {{LR"(public: static struct winrt::Windows::Foundation::IInspectable __cdecl winrt::Windows::Internal::Shell::SnapComponent::implementation::DesktopSnapLayoutManager::TryGetHitTestResultForPoint(struct winrt::Windows::Foundation::Point const &))"}, &ShellTryHit_Original, nullptr, true},
        {{LR"(protected: void __cdecl CSnapAssistControllerBase::EndGuidedSnapAssist(enum CSnapAssistControllerBase::GuidedSnapAssistResult,class std::vector<unsigned __int64,class std::allocator<unsigned __int64> >))"}, &ShellEnd_Original, nullptr, true},
        {{LR"(enum SnapRegion __cdecl SnapLayoutHelpers::DetermineSnapRegionForView(struct IApplicationView *))"}, &ShellDetermineView_Original, nullptr, true},
        {{LR"(bool __cdecl SnapLayoutHelpers::IsSnappedWindow(struct IApplicationView *))"}, &ShellViewSnapped_Original, nullptr, true},
        {{LR"(struct HWND__ * __cdecl ApplicationViewHelpers::GetWindowForView(struct IApplicationView *))"}, &ShellViewWindow_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl CShellSnapComponent::SnapWindowWithZOrder(unsigned __int64,unsigned __int64,struct Windows::Foundation::Rect,enum Windows::Internal::Shell::WindowSnapping::SnapArrangementOptions))"}, &ShellZOrder_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl CSnapAssistControllerBase::SnapAssistCancelled(void))"}, &ShellCancel_Original, nullptr, true},
        {{LR"(bool __cdecl SnapLayoutHelpers::IsValidSnapRegion(enum SnapRegion))"}, &ShellValidRegion_Original, nullptr, true},
        {{LR"(protected: long __cdecl CSnapAssistControllerBase::_SnapAssistTriggered(struct Geometry::CRect const &,struct IImmersiveMonitor *,class std::vector<class Microsoft::WRL::ComPtr<struct ISnappedWindow>,class std::allocator<class Microsoft::WRL::ComPtr<struct ISnappedWindow> > > const &,struct IAppLayout *,enum SNAP_ASSIST_VIEW_FLAGS,int,bool *))"}, &ShellAssistTriggered_Original, nullptr, true},
        {{LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_IWindowDragHitTestResult<struct winrt::WindowsUdk::UI::Shell::IWindowDragHitTestResult>::WindowPosition(void)const )"}, &ShellDragPosition_Original, nullptr, true},
        {{LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_IWindowDragHitTestResult<struct winrt::WindowsUdk::UI::Shell::IWindowDragHitTestResult>::SnapAssistPositions(void)const )"}, &ShellDragPositions_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl CSnapAssistControllerBase::StartGuidedSnapAssist(unsigned int,struct Windows::Foundation::Rect *))"}, &ShellGuidedStart_Original, nullptr, true},
        {{LR"(public: void __cdecl winrt::Windows::Internal::Shell::SnapComponent::implementation::DesktopSnapLayoutManager::SnapWindow(unsigned __int64,struct winrt::Windows::Foundation::Rect const &,struct winrt::array_view<struct winrt::Windows::Foundation::Rect const >))"}, &ShellDesktopSnap_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl CShellSnapComponent::SnapWindowWithGuidedSnapAssist(unsigned __int64,struct Windows::Foundation::Rect,unsigned int,struct Windows::Foundation::Rect *))"}, &ShellGuidedSnap_Original, nullptr, true},
        {{LR"(enum SnapRegion __cdecl SnapLayoutHelpers::DetermineSnapRegionFromMonitorWorkArea(struct Geometry::CRect const &,struct Geometry::CRect const &,int))"}, &ShellRegion_Original, nullptr, true},
        {{LR"(enum SnapLayoutHelpers::SnapRegionAnchorLocations __cdecl SnapLayoutHelpers::GetSnapRegionAnchorLocations(struct Geometry::CRect const &,struct Geometry::CRect const &,int))"}, &ShellAnchor_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl CSnapAssistControllerBase::TriggerSnapAssistWithRegions(struct IApplicationView *,enum SNAP_ASSIST_VIEW_FLAGS,struct tagRECT const *,unsigned int))"}, &ShellAssist_Original, nullptr, true},
        // Never hooked: callers the hooks must recognise, and the two WinRT wrappers the drop
        // commit calls through. Each symbol is listed once. Asking Windhawk for one symbol twice
        // in the same array makes the second request fail against the symbol cache ("Optional
        // symbol doesn't exist"), which would leave a null address for the whole session.
        {{LR"(public: virtual long __cdecl CSnapAssistControllerBase::AdvanceGuidedSnapAssist(unsigned __int64))"}, &Advance217_Original, nullptr, true},
        {{LR"(enum SnapRegion __cdecl SnapLayoutHelpers::DetermineSnapRegionFromMonitorWorkArea(struct Geometry::CRect const &,struct IImmersiveMonitor *))"}, &Region217_Original, nullptr, true},
        {{LR"(protected: long __cdecl CSnapAssistControllerBase::OnWindowArrangementEvent(struct Windows::Internal::Shell::WindowManagementEvents::IWindowManagementEvents2 *,struct Windows::Internal::Shell::WindowManagementEvents::WindowArrangementEventArgs const &))"}, &Arrangement217_Original, nullptr, true},
        {{LR"(public: virtual long __cdecl HotkeyHandler::HandleHotkey(unsigned int,unsigned int,enum ARRANGEMENT_HOTKEY_DISAMBIGUATION))"}, &Hotkey217_Original, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Windows::Internal::Shell::SnapComponent::factory_implementation::DesktopSnapLayoutManager,struct winrt::Windows::Internal::Shell::PlatformExtensions::ISnapLayoutManagerExtensionStatics>::GetForWorkArea(struct winrt::Windows::Foundation::Rect,void * *))"}, &DropWorkArea_Original, nullptr, true},
        {{LR"(public: static struct winrt::Windows::Internal::Shell::PlatformExtensions::SnapLayoutManagerExtension __cdecl winrt::Windows::Internal::Shell::SnapComponent::implementation::DesktopSnapLayoutManager::GetForWorkArea(struct winrt::Windows::Foundation::Rect const &))"}, &DropWorkAreaImpl_Original, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Windows::Internal::Shell::SnapComponent::implementation::DesktopSnapLayoutManager,struct winrt::Windows::Internal::Shell::PlatformExtensions::ISnapLayoutManagerExtension>::SnapWindow(unsigned __int64,struct winrt::Windows::Foundation::Rect,unsigned int,struct winrt::Windows::Foundation::Rect *))"}, &DropSnap_Original, nullptr, true},
    };
    // clang-format on
    const bool shellResolved =
        WindhawkUtils::HookSymbols(module, shellHooks, ARRAYSIZE(shellHooks));
    if (!shellResolved)
        Wh_Log(L"SHELL optional symbol resolution failed");

    // The functions the identity sites are searched in. Nothing is hooked yet, so every
    // *_Original still holds the function's own start; each is proved to be one anyway.
    g_fn.isSnapped = reinterpret_cast<ULONG_PTR>(ShellViewSnapped_Original);
    g_fn.snapWindow = reinterpret_cast<ULONG_PTR>(PositionWindow_Original);
    g_fn.guidedSnap = reinterpret_cast<ULONG_PTR>(ShellGuidedSnap_Original);
    g_fn.trigger = reinterpret_cast<ULONG_PTR>(ShellAssist_Original);
    g_fn.assistTriggered =
        reinterpret_cast<ULONG_PTR>(ShellAssistTriggered_Original);
    g_fn.advance = reinterpret_cast<ULONG_PTR>(Advance217_Original);
    g_fn.determineRegion = reinterpret_cast<ULONG_PTR>(Region217_Original);
    g_fn.arrangementEvent =
        reinterpret_cast<ULONG_PTR>(Arrangement217_Original);
    g_fn.hotkey = reinterpret_cast<ULONG_PTR>(Hotkey217_Original);
    const ULONG_PTR callerFns[] = {
        g_fn.isSnapped,       g_fn.snapWindow,       g_fn.guidedSnap,
        g_fn.trigger,         g_fn.assistTriggered,  g_fn.advance,
        g_fn.determineRegion, g_fn.arrangementEvent, g_fn.hotkey};
    bool identityReady = true;
    for (const auto a : callerFns) {
        const bool good =
            a && ContainingFunction(reinterpret_cast<const void*>(a)) == a;
        if (!good)
            Wh_Log(L"IDENT217 not a function start: 0x%llX",
                   static_cast<unsigned long long>(a));
        identityReady = identityReady && good;
    }
    Wh_Log(L"IDENT217 ready=%d functions=%zu", int(identityReady),
           ARRAYSIZE(callerFns));

    // The sites the features depend on. Each must be found exactly once inside the function its
    // symbol names; a call in a pattern that names its callee must also land on that callee.
    enum SiteIndex : unsigned {
        kAdvanceAdjust,
        kAssistTrigger,
        kEventAdjust,
        kAssistValidation,
        kGuidedEnd,
        kBarAssist,
        kOccupancyCall,
        kGuidedId,
        kZOrderId,
        kArrAction,
        kArrTarget,
        kArrBoundary,
        kArrHit,
        kControlTest,
        kControlDelay,
        kControlStore,
        kArrDispatch,
        kLifeEnd,
        kLifeReset,
        kLifeShellReset,
        kLifeDrag,
        kLifeEvent,
        kSiteCount
    };
    struct PortableSite {
        const wchar_t* name;
        void* fn;
        const unsigned short* sig;
        SIZE_T length;
        void* callee;
        SIZE_T callAt;
    };
    const PortableSite sites[] = {
        {L"advance-adjust", reinterpret_cast<void*>(Advance217_Original),
         sigAdvanceAdjust, ARRAYSIZE(sigAdvanceAdjust), nullptr, kNoCall},
        {L"assist-trigger", reinterpret_cast<void*>(Advance217_Original),
         sigTrigger, ARRAYSIZE(sigTrigger),
         reinterpret_cast<void*>(ShellAssistTriggered_Original), 3},
        {L"event-adjust", reinterpret_cast<void*>(Arrangement217_Original),
         sigEventAdjust, ARRAYSIZE(sigEventAdjust), nullptr, kNoCall},
        {L"assist-validation",
         reinterpret_cast<void*>(ShellAssistTriggered_Original), sigValidation,
         ARRAYSIZE(sigValidation), nullptr, kNoCall},
        {L"guided-end", reinterpret_cast<void*>(ShellEnd_Original), sigEnd,
         ARRAYSIZE(sigEnd), nullptr, kNoCall},
        {L"bar-assist", reinterpret_cast<void*>(ShellAssist_Original),
         sigBarCall, ARRAYSIZE(sigBarCall),
         reinterpret_cast<void*>(ShellAssistTriggered_Original), 3},
        {L"occupancy-call", reinterpret_cast<void*>(ShellViewSnapped_Original),
         sigOccCall, ARRAYSIZE(sigOccCall), nullptr, kNoCall},
        {L"guided-id", reinterpret_cast<void*>(ShellGuidedSnap_Original),
         sigInitialId, ARRAYSIZE(sigInitialId), nullptr, kNoCall},
        {L"zorder-id", reinterpret_cast<void*>(ShellZOrder_Original),
         sigZOrderId, ARRAYSIZE(sigZOrderId), nullptr, kNoCall},
        {L"arr-action", reinterpret_cast<void*>(ShellArrangementRects_Original),
         sigArrAction, ARRAYSIZE(sigArrAction), nullptr, kNoCall},
        {L"arr-target", reinterpret_cast<void*>(ShellArrangementRects_Original),
         sigArrTarget, ARRAYSIZE(sigArrTarget), nullptr, kNoCall},
        {L"arr-boundary",
         reinterpret_cast<void*>(ShellArrangementRects_Original),
         sigArrBoundary, ARRAYSIZE(sigArrBoundary), nullptr, kNoCall},
        {L"arr-hit", reinterpret_cast<void*>(ShellArrangementRects_Original),
         sigArrHit, ARRAYSIZE(sigArrHit),
         reinterpret_cast<void*>(ShellTryHit_Original), 0},
        {L"control-test",
         reinterpret_cast<void*>(ShellArrangementRects_Original),
         sigControlTest, ARRAYSIZE(sigControlTest), nullptr, kNoCall},
        {L"control-delay",
         reinterpret_cast<void*>(ShellArrangementRects_Original),
         sigControlDelay, ARRAYSIZE(sigControlDelay), nullptr, kNoCall},
        {L"control-store",
         reinterpret_cast<void*>(ShellArrangementRects_Original),
         sigControlStore, ARRAYSIZE(sigControlStore), nullptr, kNoCall},
        {L"arr-dispatch",
         reinterpret_cast<void*>(ShellArrangementMessage_Original),
         sigArrDispatch, ARRAYSIZE(sigArrDispatch),
         reinterpret_cast<void*>(ShellArrangementRects_Original), 7},
        {L"life-end", reinterpret_cast<void*>(DragEnd_Original), sigLifeEnd,
         ARRAYSIZE(sigLifeEnd), nullptr, kNoCall},
        {L"life-reset", reinterpret_cast<void*>(DragReset_Original),
         sigLifeReset, ARRAYSIZE(sigLifeReset), nullptr, kNoCall},
        {L"life-shell-reset", reinterpret_cast<void*>(ShellReset_Original),
         sigLifeShellReset, ARRAYSIZE(sigLifeShellReset), nullptr, kNoCall},
        {L"life-drag", reinterpret_cast<void*>(DragSizeEvent_Original),
         sigLifeDrag, ARRAYSIZE(sigLifeDrag), nullptr, kNoCall},
        {L"life-event", reinterpret_cast<void*>(ArrangementEvent_Original),
         sigLifeEvent, ARRAYSIZE(sigLifeEvent), nullptr, kNoCall},
    };
    static_assert(ARRAYSIZE(sites) == kSiteCount);
    bool found[kSiteCount]{};
    unsigned unique = 0, ambiguous = 0, absent = 0, norange = 0;
    for (unsigned i = 0; i < kSiteCount; ++i) {
        const auto& site = sites[i];
        SIZE_T offset = 0, hits = 0;
        const SiteFit fit =
            SiteInFunction(site.fn, site.sig, site.length, &offset, nullptr,
                           &hits, site.callee, site.callAt);
        found[i] = fit == kSiteUnique;
        switch (fit) {
            case kSiteUnique:
                ++unique;
                break;
            case kSiteAmbiguous:
                ++ambiguous;
                break;
            case kSiteAbsent:
                ++absent;
                break;
            default:
                ++norange;
                break;
        }
        Wh_Log(L"SITE010 %s fn=%p fit=%d hits=%zu offset=0x%zX", site.name,
               site.fn, int(fit), hits, offset);
    }
    Wh_Log(L"SITE010 unique=%u ambiguous=%u absent=%u norange=%u of %u", unique,
           ambiguous, absent, norange, unsigned(kSiteCount));
    const bool adjustmentMatches = found[kAdvanceAdjust] && found[kEventAdjust];
    const bool siteMatches =
        adjustmentMatches && found[kAssistValidation] && found[kAssistTrigger];
    const bool endSite = found[kGuidedEnd];
    g_barAssistSite = siteMatches && found[kBarAssist];
    Wh_Log(L"REGIONS siteReady=%d", g_barAssistSite.load());
    const bool occSites = siteMatches && endSite && found[kOccupancyCall] &&
                          found[kGuidedId] && found[kZOrderId];
    const bool arrSites = found[kArrAction] && found[kArrTarget] &&
                          found[kArrBoundary] && found[kArrDispatch] &&
                          found[kArrHit];
    g_controlSites = arrSites && found[kControlTest] && found[kControlDelay] &&
                     found[kControlStore];
    const bool lifeSites = found[kLifeEnd] && found[kLifeReset] &&
                           found[kLifeShellReset] && found[kLifeDrag] &&
                           found[kLifeEvent];
    Wh_Log(L"FIX controller adjustment verified=%d (offset=0x28)",
           adjustmentMatches);

    // The return addresses the hooks recognise their callers by. A direct call is named by the
    // hooked function it lands on; a call through a vtable by the slot it loads.
    CallerSites callers{};
    if (identityReady) {
        auto direct = [](const wchar_t* name, ULONG_PTR fn,
                         const void* callee) {
            return FindReturnSite(name, reinterpret_cast<const void*>(fn),
                                  sigCallOnly, ARRAYSIZE(sigCallOnly), callee,
                                  0, ARRAYSIZE(sigCallOnly));
        };
        auto through = [](const wchar_t* name, ULONG_PTR fn,
                          const unsigned short* sig, SIZE_T length) {
            return FindReturnSite(name, reinterpret_cast<const void*>(fn), sig,
                                  length, nullptr, kNoCall, length);
        };
        callers.determineView =
            direct(L"determine-view", g_fn.isSnapped,
                   reinterpret_cast<const void*>(ShellDetermineView_Original));
        callers.viewWindow =
            direct(L"view-window", g_fn.isSnapped,
                   reinterpret_cast<const void*>(ShellViewWindow_Original));
        callers.validFromSnapped =
            direct(L"valid-from-snapped", g_fn.isSnapped,
                   reinterpret_cast<const void*>(ShellValidRegion_Original));
        callers.validFromAssist =
            direct(L"valid-from-assist", g_fn.assistTriggered,
                   reinterpret_cast<const void*>(ShellValidRegion_Original));
        callers.assistFromAdvance = direct(
            L"assist-from-advance", g_fn.advance,
            reinterpret_cast<const void*>(ShellAssistTriggered_Original));
        callers.assistFromTrigger = direct(
            L"assist-from-trigger", g_fn.trigger,
            reinterpret_cast<const void*>(ShellAssistTriggered_Original));
        callers.activeFromEvent =
            direct(L"active-from-event", g_fn.arrangementEvent,
                   reinterpret_cast<const void*>(Active123_Original));
        callers.regionFromMonitor =
            direct(L"region-from-monitor", g_fn.determineRegion,
                   reinterpret_cast<const void*>(ShellRegion_Original));
        callers.guidedStart =
            through(L"guided-start", g_fn.guidedSnap, sigGuidedStartCall,
                    ARRAYSIZE(sigGuidedStartCall));
        callers.guidedWindow =
            through(L"guided-window", g_fn.guidedSnap, sigGuidedWindowCall,
                    ARRAYSIZE(sigGuidedWindowCall));
        callers.serviceFromWindow =
            through(L"service-from-window", g_fn.snapWindow, sigServiceCall,
                    ARRAYSIZE(sigServiceCall));
        callers.hotkeyWindow = through(L"hotkey-window", g_fn.hotkey,
                                       sigHotkeyCall, ARRAYSIZE(sigHotkeyCall));
    }
    g_ret = callers;
    g_identityReady.store(identityReady);
    ReportCap(kCapCallerIdentity, identityReady);

    // Snap groups. The drop commit calls two WinRT ABI wrappers through their vtables, so what
    // must hold is that the wrappers exist under the names that carry their signatures, that
    // each forwards to the implementation the mod expects, that the implementation copies a
    // Rect array (16-byte elements) out of its array_view, and that both interface IDs the
    // commit asks for are defined in this module.
    const void* dropWorkArea = DropWorkArea_Original;
    const void* dropSnap = DropSnap_Original;
    const bool dropExport =
        GetProcAddress(module, "DllGetActivationFactory") != nullptr;
    const ULONG_PTR dropWorkAreaCall = FindReturnSite(
        L"drop-work-area", dropWorkArea, sigCallOnly, ARRAYSIZE(sigCallOnly),
        DropWorkAreaImpl_Original, 0, ARRAYSIZE(sigCallOnly));
    const ULONG_PTR dropSnapCall = FindReturnSite(
        L"drop-snap", dropSnap, sigCallOnly, ARRAYSIZE(sigCallOnly),
        reinterpret_cast<const void*>(ShellDesktopSnap_Original), 0,
        ARRAYSIZE(sigCallOnly));
    SIZE_T copyOffset = 0, copyHits = 0;
    const bool dropArrayCopy =
        SiteInFunction(reinterpret_cast<const void*>(ShellDesktopSnap_Original),
                       sigDropArrayCopy, ARRAYSIZE(sigDropArrayCopy),
                       &copyOffset, nullptr, &copyHits) == kSiteUnique;
    const bool dropIids =
        SectionContains(module, ".rdata", &kDropFactoryIid, sizeof(GUID)) &&
        SectionContains(module, ".rdata", &kDropManagerIid, sizeof(GUID));
    const bool dropSites = dropExport && dropWorkAreaCall && dropSnapCall &&
                           dropArrayCopy && dropIids;
    g_dropWorkAreaMethod.store(
        dropSites ? reinterpret_cast<ULONG_PTR>(dropWorkArea) : 0);
    g_dropSnapMethod.store(dropSites ? reinterpret_cast<ULONG_PTR>(dropSnap)
                                     : 0);
    Wh_Log(L"DROP015 export=%d workArea=%d snap=%d arrayCopy=%d iids=%d",
           int(dropExport), int(dropWorkAreaCall != 0), int(dropSnapCall != 0),
           int(dropArrayCopy), int(dropIids));

    // Position tracing follows SnapWindow from the two calls it recognises.
    const bool posSites = PositionWindow_Original && PositionService_Original &&
                          callers.guidedWindow && callers.serviceFromWindow;
    const bool activeSites123 =
        needFix && siteMatches && Active123_Original && callers.activeFromEvent;

    // Only now are hooks set, each on the sites it depends on.
    //
    // Build 18: six of them only observe - they call the original once, return its result
    // unchanged and write nothing any feature reads (PositionService, ShellReset, ShellTryHit,
    // the two drag getters, DesktopSnap). They are set only while the DiagnosticLogging setting
    // is on; changing it reloads the mod. Every other hook here feeds a feature, whatever its
    // flag is called: the "lifecycle" hooks report drag start and end, the "arrangement" hooks
    // carry the custom-zone substitution, and Anchor and Assist record state the Snap Assist and
    // occupancy paths read. Build 19.4: PositionWindow joins the trace hooks. What it records
    // (the route, the hotkey route, the failed window) is read only by trace code.
    const bool trace = Diag();
    const ShellHookPlan plan[] = {
        PlanHook(&Active123_Original, Active123_Hook, activeSites123),
        PlanHook(&PositionWindow_Original, PositionWindow_Hook,
                 kTracePositionFailure && posSites && trace),
        PlanHook(&PositionService_Original, PositionService_Hook,
                 kTracePositionFailure && posSites && trace),
        PlanHook(&DragEnd_Original, DragEnd_Hook,
                 kTraceDragLifecycle && lifeSites),
        PlanHook(&DragReset_Original, DragReset_Hook,
                 kTraceDragLifecycle && lifeSites),
        PlanHook(&ShellReset_Original, ShellReset_Hook,
                 kTraceDragLifecycle && lifeSites && trace),
        PlanHook(&DragSizeEvent_Original, DragSizeEvent_Hook,
                 kTraceDragLifecycle && lifeSites),
        PlanHook(&ArrangementEvent_Original, ArrangementEvent_Hook,
                 kTraceDragLifecycle && lifeSites),
        PlanHook(&ShellArrangementRects_Original, ShellArrangementRects_Hook,
                 kTraceArrangementResponse && arrSites),
        PlanHook(&ShellArrangementMessage_Original,
                 ShellArrangementMessage_Hook,
                 kTraceArrangementResponse && arrSites),
        PlanHook(&ShellTryHit_Original, ShellTryHit_Hook,
                 kTraceArrangementResponse && arrSites && trace),
        PlanHook(&ShellEnd_Original, ShellEnd_Hook,
                 needFix && siteMatches && endSite),
        PlanHook(&ShellDetermineView_Original, ShellDetermineView_Hook,
                 needOcc && occSites),
        PlanHook(&ShellViewSnapped_Original, ShellViewSnapped_Hook,
                 needOcc && occSites),
        PlanHook(&ShellViewWindow_Original, ShellViewWindow_Hook,
                 needOcc && occSites),
        PlanHook(&ShellZOrder_Original, ShellZOrder_Hook, needOcc && occSites),
        PlanHook(&ShellCancel_Original, ShellCancel_Hook,
                 needFix && siteMatches),
        PlanHook(&ShellValidRegion_Original, ShellValidRegion_Hook,
                 needFix && siteMatches),
        PlanHook(&ShellAssistTriggered_Original, ShellAssistTriggered_Hook,
                 needFix && siteMatches),
        PlanHook(&ShellDragPosition_Original, ShellDragPosition_Hook,
                 kTraceShellDragGetters && trace),
        PlanHook(&ShellDragPositions_Original, ShellDragPositions_Hook,
                 kTraceShellDragGetters && trace),
        PlanHook(&ShellGuidedStart_Original, ShellGuidedStart_Hook,
                 kTraceShellGuidedStart || needFix),
        PlanHook(&ShellDesktopSnap_Original, ShellDesktopSnap_Hook,
                 kTraceShellGeometry && trace),
        PlanHook(&ShellGuidedSnap_Original, ShellGuidedSnap_Hook,
                 kTraceShellGeometry || needFix),
        PlanHook(&ShellRegion_Original, ShellRegion_Hook,
                 kTraceShellClassification || needFix),
        PlanHook(&ShellAnchor_Original, ShellAnchor_Hook,
                 kTraceShellClassification),
        PlanHook(&ShellAssist_Original, ShellAssist_Hook, kTraceShellAssist),
    };
    unsigned requested = 0, set = 0;
    for (const auto& p : plan) {
        // Nothing has been hooked yet, so this is still the resolved function start.
        void* target = *p.original;
        if (!p.want || !target)
            continue;
        ++requested;
        if (Wh_SetFunctionHook(target, p.hook, p.original))
            ++set;
        else
            Wh_Log(L"SHELL015 hook refused target=%p", target);
    }
    Wh_Log(L"SHELL015 hooks requested=%u set=%u", requested, set);
    // A hook that was wanted and refused leaves its feature without the code it needs, which is
    // the same as a symbol that did not resolve.
    const bool shellOk = shellResolved && set == requested;

    Wh_Log(L"ACTIVE123 sites=%d resolved=%d", int(activeSites123),
           int(Active123_Original != nullptr));
    Wh_Log(L"POS shell ready=%d sites=%d window=%d service=%d",
           shellOk && posSites, posSites, PositionWindow_Original != nullptr,
           PositionService_Original != nullptr);
    if (shellOk && needFix && siteMatches && endSite && ShellEnd_Original &&
        ShellCancel_Original && ShellRegion_Original &&
        ShellValidRegion_Original && ShellAssistTriggered_Original &&
        ShellGuidedStart_Original && ShellGuidedSnap_Original)
        g_experimentShellBase = base;
    g_occupancyReady = g_experimentShellBase && needOcc && occSites &&
                       ShellViewSnapped_Original && ShellViewWindow_Original &&
                       ShellZOrder_Original && ShellRegion_Original &&
                       ShellDetermineView_Original;
    g_arrangementSubstitutionReady =
        kExperimentArrangementSubstitution && kTraceArrangementResponse &&
        arrSites && shellOk && ShellArrangementRects_Original &&
        ShellArrangementMessage_Original;
    // Layouts can change live, so readiness does not depend on the initial list; every release
    // path still checks the grid it is releasing into.
    if (kReleaseMiddleZones && kTraceDragLifecycle && lifeSites && dropSites &&
        g_arrangementSubstitutionReady.load() && g_experimentShellBase.load() &&
        g_occupancyReady.load() && DragEnd_Original && DragReset_Original &&
        DragSizeEvent_Original && ArrangementEvent_Original)
        g_dropCommitBase = base;
    Wh_Log(L"RELEASE ready=%d sites=%d", g_dropCommitBase.load() != 0,
           dropSites);
    Wh_Log(L"SUB enabled=%d", g_arrangementSubstitutionReady.load());
    Wh_Log(L"ARR enabled=%d sites=%d rects=%d message=%d hit=%d",
           kTraceArrangementResponse && arrSites && shellOk, arrSites,
           ShellArrangementRects_Original != nullptr,
           ShellArrangementMessage_Original != nullptr,
           ShellTryHit_Original != nullptr);
    Wh_Log(
        L"LIFE enabled=%d sites=%d end=%d reset=%d shellReset=%d dragSize=%d arrangement=%d",
        kTraceDragLifecycle && lifeSites && shellOk, lifeSites,
        DragEnd_Original != nullptr, DragReset_Original != nullptr,
        ShellReset_Original != nullptr, DragSizeEvent_Original != nullptr,
        ArrangementEvent_Original != nullptr);
    Wh_Log(L"OCC enabled=%d sites=%d override=%d", g_occupancyReady.load(),
           occSites, kExperimentRecognizeCustomSnappedWindow);
    // The drag path is CORE. Without the arrangement substitution a drag shows no custom zone
    // and places nothing, which is the state the mod must refuse to sit in quietly.
    ReportCap(kCapDragZones, g_arrangementSubstitutionReady.load() &&
                                 g_experimentShellBase.load() != 0);
    ReportCap(kCapOccupancy, g_occupancyReady.load());
    ReportCap(kCapSnapGroups, g_dropCommitBase.load() != 0);
    LogModuleBuild(L"twinui.pcshell.dll", module);
    Wh_Log(L"FIX enabled=%d siteMatches=%d valid=%d trigger=%d",
           g_experimentShellBase.load() != 0, siteMatches,
           ShellValidRegion_Original != nullptr,
           ShellAssistTriggered_Original != nullptr);
    Wh_Log(L"SHELL resolved desktop=%d guided=%d region=%d anchor=%d assist=%d",
           ShellDesktopSnap_Original != nullptr,
           ShellGuidedSnap_Original != nullptr, ShellRegion_Original != nullptr,
           ShellAnchor_Original != nullptr, ShellAssist_Original != nullptr);
    Wh_Log(L"SHELL consumers resolved position=%d positions=%d guidedStart=%d",
           ShellDragPosition_Original != nullptr,
           ShellDragPositions_Original != nullptr,
           ShellGuidedStart_Original != nullptr);
    if (apply && !Wh_ApplyHookOperations()) {
        g_dropCommitBase = 0;
        g_arrangementSubstitutionReady = false;
        g_experimentShellBase = 0;
        g_occupancyReady = false;
        Wh_Log(L"SHELL hook apply failed");
    }
    // Publish only after late hook application. Never launch workers in the loader hook.
    g_shellReady = kTraceDragLifecycle &&
                   g_arrangementSubstitutionReady.load() && DragEnd_Original &&
                   DragReset_Original && DragSizeEvent_Original &&
                   ArrangementEvent_Original;
}

void HandleSnapLayoutDllIfLoaded(bool applyHookOperations) {
    if (g_snapLayoutHookClaimed.load()) {
        return;
    }

    HMODULE module = GetModuleHandleW(L"SnapLayout.dll");

    if (module && !HookSnapLayoutDll(module, applyHookOperations)) {
        Wh_Log(
            L"Late SnapLayout.dll hook initialization failed; restart Explorer to retry");
    }
}

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);

    if (module)
        HandleShellTraceIfLoaded(true);

    if (module && !g_snapLayoutHookClaimed.load()) {
        // Don't depend on the filename passed to LoadLibraryExW. Windows may
        // load the module through a full path or another loader path. Re-check
        // the actual process module list after a successful library load.
        HandleSnapLayoutDllIfLoaded(true);
    }

    return module;
}

}  // namespace

// -----------------------------------------------------------------------------
// Windhawk lifecycle
// -----------------------------------------------------------------------------

// Use a new override key per test version so manual trials cannot leak into later builds.
struct Profile {
    bool shortTrace =
        false;  // derived from logging; controls trace verbosity only
    bool snapUpgrade = true;  // v0.2.197 native upgrade offer
    bool logging = false;  // v0.2.203 the one diagnostic switch; verbosity only
};
Profile ReadProfile() {
    Profile p{};
    // v0.2.207 retired four settings; v0.2.211 removes the globals that carried them, because
    // ReadProfile only ever produced one value for each and every branch reading the other was
    // unreachable. The behaviour each one pinned is now simply how the mod works:
    //   ZonePlacement  - every zone is placed instantly. "native" withheld the suppression so
    //     Windows could animate the zones it can arrange, which never includes an enclosed cell.
    //   RecoveryAnchor - the confirmation button is always on the released zone.
    //   NativeFade     - the wait that lets a native preview fade is correctness, not taste.
    //   InstantSnap    - ApplyInstant runs at DropStart for every drag and suppresses the DWM
    //     transition on the window we are about to place ourselves.
    //   FlickerFix     - without it AcrylicDeadline waits 150 ms on most moves between slots.
    // v0.2.211 also removes the v170 test preset and its sub-switches (manual, recovery,
    // cleanup, observe, dump, early, click, assistProbe). None was ever set.
    if (const auto upgrade = Wh_GetStringSetting(L"SnapUpgrade")) {
        p.snapUpgrade = wcscmp(upgrade, L"off") != 0;
        Wh_FreeStringSetting(upgrade);
    }
    // Verbosity ONLY - a bug reproduces identically with it on or off, which is the whole
    // point of asking a user to turn it on for a report. Build 18: with it on, a few extra hooks
    // and watches are installed, all of them observe-only (they call the original once and
    // return its result unchanged), so that still holds.
    p.logging = Wh_GetIntSetting(L"DiagnosticLogging") != 0;
    p.shortTrace = !p.logging;
    return p;
}

void ApplyProfile() {
    const auto p170 = ReadProfile();
    // v0.2.211: the preset and its seven retired sub-switches are gone. ReadProfile only ever
    // produced one value for each of them, so every branch that read them was dead code; what
    // is left is the two the user can actually change, plus the six that are always on and no
    // longer need an atomic to say so.
    // These caps exist so a long session cannot fill the log. Counted up and never reset, a
    // user who turns logging on after a few hundred events - which is exactly what the readme
    // asks them to do - would get a trace that had already stopped. Every capped counter has
    // to be listed here; one left out is silently capped for the whole Explorer session.
    if (p170.logging && !g_diagLogging.load()) {
        g_arrangementSamples.store(0);
        g_arrangementMessageSamples.store(0);
        g_lifecycleSamples.store(0);
        g_traceLimit.store(512);
        Wh_Log(
            L"PROFILE170 trace caps reset for a session that enabled logging late");
    }
    Wh_Log(L"PROFILE170 logging=%d", int(p170.logging));
    g_traceLimit.store(p170.shortTrace ? 1u : 512u);
    if (p170.snapUpgrade == g_snapUpgrade.load() &&
        p170.logging == g_diagLogging.load() &&
        p170.shortTrace == (g_traceLimit.load() == 1u))
        return;
    g_snapUpgrade.store(p170.snapUpgrade);
    Wh_Log(L"UPGRADE197 mode=%d", int(p170.snapUpgrade));
    g_diagLogging.store(p170.logging);
    Wh_Log(L"DIAG203 logging=%d", int(p170.logging));
    {
        DropLock guard;
        g_pending = {};
        g_confirmDrop = {};
        g_clickState = {};
    }
}

// Startup diagnostic only. Never change the setting or consult it for placement.
void Timeout(BOOL known, DWORD initial) {
    const DWORD previous = GetLastError();
    DWORD stored = 0, type = 0, size = sizeof(stored), current = 0;
    const LSTATUS status = RegGetValueW(
        HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"ForegroundLockTimeout",
        RRF_RT_REG_DWORD, &type, &stored, &size);
    const BOOL read =
        SystemParametersInfoW(SPI_GETFOREGROUNDLOCKTIMEOUT, 0, &current, 0);
    const bool valid =
        status == ERROR_SUCCESS && type == REG_DWORD && size == sizeof(stored);
    const bool stable = known && read && initial == current;
    const int same = valid && stable ? int(current == stored) : -1;
    Wh_Log(
        L"TIMEOUT144 pid=%lu stable=%d liveMs=%lu status=%ld valid=%d storedMs=%lu same=%d",
        GetCurrentProcessId(), int(stable), current, static_cast<long>(status),
        int(valid), valid ? stored : 0UL, same);
    SetLastError(previous);
}
bool SameGrid(const Grid153& a, const Grid153& b) {
    if (a.columns != b.columns || a.rows != b.rows || a.count != b.count)
        return false;
    for (unsigned i = 0; i < a.count; ++i) {
        const auto& x = a.zones[i];
        const auto& y = b.zones[i];
        if (x.column != y.column || x.row != y.row ||
            x.columnSpan != y.columnSpan || x.rowSpan != y.rowSpan)
            return false;
    }
    return true;
}
struct List161 {
    Grid153 grids[kActive]{};
    unsigned count = 0;
};
List161 g_list{};
// STORE171-BEGIN
// Layout store (v0.2.171). Mod storage is the single authority for layout
// definitions. Text format, one entry per line after a versioned header:
//   wcsl-layouts 1
//   1 123/456/789      (1 = enabled, 0 = disabled; text as typed by the user)
// The selection rules for the active list are those of the former Layouts161
// setting: the first kActive (twelve before v0.2.209, six before v0.2.175) enabled, valid, geometrically
// distinct grids.
constexpr const wchar_t* kStoreHeader = L"wcsl-layouts 1";
constexpr unsigned kStoreEntries = 32;
constexpr unsigned kStoreTextMax = 127;
// v0.2.209: nine layouts a new user can recognise at a glance. The order is one rule - ascending
// window count, and within a count the ones that only split vertically come before any that add a
// horizontal division. That reads the same whether the picker wraps two to a row or three, which
// it does depending on the screen. Elaborate layouts are seeded disabled instead (kShowcaseLayouts).
constexpr const wchar_t* kDefaultLayouts[] = {
    L"12",        L"112",   L"1/2",    // two windows
    L"123",       L"1223",  L"12/13",  // three
    L"1234",      L"12/34",            // four
    L"1234/5678",                      // eight
};
// Seeded once with their switch off, so the picker stays uncluttered but the editor shows what
// the mod can express. Never enabled by the mod: a user turns one on, or deletes it.
constexpr const wchar_t* kShowcaseLayouts[] = {
    // Three per screen shape, picked with the user 27 December. Within each trio one or two
    // earn their place by being useful on that shape, and one shows something Windows Snap
    // cannot express at all. Nothing here is a second size of something else in the list.
    // 16:9 - width is the scarce thing, so two of these keep one window large.
    L"1112/1113",    // three-quarter main, two stacked companions
    L"1223/4556",    // six panes, wide middles
    L"111/234/555",  // band, three columns, band - zone 3 touches no edge
    // 21:9 - room for a centre and flanks.
    L"1112/3332",            // main split top and bottom, full-height sidebar
    L"123/143",              // two full-height rails, middle split
    L"1112/3552/3552/3444",  // pinwheel, centre boxed in on all four sides
    // 32:9 - where everything else gives up.
    L"1122/1122/1122/3456",  // two tall mains over a row of four
    L"12223334/12223334/52223336/52223336",  // two mains with four corner rails
    L"12345678/12345678/9ABCDEFG/9ABCDEFG",  // sixteen zones; picker and Assist only
};
struct Entry171 {
    std::wstring text;
    bool enabled = true;
};
using Entries = std::vector<Entry171>;
// Entries are joined by kStoreSeparator rather than by a line break. Windhawk's
// portable build keeps mod values in an INI file and refuses any value that
// contains a line break, so a \n-joined store made every Save fail there: the
// write returned FALSE, the seed flags were never set, and Explorer fell back to
// Defaults171() with Windows' own layouts. The separator has to be a character a
// layout can never contain, which is what the alphabet check below guarantees.
constexpr wchar_t kStoreSeparator = L'|';

// Only the characters that would break the stored form are refused, rather than
// everything outside the zone alphabet: ToCells skips spaces and tabs on
// purpose, so "12 / 34" is layout text a user can legitimately type, and
// anything the grid parser does not recognise is already read as an empty cell.
inline bool TextAllowed(const std::wstring& t) {
    if (t.size() > kStoreTextMax)
        return false;
    for (wchar_t c : t)
        if (c == L'\r' || c == L'\n' || c == 0 || c == kStoreSeparator)
            return false;
    return true;
}
inline std::wstring Serialize(const Entries& entries) {
    std::wstring out = kStoreHeader;
    out += kStoreSeparator;
    for (const auto& e : entries) {
        out += e.enabled ? L'1' : L'0';
        out += L' ';
        out += e.text;
        out += kStoreSeparator;
    }
    return out;
}
// Returns false for an unknown version or any malformed line, so that a damaged
// store is never partially applied.
inline bool Deserialize(const std::wstring& text, Entries& out) {
    out.clear();
    size_t pos = 0;
    auto nextLine = [&](std::wstring& line) -> bool {
        if (pos >= text.size())
            return false;
        // Reads either separator. Writing uses kStoreSeparator; a line break is
        // still accepted so that a store written by an earlier development build
        // is read rather than discarded as damaged, which would silently replace
        // a user's layouts with the defaults.
        size_t end = text.find_first_of(L"|\n", pos);
        if (end == std::wstring::npos)
            end = text.size();
        line = text.substr(pos, end - pos);
        if (!line.empty() && line.back() == L'\r')
            line.pop_back();
        pos = end + 1;
        return true;
    };
    std::wstring line;
    if (!nextLine(line) || line != kStoreHeader)
        return false;
    while (nextLine(line)) {
        if (line.empty())
            continue;
        if (line.size() < 2 || (line[0] != L'0' && line[0] != L'1') ||
            line[1] != L' ')
            return false;
        Entry171 e;
        e.enabled = line[0] == L'1';
        e.text = line.substr(2);
        if (!TextAllowed(e.text) || out.size() >= kStoreEntries)
            return false;
        out.push_back(std::move(e));
    }
    return true;
}
enum class Row171 { Used, Disabled, Invalid, Blank, Duplicate, Unused };
struct RowState {
    Row171 state = Row171::Unused;
    unsigned card =
        0;  // 1-based picker card for Used, or the card it duplicates
};
// Mirrors ReadList: the first kActive valid distinct grids among enabled rows.
inline List161 Select(const Entries& entries,
                      std::vector<RowState>* rows = nullptr) {
    List161 list{};
    if (rows)
        rows->assign(entries.size(), RowState{});
    for (size_t i = 0; i < entries.size() && i < kStoreEntries; ++i) {
        RowState r{};
        const auto& e = entries[i];
        if (list.count >= kActive)
            r.state = Row171::Unused;
        else if (!e.enabled)
            r.state = Row171::Disabled;
        else if (e.text.find_first_not_of(L" \t") == std::wstring::npos)
            r.state = Row171::Blank;
        else {
            auto grid = Parse(e.text.c_str());
            if (!grid.valid)
                r.state = Row171::Invalid;
            else {
                unsigned dup = 0;
                for (unsigned j = 0; j < list.count && grid.valid; ++j) {
                    grid = Secondary156(list.grids[j], grid);
                    if (!grid.valid)
                        dup = j + 1;
                }
                if (dup) {
                    r.state = Row171::Duplicate;
                    r.card = dup;
                } else {
                    list.grids[list.count++] = grid;
                    r.state = Row171::Used;
                    r.card = list.count;
                }
            }
        }
        if (rows)
            (*rows)[i] = r;
    }
    return list;
}
// Index of another entry with the same shape, or -1. Renumbered and rescaled
// grids are the same shape (Secondary156). Invalid texts match by exact text.
inline int DuplicateOf(const Entries& entries,
                       const std::wstring& text,
                       size_t self = size_t(-1)) {
    const Grid153 grid = Parse(text.c_str());
    for (size_t i = 0; i < entries.size(); ++i) {
        if (i == self)
            continue;
        const auto& other = entries[i].text;
        if (!grid.valid) {
            if (other == text)
                return int(i);
            continue;
        }
        const Grid153 o = Parse(other.c_str());
        if (o.valid && !Secondary156(o, grid).valid)
            return int(i);
    }
    return -1;
}
// Keeps the first entry of each shape, in order.
inline Entries Unique(const Entries& in, unsigned* dropped = nullptr) {
    Entries out;
    unsigned d = 0;
    for (const auto& e : in) {
        if (DuplicateOf(out, e.text) >= 0)
            ++d;
        else
            out.push_back(e);
    }
    if (dropped)
        *dropped = d;
    return out;
}
// ---- Designer helpers (v0.2.174) -------------------------------------------
// A cell matrix holds a zone id per cell, rows top to bottom. Painting assigns a
// rectangle to a new zone; Normalize then splits zones that became
// disconnected and numbers zones in reading order, so painted grids are written
// the way people type them (1223/1443/1553).
using Cells171 = std::vector<std::vector<int>>;
inline Cells171 ToCells(const std::wstring& text) {
    Cells171 out;
    std::vector<int> row;
    for (wchar_t c : text) {
        if (c == L' ' || c == L'\t')
            continue;
        if (c == L'/') {
            if (row.empty())
                return {};
            out.push_back(row);
            row.clear();
            continue;
        }
        const unsigned id = ZoneId(c);
        if (!id)
            return {};
        row.push_back(int(id));
    }
    if (row.empty())
        return {};
    out.push_back(row);
    if (out.size() > 8)
        return {};
    for (const auto& r : out)
        if (r.size() != out[0].size() || r.size() > 8)
            return {};
    return out;
}
inline std::wstring CellsText(const Cells171& cells) {
    std::wstring t;
    for (size_t y = 0; y < cells.size(); ++y) {
        if (y)
            t += L'/';
        for (int v : cells[y])
            t += v >= 1 && unsigned(v) <= kCapacity ? ZoneChar(unsigned(v))
                                                    : L'0';
    }
    return t;
}
// Returns the zone count after renumbering; above kCapacity the matrix is not usable.
inline int Normalize(Cells171& cells) {
    if (cells.empty())
        return 0;
    const int R = int(cells.size()), C = int(cells[0].size());
    Cells171 label(R, std::vector<int>(C, 0));
    int n = 0;
    std::vector<std::pair<int, int>> stack;
    for (int y = 0; y < R; ++y)
        for (int x = 0; x < C; ++x) {
            if (label[y][x])
                continue;
            const int id = cells[y][x];
            label[y][x] = ++n;
            stack.assign(1, {y, x});
            while (!stack.empty()) {
                const auto [a, b] = stack.back();
                stack.pop_back();
                const int d[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
                for (const auto& s : d) {
                    const int p = a + s[0], q = b + s[1];
                    if (p >= 0 && q >= 0 && p < R && q < C && !label[p][q] &&
                        cells[p][q] == id) {
                        label[p][q] = n;
                        stack.push_back({p, q});
                    }
                }
            }
        }
    cells = label;
    return n;
}
// Paints [x0,x1]x[y0,y1] (inclusive cells) as one new zone. Returns false and
// leaves cells unchanged if the result would exceed kCapacity zones.
inline bool Paint171(Cells171& cells, int x0, int y0, int x1, int y1) {
    if (cells.empty())
        return false;
    const int R = int(cells.size()), C = int(cells[0].size());
    if (x0 > x1)
        std::swap(x0, x1);
    if (y0 > y1)
        std::swap(y0, y1);
    x0 = std::max(0, x0);
    y0 = std::max(0, y0);
    x1 = std::min(C - 1, x1);
    y1 = std::min(R - 1, y1);
    Cells171 next = cells;
    // Any id that is not in use marks the painted cells; Normalize renumbers.
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x)
            next[y][x] = 1000;
    if (Normalize(next) > int(kCapacity))
        return false;
    cells = next;
    return true;
}
// Growing copies the last column or row, so zones stay rectangles. Since
// v0.2.179 only the fallback when Rescale cannot keep every zone.
inline Cells171 Resize(const Cells171& cells, int C, int R) {
    C = std::max(1, std::min(8, C));
    R = std::max(1, std::min(8, R));
    if (cells.empty())
        return Cells171(R, std::vector<int>(C, 1));
    Cells171 out(R, std::vector<int>(C, 1));
    for (int y = 0; y < R; ++y)
        for (int x = 0; x < C; ++x) {
            const auto& src = cells[std::min<size_t>(y, cells.size() - 1)];
            out[y][x] = src[std::min<size_t>(x, src.size() - 1)];
        }
    return out;
}
// v0.2.179 designer: zones as exact fractions of the screen, so dividers can
// move and layouts can rescale. Units are 1/840 (840 = lcm(1..8)), so every
// grid line of an up-to-8 grid is an integer. Zone ids are preserved.
constexpr int kUnits = 840;
struct Box {
    int id, l, t, r, b;
};
// Zones of a valid layout as boxes (empty if any zone is not one rectangle).
inline std::vector<Box> Boxes(const Cells171& cells) {
    std::vector<Box> out;
    if (cells.empty() || cells[0].empty())
        return out;
    const int R = int(cells.size()), C = int(cells[0].size());
    if (R > 8 || C > 8)
        return {};
    for (const auto& row : cells)
        if (int(row.size()) != C)
            return {};
    for (int y = 0; y < R; ++y)
        for (int x = 0; x < C; ++x) {
            const int id = cells[y][x];
            if (id < 1 || id > int(kCapacity))
                return {};
            bool seen = false;
            for (const auto& b : out)
                seen = seen || b.id == id;
            if (seen)
                continue;
            int x1 = x;
            while (x1 + 1 < C && cells[y][x1 + 1] == id)
                ++x1;
            int y1 = y;
            while (y1 + 1 < R && cells[y1 + 1][x] == id)
                ++y1;
            int area = 0;
            for (int yy = 0; yy < R; ++yy)
                for (int xx = 0; xx < C; ++xx)
                    if (cells[yy][xx] == id) {
                        if (xx < x || xx > x1 || yy < y || yy > y1)
                            return {};
                        ++area;
                    }
            if (area != (x1 - x + 1) * (y1 - y + 1))
                return {};
            out.push_back({id, x * kUnits / C, y * kUnits / R,
                           (x1 + 1) * kUnits / C, (y1 + 1) * kUnits / R});
        }
    return out;
}
// Cells for boxes on a C x R grid (every edge must be on a grid line and the
// boxes must tile the screen); empty otherwise.
inline Cells171 BoxesCells(const std::vector<Box>& boxes, int C, int R) {
    if (boxes.empty() || C < 1 || C > 8 || R < 1 || R > 8)
        return {};
    const int sx = kUnits / C, sy = kUnits / R;
    Cells171 out(R, std::vector<int>(C, 0));
    for (const auto& b : boxes) {
        if (b.l % sx || b.r % sx || b.t % sy || b.b % sy || b.l < 0 ||
            b.t < 0 || b.r > kUnits || b.b > kUnits || b.l >= b.r || b.t >= b.b)
            return {};
        for (int y = b.t / sy; y < b.b / sy; ++y)
            for (int x = b.l / sx; x < b.r / sx; ++x) {
                if (out[y][x])
                    return {};
                out[y][x] = b.id;
            }
    }
    for (const auto& row : out)
        for (int v : row)
            if (!v)
                return {};
    return out;
}
inline int Gcd(int a, int b) {
    while (b) {
        const int t = a % b;
        a = b;
        b = t;
    }
    return a;
}
// Smallest grid that holds the boxes (columns and rows each at most 8).
inline Cells171 MinimalCells(const std::vector<Box>& boxes) {
    int gx = kUnits, gy = kUnits;
    for (const auto& b : boxes) {
        gx = Gcd(Gcd(gx, b.l), b.r);
        gy = Gcd(Gcd(gy, b.t), b.b);
    }
    if (!gx || !gy)
        return {};
    return BoxesCells(boxes, kUnits / gx, kUnits / gy);
}
// A movable divider: the maximal run of a grid line where neighbouring cells
// belong to different zones. Vertical: x=line, rows [from,to). Horizontal: y=line, columns [from,to).
struct Divider179 {
    bool vertical = true;
    int line = 0, from = 0, to = 0;
};
inline Cells171 Transpose(const Cells171& c) {
    if (c.empty())
        return {};
    Cells171 t(c[0].size(), std::vector<int>(c.size()));
    for (size_t y = 0; y < c.size(); ++y)
        for (size_t x = 0; x < c[0].size(); ++x)
            t[x][y] = c[y][x];
    return t;
}
inline std::vector<Divider179> Dividers(const Cells171& cells) {
    std::vector<Divider179> out;
    if (Boxes(cells).empty())
        return out;
    for (int pass = 0; pass < 2; ++pass) {
        const Cells171 c = pass ? Transpose(cells) : cells;
        const int R = int(c.size()), C = int(c[0].size());
        for (int x = 1; x < C; ++x)
            for (int y = 0; y < R;) {
                if (c[y][x - 1] == c[y][x]) {
                    ++y;
                    continue;
                }
                int e = y;
                while (e < R && c[e][x - 1] != c[e][x])
                    ++e;
                out.push_back({pass == 0, x, y, e});
                y = e;
            }
    }
    return out;
}
// Moves a divider to position units (0..840 across the screen). Returns the
// smallest grid with the move, or empty if a zone would vanish or the result
// needs more than 8 columns or rows.
inline Cells171 MoveDivider(const Cells171& cells,
                            const Divider179& d,
                            int units) {
    const Cells171 c = d.vertical ? cells : Transpose(cells);
    auto boxes = Boxes(c);
    if (boxes.empty() || units <= 0 || units >= kUnits)
        return {};
    const int C = int(c[0].size()), R = int(c.size());
    if (d.line < 1 || d.line >= C || d.from < 0 || d.to > R || d.from >= d.to)
        return {};
    const int pos = d.line * kUnits / C, from = d.from * kUnits / R,
              to = d.to * kUnits / R;
    bool moved = false;
    for (auto& b : boxes) {
        if (b.t < from || b.b > to)
            continue;
        if (b.r == pos) {
            if (units <= b.l)
                return {};
            b.r = units;
            moved = true;
        } else if (b.l == pos) {
            if (units >= b.r)
                return {};
            b.l = units;
            moved = true;
        }
    }
    if (!moved)
        return {};
    const Cells171 out = MinimalCells(boxes);
    return d.vertical ? out : Transpose(out);
}
// Nearest reachable position to the pointer (units). Ties go to the smaller grid.
inline Cells171 SnapDivider(const Cells171& cells,
                            const Divider179& d,
                            double pointer,
                            int* chosen = nullptr) {
    Cells171 best;
    double bestDist = 1e9;
    size_t bestSize = ~size_t(0);
    for (int den = 2; den <= 8; ++den)
        for (int num = 1; num < den; ++num) {
            if (Gcd(num, den) != 1)
                continue;
            const int u = num * kUnits / den;
            const double dist = std::fabs(u - pointer);
            if (dist > bestDist + 1e-9)
                continue;
            Cells171 next = MoveDivider(cells, d, u);
            if (next.empty())
                continue;
            const size_t size = next.size() * next[0].size();
            if (dist < bestDist - 1e-9 || size < bestSize) {
                best = std::move(next);
                bestDist = dist;
                bestSize = size;
                if (chosen)
                    *chosen = u;
            }
        }
    return best;
}
// Scales every zone to a C x R grid, each edge to the nearest new line.
// Empty if a zone would vanish (the caller then falls back to Resize).
inline Cells171 Rescale(const Cells171& cells, int C, int R) {
    auto boxes = Boxes(cells);
    if (boxes.empty() || C < 1 || C > 8 || R < 1 || R > 8)
        return {};
    const int sx = kUnits / C, sy = kUnits / R;
    auto snap = [](int v, int step) {
        return (2 * v + step) / (2 * step) * step;
    };  // half up
    for (auto& b : boxes) {
        b.l = snap(b.l, sx);
        b.r = snap(b.r, sx);
        b.t = snap(b.t, sy);
        b.b = snap(b.b, sy);
        if (b.l >= b.r || b.t >= b.b)
            return {};
    }
    return BoxesCells(boxes, C, R);
}
// Native SnapLayout GetRectForZone convention (float32, half away from zero),
// verified statically in the v0.2.170 geometry review. Left to right.
struct Rect171 {
    int left, top, right, bottom;
};
inline float RoundF(float v) {
    return v >= 0 ? std::floor(v + 0.5f) : -std::floor(-v + 0.5f);
}
inline Rect171 NativeZoneRect(int X0,
                              int Y0,
                              int W0,
                              int H0,
                              const Grid153& g,
                              const PrototypeGeometry& z) {
    const float X = float(X0), Y = float(Y0), W = float(W0), H = float(H0);
    volatile float cw = W / float(g.columns), ch = H / float(g.rows);
    volatile float l0 = float(z.column) * cw;
    volatile float l = l0 + X;
    volatile float t0 = float(z.row) * ch;
    volatile float t = t0 + Y;
    volatile float rs = float(z.columnSpan) * cw;
    volatile float r = l + rs;
    volatile float bs = float(z.rowSpan) * ch;
    volatile float b = t + bs;
    const float wr = X + W, wb = Y + H;
    const float L = std::fabs(l - X) < 1.0f ? X : std::max(RoundF(l), X);
    const float T = std::fabs(t - Y) < 1.0f ? Y : std::max(RoundF(t), Y);
    volatile float rl = r - L, bt = b - T;
    const float w =
        std::fabs(r - wr) < 1.0f ? wr - L : std::min(RoundF(rl), wr - L);
    const float h =
        std::fabs(b - wb) < 1.0f ? wb - T : std::min(RoundF(bt), wb - T);
    return {int(L), int(T), int(L + w), int(T + h)};
}
// v0.2.208: the six layouts Windows offers, written in the store's own grid text so they
// become ordinary editable entries. Geometry taken from the META native layout dumps in
// logs/v0.2.206.1-hover.txt rather than from memory:
//   TwoWindowSplitLayout          2x1  left half, right half
//   TwoWindowFocusLeftLayout      3x1  left two-thirds, right third
//   ThreeWindowFocusLeftLayout    2x2  left half, two right quarters
//   QuadLayout                    2x2  four quarters
//   ThreeWindowSplitLayout        3x1  three thirds
//   ThreeWindowFocusInCenterLayout 4x1 left, centre half, right
// Seeded for every monitor regardless of width. Windows itself hides some of these on narrow
// screens, but matching that would mean the mod silently editing a list the user owns every
// time the resolution changes, which takes away the control this feature exists to give.
constexpr const wchar_t* kBuiltInLayouts[] = {
    L"12", L"112", L"12/13", L"12/34", L"123", L"1223",
};
inline Entries Defaults171() {
    Entries out;
    for (auto t : kDefaultLayouts)
        out.push_back({t, true});
    return out;
}
// v0.2.221.6: what a FRESH INSTALL ends up with - the defaults enabled, then the showcase
// appended switched off, which is exactly what Migrate + SeedBuiltIns + SeedShowcase produce.
// "Restore defaults" used to give only the first half, so it handed the user LESS than a new
// install does, which made its label untrue.
inline Entries Shipped2216() {
    Entries out = Defaults171();
    for (auto t : kShowcaseLayouts) {
        if (out.size() >= kStoreEntries)
            break;
        out.push_back({t, false});
    }
    return out;
}
// Every value the reset deletes: the user's layouts and the seeding flags, nothing else.
// Compat216 is not among them (build 19.4). Explorer writes it only when its verdict changes, so
// deleting it hid the editor's compatibility warning until Explorer or the mod restarted.
constexpr const wchar_t* kStoredValues2216[] = {
    L"Store171",        L"StoreGen171",    L"StoreLKG171",
    L"StoreDamaged171", L"BuiltInsSeeded", L"ShowcaseSeeded",
};
// v0.2.187 clipboard exchange: JSON only (nothing released, so no older
// formats). A small strict JSON reader (RFC 8259 values, depth and size
// limits) keeps the editor free of other libraries and is host-tested.
constexpr wchar_t kModVersion[] =
    WH_MOD_VERSION;  // Windhawk sets it from @version
constexpr wchar_t kExportFormat[] = L"windows-11-custom-snap-layouts";
constexpr int kExportVersion = 1;
struct Json {
    enum Kind { Null, Bool, Number, String, Array, Object } kind = Null;
    bool b = false;
    double n = 0;
    std::wstring s;
    std::vector<Json> items;
    std::vector<std::pair<std::wstring, Json>> members;
    const Json* Get(const wchar_t* key) const {
        for (const auto& m : members)
            if (m.first == key)
                return &m.second;
        return nullptr;
    }
};
struct JsonReader {
    const std::wstring& t;
    size_t i = 0;
    int depth = 0;
    static bool Digit(wchar_t c) { return c >= L'0' && c <= L'9'; }
    void Space() {
        while (i < t.size() && (t[i] == L' ' || t[i] == L'\t' ||
                                t[i] == L'\n' || t[i] == L'\r'))
            ++i;
    }
    bool Word(const wchar_t* w) {
        const size_t n = wcslen(w);
        if (t.compare(i, n, w) != 0)
            return false;
        i += n;
        return true;
    }
    bool String(std::wstring& out) {
        if (i >= t.size() || t[i] != L'"')
            return false;
        ++i;
        while (i < t.size()) {
            wchar_t c = t[i++];
            if (c == L'"')
                return true;
            if (unsigned(c) < 0x20)
                return false;
            if (c != L'\\') {
                out += c;
                continue;
            }
            if (i >= t.size())
                return false;
            c = t[i++];
            switch (c) {
                case L'"':
                case L'\\':
                case L'/':
                    out += c;
                    break;
                case L'b':
                    out += L'\b';
                    break;
                case L'f':
                    out += L'\f';
                    break;
                case L'n':
                    out += L'\n';
                    break;
                case L'r':
                    out += L'\r';
                    break;
                case L't':
                    out += L'\t';
                    break;
                case L'u': {
                    if (i + 4 > t.size())
                        return false;
                    unsigned v = 0;
                    for (int k = 0; k < 4; ++k) {
                        const wchar_t h = t[i++];
                        v <<= 4;
                        if (Digit(h))
                            v |= unsigned(h - L'0');
                        else if (h >= L'a' && h <= L'f')
                            v |= unsigned(h - L'a' + 10);
                        else if (h >= L'A' && h <= L'F')
                            v |= unsigned(h - L'A' + 10);
                        else
                            return false;
                    }
                    out += wchar_t(v);
                    break;
                }
                default:
                    return false;
            }
        }
        return false;
    }
    bool Number(double& out) {
        const size_t start = i;
        if (i < t.size() && t[i] == L'-')
            ++i;
        if (i >= t.size())
            return false;
        if (t[i] == L'0')
            ++i;
        else if (t[i] >= L'1' && t[i] <= L'9') {
            while (i < t.size() && Digit(t[i]))
                ++i;
        } else
            return false;
        if (i < t.size() && t[i] == L'.') {
            ++i;
            if (i >= t.size() || !Digit(t[i]))
                return false;
            while (i < t.size() && Digit(t[i]))
                ++i;
        }
        if (i < t.size() && (t[i] == L'e' || t[i] == L'E')) {
            ++i;
            if (i < t.size() && (t[i] == L'+' || t[i] == L'-'))
                ++i;
            if (i >= t.size() || !Digit(t[i]))
                return false;
            while (i < t.size() && Digit(t[i]))
                ++i;
        }
        // Integer part only matters here (versions, pixel sizes); keep it exact
        // and locale-free.
        double v = 0;
        size_t k = start + (t[start] == L'-' ? 1 : 0);
        for (; k < i && Digit(t[k]); ++k)
            v = v * 10 + (t[k] - L'0');
        bool fraction = false;
        for (; k < i; ++k)
            if (t[k] != L'0' && t[k] != L'.')
                fraction = true;
        out =
            (t[start] == L'-' ? -v : v) +
            (fraction ? 0.5
                      : 0.0);  // any fraction or exponent makes it non-integral
        return true;
    }
    bool Value(Json& v) {
        if (++depth > 32)
            return false;
        Space();
        bool ok = false;
        if (i >= t.size())
            ok = false;
        else if (t[i] == L'{') {
            v.kind = Json::Object;
            ++i;
            Space();
            if (i < t.size() && t[i] == L'}') {
                ++i;
                ok = true;
            } else
                for (;;) {
                    std::pair<std::wstring, Json> m;
                    Space();
                    if (!String(m.first))
                        break;
                    Space();
                    if (i >= t.size() || t[i] != L':')
                        break;
                    ++i;
                    if (!Value(m.second))
                        break;
                    v.members.push_back(std::move(m));
                    Space();
                    if (i < t.size() && t[i] == L',') {
                        ++i;
                        continue;
                    }
                    if (i < t.size() && t[i] == L'}') {
                        ++i;
                        ok = true;
                    }
                    break;
                }
        } else if (t[i] == L'[') {
            v.kind = Json::Array;
            ++i;
            Space();
            if (i < t.size() && t[i] == L']') {
                ++i;
                ok = true;
            } else
                for (;;) {
                    Json item;
                    if (!Value(item))
                        break;
                    v.items.push_back(std::move(item));
                    Space();
                    if (i < t.size() && t[i] == L',') {
                        ++i;
                        continue;
                    }
                    if (i < t.size() && t[i] == L']') {
                        ++i;
                        ok = true;
                    }
                    break;
                }
        } else if (t[i] == L'"') {
            v.kind = Json::String;
            ok = String(v.s);
        } else if (Word(L"true")) {
            v.kind = Json::Bool;
            v.b = true;
            ok = true;
        } else if (Word(L"false")) {
            v.kind = Json::Bool;
            ok = true;
        } else if (Word(L"null")) {
            v.kind = Json::Null;
            ok = true;
        } else {
            v.kind = Json::Number;
            ok = Number(v.n);
        }
        --depth;
        return ok;
    }
};
inline bool ParseJson(const std::wstring& text, Json& out) {
    if (text.size() > 65536)
        return false;
    JsonReader r{text};
    out = Json{};
    if (!r.Value(out))
        return false;
    r.Space();
    return r.i == text.size();
}
inline std::wstring JsonQuote(const std::wstring& s) {
    std::wstring o = L"\"";
    for (wchar_t c : s) {
        if (c == L'"' || c == L'\\') {
            o += L'\\';
            o += c;
        } else if (unsigned(c) < 0x20) {
            static const wchar_t hex[] = L"0123456789abcdef";
            o += L"\\u00";
            o += hex[(c >> 4) & 15];
            o += hex[c & 15];
        } else
            o += c;
    }
    return o + L"\"";
}
inline std::wstring ExportJson(const Entries& entries,
                               const std::wstring& modVersion,
                               const std::wstring& date,
                               int width,
                               int height) {
    std::wstring o = L"{\n  \"format\": " + JsonQuote(kExportFormat) +
                     L",\n  \"formatVersion\": " +
                     std::to_wstring(kExportVersion) +
                     L",\n  \"modVersion\": " + JsonQuote(modVersion) +
                     L",\n  \"exported\": " + JsonQuote(date) + L",\n";
    if (width > 0 && height > 0)
        o += L"  \"screen\": { \"width\": " + std::to_wstring(width) +
             L", \"height\": " + std::to_wstring(height) + L" },\n";
    o += L"  \"layouts\": [";
    for (size_t k = 0; k < entries.size(); ++k)
        o += std::wstring(k ? L"," : L"") + L"\n    { \"layout\": " +
             JsonQuote(entries[k].text) + L", \"enabled\": " +
             (entries[k].enabled ? L"true" : L"false") + L" }";
    o += entries.empty() ? L"]\n}\n" : L"\n  ]\n}\n";
    return o;
}
enum class Import187 { Ok, NotJson, OtherFormat, Newer, Invalid };
struct ImportInfo {
    int formatVersion = 0;
    std::wstring modVersion;
    int width = 0, height = 0;
    unsigned dropped = 0;
};
inline bool Integer(const Json* v, int lo, int hi, int& out) {
    // Range first: converting an out-of-range double to an integer is undefined.
    if (!v || v->kind != Json::Number || !(v->n >= lo && v->n <= hi) ||
        v->n != double(static_cast<long long>(v->n)))
        return false;
    out = int(v->n);
    return true;
}
// Reads an export. Unknown fields are ignored; a higher formatVersion is
// refused as Newer so an older mod never guesses at a newer file.
inline Import187 ImportJson(const std::wstring& text,
                            Entries& out,
                            ImportInfo* info = nullptr) {
    ImportInfo local;
    ImportInfo& in = info ? *info : local;
    in = ImportInfo{};
    out.clear();
    Json root;
    if (!ParseJson(text, root) || root.kind != Json::Object)
        return Import187::NotJson;
    const auto* format = root.Get(L"format");
    if (!format || format->kind != Json::String || format->s != kExportFormat)
        return Import187::OtherFormat;
    if (!Integer(root.Get(L"formatVersion"), 1, 1000000, in.formatVersion))
        return Import187::Invalid;
    if (in.formatVersion > kExportVersion)
        return Import187::Newer;
    if (const auto* mod = root.Get(L"modVersion")) {
        if (mod->kind != Json::String)
            return Import187::Invalid;
        in.modVersion = mod->s;
    }
    if (const auto* screen = root.Get(L"screen")) {
        if (screen->kind != Json::Object ||
            !Integer(screen->Get(L"width"), 1, 100000, in.width) ||
            !Integer(screen->Get(L"height"), 1, 100000, in.height))
            return Import187::Invalid;
    }
    const auto* layouts = root.Get(L"layouts");
    if (!layouts || layouts->kind != Json::Array ||
        layouts->items.size() > kStoreEntries)
        return Import187::Invalid;
    Entries entries;
    for (const auto& item : layouts->items) {
        const auto* layout =
            item.kind == Json::Object ? item.Get(L"layout") : nullptr;
        if (!layout || layout->kind != Json::String || !TextAllowed(layout->s))
            return Import187::Invalid;
        bool enabled = true;
        if (const auto* e = item.Get(L"enabled")) {
            if (e->kind != Json::Bool)
                return Import187::Invalid;
            enabled = e->b;
        }
        entries.push_back({layout->s, enabled});
    }
    out = Unique(entries, &in.dropped);
    return Import187::Ok;
}
// STORE171-END

bool SameList(const List161& a, const List161& b) {
    if (a.count != b.count)
        return false;
    for (unsigned i = 0; i < a.count; ++i)
        if (!SameGrid(a.grids[i], b.grids[i]))
            return false;
    return true;
}
// Snap Bar slot order. Win+Z and maximize hover append by list index and were always in the
// user's order; the Snap Bar appends by slot, so slot assignment is what makes the two agree.
//
// v0.2.209.2: slots are the list, unchanged. Nothing is reordered by shape or zone count.
//
// Slot 0 is the single exception, and the reason is narrow. It becomes the prototype grid, and
// the Snap Bar's append path gives up completely - returning false, so the Bar carries no custom
// layouts at all - when the prototype is not Bar-eligible, or has more than six zones while no
// card image has been observed. So the first layout in the list that is safe on both counts is
// promoted to slot 0, and everything else keeps the user's order behind it. A layout with more
// than six zones now stays exactly where the user put it.
//
// v0.2.209.1 enforced that constraint with a sort key instead, which pushed *every* layout over
// six zones to the end of the Bar even though only slot 0 was ever at risk. Removed here, along
// with the hard-coded "preferred" grids and the geometric tiebreak it replaced.
unsigned PrototypeIndex(const List161& list) {
    for (unsigned i = 0; i < list.count; ++i) {
        const auto& g = list.grids[i];
        if (g.valid && BarEligible(g.count) && g.count <= 6 &&
            !BarRowCrowded(g))
            return i;
    }
    return 0;  // nothing qualifies: keep the list as it is and let the Bar decline as before
}
void Publish161(const List161& list) {
    ++g_layoutsPublished;  // the next picker and Bar load describe the new layouts (build 18)
    g_list = list;
    g_enabled = list.count != 0;
    g_grid = kGrid;
    g_second = {};
    g_extra = {};
    g_order = {};
    unsigned rows[kActive]{};
    const unsigned prototype = PrototypeIndex(list);
    unsigned ranked = 0;
    if (list.count)
        rows[ranked++] = prototype;
    for (unsigned i = 0; i < list.count; ++i)
        if (i != prototype)
            rows[ranked++] = i;
    for (unsigned slot = 0; slot < list.count; ++slot) {
        const auto& grid = list.grids[rows[slot]];
        g_order.slots[rows[slot]] = slot;
        if (!slot)
            g_grid = grid;
        else if (slot == 1)
            g_second = grid;
        else
            g_extra.grids[g_extra.count++] = grid;
    }
    kPrototypeZoneCount = g_grid.count;
    kPrototypeColumns = g_grid.columns;
    kPrototypeRows = g_grid.rows;
    kReleaseGrid =
        g_enabled && BarEligible(kPrototypeZoneCount) && HasPartial154();
    for (unsigned slot = 1; g_enabled && slot <= 1 + g_extra.count; ++slot) {
        const auto& grid = Additional159(slot);
        if (grid.valid && BarEligible(grid.count) && HasPartial158(grid))
            kReleaseGrid = true;
    }
}

BOOL ExplorerModSettingsChanged(BOOL* bReload) {
    if (!bReload)
        return FALSE;
    g_editEntry = Wh_GetIntSetting(L"EditEntry") != 0;
    // Layouts live in the store and apply without a reload (MaybeApply).
    // Build 18: the logging setting decides which hooks and watches are installed at load, so
    // turning it on or off reloads the mod; Windhawk does that in a second.
    *bReload =
        g_hideSuggestions != (Wh_GetIntSetting(L"HideSuggestions") != 0) ||
        g_diagLogging.load() != (Wh_GetIntSetting(L"DiagnosticLogging") != 0);
    Wh_Log(L"SETTINGS171 reload=%d", int(*bReload));
    if (!*bReload)
        ApplyProfile();
    return TRUE;
}
// v171 Explorer side: read the layout store, falling back to the last-known-good
// copy, the legacy setting (before migration) and the defaults.
std::atomic<int> g_storeGen{-1};
SRWLOCK g_apply = SRWLOCK_INIT;
bool ReadStoreValue(const wchar_t* name, Entries& out) {
    std::wstring buffer(8192, L'\0');
    if (!Wh_GetStringValue(name, buffer.data(), buffer.size()))
        return false;
    buffer.resize(wcsnlen(buffer.c_str(), buffer.size()));
    return Deserialize(buffer, out);
}
List161 ReadLayouts(int& gen, const wchar_t*& source) {
    gen = Wh_GetIntValue(L"StoreGen171", 0);
    Entries entries;
    if (ReadStoreValue(L"Store171", entries)) {
        source = L"store";
        return Select(entries);
    }
    if (ReadStoreValue(L"StoreLKG171", entries)) {
        source = L"last-known-good";
        return Select(entries);
    }
    // v0.2.220: the legacy-setting branch is gone with ReadList. Layouts161[] stopped being a
    // declared setting at v0.2.171, so Wh_GetStringSetting never returned a row for it.
    source = L"defaults";
    return Select(Defaults171());
}
// Applies a saved store when a picker or the Snap Bar starts loading its
// layouts, before anything in that load uses them, and when a drag starts
// (before its Snap Bar loads). Never while a drop still uses the old layouts.
void MaybeApply(bool dragStart) {
    if (g_inSnapBarLoad && g_snapBarLayoutCalls != 0)
        return;
    const int gen = Wh_GetIntValue(L"StoreGen171", 0);
    if (gen == g_storeGen.load())
        return;
    // v0.2.177: a new drag supersedes the previous drop's commit and recovery
    // (both check the drop generation) and has not used any layout yet.
    if (!dragStart && DropUsesLayouts()) {
        static std::atomic<int> deferred{-1};
        if (deferred.exchange(gen) != gen)
            Wh_Log(L"APPLY171 deferred gen=%d (drop in progress)", gen);
        return;
    }
    if (!TryAcquireSRWLockExclusive(&g_apply))
        return;
    if (gen != g_storeGen.load()) {
        int readGen = 0;
        const wchar_t* source = L"";
        const auto list = ReadLayouts(readGen, source);
        g_hide = Wh_GetIntValue(L"BuiltInsSeeded", 0) != 0;
        Publish161(list);
        const bool tiles = PrototypeTilesGrid();
        g_storeGen = readGen;
        Wh_Log(
            L"APPLY171 gen=%d source=%ls active=%u tiles=%d releaseGrid=%d bar=%d hide=%d",
            readGen, source, list.count, int(tiles), int(kReleaseGrid),
            int(g_inSnapBarLoad), int(g_hide));
        if (dragStart)
            Wh_Log(L"APPLY171 at drag start gen=%d", readGen);
    }
    ReleaseSRWLockExclusive(&g_apply);
}
// Explorer's share of the mod. Wh_ModInit (HOST016) calls this in an explorer.exe that is not the
// editor's own copy.
BOOL ExplorerModInit() {
    g_editEntry = Wh_GetIntSetting(L"EditEntry") != 0;
    g_hideSuggestions = Wh_GetIntSetting(L"HideSuggestions") != 0;
    // v0.2.208: Windows' own built-in layouts are hidden only once the mod has copied them
    // into the user's own list, so a failed or not-yet-run seed leaves them in place rather
    // than removing layouts the user has no replacement for. The editor process does the
    // seeding and may not have run yet at this point; MaybeApply picks the flag up later.
    g_hide = Wh_GetIntValue(L"BuiltInsSeeded", 0) != 0;
    int gen = 0;
    const wchar_t* source = L"";
    Publish161(ReadLayouts(gen, source));
    g_storeGen = gen;
    Wh_Log(L"STORE171 init gen=%d source=%ls", gen, source);
    if (!PrototypeTilesGrid())
        return FALSE;
    for (unsigned i = 0; i < g_list.count; ++i)
        Wh_Log(L"GRID164 card=%u slot=%u zones=%u", i + 1, g_order.slots[i] + 1,
               g_list.grids[i].count);
    Wh_Log(L"LIST161 active=%u", g_list.count);
    ApplyProfile();
    Session(L"init");
    Wh_Log(L"HANDOFF build=%ls", WH_MOD_VERSION);
    Wh_Log(L"GEOM129 columns=%u rows=%u releaseGrid=%d", kPrototypeColumns,
           kPrototypeRows, int(kReleaseGrid));
    if (Diag()) {
        DWORD timeout126 = 0;
        const BOOL read126 = SystemParametersInfoW(SPI_GETFOREGROUNDLOCKTIMEOUT,
                                                   0, &timeout126, 0);
        Wh_Log(L"START126 timeoutKnown=%d foregroundLockMs=%lu",
               int(read126 != 0), timeout126);
        Timeout(read126, timeout126);
    }

    Wh_Log(L">");
    HMODULE stateUser = GetModuleHandleW(L"user32.dll");
    g_arrangedQuery = stateUser
                          ? reinterpret_cast<ArrangedQueryFn>(
                                GetProcAddress(stateUser, "IsWindowArranged"))
                          : nullptr;
    Wh_Log(L"STATE ready=%d", g_arrangedQuery != nullptr);
    HandleShellTraceIfLoaded(false);
    // Build 19.4: trace only. What this hook records feeds the route report and the position
    // sample, and both are read only with the logging setting on.
    if (kTracePositionFailure && Diag()) {
        HMODULE user = GetModuleHandleW(L"user32.dll");
        auto api = user ? GetProcAddress(user, "ShellSetWindowPos") : nullptr;
        // The export is a jmp [rip+disp32] thunk into the import table. Its shape is checked;
        // the displacement is not, because it is a distance that changes with every user32 build.
        const unsigned short expected[] = {0xFF,     0x25,     kAnyByte,
                                           kAnyByte, kAnyByte, kAnyByte};
        const auto* thunkEnd =
            api ? reinterpret_cast<const BYTE*>(api) + ARRAYSIZE(expected)
                : nullptr;
        bool sites = EndsWith(thunkEnd, expected, ARRAYSIZE(expected));
        bool hooked = sites && WindhawkUtils::SetFunctionHook(
                                   reinterpret_cast<PositionApi_t>(api),
                                   PositionApi_Hook, &PositionApi_Original);
        Wh_Log(L"POS API ready=%d sites=%d", hooked, sites);
    }
    if (kReleaseMiddleZones) {
        UINT marker = RegisterWindowMessageW(
            L"Windhawk.CustomSnapLayouts.DeferredDrop.024");
        HMODULE user = GetModuleHandleW(L"user32.dll");
        auto dispatch =
            user ? GetProcAddress(user, "DispatchMessageW") : nullptr;
        bool hooked = marker && dispatch &&
                      WindhawkUtils::SetFunctionHook(
                          reinterpret_cast<DropDispatch_t>(dispatch),
                          DropDispatch_Hook, &DropDispatch_Original);
        if (hooked)
            g_dropDispatchMessage = marker;
        Wh_Log(L"RELEASE dispatch ready=%d message=%u", hooked, marker);
    }

    if (HMODULE snapLayoutModule = GetModuleHandleW(L"SnapLayout.dll")) {
        if (!HookSnapLayoutDll(snapLayoutModule, false)) {
            return FALSE;
        }

        return TRUE;
    }

    HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");

    if (!kernelBaseModule) {
        Wh_Log(L"Failed to get kernelbase.dll");

        return FALSE;
    }

    auto pLoadLibraryExW = reinterpret_cast<decltype(&LoadLibraryExW)>(
        GetProcAddress(kernelBaseModule, "LoadLibraryExW"));

    if (!pLoadLibraryExW) {
        Wh_Log(L"Failed to resolve kernelbase!LoadLibraryExW");

        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                        &LoadLibraryExW_Original)) {
        Wh_Log(L"Failed to hook kernelbase!LoadLibraryExW");

        return FALSE;
    }

    Wh_Log(L"SnapLayout.dll isn't loaded yet; waiting for Windows to load it");

    return TRUE;
}

void ExplorerModAfterInit() {
    Wh_Log(L">");
    HandleShellTraceIfLoaded(true);
    g_afterInit = true;
    EnsureObserver();

    HandleSnapLayoutDllIfLoaded(true);
}

void ExplorerModBeforeUninit() {
    StopDropObserver();
    // Re-enable transitions on any window we left in instant-snap mode.
    ClearInstant();
    // Remove the "Edit layouts" menus (and their handlers) before unloading.
    DetachEditEntries();
}

// EDITOR171-BEGIN
// The editor's own process: a copy of explorer.exe with the user's normal rights, started by the
// mod (HOST016). It owns the layout store: one-time migration from the former Layouts161 setting,
// the layout editor window and saving. Explorer only reads the store.
// v0.2.174: designer page (paint grid, native-size preview, undo/redo), list
// undo, close confirmation, neutral list selection colours.
#undef GetCurrentTime
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <shellapi.h>  // CommandLineToArgvW (HOST016)
#include <shobjidl.h>  // SetCurrentProcessExplicitAppUserModelID (editor)

// HOST016-BEGIN
// The editor's process: a copy of explorer.exe with "-tool-mod <id>" on its command line, started
// by the mod in Explorer. The flag and the mutex name are those of Windhawk's tool-mod snippet, so
// Windhawk 2.0 treats the copy as a dedicated host and loads no other mod into it.
namespace host016 {
enum class Role {
    kNone,       // a process the mod has nothing to do in
    kExplorer,   // an explorer.exe that runs the Snap hooks
    kEditor,     // the copy that runs the layout editor
    kOtherTool,  // a tool process of another mod
};
// What this process is, from its executable's name and its command line alone. `open` and `card`
// report "-open <card>", which a right-click adds when it has to start the editor itself.
Role RoleOf(const wchar_t* exeName,
            int argc,
            const wchar_t* const* argv,
            const wchar_t* modId,
            bool* open,
            unsigned* card) {
    *open = false;
    *card = 0;
    for (int i = 1; i < argc; ++i) {
        // The flag Windhawk 2.0's own tool-mod header gives the processes it launches.
        if (wcscmp(argv[i], L"-windhawk-tool-mod") == 0)
            return Role::kOtherTool;
        if (wcscmp(argv[i], L"-tool-mod") != 0)
            continue;
        if (i + 1 >= argc || wcscmp(argv[i + 1], modId) != 0)
            return Role::kOtherTool;
        for (int j = i + 2; j + 1 < argc; ++j) {
            if (wcscmp(argv[j], L"-open") != 0)
                continue;
            // One or two decimal digits: a card number, or 0 for the list.
            const wchar_t* d = argv[j + 1];
            const bool one = d[0] >= L'0' && d[0] <= L'9';
            const bool two = one && d[1] >= L'0' && d[1] <= L'9';
            if (one && (d[1] == 0 || (two && d[2] == 0))) {
                *open = true;
                *card =
                    two ? 10u * unsigned(d[0] - L'0') + unsigned(d[1] - L'0')
                        : unsigned(d[0] - L'0');
            }
            break;
        }
        return Role::kEditor;
    }
    return exeName && _wcsicmp(exeName, L"explorer.exe") == 0 ? Role::kExplorer
                                                              : Role::kNone;
}
constexpr wchar_t kInstanceMutex[] = L"windhawk-tool-mod_" WH_MOD_ID;
// Whether an editor process holds the instance mutex. One at another integrity level cannot be
// opened, and still counts.
bool EditorRunning() {
    if (HANDLE m = OpenMutexW(SYNCHRONIZE, FALSE, kInstanceMutex)) {
        CloseHandle(m);
        return true;
    }
    return GetLastError() == ERROR_ACCESS_DENIED;
}
// Starts the editor process as a copy of this program, the way the tool-mod snippet starts its
// own: through kernelbase's CreateProcessInternalW, the function Windhawk's engine hooks to load
// mods into a new process before it runs. So the copy's entry point is the mod's before
// explorer.exe's own can start. Never from Wh_ModInit: Windhawk 2.0's tool-mod header notes that a
// process started there may start without Windhawk loaded into it.
bool LaunchEditor(bool open, unsigned card) {
    WCHAR path[MAX_PATH];
    switch (GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        case 0:
        case ARRAYSIZE(path):
            Wh_Log(L"HOST016 launch failed: no module path");
            return false;
    }
    WCHAR commandLine[MAX_PATH + 2 +
                      ARRAYSIZE(L" -tool-mod \"" WH_MOD_ID L"\" -open 99")];
    if (open)
        swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\" -open %u", path,
                   WH_MOD_ID, card > 99 ? 0u : card);
    else
        swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", path, WH_MOD_ID);
    HMODULE kernel = GetModuleHandleW(L"kernelbase.dll");
    if (!kernel)
        kernel = GetModuleHandleW(L"kernel32.dll");
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE userToken, LPCWSTR applicationName, LPWSTR commandLine,
        LPSECURITY_ATTRIBUTES processAttributes,
        LPSECURITY_ATTRIBUTES threadAttributes, BOOL inheritHandles,
        DWORD creationFlags, LPVOID environment, LPCWSTR currentDirectory,
        LPSTARTUPINFOW startupInfo, LPPROCESS_INFORMATION processInformation,
        PHANDLE restrictedUserToken);
    const auto create =
        kernel ? reinterpret_cast<CreateProcessInternalW_t>(
                     GetProcAddress(kernel, "CreateProcessInternalW"))
               : nullptr;
    if (!create) {
        Wh_Log(L"HOST016 launch failed: no CreateProcessInternalW");
        return false;
    }
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (!create(nullptr, path, commandLine, nullptr, nullptr, FALSE,
                NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"HOST016 launch failed error=%lu", GetLastError());
        return false;
    }
    // A right-click gave this process the foreground; the editor it starts may take it over.
    if (open)
        AllowSetForegroundWindow(pi.dwProcessId);
    Wh_Log(L"HOST016 launched pid=%lu open=%d card=%u", pi.dwProcessId,
           int(open), card);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}
}  // namespace host016
// HOST016-END

// EDITENTRY175-BEGIN
// Right-clicking a Win+Z layout card opens the editor on that layout (explorer.exe).
// A right-click on a suggested app group is left to Windows.
// The card element comes from the verified SnapLayoutControl binding update
// (UIElementAccessKey_Hook). Only public XAML API is used: a RightTapped handler,
// marked Handled so the picker does not also act on the same click. Up to v0.2.214.6
// this was a ContextFlyout menu; it was removed because a flyout cannot outlive the
// picker it hangs off. Every handler is revoked on the element's own UI thread before
// the mod unloads; if that cannot be confirmed, the module stays loaded instead
// (no handler may outlive its code).
constexpr wchar_t kServiceClass[] = L"WindhawkCustomSnapLayoutsService171";
constexpr UINT kOpenEditor = WM_APP + 0x175;
std::atomic<bool> g_editEntry{false};
namespace entry175 {
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
struct Attached {
    DWORD thread = 0;
    winrt::weak_ref<wux::UIElement> element;
    winrt::event_token rightTap{};  // v0.2.214.7
};
// v0.2.214.6: the veto is GONE. v0.2.214.5 refused the close for a few seconds; the 27 Dec log
// shows both closes refused and the flyout closing at 422 ms regardless, so Cancel(true) is not
// honoured here - the flyout is torn down with its picker, not closed cooperatively. Worse, the
// refusal left a menu the user could not dismiss and zones that would not respond until Explorer
// was restarted. A bug that needs a shell restart is worse than the one being chased.
//
// The v0.2.214.4 note read "closed, not destroyed" from a log where close #1 was refused and #2
// was not. That reading was wrong: #2 was simply allowed through by its own condition. Only a
// run that refuses BOTH distinguishes the two, and this one does.
SRWLOCK lock = SRWLOCK_INIT;
std::vector<Attached> attached;  // guarded by lock
std::atomic<bool> stopping{false};
constexpr size_t kMaxAttached = 256;
// The editor is a copy of this very program (HOST016): its image is ours and its process is not.
bool IsEditorProcess(DWORD pid) {
    if (!pid || pid == GetCurrentProcessId())
        return false;
    WCHAR self[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, self, MAX_PATH);
    if (!n || n >= MAX_PATH)
        return false;
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p)
        return false;
    wchar_t path[MAX_PATH]{};
    DWORD length = MAX_PATH;
    const bool ok = QueryFullProcessImageNameW(p, 0, path, &length) != 0;
    CloseHandle(p);
    return ok && _wcsicmp(path, self) == 0;
}
// Asks the editor process (its message-only service window) to open the editor.
void OpenEditor(unsigned card) {
    const HWND w = FindWindowExW(HWND_MESSAGE, nullptr, kServiceClass, nullptr);
    if (!w) {
        // No editor in this session: it was ended in Task Manager, or never started. Start one,
        // and have it open on this card by itself.
        const bool launched = host016::LaunchEditor(true, card);
        Wh_Log(L"EDITENTRY175 open found=0 launched=%d card=%u", int(launched),
               card);
        return;
    }
    DWORD pid = 0;
    if (w)
        GetWindowThreadProcessId(w, &pid);
    const bool editor = pid && IsEditorProcess(pid);
    // The menu click gives Explorer the foreground; pass that right on (documented API).
    if (editor)
        AllowSetForegroundWindow(pid);
    // The card travels as wParam; 0 means "just open the list", which is what every other
    // caller wants.
    const bool posted = editor && PostMessageW(w, kOpenEditor, WPARAM(card), 0);
    Wh_Log(L"EDITENTRY175 open found=%d editor=%d posted=%d card=%u",
           int(w != nullptr), int(editor), int(posted), card);
}
// Which of our rows a right-clicked card stands for. Windows numbers the picker's cards itself:
// first the suggested app groups, then every entry of the layout vector in order, so a layout's
// own position is its number less the groups in front of it. The arithmetic is kept apart from
// the XAML lookup below so it can be tested on its own.
struct CardContext {
    // The click landed inside a suggested app group.
    bool group = false;
    // The card is in the Win+Z picker, not on the Snap Bar.
    bool picker = false;
    // Suggested groups in that picker, or -1 if they could not be counted.
    int groups = -1;
};
// Not one of the layouts at all: Windows keeps the click.
constexpr int kNotOurs = -1;
int CardFromNumber(unsigned number, const CardContext& c) {
    if (c.group)
        return kNotOurs;
    // 0 opens the editor on its list. That is the answer whenever the card cannot be named with
    // certainty: no number, a host other than the picker, groups that could not be counted, or a
    // number the groups already account for.
    if (!c.picker || c.groups < 0 || number <= unsigned(c.groups))
        return 0;
    return int(number - unsigned(c.groups));
}
// Class name of anything XAML hands back, or "?" when it will not say. Asking may fail for
// some of the framework's own elements, and one refusal must not end the whole lookup: build
// 15.1 let it, and every right-click came back as "not in a picker".
std::wstring NameOf(const winrt::Windows::Foundation::IInspectable& o) {
    try {
        return std::wstring(winrt::get_class_name(o));
    } catch (...) {
        return L"?";
    }
}
// Looks the clicked card up where it is drawn, using public XAML calls only. VisualTreeHelper
// walks up from the card to the first ItemsControl, the list it sits in. That list is the
// picker's when its ItemsSource is the very collection the picker's get_LayoutsAndSuggestions
// handed out in this load (g_layoutsAndSuggestionsVector, compared as a pointer, never used), or
// when the walk passes SnapLayout.SnapLayoutPickerControl. The runtime class names SnapLayout.dll
// reports for its types (in every build from September 2025 to December 2026) tell a suggested
// group from a layout, both for the clicked card and for each item counted. Anything unexpected
// leaves `groups` at -1, and the click then opens the list rather than a layout. `trail` records
// the walk for the log, so a failure says where it happened.
CardContext ContextOf(const winrt::Windows::Foundation::IInspectable& sender,
                      std::wstring& trail) {
    CardContext c;
    wuxc::ItemsControl list{nullptr};
    std::vector<wux::DependencyObject>
        below;  // the card's ancestors inside the list
    auto node = sender.try_as<wux::DependencyObject>();
    // The list is about a dozen levels up. 64 is a bound, not an expectation.
    for (int depth = 0; node && depth < 64; ++depth) {
        std::wstring name = NameOf(node);
        if (name == L"SnapLayout.WindowGroupSuggestionControl")
            c.group = true;
        else if (name == L"SnapLayout.SnapLayoutPickerControl")
            c.picker = true;
        constexpr wchar_t kXaml[] = L"Windows.UI.Xaml.Controls.";
        if (name.rfind(kXaml, 0) == 0)
            name.erase(0, ARRAYSIZE(kXaml) - 1);
        if (trail.size() < 600)
            trail += (trail.empty() ? L"" : L"<") + name;
        if (c.picker)
            break;
        if (!list) {
            list = node.try_as<wuxc::ItemsControl>();
            if (!list)
                below.push_back(node);
        }
        try {
            node = wux::Media::VisualTreeHelper::GetParent(node);
        } catch (...) {
            trail += L"<!";
            break;
        }
    }
    if (!list)
        return c;
    try {
        const auto source =
            list.ItemsSource()
                .try_as<winrt::Windows::Foundation::Collections::IVector<
                    winrt::Windows::Foundation::IInspectable>>();
        if (source && winrt::get_abi(source) == g_layoutsAndSuggestionsVector)
            c.picker = true;
    } catch (...) {
    }
    if (!c.picker)
        return c;
    const auto items = list.Items();
    // The clicked card's own item: the first ancestor the list knows as a container.
    for (const auto& a : below) {
        int index = -1;
        try {
            index = list.IndexFromContainer(a);
        } catch (...) {
        }
        if (index >= 0) {
            if (NameOf(items.GetAt(uint32_t(index))) ==
                L"SnapLayout.WindowGroupSuggestionViewModel")
                c.group = true;
            break;
        }
    }
    if (c.group)
        return c;
    // The picker's list holds suggested groups and layouts and nothing else. Anything else in it
    // means this is not the list the numbers were given out from.
    unsigned groups = 0;
    for (uint32_t i = 0, n = items.Size(); i < n; ++i) {
        const auto item = items.GetAt(i);
        if (!item)
            return c;
        const auto name = NameOf(item);
        if (name == L"SnapLayout.WindowGroupSuggestionViewModel")
            ++groups;
        else if (name != L"SnapLayout.SnapLayoutViewModel")
            return c;
    }
    c.groups = int(groups);
    return c;
}
// Right-click on a card: opens the editor on the layout the card stands for.
void RightTap(unsigned number,
              const winrt::Windows::Foundation::IInspectable& sender,
              const wux::Input::RightTappedRoutedEventArgs& a) {
    // Nothing may leave a XAML handler in Explorer as an exception.
    try {
        CardContext c;
        std::wstring trail;
        try {
            c = ContextOf(sender, trail);
        } catch (...) {
            trail += L" (threw)";
        }
        const int result = CardFromNumber(number, c);
        Wh_Log(
            L"EDITENTRY015 right-tap number=%u groups=%d picker=%d group=%d card=%d",
            number, c.groups, int(c.picker), int(c.group), result);
        Wh_Log(L"EDITENTRY0152 walk %s", trail.c_str());
        // A suggested app group is Windows' card, so the click stays Windows' too.
        if (result == kNotOurs)
            return;
        // Handled, so the picker does not also act on the same right-click.
        a.Handled(true);
        const unsigned card = unsigned(result);
        OpenEditor(card);
    } catch (...) {
    }
}
// Drops entries of this thread whose element is gone (call on that thread).
void PruneLocked(DWORD thread) {
    attached.erase(std::remove_if(attached.begin(), attached.end(),
                                  [thread](const Attached& a) {
                                      return a.thread == thread &&
                                             !a.element.get();
                                  }),
                   attached.end());
}
// Removes this thread's menus and handlers. Runs on the elements' UI thread.
void DetachThread() {
    const DWORD thread = GetCurrentThreadId();
    std::vector<Attached> mine;
    AcquireSRWLockExclusive(&lock);
    for (auto it = attached.begin(); it != attached.end();) {
        if (it->thread == thread) {
            mine.push_back(std::move(*it));
            it = attached.erase(it);
        } else
            ++it;
    }
    ReleaseSRWLockExclusive(&lock);
    for (auto& a : mine) {
        try {
            if (auto element = a.element.get())
                element.RightTapped(a.rightTap);
        } catch (...) {
        }
    }
}
UINT RunMessage() {
    static const UINT message =
        RegisterWindowMessageW(L"WindhawkCustomSnapLayouts_Run175");
    return message;
}
LRESULT CALLBACK RunHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const auto* m = reinterpret_cast<const CWPSTRUCT*>(lp);
        if (m->message == RunMessage() && m->wParam == 0x175 &&
            m->lParam == 0x175)
            DetachThread();
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
// Runs DetachThread on the given thread through one of its windows. Returns
// false if this could not be confirmed.
bool DetachOn(DWORD thread) {
    if (thread == GetCurrentThreadId()) {
        DetachThread();
        return true;
    }
    HWND window = nullptr;
    EnumThreadWindows(
        thread,
        [](HWND h, LPARAM out) -> BOOL {
            *reinterpret_cast<HWND*>(out) = h;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&window));
    // A thread with no windows left has nothing to revoke on it: the XAML
    // elements went when the thread's windows did. That is done, not failed.
    if (!window)
        return true;
    if (!RunMessage())
        return false;
    const HHOOK hook =
        SetWindowsHookExW(WH_CALLWNDPROC, RunHook, nullptr, thread);
    if (!hook)
        return false;
    // A blocking send, not a timeout. The 3-second timeout here used to expire
    // on a busy UI thread, leaving the handlers attached; the module was then
    // pinned so that nothing could call into it after unload. But a pinned
    // module is never unloaded at all, and the next enable or update loads a
    // second copy beside it. Letting the send complete is what makes the revoke
    // reliable, and with that neither the timeout nor the pin is needed.
    SendMessageW(window, RunMessage(), 0x175, 0x175);
    UnhookWindowsHookEx(hook);
    AcquireSRWLockShared(&lock);
    bool left = false;
    for (const auto& a : attached)
        left = left || a.thread == thread;
    ReleaseSRWLockShared(&lock);
    return !left;
}
}  // namespace entry175
void AttachEditEntry(void* holder, unsigned number) {
    using namespace entry175;
    if (!holder || stopping.load())
        return;
    try {
        // holder is the winrt::UIElement the native binding passes to AccessKey.
        const auto& element = *static_cast<const wux::UIElement*>(holder);
        if (!element)
            return;
        const DWORD thread = GetCurrentThreadId();
        AcquireSRWLockExclusive(&lock);
        PruneLocked(thread);
        // v0.2.214.7: the "already attached" test used to be `element.ContextFlyout()`, which
        // the element itself carried. With no flyout the record is ours to keep, so ask our own
        // list - and it must be asked under the same lock that guards it.
        bool already = false;
        for (const auto& a : attached)
            if (auto e = a.element.get())
                already = already || e == element;
        const bool full = attached.size() >= kMaxAttached;
        ReleaseSRWLockExclusive(&lock);
        if (already || full)
            return;
        // v0.2.214.7: no menu. Three attempts to keep a MenuFlyout alive long enough to click
        // failed, and the mechanism is settled: the flyout is torn down with the picker it hangs
        // off, and Cancel(true) on its Closing is not honoured. Refusing the close left a popup
        // the user could not dismiss without restarting Explorer. Right-click now opens the
        // editor directly - nothing to dismiss, nothing to outlive its host.
        //
        // The cost is discoverability: nothing on screen says the gesture exists, so the readme
        // has to. Win+Shift+Z and the Windhawk settings page remain the other ways in.
        Attached entry;
        entry.thread = thread;
        entry.element = winrt::make_weak(element);
        // Which row the card stands for is worked out on the click, not here: the suggested
        // groups that push the numbers along can only be counted once the picker is on screen.
        entry.rightTap =
            element.RightTapped([number](const auto& sender, const auto& a) {
                RightTap(number, sender, a);
            });
        AcquireSRWLockExclusive(&lock);
        // Recheck under the lock: DetachEditEntries may have started.
        const bool add = !stopping.load();
        if (add)
            attached.push_back(entry);
        const size_t count = attached.size();
        ReleaseSRWLockExclusive(&lock);
        if (!add) {
            element.RightTapped(entry.rightTap);
            return;
        }
        WCSL_TRACE(L"EDITENTRY175 attached thread=%lu tracked=%zu", thread,
                   count);  // once per card per Win+Z open (build 19)
    } catch (...) {
    }
}
bool DetachEditEntries() {
    using namespace entry175;
    AcquireSRWLockExclusive(&lock);
    stopping = true;
    std::vector<DWORD> threads;
    for (const auto& a : attached)
        if (std::find(threads.begin(), threads.end(), a.thread) ==
            threads.end())
            threads.push_back(a.thread);
    ReleaseSRWLockExclusive(&lock);
    bool ok = true;
    for (DWORD t : threads)
        ok = DetachOn(t) && ok;
    // No pin on failure. Pinning kept the module loaded so that a handler which
    // had not been revoked could not call into unloaded code, but Windhawk
    // unloads a mod with one FreeLibrary right after uninit, and a pinned module
    // never goes: the next enable or update loads a second copy beside the first.
    // The revoke is made reliable instead - a thread with no windows counts as
    // done, and the send that carries the revoke blocks rather than timing out.
    Wh_Log(L"EDITENTRY175 detach threads=%zu complete=%d", threads.size(),
           int(ok));
    return ok;
}
// EDITENTRY175-END

namespace editor171 {
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::UI::Color;

constexpr UINT kHotkeyId = 0x171;
// Asks the editor thread to register the shortcut again after a settings change.
constexpr UINT kHotkeyReload = WM_APP + 0x176;
constexpr wchar_t kWindowClass[] = L"WindhawkCustomSnapLayoutsEditor171";
constexpr const wchar_t* kMessageClass =
    kServiceClass;  // also found by Explorer (Edit layouts)
constexpr double kToggleColumn =
    132;  // fits "Disabled" beside the switch at 100% text size
constexpr size_t kUndoDepth = 100;
constexpr UINT kCloseMessage =
    WM_APP + 0x171;  // closes the window outside XAML callbacks

struct Row {
    int id = 0;
    Entry171 entry;
    wuxc::Grid element{nullptr};
    wuxc::TextBlock name{nullptr};
    wuxc::TextBlock status{nullptr};
    wuxc::Canvas preview{nullptr};
    wuxc::ToggleSwitch toggle{nullptr};
    wuxc::StackPanel text{nullptr};
    // Kept so each control can be NAMED for a screen reader after the
    // row's layout text is known. A tooltip is not an accessible name.
    wuxc::Button edit{nullptr};
    wuxc::Button remove{nullptr};
};

struct Designer {
    bool active = false;
    int rowId = -1;         // -1: new layout
    std::wstring original;  // text when the designer opened
    Cells171 cells;
    std::vector<Cells171> undo, redo;
    bool dragging = false;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    bool syncing = false;  // suppresses echo while code updates the controls
    // drawing transform of the last DrawDesign(): origin, cell and screen size
    double ox = 0, oy = 0, cw = 1, ch = 1, sw = 1, sh = 1;
    // v0.2.179 divider drag: dividers of the drawn cells, the one under the
    // pointer, and while dragging the cells before the drag and the preview.
    std::vector<Divider179> dividers;
    int hover = -1;
    bool moving = false;
    Divider179 divider;
    Cells171 base, preview;
    int units = 0;
};

struct State {
    HWND messageWindow = nullptr;
    HWND window = nullptr;
    HWND island = nullptr;
    wux::Hosting::WindowsXamlManager manager{nullptr};
    wux::Hosting::DesktopWindowXamlSource source{nullptr};
    winrt::com_ptr<IDesktopWindowXamlSourceNative2> native;
    wux::FrameworkElement root{nullptr};
    wuxc::Grid listPage{nullptr}, designPage{nullptr};
    // v0.2.180 compact mode: hidden when the window is short (small snap zones)
    wuxc::Grid rootGrid{nullptr};
    wuxc::TextBlock listTitle{nullptr}, listHint{nullptr}, designHint{nullptr},
        compatWarning{nullptr};
    bool compact = false;
    // v0.2.181 narrow mode: Import, Export and Restore defaults move into More
    wuxc::Button moreButton{nullptr}, closeButton{nullptr}, newButton{nullptr};
    std::vector<wuxc::Button> overflow;
    bool narrow = false;
    // v0.2.186: footer level (0 all buttons; 1 New layout, More, Save, Close),
    // the width the full left group needs (from its last full layout), and
    // whether the row text column is hidden.
    wuxc::Grid footer{nullptr};
    wuxc::StackPanel footerLeft{nullptr};
    int footerLevel = 0;
    double leftFull = 0;
    bool tiny = false;
    // v0.2.182: invisible keyboard focus target of the list page (no row highlighted at start)
    wuxc::ContentControl focusSink{nullptr};
    // v0.2.183: the open save prompt, so a theme change restyles it
    wuxc::ContentDialog dialog{nullptr};
    wuxc::ListView list{nullptr};
    wuxc::TextBlock status{nullptr};
    wuxc::Button save{nullptr}, undo{nullptr};
    winrt::Windows::Foundation::Collections::IObservableVector<IInspectable>
        items{nullptr};
    // designer controls
    wuxc::TextBlock designTitle{nullptr}, designStatus{nullptr};
    wuxc::ComboBox columns{nullptr}, rows{nullptr};
    wuxc::TextBox designText{nullptr};
    wuxc::Border canvasHost{nullptr};
    wuxc::Canvas paint{nullptr};
    wuxc::Button done{nullptr}, designUndo{nullptr}, designRedo{nullptr};
    std::vector<Row> rowsData;
    std::vector<Entries> history;
    Designer d;
    int nextId = 1;
    bool dirty = false;
    bool dark = false;
    bool fitted = false;
    unsigned fitPass = 0;
    // v0.2.214: the reveal waits for XAML to actually draw, not just to lay out.
    winrt::event_token renderToken{};
    unsigned renderTicks = 0;
    bool restoring = false;  // list rebuilt by undo, import or defaults
    bool closing = false;    // a close confirmation is open
    HBRUSH backgroundBrush = nullptr;
    Color accent{255, 0, 120, 212};
    RECT work{0, 0, 1920, 1032};
};
// Build 19.4: never destroyed. The editor process always ends with ExitProcess, and by then the
// UI thread that owns the XAML objects in here is gone; releasing them from the exiting thread
// can crash or hang on the way out. The process is ending, so nothing needs to be freed.
// https://github.com/ramensoftware/windhawk/wiki/Global-objects-and-process-shutdown
[[clang::no_destroy]] State g;

// ---- store access -------------------------------------------------------
bool ReadStore(Entries& out) {
    std::wstring buffer(8192, L'\0');
    const size_t n =
        Wh_GetStringValue(L"Store171", buffer.data(), buffer.size());
    if (!n)
        return false;
    buffer.resize(wcsnlen(buffer.c_str(), buffer.size()));
    return Deserialize(buffer, out);
}
bool WriteStore(const Entries& entries, std::wstring& error) {
    const std::wstring text = Serialize(entries);
    Entries check;
    if (!Deserialize(text, check) || check.size() != entries.size()) {
        error = L"internal format check failed";
        return false;
    }
    Entries previous;
    if (ReadStore(previous) &&
        !Wh_SetStringValue(L"StoreLKG171", Serialize(previous).c_str())) {
        error = L"could not keep the previous layouts as a backup";
        return false;
    }
    if (!Wh_SetStringValue(L"Store171", text.c_str())) {
        error = L"Windhawk refused to store the layouts";
        return false;
    }
    const int gen = Wh_GetIntValue(L"StoreGen171", 0) + 1;
    if (!Wh_SetIntValue(L"StoreGen171", gen)) {
        error = L"stored, but the change counter could not be updated";
        return false;
    }
    Wh_Log(L"STORE171 saved entries=%zu gen=%d", entries.size(), gen);
    return true;
}
// v0.2.208: append the built-ins once, then never again - the user may delete any of them and
// must not find them back. Enabled only while the active count stays within kActive, so a store
// that is already full gains them disabled rather than having one of the user's own turned off.
// Returns false if anything went wrong, and the caller then leaves Windows' own built-ins visible
// rather than hiding layouts the user has no replacement for.
bool SeedBuiltIns() {
    if (Wh_GetIntValue(L"BuiltInsSeeded", 0)) {
        Wh_Log(L"SEED208 already=1");
        return true;
    }
    Entries entries;
    if (!ReadStore(entries)) {
        Wh_Log(L"SEED208 seeded=0 reason=no-store");
        return false;
    }
    unsigned active = 0;
    for (const auto& e : entries)
        if (e.enabled)
            ++active;
    unsigned added = 0, enabled = 0;
    for (auto text : kBuiltInLayouts) {
        const std::wstring want = text;
        if (!TextAllowed(want))
            continue;
        // Exact text match. An equivalent layout the user wrote differently is theirs to keep;
        // the point is not to add the same entry twice, not to police the list.
        bool present = false;
        for (const auto& e : entries)
            if (e.text == want) {
                present = true;
                break;
            }
        if (present)
            continue;
        if (entries.size() >= kStoreEntries) {
            Wh_Log(L"SEED208 stopped=full");
            break;
        }
        const bool on = active < kActive;
        entries.push_back({want, on});
        if (on) {
            ++active;
            ++enabled;
        }
        ++added;
    }
    std::wstring error;
    if (added && !WriteStore(entries, error)) {
        Wh_Log(L"SEED208 seeded=0 reason=write");
        return false;
    }
    Wh_SetIntValue(L"BuiltInsSeeded", 1);
    // Explorer learns that the built-ins are in the list by re-reading the store, which it only
    // does when the generation moves. WriteStore moved it above; when nothing was added it did
    // not run, so move it here instead - otherwise Windows' own built-ins would stay visible
    // until the user's next edit.
    if (!added)
        Wh_SetIntValue(L"StoreGen171", Wh_GetIntValue(L"StoreGen171", 0) + 1);
    Wh_Log(L"SEED208 seeded=1 added=%u enabled=%u active=%u entries=%zu", added,
           enabled, active, entries.size());
    return true;
}
// v0.2.209: the showcase, seeded once and always with its switch off. Separate from the built-in
// seed above and from its flag, so a user who already took the v0.2.208 seed still gets these, and
// so a failure here can never affect whether Windows' own built-ins stay visible. Nothing here is
// ever enabled by the mod - the picker's contents stay the user's decision.
bool SeedShowcase() {
    if (Wh_GetIntValue(L"ShowcaseSeeded", 0)) {
        Wh_Log(L"SEED209 already=1");
        return true;
    }
    Entries entries;
    if (!ReadStore(entries)) {
        Wh_Log(L"SEED209 seeded=0 reason=no-store");
        return false;
    }
    unsigned added = 0;
    for (auto text : kShowcaseLayouts) {
        const std::wstring want = text;
        if (!TextAllowed(want))
            continue;
        bool present = false;
        for (const auto& e : entries)
            if (e.text == want) {
                present = true;
                break;
            }
        if (present)
            continue;
        if (entries.size() >= kStoreEntries) {
            Wh_Log(L"SEED209 stopped=full");
            break;
        }
        entries.push_back({want, false});
        ++added;
    }
    std::wstring error;
    if (added && !WriteStore(entries, error)) {
        Wh_Log(L"SEED209 seeded=0 reason=write");
        return false;
    }
    Wh_SetIntValue(L"ShowcaseSeeded", 1);
    Wh_Log(L"SEED209 seeded=1 added=%u entries=%zu", added, entries.size());
    return true;
}
// One-time migration. The former Layouts161 setting is no longer declared, but
// Windhawk keeps stored values, so existing lists are carried over verbatim.
void Migrate() {
    Entries existing;
    if (ReadStore(existing)) {
        Wh_Log(L"MIGRATE171 store present entries=%zu", existing.size());
        return;
    }
    std::wstring raw(8192, L'\0');
    if (Wh_GetStringValue(L"Store171", raw.data(), raw.size())) {
        Wh_Log(L"MIGRATE171 store unreadable, keeping it as StoreDamaged171");
        Wh_SetStringValue(L"StoreDamaged171", raw.c_str());
        Entries lkg;
        std::wstring b(8192, L'\0');
        if (Wh_GetStringValue(L"StoreLKG171", b.data(), b.size())) {
            b.resize(wcsnlen(b.c_str(), b.size()));
            if (Deserialize(b, lkg)) {
                std::wstring error;
                Wh_Log(L"MIGRATE171 restored last-known-good ok=%d",
                       int(WriteStore(lkg, error)));
                return;
            }
        }
    }
    // v0.2.220: the Layouts161[] import is gone. It carried layouts over from a pre-v171
    // settings array, and the mod has never been released, so no installation has one.
    Entries entries = Defaults171();
    std::wstring error;
    const bool ok = WriteStore(entries, error);
    Wh_Log(L"MIGRATE171 source=defaults entries=%zu ok=%d %ls", entries.size(),
           int(ok), error.c_str());
}

// ---- colours -------------------------------------------------------------
bool SystemDark() {
    DWORD value = 1, size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) != ERROR_SUCCESS)
        return false;
    return value == 0;
}
wux::Media::SolidColorBrush Brush(Color c) {
    return wux::Media::SolidColorBrush(c);
}
Color WithAlpha(Color c, uint8_t a) {
    c.A = a;
    return c;
}
// Windows 11 surface colours (Fluent solid background base, card fill and card
// stroke, composited over the base), so the editor matches native pages.
Color BaseColor() {
    return g.dark ? Color{255, 0x20, 0x20, 0x20} : Color{255, 0xF3, 0xF3, 0xF3};
}
Color CardColor() {
    return g.dark ? Color{255, 0x2B, 0x2B, 0x2B} : Color{255, 0xFB, 0xFB, 0xFB};
}
Color StrokeColor() {
    return g.dark ? Color{255, 0x1C, 0x1C, 0x1C} : Color{255, 0xE5, 0xE5, 0xE5};
}
Color TextColor() {
    return g.dark ? Color{255, 0xFF, 0xFF, 0xFF} : Color{255, 0x1A, 0x1A, 0x1A};
}
Color SubtleText() {
    return g.dark ? Color{255, 0xC5, 0xC5, 0xC5} : Color{255, 0x5C, 0x5C, 0x5C};
}
Color ErrorColor() {
    return g.dark ? Color{255, 0xFF, 0x99, 0xA4} : Color{255, 0xC4, 0x2B, 0x1C};
}
// v0.2.213: amber, for a layout that saves but will not behave as drawn. Distinct from the
// red above, which means the design cannot be saved at all.
Color WarningColor() {
    return g.dark ? Color{255, 0xFC, 0xD3, 0x4D} : Color{255, 0x9D, 0x5D, 0x00};
}
Color GridLine() {
    return g.dark ? Color{60, 0xFF, 0xFF, 0xFF} : Color{50, 0, 0, 0};
}

// v0.2.213: the warnings a valid layout can carry, in one place so the list and the designer
// cannot drift apart. Empty means nothing to say. Order matters: a layout that will not work
// properly is reported ahead of one that merely skips the Snap Bar, because there is one line.
std::wstring LayoutWarning(const Grid153& grid) {
    if (!grid.valid)
        return {};
    if (ZoneTooShort(grid))
        return L"a zone is under a sixth of the screen high, so Snap Assist can't activate";
    if (grid.count > kBarCapacity)
        return L"not on the Snap Bar (more than nine zones)";
    if (BarRowCrowded(grid))
        return L"not on the Snap Bar (more than four zones side by side)";
    return {};
}
// ---- list helpers ----------------------------------------------------------
std::wstring Describe(const RowState& r, const std::wstring& text) {
    switch (r.state) {
        case Row171::Used: {
            // v0.2.221.7: the card number only. Naming the surfaces on every active row was
            // both repetitive and wrong - it said "Win+Z and maximize hover" while the card is
            // on the Snap Bar too, and the list header already says where the order applies.
            // A warning still follows, which is the one case the line has something to add.
            const std::wstring warning = LayoutWarning(Parse(text.c_str()));
            return L"Card " + std::to_wstring(r.card) +
                   (warning.empty() ? std::wstring() : L"; " + warning);
        }
        case Row171::Disabled:
            return L"Disabled";
        case Row171::Invalid:
            return L"Not a valid layout: use 1 to 9, then A to G, as rectangles, rows separated by /";
        case Row171::Blank:
            return L"Empty";
        case Row171::Duplicate:
            return L"Same shape as card " + std::to_wstring(r.card) +
                   L", not shown";
        case Row171::Unused:
            return L"Not shown: " + std::to_wstring(kActive) +
                   L" layouts are already active";
    }
    return L"";
}
Row* Find(int id) {
    for (auto& r : g.rowsData)
        if (r.id == id)
            return &r;
    return nullptr;
}
Entries CurrentEntries() {
    Entries out;
    if (!g.items)
        return out;
    for (const auto& item : g.items) {
        const auto el = item.try_as<wux::FrameworkElement>();
        if (!el)
            continue;
        if (auto r = Find(winrt::unbox_value_or<int>(el.Tag(), 0)))
            out.push_back(r->entry);
    }
    return out;
}
int IndexOf(int id) {
    int i = 0;
    for (const auto& item : g.items) {
        const auto el = item.try_as<wux::FrameworkElement>();
        if (el && winrt::unbox_value_or<int>(el.Tag(), 0) == id)
            return i;
        ++i;
    }
    return -1;
}
int FirstDuplicate(const Entries& entries) {
    for (size_t i = 0; i < entries.size(); ++i)
        if (DuplicateOf(entries, entries[i].text, i) >= 0)
            return int(i);
    return -1;
}
void DrawPreview(Row& row) {
    row.preview.Children().Clear();
    // v0.2.221.6: the designer has always drawn at the monitor's work-area ratio; these list
    // thumbnails were a fixed 96x30, which reads as a 32:9 screen whatever the user actually
    // has. Fit the real ratio INSIDE that box rather than resizing the box, so row height,
    // FitToRows, narrow mode and every width constant are untouched. A work area the editor
    // could not read falls back to the old box instead of dividing by zero.
    constexpr double kBoxW = 96, kBoxH = 30;
    const double screenW = double(g.work.right - g.work.left),
                 screenH = double(g.work.bottom - g.work.top);
    const bool ratioKnown = screenW >= 1 && screenH >= 1;
    const double scale =
        ratioKnown ? std::min(kBoxW / screenW, kBoxH / screenH) : 0.0;
    const bool usable =
        ratioKnown && screenW * scale >= 8.0 && screenH * scale >= 8.0;
    const double W = usable ? screenW * scale : kBoxW,
                 H = usable ? screenH * scale : kBoxH;
    const double ox = (kBoxW - W) / 2, oy = (kBoxH - H) / 2;
    const Grid153 grid = Parse(row.entry.text.c_str());
    const auto fill = Brush(WithAlpha(g.accent, row.entry.enabled ? 72 : 28));
    const auto stroke =
        Brush(WithAlpha(g.accent, row.entry.enabled ? 255 : 110));
    if (!grid.valid) {
        wux::Shapes::Rectangle r;
        r.Width(W);
        r.Height(H);
        r.RadiusX(3);
        r.RadiusY(3);
        r.Stroke(Brush(ErrorColor()));
        r.StrokeThickness(1);
        wux::Media::DoubleCollection dash;
        dash.Append(3);
        dash.Append(2);
        r.StrokeDashArray(dash);
        wuxc::Canvas::SetLeft(r, ox);
        wuxc::Canvas::SetTop(r, oy);
        row.preview.Children().Append(r);
        return;
    }
    for (unsigned i = 0; i < grid.count; ++i) {
        const auto& z = grid.zones[i];
        wux::Shapes::Rectangle r;
        const double x = ox + W * z.column / grid.columns,
                     y = oy + H * z.row / grid.rows;
        r.Width(std::max(1.0, W * z.columnSpan / grid.columns - 2));
        r.Height(std::max(1.0, H * z.rowSpan / grid.rows - 2));
        r.RadiusX(2);
        r.RadiusY(2);
        r.Fill(fill);
        r.Stroke(stroke);
        r.StrokeThickness(1);
        wuxc::Canvas::SetLeft(r, x + 1);
        wuxc::Canvas::SetTop(r, y + 1);
        row.preview.Children().Append(r);
    }
}
void SetStatus(const std::wstring& text, bool error = false) {
    if (!g.status)
        return;
    g.status.Text(text);
    if (error)
        g.status.Foreground(Brush(ErrorColor()));
    else
        g.status.ClearValue(wuxc::TextBlock::ForegroundProperty());
}
void UpdateUndoButton() {
    if (g.undo)
        g.undo.IsEnabled(!g.history.empty());
}
void MarkDirty(bool dirty = true) {
    g.dirty = dirty;
    if (g.save)
        g.save.IsEnabled(dirty);
    if (g.window)
        SetWindowTextW(g.window, dirty ? L"Snap layouts \x2022 unsaved changes"
                                       : L"Snap layouts");
}
// Records the list before a change, for Undo.
void Snapshot() {
    g.history.push_back(CurrentEntries());
    if (g.history.size() > kUndoDepth)
        g.history.erase(g.history.begin());
    UpdateUndoButton();
}
// v0.2.216: Explorer verified this Windows build and wrote the result to the store; this
// process only reports it. Capabilities that have not been checked are silent - SnapLayout.dll
// loads on first use, so before the user has opened Win+Z once there is nothing to say.
std::wstring CompatText() {
    const unsigned word = unsigned(Wh_GetIntValue(L"Compat216", 0));
    const unsigned caps = word & 0xFFFFu, checked = (word >> 16) & 0xFFFFu;
    const unsigned missing = checked & ~caps & kCapAll;
    if (!missing)
        return L"";
    // Core first and on its own: it means the mod is injecting nothing at all, which is a
    // different message from "one feature is unavailable".
    if (missing & kCapCore)
        return L"This mod does not recognise your Windows build, so it has switched itself "
               L"off rather than half work. Snapping behaves as it does without the mod. Your "
               L"layouts are safe here and will come back when a supported build is installed.";
    // The drop observer is not a property of the Windows build. Its two low-level hooks are
    // refused at runtime - security software is the usual reason - and losing them takes the
    // Snap Bar with it, because a card that cannot finish its drop is not offered at all. So it
    // gets its own sentence rather than being listed among build-version limitations.
    std::wstring text;
    if (missing & kCapDropObserver)
        text =
            L"Windows would not let this mod watch for a mouse release, so dragging onto the "
            L"Snap Bar is unavailable and the bar shows only Windows' own layouts. Security "
            L"software can cause this. Win+Z, the maximize hover and the editor are unaffected.";
    std::wstring names;
    for (unsigned bit = 1; bit <= kCapAll; bit <<= 1)
        if ((missing & bit) && bit != kCapDropObserver) {
            if (!names.empty())
                names += L", ";
            names += CapName(bit);
        }
    if (!names.empty()) {
        if (!text.empty())
            text += L" ";
        text +=
            L"Some features are unavailable on your Windows build and have switched "
            L"themselves off: " +
            names + L". Everything else works normally.";
    }
    return text;
}
void UpdateCompatWarning() {
    if (!g.compatWarning)
        return;
    const std::wstring text = CompatText();
    g.compatWarning.Text(text);
    g.compatWarning.Foreground(Brush(WarningColor()));
    g.compatWarning.Visibility(text.empty() ? wux::Visibility::Collapsed
                                            : wux::Visibility::Visible);
}
void Refresh() {
    UpdateCompatWarning();
    std::vector<RowState> states;
    const auto entries = CurrentEntries();
    Select(entries, &states);
    size_t i = 0;
    for (const auto& item : g.items) {
        const auto el = item.try_as<wux::FrameworkElement>();
        if (!el)
            continue;
        if (auto r = Find(winrt::unbox_value_or<int>(el.Tag(), 0));
            r && i < states.size()) {
            r->name.Text(r->entry.text.empty() ? L"(empty)" : r->entry.text);
            // Narrow windows hide the text column; the preview then names the layout.
            wuxc::ToolTipService::SetToolTip(
                r->preview,
                winrt::box_value(r->entry.text.empty() ? L"(empty)"
                                                       : r->entry.text));
            const int dup = DuplicateOf(entries, entries[i].text, i);
            if (dup >= 0 && size_t(dup) < i) {
                r->status.Text(L"Same layout as " + entries[dup].text +
                               L" above. Change or remove one of them.");
                r->status.Foreground(Brush(ErrorColor()));
                r->status.Opacity(1);
            } else {
                r->status.Text(Describe(states[i], entries[i].text));
                r->status.ClearValue(wuxc::TextBlock::ForegroundProperty());
                r->status.Opacity(states[i].state == Row171::Used ? 0.75
                                                                  : 0.95);
            }
            // v0.2.214.2: a row past the active limit cannot be shown whatever its switch says,
            // so the switch is disabled rather than left looking like it still decides something.
            // Row171::Unused is set only by `list.count>=kActive`, so this is exactly that case.
            if (r->toggle)
                r->toggle.IsEnabled(states[i].state != Row171::Unused);
            // The pencil and the bin carry tooltips, which a screen
            // reader does not read, and the switch said only "Enabled" in a list where every row
            // says that. Each control now names the layout it belongs to, so Narrator announces
            // "Design layout 12/34" rather than "button".
            {
                const std::wstring which = entries[i].text.empty()
                                               ? L"this empty row"
                                               : entries[i].text;
                if (r->edit)
                    wux::Automation::AutomationProperties::SetName(
                        r->edit, L"Design layout " + which);
                if (r->remove)
                    wux::Automation::AutomationProperties::SetName(
                        r->remove, L"Remove layout " + which);
                if (r->toggle)
                    wux::Automation::AutomationProperties::SetName(
                        r->toggle, L"Show layout " + which);
                wux::Automation::AutomationProperties::SetName(
                    r->preview, L"Layout " + which);
            }
            DrawPreview(*r);
        }
        ++i;
    }
}
void RemoveRow(int id);
void OpenDesigner(int rowId);
// Narrow windows drop the switch's "Enabled"/"Disabled" text (the status line
// says the same), so the layout text keeps room. Every row uses the same widths.
constexpr double kToggleNarrow = 56;
void NarrowRow(Row& row, bool narrow) {
    if (!row.toggle || !row.element)
        return;
    const double width = narrow ? kToggleNarrow : kToggleColumn;
    row.toggle.OnContent(narrow ? nullptr : winrt::box_value(L"Enabled"));
    row.toggle.OffContent(narrow ? nullptr : winrt::box_value(L"Disabled"));
    row.toggle.Width(width);
    if (row.element.ColumnDefinitions().Size() > 2)
        row.element.ColumnDefinitions().GetAt(2).Width(
            wux::GridLength{width, wux::GridUnitType::Pixel});
}
wuxc::Grid BuildRow(Row& row) {
    wuxc::Grid grid;
    grid.Padding({4, 8, 4, 8});
    grid.ColumnSpacing(16);
    grid.Background(Brush(Color{0, 0, 0, 0}));  // hit-testable for double-click
    // Fixed control columns: every row puts the switch and the buttons at the
    // same position, whatever its text or switch label.
    for (auto w : {wux::GridLength{96, wux::GridUnitType::Pixel},
                   wux::GridLength{1, wux::GridUnitType::Star},
                   wux::GridLength{kToggleColumn, wux::GridUnitType::Pixel},
                   wux::GridLength{40, wux::GridUnitType::Pixel},
                   wux::GridLength{40, wux::GridUnitType::Pixel}}) {
        wuxc::ColumnDefinition c;
        c.Width(w);
        grid.ColumnDefinitions().Append(c);
    }
    row.preview = wuxc::Canvas();
    row.preview.Width(96);
    row.preview.Height(30);
    row.preview.VerticalAlignment(wux::VerticalAlignment::Center);
    grid.Children().Append(row.preview);

    wuxc::StackPanel text;
    row.text = text;
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    const int id = row.id;
    row.name = wuxc::TextBlock();
    row.name.FontSize(16);
    // v0.2.183: rows keep their height in narrow windows: one-line name and
    // at most two status lines, both ending in an ellipsis.
    row.name.TextWrapping(wux::TextWrapping::NoWrap);
    row.name.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    row.status = wuxc::TextBlock();
    row.status.FontSize(13);
    row.status.TextWrapping(wux::TextWrapping::Wrap);
    row.status.MaxLines(2);
    row.status.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    text.Children().Append(row.name);
    text.Children().Append(row.status);
    wuxc::Grid::SetColumn(text, 1);
    grid.Children().Append(text);

    wuxc::ToggleSwitch toggle;
    toggle.IsOn(row.entry.enabled);
    toggle.OnContent(winrt::box_value(L"Enabled"));
    toggle.OffContent(winrt::box_value(L"Disabled"));
    toggle.MinWidth(0);
    toggle.Width(kToggleColumn);
    toggle.HorizontalAlignment(wux::HorizontalAlignment::Left);
    toggle.VerticalAlignment(wux::VerticalAlignment::Center);
    toggle.Toggled(
        [id](const IInspectable& sender, const wux::RoutedEventArgs&) {
            const auto t = sender.try_as<wuxc::ToggleSwitch>();
            Row* r = Find(id);
            if (!r || !t || g.restoring || r->entry.enabled == t.IsOn())
                return;
            Snapshot();
            r->entry.enabled = t.IsOn();
            MarkDirty();
            Refresh();
        });
    wuxc::Grid::SetColumn(toggle, 2);
    grid.Children().Append(toggle);
    row.toggle = toggle;

    wuxc::Button edit;
    edit.Content(wuxc::SymbolIcon(wuxc::Symbol::Edit));
    wuxc::ToolTipService::SetToolTip(edit, winrt::box_value(L"Design layout"));
    edit.VerticalAlignment(wux::VerticalAlignment::Center);
    edit.HorizontalAlignment(wux::HorizontalAlignment::Right);
    edit.Click([id](const IInspectable&, const wux::RoutedEventArgs&) {
        OpenDesigner(id);
    });
    wuxc::Grid::SetColumn(edit, 3);
    grid.Children().Append(edit);
    row.edit = edit;

    wuxc::Button remove;
    remove.Content(wuxc::SymbolIcon(wuxc::Symbol::Delete));
    wuxc::ToolTipService::SetToolTip(remove,
                                     winrt::box_value(L"Remove layout"));
    remove.VerticalAlignment(wux::VerticalAlignment::Center);
    remove.HorizontalAlignment(wux::HorizontalAlignment::Right);
    remove.Click([id](const IInspectable&, const wux::RoutedEventArgs&) {
        RemoveRow(id);
    });
    wuxc::Grid::SetColumn(remove, 4);
    grid.Children().Append(remove);
    row.remove = remove;

    grid.DoubleTapped([id](const IInspectable&,
                           const wux::Input::DoubleTappedRoutedEventArgs& e) {
        OpenDesigner(id);
        e.Handled(true);
    });
    grid.Tag(winrt::box_value(row.id));
    row.element = grid;
    NarrowRow(row, g.narrow);
    if (g.tiny)
        text.Visibility(wux::Visibility::Collapsed);
    return grid;
}
void LoadEntries(const Entries& entries) {
    g.restoring = true;
    g.items.Clear();
    g.rowsData.clear();
    for (const auto& e : entries) {
        if (g.rowsData.size() >= kStoreEntries)
            break;
        g.rowsData.push_back(Row{g.nextId++, e});
    }
    for (auto& r : g.rowsData)
        g.items.Append(BuildRow(r));
    g.restoring = false;
    Refresh();
}
void RemoveRow(int id) {
    const int i = IndexOf(id);
    if (i < 0)
        return;
    Snapshot();
    const std::wstring text = Find(id) ? Find(id)->entry.text : L"";
    g.items.RemoveAt(uint32_t(i));
    // Keep the Row object: its element may still be referenced by XAML until
    // the removal completes. It is no longer part of CurrentEntries().
    MarkDirty();
    Refresh();
    SetStatus(L"Removed " + text +
              L". Undo restores it; Save applies the change.");
}
bool SameEntries(const Entries& a, const Entries& b) {
    if (a.size() != b.size())
        return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i].text != b[i].text || a[i].enabled != b[i].enabled)
            return false;
    return true;
}
void Undo() {
    // A drag that left the order unchanged records an identical snapshot.
    const auto current = CurrentEntries();
    while (!g.history.empty() && SameEntries(g.history.back(), current))
        g.history.pop_back();
    if (g.history.empty()) {
        UpdateUndoButton();
        return;
    }
    const Entries previous = g.history.back();
    g.history.pop_back();
    LoadEntries(previous);
    MarkDirty();
    UpdateUndoButton();
    SetStatus(L"Undone.");
}
std::wstring ClipboardText() {
    std::wstring out;
    if (!OpenClipboard(g.window))
        return out;
    if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
        if (auto p = static_cast<const wchar_t*>(GlobalLock(h))) {
            out = p;
            GlobalUnlock(h);
        }
    }
    CloseClipboard();
    return out;
}
bool SetClipboardText(const std::wstring& text) {
    if (!OpenClipboard(g.window))
        return false;
    EmptyClipboard();
    bool ok = false;
    if (HGLOBAL h =
            GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t))) {
        if (auto p = static_cast<wchar_t*>(GlobalLock(h))) {
            memcpy(p, text.c_str(), (text.size() + 1) * sizeof(wchar_t));
            GlobalUnlock(h);
            ok = SetClipboardData(CF_UNICODETEXT, h) != nullptr;
        }
        if (!ok)
            GlobalFree(h);
    }
    CloseClipboard();
    return ok;
}
bool SaveList() {
    std::wstring error;
    const auto entries = CurrentEntries();
    if (const int d = FirstDuplicate(entries); d >= 0) {
        SetStatus(
            L"Not saved: " + entries[d].text +
                L" appears more than once. Change or remove the duplicate first.",
            true);
        return false;
    }
    if (!WriteStore(entries, error)) {
        SetStatus(L"Not saved: " + error + L".", true);
        return false;
    }
    MarkDirty(false);
    const auto active = Select(entries).count;
    SetStatus(
        active == 0
            ? std::wstring(
                  L"Saved. No layouts are active, so Windows shows its own layouts.")
            : L"Saved. " + std::to_wstring(active) +
                  (active == 1 ? L" layout is" : L" layouts are") +
                  L" active. Win+Z and the Snap Bar use them the next time they open.");
    return true;
}

// ---- designer --------------------------------------------------------------
Entries OtherEntries() {
    // Every row except the one being designed, for the uniqueness check.
    Entries out;
    if (!g.items)
        return out;
    for (const auto& item : g.items) {
        const auto el = item.try_as<wux::FrameworkElement>();
        if (!el)
            continue;
        const int id = winrt::unbox_value_or<int>(el.Tag(), 0);
        if (id == g.d.rowId)
            continue;
        if (auto r = Find(id))
            out.push_back(r->entry);
    }
    return out;
}
std::wstring Trim(const std::wstring& t) {
    const size_t a = t.find_first_not_of(L" \t"),
                 b = t.find_last_not_of(L" \t");
    return a == std::wstring::npos ? std::wstring() : t.substr(a, b - a + 1);
}
// Validity and uniqueness of the current design; enables Done.
void DesignValidate() {
    if (!g.designStatus)
        return;
    const std::wstring t = Trim(std::wstring{g.designText.Text()});
    const Grid153 grid = Parse(t.c_str());
    std::wstring msg;
    bool ok = grid.valid;
    if (!grid.valid) {
        if (g.d.cells.empty())
            msg =
                L"Use 1 to 9, then A to G, with rows separated by /, every row the same length, at most 8 by 8.";
        else
            msg =
                L"Each zone must be one rectangle and zones are numbered 1 to N. Draw over a zone to fix it.";
    } else if (const auto others = OtherEntries();
               DuplicateOf(others, t) >= 0) {
        ok = false;
        msg = L"Same layout as " + others[DuplicateOf(others, t)].text +
              L", which is already in the list.";
    }
    // v0.2.213: once the design is valid and not a duplicate, say what is still wrong with it
    // while the user is drawing, rather than only afterwards in the list. These are warnings,
    // not refusals: Done stays enabled, and they keep the ordinary text colour so that the red
    // of a blocking problem still means "this cannot be saved".
    bool warning = false;
    if (ok && msg.empty()) {
        std::wstring w = LayoutWarning(grid);
        if (!w.empty()) {
            w[0] = towupper(w[0]);
            msg = w + L".";
            warning = true;
        }
    }
    g.designStatus.Text(msg);
    if (!ok)
        g.designStatus.Foreground(Brush(ErrorColor()));
    else if (warning)
        g.designStatus.Foreground(Brush(WarningColor()));
    else
        g.designStatus.ClearValue(wuxc::TextBlock::ForegroundProperty());
    g.done.IsEnabled(ok && (g.d.rowId < 0 || t != g.d.original));
    g.designUndo.IsEnabled(!g.d.undo.empty());
    g.designRedo.IsEnabled(!g.d.redo.empty());
}
wuxc::TextBlock Label(const std::wstring& text,
                      double size,
                      Color color,
                      double width) {
    wuxc::TextBlock t;
    t.Text(text);
    t.FontSize(size);
    t.Foreground(Brush(color));
    t.Width(std::max(0.0, width));
    t.TextAlignment(wux::TextAlignment::Center);
    t.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    return t;
}
// Draws the grid at the monitor's work-area aspect ratio, with zones at their
// native pixel sizes and dashed outlines for zones that touch at most one edge.
void DrawDesign() {
    if (!g.paint || !g.canvasHost || !g.d.active)
        return;
    g.paint.Children().Clear();
    const Cells171& cells =
        g.d.moving && !g.d.preview.empty() ? g.d.preview : g.d.cells;
    if (cells.empty())
        return;
    const double hostW = g.canvasHost.ActualWidth() - 2,
                 hostH = g.canvasHost.ActualHeight() - 2;
    if (hostW < 40 || hostH < 40)
        return;
    const int W = std::max(1L, g.work.right - g.work.left),
              H = std::max(1L, g.work.bottom - g.work.top);
    const double margin = 12;
    const double scale =
        std::min((hostW - 2 * margin) / W, (hostH - 2 * margin) / H);
    const double w = W * scale, h = H * scale;
    const double ox = (hostW - w) / 2, oy = (hostH - h) / 2;
    const int R = int(cells.size()), C = int(cells[0].size());
    g.d.ox = ox;
    g.d.oy = oy;
    g.d.cw = w / C;
    g.d.ch = h / R;
    g.d.sw = w;
    g.d.sh = h;
    if (!g.d.moving)
        g.d.dividers = Dividers(cells);
    g.paint.Width(hostW);
    g.paint.Height(hostH);
    // screen
    wux::Shapes::Rectangle screen;
    screen.Width(w);
    screen.Height(h);
    screen.RadiusX(6);
    screen.RadiusY(6);
    screen.Fill(Brush(g.dark ? Color{255, 0x1A, 0x1A, 0x1A}
                             : Color{255, 0xEC, 0xEC, 0xEC}));
    screen.Stroke(Brush(StrokeColor()));
    screen.StrokeThickness(1);
    wuxc::Canvas::SetLeft(screen, ox);
    wuxc::Canvas::SetTop(screen, oy);
    g.paint.Children().Append(screen);
    // cell grid
    for (int x = 1; x < C; ++x) {
        wux::Shapes::Rectangle l;
        l.Width(1);
        l.Height(h);
        l.Fill(Brush(GridLine()));
        wuxc::Canvas::SetLeft(l, ox + x * g.d.cw);
        wuxc::Canvas::SetTop(l, oy);
        g.paint.Children().Append(l);
    }
    for (int y = 1; y < R; ++y) {
        wux::Shapes::Rectangle l;
        l.Width(w);
        l.Height(1);
        l.Fill(Brush(GridLine()));
        wuxc::Canvas::SetLeft(l, ox);
        wuxc::Canvas::SetTop(l, oy + y * g.d.ch);
        g.paint.Children().Append(l);
    }
    // zones
    const Grid153 grid = Parse(CellsText(cells).c_str());
    if (grid.valid) {
        for (unsigned i = 0; i < grid.count; ++i) {
            const auto& z = grid.zones[i];
            const Rect171 px = NativeZoneRect(0, 0, W, H, grid, z);
            const double zx = ox + px.left * scale + 3,
                         zy = oy + px.top * scale + 3;
            const double zw = std::max(2.0, (px.right - px.left) * scale - 6),
                         zh = std::max(2.0, (px.bottom - px.top) * scale - 6);
            wux::Shapes::Rectangle r;
            r.Width(zw);
            r.Height(zh);
            r.RadiusX(6);
            r.RadiusY(6);
            r.Fill(Brush(WithAlpha(g.accent, 60)));
            r.Stroke(Brush(g.accent));
            r.StrokeThickness(2);
            // v0.2.214: partial zones used to be dashed. The reason, recorded in the handover,
            // was that they were "exactly the kernel-refused set" - zones Windows would not
            // arrange natively, so a Snap Bar drop there needed an extra confirm click. That
            // stopped being true: v0.2.191 self-places edge zones too, and v0.2.197 offers the
            // confirmation on every self-placed zone rather than requiring it on some. The
            // 26 Dec log shows both kinds treated identically - "EDGESUP191 zone=1 style=1
            // action=1->0" beside "zone=2 style=2 action=1->0". With no behaviour left to
            // signal, the dash was only telling the user about an old implementation detail.
            wuxc::Canvas::SetLeft(r, zx);
            wuxc::Canvas::SetTop(r, zy);
            g.paint.Children().Append(r);
            const double big =
                std::max(12.0, std::min(28.0, std::min(zw, zh) / 3));
            auto n =
                Label(std::wstring(1, ZoneChar(i + 1)), big, TextColor(), zw);
            n.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            wuxc::Canvas::SetLeft(n, zx);
            wuxc::Canvas::SetTop(n,
                                 zy + zh / 2 - big * 0.75 - (zh > 70 ? 8 : 0));
            g.paint.Children().Append(n);
            if (zh > 70 && zw > 80) {
                auto sz =
                    Label(std::to_wstring(px.right - px.left) + L" \x00D7 " +
                              std::to_wstring(px.bottom - px.top),
                          12, SubtleText(), zw);
                wuxc::Canvas::SetLeft(sz, zx);
                wuxc::Canvas::SetTop(sz, zy + zh / 2 + big * 0.35);
                g.paint.Children().Append(sz);
            }
        }
    } else {
        // Not a valid layout yet: show cell ids so the problem is visible.
        for (int y = 0; y < R; ++y)
            for (int x = 0; x < C; ++x) {
                const int v = cells[y][x];
                auto t = Label(v >= 1 && unsigned(v) <= kCapacity
                                   ? std::wstring(1, ZoneChar(unsigned(v)))
                                   : std::to_wstring(v),
                               14, ErrorColor(), g.d.cw);
                wuxc::Canvas::SetLeft(t, ox + x * g.d.cw);
                wuxc::Canvas::SetTop(t, oy + y * g.d.ch + g.d.ch / 2 - 10);
                g.paint.Children().Append(t);
            }
    }
    // divider being moved (at its snapped position) or under the pointer
    auto bar = [&](bool vertical, double at, double from, double to) {
        wux::Shapes::Rectangle l;
        l.RadiusX(2);
        l.RadiusY(2);
        l.Fill(Brush(g.accent));
        if (vertical) {
            l.Width(4);
            l.Height(std::max(4.0, to - from));
            wuxc::Canvas::SetLeft(l, at - 2);
            wuxc::Canvas::SetTop(l, from);
        } else {
            l.Height(4);
            l.Width(std::max(4.0, to - from));
            wuxc::Canvas::SetTop(l, at - 2);
            wuxc::Canvas::SetLeft(l, from);
        }
        g.paint.Children().Append(l);
    };
    if (g.d.moving && !g.d.base.empty()) {
        const auto& d = g.d.divider;
        const int bR = int(g.d.base.size()), bC = int(g.d.base[0].size());
        if (d.vertical)
            bar(true, ox + g.d.units * w / kUnits, oy + d.from * h / bR,
                oy + d.to * h / bR);
        else
            bar(false, oy + g.d.units * h / kUnits, ox + d.from * w / bC,
                ox + d.to * w / bC);
    } else if (!g.d.dragging && g.d.hover >= 0 &&
               size_t(g.d.hover) < g.d.dividers.size()) {
        const auto& d = g.d.dividers[g.d.hover];
        if (d.vertical)
            bar(true, ox + d.line * g.d.cw, oy + d.from * g.d.ch,
                oy + d.to * g.d.ch);
        else
            bar(false, oy + d.line * g.d.ch, ox + d.from * g.d.cw,
                ox + d.to * g.d.cw);
    }
    // drag selection
    if (g.d.dragging) {
        const int ax = std::min(g.d.x0, g.d.x1), bx = std::max(g.d.x0, g.d.x1),
                  ay = std::min(g.d.y0, g.d.y1), by = std::max(g.d.y0, g.d.y1);
        wux::Shapes::Rectangle s;
        s.Width((bx - ax + 1) * g.d.cw);
        s.Height((by - ay + 1) * g.d.ch);
        s.RadiusX(6);
        s.RadiusY(6);
        s.Fill(Brush(WithAlpha(g.accent, 110)));
        s.Stroke(Brush(g.accent));
        s.StrokeThickness(2);
        wuxc::Canvas::SetLeft(s, ox + ax * g.d.cw);
        wuxc::Canvas::SetTop(s, oy + ay * g.d.ch);
        g.paint.Children().Append(s);
    }
}
// Puts the cells into the selectors and the text box without echoing back.
void SyncDesignControls() {
    g.d.syncing = true;
    if (!g.d.cells.empty()) {
        g.columns.SelectedIndex(int(g.d.cells[0].size()) - 1);
        g.rows.SelectedIndex(int(g.d.cells.size()) - 1);
        g.designText.Text(CellsText(g.d.cells));
    }
    g.d.syncing = false;
    DesignValidate();
    DrawDesign();
}
void DesignChange(const Cells171& next) {
    if (next == g.d.cells)
        return;
    g.d.undo.push_back(g.d.cells);
    if (g.d.undo.size() > kUndoDepth)
        g.d.undo.erase(g.d.undo.begin());
    g.d.redo.clear();
    g.d.cells = next;
    SyncDesignControls();
}
// The list page holds keyboard focus on an invisible target whenever it is
// shown: no row is highlighted, and the first Down (or Up) moves to the first
// (or last) row. From there the list's own keys apply, including Enter and Space.
void FocusList() {
    if (g.focusSink && g.listPage &&
        g.listPage.Visibility() == wux::Visibility::Visible)
        g.focusSink.Focus(wux::FocusState::Programmatic);
}
void FocusRow(bool last) {
    if (!g.items || !g.list)
        return;
    const uint32_t n = g.items.Size();
    if (!n)
        return;
    const uint32_t i = last ? n - 1 : 0;
    g.list.ScrollIntoView(g.items.GetAt(i));
    g.list.UpdateLayout();
    if (auto item =
            g.list.ContainerFromIndex(int(i)).try_as<wuxc::ListViewItem>())
        item.Focus(wux::FocusState::Keyboard);
}
void ShowPage(bool designer) {
    g.listPage.Visibility(designer ? wux::Visibility::Collapsed
                                   : wux::Visibility::Visible);
    g.designPage.Visibility(designer ? wux::Visibility::Visible
                                     : wux::Visibility::Collapsed);
    if (!designer)
        FocusList();
}
// v0.2.214.7: right-clicking a card opens the editor on that layout. The card number is the
// layout's place among ours in the picker (Explorer has already taken the suggested groups off,
// see RightTap), and Select() already computes exactly that for every row, so the mapping is
// read from the same source the list displays rather than recomputed - the two cannot disagree.
// Mirrors Refresh()'s walk: states[] runs parallel to the realised items, and the row id lives
// in each item's Tag.
void OpenDesignerForCard(unsigned card);
void OpenDesigner(int rowId) {
    if (!g.designPage)
        return;
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromWindow(g.window, MONITOR_DEFAULTTONEAREST),
                        &mi))
        g.work = mi.rcWork;
    g.d = Designer{};
    g.d.active = true;
    g.d.rowId = rowId;
    if (Row* r = rowId >= 0 ? Find(rowId) : nullptr) {
        g.d.original = r->entry.text;
        g.d.cells = ToCells(r->entry.text);
        g.designTitle.Text(L"Design layout");
    } else {
        g.d.rowId = -1;
        g.d.cells = Cells171{{1, 2}};
        g.designTitle.Text(L"New layout");
    }
    ShowPage(true);
    g.d.syncing = true;
    g.designText.Text(g.d.original.empty() ? CellsText(g.d.cells)
                                           : g.d.original);
    g.d.syncing = false;
    SyncDesignControls();
    Wh_Log(L"EDITOR171 designer row=%d work=%ldx%ld", rowId,
           g.work.right - g.work.left, g.work.bottom - g.work.top);
}
void OpenDesignerForCard(unsigned card) {
    if (!card || !g.items || !g.designPage)
        return;
    std::vector<RowState> states;
    const auto entries = CurrentEntries();
    Select(entries, &states);
    size_t i = 0;
    for (const auto& item : g.items) {
        const auto el = item.try_as<wux::FrameworkElement>();
        if (!el)
            continue;
        if (i < states.size() && states[i].card == card) {
            if (Row* r = Find(winrt::unbox_value_or<int>(el.Tag(), 0))) {
                Wh_Log(L"EDITOR2147 opening designer for card=%u row=%d", card,
                       r->id);
                OpenDesigner(r->id);
            }
            return;
        }
        ++i;
    }
    Wh_Log(L"EDITOR2147 card=%u is not in the list; staying on it", card);
}
void CloseDesigner() {
    g.d.active = false;
    g.d.dragging = false;
    if (g.paint)
        g.paint.Children().Clear();
    ShowPage(false);
}
void DesignDone() {
    const std::wstring t = Trim(std::wstring{g.designText.Text()});
    const Grid153 grid = Parse(t.c_str());
    if (!grid.valid || DuplicateOf(OtherEntries(), t) >= 0 || !TextAllowed(t)) {
        DesignValidate();
        return;
    }
    Snapshot();
    if (Row* r = g.d.rowId >= 0 ? Find(g.d.rowId) : nullptr) {
        const std::wstring old = r->entry.text;
        r->entry.text = t;
        CloseDesigner();
        MarkDirty();
        Refresh();
        SetStatus(L"Changed " + old + L" to " + t + L". Save to apply.");
    } else {
        if (CurrentEntries().size() >= kStoreEntries) {
            g.history.pop_back();
            UpdateUndoButton();
            SetStatus(L"The list holds at most 32 layouts.", true);
            CloseDesigner();
            return;
        }
        g.rowsData.push_back(Row{g.nextId++, {t, true}});
        g.items.Append(BuildRow(g.rowsData.back()));
        CloseDesigner();
        MarkDirty();
        Refresh();
        SetStatus(L"Added " + t + L". Save to apply.");
    }
}
// Divider within a few DIP of the pointer (zones are drawn 3 DIP inside their cells).
int DividerAt(const winrt::Windows::Foundation::Point& p) {
    constexpr double tol = 5;
    int best = -1;
    double bestDist = tol;
    for (size_t i = 0; i < g.d.dividers.size(); ++i) {
        const auto& d = g.d.dividers[i];
        const double along = d.vertical ? p.Y : p.X;
        const double a =
            d.vertical ? g.d.oy + d.from * g.d.ch : g.d.ox + d.from * g.d.cw;
        const double b =
            d.vertical ? g.d.oy + d.to * g.d.ch : g.d.ox + d.to * g.d.cw;
        if (along < a || along > b)
            continue;
        const double dist = d.vertical
                                ? std::fabs(p.X - (g.d.ox + d.line * g.d.cw))
                                : std::fabs(p.Y - (g.d.oy + d.line * g.d.ch));
        if (dist <= bestDist) {
            best = int(i);
            bestDist = dist;
        }
    }
    return best;
}
void DividerCursor(bool vertical) {
    SetCursor(LoadCursorW(nullptr, vertical ? IDC_SIZEWE : IDC_SIZENS));
}
bool CellAt(const wux::Input::PointerRoutedEventArgs& e,
            int& x,
            int& y,
            bool clamp) {
    if (g.d.cells.empty())
        return false;
    const auto p = e.GetCurrentPoint(g.paint).Position();
    const int C = int(g.d.cells[0].size()), R = int(g.d.cells.size());
    const double fx = (p.X - g.d.ox) / g.d.cw, fy = (p.Y - g.d.oy) / g.d.ch;
    if (!clamp && (fx < 0 || fy < 0 || fx >= C || fy >= R))
        return false;
    x = std::max(0, std::min(C - 1, int(std::floor(fx))));
    y = std::max(0, std::min(R - 1, int(std::floor(fy))));
    return true;
}

// List actions, shared by the footer buttons and the More menu.
void RestoreDefaults() {
    Snapshot();
    const auto shipped = Shipped2216();
    LoadEntries(shipped);
    MarkDirty();
    SetStatus(
        L"The " + std::to_wstring(shipped.size()) +
        L" layouts the mod ships with are back in "
        L"the list, the examples switched off as they arrive. Save to apply, or Undo to go back.");
}
// v0.2.221.6: deletes every value the mod stores, then runs the first-install path - the same
// Migrate, SeedBuiltIns, SeedShowcase in the same order the tool process runs at startup. This
// is the only way to reach a genuine fresh-install state: removing the mod in Windhawk keeps
// its stored values, because they are keyed by mod id (evidenced 27 December: a delete and
// recreate still logged "MIGRATE171 store present entries=18" and both seeds "already=1").
void ResetStoredValues() {
    Snapshot();
    unsigned cleared = 0;
    for (auto name : kStoredValues2216)
        if (Wh_DeleteValue(name))
            ++cleared;
    Migrate();
    SeedBuiltIns();
    SeedShowcase();
    Entries entries;
    const bool read = ReadStore(entries);
    Wh_Log(L"RESET2216 cleared=%u of %zu reseeded=%d entries=%zu", cleared,
           sizeof(kStoredValues2216) / sizeof(kStoredValues2216[0]), int(read),
           entries.size());
    if (!read) {
        SetStatus(
            L"Reset, but the layouts could not be read back. Close and reopen the editor.",
            true);
        return;
    }
    LoadEntries(entries);
    MarkDirty(false);
    SetStatus(
        L"Reset. The mod is back to how it installs: " +
        std::to_wstring(entries.size()) +
        L" layouts, already saved. Win+Z and the Snap Bar use them the next time they open.");
}
// Work area of the editor's monitor: what layouts are designed against.
SIZE EditorWorkArea() {
    MONITORINFO mi{sizeof(mi)};
    if (!g.window ||
        !GetMonitorInfoW(MonitorFromWindow(g.window, MONITOR_DEFAULTTONEAREST),
                         &mi))
        return {0, 0};
    return {mi.rcWork.right - mi.rcWork.left, mi.rcWork.bottom - mi.rcWork.top};
}
void ExportLayouts() {
    const auto entries = CurrentEntries();
    // v0.2.221.6: ISO 8601 local time with the UTC offset, so two exports taken on one day can
    // be told apart. Nothing reads this field back - ImportJson ignores it - so the longer form
    // cannot break an older export or an older mod reading a newer one.
    SYSTEMTIME now{};
    GetLocalTime(&now);
    TIME_ZONE_INFORMATION tz{};
    const DWORD zone = GetTimeZoneInformation(&tz);
    LONG bias = tz.Bias;
    if (zone == TIME_ZONE_ID_DAYLIGHT)
        bias += tz.DaylightBias;
    else if (zone == TIME_ZONE_ID_STANDARD)
        bias += tz.StandardBias;
    wchar_t date[48];
    if (zone == TIME_ZONE_ID_UNKNOWN || zone == TIME_ZONE_ID_STANDARD ||
        zone == TIME_ZONE_ID_DAYLIGHT) {
        const LONG offset = -bias;  // minutes east of UTC
        swprintf_s(date, L"%04u-%02u-%02uT%02u:%02u:%02u%lc%02ld:%02ld",
                   now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
                   now.wSecond, offset < 0 ? L'-' : L'+', labs(offset) / 60,
                   labs(offset) % 60);
    } else
        swprintf_s(date, L"%04u-%02u-%02uT%02u:%02u:%02u", now.wYear,
                   now.wMonth, now.wDay, now.wHour, now.wMinute, now.wSecond);
    const SIZE work = EditorWorkArea();
    const std::wstring json =
        ExportJson(entries, kModVersion, date, work.cx, work.cy);
    SetStatus(SetClipboardText(json)
                  ? L"Copied " + std::to_wstring(entries.size()) +
                        (entries.size() == 1 ? L" layout" : L" layouts") +
                        L" to the clipboard as JSON."
                  : std::wstring(L"Could not open the clipboard."),
              false);
}
void ImportLayouts() {
    Entries entries;
    ImportInfo info;
    switch (ImportJson(ClipboardText(), entries, &info)) {
        case Import187::NotJson:
            SetStatus(
                L"The clipboard holds no layout export. Copy an export made with Export first.",
                true);
            return;
        case Import187::OtherFormat:
            SetStatus(
                L"The clipboard holds JSON, but not a layout export from this mod.",
                true);
            return;
        case Import187::Newer:
            SetStatus(
                L"This export was made by a newer version of the mod (format " +
                    std::to_wstring(info.formatVersion) +
                    L"). Update the mod to import it.",
                true);
            return;
        case Import187::Invalid:
            SetStatus(
                L"The export is damaged or incomplete, so nothing was imported.",
                true);
            return;
        case Import187::Ok:
            break;
    }
    Snapshot();
    LoadEntries(entries);
    MarkDirty();
    std::wstring msg = L"Imported " + std::to_wstring(entries.size()) +
                       (entries.size() == 1 ? L" layout" : L" layouts");
    if (info.dropped)
        msg += L", skipping " + std::to_wstring(info.dropped) + L" duplicate" +
               (info.dropped == 1 ? L"" : L"s");
    msg += L".";
    const SIZE work = EditorWorkArea();
    if (info.width && info.height && work.cx && work.cy &&
        (info.width != work.cx || info.height != work.cy))
        msg += L" They were made for a " + std::to_wstring(info.width) +
               L" \x00D7 " + std::to_wstring(info.height) +
               L" screen; check how they look here.";
    msg += L" Save to apply, or Undo to go back.";
    SetStatus(msg);
}
// ---- close confirmation ------------------------------------------------------
void CloseEditor();
// The system ContentDialog defaults to the pre-Windows 11 page colours (near
// white or black). Use the editor's card surface and stroke, in the current theme.
void StyleDialog() {
    if (!g.dialog)
        return;
    g.dialog.RequestedTheme(g.dark ? wux::ElementTheme::Dark
                                   : wux::ElementTheme::Light);
    g.dialog.Background(Brush(CardColor()));
    g.dialog.BorderBrush(Brush(StrokeColor()));
    g.dialog.BorderThickness(wux::ThicknessHelper::FromUniformLength(1));
}
void ConfirmReset() {
    if (g.closing)
        return;
    try {
        wuxc::ContentDialog dialog;
        dialog.Title(winrt::box_value(L"Reset the mod to how it installs?"));
        dialog.Content(winrt::box_value(
            L"Your layouts are replaced by the ones the mod ships with, and everything else it "
            L"has stored is cleared, including which example layouts it has already offered you. "
            L"This is applied straight away, not on Save. It changes nothing in Windows itself."));
        dialog.PrimaryButtonText(L"Reset");
        dialog.CloseButtonText(L"Cancel");
        dialog.DefaultButton(wuxc::ContentDialogButton::Close);
        dialog.XamlRoot(g.root.XamlRoot());
        g.dialog = dialog;
        StyleDialog();
        dialog.ShowAsync().Completed(
            [](const winrt::Windows::Foundation::IAsyncOperation<
                   wuxc::ContentDialogResult>& op,
               winrt::Windows::Foundation::AsyncStatus status) {
                g.dialog = nullptr;
                if (status !=
                    winrt::Windows::Foundation::AsyncStatus::Completed)
                    return;
                if (op.GetResults() == wuxc::ContentDialogResult::Primary)
                    ResetStoredValues();
            });
    } catch (...) {
        g.dialog = nullptr;
        SetStatus(L"Could not open the confirmation.", true);
    }
}
void ConfirmClose() {
    if (g.closing)
        return;
    const bool designing =
        g.d.active && g.designText &&
        Trim(std::wstring{g.designText.Text()}) != g.d.original;
    if (!g.dirty && !designing) {
        CloseEditor();
        return;
    }
    g.closing = true;
    try {
        wuxc::ContentDialog dialog;
        dialog.Title(winrt::box_value(L"Save changes to your layouts?"));
        dialog.Content(winrt::box_value(
            g.d.active
                ? L"The layout you are designing is not applied yet. Saving keeps the list without it."
                : L"Your changes are not saved yet."));
        dialog.PrimaryButtonText(L"Save");
        dialog.SecondaryButtonText(L"Don't save");
        dialog.CloseButtonText(L"Cancel");
        dialog.DefaultButton(wuxc::ContentDialogButton::Primary);
        dialog.XamlRoot(g.root.XamlRoot());
        g.dialog = dialog;
        StyleDialog();
        dialog.ShowAsync().Completed(
            [](const winrt::Windows::Foundation::IAsyncOperation<
                   wuxc::ContentDialogResult>& op,
               winrt::Windows::Foundation::AsyncStatus status) {
                g.closing = false;
                g.dialog = nullptr;
                if (status !=
                    winrt::Windows::Foundation::AsyncStatus::Completed)
                    return;
                const auto result = op.GetResults();
                if (result == wuxc::ContentDialogResult::Primary) {
                    if (!g.dirty || SaveList())
                        PostMessageW(g.window, kCloseMessage, 0, 0);
                } else if (result == wuxc::ContentDialogResult::Secondary)
                    PostMessageW(g.window, kCloseMessage, 0, 0);
            });
    } catch (...) {
        // Fall back to a standard message box if the dialog cannot be shown.
        const int r =
            MessageBoxW(g.window, L"Save changes to your layouts?",
                        L"Snap layouts", MB_YESNOCANCEL | MB_ICONQUESTION);
        g.closing = false;
        if (r == IDYES) {
            if (!g.dirty || SaveList())
                PostMessageW(g.window, kCloseMessage, 0, 0);
        } else if (r == IDNO)
            PostMessageW(g.window, kCloseMessage, 0, 0);
    }
}

// ---- window --------------------------------------------------------------
const wchar_t* kMarkup =
    LR"(<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" x:Name="Root" Padding="28,20,28,24">
<Grid x:Name="ListPage" RowSpacing="12">
<Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/><RowDefinition Height="*"/><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
<TextBlock x:Name="ListTitle" Text="Snap layouts" FontSize="28" FontWeight="SemiBold"/>
<ContentControl x:Name="FocusSink" IsTabStop="True" UseSystemFocusVisuals="False" Width="1" Height="1" Opacity="0" HorizontalAlignment="Left" VerticalAlignment="Top"/>
<StackPanel Grid.Row="1" Spacing="6"><TextBlock x:Name="ListHint" TextWrapping="Wrap" Opacity="0.8" Text="Drag layouts to set their order in Win+Z, maximize hover and the Snap Bar. Double-click a layout or use the pencil to design it; in the list, Enter designs and Space switches a layout on or off."/><TextBlock x:Name="CompatWarning" TextWrapping="Wrap" Visibility="Collapsed"/></StackPanel>
<ListView Grid.Row="2" x:Name="List" CanReorderItems="True" CanDragItems="True" AllowDrop="True" SelectionMode="Single" BorderThickness="1" CornerRadius="8" Padding="4">
<ListView.Resources><ResourceDictionary><ResourceDictionary.ThemeDictionaries>
<ResourceDictionary x:Key="Light">
<SolidColorBrush x:Key="ListViewItemBackgroundPointerOver" Color="#0A000000"/>
<SolidColorBrush x:Key="ListViewItemBackgroundPressed" Color="#06000000"/>
<SolidColorBrush x:Key="ListViewItemBackgroundSelected" Color="#0F000000"/>
<SolidColorBrush x:Key="ListViewItemBackgroundSelectedPointerOver" Color="#14000000"/>
<SolidColorBrush x:Key="ListViewItemBackgroundSelectedPressed" Color="#0A000000"/>
<SolidColorBrush x:Key="ListViewItemForegroundSelected" Color="#E4000000"/>
<SolidColorBrush x:Key="ListViewItemForegroundPointerOver" Color="#E4000000"/>
</ResourceDictionary>
<ResourceDictionary x:Key="Dark">
<SolidColorBrush x:Key="ListViewItemBackgroundPointerOver" Color="#0FFFFFFF"/>
<SolidColorBrush x:Key="ListViewItemBackgroundPressed" Color="#0AFFFFFF"/>
<SolidColorBrush x:Key="ListViewItemBackgroundSelected" Color="#15FFFFFF"/>
<SolidColorBrush x:Key="ListViewItemBackgroundSelectedPointerOver" Color="#1FFFFFFF"/>
<SolidColorBrush x:Key="ListViewItemBackgroundSelectedPressed" Color="#12FFFFFF"/>
<SolidColorBrush x:Key="ListViewItemForegroundSelected" Color="#FFFFFFFF"/>
<SolidColorBrush x:Key="ListViewItemForegroundPointerOver" Color="#FFFFFFFF"/>
</ResourceDictionary>
</ResourceDictionary.ThemeDictionaries></ResourceDictionary></ListView.Resources>
<!-- v0.2.214.1: an empty TransitionCollection turns off the ListView's default item
     transitions. They animate each row into place as it is realised, and because the
     window is now revealed after composition the user saw the tail of that: the first
     rows sliding to their final position while the rest of the dialog stood still. The
     list is built once at open, so there is nothing an entrance animation adds here. -->
<ListView.ItemContainerTransitions><TransitionCollection/></ListView.ItemContainerTransitions>
<ListView.ItemContainerStyle><Style TargetType="ListViewItem"><Setter Property="HorizontalContentAlignment" Value="Stretch"/></Style></ListView.ItemContainerStyle>
</ListView>
<TextBlock Grid.Row="3" x:Name="Status" TextWrapping="Wrap" MinHeight="20"/>
<Grid Grid.Row="4" x:Name="Footer" ColumnSpacing="8"><Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
<StackPanel x:Name="FooterLeft" Orientation="Horizontal" Spacing="8">
<Button x:Name="New" Content="New layout"/><Button x:Name="Undo" Content="Undo"/><Button x:Name="Import" Content="Import"/><Button x:Name="Export" Content="Export"/><Button x:Name="Defaults" Content="Restore defaults"/><Button x:Name="Reset" Content="Reset"/><Button x:Name="More" Content="More" Visibility="Collapsed"/></StackPanel>
<StackPanel Grid.Column="1" Orientation="Horizontal" Spacing="8">
<Button x:Name="Save" Content="Save" MinWidth="96" STYLE/><Button x:Name="Close" Content="Close" MinWidth="96"/></StackPanel></Grid>
</Grid>
<Grid x:Name="DesignPage" RowSpacing="12" Visibility="Collapsed">
<Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/><RowDefinition Height="*"/><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
<TextBlock x:Name="DesignTitle" Text="Design layout" FontSize="28" FontWeight="SemiBold"/>
<TextBlock Grid.Row="1" x:Name="DesignHint" TextWrapping="Wrap" Opacity="0.8" Text="Drag across cells to draw a zone; zones you draw over are replaced or split. Drag a line between zones to move it. Columns and Rows scale the layout."/>
<Grid Grid.Row="2" ColumnSpacing="12"><Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
<ComboBox x:Name="Columns" Header="Columns" MinWidth="104"/>
<ComboBox Grid.Column="1" x:Name="Rows" Header="Rows" MinWidth="104"/>
<TextBox Grid.Column="2" x:Name="DesignText" Header="Layout as text" IsSpellCheckEnabled="False" MaxLength="127"/></Grid>
<Border Grid.Row="3" x:Name="CanvasHost" CornerRadius="8" BorderThickness="1"><Canvas x:Name="Paint" Background="Transparent"/></Border>
<TextBlock Grid.Row="4" x:Name="DesignStatus" TextWrapping="Wrap" MinHeight="20"/>
<Grid Grid.Row="5"><StackPanel Orientation="Horizontal" Spacing="8">
<Button x:Name="DesignUndo" Content="Undo"/><Button x:Name="DesignRedo" Content="Redo"/></StackPanel>
<StackPanel Orientation="Horizontal" Spacing="8" HorizontalAlignment="Right">
<Button x:Name="Done" Content="Done" MinWidth="96" STYLE/><Button x:Name="Cancel" Content="Cancel" MinWidth="96"/></StackPanel></Grid>
</Grid>
</Grid>)";

wux::UIElement LoadRoot() {
    // AccentButtonStyle comes from the system theme dictionary. Fall back to a
    // plain button if this Windows build does not resolve it in an island.
    for (const wchar_t* style :
         {L"Style=\"{StaticResource AccentButtonStyle}\"", L""}) {
        std::wstring m = kMarkup;
        for (size_t at; (at = m.find(L"STYLE")) != std::wstring::npos;)
            m.replace(at, 5, style);
        try {
            return wux::Markup::XamlReader::Load(m).as<wux::UIElement>();
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"EDITOR171 markup style=%d failed: %ls", int(*style != 0),
                   e.message().c_str());
        } catch (...) {
            Wh_Log(L"EDITOR171 markup style=%d failed", int(*style != 0));
        }
    }
    return nullptr;
}
template <class T>
T Named(const wux::FrameworkElement& root, const wchar_t* name) {
    return root.FindName(name).as<T>();
}
void AddAccelerator(const wuxc::Button& b,
                    winrt::Windows::System::VirtualKey key,
                    winrt::Windows::System::VirtualKeyModifiers mods =
                        winrt::Windows::System::VirtualKeyModifiers::None) {
    wux::Input::KeyboardAccelerator a;
    a.Key(key);
    a.Modifiers(mods);
    b.KeyboardAccelerators().Append(a);
}
// Applies light or dark surfaces, caption colour and accent. Called when the
// window opens and when Windows reports a colour mode or accent change.
void ApplyTheme() {
    g.dark = SystemDark();
    try {
        g.accent =
            winrt::Windows::UI::ViewManagement::UISettings().GetColorValue(
                winrt::Windows::UI::ViewManagement::UIColorType::Accent);
    } catch (...) {
    }
    if (g.window) {
        const BOOL dark = g.dark;
        DwmSetWindowAttribute(g.window, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                              sizeof(dark));
        const auto c = BaseColor();
        HBRUSH brush = CreateSolidBrush(RGB(c.R, c.G, c.B));
        SetClassLongPtrW(g.window, GCLP_HBRBACKGROUND,
                         reinterpret_cast<LONG_PTR>(brush));
        if (g.backgroundBrush)
            DeleteObject(g.backgroundBrush);
        g.backgroundBrush = brush;
        InvalidateRect(g.window, nullptr, TRUE);
    }
    if (g.root) {
        g.root.RequestedTheme(g.dark ? wux::ElementTheme::Dark
                                     : wux::ElementTheme::Light);
        if (auto panel = g.root.try_as<wuxc::Panel>())
            panel.Background(Brush(BaseColor()));
    }
    if (g.list) {
        g.list.Background(Brush(CardColor()));
        g.list.BorderBrush(Brush(StrokeColor()));
    }
    if (g.canvasHost) {
        g.canvasHost.Background(Brush(CardColor()));
        g.canvasHost.BorderBrush(Brush(StrokeColor()));
    }
    if (g.items)
        Refresh();  // repaints the compatibility warning in the new theme too
    if (g.d.active) {
        DesignValidate();
        DrawDesign();
    }
    StyleDialog();
}
// Sizes the window once, after the first layout pass, so that the list shows
// whole rows: all of them when they fit in 90% of the work area, otherwise as
// many whole rows as fit (the list then scrolls). Later edits don't resize.
// v0.2.183: rows differ in height (a status can wrap to two lines), so the
// fit adds up the real heights of the rows it shows: at most kFitRows,
// fewer if the screen is too short. A second pass corrects estimates for rows
// that were not realized yet when the first pass ran.
constexpr unsigned kFitRows = 12;
// v0.2.212: the editor opened with a white flash. The window class brush is already dark and
// the window is created hidden, so the flash is not ours: it is the XAML island's own
// composition surface, which comes up white and is composed by DWM before XAML has drawn its
// first frame. Cloaking the window across that gap is the standard remedy, and this mod already
// uses DWM cloaking on the preview path.
//
// The uncloak is driven by the list's Loaded event, but it MUST also have a timer behind it:
// if XAML never raises Loaded the window would stay cloaked, which is an invisible editor -
// worse than the flash it fixes. Fail visible.
constexpr UINT_PTR kUncloakTimer = 1;
constexpr DWORD kUncloakFallbackMs = 400;
void CloakEditor(HWND w, bool on) {
    if (!w)
        return;
    const BOOL value = on ? TRUE : FALSE;
    DwmSetWindowAttribute(w, DWMWA_CLOAK, &value, sizeof(value));
}
void StopRenderWatch() {
    if (!g.renderToken.value)
        return;
    wux::Media::CompositionTarget::Rendering(g.renderToken);
    g.renderToken = {};
}
void RevealEditor(HWND w) {
    StopRenderWatch();
    if (!w)
        return;
    KillTimer(w, kUncloakTimer);
    CloakEditor(w, false);
    // v0.2.214.6: the foreground call belongs HERE, not beside ShowWindow. v0.2.212 began
    // cloaking the window across startup and left SetForegroundWindow where it was, so it ran
    // against a cloaked window - the editor ended up behind whatever was in front, and the
    // Win+Z picker kept focus and stayed open. Explorer passed us the right with
    // AllowSetForegroundWindow before posting, and that right survives until it is used.
    SetForegroundWindow(w);
    SetActiveWindow(w);
}
// v0.2.214: FitToRows finishing means the list has been MEASURED, not that XAML has drawn it.
// v0.2.213 revealed there and the user still saw a white client area with a dark title bar -
// the island's own surface, caught on frame 119 of Recording_2026-12-26_234410.mp4 at 64.1 mean
// brightness against a 55.6 baseline. So the reveal now waits for composition: two Rendering
// ticks, because the first can fire before the frame containing the new layout is presented.
constexpr unsigned kRevealTicks = 2;
void RevealWhenRendered() {
    if (!g.window || g.renderToken.value)
        return;
    g.renderTicks = 0;
    g.renderToken = wux::Media::CompositionTarget::Rendering(
        [](const winrt::Windows::Foundation::IInspectable&,
           const winrt::Windows::Foundation::IInspectable&) {
            if (++g.renderTicks >= kRevealTicks)
                RevealEditor(g.window);
        });
}
void FitToRows() {
    if (g.fitted || !g.window || !g.list || !g.items || !g.root ||
        !g.items.Size())
        return;
    const auto first =
        g.list.ContainerFromIndex(0).try_as<wux::FrameworkElement>();
    if (!first || first.ActualHeight() <= 0 || g.list.ActualHeight() <= 0 ||
        g.root.ActualHeight() <= 0)
        return;
    if (++g.fitPass >= 2)
        g.fitted = true;
    const double row = first.ActualHeight();
    const double chrome =
        10;  // ListView BorderThickness 1 and Padding 4, top and bottom
    const double other = g.root.ActualHeight() - g.list.ActualHeight();
    auto rowsHeight = [row](unsigned n) {
        double sum = 0;
        for (unsigned i = 0; i < n; ++i) {
            const auto c = g.list.ContainerFromIndex(int(i))
                               .try_as<wux::FrameworkElement>();
            sum += c && c.ActualHeight() > 0 ? c.ActualHeight() : row;
        }
        return sum;
    };
    const UINT dpi = GetDpiForWindow(g.window);
    const double scale = dpi / 96.0;
    RECT wr{}, cr{};
    GetWindowRect(g.window, &wr);
    GetClientRect(g.window, &cr);
    const int frame = (wr.bottom - wr.top) - (cr.bottom - cr.top);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(g.window, MONITOR_DEFAULTTONEAREST), &mi);
    const int workH = mi.rcWork.bottom - mi.rcWork.top;
    const double maxClient = (workH * 0.9 - frame) / scale;
    unsigned rows = std::min(g.items.Size(), kFitRows);
    while (rows > 3 && other + chrome + rowsHeight(rows) > maxClient)
        --rows;
    const double client = other + chrome + rowsHeight(rows);
    const int h = std::min(int(client * scale + 0.5) + frame, int(workH * 0.9));
    if (std::abs(h - (wr.bottom - wr.top)) <= 1) {
        g.fitted = true;
        RevealWhenRendered();
        return;
    }
    // The first pass centres the window; the correction keeps its top.
    const int top =
        g.fitPass == 1 ? mi.rcWork.top + (workH - h) / 2 : int(wr.top);
    SetWindowPos(g.window, nullptr, wr.left, top, wr.right - wr.left, h,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    Wh_Log(L"EDITOR171 fit pass=%u rows=%u of %u rowDip=%.1f height=%d",
           g.fitPass, rows, g.items.Size(), row, h);
    // v0.2.213: the window is revealed here, not at Loaded. FitToRows resizes AND re-centres
    // after the window is already up, so revealing at Loaded showed the user the pre-fit size
    // and then a jump - reported as "the first 8 rows glitch into place". If the fit never
    // settles the uncloak timer still reveals it; an invisible editor is the worse failure.
    if (g.fitted)
        RevealWhenRendered();
}
// Below this client height (DIP) titles and help text are hidden, so the
// editor stays usable in small snap zones (for example a 4-row layout).
constexpr int kCompactHeight = 440;
void ApplyCompact(bool compact) {
    if (!g.rootGrid || compact == g.compact)
        return;
    g.compact = compact;
    const auto v =
        compact ? wux::Visibility::Collapsed : wux::Visibility::Visible;
    for (auto t : {g.listTitle, g.listHint, g.designTitle, g.designHint})
        if (t)
            t.Visibility(v);
    if (g.compatWarning && !g.compatWarning.Text().empty())
        g.compatWarning.Visibility(v);
    g.rootGrid.Padding(compact
                           ? wux::ThicknessHelper::FromLengths(16, 8, 16, 12)
                           : wux::ThicknessHelper::FromLengths(28, 20, 28, 24));
}
// Below this client width (DIP) the switches drop their text.
constexpr int kNarrowWidth = 720;
// v0.2.186: two footers. Wide: New layout, Undo, Import, Export, Restore
// defaults, Reset | Save, Close. Narrow: New layout, More (Undo, Import, Export,
// Restore defaults, Reset) | Save, Close. The switch uses XAML's own layout: the
// left group's real width against its column, so no button is ever cut - which is
// why v0.2.221.6 could add a sixth button without touching a width constant.
void ApplyFooter(int level) {
    if (!g.moreButton || level == g.footerLevel)
        return;
    g.footerLevel = level;
    const auto wide =
        level ? wux::Visibility::Collapsed : wux::Visibility::Visible;
    for (auto& b : g.overflow)
        b.Visibility(wide);
    if (g.undo)
        g.undo.Visibility(wide);
    g.moreButton.Visibility(level ? wux::Visibility::Visible
                                  : wux::Visibility::Collapsed);
    for (auto b : {g.save, g.closeButton})
        if (b)
            b.MinWidth(level ? 72 : 96);
    Wh_Log(L"EDITOR184 footer level=%d leftFull=%.0f", level, g.leftFull);
}
void CheckFooter() {
    if (!g.footer || !g.footerLeft || !g.moreButton || !g.save ||
        !g.closeButton)
        return;
    const double column = g.footer.ColumnDefinitions().GetAt(0).ActualWidth();
    if (column <= 0)
        return;
    if (g.footerLevel == 0) {
        // StackPanel arranges every child at its desired width, even when the
        // column clips it, so the sum is the width the wide footer needs.
        double sum = 0;
        int n = 0;
        for (const auto& child : g.footerLeft.Children()) {
            const auto fe = child.try_as<wux::FrameworkElement>();
            if (fe && fe.Visibility() == wux::Visibility::Visible &&
                fe.ActualWidth() > 0) {
                sum += fe.ActualWidth();
                ++n;
            }
        }
        if (n < 5)
            return;  // not laid out yet
        sum += 8.0 * (n - 1);
        g.leftFull = sum;
        if (sum > column + 0.5)
            ApplyFooter(1);
    } else if (g.leftFull > 0) {
        // Back to wide only if it fits with Save and Close at their wide width.
        const double save = g.save.ActualWidth(),
                     close = g.closeButton.ActualWidth();
        const double grow =
            std::max(96.0, save) - save + std::max(96.0, close) - close;
        if (g.leftFull <= column - grow - 0.5)
            ApplyFooter(0);
    }
}
void ApplyNarrow(bool narrow) {
    if (narrow == g.narrow)
        return;
    g.narrow = narrow;
    for (auto& r : g.rowsData)
        NarrowRow(r, narrow);
}
// Hides every row's text column when it would be too narrow to read; the
// preview, switch and buttons remain, and the preview's tooltip names the layout.
constexpr double kRowFixed =
    96 + 40 + 40 + 4 * 16 + 8 + 10 +
    16;  // preview, buttons, spacing, row and list padding, scroll bar
constexpr double kRowTextMin = 90;
void ApplyTiny(bool tiny) {
    if (tiny == g.tiny)
        return;
    g.tiny = tiny;
    for (auto& r : g.rowsData)
        if (r.text)
            r.text.Visibility(tiny ? wux::Visibility::Collapsed
                                   : wux::Visibility::Visible);
}
void Layout() {
    if (!g.window || !g.island)
        return;
    RECT rc{};
    GetClientRect(g.window, &rc);
    SetWindowPos(g.island, nullptr, 0, 0, rc.right - rc.left,
                 rc.bottom - rc.top, SWP_NOZORDER | SWP_SHOWWINDOW);
    const UINT dpi = GetDpiForWindow(g.window);
    if (dpi) {
        ApplyCompact(MulDiv(rc.bottom - rc.top, 96, int(dpi)) < kCompactHeight);
        const int width = MulDiv(rc.right - rc.left, 96, int(dpi));
        ApplyNarrow(width < kNarrowWidth);
        if (g.rootGrid) {
            const auto pad = g.rootGrid.Padding();
            const double available = width - pad.Left - pad.Right;
            ApplyTiny(available - kRowFixed -
                          (g.narrow ? kToggleNarrow : kToggleColumn) <
                      kRowTextMin);
        }
    }
}
// v0.2.219: the editor's window icon - one tile, four panes, the top right one lit. The same
// mark as the readme image, drawn at run time rather than embedded because a Windhawk mod is a
// single source file with nowhere to put a binary resource. Drawn square because the rounded
// corner of the full-size artwork is invisible at 16 px, and drawn per DPI so it stays crisp.
HICON MakeEditorIcon(int size) {
    if (size < 8 || size > 512)
        return nullptr;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;  // top-down, so row 0 is the top
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP colour =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!colour || !bits) {
        if (colour)
            DeleteObject(colour);
        return nullptr;
    }
    // Opaque throughout, so the dim panes are a precomputed blend rather than real alpha: the
    // mask below marks every pixel opaque and GDI does no blending here.
    constexpr DWORD kTile = 0xFF0078D4;  // Windows accent blue
    constexpr DWORD kPane =
        0xFF80BCEA;  // white at 50% over that blue, precomputed
    constexpr DWORD kLit = 0xFFFFFFFF;  // the selected zone
    // v0.2.219.1: the layout comes from the artwork's 96-unit tile - margin 12, pane 32, gap 8 -
    // but the GAP TAKES THE ODD PIXEL so that both margins stay exactly equal. Scaling each
    // coordinate independently, as the first version did, gave 16 px a 2 px left margin, a 1 px
    // gap and a 3 px right margin: the block sat left of centre and the divide was thinner than
    // the margin. Deriving pane from what is left, then the gap from what is left of that, keeps
    // the icon symmetric at every size: 16 px is 2/5/2/5/2.
    auto u = [size](int v) { return int((v * size + 48) / 96); };
    const int margin = u(12);
    int pane = (size - 2 * margin - u(8)) / 2;
    if (pane < 1)
        pane = 1;
    const int gap = size - 2 * margin - 2 * pane;
    const int lo = margin,
              hi = margin + pane +
                   gap;  // not `near`/`far`: both are Windows macros
    // rx="5" on the SVG's 32-unit pane: enough to take the hard edge off at 16 px while the
    // pane still reads as a square. Rounder than this and the four panes go blobby.
    const double radius = pane * 5.0 / 32.0;
    const struct {
        int x, y;
        DWORD fill;
    } panes[] = {
        {lo, lo, kPane}, {hi, lo, kLit}, {lo, hi, kPane}, {hi, hi, kPane}};
    auto inPane = [pane, radius](double x, double y, int ox, int oy) {
        x -= ox;
        y -= oy;
        if (x < 0 || y < 0 || x > pane || y > pane)
            return false;
        const bool nearX = x < radius || x > pane - radius;
        const bool nearY = y < radius || y > pane - radius;
        if (!nearX || !nearY)
            return true;  // only the four corners are rounded
        const double cx = x < radius ? radius : pane - radius;
        const double cy = y < radius ? radius : pane - radius;
        return (x - cx) * (x - cx) + (y - cy) * (y - cy) <= radius * radius;
    };
    // Supersampled, because a hard rectangle edge on a 16 px icon reads as a staircase. Averaging
    // sub-samples gives the corners the intermediate blues that make the mark look drawn rather
    // than plotted - the same reason text is not pure black on pure white.
    const int sub = size > 64 ? 4 : 8;
    const double step = 1.0 / sub, half = step / 2;
    auto* px = static_cast<DWORD*>(bits);
    for (int iy = 0; iy < size; ++iy) {
        for (int ix = 0; ix < size; ++ix) {
            unsigned r = 0, g = 0, b = 0;
            for (int sy = 0; sy < sub; ++sy) {
                for (int sx = 0; sx < sub; ++sx) {
                    const double fx = ix + sx * step + half,
                                 fy = iy + sy * step + half;
                    DWORD c = kTile;
                    for (const auto& q : panes)
                        if (inPane(fx, fy, q.x, q.y)) {
                            c = q.fill;
                            break;
                        }
                    r += (c >> 16) & 0xFFu;
                    g += (c >> 8) & 0xFFu;
                    b += c & 0xFFu;
                }
            }
            const unsigned n = unsigned(sub) * unsigned(sub);
            px[SIZE_T(iy) * size + ix] =
                0xFF000000u | ((r / n) << 16) | ((g / n) << 8) | (b / n);
        }
    }
    // CreateBitmap leaves contents undefined, so the mask is supplied zeroed: 0 = opaque.
    const SIZE_T stride = ((SIZE_T(size) + 31) / 32) * 4;
    std::vector<BYTE> zero(stride * SIZE_T(size), 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, zero.data());
    HICON icon = nullptr;
    if (mask) {
        ICONINFO info{};
        info.fIcon = TRUE;
        info.hbmColor = colour;
        info.hbmMask = mask;
        icon = CreateIconIndirect(
            &info);  // copies both bitmaps; ours are ours to free
        DeleteObject(mask);
    }
    DeleteObject(colour);
    return icon;
}
void SetEditorIcon(HWND window, UINT dpi) {
    if (!window)
        return;
    const int small = GetSystemMetricsForDpi(SM_CXSMICON, dpi);
    const int large = GetSystemMetricsForDpi(SM_CXICON, dpi);
    if (HICON i = MakeEditorIcon(small)) {
        if (auto old = reinterpret_cast<HICON>(
                SendMessageW(window, WM_SETICON, ICON_SMALL, LPARAM(i))))
            DestroyIcon(old);
    }
    if (HICON i = MakeEditorIcon(large)) {
        if (auto old = reinterpret_cast<HICON>(
                SendMessageW(window, WM_SETICON, ICON_BIG, LPARAM(i))))
            DestroyIcon(old);
    }
}
void ClearEditorIcon(HWND window) {
    if (!window)
        return;
    for (const WPARAM which : {WPARAM(ICON_SMALL), WPARAM(ICON_BIG)})
        if (auto old = reinterpret_cast<HICON>(
                SendMessageW(window, WM_SETICON, which, 0)))
            DestroyIcon(old);
}
void CloseEditor() {
    if (!g.window)
        return;
    ClearEditorIcon(g.window);
    const HWND w = g.window;
    g.list = nullptr;
    g.status = nullptr;
    g.save = nullptr;
    g.undo = nullptr;
    g.items = nullptr;
    g.root = nullptr;
    StopRenderWatch();
    g.listPage = nullptr;
    g.designPage = nullptr;
    g.designTitle = nullptr;
    g.designStatus = nullptr;
    g.rootGrid = nullptr;
    g.listTitle = nullptr;
    g.listHint = nullptr;
    g.designHint = nullptr;
    g.compatWarning = nullptr;
    g.compact = false;
    g.moreButton = nullptr;
    g.closeButton = nullptr;
    g.overflow.clear();
    g.narrow = false;
    g.focusSink = nullptr;
    g.dialog = nullptr;
    g.newButton = nullptr;
    g.footerLevel = 0;
    g.leftFull = 0;
    g.tiny = false;
    g.footer = nullptr;
    g.footerLeft = nullptr;
    g.columns = nullptr;
    g.rows = nullptr;
    g.designText = nullptr;
    g.canvasHost = nullptr;
    g.paint = nullptr;
    g.done = nullptr;
    g.designUndo = nullptr;
    g.designRedo = nullptr;
    g.d = Designer{};
    g.history.clear();
    g.native = nullptr;
    if (g.source) {
        try {
            g.source.Close();
        } catch (...) {
        }
        g.source = nullptr;
    }
    g.rowsData.clear();
    g.window = nullptr;
    g.island = nullptr;
    g.closing = false;
    // The class outlives the window and still points at this brush, so the next editor would
    // open against a freed GDI handle. Give the class a stock brush, which cannot be deleted.
    // SetClassLongPtrW needs a live window of the class, so this runs before DestroyWindow and
    // uses the local handle: g.window is already null by here.
    if (g.backgroundBrush)
        SetClassLongPtrW(w, GCLP_HBRBACKGROUND,
                         reinterpret_cast<LONG_PTR>(GetStockObject(
                             SystemDark() ? BLACK_BRUSH : WHITE_BRUSH)));
    DestroyWindow(w);
    if (g.backgroundBrush) {
        DeleteObject(g.backgroundBrush);
        g.backgroundBrush = nullptr;
    }
}
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_SIZE:
            Layout();
            return 0;
        case WM_TIMER:
            if (wp == kUncloakTimer) {
                RevealEditor(hwnd);
                return 0;
            }
            break;
        case WM_GETMINMAXINFO: {
            const UINT dpi = GetDpiForWindow(hwnd);
            auto* mm = reinterpret_cast<MINMAXINFO*>(lp);
            // v0.2.180: small enough for a 4-row or 8-column snap zone. A window
            // larger than its zone makes Windows skip Snap Assist (v0.2.179 log).
            mm->ptMinTrackSize = {MulDiv(420, dpi, 96), MulDiv(240, dpi, 96)};
            return 0;
        }
        case WM_SETFOCUS:
            if (g.island)
                SetFocus(g.island);
            return 0;
        case WM_SETTINGCHANGE:
            if (lp && wcscmp(reinterpret_cast<const wchar_t*>(lp),
                             L"ImmersiveColorSet") == 0)
                ApplyTheme();
            break;
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            ApplyTheme();
            break;
        case WM_CLOSE:
            ConfirmClose();
            return 0;
        case kCloseMessage:
            CloseEditor();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void WireDesigner(const wux::FrameworkElement& fe) {
    g.designPage = Named<wuxc::Grid>(fe, L"DesignPage");
    g.designTitle = Named<wuxc::TextBlock>(fe, L"DesignTitle");
    g.designStatus = Named<wuxc::TextBlock>(fe, L"DesignStatus");
    g.columns = Named<wuxc::ComboBox>(fe, L"Columns");
    g.rows = Named<wuxc::ComboBox>(fe, L"Rows");
    g.designText = Named<wuxc::TextBox>(fe, L"DesignText");
    g.canvasHost = Named<wuxc::Border>(fe, L"CanvasHost");
    g.paint = Named<wuxc::Canvas>(fe, L"Paint");
    g.done = Named<wuxc::Button>(fe, L"Done");
    g.designUndo = Named<wuxc::Button>(fe, L"DesignUndo");
    g.designRedo = Named<wuxc::Button>(fe, L"DesignRedo");
    for (int i = 1; i <= 8; ++i) {
        g.columns.Items().Append(winrt::box_value(std::to_wstring(i)));
        g.rows.Items().Append(winrt::box_value(std::to_wstring(i)));
    }
    // v0.2.179: zones scale proportionally (ids kept). If a zone would vanish
    // when shrinking, the previous rule applies: cells beyond the new size go.
    auto resize = [](const IInspectable&,
                     const wuxc::SelectionChangedEventArgs&) {
        if (g.d.syncing || !g.d.active || g.columns.SelectedIndex() < 0 ||
            g.rows.SelectedIndex() < 0)
            return;
        const int C = g.columns.SelectedIndex() + 1,
                  R = g.rows.SelectedIndex() + 1;
        const bool shrink =
            !g.d.cells.empty() &&
            (C < int(g.d.cells[0].size()) || R < int(g.d.cells.size()));
        Cells171 next = Rescale(g.d.cells, C, R);
        const bool cut = next.empty();
        if (cut) {
            next = Resize(g.d.cells, C, R);
            if (Normalize(next) > int(kCapacity)) {
                g.d.syncing = true;
                SyncDesignControls();
                g.designStatus.Text(L"A layout can have at most 16 zones.");
                return;
            }
        }
        DesignChange(next);
        if (cut && shrink)
            g.designStatus.Text(
                L"Not every zone fits at this size, so the cells beyond it were removed. Undo restores them.");
    };
    g.columns.SelectionChanged(resize);
    g.rows.SelectionChanged(resize);
    g.designText.TextChanged(
        [](const IInspectable&, const wuxc::TextChangedEventArgs&) {
            if (g.d.syncing || !g.d.active)
                return;
            const std::wstring t{g.designText.Text()};
            const Cells171 next = ToCells(t);
            if (!next.empty() && next != g.d.cells) {
                g.d.undo.push_back(g.d.cells);
                g.d.redo.clear();
                g.d.cells = next;
                g.d.syncing = true;
                g.columns.SelectedIndex(int(next[0].size()) - 1);
                g.rows.SelectedIndex(int(next.size()) - 1);
                g.d.syncing = false;
                DrawDesign();
            }
            DesignValidate();
        });
    g.canvasHost.SizeChanged(
        [](const IInspectable&, const wux::SizeChangedEventArgs&) {
            DrawDesign();
        });
    g.paint.PointerPressed(
        [](const IInspectable&, const wux::Input::PointerRoutedEventArgs& e) {
            int x, y;
            if (!g.d.active)
                return;
            if (const int i = DividerAt(e.GetCurrentPoint(g.paint).Position());
                i >= 0) {
                g.d.moving = true;
                g.d.divider = g.d.dividers[size_t(i)];
                g.d.base = g.d.cells;
                g.d.preview = g.d.cells;
                const int n = g.d.divider.vertical ? int(g.d.cells[0].size())
                                                   : int(g.d.cells.size());
                g.d.units = g.d.divider.line * kUnits / n;
                g.paint.CapturePointer(e.Pointer());
                DividerCursor(g.d.divider.vertical);
                DrawDesign();
                e.Handled(true);
                return;
            }
            if (!CellAt(e, x, y, false))
                return;
            g.d.dragging = true;
            g.d.x0 = g.d.x1 = x;
            g.d.y0 = g.d.y1 = y;
            g.paint.CapturePointer(e.Pointer());
            DrawDesign();
            e.Handled(true);
        });
    g.paint.PointerMoved([](const IInspectable&,
                            const wux::Input::PointerRoutedEventArgs& e) {
        int x, y;
        const auto p = e.GetCurrentPoint(g.paint).Position();
        if (g.d.moving) {
            DividerCursor(g.d.divider.vertical);
            const double at = g.d.divider.vertical ? (p.X - g.d.ox) / g.d.sw
                                                   : (p.Y - g.d.oy) / g.d.sh;
            int units = g.d.units;
            Cells171 next =
                SnapDivider(g.d.base, g.d.divider, at * kUnits, &units);
            if (!next.empty() && (units != g.d.units || next != g.d.preview)) {
                g.d.preview = std::move(next);
                g.d.units = units;
                DrawDesign();
            }
            return;
        }
        if (!g.d.dragging) {
            const int hover = g.d.active ? DividerAt(p) : -1;
            if (hover >= 0)
                DividerCursor(g.d.dividers[size_t(hover)].vertical);
            if (hover != g.d.hover) {
                g.d.hover = hover;
                DrawDesign();
            }
            return;
        }
        if (!CellAt(e, x, y, true) || (x == g.d.x1 && y == g.d.y1))
            return;
        g.d.x1 = x;
        g.d.y1 = y;
        DrawDesign();
    });
    g.paint.PointerExited(
        [](const IInspectable&, const wux::Input::PointerRoutedEventArgs&) {
            if (g.d.hover >= 0 && !g.d.moving) {
                g.d.hover = -1;
                DrawDesign();
            }
        });
    g.paint.PointerReleased(
        [](const IInspectable&, const wux::Input::PointerRoutedEventArgs& e) {
            if (g.d.moving) {
                g.d.moving = false;
                g.paint.ReleasePointerCapture(e.Pointer());
                Cells171 next = std::move(g.d.preview);
                g.d.preview.clear();
                g.d.base.clear();
                g.d.hover = -1;
                if (next.empty() || next == g.d.cells) {
                    DrawDesign();
                    return;
                }
                DesignChange(next);
                return;
            }
            if (!g.d.dragging)
                return;
            g.d.dragging = false;
            g.paint.ReleasePointerCapture(e.Pointer());
            Cells171 next = g.d.cells;
            if (!Paint171(next, g.d.x0, g.d.y0, g.d.x1, g.d.y1)) {
                DrawDesign();
                g.designStatus.Text(L"A layout can have at most 16 zones.");
                g.designStatus.Foreground(Brush(ErrorColor()));
                return;
            }
            if (next == g.d.cells) {
                DrawDesign();
                return;
            }
            DesignChange(next);
        });
    g.paint.PointerCaptureLost(
        [](const IInspectable&, const wux::Input::PointerRoutedEventArgs&) {
            if (g.d.moving) {
                g.d.moving = false;
                g.d.preview.clear();
                g.d.base.clear();
                DrawDesign();
            }
            if (g.d.dragging) {
                g.d.dragging = false;
                DrawDesign();
            }
        });
    g.designUndo.Click([](auto&&, auto&&) {
        if (g.d.undo.empty())
            return;
        g.d.redo.push_back(g.d.cells);
        g.d.cells = g.d.undo.back();
        g.d.undo.pop_back();
        SyncDesignControls();
    });
    g.designRedo.Click([](auto&&, auto&&) {
        if (g.d.redo.empty())
            return;
        g.d.undo.push_back(g.d.cells);
        g.d.cells = g.d.redo.back();
        g.d.redo.pop_back();
        SyncDesignControls();
    });
    g.done.Click([](auto&&, auto&&) { DesignDone(); });
    auto cancel = Named<wuxc::Button>(fe, L"Cancel");
    cancel.Click([](auto&&, auto&&) {
        CloseDesigner();
        SetStatus(L"");
    });
    using winrt::Windows::System::VirtualKey;
    using winrt::Windows::System::VirtualKeyModifiers;
    AddAccelerator(g.designUndo, VirtualKey::Z, VirtualKeyModifiers::Control);
    AddAccelerator(g.designRedo, VirtualKey::Y, VirtualKeyModifiers::Control);
    AddAccelerator(cancel, VirtualKey::Escape);
}
bool CreateEditor() {
    const HINSTANCE inst = GetModuleHandleW(nullptr);
    g.dark = SystemDark();
    POINT pt{};
    GetCursorPos(&pt);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi);
    g.work = mi.rcWork;
    g.window = CreateWindowExW(0, kWindowClass, L"Snap layouts",
                               WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                               CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                               CW_USEDEFAULT, nullptr, nullptr, inst, nullptr);
    if (!g.window) {
        Wh_Log(L"EDITOR171 window failed %lu", GetLastError());
        return false;
    }
    // No Mica: v0.2.175 showed the system-XAML island does not let a transparent
    // root reveal the DWM backdrop (black in dark mode). Solid colours match Settings.
    const UINT dpi = GetDpiForWindow(g.window);
    SetEditorIcon(g.window, dpi);
    const int w = MulDiv(780, dpi, 96), h = MulDiv(680, dpi, 96);
    const RECT& wa = mi.rcWork;
    SetWindowPos(g.window, nullptr, wa.left + ((wa.right - wa.left) - w) / 2,
                 wa.top + ((wa.bottom - wa.top) - h) / 2, w, h, SWP_NOZORDER);
    try {
        g.source = wux::Hosting::DesktopWindowXamlSource();
        g.native = g.source.as<IDesktopWindowXamlSourceNative2>();
        winrt::check_hresult(g.native->AttachToWindow(g.window));
        winrt::check_hresult(g.native->get_WindowHandle(&g.island));
        const auto root = LoadRoot();
        if (!root)
            throw winrt::hresult_error(E_FAIL);
        const auto fe = root.as<wux::FrameworkElement>();
        g.root = fe;
        g.fitted = false;
        g.fitPass = 0;
        fe.LayoutUpdated([](const IInspectable&, const IInspectable&) {
            if (!g.fitted)
                FitToRows();
        });
        g.listPage = Named<wuxc::Grid>(fe, L"ListPage");
        g.rootGrid = Named<wuxc::Grid>(fe, L"Root");
        g.listTitle = Named<wuxc::TextBlock>(fe, L"ListTitle");
        g.listHint = Named<wuxc::TextBlock>(fe, L"ListHint");
        g.compatWarning = Named<wuxc::TextBlock>(fe, L"CompatWarning");
        // The cap is a constant, so the sentence that states it is built here rather than
        // written into the XAML, where it would drift the next time kActive changes.
        if (g.listHint)
            g.listHint.Text(std::wstring(g.listHint.Text()) + L" The first " +
                            std::to_wstring(kActive) +
                            L" enabled, valid and distinct layouts are shown.");
        g.designHint = Named<wuxc::TextBlock>(fe, L"DesignHint");
        g.list = Named<wuxc::ListView>(fe, L"List");
        g.status = Named<wuxc::TextBlock>(fe, L"Status");
        g.save = Named<wuxc::Button>(fe, L"Save");
        g.undo = Named<wuxc::Button>(fe, L"Undo");
        WireDesigner(fe);
        ApplyTheme();
        g.items = winrt::single_threaded_observable_vector<IInspectable>();
        g.list.ItemsSource(g.items);
        g.items.VectorChanged([](auto&&, auto&&) {
            if (g.status && !g.restoring) {
                MarkDirty();
                Refresh();
            }
        });
        // A drag reorder arrives as a removal and an insertion; record the list once, before it starts.
        g.list.DragItemsStarting(
            [](const IInspectable&, const wuxc::DragItemsStartingEventArgs&) {
                Snapshot();
            });
        Named<wuxc::Button>(fe, L"New").Click([](auto&&, auto&&) {
            OpenDesigner(-1);
        });
        g.undo.Click([](auto&&, auto&&) { Undo(); });
        Named<wuxc::Button>(fe, L"Close").Click([](auto&&, auto&&) {
            PostMessageW(g.window, WM_CLOSE, 0, 0);
        });
        static constexpr void (*kOverflowActions[])() = {
            ImportLayouts, ExportLayouts, RestoreDefaults, ConfirmReset};
        static constexpr const wchar_t* kOverflowNames[] = {
            L"Import", L"Export", L"Defaults", L"Reset"};
        static constexpr const wchar_t* kOverflowLabels[] = {
            L"Import", L"Export", L"Restore defaults", L"Reset"};
        g.overflow.clear();
        wuxc::MenuFlyout more;
        // In the narrow footer More holds Undo too (Ctrl+Z still works).
        wuxc::MenuFlyoutItem moreUndo;
        moreUndo.Text(L"Undo");
        moreUndo.Click([](auto&&, auto&&) { Undo(); });
        more.Items().Append(moreUndo);
        more.Items().Append(wuxc::MenuFlyoutSeparator());
        more.Opening([](const IInspectable& sender, const IInspectable&) {
            const auto menu = sender.try_as<wuxc::MenuFlyout>();
            if (!menu || !g.undo || !menu.Items().Size())
                return;
            if (auto item =
                    menu.Items().GetAt(0).try_as<wuxc::MenuFlyoutItem>())
                item.IsEnabled(g.undo.IsEnabled());
        });
        static_assert(
            sizeof(kOverflowActions) / sizeof(kOverflowActions[0]) ==
                    sizeof(kOverflowNames) / sizeof(kOverflowNames[0]) &&
                sizeof(kOverflowNames) / sizeof(kOverflowNames[0]) ==
                    sizeof(kOverflowLabels) / sizeof(kOverflowLabels[0]),
            "the three overflow tables must stay in step");
        for (size_t i = 0;
             i < sizeof(kOverflowActions) / sizeof(kOverflowActions[0]); ++i) {
            auto b = Named<wuxc::Button>(fe, kOverflowNames[i]);
            const auto action = kOverflowActions[i];
            b.Click([action](auto&&, auto&&) { action(); });
            g.overflow.push_back(b);
            wuxc::MenuFlyoutItem item;
            item.Text(kOverflowLabels[i]);
            item.Click([action](auto&&, auto&&) { action(); });
            more.Items().Append(item);
        }
        g.moreButton = Named<wuxc::Button>(fe, L"More");
        g.moreButton.Flyout(more);
        g.closeButton = Named<wuxc::Button>(fe, L"Close");
        g.newButton = Named<wuxc::Button>(fe, L"New");
        g.footer = Named<wuxc::Grid>(fe, L"Footer");
        g.footerLeft = Named<wuxc::StackPanel>(fe, L"FooterLeft");
        g.footer.SizeChanged([](auto&&, auto&&) { CheckFooter(); });
        g.focusSink = Named<wuxc::ContentControl>(fe, L"FocusSink");
        g.focusSink.KeyDown(
            [](const IInspectable&, const wux::Input::KeyRoutedEventArgs& e) {
                using winrt::Windows::System::VirtualKey;
                if (e.Key() != VirtualKey::Down && e.Key() != VirtualKey::Up)
                    return;
                e.Handled(true);
                FocusRow(e.Key() == VirtualKey::Up);
            });
        // Keyboard on the focused row: Enter designs it, Space switches it on or off.
        g.list.PreviewKeyDown([](const IInspectable&,
                                 const wux::Input::KeyRoutedEventArgs& e) {
            using winrt::Windows::System::VirtualKey;
            if (e.Key() != VirtualKey::Enter && e.Key() != VirtualKey::Space)
                return;
            const auto item = e.OriginalSource().try_as<wuxc::ListViewItem>();
            const auto grid =
                item ? item.Content().try_as<wuxc::Grid>() : nullptr;
            if (!grid)
                return;
            const int id = winrt::unbox_value_or<int>(grid.Tag(), -1);
            if (!Find(id))
                return;
            e.Handled(true);
            if (e.Key() == VirtualKey::Enter) {
                OpenDesigner(id);
                return;
            }
            for (const auto& child : grid.Children())
                if (auto toggle = child.try_as<wuxc::ToggleSwitch>()) {
                    toggle.IsOn(!toggle.IsOn());
                    break;
                }
        });
        g.save.Click([](auto&&, auto&&) { SaveList(); });
        using winrt::Windows::System::VirtualKey;
        using winrt::Windows::System::VirtualKeyModifiers;
        AddAccelerator(g.undo, VirtualKey::Z, VirtualKeyModifiers::Control);
        AddAccelerator(g.save, VirtualKey::S, VirtualKeyModifiers::Control);
        // Esc on the list page closes like Close (with the save prompt). The
        // designer keeps Esc as Cancel: while it is open this one stays unhandled.
        {
            wux::Input::KeyboardAccelerator esc;
            esc.Key(VirtualKey::Escape);
            esc.Invoked(
                [](const IInspectable&,
                   const wux::Input::KeyboardAcceleratorInvokedEventArgs& a) {
                    if (g.d.active || g.closing || !g.window)
                        return;
                    a.Handled(true);
                    PostMessageW(g.window, WM_CLOSE, 0, 0);
                });
            g.listPage.KeyboardAccelerators().Append(esc);
            // v0.2.214.3: this accelerator is on the whole list page, so XAML offered its
            // "Esc" tooltip whenever the pointer rested anywhere on it - including over a row,
            // where it looked like a stray popup that only went away on the next click. The
            // buttons keep their tooltips (Ctrl+Z on Undo is worth showing); a page-wide one
            // tells the user nothing about what they are pointing at.
            g.listPage.KeyboardAcceleratorPlacementMode(
                wux::Input::KeyboardAcceleratorPlacementMode::Hidden);
        }
        // Once loaded the buttons can be measured, so the footer and rows adapt
        // to the opening width even before the first resize.
        g.list.Loaded([](auto&&, auto&&) {
            FocusList();
            Layout();
        });
        g.source.Content(root);
        Entries entries;
        if (!ReadStore(entries))
            entries = Defaults171();
        LoadEntries(entries);
        MarkDirty(false);
        UpdateUndoButton();
        SetStatus(L"");
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"EDITOR171 XAML failed hr=0x%08X %ls", unsigned(e.code()),
               e.message().c_str());
        CloseEditor();
        return false;
    } catch (...) {
        Wh_Log(L"EDITOR171 XAML failed");
        CloseEditor();
        return false;
    }
    Layout();
    CloakEditor(g.window, true);
    SetTimer(g.window, kUncloakTimer, kUncloakFallbackMs, nullptr);
    ShowWindow(g.window, SW_SHOW);
    Wh_Log(L"EDITOR171 opened dark=%d dpi=%u", int(g.dark), dpi);
    return true;
}
void ShowEditor() {
    if (g.window) {
        if (IsIconic(g.window))
            ShowWindow(g.window, SW_RESTORE);
        SetForegroundWindow(g.window);
        FocusList();
        return;
    }
    CreateEditor();
}
bool HotkeyFromSetting(UINT& mods, UINT& vk);
LRESULT CALLBACK ServiceProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_HOTKEY && wp == kHotkeyId) {
        ShowEditor();
        return 0;
    }
    if (msg == kHotkeyReload) {
        UnregisterHotKey(hwnd, kHotkeyId);
        UINT mods = 0, vk = 0;
        if (HotkeyFromSetting(mods, vk)) {
            const BOOL ok = RegisterHotKey(hwnd, kHotkeyId, mods, vk);
            Wh_Log(
                L"EDITOR171 hotkey changed mods=0x%X vk=0x%X registered=%d error=%lu",
                mods, vk, int(ok), ok ? 0 : GetLastError());
        } else
            Wh_Log(L"EDITOR171 hotkey disabled");
        return 0;
    }
    if (msg == kOpenEditor) {
        const unsigned card = unsigned(wp);
        Wh_Log(L"EDITOR171 opened from Win+Z card=%u", card);
        ShowEditor();
        // After ShowEditor, so the list exists to find the row in.
        if (card)
            OpenDesignerForCard(card);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
// Remembered so a settings change can tell a new shortcut, which does need the process back,
// from every other setting, which does not. Written on the thread that reads the setting and
// read on Windhawk's settings callback thread, so it is a fixed buffer under a lock: a bare
// std::wstring read while the other thread reallocates it is a torn pointer, not a stale value.
// `valid` is separate from the contents because an empty shortcut is a legitimate value and
// would otherwise be indistinguishable from "not read yet", swallowing the first change.
SRWLOCK g_hotkeySeenLock = SRWLOCK_INIT;
wchar_t g_hotkeySeen[64] = {};
bool g_hotkeySeenValid = false;
void RememberHotkey(const std::wstring& v) {
    AcquireSRWLockExclusive(&g_hotkeySeenLock);
    lstrcpynW(g_hotkeySeen, v.c_str(), ARRAYSIZE(g_hotkeySeen));
    g_hotkeySeenValid = true;
    ReleaseSRWLockExclusive(&g_hotkeySeenLock);
}
// Returns true when the shortcut differs from the one last read. Not yet read is not a change.
bool HotkeyChanged(const std::wstring& now) {
    AcquireSRWLockExclusive(&g_hotkeySeenLock);
    const bool changed = g_hotkeySeenValid && now != g_hotkeySeen;
    lstrcpynW(g_hotkeySeen, now.c_str(), ARRAYSIZE(g_hotkeySeen));
    g_hotkeySeenValid = true;
    ReleaseSRWLockExclusive(&g_hotkeySeenLock);
    return changed;
}
bool HotkeyFromSetting(UINT& mods, UINT& vk) {
    const auto value = Wh_GetStringSetting(L"EditorHotkey");
    std::wstring v = value ? value : L"";
    if (value)
        Wh_FreeStringSetting(value);
    RememberHotkey(v);
    vk = 'Z';
    if (v == L"none")
        return false;
    if (v == L"ctrlwinaltz")
        mods = MOD_CONTROL | MOD_WIN | MOD_ALT;
    else if (v == L"ctrlaltz")
        mods = MOD_CONTROL | MOD_ALT;
    else if (v == L"ctrlwinz")
        mods = MOD_CONTROL | MOD_WIN;
    else
        mods = MOD_WIN | MOD_SHIFT;
    mods |= MOD_NOREPEAT;
    return true;
}
// Runs on the editor process's main thread, in place of explorer.exe's own entry point (HOST016),
// until the process ends. `open` asks for the editor window at once: the process was started by a
// right-click on `card`, or 0 for the list, because no editor was running at the time.
void Run(bool open, unsigned card) {
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    // The process is a copy of explorer.exe, so without an identity of its own the taskbar would
    // group the editor with File Explorer's windows. Set before any window exists, as required.
    const HRESULT idResult = SetCurrentProcessExplicitAppUserModelID(
        L"Windhawk." WH_MOD_ID L".Editor");
    // Explorer is per-monitor aware already; saying so for this thread keeps the editor sharp
    // whatever the host process declares.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    Wh_Log(L"EDITOR016 run pid=%lu identity=0x%08X open=%d card=%u",
           GetCurrentProcessId(), unsigned(idResult), int(open), card);
    Migrate();
    SeedBuiltIns();
    SeedShowcase();
    const HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = ServiceProc;
    wc.hInstance = inst;
    wc.lpszClassName = kMessageClass;
    RegisterClassExW(&wc);
    WNDCLASSEXW ec{sizeof(ec)};
    ec.lpfnWndProc = WindowProc;
    ec.hInstance = inst;
    ec.lpszClassName = kWindowClass;
    ec.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    ec.hbrBackground = reinterpret_cast<HBRUSH>(
        GetStockObject(SystemDark() ? BLACK_BRUSH : WHITE_BRUSH));
    RegisterClassExW(&ec);
    g.messageWindow = CreateWindowExW(0, kMessageClass, L"", 0, 0, 0, 0, 0,
                                      HWND_MESSAGE, nullptr, inst, nullptr);
    try {
        g.manager =
            wux::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    } catch (...) {
        Wh_Log(L"EDITOR171 XAML framework unavailable");
    }
    UINT mods = 0, vk = 0;
    if (!g.messageWindow)
        Wh_Log(L"EDITOR171 service window failed %lu", GetLastError());
    else if (HotkeyFromSetting(mods, vk)) {
        const BOOL ok = RegisterHotKey(g.messageWindow, kHotkeyId, mods, vk);
        Wh_Log(L"EDITOR171 hotkey mods=0x%X vk=0x%X registered=%d error=%lu",
               mods, vk, int(ok), ok ? 0 : GetLastError());
    } else
        Wh_Log(L"EDITOR171 hotkey disabled");
    if (open && g.messageWindow)
        PostMessageW(g.messageWindow, kOpenEditor, WPARAM(card), 0);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        BOOL handled = FALSE;
        if (g.native)
            g.native->PreTranslateMessage(&msg, &handled);
        if (!handled) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
}
// A settings change, on Windhawk's thread. Only the shortcut concerns a running editor; everything
// else it reads when it next opens. The shortcut is registered again on the editor's own thread,
// which owns it. Build 15 restarted the whole process for this, which Windhawk 2.0's tool-mod
// header offered (bReload) and the snippet that also runs on 1.7.3 does not.
void SettingsChanged() {
    const auto hotkey = Wh_GetStringSetting(L"EditorHotkey");
    const std::wstring now = hotkey ? hotkey : L"";
    if (hotkey)
        Wh_FreeStringSetting(hotkey);
    const bool changed = HotkeyChanged(now);
    const HWND w = g.messageWindow;
    const bool posted = changed && w && PostMessageW(w, kHotkeyReload, 0, 0);
    Wh_Log(L"EDITOR171 settings changed hotkey=%d posted=%d", int(changed),
           int(posted));
}
}  // namespace editor171

// EDITOR171-END

// -----------------------------------------------------------------------------
// The callbacks Windhawk calls, in every process the mod is loaded into
// -----------------------------------------------------------------------------
// HOST016-DISPATCH-BEGIN
// Each process has one role for its whole life (host016::RoleOf), and each callback does that
// role's part. An explorer.exe runs the Snap hooks and makes sure the session has an editor; the
// editor's copy of explorer.exe runs the editor and nothing else.
namespace host016 {
Role g_hostRole = Role::kNone;
bool g_hostOpen = false;
unsigned g_hostCard = 0;
HANDLE g_hostInstance = nullptr;  // held for the editor process's whole life
// The editor process's main thread starts here instead of in explorer.exe. Nothing may escape it
// unlogged: this thread is the process, so an exception would end it without a word in the log.
void WINAPI EditorEntryPoint() {
    try {
        editor171::Run(g_hostOpen, g_hostCard);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"HOST016 editor failed hr=0x%08X %ls", unsigned(e.code()),
               e.message().c_str());
        ExitProcess(1);
    } catch (...) {
        Wh_Log(L"HOST016 editor failed");
        ExitProcess(1);
    }
    ExitProcess(0);
}
// One editor per session. A previous one may still be ending after a mod update or reload, so it
// gets a few seconds, as Windhawk 2.0's tool-mod header gives it.
bool AcquireInstance() {
    constexpr ULONGLONG kWaitMs = 3000;
    const ULONGLONG start = GetTickCount64();
    for (bool waited = false;; waited = true) {
        HANDLE m = CreateMutexW(nullptr, FALSE, kInstanceMutex);
        const DWORD error = GetLastError();
        const bool previous =
            m ? error == ERROR_ALREADY_EXISTS : error == ERROR_ACCESS_DENIED;
        if (!m && !previous) {
            Wh_Log(L"HOST016 instance mutex failed error=%lu", error);
            return false;
        }
        const ULONGLONG elapsed = GetTickCount64() - start;
        if (!previous) {
            if (waited)
                Wh_Log(L"HOST016 previous editor ended after %llu ms", elapsed);
            g_hostInstance = m;
            return true;
        }
        if (m)
            CloseHandle(m);
        if (elapsed >= kWaitMs) {
            Wh_Log(L"HOST016 another editor is running");
            return false;
        }
        Sleep(100);
    }
}
BOOL EditorProcessInit() {
    // Returning FALSE would unload the mod and let explorer.exe's own entry point run: a File
    // Explorer window nobody asked for. So this process ends instead, as the snippet's does.
    if (!AcquireInstance())
        ExitProcess(1);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(
        reinterpret_cast<BYTE*>(dos) + dos->e_lfanew);
    void* entry =
        reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint;
    if (!Wh_SetFunctionHook(entry, reinterpret_cast<void*>(EditorEntryPoint),
                            nullptr)) {
        Wh_Log(L"HOST016 entry point hook refused");
        ExitProcess(1);
    }
    Wh_Log(L"TOOL171 init build=%ls pid=%lu open=%d card=%u", WH_MOD_VERSION,
           GetCurrentProcessId(), int(g_hostOpen), g_hostCard);
    return TRUE;
}
}  // namespace host016

BOOL Wh_ModInit() {
    using namespace host016;
    // Only the x64 build is supported. On an ARM64 device Windhawk builds and loads the ARM64
    // build (@architecture x86-64), and it stops here: nothing below has been verified on it.
    if constexpr (!kX64Unwind) {
        Wh_Log(L"HOST016 not an x64 build, mod off");
        return FALSE;
    }
    WCHAR path[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    const wchar_t* slash =
        n && n < ARRAYSIZE(path) ? wcsrchr(path, L'\\') : nullptr;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) {
        Wh_Log(L"HOST016 no command line");
        return FALSE;
    }
    g_hostRole = RoleOf(slash ? slash + 1 : nullptr, argc, argv, WH_MOD_ID,
                        &g_hostOpen, &g_hostCard);
    LocalFree(argv);
    Wh_Log(L"HOST016 role=%d", int(g_hostRole));
    switch (g_hostRole) {
        case Role::kEditor:
            return EditorProcessInit();
        case Role::kExplorer:
            return ExplorerModInit();
        default:
            return FALSE;
    }
}

void Wh_ModAfterInit() {
    using namespace host016;
    if (g_hostRole != Role::kExplorer)
        return;
    ExplorerModAfterInit();
    // Start the session's editor if it has none yet. Another explorer.exe (a folder window in a
    // separate process) or a restarted Explorer finds the running one and starts nothing.
    if (EditorRunning())
        Wh_Log(L"HOST016 editor already running");
    else
        LaunchEditor(false, 0);
}

void Wh_ModBeforeUninit() {
    if (host016::g_hostRole == host016::Role::kExplorer)
        ExplorerModBeforeUninit();
}

void Wh_ModUninit() {
    // The editor's process exists only for the mod, and ends with it, as the snippet's does.
    if (host016::g_hostRole == host016::Role::kEditor) {
        Wh_Log(L"HOST016 editor ends with the mod");
        ExitProcess(0);
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    using namespace host016;
    if (g_hostRole == Role::kExplorer)
        return ExplorerModSettingsChanged(bReload);
    if (g_hostRole == Role::kEditor)
        editor171::SettingsChanged();
    if (bReload)
        *bReload = FALSE;
    return TRUE;
}
// HOST016-DISPATCH-END

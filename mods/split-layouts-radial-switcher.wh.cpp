// ==WindhawkMod==
// @id              split-layouts-radial-switcher
// @name            Split Layouts, Radial Switcher & Start Menu Hub
// @description     Split layouts for windows with a radial Alt+Tab wheel, and a Start menu that takes the place of the hidden taskbar: tray icons, quick controls, open apps, a clock and power buttons
// @version         1.0
// @author          khorkovenko
// @github          https://github.com/khorkovenko
// @include         windhawk.exe
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @compilerOptions -ldwmapi -lshcore -lgdi32 -lgdiplus -lshell32 -ladvapi32 -ldxgi -lole32 -lcomctl32 -loleaut32 -lruntimeobject -lpowrprof -lwbemuuid -lwlanapi -lshlwapi -lcfgmgr32 -lbcrypt
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Split Layouts, Radial Switcher & Start Menu Hub
Two sets of features for a desktop that is arranged with the mouse and the
keyboard, in one mod:

- **Split layouts and a radial Alt+Tab** (part 1): drag windows to the top or
  the screen edges to arrange them in split layouts, resize and scroll split
  windows together, and switch between windows and split groups with a wheel.
- **Start Menu Hub** (part 2): the taskbar is hidden completely, and the Start
  menu takes over what it offered: the tray icons, quick controls, the open
  windows, a clock and one-click power buttons.

Every feature has its own switch in the settings, and the whole Start menu
part can be turned off with a single one ("Start Menu Hub"). The two parts
don't depend on each other.

The first part runs in a process of its own (a Windhawk tool process); the
second in Explorer and in the Start menu's process.

# Part 1: Split layouts and radial switcher
Split layouts for windows, and a radial Alt+Tab that knows about them. Windows
placed side by side can be resized and scrolled together, a window can be glued
to a split, and Alt+Tab shows a split as one item. All of it uses the same
detection of split windows, and each feature can be turned off in the settings.

## Split layouts
Drag a window to a screen edge or corner: the left or right edge selects the
left or right half, the top or bottom edge the top or bottom half, and a corner
the matching quarter. A preview shows the area the window will be stretched
to, and releasing the mouse places the window there.

The setting "Split layouts" is the switch for all of this part: turned off,
nothing here is done (no placing at the edges, no offer of windows, no
resizing, gluing or scrolling together), and windows snap as Windows has it.

After the first window is placed, the next empty zone of the same layout shows
your other open windows. Click one to place it there. The X on a window closes
that window. Press Esc, click the X in the top right corner, click empty space
or switch to another window to stop choosing; all windows stay as they are.

A zone that already has a window is skipped: placing a window in the left half
next to a window that fills the right half doesn't open the chooser. Only the
window that is seen in the middle of the zone counts, not one hidden behind
others. Turn off "Don't offer windows for a zone that already has a window" to
be asked for every zone.

With several monitors, the windows of all monitors are offered, and a window
chosen from another monitor is moved to the zone. With "Split layouts: offer
only the windows of the same monitor" enabled, only the windows that are on the monitor of the
layout are offered; minimized windows count for the monitor they are restored
to. When the offered windows are on more than one screen, each has the number
of its screen before its title, in the color of that screen, and a line of
that color along its top (the setting "Show the number of its screen on each
open window" turns this off).

While "Split layouts" is on, Windows doesn't maximize or snap windows dragged
to the screen edges, and doesn't show its gray previews. The mod turns this
off for the current session only, with
`SystemParametersInfo(SPI_SETDOCKMOVING)` without saving it, and turns it back
on when "Split layouts" is turned off or the mod is disabled. Nothing is
written to the registry.

The built-in Windows snap layouts bar still appears when a window is dragged
to the top of the screen. To hide it, turn off "Show snap layouts when I drag
a window to the top of my screen" in Settings > System > Multitasking > Snap
windows. The mod doesn't change this Windows setting.

## Dragging a window as its icon
While a window is dragged by its title bar with the mouse, the window itself
isn't drawn: its icon, four times the size of the mouse pointer, follows the
pointer in its place, and the window is shown again where it is let go. A
window that is drawn anew for every step of the mouse is what makes dragging
slow on a screen that is sent over a network, or on a computer that saves
energy. The window still moves underneath, so the screen edges, the previews
and gluing work as before, and Esc puts it back.

Let go on another screen than the one it was on, the window is maximized
there at once, unless it was placed in a zone or can't be maximized.

For the time of the drag the window is made transparent (the layered window
style), and it is put back as it was at the end. A window of a program that
runs as administrator, or one that draws its own transparency, is dragged as
usual. The setting "Drag windows as their icon" turns all of this off.

## Resizing split windows together
Drag the border between the windows of a split arrangement, and the windows on
the other side of it are resized at the same time, so the windows keep filling
the screen without gaps or overlaps, like in Split View on a Mac. In a layout
with more than two windows, the whole divider moves: dragging the border
between the two upper quarters also moves the border between the lower ones.

A divider can't be moved closer than a tenth of the screen to its edge. When
a window has a minimum size and can't get as small as asked, the divider moves
back to where that window ends once the mouse is released. The windows stay a
split arrangement afterwards: they still appear as one Alt+Tab item, scroll
together and can be resized again. Dragging an outer border, the one at the
screen edge, resizes only that window. Can be turned off with "Resize split
windows together".

## Gluing windows to a split
Move or resize a window until its border touches the border of a window that is
in a zone, for example a window in the right half. A preview shows the empty
zone next to that window, and releasing the mouse places the window there: it
gets the same height (or, above and below, the same width) as the window it
touches and fills the rest of the layout on that side. It works for every
layout and from every side: a window touching the left border of the upper
right quarter becomes the upper left quarter, and a window touching its lower
border becomes the lower right quarter. Nothing happens when the zone is taken,
or when
the split window is hidden behind other windows at that border. Can be turned
off with "Glue a window to a split window when their borders touch".

## Radial Alt+Tab
Replaces the Alt+Tab switcher with a full-screen view split into two halves:

- **Top half:** a large live preview of the selected window, with its number
  and full title.
- **Bottom half:** a wheel with the icon and number of each open window, and its
  title outside the wheel. Each window keeps its place on the wheel; only the
  numbers change, following the Alt+Tab order. A thumbstick in the center moves
  with the mouse and springs back to the center when the mouse stops, and a
  pointer marks the selected window.

Windows that are in zones of the same split layout, for example two windows
side by side or one above the other, appear as **one item**: the wheel shows
their icons side by side, the titles are joined with `|`, the preview shows the
whole arrangement, and switching to the item brings all of them back to the
front, also with a quick Alt+Tab. Groups are recognized from the window
positions, so they work however the windows were arranged and wherever the
border between them is, and a group splits up as soon as one of its windows is
moved away, resized on its own or minimized. The zones of a layout don't all
have to be taken: two of four quarters are a group already. A window keeps its
place on the wheel when other windows join it in a split, so the group appears
where the first window was.

With several monitors, "Alt+Tab shows only the windows of the current monitor"
gives each monitor its own Alt+Tab: the view lists only the windows on the
monitor with the mouse pointer, and a quick Alt+Tab switches between the last
two windows of that monitor. Minimized windows belong to the monitor they are
restored to. When the setting is off, all windows are listed.

- Hold **Alt** and press **Tab**. If you release Alt quickly, you switch to the
  previous window without seeing the wheel, like the default Alt+Tab.
- Keep holding Alt and the view opens. While it's open, the mouse cursor is
  hidden and doesn't move. Push the mouse toward a window to select it.
- Release **Alt** to switch to the selected window. No click is needed.
- With several screens, each icon has a badge with the number of the window's
  screen, in the color of that screen. There are none while all windows are on
  one screen, or when the view lists the windows of one monitor only.
- Tab goes to the next window; Shift+Tab or Caps Lock goes back. The arrow keys
  and the mouse wheel also change the selection. Other keys don't reach the app
  while Alt+Tab is held, and Caps Lock doesn't switch on or off.
- Left click switches right away. Right click closes the selected window (or all
  windows of a group) and keeps the view open, so you can close several windows
  in a row; the wheel updates as soon as the window is gone. If a window asks a
  question before closing, for example about unsaved changes, the view closes
  and switches to that question. With "Force-close windows that ask before
  closing" enabled, such an app is ended without asking instead. Only a
  question that opens as a standard dialog box after the right click counts:
  an app that just takes long to close, shows a progress window while it saves,
  asks inside its own window or in a dialog of its own kind, or is a Microsoft
  Store app whose own process can't be told apart is never ended.
  **Esc** cancels and leaves all windows as they are.

The previews and the Alt+Tab view appear instantly, without animations.
Dragging feedback and the thumbstick are drawn once per screen refresh, in sync
with the vertical blank of the monitor in use, whatever its refresh rate (for
example 60, 144 or 240 Hz).

## Scrolling split windows together
When the mouse is over a window that fills a split layout together with other
windows, hold **Ctrl** and turn the mouse wheel to scroll all of them at once.
Hold **Ctrl + Shift** to scroll them horizontally (tilting the wheel with Ctrl
held works too). Each window is scrolled at the same relative position as the
mouse, and the apps don't zoom.

Ctrl can be pressed before or after the mouse reaches the split, and it works
as usual until the wheel is turned over a split. Only from that moment the mod
hides the key from the apps, so they scroll instead of zooming. With any other
key, a click, or once the mouse leaves the split, the apps get Ctrl back, so
shortcuts like Ctrl+C and Ctrl+click keep working. Over other windows Ctrl +
mouse wheel keeps its usual meaning, such as zooming in a browser. The mod
watches the mouse only while a Ctrl key is down.

The window under the mouse gets the wheel as usual. For the other windows the
mod repeats the wheel at the matching position: the mouse pointer jumps there
and back in one step, which normally isn't visible. This needs "Scroll inactive
windows when I hover over them" in Settings > Bluetooth & devices > Mouse, which
is on by default.

With the "Enabled, without moving the pointer" option, or when that Windows
setting is off, the mod sends the scroll messages straight to the other windows
instead. The pointer never moves, but some apps, such as Firefox and Microsoft
Store apps, ignore these messages and only the window under the mouse scrolls.

## Floating windows
Floating always-on-top windows, such as the Google Meet or video
picture-in-picture window, can be placed in a zone like any other window, are
offered by the chooser, and count as part of a split arrangement even when the
app keeps them smaller than the zone (at least 40% of it). On their own they
don't appear in Alt+Tab, like in Windows.

## Compared with Windows and other mods
- Windows 11 snap layouts offer a top/bottom split only on portrait monitors.
  This mod offers it on every monitor, together with the other layouts, and
  also from the screen edges and corners. Its chooser can close windows, too.
- Windows 11 shows snap groups in its own Alt+Tab only for windows snapped by
  Windows. The radial view here recognizes any windows that fill one of the
  layouts above, however they were arranged, and restores the whole arrangement.
- Compared with the Radial Window Switcher mod, the radial view is a full-screen
  split view with a large preview, keeps every window in a fixed place on the
  wheel with Alt+Tab numbers, is steered with the mouse like a thumbstick and
  treats split groups as one item.
- Windows resizes two windows together only when it snapped them itself. Here
  dragging the border works for any windows that are in zones of a layout,
  however they got there, and they stay a split afterwards.
- Gluing a window to a split by touching its border isn't offered by Windows or
  by another mod.
- The Alt+Tab per Monitor mod limits the Windows switcher to one monitor. The
  option here does the same for the radial view, including split groups and the
  quick Alt+Tab.
- Scrolling the windows of a split arrangement together isn't offered by
  Windows or by another mod. It uses the same detection of split windows as the
  Alt+Tab grouping.

## Limitations
Windows doesn't let programs move or close windows of programs running as
administrator, so such windows may not be placed by the split layouts or closed
with a right click. When an administrator window is in the foreground, Windows
may not pass the keyboard to this mod, and the default Alt+Tab appears instead.
For the same reason, split windows aren't scrolled together while an
administrator window is in the foreground.

# Part 2: Start Menu Hub
For a desktop without a taskbar. The taskbar is hidden completely, and the
Start menu, opened with the Windows key, takes over what the taskbar offered.
Each part can be turned off in the settings.

## No taskbar
The taskbar is hidden on every monitor and doesn't come back when the mouse
touches the screen edge. Windows use the whole screen. To get that, the mod
turns on the Windows setting "Automatically hide the taskbar" and keeps the
hidden taskbar from showing; when the option or the mod is turned off, the
taskbar is shown again and the setting is put back as it was.

Note: this setting is saved by Windows. If the mod is turned off or removed
while Explorer isn't running (or Windhawk doesn't run at the next sign-in), it
stays on until the mod runs again, which puts it back, or until it is turned
off in Settings > Personalization > Taskbar > Taskbar behaviors.

Without a taskbar there are no taskbar buttons: switch between windows with
Alt+Tab or Win+Tab, and open apps from the Start menu.

## Start menu at the screen edge
Windows puts the Start menu above the place of the taskbar, also when the
taskbar is hidden. The mod moves the Start menu's window down by that gap, so
it opens at the bottom edge of the screen, with only its usual small distance
to the edge. The search window that takes its place when you type, and the
quick settings flyout (Win+A), are moved down the same way.

## Quick controls and tray icons in the Start menu
The Start menu is divided in two. The upper part shows the pinned apps, and
scrolls when they don't fit. The lower part takes the place of the taskbar's
corner; its share of the height is a setting (half by default). It has two
columns, each with its own scrolling:

- **Quick controls** (two thirds of the width), a compact form of the quick
  settings: a scrolling area of buttons, and below it, always in view, the
  sliders for the screen brightness and the volume (click the speaker to
  mute). The battery level and a button for Settings follow the buttons.
- **Tray icons** (one third): the tray icons of the running apps, all of them,
  including those that Windows keeps in the overflow menu, and a button for the
  notification center with the calendar.

Click, double click and right click on a tray icon work like on the taskbar:
the app gets the same messages and opens its window or its menu.

- A click closes the Start menu, and the app is told about the click once it
  is closed. So the app gets the keyboard for the window or the panel it
  shows, and a panel closes when you click somewhere else, as it does with
  the taskbar.
- A double click is a double click: the second click, made at the same place
  within the double click time of Windows, is taken as the second click on the
  icon, although the Start menu is closing or closed by then, and is not
  passed on to what is there instead. The app gets the messages of a double
  click, as from the taskbar. With the setting "A click that an app ignores
  counts as a double click" (off by default), an app that does nothing about
  a single click is sent a double click, for apps that open only with one.
- A click with the middle mouse button is passed on as it is; the Start menu
  stays open.
- A right click shows the app's own menu over the open Start menu, where the
  pointer is, the same way for every icon. The Start menu stays open under
  it. Closing the Start menu, or a click elsewhere in it, closes the menu.

The Start menu is above every other window, so an app's menu can't normally be
seen over it. The app is told about the click and may take the keyboard, as
with the taskbar, so its menu works as always. Whatever menu shows then, a
menu of Windows or one the app draws itself, is moved into a layer of windows
above the Start menu; Explorer is the program that can do that, and the mod
runs in it. When what was chosen opens a window, the Start menu closes, so the
window isn't behind it.

On a version of Windows where a menu can't be moved there, the Start menu is
closed first and the app's menu shows in front, for every icon alike.

An icon that was drawn for a dark taskbar (a white one) gets a dark backdrop in
the light theme, and a dark icon a light one in the dark theme, so it can be
seen. While the Start menu is open, an icon that changes is replaced on its
own; the others stay as they are.

The tray icons are the ones apps add with the standard tray API. The icons
Windows itself keeps for the volume, the battery and the network aren't shown:
they do nothing when clicked, and the quick controls stand in for them.

### What the buttons do
Switches that a program can set are set right there, without anything
opening. Everything else is done by Windows' own quick settings: the mod opens
the quick settings flyout and presses the matching button in it, so the
pages are the ones of Windows, in a floating window in their usual place.

| Button | Click |
| --- | --- |
| Wi-Fi, Bluetooth | Switches the radio on or off. The arrow next to it opens the Windows page with the networks or the devices. The Wi-Fi button shows the name of the network when Windows tells it (recent versions want the location permission for that). The Bluetooth button shows the connected devices in one line: a picture for the kind of each, then their names. |
| VPN | While a VPN is connected: disconnects it (all of them), and shows its name. Otherwise opens the Windows page with the VPN connections. |
| Airplane mode | Switches all radios off, and the ones that were on back on. |
| Mobile hotspot | Starts or stops sharing the internet connection. |
| Night light | Switches the night light, by changing the state Windows stores for it. |
| Energy saver, Nearby sharing | Pressed in the quick settings flyout, which shows for a moment and closes again. |
| Cast, Project | Open their page of the quick settings flyout. |
| The buttons after the sliders | The upper one opens Settings, the lower one the Sound page of Settings. |

A name that doesn't fit under its button moves through it like a ticker. A page
of the quick settings flyout opens next to the mouse pointer. While the mod
works with the flyout, the flyout is kept off the screen, so it doesn't flash
in its usual place first.

A button is in the accent color while its feature is on. The brightness slider
is shown only for a screen whose brightness Windows can set, such as a
laptop's.

When the quick settings flyout doesn't have the button (it was removed from
the flyout, or the flyout's content is hidden by a styler mod), the action
falls back to the Windows shortcut for it (Cast, Project) or to its page in
Settings. So keep the buttons in the Windows quick settings, and don't hide
its content.

## Open windows
Below the line with the time is a row with the open windows, one icon each,
like the buttons of the taskbar, in the order the windows were opened. The
apps pinned to the taskbar come first, in their order, also when they have no
window open; a click starts such an app. Each open window has
a line under it, as on the taskbar; the window that was used last has a wider
one in the accent color. A click closes the Start menu and switches to the
window (and restores it when it is minimized). The window's title is its
tooltip.

With more than one screen, a small square with round corners in the top right
corner of each icon shows the number of the screen the window is on, the number the
screen has in Settings > System > Display. Each screen has its own color:
blue for the first, orange for the second, pink for the third, and so on.
While all windows are on the same screen the badges are not shown, also when
another screen is connected but empty. A setting turns the badges off.

A right click shows the window's menu, as its taskbar button has one: the
tasks of the app's jump list (for a browser "New window" and "New InPrivate
window", for example) and the groups the app adds to it, then "New window" for
another window of the app, and switching to the window, minimizing, maximizing
and closing it. The lists of recent and frequent files, which Windows keeps
apart from the app's own entries, and pinning aren't included.

## Clock and battery
The line above the pinned apps shows the time and the date at its left end and
the battery level at its right end, in place of the "Pinned" title and the
"Show all" button. A thin line separates it from the row of open windows, and
another one separates that row from the pinned apps. To see all pinned apps,
expand the list with the "Show all" button before turning this on.

The part with the pinned apps scrolls only when there are more of them than
fit; otherwise it stays where it is.

## Pinned apps like tray icons
The pinned apps are shown without their names, as a tight grid of small icons
like the tray icons: at most 14 in a row, each row centered, also a last row
that isn't full. The row of open windows above them is laid out the same way,
in as many rows as it needs, and the line under it moves down with it. Both
scroll together, with the page, and only up and down. The size of the icons is a
setting (percent of their normal size). With "Show the names of the pinned
apps" turned on, the tiles keep their place and names and only the icons are
drawn smaller.

## Only pinned apps
The "All apps" list and the "Recommended" section are hidden: with the Windows
policies for them, which the Start menu reads when it starts, and, for a Start
menu that was already running when the mod was turned on, by hiding those
parts of the page. So it takes effect right away.

## Power buttons
The power button of the Start menu is replaced with one button for each
action: shut down, restart, sleep, hibernate, sign out and lock. Which ones
are shown is a setting, and so is a confirmation before the action.

## Opening with a triple click
Without a taskbar there is no Start button. A triple click of the left mouse
button opens the Start menu. It is on by default and can be turned off in the
settings; another setting chooses whether it works on the desktop only (the
default) or anywhere. The Windows key opens the Start menu as always.

## Opening with a click in the corner
Push the mouse pointer into the bottom right corner of the screen and click
once: the Start menu opens. A click outside of the Start menu closes it, as
always. Can be turned off in the settings.

## Win+X
The Win+X menu belongs to the taskbar, and Windows doesn't show it while the
taskbar is hidden. When Win+X is pressed, the Start menu closes if it is open,
and the hidden taskbar is shown for the menu, in its place but with an empty
shape, so none of it is drawn. The menu opens where Windows puts it. Once the menu is closed, the
taskbar is hidden again.

## Restarting an app with Win+Q
Win+Q restarts the app of the active window (a setting, on by default). It
asks first, with Yes as the default button (another setting, on by default;
turned off, the app is restarted right away); when the app can't be
restarted, it says why instead. The app is closed as with its close button, so it may ask
to save first, and once it has exited it is started again the way it was
started (an app from the Store by its ID, any other by its program and
command line, as administrator again if it ran so). All windows of that app
close with it. An app that keeps running in the tray once its windows are
closed, or an app from the Store, is ended then, and started again. Any other
app that is still running without a window may be saving: it is given 20
seconds, and then ended only after another question. File Explorer windows aren't
restarted, since they are part of Explorer. Win+Q no longer opens the search
while the option is on; Win+S still does.

## Show desktop
The line with the time has a button before the battery level that hides all
windows, like Win+D, and brings them back the next time. Its icon is a
crossed-out eye; a setting chooses another one. Before it is a button
that opens Task Manager (a setting, on by default), and after that up to three
buttons that each open a page of Settings: Display, Installed apps and Windows
Update, unless the settings choose other pages or none.

## Several screens
What matters only with more than one screen has one group of settings,
"Several screens", for all three parts of the mod: where the Start menu opens,
the light and the keys for the mouse pointer, the windows that go back to
their screen, Task View, the screens' numbers and the badges on the open
windows, and what Alt+Tab and the split layouts do with the windows of other
screens. The sections below describe them.

## Screens nobody can see
DeskCast, an app that shows the desktop on other devices, can keep the screen
of a device part of the desktop while the device is off. Windows counts it as
a screen, but nobody can see it. While DeskCast is running it tells which
screens those are, and the mod leaves them out: the keys and Alt+Tab don't
put the mouse pointer there, the Start menu opens on the main screen when the
pointer is there, and no light or number is shown for them. With one screen
left that can be seen, the light and the backtick keys are off, as with one
screen. The main screen is never left out.

## Screen numbers
With more than one screen (in "Extend" mode), the line has one more button,
before the one for Task Manager: a screen with a 1 in it. A click shows on every screen its number, large, in a
corner, for three seconds; a second click takes the numbers away at once. They
are the numbers the open windows have on their icons, in the same colors. The Start menu stays
open. A setting turns the button off.

## Alt+Tab to a window on another screen
With several screens the radial Alt+Tab shows the windows of all of them
(unless "Alt+Tab shows only the windows of the current monitor" is on), and
opens on the main screen wherever the mouse pointer is; the setting "Screen
the Alt+Tab view opens on" makes it open on the screen with the pointer. When
the chosen window is on another screen than the mouse pointer, the window
comes to the front there and the pointer is put in the middle of that screen. A
click on a window in the row of open windows of the Start menu does the same.
The setting "Move the pointer to the screen of the chosen window" turns this
off.

## The screen the Start menu opens on
With more than one screen, the Start menu opens on the main screen, as Windows
opens it, and the mouse pointer is put in the middle of the main screen if it
is on another one: with the Windows key, a triple click or a click in the
corner. The setting "Screen the Start menu opens on" has two more choices: the
main screen with the pointer left where it is, and the screen the pointer is
on. With the last one the search that opens when you type in the Start menu
shows there as well.

## The screen with the pointer
With more than one screen, a small circle in the top right corner marks the
screen the mouse pointer is on, in the color the screen has on the icons of
its windows, and moves with the pointer to the next
screen. The number in it is the number of the screen. It takes no clicks: what
is under it gets them. While an app fills the screen (a video, a game, a
presentation) it is hidden. A setting turns it off.

The backtick key (the one left of 1) puts the pointer on a screen: held with 1
in the middle of screen 1, with 2 in the middle of screen 2, and so on up to
9; held with W on the next screen, and with Q on the one before. Alone, the
key still types its character: when it is let go, or right before another key
that is pressed with it. With Ctrl, Shift, Alt or the Windows key it is the
app's key, as it is with one screen. A setting turns the keys off.

Enter held with a number key sends the window in use to the screen with that
number, maximized there. The window is there at once: for the moment of the
move, the animation Windows has for maximizing a window is left out. Enter
alone still is Enter: it is typed when the key is let go, or right before
another key that is pressed with it, and when it is held down it repeats as
usual. With Ctrl, Shift, Alt or the Windows key it is not touched, and keys
typed by programs don't count. A setting turns this off.

With the setting "Keep the mouse pointer on its screen" (off by default), the
pointer stops at the edges of its screen when the mouse is moved, and does not
slip to the screen next to it. The keys above take it to another screen; a
move with a mouse button held passes the edge as before, so windows and files
can still be dragged across. Touch, a pen and programs that move the pointer
themselves are not held back. The setting has a second way of being on, in
which the pointer also passes the edge while Alt is held; the Alt that let it
pass doesn't open the menu of the window in use when it is let go.

## Windows back on their screen
When a screen is disconnected (its cable, or the connection of a wireless or
network display), Windows moves the windows that were on it to a screen that
is left. The mod remembers for each window the screen it was on, and when
that screen is connected again, a few seconds later, it moves the window back
and maximizes it there; minimized windows stay minimized and come back there.
A setting keeps the windows as they were instead of maximizing them, or turns
this off. A window that was moved to another screen by hand while all screens
were connected stays where it was put. What is remembered is lost when
Explorer or the mod is restarted, and windows of apps that run as
administrator are not moved.

DeskCast, an app that shows the desktop on other devices through screens of
the Virtual Display Driver, puts the windows of its screens away when a
device disconnects and brings them back itself. While DeskCast is running,
the mod leaves the windows of those screens to it: moved by both, a window
would come back maximized where DeskCast had it at its own size, and a window
that was taken to the main screen meanwhile would be sent back.

## Task View on one screen
Windows opens Task View (Win+Tab) on every screen, each with its windows and
the row of desktops. With the setting "Task View on every screen" off, it
opens only on the screen the mouse pointer is on; the other screens keep
showing their windows, and a click on one of them closes Task View. The
windows of the other screens aren't offered in Task View then. Choosing a
desktop still switches all screens, as Windows does.

## Where File Explorer opens
A setting chooses the folder a new File Explorer window opens to, for all of
Windows: Home, This PC, Downloads or any folder. By default it is left as
Windows sets it. Home, This PC and Downloads are the Windows setting of File
Explorer's options; any other folder is set as the command of the "This PC"
item of the current user. Whatever the mod changed is put back when the
option is set back or the mod is turned off. Like the taskbar setting above,
these are saved settings: if the mod is removed while Explorer isn't running,
they stay until the mod runs again, or until they are changed in File
Explorer's options (for the folder: the registry key
`HKCU\Software\Classes\CLSID\{52205fd8-5dfb-447d-801a-d0b52f2e83e1}` is
deleted).

## Closing with Alt
Alt closes the Start menu, the way a second press of the Windows key does:
Explorer is asked to dismiss it, which doesn't depend on which window has the
keyboard. So Alt+Tab works from the open Start menu also with a window
switcher that replaces the one of Windows; the Start menu is shown above every
other window, and would stay above such a switcher.

It closes when Alt is followed by another key (Alt+Tab: before the switcher
shows), when Alt is held for a quarter of a second, and when Alt is let go
alone. Alt together with Ctrl or Shift closes nothing: that is AltGr, which
types characters, or the keys that change the keyboard layout, both of use
while typing in the Start menu. Can be turned off in the settings.

## Looks
The lower part follows the light and the dark theme of Windows: its two
columns are cards with rounded corners, the buttons are rounded tiles in the
colors of the Windows quick settings, and a button that is on has the accent
color. After the theme was changed, the new colors show the next time the
Start menu opens.

## How it works
The mod runs in two processes. In Explorer it hides the taskbar, reads the tray
icons as apps report them to the taskbar, passes clicks on to the apps and
performs the power actions. In the Start menu process it adds the icons and
buttons to the Start menu. The two parts talk with window messages.

While the Start menu is open, and only then, the Explorer part watches the
keyboard for the Alt key. It closes the Start menu through the interface
Explorer itself uses for it (not a documented one; when a version of Windows
doesn't have it, the message of the Start button is sent instead).

To learn about the icons that were added before the mod started, it asks the
apps to add them again, with the message Windows sends when the taskbar is
restarted. An app that doesn't answer it shows up after it is restarted.

## Requirements and limitations
- Windows 11 with the redesigned Start menu (the single scrolling page). On the
  older Start menu the power buttons and the screen edge position aren't
  applied and the tray icons aren't shown; hiding the taskbar still works.
- Tray icons of programs running as administrator can be shown, but Windows
  doesn't let clicks be passed on to them.
- An app tells the taskbar in which form it wants the clicks on its icon. For
  an icon that was added before the mod started, the mod learns that when the
  app adds the icon again, which it asks the app to do. Until then the first
  click on the icon tries the newer form and, when the app does nothing about
  it within a moment, the older one; what worked is kept.
- Moving an app's menu above the Start menu, the closing of the Start menu and
  the jump lists use parts of Windows that aren't documented. Each is asked
  for in a way that fails cleanly on a version of Windows without it; the
  Start menu is closed before an app's menu is shown then, and a window's menu
  has only the window commands.
- Pinned-only, the power buttons and the tray icons build on the ideas of the
  mods Pinned Only on Start Menu and Windows 11 Start Menu Power Buttons. Turn
  those off while this mod is on, so they don't change the same things twice.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- splitLayouts: true
  $name: Split layouts
  $description: >-
    A window dragged to a screen edge or corner is placed in that half or
    quarter, in place of the snapping of Windows, and the options below apply.
    Turned off, all of them are off and windows snap as Windows has it.
- split:
  - snapAssist: true
    $name: Offer windows for the remaining zones
  - snapAssistSkipTaken: true
    $name: Don't offer windows for a zone that already has a window
    $description: >-
      Placing a window next to a window that already fills the other zone doesn't
      open the chooser for that zone. When off, the chooser opens for every other
      zone of the layout.
  - linkedResize: true
    $name: Resize split windows together
    $description: >-
      Dragging the border between the windows of a split arrangement also resizes
      the windows on the other side of it.
  - glueWindows: true
    $name: Glue a window to a split window when their borders touch
    $description: >-
      Moving or resizing a window until its border touches the border of a window
      that is in a zone places it in the empty zone next to that window.
  - syncScroll: enabled
    $name: Scroll split windows together
    $description: >-
      Ctrl + mouse wheel scrolls all windows of a split arrangement at once;
      Ctrl + Shift + mouse wheel scrolls them horizontally. Elsewhere Ctrl + mouse
      wheel works as usual (for example, zoom). Without moving the pointer, the
      scrolling is sent to the windows as messages, which some apps (Firefox,
      Microsoft Store apps) ignore.
    $options:
    - enabled: Enabled
    - messages: Enabled, without moving the pointer (works in fewer apps)
    - disabled: Disabled
  $name: Split layout options
- dragAsIcon: true
  $name: Drag windows as their icon
  $description: >-
    While a window is dragged by its title bar, the window is not drawn: its
    icon follows the mouse pointer in its place, which keeps dragging smooth,
    and the window shows again where it is let go. Let go on another screen
    than the one it was on, it is maximized there.
- radialSwitcher: true
  $name: Radial Alt+Tab
  $description: Replace the Alt+Tab switcher with the radial view.
- altTab:
  - groupSplitWindows: true
    $name: Show split windows as one Alt+Tab item
    $description: >-
      Two or more windows in zones of the same layout share one place on the
      wheel, also when other zones of the layout are still empty.
  - forceClose: false
    $name: Force-close windows that ask before closing
    $description: >-
      When a window closed with a right click asks a question, for example about
      unsaved changes, end its app without asking. This ends the whole app: all
      of its windows close and unsaved work is lost. File Explorer is never
      forced, and neither is an app that doesn't open a standard question dialog
      (one that is slow to close, shows a progress window or asks inside its own
      window). When off, the Alt+Tab view closes and switches to the question.
  - openDelay: 150
    $name: Delay before the Alt+Tab view opens (ms)
    $description: >-
      Releasing Alt before this delay switches to the previous window without
      showing the view, like the default Alt+Tab. 0 opens the view immediately.
  - maxWindows: 12
    $name: Maximum number of items on the wheel
    $description: From 2 to 16. Larger values use 16.
  $name: Radial Alt+Tab options
- startMenuHub: true
  $name: Start Menu Hub (the Start menu in place of the taskbar)
  $description: >-
    The whole Start menu part of the mod: everything from here down. Turned
    off, the taskbar and the Start menu are as Windows has them.
- taskbar:
  - hideTaskbar: true
    $name: Hide the taskbar completely
    $description: >-
      Turns on "Automatically hide the taskbar" in Windows and keeps the hidden
      taskbar from showing. Put back when this option or the mod is turned off.
  - startAtEdge: true
    $name: Open the Start menu at the screen edge
    $description: >-
      Used together with hiding the taskbar. The search window that follows the
      Start menu when you type is moved the same way.
  - flyoutAtEdge: true
    $name: Move the quick settings flyout to the screen edge
  $name: Start Menu Hub - taskbar and screen edge
- opening:
  - tripleClick: true
    $name: Open the Start menu with a triple click of the left mouse button
    $description: Without a taskbar there is no Start button to click.
  - tripleClickWhere: desktop
    $name: Where the triple click opens the Start menu
    $description: >-
      Anywhere also opens it over apps, where a triple click often selects a
      paragraph of text.
    $options:
    - desktop: On the desktop
    - anywhere: Anywhere
  - cornerClick: true
    $name: Open the Start menu with a click in the bottom right corner of the screen
    $description: >-
      Push the mouse pointer into the corner and click once. The click isn't
      passed on to what is under it.
  - closeOnAlt: true
    $name: Close the Start menu when Alt is pressed
    $description: So that Alt+Tab works from the open Start menu.
  $name: Start Menu Hub - opening and closing the Start menu
- header:
  - showClock: true
    $name: Show the time, the date and the battery in place of the Pinned title
    $description: The "Show all" button of that line is hidden as well.
  - taskManagerButton: true
    $name: Task Manager button on the line with the time
    $description: Before the button that shows the desktop.
  - settingsButton1: display
    $name: First button for a page of Settings, on the line with the time
    $description: After the Task Manager button. A click opens the page.
    $options:
    - none: None
    - home: Settings
    - display: Display
    - sound: Sound
    - bluetooth: Bluetooth and devices
    - network: Network and internet
    - mouse: Mouse
    - personalization: Personalization
    - apps: Installed apps
    - notifications: Notifications
    - storage: Storage
    - update: Windows Update
    - about: About this PC
  - settingsButton2: apps
    $name: Second button for a page of Settings
    $options:
    - none: None
    - home: Settings
    - display: Display
    - sound: Sound
    - bluetooth: Bluetooth and devices
    - network: Network and internet
    - mouse: Mouse
    - personalization: Personalization
    - apps: Installed apps
    - notifications: Notifications
    - storage: Storage
    - update: Windows Update
    - about: About this PC
  - settingsButton3: update
    $name: Third button for a page of Settings
    $options:
    - none: None
    - home: Settings
    - display: Display
    - sound: Sound
    - bluetooth: Bluetooth and devices
    - network: Network and internet
    - mouse: Mouse
    - personalization: Personalization
    - apps: Installed apps
    - notifications: Notifications
    - storage: Storage
    - update: Windows Update
    - about: About this PC
  - desktopIcon: hide
    $name: Icon of the button that hides all windows
    $description: >-
      The last button on the line with the time, which hides all windows and
      brings them back, like Win+D.
    $options:
    - hide: Crossed-out eye
    - shrink: Arrows pointing inward
    - windows: Two windows
    - desktop: Screen
  - taskRow: true
    $name: Show the open windows as a row above the pinned apps
    $description: >-
      A click switches to the window, a right click offers to minimize, maximize
      or close it.
  $name: Start Menu Hub - clock line and open windows
- tray:
  - trayInStart: true
    $name: Show the tray icons in the Start menu
  - trayShare: 50
    $name: Height of the tray part (percent of the Start menu content)
    $description: From 15 to 70.
  - quickControls: true
    $name: Show the quick controls next to the tray icons
    $description: >-
      Wi-Fi, Bluetooth, brightness, volume, battery and buttons for other quick
      settings, in two thirds of the width; the tray icons get one third.
  - trayDoubleFallback: false
    $name: A click that an app ignores counts as a double click
    $description: >-
      For apps that open only with a double click on their tray icon. When
      off, a click is a click and a double click a double click, as on the
      taskbar.
  - systemButtons: true
    $name: Show buttons for the notification center and the on-screen keyboard
    $description: >-
      With the quick controls off, also a button that opens the quick settings.
      The keyboard button shows the touch keyboard of Windows (to type with the
      mouse), or hides it.
  $name: Start Menu Hub - tray icons and quick controls
- pinned:
  - pinnedOnly: true
    $name: Show only the pinned apps
    $description: >-
      Hides "All apps" and "Recommended". Takes effect after the Start menu
      process is restarted.
  - pinnedNames: false
    $name: Show the names of the pinned apps
    $description: >-
      When off, only the icons are shown, in a tight grid like the tray icons.
  - pinnedIconScale: 60
    $name: Size of the pinned app icons (percent)
    $description: From 30 to 100. 100 leaves them as they are.
  $name: Start Menu Hub - pinned apps
- power:
  - powerButtons: true
    $name: Replace the power button with one button for each action
  - powerShutdown: true
    $name: Shut down button
  - powerRestart: true
    $name: Restart button
  - powerSleep: true
    $name: Sleep button
  - powerHibernate: false
    $name: Hibernate button
  - powerSignOut: true
    $name: Sign out button
  - powerLock: true
    $name: Lock button
  - powerConfirm: false
    $name: Ask before shutting down, restarting or signing out
  $name: Start Menu Hub - power buttons
- system:
  - explorerOpens: windows
    $name: File Explorer opens to
    $description: >-
      For all of Windows: the File Explorer icons, Win+E and every new File
      Explorer window. As Windows sets it changes nothing. The previous choice
      is put back when the mod is turned off.
    $options:
    - windows: As Windows sets it
    - home: Home
    - thisPC: This PC
    - downloads: Downloads
    - folder: The folder below
  - explorerFolder: ""
    $name: Folder for File Explorer to open to
    $description: >-
      A full path, such as C:\Users\Name\Projects. Used when the option above is
      "The folder below".
  - restartOnWinQ: true
    $name: Win+Q restarts the app of the active window
    $description: >-
      After a question (Yes is the default). The app is closed as with its close
      button (it may ask to save) and started again; an app that keeps running
      in the tray is ended once its windows are closed, any other that keeps
      running only after 20 seconds and another question. All its windows close
      with it. Win+Q no longer opens the search then; Win+S still does.
  - restartAsk: true
    $name: Ask before Win+Q restarts an app
    $description: When off, the app is restarted right away, without the question.
  $name: Start Menu Hub - File Explorer and Win+Q
- screens:
  - startScreen: mainPointer
    $name: Screen the Start menu opens on
    $description: >-
      With more than one screen, whichever way the Start menu is opened. On
      the main screen, as Windows opens it; on the main screen with the mouse
      pointer put in the middle of that screen, if it is on another one; or
      on the screen the pointer is on, with the search.
    $options:
    - mainPointer: The main screen, and the mouse pointer goes there
    - main: The main screen
    - pointer: The screen the mouse pointer is on
  - pointerLight: true
    $name: Light on the screen the mouse pointer is on
    $description: >-
      With more than one screen: a small circle in the color of the screen,
      with its number, in the top right corner of the screen with the
      pointer. Clicks go through it, and it is hidden while an app fills the
      screen (a video, a game).
  - pointerKeys: backtick
    $name: Keys that put the mouse pointer in the middle of a screen
    $description: >-
      With more than one screen. The backtick key is the one left of 1. Held
      with 1, it puts the pointer in the middle of screen 1, with 2 of screen
      2, and so on up to 9; held with W, on the next screen, and with Q, on
      the one before. Alone it still types its character, when it is let go.
    $options:
    - backtick: Backtick + number, backtick + W (next) and Q (previous)
    - "off": None
  - windowKeys: true
    $name: Enter + number sends the window in use to that screen
    $description: >-
      With more than one screen. Hold Enter and press a number key: the window
      in use goes to the screen with that number and is maximized there. Enter
      alone still is Enter: it is typed when the key is let go, or right
      before another key that is pressed with it. With Ctrl, Shift, Alt or
      the Windows key it is not touched.
  - keepPointer: "off"
    $name: Keep the mouse pointer on its screen
    $description: >-
      With more than one screen: moving the mouse does not take the pointer
      over the edge of its screen to the next one. The keys above take it
      there, and so does a move with a mouse button held, so a window can
      still be dragged to another screen. With the last choice, the pointer
      also passes the edge while Alt is held.
    $options:
    - "off": "Off"
    - always: "On"
    - alt: On, and the pointer passes while Alt is held
  - restoreWindows: maximized
    $name: Windows go back to their screen when it is connected again
    $description: >-
      When a screen is disconnected, Windows moves its windows to another
      screen. With this, each window goes back to the screen it was on when
      that screen is there again. The windows of the screens of DeskCast are
      left to DeskCast while it is running: it brings them back itself.
    $options:
    - maximized: Back to their screen, maximized
    - asWere: Back to their screen, as they were
    - "off": "Off"
  - taskViewAllScreens: true
    $name: Task View (Win+Tab) on every screen
    $description: >-
      As Windows shows it, with the desktops on each screen. Off: Task View
      opens only on the screen the mouse pointer is on, and the other screens
      stay as they are.
  - screenNumbersButton: true
    $name: Button that shows the screens' numbers, on the line with the time
    $description: >-
      With more than one screen: a click shows on each screen its number for a
      few seconds, the number the open windows have on their icons.
  - taskScreen: true
    $name: Show the number of its screen on each open window
    $description: >-
      With more than one screen: a badge in the corner of the window's icon says
      which screen the window is on, in the row of open windows of the Start
      menu and in the Alt+Tab view (when it lists the windows of all monitors),
      and a badge before its title where a window is offered for the rest of
      a split. Each screen has its own color. While all windows are on the
      same screen, the badges are not shown.
  - perMonitorAltTab: false
    $name: Alt+Tab shows only the windows of the current monitor
    $description: >-
      With several monitors, the Alt+Tab view lists only the windows on the
      monitor with the mouse pointer, so each monitor has its own Alt+Tab.
  - altTabScreen: main
    $name: Screen the Alt+Tab view opens on
    $description: >-
      With several screens, when the view lists the windows of all of them: on
      the main screen, wherever the mouse pointer is, or on the screen the
      pointer is on. A view that lists only the windows of the current monitor
      opens on that monitor.
    $options:
    - main: The main screen
    - pointer: The screen the mouse pointer is on
  - pointerFollows: true
    $name: Move the pointer to the screen of the chosen window
    $description: >-
      When the window chosen with Alt+Tab, or clicked in the row of open windows
      of the Start menu, is on another screen than the mouse pointer, the
      pointer is put in the middle of that screen.
  - snapAssistSameMonitor: false
    $name: "Split layouts: offer only the windows of the same monitor"
    $description: >-
      With several monitors, the remaining zones offer only the windows that are
      on the monitor of the layout. When off, windows of all monitors are offered,
      and a window chosen from another monitor is moved to the zone.
  $name: Several screens
*/
// ==/WindhawkModSettings==

// A declaration before the headers, for the editor of Windhawk only: its code
// helper (clangd, a 32-bit program) keeps the headers that come before the
// first declaration in a file of their own, and runs out of memory while
// writing it for this many headers. With this line it reads them with the
// rest of the code. The compiler is not affected.
struct EditorHeadersWithTheCode;

#include <algorithm>
#include <atomic>
#include <iterator>
#include <string>
#include <vector>
#include <appmodel.h>
#include <dwmapi.h>
#include <dxgi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <shellscalingapi.h>
#include <gdiplus.h>
#include <sddl.h>
#include <shlobj.h>
#include <psapi.h>
#include <propvarutil.h>
#include <windhawk_utils.h>

// The Start menu part runs in Explorer and in the Start menu's process, which
// are 64-bit programs; the other part also in a 32-bit one.
#ifdef _WIN64
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include <appmodel.h>
#include <bcrypt.h>
#include <cfgmgr32.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <powrprof.h>
#include <propsys.h>
#include <ras.h>
#include <raserror.h>
#include <robuffer.h>
#include <servprov.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shellscalingapi.h>
#include <uiautomation.h>
#include <wbemidl.h>
#include <wlanapi.h>

#undef GetCurrentTime

#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Networking.NetworkOperators.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>
#endif

////////////////////////////////////////////////////////////////////////////////
// A note in the log of the mod when a step took long, for finding what holds
// the pointer or a view up. Nothing is written for a step of the usual length.
struct SlowStep {
    PCWSTR what;
    DWORD limit, start;
    explicit SlowStep(PCWSTR what, DWORD limit = 50)
        : what(what), limit(limit), start(GetTickCount()) {}
    ~SlowStep() {
        DWORD took = GetTickCount() - start;
        if (took >= limit)
            Wh_Log(L"Slow: %s took %u ms", what, took);
    }
};

////////////////////////////////////////////////////////////////////////////////
// While one of these lives, Windows doesn't animate a window that is
// maximized or restored: the window is where it goes at once. A window that
// goes to another screen would be shown shrinking on one screen and growing
// on the other, which takes its time and is slow on a screen that is sent
// over a network. It lives for the moment of the move only: what the user
// has set is put back, and is never saved anew.
struct NoWindowAnimation {
    ANIMATIONINFO was{sizeof(ANIMATIONINFO), 0};
    bool changed = false;
    NoWindowAnimation() {
        if (!SystemParametersInfo(SPI_GETANIMATION, sizeof(was), &was, 0) || !was.iMinAnimate)
            return;
        ANIMATIONINFO off{sizeof(ANIMATIONINFO), 0};
        changed = SystemParametersInfo(SPI_SETANIMATION, sizeof(off), &off, 0) != 0;
    }
    ~NoWindowAnimation() {
        if (changed)
            SystemParametersInfo(SPI_SETANIMATION, sizeof(was), &was, 0);
    }
    NoWindowAnimation(const NoWindowAnimation&) = delete;
    NoWindowAnimation& operator=(const NoWindowAnimation&) = delete;
};

////////////////////////////////////////////////////////////////////////////////
// Screens nobody can see. DeskCast, an app that shows the desktop on other
// devices through screens of the Virtual Display Driver, can keep such a
// screen part of the desktop while its device is off. While it runs, it tells
// which ones, in shared memory: a counter (odd while the list is written),
// the number of characters, and the names of the screens (\\.\DISPLAY5), one
// per line. All parts of the mod leave those screens out of what they do
// with the screens: the pointer isn't put there and nothing is shown there.
namespace unseen {

constexpr WCHAR MEMORY_NAME[] = L"DeskCast.UnseenScreens";
constexpr DWORD MEMORY_BYTES = 4096;

// The last list that was read whole, for the moment in which a new one is
// being written.
SRWLOCK g_lastLock = SRWLOCK_INIT;
std::vector<std::wstring> g_last;

// The names of those screens; none when DeskCast isn't running.
std::vector<std::wstring> Names() {
    std::vector<std::wstring> names;
    HANDLE memory = OpenFileMappingW(FILE_MAP_READ, FALSE, MEMORY_NAME);
    bool whole = !memory;
    if (memory) {
        if (auto* view = (const BYTE*)MapViewOfFile(memory, FILE_MAP_READ, 0, 0, MEMORY_BYTES)) {
            // A copy that wasn't written to while it was made.
            std::vector<BYTE> copy(MEMORY_BYTES);
            for (int attempt = 0; attempt < 200 && !whole; attempt++) {
                LONG before = *(const volatile LONG*)view;
                memcpy(copy.data(), view, MEMORY_BYTES);
                LONG after = *(const volatile LONG*)view;
                if (before != after || (before & 1)) {
                    SwitchToThread();
                    continue;
                }
                whole = true;
                LONG length = 0;
                memcpy(&length, copy.data() + 4, sizeof(length));
                if (length < 0 || length > (LONG)((MEMORY_BYTES - 8) / sizeof(WCHAR)))
                    break;
                std::wstring text(length, L'\0');
                memcpy(text.data(), copy.data() + 8, length * sizeof(WCHAR));
                for (size_t start = 0; start < text.size();) {
                    size_t end = text.find(L'\n', start);
                    if (end == std::wstring::npos)
                        end = text.size();
                    if (end > start)
                        names.push_back(text.substr(start, end - start));
                    start = end + 1;
                }
            }
            UnmapViewOfFile(view);
        }
        CloseHandle(memory);
    }
    AcquireSRWLockExclusive(&g_lastLock);
    if (whole)
        g_last = names;
    else
        names = g_last;
    ReleaseSRWLockExclusive(&g_lastLock);
    return names;
}

// Whether a screen is one of them. Never the main screen, whatever the list
// says: it has the taskbar and the Start menu.
bool Is(HMONITOR monitor, const std::vector<std::wstring>& names) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (names.empty() || !GetMonitorInfoW(monitor, &info) || (info.dwFlags & MONITORINFOF_PRIMARY))
        return false;
    for (const std::wstring& name : names)
        if (!lstrcmpiW(name.c_str(), info.szDevice))
            return true;
    return false;
}

bool Is(HMONITOR monitor) {
    return Is(monitor, Names());
}

struct Count {
    const std::vector<std::wstring>* names;
    int seen;
};

BOOL CALLBACK CountProc(HMONITOR monitor, HDC, LPRECT, LPARAM lp) {
    auto* count = (Count*)lp;
    if (!Is(monitor, *count->names))
        count->seen++;
    return TRUE;
}

// How many screens can be seen.
int SeenCount(const std::vector<std::wstring>& names) {
    if (names.empty())
        return GetSystemMetrics(SM_CMONITORS);
    Count count{&names, 0};
    EnumDisplayMonitors(nullptr, nullptr, CountProc, (LPARAM)&count);
    return count.seen;
}

int SeenCount() {
    return SeenCount(Names());
}

}  // namespace unseen

////////////////////////////////////////////////////////////////////////////////
// The numbers and the colors of the screens, the same in all parts.
namespace displays {

// The color each screen has on the icons of its windows and on its large
// number: a light, clear color, and a dark one of the same kind for the
// number on it.
struct ScreenColor {
    BYTE r, g, b;
    BYTE inkR, inkG, inkB;
};
constexpr ScreenColor SCREEN_COLORS[] = {
    {92, 170, 255, 0, 32, 84},    // blue
    {255, 165, 60, 84, 36, 0},    // orange
    {240, 120, 200, 84, 0, 60},   // pink
    {60, 205, 185, 0, 60, 54},    // teal
    {245, 215, 50, 80, 62, 0},    // yellow
    {255, 115, 100, 96, 10, 0},   // red
    {170, 140, 255, 40, 16, 110}, // violet
    {165, 215, 70, 40, 64, 0},    // lime
    {205, 165, 125, 70, 40, 10},  // sand
};
constexpr ScreenColor ColorOfScreen(int number) {
    return SCREEN_COLORS[(number > 0 ? number - 1 : 0) % std::size(SCREEN_COLORS)];
}

// The display devices in the order in which Settings numbers the screens: by
// graphics adapter, and on one adapter by the number of its output. The
// devices' own numbers are in another order (and can be any: 1, 117, 118).
std::vector<std::wstring> ScreenOrder(std::vector<std::wstring>* ids = nullptr) {
    std::vector<std::wstring> names;
    UINT32 pathCount = 0, modeCount = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount, &modeCount) != ERROR_SUCCESS)
        return names;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(), &modeCount,
                           modes.data(), nullptr) != ERROR_SUCCESS)
        return names;
    paths.resize(pathCount);
    // The adapters stay in the order in which Windows gives them.
    auto adapter = [&](const DISPLAYCONFIG_PATH_INFO& path) {
        size_t i = 0;
        while (memcmp(&paths[i].targetInfo.adapterId, &path.targetInfo.adapterId, sizeof(LUID)))
            i++;
        return i;
    };
    std::vector<std::pair<std::pair<size_t, UINT32>, size_t>> order;
    for (size_t i = 0; i < paths.size(); i++)
        order.push_back({{adapter(paths[i]), paths[i].targetInfo.id}, i});
    std::sort(order.begin(), order.end());
    for (const auto& entry : order) {
        const DISPLAYCONFIG_PATH_INFO& path = paths[entry.second];
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        source.header.size = sizeof(source);
        source.header.adapterId = path.sourceInfo.adapterId;
        source.header.id = path.sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS)
            continue;
        names.push_back(source.viewGdiDeviceName);
        if (!ids)
            continue;
        // The path of the monitor's device, for telling the screen when it
        // is connected again.
        DISPLAYCONFIG_TARGET_DEVICE_NAME target{};
        target.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
        target.header.size = sizeof(target);
        target.header.adapterId = path.targetInfo.adapterId;
        target.header.id = path.targetInfo.id;
        bool known = DisplayConfigGetDeviceInfo(&target.header) == ERROR_SUCCESS;
        ids->push_back(known ? target.monitorDevicePath : L"");
    }
    return names;
}

// A screen as Windows lists it at once, without a question to a display
// driver.
struct ScreenSeen {
    HMONITOR monitor;
    RECT rect;
    std::wstring name;
    bool operator==(const ScreenSeen& other) const {
        return monitor == other.monitor && EqualRect(&rect, &other.rect) && name == other.name;
    }
};

BOOL CALLBACK ScreenEnumProc(HMONITOR monitor, HDC, LPRECT, LPARAM lp) {
    auto* seen = (std::vector<ScreenSeen>*)lp;
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info))
        info.szDevice[0] = 0;
    seen->push_back({monitor, info.rcMonitor, info.szDevice});
    return TRUE;
}

// The order, and the screens it was asked for. It is asked for again only
// after the screens changed: the question goes to the display drivers, and
// the driver of a virtual screen can take long to answer. That is too long
// for something needed with every press of a key that moves the pointer and
// every time the view of the windows opens.
SRWLOCK g_orderLock = SRWLOCK_INIT;
[[clang::no_destroy]] std::vector<ScreenSeen> g_orderFor;
[[clang::no_destroy]] std::vector<std::wstring> g_order;

// The screens in that order: the place of a screen in it, from 1, is its
// number here.
std::vector<std::pair<int, HMONITOR>> Screens() {
    std::vector<ScreenSeen> seen;
    EnumDisplayMonitors(nullptr, nullptr, ScreenEnumProc, (LPARAM)&seen);
    AcquireSRWLockExclusive(&g_orderLock);
    if (g_order.empty() || !(seen == g_orderFor)) {
        SlowStep slow(L"asking the display drivers for the order of the screens");
        g_order = ScreenOrder();
        g_orderFor = seen;
    }
    std::vector<std::wstring> order = g_order;
    ReleaseSRWLockExclusive(&g_orderLock);
    std::vector<std::pair<int, HMONITOR>> screens;
    for (const ScreenSeen& screen : seen) {
        // A device that isn't in the order comes after the others, by the
        // number in its name.
        int place = 100000;
        auto found = std::find(order.begin(), order.end(), screen.name);
        if (found != order.end())
            place = (int)(found - order.begin());
        else if (const WCHAR* digits = wcspbrk(screen.name.c_str(), L"0123456789"))
            place += _wtoi(digits);
        screens.emplace_back(place, screen.monitor);
    }
    std::sort(screens.begin(), screens.end());
    return screens;
}

// The number a window's screen has among these; a minimized window counts
// for the screen it comes back to. 0: none of them.
int NumberOfScreen(HWND hwnd, const std::vector<std::pair<int, HMONITOR>>& screens) {
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (IsIconic(hwnd) && GetWindowPlacement(hwnd, &placement))
        monitor = MonitorFromRect(&placement.rcNormalPosition, MONITOR_DEFAULTTONEAREST);
    for (size_t at = 0; at < screens.size(); at++)
        if (screens[at].second == monitor)
            return (int)at + 1;
    return 0;
}

}  // namespace displays

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// Part 1: split layouts, the radial Alt+Tab and scrolling together. Runs in a
// Windhawk tool process.

// The callbacks of a tool mod, which Windhawk looks up by these names. They
// are defined after the part, and used by it.
BOOL WhTool_ModInit();
void WhTool_ModSettingsChanged();
void WhTool_ModUninit();

namespace layouts {

#ifndef SPI_GETMOUSEWHEELROUTING
#define SPI_GETMOUSEWHEELROUTING 0x201C
#endif

namespace common {

// Marks the input sent by this mod, so that its own hooks leave it alone. Input
// injected by other programs (mouse and touchpad drivers, remote desktop, key
// remappers) is handled like input from the user.
constexpr ULONG_PTR INPUT_TAG = 0x53504C54;
constexpr WORD VK_MASK = 0xE8;

constexpr int MAXMEMBERS = 4;
constexpr int TOL = 20;

// Zone coordinates are grid lines: 0 and GRID are the edges of the work area,
// the lines between them are dividers.
constexpr int GRID = 2;

struct Zone {
    BYTE x0, y0, x1, y1;
};

struct Layout {
    int n;
    Zone z[MAXMEMBERS];
};

const Layout g_layouts[] = {
    {2, {{0, 0, 2, 1}, {0, 1, 2, 2}}},
    {2, {{0, 0, 1, 2}, {1, 0, 2, 2}}},
    {3, {{0, 0, 1, 2}, {1, 0, 2, 1}, {1, 1, 2, 2}}},
    {4, {{0, 0, 1, 1}, {1, 0, 2, 1}, {0, 1, 1, 2}, {1, 1, 2, 2}}},
};
constexpr int NL = sizeof(g_layouts) / sizeof(g_layouts[0]);
constexpr int QUARTERS = 3;

RECT ZoneIn(RECT a, Zone z) {
    int w = a.right - a.left, h = a.bottom - a.top;
    return {a.left + w * z.x0 / GRID, a.top + h * z.y0 / GRID, a.left + w * z.x1 / GRID,
            a.top + h * z.y1 / GRID};
}

int MonitorDpi(HMONITOR mon) {
    UINT dx, dy;
    return SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy)) ? dx : 96;
}

// Every thread of the mod works in physical pixels, like the window frames
// reported by DWM and the points reported to low-level mouse hooks.
void InitThread() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
}

bool StartThread(LPTHREAD_START_ROUTINE proc, HANDLE& thread, DWORD& threadId) {
    thread = CreateThread(nullptr, 0, proc, nullptr, 0, &threadId);
    return thread != nullptr;
}

// Waits until the thread is gone: a new instance of a feature must never start
// while the old thread still uses the same globals.
void StopThread(HANDLE thread, DWORD threadId) {
    // Posting fails until the thread has created its message queue.
    while (!PostThreadMessage(threadId, WM_QUIT, 0, 0) &&
           WaitForSingleObject(thread, 10) == WAIT_TIMEOUT) {
    }
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
}

bool IsFloating(HWND hwnd) {
    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
    LONG_PTR ex = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    RECT r;
    return (style & WS_THICKFRAME) && (ex & WS_EX_TOPMOST) && GetWindowRect(hwnd, &r) &&
           r.right - r.left >= 160 && r.bottom - r.top >= 120;
}

bool IsCandidate(HWND hwnd, bool* floating) {
    WCHAR cls[32] = L"";
    DWORD cloaked = 0;
    if (!IsWindowVisible(hwnd))
        return false;
    LONG_PTR ex = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    GetClassName(hwnd, cls, 32);
    DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked || !GetWindowTextLength(hwnd) || (ex & WS_EX_TRANSPARENT) ||
        !lstrcmpW(cls, L"Progman"))
        return false;
    bool normal = (ex & WS_EX_APPWINDOW) || (!GetWindow(hwnd, GW_OWNER) && !(ex & WS_EX_TOOLWINDOW));
    bool isFloating = !normal && IsFloating(hwnd);
    if (floating)
        *floating = isFloating;
    return normal || isFloating;
}

// A window as the split detection sees it. ok: it can be part of a split, that
// is, it isn't minimized or maximized.
struct Win {
    HWND w;
    HMONITOR mon;
    RECT f;
    bool floating, ok;
};

Win MakeWin(HWND hwnd) {
    Win win{};
    win.w = hwnd;
    win.ok = !IsIconic(hwnd) && !IsZoomed(hwnd) &&
             SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &win.f,
                                             sizeof(win.f)));
    if (win.ok) {
        win.mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        win.floating = IsFloating(hwnd);
    }
    return win;
}

// The monitor a window belongs to. A minimized window belongs to the monitor it
// is restored to.
HMONITOR WindowMonitor(HWND hwnd) {
    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    if (IsIconic(hwnd) && GetWindowPlacement(hwnd, &wp))
        return MonitorFromRect(&wp.rcNormalPosition, MONITOR_DEFAULTTONEAREST);
    return MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
}

bool Fits(const Win& win, const RECT& r) {
    const RECT& f = win.f;
    if (abs(f.left - r.left) <= TOL && abs(f.top - r.top) <= TOL &&
        abs(f.right - r.right) <= TOL && abs(f.bottom - r.bottom) <= TOL)
        return true;
    if (!win.floating || f.left < r.left - TOL || f.top < r.top - TOL ||
        f.right > r.right + TOL || f.bottom > r.bottom + TOL)
        return false;
    LONGLONG area = (LONGLONG)(f.right - f.left) * (f.bottom - f.top);
    return area * 10 >= (LONGLONG)(r.right - r.left) * (r.bottom - r.top) * 4;
}

bool FrameMatches(HWND hwnd, RECT r) {
    Win win{};
    win.w = hwnd;
    if (IsIconic(hwnd) ||
        FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &win.f, sizeof(win.f))))
        return false;
    win.floating = IsFloating(hwnd);
    return Fits(win, r);
}

// A split arrangement: windows that are in zones of the same layout. Not every
// zone has to be taken, and the dividers (px, py: the place of each grid line)
// don't have to be evenly spread, so the windows stay a split after the border
// between them was dragged.
struct Split {
    int layout, seedZone, n;
    int px[GRID + 1], py[GRID + 1];
    int idx[MAXMEMBERS];
    RECT zones[MAXMEMBERS];
    RECT work;
};

constexpr int MAXLIST = 128;
constexpr int UNSET = -0x7fffffff;

// An edge of a window is on grid line k when the line is known and near it. A
// line that isn't known yet takes the place of the edge, when that keeps a
// tenth of the work area between the lines.
bool BindLine(int* p, int k, int v) {
    if (p[k] != UNSET)
        return abs(v - p[k]) <= TOL;
    int min = (p[GRID] - p[0]) / 10;
    for (int j = 0; j <= GRID; j++)
        if (p[j] != UNSET && (j < k ? v < p[j] + min : v > p[j] - min))
            return false;
    p[k] = v;
    return true;
}

bool BindZone(Split& s, const RECT& f, Zone z) {
    int px[GRID + 1], py[GRID + 1];
    memcpy(px, s.px, sizeof(px));
    memcpy(py, s.py, sizeof(py));
    if (!BindLine(px, z.x0, f.left) || !BindLine(px, z.x1, f.right) ||
        !BindLine(py, z.y0, f.top) || !BindLine(py, z.y1, f.bottom))
        return false;
    memcpy(s.px, px, sizeof(px));
    memcpy(s.py, py, sizeof(py));
    return true;
}

// Puts the seed window in the zone s.seedZone of the layout s.layout, then the
// other windows in the zones that are left. A floating window doesn't fill its
// zone, so it can't tell where a divider is.
bool TrySplit(const Win* wins, int count, const bool* taken, int seed, Split& s) {
    const Layout& L = g_layouts[s.layout];
    const RECT a = s.work;
    for (int k = 0; k <= GRID; k++) {
        bool known = wins[seed].floating || k == 0 || k == GRID;
        s.px[k] = known ? a.left + (a.right - a.left) * k / GRID : UNSET;
        s.py[k] = known ? a.top + (a.bottom - a.top) * k / GRID : UNSET;
    }
    for (int z = 0; z < MAXMEMBERS; z++)
        s.idx[z] = -1;
    auto rect = [&](int z) {
        return RECT{s.px[L.z[z].x0], s.py[L.z[z].y0], s.px[L.z[z].x1], s.py[L.z[z].y1]};
    };
    if (wins[seed].floating ? !Fits(wins[seed], rect(s.seedZone))
                            : !BindZone(s, wins[seed].f, L.z[s.seedZone]))
        return false;
    s.idx[s.seedZone] = seed;
    s.n = 1;
    auto isFree = [&](int i) {
        if (i == seed || !wins[i].ok || (taken && taken[i]) || wins[i].mon != wins[seed].mon)
            return false;
        for (int z = 0; z < L.n; z++)
            if (s.idx[z] == i)
                return false;
        return true;
    };
    for (int i = 0; i < count; i++) {
        if (wins[i].floating || !isFree(i))
            continue;
        for (int z = 0; z < L.n; z++)
            if (s.idx[z] < 0 && BindZone(s, wins[i].f, L.z[z])) {
                s.idx[z] = i;
                s.n++;
                break;
            }
    }
    // The lines that no window touches are spread evenly between the others.
    for (int* p : {s.px, s.py})
        for (int k = 1; k < GRID; k++) {
            if (p[k] != UNSET)
                continue;
            int m = k + 1;
            while (p[m] == UNSET)
                m++;
            p[k] = p[k - 1] + (p[m] - p[k - 1]) / (m - k + 1);
        }
    for (int z = 0; z < L.n; z++)
        s.zones[z] = rect(z);
    for (int i = 0; i < count; i++) {
        if (!wins[i].floating || !isFree(i))
            continue;
        for (int z = 0; z < L.n; z++)
            if (s.idx[z] < 0 && Fits(wins[i], s.zones[z])) {
                s.idx[z] = i;
                s.n++;
                break;
            }
    }
    return true;
}

// Whether a window with this frame can be in a zone at all: every zone touches
// at least two edges of the work area. Cheap, so it is checked first.
bool MayBeInSplit(const Win& win, RECT* work) {
    MONITORINFO mi{sizeof(mi)};
    if (!win.ok || !GetMonitorInfo(win.mon, &mi))
        return false;
    *work = mi.rcWork;
    const RECT& f = win.f;
    int touching = (abs(f.left - work->left) <= TOL) + (abs(f.top - work->top) <= TOL) +
                   (abs(f.right - work->right) <= TOL) + (abs(f.bottom - work->bottom) <= TOL);
    return win.floating || touching >= 2;
}

// Finds the split that has the window wins[seed], among the windows that
// aren't taken: the one with the most windows; then one whose zones are all
// taken; then the layout with fewer zones. accept can turn a split down.
template <typename Accept>
bool FindSplit(const Win* wins, int count, const bool* taken, int seed, Split& best,
               Accept accept) {
    RECT work;
    if (count > MAXLIST || !MayBeInSplit(wins[seed], &work))
        return false;
    int bestScore = -1;
    for (int l = 0; l < NL; l++)
        for (int z = 0; z < g_layouts[l].n; z++) {
            Split s;
            s.layout = l;
            s.seedZone = z;
            s.work = work;
            if (!TrySplit(wins, count, taken, seed, s))
                continue;
            int score = s.n * 100 + (s.n == g_layouts[l].n ? 50 : 0) +
                        (MAXMEMBERS - g_layouts[l].n) * 4;
            if (score > bestScore && accept(s)) {
                best = s;
                bestScore = score;
            }
        }
    return bestScore >= 0;
}

bool FindSplit(const Win* wins, int count, const bool* taken, int seed, Split& best) {
    return FindSplit(wins, count, taken, seed, best, [](const Split&) { return true; });
}

struct WindowList {
    int n;
    Win w[MAXLIST];
};

BOOL CALLBACK CollectProc(HWND hwnd, LPARAM lp) {
    auto* list = (WindowList*)lp;
    if (!IsCandidate(hwnd, nullptr))
        return TRUE;
    Win win = MakeWin(hwnd);
    if (!win.ok)
        return TRUE;
    list->w[list->n++] = win;
    return list->n < MAXLIST;
}

HWND RootAt(POINT pt) {
    HWND hwnd = WindowFromPoint(pt);
    return hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
}

// The windows of a split, without the empty zones. self: the window asked for.
struct Group {
    int n, self;
    HWND w[MAXMEMBERS];
    RECT r[MAXMEMBERS];
    int zone[MAXMEMBERS];
    Split s;
};

// Finds the split of the window root. It is called from low-level hooks, so
// the common case, a window that isn't in any zone, returns after a few calls,
// without listing the open windows.
int FindGroupOf(HWND root, Group& g) {
    g.n = g.self = 0;
    if (!root || !IsCandidate(root, nullptr))
        return 0;
    RECT work;
    if (!MayBeInSplit(MakeWin(root), &work))
        return 0;
    WindowList list{};
    EnumWindows(CollectProc, (LPARAM)&list);
    int seed = -1;
    for (int i = 0; i < list.n && seed < 0; i++)
        if (list.w[i].w == root)
            seed = i;
    if (seed < 0 || !FindSplit(list.w, list.n, nullptr, seed, g.s))
        return 0;
    for (int z = 0; z < g_layouts[g.s.layout].n; z++) {
        if (g.s.idx[z] < 0)
            continue;
        if (z == g.s.seedZone)
            g.self = g.n;
        g.w[g.n] = list.w[g.s.idx[z]].w;
        g.r[g.n] = g.s.zones[z];
        g.zone[g.n++] = z;
    }
    return g.n;
}

int FindSplitGroup(POINT pt, HWND* members, RECT* zones) {
    Group g;
    int n = FindGroupOf(RootAt(pt), g);
    for (int m = 0; m < n; m++) {
        members[m] = g.w[m];
        zones[m] = g.r[m];
    }
    return n;
}

int RefreshRate(HMONITOR mon) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    if (GetMonitorInfoW(mon, &mi) &&
        EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency > 1)
        return dm.dmDisplayFrequency;
    return 60;
}

// The output of a monitor among those of a factory.
IDXGIOutput* FindOutput(IDXGIFactory1* factory, HMONITOR mon) {
    IDXGIOutput* found = nullptr;
    IDXGIAdapter1* adapter = nullptr;
    for (UINT a = 0; !found && SUCCEEDED(factory->EnumAdapters1(a, &adapter)); a++) {
        IDXGIOutput* output = nullptr;
        for (UINT o = 0; !found && SUCCEEDED(adapter->EnumOutputs(o, &output)); o++) {
            DXGI_OUTPUT_DESC desc;
            if (SUCCEEDED(output->GetDesc(&desc)) && desc.Monitor == mon)
                found = output;
            else
                output->Release();
        }
        adapter->Release();
    }
    return found;
}

// Paces the frames of an animation with the vertical blank of one monitor, so
// each screen refresh shows exactly one new frame at any refresh rate. Falls
// back to the DWM composition clock, then to a plain sleep.
//
// Everything that asks the display drivers is done by a helper thread: the
// output of the screen is looked up there, and its blank is waited for there,
// with a limit. The screen of a display driver without real hardware (a
// virtual screen) may report its blank late or never, and such drivers can
// take long to list their outputs: both would hold the thread that draws and
// handles the keys. A screen whose blank was late is paced by the clock of
// the desktop for a while, longer each time it happens again.
struct FrameClock {
    std::atomic<DWORD> interval{16};
    int shortWaits = 0;
    bool active = false;
    HMONITOR monitor = nullptr;
    HANDLE thread = nullptr, ask = nullptr, done = nullptr;
    std::atomic<bool> quit{false};
    // The number of the helper that is listened to: one that a screen held
    // past the end of the clock ends when it comes back.
    std::atomic<DWORD> helper{0};
    // What the helper is asked for: the output of this screen, with a number
    // that goes up with every start of the clock, and a wait for its blank.
    std::atomic<HMONITOR> wanted{nullptr};
    std::atomic<DWORD> wantedTurn{0}, readyTurn{0};
    std::atomic<bool> wantBlank{false}, blank{false};
    DWORD turn = 0;
    // A wait was asked for, and its end was not seen yet.
    bool busy = false;
    // When this thread was last let go on.
    LARGE_INTEGER woke{};
    // The screens whose blank was late or missing: when, and how often.
    struct LateScreen {
        HMONITOR monitor;
        DWORD at;
        int times;
    };
    LateScreen late[4]{};

    static DWORD WINAPI Helper(LPVOID param) {
        auto* clock = (FrameClock*)param;
        IDXGIFactory1* factory = nullptr;
        IDXGIOutput* output = nullptr;
        HMONITOR have = nullptr;
        DWORD turn = 0, mine = clock->helper;
        auto drop = [&] {
            if (output)
                output->Release();
            if (factory)
                factory->Release();
            output = nullptr;
            factory = nullptr;
            have = nullptr;
        };
        for (;;) {
            WaitForSingleObject(clock->ask, INFINITE);
            if (clock->quit || clock->helper != mine)
                break;
            DWORD wantedTurn = clock->wantedTurn;
            if (wantedTurn != turn) {
                HMONITOR mon = clock->wanted;
                // The outputs are listed again for another screen, and after
                // the screens changed.
                if (mon && (mon != have || !factory || !factory->IsCurrent())) {
                    drop();
                    if (SUCCEEDED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void**)&factory)))
                        output = FindOutput(factory, mon);
                    have = mon;
                }
                if (mon) {
                    int rate = RefreshRate(mon);
                    clock->interval = rate >= 1000 ? 1 : 1000 / rate;
                }
                turn = wantedTurn;
                clock->readyTurn = turn;
            }
            if (clock->wantBlank.exchange(false)) {
                bool wait = output && have == clock->wanted;
                bool came = wait && SUCCEEDED(output->WaitForVBlank());
                if (clock->quit || clock->helper != mine)
                    break;
                clock->blank = came;
                SetEvent(clock->done);
            }
        }
        drop();
        return 0;
    }

    void Create() {
        ask = CreateEvent(nullptr, FALSE, FALSE, nullptr);
        done = CreateEvent(nullptr, FALSE, FALSE, nullptr);
        quit = false;
        busy = false;
        helper++;
        if (ask && done)
            thread = CreateThread(nullptr, 0, Helper, this, 0, nullptr);
    }

    void Destroy() {
        Stop();
        if (!thread)
            return;
        quit = true;
        SetEvent(ask);
        // A helper that is still held by a screen is left behind with its
        // events; the process of a tool mod ends after this.
        if (WaitForSingleObject(thread, 1000) == WAIT_OBJECT_0) {
            CloseHandle(ask);
            CloseHandle(done);
        }
        CloseHandle(thread);
        thread = ask = done = nullptr;
    }

    // Nothing here waits for a display driver: the helper is told the screen.
    void Start(HMONITOR mon) {
        Stop();
        monitor = mon;
        shortWaits = 0;
        wanted = mon;
        turn = ++wantedTurn;
        if (thread)
            SetEvent(ask);
        QueryPerformanceCounter(&woke);
        active = true;
    }

    void Stop() { active = false; }

    LateScreen* LateEntry(HMONITOR mon) {
        for (LateScreen& entry : late)
            if (entry.monitor == mon)
                return &entry;
        return nullptr;
    }

    // 2 seconds after the first time, twice as long after each next one, up
    // to 10 minutes.
    bool IsLate(HMONITOR mon) {
        LateScreen* entry = LateEntry(mon);
        if (!entry)
            return false;
        DWORD pause = entry->times >= 9 ? 600000 : (DWORD)2000 << (entry->times - 1);
        return GetTickCount() - entry->at < (pause < 600000 ? pause : 600000);
    }

    void NoteLate(HMONITOR mon) {
        DWORD now = GetTickCount();
        LateScreen* entry = LateEntry(mon);
        if (!entry) {
            // In place of the one noted longest ago.
            entry = &late[0];
            for (LateScreen& other : late)
                if (now - other.at > now - entry->at)
                    entry = &other;
            *entry = {mon, now, 0};
        } else if (now - entry->at > 30 * 60 * 1000) {
            // Long ago: as if for the first time.
            entry->times = 0;
        }
        entry->at = now;
        entry->times++;
        if (entry->times == 1)
            Wh_Log(L"A screen's blank was late or missing: paced by the desktop's clock");
    }

    // Waits for the blank of the screen, for a little more than two frames
    // at most. False: there was none in that time, or the screen is not one
    // to wait for.
    bool WaitForBlank() {
        if (!thread || !monitor)
            return false;
        // The end of a wait that took too long.
        if (busy && WaitForSingleObject(done, 0) == WAIT_OBJECT_0)
            busy = false;
        if (busy || IsLate(monitor))
            return false;
        if (readyTurn != turn) {
            // The output is still looked up.
            SetEvent(ask);
            return false;
        }
        wantBlank = true;
        busy = true;
        SetEvent(ask);
        if (WaitForSingleObject(done, interval * 2 + 10) != WAIT_OBJECT_0) {
            NoteLate(monitor);
            return false;
        }
        busy = false;
        if (!blank)
            NoteLate(monitor);
        return blank;
    }

    void Wait() {
        SlowStep slow(L"waiting for the next frame", 150);
        LARGE_INTEGER t0, t1, freq;
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&t0);
        if (!WaitForBlank()) {
            // The clock of the desktop follows the main screen, which may
            // show more frames than this one: on until this screen is due.
            DWORD every = interval;
            for (int flushes = 0; flushes < 8; flushes++) {
                LARGE_INTEGER before;
                QueryPerformanceCounter(&before);
                if (FAILED(DwmFlush())) {
                    Sleep(every);
                    break;
                }
                QueryPerformanceCounter(&t1);
                bool atOnce = (t1.QuadPart - before.QuadPart) * 4000 < freq.QuadPart;
                if (atOnce || (t1.QuadPart - woke.QuadPart) * 5000 >= freq.QuadPart * every * 3)
                    break;
            }
        }
        QueryPerformanceCounter(&t1);
        woke = t1;
        // A display that is off or remote can report a blank right away; don't
        // let the loop spin then.
        bool isShort = (t1.QuadPart - t0.QuadPart) * 4000 < freq.QuadPart;
        shortWaits = isShort ? shortWaits + 1 : 0;
        if (shortWaits >= 3)
            Sleep(interval);
    }
};

// While the clock is active: wait for the vertical blank, handle the input that
// arrived meanwhile, draw one frame.
template <typename Callback>
void RunMessageLoop(FrameClock& clock, Callback onFrame) {
    for (;;) {
        if (clock.active)
            clock.Wait();
        else
            MsgWaitForMultipleObjectsEx(0, nullptr, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                return;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        if (clock.active)
            onFrame();
    }
}

}  // namespace common

using common::MAXMEMBERS;

namespace radial {
// An app's icon, made for the caller, who destroys it. size: of the icon of
// a program, in pixels.
HICON MakeAppIcon(HWND hwnd, int size = 64);
}  // namespace radial

namespace split {

using namespace common;

constexpr int MAXWIN = 12;
constexpr DWORD WINDOW_CORNER_PREFERENCE = 33;
constexpr int CORNER_ROUND = 2;

struct {
    std::atomic<bool> enabled;
    std::atomic<bool> dragIcon;
    std::atomic<bool> screenBadges;
    std::atomic<bool> assist;
    std::atomic<bool> assistLocal;
    std::atomic<bool> assistSkipTaken;
    std::atomic<bool> link;
    std::atomic<bool> glue;
} settings;

HANDLE g_thread;
DWORD g_threadId;
HWND g_preview, g_chooser, g_hwnd;
BOOL g_oldDock = TRUE;
bool g_dockChanged;
HFONT g_font, g_badgeFont;
RECT g_work;
POINT g_start;
UINT_PTR g_timer;
bool g_tracking;
FrameClock g_frames;
int g_ticks, g_dpi = 96, g_hl = -1, g_hz = -1, g_layout, g_zone, g_done, g_nused;
int g_count, g_hover = -1;
DWORD g_shownAt;
bool g_force;
HWND g_used[MAXWIN], g_wins[MAXWIN];
// The number of its screen for each window that is offered; 0: no badge.
int g_screenOf[MAXWIN];
HTHUMBNAIL g_thumbs[MAXWIN];
RECT g_tiles[MAXWIN];

int Sc(int v) {
    return MulDiv(v, g_dpi, 96);
}

void Fill(HDC dc, RECT r, COLORREF c) {
    HBRUSH b = CreateSolidBrush(c);
    FillRect(dc, &r, b);
    DeleteObject(b);
}

bool SameRect(const RECT& a, const RECT& b) {
    return abs(a.left - b.left) <= 1 && abs(a.top - b.top) <= 1 &&
           abs(a.right - b.right) <= 1 && abs(a.bottom - b.bottom) <= 1;
}

// Moves the window so that its visible frame is z. wr and fr get the window
// rectangle and the frame it had before.
bool MoveFrame(HWND hwnd, RECT z, RECT* wr, RECT* fr) {
    if (!GetWindowRect(hwnd, wr))
        return false;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, fr, sizeof(*fr))))
        *fr = *wr;
    int l = fr->left - wr->left, t = fr->top - wr->top;
    int r = wr->right - fr->right, b = wr->bottom - fr->bottom;
    SetWindowPos(hwnd, nullptr, z.left - l, z.top - t, z.right - z.left + l + r,
                 z.bottom - z.top + t + b, SWP_NOZORDER | SWP_NOACTIVATE);
    return true;
}

// A window that is moved to a monitor with another scaling resizes itself when
// it arrives, some apps a moment later, and its invisible borders change. Such
// a window is placed again until it stays in its zone.
HWND g_fixWnd;
RECT g_fixRect;
int g_fixTries;
UINT_PTR g_fixTimer;

void StopFix() {
    if (g_fixTimer)
        KillTimer(nullptr, g_fixTimer);
    g_fixTimer = 0;
}

void CALLBACK FixProc(HWND, UINT, UINT_PTR, DWORD) {
    RECT wr, fr;
    if (++g_fixTries > 8 || !IsWindow(g_fixWnd) || IsIconic(g_fixWnd) || IsZoomed(g_fixWnd) ||
        IsHungAppWindow(g_fixWnd)) {
        StopFix();
        return;
    }
    if (SUCCEEDED(DwmGetWindowAttribute(g_fixWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &fr,
                                        sizeof(fr))) &&
        !SameRect(fr, g_fixRect))
        MoveFrame(g_fixWnd, g_fixRect, &wr, &fr);
}

bool Place(HWND hwnd, RECT z) {
    if (!IsWindow(hwnd) || IsHungAppWindow(hwnd))
        return false;
    HMONITOR from = WindowMonitor(hwnd);
    if (IsZoomed(hwnd) || IsIconic(hwnd))
        ShowWindow(hwnd, SW_RESTORE);
    RECT before, fr, wr, now;
    if (!MoveFrame(hwnd, z, &before, &fr))
        return false;
    StopFix();
    if (from != MonitorFromRect(&z, MONITOR_DEFAULTTONEAREST)) {
        // Right away with the borders the window has on the new monitor, and
        // again later in case the app resizes itself after that.
        if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &now,
                                            sizeof(now))) &&
            !SameRect(now, z))
            MoveFrame(hwnd, z, &wr, &now);
        g_fixWnd = hwnd;
        g_fixRect = z;
        g_fixTries = 0;
        g_fixTimer = SetTimer(nullptr, 0, 100, FixProc);
    }
    GetWindowRect(hwnd, &wr);
    return !EqualRect(&wr, &before) || EqualRect(&fr, &z);
}

void HideChooser() {
    for (int i = 0; i < g_count; i++)
        if (g_thumbs[i])
            DwmUnregisterThumbnail(g_thumbs[i]);
    g_count = 0;
    g_hover = -1;
    ShowWindow(g_chooser, SW_HIDE);
}

BOOL CALLBACK EnumProc(HWND hwnd, LPARAM) {
    for (int i = 0; i < g_nused; i++)
        if (hwnd == g_used[i])
            return TRUE;
    if (IsHungAppWindow(hwnd) || !IsCandidate(hwnd, nullptr))
        return TRUE;
    if (settings.assistLocal &&
        WindowMonitor(hwnd) != MonitorFromRect(&g_work, MONITOR_DEFAULTTONEAREST))
        return TRUE;
    g_wins[g_count++] = hwnd;
    return g_count < MAXWIN;
}

// The number of its screen for each window that is offered, as on the icons
// of the Alt+Tab view and of the Start menu: none while all of them are on
// one screen.
void NoteScreens() {
    std::vector<std::pair<int, HMONITOR>> screens;
    if (settings.screenBadges && GetSystemMetrics(SM_CMONITORS) > 1)
        screens = displays::Screens();
    int first = 0;
    bool several = false;
    for (int i = 0; i < g_count; i++) {
        int number = screens.size() > 1 ? displays::NumberOfScreen(g_wins[i], screens) : 0;
        g_screenOf[i] = number;
        several |= first && number && number != first;
        if (!first)
            first = number;
    }
    if (!several)
        for (int i = 0; i < g_count; i++)
            g_screenOf[i] = 0;
}

void ShowChooser(RECT b) {
    HideChooser();
    EnumWindows(EnumProc, 0);
    if (!g_count)
        return;
    NoteScreens();

    g_dpi = MonitorDpi(MonitorFromRect(&g_work, MONITOR_DEFAULTTONEAREST));
    if (g_font)
        DeleteObject(g_font);
    g_font = CreateFont(-Sc(14), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                        CLEARTYPE_QUALITY, 0, L"Segoe UI");
    if (g_badgeFont)
        DeleteObject(g_badgeFont);
    g_badgeFont = CreateFont(-Sc(18), 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                             CLEARTYPE_QUALITY, 0, L"Segoe UI");

    int w = b.right - b.left, h = b.bottom - b.top, p = Sc(24), top = Sc(56);
    int cols = 1, tw = 0;
    for (int c = 1; c <= g_count; c++) {
        int r = (g_count + c - 1) / c;
        int byW = (w - p * (c + 1)) / c, byH = (h - top - p * (r + 1)) / r * 16 / 10;
        int s = byW < byH ? byW : byH;
        if (s > tw) {
            tw = s;
            cols = c;
        }
    }
    int rows = (g_count + cols - 1) / cols, th = tw * 10 / 16;
    int x0 = (w - cols * tw - (cols - 1) * p) / 2;
    int y0 = top + (h - top - rows * th - (rows - 1) * p) / 2;

    SetWindowPos(g_chooser, HWND_TOPMOST, b.left, b.top, w, h, SWP_NOACTIVATE);

    for (int i = 0; i < g_count; i++) {
        int x = x0 + i % cols * (tw + p), y = y0 + i / cols * (th + p);
        g_tiles[i] = {x, y, x + tw, y + th};
        g_thumbs[i] = nullptr;
        if (FAILED(DwmRegisterThumbnail(g_chooser, g_wins[i], &g_thumbs[i]))) {
            g_thumbs[i] = nullptr;
            continue;
        }
        RECT t{x + Sc(8), y + Sc(36), x + tw - Sc(8), y + th - Sc(8)};
        int aw = t.right - t.left, ah = t.bottom - t.top;
        SIZE s{};
        DwmQueryThumbnailSourceSize(g_thumbs[i], &s);
        if (s.cx > 0 && s.cy > 0 && s.cx * ah > s.cy * aw) {
            int nh = aw * s.cy / s.cx;
            t.top += (ah - nh) / 2;
            t.bottom = t.top + nh;
        } else if (s.cx > 0 && s.cy > 0) {
            int nw = ah * s.cx / s.cy;
            t.left += (aw - nw) / 2;
            t.right = t.left + nw;
        }
        DWM_THUMBNAIL_PROPERTIES tp{};
        tp.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE;
        tp.rcDestination = t;
        tp.fVisible = TRUE;
        DwmUpdateThumbnailProperties(g_thumbs[i], &tp);
    }

    g_shownAt = GetTickCount();
    ShowWindow(g_chooser, SW_SHOW);
    // The chooser takes the keyboard, so Esc reaches it as a key press. The
    // empty input lets this process take the foreground.
    INPUT in{};
    in.mi.dwExtraInfo = INPUT_TAG;
    SendInput(1, &in, sizeof(INPUT));
    SetForegroundWindow(g_chooser);
    InvalidateRect(g_chooser, nullptr, TRUE);
}

// Whether the zone already has a window: the window that is seen in the middle
// of the zone fills it. That window isn't offered for the other zones either.
bool ZoneTaken(RECT zone) {
    HWND hwnd = RootAt({(zone.left + zone.right) / 2, (zone.top + zone.bottom) / 2});
    if (!hwnd || !IsCandidate(hwnd, nullptr))
        return false;
    for (int i = 0; i < g_nused; i++)
        if (g_used[i] == hwnd)
            return false;
    Win win = MakeWin(hwnd);
    if (!win.ok || !Fits(win, zone))
        return false;
    if (g_nused < MAXWIN)
        g_used[g_nused++] = hwnd;
    return true;
}

void NextChooser() {
    const Layout& L = g_layouts[g_layout];
    for (g_zone = 0; g_zone < L.n; g_zone++) {
        if (g_done >> g_zone & 1)
            continue;
        if (!settings.assistSkipTaken || !ZoneTaken(ZoneIn(g_work, L.z[g_zone])))
            break;
        g_done |= 1 << g_zone;
    }
    if (g_zone < L.n)
        ShowChooser(ZoneIn(g_work, L.z[g_zone]));
}

RECT CloseRect(int i) {
    if (i < 0) {
        RECT rc;
        GetClientRect(g_chooser, &rc);
        int s = Sc(32), m = Sc(12);
        return {rc.right - m - s, m, rc.right - m, m + s};
    }
    int s = Sc(24), m = Sc(6);
    RECT& t = g_tiles[i];
    return {t.right - m - s, t.top + m, t.right - m, t.top + m + s};
}

int HitTile(LPARAM lp) {
    POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
    RECT r = CloseRect(-1);
    if (PtInRect(&r, pt))
        return 2 * MAXWIN;
    for (int i = 0; i < g_count; i++) {
        r = CloseRect(i);
        if (PtInRect(&r, pt))
            return MAXWIN + i;
        if (PtInRect(&g_tiles[i], pt))
            return i;
    }
    return -1;
}

void DrawClose(HDC dc, RECT r, bool hot) {
    Fill(dc, r, hot ? RGB(196, 43, 28) : RGB(72, 72, 72));
    HPEN pen = CreatePen(PS_SOLID, Sc(2), RGB(255, 255, 255));
    HGDIOBJ old = SelectObject(dc, pen);
    int d = (r.right - r.left) * 3 / 10;
    MoveToEx(dc, r.left + d, r.top + d, nullptr);
    LineTo(dc, r.right - d, r.bottom - d);
    MoveToEx(dc, r.right - d, r.top + d, nullptr);
    LineTo(dc, r.left + d, r.bottom - d);
    SelectObject(dc, old);
    DeleteObject(pen);
}

// The number of a window's screen, before its title: a square in the color
// of the screen, of the size of the button that closes the window, and the
// number in a dark color of the same kind. The screen's color also lines the
// top of the tile, so the windows of one screen are told at a glance.
void DrawScreenBadge(HDC dc, RECT tile, int screen) {
    displays::ScreenColor color = displays::ColorOfScreen(screen);
    COLORREF light = RGB(color.r, color.g, color.b);
    Fill(dc, {tile.left, tile.top, tile.right, tile.top + Sc(3)}, light);
    int s = Sc(24), m = Sc(6);
    RECT box{tile.left + m, tile.top + m, tile.left + m + s, tile.top + m + s};
    Fill(dc, box, light);
    WCHAR text[8];
    swprintf_s(text, L"%d", screen);
    HGDIOBJ oldFont = SelectObject(dc, g_badgeFont);
    COLORREF oldColor = SetTextColor(dc, RGB(color.inkR, color.inkG, color.inkB));
    DrawText(dc, text, -1, &box, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
    SetTextColor(dc, oldColor);
    SelectObject(dc, oldFont);
}

void PaintChooser(HDC dc, RECT rc) {
    Fill(dc, rc, RGB(32, 32, 32));
    HGDIOBJ oldFont = SelectObject(dc, g_font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    for (int i = 0; i < g_count; i++) {
        Fill(dc, g_tiles[i], i == g_hover ? RGB(0, 95, 184) : RGB(56, 56, 56));
        WCHAR title[256] = L"";
        GetWindowText(g_wins[i], title, 256);
        RECT tr = g_tiles[i];
        tr.left += g_screenOf[i] ? Sc(38) : Sc(10);
        tr.right -= Sc(36);
        tr.bottom = tr.top + Sc(36);
        if (g_screenOf[i])
            DrawScreenBadge(dc, g_tiles[i], g_screenOf[i]);
        DrawText(dc, title, -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
        DrawClose(dc, CloseRect(i), g_hover == MAXWIN + i);
    }
    DrawClose(dc, CloseRect(-1), g_hover == 2 * MAXWIN);
    SelectObject(dc, oldFont);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            PaintChooser(dc, rc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            int i = HitTile(lp);
            if (i != g_hover) {
                g_hover = i;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_hover != -1) {
                g_hover = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP: {
            int i = HitTile(lp);
            if (i >= MAXWIN && i < 2 * MAXWIN) {
                HWND victim = g_wins[i - MAXWIN];
                PostMessage(victim, WM_CLOSE, 0, 0);
                if (g_nused < MAXWIN)
                    g_used[g_nused++] = victim;
                ShowChooser(ZoneIn(g_work, g_layouts[g_layout].z[g_zone]));
                return 0;
            }
            HWND pick = i >= 0 && i < MAXWIN ? g_wins[i] : nullptr;
            HideChooser();
            if (!pick)
                return 0;
            RECT zone = ZoneIn(g_work, g_layouts[g_layout].z[g_zone]);
            if (Place(pick, zone))
                g_done |= 1 << g_zone;
            if (g_nused < MAXWIN)
                g_used[g_nused++] = pick;
            NextChooser();
            if (!IsWindowVisible(g_chooser))
                SetForegroundWindow(pick);
            return 0;
        }
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE)
                HideChooser();
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE)
                HideChooser();
            break;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

// Set while a window is moved or resized: g_others are the other windows, as
// they were when that started; g_glueRect is the zone the window is glued to
// when it is released now.
WindowList g_others;
RECT g_startFrame, g_glueRect;
bool g_sizing, g_glueOk, g_glued;

void CALLBACK ApplyProc(HWND, UINT, UINT_PTR, DWORD) {
    bool zoomed = IsZoomed(g_hwnd);
    ++g_ticks;
    if (g_glued ? g_ticks < 2 : g_force ? g_ticks < 6 : !zoomed && g_ticks < 20)
        return;
    KillTimer(nullptr, g_timer);
    g_timer = 0;
    if (g_glued) {
        Place(g_hwnd, g_glueRect);
        return;
    }
    RECT zone = ZoneIn(g_work, g_layouts[g_layout].z[g_zone]);
    if ((!g_force && !zoomed) || !Place(g_hwnd, zone))
        return;
    g_done = 1 << g_zone;
    g_used[0] = g_hwnd;
    g_nused = 1;
    if (settings.assist)
        NextChooser();
}

RECT g_previewRect;
bool g_previewShown;

void ShowAt(HWND hwnd, HWND after, RECT r, RECT& last, bool& shown) {
    if (shown && EqualRect(&r, &last))
        return;
    SetWindowPos(hwnd, after, r.left, r.top, r.right - r.left, r.bottom - r.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    last = r;
    shown = true;
}

void HideAt(HWND hwnd, bool& shown) {
    if (shown)
        ShowWindow(hwnd, SW_HIDE);
    shown = false;
}

int GetUserInt(PCWSTR name, int def);
void SetUserInt(PCWSTR name, int value);

// Dragging a window as its icon: while a window is dragged by its title bar
// with the mouse, it is not drawn, and its icon follows the pointer in its
// place. A window that is drawn anew in another place for every frame is
// what makes dragging slow on a screen that is sent over a network, or with
// a graphics card that saves energy. The window isn't hidden, which would
// end its dragging: it is made transparent, and still moves with the
// pointer, so everything that goes by its place works as before.
struct Hidden {
    HWND hwnd;         // the window that isn't drawn (null: none)
    bool madeLayered;  // it had no transparency of its own before
    BYTE alpha;        // what it had, if it did
    DWORD flags;
    COLORREF key;
};
Hidden g_hidden;
// This drag is one of a title bar, with the mouse; the window was asked to be
// transparent (once for a drag); the screen the window was on.
bool g_iconDrag, g_hideTried;
HMONITOR g_startMon;
// The window with the icon: whose it shows, its size and its place.
HWND g_icon, g_iconOf;
int g_iconSide;
POINT g_iconAt;
bool g_iconShown;
// When the button was seen up while the drag was not told to be over.
DWORD g_buttonUpAt;

bool ButtonDown() {
    return GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) < 0;
}

// False: the window can't be made transparent (it is of a program with more
// rights, or it draws its own transparency), and is dragged as usual.
bool HideDragged(HWND hwnd) {
    // An app that doesn't answer would keep this thread waiting.
    if (g_hidden.hwnd || IsHungAppWindow(hwnd))
        return false;
    Hidden hidden{};
    hidden.hwnd = hwnd;
    LONG_PTR ex = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_LAYERED) {
        if (!GetLayeredWindowAttributes(hwnd, &hidden.key, &hidden.alpha, &hidden.flags))
            return false;
    } else {
        hidden.madeLayered = true;
        SetWindowLongPtr(hwnd, GWL_EXSTYLE, ex | WS_EX_LAYERED);
        if (!(GetWindowLongPtr(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED))
            return false;
    }
    if (!SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA)) {
        if (hidden.madeLayered)
            SetWindowLongPtr(hwnd, GWL_EXSTYLE, ex);
        return false;
    }
    g_hidden = hidden;
    // Noted, so that the window is shown again by the next start if this
    // program is ended in the middle of the drag.
    SetUserInt(L"hiddenWindowWas", hidden.madeLayered ? -1 : hidden.alpha);
    SetUserInt(L"hiddenWindow", (int)(LONG_PTR)hwnd);
    return true;
}

void RestoreHidden(const Hidden& hidden) {
    HWND hwnd = hidden.hwnd;
    if (!IsWindow(hwnd))
        return;
    if (!hidden.madeLayered) {
        SetLayeredWindowAttributes(hwnd, hidden.key, hidden.alpha, hidden.flags);
        return;
    }
    // Seen again at once, also where the style can't be taken back.
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    SetWindowLongPtr(hwnd, GWL_EXSTYLE,
                     GetWindowLongPtr(hwnd, GWL_EXSTYLE) & ~(LONG_PTR)WS_EX_LAYERED);
    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_ERASE | RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN);
}

void ShowDragged() {
    if (!g_hidden.hwnd)
        return;
    RestoreHidden(g_hidden);
    g_hidden = {};
    SetUserInt(L"hiddenWindow", 0);
}

// At the start: a window that was left transparent is shown again.
void RecoverHidden() {
    Hidden hidden{};
    hidden.hwnd = (HWND)(LONG_PTR)GetUserInt(L"hiddenWindow", 0);
    if (!hidden.hwnd)
        return;
    int was = GetUserInt(L"hiddenWindowWas", -1);
    hidden.madeLayered = was < 0;
    hidden.alpha = (BYTE)(was < 0 ? 255 : was);
    hidden.flags = LWA_ALPHA;
    // Only a window that is as it was left: the number may be another
    // window's by now.
    COLORREF key;
    BYTE alpha = 255;
    DWORD flags = 0;
    if (IsWindow(hidden.hwnd) && !IsHungAppWindow(hidden.hwnd) &&
        GetLayeredWindowAttributes(hidden.hwnd, &key, &alpha, &flags) && (flags & LWA_ALPHA) &&
        !alpha)
        RestoreHidden(hidden);
    SetUserInt(L"hiddenWindow", 0);
}

void HideDragIcon() {
    if (g_iconShown && g_icon)
        ShowWindow(g_icon, SW_HIDE);
    g_iconShown = false;
}

// Draws the icon of a window into the window that follows the pointer.
void DrawDragIcon(HWND of, int side, POINT at) {
    HICON icon = radial::MakeAppIcon(of, side);
    bool own = icon != nullptr;
    DWORD_PTR got = 0;
    if (!icon && SendMessageTimeout(of, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 20, &got))
        icon = (HICON)got;
    if (!icon)
        icon = (HICON)GetClassLongPtr(of, GCLP_HICON);
    if (!icon)
        icon = LoadIcon(nullptr, IDI_APPLICATION);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = side;
    bi.bmiHeader.biHeight = -side;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP bitmap = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (bitmap && bits) {
        HGDIOBJ old = SelectObject(dc, bitmap);
        DrawIconEx(dc, 0, 0, icon, side, side, 0, nullptr, DI_NORMAL);
        GdiFlush();
        // An icon without transparency of its own leaves none in the
        // picture: what was drawn is opaque then.
        DWORD* pixels = (DWORD*)bits;
        bool anyAlpha = false;
        for (int i = 0; i < side * side && !anyAlpha; i++)
            anyAlpha = (pixels[i] >> 24) != 0;
        for (int i = 0; !anyAlpha && i < side * side; i++)
            if (pixels[i])
                pixels[i] |= 0xFF000000;
        POINT from{0, 0}, to{at.x - side / 2, at.y - side / 2};
        SIZE size{side, side};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_icon, screen, &to, &size, dc, &from, 0, &blend, ULW_ALPHA);
        SelectObject(dc, old);
    }
    if (bitmap)
        DeleteObject(bitmap);
    if (dc)
        DeleteDC(dc);
    ReleaseDC(nullptr, screen);
    if (own)
        DestroyIcon(icon);
}

// For each frame of a drag: the window is taken off the screen once it is
// moved, and its icon is kept at the pointer.
void DragIconFrame(POINT pt, bool dragged) {
    if (!g_iconDrag)
        return;
    if (!g_hidden.hwnd) {
        if (!dragged || g_hideTried)
            return;
        g_hideTried = true;
        if (!HideDragged(g_hwnd))
            return;
    }
    // The button is up and the end of the drag wasn't told (the app is
    // busy): the window is shown again all the same.
    if (ButtonDown()) {
        g_buttonUpAt = 0;
    } else if (!g_buttonUpAt) {
        g_buttonUpAt = GetTickCount() | 1;
    } else if (GetTickCount() - g_buttonUpAt > 700) {
        g_iconDrag = false;
        ShowDragged();
        HideDragIcon();
        return;
    }
    // Four times the size of the mouse pointer.
    int side = 4 * Sc(32);
    if (!g_iconShown || g_iconOf != g_hwnd || side != g_iconSide) {
        DrawDragIcon(g_hwnd, side, pt);
        g_iconOf = g_hwnd;
        g_iconSide = side;
        g_iconAt = pt;
        ShowWindow(g_icon, SW_SHOWNOACTIVATE);
        g_iconShown = true;
    } else if (pt.x != g_iconAt.x || pt.y != g_iconAt.y) {
        g_iconAt = pt;
        SetWindowPos(g_icon, HWND_TOPMOST, pt.x - side / 2, pt.y - side / 2, 0, 0,
                     SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

// A window that was let go on another screen than the one it was on is
// maximized there. Not one that wasn't moved after all (Esc), that Windows
// has placed itself, or that can't be maximized.
void MaximizeDropped(HWND hwnd, const MONITORINFO& mi) {
    RECT frame{}, rect;
    DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frame, sizeof(frame));
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (EqualRect(&frame, &g_startFrame) || IsHungAppWindow(hwnd) || IsZoomed(hwnd) ||
        !(GetWindowLongPtr(hwnd, GWL_STYLE) & WS_MAXIMIZEBOX) || !GetWindowRect(hwnd, &rect) ||
        !GetWindowPlacement(hwnd, &placement))
        return;
    using Arranged = BOOL(WINAPI*)(HWND);
    static Arranged arranged =
        (Arranged)GetProcAddress(GetModuleHandle(L"user32.dll"), "IsWindowArranged");
    if (arranged && arranged(hwnd))
        return;
    // The place it goes back to when it isn't maximized any more: where it
    // was let go, inside this screen. A placement leaves out a taskbar at
    // the top or the left of the main screen.
    const RECT& work = mi.rcWork;
    int width = std::min<int>(rect.right - rect.left, work.right - work.left);
    int height = std::min<int>(rect.bottom - rect.top, work.bottom - work.top);
    int x = std::clamp<int>(rect.left, work.left, work.right - width);
    int y = std::clamp<int>(rect.top, work.top, work.bottom - height);
    RECT area{};
    if (!(GetWindowLongPtr(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW))
        SystemParametersInfo(SPI_GETWORKAREA, 0, &area, 0);
    placement.rcNormalPosition = {x - area.left, y - area.top, x - area.left + width,
                                  y - area.top + height};
    placement.flags = 0;
    placement.showCmd = SW_SHOWMAXIMIZED;
    NoWindowAnimation still;
    SetWindowPlacement(hwnd, &placement);
}

void StopTracking() {
    g_frames.Stop();
    g_tracking = false;
    g_iconDrag = false;
    ShowDragged();
    HideDragIcon();
    HideAt(g_preview, g_previewShown);
}

// Resizing split windows together: while the border of a window of a split is
// dragged, the grid lines of that border follow it and the other windows are
// placed in their zones again.
struct {
    bool active;
    int n, layout, self, cx, cy;
    int px[GRID + 1], py[GRID + 1], px0[GRID + 1], py0[GRID + 1];
    HWND w[MAXMEMBERS];
    int zone[MAXMEMBERS];
    RECT inset[MAXMEMBERS], last[MAXMEMBERS];
    DWORD sent[MAXMEMBERS];
    RECT start;
} g_link;

void StopLink() {
    if (g_link.active)
        g_frames.Stop();
    g_link.active = false;
}

RECT LinkZone(int m) {
    const Zone z = g_layouts[g_link.layout].z[g_link.zone[m]];
    return {g_link.px[z.x0], g_link.py[z.y0], g_link.px[z.x1], g_link.py[z.y1]};
}

void MoveMember(int m, RECT r, bool async) {
    const RECT& in = g_link.inset[m];
    if (IsHungAppWindow(g_link.w[m]))
        return;
    SetWindowPos(g_link.w[m], nullptr, r.left - in.left, r.top - in.top,
                 r.right - r.left + in.left + in.right, r.bottom - r.top + in.top + in.bottom,
                 SWP_NOZORDER | SWP_NOACTIVATE | (async ? SWP_ASYNCWINDOWPOS : 0));
    g_link.last[m] = r;
    g_link.sent[m] = GetTickCount();
}

// Whether the window is still busy with the last move it was asked for. An app
// that needs longer than a frame to resize would otherwise collect a queue of
// moves and keep resizing after the mouse was released. A window that never
// gets there, because of its minimum size, is asked again after a moment.
bool MovePending(int m) {
    RECT f;
    if (IsRectEmpty(&g_link.last[m]) || GetTickCount() - g_link.sent[m] > 200 ||
        FAILED(DwmGetWindowAttribute(g_link.w[m], DWMWA_EXTENDED_FRAME_BOUNDS, &f, sizeof(f))))
        return false;
    return !SameRect(f, g_link.last[m]);
}

void MoveOthers(bool async) {
    for (int m = 0; m < g_link.n; m++) {
        RECT r = LinkZone(m);
        if (m == g_link.self || EqualRect(&r, &g_link.last[m]))
            continue;
        if (async && MovePending(m))
            continue;
        MoveMember(m, r, async);
    }
}

// Moves grid line k by d from where it was, keeping a tenth of the work area
// between it and the lines of the layout next to it.
void DragLine(int* p, const int* p0, bool vertical, int k, int d) {
    const Layout& L = g_layouts[g_link.layout];
    int min = (p0[GRID] - p0[0]) / 10, lo = p0[0] + min, hi = p0[GRID] - min;
    for (int z = 0; z < L.n; z++) {
        int lines[2] = {vertical ? L.z[z].x0 : L.z[z].y0, vertical ? L.z[z].x1 : L.z[z].y1};
        for (int j : lines) {
            if (j < k && p0[j] + min > lo)
                lo = p0[j] + min;
            if (j > k && p0[j] - min < hi)
                hi = p0[j] - min;
        }
    }
    int v = p0[k] + d;
    p[k] = v < lo ? lo : v > hi ? hi : v;
}

void LinkFrame(bool end) {
    HWND self = g_link.w[g_link.self];
    RECT f;
    if (!IsWindow(self) ||
        FAILED(DwmGetWindowAttribute(self, DWMWA_EXTENDED_FRAME_BOUNDS, &f, sizeof(f)))) {
        StopLink();
        return;
    }
    const Layout& L = g_layouts[g_link.layout];
    const Zone sz = L.z[g_link.zone[g_link.self]];
    const RECT& st = g_link.start;
    memcpy(g_link.px, g_link.px0, sizeof(g_link.px));
    memcpy(g_link.py, g_link.py0, sizeof(g_link.py));
    g_link.cx = g_link.cy = -1;
    if (sz.x0 > 0 && f.left != st.left) {
        g_link.cx = sz.x0;
        DragLine(g_link.px, g_link.px0, true, sz.x0, f.left - st.left);
    } else if (sz.x1 < GRID && f.right != st.right) {
        g_link.cx = sz.x1;
        DragLine(g_link.px, g_link.px0, true, sz.x1, f.right - st.right);
    }
    if (sz.y0 > 0 && f.top != st.top) {
        g_link.cy = sz.y0;
        DragLine(g_link.py, g_link.py0, false, sz.y0, f.top - st.top);
    } else if (sz.y1 < GRID && f.bottom != st.bottom) {
        g_link.cy = sz.y1;
        DragLine(g_link.py, g_link.py0, false, sz.y1, f.bottom - st.bottom);
    }
    if (!end) {
        MoveOthers(true);
        return;
    }
    // The last pass waits for the windows, so their real sizes can be read.
    for (int m = 0; m < g_link.n; m++)
        SetRectEmpty(&g_link.last[m]);
    MoveOthers(false);

    // A window that has a minimum size didn't shrink to its zone: move the
    // dragged line back so that the windows don't overlap.
    int fixX = 0, fixY = 0;
    for (int m = 0; m < g_link.n; m++) {
        RECT now;
        if (m == g_link.self ||
            FAILED(DwmGetWindowAttribute(g_link.w[m], DWMWA_EXTENDED_FRAME_BOUNDS, &now,
                                         sizeof(now))))
            continue;
        // A window that doesn't respond wasn't moved: there is no size it
        // was given to compare with, and the line isn't moved back for it.
        if (IsRectEmpty(&g_link.last[m]))
            continue;
        const Zone z = L.z[g_link.zone[m]];
        int dx = now.right - now.left - (g_link.last[m].right - g_link.last[m].left);
        int dy = now.bottom - now.top - (g_link.last[m].bottom - g_link.last[m].top);
        if (dx > 2 && !fixX && g_link.cx >= 0)
            fixX = z.x1 == g_link.cx ? dx : z.x0 == g_link.cx ? -dx : 0;
        if (dy > 2 && !fixY && g_link.cy >= 0)
            fixY = z.y1 == g_link.cy ? dy : z.y0 == g_link.cy ? -dy : 0;
    }
    if (fixX || fixY) {
        if (fixX)
            g_link.px[g_link.cx] += fixX;
        if (fixY)
            g_link.py[g_link.cy] += fixY;
        for (int m = 0; m < g_link.n; m++)
            SetRectEmpty(&g_link.last[m]);
        MoveOthers(false);
    }
    // The resized window gives way where the line couldn't follow it.
    RECT r = f;
    if (sz.x0 > 0)
        r.left = g_link.px[sz.x0];
    if (sz.x1 < GRID)
        r.right = g_link.px[sz.x1];
    if (sz.y0 > 0)
        r.top = g_link.py[sz.y0];
    if (sz.y1 < GRID)
        r.bottom = g_link.py[sz.y1];
    if (!EqualRect(&r, &f) && !IsZoomed(self) && !IsIconic(self))
        MoveMember(g_link.self, r, false);
}

bool StartLink(HWND hwnd) {
    Group g;
    if (FindGroupOf(hwnd, g) < 2)
        return false;
    g_link = {};
    g_link.n = g.n;
    g_link.layout = g.s.layout;
    g_link.self = g.self;
    g_link.cx = g_link.cy = -1;
    memcpy(g_link.px0, g.s.px, sizeof(g_link.px0));
    memcpy(g_link.py0, g.s.py, sizeof(g_link.py0));
    memcpy(g_link.px, g.s.px, sizeof(g_link.px));
    memcpy(g_link.py, g.s.py, sizeof(g_link.py));
    for (int m = 0; m < g.n; m++) {
        g_link.w[m] = g.w[m];
        g_link.zone[m] = g.zone[m];
        g_link.last[m] = g.r[m];
        g_link.sent[m] = GetTickCount() - 1000;
        RECT wr, fr;
        if (!GetWindowRect(g.w[m], &wr))
            return false;
        if (FAILED(DwmGetWindowAttribute(g.w[m], DWMWA_EXTENDED_FRAME_BOUNDS, &fr, sizeof(fr))))
            fr = wr;
        g_link.inset[m] = {fr.left - wr.left, fr.top - wr.top, wr.right - fr.right,
                           wr.bottom - fr.bottom};
        if (m == g.self)
            g_link.start = fr;
    }
    g_link.active = true;
    g_frames.Start(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST));
    return true;
}

// Gluing: the window that is moved or resized touches a border of a window
// that is in a zone, and the zone on this side of that border is empty and as
// long as the border. Gives that zone. Only a window that can be seen at the
// border counts, not one that is behind other windows there.
bool FindGlue(RECT* out) {
    Win self = MakeWin(g_hwnd);
    if (!self.ok || EqualRect(&self.f, &g_startFrame))
        return false;
    const RECT f = self.f;
    int reach = Sc(12), in = reach + Sc(16);
    for (int i = 0; i < g_others.n; i++) {
        const Win& o = g_others.w[i];
        const RECT& b = o.f;
        if (o.mon != self.mon || o.floating)
            continue;
        int top = f.top > b.top ? f.top : b.top, left = f.left > b.left ? f.left : b.left;
        int oy = (f.bottom < b.bottom ? f.bottom : b.bottom) - top;
        int ox = (f.right < b.right ? f.right : b.right) - left;
        int fh = f.bottom - f.top, bh = b.bottom - b.top, fw = f.right - f.left,
            bw = b.right - b.left;
        bool alongY = oy > 0 && oy * 4 >= (fh < bh ? fh : bh);
        bool alongX = ox > 0 && ox * 4 >= (fw < bw ? fw : bw);
        // side: the border of the other window that is touched.
        int side = -1;
        POINT probe{};
        if (alongY && abs(f.right - b.left) <= reach) {
            side = 0;
            probe = {b.left + in, top + oy / 2};
        } else if (alongY && abs(f.left - b.right) <= reach) {
            side = 2;
            probe = {b.right - in, top + oy / 2};
        } else if (alongX && abs(f.bottom - b.top) <= reach) {
            side = 1;
            probe = {left + ox / 2, b.top + in};
        } else if (alongX && abs(f.top - b.bottom) <= reach) {
            side = 3;
            probe = {left + ox / 2, b.bottom - in};
        }
        if (side < 0 || RootAt(probe) != o.w)
            continue;
        int target = -1;
        Split s;
        auto accept = [&](const Split& c) {
            const Layout& L = g_layouts[c.layout];
            const Zone a = L.z[c.seedZone];
            for (int z = 0; z < L.n; z++) {
                const Zone t = L.z[z];
                bool sameY = t.y0 == a.y0 && t.y1 == a.y1, sameX = t.x0 == a.x0 && t.x1 == a.x1;
                bool next = side == 0   ? sameY && t.x1 == a.x0
                            : side == 2 ? sameY && t.x0 == a.x1
                            : side == 1 ? sameX && t.y1 == a.y0
                                        : sameX && t.y0 == a.y1;
                if (c.idx[z] < 0 && next) {
                    target = z;
                    return true;
                }
            }
            return false;
        };
        if (!FindSplit(g_others.w, g_others.n, nullptr, i, s, accept))
            continue;
        *out = s.zones[target];
        return !Fits(self, *out);
    }
    return false;
}

void TrackFrame() {
    if (g_link.active) {
        LinkFrame(false);
        return;
    }
    // A window closed while it is dragged never reports the end of the drag.
    if (!g_tracking || !IsWindow(g_hwnd)) {
        StopTracking();
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfo(mon, &mi))
        return;
    g_dpi = MonitorDpi(mon);
    g_work = mi.rcWork;

    int dx = pt.x - g_start.x, dy = pt.y - g_start.y, d = GetSystemMetrics(SM_CXDRAG);
    // The edges are for windows that are moved; gluing also for resizing.
    bool dragged = !g_sizing && dx * dx + dy * dy >= d * d;
    bool moved = settings.enabled && dragged;
    DragIconFrame(pt, dragged);
    RECT m = mi.rcMonitor;
    int e = Sc(6), corner = Sc(40);
    auto outer = [&](int ox, int oy) {
        return moved && !MonitorFromPoint({pt.x + ox, pt.y + oy}, MONITOR_DEFAULTTONULL);
    };
    bool L = pt.x <= m.left + e && outer(-2 * e, 0);
    bool R = pt.x >= m.right - 1 - e && outer(2 * e, 0);
    bool T = pt.y <= m.top + e && outer(0, -2 * e);
    bool B = pt.y >= m.bottom - 1 - e && outer(0, 2 * e);
    int h = L ? 0 : R ? 1 : -1, v = T ? 0 : B ? 1 : -1;
    if (h < 0 && v >= 0)
        h = pt.x <= m.left + corner ? 0 : pt.x >= m.right - corner ? 1 : -1;
    if (v < 0 && h >= 0 && (L || R))
        v = pt.y <= m.top + corner ? 0 : pt.y >= m.bottom - corner ? 1 : -1;

    int hl = -1, hz = -1;
    if (h >= 0 && v >= 0) {
        hl = QUARTERS;
        hz = v * 2 + h;
    } else if (h >= 0) {
        hl = 1;
        hz = h;
    } else if (v >= 0) {
        hl = 0;
        hz = v;
    }
    g_hl = hl;
    g_hz = hz;

    g_glueOk = hl < 0 && settings.glue && FindGlue(&g_glueRect);
    if (hl >= 0)
        ShowAt(g_preview, g_hwnd, ZoneIn(g_work, g_layouts[hl].z[hz]), g_previewRect,
               g_previewShown);
    else if (g_glueOk)
        ShowAt(g_preview, g_hwnd, g_glueRect, g_previewRect, g_previewShown);
    else
        HideAt(g_preview, g_previewShown);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                           LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || !hwnd)
        return;

    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (hwnd != g_chooser && GetTickCount() - g_shownAt > 400)
            HideChooser();
        return;
    }

    POINT pt;
    GetCursorPos(&pt);

    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        DWORD_PTR hit = HTCAPTION;
        SendMessageTimeout(hwnd, WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y),
                           SMTO_ABORTIFHUNG, 50, &hit);
        StopLink();
        if (hwnd == g_fixWnd)
            StopFix();
        bool sizing = hit >= HTLEFT && hit <= HTBOTTOMRIGHT;
        if (sizing && settings.link) {
            StopTracking();
            if (StartLink(hwnd))
                return;
        }
        // A drag left over, whose end was never told.
        ShowDragged();
        HideDragIcon();
        if (!settings.glue && (sizing || (!settings.enabled && !settings.dragIcon)))
            return;
        HideChooser();
        if (g_timer) {
            KillTimer(nullptr, g_timer);
            g_timer = 0;
        }
        g_hwnd = hwnd;
        g_start = pt;
        g_sizing = sizing;
        g_glueOk = false;
        g_others.n = 0;
        SetRectEmpty(&g_startFrame);
        DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &g_startFrame,
                              sizeof(g_startFrame));
        if (settings.glue) {
            EnumWindows(CollectProc, (LPARAM)&g_others);
            int n = 0;
            for (int i = 0; i < g_others.n; i++)
                if (g_others.w[i].w != hwnd)
                    g_others.w[n++] = g_others.w[i];
            g_others.n = n;
        }
        g_hl = g_hz = -1;
        g_iconDrag = settings.dragIcon && !sizing && ButtonDown();
        g_hideTried = false;
        g_buttonUpAt = 0;
        g_startMon = IsRectEmpty(&g_startFrame)
                         ? MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST)
                         : MonitorFromRect(&g_startFrame, MONITOR_DEFAULTTONEAREST);
        g_tracking = true;
        g_frames.Start(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST));
        return;
    }

    if (g_link.active) {
        if (hwnd == g_link.w[g_link.self]) {
            LinkFrame(true);
            StopLink();
        }
        return;
    }
    if (!g_tracking || hwnd != g_hwnd)
        return;

    MONITORINFO mi{sizeof(mi)};
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfo(mon, &mi)) {
        StopTracking();
        return;
    }
    int dx = pt.x - g_start.x, dy = pt.y - g_start.y, d = GetSystemMetrics(SM_CXDRAG);
    bool dragged = !g_sizing && dx * dx + dy * dy >= d * d;
    bool moved = settings.enabled && dragged;
    bool edge = moved && pt.y <= mi.rcMonitor.top + 1;
    g_force = moved && g_hl >= 0;
    g_glued = !g_force && g_glueOk;
    bool placed = g_force || edge || g_glued;
    // Let go on another screen: maximized there, before it is seen again.
    if (!placed && g_iconDrag && dragged && mon != g_startMon)
        MaximizeDropped(hwnd, mi);
    StopTracking();
    if (!placed)
        return;

    g_work = mi.rcWork;
    g_layout = g_force ? g_hl : 0;
    g_zone = g_force ? g_hz : 0;
    g_ticks = 0;
    g_timer = SetTimer(nullptr, 0, 25, ApplyProc);
}

DWORD WINAPI ThreadProc(LPVOID) {
    InitThread();
    HINSTANCE inst;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)ThreadProc, &inst);
    HBRUSH brush = CreateSolidBrush(RGB(0, 120, 215));
    WNDCLASS ic{0, DefWindowProc, 0, 0, inst,
                nullptr, nullptr, nullptr, nullptr, L"SplitLayoutsDragIcon"};
    RegisterClass(&ic);
    g_icon = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        ic.lpszClassName, nullptr, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    WNDCLASS pc{0, DefWindowProc, 0, 0, inst,
                nullptr, nullptr, brush, nullptr, L"SplitLayoutsPreview"};
    WNDCLASS uc{0, WndProc, 0, 0, inst,
                nullptr, LoadCursor(nullptr, IDC_ARROW), nullptr, nullptr, L"SplitLayoutsUi"};
    RegisterClass(&pc);
    RegisterClass(&uc);

    g_preview = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        pc.lpszClassName, nullptr, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    SetLayeredWindowAttributes(g_preview, 0, 80, LWA_ALPHA);

    g_chooser = CreateWindowEx(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, uc.lpszClassName, nullptr,
                               WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    int round = CORNER_ROUND;
    DwmSetWindowAttribute(g_preview, WINDOW_CORNER_PREFERENCE, &round, sizeof(round));
    BOOL noAnim = TRUE;
    HWND windows[] = {g_preview, g_chooser};
    for (HWND w : windows)
        DwmSetWindowAttribute(w, DWMWA_TRANSITIONS_FORCEDISABLED, &noAnim, sizeof(noAnim));

    HWINEVENTHOOK moveHook =
        SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK fgHook =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_frames.Create();
    RunMessageLoop(g_frames, TrackFrame);

    g_link.active = false;
    StopFix();
    g_frames.Destroy();
    if (g_timer)
        KillTimer(nullptr, g_timer);
    g_timer = 0;
    g_tracking = false;
    g_iconDrag = false;
    ShowDragged();
    g_previewShown = g_iconShown = false;
    g_iconOf = nullptr;
    UnhookWinEvent(moveHook);
    UnhookWinEvent(fgHook);
    HideChooser();
    DestroyWindow(g_preview);
    DestroyWindow(g_chooser);
    if (g_icon)
        DestroyWindow(g_icon);
    g_icon = nullptr;
    UnregisterClass(ic.lpszClassName, inst);
    UnregisterClass(pc.lpszClassName, inst);
    UnregisterClass(uc.lpszClassName, inst);
    DeleteObject(brush);
    if (g_font)
        DeleteObject(g_font);
    if (g_badgeFont)
        DeleteObject(g_badgeFont);
    g_font = g_badgeFont = nullptr;
    return 0;
}

void UserValueName(PCWSTR name, WCHAR* out, int len) {
    static WCHAR sid[100];
    if (!sid[0]) {
        HANDLE token;
        BYTE buf[256];
        DWORD size;
        LPWSTR str = nullptr;
        lstrcpynW(sid, L"default", 100);
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &size) &&
                ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &str)) {
                lstrcpynW(sid, str, 100);
                LocalFree(str);
            }
            CloseHandle(token);
        }
    }
    _snwprintf_s(out, len, _TRUNCATE, L"%s_%s", name, sid);
}

int GetUserInt(PCWSTR name, int def) {
    WCHAR full[160];
    UserValueName(name, full, 160);
    return Wh_GetIntValue(full, def);
}

void SetUserInt(PCWSTR name, int value) {
    WCHAR full[160];
    UserValueName(name, full, 160);
    Wh_SetIntValue(full, value);
}

void RestoreDocking(BOOL value) {
    BOOL current = TRUE;
    SystemParametersInfo(SPI_GETDOCKMOVING, 0, &current, 0);
    if (!current)
        SystemParametersInfo(SPI_SETDOCKMOVING, 0, (PVOID)(INT_PTR)value, 0);
    SetUserInt(L"dockingOff", 0);
}

void RecoverDocking() {
    if (GetUserInt(L"dockingOff", 0))
        RestoreDocking(GetUserInt(L"savedDocking", TRUE));
}

void SetDocking(bool off) {
    if (off && !g_dockChanged) {
        SystemParametersInfo(SPI_GETDOCKMOVING, 0, &g_oldDock, 0);
        SetUserInt(L"savedDocking", g_oldDock ? 1 : 0);
        SetUserInt(L"dockingOff", 1);
        SystemParametersInfo(SPI_SETDOCKMOVING, 0, (PVOID)FALSE, 0);
        g_dockChanged = true;
    } else if (!off && g_dockChanged) {
        RestoreDocking(g_oldDock);
        g_dockChanged = false;
    }
}

void LoadSettings() {
    // The switch of this part: without it, none of its options applies.
    bool on = Wh_GetIntSetting(L"splitLayouts");
    settings.enabled = on;
    settings.dragIcon = Wh_GetIntSetting(L"dragAsIcon");
    settings.screenBadges = Wh_GetIntSetting(L"screens.taskScreen");
    settings.assist = Wh_GetIntSetting(L"split.snapAssist");
    settings.assistLocal = Wh_GetIntSetting(L"screens.snapAssistSameMonitor");
    settings.assistSkipTaken = Wh_GetIntSetting(L"split.snapAssistSkipTaken");
    settings.link = on && Wh_GetIntSetting(L"split.linkedResize");
    settings.glue = on && Wh_GetIntSetting(L"split.glueWindows");
    // Windows' own snapping at the edges is off while this part places the
    // windows there.
    SetDocking(on);
}

// The thread serves the placing at the edges, the resizing of split windows,
// gluing and the dragging of a window as its icon.
bool Wanted() {
    return settings.enabled || settings.dragIcon;
}

bool Start() {
    return StartThread(ThreadProc, g_thread, g_threadId);
}

void Stop() {
    StopThread(g_thread, g_threadId);
    SetDocking(false);
}

}  // namespace split

namespace radial {

using namespace common;

constexpr int MAXWIN = 16;
constexpr float PI = 3.14159265f;
constexpr UINT WM_APP_START = WM_APP + 1;
constexpr UINT WM_APP_STEP = WM_APP + 2;
constexpr UINT WM_APP_END = WM_APP + 3;
constexpr UINT WM_APP_JOY = WM_APP + 4;
constexpr UINT WM_APP_MOUSEHOOK = WM_APP + 5;
constexpr UINT WM_APP_CLOSEITEM = WM_APP + 6;

struct {
    std::atomic<bool> enabled;
    std::atomic<bool> group;
    std::atomic<bool> force;
    std::atomic<bool> perMonitor;
    // The view of all screens' windows opens on the main screen.
    std::atomic<bool> onMainScreen;
    std::atomic<bool> screenBadges;
    std::atomic<bool> pointerFollows;
    std::atomic<int> delay;
    std::atomic<int> maxWindows;
} settings;

struct Item {
    int n, primary;
    HWND w[MAXMEMBERS];
    HICON icon[MAXMEMBERS];
    RECT r[MAXMEMBERS];
    // The number of the window's screen for its badge; 0: no badge.
    int screen[MAXMEMBERS];
};

HANDLE g_thread, g_hookThread;
DWORD g_threadId, g_hookThreadId;
HINSTANCE g_inst;
HWND g_wnd;
std::atomic<bool> g_session, g_open;
int g_count, g_sel, g_dpi = 96;
constexpr int MAXRAW = 48;
constexpr int TITLE_LEN = MAXMEMBERS * 205;
HWND g_raw[MAXRAW];
HICON g_rawIcons[MAXRAW];
bool g_rawFloating[MAXRAW];
int g_rawCount;
Item g_items[MAXWIN];
HTHUMBNAIL g_thumbs[MAXMEMBERS];
HWND g_order[MAXWIN];
int g_orderCount, g_slot[MAXWIN], g_slotOf[MAXWIN];
DWORD g_lastJoy;
FrameClock g_frames;
LARGE_INTEGER g_lastFrame;
bool g_dirty;
RECT g_mon, g_preview;
POINT g_center, g_savedPos;
float g_ro, g_ri, g_wx, g_wy, g_jx, g_jy;
// g_frame holds the scene without the thumbstick. It is drawn in full only
// when the items change. When the selection moves, only the parts that differ
// are drawn again (the two slices and their labels, the title, the pointer
// and the edges of the preview's card), and only those are copied to the
// screen: drawing and copying a whole screen takes several frames' time. Each
// frame copies the thumbstick's area from it to g_stick, draws the stick
// there and copies that area to the screen.
HDC g_frame, g_stick;
HBITMAP g_frameBmp, g_stickBmp;
SIZE g_bmpSize, g_stickSize;
bool g_sceneDirty;
// What the scene in g_frame was drawn with: the selection, and the place of
// the preview.
int g_shown = -1;
RECT g_shownPreview;
// The items' titles, read when the scene is drawn in full, and the area the
// label of each takes in either weight, measured when it is first needed.
WCHAR g_titles[MAXWIN][TITLE_LEN];
RECT g_labelBox[MAXWIN];
bool g_labelBoxKnown[MAXWIN];
// The parts of the scene that changed and aren't on the screen yet.
constexpr int MAXDAMAGE = 16;
RECT g_damage[MAXDAMAGE];
int g_damageCount;
bool g_swallowed[256], g_unhookPending;
WPARAM g_upToSwallow;
// For a moment after the view closed, a move of the mouse that starts from
// the middle of the view, where the pointer was kept, is dropped. Windows
// carries out a move it was already working on after the pointer was put
// somewhere, from where the pointer was before: without this, such a move
// takes the pointer back to the middle of the view, away from its old place
// or from the screen of the chosen window. Other moves go on as they are.
std::atomic<bool> g_holdMoves;
// Where the pointer was kept while the view was open, and where it was put
// when the view closed.
std::atomic<LONG> g_keptX, g_keptY, g_putX, g_putY;

void PutPointer(POINT to) {
    SetCursorPos(to.x, to.y);
    g_putX = to.x;
    g_putY = to.y;
}

// Whether a place is much nearer to where the pointer was kept than to
// where it was put.
bool NearKeptPlace(POINT at) {
    LONG fromKept = std::max(abs(at.x - g_keptX), abs(at.y - g_keptY));
    LONG fromPut = std::max(abs(at.x - g_putX), abs(at.y - g_putY));
    return fromPut > 2 * fromKept + 64;
}

float Sc(float v) {
    return v * g_dpi / 96.f;
}

void SendKey(WORD vk, bool up) {
    INPUT in{};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    in.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    in.ki.dwExtraInfo = INPUT_TAG;
    SendInput(1, &in, sizeof(INPUT));
}

// With "only the windows of the current monitor": the monitor whose windows
// are listed.
HMONITOR g_listMon;

// Icons the mod makes itself, for windows that give none: an app from the
// Store (such as Settings, whose window is a frame of another process) by its
// app ID, any other by its program's icon. Kept for each window while it is
// there.
struct OwnIcon {
    HWND hwnd;
    HICON icon;
};
OwnIcon g_ownIcons[64];
// The property with a window's app ID (given here: it isn't in the libraries
// the mod links).
const PROPERTYKEY AppIdKey = {
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};

// A picture with transparency made into an icon, which DrawIconEx draws. An
// app's picture has an empty border around the logo: it is cut off, so that
// the logo is as large as the icons of other windows.
HICON IconFromBitmap(HBITMAP bitmap, int size) {
    BITMAP info{};
    if (!GetObject(bitmap, sizeof(info), &info) || info.bmWidth <= 0 || info.bmHeight <= 0)
        return nullptr;
    int w = info.bmWidth, h = info.bmHeight;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    DWORD* pixels = (DWORD*)malloc((size_t)w * h * 4);
    HICON icon = nullptr;
    HDC dc = GetDC(nullptr);
    bool read = pixels && GetDIBits(dc, bitmap, 0, h, pixels, &bi, DIB_RGB_COLORS) == h;
    ReleaseDC(nullptr, dc);
    // The part that isn't transparent.
    int left = w, top = h, right = -1, bottom = -1;
    for (int y = 0; read && y < h; y++)
        for (int x = 0; x < w; x++)
            if ((pixels[y * w + x] >> 24) > 16) {
                left = x < left ? x : left;
                right = x > right ? x : right;
                top = y < top ? y : top;
                bottom = y > bottom ? y : bottom;
            }
    if (right >= left && bottom >= top) {
        using namespace Gdiplus;
        int bw = right - left + 1, bh = bottom - top + 1, side = bw > bh ? bw : bh;
        float k = (float)size / side;
        Bitmap source(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)pixels);
        Bitmap target(size, size, PixelFormat32bppARGB);
        {
            Graphics g(&target);
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            g.DrawImage(&source, RectF((side - bw) / 2.f * k, (side - bh) / 2.f * k, bw * k, bh * k),
                        (REAL)left, (REAL)top, (REAL)bw, (REAL)bh, UnitPixel);
        }
        target.GetHICON(&icon);
    }
    free(pixels);
    if (icon)
        return icon;
    // Without transparency to go by: the picture as it is.
    HBITMAP mask = CreateBitmap(w, h, 1, 1, nullptr);
    ICONINFO ii{};
    ii.fIcon = TRUE;
    ii.hbmColor = bitmap;
    ii.hbmMask = mask;
    icon = CreateIconIndirect(&ii);
    DeleteObject(mask);
    return icon;
}

// The app ID a window belongs to: set on the window, as Store apps' frames
// have it, or that of the process of the app's own window inside the frame.
bool WindowAppId(HWND hwnd, WCHAR* id, UINT32 len) {
    id[0] = 0;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store))) && store) {
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(store->GetValue(AppIdKey, &value)) && value.vt == VT_LPWSTR &&
            value.pwszVal)
            lstrcpynW(id, value.pwszVal, (int)len);
        PropVariantClear(&value);
        store->Release();
    }
    if (id[0])
        return true;
    HWND core = FindWindowEx(hwnd, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
    DWORD pid = 0;
    GetWindowThreadProcessId(core ? core : hwnd, &pid);
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        UINT32 size = len;
        if (GetApplicationUserModelId(process, &size, id) != ERROR_SUCCESS)
            id[0] = 0;
        CloseHandle(process);
    }
    return id[0] != 0;
}

// A program's own icon, by the process that runs it.
HICON ProgramIcon(DWORD pid, int size) {
    WCHAR path[MAX_PATH] = L"";
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        DWORD size = MAX_PATH;
        if (!QueryFullProcessImageName(process, 0, path, &size))
            path[0] = 0;
        CloseHandle(process);
    }
    if (!path[0])
        return nullptr;
    // A 32-bit program (as this one may be) is shown its own system folder
    // in place of the real one, where a 64-bit program isn't found: the real
    // one is asked for by its other name.
    BOOL emulated = FALSE;
    WCHAR system[MAX_PATH] = L"", windows[MAX_PATH] = L"";
    if (IsWow64Process(GetCurrentProcess(), &emulated) && emulated &&
        GetSystemDirectory(system, MAX_PATH) && GetSystemWindowsDirectory(windows, MAX_PATH)) {
        size_t len = wcslen(system);
        if (!_wcsnicmp(path, system, len) && path[len] == L'\\') {
            WCHAR real[MAX_PATH];
            if (swprintf_s(real, L"%s\\Sysnative%s", windows, path + len) > 0)
                wcscpy_s(path, real);
        }
    }
    // Large enough to stay sharp on the wheel.
    HICON large = nullptr;
    if (SUCCEEDED(SHDefExtractIcon(path, 0, 0, &large, nullptr, size)) && large)
        return large;
    SHFILEINFO info{};
    if (SHGetFileInfo(path, 0, &info, sizeof(info), SHGFI_ICON | SHGFI_LARGEICON))
        return info.hIcon;
    return nullptr;
}

// The process that runs an app, by its app ID: for the frame of an app from
// the Store whose own window isn't in it (the app is minimized).
DWORD AppProcess(const WCHAR* id) {
    DWORD pids[2048], bytes = 0;
    if (!K32EnumProcesses(pids, sizeof(pids), &bytes))
        return 0;
    for (DWORD i = 0; i < bytes / sizeof(DWORD); i++) {
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pids[i]);
        if (!process)
            continue;
        WCHAR other[256];
        UINT32 len = 256;
        bool same = GetApplicationUserModelId(process, &len, other) == ERROR_SUCCESS &&
                    !lstrcmpiW(other, id);
        CloseHandle(process);
        if (same)
            return pids[i];
    }
    return 0;
}

HICON MakeAppIcon(HWND hwnd, int size) {
    // COM, once for this thread.
    static thread_local bool com = (CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED), true);
    (void)com;
    WCHAR cls[32] = L"";
    GetClassName(hwnd, cls, 32);
    bool frame = !lstrcmpW(cls, L"ApplicationFrameWindow");
    WCHAR id[256];
    if (WindowAppId(hwnd, id, 256)) {
        // The app among the installed ones, looked up for real: an app that
        // isn't found there gives nothing, not the picture of a plain file.
        WCHAR name[300];
        swprintf_s(name, L"shell:AppsFolder\\%s", id);
        IShellItemImageFactory* factory = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(name, nullptr, IID_PPV_ARGS(&factory))) &&
            factory) {
            HBITMAP bitmap = nullptr;
            HICON icon = nullptr;
            // The app's picture, not its "icon": asked for the icon, Windows
            // gives a 32-bit program (as this one is) the picture of a plain
            // file for every app from the Store.
            int asked = size > 64 ? 256 : 128;
            if (SUCCEEDED(factory->GetImage({asked, asked}, SIIGBF_RESIZETOFIT, &bitmap)) &&
                bitmap) {
                icon = IconFromBitmap(bitmap, size);
                DeleteObject(bitmap);
            }
            factory->Release();
            if (icon)
                return icon;
        }
    }
    // Otherwise the icon of the app's own program. For an app from the Store
    // that is the program of its window inside the frame, or of the process
    // with its app ID; never the frame's, whose program has no icon of the
    // app.
    DWORD pid = 0;
    if (frame) {
        if (HWND core = FindWindowEx(hwnd, nullptr, L"Windows.UI.Core.CoreWindow", nullptr))
            GetWindowThreadProcessId(core, &pid);
        else if (id[0])
            pid = AppProcess(id);
    } else {
        GetWindowThreadProcessId(hwnd, &pid);
    }
    return pid ? ProgramIcon(pid, size) : nullptr;
}

HICON AppIcon(HWND hwnd) {
    for (OwnIcon& own : g_ownIcons) {
        if (own.hwnd && !IsWindow(own.hwnd)) {
            if (own.icon)
                DestroyIcon(own.icon);
            own = {};
        }
    }
    for (OwnIcon& own : g_ownIcons)
        if (own.hwnd == hwnd)
            return own.icon;
    HICON icon = MakeAppIcon(hwnd);
    for (OwnIcon& own : g_ownIcons)
        if (!own.hwnd) {
            own = {hwnd, icon};
            return icon;
        }
    // Full: room is made by one that isn't in the list being put together
    // (there are more places than the list is long), whose icon may be in
    // use.
    for (OwnIcon& own : g_ownIcons) {
        bool listed = false;
        for (int i = 0; i < g_rawCount && !listed; i++)
            listed = g_raw[i] == own.hwnd;
        if (listed)
            continue;
        if (own.icon)
            DestroyIcon(own.icon);
        own = {hwnd, icon};
        return icon;
    }
    // Not kept: made again the next time.
    return icon;
}

void FreeOwnIcons() {
    for (OwnIcon& own : g_ownIcons) {
        if (own.icon)
            DestroyIcon(own.icon);
        own = {};
    }
}

BOOL CALLBACK EnumProc(HWND hwnd, LPARAM) {
    bool floating = false;
    if (hwnd == g_wnd || !IsCandidate(hwnd, &floating))
        return TRUE;
    if (g_listMon && WindowMonitor(hwnd) != g_listMon)
        return TRUE;
    g_rawFloating[g_rawCount] = floating;
    DWORD_PTR icon = 0;
    // An app from the Store is in a frame that has no icon of the app: its
    // own picture, by its app ID.
    WCHAR cls[32] = L"";
    GetClassName(hwnd, cls, 32);
    if (!lstrcmpW(cls, L"ApplicationFrameWindow"))
        icon = (DWORD_PTR)AppIcon(hwnd);
    if (!icon)
        SendMessageTimeout(hwnd, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 20, &icon);
    if (!icon)
        SendMessageTimeout(hwnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG, 20, &icon);
    if (!icon)
        icon = GetClassLongPtr(hwnd, GCLP_HICON);
    if (!icon)
        icon = GetClassLongPtr(hwnd, GCLP_HICONSM);
    if (!icon)
        icon = (DWORD_PTR)AppIcon(hwnd);
    g_rawIcons[g_rawCount] = (HICON)icon;
    g_raw[g_rawCount++] = hwnd;
    return g_rawCount < MAXRAW;
}

// While the view is open the pointer is kept on its monitor, so the list stays
// that of the monitor the view was opened for.
void ListWindows() {
    g_listMon = nullptr;
    if (settings.perMonitor) {
        POINT pt = g_center;
        if (!g_open)
            GetCursorPos(&pt);
        g_listMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    }
    g_rawCount = 0;
    EnumWindows(EnumProc, 0);
}

void Activate(HWND hwnd) {
    if (IsIconic(hwnd))
        ShowWindowAsync(hwnd, SW_RESTORE);
    INPUT in{};
    in.mi.dwExtraInfo = INPUT_TAG;
    SendInput(1, &in, sizeof(INPUT));
    SetForegroundWindow(hwnd);
}

bool AltReleased() {
    return GetAsyncKeyState(VK_MENU) >= 0;
}

HWND g_pendingPrimary, g_pendingOthers[MAXMEMBERS];
int g_pendingCount, g_pendingTicks;

// Brings a window to the top without activating it. A plain z-order change is
// ignored when it comes from a process that isn't in the foreground; switching
// "always on top" on and off is not.
void Raise(HWND hwnd) {
    if (GetWindowLongPtr(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST)
        return;
    UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, flags);
    SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, flags);
}

bool IsOnTop(HWND hwnd) {
    RECT f;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &f, sizeof(f))))
        return true;
    return RootAt({(f.left + f.right) / 2, (f.top + f.bottom) / 2}) == hwnd;
}

// The pointer to the middle of the screen of a window, if it is on another
// screen.
void PointerFollows(HWND hwnd) {
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    // A minimized window: the screen it comes back to.
    if (IsIconic(hwnd) && GetWindowPlacement(hwnd, &placement))
        monitor = MonitorFromRect(&placement.rcNormalPosition, MONITOR_DEFAULTTONEAREST);
    POINT pt;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    // Not to a screen nobody can see: the pointer would be gone.
    if (!GetCursorPos(&pt) || monitor == MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST) ||
        !GetMonitorInfo(monitor, &mi) || unseen::Is(monitor))
        return;
    POINT middle{(mi.rcMonitor.left + mi.rcMonitor.right) / 2,
                 (mi.rcMonitor.top + mi.rcMonitor.bottom) / 2};
    PutPointer(middle);
}

// Shows all windows of the item: the others are raised first, then the primary
// one is activated. A timer checks afterwards that none of them stayed behind.
void ActivateItem(const Item& it) {
    SlowStep slow(L"showing the chosen window");
    if (settings.pointerFollows)
        PointerFollows(it.w[it.primary]);
    g_pendingCount = 0;
    for (int m = 0; m < it.n; m++)
        if (m != it.primary) {
            if (IsIconic(it.w[m]))
                ShowWindowAsync(it.w[m], SW_SHOWNOACTIVATE);
            Raise(it.w[m]);
            g_pendingOthers[g_pendingCount++] = it.w[m];
        }
    Activate(it.w[it.primary]);
    if (!g_pendingCount)
        return;
    g_pendingPrimary = it.w[it.primary];
    g_pendingTicks = 0;
    SetTimer(g_wnd, 3, 20, nullptr);
}

void ItemTitle(int i, WCHAR* buf, int len) {
    buf[0] = 0;
    for (int m = 0; m < g_items[i].n; m++) {
        WCHAR t[200] = L"";
        GetWindowText(g_items[i].w[m], t, 200);
        int used = (int)wcslen(buf);
        _snwprintf_s(buf + used, len - used, _TRUNCATE, m ? L"  |  %s" : L"%s", t);
    }
}

// The number of its screen for each window, as on the icons of the open
// windows in the Start menu: none while all windows are on one screen, or
// when the view lists the windows of one monitor only. A minimized window
// counts for the screen it comes back to.
void NoteScreens() {
    std::vector<std::pair<int, HMONITOR>> screens;
    if (settings.screenBadges && !settings.perMonitor && GetSystemMetrics(SM_CMONITORS) > 1)
        screens = displays::Screens();
    int first = 0;
    bool several = false;
    for (int i = 0; i < g_count; i++)
        for (int m = 0; m < g_items[i].n; m++) {
            int number = 0;
            if (screens.size() > 1)
                number = displays::NumberOfScreen(g_items[i].w[m], screens);
            g_items[i].screen[m] = number;
            several |= first && number && number != first;
            if (!first)
                first = number;
        }
    if (!several)
        for (int i = 0; i < g_count; i++)
            for (int m = 0; m < g_items[i].n; m++)
                g_items[i].screen[m] = 0;
}

void BuildItemsOnly();

void BuildItems() {
    BuildItemsOnly();
    NoteScreens();
}

void BuildItemsOnly() {
    HWND fg = GetAncestor(GetForegroundWindow(), GA_ROOTOWNER);
    for (int i = 1; i < g_rawCount; i++) {
        if (g_raw[i] != fg)
            continue;
        HWND w = g_raw[i];
        HICON icon = g_rawIcons[i];
        bool floating = g_rawFloating[i];
        for (; i > 0; i--) {
            g_raw[i] = g_raw[i - 1];
            g_rawIcons[i] = g_rawIcons[i - 1];
            g_rawFloating[i] = g_rawFloating[i - 1];
        }
        g_raw[0] = w;
        g_rawIcons[0] = icon;
        g_rawFloating[0] = floating;
        break;
    }

    struct Found {
        int n;
        int idx[MAXMEMBERS];
        RECT r[MAXMEMBERS];
    } groups[MAXRAW / 2];
    int ng = 0, groupOf[MAXRAW];
    Win wins[MAXRAW];
    bool taken[MAXRAW] = {};
    for (int i = 0; i < g_rawCount; i++) {
        groupOf[i] = -1;
        wins[i] = MakeWin(g_raw[i]);
    }
    for (int i = 0; settings.group && i < g_rawCount; i++) {
        Split s;
        if (taken[i] || !FindSplit(wins, g_rawCount, taken, i, s) || s.n < 2)
            continue;
        Found& gr = groups[ng];
        gr.n = 0;
        for (int z = 0; z < g_layouts[s.layout].n; z++) {
            if (s.idx[z] < 0)
                continue;
            gr.idx[gr.n] = s.idx[z];
            gr.r[gr.n++] = s.zones[z];
            groupOf[s.idx[z]] = ng;
            taken[s.idx[z]] = true;
        }
        ng++;
    }

    bool emitted[MAXRAW / 2] = {};
    g_count = 0;
    for (int i = 0; i < g_rawCount && g_count < settings.maxWindows; i++) {
        int gi = groupOf[i];
        if ((gi >= 0 && emitted[gi]) || (gi < 0 && g_rawFloating[i]))
            continue;
        Item& it = g_items[g_count++];
        if (gi < 0) {
            it.n = 1;
            it.primary = 0;
            it.w[0] = g_raw[i];
            it.icon[0] = g_rawIcons[i];
            continue;
        }
        emitted[gi] = true;
        it.n = groups[gi].n;
        it.primary = 0;
        for (int m = 0; m < it.n; m++) {
            it.w[m] = g_raw[groups[gi].idx[m]];
            it.r[m] = groups[gi].r[m];
            it.icon[m] = g_rawIcons[groups[gi].idx[m]];
            if (groups[gi].idx[m] == i)
                it.primary = m;
        }
    }
}

// Whether the first item is the window in use. When it isn't, for example with
// the desktop in the foreground, Alt+Tab starts at the first item, not the
// second one.
bool FirstItemIsForeground() {
    HWND fg = GetAncestor(GetForegroundWindow(), GA_ROOTOWNER);
    for (int m = 0; g_count && m < g_items[0].n; m++)
        if (g_items[0].w[m] == fg)
            return true;
    return false;
}

void UpdatePreview() {
    for (HTHUMBNAIL& t : g_thumbs) {
        if (t)
            DwmUnregisterThumbnail(t);
        t = nullptr;
    }
    if (g_sel < 0 || g_sel >= g_count)
        return;
    int w = g_mon.right - g_mon.left, h = g_mon.bottom - g_mon.top;
    float m = Sc(40), titleH = Sc(48);
    float bx = m, by = m + titleH, bw = w - 2 * m, bh = h / 2.f - by - Sc(24);
    const Item& it = g_items[g_sel];
    RECT dest[MAXMEMBERS];

    if (it.n == 1) {
        float tw = bw, th = bh;
        if (SUCCEEDED(DwmRegisterThumbnail(g_wnd, it.w[0], &g_thumbs[0]))) {
            SIZE s{};
            DwmQueryThumbnailSourceSize(g_thumbs[0], &s);
            if (s.cx > 0 && s.cy > 0) {
                if (tw * s.cy > th * s.cx)
                    tw = th * s.cx / s.cy;
                else
                    th = tw * s.cy / s.cx;
            }
        } else {
            g_thumbs[0] = nullptr;
        }
        g_preview = {(LONG)(bx + (bw - tw) / 2), (LONG)by, (LONG)(bx + (bw + tw) / 2),
                     (LONG)(by + th)};
        dest[0] = g_preview;
    } else {
        RECT u = it.r[0];
        for (int k = 1; k < it.n; k++)
            UnionRect(&u, &u, &it.r[k]);
        float uw = (float)(u.right - u.left), uh = (float)(u.bottom - u.top);
        float s = fminf(bw / uw, bh / uh), ox = bx + (bw - uw * s) / 2, gap = Sc(3);
        g_preview = {(LONG)ox, (LONG)by, (LONG)(ox + uw * s), (LONG)(by + uh * s)};
        for (int k = 0; k < it.n; k++) {
            const RECT& r = it.r[k];
            dest[k] = {(LONG)(ox + (r.left - u.left) * s + gap), (LONG)(by + (r.top - u.top) * s + gap),
                       (LONG)(ox + (r.right - u.left) * s - gap),
                       (LONG)(by + (r.bottom - u.top) * s - gap)};
            if (FAILED(DwmRegisterThumbnail(g_wnd, it.w[k], &g_thumbs[k])))
                g_thumbs[k] = nullptr;
        }
    }

    for (int k = 0; k < it.n; k++) {
        if (!g_thumbs[k])
            continue;
        DWM_THUMBNAIL_PROPERTIES tp{};
        tp.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE;
        tp.rcDestination = dest[k];
        tp.fVisible = TRUE;
        DwmUpdateThumbnailProperties(g_thumbs[k], &tp);
    }
}

// Gives every item its place on the wheel. A place is remembered by one window
// of its item, so a window keeps its place when other windows join it in a
// split, and the split keeps it as long as that window is part of it.
void BuildSlots() {
    HWND next[MAXWIN];
    int item[MAXWIN], n = 0;
    bool placed[MAXWIN] = {};
    auto has = [](int i, HWND w) {
        for (int m = 0; m < g_items[i].n; m++)
            if (g_items[i].w[m] == w)
                return true;
        return false;
    };
    for (int k = 0; k < g_orderCount; k++)
        for (int i = 0; i < g_count; i++)
            if (!placed[i] && has(i, g_order[k])) {
                placed[i] = true;
                item[n] = i;
                next[n++] = g_order[k];
                break;
            }
    for (int i = 0; i < g_count; i++)
        if (!placed[i]) {
            item[n] = i;
            next[n++] = g_items[i].w[g_items[i].primary];
        }
    for (int k = 0; k < n; k++) {
        g_order[k] = next[k];
        g_slot[k] = item[k];
        g_slotOf[item[k]] = k;
    }
    g_orderCount = n;
}

void Refresh() {
    HWND key = g_sel < g_count ? g_items[g_sel].w[0] : nullptr;
    int oldSel = g_sel;
    ListWindows();
    BuildItems();
    if (!g_count) {
        g_session = false;
        PostMessage(g_wnd, WM_APP_END, 0, 0);
        return;
    }
    BuildSlots();
    g_sel = oldSel < g_count ? oldSel : g_count - 1;
    for (int i = 0; i < g_count; i++)
        if (g_items[i].w[0] == key)
            g_sel = i;
    if (g_open)
        UpdatePreview();
    g_sceneDirty = true;
}

// The selection is shown with the next frame: however often it moves in
// between, the preview and the screen are updated once.
void Select(int sel) {
    g_sel = sel;
}

void Open() {
    SlowStep slow(L"opening the view of the windows");
    KillTimer(g_wnd, 5);
    g_holdMoves = false;
    GetCursorPos(&g_savedPos);
    // The monitor whose windows are listed; with those of all screens, the
    // main screen or the one with the pointer.
    HMONITOR mon = g_listMon               ? g_listMon
                   : settings.onMainScreen ? MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY)
                                           : MonitorFromPoint(g_savedPos, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfo(mon, &mi)) {
        mon = MonitorFromPoint(g_savedPos, MONITOR_DEFAULTTOPRIMARY);
        if (!GetMonitorInfo(mon, &mi)) {
            g_session = false;
            g_count = 0;
            return;
        }
    }
    g_dpi = MonitorDpi(mon);
    g_mon = mi.rcMonitor;
    int w = g_mon.right - g_mon.left, h = g_mon.bottom - g_mon.top;
    g_center = {g_mon.left + w / 2, g_mon.top + h / 2};
    g_ro = fminf(w, h / 2.f) * 0.34f;
    g_ri = g_ro * 0.42f;
    g_wx = w / 2.f;
    g_wy = h * 0.75f;
    g_jx = g_jy = 0;
    g_dirty = false;
    g_sceneDirty = true;
    g_damageCount = 0;

    SetWindowPos(g_wnd, HWND_TOPMOST, g_mon.left, g_mon.top, w, h, SWP_NOACTIVATE);
    g_open = true;
    UpdatePreview();
    ShowWindow(g_wnd, SW_SHOWNOACTIVATE);
    UpdateWindow(g_wnd);
    SetCursorPos(g_center.x, g_center.y);
    SetCursor(nullptr);
    g_lastFrame.QuadPart = 0;
    g_frames.Start(mon);
    PostThreadMessage(g_hookThreadId, WM_APP_MOUSEHOOK, 1, 0);
}

void Close() {
    if (!g_open)
        return;
    g_keptX = g_center.x;
    g_keptY = g_center.y;
    g_holdMoves = true;
    g_open = false;
    g_frames.Stop();
    PostThreadMessage(g_hookThreadId, WM_APP_MOUSEHOOK, 0, 0);
    for (HTHUMBNAIL& t : g_thumbs) {
        if (t)
            DwmUnregisterThumbnail(t);
        t = nullptr;
    }
    ShowWindow(g_wnd, SW_HIDE);
    PutPointer(g_savedPos);
    SetTimer(g_wnd, 5, 30, nullptr);
}

// The end of that moment. A move that got through all the same has put the
// pointer near the middle of the view: back to its place.
void EndPointerHold() {
    KillTimer(g_wnd, 5);
    if (g_open)
        return;
    POINT now;
    if (GetCursorPos(&now) && NearKeptPlace(now))
        SetCursorPos(g_putX, g_putY);
    g_holdMoves = false;
    PostThreadMessage(g_hookThreadId, WM_APP_MOUSEHOOK, 0, 0);
}

void AddRoundRect(Gdiplus::GraphicsPath& p, Gdiplus::RectF r, float rad) {
    float d = rad * 2;
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    p.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    p.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    p.CloseFigure();
}

float IconSize() {
    float rm = (g_ri + g_ro) / 2, band = g_ro - g_ri;
    float chord = g_count > 1 ? 2 * rm * sinf(PI / g_count) : 2 * rm;
    float s = fminf(chord * 0.38f, band * 0.4f);
    return fmaxf(Sc(20), fminf(s, Sc(40)));
}

// Windows 11 dark theme: neutral dark surfaces, soft white text and the light
// blue accent of dark mode. Nothing is pure black or saturated, so the view is
// easy on the eyes at night.
namespace theme {
using Gdiplus::Color;
const Color base(255, 32, 32, 32);          // #202020, window background
const Color baseLow(255, 28, 28, 28);       // #1C1C1C, lower band
const Color divider(255, 48, 48, 48);
const Color card(255, 44, 44, 44);          // #2C2C2C, cards and wheel slices
const Color cardStroke(255, 62, 62, 62);
const Color selected(255, 57, 84, 97);      // accent at 25% over a card
const Color text(255, 255, 255, 255);
const Color textSecondary(255, 204, 204, 204);
const Color textTertiary(255, 154, 154, 154);
const Color accent(255, 96, 205, 255);      // #60CDFF
const Color stickRim(255, 44, 44, 44);
const Color stickDisc(255, 52, 52, 52);
const Color stickWell(255, 38, 38, 38);
}  // namespace theme

// Segoe UI Variable is the Windows 11 font; Windows 10 doesn't have it.
const WCHAR* FontName(const WCHAR* preferred, const WCHAR* fallback) {
    Gdiplus::FontFamily family(preferred);
    return family.IsAvailable() ? preferred : fallback;
}

// For a window without any icon: the Windows logo, whole, in the light blue
// it has on a dark background. It is a little smaller than the room it is
// given, as the icons of apps leave some room around them, too.
// clip: the only area to draw in, if given.
// The number of a window's screen in the top right corner of its icon: a
// square with round corners in the color of the screen, and the number in a
// dark color of the same kind, its strokes in the middle of the square.
void DrawScreenBadge(HDC dc, float x, float y, float size, int screen,
                     const Gdiplus::Region* clip) {
    using namespace Gdiplus;
    Graphics g(dc);
    if (clip)
        g.SetClip(clip);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    displays::ScreenColor color = displays::ColorOfScreen(screen);
    float side = roundf(fmaxf(Sc(13), size * 0.44f));
    RectF box(roundf(x + size - side + Sc(3)), roundf(y - Sc(2)), side, side);
    GraphicsPath square;
    AddRoundRect(square, box, side / 4);
    SolidBrush back(Color(255, color.r, color.g, color.b));
    g.FillPath(&back, &square);
    WCHAR text[8];
    swprintf_s(text, L"%d", screen);
    FontFamily family(L"Segoe UI");
    GraphicsPath digits;
    digits.AddString(text, -1, &family, FontStyleBold, side * 0.72f, PointF(0, 0), nullptr);
    RectF ink;
    digits.GetBounds(&ink);
    Matrix move;
    move.Translate(box.X + (box.Width - ink.Width) / 2 - ink.X,
                   box.Y + (box.Height - ink.Height) / 2 - ink.Y);
    digits.Transform(&move);
    SolidBrush front(Color(255, color.inkR, color.inkG, color.inkB));
    g.FillPath(&front, &digits);
}

void DrawDefaultIcon(HDC dc, float x, float y, float size,
                     const Gdiplus::Region* clip = nullptr) {
    using namespace Gdiplus;
    Graphics g(dc);
    if (clip)
        g.SetClip(clip);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    // Four equal panes on whole pixels, so their edges are sharp at any size.
    float gap = fmaxf(1.f, roundf(size * 0.05f));
    float pane = floorf((size * 0.84f - gap) / 2), side = 2 * pane + gap;
    float left = roundf(x + (size - side) / 2), top = roundf(y + (size - side) / 2);
    LinearGradientBrush blue(PointF(left, top), PointF(left + side, top + side),
                             Color(255, 126, 221, 255), Color(255, 0, 126, 224));
    blue.SetWrapMode(WrapModeTileFlipXY);
    for (int i = 0; i < 4; i++) {
        GraphicsPath p;
        AddRoundRect(p, RectF(left + (i % 2) * (pane + gap), top + (i / 2) * (pane + gap), pane, pane),
                     fmaxf(1.f, pane * 0.1f));
        g.FillPath(&blue, &p);
    }
}

// The sizes, fonts and text formats of the scene, for the items there are, and
// the places of its parts. An item's place on the wheel is its slot.
struct Look {
    int n = g_count ? g_count : 1;
    float span = 360.f / n, rm = (g_ri + g_ro) / 2, rh = g_ri - Sc(16);
    float isz = IconSize(), hsz = Sc(28);
    int fs = g_count <= 6 ? 14 : g_count <= 10 ? 12 : 11;
    float lr = g_ro + Sc(10), lh = Sc(fs) * 2.7f;
    float lw = fmaxf(Sc(70), fminf(2 * PI * lr / n * 0.92f, Sc(200)));
    const WCHAR* regular = FontName(L"Segoe UI Variable Text", L"Segoe UI");
    const WCHAR* semibold = FontName(L"Segoe UI Variable Text Semibold", L"Segoe UI Semibold");
    Gdiplus::Font titleFont{FontName(L"Segoe UI Variable Display Semib", L"Segoe UI Semibold"),
                            Sc(20), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel};
    Gdiplus::Font labelFont{regular, Sc(fs), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel};
    Gdiplus::Font labelBold{semibold, Sc(fs), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel};
    Gdiplus::Font numFont{regular, Sc(11), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel};
    Gdiplus::StringFormat center, wrap;

    Look() {
        center.SetAlignment(Gdiplus::StringAlignmentCenter);
        center.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        center.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        center.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        wrap.SetAlignment(Gdiplus::StringAlignmentCenter);
        wrap.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        wrap.SetTrimming(Gdiplus::StringTrimmingEllipsisWord);
    }

    float Angle(int slot) const { return (-90 + slot * span) * PI / 180; }

    Gdiplus::RectF TitleRect(int w) const { return {Sc(80), Sc(40), w - Sc(160), Sc(40)}; }

    // An item's icons and its number are placed along the middle line of its
    // slice, the number nearer to the hub, so both stay inside the slice at
    // any angle, however narrow it is. size: of one icon; at: the top left
    // corner of the icons, which are side by side.
    void Place(int slot, int icons, float& size, Gdiplus::PointF& at,
               Gdiplus::RectF& number) const {
        float a = Angle(slot), c = cosf(a), sn = sinf(a), gap = Sc(4);
        size = icons > 1 ? isz * 0.7f : isz;
        float row = icons * size + (icons - 1) * gap;
        // How far the icons and the digits reach along that line, from their
        // middle.
        float iconsHalf = (row * fabsf(c) + size * fabsf(sn)) / 2;
        float digitsHalf = (Sc(14) * fabsf(c) + Sc(11) * fabsf(sn)) / 2;
        float apart = Sc(6);
        float from = fmaxf(rm - iconsHalf - digitsHalf - apart / 2, g_ri + gap);
        float rn = from + digitsHalf, ri = from + 2 * digitsHalf + apart + iconsHalf;
        number = {g_wx + rn * c - Sc(20), g_wy + rn * sn - Sc(8), Sc(40), Sc(16)};
        at = {g_wx + ri * c - row / 2, g_wy + ri * sn - size / 2};
    }

    Gdiplus::RectF LabelRect(int slot) const {
        float a = Angle(slot), c = cosf(a), sn = sinf(a);
        float lx = g_wx + lr * c + c * lw / 2, ly = g_wy + lr * sn + sn * lh / 2;
        return {lx - lw / 2, ly - lh / 2, lw, lh};
    }

    // The pointer in the middle of the wheel, towards a slot.
    void Pointer(int slot, Gdiplus::PointF tri[3]) const {
        float a = Angle(slot), c = cosf(a), sn = sinf(a);
        float tip = g_ri - Sc(3), base = rh + Sc(3), half = Sc(7);
        tri[0] = {g_wx + tip * c, g_wy + tip * sn};
        tri[1] = {g_wx + base * c - half * sn, g_wy + base * sn + half * c};
        tri[2] = {g_wx + base * c + half * sn, g_wy + base * sn - half * c};
    }
};

// The pixels a part of the scene can reach, with some room for smoothed edges.
RECT Around(const Gdiplus::RectF& r, float pad) {
    return {(LONG)floorf(r.X - pad), (LONG)floorf(r.Y - pad),
            (LONG)ceilf(r.X + r.Width + pad), (LONG)ceilf(r.Y + r.Height + pad)};
}

// The area of an item's slice, with the number in it.
RECT SliceBox(const Look& look, int item) {
    int slot = g_slotOf[item];
    Gdiplus::RectF box(g_wx - g_ro, g_wy - g_ro, 2 * g_ro, 2 * g_ro);
    if (g_count > 2) {
        float a0 = -90 + slot * look.span - look.span / 2, a1 = a0 + look.span;
        float l = g_wx + g_ro, t = g_wy + g_ro, r = g_wx - g_ro, b = g_wy - g_ro;
        auto add = [&](float deg, float radius) {
            float x = g_wx + radius * cosf(deg * PI / 180);
            float y = g_wy + radius * sinf(deg * PI / 180);
            l = fminf(l, x), t = fminf(t, y), r = fmaxf(r, x), b = fmaxf(b, y);
        };
        for (float radius : {g_ri, g_ro}) {
            add(a0, radius);
            add(a1, radius);
        }
        // Where the outer edge reaches furthest left, right, up or down.
        for (float q = ceilf(a0 / 90) * 90; q < a1; q += 90)
            add(q, g_ro);
        box = {l, t, r - l, b - t};
    }
    float size;
    Gdiplus::PointF at;
    Gdiplus::RectF number;
    look.Place(slot, g_items[item].n, size, at, number);
    Gdiplus::RectF::Union(box, box, number);
    return Around(box, Sc(2) + 2);
}

// Draws the scene: all of it, or only what is inside the n areas of clip.
// Either way each thing is drawn the same and in the same order, so a part
// that is drawn again comes out exactly as it would with the whole scene.
void Paint(HDC dc, int w, int h, const Look& look, const RECT* clip, int n) {
    using namespace Gdiplus;
    RECT all{0, 0, w, h};
    if (!clip) {
        clip = &all;
        n = 1;
    }
    // Whether something reaches into the areas. What doesn't is left out, so
    // drawing a few parts takes little time with any number of items.
    auto hits = [&](const RECT& r) {
        RECT common;
        for (int i = 0; i < n; i++)
            if (IntersectRect(&common, &r, &clip[i]))
                return true;
        return false;
    };
    Region region;
    region.MakeEmpty();
    HBRUSH brush = (HBRUSH)GetStockObject(DC_BRUSH);
    for (int i = 0; i < n; i++) {
        const RECT& c = clip[i];
        RECT top = c, bottom = c;
        top.bottom = top.bottom < h / 2 ? top.bottom : h / 2;
        bottom.top = bottom.top > h / 2 ? bottom.top : h / 2;
        if (top.top < top.bottom) {
            SetDCBrushColor(dc, theme::base.ToCOLORREF());
            FillRect(dc, &top, brush);
        }
        if (bottom.top < bottom.bottom) {
            SetDCBrushColor(dc, theme::baseLow.ToCOLORREF());
            FillRect(dc, &bottom, brush);
        }
        region.Union(Rect(c.left, c.top, c.right - c.left, c.bottom - c.top));
    }
    float span = look.span, rh = look.rh, hsz = look.hsz;
    float headerIconX = 0, headerIconY = 0;
    {
        Graphics g(dc);
        g.SetClip(&region);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
        Pen divider(theme::divider, Sc(1));
        g.DrawLine(&divider, 0.f, h / 2.f, (float)w, h / 2.f);
        if (!g_count || g_sel < 0 || g_sel >= g_count)
            return;

        SolidBrush white(theme::text), dim(theme::textSecondary), faint(theme::textTertiary);
        WCHAR text[TITLE_LEN + 20];
        _snwprintf_s(text, _TRUNCATE, L"%d  ·  %s", g_sel + 1, g_titles[g_sel]);
        RectF titleRect = look.TitleRect(w), measured;
        g.MeasureString(text, -1, &look.titleFont, titleRect, &look.center, &measured);
        headerIconX = measured.X - hsz - Sc(10);
        headerIconY = titleRect.Y + (titleRect.Height - hsz) / 2;
        g.DrawString(text, -1, &look.titleFont, titleRect, &look.center, &white);

        // The preview sits on a card, like the surfaces of the Start menu.
        SolidBrush frame(theme::card);
        Pen frameStroke(theme::cardStroke, Sc(1));
        GraphicsPath framePath;
        AddRoundRect(framePath,
                     RectF(g_preview.left - Sc(4), g_preview.top - Sc(4),
                           g_preview.right - g_preview.left + Sc(8),
                           g_preview.bottom - g_preview.top + Sc(8)),
                     Sc(10));
        g.FillPath(&frame, &framePath);
        g.DrawPath(&frameStroke, &framePath);

        SolidBrush slice(theme::card), selFill(theme::selected);
        float cr = Sc(8), gap = Sc(4), ro = g_ro - cr, ri = g_ri + cr;
        float go = (gap / 2 + cr) / ro * 180 / PI, gi = (gap / 2 + cr) / ri * 180 / PI;
        for (int k = 0; k < g_count; k++) {
            int i = g_slot[k];
            if (hits(Around(look.LabelRect(k), Sc(3) + 2)))
                g.DrawString(g_titles[i], -1, i == g_sel ? &look.labelBold : &look.labelFont,
                             look.LabelRect(k), &look.wrap, i == g_sel ? &white : &dim);
            if (!hits(SliceBox(look, i)))
                continue;
            SolidBrush& fill = i == g_sel ? selFill : slice;
            GraphicsPath p;
            float a0 = -90 + k * span - span / 2;
            if (g_count == 1) {
                p.AddEllipse(RectF(g_wx - g_ro, g_wy - g_ro, 2 * g_ro, 2 * g_ro));
                p.AddEllipse(RectF(g_wx - g_ri, g_wy - g_ri, 2 * g_ri, 2 * g_ri));
                g.FillPath(&fill, &p);
            } else {
                p.AddArc(RectF(g_wx - ro, g_wy - ro, 2 * ro, 2 * ro), a0 + go, span - 2 * go);
                p.AddArc(RectF(g_wx - ri, g_wy - ri, 2 * ri, 2 * ri), a0 + span - gi,
                         -(span - 2 * gi));
                p.CloseFigure();
                Pen round(&fill, 2 * cr);
                round.SetLineJoin(LineJoinRound);
                g.FillPath(&fill, &p);
                g.DrawPath(&round, &p);
            }

            WCHAR num[8];
            swprintf_s(num, L"%d", i + 1);
            float size;
            PointF at;
            RectF number;
            look.Place(k, g_items[i].n, size, at, number);
            g.DrawString(num, -1, &look.numFont, number, &look.center,
                         i == g_sel ? &white : &faint);
        }

        PointF tri[3];
        look.Pointer(g_slotOf[g_sel], tri);
        SolidBrush pointer(theme::accent);
        g.FillPolygon(&pointer, tri, 3);

        SolidBrush rim(theme::stickRim), disc(theme::stickDisc);
        SolidBrush well(theme::stickWell);
        float rd = rh * 0.9f, rw = rh * 0.62f;
        g.FillEllipse(&rim, g_wx - rh, g_wy - rh, 2 * rh, 2 * rh);
        g.FillEllipse(&disc, g_wx - rd, g_wy - rd, 2 * rd, 2 * rd);
        g.FillEllipse(&well, g_wx - rw, g_wy - rw, 2 * rw, 2 * rw);
    }

    // The icons are drawn without GDI+, which is kept to the areas this way.
    HRGN areas = CreateRectRgn(0, 0, 0, 0);
    for (int i = 0; i < n; i++) {
        HRGN area = CreateRectRgnIndirect(&clip[i]);
        CombineRgn(areas, areas, area, RGN_OR);
        DeleteObject(area);
    }
    SelectClipRgn(dc, areas);
    DeleteObject(areas);
    for (int k = 0; k < g_count; k++) {
        const Item& it = g_items[g_slot[k]];
        float s;
        PointF at;
        RectF number;
        look.Place(k, it.n, s, at, number);
        for (int m = 0; m < it.n; m++) {
            float x = at.X + m * (s + Sc(4)), y = at.Y;
            // With the room its badge takes outside the icon.
            if (!hits(Around({x, y, s, s}, (int)Sc(3) + 2)))
                continue;
            if (it.icon[m])
                DrawIconEx(dc, (int)x, (int)y, it.icon[m], (int)s, (int)s, 0, nullptr, DI_NORMAL);
            else
                DrawDefaultIcon(dc, x, y, s, &region);
            if (it.screen[m])
                DrawScreenBadge(dc, x, y, s, it.screen[m], &region);
        }
    }
    const Item& sel = g_items[g_sel];
    if (sel.icon[sel.primary])
        DrawIconEx(dc, (int)headerIconX, (int)headerIconY, sel.icon[sel.primary], (int)hsz,
                   (int)hsz, 0, nullptr, DI_NORMAL);
    else
        DrawDefaultIcon(dc, headerIconX, headerIconY, hsz, &region);
    SelectClipRgn(dc, nullptr);
}

// The area an item's label takes, in the weight of a selected item or not.
RECT LabelBox(Gdiplus::Graphics& g, const Look& look, int item) {
    if (!g_labelBoxKnown[item]) {
        Gdiplus::RectF rect = look.LabelRect(g_slotOf[item]), plain, bold;
        g.MeasureString(g_titles[item], -1, &look.labelFont, rect, &look.wrap, &plain);
        g.MeasureString(g_titles[item], -1, &look.labelBold, rect, &look.wrap, &bold);
        Gdiplus::RectF::Union(plain, plain, bold);
        // Nothing measured: all the room the label has.
        g_labelBox[item] = Around(plain.IsEmptyArea() ? rect : plain, Sc(3) + 2);
        g_labelBoxKnown[item] = true;
    }
    return g_labelBox[item];
}

RECT PointerBox(const Look& look, int item) {
    Gdiplus::PointF tri[3];
    look.Pointer(g_slotOf[item], tri);
    float l = tri[0].X, t = tri[0].Y, r = l, b = t;
    for (int i = 1; i < 3; i++) {
        l = fminf(l, tri[i].X), t = fminf(t, tri[i].Y);
        r = fmaxf(r, tri[i].X), b = fmaxf(b, tri[i].Y);
    }
    return Around({l, t, r - l, b - t}, 2);
}

// The title with the icon in front of it.
RECT TitleBox(const Look& look, int w) {
    Gdiplus::RectF r = look.TitleRect(w);
    float icon = look.hsz + Sc(12);
    return Around({r.X - icon, r.Y, r.Width + icon, r.Height}, Sc(2));
}

// What differs between the card of a preview at a and the card of one at b:
// the area of both, without the middle that is the card's in either. Returns
// how many areas that is.
int CardParts(const RECT& a, const RECT& b, RECT* parts) {
    int out = (int)ceilf(Sc(5)) + 2, in = (int)ceilf(Sc(8));
    RECT oa{a.left - out, a.top - out, a.right + out, a.bottom + out};
    RECT ob{b.left - out, b.top - out, b.right + out, b.bottom + out};
    RECT ia{a.left + in, a.top + in, a.right - in, a.bottom - in};
    RECT ib{b.left + in, b.top + in, b.right - in, b.bottom - in};
    RECT outer, hole;
    UnionRect(&outer, &oa, &ob);
    if (!IntersectRect(&hole, &ia, &ib)) {
        parts[0] = outer;
        return 1;
    }
    parts[0] = {outer.left, outer.top, outer.right, hole.top};
    parts[1] = {outer.left, hole.bottom, outer.right, outer.bottom};
    parts[2] = {outer.left, hole.top, hole.left, hole.bottom};
    parts[3] = {hole.right, hole.top, outer.right, hole.bottom};
    return 4;
}

// The area the thumbstick can reach, with its halo.
RECT StickRect() {
    float r = (g_ri - Sc(16)) * 1.3f + Sc(4);
    return {(LONG)(g_wx - r), (LONG)(g_wy - r), (LONG)(g_wx + r) + 1, (LONG)(g_wy + r) + 1};
}

// dx, dy: where the scene's top left corner is in what is drawn to.
void PaintStick(HDC dc, float dx, float dy) {
    using namespace Gdiplus;
    Graphics g(dc);
    g.TranslateTransform(dx, dy);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    float rh = g_ri - Sc(16), kr = rh * 0.26f;
    float R = Sc(80), travel = rh - kr * 0.55f;
    float kx = g_wx + g_jx / R * travel, ky = g_wy + g_jy / R * travel;
    Pen shaft(Color(90, 255, 255, 255), Sc(3));
    shaft.SetStartCap(LineCapRound);
    shaft.SetEndCap(LineCapRound);
    g.DrawLine(&shaft, g_wx, g_wy, kx, ky);
    if (g_jx * g_jx + g_jy * g_jy >= R * R * 0.9f) {
        SolidBrush halo(Color(60, 96, 205, 255));
        float hr = kr * 1.6f;
        g.FillEllipse(&halo, kx - hr, ky - hr, 2 * hr, 2 * hr);
    }
    SolidBrush knob(theme::accent);
    g.FillEllipse(&knob, kx - kr, ky - kr, 2 * kr, 2 * kr);
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM wp, LPARAM lp) {
    auto* k = (KBDLLHOOKSTRUCT*)lp;
    if (code != HC_ACTION || k->dwExtraInfo == INPUT_TAG)
        return CallNextHookEx(nullptr, code, wp, lp);

    bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
    DWORD vk = k->vkCode & 0xFF;
    if (!down && g_swallowed[vk]) {
        g_swallowed[vk] = false;
        return 1;
    }
    if (vk == VK_TAB && down && (g_session || (settings.enabled && (k->flags & LLKHF_ALTDOWN)))) {
        bool shift = GetAsyncKeyState(VK_SHIFT) < 0;
        g_swallowed[vk] = true;
        if (!g_session) {
            g_session = true;
            PostMessage(g_wnd, WM_APP_START, shift, 0);
        } else {
            PostMessage(g_wnd, WM_APP_STEP, shift ? -1 : 1, 0);
        }
        return 1;
    }
    if (!g_session) {
        // A key taken while the wheel was open and still held: its repeats
        // are taken as well, like its release above, so that no app sees it
        // pressed without ever seeing it let go.
        if (down && g_swallowed[vk])
            return 1;
        return CallNextHookEx(nullptr, code, wp, lp);
    }

    if (vk == VK_LMENU || vk == VK_RMENU || vk == VK_MENU) {
        if (!down) {
            g_session = false;
            PostMessage(g_wnd, WM_APP_END, 1, 0);
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    if (!down || vk == VK_LSHIFT || vk == VK_RSHIFT || vk == VK_SHIFT)
        return CallNextHookEx(nullptr, code, wp, lp);

    g_swallowed[vk] = true;
    if (vk == VK_ESCAPE) {
        g_session = false;
        PostMessage(g_wnd, WM_APP_END, 0, 0);
    } else if (vk == VK_LEFT || vk == VK_UP || vk == VK_RIGHT || vk == VK_DOWN) {
        PostMessage(g_wnd, WM_APP_STEP, vk == VK_LEFT || vk == VK_UP ? -1 : 1, 0);
    } else if (vk == VK_CAPITAL) {
        // The key under Tab goes back, with the same hand and without Shift.
        // It is taken like the other keys, so Caps Lock doesn't switch.
        PostMessage(g_wnd, WM_APP_STEP, (WPARAM)-1, 0);
    }
    return 1;
}

LRESULT CALLBACK MouseProc(int code, WPARAM wp, LPARAM lp) {
    if (code != HC_ACTION)
        return CallNextHookEx(nullptr, code, wp, lp);
    if (g_upToSwallow && wp == g_upToSwallow) {
        g_upToSwallow = 0;
        if (g_unhookPending)
            PostThreadMessage(GetCurrentThreadId(), WM_APP_MOUSEHOOK, 0, 0);
        return 1;
    }
    if (!g_open) {
        if (g_holdMoves && wp == WM_MOUSEMOVE && NearKeptPlace(((MSLLHOOKSTRUCT*)lp)->pt))
            return 1;
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    auto* m = (MSLLHOOKSTRUCT*)lp;
    if (wp == WM_MOUSEMOVE) {
        POINT cur;
        GetCursorPos(&cur);
        int dx = m->pt.x - cur.x, dy = m->pt.y - cur.y;
        if (!dx && !dy)
            return CallNextHookEx(nullptr, code, wp, lp);
        PostMessage(g_wnd, WM_APP_JOY, (WPARAM)dx, (LPARAM)dy);
    } else if (wp == WM_LBUTTONDOWN) {
        g_upToSwallow = WM_LBUTTONUP;
        g_session = false;
        PostMessage(g_wnd, WM_APP_END, 1, 0);
    } else if (wp == WM_RBUTTONDOWN) {
        g_upToSwallow = WM_RBUTTONUP;
        PostMessage(g_wnd, WM_APP_CLOSEITEM, 0, 0);
    } else if (wp == WM_MBUTTONDOWN) {
        g_upToSwallow = WM_MBUTTONUP;
    } else if (wp == WM_XBUTTONDOWN) {
        g_upToSwallow = WM_XBUTTONUP;
    } else if (wp == WM_MOUSEWHEEL) {
        PostMessage(g_wnd, WM_APP_STEP, (short)HIWORD(m->mouseData) > 0 ? -1 : 1, 0);
    } else if (wp == WM_LBUTTONUP || wp == WM_RBUTTONUP || wp == WM_MBUTTONUP ||
               wp == WM_XBUTTONUP) {
        // Its press wasn't taken (it came before the view opened), so the app
        // that got the press gets the release, too.
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    return 1;
}

DWORD WINAPI HookThreadProc(LPVOID) {
    InitThread();
    HHOOK kb = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, g_inst, 0), mouse = nullptr;
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (msg.message != WM_APP_MOUSEHOOK)
            continue;
        g_unhookPending = false;
        if (msg.wParam && !mouse) {
            mouse = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, g_inst, 0);
        } else if (!msg.wParam && mouse && (g_upToSwallow || g_holdMoves)) {
            g_unhookPending = true;
        } else if (!msg.wParam && mouse) {
            UnhookWindowsHookEx(mouse);
            mouse = nullptr;
        }
    }
    if (mouse)
        UnhookWindowsHookEx(mouse);
    if (kb)
        UnhookWindowsHookEx(kb);
    return 0;
}

struct Closing {
    HWND w;
    DWORD start;
    bool forced;
    HWND popup;    // last active popup before the window was asked to close
    bool enabled;  // whether the window took input before that
};

Closing g_closing[MAXRAW];
int g_closingCount;

bool ForceClose(HWND hwnd) {
    // The frame of a Microsoft Store app belongs to ApplicationFrameHost.exe,
    // which hosts the frames of all such apps. The app itself owns the core
    // window inside the frame.
    WCHAR cls[64] = L"";
    GetClassName(hwnd, cls, 64);
    if (!lstrcmpW(cls, L"ApplicationFrameWindow")) {
        hwnd = FindWindowEx(hwnd, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
        if (!hwnd)
            return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid == GetCurrentProcessId())
        return false;
    HANDLE process = OpenProcess(PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return false;
    WCHAR path[MAX_PATH];
    DWORD len = MAX_PATH;
    bool ok = false;
    if (QueryFullProcessImageNameW(process, 0, path, &len)) {
        PCWSTR name = wcsrchr(path, L'\\');
        name = name ? name + 1 : path;
        if (lstrcmpiW(name, L"explorer.exe") && lstrcmpiW(name, L"windhawk.exe") &&
            lstrcmpiW(name, L"ApplicationFrameHost.exe"))
            ok = TerminateProcess(process, 1);
    }
    CloseHandle(process);
    return ok;
}

// A standard dialog box, as message boxes and most "Save changes?" questions
// are. A progress window that an app shows while it saves usually isn't.
bool IsDialog(HWND hwnd) {
    WCHAR cls[16] = L"";
    GetClassName(hwnd, cls, 16);
    return !lstrcmpW(cls, L"#32770");
}

void PointTo(HWND hwnd) {
    HWND popup = GetLastActivePopup(hwnd);
    if (g_open) {
        g_session = false;
        KillTimer(g_wnd, 1);
        Close();
        g_count = 0;
    }
    Activate(popup ? popup : hwnd);
}

void CheckClosing() {
    DWORD now = GetTickCount();
    bool changed = false;
    for (int i = 0; i < g_closingCount;) {
        Closing& c = g_closing[i];
        DWORD cloaked = 0;
        if (IsWindow(c.w))
            DwmGetWindowAttribute(c.w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        bool gone = !IsWindow(c.w) || !IsWindowVisible(c.w) || cloaked;
        HWND popup = gone ? nullptr : GetLastActivePopup(c.w);
        bool blocked = !gone && !IsWindowEnabled(c.w);
        bool asks = !gone && (blocked || popup != c.w);
        // Only a question that appeared because of the close request ends the
        // app: a standard dialog that wasn't there before. A popup that was
        // already open, such as a Find dialog, a window that is just slow to
        // close, or a progress window shown while the app saves doesn't.
        bool question = asks && popup != c.w && popup != c.popup && IsWindowVisible(popup) &&
                        IsDialog(popup);
        DWORD age = now - c.start;
        bool act = !c.forced && ((asks && age > 300) || (!asks && age > 5000));
        if (act && question && settings.force && ForceClose(c.w)) {
            c.forced = true;
            c.start = now;
            i++;
            continue;
        }
        if (act && asks) {
            HWND w = c.w;
            g_closingCount = 0;
            PointTo(w);
            break;
        }
        if (gone || act || (c.forced && age > 3000)) {
            g_closing[i] = g_closing[--g_closingCount];
            changed |= gone;
            continue;
        }
        i++;
    }
    if (changed && g_open)
        Refresh();
    if (!g_closingCount)
        KillTimer(g_wnd, 4);
}

// A bitmap GDI+ draws into directly, which is several times faster than into
// a bitmap of the screen's own kind.
HBITMAP MakeBitmap(int w, int h) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        HDC screen = GetDC(nullptr);
        bmp = CreateCompatibleBitmap(screen, w, h);
        ReleaseDC(nullptr, screen);
    }
    return bmp;
}

// Gives a bitmap of another size to what is drawn to, if it has to change.
bool Fit(HDC dc, HBITMAP& bmp, SIZE& size, int w, int h) {
    if (size.cx == w && size.cy == h)
        return false;
    HBITMAP fresh = MakeBitmap(w, h);
    SelectObject(dc, fresh);
    if (bmp)
        DeleteObject(bmp);
    bmp = fresh;
    size = {w, h};
    return true;
}

void Damage(const RECT& r) {
    if (g_damageCount < MAXDAMAGE) {
        g_damage[g_damageCount++] = r;
        return;
    }
    // Too many to keep apart: all of the window.
    GetClientRect(g_wnd, &g_damage[0]);
    g_damageCount = 1;
}

// Brings the scene in g_frame up to date, and notes which parts of it changed.
void Compose() {
    RECT rc;
    GetClientRect(g_wnd, &rc);
    int w = rc.right, h = rc.bottom;
    if (w <= 0 || h <= 0)
        return;
    if (!g_frame) {
        g_frame = CreateCompatibleDC(nullptr);
        g_stick = CreateCompatibleDC(nullptr);
    }
    g_sceneDirty |= Fit(g_frame, g_frameBmp, g_bmpSize, w, h);
    bool items = g_count && g_sel >= 0 && g_sel < g_count;
    if (g_sceneDirty || (items && (g_shown < 0 || g_shown >= g_count))) {
        g_sceneDirty = false;
        for (int i = 0; i < g_count; i++) {
            ItemTitle(i, g_titles[i], TITLE_LEN);
            g_labelBoxKnown[i] = false;
        }
        Look look;
        Paint(g_frame, w, h, look, nullptr, 0);
        g_shown = items ? g_sel : -1;
        g_shownPreview = g_preview;
        g_damageCount = 0;
        Damage(rc);
        return;
    }
    if (!items || g_shown == g_sel)
        return;

    // The selection moved: the preview, and the parts that show which item is
    // selected.
    UpdatePreview();
    Look look;
    RECT parts[MAXDAMAGE];
    int n = 0;
    {
        Gdiplus::Graphics g(g_frame);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
        for (int item : {g_shown, g_sel}) {
            parts[n++] = SliceBox(look, item);
            parts[n++] = LabelBox(g, look, item);
            parts[n++] = PointerBox(look, item);
        }
    }
    parts[n++] = TitleBox(look, w);
    if (!EqualRect(&g_shownPreview, &g_preview))
        n += CardParts(g_shownPreview, g_preview, parts + n);
    Paint(g_frame, w, h, look, parts, n);
    for (int i = 0; i < n; i++)
        Damage(parts[i]);
    g_shown = g_sel;
    g_shownPreview = g_preview;
}

// Copies parts of the scene to the window, with the thumbstick drawn over its
// area (stick: also when no part reaches it). Every pixel is written once,
// with what it ends up as, so nothing half-done can get on the screen.
void Present(HDC dc, const RECT* parts, int n, bool stick) {
    RECT sr = StickRect(), hit;
    int sw = sr.right - sr.left, sh = sr.bottom - sr.top;
    for (int i = 0; i < n; i++)
        stick |= IntersectRect(&hit, &parts[i], &sr) != 0;
    stick &= g_count && g_sel >= 0 && g_sel < g_count;
    if (stick) {
        Fit(g_stick, g_stickBmp, g_stickSize, sw, sh);
        BitBlt(g_stick, 0, 0, sw, sh, g_frame, sr.left, sr.top, SRCCOPY);
        PaintStick(g_stick, (float)-sr.left, (float)-sr.top);
    }
    int saved = SaveDC(dc);
    if (stick)
        ExcludeClipRect(dc, sr.left, sr.top, sr.right, sr.bottom);
    for (int i = 0; i < n; i++) {
        const RECT& p = parts[i];
        BitBlt(dc, p.left, p.top, p.right - p.left, p.bottom - p.top, g_frame, p.left, p.top,
               SRCCOPY);
    }
    RestoreDC(dc, saved);
    if (stick)
        BitBlt(dc, sr.left, sr.top, sw, sh, g_stick, 0, 0, SRCCOPY);
}

// One frame: the thumbstick springs back, and what changed since the last
// frame is drawn and copied to the screen.
void OnFrame() {
    SlowStep slow(L"drawing a frame of the view", 100);
    LARGE_INTEGER now, freq;
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&freq);
    float dt = g_lastFrame.QuadPart ? (now.QuadPart - g_lastFrame.QuadPart) * 1000.f / freq.QuadPart
                                    : 0;
    g_lastFrame = now;
    if (GetTickCount() - g_lastJoy > 90 && (g_jx || g_jy)) {
        float k = powf(0.72f, dt / 15.f);
        g_jx *= k;
        g_jy *= k;
        if (g_jx * g_jx + g_jy * g_jy < 1)
            g_jx = g_jy = 0;
        g_dirty = true;
    }
    Compose();
    if (!g_dirty && !g_damageCount)
        return;
    HDC dc = GetDC(g_wnd);
    Present(dc, g_damage, g_damageCount, g_dirty);
    ReleaseDC(g_wnd, dc);
    g_dirty = false;
    g_damageCount = 0;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_APP_START:
            SendKey(VK_MASK, false);
            SendKey(VK_MASK, true);
            {
                SlowStep slow(L"listing the windows for the view");
                ListWindows();
                BuildItems();
            }
            if (!g_count) {
                g_session = false;
                return 0;
            }
            BuildSlots();
            g_sel = g_count < 2 ? 0 : wp ? g_count - 1 : FirstItemIsForeground() ? 1 : 0;
            if (settings.delay > 0)
                SetTimer(hwnd, 1, settings.delay, nullptr);
            else
                Open();
            return 0;
        case WM_TIMER:
            if (wp == 5) {
                EndPointerHold();
                return 0;
            }
            if (wp == 4) {
                CheckClosing();
                return 0;
            }
            if (wp == 3) {
                if (GetForegroundWindow() != g_pendingPrimary && ++g_pendingTicks < 15)
                    return 0;
                KillTimer(hwnd, 3);
                for (int k = 0; k < g_pendingCount; k++)
                    if (!IsOnTop(g_pendingOthers[k]))
                        Raise(g_pendingOthers[k]);
                return 0;
            }
            if (wp != 1)
                return 0;
            KillTimer(hwnd, 1);
            if (g_session && AltReleased()) {
                g_session = false;
                PostMessage(hwnd, WM_APP_END, 0, 0);
            } else if (g_session && g_count) {
                Open();
            }
            return 0;
        case WM_APP_STEP:
            if (g_session && AltReleased()) {
                g_session = false;
                PostMessage(hwnd, WM_APP_END, 0, 0);
            } else if (g_count)
                Select((g_sel + (int)(INT_PTR)wp + g_count) % g_count);
            return 0;
        case WM_APP_JOY: {
            // The view can stay open for a moment with no items left, after the
            // last window was closed with a right click.
            if (!g_open || !g_count)
                return 0;
            if (g_session && AltReleased()) {
                g_session = false;
                PostMessage(hwnd, WM_APP_END, 0, 0);
                return 0;
            }
            g_jx += (int)(INT_PTR)wp;
            g_jy += (int)(INT_PTR)lp;
            g_lastJoy = GetTickCount();
            g_dirty = true;
            float len = sqrtf(g_jx * g_jx + g_jy * g_jy), r = Sc(80);
            if (len > r) {
                g_jx *= r / len;
                g_jy *= r / len;
            }
            if (len < Sc(20))
                return 0;
            float deg = atan2f(g_jy, g_jx) * 180 / PI;
            int k = ((int)lroundf((deg + 90) / (360.f / g_count)) % g_count + g_count) % g_count;
            Select(g_slot[k]);
            return 0;
        }
        case WM_APP_CLOSEITEM:
            if (g_open && g_sel < g_count) {
                for (int m = 0; m < g_items[g_sel].n; m++) {
                    HWND w = g_items[g_sel].w[m];
                    bool known = false;
                    for (int k = 0; k < g_closingCount; k++)
                        known |= g_closing[k].w == w;
                    if (!known && g_closingCount < MAXRAW)
                        g_closing[g_closingCount++] = {w, GetTickCount(), false,
                                                       GetLastActivePopup(w),
                                                       IsWindowEnabled(w) != FALSE};
                    PostMessage(w, WM_CLOSE, 0, 0);
                }
                SetTimer(hwnd, 4, 100, nullptr);
            }
            return 0;
        case WM_APP_END:
            KillTimer(hwnd, 1);
            Close();
            if (wp && g_sel < g_count)
                ActivateItem(g_items[g_sel]);
            g_count = 0;
            return 0;
        case WM_SETCURSOR:
            SetCursor(nullptr);
            return TRUE;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            Compose();
            Present(dc, &ps.rcPaint, 1, true);
            if (EqualRect(&ps.rcPaint, &rc)) {
                g_damageCount = 0;
                g_dirty = false;
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

DWORD WINAPI ThreadProc(LPVOID) {
    InitThread();
    ULONG_PTR gdiplusToken;
    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gsi, nullptr);
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)ThreadProc, &g_inst);

    WNDCLASS wc{0, WndProc, 0, 0, g_inst, nullptr, nullptr, nullptr, nullptr, L"RadialSwitcher"};
    RegisterClass(&wc);
    g_wnd = CreateWindowEx(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName,
                           nullptr, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, g_inst, nullptr);
    BOOL noAnim = TRUE;
    DwmSetWindowAttribute(g_wnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noAnim, sizeof(noAnim));
    bool hooked = StartThread(HookThreadProc, g_hookThread, g_hookThreadId);

    g_frames.Create();
    RunMessageLoop(g_frames, OnFrame);

    Close();
    g_frames.Destroy();
    if (hooked)
        StopThread(g_hookThread, g_hookThreadId);
    KillTimer(g_wnd, 1);
    KillTimer(g_wnd, 3);
    KillTimer(g_wnd, 4);
    KillTimer(g_wnd, 5);
    g_holdMoves = false;
    g_closingCount = 0;
    g_count = 0;
    DestroyWindow(g_wnd);
    if (g_frame)
        DeleteDC(g_frame);
    if (g_stick)
        DeleteDC(g_stick);
    if (g_frameBmp)
        DeleteObject(g_frameBmp);
    if (g_stickBmp)
        DeleteObject(g_stickBmp);
    g_frame = g_stick = nullptr;
    g_frameBmp = g_stickBmp = nullptr;
    g_bmpSize = g_stickSize = {};
    FreeOwnIcons();
    UnregisterClass(wc.lpszClassName, g_inst);
    Gdiplus::GdiplusShutdown(gdiplusToken);
    return 0;
}

void LoadSettings() {
    settings.enabled = Wh_GetIntSetting(L"radialSwitcher");
    settings.group = Wh_GetIntSetting(L"altTab.groupSplitWindows");
    settings.force = Wh_GetIntSetting(L"altTab.forceClose");
    settings.perMonitor = Wh_GetIntSetting(L"screens.perMonitorAltTab");
    PCWSTR viewScreen = Wh_GetStringSetting(L"screens.altTabScreen");
    settings.onMainScreen = lstrcmpW(viewScreen, L"pointer") != 0;
    Wh_FreeStringSetting(viewScreen);
    settings.screenBadges = Wh_GetIntSetting(L"screens.taskScreen");
    settings.pointerFollows = Wh_GetIntSetting(L"screens.pointerFollows");
    int delay = Wh_GetIntSetting(L"altTab.openDelay");
    int maxWindows = Wh_GetIntSetting(L"altTab.maxWindows");
    settings.delay = delay < 0 ? 0 : delay;
    settings.maxWindows = maxWindows < 2 ? 2 : maxWindows > MAXWIN ? MAXWIN : maxWindows;
}

bool Start() {
    g_session = false;
    return StartThread(ThreadProc, g_thread, g_threadId);
}

void Stop() {
    StopThread(g_thread, g_threadId);
}

}  // namespace radial

namespace scroll {

using namespace common;

enum { MODE_OFF, MODE_INPUT, MODE_MESSAGES };
constexpr UINT WM_APP_SCROLL = WM_APP + 1;
constexpr UINT WM_APP_MOUSEHOOK = WM_APP + 2;
constexpr WORD CTRL_KEYS[2] = {VK_LCONTROL, VK_RCONTROL};

struct Job {
    int n, src, delta;
    bool horizontal, shift;
    POINT pt;
    HWND w[MAXMEMBERS];
};

std::atomic<int> g_mode;
HANDLE g_thread, g_worker;
DWORD g_threadId, g_workerId;
HINSTANCE g_inst;

// Used by the hook thread only.
// g_ctrl: the Ctrl keys that are down, as the keyboard hook saw them.
// g_held: the key is down, but the apps were told that it is up (HideCtrl).
// The mouse hook is installed only while a Ctrl key is down.
bool g_ctrl[2], g_held[2], g_wantMouse;
HHOOK g_mouse;
DWORD g_lastCheck;
int g_n;
HWND g_members[MAXMEMBERS];
RECT g_zones[MAXMEMBERS], g_area;

bool Down(int vk) {
    return GetAsyncKeyState(vk) < 0;
}

bool AnyHeld() {
    return g_held[0] || g_held[1];
}

void AddKey(INPUT* in, int& k, WORD vk, bool up, bool extended) {
    in[k] = {};
    in[k].type = INPUT_KEYBOARD;
    in[k].ki.wVk = vk;
    in[k].ki.dwExtraInfo = INPUT_TAG;
    in[k++].ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (extended ? KEYEVENTF_EXTENDEDKEY : 0);
}

LONG Normalize(LONG v, int origin, int size) {
    if (size < 1)
        size = 1;
    return (LONG)(((LONGLONG)(v - origin) * 65536 + size - 1) / size);
}

void AddMouse(INPUT* in, int& k, POINT p, DWORD flags, int data) {
    in[k] = {};
    in[k].type = INPUT_MOUSE;
    in[k].mi.dx = Normalize(p.x, GetSystemMetrics(SM_XVIRTUALSCREEN),
                            GetSystemMetrics(SM_CXVIRTUALSCREEN));
    in[k].mi.dy = Normalize(p.y, GetSystemMetrics(SM_YVIRTUALSCREEN),
                            GetSystemMetrics(SM_CYVIRTUALSCREEN));
    in[k].mi.mouseData = (DWORD)data;
    in[k].mi.dwExtraInfo = INPUT_TAG;
    in[k++].mi.dwFlags =
        flags | MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK;
}

// Gives the held keys back to the apps. SendInput is processed before the hook
// that calls it returns, so the apps get Ctrl before the event that follows.
void ShowCtrl() {
    INPUT in[2];
    int k = 0;
    for (int i = 0; i < 2; i++)
        if (g_held[i]) {
            AddKey(in, k, CTRL_KEYS[i], false, i == 1);
            g_held[i] = false;
        }
    if (k)
        SendInput(k, in, sizeof(INPUT));
}

// Takes the Ctrl keys the apps already know about away from them. The mask key
// keeps it from looking like a single Ctrl tap.
bool HideCtrl() {
    INPUT in[4];
    int k = 0;
    AddKey(in, k, VK_MASK, false, false);
    AddKey(in, k, VK_MASK, true, false);
    for (int i = 0; i < 2; i++)
        if (Down(CTRL_KEYS[i])) {
            AddKey(in, k, CTRL_KEYS[i], true, i == 1);
            g_held[i] = true;
        }
    if (!AnyHeld())
        return false;
    SendInput(k, in, sizeof(INPUT));
    return true;
}

bool FindGroup(POINT pt) {
    g_n = FindSplitGroup(pt, g_members, g_zones);
    if (g_n < 2) {
        g_n = 0;
        return false;
    }
    g_area = g_zones[0];
    for (int z = 1; z < g_n; z++)
        UnionRect(&g_area, &g_area, &g_zones[z]);
    return true;
}

// The zone of the known group that has the window at pt, or -1. With check, the
// group also has to be still in place.
int SourceZone(POINT pt, bool check) {
    HWND root = RootAt(pt);
    int src = -1;
    for (int z = 0; z < g_n; z++) {
        if (check && !FrameMatches(g_members[z], g_zones[z]))
            return -1;
        if (g_members[z] == root)
            src = z;
    }
    return src;
}

HWND ChildAt(HWND root, POINT screen) {
    HWND cur = root;
    for (int depth = 0; depth < 32; depth++) {
        POINT c = screen;
        ScreenToClient(cur, &c);
        HWND next = ChildWindowFromPointEx(
            cur, c, CWP_SKIPINVISIBLE | CWP_SKIPDISABLED | CWP_SKIPTRANSPARENT);
        if (!next || next == cur)
            break;
        cur = next;
    }
    return cur;
}

bool Frame(HWND hwnd, RECT* r) {
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, r, sizeof(*r))) &&
           r->right > r->left && r->bottom > r->top;
}

// Worker thread: repeats the wheel in the other windows of the group. The
// window under the mouse got the original wheel event.
void Scroll(const Job& job) {
    // The apps got Ctrl back in the meantime; the wheel would zoom them.
    if (Down(VK_CONTROL))
        return;
    RECT s;
    if (!Frame(job.w[job.src], &s))
        return;
    float rx = (float)(job.pt.x - s.left) / (s.right - s.left);
    float ry = (float)(job.pt.y - s.top) / (s.bottom - s.top);
    rx = fminf(fmaxf(rx, 0.02f), 0.98f);
    ry = fminf(fmaxf(ry, 0.02f), 0.98f);

    UINT routing = 2;
    SystemParametersInfo(SPI_GETMOUSEWHEELROUTING, 0, &routing, 0);
    bool messages = g_mode == MODE_MESSAGES || routing == 0;
    DWORD flags = job.horizontal ? MOUSEEVENTF_HWHEEL : MOUSEEVENTF_WHEEL;
    UINT msg = job.horizontal || job.shift ? WM_MOUSEHWHEEL : WM_MOUSEWHEEL;
    int msgDelta = job.shift && !job.horizontal ? -job.delta : job.delta;

    INPUT in[MAXMEMBERS + 1];
    int k = 0;
    for (int z = 0; z < job.n; z++) {
        RECT r;
        if (z == job.src || !Frame(job.w[z], &r))
            continue;
        POINT t{r.left + (LONG)(rx * (r.right - r.left)), r.top + (LONG)(ry * (r.bottom - r.top))};
        // Real input goes to whatever is at the point, so it is used only when
        // that is the window to scroll.
        if (!messages && RootAt(t) == job.w[z])
            AddMouse(in, k, t, flags, job.delta);
        else
            PostMessage(ChildAt(job.w[z], t), msg, MAKEWPARAM(0, msgDelta),
                        MAKELPARAM(t.x, t.y));
    }
    if (!k)
        return;
    POINT cur, now;
    if (!GetCursorPos(&cur))
        return;
    AddMouse(in, k, cur, 0, 0);
    SendInput(k, in, sizeof(INPUT));
    if (GetCursorPos(&now) && (now.x != cur.x || now.y != cur.y) && abs(now.x - cur.x) <= 1 &&
        abs(now.y - cur.y) <= 1)
        SetCursorPos(cur.x, cur.y);
}

bool SameTarget(const Job& a, const Job& b) {
    if (a.n != b.n || a.src != b.src || a.horizontal != b.horizontal || a.shift != b.shift)
        return false;
    for (int z = 0; z < a.n; z++)
        if (a.w[z] != b.w[z])
            return false;
    return true;
}

int ClampDelta(int delta) {
    return delta > 32000 ? 32000 : delta < -32000 ? -32000 : delta;
}

DWORD WINAPI WorkerProc(LPVOID) {
    InitThread();
    MSG msg;
    bool quit = false;
    while (!quit && GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (msg.message != WM_APP_SCROLL)
            continue;
        Job* job = (Job*)msg.lParam;
        // When wheel events arrive faster than they are repeated, the waiting
        // ones are merged, so the scrolling never falls behind.
        MSG next;
        while (PeekMessage(&next, nullptr, WM_APP_SCROLL, WM_APP_SCROLL, PM_REMOVE)) {
            if (next.message != WM_APP_SCROLL) {
                quit = next.message == WM_QUIT;
                break;
            }
            Job* later = (Job*)next.lParam;
            if (SameTarget(*job, *later)) {
                later->delta = ClampDelta(later->delta + job->delta);
            } else {
                Scroll(*job);
            }
            delete job;
            job = later;
        }
        Scroll(*job);
        delete job;
    }
    while (PeekMessage(&msg, nullptr, WM_APP_SCROLL, WM_APP_SCROLL, PM_REMOVE) &&
           msg.message == WM_APP_SCROLL)
        delete (Job*)msg.lParam;
    return 0;
}

void PostJob(const MSLLHOOKSTRUCT* m, bool horizontal, int src) {
    Job* job = new Job{};
    job->n = g_n;
    job->src = src;
    job->delta = (short)HIWORD(m->mouseData);
    job->horizontal = horizontal;
    job->shift = Down(VK_SHIFT);
    job->pt = m->pt;
    for (int z = 0; z < g_n; z++)
        job->w[z] = g_members[z];
    if (!PostThreadMessage(g_workerId, WM_APP_SCROLL, 0, (LPARAM)job))
        delete job;
}

void WantMouseHook(bool on) {
    if (on == g_wantMouse)
        return;
    g_wantMouse = on;
    PostThreadMessage(GetCurrentThreadId(), WM_APP_MOUSEHOOK, 0, 0);
}

// The hooks only decide and hand the scrolling over to the worker thread, so
// they return quickly. Ctrl itself always reaches the apps: it is taken away
// from them (HideCtrl) only at the first Ctrl + wheel over a split.
LRESULT CALLBACK KeyboardProc(int code, WPARAM wp, LPARAM lp) {
    auto* kb = (KBDLLHOOKSTRUCT*)lp;
    if (code != HC_ACTION || kb->dwExtraInfo == INPUT_TAG)
        return CallNextHookEx(nullptr, code, wp, lp);
    bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
    int ctrl = kb->vkCode == VK_LCONTROL ? 0 : kb->vkCode == VK_RCONTROL ? 1 : -1;

    if (ctrl >= 0) {
        g_ctrl[ctrl] = down;
        WantMouseHook(g_ctrl[0] || g_ctrl[1]);
        if (!g_held[ctrl])
            return CallNextHookEx(nullptr, code, wp, lp);
        // The apps already think the key is up: its key repeats and its
        // release aren't for them.
        if (!down)
            g_held[ctrl] = false;
        return 1;
    }

    bool shift = kb->vkCode == VK_LSHIFT || kb->vkCode == VK_RSHIFT || kb->vkCode == VK_SHIFT;
    if (down && !shift && AnyHeld())
        ShowCtrl();
    return CallNextHookEx(nullptr, code, wp, lp);
}

LRESULT CALLBACK MouseProc(int code, WPARAM wp, LPARAM lp) {
    auto* m = (MSLLHOOKSTRUCT*)lp;
    if (code != HC_ACTION || m->dwExtraInfo == INPUT_TAG)
        return CallNextHookEx(nullptr, code, wp, lp);

    bool held = AnyHeld();
    if (!held && !Down(VK_CONTROL)) {
        // No Ctrl key is down after all, for example because its release went
        // to the lock screen: stop watching the mouse.
        if (GetTickCount() - g_lastCheck > 1000) {
            g_lastCheck = GetTickCount();
            g_ctrl[0] = g_ctrl[1] = false;
            WantMouseHook(false);
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }

    if (wp == WM_MOUSEWHEEL || wp == WM_MOUSEHWHEEL) {
        // Not with Alt or Win: that includes AltGr, which Windows reports as
        // Ctrl + Alt.
        if (radial::g_open || (!held && (Down(VK_MENU) || Down(VK_LWIN) || Down(VK_RWIN))))
            return CallNextHookEx(nullptr, code, wp, lp);
        int src = held ? SourceZone(m->pt, true) : -1;
        if (src < 0 && FindGroup(m->pt))
            src = SourceZone(m->pt, false);
        if (src < 0 || (!held && !HideCtrl())) {
            ShowCtrl();
            return CallNextHookEx(nullptr, code, wp, lp);
        }
        PostJob(m, wp == WM_MOUSEHWHEEL, src);
        return CallNextHookEx(nullptr, code, wp, lp);
    }

    if (!held)
        return CallNextHookEx(nullptr, code, wp, lp);
    bool button = wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN || wp == WM_MBUTTONDOWN ||
                  wp == WM_XBUTTONDOWN;
    if (button || (wp == WM_MOUSEMOVE && !PtInRect(&g_area, m->pt)))
        ShowCtrl();
    return CallNextHookEx(nullptr, code, wp, lp);
}

DWORD WINAPI ThreadProc(LPVOID) {
    InitThread();
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)ThreadProc, &g_inst);
    g_ctrl[0] = g_ctrl[1] = g_held[0] = g_held[1] = g_wantMouse = false;
    g_mouse = nullptr;
    g_n = 0;
    HHOOK keyboard = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, g_inst, 0);
    Wh_Log(L"Sync scroll keyboard hook %s", keyboard ? L"installed" : L"failed");
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (msg.message != WM_APP_MOUSEHOOK)
            continue;
        if (g_wantMouse && !g_mouse) {
            g_mouse = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, g_inst, 0);
        } else if (!g_wantMouse && g_mouse) {
            UnhookWindowsHookEx(g_mouse);
            g_mouse = nullptr;
        }
    }
    if (g_mouse)
        UnhookWindowsHookEx(g_mouse);
    g_mouse = nullptr;
    if (keyboard)
        UnhookWindowsHookEx(keyboard);
    ShowCtrl();
    return 0;
}

void LoadSettings() {
    auto value = WindhawkUtils::StringSetting::make(L"split.syncScroll");
    // Off with the switch of the split layouts.
    g_mode = !Wh_GetIntSetting(L"splitLayouts") || !lstrcmpW(value.get(), L"disabled")
                 ? MODE_OFF
             : !lstrcmpW(value.get(), L"messages") ? MODE_MESSAGES
                                                   : MODE_INPUT;
}

bool Start() {
    if (!StartThread(WorkerProc, g_worker, g_workerId))
        return false;
    if (StartThread(ThreadProc, g_thread, g_threadId))
        return true;
    StopThread(g_worker, g_workerId);
    return false;
}

void Stop() {
    StopThread(g_thread, g_threadId);
    StopThread(g_worker, g_workerId);
}

}  // namespace scroll

bool g_splitRunning, g_radialRunning, g_scrollRunning;

void LoadSettings() {
    split::LoadSettings();
    radial::LoadSettings();
    scroll::LoadSettings();
    bool scrollOn = scroll::g_mode != scroll::MODE_OFF;
    if (scrollOn && !g_scrollRunning) {
        g_scrollRunning = scroll::Start();
    } else if (!scrollOn && g_scrollRunning) {
        scroll::Stop();
        g_scrollRunning = false;
    }
    if (split::Wanted() && !g_splitRunning) {
        g_splitRunning = split::Start();
    } else if (!split::Wanted() && g_splitRunning) {
        split::Stop();
        g_splitRunning = false;
    }
    if (radial::settings.enabled && !g_radialRunning) {
        g_radialRunning = radial::Start();
    } else if (!radial::settings.enabled && g_radialRunning) {
        radial::Stop();
        g_radialRunning = false;
    }
}

BOOL ToolInit() {
    split::RecoverDocking();
    split::RecoverHidden();
    LoadSettings();
    Wh_Log(L"Started: split layouts %d, radial Alt+Tab %d, sync scroll %d", g_splitRunning,
           g_radialRunning, g_scrollRunning);
    return TRUE;
}

void ToolUninit() {
    split::SetDocking(false);
    if (g_scrollRunning)
        scroll::Stop();
    if (g_radialRunning)
        radial::Stop();
    if (g_splitRunning)
        split::Stop();
    Wh_Log(L"Stopped");
}

void ToolSettingsChanged() {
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

BOOL ModInit() {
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

void ModAfterInit() {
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
        LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles,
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

void ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

}  // namespace layouts

BOOL WhTool_ModInit() {
    return layouts::ToolInit();
}

void WhTool_ModSettingsChanged() {
    layouts::ToolSettingsChanged();
}

void WhTool_ModUninit() {
    layouts::ToolUninit();
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// Part 2: the Start Menu Hub. Runs in Explorer and in the Start menu's
// process.

#ifdef _WIN64

namespace hub {

using displays::ColorOfScreen;
using displays::ScreenColor;
using displays::ScreenOrder;
using displays::Screens;

////////////////////////////////////////////////////////////////////////////////
// Shared by both processes.

namespace shared {

// The window of the Explorer part (message-only) and of the Start menu part.
const WCHAR EXPLORER_CLASS[] = L"StartMenuHub_Explorer";
const WCHAR START_CLASS[] = L"StartMenuHub_Start";

// Start menu -> Explorer. Hello: wParam is the Start menu part's window,
// lParam whether the Start menu is open. Click: wParam is the icon's key,
// lParam the kind of click. Action: wParam is an Action, lParam its value.
UINT g_msgHello, g_msgClick, g_msgAction;
// Start menu -> Explorer, about a menu Explorer had it show: wParam is the
// menu's number, lParam the item that was chosen, or -1 when the menu was
// closed without a choice.
UINT g_msgMenu;
// Any program can post these messages (the Start menu runs with fewer rights,
// so Explorer lets them through). Explorer answers a Hello only from the
// Start menu's own program, by sending it a random number (as WM_COPYDATA
// with this dwData). Clicks, actions and menu choices carry that number in
// the upper half of wParam, and Explorer drops those that don't.
constexpr ULONG_PTR TOKEN_MAGIC = 0x53484236;
// Within Explorer, to the taskbar's thread: wParam is a window to put in the
// band lParam (see "Above the Start menu").
UINT g_msgBand;

// Explorer -> Start menu: the tray icons, as WM_COPYDATA with this dwData.
constexpr ULONG_PTR ICONS_MAGIC = 0x53484232;
constexpr int ICON_PX = 32;

#pragma pack(push, 4)
struct WireIcon {
    UINT32 key;
    UINT32 flags;  // ICON_ACTIVE, ICON_PINNED
    WCHAR tip[128];
    BYTE px[ICON_PX * ICON_PX * 4];  // premultiplied BGRA, top row first
};
#pragma pack(pop)

// Explorer -> Start menu: what the quick controls show, as WM_COPYDATA with
// this dwData. -1 stands for "not available".
constexpr ULONG_PTR STATE_MAGIC = 0x53484234;

#pragma pack(push, 4)
struct WireState {
    INT32 volume, muted, brightness, battery, charging, wifi, bluetooth;
    INT32 airplane, hotspot, nightLight, energySaver, vpn, nearby;
    WCHAR ssid[64];
    WCHAR vpnName[64];
    // The devices connected over Bluetooth: a character of the icon font for
    // the kind of each device, then their names.
    WCHAR btDevices[160];
};
#pragma pack(pop)

// Explorer -> Start menu: the open windows, as the tray icons are sent, with
// this dwData. The key of a window is its handle.
constexpr ULONG_PTR TASKS_MAGIC = 0x53484233;
// The window that was used last.
constexpr UINT32 ICON_ACTIVE = 1;
// An app pinned to the taskbar that has no window open. Its key is this bit
// and its place among the pinned apps, not a window.
constexpr UINT32 ICON_PINNED = 2;
// From this bit on: the number of the screen a window is on, when the
// windows are on more than one screen (0: not shown).
constexpr int ICON_SCREEN_SHIFT = 8;
constexpr UINT32 PINNED_KEY = 0x80000000;

// The kinds of click. Those after CLICK_TASK are the commands of the menu of
// a window in the row; they leave the Start menu open.
enum {
    CLICK_LEFT,
    CLICK_RIGHT,
    CLICK_DOUBLE,
    CLICK_MIDDLE,
    CLICK_TASK,
    CLICK_TASK_CLOSE,
    CLICK_TASK_MINIMIZE,
    CLICK_TASK_MAXIMIZE,
    CLICK_TASK_MENU,  // the menu itself is asked for
};

// Explorer -> Start menu: a menu to show at the icon that was right-clicked,
// as WM_COPYDATA with this dwData: a WireMenu, then its items. An item is
// known by its place in the list; the items of a submenu name its item as
// their parent.
constexpr ULONG_PTR MENU_MAGIC = 0x53484235;
enum : UINT32 {
    MENU_SEPARATOR = 1,
    MENU_DISABLED = 2,
    MENU_CHECKED = 4,
    MENU_SUBMENU = 8,
    MENU_HEADER = 16,  // the title of a group of items
};

#pragma pack(push, 4)
struct WireMenuItem {
    INT32 parent;  // -1: not in a submenu
    UINT32 flags;
    WCHAR text[96];
};
struct WireMenu {
    UINT32 serial;
    UINT32 key;  // the icon or window the menu is for
    UINT32 count;
};
#pragma pack(pop)

// In a tile's label: what is before it goes in the part with the pictures.
constexpr WCHAR LABEL_SPLIT = 0x1F;

enum Action {
    ACTION_SHUTDOWN,
    ACTION_RESTART,
    ACTION_SLEEP,
    ACTION_HIBERNATE,
    ACTION_SIGNOUT,
    ACTION_LOCK,
    ACTION_QUICK_SETTINGS,
    ACTION_NOTIFICATIONS,
    ACTION_SET_VOLUME,      // value: percent
    ACTION_SET_BRIGHTNESS,  // value: percent
    ACTION_TOGGLE_MUTE,
    ACTION_TOGGLE_WIFI,
    ACTION_TOGGLE_BLUETOOTH,
    ACTION_VPN,
    ACTION_CAST,
    ACTION_ENERGY_SAVER,
    ACTION_NIGHT_LIGHT,
    ACTION_SETTINGS,
    ACTION_AIRPLANE,
    ACTION_HOTSPOT,
    ACTION_PROJECT,
    ACTION_ACCESSIBILITY,
    ACTION_LIVE_CAPTIONS,
    ACTION_NEARBY_SHARING,
    ACTION_PAGE_WIFI,
    ACTION_PAGE_BLUETOOTH,
    ACTION_PAGE_SOUND,
    ACTION_CLOSE_START,
    ACTION_POINTER,  // the pointer was pressed somewhere in the Start menu
    ACTION_OPEN_START,
    ACTION_SHOW_DESKTOP,
    ACTION_WIN_X,  // Win+X was pressed
    ACTION_TASK_MANAGER,
    ACTION_SCREEN_NUMBERS,
    ACTION_SETTINGS_PAGE,  // with the number of the page in SETTINGS_PAGES
    ACTION_RESTART_APP,  // Win+Q was pressed
    ACTION_KEYBOARD,     // the on-screen keyboard, opened or closed
    ACTION_COUNT,
};

void RegisterMessages() {
    g_msgHello = RegisterWindowMessage(L"StartMenuHub_Hello");
    g_msgClick = RegisterWindowMessage(L"StartMenuHub_Click");
    g_msgAction = RegisterWindowMessage(L"StartMenuHub_Action");
    g_msgMenu = RegisterWindowMessage(L"StartMenuHub_Menu");
    g_msgBand = RegisterWindowMessage(L"StartMenuHub_Band");
}

struct {
    std::atomic<bool> hideTaskbar, startAtEdge, flyoutAtEdge, trayInStart, systemButtons;
    std::atomic<bool> trayDoubleFallback;
    std::atomic<bool> pinnedOnly, powerButtons, powerConfirm, quickControls, showClock;
    std::atomic<bool> power[6];
    std::atomic<bool> taskManagerButton, screenNumbersButton;
    std::atomic<bool> restartOnWinQ, restartAsk;
    std::atomic<int> trayShare, pinnedIconScale;
    std::atomic<bool> pinnedNames, closeOnAlt, taskRow, taskScreen;
    std::atomic<int> tripleClick;  // 0: off, 1: on the desktop, 2: anywhere
    std::atomic<bool> cornerClick;
    std::atomic<bool> taskViewOneScreen, pointerLight, startOnPointerScreen;
    std::atomic<int> pointerStays;    // one of STAYS_
    // The pointer goes to the screen the Start menu opened on.
    std::atomic<bool> pointerToStart;
    std::atomic<bool> pointerFollows;
    std::atomic<int> pointerKeys;     // one of KEYS_
    std::atomic<bool> windowKeys;
    std::atomic<int> pageButtons[3];  // the pages in SETTINGS_PAGES, 0: none
    std::atomic<int> desktopIcon;     // the icon in DESKTOP_ICONS
    std::atomic<int> restoreWindows;  // one of RESTORE_
} settings;

// The keys that put the pointer on a screen.
enum { KEYS_NONE, KEYS_TICK };
// The pointer stays on its screen: not, always, or unless Alt is held.
enum { STAYS_OFF, STAYS_ALWAYS, STAYS_ALT };
// The windows of a screen that is connected again.
enum { RESTORE_OFF, RESTORE_MAXIMIZED, RESTORE_AS_WERE };


// The icons to choose from for the button that hides all windows.
struct DesktopIcon {
    PCWSTR id, glyph;
};
constexpr DesktopIcon DESKTOP_ICONS[] = {
    {L"hide", L"\uED1A"},
    {L"shrink", L"\uE73F"},
    {L"windows", L"\uE7C4"},
    {L"desktop", L"\uE7F4"},
};

// The pages of Settings that the buttons on the line with the time open: the
// name in the settings, the address and the icon.
struct SettingsPage {
    PCWSTR id, uri, glyph;
};
constexpr SettingsPage SETTINGS_PAGES[] = {
    {L"none", nullptr, nullptr},
    {L"home", L"ms-settings:", L"\uE713"},
    {L"display", L"ms-settings:display", L"\uE770"},
    {L"sound", L"ms-settings:sound", L"\uE767"},
    {L"bluetooth", L"ms-settings:bluetooth", L"\uE702"},
    {L"network", L"ms-settings:network", L"\uE774"},
    {L"mouse", L"ms-settings:mousetouchpad", L"\uE962"},
    {L"personalization", L"ms-settings:personalization", L"\uE771"},
    {L"apps", L"ms-settings:appsfeatures", L"\uE71D"},
    {L"notifications", L"ms-settings:notifications", L"\uEA8F"},
    {L"storage", L"ms-settings:storagesense", L"\uEDA2"},
    {L"update", L"ms-settings:windowsupdate", L"\uE895"},
    {L"about", L"ms-settings:about", L"\uE946"},
};

void LoadSettings() {
    // The whole Start menu part off: each of its features off, the pinned
    // apps as Windows shows them.
    bool on = Wh_GetIntSetting(L"startMenuHub");
    settings.hideTaskbar = on && Wh_GetIntSetting(L"taskbar.hideTaskbar");
    settings.startAtEdge = on && Wh_GetIntSetting(L"taskbar.startAtEdge");
    settings.flyoutAtEdge = on && Wh_GetIntSetting(L"taskbar.flyoutAtEdge");
    settings.trayInStart = on && Wh_GetIntSetting(L"tray.trayInStart");
    settings.systemButtons = on && Wh_GetIntSetting(L"tray.systemButtons");
    settings.trayDoubleFallback = on && Wh_GetIntSetting(L"tray.trayDoubleFallback");
    settings.pinnedOnly = on && Wh_GetIntSetting(L"pinned.pinnedOnly");
    settings.powerButtons = on && Wh_GetIntSetting(L"power.powerButtons");
    settings.powerConfirm = Wh_GetIntSetting(L"power.powerConfirm");
    settings.power[ACTION_SHUTDOWN] = Wh_GetIntSetting(L"power.powerShutdown");
    settings.power[ACTION_RESTART] = Wh_GetIntSetting(L"power.powerRestart");
    settings.power[ACTION_SLEEP] = Wh_GetIntSetting(L"power.powerSleep");
    settings.power[ACTION_HIBERNATE] = Wh_GetIntSetting(L"power.powerHibernate");
    settings.power[ACTION_SIGNOUT] = Wh_GetIntSetting(L"power.powerSignOut");
    settings.power[ACTION_LOCK] = Wh_GetIntSetting(L"power.powerLock");
    settings.taskManagerButton = on && Wh_GetIntSetting(L"header.taskManagerButton");
    settings.screenNumbersButton = on && Wh_GetIntSetting(L"screens.screenNumbersButton");
    settings.restartOnWinQ = on && Wh_GetIntSetting(L"system.restartOnWinQ");
    settings.restartAsk = Wh_GetIntSetting(L"system.restartAsk");
    settings.quickControls = on && Wh_GetIntSetting(L"tray.quickControls");
    settings.showClock = on && Wh_GetIntSetting(L"header.showClock");
    settings.pinnedNames = !on || Wh_GetIntSetting(L"pinned.pinnedNames");
    settings.closeOnAlt = on && Wh_GetIntSetting(L"opening.closeOnAlt");
    settings.cornerClick = on && Wh_GetIntSetting(L"opening.cornerClick");
    settings.taskViewOneScreen = on && !Wh_GetIntSetting(L"screens.taskViewAllScreens");
    settings.pointerLight = on && Wh_GetIntSetting(L"screens.pointerLight");
    PCWSTR startScreen = Wh_GetStringSetting(L"screens.startScreen");
    settings.startOnPointerScreen = on && !lstrcmpW(startScreen, L"pointer");
    settings.pointerToStart = on && !lstrcmpW(startScreen, L"mainPointer");
    Wh_FreeStringSetting(startScreen);
    PCWSTR stays = Wh_GetStringSetting(L"screens.keepPointer");
    settings.pointerStays = !on                           ? STAYS_OFF
                            : !lstrcmpW(stays, L"always") ? STAYS_ALWAYS
                            : !lstrcmpW(stays, L"alt")    ? STAYS_ALT
                                                          : STAYS_OFF;
    Wh_FreeStringSetting(stays);
    settings.pointerFollows = on && Wh_GetIntSetting(L"screens.pointerFollows");
    PCWSTR restore = Wh_GetStringSetting(L"screens.restoreWindows");
    settings.restoreWindows = !on                               ? RESTORE_OFF
                              : !lstrcmpW(restore, L"maximized") ? RESTORE_MAXIMIZED
                              : !lstrcmpW(restore, L"asWere")    ? RESTORE_AS_WERE
                                                                 : RESTORE_OFF;
    Wh_FreeStringSetting(restore);
    settings.windowKeys = on && Wh_GetIntSetting(L"screens.windowKeys");
    PCWSTR keys = Wh_GetStringSetting(L"screens.pointerKeys");
    settings.pointerKeys = on && !lstrcmpW(keys, L"backtick") ? KEYS_TICK : KEYS_NONE;
    Wh_FreeStringSetting(keys);
    PCWSTR pageKeys[] = {L"header.settingsButton1", L"header.settingsButton2",
                         L"header.settingsButton3"};
    for (int i = 0; i < 3; i++) {
        PCWSTR page = Wh_GetStringSetting(pageKeys[i]);
        int found = 0;
        for (int n = 1; n < (int)std::size(SETTINGS_PAGES); n++)
            if (!lstrcmpW(page, SETTINGS_PAGES[n].id))
                found = n;
        settings.pageButtons[i] = on && settings.showClock ? found : 0;
        Wh_FreeStringSetting(page);
    }
    PCWSTR where = Wh_GetStringSetting(L"opening.tripleClickWhere");
    settings.tripleClick =
        !on || !Wh_GetIntSetting(L"opening.tripleClick") ? 0 : !lstrcmpW(where, L"anywhere") ? 2 : 1;
    Wh_FreeStringSetting(where);
    settings.taskRow = on && Wh_GetIntSetting(L"header.taskRow");
    settings.taskScreen = settings.taskRow && Wh_GetIntSetting(L"screens.taskScreen");
    PCWSTR desktopIcon = Wh_GetStringSetting(L"header.desktopIcon");
    settings.desktopIcon = 0;
    for (int i = 0; i < (int)std::size(DESKTOP_ICONS); i++)
        if (!lstrcmpW(desktopIcon, DESKTOP_ICONS[i].id))
            settings.desktopIcon = i;
    Wh_FreeStringSetting(desktopIcon);
    int scale = Wh_GetIntSetting(L"pinned.pinnedIconScale");
    settings.pinnedIconScale = !on ? 100 : scale < 30 ? 30 : scale > 100 ? 100 : scale;
    int share = Wh_GetIntSetting(L"tray.trayShare");
    settings.trayShare = share < 15 ? 15 : share > 70 ? 70 : share;
}

const WCHAR* ActionName(int action) {
    switch (action) {
        case ACTION_SHUTDOWN:
            return L"Shut down";
        case ACTION_RESTART:
            return L"Restart";
        case ACTION_SLEEP:
            return L"Sleep";
        case ACTION_HIBERNATE:
            return L"Hibernate";
        case ACTION_SIGNOUT:
            return L"Sign out";
        case ACTION_LOCK:
            return L"Lock";
        case ACTION_QUICK_SETTINGS:
            return L"Quick settings";
        case ACTION_NOTIFICATIONS:
            return L"Notifications and calendar";
        case ACTION_KEYBOARD:
            return L"Touch keyboard";
        case ACTION_TOGGLE_MUTE:
            return L"Mute";
        case ACTION_TOGGLE_WIFI:
            return L"Wi-Fi";
        case ACTION_TOGGLE_BLUETOOTH:
            return L"Bluetooth";
        case ACTION_VPN:
            return L"VPN";
        case ACTION_CAST:
            return L"Cast";
        case ACTION_ENERGY_SAVER:
            return L"Energy saver";
        case ACTION_NIGHT_LIGHT:
            return L"Night light";
        case ACTION_SETTINGS:
            return L"Settings";
        case ACTION_TASK_MANAGER:
            return L"Task Manager";
        case ACTION_AIRPLANE:
            return L"Airplane mode";
        case ACTION_HOTSPOT:
            return L"Mobile hotspot";
        case ACTION_PROJECT:
            return L"Project";
        case ACTION_ACCESSIBILITY:
            return L"Accessibility";
        case ACTION_LIVE_CAPTIONS:
            return L"Live captions";
        case ACTION_NEARBY_SHARING:
            return L"Nearby sharing";
        case ACTION_PAGE_WIFI:
            return L"Wi-Fi networks";
        case ACTION_PAGE_BLUETOOTH:
            return L"Bluetooth devices";
        case ACTION_PAGE_SOUND:
            return L"Sound settings";
        case ACTION_SHOW_DESKTOP:
            return L"Show desktop";
    }
    return L"";
}

}  // namespace shared

using namespace shared;

////////////////////////////////////////////////////////////////////////////////
// The Explorer part: hides the taskbar, keeps the list of tray icons, passes
// clicks on to their apps and performs the actions the Start menu part asks
// for. Everything but the reading of the tray data runs on one thread.

namespace explorer {

// The data the taskbar gets from Shell_NotifyIcon (with 32-bit handles, from
// 32 and 64-bit apps), as WM_COPYDATA with dwData 1.
#pragma pack(push, 4)
struct NotifyIconData32 {
    DWORD cbSize;
    DWORD hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    DWORD hIcon;
    WCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    WCHAR szInfo[256];
    UINT uVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};
struct TrayNotifyData {
    DWORD signature;
    DWORD message;
    NotifyIconData32 nid;
};
#pragma pack(pop)
constexpr DWORD TRAY_SIGNATURE = 0x34753423;
constexpr UINT VERSION_UNKNOWN = 0xFFFFFFFF;

struct TrayIcon {
    UINT key;
    HWND owner;
    UINT id;
    GUID guid;
    bool hasGuid;
    UINT callback;
    UINT version;
    HICON icon;  // a copy the mod owns
    bool hidden;
    WCHAR tip[128];
};

constexpr UINT WM_APP_CHANGED = WM_APP + 1;
// The pointer came to another screen: its place, x and y.
constexpr UINT WM_APP_POINTER = WM_APP + 3;
// The keys for the pointer to a screen were pressed: the screen's number,
// or SCREEN_NEXT or SCREEN_BEFORE.
constexpr WPARAM SCREEN_NEXT = 100, SCREEN_BEFORE = 101;
constexpr UINT WM_APP_SCREEN_KEY = WM_APP + 4;
// The second click of a double click on a tray icon was made.
constexpr UINT WM_APP_TRAY_DOUBLE = WM_APP + 5;
// From the keyboard hook: Enter was held with a number. wParam: the number
// of the screen; lParam: the window that was in use.
constexpr UINT WM_APP_WINDOW_KEY = WM_APP + 6;
constexpr UINT_PTR TIMER_TICK = 1, TIMER_PUSH = 2, TIMER_READD = 3, TIMER_STATE = 4;
constexpr UINT_PTR TIMER_CLICK = 5, TIMER_MENU = 7, TIMER_NATIVE = 8, TIMER_DESKTOP = 9;
constexpr UINT_PTR TIMER_WIN_X = 10, TIMER_KEYBOARD = 11, TIMER_SCREENS = 12;
constexpr UINT_PTR TIMER_TASK_VIEW = 13, TIMER_JUMP = 15;

HANDLE g_thread;
DWORD g_threadId;
std::atomic<HWND> g_proxy;
std::atomic<HWND> g_client;
// The number the Start menu part's messages must carry (see TOKEN_MAGIC).
std::atomic<UINT32> g_token;
// A value with the number, for the messages Explorer posts to itself.
WPARAM Signed(WPARAM value) {
    return (WPARAM)g_token.load() << 32 | (UINT32)value;
}
// Whether a message carries the number. Gives the value without it.
bool FromStartMenu(WPARAM wp, UINT32* value) {
    UINT32 token = g_token;
    *value = (UINT32)wp;
    return token && (UINT32)(wp >> 32) == token;
}
std::mutex g_lock;
std::vector<TrayIcon> g_icons;  // under g_lock
UINT g_nextKey = 1;             // under g_lock

// Used by the thread only.
HWND g_taskbar;
std::vector<HWND> g_subclassed;
bool g_hidden, g_readdAsked;
// Read by the threads of the hooks as well.
std::atomic<bool> g_startVisible;
// This Explorer has the taskbar: with folder windows in a process of their
// own there is more than one, and only this one watches the keyboard and the
// mouse.
std::atomic<bool> g_isShell;
// Whether a taskbar that something wants to show stays hidden.
std::atomic<bool> g_keepHidden;

// The Win+X menu is the taskbar's, and Windows doesn't show it while the
// taskbar is hidden. A cloaked taskbar cloaks its menu too. So for the menu,
// the taskbar is shown and not cloaked, in its place (the menu is placed and
// sized by it), but with an empty shape: none of it is drawn and nothing
// clicks it, until the menu closes. The menu stays where Windows puts it.
//
// The taskbar hides itself by sliding off the screen, and slides back in for
// the menu; the menu, placed by the taskbar, would move with it. So it is
// held where it is when it is in view, from the start, and put back after.
struct {
    bool active;
    bool pressed;  // Win+X was pressed for the taskbar
    DWORD since;   // when it was pressed, or is to be
    HWND menu;
    DWORD goneSince;  // when the menu was last seen (0: not gone)
    bool shaped;      // the taskbar has the empty shape
    HRGN ownShape;    // the shape it had before, if any
    RECT home;        // where the taskbar was
} g_winX;
// While set, the taskbar is held at g_winXHold.
std::atomic<bool> g_winXHoldOn;
POINT g_winXHold;
// The keys the mod presses itself for Win+X, which aren't taken again.
constexpr ULONG_PTR WIN_X_MARK = 0x53484258;

////////////////////////////////////////////////////////////////////////////////
// Tray icons.

// Called on the taskbar's thread, while the app that sent the data waits.
void OnTrayNotify(const TrayNotifyData& data) {
    const NotifyIconData32& nid = data.nid;
    HWND owner = (HWND)(ULONG_PTR)nid.hWnd;
    bool hasGuid = (nid.uFlags & NIF_GUID) != 0;
    bool changed = false;
    HWND askAgain = nullptr;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        auto it = std::find_if(g_icons.begin(), g_icons.end(), [&](const TrayIcon& icon) {
            if (hasGuid && icon.hasGuid)
                return IsEqualGUID(icon.guid, nid.guidItem) != 0;
            return icon.owner == owner && icon.id == nid.uID;
        });
        switch (data.message) {
            case NIM_ADD:
            case NIM_MODIFY: {
                if (it == g_icons.end()) {
                    if (!owner || !IsWindow(owner) || g_icons.size() >= 256)
                        break;
                    TrayIcon icon{};
                    icon.key = g_nextKey++;
                    icon.owner = owner;
                    icon.id = nid.uID;
                    icon.version = VERSION_UNKNOWN;
                    g_icons.push_back(icon);
                    it = g_icons.end() - 1;
                    // An icon that was added before the mod started is first
                    // seen when it changes. Its app is asked to add it again,
                    // which also tells the form its messages take (the
                    // version). The message that goes to all windows doesn't
                    // reach a window that isn't a top-level one.
                    if (data.message == NIM_MODIFY)
                        askAgain = owner;
                }
                if (hasGuid) {
                    it->hasGuid = true;
                    it->guid = nid.guidItem;
                }
                if (owner && IsWindow(owner))
                    it->owner = owner;
                if (nid.uFlags & NIF_MESSAGE)
                    it->callback = nid.uCallbackMessage;
                if ((nid.uFlags & NIF_ICON) && nid.hIcon) {
                    // The app may destroy its handle right after: a copy.
                    if (HICON copy = CopyIcon((HICON)(LONG_PTR)(LONG)nid.hIcon)) {
                        if (it->icon)
                            DestroyIcon(it->icon);
                        it->icon = copy;
                    }
                }
                if (nid.uFlags & NIF_TIP) {
                    memcpy(it->tip, nid.szTip, sizeof(it->tip));
                    it->tip[127] = 0;
                }
                if ((nid.uFlags & NIF_STATE) && (nid.dwStateMask & NIS_HIDDEN))
                    it->hidden = (nid.dwState & NIS_HIDDEN) != 0;
                changed = true;
                break;
            }
            case NIM_DELETE:
                if (it != g_icons.end()) {
                    if (it->icon)
                        DestroyIcon(it->icon);
                    g_icons.erase(it);
                    changed = true;
                }
                break;
            case NIM_SETVERSION:
                if (it != g_icons.end())
                    it->version = nid.uVersion;
                break;
        }
    }
    if (askAgain)
        PostMessage(askAgain, RegisterWindowMessage(L"TaskbarCreated"), 0, 0);
    if (changed && g_proxy)
        PostMessage(g_proxy, WM_APP_CHANGED, 0, 0);
}

void RenderIcon(HICON icon, BYTE* out) {
    memset(out, 0, ICON_PX * ICON_PX * 4);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = ICON_PX;
    bi.bmiHeader.biHeight = -ICON_PX;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP bmp = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (bmp && bits) {
        HGDIOBJ old = SelectObject(dc, bmp);
        DrawIconEx(dc, 0, 0, icon, ICON_PX, ICON_PX, 0, nullptr, DI_NORMAL);
        GdiFlush();
        memcpy(out, bits, ICON_PX * ICON_PX * 4);
        SelectObject(dc, old);
        // An icon without an alpha channel leaves the alpha at 0: what was
        // drawn is opaque then.
        bool anyAlpha = false;
        for (int i = 3; i < ICON_PX * ICON_PX * 4 && !anyAlpha; i += 4)
            anyAlpha = out[i] != 0;
        for (int i = 0; !anyAlpha && i < ICON_PX * ICON_PX * 4; i += 4)
            if (out[i] || out[i + 1] || out[i + 2])
                out[i + 3] = 255;
    }
    if (bmp)
        DeleteObject(bmp);
    if (dc)
        DeleteDC(dc);
}

// Sends the icons to the Start menu part.
void Push() {
    HWND client = g_client;
    if (!client)
        return;
    if (!IsWindow(client)) {
        g_client = nullptr;
        return;
    }
    std::vector<WireIcon> wire;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        // Icons whose window is gone: the app closed without removing them.
        for (auto it = g_icons.begin(); it != g_icons.end();) {
            if (IsWindow(it->owner)) {
                ++it;
                continue;
            }
            if (it->icon)
                DestroyIcon(it->icon);
            it = g_icons.erase(it);
        }
        for (const TrayIcon& icon : g_icons) {
            if (icon.hidden || !icon.icon)
                continue;
            // The icons Explorer keeps itself, for the volume, the battery
            // and the network. They aren't shown on the Windows 11 taskbar
            // either, and do nothing when clicked. Its Bluetooth icon works.
            DWORD ownerPid = 0;
            WCHAR cls[64] = L"";
            GetWindowThreadProcessId(icon.owner, &ownerPid);
            GetClassName(icon.owner, cls, 64);
            if (ownerPid == GetCurrentProcessId() && !wcsstr(cls, L"Bluetooth"))
                continue;
            wire.emplace_back();
            WireIcon& w = wire.back();
            w.key = icon.key;
            memcpy(w.tip, icon.tip, sizeof(w.tip));
            RenderIcon(icon.icon, w.px);
        }
    }
    static WireIcon none;
    COPYDATASTRUCT cds{};
    cds.dwData = ICONS_MAGIC;
    cds.cbData = (DWORD)(wire.size() * sizeof(WireIcon));
    cds.lpData = wire.empty() ? &none : wire.data();
    DWORD_PTR result = 0;
    SendMessageTimeout(client, WM_COPYDATA, (WPARAM)g_proxy.load(), (LPARAM)&cds, SMTO_ABORTIFHUNG,
                       1000, &result);
}

////////////////////////////////////////////////////////////////////////////////
// The open windows, for the row that stands in for the taskbar buttons.

std::vector<HWND> g_taskOrder;
size_t g_taskSignature;

// The windows the taskbar has a button for.
bool IsTaskWindow(HWND hwnd) {
    if (!IsWindowVisible(hwnd) || !GetWindowTextLength(hwnd))
        return false;
    DWORD cloaked = 0;
    DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    LONG_PTR ex = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    if (cloaked || (ex & WS_EX_NOACTIVATE))
        return false;
    if (!(ex & WS_EX_APPWINDOW) && ((ex & WS_EX_TOOLWINDOW) || GetWindow(hwnd, GW_OWNER)))
        return false;
    WCHAR cls[64] = L"";
    GetClassName(hwnd, cls, 64);
    static const WCHAR* const shell[] = {
        L"Progman",
        L"WorkerW",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow",
        L"ControlCenterWindow",
        L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland",
    };
    for (const WCHAR* name : shell)
        if (!lstrcmpW(cls, name))
            return false;
    return true;
}

const std::wstring& TaskAppId(HWND hwnd);
void ForgetTaskAppId(HWND hwnd);

// The picture of an app from the Store (such as Settings), whose window is a
// frame of another process and has no icon of the app. The app's picture, not
// its "icon", which is that of a plain file for some programs that ask. The
// picture has an empty border around the logo: cut off, so that the logo is
// as large as the icons of the other windows.
HICON MakeStoreAppIcon(const std::wstring& appId) {
    if (appId.empty())
        return nullptr;
    std::wstring name = L"shell:AppsFolder\\" + appId;
    winrt::com_ptr<IShellItemImageFactory> factory;
    HBITMAP picture = nullptr;
    if (FAILED(SHCreateItemFromParsingName(name.c_str(), nullptr,
                                           __uuidof(IShellItemImageFactory),
                                           factory.put_void())) ||
        !factory || FAILED(factory->GetImage({96, 96}, SIIGBF_RESIZETOFIT, &picture)) || !picture)
        return nullptr;
    HICON icon = nullptr;
    BITMAP info{};
    if (GetObject(picture, sizeof(info), &info) && info.bmWidth > 0 && info.bmHeight > 0) {
        int w = info.bmWidth, h = info.bmHeight;
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        std::vector<DWORD> pixels((size_t)w * h);
        HDC dc = GetDC(nullptr);
        bool read = GetDIBits(dc, picture, 0, h, pixels.data(), &bi, DIB_RGB_COLORS) == h;
        // The part that isn't transparent, in a square around it.
        int left = w, top = h, right = -1, bottom = -1;
        for (int y = 0; read && y < h; y++)
            for (int x = 0; x < w; x++)
                if ((pixels[(size_t)y * w + x] >> 24) > 16) {
                    left = std::min(left, x);
                    right = std::max(right, x);
                    top = std::min(top, y);
                    bottom = std::max(bottom, y);
                }
        if (right >= left && bottom >= top) {
            int bw = right - left + 1, bh = bottom - top + 1, side = std::max(bw, bh);
            bi.bmiHeader.biWidth = side;
            bi.bmiHeader.biHeight = -side;
            void* bits = nullptr;
            HBITMAP color = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
            HBITMAP mask = CreateBitmap(side, side, 1, 1, nullptr);
            if (color && bits && mask) {
                auto* out = (DWORD*)bits;
                memset(out, 0, (size_t)side * side * 4);
                int dx = (side - bw) / 2, dy = (side - bh) / 2;
                for (int y = 0; y < bh; y++)
                    for (int x = 0; x < bw; x++) {
                        // An icon's colors aren't multiplied by its alpha,
                        // as the picture's are.
                        DWORD p = pixels[(size_t)(top + y) * w + left + x], a = p >> 24;
                        if (a && a < 255) {
                            DWORD r = std::min<DWORD>(255, ((p >> 16) & 255) * 255 / a);
                            DWORD g = std::min<DWORD>(255, ((p >> 8) & 255) * 255 / a);
                            DWORD b = std::min<DWORD>(255, (p & 255) * 255 / a);
                            p = (a << 24) | (r << 16) | (g << 8) | b;
                        }
                        out[(size_t)(dy + y) * side + dx + x] = p;
                    }
                ICONINFO ii{};
                ii.fIcon = TRUE;
                ii.hbmColor = color;
                ii.hbmMask = mask;
                icon = CreateIconIndirect(&ii);
            }
            if (color)
                DeleteObject(color);
            if (mask)
                DeleteObject(mask);
        }
        ReleaseDC(nullptr, dc);
    }
    DeleteObject(picture);
    return icon;
}

// Kept for each window while it is there. A picture that wasn't found (the
// app is still starting) is looked for again after a moment.
struct StoreAppIcon {
    HWND hwnd;
    HICON icon;
    DWORD tried;
};
std::vector<StoreAppIcon> g_storeIcons;

void FreeStoreIcons() {
    for (StoreAppIcon& known : g_storeIcons)
        if (known.icon)
            DestroyIcon(known.icon);
    g_storeIcons.clear();
}

HICON StoreIcon(HWND hwnd) {
    for (auto it = g_storeIcons.begin(); it != g_storeIcons.end();) {
        if (IsWindow(it->hwnd)) {
            ++it;
            continue;
        }
        if (it->icon)
            DestroyIcon(it->icon);
        it = g_storeIcons.erase(it);
    }
    DWORD now = GetTickCount();
    for (StoreAppIcon& known : g_storeIcons) {
        if (known.hwnd != hwnd)
            continue;
        if (!known.icon && now - known.tried > 3000) {
            // The app may not have been in its frame yet when it was asked.
            ForgetTaskAppId(hwnd);
            known.icon = MakeStoreAppIcon(TaskAppId(hwnd));
            known.tried = now;
        }
        return known.icon;
    }
    g_storeIcons.push_back({hwnd, MakeStoreAppIcon(TaskAppId(hwnd)), now});
    return g_storeIcons.back().icon;
}

HICON TaskIcon(HWND hwnd) {
    DWORD_PTR icon = 0;
    WCHAR cls[32] = L"";
    GetClassName(hwnd, cls, 32);
    if (!lstrcmpW(cls, L"ApplicationFrameWindow"))
        icon = (DWORD_PTR)StoreIcon(hwnd);
    // A window that is busy for a moment doesn't answer in time: the icon it
    // gave before is kept, so that its button doesn't change back and forth.
    static std::vector<std::pair<HWND, HICON>> answered;
    std::erase_if(answered, [](const auto& entry) { return !IsWindow(entry.first); });
    bool busy = false;
    if (!icon)
        busy = !SendMessageTimeout(hwnd, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 30, &icon);
    if (!icon && !busy)
        SendMessageTimeout(hwnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG, 30, &icon);
    auto last = std::find_if(answered.begin(), answered.end(),
                             [hwnd](const auto& entry) { return entry.first == hwnd; });
    if (busy && last != answered.end())
        return last->second;
    if (!icon)
        icon = GetClassLongPtr(hwnd, GCLP_HICON);
    if (!icon)
        icon = GetClassLongPtr(hwnd, GCLP_HICONSM);
    if (!busy) {
        if (last != answered.end())
            last->second = (HICON)icon;
        else
            answered.emplace_back(hwnd, (HICON)icon);
    }
    return (HICON)icon;
}

BOOL CALLBACK TaskEnumProc(HWND hwnd, LPARAM lp) {
    if (IsTaskWindow(hwnd))
        ((std::vector<HWND>*)lp)->push_back(hwnd);
    return TRUE;
}

// Sends the open windows to the Start menu part when they changed. They keep
// the order in which they were first seen, like the buttons of the taskbar.
// The apps pinned to the taskbar, as Explorer keeps them in the registry: a
// list of shell items, shortcuts and apps from the Store alike. Each entry
// is a byte, the size of the item, and the item; a byte 0xFF ends the list.
struct PinnedApp {
    std::vector<BYTE> item;
    std::wstring appId, name;
    HICON icon;
};
std::vector<PinnedApp> g_pinned;
std::vector<BYTE> g_pinnedData;

std::wstring ExeOf(HWND hwnd);
std::wstring AppIdOf(HWND hwnd, const std::wstring& exe);
std::wstring AppIdOfItem(PCIDLIST_ABSOLUTE item);

void LoadPinned() {
    std::vector<BYTE> data(65536);
    DWORD size = (DWORD)data.size();
    if (RegGetValue(HKEY_CURRENT_USER,
                    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband",
                    L"Favorites", RRF_RT_REG_BINARY, nullptr, data.data(), &size) != ERROR_SUCCESS)
        size = 0;
    data.resize(size);
    // Read again only when the list changed.
    if (data == g_pinnedData)
        return;
    g_pinnedData = data;
    for (PinnedApp& app : g_pinned)
        if (app.icon)
            DestroyIcon(app.icon);
    g_pinned.clear();
    for (DWORD pos = 0; pos + 5 <= size && data[pos] != 0xFF && g_pinned.size() < 40;) {
        DWORD cb = 0;
        memcpy(&cb, data.data() + pos + 1, 4);
        if (cb < 4 || cb > size || pos + 5 + cb > size)
            break;
        PinnedApp app{};
        app.item.assign(data.begin() + pos + 5, data.begin() + pos + 5 + cb);
        // In case the item isn't ended as it should be.
        app.item.push_back(0);
        app.item.push_back(0);
        pos += 5 + cb;
        // Its parts, each with its size, end with an empty one: all of it
        // inside what was read.
        bool sound = false;
        for (size_t at = 0; at + 2 <= app.item.size();) {
            USHORT part = 0;
            memcpy(&part, app.item.data() + at, 2);
            if (!part) {
                sound = true;
                break;
            }
            if (part < 2)
                break;
            at += part;
        }
        if (!sound)
            continue;
        auto item = (PCIDLIST_ABSOLUTE)app.item.data();
        PWSTR name = nullptr;
        if (SUCCEEDED(SHGetNameFromIDList(item, SIGDN_NORMALDISPLAY, &name)) && name) {
            app.name = name;
            CoTaskMemFree(name);
        }
        app.appId = AppIdOfItem(item);
        SHFILEINFO info{};
        if (SHGetFileInfo((LPCWSTR)item, 0, &info, sizeof(info),
                          SHGFI_PIDL | SHGFI_ICON | SHGFI_LARGEICON))
            app.icon = info.hIcon;
        if (app.icon)
            g_pinned.push_back(std::move(app));
    }
}

// The ID of a window's app, by which it is matched with a pinned app. Asked
// once for each window.
std::vector<std::pair<HWND, std::wstring>> g_taskAppIds;

void ForgetTaskAppId(HWND hwnd) {
    std::erase_if(g_taskAppIds, [hwnd](const auto& entry) { return entry.first == hwnd; });
}

const std::wstring& TaskAppId(HWND hwnd) {
    auto& known = g_taskAppIds;
    std::erase_if(known, [](const auto& entry) { return !IsWindow(entry.first); });
    for (const auto& entry : known)
        if (entry.first == hwnd)
            return entry.second;
    known.emplace_back(hwnd, AppIdOf(hwnd, ExeOf(hwnd)));
    return known.back().second;
}


////////////////////////////////////////////////////////////////////////////////
// Windows back on their screen. When a screen is disconnected, Windows moves
// its windows to a screen that is left, and they stay there when the screen
// is connected again. Here the screen of each window is remembered, and the
// window is moved back when that screen is there again.

// A screen as it is now. Its id is the path of its monitor device, which is
// the same when the screen is connected again; its name (\\.\DISPLAY5) and
// its handle are not.
struct ScreenNow {
    std::wstring id;
    HMONITOR monitor;
    RECT rect, work;
};

BOOL CALLBACK ScreenNowProc(HMONITOR monitor, HDC, LPRECT, LPARAM lp) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(monitor, &info))
        ((std::vector<ScreenNow>*)lp)
            ->push_back({info.szDevice, monitor, info.rcMonitor, info.rcWork});
    return TRUE;
}

// The screens with their names, as they were at the last look, and with
// their ids: the ids are asked for only when something changed.
[[clang::no_destroy]] std::vector<ScreenNow> g_screensNamed, g_screensNow;

const std::vector<ScreenNow>& ScreensNow() {
    std::vector<ScreenNow> named;
    EnumDisplayMonitors(nullptr, nullptr, ScreenNowProc, (LPARAM)&named);
    bool same = named.size() == g_screensNamed.size();
    for (size_t i = 0; same && i < named.size(); i++)
        same = named[i].id == g_screensNamed[i].id &&
               named[i].monitor == g_screensNamed[i].monitor &&
               EqualRect(&named[i].rect, &g_screensNamed[i].rect) &&
               EqualRect(&named[i].work, &g_screensNamed[i].work);
    if (same)
        return g_screensNow;
    g_screensNamed = named;
    std::vector<std::wstring> ids;
    std::vector<std::wstring> names = ScreenOrder(&ids);
    for (ScreenNow& screen : named)
        for (size_t i = 0; i < names.size() && i < ids.size(); i++)
            if (names[i] == screen.id && !ids[i].empty()) {
                screen.id = ids[i];
                break;
            }
    g_screensNow = std::move(named);
    return g_screensNow;
}

struct WindowHome {
    HWND hwnd;
    std::wstring screen;  // the id of its screen
    std::wstring seen;    // another screen it was seen on at the last look
    RECT screenRect;      // where its screen was
    RECT normal;          // its place when not maximized, from the screen's corner
    bool maximized;
};
[[clang::no_destroy]] std::vector<WindowHome> g_homes;
// The ids of the screens at the last look, and before they changed.
[[clang::no_destroy]] std::vector<std::wstring> g_homeScreens, g_homeScreensBefore;
// The screens changed: Windows is moving windows and putting the screens in
// their places. Nothing is noted or moved until that is over.
bool g_homeChanged;
DWORD g_homeChangedAt;
constexpr DWORD HOME_SETTLE_MS = 2500;

// Screen coordinates from those of a window's placement, which leave out a
// taskbar at the top or the left of the main screen.
POINT PlacementOrigin() {
    RECT area{};
    SystemParametersInfo(SPI_GETWORKAREA, 0, &area, 0);
    return {area.left, area.top};
}

// The screen a window is on (a minimized one: the screen it comes back to),
// its place when not maximized, and whether it is maximized or comes back so.
const ScreenNow* WindowPlace(HWND hwnd, const std::vector<ScreenNow>& screens, RECT* normal,
                             bool* maximized) {
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (!GetWindowPlacement(hwnd, &placement))
        return nullptr;
    POINT origin = PlacementOrigin();
    *normal = placement.rcNormalPosition;
    OffsetRect(normal, origin.x, origin.y);
    bool minimized = placement.showCmd == SW_SHOWMINIMIZED;
    *maximized = minimized ? (placement.flags & WPF_RESTORETOMAXIMIZED) != 0
                           : placement.showCmd == SW_SHOWMAXIMIZED;
    // A window snapped to a side has another place than the one it goes
    // back to: the place it is in counts.
    if (placement.showCmd == SW_SHOWNORMAL)
        GetWindowRect(hwnd, normal);
    HMONITOR monitor = minimized ? MonitorFromRect(normal, MONITOR_DEFAULTTONEAREST)
                                 : MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    for (const ScreenNow& screen : screens)
        if (screen.monitor == monitor)
            return &screen;
    return nullptr;
}

// Moves a window to its screen: maximized there, or to the place it had.
void MoveHome(const WindowHome& home, const ScreenNow& to, bool maximize) {
    HWND hwnd = home.hwnd;
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    // An app that doesn't answer would keep Explorer waiting.
    if (IsHungAppWindow(hwnd) || !GetWindowPlacement(hwnd, &placement))
        return;
    int width = std::min<int>(home.normal.right - home.normal.left, to.work.right - to.work.left);
    int height = std::min<int>(home.normal.bottom - home.normal.top, to.work.bottom - to.work.top);
    int x = std::clamp<int>(to.rect.left + home.normal.left, to.work.left, to.work.right - width);
    int y = std::clamp<int>(to.rect.top + home.normal.top, to.work.top, to.work.bottom - height);
    POINT origin = PlacementOrigin();
    placement.rcNormalPosition = {x - origin.x, y - origin.y, x - origin.x + width,
                                  y - origin.y + height};
    placement.flags = 0;
    if (placement.showCmd == SW_SHOWMINIMIZED) {
        // It stays minimized, and comes back on its screen.
        placement.showCmd = SW_SHOWMINNOACTIVE;
        if (maximize)
            placement.flags = WPF_RESTORETOMAXIMIZED;
        SetWindowPlacement(hwnd, &placement);
        return;
    }
    // The window is there at once: it isn't shown shrinking on one screen
    // and growing on the other.
    NoWindowAnimation still;
    // A maximized window is taken off the screen it is on first: it would
    // stay there. One that is maximized again fills the other screen for
    // that step already, so it isn't seen small in between, and the app
    // draws it at nearly its last size at once.
    if (placement.showCmd == SW_SHOWMAXIMIZED) {
        RECT normal = placement.rcNormalPosition;
        if (maximize)
            placement.rcNormalPosition = {to.work.left - origin.x, to.work.top - origin.y,
                                          to.work.right - origin.x, to.work.bottom - origin.y};
        placement.showCmd = SW_SHOWNOACTIVATE;
        SetWindowPlacement(hwnd, &placement);
        placement.rcNormalPosition = normal;
    }
    placement.showCmd = maximize ? SW_SHOWMAXIMIZED : SW_SHOWNOACTIVATE;
    SetWindowPlacement(hwnd, &placement);
}

// The window in use to the screen with this number, maximized there, for
// Enter with a number. Not a window the taskbar has no button for, and not
// to a screen nobody can see.
void WindowToScreen(HWND hwnd, int number) {
    SlowStep slow(L"sending a window to a screen");
    auto numbered = Screens();
    if (number < 1 || number > (int)numbered.size() || !IsWindow(hwnd) || !IsTaskWindow(hwnd) ||
        unseen::Is(numbered[number - 1].second))
        return;
    const std::vector<ScreenNow>& screens = ScreensNow();
    const ScreenNow* to = nullptr;
    for (const ScreenNow& screen : screens)
        if (screen.monitor == numbered[number - 1].second)
            to = &screen;
    RECT normal;
    bool maximized;
    const ScreenNow* from = WindowPlace(hwnd, screens, &normal, &maximized);
    if (!to || !from || (from == to && maximized && !IsIconic(hwnd)))
        return;
    WindowHome home{};
    home.hwnd = hwnd;
    home.normal = normal;
    OffsetRect(&home.normal, -from->rect.left, -from->rect.top);
    MoveHome(home, *to, true);
}

// After the screens changed: the windows whose screen is there again go
// back to it.
// DeskCast, an app that shows the desktop on other devices through screens
// of the Virtual Display Driver, puts the windows of those screens away when
// a device disconnects, and brings them back itself, each where it was.
// While it runs, the windows of its screens are left to it: moved by both, a
// window would come back maximized where DeskCast had it at its own size,
// and one that its user took to the main screen meanwhile would be sent
// back. It is running while the event it makes at its start is there.
bool DeskCastRuns() {
    HANDLE running = OpenEventW(SYNCHRONIZE, FALSE, L"DeskCast.Host.SingleInstance");
    if (running)
        CloseHandle(running);
    return running != nullptr;
}

// A screen of the Virtual Display Driver, by the name its monitor has in
// the path of its device.
bool IsDriverScreen(const std::wstring& id) {
    return StrStrIW(id.c_str(), L"MTT1337") != nullptr;
}

void RestoreHomes(const std::vector<ScreenNow>& screens, int mode) {
    HWND active = GetForegroundWindow();
    bool moved = false;
    bool deskCast = DeskCastRuns();
    for (WindowHome& home : g_homes) {
        if (!IsWindow(home.hwnd) || (deskCast && IsDriverScreen(home.screen)))
            continue;
        // Only a screen that was away: a window of a screen that stayed is
        // where its user put it.
        if (std::find(g_homeScreensBefore.begin(), g_homeScreensBefore.end(), home.screen) !=
            g_homeScreensBefore.end())
            continue;
        const ScreenNow* to = nullptr;
        for (const ScreenNow& screen : screens)
            if (screen.id == home.screen)
                to = &screen;
        // A screen with another id in the very place of the window's screen
        // is taken for it.
        if (!to)
            for (const ScreenNow& screen : screens)
                if (EqualRect(&screen.rect, &home.screenRect) &&
                    !(deskCast && IsDriverScreen(screen.id)) &&
                    std::find(g_homeScreensBefore.begin(), g_homeScreensBefore.end(),
                              screen.id) == g_homeScreensBefore.end()) {
                    to = &screen;
                    home.screen = screen.id;
                }
        RECT normal;
        bool maximized;
        const ScreenNow* now = to ? WindowPlace(home.hwnd, screens, &normal, &maximized) : nullptr;
        if (!now || now->monitor == to->monitor)
            continue;
        MoveHome(home, *to, mode == RESTORE_MAXIMIZED || home.maximized);
        moved = true;
    }
    // The window that was used stays the one that is used.
    if (moved && active && GetForegroundWindow() != active)
        SetForegroundWindow(active);
}

// Called now and then with the screens and the windows of the apps.
void KeepWindowHomes(const std::vector<ScreenNow>& screens, const std::vector<HWND>& windows,
                     DWORD now, int mode) {
    std::vector<std::wstring> ids;
    for (const ScreenNow& screen : screens)
        ids.push_back(screen.id);
    std::sort(ids.begin(), ids.end());
    if (ids != g_homeScreens) {
        // Several changes in a row count from the screens before the first.
        if (!g_homeChanged)
            g_homeScreensBefore = g_homeScreens;
        g_homeChanged = !g_homeScreens.empty();
        g_homeChangedAt = now;
        g_homeScreens = ids;
    }
    if (g_homeChanged) {
        if (now - g_homeChangedAt < HOME_SETTLE_MS)
            return;
        g_homeChanged = false;
        RestoreHomes(screens, mode);
    }
    std::erase_if(g_homes, [](const WindowHome& home) { return !IsWindow(home.hwnd); });
    for (HWND hwnd : windows) {
        RECT normal;
        bool maximized;
        const ScreenNow* screen = WindowPlace(hwnd, screens, &normal, &maximized);
        if (!screen)
            continue;
        OffsetRect(&normal, -screen->rect.left, -screen->rect.top);
        auto home = std::find_if(g_homes.begin(), g_homes.end(),
                                 [&](const WindowHome& h) { return h.hwnd == hwnd; });
        if (home == g_homes.end()) {
            g_homes.push_back({hwnd, screen->id, L"", screen->rect, normal, maximized});
            continue;
        }
        if (home->screen != screen->id) {
            // Its screen is away: the window is where Windows put it, and
            // goes back.
            if (!std::binary_search(ids.begin(), ids.end(), home->screen))
                continue;
            // On another screen while its own is there: it was moved, which
            // counts once it is seen there a second time (Windows may be
            // moving it off a screen that is about to go).
            if (home->seen != screen->id) {
                home->seen = screen->id;
                continue;
            }
        }
        home->screen = screen->id;
        home->seen.clear();
        home->screenRect = screen->rect;
        home->normal = normal;
        home->maximized = maximized;
    }
}

void ForgetWindowHomes() {
    g_homes.clear();
    g_homeScreens.clear();
    g_homeScreensBefore.clear();
    g_homeChanged = false;
}

void SendTasks(bool always) {
    HWND client = g_client;
    if (!client || !IsWindow(client))
        return;
    std::vector<HWND> now;
    if (settings.taskRow)
        EnumWindows(TaskEnumProc, (LPARAM)&now);
    // The number of the screen a window is on. A minimized window counts for
    // the screen it comes back to.
    std::vector<std::pair<int, HMONITOR>> screens;
    if (settings.taskScreen)
        screens = Screens();
    auto screenOf = [&](HWND hwnd) -> UINT32 {
        if (screens.size() < 2)
            return 0;
        WINDOWPLACEMENT placement{sizeof(placement)};
        HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        if (IsIconic(hwnd) && GetWindowPlacement(hwnd, &placement))
            monitor = MonitorFromRect(&placement.rcNormalPosition, MONITOR_DEFAULTTONEAREST);
        for (size_t i = 0; i < screens.size(); i++)
            if (screens[i].second == monitor)
                return (UINT32)i + 1;
        return 0;
    };
    std::erase_if(g_taskOrder, [&](HWND hwnd) {
        return std::find(now.begin(), now.end(), hwnd) == now.end();
    });
    // The newest window is the first in the list of Windows: added last.
    for (auto it = now.rbegin(); it != now.rend(); ++it)
        if (std::find(g_taskOrder.begin(), g_taskOrder.end(), *it) == g_taskOrder.end())
            g_taskOrder.push_back(*it);

    // The window that was used last: the first one in the order of Windows
    // that isn't minimized. One that stays above the others is the first
    // there whether it was used or not, so it counts only if it is alone.
    HWND active = nullptr, above = nullptr;
    for (HWND hwnd : now) {
        if (IsIconic(hwnd))
            continue;
        if (!(GetWindowLongPtr(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            active = hwnd;
            break;
        }
        if (!above)
            above = hwnd;
    }
    if (!active)
        active = above;

    struct Task {
        HWND hwnd;
        HICON icon;
        bool active;
        WCHAR title[128];
        UINT32 pinnedKey;  // for a pinned app without a window
        UINT32 screen;
    };
    std::vector<Task> tasks;
    size_t signature = 1469598103934665603ull;
    auto mix = [&](size_t value) { signature = (signature ^ value) * 1099511628211ull; };
    auto addWindow = [&](HWND hwnd) {
        if (tasks.size() >= 64)
            return;
        Task task{};
        task.hwnd = hwnd;
        task.icon = TaskIcon(hwnd);
        task.active = hwnd == active;
        task.screen = screenOf(hwnd);
        GetWindowText(hwnd, task.title, 128);
        mix((size_t)hwnd);
        mix(task.active);
        mix(task.screen);
        mix((size_t)task.icon);
        for (const WCHAR* c = task.title; *c; c++)
            mix(*c);
        tasks.push_back(task);
    };
    // As on the taskbar: the pinned apps first, in their order. One that has
    // windows open is shown by those; one that has none by its own icon.
    if (settings.taskRow) {
        LoadPinned();
        std::vector<std::wstring> ids;
        for (HWND hwnd : g_taskOrder)
            ids.push_back(TaskAppId(hwnd));
        std::vector<bool> used(g_taskOrder.size(), false);
        for (size_t p = 0; p < g_pinned.size(); p++) {
            bool running = false;
            for (size_t i = 0; i < g_taskOrder.size(); i++)
                if (!used[i] && !g_pinned[p].appId.empty() &&
                    !lstrcmpiW(ids[i].c_str(), g_pinned[p].appId.c_str())) {
                    used[i] = true;
                    running = true;
                    addWindow(g_taskOrder[i]);
                }
            if (running || tasks.size() >= 64)
                continue;
            Task task{};
            task.icon = g_pinned[p].icon;
            task.pinnedKey = PINNED_KEY | (UINT32)p;
            lstrcpynW(task.title, g_pinned[p].name.c_str(), 128);
            mix(task.pinnedKey);
            mix((size_t)task.icon);
            tasks.push_back(task);
        }
        for (size_t i = 0; i < g_taskOrder.size(); i++)
            if (!used[i])
                addWindow(g_taskOrder[i]);
    }
    // The numbers tell the windows of the screens apart: with all windows on
    // one screen (also when another screen is there, but empty) they say
    // nothing, and are left out.
    UINT32 firstScreen = 0;
    bool severalScreens = false;
    for (const Task& task : tasks)
        if (task.screen) {
            severalScreens |= firstScreen && task.screen != firstScreen;
            firstScreen = task.screen;
        }
    if (!severalScreens)
        for (Task& task : tasks)
            task.screen = 0;
    mix(severalScreens);
    if (!always && signature == g_taskSignature)
        return;
    g_taskSignature = signature;

    std::vector<WireIcon> wire(tasks.size());
    for (size_t i = 0; i < tasks.size(); i++) {
        wire[i].key =
            tasks[i].pinnedKey ? tasks[i].pinnedKey : (UINT32)(ULONG_PTR)tasks[i].hwnd;
        wire[i].flags = tasks[i].pinnedKey ? ICON_PINNED : tasks[i].active ? ICON_ACTIVE : 0;
        wire[i].flags |= tasks[i].screen << ICON_SCREEN_SHIFT;
        memcpy(wire[i].tip, tasks[i].title, sizeof(wire[i].tip));
        if (tasks[i].icon)
            RenderIcon(tasks[i].icon, wire[i].px);
    }
    static WireIcon none;
    COPYDATASTRUCT cds{};
    cds.dwData = TASKS_MAGIC;
    cds.cbData = (DWORD)(wire.size() * sizeof(WireIcon));
    cds.lpData = wire.empty() ? &none : wire.data();
    DWORD_PTR result = 0;
    SendMessageTimeout(client, WM_COPYDATA, (WPARAM)g_proxy.load(), (LPARAM)&cds, SMTO_ABORTIFHUNG,
                       1000, &result);
}

////////////////////////////////////////////////////////////////////////////////
// Closing the Start menu, and the keyboard.

// The Start menu as Explorer runs it: the launcher of the shell. Dismissing it
// there is what a second press of the Windows key does, and it doesn't depend
// on which window has the keyboard. The interface isn't a documented one. It
// is asked for by its ID, which Windows changes when the interface changes:
// on a version without it nothing is called.
const CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
const GUID SID_ImmersiveLauncher = {
    0x6F86E01C, 0xC649, 0x4D61, {0xBE, 0x23, 0xF1, 0x32, 0x2D, 0xDE, 0xCA, 0x9D}};
const IID IID_ImmersiveLauncher = {
    0xD8D60399, 0xA0F1, 0xF987, {0x55, 0x51, 0x32, 0x1F, 0xD1, 0xB4, 0x98, 0x64}};
struct ImmersiveLauncher : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE ShowStartView(int method, int flags) = 0;
    virtual HRESULT STDMETHODCALLTYPE Dismiss(int method) = 0;
    virtual HRESULT STDMETHODCALLTYPE DismissToLastDesktopApplication(int method) = 0;
    virtual HRESULT STDMETHODCALLTYPE DismissSynchronouslyWithoutTransition() = 0;
    virtual HRESULT STDMETHODCALLTYPE IsVisible(BOOL* visible) = 0;
};

void CloseStartMenu(bool open = false) {
    winrt::com_ptr<IServiceProvider> shell;
    winrt::com_ptr<ImmersiveLauncher> launcher;
    if (SUCCEEDED(CoCreateInstance(CLSID_ImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
                                   __uuidof(IServiceProvider), shell.put_void())) &&
        shell)
        shell->QueryService(SID_ImmersiveLauncher, IID_ImmersiveLauncher, launcher.put_void());
    BOOL visible = FALSE;
    if (launcher && SUCCEEDED(launcher->IsVisible(&visible))) {
        // 1: as with the Windows key.
        if (open) {
            if (!visible)
                launcher->ShowStartView(1, 0);
        } else if (visible && FAILED(launcher->Dismiss(1))) {
            Wh_Log(L"The Start menu wasn't dismissed");
        }
        return;
    }
    // Without the launcher: the message of the Start button, which opens and
    // closes the Start menu in turn. Only while the Start menu is known to be
    // open, and not twice in a row.
    static DWORD lastTime;
    DWORD now = GetTickCount();
    if (open == g_startVisible || !g_taskbar || now - lastTime < 700)
        return;
    Wh_Log(L"The launcher isn't available: the Start button's message is sent");
    lastTime = now;
    PostMessage(g_taskbar, WM_SYSCOMMAND, SC_TASKLIST, 0);
}

// What the mod did last, kept in its storage: read when something doesn't
// work as it should.
void Note(PCWSTR name, int value) {
    Wh_SetIntValue(name, value);
}

// Windows lets a process give the keyboard to a window, or allow another
// process to take it, when it sent the last input: an empty input makes
// Explorer that process.
void TakeInputRights() {
    INPUT in{};
    in.type = INPUT_MOUSE;
    SendInput(1, &in, sizeof(in));
}

// Lets any app take the keyboard for a moment, for the window or the menu it
// shows about a click.
//
// While the Start menu is open, it has the keyboard, and it allowed Explorer
// to take it when it sent the click. Explorer passes that on. It must not
// send an input first: Windows takes such a permission back at the next
// input, and an app that isn't allowed shows no menu at all (apps made with
// Electron give up when they don't get the keyboard). Only when Explorer has
// nothing to pass on, the empty input is tried.
int AllowApps() {
    if (AllowSetForegroundWindow(ASFW_ANY))
        return 1;
    TakeInputRights();
    return AllowSetForegroundWindow(ASFW_ANY) ? 2 : 0;
}

// Gives the keyboard to a window, in the same order.
void Activate(HWND hwnd) {
    SetForegroundWindow(hwnd);
    if (GetForegroundWindow() == hwnd)
        return;
    TakeInputRights();
    SetForegroundWindow(hwnd);
    if (GetForegroundWindow() != hwnd)
        SwitchToThisWindow(hwnd, TRUE);
}

// Alt closes the Start menu. The Start menu is above every other window and
// closes only when another window gets the keyboard, which a window switcher
// that replaces Alt+Tab doesn't take. The keyboard is watched while the Start
// menu is open, and only then, on a thread of its own, so that a key press
// never waits for the work of the other thread.
//
// Alt closes it when it is followed by another key (Alt+Tab: before the
// switcher shows), when it is held for a moment, and when it is let go alone.
// Together with Ctrl or Shift it is part of something else and closes nothing:
// AltGr, which types characters, and the keys that change the keyboard layout.
constexpr UINT WM_KEY_WATCH = WM_APP + 2;
constexpr UINT ALT_HOLD_MS = 250;
HANDLE g_keyThread;
DWORD g_keyThreadId;
// Used by the keyboard thread only.
bool g_altDown, g_altSettled;
UINT_PTR g_altTimer;

void StopAltTimer() {
    if (g_altTimer)
        KillTimer(nullptr, g_altTimer);
    g_altTimer = 0;
}

// How many screens can be seen (0: not looked up yet), for the keys: looked
// up now and then by the Explorer thread, not while a key waits.
std::atomic<int> g_seenScreens;

// The backtick key, by its place on the keyboard (left of 1), so it is the
// same key with every layout; Q and W likewise.
constexpr DWORD TICK_SCAN = 0x29, Q_SCAN = 0x10, W_SCAN = 0x11;
// The mark of the keys this part types itself, which its hook lets through.
constexpr ULONG_PTR POINTER_KEY_MARK = 0x53485054;
// The backtick key while it is down, its press kept from the apps: nothing
// came of it yet, it moved the pointer, or it was typed after all.
enum { TICK_UP, TICK_HELD, TICK_MOVED, TICK_TYPED };
int g_tick;
// The key whose press moved the pointer: its repeats and its release go with
// the press.
DWORD g_pointerKeyTaken;

// Types the backtick key that was kept back, and after it the key that was
// pressed with it, so that the two stay in their order.
void TypeTick(const KBDLLHOOKSTRUCT* then) {
    INPUT in[3]{};
    UINT n = 0;
    for (DWORD up : {(DWORD)0, (DWORD)KEYEVENTF_KEYUP}) {
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wScan = TICK_SCAN;
        in[n].ki.dwFlags = KEYEVENTF_SCANCODE | up;
        in[n].ki.dwExtraInfo = POINTER_KEY_MARK;
        n++;
    }
    if (then) {
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wVk = (WORD)then->vkCode;
        in[n].ki.wScan = (WORD)then->scanCode;
        in[n].ki.dwFlags = then->flags & LLKHF_EXTENDED ? KEYEVENTF_EXTENDEDKEY : 0;
        in[n].ki.dwExtraInfo = POINTER_KEY_MARK;
        n++;
    }
    SendInput(n, in, sizeof(INPUT));
}

// The keys that put the pointer on a screen: the backtick key held with a
// number, or with W or Q. True: the key is not passed on.
bool PointerKey(const KBDLLHOOKSTRUCT* info, bool down) {
    DWORD vk = info->vkCode;
    if (info->dwExtraInfo == POINTER_KEY_MARK)
        return false;
    if (g_pointerKeyTaken && vk == g_pointerKeyTaken) {
        if (!down)
            g_pointerKeyTaken = 0;
        return true;
    }
    auto held = [](int key) { return GetAsyncKeyState(key) < 0; };
    bool plain = !(info->flags & LLKHF_EXTENDED);
    int screens = GetSystemMetrics(SM_CMONITORS), seen = g_seenScreens;
    if (!seen)
        seen = screens;
    if (info->scanCode == TICK_SCAN && plain) {
        if (g_tick != TICK_UP) {
            // Its repeats, and its release: after a press alone it is typed.
            if (!down) {
                if (g_tick == TICK_HELD)
                    TypeTick(nullptr);
                g_tick = TICK_UP;
            }
            return true;
        }
        // With another key held it is the app's key.
        if (!down || seen < 2 || held(VK_CONTROL) || held(VK_SHIFT) || held(VK_MENU) ||
            held(VK_LWIN) || held(VK_RWIN))
            return false;
        g_tick = TICK_HELD;
        return true;
    }
    if (!down || (g_tick != TICK_HELD && g_tick != TICK_MOVED))
        return false;
    WPARAM screen = vk >= '1' && vk <= '9' && (int)(vk - '0') <= screens ? vk - '0'
                    : info->scanCode == W_SCAN && plain                  ? SCREEN_NEXT
                    : info->scanCode == Q_SCAN && plain                  ? SCREEN_BEFORE
                                                                         : 0;
    if (screen) {
        g_tick = TICK_MOVED;
        g_pointerKeyTaken = vk;
        if (HWND proxy = g_proxy)
            PostMessage(proxy, WM_APP_SCREEN_KEY, screen, GetTickCount());
        return true;
    }
    // Another key before the backtick key came to anything: the key is typed
    // first, as it was pressed first.
    if (g_tick == TICK_HELD) {
        g_tick = TICK_TYPED;
        TypeTick(info);
        return true;
    }
    return false;
}

// Enter while it is down: its press kept from the apps and nothing came of
// it yet, a number was pressed with it, or it was passed on.
enum { ENTER_UP, ENTER_HELD, ENTER_USED, ENTER_PASSED };
int g_enter;
bool g_enterExtended;
// The number keys that were taken with it, until they are let go.
bool g_enterNumber[256];

// Types the Enter that was kept back: its press, with its release or with
// the key that was pressed after it, so that the two stay in their order.
void TypeEnter(bool release, const KBDLLHOOKSTRUCT* then) {
    INPUT in[2]{};
    UINT n = 1;
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = VK_RETURN;
    in[0].ki.wScan = 0x1C;
    in[0].ki.dwFlags = g_enterExtended ? KEYEVENTF_EXTENDEDKEY : 0;
    in[0].ki.dwExtraInfo = POINTER_KEY_MARK;
    if (release) {
        in[n] = in[0];
        in[n].ki.dwFlags |= KEYEVENTF_KEYUP;
        n++;
    } else if (then) {
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wVk = (WORD)then->vkCode;
        in[n].ki.wScan = (WORD)then->scanCode;
        in[n].ki.dwFlags = then->flags & LLKHF_EXTENDED ? KEYEVENTF_EXTENDEDKEY : 0;
        in[n].ki.dwExtraInfo = POINTER_KEY_MARK;
        n++;
    }
    SendInput(n, in, sizeof(INPUT));
}

// Enter held with a number: the window in use goes to that screen. Only the
// keys of the keyboard count, not those typed by programs. True: the key is
// not passed on.
bool WindowKey(const KBDLLHOOKSTRUCT* info, bool down) {
    DWORD vk = info->vkCode;
    if (info->dwExtraInfo == POINTER_KEY_MARK || (info->flags & LLKHF_INJECTED) || vk > 255)
        return false;
    auto held = [](int key) { return GetAsyncKeyState(key) < 0; };
    int screens = GetSystemMetrics(SM_CMONITORS), seen = g_seenScreens;
    if (!seen)
        seen = screens;
    if (vk == VK_RETURN) {
        if (!down) {
            int was = g_enter;
            g_enter = ENTER_UP;
            // After a press alone it is typed.
            if (was == ENTER_HELD)
                TypeEnter(true, nullptr);
            return was == ENTER_HELD || was == ENTER_USED;
        }
        if (g_enter == ENTER_USED)
            return true;
        if (g_enter == ENTER_HELD) {
            // Held alone, it repeats: from here on it is the app's key.
            g_enter = ENTER_PASSED;
            return false;
        }
        // With another key held it is the app's key.
        if (g_enter == ENTER_UP && seen >= 2 && g_tick == TICK_UP && !held(VK_CONTROL) &&
            !held(VK_SHIFT) && !held(VK_MENU) && !held(VK_LWIN) && !held(VK_RWIN)) {
            g_enter = ENTER_HELD;
            g_enterExtended = (info->flags & LLKHF_EXTENDED) != 0;
            return true;
        }
        g_enter = ENTER_PASSED;
        return false;
    }
    int number = vk >= '1' && vk <= '9'                   ? vk - '0'
                 : vk >= VK_NUMPAD1 && vk <= VK_NUMPAD9 ? vk - VK_NUMPAD0
                                                        : 0;
    if (number && !down) {
        bool taken = g_enterNumber[vk];
        g_enterNumber[vk] = false;
        return taken;
    }
    if (number && g_enterNumber[vk])
        return true;  // its repeats
    if (!down || (g_enter != ENTER_HELD && g_enter != ENTER_USED))
        return false;
    if (number && number <= screens) {
        g_enter = ENTER_USED;
        g_enterNumber[vk] = true;
        if (HWND proxy = g_proxy)
            PostMessage(proxy, WM_APP_WINDOW_KEY, number, (LPARAM)GetForegroundWindow());
        return true;
    }
    // Another key before Enter came to anything: Enter is typed first, as
    // it was pressed first.
    if (g_enter == ENTER_HELD) {
        g_enter = ENTER_PASSED;
        TypeEnter(false, info);
        return true;
    }
    return false;
}

// This press of Alt is dealt with: it closes the Start menu, or it doesn't.
void SettleAlt(bool close) {
    g_altSettled = true;
    StopAltTimer();
    if (close)
        if (HWND proxy = g_proxy)
            PostMessage(proxy, g_msgAction, Signed(ACTION_CLOSE_START), 0);
}

// Alt is watched while the Start menu is open; Win+X while the taskbar is
// hidden.
std::atomic<bool> g_altWatch;

// The key taken with Win: Win+X for the hidden taskbar's menu, Win+Q to
// restart an app. And whether the release of a click in the corner is taken.
// Forgotten when a hook is set anew: its release may have been missed.
DWORD g_keyTaken;
bool g_swallowUp;
// Until this time (0: not) a move of the mouse that ends outside this screen
// is dropped: the pointer was just put in its middle. Windows carries out a
// move it was already working on after that, from where the pointer was
// before, which takes the pointer back. Moves on the screen go on as they
// are.
std::atomic<DWORD> g_holdMovesUntil;
std::atomic<LONG> g_holdLeft, g_holdTop, g_holdRight, g_holdBottom;
// A click on a tray icon in the Start menu closes the Start menu. Until this
// time (0: no such click), a second click at the same place is the second
// click of a double click on the icon, whatever is at that place by then.
std::atomic<DWORD> g_trayClickUntil;
std::atomic<LONG> g_trayClickX, g_trayClickY;
// That second click was made, and the double click isn't passed on yet.
std::atomic<bool> g_trayDouble;

LRESULT CALLBACK KeyHookProc(int code, WPARAM wp, LPARAM lp) {
    DWORD& taken = g_keyTaken;
    if (code == HC_ACTION) {
        const auto* info = (const KBDLLHOOKSTRUCT*)lp;
        bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
        DWORD vk = info->vkCode;
        if ((vk == 'X' || vk == 'Q') && info->dwExtraInfo != WIN_X_MARK) {
            // Its release, and its repeats while held, go with the press.
            if (taken == vk) {
                if (!down)
                    taken = 0;
                return 1;
            }
            bool win = GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0;
            bool other = GetAsyncKeyState(VK_CONTROL) < 0 || GetAsyncKeyState(VK_SHIFT) < 0 ||
                         GetAsyncKeyState(VK_MENU) < 0;
            bool wanted = vk == 'X' ? g_keepHidden.load() : settings.restartOnWinQ.load();
            if (down && win && !other && wanted) {
                taken = vk;
                if (HWND proxy = g_proxy)
                    PostMessage(proxy, g_msgAction,
                                Signed(vk == 'X' ? ACTION_WIN_X : ACTION_RESTART_APP), 0);
                return 1;
            }
        }
    }
    if (!settings.windowKeys)
        g_enter = ENTER_UP;
    else if (code == HC_ACTION &&
             WindowKey((const KBDLLHOOKSTRUCT*)lp, wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN))
        return 1;
    int keys = settings.pointerKeys;
    if (keys != KEYS_TICK)
        g_tick = TICK_UP;
    if (code == HC_ACTION && keys &&
        PointerKey((const KBDLLHOOKSTRUCT*)lp, wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN))
        return 1;
    if (code == HC_ACTION && settings.closeOnAlt && g_altWatch) {
        DWORD vk = ((const KBDLLHOOKSTRUCT*)lp)->vkCode;
        bool press = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
        bool alt = vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU;
        bool modifier = vk == VK_SHIFT || vk == VK_LSHIFT || vk == VK_RSHIFT ||
                        vk == VK_CONTROL || vk == VK_LCONTROL || vk == VK_RCONTROL;
        if (alt && press) {
            if (!g_altDown) {
                g_altDown = true;
                g_altSettled = false;
                if (GetAsyncKeyState(VK_CONTROL) < 0 || GetAsyncKeyState(VK_SHIFT) < 0)
                    SettleAlt(false);
                else
                    g_altTimer = SetTimer(nullptr, 0, ALT_HOLD_MS, nullptr);
            }
        } else if (alt) {
            if (g_altDown && !g_altSettled)
                SettleAlt(true);
            g_altDown = false;
            StopAltTimer();
        } else if (press && g_altDown && !g_altSettled) {
            SettleAlt(!modifier);
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

// A triple click of the left button opens the Start menu, which has no button
// to click without a taskbar. Three presses, each within the time and the
// distance of a double click from the one before.
// Alt let the pointer pass the edge of its screen. A press of Alt alone opens
// the menu of the window in use when the key is let go: a key that does
// nothing (0xE8 is unassigned) is pressed with it, so it wasn't alone.
void AltPassedEdge() {
    INPUT none[2]{};
    for (int i = 0; i < 2; i++) {
        none[i].type = INPUT_KEYBOARD;
        none[i].ki.wVk = 0xE8;
        none[i].ki.dwFlags = i ? KEYEVENTF_KEYUP : 0;
        none[i].ki.dwExtraInfo = POINTER_KEY_MARK;
    }
    SendInput(2, none, sizeof(INPUT));
}

// The pointer kept on its screen: a move of the mouse that would take it from
// where it is now to another screen ends at the edge instead. True, with
// the place at the edge: the move is not passed on.
bool StaysOnScreen(const MSLLHOOKSTRUCT* info, POINT now, POINT* to) {
    // Not held back: the pointer moved by a program (the keys of this mod
    // among them), and by touch or a pen, which Windows marks this way.
    if (info->flags & (LLMHF_INJECTED | LLMHF_LOWER_IL_INJECTED))
        return false;
    if ((info->dwExtraInfo & 0xFFFFFF00) == 0xFF515700)
        return false;
    // The screen the pointer is on, looked up again only when the move
    // leaves it.
    static RECT screen;
    if (PtInRect(&screen, now) && PtInRect(&screen, info->pt))
        return false;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetSystemMetrics(SM_CMONITORS) < 2 ||
        !GetMonitorInfo(MonitorFromPoint(now, MONITOR_DEFAULTTONEAREST), &mi))
        return false;
    screen = mi.rcMonitor;
    if (PtInRect(&screen, info->pt))
        return false;
    // With a button held something is dragged, maybe to the other screen.
    if (GetAsyncKeyState(VK_LBUTTON) < 0 || GetAsyncKeyState(VK_RBUTTON) < 0 ||
        GetAsyncKeyState(VK_MBUTTON) < 0)
        return false;
    // With Alt held it passes, if that is chosen.
    if (settings.pointerStays == STAYS_ALT && GetAsyncKeyState(VK_MENU) < 0) {
        AltPassedEdge();
        return false;
    }
    to->x = std::clamp(info->pt.x, screen.left, screen.right - 1);
    to->y = std::clamp(info->pt.y, screen.top, screen.bottom - 1);
    return true;
}

LRESULT CALLBACK MouseHookProc(int code, WPARAM wp, LPARAM lp) {
    static DWORD lastTime;
    static POINT lastPoint;
    static int count;
    bool& swallowUp = g_swallowUp;
    // A click with the pointer pushed into the bottom right corner of a
    // screen opens the Start menu. The click is for that only: it and its
    // release aren't passed on. Not while the Start menu is open, where a
    // click outside of it closes it.
    if (code == HC_ACTION && wp == WM_LBUTTONUP && swallowUp) {
        swallowUp = false;
        return 1;
    }
    // The second click of a double click on a tray icon: for the icon's app,
    // not for what is under the pointer now.
    if (code == HC_ACTION && wp == WM_LBUTTONDOWN) {
        const auto* info = (const MSLLHOOKSTRUCT*)lp;
        DWORD until = g_trayClickUntil.exchange(0);
        if (until && (int)(until - info->time) > 0 &&
            abs(info->pt.x - g_trayClickX) <= 2 * GetSystemMetrics(SM_CXDOUBLECLK) &&
            abs(info->pt.y - g_trayClickY) <= 2 * GetSystemMetrics(SM_CYDOUBLECLK)) {
            g_trayDouble = true;
            if (HWND proxy = g_proxy)
                PostMessage(proxy, WM_APP_TRAY_DOUBLE, 0, 0);
            swallowUp = true;
            count = 0;
            return 1;
        }
    }
    if (code == HC_ACTION && wp == WM_MOUSEMOVE) {
        const auto* info = (const MSLLHOOKSTRUCT*)lp;
        DWORD until = g_holdMovesUntil;
        if (until && !(info->flags & (LLMHF_INJECTED | LLMHF_LOWER_IL_INJECTED))) {
            RECT screen{g_holdLeft, g_holdTop, g_holdRight, g_holdBottom};
            if ((int)(until - GetTickCount()) <= 0)
                g_holdMovesUntil.compare_exchange_strong(until, 0);
            else if (!PtInRect(&screen, info->pt))
                return 1;
        }
    }
    if (code == HC_ACTION && wp == WM_MOUSEMOVE && settings.pointerStays != STAYS_OFF) {
        POINT now, to;
        if (GetCursorPos(&now) && StaysOnScreen((const MSLLHOOKSTRUCT*)lp, now, &to)) {
            // Along the edge the pointer still moves.
            if (to.x != now.x || to.y != now.y)
                SetCursorPos(to.x, to.y);
            return 1;
        }
    }
    // For the light on the screen with the pointer and the Start menu that
    // opens there: the Explorer thread is told when the pointer comes to
    // another screen.
    if (code == HC_ACTION && wp == WM_MOUSEMOVE &&
        (settings.pointerLight || settings.startOnPointerScreen)) {
        static RECT screen;
        const auto* info = (const MSLLHOOKSTRUCT*)lp;
        if (!PtInRect(&screen, info->pt)) {
            RECT before = screen;
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfo(MonitorFromPoint(info->pt, MONITOR_DEFAULTTONEAREST), &mi))
                screen = mi.rcMonitor;
            if (!EqualRect(&before, &screen))
                if (HWND proxy = g_proxy)
                    PostMessage(proxy, WM_APP_POINTER, Signed(info->pt.x), info->pt.y);
        }
    }
    if (code == HC_ACTION && wp == WM_LBUTTONDOWN && settings.cornerClick && !g_startVisible) {
        const auto* info = (const MSLLHOOKSTRUCT*)lp;
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfo(MonitorFromPoint(info->pt, MONITOR_DEFAULTTONEAREST), &mi) &&
            info->pt.x >= mi.rcMonitor.right - 2 && info->pt.y >= mi.rcMonitor.bottom - 2) {
            if (HWND proxy = g_proxy)
                PostMessage(proxy, g_msgAction, Signed(ACTION_OPEN_START), 0);
            swallowUp = true;
            count = 0;
            return 1;
        }
    }
    int mode = settings.tripleClick;
    if (code == HC_ACTION && wp == WM_LBUTTONDOWN && mode) {
        const auto* info = (const MSLLHOOKSTRUCT*)lp;
        bool close = abs(info->pt.x - lastPoint.x) <= GetSystemMetrics(SM_CXDOUBLECLK) &&
                    abs(info->pt.y - lastPoint.y) <= GetSystemMetrics(SM_CYDOUBLECLK);
        count = count && close && info->time - lastTime <= GetDoubleClickTime() ? count + 1 : 1;
        lastTime = info->time;
        lastPoint = info->pt;
        if (count == 3) {
            count = 0;
            bool here = mode == 2;
            if (!here) {
                // The desktop: its window, with or without icons under the
                // pointer.
                WCHAR cls[32] = L"";
                HWND root = GetAncestor(WindowFromPoint(info->pt), GA_ROOT);
                GetClassName(root, cls, 32);
                here = !lstrcmpW(cls, L"Progman") || !lstrcmpW(cls, L"WorkerW");
            }
            if (here)
                if (HWND proxy = g_proxy)
                    PostMessage(proxy, g_msgAction, Signed(ACTION_OPEN_START), 0);
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

DWORD WINAPI KeyThreadProc(LPVOID) {
    HHOOK hook = nullptr, mouseHook = nullptr;
    MSG msg;
    // The mouse is watched only while the option is on; looked at now and
    // then, for a change of the settings.
    UINT_PTR syncTimer = SetTimer(nullptr, 0, 2000, nullptr);
    PostThreadMessage(GetCurrentThreadId(), WM_TIMER, syncTimer, 0);
    // The keyboard is watched while Alt or Win+X is.
    auto syncKeys = [&] {
        bool want = g_isShell && (g_altWatch || settings.hideTaskbar || g_keepHidden ||
                                  settings.restartOnWinQ || settings.pointerKeys ||
                                  settings.windowKeys);
        if (want && !hook) {
            g_altDown = g_altSettled = false;
            g_keyTaken = 0;
            hook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyHookProc, GetModuleHandle(nullptr), 0);
            if (!hook)
                Wh_Log(L"The keyboard isn't watched: %u", GetLastError());
        } else if (!want && hook) {
            UnhookWindowsHookEx(hook);
            hook = nullptr;
            StopAltTimer();
            g_tick = TICK_UP;
            g_pointerKeyTaken = 0;
        }
    };
    // The mouse: for its options, and while the Start menu shows tray icons
    // and for a moment after, for the second click of a double click.
    auto syncMouse = [&] {
        bool want = g_isShell &&
                    (settings.tripleClick != 0 || settings.cornerClick || settings.pointerLight ||
                     settings.startOnPointerScreen || settings.pointerStays != STAYS_OFF ||
                     settings.pointerKeys != KEYS_NONE || settings.pointerFollows ||
                     settings.pointerToStart ||
                     (settings.trayInStart && (g_startVisible || g_trayClickUntil)));
        if (want && !mouseHook) {
            g_swallowUp = false;
            mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseHookProc, GetModuleHandle(nullptr), 0);
        } else if (!want && mouseHook) {
            UnhookWindowsHookEx(mouseHook);
            mouseHook = nullptr;
        }
    };
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == WM_TIMER && msg.wParam == syncTimer) {
            // A click that no second one followed is over.
            DWORD until = g_trayClickUntil;
            if (until && (int)(until - GetTickCount()) <= 0)
                g_trayClickUntil.compare_exchange_strong(until, 0);
            syncMouse();
            syncKeys();
            continue;
        }
        if (!msg.hwnd && msg.message == WM_TIMER && g_altTimer && msg.wParam == g_altTimer) {
            // Alt was held.
            if (g_altDown && !g_altSettled)
                SettleAlt(true);
            StopAltTimer();
            continue;
        }
        if (msg.hwnd || msg.message != WM_KEY_WATCH) {
            DispatchMessage(&msg);
            continue;
        }
        if ((bool)msg.wParam != g_altWatch) {
            g_altWatch = msg.wParam != 0;
            g_altDown = g_altSettled = false;
            StopAltTimer();
        }
        // Sent when the Start menu opens or closes.
        syncMouse();
        syncKeys();
    }
    if (hook)
        UnhookWindowsHookEx(hook);
    if (mouseHook)
        UnhookWindowsHookEx(mouseHook);
    KillTimer(nullptr, syncTimer);
    StopAltTimer();
    return 0;
}

void WatchKeys(bool on) {
    if (g_keyThreadId)
        PostThreadMessage(g_keyThreadId, WM_KEY_WATCH, on, 0);
}

void StopKeyThread() {
    if (!g_keyThread)
        return;
    // Posting fails until the thread has created its message queue.
    while (!PostThreadMessage(g_keyThreadId, WM_QUIT, 0, 0) &&
           WaitForSingleObject(g_keyThread, 10) == WAIT_TIMEOUT) {
    }
    WaitForSingleObject(g_keyThread, INFINITE);
    CloseHandle(g_keyThread);
    g_keyThread = nullptr;
    g_keyThreadId = 0;
}

////////////////////////////////////////////////////////////////////////////////
// Clicks.

// Switches to a window, as its taskbar button does, in the state it had:
// maximized, snapped to a side or free.
//
// A minimized window is restored once, by the switch of Alt+Tab, which puts
// it back as it was. Restored twice, the second restore finds it maximized or
// snapped already and makes it a free window, at the size it had before.
void PointerToWindowScreen(HMONITOR monitor);

void ActivateTask(HWND hwnd) {
    if (!IsWindow(hwnd))
        return;
    // The screen the window is on, or comes back to.
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    bool minimized = IsIconic(hwnd);
    if (minimized && GetWindowPlacement(hwnd, &placement))
        monitor = MonitorFromRect(&placement.rcNormalPosition, MONITOR_DEFAULTTONEAREST);
    if (minimized) {
        AllowApps();
        SwitchToThisWindow(hwnd, TRUE);
    } else {
        Activate(hwnd);
    }
    PointerToWindowScreen(monitor);
}

// A command of the menu of a window in the row.
void TaskCommand(HWND hwnd, int kind) {
    if (!IsWindow(hwnd))
        return;
    switch (kind) {
        case CLICK_TASK_CLOSE:
            // What the Close of the window's own menu sends.
            PostMessage(hwnd, WM_SYSCOMMAND, SC_CLOSE, 0);
            break;
        case CLICK_TASK_MINIMIZE:
            ShowWindowAsync(hwnd, SW_MINIMIZE);
            break;
        case CLICK_TASK_MAXIMIZE:
            ShowWindowAsync(hwnd, IsZoomed(hwnd) && !IsIconic(hwnd) ? SW_RESTORE : SW_MAXIMIZE);
            break;
    }
}

// The messages of a click, as the taskbar sends them to the icon's app: as
// the icon's callback message, in the newer form (version 4, with the place of
// the pointer) or the older one.
void PostForm(const TrayIcon& icon, int kind, bool newer) {
    POINT pt;
    GetCursorPos(&pt);
    auto post = [&](UINT message) {
        BOOL ok;
        if (newer)
            ok = PostMessage(icon.owner, icon.callback, MAKEWPARAM(pt.x, pt.y),
                             MAKELPARAM(message, icon.id));
        else
            ok = PostMessage(icon.owner, icon.callback, icon.id, message);
        if (!ok)
            Wh_Log(L"A tray icon's app didn't take a click: error %u", GetLastError());
    };
    // The taskbar tells the app about the pointer over its icon first. After
    // the button's own messages it sends one more: NIN_SELECT for a click
    // (version 4) and WM_CONTEXTMENU for the menu (from version 3 on); some
    // apps act only on those.
    bool known = icon.version != VERSION_UNKNOWN;
    post(WM_MOUSEMOVE);
    switch (kind) {
        case CLICK_LEFT:
            post(WM_LBUTTONDOWN);
            post(WM_LBUTTONUP);
            if (newer || (known && icon.version >= 3))
                post(NIN_SELECT);
            break;
        case CLICK_MIDDLE:
            post(WM_MBUTTONDOWN);
            post(WM_MBUTTONUP);
            break;
        case CLICK_RIGHT:
            post(WM_RBUTTONDOWN);
            post(WM_RBUTTONUP);
            if (newer || !known || icon.version >= 3)
                post(WM_CONTEXTMENU);
            break;
        case CLICK_DOUBLE:
            post(WM_LBUTTONDBLCLK);
            post(WM_LBUTTONUP);
            break;
    }
}

// A window that is a menu or a small panel, not an app's main window.
bool IsPopupLike(HWND hwnd) {
    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
    LONG_PTR ex = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    if ((ex & WS_EX_APPWINDOW) || (style & WS_CAPTION) == WS_CAPTION)
        return false;
    return (ex & (WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0;
}

BOOL CALLBACK VisibleProc(HWND hwnd, LPARAM lp) {
    if (IsWindowVisible(hwnd))
        ((std::vector<HWND>*)lp)->push_back(hwnd);
    return TRUE;
}

// The windows that can be seen now, sorted, to find what shows after a click.
std::vector<HWND> VisibleWindows() {
    std::vector<HWND> all;
    EnumWindows(VisibleProc, (LPARAM)&all);
    // The popup menus of Windows, also where the list above leaves them out.
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowEx(nullptr, hwnd, L"#32768", nullptr)) != nullptr)
        if (IsWindowVisible(hwnd))
            all.push_back(hwnd);
    std::sort(all.begin(), all.end());
    all.erase(std::unique(all.begin(), all.end()), all.end());
    return all;
}

DWORD StartPid() {
    DWORD pid = 0;
    if (HWND client = g_client)
        GetWindowThreadProcessId(client, &pid);
    return pid;
}

// What a window is that showed after a click on a tray icon: a menu (a popup
// menu of Windows, or a small window of that kind; apps show their menu from
// any of their processes), another window of the icon's app, or nothing to
// do with the click.
enum { SHOWN_UNRELATED, SHOWN_WINDOW, SHOWN_MENU };

int KindOfShown(HWND hwnd, DWORD ownerPid) {
    WCHAR cls[48] = L"";
    GetClassName(hwnd, cls, 48);
    if (!lstrcmpW(cls, L"#32768"))
        return SHOWN_MENU;
    if (!lstrcmpW(cls, L"tooltips_class32"))
        return SHOWN_UNRELATED;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    // Not the Start menu's own tooltips and menus.
    if (!pid || pid == StartPid())
        return SHOWN_UNRELATED;
    if (IsPopupLike(hwnd))
        return SHOWN_MENU;
    if (pid != ownerPid)
        return SHOWN_UNRELATED;
    // Of the icon's own app also a window without a title bar that has no
    // button on the taskbar: apps build their menus in more than one way.
    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
    LONG_PTR ex = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    return (style & WS_CAPTION) != WS_CAPTION && !(ex & WS_EX_APPWINDOW) ? SHOWN_MENU
                                                                       : SHOWN_WINDOW;
}

enum { RESPONSE_NONE, RESPONSE_OTHER, RESPONSE_MENU };

// Waits for what an app does about a click: it shows a menu (given back), or
// a window of its own, or takes the keyboard.
int WaitResponse(const std::vector<HWND>& before, HWND foreground, DWORD ownerPid, int ms,
                 std::vector<HWND>* menus) {
    // The windows of the app that could be seen: one of them going away is
    // an answer too (a click that closes the app's panel).
    std::vector<HWND> own;
    for (HWND hwnd : before) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == ownerPid)
            own.push_back(hwnd);
    }
    bool other = false;
    for (int waited = 0; waited <= ms; waited += 15) {
        bool menu = false, window = false;
        for (HWND hwnd : own)
            window = window || !IsWindow(hwnd) || !IsWindowVisible(hwnd);
        for (HWND hwnd : VisibleWindows()) {
            if (std::binary_search(before.begin(), before.end(), hwnd))
                continue;
            int kind = KindOfShown(hwnd, ownerPid);
            if (kind == SHOWN_MENU) {
                menu = true;
                if (menus && std::find(menus->begin(), menus->end(), hwnd) == menus->end())
                    menus->push_back(hwnd);
            } else if (kind == SHOWN_WINDOW) {
                window = true;
            }
        }
        if (menu)
            return RESPONSE_MENU;
        HWND now = GetForegroundWindow();
        DWORD pid = 0;
        GetWindowThreadProcessId(now, &pid);
        if (!other && (window || (now != foreground && pid == ownerPid))) {
            // The app took the keyboard: its menu follows in a moment.
            other = true;
            ms = waited + 300;
        }
        Sleep(15);
    }
    return other ? RESPONSE_OTHER : RESPONSE_NONE;
}

bool FindIcon(UINT key, TrayIcon* out) {
    std::lock_guard<std::mutex> guard(g_lock);
    auto it = std::find_if(g_icons.begin(), g_icons.end(),
                           [&](const TrayIcon& icon) { return icon.key == key; });
    if (it == g_icons.end())
        return false;
    *out = *it;
    return true;
}

// Passes a click on to the icon's app, which may take the keyboard for its
// window or its menu. With wait: what the app did is waited for and told, and
// the menus it showed are given back.
//
// An app tells the taskbar in which form it wants its clicks. For an icon that
// was added before the mod started that isn't known: the newer form is tried
// first, and the older one when the app did nothing about it. What worked is
// kept for the next click. (In the wrong form an app takes the icon's number
// for the place of the pointer, and shows its menu in a corner of the screen.)
int DeliverClick(const TrayIcon& icon, int kind, bool wait, std::vector<HWND>* menus = nullptr) {
    if (!icon.callback || !IsWindow(icon.owner))
        return RESPONSE_NONE;
    DWORD pid = 0;
    GetWindowThreadProcessId(icon.owner, &pid);
    // Any process may take the keyboard for a moment: some apps show their
    // menu from another process than the one that owns the icon.
    Note(L"debugAllow", AllowApps());
    std::vector<HWND> before = VisibleWindows();
    HWND foreground = GetForegroundWindow();
    if (icon.version != VERSION_UNKNOWN) {
        PostForm(icon, kind, icon.version >= 4);
        return wait ? WaitResponse(before, foreground, pid, 600, menus) : RESPONSE_OTHER;
    }
    UINT learned = 4;
    PostForm(icon, kind, true);
    int response = WaitResponse(before, foreground, pid, 300, menus);
    if (response == RESPONSE_NONE) {
        learned = 0;
        PostForm(icon, kind, false);
        response = WaitResponse(before, foreground, pid, wait ? 600 : 300, menus);
    }
    if (response != RESPONSE_NONE) {
        std::lock_guard<std::mutex> guard(g_lock);
        for (TrayIcon& other : g_icons)
            if (other.key == icon.key && other.version == VERSION_UNKNOWN)
                other.version = learned;
    }
    return response;
}

// A click that is passed on as it is: on a window of the row, or on a tray
// icon, whose app may take the keyboard.
void Click(UINT key, int kind) {
    if (kind >= CLICK_TASK) {
        // A pinned app that isn't running: started.
        if (key & PINNED_KEY) {
            size_t index = key & ~PINNED_KEY;
            if (kind == CLICK_TASK && index < g_pinned.size()) {
                SHELLEXECUTEINFO info{};
                info.cbSize = sizeof(info);
                info.fMask = SEE_MASK_IDLIST | SEE_MASK_FLAG_NO_UI;
                info.lpIDList = g_pinned[index].item.data();
                info.nShow = SW_SHOWNORMAL;
                AllowApps();
                ShellExecuteEx(&info);
            }
            return;
        }
        HWND window = (HWND)(LONG_PTR)(LONG)key;
        if (kind == CLICK_TASK)
            ActivateTask(window);
        else
            TaskCommand(window, kind);
        return;
    }
    TrayIcon icon{};
    if (!FindIcon(key, &icon))
        return;
    if (kind != CLICK_LEFT) {
        DeliverClick(icon, kind, false);
        return;
    }
    // The second click of a double click, when it was made meanwhile (the
    // mouse hook saw it), follows the first. With the setting, an app that
    // does nothing about a single click is sent a double click as well: it
    // may be one that opens on a double click only.
    bool fallback = settings.trayDoubleFallback;
    int response = DeliverClick(icon, CLICK_LEFT, fallback);
    if (g_trayDouble.exchange(false) || (fallback && response == RESPONSE_NONE)) {
        // In the form the first click found out, if it wasn't known.
        FindIcon(key, &icon);
        DeliverClick(icon, CLICK_DOUBLE, false);
    }
}

////////////////////////////////////////////////////////////////////////////////
// The menu that is open: of a window of the row, whose items Explorer sends
// to the Start menu part, which shows them as a menu of its own and tells
// which one was chosen; or of a tray icon, which is the app's own menu, moved
// above the Start menu (see "Above the Start menu").

enum { MENU_OF_NOTHING, MENU_OF_TASK, MENU_OF_NATIVE };
enum {
    TASK_ITEM_LINK,
    TASK_ITEM_NEW,
    TASK_ITEM_SWITCH,
    TASK_ITEM_MINIMIZE,
    TASK_ITEM_MAXIMIZE,
    TASK_ITEM_CLOSE,
};
struct TaskItem {
    int what;
    winrt::com_ptr<IShellLinkW> link;
};
struct {
    int kind;
    UINT serial;
    // A window's menu, which the Start menu part shows.
    HWND window;
    std::wstring appId, exe;
    std::vector<TaskItem> items;
    // A tray icon's menu, the app's own, above the Start menu: the app, the
    // windows that could be seen before the click, the ones that were moved
    // up since, when it began, whether one of them was seen, and for how many
    // looks in a row none was.
    DWORD pid;
    std::vector<HWND> before, raised;
    DWORD since;
    bool seen;
    int gone;
} g_menu;
UINT g_menuSerial;

// A message of the popup menu windows of Windows that closes the menu. It
// isn't documented; tools that operate menus for the user use it.
constexpr UINT MENU_CANCELMENUS = 0x01E6;

void LowerBack(HWND hwnd);

// The menu that is shown is over. With cancel, an app's menu that is still
// open is closed.
void EndMenu(bool cancel = true) {
    if (g_proxy) {
        KillTimer(g_proxy, TIMER_MENU);
        KillTimer(g_proxy, TIMER_NATIVE);
    }
    if (cancel && g_menu.kind == MENU_OF_NATIVE) {
        for (HWND hwnd : g_menu.raised) {
            if (!IsWindow(hwnd) || !IsWindowVisible(hwnd))
                continue;
            WCHAR cls[16] = L"";
            GetClassName(hwnd, cls, 16);
            if (!lstrcmpW(cls, L"#32768")) {
                PostMessage(hwnd, MENU_CANCELMENUS, 0, 0);
                continue;
            }
            // A menu the app made itself: Escape, and it is taken off the
            // screen, in case it doesn't notice.
            PostMessage(hwnd, WM_KEYDOWN, VK_ESCAPE, 0x00010001);
            PostMessage(hwnd, WM_KEYUP, VK_ESCAPE, 0xC0010001);
            ShowWindowAsync(hwnd, SW_HIDE);
        }
    }
    // What was moved above the Start menu goes back to where the windows of
    // apps are: an app keeps the window of its menu and uses it again.
    if (g_menu.kind == MENU_OF_NATIVE)
        for (HWND hwnd : g_menu.raised)
            if (IsWindow(hwnd))
                LowerBack(hwnd);
    g_menu.kind = MENU_OF_NOTHING;
    g_menu.window = nullptr;
    g_menu.items.clear();
    g_menu.appId.clear();
    g_menu.exe.clear();
    g_menu.before.clear();
    g_menu.raised.clear();
    g_menu.pid = 0;
    g_menu.seen = false;
    g_menu.gone = 0;
}

bool SendMenu(UINT key, const std::vector<WireMenuItem>& items) {
    HWND client = g_client;
    if (!client || !IsWindow(client) || items.empty())
        return false;
    std::vector<BYTE> data(sizeof(WireMenu) + items.size() * sizeof(WireMenuItem));
    WireMenu head{g_menu.serial, key, (UINT32)items.size()};
    memcpy(data.data(), &head, sizeof(head));
    memcpy(data.data() + sizeof(head), items.data(), items.size() * sizeof(WireMenuItem));
    COPYDATASTRUCT cds{};
    cds.dwData = MENU_MAGIC;
    cds.cbData = (DWORD)data.size();
    cds.lpData = data.data();
    DWORD_PTR result = 0;
    if (!SendMessageTimeout(client, WM_COPYDATA, (WPARAM)g_proxy.load(), (LPARAM)&cds, SMTO_ABORTIFHUNG,
                            1000, &result) ||
        !result)
        return false;
    // A menu nobody answers about isn't kept forever.
    SetTimer(g_proxy, TIMER_MENU, 120000, nullptr);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Above the Start menu. Windows keeps windows in bands, one above the other,
// and the Start menu is in a band above the one of the apps: an app's menu
// can't be seen over it. Explorer is the program that moves windows between
// bands (it moves the taskbar into the band of the Start menu when that
// opens), and the mod runs in Explorer: the menu an app shows for its tray
// icon is moved into a band above the Start menu.
//
// Windows lets a thread of Explorer do that only after the thread enabled it
// with a key Explorer has. The mod learns the key when Explorer uses it, and
// also tries on the taskbar's thread. None of this is documented; when it
// doesn't work, the Start menu is closed before an app shows its menu.

using SetWindowBand_t = BOOL(WINAPI*)(HWND hwnd, HWND insertAfter, DWORD band);
SetWindowBand_t g_setWindowBand;
using EnableIAMAccess_t = LONG_PTR(WINAPI*)(ULONG64 key, ULONG_PTR enable, ULONG_PTR, ULONG_PTR);
EnableIAMAccess_t EnableIAMAccess_Original;
std::atomic<ULONG64> g_iamKey;
bool g_bandBrokenWithKey, g_taskbarRouteBroken;
// The band of the notifications, which show over the Start menu.
constexpr DWORD BAND_ABOVE_START = 4;
constexpr LRESULT BAND_OK = 0x534D4842;

LONG_PTR WINAPI EnableIAMAccess_Hook(ULONG64 key, ULONG_PTR enable, ULONG_PTR c, ULONG_PTR d) {
    if (key && (BOOL)enable == TRUE)
        g_iamKey = key;
    return EnableIAMAccess_Original(key, enable, c, d);
}

// A third way: Explorer moves windows between bands itself at times (the
// taskbar, when the Start menu opens), on a thread that is allowed to. A
// window that couldn't be moved up when it was needed, and is still there (an
// app's own menu window, which the app keeps and shows again), is moved up
// then, and is above the Start menu the next time.
using GetWindowBand_t = BOOL(WINAPI*)(HWND hwnd, DWORD* band);
GetWindowBand_t g_getWindowBand;
SetWindowBand_t SetWindowBand_Original;
std::mutex g_wantLock;
std::vector<HWND> g_wantRaised;  // under g_wantLock

BOOL WINAPI SetWindowBand_Hook(HWND hwnd, HWND insertAfter, DWORD band) {
    BOOL result = SetWindowBand_Original(hwnd, insertAfter, band);
    // Only after a call of Explorer that worked: the mod's own calls come
    // through here too.
    if (!result)
        return result;
    std::vector<HWND> want;
    {
        std::lock_guard<std::mutex> guard(g_wantLock);
        want.swap(g_wantRaised);
    }
    for (HWND other : want)
        if (other != hwnd && IsWindow(other) && !IsHungAppWindow(other))
            SetWindowBand_Original(other, nullptr, BAND_ABOVE_START);
    return result;
}

void InitHooks() {
    if (HMODULE user32 = GetModuleHandle(L"user32.dll")) {
        g_setWindowBand = (SetWindowBand_t)GetProcAddress(user32, "SetWindowBand");
        g_getWindowBand = (GetWindowBand_t)GetProcAddress(user32, "GetWindowBand");
        if (g_setWindowBand)
            Wh_SetFunctionHook((void*)g_setWindowBand, (void*)SetWindowBand_Hook,
                               (void**)&SetWindowBand_Original);
    }
    HMODULE win32u = GetModuleHandle(L"win32u.dll");
    void* enable = win32u ? (void*)GetProcAddress(win32u, "NtUserEnableIAMAccess") : nullptr;
    if (enable)
        Wh_SetFunctionHook(enable, (void*)EnableIAMAccess_Hook,
                           (void**)&EnableIAMAccess_Original);
}

bool BandAvailable() {
    if (!g_setWindowBand)
        return false;
    return (g_iamKey && EnableIAMAccess_Original && !g_bandBrokenWithKey) || !g_taskbarRouteBroken;
}

// The window the taskbar's thread is asked to move: the only one it moves
// (any program can send it the message).
std::atomic<HWND> g_bandTarget;

LRESULT AskTaskbarForBand(HWND hwnd, DWORD band, bool* answered) {
    g_bandTarget = hwnd;
    DWORD_PTR result = 0;
    *answered = SendMessageTimeout(g_taskbar, g_msgBand, (WPARAM)hwnd, band, SMTO_ABORTIFHUNG,
                                   500, &result) != 0;
    g_bandTarget = nullptr;
    return (LRESULT)result;
}

bool RaiseAboveStart(HWND hwnd) {
    if (!g_setWindowBand)
        return false;
    // It is there already: moved up an earlier time.
    DWORD band = 0;
    if (g_getWindowBand && g_getWindowBand(hwnd, &band) && band == BAND_ABOVE_START) {
        Note(L"debugBand", 3);
        return true;
    }
    ULONG64 key = g_iamKey;
    if (key && EnableIAMAccess_Original && !g_bandBrokenWithKey) {
        // Enabled for this thread, and left so: Explorer's own threads are
        // as they were.
        EnableIAMAccess_Original(key, TRUE, 0, 0);
        if (g_setWindowBand(hwnd, nullptr, BAND_ABOVE_START)) {
            Note(L"debugBand", 1);
            return true;
        }
        Note(L"debugBandError", (int)GetLastError());
        // Given up for good only when it is refused for a window that is
        // there, not for one that was closed meanwhile.
        if (IsWindow(hwnd))
            g_bandBrokenWithKey = true;
    }
    if (!g_taskbarRouteBroken && g_taskbar && IsWindow(g_taskbar)) {
        bool answered = false;
        LRESULT result = AskTaskbarForBand(hwnd, BAND_ABOVE_START, &answered);
        if (answered && result == BAND_OK) {
            Note(L"debugBand", 2);
            return true;
        }
        Note(L"debugBandTaskbar", (int)result);
        // Likewise: not for a taskbar that was busy for a moment.
        if (answered && IsWindow(hwnd))
            g_taskbarRouteBroken = true;
    }
    Note(L"debugBand", -1);
    // For the next time, when Explorer is at it (a menu of Windows is gone
    // by then; an app's own menu window usually stays).
    WCHAR cls[16] = L"";
    GetClassName(hwnd, cls, 16);
    if (lstrcmpW(cls, L"#32768")) {
        std::lock_guard<std::mutex> guard(g_wantLock);
        if (g_wantRaised.size() < 16 &&
            std::find(g_wantRaised.begin(), g_wantRaised.end(), hwnd) == g_wantRaised.end())
            g_wantRaised.push_back(hwnd);
    }
    return false;
}

constexpr DWORD BAND_OF_APPS = 1;

void LowerBack(HWND hwnd) {
    DWORD band = 0;
    if (!g_setWindowBand || !g_getWindowBand || !g_getWindowBand(hwnd, &band) ||
        band != BAND_ABOVE_START)
        return;
    ULONG64 key = g_iamKey;
    if (key && EnableIAMAccess_Original) {
        EnableIAMAccess_Original(key, TRUE, 0, 0);
        if (g_setWindowBand(hwnd, nullptr, BAND_OF_APPS))
            return;
    }
    if (g_taskbar && IsWindow(g_taskbar)) {
        bool answered = false;
        AskTaskbarForBand(hwnd, BAND_OF_APPS, &answered);
    }
}

// A right click on a tray icon while the Start menu is open: the same for
// every icon. The app is told about the click and may take the keyboard, as
// with the taskbar, so its menu works as it always does: with the mouse and
// the keys, and it closes when something else is clicked. Whatever menu shows
// then (a popup menu of Windows, or a window the app made, from any of the
// app's processes) is moved above the Start menu, which stays open under it.

void Lift(HWND hwnd) {
    if (g_menu.raised.size() >= 24 ||
        std::find(g_menu.raised.begin(), g_menu.raised.end(), hwnd) != g_menu.raised.end())
        return;
    if (RaiseAboveStart(hwnd)) {
        g_menu.raised.push_back(hwnd);
        g_menu.seen = true;
    }
}

// A window showed while such a menu is open. Its submenus, and a menu that
// comes late, are moved up as well. A small window of another app only in
// the first moment, when it is likely to be the menu.
void NativeMenuShown(HWND hwnd) {
    if (GetAncestor(hwnd, GA_ROOT) != hwnd ||
        std::binary_search(g_menu.before.begin(), g_menu.before.end(), hwnd) ||
        KindOfShown(hwnd, g_menu.pid) != SHOWN_MENU)
        return;
    WCHAR cls[16] = L"";
    GetClassName(hwnd, cls, 16);
    bool menu = !lstrcmpW(cls, L"#32768");
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (g_menu.seen) {
        // After the menu itself only what belongs to it while it is open: a
        // window that what was chosen opens is none of that.
        bool open = false;
        for (HWND raised : g_menu.raised)
            open = open || (IsWindow(raised) && IsWindowVisible(raised));
        if (!open || (!menu && !IsPopupLike(hwnd)))
            return;
    }
    if (menu || pid == g_menu.pid || GetTickCount() - g_menu.since < 1500)
        Lift(hwnd);
}

HWND StartWindow() {
    DWORD startPid = StartPid();
    HWND hwnd = nullptr;
    while (startPid &&
           (hwnd = FindWindowEx(nullptr, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == startPid)
            return hwnd;
    }
    return nullptr;
}

// The menu is gone, or none came. A window that what was chosen opened would
// be behind the Start menu: the Start menu is closed then. Otherwise the
// Start menu gets the keyboard back, unless the user is in it already.
void FinishNative() {
    EndMenu(false);
    if (!g_startVisible)
        return;
    HWND foreground = GetForegroundWindow();
    DWORD pid = 0;
    GetWindowThreadProcessId(foreground, &pid);
    if (pid && pid == StartPid())
        return;
    if (foreground && IsTaskWindow(foreground)) {
        CloseStartMenu();
        return;
    }
    if (HWND start = StartWindow())
        Activate(start);
}

// Looked at ten times a second while the menu is open.
void NativeTick() {
    if (g_menu.kind != MENU_OF_NATIVE) {
        KillTimer(g_proxy, TIMER_NATIVE);
        return;
    }
    for (HWND hwnd : VisibleWindows())
        NativeMenuShown(hwnd);
    for (HWND hwnd : g_menu.raised)
        if (IsWindow(hwnd) && IsWindowVisible(hwnd)) {
            g_menu.gone = 0;
            return;
        }
    // Closed; or none came in the time a slow app takes.
    if (g_menu.seen ? ++g_menu.gone >= 3 : GetTickCount() - g_menu.since > 2500)
        FinishNative();
}

// False when the app did nothing about the click: the caller closes the
// Start menu and has the app told again, which always worked.
bool NativeMenu(const TrayIcon& icon) {
    EndMenu();
    g_menu.kind = MENU_OF_NATIVE;
    g_menu.serial = ++g_menuSerial;
    GetWindowThreadProcessId(icon.owner, &g_menu.pid);
    g_menu.since = GetTickCount();
    g_menu.before = VisibleWindows();
    std::vector<HWND> menus;
    int response = DeliverClick(icon, CLICK_RIGHT, true, &menus);
    for (HWND hwnd : menus)
        Lift(hwnd);
    Note(L"debugResponse", response * 100 + (int)menus.size());
    Note(L"debugTrayMenu", g_menu.seen ? 1 : response == RESPONSE_NONE ? 7 : 8);
    if (!g_menu.seen) {
        if (response == RESPONSE_NONE) {
            EndMenu(false);
            return false;
        }
        // Nothing can be moved up after all, or the app opened a window of
        // its own: whatever it showed is behind the Start menu, which is
        // closed.
        HWND foreground = GetForegroundWindow();
        if (!BandAvailable() || (foreground && IsTaskWindow(foreground))) {
            EndMenu(false);
            CloseStartMenu();
            return true;
        }
    }
    // A menu that comes later is moved up when it shows.
    SetTimer(g_proxy, TIMER_NATIVE, 100, nullptr);
    SetTimer(g_proxy, TIMER_MENU, 120000, nullptr);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// The menu of a window in the row: the tasks of the app's jump list, as the
// taskbar shows them ("New InPrivate window"), and what can be done with the
// window.

const PROPERTYKEY KEY_TITLE = {
    {0xF29F85E0, 0x4FF9, 0x1068, {0xAB, 0x91, 0x08, 0x00, 0x2B, 0x27, 0xB3, 0xD9}}, 2};
const PROPERTYKEY KEY_APP_ID = {
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
const PROPERTYKEY KEY_IS_SEPARATOR = {
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 6};

// What the taskbar asks for the ID of a window's app, by which its jump list
// is kept. Not documented, and asked for by its ID, like the launcher.
const CLSID CLSID_AppResolver = {
    0x660B90C8, 0x73A9, 0x4B58, {0x8C, 0xAE, 0x35, 0x5B, 0x7F, 0x55, 0x34, 0x1B}};
const IID IID_AppResolver = {
    0xDE25675A, 0x72DE, 0x44B4, {0x93, 0x73, 0x05, 0x17, 0x04, 0x50, 0xC1, 0x40}};
struct AppResolver : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcut(IShellItem* item, LPWSTR* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcutObject(IShellLinkW* link,
                                                                IShellItem* item,
                                                                LPWSTR* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForWindow(HWND hwnd, LPWSTR* id,
                                                        BOOL* pinningPrevented,
                                                        BOOL* explicitId,
                                                        BOOL* embeddedShortcutValid) = 0;
};

// The ID of the app a pinned item is for. For an app from the Store the item
// is the app itself, and names it.
std::wstring AppIdOfItem(PCIDLIST_ABSOLUTE item) {
    std::wstring found;
    winrt::com_ptr<AppResolver> resolver;
    winrt::com_ptr<IShellItem> shellItem;
    if (SUCCEEDED(CoCreateInstance(CLSID_AppResolver, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_AppResolver, resolver.put_void())) &&
        resolver &&
        SUCCEEDED(SHCreateItemFromIDList(item, __uuidof(IShellItem), shellItem.put_void()))) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(resolver->GetAppIDForShortcut(shellItem.get(), &id)) && id) {
            found = id;
            CoTaskMemFree(id);
        }
    }
    if (found.empty()) {
        PWSTR name = nullptr;
        if (SUCCEEDED(SHGetNameFromIDList(item, SIGDN_PARENTRELATIVEPARSING, &name)) && name) {
            found = name;
            CoTaskMemFree(name);
        }
    }
    return found;
}

std::wstring ExeOf(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    WCHAR path[MAX_PATH] = L"";
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        DWORD len = MAX_PATH;
        if (!QueryFullProcessImageName(process, 0, path, &len))
            path[0] = 0;
        CloseHandle(process);
    }
    return path;
}

std::wstring AppIdOf(HWND hwnd, const std::wstring& exe) {
    winrt::com_ptr<AppResolver> resolver;
    if (SUCCEEDED(CoCreateInstance(CLSID_AppResolver, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_AppResolver, resolver.put_void())) &&
        resolver) {
        LPWSTR id = nullptr;
        BOOL a = FALSE, b = FALSE, c = FALSE;
        if (SUCCEEDED(resolver->GetAppIDForWindow(hwnd, &id, &a, &b, &c)) && id) {
            std::wstring found = id;
            CoTaskMemFree(id);
            if (!found.empty())
                return found;
        }
    }
    // Without it: the ID the window names itself, the one of a packaged app,
    // or the one Windows makes from the program's path.
    winrt::com_ptr<IPropertyStore> store;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, __uuidof(IPropertyStore), store.put_void())) &&
        store) {
        PROPVARIANT value;
        PropVariantInit(&value);
        std::wstring found;
        if (SUCCEEDED(store->GetValue(KEY_APP_ID, &value)) && value.vt == VT_LPWSTR &&
            value.pwszVal)
            found = value.pwszVal;
        PropVariantClear(&value);
        if (!found.empty())
            return found;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR id[256] = L"";
        UINT32 len = 256;
        LONG result = GetApplicationUserModelId(process, &len, id);
        CloseHandle(process);
        if (result == ERROR_SUCCESS && id[0])
            return id;
    }
    static const GUID folders[] = {
        {0x6D809377, 0x6AF0, 0x444B, {0x89, 0x57, 0xA3, 0x77, 0x3F, 0x02, 0x20, 0x0E}},  // Program Files
        {0x7C5A40EF, 0xA0FB, 0x4BFC, {0x87, 0x4A, 0xC0, 0xF2, 0xE0, 0xB9, 0xFA, 0x8E}},  // (x86)
        {0x1AC14E77, 0x02E7, 0x4E5D, {0xB7, 0x44, 0x2E, 0xB1, 0xAE, 0x51, 0x98, 0xB7}},  // System32
        {0xF38BF404, 0x1D43, 0x42F2, {0x93, 0x05, 0x67, 0xDE, 0x0B, 0x28, 0xFC, 0x23}},  // Windows
    };
    for (const GUID& folder : folders) {
        PWSTR path = nullptr;
        if (FAILED(SHGetKnownFolderPath(folder, 0, nullptr, &path)) || !path)
            continue;
        size_t len = wcslen(path);
        bool inside = len && exe.size() > len + 1 && !_wcsnicmp(exe.c_str(), path, len) &&
                      exe[len] == L'\\';
        CoTaskMemFree(path);
        if (!inside)
            continue;
        WCHAR guid[48] = L"";
        StringFromGUID2(folder, guid, 48);
        return guid + exe.substr(len);
    }
    return exe;
}

// The jump list of an app is kept in a file named by a checksum of its ID
// (CRC-64 of the ID in capitals).
UINT64 AppIdHash(std::wstring id) {
    static UINT64 table[256];
    if (!table[1])
        for (UINT64 i = 0; i < 256; i++) {
            UINT64 c = i;
            for (int bit = 0; bit < 8; bit++)
                c = (c & 1) ? (c >> 1) ^ 0x92C64265D32139A4ull : c >> 1;
            table[i] = c;
        }
    CharUpperBuffW(id.data(), (DWORD)id.size());
    UINT64 crc = ~0ull;
    for (WCHAR ch : id)
        for (BYTE b : {(BYTE)(ch & 0xFF), (BYTE)(ch >> 8)})
            crc = table[(crc ^ b) & 0xFF] ^ (crc >> 8);
    return crc;
}

// The title of a jump list entry; empty for a separator.
std::wstring LinkTitle(IShellLinkW* link, bool* separator) {
    WCHAR text[260] = L"";
    *separator = false;
    winrt::com_ptr<IPropertyStore> store;
    if (SUCCEEDED(link->QueryInterface(__uuidof(IPropertyStore), store.put_void())) && store) {
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(store->GetValue(KEY_IS_SEPARATOR, &value)) && value.vt == VT_BOOL &&
            value.boolVal)
            *separator = true;
        PropVariantClear(&value);
        if (SUCCEEDED(store->GetValue(KEY_TITLE, &value)) && value.vt == VT_LPWSTR &&
            value.pwszVal)
            lstrcpynW(text, value.pwszVal, 260);
        PropVariantClear(&value);
    }
    if (!text[0])
        link->GetDescription(text, 260);
    // "@program.dll,-123": a text of the program, in the language of Windows.
    if (text[0] == L'@') {
        WCHAR loaded[260] = L"";
        if (SUCCEEDED(SHLoadIndirectString(text, loaded, 260, nullptr)) && loaded[0])
            lstrcpynW(text, loaded, 260);
    }
    if (!text[0]) {
        WCHAR path[MAX_PATH] = L"";
        if (SUCCEEDED(link->GetPath(path, MAX_PATH, nullptr, SLGP_RAWPATH)) && path[0])
            lstrcpynW(text, PathFindFileNameW(path), 260);
    }
    return text;
}

// Reads the tasks and the app's own groups from its jump list file. The
// recent and frequent files, which Windows keeps elsewhere, aren't read.
template <typename Add>
void ReadJumpList(const std::wstring& appId, Add add) {
    WCHAR folder[MAX_PATH] = L"", file[MAX_PATH + 96] = L"";
    if (!GetEnvironmentVariable(L"APPDATA", folder, MAX_PATH))
        return;
    swprintf_s(file,
               L"%s\\Microsoft\\Windows\\Recent\\CustomDestinations\\%llx.customDestinations-ms",
               folder, AppIdHash(appId));
    winrt::com_ptr<IStream> stream;
    if (FAILED(SHCreateStreamOnFileEx(file, STGM_READ | STGM_SHARE_DENY_NONE, 0, FALSE, nullptr,
                                      stream.put())) ||
        !stream)
        return;
    auto read = [&](void* to, ULONG size) {
        ULONG got = 0;
        return stream->Read(to, size, &got) == S_OK && got == size;
    };
    UINT32 version = 0, groups = 0, reserved = 0;
    if (!read(&version, 4) || !read(&groups, 4) || !read(&reserved, 4) || version != 2 ||
        groups > 20)
        return;
    int added = 0;
    for (UINT32 g = 0; g < groups && added < 30; g++) {
        UINT32 type = 0, count = 0;
        std::wstring title;
        if (!read(&type, 4))
            return;
        if (type == 0) {
            // A group of the app, with a name.
            UINT16 chars = 0;
            if (!read(&chars, 2) || chars > 200)
                return;
            title.resize(chars);
            if ((chars && !read(title.data(), chars * 2)) || !read(&count, 4))
                return;
        } else if (type == 1) {
            // "Recent" or "Frequent": only named here.
            UINT32 which = 0;
            if (!read(&which, 4))
                return;
        } else if (type == 2) {
            if (!read(&count, 4))
                return;
        } else {
            return;
        }
        if (count > 60)
            return;
        bool titled = title.empty();
        for (UINT32 i = 0; i < count; i++) {
            // Each entry is a stored shortcut.
            winrt::com_ptr<IUnknown> entry;
            if (FAILED(OleLoadFromStream(stream.get(), __uuidof(IUnknown), entry.put_void())) ||
                !entry)
                return;
            // Another kind of entry (an item, not a shortcut) is read whole
            // this way, and left out.
            winrt::com_ptr<IShellLinkW> link;
            if (FAILED(entry->QueryInterface(__uuidof(IShellLinkW), link.put_void())) || !link)
                continue;
            bool separator = false;
            std::wstring text = LinkTitle(link.get(), &separator);
            if (separator) {
                add(-1, L"", MENU_SEPARATOR, nullptr);
                continue;
            }
            if (text.empty() || added >= 30)
                continue;
            if (!titled) {
                titled = true;
                add(-1, title.c_str(), MENU_HEADER | MENU_DISABLED, nullptr);
            }
            add(TASK_ITEM_LINK, text.c_str(), 0, link);
            added++;
        }
        UINT32 footer = 0;
        if (!read(&footer, 4) || footer != 0xBABFFBAB)
            return;
    }
}

void RunLink(IShellLinkW* link) {
    WCHAR raw[MAX_PATH] = L"", path[MAX_PATH] = L"", args[2048] = L"", dir[MAX_PATH] = L"";
    link->GetPath(raw, MAX_PATH, nullptr, SLGP_RAWPATH);
    link->GetArguments(args, 2048);
    link->GetWorkingDirectory(dir, MAX_PATH);
    ExpandEnvironmentStrings(raw, path, MAX_PATH);
    SHELLEXECUTEINFO info{};
    info.cbSize = sizeof(info);
    info.nShow = SW_SHOWNORMAL;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (path[0]) {
        info.lpFile = path;
        info.lpParameters = args;
        info.lpDirectory = dir[0] ? dir : nullptr;
    } else if (SUCCEEDED(link->GetIDList(&pidl)) && pidl) {
        info.fMask = SEE_MASK_IDLIST;
        info.lpIDList = pidl;
    } else {
        return;
    }
    AllowApps();
    ShellExecuteEx(&info);
    if (pidl)
        CoTaskMemFree(pidl);
}

// Another window of the app: as the app is started from the Start menu, or
// its program when it isn't listed there.
void RunApp(const std::wstring& appId, const std::wstring& exe) {
    AllowApps();
    if (!appId.empty()) {
        std::wstring item = L"shell:AppsFolder\\" + appId;
        SHELLEXECUTEINFO info{};
        info.cbSize = sizeof(info);
        info.fMask = SEE_MASK_FLAG_NO_UI;
        info.lpFile = item.c_str();
        info.nShow = SW_SHOWNORMAL;
        if (ShellExecuteEx(&info))
            return;
    }
    if (!exe.empty())
        ShellExecute(nullptr, L"open", exe.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

void TaskMenu(HWND hwnd) {
    if (!IsWindow(hwnd))
        return;
    EndMenu();
    std::vector<WireMenuItem> wire;
    auto add = [&](int what, const WCHAR* text, UINT32 flags, winrt::com_ptr<IShellLinkW> link) {
        // No separator first, and no two in a row.
        if ((flags & MENU_SEPARATOR) && (wire.empty() || (wire.back().flags & MENU_SEPARATOR)))
            return;
        WireMenuItem item{};
        item.parent = -1;
        item.flags = flags;
        lstrcpynW(item.text, text, 96);
        wire.push_back(item);
        g_menu.items.push_back({what, link});
    };
    g_menu.exe = ExeOf(hwnd);
    g_menu.appId = AppIdOf(hwnd, g_menu.exe);
    if (!g_menu.appId.empty())
        ReadJumpList(g_menu.appId, add);
    add(-1, L"", MENU_SEPARATOR, nullptr);
    // A window of a packaged app belongs to a program that only shows it.
    bool frame = g_menu.exe.size() >= 24 &&
                 !lstrcmpiW(PathFindFileNameW(g_menu.exe.c_str()), L"ApplicationFrameHost.exe");
    if (frame)
        g_menu.exe.clear();
    // Not when the app's own tasks have it already.
    bool hasNew = false;
    for (const WireMenuItem& item : wire)
        hasNew = hasNew || !lstrcmpiW(item.text, L"New window");
    if (!hasNew && (!g_menu.appId.empty() || !g_menu.exe.empty()))
        add(TASK_ITEM_NEW, L"New window", 0, nullptr);
    add(TASK_ITEM_SWITCH, L"Switch to", 0, nullptr);
    add(TASK_ITEM_MINIMIZE, L"Minimize", IsIconic(hwnd) ? MENU_DISABLED : 0, nullptr);
    add(TASK_ITEM_MAXIMIZE, IsZoomed(hwnd) && !IsIconic(hwnd) ? L"Restore" : L"Maximize", 0,
        nullptr);
    add(TASK_ITEM_CLOSE, L"Close window", 0, nullptr);
    g_menu.kind = MENU_OF_TASK;
    g_menu.serial = ++g_menuSerial;
    g_menu.window = hwnd;
    if (!SendMenu((UINT)(ULONG_PTR)hwnd, wire))
        EndMenu();
}

void OnClick(UINT key, int kind);

void ChooseTaskItem(int index) {
    if (index < 0 || index >= (int)g_menu.items.size()) {
        EndMenu();
        return;
    }
    TaskItem item = g_menu.items[index];
    HWND hwnd = g_menu.window;
    std::wstring appId = g_menu.appId, exe = g_menu.exe;
    EndMenu();
    UINT key = (UINT)(ULONG_PTR)hwnd;
    switch (item.what) {
        case TASK_ITEM_LINK:
            if (item.link) {
                CloseStartMenu();
                RunLink(item.link.get());
            }
            break;
        case TASK_ITEM_NEW:
            CloseStartMenu();
            RunApp(appId, exe);
            break;
        case TASK_ITEM_SWITCH:
            OnClick(key, CLICK_TASK);
            break;
        case TASK_ITEM_MINIMIZE:
            TaskCommand(hwnd, CLICK_TASK_MINIMIZE);
            break;
        case TASK_ITEM_MAXIMIZE:
            TaskCommand(hwnd, CLICK_TASK_MAXIMIZE);
            break;
        case TASK_ITEM_CLOSE:
            TaskCommand(hwnd, CLICK_TASK_CLOSE);
            break;
    }
}

// The Start menu part tells what was chosen in a menu, or that it was closed.
void OnMenuChoice(UINT serial, int index) {
    if (g_menu.kind != MENU_OF_TASK || serial != g_menu.serial)
        return;
    if (index < 0)
        EndMenu();
    else
        ChooseTaskItem(index);
}

////////////////////////////////////////////////////////////////////////////////
// Clicks from the Start menu part.

// A click that waits until the Start menu is closed.
struct {
    bool waiting;
    UINT key;
    int kind;
} g_pendingClick;
// The tray icon that was clicked last.
UINT g_trayClickKey;

void FlushClick() {
    KillTimer(g_proxy, TIMER_CLICK);
    if (!g_pendingClick.waiting)
        return;
    g_pendingClick.waiting = false;
    Click(g_pendingClick.key, g_pendingClick.kind);
}

void OnClick(UINT key, int kind) {
    // A window of the row: only one that is in the list sent to the Start
    // menu.
    if (kind >= CLICK_TASK && !(key & PINNED_KEY) &&
        std::none_of(g_taskOrder.begin(), g_taskOrder.end(),
                     [key](HWND hwnd) { return (UINT32)(ULONG_PTR)hwnd == key; }))
        return;
    if (kind == CLICK_TASK_MENU) {
        if (!(key & PINNED_KEY))
            TaskMenu((HWND)(LONG_PTR)(LONG)key);
        return;
    }
    if (kind > CLICK_TASK) {
        Click(key, kind);
        return;
    }
    if (kind == CLICK_LEFT) {
        // From now on a second click at this place is the second click of
        // a double click on this icon (see the mouse hook).
        POINT at{};
        GetCursorPos(&at);
        g_trayClickKey = key;
        g_trayClickX = at.x;
        g_trayClickY = at.y;
        g_trayDouble = false;
        DWORD until = GetTickCount() + GetDoubleClickTime();
        g_trayClickUntil = until ? until : 1;
    }
    // The middle button is passed on at once, as the taskbar does: nothing
    // closes for it.
    if (!g_startVisible || kind == CLICK_MIDDLE) {
        Click(key, kind);
        return;
    }
    if (kind == CLICK_RIGHT) {
        // The app's menu, over the open Start menu. Where Windows doesn't
        // let a menu be moved there, the Start menu is closed first, for
        // every icon alike.
        TrayIcon icon{};
        if (!FindIcon(key, &icon))
            return;
        if (BandAvailable() && NativeMenu(icon))
            return;
    }
    // A click, a switch to a window, or a menu that can't be moved above the
    // Start menu: the Start menu is closed first, and the click is passed on
    // when the Start menu part says that it is closed. Only then an app gets
    // the keyboard for what it shows, and only a panel that has the keyboard
    // closes when something else is clicked; while the Start menu has it, a
    // panel would open without, and stay open. A menu would be behind the
    // Start menu.
    g_pendingClick = {true, key, kind};
    CloseStartMenu();
    SetTimer(g_proxy, TIMER_CLICK, 700, nullptr);
}

// The second click of a double click on a tray icon was made. While the
// first click still waits for the Start menu to close, the double click is
// passed on right after it, where the first click is.
void OnTrayDouble() {
    if (g_pendingClick.waiting || !g_trayDouble.exchange(false))
        return;
    TrayIcon icon{};
    if (FindIcon(g_trayClickKey, &icon))
        DeliverClick(icon, CLICK_DOUBLE, false);
}

////////////////////////////////////////////////////////////////////////////////
// What the quick controls show and set. Read once a second while the Start
// menu is open, and sent when something changed.

namespace radios = winrt::Windows::Devices::Radios;

bool g_stateSent;
WireState g_sentState;
// Released by the thread when it ends; not at the exit of Explorer, when the
// service's connection is gone.
[[clang::no_destroy]] winrt::com_ptr<IWbemServices> g_wmi;

struct Bstr {
    BSTR b;
    explicit Bstr(const WCHAR* text) : b(SysAllocString(text)) {}
    ~Bstr() { SysFreeString(b); }
    Bstr(const Bstr&) = delete;
    Bstr& operator=(const Bstr&) = delete;
    operator BSTR() const { return b; }
};

// The volume of the device that plays the sound now.
winrt::com_ptr<IAudioEndpointVolume> AudioEndpoint() {
    winrt::com_ptr<IMMDeviceEnumerator> devices;
    winrt::com_ptr<IMMDevice> device;
    winrt::com_ptr<IAudioEndpointVolume> volume;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), devices.put_void())) ||
        FAILED(devices->GetDefaultAudioEndpoint(eRender, eConsole, device.put())) ||
        FAILED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                volume.put_void())))
        return nullptr;
    return volume;
}

// The screen brightness is read and set through WMI, as Windows does it for
// screens that support it (a laptop's own screen).
IWbemServices* Wmi() {
    if (g_wmi)
        return g_wmi.get();
    winrt::com_ptr<IWbemLocator> locator;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                                IID_IWbemLocator, locator.put_void())) ||
        FAILED(locator->ConnectServer(Bstr(L"ROOT\\WMI"), nullptr, nullptr, nullptr, 0, nullptr,
                                      nullptr, g_wmi.put())))
        return nullptr;
    CoSetProxyBlanket(g_wmi.get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
                      RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
    return g_wmi.get();
}

winrt::com_ptr<IWbemClassObject> WmiFirst(const WCHAR* query) {
    winrt::com_ptr<IWbemClassObject> object;
    IWbemServices* wmi = Wmi();
    if (!wmi)
        return nullptr;
    winrt::com_ptr<IEnumWbemClassObject> found;
    if (FAILED(wmi->ExecQuery(Bstr(L"WQL"), Bstr(query),
                              WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr,
                              found.put()))) {
        g_wmi = nullptr;  // connected again next time
        return nullptr;
    }
    ULONG count = 0;
    if (found->Next(1000, 1, object.put(), &count) != S_OK || !count)
        return nullptr;
    return object;
}

int GetBrightness() {
    auto object = WmiFirst(L"SELECT CurrentBrightness FROM WmiMonitorBrightness");
    if (!object)
        return -1;
    VARIANT value;
    VariantInit(&value);
    int result = -1;
    if (SUCCEEDED(object->Get(L"CurrentBrightness", 0, &value, nullptr, nullptr))) {
        if (value.vt == VT_UI1)
            result = value.bVal;
        else if (value.vt == VT_I4)
            result = value.lVal;
    }
    VariantClear(&value);
    return result;
}

void SetBrightness(int percent) {
    auto object = WmiFirst(L"SELECT * FROM WmiMonitorBrightnessMethods");
    IWbemServices* wmi = Wmi();
    if (!object || !wmi)
        return;
    VARIANT path;
    VariantInit(&path);
    winrt::com_ptr<IWbemClassObject> cls, inClass, in;
    if (SUCCEEDED(object->Get(L"__PATH", 0, &path, nullptr, nullptr)) && path.vt == VT_BSTR &&
        SUCCEEDED(wmi->GetObject(Bstr(L"WmiMonitorBrightnessMethods"), 0, nullptr, cls.put(),
                                 nullptr)) &&
        SUCCEEDED(cls->GetMethod(L"WmiSetBrightness", 0, inClass.put(), nullptr)) && inClass &&
        SUCCEEDED(inClass->SpawnInstance(0, in.put()))) {
        VARIANT timeout, level;
        VariantInit(&timeout);
        VariantInit(&level);
        timeout.vt = VT_I4;
        timeout.lVal = 0;
        level.vt = VT_UI1;
        level.bVal = (BYTE)(percent < 0 ? 0 : percent > 100 ? 100 : percent);
        in->Put(L"Timeout", 0, &timeout, 0);
        in->Put(L"Brightness", 0, &level, 0);
        wmi->ExecMethod(path.bstrVal, Bstr(L"WmiSetBrightness"), 0, nullptr, in.get(), nullptr,
                        nullptr);
    }
    VariantClear(&path);
}

// Airplane mode: all radios off. Switching it off turns the radios that were
// on back on (kept in the mod's storage, as a set of bits by kind).
void ToggleAirplane() {
    try {
        auto all = radios::Radio::GetRadiosAsync().get();
        int on = 0;
        for (auto radio : all)
            if (radio.State() == radios::RadioState::On)
                on |= 1 << ((int)radio.Kind() & 7);
        if (on) {
            layouts::split::SetUserInt(L"radiosBeforeAirplane", on);
            for (auto radio : all)
                if (radio.State() == radios::RadioState::On)
                    radio.SetStateAsync(radios::RadioState::Off).get();
        } else {
            int before = layouts::split::GetUserInt(L"radiosBeforeAirplane", -1);
            for (auto radio : all)
                if (before & (1 << ((int)radio.Kind() & 7)))
                    radio.SetStateAsync(radios::RadioState::On).get();
        }
    } catch (...) {
        Wh_Log(L"Airplane mode wasn't switched");
    }
}

// The mobile hotspot: sharing of the internet connection in use.
int Hotspot(bool toggle) {
    namespace net = winrt::Windows::Networking;
    try {
        auto profile = net::Connectivity::NetworkInformation::GetInternetConnectionProfile();
        if (!profile)
            return -1;
        auto manager =
            net::NetworkOperators::NetworkOperatorTetheringManager::CreateFromConnectionProfile(
                profile);
        if (!manager)
            return -1;
        bool on = manager.TetheringOperationalState() ==
                  net::NetworkOperators::TetheringOperationalState::On;
        if (toggle) {
            if (on)
                manager.StopTetheringAsync().get();
            else
                manager.StartTetheringAsync().get();
            on = manager.TetheringOperationalState() ==
                 net::NetworkOperators::TetheringOperationalState::On;
        }
        return on;
    } catch (...) {
        return -1;
    }
}

// Night light. Windows keeps its state as a block of bytes in the registry and
// follows changes to it: byte 18 is 0x15 when it is on (followed, at 23, by
// the two bytes 0x10 0x00) and 0x13 when it is off, and bytes 10 to 14 are a
// time that has to move forward with every change. A block that doesn't look
// like that is left alone (-1).
const WCHAR NIGHT_LIGHT_KEY[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\CloudStore\\Store\\DefaultAccount\\Current\\"
    L"default$windows.data.bluelightreduction.bluelightreductionstate\\"
    L"windows.data.bluelightreduction.bluelightreductionstate";

int NightLight(bool toggle) {
    HKEY key;
    if (RegOpenKeyEx(HKEY_CURRENT_USER, NIGHT_LIGHT_KEY, 0, KEY_QUERY_VALUE | KEY_SET_VALUE,
                     &key) != ERROR_SUCCESS)
        return -1;
    BYTE data[256];
    DWORD size = sizeof(data) - 2, type = 0;
    int result = -1;
    if (RegQueryValueEx(key, L"Data", nullptr, &type, data, &size) == ERROR_SUCCESS &&
        type == REG_BINARY && size >= 26) {
        bool on = data[18] == 0x15 && data[23] == 0x10 && data[24] == 0x00;
        bool off = data[18] == 0x13;
        if (on || off) {
            result = on;
            if (toggle) {
                if (on) {
                    data[18] = 0x13;
                    memmove(data + 23, data + 25, size - 25);
                    size -= 2;
                } else {
                    data[18] = 0x15;
                    memmove(data + 25, data + 23, size - 23);
                    data[23] = 0x10;
                    data[24] = 0x00;
                    size += 2;
                }
                for (int i = 10; i < 15; i++)
                    if (data[i] != 0xFF) {
                        data[i]++;
                        break;
                    }
                if (RegSetValueEx(key, L"Data", 0, REG_BINARY, data, size) == ERROR_SUCCESS)
                    result = !on;
            }
        }
    }
    RegCloseKey(key);
    return result;
}

// An earlier version of the mod changed the energy saver's "turn on at" level
// of the power plan and kept the level it had: put back, once.
void RestoreEnergySaverLevels() {
    const GUID group = {0xDE830923, 0xA562, 0x41AF, {0xA0, 0x86, 0xE3, 0xA2, 0xC6, 0xBA, 0xD2, 0xDA}};
    const GUID level = {0xE69653CA, 0xCF7F, 0x4F05, {0xAA, 0x73, 0xCB, 0x83, 0x3F, 0xA9, 0x0A, 0xD4}};
    int kept = Wh_GetIntValue(L"energySaverLevels", 0);
    if (!kept)
        return;
    Wh_SetIntValue(L"energySaverLevels", 0);
    GUID* scheme = nullptr;
    if (PowerGetActiveScheme(nullptr, &scheme) != ERROR_SUCCESS || !scheme)
        return;
    DWORD ac = (DWORD)((kept - 1) >> 8) & 0xFF, dc = (DWORD)(kept - 1) & 0xFF;
    if (ac <= 100 && dc <= 100) {
        PowerWriteACValueIndex(nullptr, scheme, &group, &level, ac);
        PowerWriteDCValueIndex(nullptr, scheme, &group, &level, dc);
        PowerSetActiveScheme(nullptr, scheme);
    }
    LocalFree(scheme);
}

// VPN: whether connections of Windows are in use, and their names. Disconnects
// them all when asked.
int VpnConnected(WCHAR* names, int len, bool hangUp) {
    if (names)
        names[0] = 0;
    // Loaded here: the library to link it isn't there for every kind of
    // processor the mod is built for.
    using Enum_t = DWORD(WINAPI*)(RASCONNW*, DWORD*, DWORD*);
    using HangUp_t = DWORD(WINAPI*)(HRASCONN);
    static HMODULE ras = LoadLibraryEx(L"rasapi32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    static auto enumConnections =
        ras ? (Enum_t)GetProcAddress(ras, "RasEnumConnectionsW") : nullptr;
    static auto hangUpConnection = ras ? (HangUp_t)GetProcAddress(ras, "RasHangUpW") : nullptr;
    if (!enumConnections)
        return 0;
    RASCONN connections[8]{};
    connections[0].dwSize = sizeof(RASCONN);
    DWORD size = sizeof(connections), count = 0;
    if (enumConnections(connections, &size, &count) != ERROR_SUCCESS)
        return 0;
    int found = 0;
    for (DWORD i = 0; i < count && i < 8; i++) {
        // Not a broadband or dial-up connection to the internet, which is
        // listed as well and would be shown, and ended, as a VPN.
        if (lstrcmpiW(connections[i].szDeviceType, RASDT_Vpn))
            continue;
        found++;
        if (names) {
            int used = (int)wcslen(names);
            _snwprintf_s(names + used, len - used, _TRUNCATE, used ? L", %s" : L"%s",
                         connections[i].szEntryName);
        }
        if (hangUp && hangUpConnection)
            hangUpConnection(connections[i].hrasconn);
    }
    return found > 0;
}

// Energy saver: Windows tells whether it is on with power setting messages
// (see ProxyProc): the battery saver of older versions, and the energy saver
// that can also be on while the PC is plugged in.
const GUID POWER_SAVING_STATUS = {0xE00958C0, 0xC213, 0x4ACE, {0xAC, 0x77, 0xFE, 0xCC, 0xED, 0x2E, 0xEE, 0xA5}};
const GUID ENERGY_SAVER_STATUS = {0x550E8400, 0xE29B, 0x41D4, {0xA7, 0x16, 0x44, 0x66, 0x55, 0x44, 0x00, 0x00}};
DWORD g_powerSaving, g_energySaver;

// Nearby sharing: off, my devices only, or everyone nearby.
int NearbySharing() {
    DWORD value = 0, size = sizeof(value);
    RegGetValue(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\CDP",
                L"NearShareChannelUserAuthzPolicy", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

// Wi-Fi and Bluetooth: whether the radio is on (-1: there is none), switched
// over first when asked. airplane: whether all radios are off.
void Radios(int* wifi, int* bluetooth, int* airplane, int toggle) {
    *wifi = *bluetooth = *airplane = -1;
    try {
        auto all = radios::Radio::GetRadiosAsync().get();
        if (all.Size())
            *airplane = 1;
        for (auto radio : all) {
            if (radio.State() == radios::RadioState::On)
                *airplane = 0;
        }
        for (auto radio : all) {
            auto kind = radio.Kind();
            int* out = kind == radios::RadioKind::WiFi        ? wifi
                       : kind == radios::RadioKind::Bluetooth ? bluetooth
                                                              : nullptr;
            if (!out || *out >= 0)
                continue;
            bool on = radio.State() == radios::RadioState::On;
            bool asked = (toggle == ACTION_TOGGLE_WIFI && out == wifi) ||
                         (toggle == ACTION_TOGGLE_BLUETOOTH && out == bluetooth);
            if (asked &&
                radio.SetStateAsync(on ? radios::RadioState::Off : radios::RadioState::On).get() ==
                    radios::RadioAccessStatus::Allowed)
                on = !on;
            *out = on;
            if (on)
                *airplane = 0;
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"The radios weren't read: %08X", (unsigned)e.code());
    } catch (...) {
    }
}

// The name of the Wi-Fi network in use. Empty when there is none, or when
// Windows doesn't tell it (recent versions want the location permission).
void GetSsid(WCHAR* out, int len) {
    out[0] = 0;
    HANDLE client = nullptr;
    DWORD version = 0;
    if (WlanOpenHandle(2, nullptr, &version, &client) != ERROR_SUCCESS)
        return;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (WlanEnumInterfaces(client, nullptr, &list) == ERROR_SUCCESS && list) {
        for (DWORD i = 0; i < list->dwNumberOfItems && !out[0]; i++) {
            if (list->InterfaceInfo[i].isState != wlan_interface_state_connected)
                continue;
            DWORD size = 0;
            PWLAN_CONNECTION_ATTRIBUTES attributes = nullptr;
            if (WlanQueryInterface(client, &list->InterfaceInfo[i].InterfaceGuid,
                                   wlan_intf_opcode_current_connection, nullptr, &size,
                                   (PVOID*)&attributes, nullptr) == ERROR_SUCCESS &&
                attributes) {
                lstrcpynW(out, attributes->strProfileName, len);
                WlanFreeMemory(attributes);
            }
        }
        WlanFreeMemory(list);
    }
    WlanCloseHandle(client, nullptr);
}

// Reads the state and sends it to the Start menu part when it changed.
namespace wdb = winrt::Windows::Devices::Bluetooth;
namespace wde = winrt::Windows::Devices::Enumeration;

// The battery levels of Bluetooth devices, as Settings shows them: a property
// of the device's node, which has the device's address in its ID. For each
// node with one: its ID (in capitals) and the level in percent.
std::vector<std::pair<std::wstring, int>> BluetoothBatteries() {
    static const DEVPROPKEY batteryKey = {
        {0x104EA319, 0x6EE2, 0x4701, {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}}, 2};
    std::vector<std::pair<std::wstring, int>> found;
    for (const WCHAR* filter : {L"BTHENUM", L"BTHLE"}) {
        ULONG size = 0;
        if (CM_Get_Device_ID_List_Size(&size, filter,
                                       CM_GETIDLIST_FILTER_ENUMERATOR |
                                           CM_GETIDLIST_FILTER_PRESENT) != CR_SUCCESS ||
            !size)
            continue;
        std::vector<WCHAR> ids(size);
        if (CM_Get_Device_ID_List(filter, ids.data(), size,
                                  CM_GETIDLIST_FILTER_ENUMERATOR | CM_GETIDLIST_FILTER_PRESENT) !=
            CR_SUCCESS)
            continue;
        for (WCHAR* id = ids.data(); *id; id += lstrlenW(id) + 1) {
            DEVINST node;
            DEVPROPTYPE type;
            BYTE level = 0;
            ULONG len = sizeof(level);
            if (CM_Locate_DevNode(&node, id, CM_LOCATE_DEVNODE_NORMAL) == CR_SUCCESS &&
                CM_Get_DevNode_Property(node, &batteryKey, &type, &level, &len, 0) ==
                    CR_SUCCESS &&
                type == DEVPROP_TYPE_BYTE && level <= 100) {
                std::wstring upper = id;
                CharUpperBuff(upper.data(), (DWORD)upper.size());
                found.emplace_back(upper, level);
            }
        }
    }
    return found;
}

// The devices that are connected over Bluetooth: for each a character of the
// icon font for the kind of device, all of those first, then the names, each
// with its battery level where the device reports one. Looking them up takes a
// moment, so it is done every few seconds only.
void BluetoothDevices(WCHAR* out, int len, bool now) {
    static std::wstring known;
    static DWORD since;
    DWORD tick = GetTickCount();
    if (!now && since && tick - since < 5000) {
        lstrcpynW(out, known.c_str(), len);
        return;
    }
    since = tick ? tick : 1;
    // Each device's picture, with its battery level where it reports one.
    std::vector<std::wstring> names, pictures;
    auto batteries = BluetoothBatteries();
    auto add = [&](winrt::hstring const& name, WCHAR glyph, uint64_t address) {
        std::wstring n(name);
        if (n.empty() || std::find(names.begin(), names.end(), n) != names.end())
            return;
        names.push_back(n);
        std::wstring picture(1, glyph);
        WCHAR hex[16];
        swprintf_s(hex, L"%012llX", (unsigned long long)address);
        for (const auto& [id, level] : batteries) {
            if (address && id.find(hex) != std::wstring::npos) {
                picture = L"(" + picture + L"\u2009" + std::to_wstring(level) + L"%)";
                break;
            }
        }
        pictures.push_back(picture);
    };
    constexpr WCHAR PLAIN = 0xE702, AUDIO = 0xE7F6, KEYBOARD = 0xE765, MOUSE = 0xE962;
    constexpr WCHAR PHONE = 0xE8EA, COMPUTER = 0xE7F8, GAME = 0xE7FC;
    try {
        auto connected = wdb::BluetoothConnectionStatus::Connected;
        for (auto const& info : wde::DeviceInformation::FindAllAsync(
                     wdb::BluetoothDevice::GetDeviceSelectorFromConnectionStatus(connected))
                 .get()) {
            WCHAR glyph = PLAIN;
            uint64_t address = 0;
            try {
                if (auto device = wdb::BluetoothDevice::FromIdAsync(info.Id()).get()) {
                    address = device.BluetoothAddress();
                    auto kind = device.ClassOfDevice();
                    int minor = (int)kind.MinorClass();
                    switch (kind.MajorClass()) {
                        case wdb::BluetoothMajorClass::AudioVideo:
                            glyph = AUDIO;
                            break;
                        case wdb::BluetoothMajorClass::Peripheral:
                            // The kind of peripheral is in two bits of this.
                            glyph = (minor & 0x10) ? KEYBOARD
                                    : (minor & 0x20) ? MOUSE
                                    : (minor & 0x0F) == 1 || (minor & 0x0F) == 2 ? GAME
                                                                               : PLAIN;
                            break;
                        case wdb::BluetoothMajorClass::Phone:
                            glyph = PHONE;
                            break;
                        case wdb::BluetoothMajorClass::Computer:
                            glyph = COMPUTER;
                            break;
                        default:
                            break;
                    }
                }
            } catch (...) {
            }
            add(info.Name(), glyph, address);
        }
        for (auto const& info : wde::DeviceInformation::FindAllAsync(
                     wdb::BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(connected))
                 .get()) {
            WCHAR glyph = PLAIN;
            uint64_t address = 0;
            try {
                if (auto device = wdb::BluetoothLEDevice::FromIdAsync(info.Id()).get()) {
                    address = device.BluetoothAddress();
                    auto looks = device.Appearance();
                    if (looks.Category() == wdb::BluetoothLEAppearanceCategories::HumanInterfaceDevice()) {
                        auto sub = looks.SubCategory();
                        glyph = sub == wdb::BluetoothLEAppearanceSubcategories::Keyboard() ? KEYBOARD
                                : sub == wdb::BluetoothLEAppearanceSubcategories::Mouse() ? MOUSE
                                : sub == wdb::BluetoothLEAppearanceSubcategories::Gamepad() ? GAME
                                                                                        : PLAIN;
                    } else if (looks.Category() == wdb::BluetoothLEAppearanceCategories::Phone()) {
                        glyph = PHONE;
                    } else if (looks.Category() == wdb::BluetoothLEAppearanceCategories::Computer()) {
                        glyph = COMPUTER;
                    }
                }
            } catch (...) {
            }
            add(info.Name(), glyph, address);
        }
    } catch (...) {
    }
    // The pictures of all the devices, then their names.
    // In the order of their names: Windows lists them in an order that
    // changes now and then, which would start the scrolling name over.
    std::vector<size_t> order(names.size());
    for (size_t i = 0; i < order.size(); i++)
        order[i] = i;
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        return lstrcmpiW(names[a].c_str(), names[b].c_str()) < 0;
    });
    // The pictures, then (after the separator SetTileLabel knows) the names.
    known.clear();
    for (size_t i = 0; i < order.size(); i++)
        known += (i ? L" " : L"") + pictures[order[i]];
    if (!names.empty())
        known += LABEL_SPLIT;
    for (size_t i = 0; i < order.size(); i++)
        known += (i ? L", " : L"") + names[order[i]];
    lstrcpynW(out, known.c_str(), len);
}

void SendState(bool always, int toggle = -1) {
    HWND client = g_client;
    if (!client || !IsWindow(client))
        return;
    WireState state{};
    state.volume = state.brightness = state.battery = -1;
    if (auto volume = AudioEndpoint()) {
        float level = 0;
        BOOL muted = FALSE;
        if (SUCCEEDED(volume->GetMasterVolumeLevelScalar(&level)))
            state.volume = (int)(level * 100 + 0.5f);
        volume->GetMute(&muted);
        state.muted = muted != FALSE;
    }
    state.brightness = GetBrightness();
    SYSTEM_POWER_STATUS power{};
    if (GetSystemPowerStatus(&power) && power.BatteryLifePercent <= 100 &&
        !(power.BatteryFlag & 128)) {
        state.battery = power.BatteryLifePercent;
        state.charging = power.ACLineStatus == 1;
    }
    state.energySaver = g_powerSaving == 1 || g_energySaver != 0 ||
                        (GetSystemPowerStatus(&power) && power.SystemStatusFlag == 1);
    state.nearby = NearbySharing();
    Radios(&state.wifi, &state.bluetooth, &state.airplane, toggle);
    if (state.wifi == 1)
        GetSsid(state.ssid, 64);
    if (state.bluetooth == 1)
        BluetoothDevices(state.btDevices, ARRAYSIZE(state.btDevices), always);
    state.hotspot = Hotspot(false);
    state.nightLight = NightLight(false);
    state.vpn = VpnConnected(state.vpnName, 64, false);
    if (!always && g_stateSent && !memcmp(&state, &g_sentState, sizeof(state)))
        return;
    g_sentState = state;
    g_stateSent = true;
    COPYDATASTRUCT cds{};
    cds.dwData = STATE_MAGIC;
    cds.cbData = sizeof(state);
    cds.lpData = &state;
    DWORD_PTR result = 0;
    SendMessageTimeout(client, WM_COPYDATA, (WPARAM)g_proxy.load(), (LPARAM)&cds, SMTO_ABORTIFHUNG,
                       1000, &result);
}

////////////////////////////////////////////////////////////////////////////////
// Actions.

void PressWinKey(WORD vk, bool ctrl) {
    INPUT in[6]{};
    int n = 0;
    auto key = [&](WORD k, bool up) {
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wVk = k;
        in[n++].ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    };
    key(VK_LWIN, false);
    if (ctrl)
        key(VK_LCONTROL, false);
    key(vk, false);
    key(vk, true);
    if (ctrl)
        key(VK_LCONTROL, true);
    key(VK_LWIN, true);
    SendInput(n, in, sizeof(INPUT));
}

////////////////////////////////////////////////////////////////////////////////
// Windows' own quick settings. What a program can't switch or show itself is
// done by the quick settings flyout: it is opened (Win+A) and the button of
// the quick action is pressed in it, through UI Automation, the way assistive
// tools press buttons. The buttons are known by the names Windows gives the
// quick actions ("Microsoft.QuickAction.Bluetooth").

enum {
    QA_TOGGLE,   // press the button, then close the flyout again
    QA_PAGE,     // press the button; it opens a page of the flyout
    QA_CHEVRON,  // press the arrow next to the button; it opens a page
};

// A page opened from the Start menu is shown next to the mouse pointer, where
// the button was clicked, as long as the flyout stays open.
bool g_flyoutPlaced;
POINT g_flyoutAnchor, g_actionPoint;

void PlaceFlyout(HWND hwnd) {
    RECT r;
    HMONITOR mon = MonitorFromPoint(g_flyoutAnchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetWindowRect(hwnd, &r) || !GetMonitorInfo(mon, &mi))
        return;
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    int w = r.right - r.left, h = r.bottom - r.top;
    int gap = MulDiv(16, dpi, 96), edge = MulDiv(8, dpi, 96);
    const RECT& area = mi.rcWork;
    // To the right of the pointer, or to the left when it doesn't fit there.
    int x = g_flyoutAnchor.x + gap;
    if (x + w > area.right - edge)
        x = g_flyoutAnchor.x - gap - w;
    if (x < area.left + edge)
        x = area.left + edge;
    int y = g_flyoutAnchor.y - h / 2;
    if (y + h > area.bottom - edge)
        y = area.bottom - edge - h;
    if (y < area.top + edge)
        y = area.top + edge;
    if (x != r.left || y != r.top)
        SetWindowPos(hwnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

HWND QuickSettingsWindow() {
    HWND hwnd = FindWindow(L"ControlCenterWindow", nullptr);
    DWORD cloaked = 0;
    if (!hwnd || !IsWindowVisible(hwnd))
        return nullptr;
    DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return cloaked ? nullptr : hwnd;
}

struct Variant {
    VARIANT v;
    Variant() { VariantInit(&v); }
    ~Variant() { VariantClear(&v); }
    Variant(const Variant&) = delete;
    Variant& operator=(const Variant&) = delete;
};

winrt::com_ptr<IUIAutomationElementArray> FindButtons(IUIAutomation* uia,
                                                      IUIAutomationElement* in, TreeScope scope) {
    winrt::com_ptr<IUIAutomationCondition> isButton;
    winrt::com_ptr<IUIAutomationElementArray> found;
    Variant type;
    type.v.vt = VT_I4;
    type.v.lVal = UIA_ButtonControlTypeId;
    if (SUCCEEDED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId, type.v,
                                               isButton.put())))
        in->FindAll(scope, isButton.get(), found.put());
    return found;
}

winrt::com_ptr<IUIAutomationElement> LastOf(IUIAutomationElementArray* elements, int atLeast) {
    winrt::com_ptr<IUIAutomationElement> element;
    int count = 0;
    if (elements && SUCCEEDED(elements->get_Length(&count)) && count >= atLeast)
        elements->GetElement(count - 1, element.put());
    return element;
}

bool PressElement(IUIAutomationElement* element, bool toggle) {
    winrt::com_ptr<IUIAutomationTogglePattern> togglePattern;
    winrt::com_ptr<IUIAutomationInvokePattern> invokePattern;
    if (toggle &&
        SUCCEEDED(element->GetCurrentPatternAs(UIA_TogglePatternId,
                                               __uuidof(IUIAutomationTogglePattern),
                                               togglePattern.put_void())) &&
        togglePattern)
        return SUCCEEDED(togglePattern->Toggle());
    if (SUCCEEDED(element->GetCurrentPatternAs(UIA_InvokePatternId,
                                               __uuidof(IUIAutomationInvokePattern),
                                               invokePattern.put_void())) &&
        invokePattern)
        return SUCCEEDED(invokePattern->Invoke());
    if (SUCCEEDED(element->GetCurrentPatternAs(UIA_TogglePatternId,
                                               __uuidof(IUIAutomationTogglePattern),
                                               togglePattern.put_void())) &&
        togglePattern)
        return SUCCEEDED(togglePattern->Toggle());
    return false;
}

// What to press for the quick action whose button is `button`.
winrt::com_ptr<IUIAutomationElement> QuickActionTarget(IUIAutomation* uia,
                                                       IUIAutomationElement* button, int mode) {
    winrt::com_ptr<IUIAutomationElement> target;
    winrt::com_ptr<IUIAutomationTreeWalker> walker;
    uia->get_ControlViewWalker(walker.put());
    if (mode == QA_TOGGLE || mode == QA_PAGE) {
        target.copy_from(button);
    } else if (mode == QA_CHEVRON) {
        // The arrow is the second button inside the quick action's button, or
        // the button that follows it, unless that is the next quick action.
        target = LastOf(FindButtons(uia, button, TreeScope_Children).get(), 2);
        winrt::com_ptr<IUIAutomationElement> next;
        if (!target && walker && SUCCEEDED(walker->GetNextSiblingElement(button, next.put())) &&
            next) {
            BSTR id = nullptr;
            next->get_CurrentAutomationId(&id);
            if (!id || !wcsstr(id, L"Microsoft.QuickAction."))
                target = next;
            SysFreeString(id);
        }
    }
    return target;
}

// While the mod works with the flyout, it is kept off the screen: it would show
// in its usual place first, with the page of all quick settings, and then
// jump. Below the monitor, or above it when another monitor is below.
void HideFlyout(HWND hwnd) {
    RECT r;
    HMONITOR mon = MonitorFromPoint(g_actionPoint, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetWindowRect(hwnd, &r) || !GetMonitorInfo(mon, &mi))
        return;
    bool below = MonitorFromPoint({r.left, mi.rcMonitor.bottom + 20}, MONITOR_DEFAULTTONULL) !=
                 nullptr;
    int y = below ? mi.rcMonitor.top - 3000 - (r.bottom - r.top) : mi.rcMonitor.bottom + 3000;
    if (r.top != y)
        SetWindowPos(hwnd, nullptr, r.left, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// Waits, putting the flyout back out of sight when Windows moved it.
void WaitHidden(HWND hwnd, bool hide, int ms) {
    for (int waited = 0; waited < ms; waited += 10) {
        if (hide)
            HideFlyout(hwnd);
        Sleep(10);
    }
    if (hide)
        HideFlyout(hwnd);
}

bool QuickAction(std::initializer_list<const WCHAR*> names, int mode) {
    bool wasOpen = QuickSettingsWindow() != nullptr;
    void PressWinKey(WORD vk, bool ctrl);
    g_flyoutPlaced = false;
    if (!wasOpen)
        PressWinKey('A', false);
    HWND flyout = nullptr;
    for (int i = 0; i < 250 && !(flyout = QuickSettingsWindow()); i++)
        Sleep(10);
    bool hide = flyout && !wasOpen;
    if (hide)
        HideFlyout(flyout);
    bool done = false;
    winrt::com_ptr<IUIAutomation> uia;
    winrt::com_ptr<IUIAutomationElement> root;
    if (flyout &&
        SUCCEEDED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                                   __uuidof(IUIAutomation), uia.put_void())) &&
        SUCCEEDED(uia->ElementFromHandle(flyout, root.put())) && root) {
        // The flyout fills in its content a moment after it shows.
        winrt::com_ptr<IUIAutomationElement> button;
        for (int i = 0; i < 20 && !button; i++) {
            for (const WCHAR* name : names) {
                Variant id;
                id.v.vt = VT_BSTR;
                id.v.bstrVal = SysAllocString(name);
                winrt::com_ptr<IUIAutomationCondition> hasId;
                if (SUCCEEDED(uia->CreatePropertyCondition(UIA_AutomationIdPropertyId, id.v,
                                                           hasId.put())))
                    root->FindFirst(TreeScope_Descendants, hasId.get(), button.put());
                if (button)
                    break;
            }
            if (!button)
                WaitHidden(flyout, hide, 100);
        }
        if (button)
            if (auto target = QuickActionTarget(uia.get(), button.get(), mode))
                done = PressElement(target.get(), mode == QA_TOGGLE);
        if (done) {
            // Until the switch has happened, or the page has come in.
            WaitHidden(flyout, hide, 350);
        }
        if (done && mode != QA_TOGGLE) {
            g_flyoutPlaced = true;
            g_flyoutAnchor = g_actionPoint;
            PlaceFlyout(flyout);
        }
        if (!button)
            Wh_Log(L"The quick settings have no button %s", *names.begin());
    }
    // A switch is done; a page stays open. A flyout that couldn't help is
    // closed again, unless it was open before.
    if ((mode == QA_TOGGLE || !done) && !wasOpen) {
        if (QuickSettingsWindow())
            PressWinKey('A', false);
    }
    return done;
}

void OpenUri(const WCHAR* uri) {
    ShellExecute(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
}

void EnableShutdownPrivilege() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token))
        return;
    TOKEN_PRIVILEGES tp{};
    if (LookupPrivilegeValue(nullptr, SE_SHUTDOWN_NAME, &tp.Privileges[0].Luid)) {
        tp.PrivilegeCount = 1;
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
        AdjustTokenPrivileges(token, FALSE, &tp, 0, nullptr, nullptr);
    }
    CloseHandle(token);
}

// Presses Win+X for the taskbar, now that it can take it. Win is pressed as
// well if it was already let go.
void PressWinX() {
    bool win = GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0;
    INPUT in[4]{};
    UINT n = 0;
    auto add = [&](WORD vk, bool up) {
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wVk = vk;
        in[n].ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (vk == VK_LWIN ? KEYEVENTF_EXTENDEDKEY : 0);
        in[n].ki.dwExtraInfo = WIN_X_MARK;
        n++;
    };
    if (!win)
        add(VK_LWIN, false);
    add('X', false);
    add('X', true);
    if (!win)
        add(VK_LWIN, true);
    SendInput(n, in, sizeof(INPUT));
}

void Cloak(HWND hwnd, bool on);

void OpenWinX() {
    HWND taskbar = g_taskbar;
    if (!taskbar || !IsWindow(taskbar))
        return;
    if (g_winX.active) {
        // Pressed again: as Windows does, the open menu closes. While the
        // first press is still on its way, nothing more.
        if (g_winX.menu)
            PressWinX();
        return;
    }
    if (g_keepHidden) {
        // Empty, then shown, then drawn: nothing of it can be seen.
        HRGN own = CreateRectRgn(0, 0, 0, 0);
        if (own && GetWindowRgn(taskbar, own) == ERROR) {
            DeleteObject(own);
            own = nullptr;
        }
        g_winX.ownShape = own;
        g_winX.shaped = SetWindowRgn(taskbar, CreateRectRgn(0, 0, 0, 0), FALSE) != 0;
        if (!g_winX.shaped) {
            // Not without it: the taskbar would show.
            if (own)
                DeleteObject(own);
            g_winX.ownShape = nullptr;
            Wh_Log(L"The taskbar couldn't be made empty for Win+X");
            return;
        }
        // Held where it is in view: at the bottom of its screen.
        GetWindowRect(taskbar, &g_winX.home);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfo(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), &mi)) {
            g_winXHold.x = g_winX.home.left;
            g_winXHold.y = mi.rcMonitor.bottom - (g_winX.home.bottom - g_winX.home.top);
            g_winXHoldOn = true;
            SetWindowPos(taskbar, nullptr, g_winXHold.x, g_winXHold.y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
        g_keepHidden = false;
        ShowWindow(taskbar, SW_SHOWNA);
        Cloak(taskbar, false);
    }
    g_winX.active = true;
    g_winX.menu = nullptr;
    g_winX.goneSince = 0;
    // The Start menu closes first, and the keys are pressed once it is
    // gone: it would take them, or stay over the menu.
    g_winX.pressed = !g_startVisible;
    g_winX.since = GetTickCount() + (g_startVisible ? 300 : 0);
    if (g_startVisible) {
        // Win let go before then would count as Win alone and open the
        // Start menu again: a key that does nothing (0xE8 is unassigned) is
        // pressed with it now.
        INPUT none[2]{};
        for (int i = 0; i < 2; i++) {
            none[i].type = INPUT_KEYBOARD;
            none[i].ki.wVk = 0xE8;
            none[i].ki.dwFlags = i ? KEYEVENTF_KEYUP : 0;
            none[i].ki.dwExtraInfo = WIN_X_MARK;
        }
        if (GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0)
            SendInput(2, none, sizeof(INPUT));
        CloseStartMenu();
    } else {
        PressWinX();
    }
    SetTimer(g_proxy, TIMER_WIN_X, 30, nullptr);
}

BOOL CALLBACK FindWinXMenuProc(HWND hwnd, LPARAM lp) {
    WCHAR cls[32] = L"";
    GetClassName(hwnd, cls, 32);
    // A menu of XAML in a window of its own on newer builds; a Win32 menu on
    // older ones.
    BOOL cloaked = FALSE;
    RECT r{};
    if (IsWindowVisible(hwnd) &&
        (!lstrcmpW(cls, L"Xaml_WindowedPopupClass") || !lstrcmpW(cls, L"#32768")) &&
        GetWindowRect(hwnd, &r) && r.right - r.left > 8 && r.bottom - r.top > 8 &&
        !(SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
          cloaked)) {
        *(HWND*)lp = hwnd;
        return FALSE;
    }
    return TRUE;
}

void EndWinX() {
    KillTimer(g_proxy, TIMER_WIN_X);
    HWND taskbar = g_taskbar;
    if (g_winX.active && taskbar && IsWindow(taskbar)) {
        // Hidden and cloaked again first, then its own shape back, unseen.
        if (settings.hideTaskbar) {
            g_keepHidden = true;
            ShowWindow(taskbar, SW_HIDE);
            Cloak(taskbar, true);
        }
        if (g_winXHoldOn) {
            g_winXHoldOn = false;
            SetWindowPos(taskbar, nullptr, g_winX.home.left, g_winX.home.top, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
        if (g_winX.shaped)
            SetWindowRgn(taskbar, g_winX.ownShape, FALSE);  // the system owns it now
        else if (g_winX.ownShape)
            DeleteObject(g_winX.ownShape);
    }
    g_winXHoldOn = false;
    g_winX.shaped = false;
    g_winX.ownShape = nullptr;
    g_winX.active = false;
    g_winX.menu = nullptr;
}

void WinXTick() {
    if (!g_winX.pressed) {
        if ((int)(GetTickCount() - g_winX.since) < 0)
            return;
        g_winX.pressed = true;
        PressWinX();
    }
    // Empty still, also if Explorer gave it a shape of its own meanwhile.
    if (g_winX.shaped && g_taskbar) {
        HRGN now = CreateRectRgn(0, 0, 0, 0);
        RECT box;
        if (now && (GetWindowRgn(g_taskbar, now) == ERROR || GetRgnBox(now, &box) != NULLREGION))
            SetWindowRgn(g_taskbar, CreateRectRgn(0, 0, 0, 0), TRUE);
        if (now)
            DeleteObject(now);
    }
    HWND menu = nullptr;
    if (g_taskbar)
        EnumThreadWindows(GetWindowThreadProcessId(g_taskbar, nullptr), FindWinXMenuProc,
                          (LPARAM)&menu);
    DWORD now = GetTickCount();
    if (menu) {
        if (menu != g_winX.menu) {
            g_winX.menu = menu;
            Note(L"debugWinX", 1);
        }
        g_winX.goneSince = 0;
        return;
    }
    // Waited for, and then gone for a moment: a menu that is still opening
    // or changes its window isn't taken for closed.
    if (!g_winX.menu && (int)(now - g_winX.since) < 1500)
        return;
    if (g_winX.menu) {
        if (!g_winX.goneSince)
            g_winX.goneSince = now ? now : 1;
        if (now - g_winX.goneSince < 250)
            return;
    }
    if (!g_winX.menu)
        Note(L"debugWinX", 2);
    EndWinX();
}

// Win+Q: the app of the active window is closed, as with its close button,
// and started again once it has exited, the way it was started: an app from
// the Store (or another packaged app) by its ID, any other by its program and
// command line, as administrator again if it ran so. Explorer itself, the
// desktop and the shell's own windows aren't restarted.
struct RestartJob {
    HANDLE process;
    DWORD pid;
    bool canEnd;  // the process may be ended
    std::wstring appId, exe, args, name;
    bool elevated;
    HWND frame;  // of an app from the Store
    std::vector<HWND> windows;
};

std::vector<HWND> AppWindows(DWORD pid) {
    std::vector<HWND> found;
    struct Search {
        DWORD pid;
        std::vector<HWND>* found;
    } search{pid, &found};
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* search = (Search*)lp;
            DWORD owner = 0;
            GetWindowThreadProcessId(hwnd, &owner);
            if (owner == search->pid && IsWindowVisible(hwnd) && !GetWindow(hwnd, GW_OWNER))
                search->found->push_back(hwnd);
            return TRUE;
        },
        (LPARAM)&search);
    return found;
}

std::wstring CommandLineOf(HANDLE process) {
    using Query = LONG(NTAPI*)(HANDLE, int, PVOID, ULONG, PULONG);
    static auto query =
        (Query)GetProcAddress(GetModuleHandle(L"ntdll.dll"), "NtQueryInformationProcess");
    if (!query)
        return L"";
    std::vector<BYTE> buffer(65536);
    ULONG size = 0;
    // 60: ProcessCommandLineInformation, a UNICODE_STRING and its text.
    if (query(process, 60, buffer.data(), (ULONG)buffer.size(), &size) < 0)
        return L"";
    struct Text {
        USHORT length, maximum;
        PWSTR buffer;
    };
    auto* text = (Text*)buffer.data();
    if (!text->buffer || !text->length)
        return L"";
    return std::wstring(text->buffer, text->length / sizeof(WCHAR));
}

// The threads below (one may show a question for minutes) are kept track of.
// When the mod is unloaded, they are told to stop, their questions are
// closed, and they are waited for.
std::mutex g_jobLock;
std::vector<HANDLE> g_jobThreads;  // under g_jobLock
HANDLE g_jobStop;                  // set when the mod is unloaded

bool Stopping() {
    return WaitForSingleObject(g_jobStop, 0) == WAIT_OBJECT_0;
}

bool StartJobThread(LPTHREAD_START_ROUTINE proc, void* parameter) {
    std::lock_guard<std::mutex> guard(g_jobLock);
    if (!g_jobStop || Stopping())
        return false;
    // Those that ended are let go.
    std::erase_if(g_jobThreads, [](HANDLE thread) {
        if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0)
            return false;
        CloseHandle(thread);
        return true;
    });
    HANDLE thread = CreateThread(nullptr, 0, proc, parameter, 0, nullptr);
    if (!thread)
        return false;
    g_jobThreads.push_back(thread);
    return true;
}

// Waits for a process, or until the mod is unloaded: WAIT_OBJECT_0 when the
// process exited, WAIT_OBJECT_0 + 1 when the mod is unloaded.
DWORD WaitForJob(HANDLE process, DWORD ms) {
    HANDLE handles[2] = {process, g_jobStop};
    return WaitForMultipleObjects(2, handles, FALSE, ms);
}

void StopJobThreads() {
    std::vector<HANDLE> threads;
    {
        std::lock_guard<std::mutex> guard(g_jobLock);
        if (!g_jobStop)
            return;
        // No thread is started after this.
        SetEvent(g_jobStop);
        threads.swap(g_jobThreads);
    }
    for (HANDLE thread : threads) {
        // Its question is answered No (a message, OK); again until the
        // thread ends, in case it was about to show one.
        DWORD id = GetThreadId(thread);
        while (WaitForSingleObject(thread, 100) == WAIT_TIMEOUT)
            EnumThreadWindows(
                id,
                [](HWND hwnd, LPARAM) -> BOOL {
                    WCHAR cls[16] = L"";
                    GetClassName(hwnd, cls, 16);
                    if (!lstrcmpW(cls, L"#32770"))
                        PostMessage(hwnd, WM_COMMAND, GetDlgItem(hwnd, IDNO) ? IDNO : IDOK, 0);
                    return TRUE;
                },
                0);
        CloseHandle(thread);
    }
    CloseHandle(g_jobStop);
    g_jobStop = nullptr;
}

// A message of the mod, on its own thread, so that nothing waits for it.
DWORD WINAPI NoticeThreadProc(LPVOID parameter) {
    std::unique_ptr<std::wstring> text((std::wstring*)parameter);
    MessageBox(nullptr, text->c_str(), L"Restart app",
               MB_OK | MB_ICONINFORMATION | MB_TOPMOST | MB_SETFOREGROUND);
    return 0;
}

void Notice(const std::wstring& text) {
    auto* copy = new std::wstring(text);
    if (!StartJobThread(NoticeThreadProc, copy))
        delete copy;
}

// Whether the app still shows a window: any of its own that can be seen
// (one of a dialog too), or a frame with one of its windows inside (an app
// from the Store may have several).
bool AppShowsWindow(DWORD pid) {
    struct Search {
        DWORD pid;
        bool found;
    } search{pid, false};
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* search = (Search*)lp;
            if (!IsWindowVisible(hwnd))
                return TRUE;
            BOOL cloaked = FALSE;
            if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
                cloaked)
                return TRUE;
            DWORD owner = 0;
            GetWindowThreadProcessId(hwnd, &owner);
            if (owner != search->pid) {
                WCHAR cls[32] = L"";
                GetClassName(hwnd, cls, 32);
                HWND core = lstrcmpW(cls, L"ApplicationFrameWindow")
                                ? nullptr
                                : FindWindowEx(hwnd, nullptr, L"Windows.UI.Core.CoreWindow",
                                               nullptr);
                if (core)
                    GetWindowThreadProcessId(core, &owner);
            }
            if (owner != search->pid)
                return TRUE;
            search->found = true;
            return FALSE;
        },
        (LPARAM)&search);
    return search.found;
}

// The frames of an app from the Store that have a window of it inside.
std::vector<HWND> AppFrames(DWORD pid) {
    std::vector<HWND> frames;
    for (HWND frame = nullptr;
         (frame = FindWindowEx(nullptr, frame, L"ApplicationFrameWindow", nullptr)) != nullptr;) {
        HWND core = FindWindowEx(frame, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
        DWORD owner = 0;
        if (core && GetWindowThreadProcessId(core, &owner) && owner == pid)
            frames.push_back(frame);
    }
    return frames;
}

// Whether the app has an icon in the tray: one that keeps running there when
// its windows are closed.
bool AppInTray(DWORD pid) {
    std::lock_guard<std::mutex> guard(g_lock);
    for (const TrayIcon& icon : g_icons) {
        DWORD owner = 0;
        if (GetWindowThreadProcessId(icon.owner, &owner) && owner == pid)
            return true;
    }
    return false;
}

void RunRestart(std::unique_ptr<RestartJob> job);

DWORD WINAPI RestartThreadProc(LPVOID parameter) {
    RunRestart(std::unique_ptr<RestartJob>((RestartJob*)parameter));
    return 0;
}

void RunRestart(std::unique_ptr<RestartJob> job) {
    // Asked first, with Yes as the default button (unless that is turned off).
    std::wstring question = L"Restart " + job->name +
                            L"?\n\nIt closes as with its close button (it may ask to save "
                            L"first) and then starts again.";
    if ((settings.restartAsk &&
         MessageBox(nullptr, question.c_str(), L"Restart app",
                    MB_YESNO | MB_DEFBUTTON1 | MB_ICONQUESTION | MB_TOPMOST | MB_SETFOREGROUND) !=
             IDYES) ||
        Stopping()) {
        CloseHandle(job->process);
        return;
    }
    // All its windows close, as with their close buttons; for an app from
    // the Store, its frame.
    for (HWND hwnd : job->windows)
        PostMessage(hwnd, WM_CLOSE, 0, 0);
    Note(L"debugRestart", 1);
    // It exits, or, once it has no window left, stays running. An app that
    // still shows a window (one that asks to save) is waited for, a minute
    // at most. One without a window that lives in the tray, or is an app
    // from the Store (which Windows keeps for a while), is ended: its windows
    // are closed. Any other may still be saving: it is given more time, and
    // then ended only after a question (if questions are asked at all).
    DWORD start = GetTickCount(), windowless = 0;
    bool exited = false, declined = false;
    while (GetTickCount() - start < 60000) {
        DWORD wait = WaitForJob(job->process, 250);
        if (wait == WAIT_OBJECT_0) {
            exited = true;
            break;
        }
        if (wait == WAIT_OBJECT_0 + 1)
            break;
        if (AppShowsWindow(job->pid)) {
            windowless = 0;
            continue;
        }
        DWORD now = GetTickCount();
        if (!windowless)
            windowless = now ? now : 1;
        DWORD quiet = now - windowless;
        if (quiet < 4000 || !job->canEnd)
            continue;
        bool stays = job->frame || AppInTray(job->pid);
        if (!stays && quiet < 20000)
            continue;
        if (!stays && settings.restartAsk) {
            std::wstring text = job->name +
                                L" has closed its windows but is still running in the "
                                L"background.\n\nEnd it and start it again?";
            if (MessageBox(nullptr, text.c_str(), L"Restart app",
                           MB_YESNO | MB_DEFBUTTON1 | MB_ICONQUESTION | MB_TOPMOST |
                               MB_SETFOREGROUND) != IDYES ||
                Stopping()) {
                declined = true;
                break;
            }
        }
        if (WaitForSingleObject(job->process, 0) == WAIT_OBJECT_0 ||
            (TerminateProcess(job->process, 0) &&
             WaitForJob(job->process, 5000) == WAIT_OBJECT_0)) {
            Note(L"debugRestart", 5);
            exited = true;
        }
        break;
    }
    CloseHandle(job->process);
    // Not started again once the mod is turned off.
    if (declined || Stopping())
        return;
    if (!exited) {
        Note(L"debugRestart", 6);
        Notice(job->name + L" didn't close, so it wasn't started again.");
        return;
    }
    // A moment for what it leaves behind (its single instance lock).
    if (WaitForSingleObject(g_jobStop, 400) == WAIT_OBJECT_0)
        return;
    AllowSetForegroundWindow(ASFW_ANY);
    if (!job->appId.empty()) {
        std::wstring target = L"shell:AppsFolder\\" + job->appId;
        ShellExecute(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }
    std::wstring folder = job->exe.substr(0, job->exe.find_last_of(L'\\'));
    ShellExecute(nullptr, job->elevated ? L"runas" : L"open", job->exe.c_str(),
                 job->args.empty() ? nullptr : job->args.c_str(), folder.c_str(), SW_SHOWNORMAL);
    return;
}

void RestartActiveApp() {
    // The Win key let go next would count as Win alone and open the Start
    // menu: a key that does nothing (0xE8 is unassigned) is pressed with it.
    if (GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0) {
        INPUT none[2]{};
        for (int i = 0; i < 2; i++) {
            none[i].type = INPUT_KEYBOARD;
            none[i].ki.wVk = 0xE8;
            none[i].ki.dwFlags = i ? KEYEVENTF_KEYUP : 0;
            none[i].ki.dwExtraInfo = WIN_X_MARK;
        }
        SendInput(2, none, sizeof(INPUT));
    }
    HWND window = GetAncestor(GetForegroundWindow(), GA_ROOTOWNER);
    if (!window)
        return;
    WCHAR cls[64] = L"";
    GetClassName(window, cls, 64);
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    // An app from the Store is in a frame of another process; the app's own
    // window is inside it.
    if (!lstrcmpW(cls, L"ApplicationFrameWindow")) {
        HWND core = FindWindowEx(window, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
        if (!core)
            return;
        GetWindowThreadProcessId(core, &pid);
    }
    // The desktop, the taskbar and the Start menu: nothing to restart.
    if (!pid || !lstrcmpW(cls, L"Shell_TrayWnd") || !lstrcmpW(cls, L"Shell_SecondaryTrayWnd") ||
        !lstrcmpW(cls, L"Progman") || !lstrcmpW(cls, L"WorkerW") ||
        !lstrcmpW(cls, L"Windows.UI.Core.CoreWindow")) {
        Note(L"debugRestart", 2);
        return;
    }
    WCHAR title[128] = L"";
    GetWindowText(window, title, 128);
    std::wstring name = *title ? std::wstring(L"\u201C") + title + L"\u201D" : L"this app";
    // File Explorer windows are part of Explorer, which is the whole shell.
    if (pid == GetCurrentProcessId()) {
        Notice(L"File Explorer windows can't be restarted: they are part of Explorer.");
        return;
    }
    bool canEnd = true;
    HANDLE process = OpenProcess(
        PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE | PROCESS_TERMINATE, FALSE, pid);
    if (!process) {
        canEnd = false;
        process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, pid);
    }
    if (!process) {
        Note(L"debugRestart", 3);
        Notice(name + L" can't be restarted: Windows doesn't let the mod see how it was "
                      L"started.");
        return;
    }
    auto job = std::make_unique<RestartJob>();
    job->process = process;
    job->pid = pid;
    job->canEnd = canEnd;
    job->name = name;
    WCHAR path[MAX_PATH] = L"";
    DWORD len = MAX_PATH;
    if (QueryFullProcessImageName(process, 0, path, &len))
        job->exe = path;
    PCWSTR program = wcsrchr(path, L'\\');
    if (program && !lstrcmpiW(program + 1, L"explorer.exe")) {
        CloseHandle(process);
        Notice(L"File Explorer windows can't be restarted: they are part of Explorer.");
        return;
    }
    UINT32 idLen = 0;
    if (GetApplicationUserModelId(process, &idLen, nullptr) == ERROR_INSUFFICIENT_BUFFER &&
        idLen) {
        std::wstring id(idLen, L'\0');
        if (GetApplicationUserModelId(process, &idLen, id.data()) == ERROR_SUCCESS) {
            id.resize(lstrlenW(id.c_str()));
            job->appId = id;
        }
    }
    // The arguments: the command line after the program.
    std::wstring line = CommandLineOf(process);
    size_t at = 0;
    if (!line.empty() && line[0] == L'"') {
        size_t close = line.find(L'"', 1);
        at = close == std::wstring::npos ? line.size() : close + 1;
    } else if (!job->exe.empty() && line.size() >= job->exe.size() &&
               !_wcsnicmp(line.c_str(), job->exe.c_str(), job->exe.size())) {
        // Given without quotes, with spaces in it or not.
        at = job->exe.size();
    } else {
        at = line.find_first_of(L" \t");
        if (at == std::wstring::npos)
            at = line.size();
    }
    while (at < line.size() && (line[at] == L' ' || line[at] == L'\t'))
        at++;
    job->args = line.substr(at);
    HANDLE token = nullptr;
    if (OpenProcessToken(process, TOKEN_QUERY, &token)) {
        TOKEN_ELEVATION elevation{};
        DWORD size = 0;
        if (GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size))
            job->elevated = elevation.TokenIsElevated != 0;
        CloseHandle(token);
    }
    // Started again only if it can be: from the Store by its ID, or from a
    // program that is there.
    DWORD attributes = job->exe.empty() ? INVALID_FILE_ATTRIBUTES : GetFileAttributes(job->exe.c_str());
    if (job->appId.empty() &&
        (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY))) {
        CloseHandle(process);
        Note(L"debugRestart", 4);
        Notice(name + L" can't be restarted: the program it was started from wasn't found.");
        return;
    }
    job->windows = AppWindows(pid);
    if (!lstrcmpW(cls, L"ApplicationFrameWindow")) {
        job->frame = window;
        job->windows.push_back(window);
        for (HWND frame : AppFrames(pid))
            if (frame != window)
                job->windows.push_back(frame);
    }
    if (StartJobThread(RestartThreadProc, job.get()))
        job.release();
    else
        CloseHandle(process);
}

// The touch keyboard's own switch, as the taskbar's keyboard button uses it.
// It is there while the touch keyboard's helper (TabTip) runs; that is
// started first when it doesn't, which doesn't show the keyboard by itself.
const CLSID CLSID_TipInvocation = {
    0x4CE576FA, 0x83DC, 0x4F88, {0x95, 0x1C, 0x9D, 0x07, 0x82, 0xB4, 0xE3, 0x76}};
const IID IID_TipInvocation = {
    0x37C994E7, 0x432B, 0x4834, {0xA2, 0xF7, 0xDC, 0xE1, 0xF1, 0x3B, 0x83, 0x4B}};
struct TipInvocation : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Toggle(HWND wnd) = 0;
};
int g_keyboardTries;

void ToggleTouchKeyboard() {
    KillTimer(g_proxy, TIMER_KEYBOARD);
    winrt::com_ptr<TipInvocation> tip;
    if (SUCCEEDED(CoCreateInstance(CLSID_TipInvocation, nullptr,
                                   CLSCTX_INPROC_SERVER | CLSCTX_LOCAL_SERVER, IID_TipInvocation,
                                   tip.put_void())) &&
        tip) {
        tip->Toggle(GetDesktopWindow());
        return;
    }
    // Its helper isn't running: started, and tried again in a moment.
    if (g_keyboardTries++ < 4) {
        if (g_keyboardTries == 1) {
            WCHAR path[MAX_PATH];
            if (ExpandEnvironmentStrings(L"%CommonProgramFiles%\\microsoft shared\\ink\\TabTip.exe",
                                         path, MAX_PATH))
                ShellExecute(nullptr, L"open", path, nullptr, nullptr, SW_SHOWNORMAL);
        }
        SetTimer(g_proxy, TIMER_KEYBOARD, 400, nullptr);
    } else {
        Wh_Log(L"The touch keyboard couldn't be shown");
    }
}

// Apps with unsaved work aren't forced to close: Windows shows its own screen
// that lists them, as with the Start menu's own power button.
bool g_desktopPending;

// The numbers of the screens, each shown on its screen for a few seconds, as
// "Identify" in Settings does. The windows take no input and no keyboard, so
// the Start menu stays open.
std::vector<HWND> g_screenNumbers;

// A window that only shows a picture: over the other windows, without taking
// input or the keyboard.
HWND CreatePictureWindow() {
    return CreateWindowEx(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                              WS_EX_NOACTIVATE,
                          L"Static", nullptr, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, nullptr,
                          nullptr);
}

// The picture, a square with transparency, as the whole of such a window.
void SetPicture(HWND hwnd, POINT at, int side, HBITMAP picture) {
    HDC screenDc = GetDC(nullptr);
    if (HDC dc = picture ? CreateCompatibleDC(screenDc) : nullptr) {
        HGDIOBJ before = SelectObject(dc, picture);
        POINT from{0, 0};
        SIZE size{side, side};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd, screenDc, &at, &size, dc, &from, 0, &blend, ULW_ALPHA);
        SelectObject(dc, before);
        DeleteDC(dc);
    }
    ReleaseDC(nullptr, screenDc);
}

void HideScreenNumbers() {
    if (HWND proxy = g_proxy)
        KillTimer(proxy, TIMER_SCREENS);
    for (HWND hwnd : g_screenNumbers)
        DestroyWindow(hwnd);
    g_screenNumbers.clear();
}

void ShowScreenNumbers() {
    // A second click takes them away.
    bool shown = !g_screenNumbers.empty();
    HideScreenNumbers();
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartupInput input;
    if (shown || Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok)
        return;
    auto screens = Screens();
    auto hidden = unseen::Names();
    for (size_t i = 0; i < screens.size(); i++) {
        MONITORINFO info{sizeof(info)};
        UINT dpi = 96, dpiY = 96;
        if (!GetMonitorInfo(screens[i].second, &info) || unseen::Is(screens[i].second, hidden))
            continue;
        GetDpiForMonitor(screens[i].second, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
        // In the top right corner: the Start menu, which is over all other
        // windows, comes from the bottom, in the middle or on the left.
        int side = MulDiv(128, dpi, 96), margin = MulDiv(28, dpi, 96);
        RECT box{info.rcMonitor.right - margin - side, info.rcMonitor.top + margin,
                 info.rcMonitor.right - margin, info.rcMonitor.top + margin + side};
        HWND hwnd = CreatePictureWindow();
        if (!hwnd)
            continue;
        // A dark rounded tile with the number in white, with a light edge so
        // it shows on a dark window, too.
        HBITMAP picture = nullptr;
        {
            using namespace Gdiplus;
            Bitmap bitmap(side, side, PixelFormat32bppPARGB);
            Graphics g(&bitmap);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetTextRenderingHint(TextRenderingHintAntiAlias);
            float edge = side / 64.f, d = side * 0.36f, last = side - edge - d;
            GraphicsPath tile;
            tile.AddArc(edge, edge, d, d, 180, 90);
            tile.AddArc(last, edge, d, d, 270, 90);
            tile.AddArc(last, last, d, d, 0, 90);
            tile.AddArc(edge, last, d, d, 90, 90);
            tile.CloseFigure();
            // In the color the screen has on the icons of its windows.
            ScreenColor color = ColorOfScreen((int)i + 1);
            SolidBrush fill(Color(246, color.r, color.g, color.b));
            SolidBrush ink(Color(255, color.inkR, color.inkG, color.inkB));
            Pen rim(Color(150, color.inkR, color.inkG, color.inkB), edge);
            g.FillPath(&fill, &tile);
            g.DrawPath(&rim, &tile);
            FontFamily variable(L"Segoe UI Variable Display"), plain(L"Segoe UI");
            Font font(variable.IsAvailable() ? &variable : &plain, side * 0.62f, FontStyleBold,
                      UnitPixel);
            StringFormat center;
            center.SetAlignment(StringAlignmentCenter);
            center.SetLineAlignment(StringAlignmentCenter);
            WCHAR text[8];
            swprintf_s(text, L"%d", (int)i + 1);
            g.DrawString(text, -1, &font, RectF(0, 0, (float)side, (float)side), &center, &ink);
            bitmap.GetHBITMAP(Color(0, 0, 0, 0), &picture);
        }
        SetPicture(hwnd, {box.left, box.top}, side, picture);
        if (picture)
            DeleteObject(picture);
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        g_screenNumbers.push_back(hwnd);
    }
    Gdiplus::GdiplusShutdown(token);
    if (!g_screenNumbers.empty())
        SetTimer(g_proxy, TIMER_SCREENS, 3000, nullptr);
}

////////////////////////////////////////////////////////////////////////////////
// The light on the screen with the pointer: a small green one in the top
// right corner, with several screens. It takes no input.

HWND g_light;
HBITMAP g_lightPicture;
// What the picture shows, and the screen whose number it is.
int g_lightSide, g_lightNumber, g_lightScreens;
HMONITOR g_lightScreen;

// A circle in the color of the screen, with the number of the screen in the
// dark color that goes with it, and a thin darker edge, so that it shows on
// a light window too.
HBITMAP DrawLight(int side, int number) {
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok)
        return nullptr;
    HBITMAP picture = nullptr;
    {
        using namespace Gdiplus;
        Bitmap bitmap(side, side, PixelFormat32bppPARGB);
        Graphics g(&bitmap);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        float edge = side / 18.f, d = side - edge;
        ScreenColor color = ColorOfScreen(number);
        SolidBrush fill(Color(255, color.r, color.g, color.b));
        g.FillEllipse(&fill, edge / 2, edge / 2, d, d);
        Pen rim(Color(255, (BYTE)(color.r * 7 / 10), (BYTE)(color.g * 7 / 10),
                      (BYTE)(color.b * 7 / 10)),
                edge);
        g.DrawEllipse(&rim, edge / 2, edge / 2, d, d);
        if (number > 0) {
            // The digits as a shape, put by the middle of what is drawn of
            // them: a line of text is not centered around its digits.
            FontFamily variable(L"Segoe UI Variable Display"), plain(L"Segoe UI");
            WCHAR text[8];
            swprintf_s(text, L"%d", number);
            // A format of its own: the ready-made ones of the GDI+ header
            // are made once and kept, and after GdiplusShutdown below the
            // kept one is gone, which crashed Explorer at the next drawing.
            StringFormat format;
            GraphicsPath digits;
            digits.AddString(text, -1, variable.IsAvailable() ? &variable : &plain,
                             FontStyleRegular, side * 0.72f, PointF(0, 0), &format);
            RectF box;
            digits.GetBounds(&box);
            Matrix toMiddle;
            toMiddle.Translate(side / 2.f - (box.X + box.Width / 2),
                               side / 2.f - (box.Y + box.Height / 2));
            digits.Transform(&toMiddle);
            SolidBrush ink(Color(255, color.inkR, color.inkG, color.inkB));
            g.FillPath(&ink, &digits);
        }
        bitmap.GetHBITMAP(Color(0, 0, 0, 0), &picture);
    }
    Gdiplus::GdiplusShutdown(token);
    return picture;
}

// An app that fills the whole screen, as a video or a game does (a maximized
// window is not that, also where it has the size of the screen).
bool AppFillsScreen(HMONITOR screen) {
    HWND active = GetForegroundWindow();
    DWORD pid = 0;
    RECT rect;
    MONITORINFO info{sizeof(info)};
    return active && GetWindowThreadProcessId(active, &pid) && pid != GetCurrentProcessId() &&
           !IsZoomed(active) && GetWindowRect(active, &rect) && GetMonitorInfo(screen, &info) &&
           EqualRect(&rect, &info.rcMonitor);
}

void RemovePointerLight() {
    if (g_light)
        DestroyWindow(g_light);
    if (g_lightPicture)
        DeleteObject(g_lightPicture);
    g_light = nullptr;
    g_lightPicture = nullptr;
    g_lightSide = g_lightNumber = g_lightScreens = 0;
    g_lightScreen = nullptr;
}

// Puts the light on the screen of this point, or of the pointer.
void UpdatePointerLight(const POINT* at) {
    POINT point;
    if (at)
        point = *at;
    else
        GetCursorPos(&point);
    HMONITOR screen = MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    // With one screen that can be seen there is nothing to tell apart.
    auto hidden = settings.pointerLight ? unseen::Names() : std::vector<std::wstring>();
    if (!settings.pointerLight || unseen::SeenCount(hidden) < 2) {
        RemovePointerLight();
        return;
    }
    if (!GetMonitorInfo(screen, &info) || AppFillsScreen(screen) || unseen::Is(screen, hidden)) {
        if (g_light && IsWindowVisible(g_light))
            ShowWindow(g_light, SW_HIDE);
        return;
    }
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(screen, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    int side = MulDiv(16, dpi, 96), margin = MulDiv(1, dpi, 96);
    POINT place{info.rcMonitor.right - margin - side, info.rcMonitor.top + margin};
    if (!g_light)
        g_light = CreatePictureWindow();
    if (!g_light)
        return;
    // The number of the screen, looked up when the pointer comes to another
    // screen or the screens change.
    int screenCount = GetSystemMetrics(SM_CMONITORS), number = g_lightNumber;
    if (screen != g_lightScreen || screenCount != g_lightScreens) {
        number = 0;
        auto screens = Screens();
        for (size_t i = 0; i < screens.size(); i++)
            if (screens[i].second == screen)
                number = (int)i + 1;
        g_lightScreen = screen;
        g_lightScreens = screenCount;
    }
    bool drawn = side != g_lightSide || number != g_lightNumber || !g_lightPicture;
    if (drawn) {
        if (g_lightPicture)
            DeleteObject(g_lightPicture);
        g_lightPicture = DrawLight(side, number);
        g_lightSide = side;
        g_lightNumber = number;
    }
    RECT now{};
    GetWindowRect(g_light, &now);
    bool shown = IsWindowVisible(g_light);
    if (!drawn && shown && now.left == place.x && now.top == place.y &&
        now.right - now.left == side)
        return;
    SetPicture(g_light, place, side, g_lightPicture);
    // Over the other windows that stay on top, too.
    SetWindowPos(g_light, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void FollowPointerScreen(const POINT* at);

void DoAction(int action, int value) {
    GetCursorPos(&g_actionPoint);
    bool asks = action == ACTION_SHUTDOWN || action == ACTION_RESTART ||
                action == ACTION_SIGNOUT;
    if (asks && settings.powerConfirm) {
        WCHAR text[64];
        swprintf_s(text, L"%s now?", ActionName(action));
        if (MessageBox(nullptr, text, L"Start Menu Hub",
                       MB_ICONQUESTION | MB_YESNO | MB_TOPMOST | MB_SETFOREGROUND) != IDYES)
            return;
    }
    switch (action) {
        case ACTION_SHUTDOWN:
            EnableShutdownPrivilege();
            ExitWindowsEx(EWX_SHUTDOWN | EWX_POWEROFF | EWX_HYBRID_SHUTDOWN,
                          SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
            break;
        case ACTION_RESTART:
            EnableShutdownPrivilege();
            ExitWindowsEx(EWX_REBOOT, SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
            break;
        case ACTION_SIGNOUT:
            ExitWindowsEx(EWX_LOGOFF, 0);
            break;
        case ACTION_SLEEP:
            EnableShutdownPrivilege();
            SetSuspendState(FALSE, FALSE, FALSE);
            break;
        case ACTION_HIBERNATE:
            EnableShutdownPrivilege();
            SetSuspendState(TRUE, FALSE, FALSE);
            break;
        case ACTION_LOCK:
            LockWorkStation();
            break;
        case ACTION_QUICK_SETTINGS:
            PressWinKey('A', false);
            break;
        case ACTION_NOTIFICATIONS:
            PressWinKey('N', false);
            break;
        case ACTION_KEYBOARD:
            // The touch keyboard, shown or hidden. The Start menu closes
            // first, so that the keys go to the app that was used, and the
            // keyboard isn't hidden again as the Start menu goes.
            g_keyboardTries = 0;
            if (g_startVisible) {
                CloseStartMenu();
                SetTimer(g_proxy, TIMER_KEYBOARD, 350, nullptr);
            } else {
                SetTimer(g_proxy, TIMER_KEYBOARD, 10, nullptr);
            }
            break;
        case ACTION_CAST:
            if (!QuickAction({L"Microsoft.QuickAction.Cast"}, QA_PAGE))
                PressWinKey('K', false);
            break;
        case ACTION_SET_VOLUME:
            if (auto volume = AudioEndpoint()) {
                int v = value < 0 ? 0 : value > 100 ? 100 : value;
                volume->SetMasterVolumeLevelScalar(v / 100.f, nullptr);
                // Like the Windows slider: moving it up ends the mute.
                if (v > 0)
                    volume->SetMute(FALSE, nullptr);
            }
            break;
        case ACTION_TOGGLE_MUTE:
            if (auto volume = AudioEndpoint()) {
                BOOL muted = FALSE;
                volume->GetMute(&muted);
                volume->SetMute(!muted, nullptr);
            }
            SendState(true);
            break;
        case ACTION_SET_BRIGHTNESS:
            SetBrightness(value);
            break;
        case ACTION_TOGGLE_WIFI:
        case ACTION_TOGGLE_BLUETOOTH:
            SendState(true, action);
            break;
        case ACTION_VPN:
            // Connected: disconnected right away. Otherwise the page of
            // Windows that has the connections to choose from.
            if (!VpnConnected(nullptr, 0, true) &&
                !QuickAction({L"Microsoft.QuickAction.Vpn"}, QA_PAGE))
                OpenUri(L"ms-settings:network-vpn");
            SendState(true);
            break;
        case ACTION_ENERGY_SAVER:
            // Which of the two Windows shows depends on the power source.
            if (!QuickAction({L"Microsoft.QuickAction.EnergySaverAcOnly",
                              L"Microsoft.QuickAction.BatterySaver"},
                             QA_TOGGLE))
                OpenUri(L"ms-settings:batterysaver");
            SendState(true);
            break;
        case ACTION_NIGHT_LIGHT:
            if (NightLight(true) < 0 &&
                !QuickAction({L"Microsoft.QuickAction.BlueLightReduction"}, QA_TOGGLE))
                OpenUri(L"ms-settings:nightlight");
            SendState(true);
            break;
        case ACTION_AIRPLANE:
            ToggleAirplane();
            SendState(true);
            break;
        case ACTION_HOTSPOT:
            Hotspot(true);
            SendState(true);
            break;
        case ACTION_PROJECT:
            if (!QuickAction({L"Microsoft.QuickAction.ProjectL2"}, QA_PAGE))
                PressWinKey('P', false);
            break;
        case ACTION_LIVE_CAPTIONS:
            PressWinKey('L', true);
            break;
        case ACTION_ACCESSIBILITY:
            if (!QuickAction({L"Microsoft.QuickAction.Accessibility"}, QA_PAGE))
                OpenUri(L"ms-settings:easeofaccess");
            break;
        case ACTION_NEARBY_SHARING:
            if (!QuickAction({L"Microsoft.QuickAction.NearShare"}, QA_TOGGLE))
                OpenUri(L"ms-settings:crossdevice");
            SendState(true);
            break;
        case ACTION_PAGE_WIFI:
            if (!QuickAction({L"Microsoft.QuickAction.WiFi"}, QA_CHEVRON))
                OpenUri(L"ms-availablenetworks:");
            break;
        case ACTION_PAGE_BLUETOOTH:
            if (!QuickAction({L"Microsoft.QuickAction.Bluetooth"}, QA_CHEVRON))
                OpenUri(L"ms-settings:bluetooth");
            break;
        case ACTION_PAGE_SOUND:
            OpenUri(L"ms-settings:sound");
            break;
        case ACTION_CLOSE_START:
            CloseStartMenu();
            break;
        case ACTION_OPEN_START:
            FollowPointerScreen(nullptr);
            CloseStartMenu(true);
            break;
        case ACTION_WIN_X:
            OpenWinX();
            break;
        case ACTION_RESTART_APP:
            RestartActiveApp();
            break;
        case ACTION_SHOW_DESKTOP:
            // What Win+D does: all windows away, and back the next time. The
            // taskbar is asked for it with its own command for that; the
            // keys themselves would be taken by the Start menu that is still
            // closing.
            // Only once the Start menu is closed: while it closes, Windows
            // gives the keyboard back to the window that was used before,
            // and a window that comes forward brings all the others back.
            g_desktopPending = true;
            if (g_startVisible) {
                CloseStartMenu();
                SetTimer(g_proxy, TIMER_DESKTOP, 900, nullptr);
            } else {
                SetTimer(g_proxy, TIMER_DESKTOP, 10, nullptr);
            }
            break;
        case ACTION_POINTER:
            // Elsewhere in the Start menu than on an app's menu that is over
            // it (a press on that menu goes to the app): the menu is closed,
            // as it would close itself if it had the keyboard.
            if (g_menu.kind == MENU_OF_NATIVE && GetTickCount() - g_menu.since > 250)
                EndMenu();
            break;
        case ACTION_SETTINGS:
            ShellExecute(nullptr, L"open", L"ms-settings:", nullptr, nullptr, SW_SHOWNORMAL);
            break;
        case ACTION_SCREEN_NUMBERS:
            ShowScreenNumbers();
            break;
        case ACTION_SETTINGS_PAGE:
            if (value > 0 && value < (int)std::size(SETTINGS_PAGES))
                OpenUri(SETTINGS_PAGES[value].uri);
            break;
        case ACTION_TASK_MANAGER:
            // Over the Start menu, which closes as it comes forward.
            AllowApps();
            ShellExecute(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL);
            CloseStartMenu();
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// The taskbar.

LRESULT CALLBACK TaskbarSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == g_msgBand && msg) {
        // On the taskbar's thread, which may be allowed to do this.
        // Only between the two places the mod uses, and only the window the
        // mod is moving.
        HWND target = g_bandTarget;
        if (g_setWindowBand && target && (HWND)wp == target &&
            ((DWORD)lp == BAND_ABOVE_START || (DWORD)lp == BAND_OF_APPS) &&
            g_setWindowBand(target, nullptr, (DWORD)lp))
            return BAND_OK;
        return (LRESULT)GetLastError();
    }
    if (msg == WM_COPYDATA) {
        auto* cds = (COPYDATASTRUCT*)lp;
        // The header and the fields up to the tip are needed at least.
        if (cds && cds->dwData == 1 && cds->lpData && cds->cbData >= 32) {
            TrayNotifyData data{};
            memcpy(&data, cds->lpData, std::min<size_t>(cds->cbData, sizeof(data)));
            if (data.signature == TRAY_SIGNATURE)
                OnTrayNotify(data);
        }
    } else if (msg == WM_WINDOWPOSCHANGING && g_keepHidden) {
        // Whatever wants to show the taskbar: it stays hidden.
        ((WINDOWPOS*)lp)->flags &= ~SWP_SHOWWINDOW;
    } else if (msg == WM_WINDOWPOSCHANGING && g_winXHoldOn && hwnd == g_taskbar) {
        // Shown for the Win+X menu: held in view (unseen), not sliding.
        auto* pos = (WINDOWPOS*)lp;
        pos->flags &= ~SWP_NOMOVE;
        pos->x = g_winXHold.x;
        pos->y = g_winXHold.y;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void Subclass(HWND hwnd) {
    if (std::find(g_subclassed.begin(), g_subclassed.end(), hwnd) != g_subclassed.end())
        return;
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc, 0))
        g_subclassed.push_back(hwnd);
}

BOOL CALLBACK SecondaryProc(HWND hwnd, LPARAM lp) {
    WCHAR cls[32] = L"";
    GetClassName(hwnd, cls, 32);
    if (!lstrcmpW(cls, L"Shell_SecondaryTrayWnd"))
        ((std::vector<HWND>*)lp)->push_back(hwnd);
    return TRUE;
}

// "Automatically hide the taskbar" gives the windows the whole screen. The
// state it had is kept in the mod's storage, for each user (plus one, 0 means
// nothing kept), so it is put back also after a crash or a restart of
// Explorer.
void SetAutoHide(bool on) {
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = g_taskbar;
    UINT state = (UINT)SHAppBarMessage(ABM_GETSTATE, &abd);
    int saved = layouts::split::GetUserInt(L"savedAppBarState", 0);
    if (on) {
        if (!saved)
            layouts::split::SetUserInt(L"savedAppBarState", (int)state + 1);
        if (state & ABS_AUTOHIDE)
            return;
        abd.lParam = state | ABS_AUTOHIDE;
    } else {
        if (!saved)
            return;
        layouts::split::SetUserInt(L"savedAppBarState", 0);
        if ((UINT)(saved - 1) == state)
            return;
        abd.lParam = saved - 1;
    }
    SHAppBarMessage(ABM_SETSTATE, &abd);
}

// A hidden taskbar is shown again by Explorer at times, for example when the
// Start menu opens, in ways that can't all be refused. A cloaked window isn't
// drawn even while it is shown, so the taskbar never flashes up.
void Cloak(HWND hwnd, bool on) {
    BOOL value = on;
    DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &value, sizeof(value));
}

void RaiseSearch();

void ShowTaskbars() {
    RaiseSearch();
    // Back in its place first, if it was out of sight for the Win+X menu.
    if (g_winX.active)
        EndWinX();
    if (!g_hidden) {
        // Auto-hide left on from a time the mod wasn't turned off (Explorer
        // ended first): put back once.
        static bool leftoverChecked;
        if (!leftoverChecked) {
            leftoverChecked = true;
            SetAutoHide(false);
        }
        return;
    }
    g_hidden = false;
    g_keepHidden = false;
    SetAutoHide(false);
    for (HWND hwnd : g_subclassed) {
        if (!IsWindow(hwnd))
            continue;
        Cloak(hwnd, false);
        ShowWindow(hwnd, SW_SHOWNA);
    }
}

// The search window takes the place of the Start menu when something is
// typed there. Windows puts it above the place of the taskbar, like the Start
// menu: moved down by that gap as well. Explorer does it from outside (the
// mod doesn't run in the search program), when the window is placed.
struct {
    HWND hwnd;
    int shift;
} g_search;

bool IsSearchWindow(HWND hwnd) {
    // The programs that were looked at, so each is asked for its name once.
    // Forgotten after a while: a program that ended may leave its number to
    // another one.
    static std::vector<DWORD> search, other;
    static DWORD since;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hwnd, &pid) || !pid)
        return false;
    DWORD now = GetTickCount();
    if (now - since > 60000) {
        since = now;
        search.clear();
        other.clear();
    }
    if (std::find(search.begin(), search.end(), pid) != search.end())
        return true;
    if (std::find(other.begin(), other.end(), pid) != other.end())
        return false;
    bool isSearch = false;
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR path[MAX_PATH] = L"";
        DWORD len = MAX_PATH;
        if (QueryFullProcessImageName(process, 0, path, &len)) {
            const WCHAR* name = wcsrchr(path, L'\\');
            isSearch = !lstrcmpiW(name ? name + 1 : path, L"SearchHost.exe");
        }
        CloseHandle(process);
    }
    (isSearch ? search : other).push_back(pid);
    return isSearch;
}

void LowerSearch(HWND hwnd) {
    if (!settings.startAtEdge || !settings.hideTaskbar || !g_hidden || !IsSearchWindow(hwnd))
        return;
    RECT r;
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetWindowRect(hwnd, &r) || r.right - r.left < 100 || !GetMonitorInfo(mon, &mi))
        return;
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    // Only a gap of a taskbar's height.
    int gap = mi.rcMonitor.bottom - r.bottom;
    if (gap <= 0 || gap > MulDiv(100, dpi, 96))
        return;
    if (SetWindowPos(hwnd, nullptr, r.left, r.top + gap, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) {
        g_search.shift = g_search.hwnd == hwnd ? g_search.shift + gap : gap;
        g_search.hwnd = hwnd;
    }
}

// Back up, when the taskbar is shown again or the option is turned off, if
// the window is still where the mod put it.
void RaiseSearch() {
    HWND hwnd = g_search.hwnd;
    int shift = g_search.shift;
    g_search = {};
    RECT r;
    MONITORINFO mi{sizeof(mi)};
    if (!hwnd || shift <= 0 || !IsWindow(hwnd) || !GetWindowRect(hwnd, &r) ||
        !GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi) ||
        r.bottom != mi.rcMonitor.bottom)
        return;
    SetWindowPos(hwnd, nullptr, r.left, r.top - shift, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

////////////////////////////////////////////////////////////////////////////////
// The Start menu on the screen with the pointer. Windows opens the Start menu
// and the search on the main screen. Their windows are there while they are
// closed, too, and open where they are: they are put on the screen the
// pointer is on before they open.

struct Followed {
    HWND hwnd;
    RECT home;  // where Windows has it
    RECT set;   // where it was last seen or put
};
Followed g_startFollowed, g_searchFollowed;

// The place on another screen, in the units of each screen. A window that
// fills its screen keeps its distances to the edges. Another one keeps its
// size, as far as the screen has room for it, and its place from the middle
// and the bottom of the screen.
RECT PlaceOnScreen(const RECT& home, HMONITOR target, bool fills) {
    HMONITOR from = MonitorFromRect(&home, MONITOR_DEFAULTTONEAREST);
    MONITORINFO a{sizeof(a)}, b{sizeof(b)};
    if (from == target || !GetMonitorInfo(from, &a) || !GetMonitorInfo(target, &b))
        return home;
    UINT fromDpi = 96, toDpi = 96, unused = 96;
    GetDpiForMonitor(from, MDT_EFFECTIVE_DPI, &fromDpi, &unused);
    GetDpiForMonitor(target, MDT_EFFECTIVE_DPI, &toDpi, &unused);
    auto scaled = [&](int value) { return MulDiv(value, toDpi, fromDpi); };
    const RECT& s = a.rcMonitor;
    const RECT& t = b.rcMonitor;
    RECT place;
    if (fills) {
        place = {t.left + scaled(home.left - s.left), t.top + scaled(home.top - s.top),
                 t.right - scaled(s.right - home.right), t.bottom - scaled(s.bottom - home.bottom)};
    } else {
        int width = std::min<int>(scaled(home.right - home.left), t.right - t.left);
        int height = std::min<int>(scaled(home.bottom - home.top), t.bottom - t.top);
        int fromMiddle = scaled((home.left + home.right - s.left - s.right) / 2);
        int left = std::clamp<int>((t.left + t.right - width) / 2 + fromMiddle, t.left,
                                   t.right - width);
        int top = std::max<int>(t.bottom - scaled(s.bottom - home.bottom) - height, t.top);
        place = {left, top, left + width, top + height};
    }
    return place.right - place.left < 100 || place.bottom - place.top < 100 ? home : place;
}

// Puts a closed window on this screen, or back on its own one without a
// screen. Says whether nothing is left to do.
bool Follow(Followed& item, HWND hwnd, HMONITOR target, bool fills) {
    RECT now;
    if (!hwnd || !GetWindowRect(hwnd, &now) || now.right - now.left < 100)
        return true;
    HMONITOR here = MonitorFromRect(&now, MONITOR_DEFAULTTONEAREST);
    // New, or on another screen than the one it was put on: Windows placed
    // it, and that is its own place.
    if (item.hwnd != hwnd || here != MonitorFromRect(&item.set, MONITOR_DEFAULTTONEAREST)) {
        item.hwnd = hwnd;
        item.home = now;
    }
    item.set = now;
    if (!target)
        target = MonitorFromRect(&item.home, MONITOR_DEFAULTTONEAREST);
    // On the screen it is wanted on, it is left as it is there.
    if (here == target)
        return true;
    // Not while it is open.
    DWORD cloaked = 0;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) || !cloaked)
        return false;
    RECT place = PlaceOnScreen(item.home, target, fills);
    if (!SetWindowPos(hwnd, nullptr, place.left, place.top, place.right - place.left,
                      place.bottom - place.top, SWP_NOZORDER | SWP_NOACTIVATE))
        return false;
    GetWindowRect(hwnd, &item.set);
    return true;
}

// For the screen of this point, or of the pointer. With the option off, the
// windows go back to their own screen.
void FollowPointerScreen(const POINT* at) {
    bool on = settings.startOnPointerScreen && GetSystemMetrics(SM_CMONITORS) > 1;
    if (!on && !g_startFollowed.hwnd && !g_searchFollowed.hwnd)
        return;
    POINT point;
    if (at)
        point = *at;
    else
        GetCursorPos(&point);
    HMONITOR target = on ? MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST) : nullptr;
    // With the pointer on a screen nobody can see: on the main screen.
    if (target && unseen::Is(target))
        target = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    HWND search = nullptr;
    RECT rect;
    while ((search = FindWindowEx(nullptr, search, L"Windows.UI.Core.CoreWindow", nullptr)) !=
           nullptr)
        if (IsSearchWindow(search) && GetWindowRect(search, &rect) && rect.right - rect.left >= 100)
            break;
    bool startDone = Follow(g_startFollowed, StartWindow(), target, true);
    bool searchDone = Follow(g_searchFollowed, search, target, false);
    if (!on && startDone)
        g_startFollowed = {};
    if (!on && searchDone)
        g_searchFollowed = {};
}

// Puts the pointer on a screen so that it stays there: for a moment the
// moves of the mouse that would take it off that screen are dropped, and the
// place is looked at once more.
POINT g_jumpTo;

void JumpPointer(POINT to) {
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfo(MonitorFromPoint(to, MONITOR_DEFAULTTONEAREST), &info)) {
        g_holdLeft = info.rcMonitor.left;
        g_holdTop = info.rcMonitor.top;
        g_holdRight = info.rcMonitor.right;
        g_holdBottom = info.rcMonitor.bottom;
        g_holdMovesUntil = (GetTickCount() + 50) | 1;
    }
    SetCursorPos(to.x, to.y);
    g_jumpTo = to;
    if (g_proxy)
        SetTimer(g_proxy, TIMER_JUMP, 15, nullptr);
}

// A move that got through before the others were dropped has taken the
// pointer back to another screen: put there again.
void HoldJump() {
    if (g_proxy)
        KillTimer(g_proxy, TIMER_JUMP);
    POINT now;
    if (GetCursorPos(&now) && MonitorFromPoint(now, MONITOR_DEFAULTTONEAREST) !=
                                  MonitorFromPoint(g_jumpTo, MONITOR_DEFAULTTONEAREST))
        SetCursorPos(g_jumpTo.x, g_jumpTo.y);
}

// The pointer to the middle of the screen with this number, or of the screen
// after or before the one it is on, for the keys.
void PointerToScreen(int number) {
    SlowStep slow(L"moving the pointer to a screen");
    auto screens = Screens();
    auto hidden = unseen::Names();
    if (number == (int)SCREEN_NEXT || number == (int)SCREEN_BEFORE) {
        POINT at{};
        GetCursorPos(&at);
        HMONITOR now = MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST);
        size_t count = screens.size(), step = number == (int)SCREEN_NEXT ? 1 : count - 1;
        // From the pointer's screen (or, if that isn't known, so that
        // screen 1 comes first) to the next one that can be seen.
        size_t from = count ? (count - step) % count : 0;
        for (size_t i = 0; i < count; i++)
            if (screens[i].second == now)
                from = i;
        number = 0;
        for (size_t tries = 1; tries <= count && !number; tries++) {
            size_t to = (from + step * tries) % count;
            if (!unseen::Is(screens[to].second, hidden))
                number = (int)to + 1;
        }
    }
    MONITORINFO info{sizeof(info)};
    if (number < 1 || number > (int)screens.size() ||
        unseen::Is(screens[number - 1].second, hidden) ||
        !GetMonitorInfo(screens[number - 1].second, &info))
        return;
    POINT middle{(info.rcMonitor.left + info.rcMonitor.right) / 2,
                 (info.rcMonitor.top + info.rcMonitor.bottom) / 2};
    JumpPointer(middle);
    UpdatePointerLight(&middle);
    FollowPointerScreen(&middle);
}

// The pointer to the middle of a screen, if it is on another one. Not to a
// screen nobody can see. True: it was put there.
bool PointerToMiddle(HMONITOR monitor) {
    POINT at;
    MONITORINFO info{sizeof(info)};
    if (!monitor || !GetCursorPos(&at) ||
        monitor == MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST) ||
        !GetMonitorInfo(monitor, &info) || unseen::Is(monitor))
        return false;
    POINT middle{(info.rcMonitor.left + info.rcMonitor.right) / 2,
                 (info.rcMonitor.top + info.rcMonitor.bottom) / 2};
    JumpPointer(middle);
    return true;
}

// After a click on a window of the row: with the window on another screen
// than the pointer, the pointer goes to the middle of that screen, as after
// Alt+Tab.
void PointerToWindowScreen(HMONITOR monitor) {
    if (settings.pointerFollows && PointerToMiddle(monitor))
        UpdatePointerLight(nullptr);
}

// The Start menu opened: the pointer goes to the screen it is on, which is
// the main screen unless Windows opened it elsewhere. Nothing else is done
// here: the Start menu waits for what Explorer sends it next. True: the
// pointer was put there.
bool PointerToStartScreen() {
    if (!settings.pointerToStart || GetSystemMetrics(SM_CMONITORS) < 2)
        return false;
    HWND start = StartWindow();
    RECT rect;
    return PointerToMiddle(start && GetWindowRect(start, &rect) && rect.right - rect.left >= 100
                               ? MonitorFromWindow(start, MONITOR_DEFAULTTOPRIMARY)
                               : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY));
}

// Finds the taskbars of this process (again after Explorer made new ones, for
// example when a monitor was connected) and keeps them hidden.
void Tick() {
    static bool keyNoted;
    if (!keyNoted && g_iamKey) {
        keyNoted = true;
        Note(L"debugIamKey", 1);
    }
    // A flyout that was closed is back in its own place the next time.
    if (g_flyoutPlaced && !QuickSettingsWindow())
        g_flyoutPlaced = false;
    HWND taskbar = FindWindow(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    DWORD threadId = taskbar ? GetWindowThreadProcessId(taskbar, &pid) : 0;
    if (!taskbar || pid != GetCurrentProcessId())
        return;
    g_isShell = true;
    g_seenScreens = unseen::SeenCount();
    if (int mode = settings.restoreWindows) {
        std::vector<HWND> windows;
        EnumWindows(TaskEnumProc, (LPARAM)&windows);
        KeepWindowHomes(ScreensNow(), windows, GetTickCount(), mode);
    } else if (!g_homeScreens.empty()) {
        ForgetWindowHomes();
    }
    // Also after a change of the screens or the settings, and for an app that
    // now fills the screen.
    UpdatePointerLight(nullptr);
    FollowPointerScreen(nullptr);
    if (taskbar != g_taskbar) {
        g_taskbar = taskbar;
        g_subclassed.clear();
        g_readdAsked = false;
    }
    std::vector<HWND> all{taskbar};
    EnumThreadWindows(threadId, SecondaryProc, (LPARAM)&all);
    for (HWND hwnd : all)
        Subclass(hwnd);
    if (!g_readdAsked) {
        g_readdAsked = true;
        SetTimer(g_proxy, TIMER_READD, 2000, nullptr);
    }

    if (!settings.hideTaskbar) {
        if (g_winX.active)
            EndWinX();
        ShowTaskbars();
        return;
    }
    // Shown for the Win+X menu, until it closes.
    if (g_winX.active)
        return;
    g_hidden = true;
    g_keepHidden = true;
    SetAutoHide(true);
    for (HWND hwnd : all) {
        Cloak(hwnd, true);
        if (IsWindowVisible(hwnd))
            ShowWindow(hwnd, SW_HIDE);
    }
    // The search window, also when the moment it was placed was missed.
    if (settings.startAtEdge) {
        HWND core = nullptr;
        while ((core = FindWindowEx(nullptr, core, L"Windows.UI.Core.CoreWindow", nullptr)) !=
               nullptr)
            LowerSearch(core);
    } else {
        RaiseSearch();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Task View on one screen. Windows opens Task View on every screen, as one
// window of Explorer per screen, made anew each time. With the setting off,
// the ones on the screens without the pointer are hidden as they show: those
// screens stay as they are.

const WCHAR COVER_CLASS[] = L"XamlExplorerHostIslandWindow";
HWND g_taskViewKept;
std::vector<HWND> g_taskViewHidden;

// A visible window of Explorer of that kind that covers the whole of its
// screen. The title is read without asking the window's thread.
bool IsScreenCover(HWND hwnd, HMONITOR* monitor, WCHAR* title, int length) {
    WCHAR cls[48] = L"";
    DWORD pid = 0;
    RECT rect;
    MONITORINFO info{sizeof(info)};
    if (!IsWindowVisible(hwnd) || !GetClassName(hwnd, cls, 48) || lstrcmpW(cls, COVER_CLASS) ||
        !GetWindowThreadProcessId(hwnd, &pid) || pid != GetCurrentProcessId() ||
        !GetWindowRect(hwnd, &rect))
        return false;
    *monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfo(*monitor, &info) || !EqualRect(&rect, &info.rcMonitor))
        return false;
    title[0] = 0;
    InternalGetWindowText(hwnd, title, length);
    return true;
}

// Windows gives the keyboard to Task View's window on the main screen: when
// that one is hidden, the one that is left gets it.
void MoveTaskViewKeyboard() {
    HWND active = GetForegroundWindow();
    if (IsWindow(g_taskViewKept) && IsWindowVisible(g_taskViewKept) &&
        std::find(g_taskViewHidden.begin(), g_taskViewHidden.end(), active) !=
            g_taskViewHidden.end())
        SetForegroundWindow(g_taskViewKept);
}

void TaskViewShown(HWND shown) {
    HMONITOR monitor;
    WCHAR title[64], other[64];
    if (!settings.taskViewOneScreen || GetSystemMetrics(SM_CMONITORS) < 2 ||
        !IsScreenCover(shown, &monitor, title, 64))
        return;
    // Task View is told from Explorer's other windows of this kind (Alt+Tab,
    // the snap suggestions) by having one per screen, with the same title, in
    // any language.
    POINT pointer;
    GetCursorPos(&pointer);
    HMONITOR mine = MonitorFromPoint(pointer, MONITOR_DEFAULTTONEAREST);
    HWND kept = nullptr, hwnd = nullptr;
    std::vector<HWND> others;
    while ((hwnd = FindWindowEx(nullptr, hwnd, COVER_CLASS, nullptr)) != nullptr) {
        if (!IsScreenCover(hwnd, &monitor, other, 64) || lstrcmpW(other, title))
            continue;
        if (monitor == mine)
            kept = hwnd;
        else
            others.push_back(hwnd);
    }
    if (!kept || others.empty())
        return;
    g_taskViewKept = kept;
    for (HWND one : others)
        if (std::find(g_taskViewHidden.begin(), g_taskViewHidden.end(), one) ==
            g_taskViewHidden.end())
            g_taskViewHidden.push_back(one);
    MoveTaskViewKeyboard();
    // Without waiting for the windows' thread.
    for (HWND one : others)
        ShowWindowAsync(one, SW_HIDE);
    // Once more in a moment, in case Windows gives the keyboard only then.
    SetTimer(g_proxy, TIMER_TASK_VIEW, 200, nullptr);
}

////////////////////////////////////////////////////////////////////////////////
// The quick settings flyout: it opens above the place of the taskbar. Moved
// down so that it keeps only its usual distance to the screen edge.

void CALLBACK FlyoutEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD,
                              DWORD) {
    if (idObject != OBJID_WINDOW || !hwnd)
        return;
    WCHAR cls[48] = L"";
    if (!GetClassName(hwnd, cls, 48))
        return;
    if (event == EVENT_OBJECT_SHOW && g_menu.kind == MENU_OF_NATIVE)
        NativeMenuShown(hwnd);
    if (!lstrcmpW(cls, COVER_CLASS)) {
        if (event == EVENT_OBJECT_SHOW)
            TaskViewShown(hwnd);
        return;
    }
    if (!lstrcmpW(cls, L"Windows.UI.Core.CoreWindow")) {
        LowerSearch(hwnd);
        return;
    }
    if (lstrcmpW(cls, L"ControlCenterWindow"))
        return;
    if (g_flyoutPlaced) {
        // Windows moves the flyout back when a page changes its height.
        if (IsWindowVisible(hwnd))
            PlaceFlyout(hwnd);
        return;
    }
    if (!settings.flyoutAtEdge || !settings.hideTaskbar)
        return;
    RECT r;
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!IsWindowVisible(hwnd) || !GetWindowRect(hwnd, &r) || !GetMonitorInfo(mon, &mi))
        return;
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    int target = mi.rcMonitor.bottom - MulDiv(12, dpi, 96);
    // Only a flyout that rests a taskbar's height above the edge, not one that
    // is sliding in or is somewhere else.
    if (r.bottom >= target - 2 || r.bottom < mi.rcMonitor.bottom - MulDiv(110, dpi, 96))
        return;
    SetWindowPos(hwnd, nullptr, r.left, r.top + target - r.bottom, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

////////////////////////////////////////////////////////////////////////////////
// The thread.

// Whether a window is the Start menu part's: its class, in the Start menu's
// own program, the one in the Windows folder.
bool IsStartMenuWindow(HWND hwnd) {
    WCHAR cls[64] = L"";
    DWORD pid = 0;
    if (!IsWindow(hwnd) || !GetClassName(hwnd, cls, 64) || lstrcmpW(cls, START_CLASS) ||
        !GetWindowThreadProcessId(hwnd, &pid) || !pid)
        return false;
    bool ok = false;
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR path[MAX_PATH] = L"", windows[MAX_PATH] = L"";
        DWORD len = MAX_PATH;
        UINT windowsLen = GetWindowsDirectory(windows, MAX_PATH);
        if (QueryFullProcessImageName(process, 0, path, &len) && windowsLen &&
            windowsLen < MAX_PATH - 1 && !_wcsnicmp(path, windows, windowsLen) &&
            path[windowsLen] == L'\\') {
            PCWSTR name = wcsrchr(path, L'\\');
            ok = name && !lstrcmpiW(name + 1, L"StartMenuExperienceHost.exe");
        }
        CloseHandle(process);
    }
    return ok;
}

LRESULT CALLBACK ProxyProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == g_msgHello && msg) {
        HWND client = (HWND)wp;
        if (!IsStartMenuWindow(client)) {
            Wh_Log(L"A Hello not from the Start menu was ignored");
            return 0;
        }
        // The number for its messages, to that window only.
        UINT32 token = g_token;
        COPYDATASTRUCT cds{};
        cds.dwData = TOKEN_MAGIC;
        cds.cbData = sizeof(token);
        cds.lpData = &token;
        DWORD_PTR result = 0;
        SendMessageTimeout(client, WM_COPYDATA, (WPARAM)hwnd, (LPARAM)&cds, SMTO_ABORTIFHUNG,
                           1000, &result);
        g_client = client;
        bool opened = lp != 0 && !g_startVisible;
        g_startVisible = lp != 0;
        WatchKeys(g_startVisible && settings.closeOnAlt);
        bool jumped = opened && PointerToStartScreen();
        if (g_startVisible) {
            SlowStep slow(L"sending the Start menu what it shows");
            Push();
            SendTasks(true);
            SendState(true);
            SetTimer(hwnd, TIMER_STATE, 1000, nullptr);
            // After that, so the Start menu is not kept waiting.
            if (jumped)
                UpdatePointerLight(nullptr);
        } else {
            KillTimer(hwnd, TIMER_STATE);
            // A click that waited for this: passed on once the window that
            // was used before has the keyboard again.
            if (g_pendingClick.waiting)
                SetTimer(hwnd, TIMER_CLICK, 80, nullptr);
            if (g_desktopPending)
                SetTimer(hwnd, TIMER_DESKTOP, 250, nullptr);
            // A menu that was open closes with the Start menu. Unless the
            // Start menu closed right after the click, which is the app
            // taking the keyboard for its menu: the menu is what stays then.
            EndMenu(g_menu.kind != MENU_OF_NATIVE || GetTickCount() - g_menu.since > 700);
        }
        return 0;
    }
    UINT32 value = 0;
    if (msg == g_msgMenu && msg) {
        if (FromStartMenu(wp, &value))
            OnMenuChoice(value, (int)lp);
        return 0;
    }
    if (msg == g_msgClick && msg) {
        if (FromStartMenu(wp, &value))
            OnClick(value, (int)lp);
        return 0;
    }
    if (msg == g_msgAction && msg) {
        if (!FromStartMenu(wp, &value))
            return 0;
        // A slider that is dragged sends many values: only the last one of
        // those that wait is set.
        MSG next;
        while ((value == ACTION_SET_VOLUME || value == ACTION_SET_BRIGHTNESS) &&
               PeekMessage(&next, hwnd, g_msgAction, g_msgAction, PM_NOREMOVE) &&
               next.wParam == wp) {
            PeekMessage(&next, hwnd, g_msgAction, g_msgAction, PM_REMOVE);
            lp = next.lParam;
        }
        DoAction((int)value, (int)lp);
        return 0;
    }
    switch (msg) {
        case WM_POWERBROADCAST:
            if (wp == PBT_POWERSETTINGCHANGE && lp) {
                auto* setting = (POWERBROADCAST_SETTING*)lp;
                if (setting->DataLength >= sizeof(DWORD)) {
                    DWORD value = *(DWORD*)setting->Data;
                    if (IsEqualGUID(setting->PowerSetting, POWER_SAVING_STATUS))
                        g_powerSaving = value;
                    else if (IsEqualGUID(setting->PowerSetting, ENERGY_SAVER_STATUS))
                        g_energySaver = value;
                    if (g_startVisible)
                        SendState(false);
                }
            }
            return TRUE;
        case WM_APP_POINTER:
            if (g_isShell) {
                SlowStep slow(L"following the pointer to another screen");
                POINT at{(int)wp, (int)lp};
                UpdatePointerLight(&at);
                FollowPointerScreen(&at);
            }
            return 0;
        case WM_APP_TRAY_DOUBLE:
            OnTrayDouble();
            return 0;
        case WM_APP_SCREEN_KEY:
            // lp: when the key was pressed.
            if (GetTickCount() - (DWORD)lp >= 50)
                Wh_Log(L"Slow: a pointer key waited %u ms", GetTickCount() - (DWORD)lp);
            if (g_isShell)
                PointerToScreen((int)wp);
            return 0;
        case WM_APP_WINDOW_KEY:
            if (g_isShell)
                WindowToScreen((HWND)lp, (int)wp);
            return 0;
        case WM_APP_CHANGED:
            // Once for all the changes of a moment.
            SetTimer(hwnd, TIMER_PUSH, 300, nullptr);
            return 0;
        case WM_TIMER:
            if (wp == TIMER_TICK) {
                Tick();
            } else if (wp == TIMER_STATE) {
                if (settings.quickControls && settings.trayInStart)
                    SendState(false);
                SendTasks(false);
            } else if (wp == TIMER_CLICK) {
                FlushClick();
            } else if (wp == TIMER_DESKTOP) {
                KillTimer(hwnd, TIMER_DESKTOP);
                if (g_desktopPending && g_taskbar)
                    PostMessage(g_taskbar, WM_COMMAND, 407, 0);
                g_desktopPending = false;
            } else if (wp == TIMER_SCREENS) {
                HideScreenNumbers();
            } else if (wp == TIMER_JUMP) {
                HoldJump();
            } else if (wp == TIMER_TASK_VIEW) {
                KillTimer(hwnd, TIMER_TASK_VIEW);
                MoveTaskViewKeyboard();
                g_taskViewHidden.clear();
            } else if (wp == TIMER_KEYBOARD) {
                ToggleTouchKeyboard();
            } else if (wp == TIMER_WIN_X) {
                WinXTick();
            } else if (wp == TIMER_NATIVE) {
                NativeTick();
            } else if (wp == TIMER_MENU) {
                EndMenu();
            } else if (wp == TIMER_PUSH) {
                KillTimer(hwnd, TIMER_PUSH);
                Push();
            } else if (wp == TIMER_READD) {
                // The icons added before the mod started: the apps add them
                // again when they are told that the taskbar was created.
                KillTimer(hwnd, TIMER_READD);
                SendNotifyMessage(HWND_BROADCAST, RegisterWindowMessage(L"TaskbarCreated"), 0,
                                  0);
            }
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

DWORD WINAPI ThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    // For the audio, WMI and radio interfaces. Their calls wait for the
    // answer, which this kind of apartment allows.
    bool comReady = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    // The number the Start menu part is given (never 0, which means none).
    UINT32 token = 0;
    while (!token)
        if (!BCRYPT_SUCCESS(BCryptGenRandom(nullptr, (PUCHAR)&token, sizeof(token),
                                            BCRYPT_USE_SYSTEM_PREFERRED_RNG))) {
            Wh_Log(L"No random number: the Start menu part isn't listened to");
            break;
        }
    g_token = token;
    HINSTANCE inst = GetModuleHandle(nullptr);
    WNDCLASS wc{};
    wc.lpfnWndProc = ProxyProc;
    wc.hInstance = inst;
    wc.lpszClassName = EXPLORER_CLASS;
    RegisterClass(&wc);
    g_proxy = CreateWindowEx(0, EXPLORER_CLASS, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                             inst, nullptr);
    if (!g_proxy) {
        Wh_Log(L"The Explorer window wasn't created: %u", GetLastError());
        UnregisterClass(EXPLORER_CLASS, inst);
        if (comReady)
            CoUninitialize();
        return 0;
    }
    // The Start menu runs with fewer rights; its messages are let through.
    for (UINT msg : {g_msgHello, g_msgClick, g_msgAction, g_msgMenu})
        ChangeWindowMessageFilterEx(g_proxy, msg, MSGFLT_ALLOW, nullptr);

    HWINEVENTHOOK showHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr,
                                             FlyoutEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK moveHook =
        SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                        FlyoutEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    RestoreEnergySaverLevels();
    HPOWERNOTIFY powerSaving =
        RegisterPowerSettingNotification(g_proxy, &POWER_SAVING_STATUS, DEVICE_NOTIFY_WINDOW_HANDLE);
    HPOWERNOTIFY energySaver =
        RegisterPowerSettingNotification(g_proxy, &ENERGY_SAVER_STATUS, DEVICE_NOTIFY_WINDOW_HANDLE);
    g_keyThread = CreateThread(nullptr, 0, KeyThreadProc, nullptr, 0, &g_keyThreadId);
    Tick();
    SetTimer(g_proxy, TIMER_TICK, 1000, nullptr);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    StopKeyThread();
    EndMenu();
    if (powerSaving)
        UnregisterPowerSettingNotification(powerSaving);
    if (energySaver)
        UnregisterPowerSettingNotification(energySaver);
    if (showHook)
        UnhookWinEvent(showHook);
    if (moveHook)
        UnhookWinEvent(moveHook);
    ShowTaskbars();
    for (HWND hwnd : g_subclassed)
        if (IsWindow(hwnd))
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc);
    g_subclassed.clear();
    HideScreenNumbers();
    RemovePointerLight();
    // The Start menu and the search back on their own screen.
    settings.startOnPointerScreen = false;
    FollowPointerScreen(nullptr);
    HWND proxy = g_proxy;
    g_proxy = nullptr;
    g_token = 0;
    DestroyWindow(proxy);
    UnregisterClass(EXPLORER_CLASS, inst);
    {
        std::lock_guard<std::mutex> guard(g_lock);
        for (TrayIcon& icon : g_icons)
            if (icon.icon)
                DestroyIcon(icon.icon);
        g_icons.clear();
    }
    FreeStoreIcons();
    for (PinnedApp& app : g_pinned)
        if (app.icon)
            DestroyIcon(app.icon);
    g_pinned.clear();
    g_pinnedData.clear();
    g_wmi = nullptr;
    if (comReady)
        CoUninitialize();
    return 0;
}

// Where File Explorer opens to, for all of Windows. Windows keeps a choice of
// Home, This PC and Downloads; any other folder is the command of the new
// window of the "This PC" item of the current user. What the mod changed is
// noted in its storage and put back when it is turned off or set back to
// "As Windows sets it".
constexpr WCHAR ADVANCED_KEY[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
constexpr WCHAR LAUNCHER_KEY[] = L"Software\\Classes\\CLSID\\{52205fd8-5dfb-447d-801a-d0b52f2e83e1}";

// The value of LaunchTo before the mod set it: 0 when there was none; -1 when
// the mod hasn't set it.
void SetLaunchTo(int value) {
    int before = layouts::split::GetUserInt(L"launchToBefore", -1);
    if (value) {
        if (before == -1) {
            DWORD old = 0, size = sizeof(old);
            if (RegGetValue(HKEY_CURRENT_USER, ADVANCED_KEY, L"LaunchTo", RRF_RT_REG_DWORD,
                            nullptr, &old, &size) != ERROR_SUCCESS)
                old = 0;
            layouts::split::SetUserInt(L"launchToBefore", (int)old);
        }
        DWORD data = (DWORD)value;
        RegSetKeyValue(HKEY_CURRENT_USER, ADVANCED_KEY, L"LaunchTo", REG_DWORD, &data,
                       sizeof(data));
    } else if (before != -1) {
        if (before) {
            DWORD data = (DWORD)before;
            RegSetKeyValue(HKEY_CURRENT_USER, ADVANCED_KEY, L"LaunchTo", REG_DWORD, &data,
                           sizeof(data));
        } else {
            RegDeleteKeyValue(HKEY_CURRENT_USER, ADVANCED_KEY, L"LaunchTo");
        }
        layouts::split::SetUserInt(L"launchToBefore", -1);
    }
}

// The folder, or none. The key is the mod's only when the mod made it.
void SetLaunchFolder(const std::wstring& folder) {
    bool ours = layouts::split::GetUserInt(L"launcherKey", 0);
    if (folder.empty()) {
        if (ours) {
            RegDeleteTree(HKEY_CURRENT_USER, LAUNCHER_KEY);
            RegDeleteKey(HKEY_CURRENT_USER, LAUNCHER_KEY);
            layouts::split::SetUserInt(L"launcherKey", 0);
        }
        return;
    }
    if (!ours) {
        HKEY existing;
        if (RegOpenKeyEx(HKEY_CURRENT_USER, LAUNCHER_KEY, 0, KEY_READ, &existing) ==
            ERROR_SUCCESS) {
            RegCloseKey(existing);
            Wh_Log(L"The File Explorer folder is set by something else, left as it is");
            return;
        }
        layouts::split::SetUserInt(L"launcherKey", 1);
    }
    std::wstring command = L"explorer.exe \"" + folder + L"\"";
    std::wstring key = std::wstring(LAUNCHER_KEY) + L"\\shell\\opennewwindow\\command";
    RegSetKeyValue(HKEY_CURRENT_USER, key.c_str(), nullptr, REG_SZ, command.c_str(),
                   (DWORD)((command.size() + 1) * sizeof(WCHAR)));
    // Empty: the command above is run, not the usual handler.
    RegSetKeyValue(HKEY_CURRENT_USER, key.c_str(), L"DelegateExecute", REG_SZ, L"",
                   sizeof(WCHAR));
}

void ApplyExplorerStart(bool off) {
    int launchTo = 0;
    std::wstring folder;
    if (!off && Wh_GetIntSetting(L"startMenuHub")) {
        PCWSTR opens = Wh_GetStringSetting(L"system.explorerOpens");
        if (!lstrcmpW(opens, L"home"))
            launchTo = 2;
        else if (!lstrcmpW(opens, L"thisPC"))
            launchTo = 1;
        else if (!lstrcmpW(opens, L"downloads"))
            launchTo = 3;
        else if (!lstrcmpW(opens, L"folder")) {
            PCWSTR path = Wh_GetStringSetting(L"system.explorerFolder");
            WCHAR expanded[MAX_PATH] = L"";
            if (ExpandEnvironmentStrings(path, expanded, MAX_PATH) && *expanded) {
                folder = expanded;
                // Not a quote escaped by a backslash at the end.
                if (folder.back() == L'\\')
                    folder += L'.';
                DWORD attributes = GetFileAttributes(folder.c_str());
                if (attributes == INVALID_FILE_ATTRIBUTES ||
                    !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    Wh_Log(L"Not a folder: %s", folder.c_str());
                    folder.clear();
                }
            }
            Wh_FreeStringSetting(path);
        }
        Wh_FreeStringSetting(opens);
    }
    SetLaunchTo(launchTo);
    SetLaunchFolder(folder);
}

bool Start() {
    ApplyExplorerStart(false);
    g_jobStop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void Stop() {
    ApplyExplorerStart(true);
    StopJobThreads();
    if (!g_thread)
        return;
    // Posting fails until the thread has created its message queue.
    while (!PostThreadMessage(g_threadId, WM_QUIT, 0, 0) &&
           WaitForSingleObject(g_thread, 10) == WAIT_TIMEOUT) {
    }
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

void SettingsChanged() {
    ApplyExplorerStart(false);
    if (g_proxy)
        PostMessage(g_proxy, WM_TIMER, TIMER_TICK, 0);
}

}  // namespace explorer

////////////////////////////////////////////////////////////////////////////////
// The Start menu part. Everything runs on the Start menu's UI thread.

namespace start {

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuc = winrt::Windows::UI::Core;

// The handlers on the mod's own elements and timers. The Start menu can keep
// an element for a while after it was taken out (until it draws again, which
// it doesn't while it is closed), and lets go of the element's handlers only
// then. After the mod was unloaded that is a call into code that is gone,
// which crashed the Start menu. So each handler is kept here with the means
// to take it off its element, and all are taken off before the mod goes.
struct KeptHandler {
    winrt::weak_ref<winrt::Windows::Foundation::IInspectable> source;
    std::shared_ptr<void> revoker;
};
[[clang::no_destroy]] std::vector<KeptHandler> g_handlers;
size_t g_handlersCheck = 256;

template <typename Revoker>
void KeepHandler(const winrt::Windows::Foundation::IInspectable& source, Revoker&& revoker) {
    // Now and then: the ones whose element is gone are forgotten.
    if (g_handlers.size() >= g_handlersCheck) {
        std::erase_if(g_handlers, [](const KeptHandler& kept) { return !kept.source.get(); });
        g_handlersCheck = std::max<size_t>(256, g_handlers.size() * 2);
    }
    g_handlers.push_back({winrt::make_weak(source),
                          std::make_shared<std::decay_t<Revoker>>(std::move(revoker))});
}

void RevokeHandlers() {
    g_handlers.clear();
    g_handlersCheck = 256;
}

struct Icon {
    UINT32 key;
    UINT32 flags;
    std::wstring tip;
    std::vector<BYTE> px;
};

std::atomic<bool> g_unloading;
bool g_ready, g_darkTheme;

// A callback of the Start menu's UI: an error in it would end the Start menu.
template <typename F>
void Guarded(const WCHAR* what, F&& work) {
    try {
        work();
    } catch (...) {
        Wh_Log(L"Failed: %s", what);
    }
}

// Work queued to run later on the UI thread. Counted: the mod isn't unloaded
// while some of it still waits (see ModUninit).
std::atomic<int> g_queued;

template <typename F>
void Queue(wuc::CoreDispatcher const& dispatcher, wuc::CoreDispatcherPriority priority,
           F&& work) {
    g_queued++;
    try {
        dispatcher.RunAsync(priority, [work = std::forward<F>(work)] {
            Guarded(L"queued work", work);
            g_queued--;
        });
    } catch (...) {
        g_queued--;
        Wh_Log(L"Queuing failed");
    }
}
HWND g_client;
std::vector<Icon> g_icons;
winrt::event_token g_visibleToken, g_activatedToken;

// What the mod added to the Start menu or changed in it, to undo it.
//
// The mod's references to objects of the Start menu aren't released when the
// process exits (no_destroy): by then the Start menu's UI is torn down. They
// are released by Uninit, on the UI thread, when the mod is turned off.
[[clang::no_destroy]] winrt::weak_ref<wux::FrameworkElement> g_startFrame, g_powerButton;
[[clang::no_destroy]] winrt::weak_ref<wuxc::Panel> g_mainContent, g_powerParent;
[[clang::no_destroy]] wuxc::Border g_tray{nullptr};
[[clang::no_destroy]] wuxc::VariableSizedWrapGrid g_trayItems{nullptr};

// The quick controls.
struct Tile {
    wuxc::StackPanel root{nullptr};
    wuxc::Border back{nullptr};
    wuxc::Button button{nullptr};
    wuxc::FontIcon glyph{nullptr}, arrow{nullptr};
    // The name under the tile: pictures (characters of the icon font) and
    // text, next to each other in one line that moves as a whole.
    wuxc::StackPanel line{nullptr};
    wuxc::TextBlock pictures{nullptr}, label{nullptr};
    // Pictures with battery levels: pictures and text pieces in a row, since
    // the icon font has no digits and the text font no pictures.
    wuxc::StackPanel badges{nullptr};
    wuxm::TranslateTransform shift{nullptr};
    wuxm::Animation::Storyboard scroll{nullptr};
    std::wstring text;
};
[[clang::no_destroy]] Tile g_tiles[ACTION_COUNT];
[[clang::no_destroy]] wuxc::Slider g_volumeSlider{nullptr}, g_brightnessSlider{nullptr};
[[clang::no_destroy]] wux::FrameworkElement g_brightnessRow{nullptr}, g_volumeRow{nullptr};
[[clang::no_destroy]] wuxc::FontIcon g_volumeGlyph{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_batteryText{nullptr};
WireState g_state;
bool g_haveState, g_updatingQuick;
DWORD g_sliderMoved;

// The clock and the pinned apps.
bool g_compactOn;
double g_compactScale = 1;
void UpdateBattery();
void HeaderResized();
void ResetLift();
[[clang::no_destroy]] wuxc::StackPanel g_header{nullptr};
// The rows of the open windows, each a centered row of buttons.
[[clang::no_destroy]] wuxc::StackPanel g_taskItems{nullptr};
[[clang::no_destroy]] wuxc::Grid g_tileGrid{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_clock{nullptr};
[[clang::no_destroy]] wux::DispatcherTimer g_clockTimer{nullptr};
[[clang::no_destroy]] winrt::weak_ref<wuxc::ListViewBase> g_pinnedList;
winrt::event_token g_pinnedToken;
[[clang::no_destroy]] wuxc::StackPanel g_powerPanel{nullptr};
std::optional<wux::Thickness> g_frameMargin;
winrt::event_token g_frameSizeToken;
double g_trayHeight;
[[clang::no_destroy]] wux::DispatcherTimer g_retryTimer{nullptr};
int g_retries;

////////////////////////////////////////////////////////////////////////////////
// To Explorer.

// The Explorer part's window. Every Explorer process has one (folder windows
// can run in their own process); the one of the process with the taskbar is
// meant.
HWND FindExplorerPart() {
    DWORD shellPid = 0;
    GetWindowThreadProcessId(FindWindow(L"Shell_TrayWnd", nullptr), &shellPid);
    HWND proxy = nullptr, first = nullptr;
    while ((proxy = FindWindowEx(HWND_MESSAGE, proxy, EXPLORER_CLASS, nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(proxy, &pid);
        if (pid == shellPid)
            return proxy;
        if (!first)
            first = proxy;
    }
    return shellPid ? nullptr : first;
}

// The number Explorer gave for the messages (see TOKEN_MAGIC).
UINT32 g_token;

void ToExplorer(UINT msg, WPARAM wp, LPARAM lp) {
    HWND proxy = FindExplorerPart();
    if (!proxy) {
        Wh_Log(L"The Explorer part wasn't found");
        return;
    }
    // Explorer, or the app it passes a click to, shows a window or a menu.
    DWORD pid = 0;
    GetWindowThreadProcessId(proxy, &pid);
    AllowSetForegroundWindow(pid);
    if (msg != g_msgHello)
        wp = (WPARAM)g_token << 32 | (UINT32)wp;
    PostMessage(proxy, msg, wp, lp);
}

// The icon whose menu was asked for: the menu Explorer sends is shown at it.
[[clang::no_destroy]] winrt::weak_ref<wux::FrameworkElement> g_menuAnchor;
UINT32 g_menuKey;

// A right click on a tray icon or on a window of the row. It is reported in
// two ways (as a tap with the right button and as a request for a context
// menu): passed on once. Explorer answers with the menu to show, or, for an
// app whose menu can't be shown here, closes the Start menu so that the app's
// own menu is in front.
void SendRightClick(UINT32 key, int kind, wux::FrameworkElement const& anchor) {
    static DWORD lastTime;
    static UINT32 lastKey;
    DWORD now = GetTickCount();
    if (key == lastKey && now - lastTime < 500)
        return;
    lastKey = key;
    lastTime = now;
    g_menuAnchor = anchor;
    g_menuKey = key;
    ToExplorer(g_msgClick, key, kind);
}

////////////////////////////////////////////////////////////////////////////////
// The visual tree.

wux::FrameworkElement FindByName(wux::DependencyObject parent, const WCHAR* name, int depth) {
    if (!parent || depth <= 0)
        return nullptr;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        if (auto fe = child.try_as<wux::FrameworkElement>())
            if (fe.Name() == name)
                return fe;
    }
    for (int i = 0; i < count; i++)
        if (auto found = FindByName(wuxm::VisualTreeHelper::GetChild(parent, i), name, depth - 1))
            return found;
    return nullptr;
}

// The colors of the cards and tiles, like those of the Windows quick settings
// in the light and in the dark theme.
wuxm::SolidColorBrush Argb(BYTE a, BYTE r, BYTE g, BYTE b) {
    return wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(a, r, g, b));
}

wuxm::Brush CardBrush() {
    return g_darkTheme ? Argb(13, 255, 255, 255) : Argb(128, 255, 255, 255);
}

wuxm::Brush StrokeBrush() {
    return g_darkTheme ? Argb(26, 255, 255, 255) : Argb(22, 0, 0, 0);
}

wuxm::Brush TileBrush() {
    return g_darkTheme ? Argb(22, 255, 255, 255) : Argb(210, 255, 255, 255);
}

wuxc::Border MakeCard(wux::UIElement child) {
    wuxc::Border card;
    card.Child(child);
    card.CornerRadius({8, 8, 8, 8});
    card.Background(CardBrush());
    card.BorderBrush(StrokeBrush());
    card.BorderThickness({1, 1, 1, 1});
    card.Padding({12, 10, 12, 10});
    return card;
}

wuxc::Button MakeButton(wux::UIElement content, const WCHAR* tip) {
    wuxc::Button button;
    button.Width(40);
    button.Height(40);
    button.Padding({0, 0, 0, 0});
    button.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
    button.BorderThickness({0, 0, 0, 0});
    button.CornerRadius({6, 6, 6, 6});
    // The button's own colors for "pointer over" and "pressed" would replace
    // the background, and a light icon on it couldn't be seen: a light veil
    // over whatever is behind the button instead.
    // Darkening in the light theme and lightening in the dark one, so it
    // shows on a gray tile and on one in the accent color alike.
    auto veil = [](BYTE alpha) {
        BYTE c = g_darkTheme ? 255 : 0;
        return winrt::box_value(
            wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(alpha, c, c, c)));
    };
    button.Resources().Insert(winrt::box_value(L"ButtonBackgroundPointerOver"),
                              veil(g_darkTheme ? 44 : 34));
    button.Resources().Insert(winrt::box_value(L"ButtonBackgroundPressed"),
                              veil(g_darkTheme ? 76 : 62));
    button.Content(content);
    if (tip && *tip)
        wuxc::ToolTipService::SetToolTip(button, winrt::box_value(winrt::hstring(tip)));
    return button;
}

wuxc::FontIcon MakeGlyph(const WCHAR* glyph) {
    wuxc::FontIcon icon;
    icon.Glyph(glyph);
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.FontSize(16);
    return icon;
}

wuxc::Button MakeActionButton(int action, const WCHAR* glyph) {
    wuxc::Button button = MakeButton(MakeGlyph(glyph), ActionName(action));
    KeepHandler(button, button.Click(winrt::auto_revoke, [action](auto&&, auto&&) {
        ToExplorer(g_msgAction, action, 0);
    }));
    return button;
}

////////////////////////////////////////////////////////////////////////////////
// The Start menu at the screen edge. Windows puts the Start menu's window
// above the place of the taskbar, also when the taskbar is hidden. Whenever
// the window is placed, by whatever does it, it is moved down by that gap.

struct CoreWindowInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE get_WindowHandle(HWND* hwnd) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_MessageHandled(unsigned char value) = 0;
};
const IID IID_CoreWindowInterop = {
    0x45D64A29, 0xA63E, 0x4CB6, {0xB4, 0x98, 0x57, 0x81, 0xD2, 0x98, 0xCB, 0x4F}};

HWND g_coreHwnd;
bool g_coreSubclassed;
int g_edgeShift;  // how far the window was moved down, in pixels

bool EdgeOn() {
    return settings.startAtEdge && settings.hideTaskbar && !g_unloading;
}

// The gap between a window with this rectangle and the bottom of its monitor,
// when it is one of a taskbar's height; 0 otherwise.
int EdgeGap(const RECT& r) {
    HMONITOR mon = MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfo(mon, &mi))
        return 0;
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    int gap = mi.rcMonitor.bottom - r.bottom;
    return gap > 0 && gap <= MulDiv(100, dpi, 96) ? gap : 0;
}

LRESULT CALLBACK CoreSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id,
                                  DWORD_PTR) {
    if (msg == WM_WINDOWPOSCHANGING && EdgeOn()) {
        auto* pos = (WINDOWPOS*)lp;
        if ((pos->flags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE)) {
            RECT now{};
            GetWindowRect(hwnd, &now);
            int x = (pos->flags & SWP_NOMOVE) ? now.left : pos->x;
            int y = (pos->flags & SWP_NOMOVE) ? now.top : pos->y;
            int w = (pos->flags & SWP_NOSIZE) ? now.right - now.left : pos->cx;
            int h = (pos->flags & SWP_NOSIZE) ? now.bottom - now.top : pos->cy;
            if (int gap = EdgeGap({x, y, x + w, y + h})) {
                pos->x = x;
                pos->y = y + gap;
                pos->flags &= ~SWP_NOMOVE;
                g_edgeShift = gap;
            }
        }
    } else if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, CoreSubclassProc, id);
        if (hwnd == g_coreHwnd) {
            g_coreHwnd = nullptr;
            g_coreSubclassed = false;
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// The window as it is now: moved down, or back up when the option was turned
// off and the window is still where the mod put it.
void ApplyEdge() {
    HWND hwnd = g_coreHwnd;
    RECT r;
    if (!hwnd || !IsWindow(hwnd) || !GetWindowRect(hwnd, &r))
        return;
    const UINT flags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
    if (EdgeOn()) {
        if (int gap = EdgeGap(r)) {
            g_edgeShift = gap;
            SetWindowPos(hwnd, nullptr, r.left, r.top + gap, 0, 0, flags);
        }
        return;
    }
    int shift = g_edgeShift;
    g_edgeShift = 0;
    MONITORINFO mi{sizeof(mi)};
    if (shift > 0 && GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi) &&
        r.bottom == mi.rcMonitor.bottom)
        SetWindowPos(hwnd, nullptr, r.left, r.top - shift, 0, 0, flags);
}

void WatchCoreWindow(wuc::CoreWindow const& coreWindow) {
    winrt::com_ptr<CoreWindowInterop> interop;
    if (FAILED(winrt::get_unknown(coreWindow)->QueryInterface(IID_CoreWindowInterop,
                                                              interop.put_void())) ||
        !interop || FAILED(interop->get_WindowHandle(&g_coreHwnd)) || !g_coreHwnd) {
        g_coreHwnd = nullptr;
        Wh_Log(L"The Start menu's window wasn't found");
        return;
    }
    g_coreSubclassed = SetWindowSubclass(g_coreHwnd, CoreSubclassProc, 1, 0) != FALSE;
    if (!g_coreSubclassed)
        Wh_Log(L"The Start menu's window isn't watched: it is moved after it was placed");
}

void UnwatchCoreWindow() {
    ApplyEdge();
    if (g_coreHwnd && g_coreSubclassed)
        RemoveWindowSubclass(g_coreHwnd, CoreSubclassProc, 1);
    g_coreSubclassed = false;
    g_coreHwnd = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Power buttons, next to the Start menu's own power button, which is hidden.

void RemovePower() {
    if (auto parent = g_powerParent.get()) {
        uint32_t index;
        if (g_powerPanel && parent.Children().IndexOf(g_powerPanel, index))
            parent.Children().RemoveAt(index);
    }
    if (auto button = g_powerButton.get())
        button.Visibility(wux::Visibility::Visible);
    g_powerPanel = nullptr;
    g_powerParent = nullptr;
    g_powerButton = nullptr;
}

void ApplyPower(wux::FrameworkElement content) {
    RemovePower();
    if (!settings.powerButtons || g_unloading)
        return;
    auto button = FindByName(content, L"PowerButton", 24);
    if (!button)
        return;
    auto parent = wuxm::VisualTreeHelper::GetParent(button).try_as<wuxc::Panel>();
    if (!parent)
        return;
    static const struct {
        int action;
        const WCHAR* glyph;
    } buttons[] = {
        {ACTION_LOCK, L"\uE72E"},     {ACTION_SIGNOUT, L"\uF3B1"},   {ACTION_SLEEP, L"\uE708"},
        {ACTION_HIBERNATE, L"\uE823"}, {ACTION_RESTART, L"\uE777"}, {ACTION_SHUTDOWN, L"\uE7E8"},
    };
    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Horizontal);
    panel.HorizontalAlignment(wux::HorizontalAlignment::Right);
    panel.VerticalAlignment(wux::VerticalAlignment::Center);
    panel.Spacing(4);
    for (const auto& b : buttons)
        if (settings.power[b.action])
            panel.Children().Append(MakeActionButton(b.action, b.glyph));
    if (!panel.Children().Size())
        return;
    // In the place of the power button, if its parent is a grid.
    if (auto fe = button.try_as<wux::FrameworkElement>()) {
        wuxc::Grid::SetRow(panel, wuxc::Grid::GetRow(fe));
        wuxc::Grid::SetColumn(panel, wuxc::Grid::GetColumn(fe));
        wuxc::Grid::SetColumnSpan(panel, wuxc::Grid::GetColumnSpan(fe));
    }
    parent.Children().Append(panel);
    button.Visibility(wux::Visibility::Collapsed);
    g_powerPanel = panel;
    g_powerParent = parent;
    g_powerButton = button;
}

////////////////////////////////////////////////////////////////////////////////
// The tray part: a panel in the lower part of the row that has the pinned
// apps. The pinned apps get a bottom margin of the panel's height, so they use
// the upper part and scroll there.

void ForgetQuick();

void RemoveTray() {
    if (auto frame = g_startFrame.get()) {
        if (g_frameSizeToken)
            frame.SizeChanged(g_frameSizeToken);
        if (g_frameMargin)
            frame.Margin(*g_frameMargin);
    }
    if (auto main = g_mainContent.get()) {
        uint32_t index;
        if (g_tray && main.Children().IndexOf(g_tray, index))
            main.Children().RemoveAt(index);
    }
    g_frameSizeToken = {};
    g_frameMargin.reset();
    g_tray = nullptr;
    g_trayItems = nullptr;
    ForgetQuick();
    g_startFrame = nullptr;
    g_mainContent = nullptr;
    g_trayHeight = 0;
}

void LayoutTray() {
    auto frame = g_startFrame.get();
    if (!frame || !g_tray || !g_frameMargin)
        return;
    // The height of the row: what the pinned apps have now, plus what the
    // tray part took from them.
    double total = frame.ActualHeight() + g_trayHeight;
    if (total < 120)
        return;
    double height = (double)(int)(total * settings.trayShare / 100);
    if (height == g_trayHeight)
        return;
    g_trayHeight = height;
    g_tray.Height(height);
    wux::Thickness m = *g_frameMargin;
    m.Bottom += height;
    frame.Margin(m);
}

////////////////////////////////////////////////////////////////////////////////
// The quick controls: a compact form of the Windows quick settings. Colors
// come from the theme, so the text is readable in the light and the dark one.

wuxm::Brush AccentBrush() {
    try {
        auto color = wux::Application::Current().Resources().Lookup(
            winrt::box_value(L"SystemAccentColor"));
        return wuxm::SolidColorBrush(winrt::unbox_value<winrt::Windows::UI::Color>(color));
    } catch (...) {
        return wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(255, 0, 103, 192));
    }
}

// The color of a tile is on a border behind its button, so it stays when the
// pointer is over the button.
void SetTileActive(const Tile& tile, bool active) {
    if (!tile.button)
        return;
    if (active) {
        tile.back.Background(AccentBrush());
        tile.back.BorderBrush(AccentBrush());
        tile.glyph.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::White()));
        if (tile.arrow)
            tile.arrow.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::White()));
    } else {
        if (tile.arrow)
            tile.arrow.ClearValue(wuxc::IconElement::ForegroundProperty());
        tile.back.Background(TileBrush());
        tile.back.BorderBrush(StrokeBrush());
        tile.glyph.ClearValue(wuxc::IconElement::ForegroundProperty());
    }
}

// The name under a tile. One that fits is centered; a longer one moves through
// the box like a ticker: in at the right edge, out at the left one.
constexpr double LABEL_WIDTH = 76, LABEL_HEIGHT = 14;

void SetTileLabel(Tile& tile, const WCHAR* text) {
    if (!tile.label || tile.text == text)
        return;
    tile.text = text;
    // Characters of the icon font (the pictures of the Bluetooth devices) go
    // before the text, all of them, in a part of their own that is centered
    // on the text's line.
    std::wstring pictures, words;
    if (const WCHAR* split = wcschr(text, LABEL_SPLIT)) {
        // Given apart: the pictures with their battery levels, then the
        // names.
        pictures.assign(text, split);
        words = split + 1;
    } else {
        for (const WCHAR* c = text; *c; c++) {
            if (*c >= 0xE000 && *c <= 0xF8FF && words.empty()) {
                if (!pictures.empty())
                    pictures += L' ';
                pictures += *c;
            } else if (*c != L' ' || !words.empty()) {
                words += *c;
            }
        }
    }
    // Pictures with text among them (battery levels): each run of either in
    // a piece of its own, the pictures moved down to the middle of the text
    // as below. A space ends a device's part.
    bool mixed = std::any_of(pictures.begin(), pictures.end(), [](WCHAR c) {
        return c != L' ' && (c < 0xE000 || c > 0xF8FF);
    });
    tile.badges.Children().Clear();
    if (mixed) {
        size_t i = 0;
        while (i < pictures.size()) {
            if (pictures[i] == L' ') {
                i++;
                continue;
            }
            bool icon = pictures[i] >= 0xE000 && pictures[i] <= 0xF8FF;
            size_t end = i + 1;
            while (end < pictures.size() && pictures[end] != L' ' &&
                   (pictures[end] >= 0xE000 && pictures[end] <= 0xF8FF) == icon)
                end++;
            wuxc::TextBlock piece;
            piece.Text(pictures.substr(i, end - i));
            piece.VerticalAlignment(wux::VerticalAlignment::Center);
            if (icon) {
                piece.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
                piece.FontSize(11);
                wuxm::TranslateTransform down;
                down.Y(2);
                piece.RenderTransform(down);
                piece.Margin({1, 0, 1, 0});
            } else {
                piece.FontSize(10);
            }
            // Room before the next device.
            if (end < pictures.size() && pictures[end] == L' ')
                piece.Margin({piece.Margin().Left, 0, 4, 0});
            tile.badges.Children().Append(piece);
            i = end;
        }
    }
    tile.badges.Visibility(mixed ? wux::Visibility::Visible : wux::Visibility::Collapsed);
    if (mixed)
        pictures.clear();
    tile.pictures.Text(pictures);
    tile.pictures.Visibility(pictures.empty() ? wux::Visibility::Collapsed
                                              : wux::Visibility::Visible);
    tile.label.Text(words);
    tile.line.Measure({100000.f, 100000.f});
    double width = tile.line.DesiredSize().Width;
    // A name that changes while it scrolls (the devices are looked up again
    // every few seconds) goes on from where it is, not from its beginning.
    std::optional<wf::TimeSpan> elapsed;
    if (tile.scroll) {
        elapsed = tile.scroll.GetCurrentTime();
        tile.scroll.Stop();
    }
    tile.scroll = nullptr;
    if (width <= LABEL_WIDTH) {
        tile.shift.X((LABEL_WIDTH - width) / 2);
        return;
    }
    // From its start, the first picture in full: a moment there, then
    // moving out to the left, in again from the right, and so on. 56 pixels
    // a second.
    auto at = [](double ms) {
        return wuxm::Animation::KeyTimeHelper::FromTimeSpan(
            std::chrono::milliseconds((int64_t)ms));
    };
    double rest = 1200, out = width * 1000 / 56, in = LABEL_WIDTH * 1000 / 56;
    wuxm::Animation::DoubleAnimationUsingKeyFrames move;
    auto frame = [&](bool jump, double value, double ms) {
        if (jump) {
            wuxm::Animation::DiscreteDoubleKeyFrame key;
            key.Value(value);
            key.KeyTime(at(ms));
            move.KeyFrames().Append(key);
        } else {
            wuxm::Animation::LinearDoubleKeyFrame key;
            key.Value(value);
            key.KeyTime(at(ms));
            move.KeyFrames().Append(key);
        }
    };
    // Each step at its own time: two at the same time can be taken in either
    // order, and the jump back to the right would come before the move out.
    frame(true, 0, 0);
    frame(false, 0, rest);
    frame(false, -width, rest + out);
    frame(true, LABEL_WIDTH, rest + out + 1);
    frame(false, 0, rest + out + 1 + in);
    move.RepeatBehavior(wuxm::Animation::RepeatBehaviorHelper::Forever());
    wuxm::Animation::Storyboard scroll;
    wuxm::Animation::Storyboard::SetTarget(move, tile.shift);
    wuxm::Animation::Storyboard::SetTargetProperty(move, L"X");
    scroll.Children().Append(move);
    scroll.Begin();
    if (elapsed)
        scroll.Seek(*elapsed);
    tile.scroll = scroll;
}

// pageAction: for a tile with an arrow that opens a page, as the Wi-Fi and
// Bluetooth buttons of Windows have; -1 for none.
Tile MakeTile(int action, const WCHAR* glyph, int pageAction) {
    Tile tile;
    tile.glyph = MakeGlyph(glyph);
    tile.glyph.FontSize(13);
    // The name is under the tile; a tooltip would cover the tiles around it.
    tile.button = MakeButton(tile.glyph, nullptr);
    tile.button.Width(pageAction < 0 ? 60 : 40);
    tile.button.Height(28);
    KeepHandler(tile.button, tile.button.Click(winrt::auto_revoke, [action](auto&&, auto&&) {
        ToExplorer(g_msgAction, action, 0);
    }));
    wuxc::StackPanel parts;
    parts.Orientation(wuxc::Orientation::Horizontal);
    parts.Children().Append(tile.button);
    if (pageAction >= 0) {
        tile.arrow = MakeGlyph(L"\uE76C");
        tile.arrow.FontSize(9);
        wuxc::Button more = MakeButton(tile.arrow, nullptr);
        more.Width(20);
        more.Height(28);
        KeepHandler(more, more.Click(winrt::auto_revoke, [pageAction](auto&&, auto&&) {
            ToExplorer(g_msgAction, pageAction, 0);
        }));
        parts.Children().Append(more);
    }
    tile.back = wuxc::Border();
    tile.back.Width(62);
    tile.back.Height(30);
    tile.back.BorderThickness({1, 1, 1, 1});
    tile.back.CornerRadius({7, 7, 7, 7});
    tile.back.HorizontalAlignment(wux::HorizontalAlignment::Center);
    tile.back.Child(parts);
    tile.pictures = wuxc::TextBlock();
    tile.pictures.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    tile.pictures.FontSize(11);
    tile.pictures.Margin({0, 0, 4, 0});
    tile.pictures.VerticalAlignment(wux::VerticalAlignment::Center);
    tile.pictures.Visibility(wux::Visibility::Collapsed);
    // The pictures of the icon font sit higher in their line than letters
    // do: moved down to the middle of the text.
    wuxm::TranslateTransform down;
    down.Y(2);
    tile.pictures.RenderTransform(down);
    tile.label = wuxc::TextBlock();
    tile.label.FontSize(10);
    tile.label.VerticalAlignment(wux::VerticalAlignment::Center);
    tile.line = wuxc::StackPanel();
    tile.line.Orientation(wuxc::Orientation::Horizontal);
    tile.line.Height(LABEL_HEIGHT);
    tile.badges = wuxc::StackPanel();
    tile.badges.Orientation(wuxc::Orientation::Horizontal);
    tile.badges.VerticalAlignment(wux::VerticalAlignment::Center);
    tile.badges.Margin({0, 0, 4, 0});
    tile.badges.Visibility(wux::Visibility::Collapsed);
    tile.line.Children().Append(tile.pictures);
    tile.line.Children().Append(tile.badges);
    tile.line.Children().Append(tile.label);
    tile.shift = wuxm::TranslateTransform();
    tile.line.RenderTransform(tile.shift);
    wuxc::Canvas box;
    box.Width(LABEL_WIDTH);
    box.Height(LABEL_HEIGHT);
    box.Margin({0, 2, 0, 0});
    box.HorizontalAlignment(wux::HorizontalAlignment::Center);
    wuxm::RectangleGeometry clip;
    clip.Rect({0, 0, (float)LABEL_WIDTH, (float)LABEL_HEIGHT});
    box.Clip(clip);
    box.Children().Append(tile.line);
    tile.root = wuxc::StackPanel();
    tile.root.Children().Append(tile.back);
    tile.root.Children().Append(box);
    SetTileLabel(tile, ActionName(action));
    SetTileActive(tile, false);
    return tile;
}

wuxc::ScrollViewer MakeScroll(wux::UIElement child) {
    wuxc::ScrollViewer scroll;
    scroll.HorizontalScrollMode(wuxc::ScrollMode::Disabled);
    scroll.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
    scroll.VerticalScrollMode(wuxc::ScrollMode::Auto);
    scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
    scroll.Content(child);
    return scroll;
}

wuxc::Slider MakeSlider(int action) {
    wuxc::Slider slider;
    slider.Minimum(0);
    slider.Maximum(100);
    slider.StepFrequency(1);
    slider.VerticalAlignment(wux::VerticalAlignment::Center);
    KeepHandler(slider, slider.ValueChanged(winrt::auto_revoke,
                [action](auto&&, wuxc::Primitives::RangeBaseValueChangedEventArgs const& e) {
        if (g_updatingQuick)
            return;
        g_sliderMoved = GetTickCount();
        Guarded(L"a slider", [&] {
            ToExplorer(g_msgAction, action, (LPARAM)(int)(e.NewValue() + 0.5));
        });
    }));
    return slider;
}

wuxc::Grid MakeSliderRow(wux::UIElement lead, wuxc::Slider slider, wux::FrameworkElement end) {
    wuxc::Grid row;
    wuxc::ColumnDefinition first, second, third;
    first.Width(wux::GridLengthHelper::Auto());
    second.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    third.Width(wux::GridLengthHelper::Auto());
    row.ColumnDefinitions().Append(first);
    row.ColumnDefinitions().Append(second);
    row.ColumnDefinitions().Append(third);
    wuxc::Grid::SetColumn(slider, 1);
    row.Children().Append(lead);
    row.Children().Append(slider);
    if (end) {
        wuxc::Grid::SetColumn(end, 2);
        row.Children().Append(end);
    }
    return row;
}

void UpdateQuick() {
    if (!g_haveState || !g_volumeSlider)
        return;
    g_updatingQuick = true;
    // A slider that is being dragged isn't pulled back by an older value.
    bool sliding = GetTickCount() - g_sliderMoved < 1500;
    auto show = [](wux::UIElement element, bool visible) {
        if (element)
            element.Visibility(visible ? wux::Visibility::Visible : wux::Visibility::Collapsed);
    };
    show(g_volumeRow, g_state.volume >= 0);
    show(g_brightnessRow, g_state.brightness >= 0);
    if (!sliding && g_state.volume >= 0)
        g_volumeSlider.Value(g_state.volume);
    if (!sliding && g_state.brightness >= 0)
        g_brightnessSlider.Value(g_state.brightness);
    g_volumeGlyph.Glyph(g_state.muted || g_state.volume == 0 ? L"\uE74F" : L"\uE767");

    // A tile is shown when its feature exists here, and is in the accent
    // color while the feature is on.
    auto tile = [&](int action, int state, bool hideWithout) {
        show(g_tiles[action].root, !hideWithout || state >= 0);
        SetTileActive(g_tiles[action], state == 1);
    };
    tile(ACTION_TOGGLE_WIFI, g_state.wifi, true);
    tile(ACTION_TOGGLE_BLUETOOTH, g_state.bluetooth, true);
    tile(ACTION_AIRPLANE, g_state.airplane, true);
    tile(ACTION_HOTSPOT, g_state.hotspot, true);
    tile(ACTION_NIGHT_LIGHT, g_state.nightLight, false);
    tile(ACTION_ENERGY_SAVER, g_state.energySaver, false);
    tile(ACTION_VPN, g_state.vpn, false);
    tile(ACTION_NEARBY_SHARING, g_state.nearby, false);
    WCHAR ssid[65]{}, vpn[65]{};
    memcpy(ssid, g_state.ssid, sizeof(g_state.ssid));
    memcpy(vpn, g_state.vpnName, sizeof(g_state.vpnName));
    SetTileLabel(g_tiles[ACTION_TOGGLE_WIFI], g_state.wifi == 1 && ssid[0] ? ssid : L"Wi-Fi");
    SetTileLabel(g_tiles[ACTION_VPN], g_state.vpn == 1 && vpn[0] ? vpn : L"VPN");
    WCHAR devices[ARRAYSIZE(g_state.btDevices) + 1]{};
    memcpy(devices, g_state.btDevices, sizeof(g_state.btDevices));
    SetTileLabel(g_tiles[ACTION_TOGGLE_BLUETOOTH],
                 g_state.bluetooth == 1 && devices[0] ? devices : L"Bluetooth");

    // Five in a row, the ones that are shown one after the other.
    if (g_tileGrid) {
        int index = 0;
        for (auto child : g_tileGrid.Children()) {
            auto element = child.try_as<wux::FrameworkElement>();
            if (!element || element.Visibility() != wux::Visibility::Visible)
                continue;
            wuxc::Grid::SetColumn(element, index % 5);
            wuxc::Grid::SetRow(element, index / 5);
            index++;
        }
    }
    g_updatingQuick = false;
}

wux::FrameworkElement BuildQuick() {
    // Five in a row, of the same width.
    wuxc::Grid tiles;
    for (int i = 0; i < 5; i++) {
        wuxc::ColumnDefinition column;
        column.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
        tiles.ColumnDefinitions().Append(column);
    }
    for (int i = 0; i < 3; i++) {
        wuxc::RowDefinition row;
        row.Height(wux::GridLengthHelper::Auto());
        tiles.RowDefinitions().Append(row);
    }
    g_tileGrid = tiles;
    int index = 0;
    // In the order of the Windows quick settings.
    static const struct {
        int action;
        const WCHAR* glyph;
        int pageAction;
    } all[] = {
        {ACTION_TOGGLE_WIFI, L"\uE701", ACTION_PAGE_WIFI},
        {ACTION_VPN, L"\uE705", -1},
        {ACTION_TOGGLE_BLUETOOTH, L"\uE702", ACTION_PAGE_BLUETOOTH},
        {ACTION_CAST, L"\uEC15", -1},
        {ACTION_ENERGY_SAVER, L"\uEBB5", -1},
        {ACTION_NEARBY_SHARING, L"\uE72D", -1},
        {ACTION_AIRPLANE, L"\uE709", -1},
        {ACTION_HOTSPOT, L"\uE88A", -1},
        {ACTION_PROJECT, L"\uEBC6", -1},
        {ACTION_NIGHT_LIGHT, L"\uF08C", -1},
    };
    for (const auto& t : all) {
        g_tiles[t.action] = MakeTile(t.action, t.glyph, t.pageAction);
        g_tiles[t.action].root.Margin({0, 0, 0, 6});
        wuxc::Grid::SetColumn(g_tiles[t.action].root, index % 5);
        wuxc::Grid::SetRow(g_tiles[t.action].root, index / 5);
        index++;
        tiles.Children().Append(g_tiles[t.action].root);
    }

    wuxc::FontIcon sun = MakeGlyph(L"\uE706");
    sun.FontSize(14);
    sun.Margin({6, 0, 10, 0});
    sun.VerticalAlignment(wux::VerticalAlignment::Center);
    g_brightnessSlider = MakeSlider(ACTION_SET_BRIGHTNESS);
    g_brightnessRow = MakeSliderRow(sun, g_brightnessSlider, nullptr);

    g_volumeGlyph = MakeGlyph(L"\uE767");
    g_volumeGlyph.FontSize(14);
    wuxc::Button mute = MakeButton(g_volumeGlyph, ActionName(ACTION_TOGGLE_MUTE));
    mute.Width(26);
    mute.Height(26);
    mute.Margin({0, 0, 4, 0});
    KeepHandler(mute, mute.Click(winrt::auto_revoke, [](auto&&, auto&&) {
        ToExplorer(g_msgAction, ACTION_TOGGLE_MUTE, 0);
    }));
    g_volumeSlider = MakeSlider(ACTION_SET_VOLUME);
    g_volumeRow = MakeSliderRow(mute, g_volumeSlider, nullptr);

    // After the sliders, one above the other and alike: Settings, and the
    // Sound page of Settings.
    auto side = [](const WCHAR* glyph, int action) {
        wuxc::FontIcon icon = MakeGlyph(glyph);
        icon.FontSize(14);
        wuxc::Button button = MakeButton(icon, ActionName(action));
        button.Width(30);
        button.Height(26);
        button.Margin({4, 0, 0, 0});
        button.VerticalAlignment(wux::VerticalAlignment::Center);
        KeepHandler(button, button.Click(winrt::auto_revoke, [action](auto&&, auto&&) {
            ToExplorer(g_msgAction, action, 0);
        }));
        return button;
    };
    wuxc::Button gear = side(L"\uE713", ACTION_SETTINGS);
    wuxc::Button output = side(L"\uE7F6", ACTION_PAGE_SOUND);

    // The sliders stay at the bottom; the buttons scroll above them. The two
    // buttons keep their place when a slider isn't shown.
    wuxc::Grid sliders;
    sliders.Margin({0, 6, 0, 4});
    wuxc::ColumnDefinition wide, narrow;
    wide.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    narrow.Width(wux::GridLengthHelper::Auto());
    sliders.ColumnDefinitions().Append(wide);
    sliders.ColumnDefinitions().Append(narrow);
    for (int i = 0; i < 2; i++) {
        wuxc::RowDefinition row;
        row.Height(wux::GridLengthHelper::Auto());
        row.MinHeight(30);
        sliders.RowDefinitions().Append(row);
    }
    wuxc::Grid::SetRow(g_volumeRow, 1);
    wuxc::Grid::SetColumn(gear, 1);
    wuxc::Grid::SetRow(output, 1);
    wuxc::Grid::SetColumn(output, 1);
    sliders.Children().Append(g_brightnessRow);
    sliders.Children().Append(gear);
    sliders.Children().Append(g_volumeRow);
    sliders.Children().Append(output);

    wuxc::Grid panel;
    wuxc::RowDefinition above, below;
    above.Height(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    below.Height(wux::GridLengthHelper::Auto());
    panel.RowDefinitions().Append(above);
    panel.RowDefinitions().Append(below);
    wuxc::ScrollViewer scroll = MakeScroll(tiles);
    wuxc::Grid::SetRow(sliders, 1);
    panel.Children().Append(scroll);
    panel.Children().Append(sliders);
    UpdateQuick();
    return panel;
}

void ForgetQuick() {
    for (Tile& tile : g_tiles) {
        if (tile.scroll)
            tile.scroll.Stop();
        tile = {};
    }
    g_volumeSlider = nullptr;
    g_brightnessSlider = nullptr;
    g_brightnessRow = nullptr;
    g_volumeRow = nullptr;
    g_volumeGlyph = nullptr;
    g_tileGrid = nullptr;
}

// An icon drawn for a dark taskbar is white, and can't be seen on a light
// Start menu (and the other way round): how light the icon is, 0 to 255.
int IconLightness(const std::vector<BYTE>& px) {
    double sum = 0, weight = 0;
    for (size_t i = 0; i + 3 < px.size(); i += 4) {
        int a = px[i + 3];
        if (a < 32)
            continue;
        // Premultiplied colors.
        sum += 0.114 * px[i] + 0.587 * px[i + 1] + 0.299 * px[i + 2];
        weight += a / 255.0;
    }
    return weight > 0 ? (int)(sum / weight) : 128;
}

wuxc::Image MakeImage(const Icon& icon) {
    wuxm::Imaging::WriteableBitmap bitmap(ICON_PX, ICON_PX);
    auto access = bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>();
    BYTE* bytes = nullptr;
    if (SUCCEEDED(access->Buffer(&bytes)) && bytes && icon.px.size() == ICON_PX * ICON_PX * 4)
        memcpy(bytes, icon.px.data(), icon.px.size());
    bitmap.Invalidate();
    wuxc::Image image;
    image.Width(20);
    image.Height(20);
    image.Source(bitmap);
    return image;
}

// A backdrop for an icon that couldn't be seen on the Start menu as it is.
void SetIconBackdrop(wuxc::Border const& back, const Icon& icon) {
    int lightness = IconLightness(icon.px);
    if (!g_darkTheme && lightness > 200)
        back.Background(
            wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(255, 72, 72, 72)));
    else if (g_darkTheme && lightness < 56)
        back.Background(
            wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(255, 212, 212, 212)));
    else
        back.Background(nullptr);
}

// A new picture for a tray icon that is shown. The button stays, so it keeps
// the keyboard focus and the pointer (a button that is taken away hands the
// focus to the next one, which shows a frame around it), and a menu that was
// asked for at it can still be shown there.
bool RefreshIconButton(wux::UIElement const& element, const Icon& icon) {
    auto back = element.try_as<wuxc::Border>();
    auto button = back ? back.Child().try_as<wuxc::Button>() : nullptr;
    if (!button)
        return false;
    button.Content(MakeImage(icon));
    SetIconBackdrop(back, icon);
    return true;
}

wux::FrameworkElement MakeIconButton(const Icon& icon) {
    wuxc::Image image = MakeImage(icon);

    wuxc::Button button = MakeButton(image, icon.tip.c_str());
    button.Width(36);
    button.Height(36);
    wuxc::Border back;
    back.Width(36);
    back.Height(36);
    back.CornerRadius({6, 6, 6, 6});
    back.Child(button);
    SetIconBackdrop(back, icon);
    UINT32 key = icon.key;
    // Explorer takes a second click soon after the first as a double click.
    KeepHandler(button, button.Click(winrt::auto_revoke, [key](auto&&, auto&&) {
        ToExplorer(g_msgClick, key, CLICK_LEFT);
    }));
    KeepHandler(button, button.RightTapped(winrt::auto_revoke,
        [key](wf::IInspectable const& sender, wux::Input::RightTappedRoutedEventArgs const& e) {
            Guarded(L"a right click", [&] {
                e.Handled(true);
                SendRightClick(key, CLICK_RIGHT, sender.try_as<wux::FrameworkElement>());
            });
        }));
    // Without this the Start menu shows its own menu ("Start settings").
    KeepHandler(button, button.ContextRequested(winrt::auto_revoke,
        [key](wf::IInspectable const& sender, wux::Input::ContextRequestedEventArgs const& e) {
            Guarded(L"a right click", [&] {
                e.Handled(true);
                SendRightClick(key, CLICK_RIGHT, sender.try_as<wux::FrameworkElement>());
            });
        }));
    // The middle button, which the taskbar passes on to the app too.
    KeepHandler(button, button.PointerReleased(winrt::auto_revoke,
        [key](wf::IInspectable const&, wux::Input::PointerRoutedEventArgs const& e) {
            Guarded(L"a middle click", [&] {
                using winrt::Windows::UI::Input::PointerUpdateKind;
                auto point = e.GetCurrentPoint(nullptr);
                if (point.Properties().PointerUpdateKind() ==
                    PointerUpdateKind::MiddleButtonReleased) {
                    e.Handled(true);
                    ToExplorer(g_msgClick, key, CLICK_MIDDLE);
                }
            });
        }));
    return back;
}

// Shows a new list in a panel that shows the old one. What didn't change stays
// as it is, so nothing flickers or loses the pointer: only an element whose
// picture changed is made again, and a tooltip that changed is set. False when
// the lists aren't of the same things; the panel is filled again then.
template <typename Make, typename Refresh>
bool UpdateItems(wuxc::Panel const& panel, uint32_t lead, const std::vector<Icon>& before,
                 const std::vector<Icon>& now, Make make, Refresh refresh) {
    auto items = panel.Children();
    if (before.size() != now.size() || items.Size() != lead + now.size())
        return false;
    for (size_t i = 0; i < now.size(); i++)
        if (before[i].key != now[i].key)
            return false;
    for (size_t i = 0; i < now.size(); i++) {
        uint32_t index = lead + (uint32_t)i;
        if (before[i].px != now[i].px || before[i].flags != now[i].flags) {
            if (!refresh(items.GetAt(index), now[i]))
                items.SetAt(index, make(now[i]));
        }
        if (before[i].tip != now[i].tip) {
            // The button has the tooltip; a tray icon's button is in a frame.
            wux::DependencyObject owner = items.GetAt(index);
            if (auto frame = owner.try_as<wuxc::Border>())
                owner = frame.Child();
            if (owner)
                wuxc::ToolTipService::SetToolTip(owner,
                                                 winrt::box_value(winrt::hstring(now[i].tip)));
        }
    }
    return true;
}

void FillTray(const std::vector<Icon>* before = nullptr) {
    if (!g_trayItems)
        return;
    auto items = g_trayItems.Children();
    // The fixed buttons before the icons: the quick settings (without the
    // quick controls), the notifications, the on-screen keyboard.
    uint32_t lead = !settings.systemButtons ? 0 : settings.quickControls ? 2 : 3;
    if (before && UpdateItems(
                      g_trayItems, lead, *before, g_icons,
                      [](const Icon& icon) { return MakeIconButton(icon).as<wux::UIElement>(); },
                      RefreshIconButton))
        return;
    items.Clear();
    if (settings.systemButtons) {
        // The quick controls stand in for the quick settings.
        if (!settings.quickControls)
            items.Append(MakeActionButton(ACTION_QUICK_SETTINGS, L"\uE9E9"));
        items.Append(MakeActionButton(ACTION_NOTIFICATIONS, L"\uEA8F"));
        items.Append(MakeActionButton(ACTION_KEYBOARD, L"\uE765"));
    }
    for (const Icon& icon : g_icons) {
        try {
            items.Append(MakeIconButton(icon));
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"A tray icon wasn't added: %08X", (unsigned)e.code());
        }
    }
}

void ApplyTray(wux::FrameworkElement content) {
    bool on = settings.trayInStart && !g_unloading;
    auto main = g_mainContent.get();
    auto frame = g_startFrame.get();
    // The Start menu builds its content again at times: start over then.
    if (g_tray && (!main || !frame || !wuxm::VisualTreeHelper::GetParent(g_tray)))
        RemoveTray();
    if (!on) {
        RemoveTray();
        return;
    }
    if (!g_tray) {
        auto mainElement = FindByName(content, L"MainContent", 8);
        main = mainElement ? mainElement.try_as<wuxc::Panel>() : nullptr;
        frame = main ? FindByName(main, L"StartFrame", 2) : nullptr;
        if (!main || !frame)
            return;

        wuxc::VariableSizedWrapGrid items;
        items.Orientation(wuxc::Orientation::Horizontal);
        items.ItemWidth(40);
        items.ItemHeight(40);
        wuxc::ScrollViewer iconsScroll = MakeScroll(items);
        wuxc::Border icons = MakeCard(iconsScroll);

        // Two columns, each scrolling on its own: the quick controls in two
        // thirds of the width, the tray icons in one third.
        wuxc::Grid columns;
        if (settings.quickControls) {
            wuxc::ColumnDefinition wide, narrow;
            wide.Width(wux::GridLengthHelper::FromValueAndType(2, wux::GridUnitType::Star));
            narrow.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
            columns.ColumnDefinitions().Append(wide);
            columns.ColumnDefinitions().Append(narrow);
            wuxc::Border quick = MakeCard(BuildQuick());
            quick.Margin({0, 0, 8, 0});
            columns.Children().Append(quick);
            wuxc::Grid::SetColumn(icons, 1);
        }
        columns.Children().Append(icons);
        wuxc::Border tray;
        tray.Child(columns);
        // The Start menu's own menu isn't for this part.
        KeepHandler(tray, tray.ContextRequested(winrt::auto_revoke,
                    [](auto&&, wux::Input::ContextRequestedEventArgs const& e) {
            e.Handled(true);
        }));
        tray.VerticalAlignment(wux::VerticalAlignment::Bottom);
        tray.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        tray.Padding({20, 8, 20, 10});
        tray.Height(0);
        wuxc::Grid::SetRow(tray, wuxc::Grid::GetRow(frame));
        wuxc::Grid::SetRowSpan(tray, wuxc::Grid::GetRowSpan(frame));
        wuxc::Grid::SetColumn(tray, wuxc::Grid::GetColumn(frame));
        wuxc::Grid::SetColumnSpan(tray, wuxc::Grid::GetColumnSpan(frame));
        main.Children().Append(tray);

        g_tray = tray;
        g_trayItems = items;
        g_mainContent = main;
        g_startFrame = frame;
        g_frameMargin = frame.Margin();
        g_trayHeight = 0;
        g_frameSizeToken = frame.SizeChanged([](auto&&, auto&&) {
            if (!g_unloading)
                Guarded(L"the tray's layout", [] { LayoutTray(); });
        });
        FillTray();
    }
    // The share may have changed.
    double total = frame.ActualHeight() + g_trayHeight;
    if ((double)(int)(total * settings.trayShare / 100) != g_trayHeight)
        LayoutTray();
}

////////////////////////////////////////////////////////////////////////////////
// The header above the pinned apps. Its first line has the time and the date
// at the left end and the battery level at the right end, in place of the
// "Pinned" title and the "Show all" button. Below it is a row with the open
// windows, like the buttons of the taskbar.

[[clang::no_destroy]] winrt::weak_ref<wux::FrameworkElement> g_showAll;
[[clang::no_destroy]] std::vector<winrt::weak_ref<wux::UIElement>> g_hiddenTitles;
double g_headerInset;
int64_t g_showAllToken;
bool g_showAllWasVisible, g_headerHasClock, g_headerHasTaskManager, g_headerHasScreens;
int g_headerPages[3], g_headerDesktopIcon;
// The button for the screens' numbers: there with more than one screen.
[[clang::no_destroy]] wuxc::Button g_screensButton{nullptr};
std::vector<Icon> g_tasks;
[[clang::no_destroy]] wuxc::TextBlock g_dateText{nullptr};
[[clang::no_destroy]] wuxc::FontIcon g_batteryGlyph{nullptr};
[[clang::no_destroy]] wuxc::Grid g_headerLine{nullptr};
[[clang::no_destroy]] wuxc::Border g_headerRule{nullptr}, g_taskRule{nullptr};
// Where the pinned apps start, measured from the left end of the header; -1
// until it was measured.
double g_headerLeft = -1;

// The header's parts start where the pinned apps start: the texts where the
// first picture is, the lines a little before it.
void AlignHeader() {
    double cell = g_headerLeft >= 0 ? g_headerLeft : g_headerInset - 8;
    if (cell < 0)
        cell = 0;
    if (g_headerLine)
        g_headerLine.Margin({cell + 8, 0, cell + 8, 6});
    if (g_headerRule)
        g_headerRule.Margin({cell + 4, 0, cell + 4, 6});
    if (g_taskItems)
        g_taskItems.Margin({cell, 0, cell, 0});
    if (g_taskRule)
        g_taskRule.Margin({cell + 4, 4, cell + 4, 0});
}

// A thin line that ends a part of the header.
wuxc::Border MakeRule() {
    wuxc::Border rule;
    rule.Height(1);
    rule.Background(g_darkTheme ? Argb(40, 255, 255, 255) : Argb(34, 0, 0, 0));
    rule.IsHitTestVisible(false);
    return rule;
}

void UpdateScreensButton() {
    if (!g_screensButton)
        return;
    auto visibility = GetSystemMetrics(SM_CMONITORS) > 1 ? wux::Visibility::Visible
                                                         : wux::Visibility::Collapsed;
    if (g_screensButton.Visibility() != visibility)
        g_screensButton.Visibility(visibility);
}

void UpdateClock() {
    UpdateScreensButton();
    if (!g_clock)
        return;
    WCHAR time[64] = L"", date[64] = L"";
    GetTimeFormatEx(nullptr, TIME_NOSECONDS, nullptr, nullptr, time, 64);
    GetDateFormatEx(nullptr, 0, nullptr, L"M' / 'd' / 'yyyy' ('MMMM', 'dddd')'", date, 64,
                    nullptr);
    if (g_clock.Text() != time)
        g_clock.Text(time);
    if (g_dateText && g_dateText.Text() != date)
        g_dateText.Text(date);
}

void UpdateBattery() {
    if (!g_batteryText)
        return;
    bool has = g_haveState && g_state.battery >= 0;
    auto visibility = has ? wux::Visibility::Visible : wux::Visibility::Collapsed;
    g_batteryText.Visibility(visibility);
    if (g_batteryGlyph)
        g_batteryGlyph.Visibility(visibility);
    if (!has)
        return;
    WCHAR text[16];
    swprintf_s(text, L"%d%%", g_state.battery);
    if (g_batteryText.Text() != text)
        g_batteryText.Text(text);
    if (g_batteryGlyph) {
        // The battery pictures of the icon font, in steps of ten percent: one
        // set for a battery that is used and one for a battery that charges.
        int step = (g_state.battery + 5) / 10;
        step = step < 0 ? 0 : step > 10 ? 10 : step;
        WCHAR code;
        if (g_state.charging)
            code = step == 10 ? 0xEA93 : step == 9 ? 0xE83E : (WCHAR)(0xE85A + step);
        else
            code = step == 10 ? 0xE83F : (WCHAR)(0xE850 + step);
        WCHAR glyph[2] = {code, 0};
        if (g_batteryGlyph.Glyph() != glyph)
            g_batteryGlyph.Glyph(glyph);
    }
}

wuxc::Button MakeTaskButton(const Icon& task) {
    // A window without an icon of its own gets a plain one.
    bool empty = true;
    for (size_t i = 3; i < task.px.size() && empty; i += 4)
        empty = task.px[i] == 0;
    wux::UIElement picture{nullptr};
    if (empty)
        picture = MakeGlyph(L"\uE737");
    else
        picture = MakeImage(task);
    // A line under the icon, as on the taskbar: a wider one in the accent
    // color for the window that was used last.
    bool active = (task.flags & ICON_ACTIVE) != 0;
    wuxc::Border line;
    line.Width(active ? 16 : 6);
    line.Height(3);
    line.CornerRadius({1.5, 1.5, 1.5, 1.5});
    line.HorizontalAlignment(wux::HorizontalAlignment::Center);
    line.VerticalAlignment(wux::VerticalAlignment::Bottom);
    line.Margin({0, 0, 0, 1});
    line.IsHitTestVisible(false);
    // An app that is only pinned has no line, as on the taskbar.
    if (task.flags & ICON_PINNED)
        line.Visibility(wux::Visibility::Collapsed);
    if (active)
        line.Background(AccentBrush());
    else
        line.Background(g_darkTheme ? Argb(150, 255, 255, 255) : Argb(120, 0, 0, 0));
    wuxc::Grid content;
    content.Width(36);
    content.Height(36);
    content.Children().Append(picture);
    content.Children().Append(line);
    // With several screens: the number of the window's screen, in the top
    // right corner: a square with round corners in the color of the screen,
    // with the number in a dark color of the same kind.
    if (UINT32 screen = task.flags >> ICON_SCREEN_SHIFT) {
        ScreenColor color = ColorOfScreen((int)screen);
        wuxc::TextBlock number;
        number.Text(std::to_wstring(screen));
        number.FontSize(11);
        // 600: semibold.
        number.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
        number.Foreground(Argb(255, color.inkR, color.inkG, color.inkB));
        // The line is as high as the digits and as wide as what is drawn of
        // them, so the number is in the middle of the square, not the line.
        number.TextLineBounds(wux::TextLineBounds::Tight);
        number.OpticalMarginAlignment(wux::OpticalMarginAlignment::TrimSideBearings);
        number.HorizontalAlignment(wux::HorizontalAlignment::Center);
        number.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Border badge;
        badge.Width(16);
        badge.Height(16);
        badge.CornerRadius({4, 4, 4, 4});
        badge.Background(Argb(255, color.r, color.g, color.b));
        badge.HorizontalAlignment(wux::HorizontalAlignment::Right);
        badge.VerticalAlignment(wux::VerticalAlignment::Top);
        badge.Margin({0, -2, -3, 0});
        badge.IsHitTestVisible(false);
        badge.Child(number);
        content.Children().Append(badge);
    }

    wuxc::Button button = MakeButton(content, task.tip.c_str());
    button.Width(36);
    button.Height(36);
    // A cell of the size of a cell of the pinned apps.
    button.Margin({2, 2, 2, 2});
    UINT32 key = task.key;
    KeepHandler(button, button.Click(winrt::auto_revoke, [key](auto&&, auto&&) {
        ToExplorer(g_msgClick, key, CLICK_TASK);
    }));
    // The menu of the window, as its taskbar button has one, in place of the
    // Start menu's own menu. Explorer puts it together.
    KeepHandler(button, button.RightTapped(winrt::auto_revoke,
        [key](wf::IInspectable const& sender, wux::Input::RightTappedRoutedEventArgs const& e) {
            Guarded(L"a right click", [&] {
                e.Handled(true);
                SendRightClick(key, CLICK_TASK_MENU, sender.try_as<wux::FrameworkElement>());
            });
        }));
    KeepHandler(button, button.ContextRequested(winrt::auto_revoke,
        [key](wf::IInspectable const& sender, wux::Input::ContextRequestedEventArgs const& e) {
            Guarded(L"a right click", [&] {
                e.Handled(true);
                SendRightClick(key, CLICK_TASK_MENU, sender.try_as<wux::FrameworkElement>());
            });
        }));
    return button;
}

// The open windows and the pinned apps are laid out alike: in cells of the
// same size, at most 14 in a row, every row centered, also a last row that
// isn't full. The pinned apps set how many fit in a row; the open windows use
// the same number, so that their columns match.
constexpr double ROW_CELL = 40;
constexpr int ROW_MAX = 14;
int g_gridColumns;  // of the pinned apps; 0 while they aren't laid out
int g_taskColumns;  // of the rows of the open windows as they are made

int RowColumns(double width) {
    int columns = (int)(width / ROW_CELL);
    return columns < 1 ? 1 : columns > ROW_MAX ? ROW_MAX : columns;
}

int TaskColumns() {
    if (g_gridColumns > 0)
        return g_gridColumns;
    // The margin AlignHeader gives the row on each side.
    double left = g_headerLeft >= 0 ? g_headerLeft : g_headerInset - 8;
    if (left < 0)
        left = 0;
    double width = g_header ? g_header.ActualWidth() - 2 * left : 0;
    return width > 0 ? RowColumns(width) : ROW_MAX;
}

void FillTasks(const std::vector<Icon>* before = nullptr) {
    if (!g_taskItems)
        return;
    auto rows = g_taskItems.Children();
    bool on = settings.taskRow && !g_tasks.empty();
    auto visibility = on ? wux::Visibility::Visible : wux::Visibility::Collapsed;
    if (g_taskItems.Visibility() != visibility)
        g_taskItems.Visibility(visibility);
    if (g_taskRule && g_taskRule.Visibility() != visibility)
        g_taskRule.Visibility(visibility);
    if (!on) {
        rows.Clear();
        g_taskColumns = 0;
        return;
    }
    size_t columns = TaskColumns(), count = g_tasks.size();
    auto make = [](const Icon& task) { return MakeTaskButton(task).as<wux::UIElement>(); };
    auto refresh = [](wux::UIElement const&, const Icon&) { return false; };
    // The same windows in the same rows: changed in place, row by row.
    if (before && columns == (size_t)g_taskColumns && before->size() == count &&
        rows.Size() == (count + columns - 1) / columns) {
        bool same = true;
        for (uint32_t r = 0; r < rows.Size() && same; r++) {
            size_t from = r * columns, to = std::min(from + columns, count);
            std::vector<Icon> was(before->begin() + from, before->begin() + to);
            std::vector<Icon> now(g_tasks.begin() + from, g_tasks.begin() + to);
            auto row = rows.GetAt(r).try_as<wuxc::Panel>();
            same = row && UpdateItems(row, 0, was, now, make, refresh);
        }
        if (same)
            return;
    }
    rows.Clear();
    g_taskColumns = (int)columns;
    wuxc::StackPanel row{nullptr};
    for (size_t i = 0; i < count; i++) {
        if (i % columns == 0) {
            row = wuxc::StackPanel();
            row.Orientation(wuxc::Orientation::Horizontal);
            row.HorizontalAlignment(wux::HorizontalAlignment::Center);
            rows.Append(row);
        }
        try {
            row.Children().Append(MakeTaskButton(g_tasks[i]));
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"A window wasn't added: %08X", (unsigned)e.code());
        }
    }
}

void RemoveClock() {
    if (g_clockTimer)
        g_clockTimer.Stop();
    g_clockTimer = nullptr;
    if (g_header) {
        if (auto parent = wuxm::VisualTreeHelper::GetParent(g_header).try_as<wuxc::Panel>()) {
            uint32_t index;
            if (parent.Children().IndexOf(g_header, index))
                parent.Children().RemoveAt(index);
        }
    }
    for (auto& hidden : g_hiddenTitles)
        if (auto title = hidden.get())
            title.Visibility(wux::Visibility::Visible);
    g_hiddenTitles.clear();
    if (auto showAll = g_showAll.get()) {
        if (g_showAllToken)
            showAll.UnregisterPropertyChangedCallback(wux::UIElement::VisibilityProperty(),
                                                      g_showAllToken);
        if (g_showAllWasVisible)
            showAll.Visibility(wux::Visibility::Visible);
    }
    g_showAllToken = 0;
    g_showAllWasVisible = false;
    g_header = nullptr;
    g_taskItems = nullptr;
    g_clock = nullptr;
    g_dateText = nullptr;
    g_batteryText = nullptr;
    g_batteryGlyph = nullptr;
    g_screensButton = nullptr;
    g_headerLine = nullptr;
    g_headerRule = nullptr;
    g_taskRule = nullptr;
    g_showAll = nullptr;
    // The pinned apps were drawn higher, to be close under the header.
    ResetLift();
}

// The texts of the line other than the "Show all" button: the title.
void HideTitles(wux::DependencyObject parent, wux::FrameworkElement skip, int depth) {
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        if (child == skip)
            continue;
        // Not the titles of the other parts of the page, and not the names
        // of the pinned apps.
        if (auto element = child.try_as<wux::FrameworkElement>()) {
            auto name = element.Name();
            if (name == L"AllListHeading" || name == L"TopLevelSuggestionsRoot" ||
                name == L"StartMenuPinnedList")
                continue;
        }
        if (auto text = child.try_as<wuxc::TextBlock>()) {
            if (text.Visibility() == wux::Visibility::Visible) {
                if (text.Margin().Left > g_headerInset)
                    g_headerInset = text.Margin().Left;
                text.Visibility(wux::Visibility::Collapsed);
                g_hiddenTitles.push_back(winrt::make_weak(text.as<wux::UIElement>()));
            }
        } else if (depth > 1) {
            HideTitles(child, skip, depth - 1);
        }
    }
}

void ApplyClock(wux::FrameworkElement content) {
    bool on = (settings.showClock || settings.taskRow) && !g_unloading;
    if (g_header && (!on || !wuxm::VisualTreeHelper::GetParent(g_header) ||
                     g_headerHasClock != settings.showClock ||
                     g_headerHasTaskManager != settings.taskManagerButton ||
                     g_headerHasScreens != settings.screenNumbersButton ||
                     g_headerPages[0] != settings.pageButtons[0] ||
                     g_headerPages[1] != settings.pageButtons[1] ||
                     g_headerPages[2] != settings.pageButtons[2] ||
                     g_headerDesktopIcon != settings.desktopIcon))
        RemoveClock();
    if (!on || g_header)
        return;
    auto showAll = FindByName(content, L"ShowMorePinnedGrid", 48);
    auto parent = showAll ? wuxm::VisualTreeHelper::GetParent(showAll).try_as<wuxc::Panel>()
                          : nullptr;
    if (!parent)
        return;
    g_showAll = showAll;
    g_headerInset = 0;
    g_headerHasClock = settings.showClock;
    g_headerHasTaskManager = settings.taskManagerButton;
    g_headerHasScreens = settings.screenNumbersButton;
    for (int i = 0; i < 3; i++)
        g_headerPages[i] = settings.pageButtons[i];
    g_headerDesktopIcon = settings.desktopIcon;

    wuxc::StackPanel header;
    // Across the whole line, whatever columns it has.
    wuxc::Grid::SetRow(header, wuxc::Grid::GetRow(showAll));
    wuxc::Grid::SetColumnSpan(header, 16);
    if (settings.showClock) {
        HideTitles(parent, showAll, 3);
        // The "Show all" button would be where the battery level is. The
        // Start menu shows it again at times: hidden again then.
        g_showAllWasVisible = showAll.Visibility() == wux::Visibility::Visible;
        showAll.Visibility(wux::Visibility::Collapsed);
        g_showAllToken = showAll.RegisterPropertyChangedCallback(
            wux::UIElement::VisibilityProperty(),
            [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
                auto element = sender.try_as<wux::UIElement>();
                if (!element || g_unloading || !g_header ||
                    element.Visibility() != wux::Visibility::Visible)
                    return;
                g_showAllWasVisible = true;
                element.Visibility(wux::Visibility::Collapsed);
            });

        // The time stands out; the date and the battery level are quieter.
        auto text = [](double size, double opacity) {
            wuxc::TextBlock block;
            block.FontSize(size);
            block.Opacity(opacity);
            block.VerticalAlignment(wux::VerticalAlignment::Center);
            block.IsHitTestVisible(false);
            return block;
        };
        wuxc::StackPanel left;
        left.Orientation(wuxc::Orientation::Horizontal);
        left.Spacing(10);
        left.HorizontalAlignment(wux::HorizontalAlignment::Left);
        g_clock = text(15, 1);
        // 600: semibold.
        g_clock.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
        g_dateText = text(12, 0.72);
        left.Children().Append(g_clock);
        left.Children().Append(g_dateText);

        wuxc::StackPanel right;
        right.Orientation(wuxc::Orientation::Horizontal);
        right.Spacing(6);
        right.HorizontalAlignment(wux::HorizontalAlignment::Right);
        g_batteryGlyph = MakeGlyph(L"\uE83F");
        g_batteryGlyph.Opacity(0.85);
        g_batteryGlyph.IsHitTestVisible(false);
        g_batteryText = text(12, 0.85);
        // Small icon buttons before the battery, without tooltips: Task
        // Manager, pages of Settings, and all windows away, like Win+D.
        auto smallButton = [](const WCHAR* glyph, int action, int value = 0) {
            wuxc::FontIcon icon = MakeGlyph(glyph);
            icon.FontSize(14);
            wuxc::Button button = MakeButton(icon, nullptr);
            button.Width(28);
            button.Height(24);
            button.VerticalAlignment(wux::VerticalAlignment::Center);
            KeepHandler(button, button.Click(winrt::auto_revoke,
                [action, value](auto&&, auto&&) { ToExplorer(g_msgAction, action, value); }));
            return button;
        };
        if (settings.screenNumbersButton) {
            // A screen with a number in it.
            g_screensButton = smallButton(L"\uE7F4", ACTION_SCREEN_NUMBERS);
            wuxc::TextBlock one = text(8, 1);
            one.Text(L"1");
            one.FontWeight(winrt::Windows::UI::Text::FontWeight{700});
            one.HorizontalAlignment(wux::HorizontalAlignment::Center);
            one.VerticalAlignment(wux::VerticalAlignment::Center);
            one.Margin({0, -3, 0, 0});
            one.IsHitTestVisible(false);
            wuxc::Grid picture;
            picture.Children().Append(g_screensButton.Content().as<wux::UIElement>());
            picture.Children().Append(one);
            g_screensButton.Content(picture);
            right.Children().Append(g_screensButton);
            UpdateScreensButton();
        }
        if (settings.taskManagerButton)
            right.Children().Append(smallButton(L"\uE9D9", ACTION_TASK_MANAGER));
        for (int page : g_headerPages)
            if (page)
                right.Children().Append(
                    smallButton(SETTINGS_PAGES[page].glyph, ACTION_SETTINGS_PAGE, page));
        wuxc::Button desktop =
            smallButton(DESKTOP_ICONS[g_headerDesktopIcon].glyph, ACTION_SHOW_DESKTOP);
        desktop.Margin({0, 0, 6, 0});
        right.Children().Append(desktop);
        g_batteryGlyph.VerticalAlignment(wux::VerticalAlignment::Center);
        right.Children().Append(g_batteryGlyph);
        right.Children().Append(g_batteryText);

        wuxc::Grid line;
        line.Children().Append(left);
        line.Children().Append(right);
        header.Children().Append(line);
        g_headerLine = line;
        g_headerRule = MakeRule();
        header.Children().Append(g_headerRule);
    }
    wuxc::StackPanel tasks;
    g_taskColumns = 0;
    header.Children().Append(tasks);
    // A line between the open windows and the pinned apps.
    g_taskRule = MakeRule();
    header.Children().Append(g_taskRule);
    parent.Children().Append(header);
    g_header = header;
    g_taskItems = tasks;
    AlignHeader();
    KeepHandler(header, header.SizeChanged(winrt::auto_revoke, [](auto&&, auto&&) {
        if (!g_unloading)
            Guarded(L"the header's layout", [] { HeaderResized(); });
    }));
    FillTasks();
    UpdateClock();
    UpdateBattery();
    g_clockTimer = wux::DispatcherTimer();
    g_clockTimer.Interval(std::chrono::seconds(1));
    KeepHandler(g_clockTimer, g_clockTimer.Tick(winrt::auto_revoke, [](auto&&, auto&&) {
        Guarded(L"the clock", [] {
            UpdateClock();
            UpdateBattery();
        });
    }));
    g_clockTimer.Start();
}

////////////////////////////////////////////////////////////////////////////////
// Smaller icons of the pinned apps. Only the picture is drawn smaller; the
// tile keeps its size, so the layout of the Start menu isn't disturbed.

struct TilePass {
    wux::FrameworkElement tile;
    double scale;
    bool center, centered;
};

void WalkTile(wux::DependencyObject parent, TilePass& pass, int depth) {
    if (!parent || depth <= 0)
        return;
    bool names = settings.pinnedNames || g_unloading;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        // The part of a tile that has the app's name.
        if (auto element = child.try_as<wux::FrameworkElement>()) {
            if (element.Name() == L"DisplayNameAndDownloadIconContainer") {
                element.Visibility(names ? wux::Visibility::Visible : wux::Visibility::Collapsed);
                continue;
            }
        }
        auto image = child.try_as<wuxc::Image>();
        if (!image) {
            WalkTile(child, pass, depth - 1);
            continue;
        }
        image.RenderTransform(nullptr);
        if (pass.center) {
            // In the tight grid the picture is near the top of its cell, where
            // the tile had it above the name: moved to the middle of the cell,
            // which is what lights up under the pointer.
            if (pass.centered || image.ActualWidth() <= 0 || pass.tile.ActualWidth() <= 0)
                continue;
            pass.centered = true;
            double cell = 40 / g_compactScale;
            double width = std::min(pass.tile.ActualWidth(), cell);
            double height = std::min(pass.tile.ActualHeight(), cell);
            auto origin = image.TransformToVisual(pass.tile).TransformPoint({0, 0});
            double dx = width / 2 - (origin.X + image.ActualWidth() / 2);
            double dy = height / 2 - (origin.Y + image.ActualHeight() / 2);
            if (dx > 0.5 || dx < -0.5 || dy > 0.5 || dy < -0.5) {
                wuxm::TranslateTransform move;
                move.X(dx);
                move.Y(dy);
                image.RenderTransform(move);
            }
        } else if (pass.scale < 0.999) {
            wuxm::ScaleTransform transform;
            transform.ScaleX(pass.scale);
            transform.ScaleY(pass.scale);
            image.RenderTransformOrigin({0.5f, 0.5f});
            image.RenderTransform(transform);
        }
    }
}

void ScaleIcons(wux::DependencyObject container, double scale, int depth) {
    TilePass pass{container.try_as<wux::FrameworkElement>(), scale,
                  g_compactOn && !g_unloading, false};
    if (pass.tile)
        WalkTile(container, pass, depth);
}

void ScalePinned(double scale) {
    auto list = g_pinnedList.get();
    if (!list)
        return;
    uint32_t count = list.Items().Size();
    for (uint32_t i = 0; i < count; i++)
        if (auto container = list.ContainerFromIndex(i))
            ScaleIcons(container, scale, 14);
}

// The pinned apps like the tray icons: without names, the whole list is drawn
// smaller, and laid out in cells that become 40 pixels wide and high. The list
// is given a wider layout than its place (a negative margin), so that after
// the scaling it fills its place, and its height counts scaled as well.
[[clang::no_destroy]] struct {
    bool on;
    double scale;
    wux::Thickness margin;
    wux::HorizontalAlignment alignment;
    double itemWidth, itemHeight;
    int maxColumns;
    winrt::event_token listSize, parentSize;
    winrt::weak_ref<wux::FrameworkElement> parent;
    // How far the list is drawn above its place, to be close under the
    // header.
    double lift;
    wuxm::CompositeTransform transform{nullptr};
    // The width the rows are centered in, and how many cells fit in it, both
    // as drawn (scaled).
    double avail;
    int columns;
    // The list's own scrolling, which is left to the page.
    wuxc::ScrollMode verticalMode, horizontalMode;
    wuxc::ScrollBarVisibility verticalBar, horizontalBar;
} g_compact;
constexpr double COMPACT_CELL = ROW_CELL;

// A tile moved sideways so that its row is centered. The list puts the tiles
// of a row from the left; the move is the same for all tiles of a row.
void CenterTile(wux::DependencyObject const& container, int index) {
    auto element = container.try_as<wux::UIElement>();
    auto list = g_pinnedList.get();
    if (!element || !list)
        return;
    double x = 0;
    int columns = g_compact.columns;
    if (g_compact.on && !g_unloading && columns > 0 && index >= 0) {
        int count = (int)list.Items().Size();
        int inRow = std::min(columns, count - index / columns * columns);
        if (inRow > 0)
            x = (g_compact.avail - inRow * COMPACT_CELL) / 2 / g_compact.scale;
        if (x < 0)
            x = 0;
    }
    auto transform = element.RenderTransform();
    auto shift = transform.try_as<wuxm::TranslateTransform>();
    if (!shift) {
        // Not one of the mod's.
        if (transform || x == 0)
            return;
        shift = wuxm::TranslateTransform();
        element.RenderTransform(shift);
    }
    if (shift.X() != x)
        shift.X(x);
}

void CenterPinned() {
    auto list = g_pinnedList.get();
    if (!list)
        return;
    uint32_t count = list.Items().Size();
    for (uint32_t i = 0; i < count; i++)
        if (auto container = list.ContainerFromIndex(i))
            CenterTile(container, (int)i);
}
void ScalePinned(double scale);
void LayoutCompact();
bool g_centerPending;

// The page with the pinned apps scrolls, and has more room than the small
// icons need: it would scroll over empty space. Scrolling is blocked while
// everything fits, down to the last pinned app, and allowed when there are
// more pinned apps than fit.
[[clang::no_destroy]] winrt::weak_ref<wuxc::ScrollViewer> g_pageScroll;
winrt::event_token g_pageScrollSize;
bool g_scrollBlocked;
wuxc::ScrollMode g_pageVerticalMode = wuxc::ScrollMode::Auto;
wuxc::ScrollBarVisibility g_pageVerticalBar = wuxc::ScrollBarVisibility::Auto;
wuxc::ScrollMode g_pageHorizontalMode = wuxc::ScrollMode::Auto;
wuxc::ScrollBarVisibility g_pageHorizontalBar = wuxc::ScrollBarVisibility::Auto;

void FitPage() {
    auto scroll = g_pageScroll.get();
    auto list = g_pinnedList.get();
    if (!scroll)
        return;
    bool block = false;
    if (list && g_header && g_compact.on && settings.pinnedOnly && !g_unloading &&
        scroll.ViewportHeight() > 0) {
        uint32_t count = list.Items().Size();
        auto last = count ? list.ContainerFromIndex(count - 1).try_as<wux::FrameworkElement>()
                          : nullptr;
        // A last app that has no tile yet is far down the page: it scrolls.
        if (last && last.ActualHeight() > 0) {
            wf::Rect place = last.TransformToVisual(scroll).TransformBounds(
                {0, 0, (float)last.ActualWidth(), (float)last.ActualHeight()});
            double bottom = place.Y + place.Height + scroll.VerticalOffset();
            block = bottom + 4 <= scroll.ViewportHeight();
        } else if (!count) {
            block = true;
        }
    }
    if (block == g_scrollBlocked)
        return;
    g_scrollBlocked = block;
    if (block) {
        scroll.ChangeView(nullptr, 0.0, nullptr, true);
        scroll.VerticalScrollMode(wuxc::ScrollMode::Disabled);
        scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Hidden);
    } else {
        scroll.VerticalScrollMode(g_pageVerticalMode);
        scroll.VerticalScrollBarVisibility(g_pageVerticalBar);
    }
}

// The Start menu keeps room between the header and the tiles, for big tiles
// and, on the page that also lists all apps, for rows of tiles that aren't
// there. Where the list is put inside that room can't be changed from here in
// every layout, so the list is drawn higher instead (which leaves its place
// alone): by as much as it is measured to be below the header. The row of
// open windows starts where the pinned apps start.
void AdjustLift() {
    auto list = g_pinnedList.get();
    if (!list || !g_header || !g_compact.on || !g_compact.transform)
        return;
    auto first = list.ContainerFromIndex(0).try_as<wux::FrameworkElement>();
    if (!first || first.ActualHeight() <= 0 || g_header.ActualHeight() <= 0)
        return;
    auto origin = first.TransformToVisual(g_header).TransformPoint({0, 0});
    // Where the rows start, not where the first tile was moved to center its
    // row.
    if (auto panel = list.ItemsPanelRoot())
        origin.X = panel.TransformToVisual(g_header).TransformPoint({0, 0}).X;
    if (origin.X >= 0 && origin.X < 400 &&
        (origin.X - g_headerLeft > 1 || origin.X - g_headerLeft < -1)) {
        g_headerLeft = origin.X;
        AlignHeader();
    }
    double change = origin.Y - g_header.ActualHeight() - 6;
    if (change <= -1 || change >= 1) {
        double lift = g_compact.lift + change;
        lift = lift < -100 ? -100 : lift > 1200 ? 1200 : lift;
        g_compact.lift = lift;
        g_compact.transform.TranslateY(-lift);
    }
    FitPage();
}

void ResetLift() {
    g_compact.lift = 0;
    if (g_compact.transform)
        g_compact.transform.TranslateY(0);
    FitPage();
}

void LayoutCompact() {
    auto list = g_pinnedList.get();
    auto parent = g_compact.parent.get();
    if (!list || !parent || !g_compact.on)
        return;
    double k = g_compact.scale, width = parent.ActualWidth(), height = list.ActualHeight();
    if (width < COMPACT_CELL)
        return;
    if (auto panel = list.ItemsPanelRoot().try_as<wuxc::ItemsWrapGrid>()) {
        // The room the rows have: the list's place less the space before the
        // first cell, on both sides.
        double before = panel.TransformToVisual(parent).TransformPoint({0, 0}).X;
        if (before < 0 || before > width / 4)
            before = 0;
        g_compact.avail = width - 2 * before;
        int columns = RowColumns(g_compact.avail);
        bool changed = columns != g_compact.columns;
        g_compact.columns = columns;
        g_gridColumns = columns;
        if (changed && g_taskColumns && g_taskColumns != columns)
            FillTasks();
        if (panel.ItemWidth() != COMPACT_CELL / k)
            panel.ItemWidth(COMPACT_CELL / k);
        if (panel.ItemHeight() != COMPACT_CELL / k)
            panel.ItemHeight(COMPACT_CELL / k);
        if (panel.MaximumRowsOrColumns() != columns)
            panel.MaximumRowsOrColumns(columns);
    }
    wux::Thickness m = g_compact.margin;
    m.Right -= width * (1 - k) / k;
    m.Bottom -= height * (1 - k);
    wux::Thickness now = list.Margin();
    if (now.Right != m.Right || now.Bottom != m.Bottom)
        list.Margin(m);
    // The pictures are centered once the cells have their new size.
    if (!g_centerPending) {
        g_centerPending = true;
        Queue(list.Dispatcher(), wuc::CoreDispatcherPriority::Low, [] {
            g_centerPending = false;
            if (!g_unloading && g_compactOn) {
                ScalePinned(1);
                AdjustLift();
                CenterPinned();
            }
        });
    }
}

// The header got another height (a row of windows more or less): the list is
// measured again.
void HeaderResized() {
    LayoutCompact();
    // Without the small pinned apps, the open windows fill rows by the
    // header's own width.
    if (!g_compact.on && g_taskColumns && g_taskColumns != TaskColumns())
        FillTasks();
}

void RemoveCompact() {
    if (!g_compact.on)
        return;
    g_compact.on = false;
    g_compactOn = false;
    auto list = g_pinnedList.get();
    if (auto parent = g_compact.parent.get())
        if (g_compact.parentSize)
            parent.SizeChanged(g_compact.parentSize);
    g_compact.columns = 0;
    g_gridColumns = 0;
    if (list) {
        CenterPinned();
        if (auto panel = list.ItemsPanelRoot().try_as<wuxc::Panel>())
            for (auto tile : panel.Children())
                CenterTile(tile, -1);
        wuxc::ScrollViewer::SetVerticalScrollMode(list, g_compact.verticalMode);
        wuxc::ScrollViewer::SetHorizontalScrollMode(list, g_compact.horizontalMode);
        wuxc::ScrollViewer::SetVerticalScrollBarVisibility(list, g_compact.verticalBar);
        wuxc::ScrollViewer::SetHorizontalScrollBarVisibility(list, g_compact.horizontalBar);
        if (g_compact.listSize)
            list.SizeChanged(g_compact.listSize);
        list.RenderTransform(nullptr);
        list.Margin(g_compact.margin);
        list.HorizontalAlignment(g_compact.alignment);
        if (auto panel = list.ItemsPanelRoot().try_as<wuxc::ItemsWrapGrid>()) {
            panel.ItemWidth(g_compact.itemWidth);
            panel.ItemHeight(g_compact.itemHeight);
            panel.MaximumRowsOrColumns(g_compact.maxColumns);
        }
    }
    g_compact.listSize = {};
    g_compact.parentSize = {};
    g_compact.parent = nullptr;
    g_compact.transform = nullptr;
    g_compact.lift = 0;
    // The header was aligned with the small tiles.
    g_headerLeft = -1;
    AlignHeader();
    if (!g_unloading && g_taskColumns && g_taskColumns != TaskColumns())
        FillTasks();
}

void ApplyCompact(bool on, double scale) {
    auto list = g_pinnedList.get();
    if (!list || !on) {
        RemoveCompact();
        return;
    }
    if (g_compact.on && g_compact.scale != scale)
        RemoveCompact();
    if (!g_compact.on) {
        auto parent = wuxm::VisualTreeHelper::GetParent(list).try_as<wux::FrameworkElement>();
        auto panel = list.ItemsPanelRoot().try_as<wuxc::ItemsWrapGrid>();
        if (!parent || !panel)
            return;
        g_compact.on = true;
        g_compact.lift = 0;
        g_compactOn = true;
        g_compactScale = scale;
        g_compact.scale = scale;
        g_compact.parent = parent;
        g_compact.margin = list.Margin();
        g_compact.alignment = list.HorizontalAlignment();
        g_compact.itemWidth = panel.ItemWidth();
        g_compact.itemHeight = panel.ItemHeight();
        g_compact.maxColumns = panel.MaximumRowsOrColumns();
        // One scrolling for the open windows and the pinned apps together:
        // the page's. The list doesn't scroll by itself, in no direction.
        g_compact.verticalMode = wuxc::ScrollViewer::GetVerticalScrollMode(list);
        g_compact.horizontalMode = wuxc::ScrollViewer::GetHorizontalScrollMode(list);
        g_compact.verticalBar = wuxc::ScrollViewer::GetVerticalScrollBarVisibility(list);
        g_compact.horizontalBar = wuxc::ScrollViewer::GetHorizontalScrollBarVisibility(list);
        wuxc::ScrollViewer::SetVerticalScrollMode(list, wuxc::ScrollMode::Disabled);
        wuxc::ScrollViewer::SetHorizontalScrollMode(list, wuxc::ScrollMode::Disabled);
        // Hidden, not Disabled: the list keeps being measured as before.
        wuxc::ScrollViewer::SetVerticalScrollBarVisibility(list, wuxc::ScrollBarVisibility::Hidden);
        if (g_compact.horizontalBar != wuxc::ScrollBarVisibility::Disabled)
            wuxc::ScrollViewer::SetHorizontalScrollBarVisibility(
                list, wuxc::ScrollBarVisibility::Hidden);
        Wh_Log(L"Pinned apps: cell %.0fx%.0f, at most %d in a row, list %.0fx%.0f in %.0f",
               g_compact.itemWidth, g_compact.itemHeight, g_compact.maxColumns,
               list.ActualWidth(), list.ActualHeight(), parent.ActualWidth());
        // Smaller, and (set when it was measured) higher.
        wuxm::CompositeTransform transform;
        transform.ScaleX(scale);
        transform.ScaleY(scale);
        list.RenderTransformOrigin({0, 0});
        list.RenderTransform(transform);
        g_compact.transform = transform;
        list.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        g_compact.listSize = list.SizeChanged(
            [](auto&&, auto&&) { Guarded(L"the pinned apps' layout", [] { LayoutCompact(); }); });
        g_compact.parentSize = parent.SizeChanged(
            [](auto&&, auto&&) { Guarded(L"the pinned apps' layout", [] { LayoutCompact(); }); });
    }
    LayoutCompact();
}

void ApplyPinnedScale(wux::FrameworkElement content) {
    if (!g_pinnedList.get()) {
        RemoveCompact();
        g_pinnedToken = {};
        auto element = FindByName(content, L"PinnedList", 48);
        auto list = element ? element.try_as<wuxc::ListViewBase>() : nullptr;
        if (!list)
            return;
        g_pinnedList = list;
        // Tiles are made as they scroll into view, and their pictures a
        // moment after that.
        g_pinnedToken = list.ContainerContentChanging(
            [](auto&&, wuxc::ContainerContentChangingEventArgs const& args) {
                Guarded(L"a pinned app", [&] {
                    auto container = args.ItemContainer();
                    if (!container || g_unloading)
                        return;
                    int index = args.ItemIndex();
                    Queue(container.Dispatcher(), wuc::CoreDispatcherPriority::Low,
                          [container, index] {
                              if (g_unloading)
                                  return;
                              ScaleIcons(container,
                                         g_compact.on ? 1 : settings.pinnedIconScale / 100.0, 14);
                              CenterTile(container, index);
                              // An app pinned or unpinned changes the last row.
                              CenterPinned();
                          });
                });
            });
    }
    // Without the names: the whole list smaller, as a tight grid. With them:
    // the tiles as they are, only their pictures smaller.
    double scale = settings.pinnedIconScale / 100.0;
    bool compact = !g_unloading && !settings.pinnedNames && scale < 0.999;
    ApplyCompact(compact, scale);
    ScalePinned(g_unloading || g_compact.on ? 1 : scale);
}

void RemovePinnedScale() {
    RemoveCompact();
    ScalePinned(1);
    if (auto list = g_pinnedList.get()) {
        // Also the tiles that aren't shown at the moment and are used again
        // later.
        if (auto panel = list.ItemsPanelRoot().try_as<wuxc::Panel>())
            for (auto tile : panel.Children())
                ScaleIcons(tile, 1, 14);
        if (g_pinnedToken)
            list.ContainerContentChanging(g_pinnedToken);
    }
    g_pinnedToken = {};
    g_pinnedList = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Only the pinned apps. The Start menu reads the policies that hide the other
// parts when it starts (see the hook below); a Start menu that was running
// before the mod has them. They are hidden here then: the title of the list
// of all apps, its items, and the recommended part. The pinned apps are the
// header of that list, and stay.

[[clang::no_destroy]] std::vector<winrt::weak_ref<wux::UIElement>> g_hiddenParts;

void RemovePinnedOnly() {
    for (auto& hidden : g_hiddenParts)
        if (auto element = hidden.get())
            element.Visibility(wux::Visibility::Visible);
    g_hiddenParts.clear();
}

// The page the pinned apps are on: the first thing that scrolls above them.
void FindPage() {
    auto list = g_pinnedList.get();
    if (!list || g_pageScroll.get())
        return;
    wux::DependencyObject parent = wuxm::VisualTreeHelper::GetParent(list);
    for (int level = 0; parent && level < 40; level++) {
        if (auto scroll = parent.try_as<wuxc::ScrollViewer>()) {
            g_pageScroll = scroll;
            g_scrollBlocked = false;
            g_pageVerticalMode = scroll.VerticalScrollMode();
            g_pageVerticalBar = scroll.VerticalScrollBarVisibility();
            // Up and down only: the small pinned apps are laid out wider than
            // their place, which mustn't make the page scroll sideways.
            g_pageHorizontalMode = scroll.HorizontalScrollMode();
            g_pageHorizontalBar = scroll.HorizontalScrollBarVisibility();
            // The bar is only hidden, not disabled, which would measure the
            // page anew.
            scroll.HorizontalScrollMode(wuxc::ScrollMode::Disabled);
            if (g_pageHorizontalBar != wuxc::ScrollBarVisibility::Disabled)
                scroll.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Hidden);
            scroll.ChangeView(0.0, nullptr, nullptr, true);
            g_pageScrollSize = scroll.SizeChanged([](auto&&, auto&&) {
                if (!g_unloading)
                    Guarded(L"the page's scrolling", [] { FitPage(); });
            });
            return;
        }
        parent = wuxm::VisualTreeHelper::GetParent(parent);
    }
}

void ForgetPage() {
    if (auto scroll = g_pageScroll.get()) {
        FitPage();
        scroll.HorizontalScrollMode(g_pageHorizontalMode);
        scroll.HorizontalScrollBarVisibility(g_pageHorizontalBar);
        if (g_pageScrollSize)
            scroll.SizeChanged(g_pageScrollSize);
    }
    g_pageScrollSize = {};
    g_pageScroll = nullptr;
    g_scrollBlocked = false;
}

void ApplyPinnedOnly() {
    FindPage();
    if (!settings.pinnedOnly || g_unloading) {
        RemovePinnedOnly();
        FitPage();
        return;
    }
    auto list = g_pinnedList.get();
    if (!list)
        return;
    auto hide = [](wux::UIElement const& element) {
        if (!element || element.Visibility() != wux::Visibility::Visible)
            return;
        element.Visibility(wux::Visibility::Collapsed);
        for (auto& hidden : g_hiddenParts)
            if (hidden.get() == element)
                return;
        g_hiddenParts.push_back(winrt::make_weak(element));
    };
    // Up from the pinned apps: the header they are in, then the list of all
    // apps that has that header.
    wux::DependencyObject parent = wuxm::VisualTreeHelper::GetParent(list);
    for (int level = 0; parent && level < 40; level++) {
        if (auto element = parent.try_as<wux::FrameworkElement>()) {
            auto name = element.Name();
            if (name == L"TopLevelHeader") {
                int count = wuxm::VisualTreeHelper::GetChildrenCount(element);
                for (int i = 0; i < count; i++) {
                    auto child =
                        wuxm::VisualTreeHelper::GetChild(element, i).try_as<wux::FrameworkElement>();
                    if (child && (child.Name() == L"AllListHeading" ||
                                  child.Name() == L"TopLevelSuggestionsRoot"))
                        hide(child);
                }
            } else if (name == L"AllAppsGrid") {
                if (auto all = element.try_as<wuxc::ListViewBase>())
                    hide(all.ItemsPanelRoot());
                break;
            }
        }
        parent = wuxm::VisualTreeHelper::GetParent(parent);
    }
    // Whether the page scrolls depends on the layout, which may have changed
    // (the small pinned apps or the header turned off).
    FitPage();
}

////////////////////////////////////////////////////////////////////////////////
// Applying.

[[clang::no_destroy]] winrt::weak_ref<wux::UIElement> g_pressRoot;
[[clang::no_destroy]] wf::IInspectable g_pressHandler{nullptr};

bool Apply() {
    try {
        auto window = wux::Window::Current();
        auto content = window ? window.Content().try_as<wux::FrameworkElement>() : nullptr;
        if (!content)
            return false;
        // The colors are chosen when the parts are made: made again after the
        // theme changed.
        bool dark = content.ActualTheme() == wux::ElementTheme::Dark;
        if (dark != g_darkTheme) {
            g_darkTheme = dark;
            RemoveTray();
            RemovePower();
            RemoveClock();
        }
        // A press anywhere in the Start menu: Explorer closes an app's menu
        // that is shown over it.
        if (!g_pressRoot.get()) {
            g_pressHandler =
                winrt::box_value(wux::Input::PointerEventHandler([](auto&&, auto&&) {
                    if (!g_unloading)
                        ToExplorer(g_msgAction, ACTION_POINTER, 0);
                }));
            content.AddHandler(wux::UIElement::PointerPressedEvent(), g_pressHandler, true);
            g_pressRoot = content.as<wux::UIElement>();
        }
        ApplyEdge();
        ApplyTray(content);
        ApplyClock(content);
        ApplyPinnedScale(content);
        ApplyPinnedOnly();
        // The buttons are kept as long as they are in the tree.
        if (!g_powerPanel || !wuxm::VisualTreeHelper::GetParent(g_powerPanel) ||
            !settings.powerButtons || g_unloading)
            ApplyPower(content);
        bool trayDone = !settings.trayInStart || g_tray;
        bool powerDone = !settings.powerButtons || g_powerPanel;
        bool headerDone = !(settings.showClock || settings.taskRow) || g_header;
        return g_unloading || (trayDone && powerDone && headerDone);
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Applying failed: %08X %s", (unsigned)e.code(), e.message().c_str());
    } catch (...) {
        Wh_Log(L"Applying failed");
    }
    return true;
}

// The Start menu fills in its content after it becomes visible: tried again a
// few times until everything was found.
void ApplyWithRetry() {
    if (g_unloading)
        return;
    if (Apply()) {
        if (g_retryTimer)
            g_retryTimer.Stop();
        return;
    }
    if (!g_retryTimer) {
        g_retryTimer = wux::DispatcherTimer();
        g_retryTimer.Interval(std::chrono::milliseconds(250));
        KeepHandler(g_retryTimer, g_retryTimer.Tick(winrt::auto_revoke, [](auto&&, auto&&) {
            Guarded(L"applying again", [] {
                if (g_unloading || Apply() || ++g_retries >= 12)
                    g_retryTimer.Stop();
            });
        }));
    }
    g_retries = 0;
    g_retryTimer.Start();
}

// A name that scrolls starts again from its beginning: when the Start menu is
// shown, not each time it becomes the active window again, which happens
// every few seconds while it is open.
void RestartScrolling() {
    for (Tile& tile : g_tiles)
        if (tile.scroll) {
            tile.scroll.Stop();
            tile.scroll.Begin();
        }
}

void OnVisible() {
    if (g_unloading)
        return;
    ApplyWithRetry();
    // The icons may have changed while the Start menu was closed, and
    // Explorer may have been restarted. Explorer reads the state of the quick
    // controls, and watches for the Alt key, only while the Start menu is
    // open.
    if (g_client)
        ToExplorer(g_msgHello, (WPARAM)g_client, 1);
}

void OnHidden() {
    if (g_client && !g_unloading)
        ToExplorer(g_msgHello, (WPARAM)g_client, 0);
}

////////////////////////////////////////////////////////////////////////////////
// A menu from Explorer: the menu of a tray icon's app, or of a window of the
// row. Shown at the icon that was right-clicked, as a menu of the Start menu,
// which closes with it. Explorer is told what was chosen.

// The menu that is open. Its handlers are removed when it closes, or when the
// mod is turned off while it is open.
struct OpenMenu {
    wuxc::MenuFlyout menu{nullptr};
    std::vector<std::pair<wuxc::MenuFlyoutItem, winrt::event_token>> items;
    winrt::event_token closed;
    UINT serial = 0;
    std::shared_ptr<bool> chosen;
};
[[clang::no_destroy]] OpenMenu g_openMenu;

// Removes the handlers of the open menu. Unless it closed by itself: hides
// it, and tells Explorer that nothing was chosen.
void ForgetMenu(bool hide) {
    OpenMenu open = std::move(g_openMenu);
    g_openMenu = {};
    if (!open.menu)
        return;
    for (auto& [item, token] : open.items)
        item.Click(token);
    open.menu.Closed(open.closed);
    if (hide) {
        open.menu.Hide();
        if (open.chosen && !*open.chosen)
            ToExplorer(g_msgMenu, open.serial, (LPARAM)-1);
    }
}

void ShowMenu(const WireMenu& head, const std::vector<WireMenuItem>& wire) {
    ForgetMenu(true);
    UINT serial = head.serial;
    auto anchor = g_menuAnchor.get();
    if (g_unloading || !anchor || head.key != g_menuKey ||
        !wuxm::VisualTreeHelper::GetParent(anchor)) {
        ToExplorer(g_msgMenu, serial, (LPARAM)-1);
        return;
    }
    using ItemList = winrt::Windows::Foundation::Collections::IVector<wuxc::MenuFlyoutItemBase>;
    wuxc::MenuFlyout menu;
    OpenMenu open;
    // The items of each submenu, by the place of the item that opens it.
    std::vector<ItemList> lists(wire.size(), nullptr);
    auto chosen = std::make_shared<bool>(false);
    for (size_t i = 0; i < wire.size(); i++) {
        const WireMenuItem& w = wire[i];
        ItemList target = menu.Items();
        if (w.parent >= 0 && (size_t)w.parent < i && lists[w.parent])
            target = lists[w.parent];
        WCHAR text[97]{};
        memcpy(text, w.text, sizeof(w.text));
        if (w.flags & MENU_SEPARATOR) {
            target.Append(wuxc::MenuFlyoutSeparator());
            continue;
        }
        bool enabled = !(w.flags & (MENU_DISABLED | MENU_HEADER));
        if (w.flags & MENU_SUBMENU) {
            wuxc::MenuFlyoutSubItem sub;
            sub.Text(text);
            sub.IsEnabled(enabled);
            lists[i] = sub.Items();
            target.Append(sub);
            continue;
        }
        wuxc::MenuFlyoutItem item{nullptr};
        if (w.flags & MENU_CHECKED) {
            wuxc::ToggleMenuFlyoutItem toggle;
            toggle.IsChecked(true);
            item = toggle;
        } else {
            item = wuxc::MenuFlyoutItem();
        }
        item.Text(text);
        item.IsEnabled(enabled);
        int index = (int)i;
        auto token = item.Click([serial, index, chosen](auto&&, auto&&) {
            *chosen = true;
            ToExplorer(g_msgMenu, serial, index);
        });
        open.items.emplace_back(item, token);
        target.Append(item);
    }
    open.closed = menu.Closed([serial, chosen](auto&&, auto&&) {
        Guarded(L"a menu", [&] {
            if (!*chosen)
                ToExplorer(g_msgMenu, serial, (LPARAM)-1);
            ForgetMenu(false);
        });
    });
    open.menu = menu;
    open.serial = serial;
    open.chosen = chosen;
    g_openMenu = std::move(open);
    menu.ShowAt(anchor);
}

////////////////////////////////////////////////////////////////////////////////
// From Explorer.

LRESULT CALLBACK ClientProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_COPYDATA) {
        auto* cds = (COPYDATASTRUCT*)lp;
        if (!cds || g_unloading)
            return FALSE;
        if (cds->dwData == TOKEN_MAGIC) {
            if (!cds->lpData || cds->cbData != sizeof(g_token))
                return FALSE;
            memcpy(&g_token, cds->lpData, sizeof(g_token));
            return TRUE;
        }
        if (cds->dwData == STATE_MAGIC && cds->cbData == sizeof(WireState) && cds->lpData) {
            memcpy(&g_state, cds->lpData, sizeof(g_state));
            g_haveState = true;
            try {
                UpdateBattery();
                UpdateQuick();
            } catch (...) {
                g_updatingQuick = false;
                Wh_Log(L"Showing the quick controls failed");
            }
            return TRUE;
        }
        if (cds->dwData == MENU_MAGIC) {
            if (!cds->lpData || cds->cbData < sizeof(WireMenu))
                return FALSE;
            WireMenu head;
            memcpy(&head, cds->lpData, sizeof(head));
            if (!head.count || head.count > 200 ||
                cds->cbData < sizeof(WireMenu) + head.count * sizeof(WireMenuItem))
                return FALSE;
            std::vector<WireMenuItem> items(head.count);
            memcpy(items.data(), (const BYTE*)cds->lpData + sizeof(WireMenu),
                   head.count * sizeof(WireMenuItem));
            // Shown when this message is answered: Explorer waits for that.
            try {
                Queue(wuc::CoreWindow::GetForCurrentThread().Dispatcher(),
                      wuc::CoreDispatcherPriority::Normal, [head, items] {
                          try {
                              ShowMenu(head, items);
                          } catch (...) {
                              Wh_Log(L"Showing a menu failed");
                              ToExplorer(g_msgMenu, head.serial, (LPARAM)-1);
                          }
                      });
            } catch (...) {
                return FALSE;
            }
            return TRUE;
        }
        if (cds->dwData != ICONS_MAGIC && cds->dwData != TASKS_MAGIC)
            return FALSE;
        bool tasks = cds->dwData == TASKS_MAGIC;
        std::vector<Icon>& shown = tasks ? g_tasks : g_icons;
        size_t count = cds->cbData / sizeof(WireIcon);
        auto* wire = (const WireIcon*)cds->lpData;
        std::vector<Icon> list;
        for (size_t i = 0; wire && i < count && i < 256; i++) {
            Icon icon;
            icon.key = wire[i].key;
            icon.flags = wire[i].flags;
            WCHAR tip[129]{};
            memcpy(tip, wire[i].tip, sizeof(wire[i].tip));
            icon.tip = tip;
            icon.px.assign(wire[i].px, wire[i].px + sizeof(wire[i].px));
            list.push_back(std::move(icon));
        }
        // What is shown is changed where the new list differs from it.
        std::vector<Icon> before = std::move(shown);
        shown = std::move(list);
        try {
            if (tasks)
                FillTasks(&before);
            else
                FillTray(&before);
        } catch (...) {
            Wh_Log(L"Showing the icons failed");
        }
        return TRUE;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

////////////////////////////////////////////////////////////////////////////////
// Starting and stopping, on the UI thread.

bool Init() {
    if (g_ready)
        return true;
    wuc::CoreWindow coreWindow{nullptr};
    try {
        coreWindow = wuc::CoreWindow::GetForCurrentThread();
    } catch (...) {
    }
    if (!coreWindow)
        return false;

    HINSTANCE inst = GetModuleHandle(nullptr);
    WNDCLASS wc{};
    wc.lpfnWndProc = ClientProc;
    wc.hInstance = inst;
    wc.lpszClassName = START_CLASS;
    RegisterClass(&wc);
    g_client = CreateWindowEx(0, START_CLASS, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, inst,
                              nullptr);
    if (!g_client)
        Wh_Log(L"The Start menu window wasn't created: %u", GetLastError());

    g_visibleToken = coreWindow.VisibilityChanged([](auto&&, wuc::VisibilityChangedEventArgs const& e) {
        Guarded(L"showing or hiding", [&] {
            if (e.Visible()) {
                RestartScrolling();
                OnVisible();
            } else {
                OnHidden();
            }
        });
    });
    g_activatedToken = coreWindow.Activated([](auto&&, wuc::WindowActivatedEventArgs const& e) {
        Guarded(L"activation", [&] {
            if (e.WindowActivationState() != wuc::CoreWindowActivationState::Deactivated)
                OnVisible();
        });
    });
    WatchCoreWindow(coreWindow);
    g_ready = true;
    OnVisible();
    return true;
}

void CALLBACK InitTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    static int tries;
    if (g_unloading || Init() || ++tries >= 100)
        KillTimer(hwnd, id);
}

// The CoreWindow isn't usable yet while it is created.
HWND g_initTimerWindow;
constexpr UINT_PTR INIT_TIMER = 0x53484231;

void InitSoon(HWND hwnd) {
    if (!g_ready && hwnd) {
        g_initTimerWindow = hwnd;
        SetTimer(hwnd, INIT_TIMER, 100, InitTimerProc);
    }
}

void Uninit() {
    g_unloading = true;
    // First, and whatever else fails: the window must not keep calling into
    // the mod after it is gone.
    UnwatchCoreWindow();
    if (g_initTimerWindow)
        KillTimer(g_initTimerWindow, INIT_TIMER);
    g_initTimerWindow = nullptr;
    // Each step on its own: one that fails doesn't keep the others from
    // running, which would leave the Start menu calling into the mod.
    auto step = [](const WCHAR* what, auto&& undo) {
        try {
            undo();
        } catch (...) {
            Wh_Log(L"Undoing failed: %s", what);
        }
    };
    step(L"timer", [] {
        if (g_retryTimer)
            g_retryTimer.Stop();
        g_retryTimer = nullptr;
    });
    step(L"menu", [] { ForgetMenu(true); });
    step(L"window events", [] {
        if (auto coreWindow = wuc::CoreWindow::GetForCurrentThread()) {
            if (g_visibleToken)
                coreWindow.VisibilityChanged(g_visibleToken);
            if (g_activatedToken)
                coreWindow.Activated(g_activatedToken);
        }
        g_visibleToken = {};
        g_activatedToken = {};
    });
    step(L"handlers", [] { RevokeHandlers(); });
    step(L"tray", [] { RemoveTray(); });
    step(L"power buttons", [] { RemovePower(); });
    step(L"header", [] { RemoveClock(); });
    step(L"pinned only", [] { RemovePinnedOnly(); });
    step(L"page", [] { ForgetPage(); });
    step(L"pinned apps", [] { RemovePinnedScale(); });
    step(L"pointer", [] {
        if (auto root = g_pressRoot.get())
            if (g_pressHandler)
                root.RemoveHandler(wux::UIElement::PointerPressedEvent(), g_pressHandler);
        g_pressHandler = nullptr;
        g_pressRoot = nullptr;
    });
    // Whatever the steps above left: the references are released here, as
    // they aren't when the mod's code is unloaded.
    step(L"references", [] {
        if (g_clockTimer)
            g_clockTimer.Stop();
        g_clockTimer = nullptr;
        g_startFrame = nullptr;
        g_powerButton = nullptr;
        g_mainContent = nullptr;
        g_powerParent = nullptr;
        g_tray = nullptr;
        g_trayItems = nullptr;
        for (Tile& tile : g_tiles)
            tile = Tile{};
        g_volumeSlider = nullptr;
        g_brightnessSlider = nullptr;
        g_brightnessRow = nullptr;
        g_volumeRow = nullptr;
        g_volumeGlyph = nullptr;
        g_batteryText = nullptr;
        g_screensButton = nullptr;
        g_header = nullptr;
        g_taskItems = nullptr;
        g_tileGrid = nullptr;
        g_clock = nullptr;
        g_pinnedList = nullptr;
        g_powerPanel = nullptr;
        g_menuAnchor = nullptr;
        g_showAll = nullptr;
        g_hiddenTitles.clear();
        g_dateText = nullptr;
        g_batteryGlyph = nullptr;
        g_headerLine = nullptr;
        g_headerRule = nullptr;
        g_taskRule = nullptr;
        g_compact.parent = nullptr;
        g_compact.transform = nullptr;
        g_pageScroll = nullptr;
        g_hiddenParts.clear();
        g_pressRoot = nullptr;
        g_pressHandler = nullptr;
    });
    if (g_client)
        DestroyWindow(g_client);
    g_client = nullptr;
    UnregisterClass(START_CLASS, GetModuleHandle(nullptr));
    g_icons.clear();
    g_ready = false;
}

////////////////////////////////////////////////////////////////////////////////
// Reaching the UI thread.

HWND FindCoreWindow() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            DWORD pid = 0;
            WCHAR cls[64] = L"";
            if (!GetWindowThreadProcessId(hwnd, &pid) || pid != GetCurrentProcessId() ||
                !GetClassName(hwnd, cls, 64) || lstrcmpiW(cls, L"Windows.UI.Core.CoreWindow"))
                return TRUE;
            *(HWND*)lp = hwnd;
            return FALSE;
        },
        (LPARAM)&found);
    return found;
}

using ThreadProc_t = void (*)();
UINT g_callMessage;

// Runs proc on the thread of the window and waits for it.
bool CallOnWindowThread(HWND hwnd, ThreadProc_t proc) {
    DWORD threadId = GetWindowThreadProcessId(hwnd, nullptr);
    if (!threadId)
        return false;
    if (threadId == GetCurrentThreadId()) {
        proc();
        return true;
    }
    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = (const CWPSTRUCT*)lp;
                if (cwp->message == g_callMessage && cwp->lParam)
                    ((ThreadProc_t)cwp->lParam)();
            }
            return CallNextHookEx(nullptr, code, wp, lp);
        },
        nullptr, threadId);
    if (!hook)
        return false;
    SendMessage(hwnd, g_callMessage, 0, (LPARAM)proc);
    UnhookWindowsHookEx(hook);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Hooks.

bool IsCoreWindowClass(LPCWSTR cls) {
    return cls && ((ULONG_PTR)cls & ~(ULONG_PTR)0xFFFF) &&
           !lstrcmpiW(cls, L"Windows.UI.Core.CoreWindow");
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                           HWND, HMENU, HINSTANCE, PVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR name, DWORD style, int x,
                                    int y, int w, int h, HWND parent, HMENU menu, HINSTANCE inst,
                                    PVOID param, DWORD band) {
    HWND hwnd = CreateWindowInBand_Original(exStyle, cls, name, style, x, y, w, h, parent, menu,
                                            inst, param, band);
    if (hwnd && IsCoreWindowClass(cls))
        InitSoon(hwnd);
    return hwnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                             HWND, HMENU, HINSTANCE, PVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR name, DWORD style,
                                      int x, int y, int w, int h, HWND parent, HMENU menu,
                                      HINSTANCE inst, PVOID param, DWORD band, DWORD flags) {
    HWND hwnd = CreateWindowInBandEx_Original(exStyle, cls, name, style, x, y, w, h, parent,
                                              menu, inst, param, band, flags);
    if (hwnd && IsCoreWindowClass(cls))
        InitSoon(hwnd);
    return hwnd;
}

// Only the pinned apps: the Start menu reads the policies that hide "All apps"
// and "Recommended" from the registry; it is told that they are set. Nothing
// is written to the registry.
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY key, LPCWSTR name, LPDWORD reserved, LPDWORD type,
                                     LPBYTE data, LPDWORD size) {
    if (name && settings.pinnedOnly && !g_unloading &&
        (!lstrcmpiW(name, L"NoStartMenuMorePrograms") ||
         !lstrcmpiW(name, L"HideRecommendedSection"))) {
        if (data && (!size || *size < sizeof(DWORD))) {
            if (size)
                *size = sizeof(DWORD);
            return size ? ERROR_MORE_DATA : ERROR_INVALID_PARAMETER;
        }
        if (type)
            *type = REG_DWORD;
        if (data)
            *(DWORD*)data = 1;
        if (size)
            *size = sizeof(DWORD);
        return ERROR_SUCCESS;
    }
    return RegQueryValueExW_Original(key, name, reserved, type, data, size);
}

bool ModInit() {
    g_callMessage = RegisterWindowMessage(L"StartMenuHub_Call");
    if (HMODULE user32 = GetModuleHandle(L"user32.dll")) {
        if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBand"))
            Wh_SetFunctionHook(p, (void*)CreateWindowInBand_Hook,
                               (void**)&CreateWindowInBand_Original);
        if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBandEx"))
            Wh_SetFunctionHook(p, (void*)CreateWindowInBandEx_Hook,
                               (void**)&CreateWindowInBandEx_Original);
    }
    if (HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll"))
        if (void* p = (void*)GetProcAddress(kernelBase, "RegQueryValueExW"))
            Wh_SetFunctionHook(p, (void*)RegQueryValueExW_Hook,
                               (void**)&RegQueryValueExW_Original);
    return true;
}

void AfterInit() {
    // The Start menu was running already: its window exists.
    if (HWND hwnd = FindCoreWindow())
        CallOnWindowThread(hwnd, [] {
            if (!Init())
                InitSoon(FindCoreWindow());
        });
}

void ModUninit() {
    g_unloading = true;
    HWND hwnd = FindCoreWindow();
    if (hwnd)
        CallOnWindowThread(hwnd, [] { Uninit(); });
    // Work queued on the UI thread before (it is run after a sent message
    // like the one above): waited for, as its code is the mod's. Not forever,
    // for a Start menu that is closing.
    for (int i = 0; g_queued > 0 && i < 200; i++)
        Sleep(10);
    if (g_queued > 0)
        Wh_Log(L"Queued work didn't run: %d", g_queued.load());
    // The last of it returns from the mod's code once the UI thread takes
    // the next message.
    if (hwnd && IsWindow(hwnd))
        CallOnWindowThread(hwnd, [] { RevokeHandlers(); });
}

void SettingsChanged() {
    if (HWND hwnd = FindCoreWindow())
        CallOnWindowThread(hwnd, [] {
            if (!g_ready)
                return;
            // The lower part is built again: its columns may have changed.
            try {
                RemoveTray();
            } catch (...) {
            }
            // The power buttons are made again with the new choice.
            try {
                auto window = wux::Window::Current();
                auto content = window ? window.Content().try_as<wux::FrameworkElement>() : nullptr;
                if (content)
                    ApplyPower(content);
                ApplyWithRetry();
            } catch (...) {
                Wh_Log(L"Applying the new settings failed");
            }
        });
}

}  // namespace start

////////////////////////////////////////////////////////////////////////////////

bool g_isExplorer;

BOOL ModInit() {
    WCHAR path[MAX_PATH] = L"";
    GetModuleFileName(nullptr, path, MAX_PATH);
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    g_isExplorer = !lstrcmpiW(name, L"explorer.exe");

    RegisterMessages();
    LoadSettings();
    if (g_isExplorer) {
        explorer::InitHooks();
        return explorer::Start();
    }
    return start::ModInit();
}

void ModAfterInit() {
    if (!g_isExplorer)
        start::AfterInit();
}

void ModSettingsChanged() {
    LoadSettings();
    if (g_isExplorer)
        explorer::SettingsChanged();
    else
        start::SettingsChanged();
}

void ModUninit() {
    if (g_isExplorer)
        explorer::Stop();
    else
        start::ModUninit();
}

}  // namespace hub

#endif  // _WIN64

////////////////////////////////////////////////////////////////////////////////
// The mod's entry points: the part is chosen by the process the mod is in.

enum { PART_NONE, PART_LAYOUTS, PART_HUB } g_part;

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH] = L"";
    GetModuleFileName(nullptr, path, MAX_PATH);
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    if (!lstrcmpiW(name, L"explorer.exe") || !lstrcmpiW(name, L"StartMenuExperienceHost.exe")) {
#ifdef _WIN64
        g_part = PART_HUB;
        return hub::ModInit();
#else
        // 32-bit Windows: the Start Menu Hub is built for 64-bit only, and
        // these processes aren't hosts of the tool part either.
        return FALSE;
#endif
    }
    // Any other process: the tool part decides by its command line whether it
    // runs there (the host's name differs between versions of Windhawk).
    g_part = PART_LAYOUTS;
    return layouts::ModInit();
}

void Wh_ModAfterInit() {
    if (g_part == PART_LAYOUTS)
        layouts::ModAfterInit();
#ifdef _WIN64
    else if (g_part == PART_HUB)
        hub::ModAfterInit();
#endif
}

void Wh_ModSettingsChanged() {
    if (g_part == PART_LAYOUTS)
        layouts::ModSettingsChanged();
#ifdef _WIN64
    else if (g_part == PART_HUB)
        hub::ModSettingsChanged();
#endif
}

void Wh_ModUninit() {
    if (g_part == PART_LAYOUTS)
        layouts::ModUninit();
#ifdef _WIN64
    else if (g_part == PART_HUB)
        hub::ModUninit();
#endif
}

## 2.2.1 ([Dec 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fbba14b6dd2ab8d2754fe530343c302deaf3d9c3/mods/nimbus-menu.wh.cpp))

* Fix: with the tray on, the bar could crash (heap corruption) whenever the docks were rebuilt, at start or after a settings change. Destroying a dock waits on Explorer, and tray messages sent meanwhile walked the list of docks while a deleted one was still in it. The list is now emptied before any dock is destroyed.
* Fix: the bar no longer sends "TaskbarCreated" to its own windows when it asks apps to add their tray icons again, which rebuilt every dock a few seconds after starting.

## 2.2.0 ([Dec 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/09d7ec67b6978d409913fd58d201d57e3a60d956/mods/nimbus-menu.wh.cpp))

* Clock panel: a timer of any length (typed or with − and +), a stopwatch and Pomodoro with its own focus and break, always the same height; up to three time zones. The dock's clock shows what's left, and the panel says when it ends.
* Dock: progress on app icons (ITaskbarList3 progress, yellow when paused, red on an error); the app's thumbnail buttons in window previews (play/pause, next), with their pictures; the preview peeks at the window like the taskbar (thumbnails and dock stay in front, the × ends the peek) and shows minimized windows; folders and the Recycle Bin on the dock; change an app's icon.
* Screen corners: resting the mouse in a corner opens Start, the control center, Task view or the desktop. Never in games or full screen.
* Quick notices above the dock: charger, Caps Lock, headphones, keyboard language, USB drive (Open and Eject). "Copy code" on notifications with a verification code.
* Control center: keep awake (30 min, 2 h, until turned off); Game, Work and Call scenes that set do not disturb, power and sound output at once and put them back. "Happening now" item for a running timer or download.
* Shelf: "Copied", the latest texts of Windows' clipboard history (off by default). Tray icons: "All" shows every one at once.
* Volume: right-click for Sound settings, Volume mixer, Sound (classic) and Mute.
* Apps opened from the dock and Start are started by Explorer (IShellDispatch2::ShellExecute on the desktop's view), so they aren't children of the Windhawk process; Explorer is 64-bit, which also fixes paths on Windhawk 1.x (32-bit). Apps that update into "app-<version>" folders (Discord, Slack) start through their launcher, so "Run as administrator" set in Properties applies.
* BatteryHub: levels come from the message BatteryHub's own device windows get; older versions are still read from its tray icons. Nimbus doesn't run it or include its code.
* Start search leads to the Settings app's pages; "Classic Windows panels" brings back Control Panel's. A quick click on a pinned app no longer becomes a drag.
* Guided setup: two questions for 2.2 (screen corners, quick notices); "Only what's new" asks only what came after the last round finished. What's new for 2.2.
* Fixes on Windhawk 1.x: shortcuts such as Access's open, pinned Store apps show their icon. Windows 10: Nimbus' icons show; programs with only a small icon aren't tiny on the dock.

## 2.1.0 ([Dec 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/52c51d6c5816ace35a836a5cc8abdc4c457ce0ef/mods/nimbus-menu.wh.cpp))

* Settings redone around the monitors. Each setting that can differ per monitor has `All ① ② ③` in its row: click a number to give that monitor its own value right below it, click again (or "Same as All") to undo. A mini-map of the monitors with Identify sits at the top of those pages, and hovering a monitor's number shows it big on that monitor. Status items, tray icons and the Start button use the same check grid: All, one cell per dock, Center, Start.
* Docks on any edge (bottom, top, left, right) and place on it, per monitor; icons and panels follow the edge. Each dock can show all apps, only open ones, only pinned ones, or none.
* Screen layouts: save how Windows sets up the monitors (which are on, the main one, position, resolution) and switch in one click from the dock, the Center or Start; Windows' 15-second confirmation still applies.
* Tray icons pinned per dock.
* Shelf downloads: drop or paste a link. A direct file is fetched by Nimbus (WinHTTP); videos and pictures on sites go through yt-dlp and gallery-dl only when the user turned that on and installed them (Nimbus never downloads a program). Progress, cancel, video quality, and a notification when done.
* Sound: an app's volume on one output only (complete panel); a Grid panel with every app on every output; a bar shows what is playing where.
* Dock: unread notification count on app icons; each app's recent files and Run as administrator on right-click.
* Auto-hide only while a window covers the dock (it stays out on the desktop), also per monitor.
* Device batteries from BatteryHub (USB receivers) are read from its tray icons' tooltips; Nimbus no longer runs BatteryHub (the old `--json` runner is gone).
* Start: the search does things (sums, units, open windows, lock, sleep, timer, note, empty the Recycle Bin) and opens folders and Run commands (%appdata%, regedit, ms-settings:); restart in safe mode from the power menu.
* Microphone and camera in use: a dot on their icon, click to see which app.
* About and backup: export the settings, a full backup, restore (with undo of the last restore), back to defaults; What's new and a diagnostics log (openings, docks, crashes, freezes; kept two days).
* Guided setup: resume where you stopped, a confirmation before an answer replaces per-monitor choices, questions per page.
* Settings search ignores small words, finds monitors by name, and Enter opens the first result.
* Reliability: if the bar crashes, Windows' taskbar comes back at once and Nimbus reopens; a dock that goes missing (also an auto-hide dock that stops coming back) is made again, and Nimbus restarts itself if that doesn't help.
* Fixes: settings read off the UI thread, slow lookups and jump lists moved to workers, icons retried after failing, pins of apps that update into new folders, tray clicks closing the Center and Start, the keyboard reaching the end of All apps, unmuting in Windows' mixer sticking.

## 2.0.0 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d24319c9fa752c9a0649de112ec7f8f2668cdfb1/mods/nimbus-menu.wh.cpp))

* Tray: the icons of the apps running in the background, next to the status area. Inline with arrows, behind one button (pin the ones you want outside), or in a grid or list panel. Clicks go to the app itself; the middle button pins; drag an icon onto another to reorder.
* Control center: one dock button opens do not disturb, Bluetooth, night light, shortcuts (project, cast, captions, accessibility), each monitor's brightness (DDC/CI), sound, power and any other item placed there. Each item opens its full panel inside it, and it scrolls on small screens.
* Every status item can be in the dock, the control center and Start at once, or off.
* Bluetooth: turn it on and off, paired devices with their battery, connect and disconnect headsets and speakers.
* Notifications: Windows' notifications also show as Nimbus cards (corner of your choice, paused under the mouse, never over games), with their buttons; a bell opens the list, newest first; Win+N can open it. Optional: hide Windows' own banners (asks first, restored when turned off). Its own sounds (15 to pick, or Windows' own), one for notifications and one for reminders.
* Player: what any app plays in Windows' media controls: cover, title, time, controls, shuffle and repeat, that app's volume, switch between apps. In the dock as the cover and title, the cover, the title, bars moving with the sound, or an icon.
* Devices: wireless batteries (Bluetooth, Xbox controllers, and USB receivers through BatteryHub when installed), with warnings at 20% and 10%.
* Notes and reminders: notes stay until deleted; reminders come as Nimbus notifications, late too if the PC was off.
* Shelf: drop files on the dock to keep them for a moment, then drag them anywhere; Ctrl+V turns a copied picture or text into a file.
* Start: smarter search (no accents needed, initials like "vsc", one typo, common nicknames, what you open most first), keyboard navigation in every tab, power buttons that ask before restart or shut down, and a right-click menu with sign out, hibernate and restart to advanced options. All apps refreshes when an app is installed or removed.
* Power modes follow Windows' power plans (High performance, Balanced, Power saver).
* Its own settings window with a live preview; Windhawk's settings tab is empty on purpose (1.x settings carry over). A guided setup asks a few questions on the first run.
* Follows Windows' high contrast and "Animation effects" off.
* Start's Status tab in the control center's look (time, player, round switches, sliders, tray, power, rows), its parts in any order ("Organize": drag them, or Alt + arrows), saved per account.
* Sound panel, simple (the default, as before) or complete (Settings › Status area › Sound): the apps playing on the left and every output on the right. Drag an app onto an output to play it there too, from one output to another to move it, × to take it off one; choose the default output and the one for calls. Complete is off by default because it changes Windows' sound output: the default and communications outputs (IPolicyConfig) and each app's output (the AudioPolicyConfig factory Windows' own Sound settings use), both undocumented by Microsoft; an app on a second output is a copy Nimbus plays through process loopback (documented, Windows 10 2004+) while it runs. An app that picks its own outputs (TeamSpeak, Discord) is muted on the one it's taken off. Going back to Simple puts everything back (every app on the default, copies off, those mutes undone). Listed in the readme's "What it changes in Windows".
* Notification sounds stay audible during calls (Nimbus' audio session opts out of Windows' communications ducking).
* Many fixes: dock clicks on admin windows, panels anchored to their item, faster panels (slow reads moved to worker threads).

## 1.1.0 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e8a0e11d5ea622bf5b9be550aaae98502fec3a35/mods/nimbus-menu.wh.cpp))

* New "Downloads" tab in Start: the newest files in the Downloads folder, plus files downloaded from the internet into any other folder (found with Everything).
* Search box: select text with the mouse or Shift + arrows, and use Ctrl+A, Ctrl+C, Ctrl+X, Ctrl+V, Home, End and Delete.
* Right-click on a file (search results and Downloads): open, open file location, copy path. "Open file location" for desktop apps in All apps too.
* "End task" in the dock's app menu, following the Windows option (Settings > System > For developers), with a new setting to always or never show it.
* Windows key: typing right after it now always goes to Nimbus' Start, also when the keyboard used to go back to the previous window. Pressing it again with Start open only closes it.
* Apps whose window belongs to a helper process, like Steam, are now pinned with the right program and icon.
* With Windows' transparency effects off, or battery saver on, the glass becomes a solid color instead of black.
* Smoother rounded glass corners, and no more stutter when scrolling through all apps.
* New homepage for help and suggestions: https://github.com/igoredm/nimbus-menu

## 1.0.0 ([Nov 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f97981a8e580c12cc3eaa170a499de7e5b087d4b/mods/nimbus-menu.wh.cpp))

Initial release.

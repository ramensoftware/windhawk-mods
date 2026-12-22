## 1.5.1 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ee06fda5b03314a188706b9c97cd7f338486c151/mods/dynamic-island-for-windows.wh.cpp))

* Fixed memory growth when Weather, Air Quality or Transfers stayed open. Thanks to [youraverageguy-123](https://github.com/devcode90/Dynamic-Island-for-Windows/pull/241) for the fix.
* Fixed microphone clicks during animated redraws. Click the dot on the collapsed island or the fully expanded clock to toggle the default Windows recording device. Drag away before releasing to cancel. Hovering elsewhere expands the island without an extra delay.
* Improved wrapping for long Weather and Air Quality descriptions and clarified that the Clock character menu requires the illustrated clock.
* Added switches under **Modules & Features** for the illustrated clock, calendar tab and weather on the collapsed island. Turn off the illustration for a centered time and date. Existing Weather and Transfers preferences are preserved.
* Fixed dashboard controls shifting when a blocked media source had a pinned Lyrics tab.

## 1.5.0 ([Dec 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/92a042cde7be673da4ca9d6b82f8f750445c0598/mods/dynamic-island-for-windows.wh.cpp))

* Redesigned the idle clock with separate hour and minute indicators. Right-click **Clock character** to choose Sky Cat, Aurora Planet, Astronaut or Black Hole and toggle clock reactions.
* Added hourly forecasts, a sky view and an optional Air Quality tab with Indian, US and European indices. Air Quality is off by default.
* Added strip mode, a **Hide in these apps** list and configurable Pomodoro cycles with short and long breaks.
* Added Transfers for downloads, uploads and file copies. Per-app rates require Windows 11 24H2+ and a 64-bit Windhawk host. Taskbar and file progress depend on the app. Transfers saves daily byte totals by app path. Finished download history and online Steam cover searches are optional.
* Enabled File Tray by default. Navigate with page buttons, the mouse wheel or both. Paste a screenshot to save it as a PNG.
* Added optional clipboard history for text, images and files. Windows encrypts the list for your account. Images and thumbnails are unencrypted PNGs. Older entries expire shortly after midnight or on next load.
* Added a Bluetooth devices tab with battery levels where available. Click the microphone dot to toggle the default recording device. Windows retains mute after exit.
* Added on-demand song recognition using an unofficial Shazam API. See **Network access** in the mod description for the data each online feature sends.
* Global shortcuts are opt-in. Enable hide/show or Quick Lookup, or assign a key to microphone mute or song recognition. Existing shortcut preferences are preserved.
* Updated translations, moved clipboard image encoding and microphone checks off the UI thread, and fixed artwork and graphics recovery issues.
* Improved Discord and WhatsApp notification timing and fixed unexpected Do Not Disturb alerts.
* Improved media switching, artwork updates, seeking and audio detection on virtual devices.
* Removed the Game Overlay. The Hardware Monitor tab remains available.

## 1.4.0 ([Oct 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/54af632874bbd94e0a49897b9c0905e9ebe97635/mods/dynamic-island-for-windows.wh.cpp))

* Added real Windows DWM blur and acrylic backdrop material support.
* Added Live Lyrics with inline collapsed view, dedicated lyrics tab, and Quick Lookup.
* Added cross-source media switching between multiple playing apps.
* Added persistent disk storage for File Tray items across restarts.
* Rebuilt volume flyout to be event-driven with smooth spring animation and automatic device switching.
* Improved calendar regional locale support and weekday headers.

## 1.3.1 ([Sep 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/682a7f72694eb768724bea8ef72b079aedd9c57b/mods/dynamic-island-for-windows.wh.cpp))

* Fixed the preview images on this page showing an older version.

## 1.3.0 ([Sep 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0ea4c30d36a16f1e5e5579eebf6fd6a953ce7d98/mods/dynamic-island-for-windows.wh.cpp))

### Resolved Issues
- Fixes #4352 — Caps Lock indicator can now be switched off, and wind direction shows as an arrow
- Fixes #4738 — playing media no longer keeps the island on screen permanently
- Fixes #5086 — the idle island hugs the clock instead of leaving empty space

### Fixes
- Media previous and next buttons now work. They used to open the player instead of changing track.
- The orange microphone dot no longer stays lit after you stop using the mic.
- VLC playback now shows up on the island.
- Playing music no longer keeps the island on screen the whole time. It appears briefly on a track change, then hides again.
- Weather text is properly centred.
- Custom background colours now apply, including see-through ones written as `#RRGGBBAA`.
- Album art no longer has a clipped corner at larger sizes.
- Weather no longer shows "0°" before the forecast has loaded.
- The island no longer gets buried behind other always-on-top windows, such as the PowerToys bar.
- The idle island now fits its clock instead of leaving empty space, and no longer cuts off longer time formats at larger text sizes.
- Fixed a rare crash when changing settings while the island was on screen.
- Six-row months are no longer cut off at the bottom of the calendar.

### New Features
- **Eight new themes:** Obsidian, Graphite, Slate, Nord, Evergreen, Espresso, Plum, and Porcelain (light). Pick one from the Theme submenu when you right-click the island. If you were using one of the old themes, your choice carries over automatically.
- **File Tray:** drag files onto the island to park them, then click a row to open one. Files are only referenced, never copied or moved.
- **12 languages**, following your Windows display language by default.
- **Real Windows blur or acrylic** behind the island, if you want it.
- **Focus timer** with a live countdown, started from the right-click menu.
- **Hide and show the island with a keyboard shortcut.**
- **Auto-hide when an app is fullscreen**, so the island stays out of games and videos.
- **Clock and date controls:** 12 or 24 hour, optional seconds, custom date formats such as `yyyy年MM月dd日`, and date above time.
- **Independent text size**, so you can make labels bigger without growing the whole island.
- **Bluetooth battery level** shown when a device connects, where the device reports it.
- **Do Not Disturb integration**, so notifications respect Windows Focus Assist.
- **Clipboard image previews**, so copying an image shows a thumbnail.
- **Media waveform**, which reacts to whatever is playing.
- **Ctrl+hover click-through**, to click whatever is underneath the island.
- **Media blocklist**, so short-form video feeds stop expanding the island on every track change.
- **Higher frame rate support** up to 500 FPS, matching your monitor automatically.
- **Caps Lock and Num Lock indicator can be turned off.**
- **Per-metric toggles and a compact mode** for the game overlay.
- **Separate vertical positions** for the collapsed and expanded island.

### Visual Redesign
- Removed the lit edges. Surfaces now use soft shading and contrast instead of bright outlines.
- Weather, hardware monitor, game overlay and calendar rebuilt on one card style with one icon set, so the same reading looks the same everywhere.
- Load colour now means something: normal below 75%, amber from 75%, red from 90%.
- Wind direction is an arrow rather than a compass abbreviation like WSW.
- Accent colours are checked for contrast against the island background, which is what makes the light theme readable.

## 1.1.1 ([Jun 9, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f9abdadf12d052e7120571bdf52f578ad98c4333/mods/dynamic-island-for-windows.wh.cpp))

## Fixes

* Fixed a browser error that could occur when clicking on the Dynamic Island widget.
* Fixed mouse wheel scrolling issues, including delayed responses and unintended looping behavior.
* Fixed an issue where widgets could disappear after clicking on the desktop or using Win + D.

## Improvements

### Weather

* Improved the Weather UI.
* Added support for Imperial units (°F, mph, etc.).
* Added auto-hide functionality.
* Added hover behavior settings.

### Media Controls

* Added click-to-expand functionality for the media widget.
* Added a persistent media pill option.
* Centered media playback controls for better alignment.
* Added click animations to media control buttons for improved feedback.

## 1.1.0 ([Jun 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/55338f1accb10a333568251590275cc3b0e1a77f/mods/dynamic-island-for-windows.wh.cpp))

This release is a big step forward from v1.0.2 — we’ve gone through the code top to bottom and added a ton of polish. Below is the full breakdown of what’s new, what’s improved, and what’s fixed.

---

## ✨ What's New
- **Complete Weather & Calendar UI Overhaul:** A new interactive calendar and a rebuilt weather engine powered by `wttr.in`. Weather now shows detailed info like temperature, wind speed, humidity, and “feels like” values.
- **True GPU Tracking:** The Game Overlay now tracks GPU usage in real time using Windows Performance Counters (PDH) for smooth and accurate metrics.
- **Rich Notification Scraping:** Notifications now display rich text using Windows UI Automation (`uiautomation.h`), not just app icons.
- **Custom Positioning Offsets:** Added `Offset X` and `Offset Y` settings so you can fine‑tune the island’s position to match your setup.
- **Multi‑Monitor & Follow Mouse Mode:** Implemented multi‑monitor support along with a “follow mouse” mode, so the island can adapt seamlessly across different displays.

## 🛠️ Improvements
- **Privacy Indicators:** Replaced old polling logic with native queries to Windows `CapabilityAccessManager` Registry for instant, accurate detection.
- **Smart Alignment:** Media waveform and pagination dots shift automatically when privacy icons appear, keeping the layout clean.
- **Security First:** Even with “Always Show” disabled, the island pops up with clock/battery and privacy dots when your camera or mic is used.
- **UI Polish:** Calendar and weather modules got a full visual refresh — sharper typography, centered layouts, and sleek pagination dots.
- **Docs & Community:** The Readme and setup guides were rewritten to be clearer and more user‑friendly, with a new Feedback section and credits to contributors.

## 🐛 Fixes
- **Media Controls:** Improved spacing and hit‑testing for playback buttons, now responsive across all DPI settings.
- **Direct2D Crashes:** Fixed rendering bugs that caused crashes or flickering during fast expansions or hover states.
- **Hover Logic:** Adjusted idle hover behavior so expansions only trigger when the island is visible, preventing phantom triggers.

---

## 🙌 Special Thanks
Big thanks to **[@ciizerr](https://github.com/ciizerr)** for the layout refinements and bug fixes.

## 1.0.2 ([May 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/63bfb7795abeb4c8d6067b2dccda957b38bfd34e/mods/dynamic-island-for-windows.wh.cpp))

1. Native Windows 11 Fluent Style:** Adds a toggleable mode to render the island as a modern Windows 11 flyout (rounded rectangle with 8px corners and a 1px border highlight) with a new semi-translucent Fluent dark preset.
2. Game Overlay DPI Scaling & Alignment:** Refactored overlay cards, vector icons, and panels to scale proportionally with `settings.sizeScale` and centered the layout inside the expanded pill.
3. Caps Lock & Num Lock Hook:** Implemented a lightweight global hook (`WH_KEYBOARD_LL`) to show real-time lock-key indicator alerts.
4. Dynamic Battery & Power Alerts:** Hardware-polled alert triggers with a dynamic fluid vector battery icon that changes color based on charging state.
5. USB & Device Connection Alerts:** Added a system event listener (`WM_DEVICECHANGE`) to show beautiful plug status alerts with indicator lights.
6. Tactile Asymmetric Spring Animations:** Upgraded motion curves with separate expansion and contraction physics properties for a more organic feel.

## 1.0.1 ([May 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b6e013b94fe87b954b5fa2621b7388d150cfae22/mods/dynamic-island-for-windows.wh.cpp))

Fix: Remove architecture restriction.

## 1.0.0 ([May 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c0b6582ad2161f8406e294b2a74639851923cfac/mods/dynamic-island-for-windows.wh.cpp))

Initial release.

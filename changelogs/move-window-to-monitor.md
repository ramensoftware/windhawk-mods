## 1.3.0 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a0e02dea009c099ed99621129532c0df57cf01b5/mods/move-window-to-monitor.wh.cpp))

* [New] Win+Ctrl+Alt as an additional modifier option
* [New] Optional Page Up/Down shortcuts to move windows to the previous/next monitor (off by default)
* [New] Windows notification (and a log message) when a shortcut is already in use

* [Changed] The settings log now includes the animation settings
* [Changed] Each hotkey press logs the class and process of the foreground window (helps to report windows that shouldn't move)
* [Changed] Polished the code

* [Fixed] Notification center, tray flyouts, task view and other shell windows can no longer be moved
* [Fixed] A left click elsewhere no longer aborts the animation and leaves the window halfway; only dragging the moving window cancels it
* [Fixed] Disabling the mod during an animation now finishes the move
* [Fixed] Slow applications can no longer end up short of the target position
* [Fixed] The monitor DPI could silently fall back to 96, affecting the window size with "Keep window size"

## 1.2.0 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b3e572b7d3bc882e3066eaaf24c11411065c4565/mods/move-window-to-monitor.wh.cpp))

* Added a smooth glide animation when moving windows (can be disabled)
* Added a setting for the animation duration (50–1000 ms)
* Grabbing with the left mouse button cancels the animation
* Fixed: The desktop and taskbars can no longer be moved by the hotkeys

## 1.1.1 ([Nov 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8e9155da316053d27d39d343a54e2b0bd12be00a/mods/move-window-to-monitor.wh.cpp))

* Fixed maximized windows ending up on the old monitor or flickering when moved
* Borderless full-screen windows now cover the destination monitor instead of being scaled to its work area
* If a configured target monitor no longer exists (e.g. unplugged, wrong index), the hotkey now falls back to the automatic direction-based move
(Thanks to DavidHiFi for the report and the proposed fix)

## 1.1.0 ([May 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f0ef9faeba5aac55e931e6603bf30066d2e4a7f3/mods/move-window-to-monitor.wh.cpp))

Initial release.

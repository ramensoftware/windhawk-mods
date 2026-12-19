## 1.9.4 ([Dec 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dae2366ff282cc0e7d617e291bb0ff0185ef6598/mods/taskbar-thumbnail-stats.wh.cpp))

- Fixed File Explorer and the desktop freezing for a few seconds after waking from sleep. The accent color is no longer read through UISettings on the taskbar thread. It's now read from the registry in the background.

## 1.9.3 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dad80fc20f908eaf3ae5bd1aee2cc150c1467352/mods/taskbar-thumbnail-stats.wh.cpp))

- Fix the stats line not showing in v1.9.2: the window of a thumbnail is now read from the thumbnail's ThumbnailSource property).

## 1.9.2 ([Dec 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/440c8f4000ffb01792055f1aea69008b10ecc514/mods/taskbar-thumbnail-stats.wh.cpp))

- Fix explorer crashing while windows are being closed: the mod no longer queries the taskbar's list of thumbnails (which can be out of sync with the thumbnails at that moment) and reads the window of each thumbnail from the thumbnail itself)

## 1.9.1 ([Dec 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/30cdfabbc8470ffc5611fadaf5d844bd85233c77/mods/taskbar-thumbnail-stats.wh.cpp))

Fix explorer crashing in rare cases (e.g. while windows are being closed) because of an unhandled error in the code added in v1.9

## 1.9 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/95d58252e5f678acb6b6f2facbc71ef159d2a147/mods/taskbar-thumbnail-stats.wh.cpp))

- the stats line now appears immediately when moving between taskbar items with the thumbnail animations of newer Windows builds (feature 60511437), instead of after up to a second

## 1.8 ([Nov 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/af4a3fe8d27672c49c79ff3f9a0256cc5b743118/mods/taskbar-thumbnail-stats.wh.cpp))

- New "RAM format" option: show the RAM as a size, as a percentage of the total RAM, or both
- New "Show GPU" option (off by default): GPU usage in percent, computed like Task Manager and respecting "Include child processes"

## 1.7 ([Nov 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9991c026f4999fc45d962f6ecdc027da47dadacf/mods/taskbar-thumbnail-stats.wh.cpp))

- New "Title at the bottom" option: moves the window name and the close button to a row at the bottom of the thumbnail, closer to the mouse pointer, with configurable top spacing and an optional separator line
- New "Close button" option: show it only when the mouse is over the thumbnail (Windows default) or always
- New "Widen small thumbnails to fit the line" option: thumbnails of small windows are made wide enough to show the whole line instead of shortening it with "…"

## 1.6 ([Oct 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7c0eb2df5fdc4a39f3f0fc1065c8d7b2bf50fffd/mods/taskbar-thumbnail-stats.wh.cpp))

* new "Single line" option (on by default)

## 1.5 ([Oct 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3aff1348b40c8c1409004dff596106fdca888445/mods/taskbar-thumbnail-stats.wh.cpp))

* option to measure RAM as private bytes (like System Informer)
* CPU is now shown before RAM (configurable) and labels use a colon ("CPU: 3.4% · RAM: 412 MB")
* "N/A" instead of "…" while the CPU usage is being measured

## 1.4 ([Oct 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/629e90b0437a456728437b6c3b0a82950302311b/mods/taskbar-thumbnail-stats.wh.cpp))

- option to hide the process count; 
- fix CPU usage shown on only one thumbnail when several windows of the same app are open;
- optional: click the line to open Process Explorer (process selected) or Task Manager

## 1.2 ([Sep 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/75ca8ca0c2b754242492f73b632a79dee9432643/mods/taskbar-thumbnail-stats.wh.cpp))

Initial release.

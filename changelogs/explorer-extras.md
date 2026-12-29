## 1.1.11 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/64f445a0056ed167ea63dd2fe4d9bb31f2887d33/mods/explorer-extras.wh.cpp))

* Added an optional Sidebar replacing Explorer's navigation pane (off by default): Favorites (pin to Quick access by drop, reorder by drag), Locations (Home, This PC, cloud roots, drives with free space and eject, devices), and Tags.
* Added cross-drive tag indexing (per-user files in Windhawk's mod storage, full walk at most once a day) and sortable tag lists (click a tag in the sidebar to view every file with that tag; rename, recolour or delete a tag everywhere at once).
* Added Ctrl+B to toggle the navigation pane (and sidebar), keyboard navigation and right-click menus on the sidebar and tag lists, and per-section appearance options.
* Improved unload safety and reliability: fixed a possible hang when waiting on a closed window thread, kept short timers alive until they stop, and ensured routed handlers and thread-local objects are released cleanly.
* Reduced background CPU usage: the sidebar slows its tick when idle or in background windows, Explorer's list colour fallback is applied once instead of retrying every second, and label painting avoids redundant lookups.
* Fixed View menu pane toggles showing without text, fixed Details keeping its radio dot next to Columns, honoured swapped mouse buttons on splitters and preview focus checks, and fixed turning Columns off closing the sidebar.

## 1.0.24 ([Dec 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0f9cad2944cbb5fa7efd2635b8a0288bba4dc0cc/mods/explorer-extras.wh.cpp))

* Fixed a crash when right-clicking an item in Columns with some programs' menu entries installed.
* Fixed Columns not being offered or restored in a new window, including This PC windows.
* Fixed rename in Columns from the toolbar and from the right-click menu, for one item or several.
* Fixed a "Problem with shortcut" box for shortcuts whose target is gone, and the order of groups made by a number.
* Added Acrylic, Mica and Mica Alt backgrounds for the Columns panel and the details pane.
* Added Columns to the View submenu of the right-click menu (new and classic) and Ctrl+Shift+9, and a fuller menu for a column's empty space.
* Added faded icons for hidden items in Columns, a notice for empty and loading columns, and device information (Windows, processor, memory, graphics) in the details pane of This PC.

## 1.0.22 ([Nov 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c44e9030efb09301e7bdb292775d575faf1ab17c/mods/explorer-extras.wh.cpp))

Initial release.

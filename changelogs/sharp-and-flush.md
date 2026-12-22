## 0.7 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f2f818ddbb1d3da8334569a9f1ecb949e520e1cb/mods/sharp-and-flush.wh.cpp))

- **Thumbnails on every monitor:** explorer keeps an island per taskbar, all on the taskbar's thread. Each now has its own state (learned from the regions explorer sets), so cards sit flush on every monitor, at any thumbnail size or taskbar button spacing.
- **Tooltips and taskbar popups:** the gap is measured at every placement (XAML can place a popup twice as it opens), so there's no jump and Windows' rise animation is kept.
- **Tray icon menus (sound, clock):** the popup window is cut at the taskbar's edge while it rises, so the menu comes from behind the taskbar instead of sliding over it.
- **Quick Settings media card:** rests on the panel below it with one line between them, the way notifications meet the calendar.
- **Button menus:** a menu that grows after it opens (rows another mod adds) is moved up so it stays on the taskbar.
- **Tray overflow:** the shift is now the container's padding, so Windows resetting the icon list's margin can't split it from its background (the top row used to end up against the edge).

## 0.6 ([Dec 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f1b7308c00ea33749e221b5ef1887c1350c894c6/mods/sharp-and-flush.wh.cpp))

Initial release.

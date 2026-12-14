## 1.2.0 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e7a09ebf5fe30a8385441d1fa34ea4ccc77983da/mods/win7-desktop-widgets.wh.cpp))

* Added classic offline Windows 7 Sticky Notes (up to 10 independent notes, 6 pastel paper colors, inline typing, free corner resizing, and Segoe Print / Segoe UI font toggle; off by default).
* Added per-widget and per-note "Always on top" option in the right-click context menu.
* Added magnetic snapping to monitor work area edges and neighboring widgets while dragging (configurable in settings, hold Shift to bypass).
* Isolated widget state, positions, and sticky notes per Windows user account (SID) with seamless migration from 1.1.0.
* Added automatic timer pause when the Windows session is locked (0% CPU usage on the lock screen).
* Unified widget visibility strictly through Windhawk settings and fixed drag flickering across monitors.

## 1.1.0 ([Nov 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/633d879ea9776cf2c7551dec5912ff59bc901914/mods/win7-desktop-widgets.wh.cpp))

* Added authentic Windows 7 CPU & RAM Meter gadget with compact and large modes.
* Implemented real-time CPU and RAM usage sampling with smooth damped needle physics.
* 100% pure vector GDI+ rendering (no external image dependencies).
* Fully updated settings descriptions and metadata to English.
* Enhanced multi-monitor DPI scaling and border click-through.

## 1.0.0 ([Nov 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e30d1f91b4bf2553646a6f156c4abd8cd7769e6e/mods/win7-desktop-widgets.wh.cpp))

Initial release.

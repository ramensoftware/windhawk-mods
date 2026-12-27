## 1.1 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f739a4568b1e900705f17b4c7085c9888e281067/mods/timetrack.wh.cpp))

* Added reversible automatic Windows 11 taskbar pinning (`Pin icon to taskbar`) that records its owned `IsPromoted` write per user SID and removes it when disabled or unloaded without overwriting user placement choices
* Isolated TimeTrack's process AppUserModelID and tray icon ID (`0x5454` + dedicated tray GUID) so pinning or dragging stays independent from Windhawk's own tray icon, and pre-cleaned stale GUID entries before adding
* Set the Clean White logo as the default taskbar icon with a **Taskbar icon style** setting (`Clean White`, `Jade Horizon`, or `Monochrome Silver`) while keeping Jade Horizon in the dashboard header
* Added a **More Mods by Dev-StudioCode** links section to the mod README

## 1.0.0 ([Dec 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5ef9b78329f5c93f0033687b1032fca9bde52312/mods/timetrack.wh.cpp))

Initial release.

## 1.4 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/744ecbe14e760e3a100417fd6879628e7ef5d56f/mods/timetrack.wh.cpp))

* Fixed a startup UI freeze when clicking a previous day right after boot by moving app icon and friendly-name lookups to an incremental timer instead of blocking inside `WM_PAINT` and history parsing
* Added a 5-week (35 rolling days) active history window with `<` / `>` navigation buttons, horizontal drag, trackpad swipe, and mouse-wheel sliding across all days with recorded usage
* Added a **History chart range** setting (`5 weeks / 35 days` by default, or `1 week / 7 days`) to control the scrollable trend range

## 1.3 ([Dec 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b7767f35d4d0fab2897ca3640cce5b2bb4673ab4/mods/timetrack.wh.cpp))

* Made the **Last 7 Days** chart bars clickable so users can open any previous day's full screen time summary, unlock count, prior-day delta, and per-app breakdown
* Added a `< Back to Today` header pill (or click Today / re-click the selected day bar) to jump back to live tracking

## 1.2 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4498a38dfe9c9067b86e6bbacf2c79917736b195/mods/timetrack.wh.cpp))

* Added a lightweight **Timezone** selector at the bottom of Settings (defaulting to the Windows system timezone) using dynamic Windows timezone and DST rules
* Aligned midnight rollover, 7-day history chart dates, and saved timestamps with the selected timezone, updating immediately on settings changes

## 1.1 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f739a4568b1e900705f17b4c7085c9888e281067/mods/timetrack.wh.cpp))

* Added reversible automatic Windows 11 taskbar pinning (`Pin icon to taskbar`) that records its owned `IsPromoted` write per user SID and removes it when disabled or unloaded without overwriting user placement choices
* Isolated TimeTrack's process AppUserModelID and tray icon ID (`0x5454` + dedicated tray GUID) so pinning or dragging stays independent from Windhawk's own tray icon, and pre-cleaned stale GUID entries before adding
* Set the Clean White logo as the default taskbar icon with a **Taskbar icon style** setting (`Clean White`, `Jade Horizon`, or `Monochrome Silver`) while keeping Jade Horizon in the dashboard header
* Added a **More Mods by Dev-StudioCode** links section to the mod README

## 1.0.0 ([Dec 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5ef9b78329f5c93f0033687b1032fca9bde52312/mods/timetrack.wh.cpp))

Initial release.

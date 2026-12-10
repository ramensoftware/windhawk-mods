## 1.0.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/faede64670dd348c0c1ff75882b0cd52dab8dbcc/mods/taskbar-centered-start-split-icons.wh.cpp))

* Fixed the mod having no effect on Windows 11 build 26300, which made `Taskbar.TaskbarFrame` the taskbar XamlRoot's content element instead of placing it below a container element. The taskbar button repeater could no longer be found, so no icon was ever repositioned.
* Fixed the system tray being moved to the far-left system-button slot on build 26300, where the tray is now hosted by the same element class as the Search button.
* Fixed right-side app icons stacking on top of one another and overlapping pinned apps on build 26300, a consequence of the relocated tray's edge being used as the right-hand group's boundary.
* Fixed the right-hand group's boundary not being found on build 26300, where the system tray frame sits deeper in the taskbar's visual tree than before.

## 1.0.0 ([Sep 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/272c8e5c94ca8de5f6cae88ab69698695abb927b/mods/taskbar-centered-start-split-icons.wh.cpp))

* Fixed the `kArmResolveNowMsg` handler in `BackgroundWorkerThreadProc` dropping a `SetTimer` failure. It killed the HWND-resolve timer and then discarded `SetTimer`'s return value, so a failure left no resolve timer running, with nothing logged. It now arms the replacement first and only kills the old one once the new id is known good — the same ordering `SetDragFollowPollInterval` already uses a few lines away, which is where this was noticed. Milder than that sibling case: the resolve timer is re-armed from several independent places on the taskbar thread (a real click, an `ArrangeOverride` count change, a subclass install), so losing it meant "recovers whenever something unrelated nudges it" rather than "never recovers". It now recovers on its own schedule, and a failure is logged rather than swallowed.

## 0.1.0 ([Sep 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/439154bf481990369a27159931010092934dbb06/mods/taskbar-centered-start-split-icons.wh.cpp))

Initial release.

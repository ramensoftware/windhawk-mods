## 0.9.2 ([Dec 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b96b481a9224ce41b7d0867754b2f04865fa43f7/mods/windhawk-mawaqit.wh.cpp))

- Fix taskbar pill placement on secondary monitors (KB5135566).
- List taskbar positions from left to right in both settings menus.

## 0.9.1 ([Dec 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3f715a63d1fd768378cf1d28584edd99388e8cd1/mods/windhawk-mawaqit.wh.cpp))

- Restore pill placement on newer Windows 11 taskbar layouts (after update: KB5135566) and fix clipping of translated prayer statuses at automatic width. (Issue reported #8912)
- Preview changes live and save them directly to Windhawk.
- Improve popup Acrylic, soften past prayer rows, and align the pill’s clock icon.
- Register prayer alerts as Mawaqit Prayer Clock and expand the copyable diagnostics report.

## 0.9.0 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7ee15c7e1a0582bd507481991f94389174ef3485/mods/windhawk-mawaqit.wh.cpp))

**What’s new**

Mawaqit Prayer Clock 0.9.0 adds a dedicated Settings window, a three-day prayer schedule, and optional Windows prayer notifications.
- Settings and languages: Open Settings or refresh prayer times from the taskbar clock’s context menu. Configure options by feature, preview changes, and save them locally. English, Arabic, Dutch, French, German, and Turkish are included. Request another language or suggest a translation from Settings.
- Prayer schedule and tracker: Browse yesterday, today, and tomorrow with Gregorian and Hijri dates. Mark prayers as completed locally. The clock can show Now at adhan, followed by a configurable Time passed reminder for an unmarked prayer. The tracker can be turned off.
- Prayer notifications: Enable Windows alerts at prayer times and mute individual prayers from the schedule. Prayer alerts are off by default.
- Appearance and placement: Choose additional pill and schedule icons, customize the popup animation and footer countdown, and use the new After tray icons placement. Taskbar spacing is improved on primary and secondary monitors.

**Upgrade notes**

Version 0.9.0 retains the 0.8.0 settings keys and defaults. The v0.7.1 → v0.8.0 migration warning applies to that earlier settings redesign.

## 0.8.0 ([Oct 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/aa96df48d25cc044f44e1e0aaa6d8e61f18ac8de/mods/windhawk-mawaqit.wh.cpp))

Adds 12- and 24-hour clock formats, with an optional AM/PM indicator.

Expands the theme selection to 26 presets, including light variants and Monochrome, and adds more pill and popup color overrides plus pill border opacity.

Adds typography controls for the pill and popup, including font size and weight.

Improves taskbar placement options and popup hover behavior, including delayed opening and click pinning.

Reorganizes settings and changes the refresh interval default from 24 to 168 hours.

On upgrade, the mosque, selected theme, and taskbar position are preserved; other settings may need to be configured again.

## 0.7.1 ([Oct 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b1d6e84f9facc94d8e6be50ff78a9b13396f6b9e/mods/windhawk-mawaqit.wh.cpp))

- Added optional Imsak and Shuruq schedule entries, including support for six- and seven-entry Mawaqit calendars.
- Improved prayer and Iqamah countdown behavior and presentation.
- Added Emberveil Midnight and Emberveil Daybreak appearance presets.
- Improved popup layout, mosque-name wrapping, spacing, and visual alignment.
- Refined theme colors, borders, automatic pill sizing, and customization options.
- Improved prayer schedule caching and compatibility handling.
- Updated the embedded mod documentation.
- Settings compatibility: v0.7.1 reorganizes several settings paths. Existing preferences may need to be reapplied after updating, including custom theme colors. See the migration guidance in TROUBLESHOOTING.md in the project repository.

## 0.7.0 ([Oct 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bc310266006121c510512d69b92d4fdfd1dfc2a8/mods/windhawk-mawaqit.wh.cpp))

* Added multi-monitor support with independent visibility and customizable taskbar positioning.
* Added animated prayer popups and hover-to-open functionality.
* Improved Explorer restart recovery and overall stability.
* Cleaned up and formatted the code.

## 0.6.9 ([Oct 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/94e338b1d2c90b55cb81a9882d1ee8d0be42a3c8/mods/windhawk-mawaqit.wh.cpp))

Initial release.

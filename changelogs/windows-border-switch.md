## 2.1.8 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/cba46a44c18b5e0c6ae2fd5f77304429150607f5/mods/windows-border-switch.wh.cpp))

* Add custom and Windows accent colors for window and system panel borders.
* Add corner rounding settings for windows and supported system panels.
* Allow separate border colors and corner styles for active windows, inactive windows, and dialogs.
* Add per-app overrides for border colors and corner styles.
* Make title bar accent suppression independent of window border settings.
* Improve detection of existing system panels and reduce unnecessary UI scans.
* Preserve panel layout when hiding borders.
* Fix title bar accent colors persisting after windows lose focus.
* Improve stability when applying settings and unloading the mod.

**Important:** Due to the new settings structure, updating from an earlier version resets all mod settings to their defaults. Please reapply any custom settings after updating.

## 1.2.6 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c7efc6a870f85a9bcdf3573d16482340d68f8ca9/mods/windows-border-switch.wh.cpp))

* Fix taskbar, Quick Settings, and media control borders that could stay visible after a symbol lookup failure.
* Discover borders through XAML islands and keep border updates running while symbols load.
* Prevent XAML hook registration during unload and skip scans triggered by regular File Explorer windows.

## 1.2.1 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9f2ceff99e7031e99407c854368b55bd4f248acb/mods/windows-border-switch.wh.cpp))

Initial release.

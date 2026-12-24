## 1.0.6 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/17347507c82cdbb8eb6acb4d65099ae05142e0ba/mods/taskbar-zones.wh.cpp))

- Fixed icons staying displaced or stacked on top of each other after being dragged. This could happen on any monitor to buttons previously moved by Windows' native taskbar dragging.

## 1.0.5 ([Dec 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/cd2c553491640ea89b64c2ff30529350b9ee7dcc/mods/taskbar-zones.wh.cpp))

- Fixed an issue where right zone icons could remain shifted to the left after launching certain games or applications.
- Improved automatic icon repositioning when the taskbar layout changes.

Thanks to @gaveitatry2 for reporting and testing the fix.

## 1.0.4 ([Dec 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9d416e846d2ca25c3e4bea79d5fa6ae4a405556c/mods/taskbar-zones.wh.cpp))

- Removed the **Keep system buttons on the left** setting. Taskbar Zones now follows the Windows taskbar alignment automatically.
- Fixed centered taskbar alignment. Opening or closing apps in the right zone no longer shifts the main zone away from the center when there is enough space. On smaller taskbars, the main zone moves left when needed to keep both zones visible.
- Added the **Remember app order after closing** setting (enabled by default). When disabled, reopened apps appear at the end of their assigned zone while zone assignments are still saved.
- Fixed Jump List positioning for app buttons in both zones.
- Improved alignment updates when switching between Left and Center in Windows. The mod checks the alignment during the normal taskbar layout pass instead of using a separate timer.
- Updated the mod documentation to explain how Windows alignment affects system buttons, including Widgets, and how the new ordering setting works.
- Added support for negative values in **Gap before tray**, down to -20, allowing right-side apps to be placed closer to the notification area. The default value remains 8.

Thanks to @xSwagboy69x for suggesting these improvements, reporting the issues, and testing the dev build. See [discussion #4](https://github.com/luizbizzio/taskbar-zones/discussions/4).

Thanks to @gaveitatry2 for suggesting negative tray gap values. See [issue #2](https://github.com/luizbizzio/taskbar-zones/issues/2).

## 1.0.3 ([Nov 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/00422e32d01f864fef912325685e5a880c5f3455/mods/taskbar-zones.wh.cpp))

- Fixed compatibility with newer Windows 11 builds where the mod stopped working (tested on build 26300).
- Fixed drag and drop never settling after a drop.
- Fixed apps changing zones when used with "Disable grouping on the taskbar".
- Windows of the same app now stay next to each other and move together between positions and zones.
- Improved handling of app IDs that change or are briefly unavailable.
- Added separate icon spacing settings for the left and right zones. The default (0) keeps the standard spacing.

## 1.0.2 ([Nov 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f2e0ed554398b8b91bcb5a9e92e8e8ea2f9ba9d3/mods/taskbar-zones.wh.cpp))

- Made the left and right app zones adapt to the available taskbar space on each monitor.
- Added automatic detection of Taskbar System Info and an advanced setting for additional named widgets.
- Kept icon overlays from other mods out of the widget reservation logic.
- Improved widget spacing and layout updates when the notification area changes size.
- Improved button width checks to avoid unexpected gaps during Windows layout changes.
- Updated drag boundaries when widgets or the notification area move.
- Removed the right-zone icon scaling option and two spacing options that are no longer needed.
- Kept saved app positions and zone assignments unchanged.

## 1.0.1 ([Nov 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d94ff6f6bb34d8d50367c2a10ac5b3987baeda26/mods/taskbar-zones.wh.cpp))

- Added donation button

## 1.0.0 ([Nov 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/257552e34e2175c3c1b58df047f3d0e23cf1491d/mods/taskbar-zones.wh.cpp))

Initial release.

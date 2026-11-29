## 1.0.1 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/cd50723e9faecdda12619e3f1cae339880db3f6b/mods/windraw.wh.cpp))

* Fixed pen/Wacom tablet touch triggering the radial menu instead of drawing and eliminated start-of-stroke lag by setting `MicrosoftTabletPenServiceProperty` and handling `WM_TABLET_QUERYSYSTEMGESTURESTATUS` on the overlay window (while preserving physical barrel-button actions).
* Updated the mod README to document mouse, touch, and pen/stylus support.

## 1.0.0 ([Sep 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/eb97283dd3ce0d81657dc64ba8611f528fcee120/mods/windraw.wh.cpp))

Initial release.

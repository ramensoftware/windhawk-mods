## 1.5.0 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f163c4617761407055d43cda0e9df0b56c45e58b/mods/alttabs.wh.cpp))

* New "Hotkey modifier" setting to use Ctrl instead of Alt.
* New "Hotkey keys" setting to pick which keys open the list. Letters, digits and ` work. The default is still Q and `.
* New "Switch on release" setting. When it's on, letting go of the modifier switches to the selected tab, like Alt+Tab. It's off by default, since typing to filter doesn't work with it on.
* Releasing Alt after opening the list no longer highlights the browser's menu button.

## 1.4.0 ([Dec 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/379c16e818d805b696a5af4ab69c3570ae0dd4ef/mods/alttabs.wh.cpp))

* New "Font" setting to use any installed font for the list. It falls back to Segoe UI when left empty.
* Tab titles are now regular weight by default. A new "Bold tab titles" setting brings back the semibold look.

## 1.3.0 ([Dec 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7c66b32b47ddfc425bbcdce668c3ec361e4db467/mods/alttabs.wh.cpp))

* Each tab in the list shows its site's favicon next to the title.
* On a dark tab strip, the icon is drawn without the tab's background color. On a light one, it keeps the background so dark icons stay visible.
* Tabs scrolled out of the tab strip, tabs of a minimized window, and a narrow current tab (which shows its close button instead) are listed without an icon.
* When the browser adds a tab's memory use to its name (e.g. "Facebook - Memory usage - 496 MB"), it's removed from the title and site label.

## 1.2.0 ([Nov 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e2c26c23a2cca579ddfcb2072037bd790ae78f37/mods/alttabs.wh.cpp))

Initial release.

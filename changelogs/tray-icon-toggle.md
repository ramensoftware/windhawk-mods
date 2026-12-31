## 1.3 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0aad59c6bee6d867c5d7bde73b3de99e7b3eefa5/mods/tray-icon-toggle.wh.cpp))

* New settings to choose the theme and the language of the list. It still follows Windows unless you change them.
* New setting to open the list only when you hold Ctrl, Shift or Alt while right-clicking.
* The mod now works together with Nested Tray Drawer. Icons moved to its drawer no longer stay in the menu too.
* Fixed icons that didn't hide on Windows 11 23H2.

## 1.2 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/91dfe8d59e6363d976cdc08d53ab655d002c6462/mods/tray-icon-toggle.wh.cpp))

* The app list has a new design, with separate tabs for running apps and other apps.
* A reset button at the top brings every hidden icon back at once.
* Hidden apps are shown in gray.
* The list stays lined up with the hidden icons menu when the menu grows or shrinks, and slides into place.
* Smoother animations and scrolling. If you turned off animations in Windows, the list doesn't use them.
* When apps share a name, the part that tells them apart stays visible if the name doesn't fit.
* Fixed right-clicks on the arrow that did nothing or closed the menu when the button was held or clicked again quickly.
* Fixed icons that could go missing, and a possible Explorer crash, when used with System Tray Folders or Nested Tray Drawer.
* Fixed the list being drawn mirrored on Arabic and Hebrew Windows.

## 1.1 ([Dec 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5b33f5bb0cef5fb1311eb774606da7d56f0c7dd5/mods/tray-icon-toggle.wh.cpp))

* Right-click the hidden icons arrow (`^`) to open the menu and the app list together. Right-clicking an empty spot in the menu still works.
* Icons are now recognized by their executable instead of by name, so hiding an app no longer hides another one with a similar name (Windows 11 24H2 and newer).
* Apps that share a file name, such as WhatsApp and WhatsApp Beta, now have separate switches.
* The "Safely Remove Hardware" and Bluetooth icons can be hidden too (Windows 11 24H2 and newer).
* The list opens in the right place when the taskbar is at the top or on the sides, and gets shorter to fit small screens.
* Turning an app on or off no longer makes the other icons blink.
* Fixed the mod sometimes staying inactive until Explorer was restarted.
* The mod's description is now translated into 14 languages.

## 1.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/83e9becff2b2f63154b2f293519b5e6c54bae199/mods/tray-icon-toggle.wh.cpp))

Initial release.

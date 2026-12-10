## 1.0.2.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/49e74984d192a7ee4ef171cdbb4d6b8db5e5b9ba/mods/winui-context-menu-animation.wh.cpp))

- **GitHub account renamed** from `crazyboyybs` to `DanIsOnGit` (same account, id 138876147).
- The readme says that the first start after updating from 1.0.1 turns menu animation back on in the profile once.

## 1.0.2 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bfdc3f24945600b4029525ec75574dc69c442879/mods/winui-context-menu-animation.wh.cpp))

* The slide uses the exact WinUI "Direct Entry" easing, cubic-bezier(0, 0, 0, 1), instead of cubic-bezier(0.1, 0.9, 0.2, 1), and the fade-in is linear; new defaults of 250 ms and 33% (83 ms), from the WinUI spec
* The menu material is detected automatically (Win32 UI Modernizer, Translucent Windows, TranslucentFlyouts, Mica, system acrylic) and kept during the animation; the Translucent Windows compatibility mode was removed
* Frames are paced on the compositor clock; the frame interval setting was removed
* WinUI-like shadow that fades in after the slide
* Menus close with the 83 ms fade of the WinUI MenuFlyout
* New option: CommandBarFlyout-style opening, where context menus fade in place like in File Explorer
* New option: suppress the selection fade left after a menu closes
* Submenu direction follows the parent item's position on the screen
* Corners follow the DWM preference; new optional custom corner radius for users of corner radius mods, used only by the animated copy
* New optional WinUI animation for ComboBox lists, Auto-Suggest dropdowns, the File Explorer view slider and the date picker calendar; the list of a non-editable ComboBox opens over the selected item
* The Windows menu animation settings are changed only for the current session and no longer saved to the user profile; the user's own choices are read from the profile, and the values left there by 1.0.1 are restored once
* New Rounded Corners settings section; the settings are now grouped into sections, so values changed in 1.0.1 return to the new defaults

## 1.0.1 ([Mar 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9af17d490cabe9f9f226b3aa19476b935e64b7ec/mods/winui-context-menu-animation.wh.cpp))

Migrating to per-pixel alpha compositing via UpdateLayeredWindow to eliminate the flashbang bug and added Translucent Windows compatibility mode

## 1.0 ([Mar 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5de798ced9a02dfd9c48f2728fd11ddf9e4acdfa/mods/winui-context-menu-animation.wh.cpp))

Initial release.

## 2.5.9 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/73db37932c0f86732b639fd43277db0348767bbd/mods/quick-link-menu.wh.cpp))

* Adds support for renaming individual menu items and assigning custom quick launch keys.
* Adds custom commands for applications, scripts, shortcuts, folders, documents, and web links, with optional arguments and working directories.
* Adds support for reordering commands, inserting separators, and moving items between submenus.
* Adds custom submenus with unlimited nesting.
* Adds customizable icons for built-in and custom commands, including automatic icon selection, File Explorer icons, system glyphs, image files, and separate light and dark theme variants.
* Adds the option to run supported commands as administrator by holding Shift. Enabled by default.
* Hides Terminal (Admin) by default, as Terminal can now be launched with elevated privileges using Shift.
* Updates several built-in command icons.
* Improves keyboard navigation and submenu interaction.

## 1.2.2 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/03b2455ca15032983a6b9aecd6dac58c343691fe/mods/quick-link-menu.wh.cpp))

* Adds optional Quick launch keys using the underlined letters assigned by Windows.
* Fixes submenus that could remain visible after closing Win+X, including submenus that finish opening as the menu closes.
* Releases the submenu cleanup queue when the taskbar window is destroyed or the mod unloads.

## 1.1.2 ([Nov 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/efe1aca07232aa38c9ea732618c4d3108cf4b4f7/mods/quick-link-menu.wh.cpp))

Initial release.

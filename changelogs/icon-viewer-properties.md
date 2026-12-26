## 0.4 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f2b32f4dcbbd957273b045f5606a0d5335b32ed9/mods/icon-viewer-properties.wh.cpp))

* Added a **Dark bg** / **Light bg** toggle button to switch both the icon ListView and Preview area between light and dark backgrounds (`RGB(32, 32, 32)`), making white and light-colored icons clearly visible.
* Added a **Dark background by default** (`defaultDarkBackground`) setting.
* Adjusted button widths and spacing to fit the new toggle button cleanly alongside the existing action buttons.

## 0.3 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d92748a0e87ebbad2d6e32f7d8f7d7c7a684f4ec/mods/icon-viewer-properties.wh.cpp))

* Fixed empty space on the right side of the icon ListView by dynamically calculating column spacing to fit the available client width and enabling `LVS_AUTOARRANGE`.
* Fixed a `-Wsign-compare` compiler warning in `.ico` file size validation.

## 0.2.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e97b830c4fdfa4a90f54ea69ed0d0a7ef5c358b7/mods/icon-viewer-properties.wh.cpp))

* Documented in the README how to enable the mod for third-party file managers (such as Directory Opus) using the **Custom process inclusion list** setting in the **Advanced** tab.

## 0.2 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/742152a3d5884b26d5b8ba25a3803c78cb7a197a/mods/icon-viewer-properties.wh.cpp))

Initial release.

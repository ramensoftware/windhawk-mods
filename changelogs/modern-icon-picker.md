## 0.1.6 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bc904b85e8cebfeab2aea7c780022a71e8afc20b/mods/modern-icon-picker.wh.cpp))

* Added support for Windows Accessibility **Text Size** (`TextScaleFactor`) in fonts, list rows, grid labels, and layout sizing alongside per-monitor DPI scaling.
* Enabled 32-bit (`x86`) compilation by removing `@architecture x86-64` and converting `EnumResourceNamesW` callbacks to `CALLBACK` functions so 32-bit file managers like XYplorer can be added via the custom process inclusion list.
* Added a **Third-Party File Managers** section to the README.

## 0.1.5 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ea7198755ad34bb3cd70e03874bdad55facf2ef0/mods/modern-icon-picker.wh.cpp))

Initial release.

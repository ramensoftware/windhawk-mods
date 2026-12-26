## 1.3.35 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1c338653022ce37be65af84bf46b857f8c14b139/mods/explorer-item-pins.wh.cpp))

* Fixed the toolbar button and context menus showing the wrong pin action after pinning, unpinning or renaming an item, including when the same folder is open in multiple windows.
* Fixed a race that could remove or overwrite a newer pin when another file took the original name.
* Fixed a potential crash in File Explorer or an app with an open file dialog when disabling or updating the mod.

## 1.3.25 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3057478b300497c55f69dadf1d6c2bedc1d97d80/mods/explorer-item-pins.wh.cpp))

* Show the same pins and pin indicators in standard Open and Save dialogs and the modern folder picker. Each dialog type can be enabled separately. Disabling all three keeps the mod active only in File Explorer.
* Add **Pin to top** and **Unpin from top** to the classic context menus of File Explorer and supported file dialogs. The modern and classic menus have separate switches.
* Respect dialog settings when a dialog runs inside Explorer. The mod can unload while a dialog is open and leaves the dialog open.

## 1.1.7 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1f0a0c8c8a855d45889855ac6c329e9b5b5d5915/mods/explorer-item-pins.wh.cpp))

* Reduce repeated folder scans and unnecessary refreshes for missing pins, and recover a renamed pin on the first refresh when its previously resolved name disappears.
* Rename the commands to **Pin to top** and **Unpin from top**.
* Group display settings. After updating from 1.1.5, display settings are reset to their defaults. Check them again if you had changed any.

## 1.1.5 ([Nov 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/43b8a9cd94e699082b09c6c054278f680f583ffd/mods/explorer-item-pins.wh.cpp))

Initial release.

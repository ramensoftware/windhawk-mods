## 1.6.0 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7501fad701f00a4375c5f3387e65e603329f20da/mods/winv-panel-tweaks.wh.cpp))

* New "Panel position" setting: "Center of the screen" opens the panel in the middle of the screen, like a command palette, instead of next to the text cursor.
* With "Scale content with the panel" off, the content keeps its normal scale from the first time the panel opens, not only after the next resize.
* When all five other tabs are hidden, the tab row is hidden too while Clipboard is shown, so the list moves up. Win+. still opens Emoji and shows the row.

## 1.5.0 ([Dec 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a34224b319a15dc88894aa57bc349c33036dc0d0/mods/winv-panel-tweaks.wh.cpp))

* Optionally fit the Clipboard tab to a minimum and maximum number of visible items, with scrolling for longer lists. This replaces "Panel height (%)". By default the panel keeps its Windows height, and other tabs always do.
* Set the minimum and maximum number of lines in each text preview. The default matches Windows' three-line card. Image previews keep their size.
* When item fitting is on, the panel fits search results and pinned items. When there are fewer entries than the minimum, it reserves space for the missing entries using the minimum text height.
* Scale content with the panel now follows panel width so adding more rows keeps text and controls at the same size.

## 1.4.0 ([Dec 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/410b9eeddda5e7f9e9eeb1c9c1899b8422ecd8b1/mods/winv-panel-tweaks.wh.cpp))

* Turn on "Clipboard search box" to filter loaded previews as you type, including in the Pinned view. Search is off by default to preserve Win+V keyboard navigation. When enabled, the search box takes focus on open. Press Enter to paste the first result or Esc to clear the filter.
* Hold Alt, press 1 through 9 on the number row or numeric keypad, and release Alt to paste a numbered item. The numbers follow the visible results. Quick-paste is on by default and can be turned off independently.

## 1.3.0 ([Dec 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b67a6d7403b58bcaadf3bd2c613ac19d08953b80/mods/winv-panel-tweaks.wh.cpp))

* Added custom preview labels for pinned text items, with actions to set, edit, clear, and show the original preview while keeping the original content for paste.
* Labels persist per history item and are cleared when the item is unpinned or deleted.
* Kept native clipboard actions and the "..." toggle accessible alongside the new preview actions across panel widths and item sizes.

## 1.2.0 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f033d1434637681ca3a77fed8d9f47ce5b722ba5/mods/winv-panel-tweaks.wh.cpp))

* Added configurable scaling for clipboard item text, actions, and height while keeping item width fixed.
* Added an opt-in Chrome/Edge setting for copies excluded from local clipboard history, without changing cloud-sync or confidential-content exclusions.

## 1.1.0 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ae0ed6f714070b28fc188653813e667190c0fccf/mods/winv-panel-tweaks.wh.cpp))

* Adds a "Pinned" button next to "Clear all" that shows only your pinned clipboard items. Click it again to show everything. "Clear all" is hidden while only pinned items are shown.
* Adds a Win+Alt+V shortcut that opens the panel showing only pinned items.
* The button and the shortcut can be turned off or changed in the new "Pinned items" settings group.
* The shortcut runs in a small separate Windhawk process.

## 1.0.1 ([Oct 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fa237ad2838057507501b6cb820b423eeda333ad/mods/winv-panel-tweaks.wh.cpp))

* Fixes the panel size setting having no effect above 100%: the limit Windows reports for the panel is now raised to the requested size.
* The panel never grows past the usable area of the screen it opens on.
* The mod now also hooks `TextInput.dll`, so the first start after installing or after a Windows update may take a moment while symbols download.

## 1.0.0 ([Oct 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d7afc202adc5a0b927f4fc78e67e1a3e4230afaa/mods/winv-panel-tweaks.wh.cpp))

Initial release.

## 1.0.35 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0aa4e5d65a73e273d7b1e2e26cd138eac4ee3604/mods/taskbar-icon-separators.wh.cpp))

* Add support for vertical taskbars. Separators rotate automatically, and the Separator Width setting controls their height.
* Show the "Drag to anchor" guide beside the taskbar containing the separator. The guide follows changes to the taskbar orientation and light or dark theme.
* Prevent duplicate anchor guides for separator buttons in the overflow flyout or hidden by the taskbar.

## 1.0.34 ([Nov 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/20cc58a8cc48e5c4ccdd586652b3dc03de9221cf/mods/taskbar-icon-separators.wh.cpp))

* Separators that are still pinned after Explorer restarts or crashes are no longer pinned again at startup, and the startup pass now waits until the taskbar has loaded its pins.
* Leftover copies of separator shortcuts that Windows no longer uses are removed from the taskbar pin folder. A copy is removed only if it was made from one of the mod's separators and Windows reports that no pin uses it.
* A newly added separator that is dragged and dropped back in place is now anchored there, so its "Drag to anchor" guide closes (#8088, thanks @franKinyuSKETCH).
* The README is shorter and explains how separators persist and how to remove them.

## 1.0.33 ([Sep 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/821a5dc751f6f7a2f74dbf5043556d3b9dbc7c93/mods/taskbar-icon-separators.wh.cpp))

* Updated the author's GitHub profile URL after the username changed from `Meteony` to `Meteoni`.
* Updated screenshot and GIF URLs to use the renamed `Meteoni/meteoni-assets` repository.

## 1.0.32 ([Sep 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/02f079f671bc75ec5a452696bf2d3db712733079/mods/taskbar-icon-separators.wh.cpp))

- Added arbitrary rotation support. You can now have cool backslashes on your taskbar (suggestion by @phntsm).
- Custom icon paths support (contribution by @phntsm).

## 1.0.31 ([Aug 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/100b6facb46b006fcd0130731c41900695665eba/mods/taskbar-icon-separators.wh.cpp))

* Added middle-click only add / remove logic for better compatibility in cases where context menu interaction isn't available (#5148)
* Support for custom alpha & brightness values (#5156)
* Optional `Icon Rotation` setting for vertical taskbar compatibility

## 1.0.13 ([Aug 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/97365b9596a9f59d13cd702ac18ac010a9b2f319/mods/taskbar-icon-separators.wh.cpp))

- Added dynamic taskbar management: add separators from the taskbar menu, drag to reorder, and right-click to remove.
- Moved separator identities and positions to persistent mod storage, with automatic migration from previous settings.
- Moved to MaxWidth-only styling for better compatibility and maintainability. 
- Expanded the original worker backend for reliable persistence and genuine hot-reload.

## 0.5.38 ([Aug 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b895e6b2cf4ae9140dcb70b1200634ad4ceb13c4/mods/taskbar-icon-separators.wh.cpp))

Initial release.

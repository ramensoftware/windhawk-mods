## 1.4.0 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f6470005e136cc0a0aec0119553f48ef2b7d313f/mods/taskbar-multi-tray.wh.cpp))

- Restore the tray on newer Windows 11 taskbar layouts, including the layout reported after KB5132057. If the mod still can't find the tray, enabling `enableTreeDump` now includes the taskbar root in the log. (closes #7746)
- Keep Quick Settings on the monitor where it was opened when the taskbar auto-hides. On monitors with different scaling, the panel stays within the available space so its top row remains accessible. (closes #7452)
- Show the language, emoji and touch keyboard icons on copied taskbars when Windows provides them. The language picker and standalone emoji panel open on the monitor where their icon was clicked. (closes #7624)
- When a text field has focus, let the touch keyboard follow that field. Otherwise, use the clicked taskbar's monitor for placement, sizing and clipping. This covers reopening a floating or docked keyboard on a differently scaled display, resizing it and switching to its emoji page. Also fix an Explorer crash when opening the keyboard without a focused text field.
- Preserve Explorer's primary-monitor check so Taskbar auto-hide per monitor can identify the real primary taskbar while a copied flyout is open. (closes #4585)
- Let other mods detect the tray area and the volume icon on secondary taskbars through `Windhawk.TaskbarMultiTray.HitTest.v1` (closes #6247)

Thanks to @LiteWindchester for the newer tray layout fix, @wallbangz for the Quick Settings placement work and @saratna for the IME icon-sharing work !

## 1.3.0 ([Oct 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a7cd9de73db60e1d68de5db6008eae71c09eed91/mods/taskbar-multi-tray.wh.cpp))

### Bug fixes & improvements
* Graphical issues shouldn't be present anymore, including :
  * Empty space(s) on some monitors
  * Light flickering on tray icons right-click
  * Hidden tray icon menu spawning with the wrong position
* Right click menus should appear on the correct monitor
* Right-clicking a non-hidden tray icon on another monitor no longer requires an extra click (& doesn't refresh the chevron menu)
* Move icons anywhere ! No need to move them back to the primary screen's area to drop them, works cross-screen too !
* As a consequence, the hidden tray flyout no longer teleports when there's a line added/removed
* Some apps with custom right-click menus (like Raycast) no longer appear on the wrong screen, although they might have positioning/scaling issues. This is out of scope for this mod & requires the app itself to fix this.
* Better logs

### Issues remaining
* Support for the new taskbar layouts in Windows 11 (left/right/top) has NOT been tested, tho nice if it works
* Extra items like emoji/language selector aren't cloned YET (progress is underway)
* As always compatibility with other mods that change the taskbar is NOT guaranteed

## 1.2.2 ([Jun 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dc839cd068c2485f5339538d4c6a64fe809e4282/mods/taskbar-multi-tray.wh.cpp))

Initial release.

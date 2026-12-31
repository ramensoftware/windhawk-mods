## 1.6.0 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/42c7b35a97a378869edf5e6bc1c078bbc7c22230/mods/taskbar-mini-folders.wh.cpp))

* Fixed an Explorer crash with display scales like 125%.
* New position "Between the apps, as real taskbar buttons": every mini folder can be dragged and pinned separately, like the button of an app.
* Items can be dragged out of the panel to the desktop, Explorer, another mini folder or a program.
* Fixed the position "After the last taskbar app" on newer Windows 11 builds, where the mini folders were not visible.

## 1.4.0 ([Dec 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6074f0d378a83620f098a40b1a9e379e4ecda568/mods/taskbar-mini-folders.wh.cpp))

* Added drag and drop: hold an item over a mini folder until its panel opens, then drop it inside. Hold it over a folder or the back button in the panel to go there. As in Explorer, items from the same drive are moved and items from another drive are copied. Ctrl copies, Alt creates a shortcut.
* Added **Type** and **Name** sort buttons to the panel. **Type** is the new default: folders first, then files, then shortcuts and programs. The choice is remembered and also decides which four icons the tile shows.
* Added support for the **Automatic Folder Icons** mod: a `folder.ico` or `favicon.ico` inside a folder is shown on the tile, in the 2x2 preview and in the panel.
* Fixed the mini folders missing on some monitors after the mod was enabled.

## 1.2.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7dd1c2cfc371dd921740ebe56d573a6dc38d57b3/mods/taskbar-mini-folders.wh.cpp))

* "After a chosen number of taskbar icons" with 0 icons now works the same as "Next to the Start button" (it's the same place). Before, the mod gave the first taskbar icon a leading margin, which could make the taskbar lay out forever and crash explorer.exe. If the gap keeps moving between icons, the mod now stops moving it for a while and keeps the mini folders next to the icon that has the gap.
* "Far left edge" moves the taskbar buttons with a render transform, only as far as needed to clear the mini folders, instead of changing their margin. The margin moved the system tray on a taskbar at the top of the screen.
* If another mod or theme already moves the taskbar buttons with a render transform, the README now says that the mini folders don't move them aside.
* Button positions are read from the layout, without the buttons' render transforms, so mods that animate the buttons (like Taskbar Dock Animation Plus) no longer make the mini folders move on every frame.

## 1.2.0 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/417a6af67ecbc1283ea71b8d9b06f77b923ee5a9/mods/taskbar-mini-folders.wh.cpp))

* New option: add every folder from `%USERPROFILE%\TaskbarFolders` automatically. Empty folders are left out, and new folders show up right away.
* A folder inside a mini folder now opens in the same panel, with a back button.
* The panel scrolls when there are more items than fit on the screen.
* A folder with its own icon shows that icon on the tile (can be turned off).
* Safer startup: fixed code that could make Explorer hang while the taskbar was being created.

## 1.1.0 ([Nov 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/65b2be5786e0ca955b406c5a8bd74ddd0fa7e897/mods/taskbar-mini-folders.wh.cpp))

* Works with a vertical taskbar (on the left or right side of the screen): the mini folders form a column and the panel opens beside the taskbar.
* New position: after a chosen number of taskbar icons.
* New "Hide this mini folder" switch for each mini folder, to hide it for a while without deleting it.

## 1.0.0 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/eaa9c4896ccdf27e00645fbdc9ef8dcc2958b9aa/mods/taskbar-mini-folders.wh.cpp))

Initial release.

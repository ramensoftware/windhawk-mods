## 1.3.13 ([Dec 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b95a7e9118d2ba52d424e9bebf707c5676d7b402/mods/taskbar-grouping.wh.cpp))

* The "Place ungrouped items together" option also applies to windows moved from another monitor, including when a monitor is disconnected.
* With the "Place ungrouped items together" option set to "On", new items on secondary taskbars follow the order of the primary taskbar instead of being added at the end.
* Fixed a pinned item moving to the end of the taskbar when a window replaces it in some cases, such as when the window is moved from another monitor or when switching virtual desktops.
* Fixed the "Pinned items remain in place" options creating a broken pin when an app is unpinned and then pinned again from its window button. After the app restarted, the pin no longer belonged to it. For packaged apps, the jump list didn't offer pinning.
* Fixed the "Pinned items remain in place, group running instances" option not grouping the first window of an unpinned app with the app's other windows.
* Fixed handling of windows that change their app ID. Pinning such a window could create a broken pin. With the "Pinned items remain in place, group running instances" option, the window could also end up grouped under another app's pinned item.
* Fixed the "Customize the old taskbar on Windows 11" option on Windows 11 24H2 builds before 26100.1301, which still include the old taskbar.

## 1.3.12 ([Oct 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3b7ea07a8027c893b0744f6a9356a4ccc0623110/mods/taskbar-grouping.wh.cpp))

* Fixed compatibility with the latest Windows 11 update.
* Fixed custom shortcut icon only applied for the first taskbar item.

## 1.3.11 ([Sep 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/eae5841a485e04316a4a06dccb7da5f1d86a7b5d/mods/taskbar-grouping.wh.cpp))

* Added an option for defining a list of per-app exceptions for the "Use window icons" option.
* Improved the compatibility of the "Place ungrouped items together" option with virtual desktops.
* Fixed item reordering when the first running item replaces the pinned item or when the last running item is closed and replaced with a pinned item. The issue could happen if there are other running instances in another monitor or virtual desktop.
* Fixed compatibility with the latest Windows 11 update.

## 1.3.10 ([Aug 22, 2025](https://github.com/ramensoftware/windhawk-mods/blob/33da2cbc03614b05db6da7fbcaf009ca7060e2e6/mods/taskbar-grouping.wh.cpp))

* The "Place ungrouped items together" option can now be applied only for non-pinned items.
* Fixed the mod not applying on boot when used with ExplorerPatcher.

## 1.3.9 ([May 1, 2025](https://github.com/ramensoftware/windhawk-mods/blob/fd599038b18456c3a0bee87e2f2e3b0e2d321dfb/mods/taskbar-grouping.wh.cpp))

* Fixed jump list menus closing right after opening in some cases.
* Improved compatibility with status bar programs such as YASB and Zebar.

## 1.3.8 ([Feb 12, 2025](https://github.com/ramensoftware/windhawk-mods/blob/6dbf9a4b807f290ef52204bb86d9d091073e4bcf/mods/taskbar-grouping.wh.cpp))

* Fixed pinned item icons not updating after the last window is closed. The bug happened with the "Use window icons" option, with multiple monitors when the "All monitors" taskbar configuration was used.
* The "Customize the old taskbar on Windows 11" option no longer needs to be enabled for the mod to work with the ExplorerPatcher taskbar.

## 1.3.7 ([Oct 11, 2024](https://github.com/ramensoftware/windhawk-mods/blob/b2f3b382fc4b9699326678d9440c6164ead46fae/mods/taskbar-grouping.wh.cpp))

* Fixed support for the ExplorerPatcher taskbar.

## 1.3.6 ([Oct 11, 2024](https://github.com/ramensoftware/windhawk-mods/blob/46afafc524f2b7c879702a798e74e11f7fcfd70b/mods/taskbar-grouping.wh.cpp))

* Fixed multiple pinned items sometimes appearing for the same program when using multiple monitors.
* Fixed pinned items getting an incorrect icon in some cases.
* Added support for the ExplorerPatcher taskbar. Versions newer than 22621.3880.66.6 are supported. The "Customize the old taskbar on Windows 11" option must be enabled for the mod to work with the ExplorerPatcher taskbar.

## 1.3.5 ([Aug 9, 2024](https://github.com/ramensoftware/windhawk-mods/blob/32678e0ef871bf50c15cd8692b9317b869915542/mods/taskbar-grouping.wh.cpp))

* Another attempt at fixing multiple pinned items appearing for the same program.
* Added support for Windows 11 version 24H2.

## 1.3.4 ([Jun 12, 2024](https://github.com/ramensoftware/windhawk-mods/blob/2b6d67dad8cc2a2eb66f52202f7e0495252e8921/mods/taskbar-grouping.wh.cpp))

* Fixed the "Pinned items remain in place" pinned items modes, for which the pinned items disappeared when running the program.

## 1.3.3 ([Jun 8, 2024](https://github.com/ramensoftware/windhawk-mods/blob/dd54a40e9c8dd461d01ea9b1ef38bfa9436e533e/mods/taskbar-grouping.wh.cpp))

* Improved handling of pinned items in several cases such as virtual desktop switching and moving items between monitors.
* Made the "Place ungrouped items together" option work on Windows 10.
* Fixed icon not being restored after a window is closed if the "Use window icons" option is enabled.

## 1.3.2 ([May 4, 2024](https://github.com/ramensoftware/windhawk-mods/blob/63c5908556e699a14f3e007e9a7e709745f33224/mods/taskbar-grouping.wh.cpp))

* Added an online symbol cache mechanism as a temporary workaround for the unavailable Microsoft symbols. Currently, this makes the mod work on Windows 11 versions 22631.3447 and 22631.3527. For more details, refer to [the relevant blog post](https://ramensoftware.com/windhawk-and-symbol-download-errors).

## 1.3.1 ([Dec 27, 2023](https://github.com/ramensoftware/windhawk-mods/blob/a378597db91ccbf3a5bdbfbee7f3c3dd437010d7/mods/taskbar-grouping.wh.cpp))

* Fixed a regression which caused pinned items to be separated when they shouldn't be (introduced in v1.3).

## 1.3 ([Dec 24, 2023](https://github.com/ramensoftware/windhawk-mods/blob/f80c31b2a02a858d585c01b85fb3d5d5f1789555/mods/taskbar-grouping.wh.cpp))

* Added a new mode: Pinned items remain in place, group running instances.
* Added an option to only disable grouping for listed programs.
* Custom groups and excluded programs can now be specified with an application ID.
* Fixed some cases of taskbar item recreation.

## 1.2.2 ([May 8, 2023](https://github.com/ramensoftware/windhawk-mods/blob/fe7c3b4be6113f48dcdd876ed401e5ce104335da/mods/taskbar-grouping.wh.cpp))

* Fixed a rare crash.

## 1.2.1 ([Apr 24, 2023](https://github.com/ramensoftware/windhawk-mods/blob/59bcbf7c877ecdd7a5b70216e989489f899e7a80/mods/taskbar-grouping.wh.cpp))

* Improved icon handling.
* Added the option to use window icons instead of application icons.
* Made unpinning a separated pinned item slightly less buggy.

## 1.2 ([Apr 22, 2023](https://github.com/ramensoftware/windhawk-mods/blob/f472d07a9c4fc0cf94c18fde2a52570b6fbd82f2/mods/taskbar-grouping.wh.cpp))

* Pinned items, if not separated, are now shown only when the last window closes.
* Jump lists always show the relevant items, such as recent files.
* Improved icon consistency.
* New option: Place ungrouped items together.

## 1.1.1 ([Apr 18, 2023](https://github.com/ramensoftware/windhawk-mods/blob/3ba4830923ea4d304c20a50f41b49a8bff6f47d8/mods/taskbar-grouping.wh.cpp))

* Fixed a crash on window snapping by disabling the snapping groups in taskbar previews.

## 1.1 ([Apr 15, 2023](https://github.com/ramensoftware/windhawk-mods/blob/2931b75955e2e4db928760c5c29fb3048c4e6f7e/mods/taskbar-grouping.wh.cpp))

* Reimplemented and made to work in more cases.
* Improved launching a new instance with middle click or shift+left click to work in more cases.
* Added an option for pinned items to be replaced with the first running instance (and not kept separated).
* Added an option for configuring custom groups.
* Added an option for configuring programs to be excluded by the mod.
* Added support for the old taskbar on Windows 11 (e.g. with Explorer Patcher).

## 1.0 ([Mar 6, 2022](https://github.com/ramensoftware/windhawk-mods/blob/85322d8095db39e00abcd70168b490c9602c43d4/mods/taskbar-grouping.wh.cpp))

Initial release.

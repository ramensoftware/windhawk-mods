## 1.6.0 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c62b84a44f456f88f8f15457ee0988d0084b701f/mods/file-operation-styler.wh.cpp))

* Added support for transfers to and from compatible Android and MTP devices.
* Added optional Windows accent color synchronization
* Added Mica and Mica Alt background effects
* Improved long path handling and text readability
* Improved stacked transfers and fixed hidden conflict dialogs
* Improved compatibility with older Windows 11 builds

## 1.5.0 ([Dec 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d5d46c28be37d43df9d5903ed858bd142ac84730/mods/file-operation-styler.wh.cpp))

**New features**
- Customizable inner circle border with Solid, Dashed, and Animated dashed styles.
- Adjustable thickness, spacing, segment count, gap, opacity, and rotation speed.
- Independent animation for simultaneous file operations.
- DPI-aware rendering.

**Compatibility fixes**
- Added an alternative destructor hook for affected Windows 11 LTSC 24H2 builds.
- Restricted the fallback to the verified Shell32 PDB identity.
- Preserved the existing hook on supported Windows builds.

Addresses #5448.

## 1.4.0 ([Nov 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/950046a0779a24d00464e335cf187745dccec53f/mods/file-operation-styler.wh.cpp))

* Added experimental support for third-party file managers using compatible native Windows file-operation dialogs.
* Improved Common Controls v6 compatibility when loading into additional application processes.
* Added instructions for enabling other file managers through Windhawk's custom process inclusion list.
* Preserved existing Windows Explorer functionality and styling.

## 1.3.0 ([Nov 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2ca0c456759cd0eeb5f5d0f4d737362b6b406d74/mods/file-operation-styler.wh.cpp))

* Fixed compatibility with Windows 11 26H2 builds where the native transfer-rate calculation symbol is unavailable.
* Fixed multiple simultaneous file operations extending beyond the screen by adding a scrollable layout with a fixed footer.
* Added scrollbar and mouse-wheel navigation for grouped file operations.
* Improved layout handling when transfers are added, removed, or completed.
* Improved Glass text antialiasing and native window resizing compatibility.

## 1.2.0 ([Oct 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/933fcf4fe0178cc31ac1888d772f05af15bbb1c8/mods/file-operation-styler.wh.cpp))

* Added a Frosted Glass theme with Windows Acrylic and Custom Blur styles, including adjustable tint and opacity.
* Added interactive Pause / Resume behavior to the large progress circle.
* Added options to hide the small Pause / Resume and Cancel controls and the progress percentage in the window title.
* Improved multiple-operation support, including synchronized More / Fewer Details behavior.
* Improved fallback to the native Windows UI for conflicts, errors, and unsupported presentation states.
* Improved restoration and teardown when the mod is disabled, reloaded, or settings are changed.

## 1.1.0 ([Sep 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/39e18e74b6870d3a9e469cca0840168b02c27a9b/mods/file-operation-styler.wh.cpp))

* Add Frosted Glass theme and footer customization.
* Add current-file progress and smoother progress animation.
* Improve multi-operation handling, lifecycle cleanup, and reliability.

## 1.0.0 ([Sep 9, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a1c505d677b0f1af43e75a8bf8d8d39e9bb8d388/mods/file-operation-styler.wh.cpp))

Initial release.

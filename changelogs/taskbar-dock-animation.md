## 1.9.3 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b5bf7afcf81ea5092437eb1a369840e068b3b6bf/mods/taskbar-dock-animation.wh.cpp))

* Fixed compatibility with newer Windows 11 versions, where the system tray is part of the taskbar frame: the system tray is no longer animated like a taskbar button.
* Fixed compatibility with the native vertical taskbar in newer Windows 11 versions.
* Fixed the "Exclude system buttons" option also excluding apps whose name or window title contains words such as "start", "search" or "weather".
* Fixed buttons sliding past the screen edge or into the system tray. For example, the Widgets button was cut off at the screen edge, and on a left-aligned taskbar, the Start button slid off the screen.
* Fixed the bouncing button jumping back to its place when the mouse moves. The bounce fades out smoothly instead.
* Fixed bouncing buttons not being clickable at the screen edge for most of the bounce.
* Fixed taskbar buttons staying enlarged when the mouse moves directly from one taskbar to another between two monitors.
* Fixed the animation not working on a taskbar in some cases after a monitor is reconnected.
* Fixed a possible Explorer crash when the mod is disabled.
* Other minor fixes and improvements.

This update was made by the Windhawk team due to the mod's popularity and the lack of responsiveness from the author. It focuses on fixes and compatibility, and shouldn't change the mod's functionality.

## 1.9.2 ([Feb 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d23ad55f18703e56934a130555304dbdb78b4dee/mods/taskbar-dock-animation.wh.cpp))

Added an option to disable animation for system taskbar buttons (Start, Widgets, Task View, Search).

Added multilingual support.

Added a smoothing (lerp) setting for the animation (not to be confused with the animation curve types).

Added dirty-checking to prevent expensive repeated scans of the Windows UI element tree.

## 1.7 ([Dec 30, 2025](https://github.com/ramensoftware/windhawk-mods/blob/e02578f8da0413422830baa6b5c0934d6446b1f4/mods/taskbar-dock-animation.wh.cpp))

* Expanded Taskbar Support: Added support for vertical and top-aligned taskbars.
* Focus Animation: Added smooth fade-in/fade-out focus animation.
* Scale Range: Adjusted customization limits (Min: 101%, Max: 220%).
* Animation Curves: Added a selection of 3 animation curves (Cosine, Linear, Exponential).
* Labels Mode: Added support for "Taskbar Labels" (Icon + Text mode). Please report any visual glitches.
* Optimization: General code cleanup and performance improvements.

## 1.1 ([Nov 16, 2025](https://github.com/ramensoftware/windhawk-mods/blob/cbcbcc57ce2db3350ff804cf7bbdbee5d9c729d3/mods/taskbar-dock-animation.wh.cpp))

Initial release.

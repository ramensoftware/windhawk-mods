## 2.3.0 ([Dec 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4cbfbba5fe484ec54caac092e8be0e26c8502607/mods/taskbar-fade.wh.cpp))

* Added an optional **Per-Monitor Hover Wake** setting to wake only the hovered taskbar while keeping taskbars on other monitors dimmed.
* Added automatic detection for newly connected monitors and recreated secondary taskbars (hot-plugging displays or using other taskbar mods no longer requires restarting the mod).
* Added style self-healing so taskbars automatically recover if Windows Explorer or another mod clears the layered transparency style.
* Fixed **Smart Idle** blocking idle hiding when a secondary monitor's taskbar was focused.
* Fixed an input-timing edge case that could briefly trigger an unintended idle fade, and ensured desktop icons restore immediately if **Hide Desktop Icons on Idle** is turned off while hidden.
* Improved alpha rounding, **Hover Fade Delay** behavior right after system boot, and animation stability across multiple monitors.

## 2.2.0 ([Jul 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/166dd814535f10902ff3b5b594deb37b16c5351c/mods/taskbar-fade.wh.cpp))

* Added Hover Fade Delay: A new configurable setting that waits a specific amount of time (in milliseconds) after the cursor leaves the taskbar before the dim fade begins. This prevents accidental dimming during brief cursor movements. (Feature contributed by @kushaagrasood)

## 2.1.2 ([May 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/74895ac05f9a2c534316168062b322ab6d62e2ab/mods/taskbar-fade.wh.cpp))

Updated the "Mods as Tool" code to the latest Windhawk standard

## 2.1.1 ([Mar 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b997341ac65e9740a4f3ca291636e78b859c9e13/mods/taskbar-fade.wh.cpp))

Fixed unintended desktop icon show/hide state override. The mod now checks if the user has naturally hidden their desktop icons via the Windows context menu, and will no longer force them to reappear when the taskbar wakes up or when the mod unloads.

## 2.1 ([Feb 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/24fd1c92dd79a8061eed9e2432e8d540ea1cc301/mods/taskbar-fade.wh.cpp))

Cleaned the code a bit
Added the ability to hide desktop icons when idling
Added the ability to disable the fade while something is focused

## 2.0 ([Feb 9, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b5a803add78c879b47659306b82418629083ae53/mods/taskbar-fade.wh.cpp))

Performance / Idle Logic: I refactored the main loop to address the CPU usage concern. The mod now separates its logic: heavy window geometry updates are throttled to 1Hz (1 check/s), while lightweight mouse detection remains at 15Hz to ensure the taskbar wakes up instantly without lag.

Documentation: Added a full WindhawkModReadme block with a description, features, and configuration guide.

Improvements: Switched to a Cubic Ease-Out curve for a smoother feel. The animation is now time-based (deterministic), ensuring consistent speed regardless of system frame rate. Also Implemented a new pipeline to handle state transitions, added monitor hotplug detection to handle multi-monitor setups correctly and made some other adjustments.

## 1.5 ([Feb 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a758bce656de5cff159573823319da3fe0e45c38/mods/taskbar-fade.wh.cpp))

Initial release.

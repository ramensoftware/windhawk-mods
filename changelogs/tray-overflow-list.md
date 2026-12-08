## 0.2.0 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8f5dba0a6d0c95bc59a31690b578b3a2455b162f/mods/tray-overflow-list.wh.cpp))

* Use tooltip or automation text for shared host labels such as `Windhawk mod` and `Windows Explorer`, retaining a nonempty fallback.
* Shorten outside-click dismissal while preserving native foreground, menu, and cursor checks.
* Preserve native left-chevron timing using its actual bounds; allow faster right-chevron and other taskbar clicks.
* Restore saved native timer intervals on protected/unknown starts and unloading.
* Respect swapped primary/secondary mouse buttons and keep automation text ahead of tooltip status when the app name is empty.
* Continue layout restoration after a timer interval-set failure, retaining the interval for a cleanup retry.

## 0.1.8.8 ([Oct 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/16fecfa1f6771b87beb01f13b26bedb7b3693506/mods/tray-overflow-list.wh.cpp))

Initial release.

## 1.12.1 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fef87c3c6f1cb603f3257cf85b78db2f8f565857/mods/taskbar-volume-percentage.wh.cpp))

* Block unexpected taskbar update messages from other apps so they cannot crash Explorer
* Prevent taskbar freezes when switching audio devices and retry updates if the taskbar is briefly busy
* Handle invalid volume values from buggy audio drivers cleanly instead of displaying bad values
* Prevent rare crashes and display glitches during rapid audio changes, Explorer startup, or mod reloads

## 1.12.0 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/60bddfb159361a99f2c56a8bf0e32a4f14b9b597/mods/taskbar-volume-percentage.wh.cpp))

- Automatically restore the native disconnected speaker icon and its original slot width when all audio devices are unplugged
- Update the volume indicator immediately when plugging in or switching headphones, Bluetooth audio, or speakers, including at Explorer startup
- Ensure thread-safe UI updates and clean background monitor shutdown when unloading the mod

## 1.11.0 ([Nov 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/990d755862f4334382291f9e4457dd94012d2e85/mods/taskbar-volume-percentage.wh.cpp))

- Add custom text and mute color settings (textColor, muteTextColor)
- Show indicator immediately on mod load via taskbar XAML tree traversal
- Synchronize colors dynamically on Windows theme changes (light/dark mode)
- Preserve and restore Taskbar Styler and shell native foreground brushes
- Optimize color parsing and resource allocations

## 1.10.0 ([Oct 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/296517f68b3f6840c58f222c5e810db41e96ff15/mods/taskbar-volume-percentage.wh.cpp))

- Added visual mute cues for volume text (strikethrough and customizable dimming opacity) across all display styles when using "Same as Display style".
- Added a mute style that keeps the volume level, avoiding the layout shift in the native icon styles (fixes #6421).
- Fixed mute state layout update when muting audio while volume level is already at 0%.
- Added explicit `<optional>` include.

## 1.9.0 ([Oct 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b00b5e3043a606e9864405a111acaf29d69dc170/mods/taskbar-volume-percentage.wh.cpp))

* Added separate vertical offset settings (`verticalOffset` and `iconVerticalOffset`) for the percentage text and native volume/mute icons to allow fine-tuned alignment.
* Preserved stock and custom container margins when vertical offsets are set to zero.
* Fixed container grid column definitions cleanup when restoring layout on mod unload.

## 1.8.1 ([Oct 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7046e9ed96c91e9ce073fb74d94fac13b9c4895a/mods/taskbar-volume-percentage.wh.cpp))

- feat: add independent fontSize, prefixSize, and iconSize settings with native 16px defaults
- feat: support customFontFamily with native DirectWrite fallback
- feat: measure container width proactively on initialization to prevent initial truncation
- feat: add official Ko-fi donation link and Support section in documentation
- fix: skip secondary Explorer COM factory processes to eliminate launch failures
- fix: save and restore native icon FontSize and MinWidth to ensure clean reversibility
- fix: preserve Taskbar Styler font inheritance and decouple volume text from iconSize
- fix: ensure symmetrical layer reset and clean property unbinding on unload

## 1.7.4 ([Oct 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/33a028cd441387b8983f5e79142c09c6e476ae93/mods/taskbar-volume-percentage.wh.cpp))

- Add native icon and text dual display options for mute state ("Native mute icon and text" and "Native mute icon and 0%")
- Render text-only display styles in a dedicated text block using the same font as other tray items, fixing vertical misalignment
- Make the volume text color dynamically follow the taskbar theme
- Fix the original icon layout being lost after changing settings, which could hide the volume icon when the mod was disabled
- Manage icon-to-text spacing via native Grid column spacing, preserving custom margins set by Windows 11 Taskbar Styler
- Fix the icon spacing setting being ignored when using custom or automatic values
- Dynamically detect and mirror custom font sizes applied to the tray text block by Taskbar Styler themes

## 1.6.3 ([Sep 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d716eb9c201b51aaa77af303bfd64272e4ea2ab5/mods/taskbar-volume-percentage.wh.cpp))

Initial release.

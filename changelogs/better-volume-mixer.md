## 1.7.1 ([Dec 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/71427418c1720e4d510a4aa50fd14970dd544cb2/mods/better-volume-mixer.wh.cpp))

* The custom tray icon can now be a folder with an icon for each volume level: `muted`, `zero`, `low`, `medium` and `high`
* Added a thin volume icon option for the tray, loaded from Windows (`SndVolSSO.dll`)
* Reduced the memory used to draw the tray icon
* SVG tray icons load faster

## 1.7.0 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dfa84fba1a80c37c01a981a06a2425b43e67a784/mods/better-volume-mixer.wh.cpp))

* Added a custom tray icon setting (.ico, .svg or image file)
* Added a window corners setting (square to 16 px)
* Added an output list height setting
* Output list scrolls smoothly and wraps long device names
* Improved UI

## 1.6.8 ([Dec 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/789a27dc227260fe0100424e0403fe484b1122b9/mods/better-volume-mixer.wh.cpp))

* Fixed the mixer sometimes closing as soon as it opens over fullscreen apps. Thanks to [AliAl-ojeely](https://github.com/AliAl-ojeely)!
* Added a "Close on outside click" option, on by default, which closes the mixer when you click outside it, even if it never got focus
* Added a "Close on app switch" option, off by default, which closes the mixer when another window comes to the front, such as with Alt+Tab or Start
* "Close when focus is lost" is now off by default for new installs. If the mixer closes right away over fullscreen apps, turn it off and use the options above instead.

## 1.6.6 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2071634212c6ed5a6a5ac771f4ddac0e4185a160/mods/better-volume-mixer.wh.cpp))

* Added an option to also switch the communication device (used for calls) when you choose an output. By [KeyErr0r](https://github.com/KeyErr0r)
* Added an option to use the accent color as the mixer's background when "Show accent color on Start and taskbar" is turned on in Windows, so the mixer matches the taskbar

## 1.6.4 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f58273a1d3e10723a01c3aac1e4f2fcc45ad327c/mods/better-volume-mixer.wh.cpp))

* Fixed volume percentage changing sizes by itself
* Added a size option for the tray percentage

## 1.6.3 ([Nov 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3c964427620c63c6fe2613822c6482ac4bd62ffc/mods/better-volume-mixer.wh.cpp))

* Added option to hide the close button
* Added option to show the volume percentage as the tray icon
* The tray icon's tooltip now shows the output device and volume

## 1.6.0 ([Oct 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1783f8739a19d202886cb964262eb4c3d66fd943/mods/better-volume-mixer.wh.cpp))

* Added optional alert sound when changing volume
* Added togglable option to mute apps by clicking their icons
* Muted apps now have grayscaled icons
* Shortened setting descriptions

## 1.5.7 ([Oct 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b7f63d65fc05d4235f2404ba2d507504073a69c3/mods/better-volume-mixer.wh.cpp))

* Added option to stop Windows notifications from covering the mixer
* Improved audio device selection
* Slight visual tweaks

## 1.5.4 ([Oct 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e8bbf8d63cb754e7d160f8a4162abd9b5b0ee855/mods/better-volume-mixer.wh.cpp))

* Scroll over the tray icon to change master volume
* A small volume popup shows the level when the mixer is closed
* Fixed the tray menu opening behind the taskbar while the Start menu is open
* Updated the tray icon to show volume levels
* Slight visual tweaks

## 1.5.1 ([Oct 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/740fa0ebe790bae23b87a1ee223302715e0ce0db/mods/better-volume-mixer.wh.cpp))

* Fixed the tray icon sometimes appearing twice

## 1.5.0 ([Oct 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/51d6eb53674112a53b9d2d880d983944a39b140b/mods/better-volume-mixer.wh.cpp))

* Apps playing on several devices now show as one row (fixes duplicates).
* Added a setting to swap between Windows 10 and 11 visual styles.
* Added a frosted glass background effect and a window border setting.
* Compact and normal modes use less space.
* Improved animations

## 1.4.5 ([Sep 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/14421073fc04b8f47e5c9e58c2c5466281146cde/mods/better-volume-mixer.wh.cpp))

* Added master mute indicator to the mixer and tray icon
* Added middle-click on tray icon to toggle master mute
* Added “Copy process name” option (audio source right-click)
* Added temporary source hiding (audio source right-click)
* Added “Restore temporarily hidden sources” option (tray icon right-click)
* Added classic Sound control panel shortcut 
* Added live Windows accent-color updates
* Improved slider appearance and light-mode icon contrast

## 1.4.2 ([Sep 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6a81d207121712655cca0a18e37be0f3bd2377bb/mods/better-volume-mixer.wh.cpp))

* Added middle-click to mute
* Added exact volume entry
* Added keyboard controls
* Added custom app names and default volumes
* Added option to hide apps by name
* Improved UI

## 1.2 ([Sep 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bba90ef6f0dc76ff9dc38614b83adafbc84ca4df/mods/better-volume-mixer.wh.cpp))

* Added a dropdown selection for audio output devices
* Added compact mode
* Improved user interface visuals

## 1.0 ([Sep 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1d987911606d7b61a85fd941f78e1bc6a6fee6d4/mods/better-volume-mixer.wh.cpp))

Initial release.

## 1.3.1 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f4e22d29f39357eaf22c4631924c7456b6f8be45/mods/twinkle-brightness.wh.cpp))

* Fixed: the tray icon's place in the visible tray area is kept after a restart. If the taskbar wasn't ready when the mod started at sign-in, Windows mixed the icon up with Windhawk's own tray icon: they moved together, and the icon went back to the hidden icons area.

## 1.3.0 ([Nov 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4518a79f6bdb423a720d369ed2f80c573ed8f376/mods/twinkle-brightness.wh.cpp))

* New hotkey action "Cycle through levels": each press goes to the next level of a list such as `20, 50, 100`, and after the last one back to the first. Combined with the hotkey's display setting, it gives one hotkey per monitor, for example on Stream Deck buttons.
* Turn off a single monitor: from the new "Turn off a display" submenu of the tray menu, or with a "Turn off displays" hotkey whose display setting is filled in. Choosing it again turns the monitor on. It works for DDC/CI monitors, not laptop screens.
* Optional: scroll the mouse wheel over the tray icon to change the brightness. Off by default; set a step in the settings to turn it on.
* Fixed: a hotkey step that waits for fresh monitor levels could run early when a monitor that didn't answer at startup was found.

## 1.2.0 ([Nov 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e54cd77948e634febaae4ccb6647c9080b546712/mods/twinkle-brightness.wh.cpp))

* Type an exact level: double-click a display's level in the panel, or press F2 or Enter on the focused row.
* The tray icon shows the brightness level: the sun's rays light up like a gauge. It can be turned off in the settings.
* New setting for the position of the on-screen indicator: the top or the bottom of the screen, centered or in a corner.
* Tooltips for the buttons at the bottom of the panel.
* Turkish translation of the panel, the menus and the settings.
* Brightness changes made outside the mod are picked up. Laptop screens report them right away, and monitors are read again before a hotkey step.
* Fixed: some monitors showed "Brightness control is not available" until the displays were refreshed by hand. DDC/CI reads are retried, and monitors that don't answer are detected again, up to three times in the first minute.
* Fixed: scrolling with a touchpad in the panel changed the brightness much too fast.

## 1.1.0 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6ec92a920503db975426e6489bb3537a44b534fd/mods/twinkle-brightness.wh.cpp))

Initial release.

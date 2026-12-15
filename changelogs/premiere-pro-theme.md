## 1.2.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/640fc945ea1601c76f5bb3dce210d65085b96b82/mods/premiere-pro-theme.wh.cpp))

* When a Premiere update moves the interface around, the mod now tries to find its way on its own, so most of the theme can keep working before the mod is updated.
* UXP panels: the newer Home screen that Creative Cloud installs separately is themed too.
* Fixed native dialogs that could lose their background color after a plugin window was closed.
* Fixed menus that could stop following the palette in long sessions.
* Fixed successful library loads being reported to plugins as having an error.
* Extension panels that run in their own process are no longer touched.
* Monitor band: the area around the picture no longer goes back to Premiere's gray when the monitor panel is small.
* Monitor band: fixed a case where a color could be applied at the wrong moment, which could upset the graphics driver.

## 1.1.0 ([Nov 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c47dccc74cc4b8cc4b0696cfd0e1911cfa6eda05/mods/premiere-pro-theme.wh.cpp))

* Premiere 27.0 (2027): panels, the timeline and the monitors follow the palette instead of staying at Premiere's stock gray.
* When a Premiere update moves the interface again, the mod log now says what changed, so support for the new version can be added quickly.
* Premiere 26.5: panels, the timeline and the monitors follow the palette again instead of staying at Premiere's stock gray.
* Premiere 26.5: color swatches keep their true colors.
* Premiere 26.3 and later: the color swatches in popup menus now receive all of their arguments, and stay out of the theme as intended.
* UXP panels: a name that merely ends in `rgb`, such as `setRgb(18, 18, 18)`, is no longer rewritten as a color.

## 1.0.1 ([Sep 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/da37018fd20a8b772aa5c5cc9e533aed6f2925f3/mods/premiere-pro-theme.wh.cpp))

* Premiere Pro 26.3 and later are themed again. Those versions no longer ship the module the mod used to hook, so panels, the timeline and the rest of the interface kept Premiere's own gray while only the window frame, the menu bar and the native dialogs followed the palette.
* The band around the picture in the Source and Program monitors takes the theme's **Monitor background** on those versions too. As before, **Monitor band** is its own switch and ships off.
* Custom theme colors copied from a color picker work now. A picker writes them as `#RRGGBBAA`, and a color in that form was refused — so a theme picked rather than typed fell back to Onyx one color at a time, and looked like it had changed nothing.
* Sharing a theme no longer needs the palette set to **Custom** first. The mod's log writes the ready-to-paste line for whichever palette is in force, so a built-in palette comes out as the custom theme that reproduces it — which is where a theme of your own starts.
* The **Menu bar and menus** description no longer promises palette-colored dropdown menus on Windows 11. They are dark there, from the app mode, rather than colored by the palette, and a menu taller than the screen keeps light scroll buttons. Both were measured on build 26200.
* A Premiere the mod cannot theme now says so in the log, instead of looking exactly like one it can.

## 1.0.0 ([Sep 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c2b85a85429190b8aa1e544da5a845d9abf8ed01/mods/premiere-pro-theme.wh.cpp))

Initial release.

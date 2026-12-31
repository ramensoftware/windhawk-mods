## 1.1 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2ad3d1100329ee92c63d72d34bdd35c169856940/mods/refractive-glass-cursor.wh.cpp))

* Fixed Windhawk hanging when the graphics driver or the system blocks while the mod starts or draws (#9450). The normal cursor comes back until it responds again, and the log says what the mod was waiting for.
* Monitors connected to different graphics cards are now supported without restarting the glass when the mouse crosses between them.
* Fixed a possible thread-safety problem when the mod is turned off.

## 1.0 ([Dec 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ab9e4425ffb913f353d0ca978ddd3f1df8160c7a/mods/refractive-glass-cursor.wh.cpp))

Initial release.

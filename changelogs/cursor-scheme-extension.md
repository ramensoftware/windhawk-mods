## 1.6.6 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c2bed3fe07b1dd5beded6da741c1074fcc05ddb9/mods/cursor-scheme-extension.wh.cpp))

* Added separate indicators for moving, copying and creating links. Each can be turned off independently.
* Added a choice of no background, a circle or a square, with separate colors for the icon, background and outline. Indicators scale with the pointer and adapt to its shape.
* Added an option to use the scheme’s Unavailable pointer when a drop is blocked.
* Optimized animated cursor processing by reserving the full ANI output buffer up front, avoiding repeated allocations and data copies.
* Stopped redundant checks for the Location Select and Person Select pointers after switching back to Aero.

## 1.3.3 ([Dec 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/639a92fea7c275c2e3776c2677568c1f7f756202/mods/cursor-scheme-extension.wh.cpp))

* Added a system-wide fix for a Windows bug that can cause the Location Select and Person Select pointers to revert to the default Aero pointers when a custom pointer scheme is reloaded.
* Improved recovery after a cursor repair error and reduced background checks for default Aero pointers.

## 1.2.15 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0f2b500cd5fec556479e1cad177addb4e94e7c8d/mods/cursor-scheme-extension.wh.cpp))

* Added separate transparency levels for active and idle pointers, with a configurable idle delay and adjustable transitions in both directions. The feature is off by default.
* Added transparency controls for six pointer categories. Existing application exclusions apply to both transparency levels.
* Fixed cursor selection in child windows when the parent lets Windows choose the cursor.
* Reduced cursor processing when cursor replacements are disabled.

## 1.0.3 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/427f188871d9503beced8388f8a4a1fdeb1fd4dd/mods/cursor-scheme-extension.wh.cpp))

Initial release.

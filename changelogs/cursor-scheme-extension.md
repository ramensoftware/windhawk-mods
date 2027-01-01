## 2.0.2 ([Jan 1, 2027](https://github.com/ramensoftware/windhawk-mods/blob/4ae4d0ca80f68a8eeb3c7c6ba322fc07ebc69d5b/mods/cursor-scheme-extension.wh.cpp))

### VCL support

* VCL controls in apps like Total Commander and FL Studio now use your scheme for links, dividers, autoscroll and dragging.

### Pointer replacements

* Arrows, help pointers, pens, crosshairs and text cursors now match your scheme, including vertical and slanted variants.
* Paired arrows point inward to hide page margins and outward to show them. Enable **Special pointers** for plain move and resize arrows.
* More controls use scheme pointers for links, blocked drops, moving, resizing, autoscroll and margin, cell, row, column and table selection.

### New action indicators

* Three bars mark context menus and a disc indicates optical media access. The pointing hand can show a question mark or prohibition sign.
* Curved and double arrows indicate rotation. A brush marks Format Painter. An anchor appears when reattaching objects to paragraphs in Word.
* In Excel, one diamond represents a sheet and two represent a group. A plus means copy.

### Other changes

* Move, copy and link indicators support more apps and animated cursors. Unspecified drags show the move arrow. Backgrounds are circular or off.
* Source switches apply per component. Exclusions now cover replacements and transparency even when another process supplies the pointer.

### Performance

* The mod recognizes VCL cursor families, reuses matches and limits cached pixels and animation frames per process.

**After updating**, some regrouped switches may reset. Check **Input and selection**, **Move and resize** and **Autoscroll** under **Pointer types**. **Text select** replaces **Vertical text input**. To restore a circle, enable **Action indicators → Parameters → Background**.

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

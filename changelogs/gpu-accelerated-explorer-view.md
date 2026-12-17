## 1.2.3 ([Dec 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4cbdc50c8e760933c9f26f5cb237b34104fd2990/mods/gpu-accelerated-explorer-view.wh.cpp))

NEW FEATURES
* Miller columns: browse folders side by side in List view (not an independent view mode; enabled by default for List view; toggle it from Settings)
* Expandable inline folders in Details view  (enabled by default; toggle it from Settings).
* Right-button drag-and-drop with native Windows drop menu.
* New option to change Ctrl+Wheel/pinch-to-zoom behavior, either to zoom in or change view like explorer does it.
* New animated accent-colored type-to-select and search match highlighting.
* Support for paths longer than 260 characters.

IMPROVEMENTS
* Faster navigation, sorting, icon loading and large folder handling.
* Smoother animations and more responsive scrolling.
* Automatic contrasting text colors for highlights.
* Safer file operations and improved network folder support.

NEW THEMEABLE TARGETS
* Miller Column Divider
* Type to Select
* Expanded folder branch lines
* Details column headers and dividers
* Group headings
* Thumbnail corners, shadows and borders
* Selection and hover text colors
* Percentage-based corner radii for UI elements
* view-edge-margin per side: -start / -end
* Gap between list items: view-item-gap / view-item-gap-compact
* Scroll fine-tuning including rows or pixels: view-wheel-lines-list / grid (rows or pixels)
* Control global animation scale using global-animation-duration-scale

See THEMING.md for details.

BEHAVIOR CHANGES
* Miller columns and expandable folders are enabled by default.
* Icon views now scroll one row per wheel notch (customizable).
* Ctrl+wheel zoom scales proportionally at larger sizes.
* Double-clicking a column divider fits only that column.
* File operations cancel if the selection cannot be confirmed.
* "Enable logging" replaced by "Log verbosity". 

CONTRIBUTORS
* @KirillShchetinnikov : Network drive grouping.
* @MistaMark : Scroll positioning.

## 1.1.1 ([Nov 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/065be613a1ee59d4b039f1e93a0b8bdaf60808a2/mods/gpu-accelerated-explorer-view.wh.cpp))

### New
- **Custom themes:** Customize backgrounds, gradients, borders, scrollbars, selection effects, tooltips, and storage bars, with light and dark mode support. Check the guide for details and examples. 
- **More layouts:** Added Tiles, Content, and Compact views.
- **Better renaming:** Batch rename files, click to rename, and automatically rename newly created items.
- **Expanded folder support:** Libraries, search results, Applications, and Printers now use the GPU-rendered view.
- **Smarter search:** Highlight matching filenames and smoothly update results as you refine searches.
- **Edge scrolling:** Automatically scroll when dragging files toward the edge of a folder.

### Improved
- **Better file interactions:** More natural dragging, keyboard navigation, sorting, and folder-size updates.
- **Improved cloud support:** Faster OneDrive status updates and correctly displayed sync icons (PR @dariy-vel)

### Fixed
- Fixed blank views, navigation glitches, and an Explorer crash when using Content view across multiple windows.
- Fixed renaming issues, including flickering, batch renaming, and international text input.
- Fixed incorrect file sizes, sorting, and display issues on removable drives and in Libraries.
- Fixed various animation, touch, selection, and display-scaling issues.

## 1.0.4 ([Nov 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5a52fd297ff23b70877e27fb8d5860b53c3e5002/mods/gpu-accelerated-explorer-view.wh.cpp))

* Added full touchscreen support, including scrolling, pinch-to-zoom, gestures, and drag-and-drop.
* Added mouse and touch shortcuts: double-click empty space to go up a folder, middle-click folders to open new tabs, and two-finger tap to open context menus.
* Improved file tooltips with detailed metadata, including file sizes, dates, dimensions, and localized relative dates.
* Added selection checkboxes, including a Select All checkbox.
* Redesigned drag-and-drop previews with stacked icons, thumbnails, and smooth animations.
* Added support for native Windows 11 context menus.
* Added persistent folder sorting, synchronized with Explorer's native view.
* Fixed blurry interface elements and inconsistent DPI scaling.
* Fixed cloud, network, and virtual folders incorrectly appearing empty.
* Fixed folders occasionally failing to open or losing selections.
* Fixed Select All occasionally clearing the selection instead.
* Fixed missing icons and incorrect shortcut or cloud status overlays.
* Fixed flickering during window resizing, file renaming, and folder navigation.
* Fixed Explorer's native view not restoring correctly when switching views.

## 0.9.240 ([Oct 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6937b85477825dcbee84bf84d05718f0e68436dd/mods/gpu-accelerated-explorer-view.wh.cpp))

Initial release.

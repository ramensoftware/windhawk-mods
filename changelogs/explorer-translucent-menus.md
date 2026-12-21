## 1.4.1 ([Dec 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2dca28e6d09e04f169776062ccdfba5fe2d265ab/mods/explorer-translucent-menus.wh.cpp))

### Added

- Allow overlapping click fade animations to let multiple fades play at the same time.
- Tooltip horizontal extra padding and Tooltip vertical extra padding add extra DPI-scaled inner padding to modified file InfoTips and status bar Tooltips.

### Others

- Update screenshots in README.

## 1.4.0 ([Dec 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0be6894bc141a085f00b96fd17ac178ebadb6a3e/mods/explorer-translucent-menus.wh.cpp))

### Added

- Hot-reloading for appearance & behavior settings: Changes to colors, tint opacity, non-Native materials, hover highlight style/geometry, click fade mode & duration, corner style, border settings, icon repair, and individual tooltip toggles now apply immediately without reloading the mod; full reload is only requested when hook or subclass topology changes.
- Status bar view button tooltips (styleStatusBarTooltips): Enabled by default; styles the Details and Large thumbnails button tooltips in File Explorer's status bar (including unthemed DirectUI tooltips).
- Expanded corner styles (cornerStyle): Replaced roundedCorners with none (DWMWCP_DONOTROUND), small (DWMWCP_ROUNDSMALL, default), and round (DWMWCP_ROUND). Tooltips and InfoTips stay capped at DWMWCP_ROUNDSMALL when rounding is enabled, and DWMWA_WINDOW_CORNER_PREFERENCE is protected from late Shell/UxTheme overwrites.
- System accent hover highlight: Added accent support to hoverHighlight.highlightColor to follow the Windows accent color.
- Custom DWM border color (borderColor): Preserved hideMenuBorder (default true) for backward compatibility and added borderColor (native, accent, or #RRGGBB) when borders are shown, suppressing inner GDI/UxTheme outlines to avoid double borders.
- Configurable click fade duration: Added hoverHighlight.selectionFadeDuration (50–2000 ms, default 350 ms) for the Recreate fade animation mode.
- Classic Win32/UAH highlight margin alignment: Added hoverHighlight.alignUahHighlight (enabled by default) to expand hover highlights horizontally to the full item row on native Win32 menus such as the title bar menu.
- Simplified Chinese (zh-CN) localization: Added Chinese translations for all settings while keeping Windows material names and Tooltip untranslated.

### Performance

- Optimized DrawHighlight hot path: Extracted FillHighlightBits() to skip exterior margins and bulk-fill solid interior spans without per-pixel sqrt, and eliminated per-hover backup DIB allocations.
- Lifecycle & rendering hardening: Tightened CreateWindowExW fast-path filtering and top-level tooltip attachment checks for safe unload, scoped FillRect tooltip clearing strictly to unthemed tooltips with valid brushes, added degenerate-rect guards for status bar detection, and cached per-popup corner/border attributes against mid-popup hot-reload tearing.

### Upgrade Notes

- roundedCorners was replaced by cornerStyle (default small). If you previously disabled rounded corners, set Corner style to Square (DWMWCP_DONOTROUND).
- hideMenuBorder is preserved so existing border preferences carry over automatically; disable Hide menu border to use Menu border color.

## 1.3.2 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2ad733afc8627b693f3e0c41ab656b40e62b7627/mods/explorer-translucent-menus.wh.cpp))

* Match menu captions and symbols to the explicit Light or Dark palette, including Shell captions drawn in separate buffers.
* Apply the shared tooltip material to truncated navigation labels.
* Group material and hover settings. **This will reset the custom values in settings.**

## 1.3.0 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7396cacb5edb6c4f8f9817e382b5633bbfc9010d/mods/explorer-translucent-menus.wh.cpp))

* Add an opt-in material setting scoped to Explorer file-list infotips.
* Bind native popup drawing hooks to the verified offscreen paint target.

## 1.2.0 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ad6603ecaaede48bcbed7f93cbcb1725ccd7f3ab/mods/explorer-translucent-menus.wh.cpp))

* Add an option to customize hover highlight color.
* Add an option to apply materials to title bar menu.
* Make selection replay asynchronous.

## 1.1.0 ([Nov 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/98a3b62f2339b3207bb5de681fab897e9efb8dcc/mods/explorer-translucent-menus.wh.cpp))

* Add a recreated fade animation after selecting a menu command to avoid the black background that can appear during the native Windows fade. Options are available to keep the native animation or close the menu immediately.
* Add customizable corner radius and inset for the hover highlight, with DPI scaling.

## 1.0.2 ([Nov 11, 2026](https://github.com/ramensoftware/windhawk-mods/blob/835b475ed345822f8b1527367ac17306e4b85c8e/mods/explorer-translucent-menus.wh.cpp))

Initial release.

## 0.4.0 ([Dec 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3ef2a4e92dc226e6ec0e71ab9738704c18a87f31/mods/simple-wallpaper-switcher.wh.cpp))

- Expanded the wallpaper picker to six views: Panel, Strip, Sidebar, Fullscreen, Carousel, and Terminal. New layouts include Album, Projection, Film Fan, and three Mosaic layouts: Justified, Masonry, and Bento.
- Added animated transitions between Mosaic layouts, continuous browsing in Mosaic and Film Fan, and portrait-aware layouts for Fullscreen Thumbnails and Honeycomb.
- Added multiple wallpaper folders, folder exclusions, and exact or pattern-based filename exclusions. Browse and manage sources from the picker, including in Terminal.
- Added a tray-accessible Settings window with a shortcut recorder and a Win32 fallback.
- Added shortcuts for cycling picker views and layouts in both directions, with separate locks for view and layout switching. Added an in-picker shortcut reference.
- Expanded wallpaper transitions from 9 to 20 effects, including Card Stunt, Golden Angle, Honeycomb, Ink Bleed, and Ripple. Added a configurable Random pool and a duration override.
- Expanded appearance options with automatic light/dark theme switching where supported, separate picker and control materials, and an optional rounded desktop frame.
- Improved preview caching for large images and reduced flicker when handing off from the wallpaper animation to the desktop.
- Added migration for supported 0.3.0 settings and JSON configuration export. Review your preferences in the new Settings window after upgrading, especially if prompted.
- Updated the mod description and README with screenshots, animated demos, and upgrade instructions.

## 0.3.0 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c3c4f0ba5e1bd1999f65a787172512cb78d73d8d/mods/simple-wallpaper-switcher.wh.cpp))

This update expands the compact picker into two ways to browse your wallpaper collection, Gallery and Carousel, and adds slideshow playback, multi-monitor controls, and an expanded tray quick menu.

Picker
- Gallery now offers Compact, Fullscreen Thumbnails, and Honeycomb. Choose 4 × 3, 5 × 4, or 7 × 5 in Fullscreen Thumbnails. At 7 × 5, title badges expand to show metadata on hover or selection.
- Carousel adds seven styles: Cover Flow, Deck, Curved Flow, Strip, Fan, Slanted Cards, and Straight Cards. Gallery and Carousel both support animated view changes.
- Added Quick Edit positioning, configurable picker materials, floating panel options, and optional navigation helpers.

Wallpaper controls
- Added Slideshow mode with intervals from 1 minute to 1 day and optional shuffle. Applying a wallpaper manually restarts the countdown.
- Added Wallpaper target and Wallpaper fit controls. Apply to the monitor under the pointer, all monitors, or span the desktop.
- Added Wave with randomized direction and expanded Circle into Iris, which opens or closes from varying points. Added None for instant switching.

Tray menu and reliability
- Expanded the tray quick menu with direct access to picker views, fullscreen density, wallpaper settings, and transitions. Added configurable shortcuts for next, previous, and random wallpapers, plus picker actions.
- Fullscreen gaps now dismiss the picker without passing the click to apps underneath. Fixed an intermittent focus issue that could leave Esc and gap-click dismissal unresponsive after changing fullscreen density from the tray.

## 0.1.3 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/05bfdedf882180fc609ad099c2d7ba21d3f56464/mods/simple-wallpaper-switcher.wh.cpp))

Initial release.

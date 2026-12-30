## 0.5.0 ([Dec 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0ea7a51a5eb8591b1bacf44cde540f4b5dffdd0e/mods/simple-wallpaper-switcher.wh.cpp))

A bigger wallpaper collection experience, live wallpapers, more ways to browse, and a smoother picker.

## What's new

### Live wallpapers

- Apply local MP4 videos as muted, looping desktop wallpapers.
- Use the same or different live wallpapers on multiple monitors.
- Preview live wallpapers directly in Projection and Film Fan before applying them.
- Live playback pauses when a fullscreen app is active and resumes when appropriate.
- Choose Native, 60 FPS, 30 FPS or 15 FPS for supported live playback to balance smoothness and resource use.
- Switch between static and live wallpapers using the existing wallpaper transition effects, with improved timing and reduced flicker.

Live wallpaper support is experimental. Playback and supported fit modes can vary with the video and display configuration.

### A smarter wallpaper collection

- Mark or unmark wallpapers as favorites without having to apply them first. Favorites are remembered between sessions.
- Combine filename search with Favorites only, Recently added, color and wallpaper type (Static only or Live only).
- Find wallpapers by color and see the strongest matches first in Automatic order.
- Browse wallpapers added to your collection in the last seven days. The initial collection is treated as the existing baseline.
- Sort by name or date added in either direction. Your selected sort is remembered.
- Automatically detect newly added, changed or removed files in wallpaper sources.
- Add a source folder directly from Browse and save your changes when ready.

### 11 additional picker layouts

**Strip**

- Mosaic Ribbon
- Staggered Cards
- Curved Flow
- Deck
- Slanted Cards (two rows)

**Sidebar**

- Straight Cards
- Slanted Cards
- Vertical Cover Flow
- Cascade
- Waterfall
- Vertical Bento

The existing layouts remain available. Fullscreen, Strip and Sidebar layout cycling has also been refined, with smoother layout changes and improved scrolling.

### Interface and usability

- A redesigned filter menu with visible active choices and a Clear filters action.
- Favorite, live-video and currently applied badges with consistent, theme-aware styling.
- Click a favorite badge to remove that wallpaper from Favorites.
- Tooltips for picker controls, including applicable keyboard shortcuts.
- A more readable keyboard-shortcut overview and consistent themed context menus.
- Show a wallpaper in File Explorer or jump to the currently applied wallpaper from the picker context menu.
- Toggle picker controls with F8 and remember their visibility between sessions. Typing to search can still show temporary search controls when the full controls are hidden.
- Improved Cards only behavior for Strip and supported Sidebar layouts.
- Search can be opened and closed repeatedly, while chosen filters remain active.

### Performance and reliability

- Faster thumbnail loading, including faster reopening and switching between layouts and picker views.
- Wallpapers appear progressively while the remaining thumbnails load.
- Less repeated image loading when browsing, filtering and changing layouts.
- Improved live-wallpaper resource use and smoother switching between wallpaper types.
- Improved picker opening, closing, scrolling and layout animations.
- Fixes for blank Sidebar surfaces, background layering, search focus, menu dismissal, badge distortion and browsing position changes during wallpaper application.

## Upgrading from 0.4.0

Existing settings keys and layout choices remain supported. Review your shortcuts after upgrading, particularly if you previously customized F6–F9 or import an older settings backup.

New default shortcuts:

| Key | Action |
| --- | --- |
| F6 | Toggle Recently added |
| F7 | Toggle Favorites only |
| F8 | Show or hide picker controls |
| F9 | Add or remove the selected wallpaper from Favorites |

As before, use **Save to Windhawk** to keep changes made in SWS Settings.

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

## 3.2 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/66a9ada8c02c9190ef6c6e832b38b91b87d4e4ff/mods/simple-window-switcher.wh.cpp))

- Added optional WASD navigation with support for both sticky and non-sticky modes.
- Added configurable WASD mapping using physical key positions (default) or active keyboard layout letters.
- Prevented conflicts between WASD navigation and the Q close shortcut on alternative keyboard layouts.
- Fixed AltGr+W unintentionally closing the selected window.
- Fixed quick Alt+Tab releases occasionally being missed while the switcher was still hidden.
- Fixed Alt+Tab and Alt+Backtick activating the previous application's menu bar when Alt is released.

## 3.1 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b95efad7aab1484956e6cf4c88b16f1075642c70/mods/simple-window-switcher.wh.cpp))

- Added 64 px and 80 px badge icon sizes. Credits to [agsoto](https://github.com/agsoto).
- Added adjustable backdrop blur strength for Acrylic and Wallpaper modes and improved blur performance. Credits to [agsoto](https://github.com/agsoto).
- Synchronized backdrop and preview reveal for delayed openings and touchpad gestures while keeping zero-delay keyboard previews immediate. Credits to [agsoto](https://github.com/agsoto).
- Made Win+Alt+Tab temporarily toggle virtual desktop scope when per-monitor filtering is disabled.
- Added an option for quick Alt+Tab to switch across desktops and monitors while held Alt+Tab respects the configured filters.
- Added optional per-desktop application grouping that updates when windows move between virtual desktops.
- Added configurable keyboard dwell to automatically expand application groups.
- Added a Back entry with a dedicated arrow icon that supports keyboard dwell, Enter, Space and mouse clicks to return to the application list.
- Fixed premature group expansion and unintended re-expansion after returning to the application list.
- Fixed clicking the Dock central preview while Back is selected dismissing the switcher instead of returning to the application list.
- Fixed the original window losing focus after dismissing the switcher with Esc.
- Fixed the Windhawk initialization popup appearing after changing mod settings on Windhawk 2.0.
- Improved tool-process handover reliability during mod updates and recompilation.

## 3.0 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/86fb8af08922a4c90d9b847751f0fb63f9bed7b4/mods/simple-window-switcher.wh.cpp))

Version 3.0 (from 2.1). The mod is renamed to WindowSwitcher++.

**New features**
- Layout selector with three layouts: Default, Badge (macOS-style, replaces the old Badge toggle) and Dock.
- Dock layout: application-icon strip with an optional central live preview, configurable icon size, spacing, placement, padding, close-button and group-indicator positions, and an optional paged grid view with opt-in centering of partial rows. Grid view by @Asteski.
- Animations for entrance, exit, selection, hover and overflow scrolling, following Windows' animation setting.
- Precision-touchpad gestures: three-finger invocation and navigation, optional upward sticky mode, tap to select, group drill-in/out, and two-finger tap to close the selected entry.
- Optional full-screen backdrop blur from a desktop snapshot or the wallpaper.
- Optional Desktop item with a live desktop preview.
- Custom Header rules can match window titles as well as programs (by executable name, full path or file description), with separate light and dark theme icons. Web apps installed from Edge or Chrome get their own group, name and icon instead of joining the browser. By @Asteski. Path and description matching by @coxymla.
- Rapid switching, drag-to-cancel, Xbox Mode exclusion, minimized-window indicator styles, and more appearance options (padding, icon sizes, hover effects, borders, close buttons, corner radii) with Windows 10/11 defaults.
- Corners use the published radius and per-corner properties from the Custom Window Corner Radius mod on regular and portable Windhawk installs, including zero radii. Older builds that lack the properties retain the settings fallback.
- Live thumbnails have real, smooth rounded corners on every background material on Windows 11.
- The switcher, thumbnail, task border, close button, group indicator, and badge icon background support custom uniform and per-corner radii. The close button has its own settings.
- Mica Alt background material (Windows 11 22H2 and newer).
- Material Tuning on Windows 11: tint color, tint opacity and luminosity opacity for Mica, Mica Alt and Acrylic, set per color scheme. 

**Improvements**
- Rounded live thumbnails over Acrylic and rounded Acrylic backdrops on Windows 10 x64 build 19044.
- Sharper live Desktop thumbnails on Windows 11.
- Alt+Backtick same-app cycling expands the current application's group.
- Always-on-Top and recent-use ordering stay accurate when shell activation notifications are missed.
- Closing a window waits for it to actually close: entries that show a save prompt stay, a cancelled prompt is not closed again, and in sticky mode a separate prompt dialog is brought forward.
- Faster, more reliable minimized-window restore and activation, including elevated windows.
- Confirmed selections use Windows Animations for switching and minimized-window restoration when its restore protocol is available.
- Added Genie restore support for WinMac Dock 1.1.0 with a compatible MacOS Minimize Animation build. The Dock capability check and target-window restore command were adapted from [Asteski](https://github.com/Asteski)'s contribution. Windows Animations retains priority when available.
- Live list updates while the switcher is open, and lower idle overhead (window events are watched only while needed).
- Dock layout: the switcher keeps one size while navigating; each preview is fitted and centered inside a fixed preview box sized from the preview height and the monitor's shape.
- Up/Down and touchpad up/down navigation keep their column across rows of different sizes and when the view scrolls.
- New Layout Resize Animation toggle: layout resizes (group expand, window close, Dock navigation) no longer animate when the other animation toggles are off.
- The material drawn by the switcher for custom corner radii now matches Windows' own Mica and Acrylic exactly.
- Readme rewritten, with screenshots for every layout.
- Mod doesn't require an explorer restart to apply changes anymore to switch between the custom and native switcher seamlessly.

**Fixes**
- A sticky three-finger tap works after a keyboard Alt+Tab session.
- Alt+Backtick passes through correctly when Xbox Mode exclusion applies.
- Explorer owns all six Tab shortcuts, which prevents the mod from competing with native shortcut registration.
- Keyboard shortcuts dismiss Windows 11 Notification Center when opening the switcher. Alt+Tab from the desktop starts on the expected entry.
- Sticky keyboard sessions take focus after the modifiers are released, so Escape and selection keys reach the switcher.
- Alt+Tab stays with Windows while native Task View owns focus.
- Fixed legacy masked app icons losing black or colored pixels on light, transparent, and native backdrop surfaces.
- Keyboard shortcuts now dismiss Windows 10 Action Center when opening the switcher.
- Alt+F4 no longer closes the switcher itself.
- UK keyboard layouts: Alt+Backtick also works with the `VK_OEM_8` key. Credit: @AromaKitsune.
- Optional shortcut conflicts no longer disable the normal Alt+Tab shortcut.
- Fixed minimized-preview sizing, UWP icons and thumbnails, constant relayout with UWP apps, high-DPI icon positions and the Mica-to-Acrylic fallback.
- Fixed a crash when a backdrop surface could not be prepared; the switcher no longer appears in its own backdrop.
- Custom corner radii (and Rounded or Rounded small when the Custom Window Corner Radius mod changes the Windows radius) keep Mica and Acrylic instead of turning gray. Reported and tested by @radioactive-exe.
- Element corners can follow the switcher, be squared, or use their own custom radii. Rounded presets now use the full configured radius.
- Thumbnail corner cutouts in the selected item match the highlight instead of showing light corners.
- Background apps that Windows starts ahead of time (such as Settings) no longer appear in the switcher.
- Touchpad and keyboard sessions used together, Start/Search flyouts, and lost touchpad input no longer cause wrong or stuck selections.
- Touchpad two-finger scrolling works anywhere on screen while scroll activation is on, instead of scrolling the app behind the switcher. Wheel input with no assigned action still reaches the window under the pointer.
- Fixed an icon handle leak in Explorer for programs without their own icon.
- Alt+Esc now dismisses the switcher (also inside a group and during the show delay) and returns focus to the original window.
- The switcher no longer goes missing after a recompile or update.
- Large position margins, paddings or badge offsets no longer push the switcher off the screen.
- Programs with a blank file description show their exe name instead of an empty name.
- Logging is limited to failures.

## 2.1 ([Aug 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/524f3dd8faa26727a0e788c82ed797a7eb2daa44/mods/simple-window-switcher.wh.cpp))

### Fixes
- Fixed an issue where the alt-tab interface flashed at the top-left of the screen on launch for single-monitor setups by utilizing absolute negative off-screen coordinates
- Fixed an issue where child popup windows or dialogs overshadowed their root parent windows in the switcher by correctly prioritizing `GW_OWNER`
- Fixed the "Scroll Pages" layout engine wrapping issue to ensure strictly computed page boundaries and alignments without incorrectly pulling from the start of the list
- Fixed the layout and spacing of overflow indicators so they no longer stick flush against the absolute screen edges
- Fixed corner scaling to properly support custom, rounded, or default corner preferences in the switcher background (Credits to @bropines)
- Fixed mirror switcher cleanup to prevent resource leaks and overlap bugs on multi-monitor setups (Credits to @bropines)
- Fixed an issue where only File Explorer tabs would close instead of the entire window by safely utilizing native `SC_CLOSE` commands (Credits to @bropines)

### Updates
- Updated the title fetching logic to prioritize native `GetWindowTextW` fallback for better title extraction and consistency
- Updated the static `...` overflow indicator into dynamic directional chevrons (`▲`, `▼`, `◀`, `▶`) depending on the layout orientation
- Updated keyboard shortcut handling to natively support `Ctrl+W` and `Del` for closing the selected window
- Updated default value for `Virutal Desktop Behavior` to show windows from all virtual displays

### Additions
- Added a new setting `sortMinimizedWindowsToEnd` to prevent game windows that minimize on focus loss from being incorrectly sorted to the end of the list (Credits to @bropines)
- Added `Alt+Backtick` shortcut support with a configurable setting to cycle backwards or filter exclusively to windows of the same active application
- Added a "Show close button" (`showCloseButton`) setting toggle under Appearance -> Thumbnails to easily hide the X button
- Added advanced scroll wheel customization options (Scroll Wheel Action & Secondary Modifiers) to allow seamless toggle between selection scrolling and full-page scrolling

## 2.0 ([Jun 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e5909b71ad7f7fa9b7abdafe7c1008f801efed41/mods/simple-window-switcher.wh.cpp))

### Fixes
- Fixed centering for elements. Now elements like Title and Label are correctly centered when DWM Thumbnails is disabled
- Fixed UWP Icons display for Windows 10 and older builds (Credits to @Asteski)
- Fixed Background Opacity fallback issue where setting it to 0 or above 100 falls back to 90. Now they follow the range correctly
- Fixed layout issues for icon-only setup
- Fixed scroll navigation issue where it doesn't navigate when the cursor is out of the alt tab menu
- Fixed an issue where special apps that uses overlays like Raycast, WindowSill etc were caught in the alt tab menu. 
- Fixed an issue with vertical alignment configuration where wide thumbnails "cut-through" the space. 
- Fixed an edge case with `Display Windows Only From the Monitor Containing the Cursor` option (Credits to @zhilemann)
- Fixed minor thumbnail issues. Now it correctly follows the DWM state for the windows
- Fixed row width to correctly follow the layout (Credits to @Asteski)
- Fixed Mica theme multi-monitor bug

### Updates
- Updated Explorer Restart Prompt logic using a new mutex check
- Updated Settings Layout to be more structured
- Updated Switcher Display options into a drop-down menu
- Updated Icons Size configuration, has four options: (Credits to @Asteski)
  - Small
  - Medium
  - Large
  - Extra Large
- Update Theme Mode Settings to allow a modular configuration separate for both light and dark modes
- Updated close button glyph to stay in static color (Credits to @Asteski)

### Additions
- Added new options: 
  - Show Title 
  - Show Label 
  - Reverse Scroll Direction
  - Switcher Background Color
- Added Virtual Desktop Support
- Added Font Customizations
- Added four new features (Credits to @Asteski) 
  - Thumbnail Position
  - Thumbnail Alignment
  - Task Highlight Style
  - Thumbnails to Task Width
  - Grouping Applications
- Added a new theme: Mica (Only Supported for Windows 11)
- Added Exclude Windows support
- Added Custom Border Radius support
- Added Switcher Positioning support
- Added Automatic Icon Size depending on the switcher dimensions (Credits to @Asteski)
- Added middle-mouse button task close (Credits to @Asteski)
- Added a new layout: Bagde, inspired from macOS with a set of customization options
- Added Grouper Window Indicator to show the number of windows of the related process
- Added Thumbnail Shadow Support (Credits to @Asteski)

## 1.1 ([May 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/666743da4e145c838ffbbf89db8f15aa8c7915da/mods/simple-window-switcher.wh.cpp))

- Refactor Explorer Restart Prompt logic
- Fixed an issue where the Show Delay setting is broken, [as it just freezes the switcher thread and blocks the message loop](https://github.com/Louis047/windhawk-mods/blob/c0b6582ad2161f8406e294b2a74639851923cfac/mods/simple-window-switcher.wh.cpp#L1510) Fix by [@zhilemann](https://github.com/zhilemann)

## 1.0 ([May 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2da6ee87b56eb42c1802b43f0c201e5e5d3149aa/mods/simple-window-switcher.wh.cpp))

Initial release.

## 1.4.0 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/18157423b94ee5843401bbf191657e6e3815d7c2/mods/overhaulded-alt-tab.wh.cpp))

### New: Grid layout
* Choose between **Carousel** and **Grid** from the new *Selector style* setting.
* The Grid panel fits its content: arranged automatically in up to 6 columns, leaving the desktop visible around it.
* A selection frame animates between cards instead of enlarging them.
* Hovering a card with the mouse selects it, and the up/down arrows move between rows.
* When a window closes, its card fades out and the others rearrange.
* Card size and spacing are configurable.

### Removed
* The Fullscreen background mode. Anyone who had it selected gets Frosted Glass.

### Visual changes
* New soft, blurred card shadows. The striped shadow seen during animations is gone.
* The Carousel is smaller (89% of its previous size) and shows up to 5 cards instead of 7.
* New Frosted Glass defaults: blur 10, tint opacity 35 and corner radius 28.

### Performance
* Shadows are generated once and reused.
* The interface is presented through DirectComposition, without copying each frame back to system memory.
* The frame rate and visual effects adapt when the system is under load.
* DWM preview updates are spread across frames.

### Other improvements
* Holding Tab repeats at the pace of the animation.
* Slightly longer card navigation animation.
* Settings that don’t apply to the selected layout are hidden (Windhawk 2.0).
* Performance summaries (`[PERF]`) are written to the mod log.

## 1.3.3 ([Dec 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1ed1b32f415f728138c6a77c4eb0ccf747f0de79/mods/overhaulded-alt-tab.wh.cpp))

## Added

### Frosted Glass

- Introduced a new native Frosted Glass background mode.
- Implemented live desktop backdrop rendering using Windows Composition.
- Added GPU-accelerated Gaussian blur.
- Added customizable blur intensity.
- Added configurable background tint and opacity.
- Added independent corner radius for the background surface.
- Backdrop rendering supports live window content, including video surfaces.
- Background geometry now follows the selector's animated transformations.
- Added dedicated settings for Frosted Glass and DWM backgrounds.
- Added a dedicated asynchronous restoration mechanism for minimized windows.
- Added a fallback activation path for elevated applications when standard restoration requests are blocked by UIPI.
- Added temporary DWM transition suppression during window restoration and selection transitions.
- Added activation retry handling and restoration timeout management.

## Improved

- Improved the selected-window expansion transition.
- Improved coordination between selector animations and native DWM transitions.
- Improved handling of minimized windows during selection.
- Improved restoration and foreground activation synchronization.
- Improved selector positioning according to the target monitor's work area.
- Improved monitor-aware UI scaling.
- Improved selector geometry synchronization.
- Reorganized card navigation settings into their own section.
- Separated card navigation animation from background and selector opening/closing animations.
- Preserved independent motion styles and speed controls.
- Improved the internal synchronization of animated scene elements.
- Introduced a dedicated Frosted Glass backdrop host.
- Added Windows Composition integration.
- Improved background resource initialization and cleanup.
- Updated required compiler dependencies.
- Refined persistent selector and background lifecycle management.

## Removed

- Removed the previous Grid layout option.
- Removed the Experimental Settings section.
- Removed the experimental Pattern Waves background system and its associated configuration.

## Technical

- Expanded integration with Windows.UI.Composition and Windows Runtime APIs.
- Added additional Windows libraries for composition and desktop integration.
- Improved resource management for background rendering and selector shutdown.

## 1.3.2 ([Nov 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/465432f8048ba7d081947718b405b51f479e98f3/mods/overhaulded-alt-tab.wh.cpp))

## Added

* Arrange open windows in an adaptive grid instead of the traditional horizontal carousel.
* Automatically organizes cards into balanced rows, using up to four columns when space allows.
* Grid: Navigate between cards using the arrow keys, with smooth selection animations.
* Smooth scrolling with indicators when additional rows are available.
* Added System, Dark and Light themes. System automatically follows the Windows app theme.

## Improved

* Window management:
* Added smooth card repositioning when the window list or layout changes.
* Improved selected-card scaling and visual transitions.
* Refined the shared transparent background surface.
* Improved the restoration of minimized windows when activating them.
* Improved screen-coordinate handling for mouse interactions.

## Other changes

- Added additional activation diagnostics.
- Improved timer error handling and logging.
- Updated settings and documentation.
- Added the required Windows system library dependency.

## 1.3.1 ([Nov 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5b1d0cdb276170cb6da30d20e314813571cd9b5a/mods/overhaulded-alt-tab.wh.cpp))

### Added
* Added configurable card motion speed (100% by default).
* Added independent animation controls for navigation and selector transitions.
* Added a toggle for the background mouse spotlight.
* Added Dots and Squares shapes to Pattern Waves.
* Added Fullscreen background

### Changed
* Refined carousel motion styles: Smooth, Linear, and Bouncy.
* Improved card transitions, animation timing, and synchronization with background effects.
* Adjusted Pattern Waves animation speed and reorganized animation settings.
* Made card visibility fully automatic, replacing the Visible Cards and Single Window Card settings.
* Optimized card layouts based on window count, displaying up to five cards in the carousel.

## 1.3.0 ([Oct 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/190eebae832796ad8fc34dbe0930dfb398ccf5b8/mods/overhaulded-alt-tab.wh.cpp))

* Added a new DWM transparent background system with configurable color and opacity.
* Added experimental **Pattern Waves** background with cursor interaction.
* Added experimental **Window Expand* animation on selected window.
* Added UI scaling from 50% to 125%.
* Added customizable card colors.
* Improved Alt+Tab and AltGr input handling.
* Improved animation smoothness using hardware-accelerated Direct2D rendering.

### Changed
* Replaced the old CPU-based desktop blur with the new DWM background system.
* Improved DWM thumbnail management and rendering efficiency.
* Refined opening, closing, and carousel animations.
* Reorganized settings into clearer categories.
* Improved background rendering performance on older hardware.

### Fixed
* Fixed unnecessary DWM thumbnail updates.
* Fixed animation and clipping inconsistencies.
* Improved hook initialization and input reliability.

### Note
* Pattern Waves is experimental and may require additional system resources.

## 1.2.1 ([Oct 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/44918b3fcd5111318f1ebf7d663b788826688f95/mods/overhaulded-alt-tab.wh.cpp))

Initial release.

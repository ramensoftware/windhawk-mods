## 3.5.7 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7a957fe83270d0c0ee2a81453356780c95c8562c/mods/mouse-trail.wh.cpp))

- Change: Migrated configuration settings to Windhawk 2.0 (breaking): all 185 settings are reorganized into collapsible nested groups (12 top-level groups, 33 sub-groups) with new hierarchical keys, 2.0 sliders, color picker, conditional visibility and hotkey controls. Saved values under the old keys are reset to defaults (Hotkeys and Debug keep their keys).
- Add: Hotkey toggle for click effects (ripple + starburst), recorded with the Windhawk 2.0 hotkey control; legacy key names and modifier combo remain supported.
- Add: Refresh-rate independent physics using a fixed 60 Hz timestep split into substeps, so particle speed, damping, rotation and spring behavior match at 30/60/144/240 Hz.
- Change: Particle collisions are fixed and use a uniform grid from 150 particles upward, and the Coulomb force uses its own coarse grid instead of O(n²).
- Change: Idle efficiency improvements: fully idle frames skip rendering (including Desktop Only), idle wait backs off up to 50 ms (16 ms while click effects are active), the background color sampler wakes less often, and the swap-chain render target view is cached.
- Change: Cursor Extract / Cursor Mix now apply capture exclusion (WDA_EXCLUDEFROMCAPTURE) on startup as well as on settings changes; the color mode description notes that the trail is excluded from screenshots and recordings.
- Fix: Click effects could remain visible after the mouse stopped (native render path never marked the frame dirty, plus idle fast-path cases for click effects, vortex fade-out and overlay hiding).
- Fix: Holding a hotkey down toggled the action repeatedly; each press now toggles once until release. Hotkey badge values like `ctrl+8` / `ctrl+9` now map to virtual-key codes, and bare multi-digit badges ignore the legacy modifier.
- Fix: Bloom downsample viewport, unsigned time underflow in ripples/sparks, music smoothing double normalization, HDR and FFT hot-reload, particle interpolation midpoint, Alt+Shift hotkey fallback, and music capture thread races/shutdown safety. User-provided time/date tag formats are sanitized before reaching `wcsftime`.
- Fix: Music capture start/stop and COM ownership now happen on the render thread; shutdown no longer calls `TerminateThread` on the render thread, and overlay shutdown posts `WM_QUIT` to the thread instead of the window.
- Change: String settings are read through `WindhawkUtils::StringSetting`, and the tool-mod launcher matches the wiki snippet (designated `STARTUPINFO` initializer).

## 3.4.5.9 ([Nov 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5dd4e2c3ce42ed1ae7064effebeda1b2a05c8487/mods/mouse-trail.wh.cpp))

- Add：Desktop-only drawing mode, which draws the trail only while the desktop has focus, with three layering options — hide and clear (default), keep drawing above windows, or drop behind windows so they occlude the trail
- Add：Foreground state is now tracked with a WinEvent hook (`EVENT_SYSTEM_FOREGROUND`) instead of polling, with automatic 40 ms polling fallback when the hook cannot be installed
- Change：Unified the duplicated settings parsing into a single string-enum reader and shared clamp helpers
- Change：Deduplicated desktop/shell window detection and overlay show/hide handling into single helpers
- Change：Removed dead code and write-only state left behind by earlier cleanups, which also cut the mod from 801 KB to 620 KB
- Fix：Idle overhead and possible stutter caused by redundant per-frame polling and leftover bookkeeping

## 3.4.5.3 ([Oct 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8630d6bf9b605f1cd3dff532975d62a8deeec28f/mods/mouse-trail.wh.cpp))

- Add：4 new color modes with optimizations to existing modes
- Add：3 new trail shape types
- Add：More click feedback effects
- Change：Refactored API abstraction layer for D3D11/D2D fallback, reduced maintenance cost
- Change：Improved particle cursor attraction — particles now follow the trail path toward the cursor
- Change：Improved physics clustering behavior
- Change：Improved performance mode visibility
- Fix：Color overflow issue
- Fix：Trail delay offset error
- Fix：Bezier smoothing not taking effect

## 3.4.4.0 ([Sep 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bfcbf010b49005e0b230d4dee351ccc4975d1143/mods/mouse-trail.wh.cpp))

- Change：Reorganized settings into collapsible groups (will reset to defaults)
- Fix：10 shader issues
- Fix：Particle mode accidentally spawning particles due to aggressive compensation mechanism
- Change：Improved debug rendering
- Change：Improved vortex generation, merging, and spawning frequency around cursor

## 3.4.2.2 ([Sep 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/78e72a6fb982d2956daee2c013a1b355854ef9a1/mods/mouse-trail.wh.cpp))

- Add：Frame sync toggle for tear-free presentation
- Add：Trail stroke with configurable width
- Add：Particle stroke with configurable width, alpha and color
- Add：Device loss recovery (GPU TDR, driver update, sleep/resume)
- Add：Global hotkeys for trail, particles and master toggle
- Fix：Overlay window z-order after system restart
- Fix：Settings hot-reload callback registration

## 3.4.1 ([Sep 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/661af3e4a08ace7fd48652ca56e1a7d7df712da4/mods/mouse-trail.wh.cpp))

Initial release.

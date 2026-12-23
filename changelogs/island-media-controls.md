## 1.0.50 ([Dec 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1fbedb9379a4009319b22ee059a92db2a412608f/mods/island-media-controls.wh.cpp))

* Right-click the island to block or allow media sources without stopping playback. Click outside to save or press Esc to cancel.
* Choose separate island and expanded player materials, adjust Acrylic blur and customize playback, pointer and expansion lighting.
* Scroll overflowing titles and use artwork clicks to bring the playing app forward, minimize it or restore it.
* Improve play/pause feedback during rapid clicks and delayed playback updates.
* Group settings by function and put release highlights and a lighter preview gallery at the top of the details page.

## 1.0.15 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3d7d6a6ca2283485f39fa3a917046c239ef1edd9/mods/island-media-controls.wh.cpp))

- Add an Acrylic live desktop blur slider. Its default preserves the original blur; static and fallback capture use a fixed blur.
- Keep full Liquid Glass refraction and RGB dispersion.
- Attach the thumbnail to the taskbar layout, improve fullscreen suppression, and leave neighboring tray icons clickable during Side Expansion.
- Prewarm the player window and allow opening while artwork or the glass texture is being prepared.
- Put the Compact cover wash on the outer background, strengthen its center, and composite the fixed dark mask before blurring.
- Share Fullsize continuous corners with the Compact card and start the artwork glow fade after expansion settles.
- The Fullsize playback card no longer has its own album-color wash. Its projected tint is now neutral gray. Experimental Liquid Glass buttons retain their artwork tint.

## 1.0.0 ([Oct 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1aece9a6cf5c3aea1d4fa1081d7b0bedbd1364e4/mods/island-media-controls.wh.cpp))

- Improve Windows 11 taskbar placement, including top and vertical taskbars, and add an optional disc-style main island.
- Redesign the Compact layout and refine Side expansion positioning, reveal direction, and control alignment.
- Add Transparent and Transparent borderless materials, and refine Mica-like, Acrylic, and Liquid Glass lighting, blur, tint, and light/dark presentation.
- Expand button styles, use Solid material by default, and offer an optional experimental glass button style.
- Refine opening, closing, interrupted transitions, hover/press feedback, seeking, progress lighting, and track-change transitions.
- Fix delayed media refresh, title/artist clipping, collapse artifacts, and clicks on other tray items while the expanded player is open.
- Simplify the settings interface with contextual layout/material options for Windhawk 2.0.
- Refresh the mod description with layout animations and consistent material previews.

- Harden unload cleanup for clips, layout handlers, async waits, cached XAML resources, and independent animations.
- Move steady glow/disc animation off the taskbar rendering callback; reduce idle layout/media work and remove the global low-level mouse hook.
- Fix grouped integer settings on older Windhawk versions and clarify experimental labels and the NetEase compatibility note.

- Detect taskbar XAML island replacement even when media stays unchanged; correct independent disc rotation and settled side-glow animation ownership/restart.
- Remove obsolete hook/glow code and unused hidden progress-glow textures.

## 0.10.55 ([Sep 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/34c05c49402b8bc15fd2bc7241fd1231f0f6435c/mods/island-media-controls.wh.cpp))

- Adds the new unified display mode setting for fullsize, compact, and side expansion layouts.
- Refreshes the preview gallery with dark, light, compact, and fullsize layout previews.
- Reorganizes settings so core mode/material/position/artwork controls are easier to find.
- Keeps the elastic animation effect enabled by default while exposing it as a clearer toggle.
- Preserves legacy setting fallback for existing users.

## 0.9.211 ([Jul 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/427a0adad1078cb37b0f397ce82f77b39ed9bd3b/mods/island-media-controls.wh.cpp))

- Add a compact expanded layout that places the album cover beside the title and artist, reducing pointer travel to the playback controls.
- Add taskbar-position awareness, including support for Taskbar on top for Windows 11: the popup direction, component layout, and album wash adapt to the taskbar position.
- Refine expand and collapse animations so the compact island, artwork, progress bar, playback controls, text, corner radius, and live backdrop morph more cohesively.
- Restore display-refresh-rate-synchronized live blur without the temporary 60 FPS animation cap or 15 FPS settled-state cap.
- Optimize Acrylic and Liquid Glass with WGC dirty-region rendering, Direct2D effect-graph composition, cached GPU resources, and fewer full-size intermediate render passes.
- Serialize WGC frame rendering, DirectComposition updates, and live-blur render snapshots under the overlay mutex to avoid free-threaded capture races with UI-thread animation and settings updates.
- Improve Acrylic and Liquid Glass interaction stability, reducing flicker, self-sampling, invisible overlay hit-test issues, and repeated-toggle stalls.
- Refine the Liquid Glass edge refraction and strengthen the light-mode backdrop and playback-control tint for clearer surface shape.
- Increase the playback-control album-wash layer opacity so the control card reads as more strongly blurred.
- Improve light-mode visibility by keeping the album-art wash enabled for Liquid Glass.
- Remove obsolete CPU WGC presentation, native-blur handoff, diagnostic, and unused animation helper paths while preserving the recording-mode static blur fallback.
- Update the default settings to the currently tuned setup while keeping browser thumbnails as the default artwork mode.
- Refresh the README and What's new sections to focus on user-facing features.
- Use SetWindowSubclass/RemoveWindowSubclass for safe popup XAML child cleanup.

## 0.9.146 ([Jul 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a9b7eaed62566ac6fbe2fe5ea8371af1f475cced/mods/island-media-controls.wh.cpp))

### Materials and defaults

- Changed the default material for new installs from Mica-like to Acrylic.
- Added a one-time migration for users who still had the old Mica-like default.
- Restored Mica-like as a normal explicit choice after migration.
- Fixed the light-mode Mica-like expanded background becoming almost pure white from a duplicated tint layer.
- Kept compact and expanded material colors consistent across light and dark themes.

### Liquid Glass and Acrylic rendering

- Added the Liquid Glass material option.
- Added GPU displacement-map refraction with a rounded-rectangle SDF so edge and corner refraction follows the component shape.
- Added a narrow high-index rim and a wider, smooth interior falloff into the center.
- Increased sampling quality and removed the earlier tiled/nine-slice appearance.
- Added theme-aware edge highlights, reduced dark-mode tint, and independently tuned blur for the main surface and playback card.
- Applied matching material treatment to the expanded playback controls.
- Retained the live WGC/D3D/D2D Acrylic backdrop and fallback blur handoff.

### Recording support

- Added an optional screen-capture setting for the expanded popup.
- Added a capturable static blurred backdrop for Acrylic and Liquid Glass recording.
- Avoided recursive self-capture while keeping the blur layer visible to recorders.
- Added dark/light Mica-like, Acrylic, and Liquid Glass screenshots to the mod details page.

### Media transitions and presentation

- Added smoother directional title and artist transitions.
- Added edge-aware fading that appears as text moves beneath the artwork or popup boundary.
- Reversed expanded transition direction when navigating to the previous track.
- Removed transition-end flicker, persistent fade overlays, black blocks, and abrupt clipping.
- Improved compact and expanded text clipping consistency.

### Media and browser session handling

- Improved browser/live-media artwork identity tracking.
- Prevented stale thumbnails from leaking between browser sessions.
- Added bounded waits around media properties, thumbnail reads, transport commands, and manager requests.
- Kept event-driven GSMTC refreshes with a low-frequency provider compatibility fallback.
- Preserved Apple Music seeking and transport-control compatibility.

### Lifecycle and unload safety

- Released GSMTC manager references before uninitializing the WinRT apartment.
- Explicitly released WGC D3D/DXGI/D2D and WinRT capture resources before DLL unload.
- Added lifecycle guards around injection, callbacks, settings changes, and teardown.
- Avoided indefinite unload joins and lost media-thread wakeups.
- Improved recompilation and reload behavior so Explorer no longer needs to be restarted after each build.

### Threading, performance, and DPI review fixes

- Removed the dead WGC availability macro and unreachable stub implementation.
- Moved overlay window presentation to its owning UI thread through an asynchronous latest-frame queue.
- Kept cross-thread WGC rendering under its resource mutex without holding that lock across `UpdateLayeredWindow`, `ShowWindow`, or capture-affinity calls.
- Replaced the permanent per-frame taskbar layout monitor with a 600 ms Win32 timer.
- Created the popup on the taskbar monitor before initializing XAML and added `WM_DPICHANGED` handling for mixed-DPI multi-monitor setups.
- Switched the D2D factory to multi-threaded mode.
- Allocated the readback buffer before mapping the staging texture and explicitly closed consumed WGC frames.
- Removed the duplicate Windows.Foundation include and the dead popup controls scale state.

### Details page

- Added a top-level What's new section.
- Added a three-material dark/light comparison table.
- Preserved the original overview, animated previews, and feature list.

## 0.9.27 ([Jul 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/1f7614c178f23c0662bc8f677207cb9998bb9340/mods/island-media-controls.wh.cpp))

Initial release.

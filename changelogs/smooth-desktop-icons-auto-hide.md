## 0.16.0 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/504c3238f73f157fdc685d7dafe140bac4009140/mods/smooth-desktop-icons-auto-hide.wh.cpp))

* Make Ripple the default effect while preserving existing saved settings and the Fade option.
* Add optional native icon drag-stack and desktop sorting animations, including quick drags and drags starting while the desktop is unfocused.
* Preserve selected icons, native drop-target feedback, DirectWrite labels and custom selection rendering during drag animations.
* Preserve manually arranged icon positions and gaps during Refresh, including early F5 after sorting.
* Route the Desktop-root F5 accelerator through the same guarded Refresh transaction; retire canceled sort scenes after a successful native atlas upload and protect deferred requests from reentrant replacement.
* Recover the selected animation after transient renderer/capture failures.
* Remove temporary Refresh tracing and keep test-only fault injection out of the ordinary build.

* Wait for active native calls before unloading and release desktop COM/composition resources on their owner thread.
* Capture native selection rendering without runtime theme-hook reordering or dependencies on another mod's private window class.
* Bound Refresh menu probes, preserve pending Refresh requests after input, and handle swapped mouse buttons and fresh-press reentry safely.
* Add an independent option for Explorer's native Refresh layout while preserving existing saved settings.

![Drag-stack animation](https://raw.githubusercontent.com/HeyOkay/SmoothDesktopAutoHide/268b34cd51db8678c7a801d44c8436ef77455f79/assets/drag-stack-demo.gif)

[View the animated GIF](https://raw.githubusercontent.com/HeyOkay/SmoothDesktopAutoHide/268b34cd51db8678c7a801d44c8436ef77455f79/assets/drag-stack-demo.gif)

## 0.15.0 ([Dec 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0051dffd4b2eeb38ade72f672f7c3845d0936eca/mods/smooth-desktop-icons-auto-hide.wh.cpp))

* Move Fade and optional Ripple to retained DirectComposition content; keep Fade as the default.
* Add per-icon Ripple with wave delay, icon scaling, unscaled labels and continuous reversals.
* Add single/double left-click reveal and a separate reveal toggle for Win+D, Show desktop and minimizing the last window.
* Keep the selection frame visible with shown or hidden icons, without selecting invisible files.
* Preserve cached icons through redraw-disabled batches and upload the same dirty region that was painted.
* Capture only transparent icon content, excluding parent wallpaper and cached native double-buffer backgrounds.
* Remove automatic replacement animations and software rendering: unavailable effects switch visibility immediately.
* Cancel native marquee tracking on teardown and keep a completed drag out of double-click detection.
* Add an animated Ripple GIF from two opposite corners and retain the earlier Fade/drag GIF.

## 0.14.2 ([Oct 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/710c26f9daae0dfec9e4d33374c67f9fd2a158f7/mods/smooth-desktop-icons-auto-hide.wh.cpp))

Initial release.

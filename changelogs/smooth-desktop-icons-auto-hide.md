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

## 1.3.0 ([Jan 1, 2027](https://github.com/ramensoftware/windhawk-mods/blob/4bf28b735f065129358ed67ecc97dc0215429012/mods/quick-settings-media-progress-bar.wh.cpp))

* Fixed clicking on the progress bar, which did nothing. Only dragging the thumb worked. ([#9139](https://github.com/ramensoftware/windhawk-mods/issues/9139))
* Fixed the progress bar sometimes getting stuck after sign-in or when the video changes, until playback was paused and resumed.
* Fixed the timestamps sometimes freezing while the progress bar kept moving.
* The position now follows the playback speed.
* Fixed the mouse wheel skipping several times per notch with some mice.
* The thumb now stays in place after a seek while the media app catches up, instead of jumping back and forth (e.g. in Spotify).
* Hold Shift while scrolling the mouse wheel to skip 30 seconds. The step has its own setting.
* Click the right timestamp to switch between total duration and remaining time.
* Added a list of excluded media apps, for which the progress bar is hidden.
* Improved reliability when the mod is disabled or its settings change.

## 1.2.12 ([Oct 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6aaef1a7d8436612c57fb02a2d06006b7988b00d/mods/quick-settings-media-progress-bar.wh.cpp))

Initial release.

## 1.0.11 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2da5ffd6635f1990073c3fe4500115af8f61c93a/mods/overhaulded-desktop-grid.wh.cpp))

### Fixed
* Desktop blur not showing on Windows 11 when the separate wallpaper layer
  (WorkerW) was missing. The mod now requests it and uses a layered host window.
* Blur fade-in could stop partway if the dragged icon stayed still.
* Blur kept graphics resources from the old device after a renderer restart.

### Added
* Darken On Grab option: briefly darkens the desktop before the blur
  appears. Off by default.

### Changed
* Picking up an icon no longer darkens the screen by default.
* Smoother fade-out on drop (300 ms, previously 220 ms), without darkening.
* The blur is now prepared before the first drag, avoiding the initial stutter.
* Blur resources stay loaded while the blur and grid are enabled
  (slightly higher memory use).

## 1.0.1 ([Dec 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3bdca6da2c2f6b4166868ec43a7eb06aa49c0328/mods/overhaulded-desktop-grid.wh.cpp))

## Added

* Optional desktop background blur while dragging icons and during icon settling, keeping desktop icons and labels clear
* Adjustable blur strength setting
* Smooth fade-out animation when cancelling an icon drag
* Option to turn the cancel animation on or off

Changed

* Renamed the project title in the description to Modern Desktop Environment Manage and added a link to the original repository
* Updated the description and license link

## 1.0.0 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8b882f0182cdc334148fd569e15e6c4548bfd121/mods/overhaulded-desktop-grid.wh.cpp))

Initial release.

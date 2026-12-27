## 1.3.0 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/085a531119ec1dc631f9b188da32b734e7e26610/mods/virtual-desktop-wallpaper-switch.wh.cpp))

* Pre-warm all virtual desktops ordered closest-first around the active desktop instead of only immediate neighbors so non-adjacent desktop jumps (e.g. Desktop 1 to Desktop 4) do not hit uncached desktops.
* Add read-only sequential OS file cache warm-up (`WarmFileIntoOsCache` and `WarmTranscodedWallpaperCache`) alongside `1024` px thumbnail pre-warming, and shorten pre-warm scheduling delays after assignments, hotkey cycles, and desktop switches.

## 1.2.0 ([Dec 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/17d7ab312d80d56d3f73864792ad13afa60b9836/mods/virtual-desktop-wallpaper-switch.wh.cpp))

* Add `cycleWallpaperHotkey` setting to cycle the active virtual desktop to the next unused wallpaper in the configured folder and preserve cycled selections across desktop position changes.
* Add `refreshWallpapersHotkey` setting to re-scan the folder, re-shuffle (when enabled), and re-apply wallpapers across all virtual desktops immediately.

## 1.1.0 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ed33b147a7e2ce9ec7b0cf05ec45fa71b5e4d881/mods/virtual-desktop-wallpaper-switch.wh.cpp))

* Pre-warm the Windows thumbnail cache (`IThumbnailCache`) on a dedicated below-normal background thread for adjacent left and right virtual desktops after switches and wallpaper assignments.
* Verify full-quality `WTS_INCACHEONLY` hits (`hr == S_OK && pBmp && !(outFlags & WTS_LOWQUALITY)`) before calling `WTS_EXTRACT`, log prewarm outcomes via `Wh_Log`, and document thumbnail cache persistence in the README.

## 1.0.1 ([Dec 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b8049b68297b41bedc635ec46c6b7fb562502339/mods/virtual-desktop-wallpaper-switch.wh.cpp))

* Fixed per-desktop overrides duplicating wallpapers assigned from the folder
* Fixed wallpaper assignments falling out of sync when virtual desktops are reordered or newly created
* Supported quoted file paths copied from Explorer

## 1.0.0 ([Dec 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3a786b0ef2449529eeac7d718f919d9566d25f51/mods/virtual-desktop-wallpaper-switch.wh.cpp))

Initial release.

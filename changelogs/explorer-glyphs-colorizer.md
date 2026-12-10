## 1.0.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ec4e794e80c5f1962e5573dae443c6f5799255c5/mods/explorer-glyphs-colorizer.wh.cpp))

### Changed
- Author's GitHub account renamed to DanIsOnGit.

### Fixed
- Strengthen synchronization between symbol hook setup and mod unload.
- Remove tracked sources and close tracking handles after their owning threads exit, reclaiming capacity during long Explorer sessions.
- Remove unnecessary WinRT apartment initialization from the accent watcher thread.

## 1.0 ([Sep 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/febdb36ac3071a5971518b2943614196937ed10b/mods/explorer-glyphs-colorizer.wh.cpp))

Initial release.

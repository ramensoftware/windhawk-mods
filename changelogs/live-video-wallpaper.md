## 1.2 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/74e59e47fe61560604f9c081ab075883a9df5a44/mods/live-video-wallpaper.wh.cpp))

* Fixed `Win+D` / Show Desktop & Windows 11 24H2+ `WorkerW` reparenting stability so playback does not freeze or disappear after showing the desktop.
* Added cold-boot desktop readiness checks, watchdog self-healing (`WTSRegisterSessionNotification`, `SetWinEventHook`, D3D device-loss & stalled loop recovery), D3D11 `VIDEO_SUPPORT` fallback, swap-chain rebuild on top-level to `WorkerW` transitions, and exponential backoff with auto-skip for failing video sources.
* Upgraded the `Ctrl+Alt+G` picker to support single files, multi-file selection (`Ctrl`/`Shift`), and entire folders (`Select This Folder`), with numbered playlist storage to preserve large selections across restarts.
* Added `Ctrl+Alt+Left` / `Ctrl+Alt+Right` wallpaper cycling and automatic playlist cycling options (on video end or timed interval, sequential or shuffle).
* Added an optional virtualized *"Set as live wallpaper"* context menu item in Windows Explorer (no persistent registry writes, supports separate folder-window Explorer processes).
* Reorganized mod settings into grouped sections (note: existing `videoPath` migrates automatically, while other options start at the new grouped defaults) and updated the mod README with new preview GIFs/screenshots.
* Optimized runtime CPU/memory/VRAM overhead and upgraded the `Ctrl+Alt+D` Performance Profiler HUD with EMA-smoothed timings and windowed FPS.

## 1.1.1 ([Sep 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/08d0121ef8c059403359260816a6cca7a4c84746/mods/live-video-wallpaper.wh.cpp))

Initial release.

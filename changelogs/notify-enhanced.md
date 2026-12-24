## 1.2.0 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/346828f0fe4b27b31dd5f64bc60c689117574197/mods/notify-enhanced.wh.cpp))

- Added **Display monitor** selector (`Primary`, `Cursor`, `Active window`, `Monitor 1–4`)
- Auto-expands card height for long / multi-line messages (`expandLongMessages`)
- Refined **Liquid Glass** optical refraction, chromatic edge dispersion, Fresnel highlights & drag-reactive press glow
- Symmetric GPU-composited **macOS drop** enter and retract animations
- Upgraded 96px app icon resolution with `NotifyIconSettings` registry lookup for system-tray & portable apps
- Four-layer native toast suppression (eliminates 1-frame flash & ghost hover hit-testing)
- Added optional **Allow screen recording & screenshots** toggle (off by default)
- Updated previews (expanded multi-line, compact single-line, compact full-screen) & simplified README

## 1.1.0 ([Dec 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f822eb1284a1895b50dcc9b7413b75e179788a3d/mods/notify-enhanced.wh.cpp))

- Added real-time optical Liquid Glass effect with live desktop refraction, subtle chromatic edge dispersion, and Fresnel specular highlights for both Floating pill and Attached notch shapes (with 0% idle CPU usage).
- Improved fluid spring animations with organic droplet-to-pill bounce, hover lift, tactile click squish + lens ripple, and smooth circular collapse without oval distortion.
- Fixed an issue where the native Windows toast banner could still appear alongside Notify Enhanced when Hide Windows toast banner was enabled (hooked DeferWindowPos/MoveWindow, handled SWP_NOMOVE|SWP_NOSIZE show calls, and added an explorer.exe WinEvent uncloak fail-safe).
- Made `$format: filePath` setting annotation compatible with Windhawk 1.x (`#! $format: filePath`).

## 1.0.0 ([Dec 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5e7dcdc529a0cbe9416460e1827060721889e0d6/mods/notify-enhanced.wh.cpp))

Initial release.

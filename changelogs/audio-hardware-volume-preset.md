## 1.8.0 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/52bd315ced99a70507c8171bf5c81f7e8b28c61d/mods/audio-hardware-volume-preset.wh.cpp))

* Added two new Mini-HUD notification themes (Midnight Blue and High Contrast) alongside Dark and Light using a unified HudThemePalette table.
* Updated bottom-corner Mini-HUD positioning (ComputeHudPos) so pills sit cleanly above the taskbar when it is shown and align flush to the screen corner when the taskbar is hidden (e.g. auto-hide slid down or hidden).
* Updated README documentation to cover the new Mini-HUD themes and shown/hidden taskbar corner alignment.

## 1.7.0 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a349a2e96730a91a437830952eafa9419066f81d/mods/audio-hardware-volume-preset.wh.cpp))

* Redesigned the Mini-HUD notification pill with a prominent volume percentage badge, level bar, and scenario colors (Green on connect, Red on disconnect, Amber on safety limit/ceiling clamps, Blue on blocked output switches).
* Added a FIFO toast queue inside `HudWndProc` so rapid events (such as a disconnect followed by a fallback default switch) each display cleanly instead of overwriting one another, and scoped `Connected` vs `Output switched` / `Startup` labels to the trigger source.
* Added playback device disconnect notifications with active-only endpoint tracking so turning Bluetooth off only notifies for devices that were actually connected.
* Improved Mini-HUD placement across all 4 screen corners using `ABM_GETTASKBARPOS`, `ABM_GETSTATE` (`ABS_AUTOHIDE`), and `Shell_TrayWnd` so bottom pills clear docked, auto-hide, or styled taskbars without shifting layouts where the taskbar is docked elsewhere.
* Grouped Mini-HUD controls into the **Mini-HUD Notification Pill** section (`miniHud.enabled`, `miniHud.theme`, `miniHud.durationMs`, `miniHud.corner`) right above **Custom Device Presets** and added Dark/Light theme selection. (Note: grouping replaces the old top-level `showHudToast` / `hudDurationMs` / `hudCorner` keys, so previously customized Mini-HUD preferences reset to defaults once on update.)
* Updated `hud-preview.png` and README documentation to match the redesigned pill UI and grouped settings.

## 1.6.0 ([Dec 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/655682f3705f0cf89ac29134d1bc7fee8c8c34dc/mods/audio-hardware-volume-preset.wh.cpp))

* Renamed mod to "Safe Audio & Headphone Volume Guard" with a concise single-line description and streamlined Quick Start / Problem Solver documentation with visual overview banner and catalog links.
* Added a toggleable Mini-HUD notification pill (`showHudToast`, `hudDurationMs`, `hudCorner`) using layered Win32/GDI+ rendering with automatic Windows Dark/Light theme detection.
* Added an optional real-time volume ceiling lock (`liveCeilingLock`) backed by `IAudioEndpointVolumeCallback` to keep manual volume changes below the configured Max Volume Safety Limit.
* Preserved preferred playback device tracking across temporary disconnects when preventing unwanted output switching, and simplified internal clamping helpers using `std::clamp`.

## 1.5.0 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7aa17f4dde88b6df914963a57e15ed16c0f46a0f/mods/audio-hardware-volume-preset.wh.cpp))

* Added Minimum Volume Safety Limit (%) setting to automatically boost quiet or Bluetooth audio devices up to a configurable floor on connect (kept at or below Max Volume Safety Limit).
* Enforced Minimum/Maximum safety-range clamping for unmatched devices even when "Apply to all devices by default" is disabled, preserving comfortable volumes inside the range.
* Added optional "Prevent auto-switching audio output" toggle (off by default) to keep your previously selected playback device active when newly plugged-in Type-C DAC, AUX, or Bluetooth devices connect.
* Expanded mod description metadata for clearer Windhawk search discovery and added repository homepage link.

## 1.4.0 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/52098f853b46d6f66318479c20c8a5770c840c8a/mods/audio-hardware-volume-preset.wh.cpp))

* Added one-click connected device detection with clipboard export of friendly names and suggested rule keywords.
* Renamed mod display title to Safe Device Volume Presets for clearer catalog identification.

## 1.3.0 ([Oct 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9ff243a5cae4724a61b55393e976db12d7bfdfd1/mods/audio-hardware-volume-preset.wh.cpp))

Initial release.

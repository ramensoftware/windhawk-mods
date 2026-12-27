## 1.2.6 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/94273278a2dd4d10fc028741ec5a39e951302d74/mods/taskbar-live-hud-radar.wh.cpp))

* The widget now stays visible while the Start menu or Search is open. The tool helper runs as `explorer.exe` and creates the HUD and graph windows in the `ZBID_IMMERSIVE_NOTIFICATION` z-band via `CreateWindowInBand`, falling back to a normal topmost window if that call is unavailable or refused.
* Start and Search are no longer mistaken for a fullscreen app, so the widget no longer hides when they open.
* Only the real shell `explorer.exe` launches the helper process. README documents the helper consequences: a second "Windows Explorer" entry in Task Manager, and other mods with `@include explorer.exe` loading into the helper on Windhawk 1.x.

## 1.2.5 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9e6f33da86bc812987e903bb06a5a7d68ca81d9a/mods/taskbar-live-hud-radar.wh.cpp))

* Added a "Network Speed Units" setting to switch between Mbps/Kbps (bits) and MB/s/KB/s (bytes).
* CPU/GPU temperatures can now be read from LibreHardwareMonitor's local web server (`/metrics`), restoring support for LHM 0.9.5+ where WMI output was removed. The fallback is opt-in and off by default; it can be enabled with the "Read Temperatures from LibreHardwareMonitor Web Server (Opt-in)" setting. Only `127.0.0.1` is contacted, and the port is configurable (default 8085).

## 1.2.4 ([Dec 11, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8c205d4ca4eacb1104ef1c02d1954d16125e2570/mods/taskbar-live-hud-radar.wh.cpp))

* Fixed the widget being pushed off-screen when a third-party taskbar widget (e.g. a media player) moves or hides the notification area: the HUD is now clamped to the taskbar's monitor.
* The system tray rectangle is now only used while it is visible and lies inside the taskbar; otherwise the widget falls back to a position anchored to the taskbar edge.
* Alt+drag now also moves the widget while the notification area is hidden.

## 1.2.3 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2608ba3f04cbe3fa9018db447326d98e23f43852/mods/taskbar-live-hud-radar.wh.cpp))

* Added the **Keep Widget Width Stationary** (`stationaryWidth`) option to lock the widget width to maximum value widths with evenly distributed spacing between metrics.
* Fixed Windows 11 corner rounding and border artifacts by disabling DWM rounding/border (`DWMWCP_DONOTROUND`, `DWMWA_COLOR_NONE`) and drawing the border inset cleanly via `AddRoundedRectF`.

## 1.2.2 ([Nov 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/93b59d196aea6422f64386cef985b4dd1d567d7e/mods/taskbar-live-hud-radar.wh.cpp))

* Added widget anchoring setting: dynamic (left of tray), fixed right edge, or fixed left edge.
* Added border thickness customization (0 to 5 px, setting to 0 disables border).
* Fixed GPU percentage color in automatic mode when idle (now uses normal text color instead of green).
* Updated author profile and repository links to @its-lemon.

## 1.2.1 ([Nov 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0000eec01a03da511c3f0e849f69495f9b8920fc/mods/taskbar-live-hud-radar.wh.cpp))

* Updated author profile and repository links to @its-lemon.

## 1.2 ([Nov 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fd84d413a1340b4f4f306423e127368d8518757b/mods/taskbar-live-hud-radar.wh.cpp))

* Added GPU utilization (%) via Windows PDH (`\GPU Engine(*)\Utilization Percentage`).
* Added GPU temperature (NVIDIA NVAPI, AMD ADL, and LibreHardwareMonitor/OpenHardwareMonitor WMI fallback).
* Added CPU temperature (LibreHardwareMonitor/OpenHardwareMonitor WMI and Windows ACPI/ThermalZone WMI fallback).
* Added temperature unit option (`°C` / `°F`).
* Added physical disk Read, Write, and Total speed modes via Windows PDH.
* Added GPU % line to the mini-graph popup when GPU monitoring is enabled.
* Added RGBA and `#RRGGBBAA` opacity support for background, border, and metric colors.
* Added custom border color and per-metric custom colors.
* Added configurable font size, taskbar widget min/max width & height, and mini-graph popup dimensions.
* Added customizable mouse click actions (Left, Ctrl+Left, Right, Ctrl+Right), drag modifier, and mouse-hover activation with configurable delay.

## 1.1.1 ([Nov 11, 2026](https://github.com/ramensoftware/windhawk-mods/blob/074ed83b4b131627bfd23bf64957fbc721906920/mods/taskbar-live-hud-radar.wh.cpp))

* Hides when the taskbar is auto-hidden or made transparent.
* Smoothly follows the taskbar auto-hide animation with zero delay.
* Detects fullscreen windows (F11, media players, games) much faster.
* Fixed an issue where the HUD would remain visible when the taskbar was retracted.

## 1.1 ([Nov 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/df8b56732c81d756c4f32247780be4448a6f11c1/mods/taskbar-live-hud-radar.wh.cpp))

* Added real-time CPU & RAM history mini-graph (Ctrl + Right Click).
* Added default gateway (local router) ping option with zero internet traffic.
* Switched network speed units to Mbps / Kbps.
* Added custom background color setting (HEX).
* Improved background transparency via per-pixel alpha (text and bars remain crisp).
* Added font fallback for Windows 10 support.

## 1.0 ([Nov 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/08e84491fa69a919455b948e06fd1539ca6c8963/mods/taskbar-live-hud-radar.wh.cpp))

Initial release.

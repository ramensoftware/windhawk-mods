## 1.2.0 ([Dec 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/367fb8a4621cb39ba3299c02a92ee705630e66b5/mods/win8-display-switch-recreation.wh.cpp))

- Added three panel modes: Automatic (default), Recreation, and Original
- Changed the Windows 10 default to Original, including for users upgrading from 1.1.0 without a saved panel-mode selection (This enables read-only registry hooks and uses the native flyout instead of Recreation. Recreation appearance settings, context menu, and Win+P cycling do not apply in Original mode. Select Recreation to keep the previous behavior)
- Automatic uses Recreation on Windows 11. Original has been verified on Windows 10 21H2 and Windows 10 22H2; availability on other Windows 10 builds is not guaranteed. If Automatic shows the standard Windows Project flyout, select Recreation.
- Improved original-mode activation by extending the read-only registry hooks to DisplaySwitch.exe and ShellExperienceHost.exe. No registry values are written
- Improved registry query handling for missing values, buffer sizes, type restrictions, and aligned native information structures
- Added a Win+P fallback in Recreation for DisplaySwitch.exe launches without arguments. Commands such as /extend remain unchanged
- Improved Explorer process selection, including initialization before shell windows exist, to avoid duplicate recreation windows and keyboard hooks
- Added registry diagnostics, hook self-tests, and readable Windows version information
- Improved C++ exception handling during initialization, settings changes, and diagnostics

## 1.1.0 ([Dec 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2f63a4d0c1cc044e350409e54bdd3d74473d0a91/mods/win8-display-switch-recreation.wh.cpp))

* Added an optional, experimental "Spoof DevicesFlow IsActive = 0" setting (off by default, Windows 10 only). It makes the Explorer process read HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\ImmersiveShell\DevicesFlow\IsActive as 0 without writing anything to the registry, which brings back the Windows 8.1-style flyout. Confirmed to work on Windows 10 21H2; the setting is ignored on Windows 11
* While the spoof is enabled, the recreation does not handle Win+P or replace the native window, so the system flyout is shown

## 1.0.0 ([Oct 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/183ccb4a266611edc7ed6139f5b077e2c04f13ec/mods/win8-display-switch-recreation.wh.cpp))

Initial release.

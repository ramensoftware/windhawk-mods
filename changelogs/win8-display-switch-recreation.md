## 1.1.0 ([Dec 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2f63a4d0c1cc044e350409e54bdd3d74473d0a91/mods/win8-display-switch-recreation.wh.cpp))

* Added an optional, experimental "Spoof DevicesFlow IsActive = 0" setting (off by default, Windows 10 only). It makes the Explorer process read HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\ImmersiveShell\DevicesFlow\IsActive as 0 without writing anything to the registry, which brings back the Windows 8.1-style flyout. Confirmed to work on Windows 10 21H2; the setting is ignored on Windows 11
* While the spoof is enabled, the recreation does not handle Win+P or replace the native window, so the system flyout is shown

## 1.0.0 ([Oct 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/183ccb4a266611edc7ed6139f5b077e2c04f13ec/mods/win8-display-switch-recreation.wh.cpp))

Initial release.

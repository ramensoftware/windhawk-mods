## 1.0.1 ([Dec 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dec9d436d25e95f6f7af07b08b62f54ee8cf0dfd/mods/restore-tray-icons-on-explorer-restart.wh.cpp))

* Extended the post-restart `NIM_ADD` retry window from 5.5 s to 19 s (12 retries) to handle slower `explorer.exe` startups.
* Added post-restore verification after 3 s using `NIM_MODIFY` to catch Windows 11 XAML taskbar false-success drops and re-add missing icons automatically, bounded by a per-restart attempt budget.
* Preserved tracked tray icons (including serialized icon images) across mod updates/reloads within the same process using the mod's storage folder (`Wh_GetModStoragePath`), removing the need to restart tracked apps after updating the mod.

## 1.0.0 ([Dec 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6e8a897fbe6ba04f103375351d20eb3c32164cde/mods/restore-tray-icons-on-explorer-restart.wh.cpp))

Initial release.

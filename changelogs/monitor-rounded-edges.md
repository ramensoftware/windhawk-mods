## 1.0.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/461efbe95bf2f7e22f4efb0809f316d6cbcd6759/mods/monitor-rounded-edges.wh.cpp))

- On Windhawk 2.0 and newer, the mod runs in the dedicated UIAccess process (`windhawk-mod-uiaccess.exe`) through `windhawk_tool_mod.h`, so the corners stay above the taskbar, including when it has focus. Windhawk 1.x keeps the launcher snippet from the wiki, unchanged, as a fallback.
- The corners are drawn with GDI+ instead of Direct2D. The output looks the same and is still anti-aliased. Redraws are faster, and the process uses about 33 MB less private memory because no Direct3D device is created.
- The GitHub account was renamed from crazyboyybs to DanIsOnGit (same user id, 138876147).

## 1.0 ([Jul 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9abd14f057189eb058eab8901042511d5cfef0d2/mods/monitor-rounded-edges.wh.cpp))

Initial release.

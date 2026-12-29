## 1.1.2 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c1b441634cb127ef3d905fd866e7ad163ef1a8b7/mods/everything-in-explorer.wh.cpp))

- Stop search results on wide scopes like C:\ from repeatedly clearing and reloading when unrelated background files change
- Keep auto-refresh working reliably when displayed files are deleted or renamed, delaying updates during cooldown, background loading, or on inactive tabs instead of dropping them
- Prevent search text from being cleared during the first search in newly opened File Explorer tabs
- Preserve accented and non-Latin input (Vietnamese, CJK, European dead keys) while typing in the search box
- Harden communication with Everything and improve unload and multi-tab stability
- Add a README tip on reducing or disabling Windows Search Indexing

## 1.1.1 ([Dec 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/23159402922ea7dd72c083154e6348fa050071dd/mods/everything-in-explorer.wh.cpp))

- Fix slow or empty searches with Everything 1.4 when hidden and system files are excluded
- Fix the search box losing focus or clearing typed text shortly after typing on recent Windows 11 builds (fixes #8810)
- Fix an error dialog and tab bar visual glitch when dragging a search tab out into a new window
- Improve typing compatibility with Vietnamese and other keyboard input helpers such as EVKey
- Include Everything version, status, and active settings in startup logs for easier troubleshooting
- General bug fixes and stability improvements

## 1.1.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/469d271e6ef0cc2246f43c88eff0afb237ef94b1/mods/everything-in-explorer.wh.cpp))

- Fix searches occasionally showing an empty folder when Everything takes longer to reply or is still indexing
- Show localized status messages in the Windows display language instead of an empty folder while Everything is updating its index or busy
- Fix typed search text being cleared, cut off, or losing focus during the first search in a new tab or window
- Keep active search results and search box text intact when switching quickly between tabs
- Restore the exact previous search and search box text when going Back through multiple searches
- Fix clearing a search started from Home, Quick Access, or This PC returning to the wrong folder
- Fix search queries remaining in the tab title after leaving a search
- Make live typing and clearing the search box smoother and more responsive across multiple tabs
- Add support for Windows File Explorer search filters (kind, size, file type, modified date, and combined wildcards) alongside Everything search syntax
- Keep OR search expressions inside the current folder scope
- Display modified dates in local time and reduce memory usage during large searches
- Improve troubleshooting logs to make diagnosing indexing or unindexed drive issues easier

## 1.0.0 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a0abfec81a1cc1cd408ce0fd036d89a01ba27e74/mods/everything-in-explorer.wh.cpp))

Initial release.

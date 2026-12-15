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

## 1.1.1 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b7e9d05a66210ece10dc69d5be89b8efd56555d8/mods/explorer-tab-manager.wh.cpp))

* Fixed a bug where a saved search tab could stop a workspace from saving changes and leave pinning and other tab commands unavailable.
* If Explorer can't reopen a tab, you can keep working with the others. Missing tabs stay in On demand for another try.
* Closing Explorer during an incomplete restore now preserves the saved tab order and active tab, even if only Home has loaded.

## 1.1.0 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/34b237d75c34d1726570a72ffbc7839c1d14004c/mods/explorer-tab-manager.wh.cpp))

* Keep the first Explorer window when several Home launches arrive during startup. Protect saved folders from temporary Home views.
* Save new workspaces before opening Explorer. If the window does not open, select the saved workspace to retry.
* Remove an open workspace without closing its window or tabs. The last saved workspace is protected.
* Customize workspaces with colors, over 3,000 icons and optional names. Preview changes on the tab bar and keep themes in workspace exports.
* Open a tab side by side and drag the shared edge to resize both windows. Pinned tabs and the last tab open as copies.
* Search across open workspaces and move tabs between them.
* Choose a default workspace for folder links, or Ctrl+Shift+click a folder to open it separately with its own temporary tabs and pins.
* Optionally double-click empty space in the file list to go up one level.
* Improved tab bar coloring and fixed issues with separate windows and side-by-side resizing.

## 1.0.1 ([Dec 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bca72856c6867089b985c64bf169ad8f71120690/mods/explorer-tab-manager.wh.cpp))

Initial release.

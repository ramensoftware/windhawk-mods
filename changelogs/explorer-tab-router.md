## 1.1.7 ([Jan 1, 2027](https://github.com/ramensoftware/windhawk-mods/blob/a92428b45cf3cb4d2a026953f2ed7e0dc9f3b44d/mods/explorer-tab-router.wh.cpp))

* Open routed tabs directly at the destination on supported Explorer builds with Home or This PC as the start page.
* Restore taskbar buttons when preloaded windows need to stay separate.
* Keep one preloaded Explorer window transparent and off the taskbar until needed.
* Preserve manual new tabs and explicit new-window requests when folder opens overlap.
* Keep routing during mouse movement and improve handling of rapid folder opens.

## 1.1.6 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/741a0fbd508864bb7b369fd7e4a6f07c1737c9b0/mods/explorer-tab-router.wh.cpp))

* Preserve explicit new-window requests from external apps on supported Windows builds.
* Reduce temporary window flashes and keep pending windows out of target selection during rapid folder opens.
* Improve recovery for preloaded windows and retry folder lookup when selection information is temporarily unavailable.
* Support quoted paths, Shell aliases, environment variables and paths containing .. in folder filters.
* Add optional routing controls for window selection, tab reuse, path filters, keyboard modifiers, focus and per-window tab limits. Existing defaults are unchanged.

## 1.1.5 ([Dec 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3f125f6f41fa9ca6cd6d1fdd42c894c7826e6852/mods/explorer-tab-router.wh.cpp))

* Fix first-open focus flicker when routing Recycle Bin or an ordinary folder into an existing Explorer window.

## 1.1.4 ([Nov 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5aba357fee3c0842e0bcb73d5ce770268466b8cb/mods/explorer-tab-router.wh.cpp))

* Fix mouse and keyboard selection in merged Explorer tabs, including folders opened with no selected items.
* Prevent selection restore failures and hidden destination windows from leaving duplicate folder tabs or reopening the temporary source after a successful merge.

## 1.1.2 ([Nov 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6a2eda932f27a788ca5627e4e817b0a6f9f9c568/mods/explorer-tab-router.wh.cpp))

* Fix brief switches through unrelated tabs when activating an existing folder tab from an external open or file-reveal request.
* Resolve the exact target HWND on the owning frame thread and issue one verified selection command, including after tab reordering.
* Remove sequential ordinal probing; retain file selection and fail safely if direct activation is unavailable.

## 1.1.1 ([Nov 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/62118eece92a009ea27315a1ba22c68555709bd9/mods/explorer-tab-router.wh.cpp))

Initial release.

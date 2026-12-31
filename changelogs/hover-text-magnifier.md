## 1.3.5 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d2c58cb98be3a73e09795a3de1e552d74354ac7e/mods/hover-text-magnifier.wh.cpp))

* Fixed unreliable text extraction when UI Automation providers are slow, with safer caching and protected-field handling.
* Restored UI Automation text extraction on Windows 8+ by creating CUIAutomation8, which provides the required IUIAutomation2 timeout interface.
* Reduced stale-text bleed into adjacent controls, made protected UIA targets suppress the overlay, and repaired startup/shutdown state races.
* Validate per-operation UIA timeout support and apply a cooperative extraction budget; disable UIA text if timeout configuration is unavailable.
* Preserved legacy zoom and RGB settings, with UIAccess host compatibility.
* Fixed periodic no-text placeholder blinking and removed obsolete text-stability waiting; use 64-bit debounce timestamps to survive long system uptime.
* Preserved legacy unprefixed hex and space-delimited RGB color formats, alongside full-monitor magnifier capture and lower idle polling.
* Preserved pixel lens dimensions at monitor edges, corrected transition-time bubble sizing, and rejected UIA results returned long after the original request.
* Added Windhawk 2.0 UIAccess host selection while preserving standard-user behavior on 1.7.3.
* Required an explicitly verified non-protected UI Automation result before Auto mode can authorize pixel-lens fallback, failing closed on unclassified or over-budget targets.
* Added custom hold-to-show shortcuts, with a Trigger key option to use only them.

## 1.3.4 ([Jun 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c38ae45e176d59ab0176e9ae39de93e3bf1a8400/mods/hover-text-magnifier.wh.cpp))

- add shell32 linkage for CommandLineToArgvW
- pass immutable UIA request snapshots instead of reading live settings from the UIA thread
- reject stale UIA results by sequence, point, settings generation, and age
- remove the unload-time worker detach path and join the worker to avoid unloading the DLL under a live thread
- reduce repeated magnifier filter setup and non-erasing repaint invalidation

## 1.3.2 ([Jan 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/608636eae3c24e951825d546457ea9eb09050fe1/mods/hover-text-magnifier.wh.cpp))

Initial release.

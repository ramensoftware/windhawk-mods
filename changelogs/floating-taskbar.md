## 2.3.1 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/84a757db63a11d5502b5a13caabdad640835980f/mods/floating-taskbar.wh.cpp))

* New "Force left-aligned icons" option (on by default): taskbar icons are left-aligned while the mod is enabled without changing the Windows taskbar alignment setting, and your original alignment is restored automatically when disabled. Turn it off to follow your Windows alignment setting.
* Improve minimize/restore taskbar icon rectangle matching, including hooking `CTaskBand::_HandleGetTaskbarIconRect`, handling detached UWP `ApplicationFrameWindow` windows, and improving multi-monitor fallback.
* Hook `TaskListButton::put_IsMultiWindow` and `TaskListButton::put_IsRunning` so taskbar button highlight cleanup stays in sync as window states change.

## 2.3.0 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8b3d4baf1982f2d46d2a29ff134ef7ba4f61b06f/mods/floating-taskbar.wh.cpp))

* Fix the left half of taskbar right-click context menus being unresponsive/unclickable by letting XAML position `Xaml_WindowedPopupClass` menus natively instead of shifting them at the Win32 level.
* Fix system tray icon drag-and-drop between the overflow flyout and the visible system tray showing a prohibited icon by aligning `DragDropManager` screen coordinate calculations with the XAML island root visual.
* Add a new "Frosted blur" background style with real-time backdrop blur and customizable tint color and opacity.
* Change the default background opacity from `75` to `55`.

## 2.2.2 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/91c4955075753f2e2020f8d9928b10ffb0f38ed6/mods/floating-taskbar.wh.cpp))

* Fix app Jump List menus opening off-center instead of above the clicked taskbar icon.
* Keep right-click context menus on empty taskbar space anchored at the clicked position instead of moving with the cursor.
* Apply hover highlight corner radius and height to dynamically added and pinned system tray icons on the taskbar.
* Hide highlight boxes reliably on newly opened unpinned taskbar app buttons when "Hide app button highlights" is enabled.
* Improve minimize and restore animation target rect resolution by hooking `CTaskBand::_HandleGetMinRect` directly and falling back to `FrameworkElementAutomationPeer` for button matching.

## 2.2.1 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/07b9458e6f64782f7150d9d00c9b244da45ace56/mods/floating-taskbar.wh.cpp))

* Improve minimize and restore animation target matching using AppUserModelID, process executable identity, and sanitized title matching, and fix monitor lookup when restoring minimized windows.
* Keep the system tray overflow flyout anchored above the tray chevron when tray apps exit or the flyout resizes.
* Hide taskbar app button highlight boxes while preserving system tray hover highlights.
* Fix re-entrancy, mutex deadlock risks, unload race conditions, mixed-DPI hover radius calculation, and hot-path hook overhead.

## 2.1.18 ([Dec 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/18dad5c1e830f95c4ab022c2701f7c1cf8e3c090/mods/floating-taskbar.wh.cpp))

* Improve tray discovery and floating-bar sizing on Windows 11 25H2, including the tray hosted inside `TaskbarFrame`.
* Keep the floating width, taskbar area height, click-through bounds, and tooltip styling synchronized after Explorer reloads and taskbar resizes.
* Position taskbar XAML context menus and the tray overflow flyout near the pointer on primary and secondary taskbars while keeping them within the monitor work area.
* Redirect minimize and restore animations to the current buttons on the floating taskbar, with more reliable title matching and corrected placement in fixed-width and auto-width layouts.
* Keep Quick Settings aligned on Windows 11 24H2 and later, including separate show calls, while skipping hidden or DWM-cloaked windows.
* Remove the ineffective legacy `ShellExperienceHost.exe` injection and document that Quick Settings alignment requires Windows 11 24H2 or later.
* Restore original XAML local and inherited values safely when the mod is disabled.
* Update the English and Chinese README sections, including feature, compatibility, language, and contact information.

## 2.1.17 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ff073cf10d2ae59487a29d276676b470b2ebad68/mods/floating-taskbar.wh.cpp))

* Hide the Start button focus rectangle on the taskbar and restore its original focus visual properties when unloading or restoring.
* Remove the forced vertical-center alignment override on left taskbar hover background elements.
* Update default floating bar dimensions, corner radii, and background/gradient presets, and reorganize the English and Chinese README documentation.

## 2.1.16 ([Nov 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3c8f043569ef635470b94b8c7be3ea34b767d6f1/mods/floating-taskbar.wh.cpp))

* Fix partial or clipped taskbar rendering after restarting Windows Explorer by synchronizing click-through regions after XAML layout and handling initial bottom-anchored taskbar sizing.
* Fix taskbar area height adjustments not taking effect by restoring the taskbar window height when Explorer recalculates the taskbar frame height, and by re-running height calibration while the taskbar window or its XAML island is still shorter than the configured height.

## 2.1.15 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/cb956cc0a64236fa2498a8ea08c095855b986434/mods/floating-taskbar.wh.cpp))

- Pass a valid timer handle to `CreateTimerQueueTimer` during the initial taskbar layout calibration.
- Skip applying the floating taskbar until `TaskbarFrame` is loaded and has an `XamlRoot`.
- Harden Explorer restart initialization against invalid timer output and pre-load taskbar application.

## 2.1.14 ([Nov 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/68650cb524e6e9976dcf9e2cf602fff41c13ec40/mods/floating-taskbar.wh.cpp))

* Add hover-radius support for taskbar and tray controls that expose `CornerRadius` directly.
* Cover SystemTray icon, notification icon, quick-settings, and tray-frame hover hosts.
* Lower the default hover corner radius from 20 to 10 pixels.

## 2.1.13 ([Nov 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3631c69d3cd1f3e77c840781f48155f42210fd12/mods/floating-taskbar.wh.cpp))

Initial release.

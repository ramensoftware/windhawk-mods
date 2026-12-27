## 1.5.0 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/055c90b6eabeb20791dcb8edb35aa6c13710a43b/mods/hide-taskbar-tooltips.wh.cpp))

* Replaced the per-area hide switches and global hover delay with a 3-mode selector for each taskbar area (Hidden, Visible with native delay, or Visible with custom hover delay), all defaulting to Hidden.
* Added an independent hover delay setting (0 for instant display, 1-10000 ms for custom delay) directly under each area selector (Taskbar Apps, Start Button, System Tray, and Tray Overflow).

* Migration note: existing users who previously showed tooltips for specific areas or configured a custom hover delay will need to re-select their preferred mode and delay per area after updating.

## 1.4.1 ([Dec 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e91d33bef7e64fce2d5153da058abf6da3633185/mods/hide-taskbar-tooltips.wh.cpp))

- Remove unnecessary window and internal hooks to reduce overhead
- Stop hiding unrecognized tooltips when selective area filtering is enabled
- Track tooltips more reliably to prevent misidentification

## 1.4.0 ([Oct 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/590b7a1607109715a953f2f8e6d2ed85b7449319/mods/hide-taskbar-tooltips.wh.cpp))

- Added instant hover delay option (`-1`) and custom delay support (`1` to `10000` ms) for visible tooltips.
- The hover delay is now the total delay instead of an extra delay on top of native timing. If you set it before 1.4.0, adjust it.
- Confined hover delay overrides strictly to the taskbar thread and Windows.UI.Xaml.dll.
- Cleaned up README and settings documentation.

## 1.3.1 ([Oct 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6774848bf06023622d0918a8b2d2110e315a7c9e/mods/hide-taskbar-tooltips.wh.cpp))

- Add `hideStartButtonTooltip` setting to hide or show the Windows Start button tooltip independently of taskbar applications.
- Accurately identify the Start button by querying `AutomationProperties.AutomationId == L"StartButton"` on the `ExperienceToggleButton` instance, preventing misclassification of the Task View button.
- Add `tooltipHoverDelayMs` setting to configure an extra stationary hover delay (in milliseconds) before showing visible tooltips, while keeping hidden tooltip areas permanently suppressed.
- Fall back to native display behavior if delayed tooltip scheduling fails or when tooltips open on external Explorer threads  to prevent them from being swallowed.
- Disarm delayed tooltip Win32 timers synchronously on the `Shell_TrayWnd` UI thread using `SendMessageW` in `Wh_ModBeforeUninit` to guarantee all timers are killed before the DLL is unloaded (`FreeLibrary`).
- Replace heavy C++/WinRT XAML headers with lightweight ABI COM interfaces, cache `IVisualTreeHelperStatics` once per visual tree walk, and adopt WRL `HString` / `HStringReference` to reduce overhead.
- Clean up unused `-lole32` and `-loleaut32` compiler options and remove obsolete `#undef GetCurrentTime`.

## 1.2.0 ([Oct 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e3976aca5c5f511878e4beefdc2e9ef65cd5565b/mods/hide-taskbar-tooltips.wh.cpp))

* Added `hideTrayOverflowTooltips` setting (enabled by default) to suppress hover tooltips for hidden icons inside the system tray overflow drawer.

## 1.1.0 ([Oct 11, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5fa85c1fab7a650c68755b5859adde091b44d9b4/mods/hide-taskbar-tooltips.wh.cpp))

- Add independent settings for taskbar applications and system tray tooltips
- Fix empty tooltip text bug by removing destructive AddToolTipContent hook

## 1.0.8 ([Oct 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4e4ad92d9b819f521487076cb487b999c176390f/mods/hide-taskbar-tooltips.wh.cpp))

Initial release.

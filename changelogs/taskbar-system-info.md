## 1.12.2 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/886cd6f608e274b7da2e43d6c91586dbba46c468/mods/taskbar-system-info.wh.cpp))

* Add a details panel, off by default: click the widget to see which apps load the processor, memory and graphics card, and the state of the disks.
* Keep the panel ready, so its list and last minute are there right after a click. This can be turned off.
* Add Core Temp and LibreHardwareMonitor as temperature sources. LibreHardwareMonitor is used only if you select it.
* Add a setting for the decimals of memory sizes.
* Use Tdie for processors that list Tctl and Tdie separately.
* Fix a possible Explorer crash when Windows closes a taskbar while the widget is on it.
* Fix the widget sometimes missing after the mod is turned off and on again.
* Skip a failed sample, for example for lack of memory, instead of ending Explorer.

## 1.9.2 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5907db408ba2859ed3089731e6002f227e9e1499/mods/taskbar-system-info.wh.cpp))

* Fix the widget and the move editor not appearing on recent updates of Windows 11 build 26300 (26H2).
* Fix saved widget positions being lost in portable Windhawk.
* Keep one decimal in fractional VRAM totals.
* Align one-row text with native taskbar labels and even out the RAM and VRAM label gaps.
* Log the real delay before the next placement attempt.

## 1.9.0 ([Oct 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7bceda88d81084e19f4eaced0cac413d2b41df30/mods/taskbar-system-info.wh.cpp))

* Add a preferred layout setting: Full, Without graphs, Compact two rows, or Compact one row. Automatically fit smaller layouts and restore the selected view when space returns.
* Add independent CPU and GPU graph switches while keeping usage percentages visible.
* Hide temperature fields and reclaim their space when Temperature source is Disabled.
* Keep placement, reserved space, secondary copies and move previews consistent with the selected layout and visible fields.

## 1.8.1 ([Oct 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/25d3c591d7a442a0319733fe7d8bba3e63251f1b/mods/taskbar-system-info.wh.cpp))

* Fix dock clipping with Taskbar Styler Grid placement, including constrained columns, dynamic docks and theme reapplication.
* Fix square WindhawkBlur borders at zero corner radius and refresh brush/radius-only changes.
* Add optional network download/upload rates with byte/bit units, adaptive layouts and move previews.
* Add optional widget copies on other taskbars, sharing metrics with independent theme/layout handling.
* Avoid repeated taskbar discovery during ordinary updates and bound retries for temporarily unavailable taskbars.
* Stop native copy callbacks before XAML cleanup, retain failed revocations for owner-thread retry, and fix concurrent unload retirement and duplicate pending cleanup.
* Re-evaluate rejected space reservations when network visibility or units change.

## 1.7.2 ([Oct 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/61383b397cd68d6ab9da69049518ef89ac492128/mods/taskbar-system-info.wh.cpp))

* Fix the widget disappearing in auto-sized dock taskbars when reserving space before the Start button.
* Restore the outer `Grid#WindhawkTaskbarSystemInfo` for Taskbar Styler selectors while retaining adaptive scaling inside it.
* Correct placement with taskbar padding, borders and constrained widths, including measured one-row layouts.
* Recover placement after available-width or relevant settings changes, and safely roll back rejected reservations.

* Prevent repeated dock growth/shrink cycles with saved right-side positions, and keep the move editor from offering space created by its own reservation.

## 1.7.1 ([Oct 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/05168884e6fe6c3cbfa16abec0f2ccd6ab5e79cd/mods/taskbar-system-info.wh.cpp))

* Add automatic placement around visible taskbar controls, with readable shrinking, collision-safe reservation, and hide/restore when free space changes. Remove the 1,000-pixel left-offset cap.
* Add four automatic layouts for available taskbar width and height: full, graphless, compact two-row and compact one-row. Keep essential readings visible and restore hidden details when space returns.
* Add opt-in live dragging through a configurable shortcut, disabled by default, with Enter to save, Esc to cancel and Home to reset. Save positions separately for each display and revalidate before applying them.
* Stop displaying stale collector readings as current; age graph history during a stall and recover on fresh publication.
* Reject stale/frozen HWiNFO Shared Memory and Gadget Registry temperatures, with automatic fallback to remaining providers.
* Isolate native GPU-temperature failures from other GPU metrics, retry with fresh handles, and recover persistently invalid GPU engine samples through a separately primed query.
* Contain move-editor and display-enumeration exceptions, reject stale window classes and release XAML references on their owning thread. Reuse unchanged placement/font data and avoid unrelated settings cancellations.
* Refresh the built-in guide, layout examples and English/Ukrainian setting descriptions. Preserve existing setting defaults; add only the optional move shortcut.

## 1.5.0 ([Sep 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e81aaa5fd7a81fb12eb0ebde2ce65a435be0d936/mods/taskbar-system-info.wh.cpp))

- Add a **Taskbar monitor** setting to place the widget on the primary or a secondary display. If the selected display is unavailable, use the primary taskbar and retry the selected display automatically.
- Add **adaptive colors** for light, dark and Windows high-contrast themes, while retaining manual color settings.
- Scale the widget down on short taskbars so its two rows fit without clipping.
- Use the Windows Processor Utility counter for CPU usage when available, aligning the reading with Task Manager's frequency-aware measurement. Keep the existing CPU counter as a fallback.
- Add **Automatic / Dedicated / Shared** GPU-memory selection and improve automatic handling of integrated GPUs with a small dedicated-memory reservation.
- Improve recovery when GPU/VRAM counters stop returning data, while keeping CPU and RAM readings visible. Show unavailable GPU readings as `--%` instead of treating them as idle.
- Keep CPU/GPU graph history when samples are missing, show gaps for unavailable data, and use measurement timestamps to preserve the selected history duration.
- Improve HWiNFO temperature-sensor matching when sensor records change, and fix temperature parsing with comma decimal separators.
- Expand the built-in guide with a quick start, explanations of each setting, HWiNFO setup instructions and troubleshooting for missing temperatures.

## 1.3.3 ([Aug 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5305a79fdc7c0a10a0a04af1dcddf2578dd59545/mods/taskbar-system-info.wh.cpp))

Initial release.

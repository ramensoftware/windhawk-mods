## 1.4.0 ([Jan 1, 2027](https://github.com/ramensoftware/windhawk-mods/blob/a92e0b2f80dee2e80c05a5591dc2f18e85784105/mods/drag-to-scroll.wh.cpp))

### ✨ New Features

- 🖱️ **Middle-Click Drag-to-Scroll:** Added **Ctrl + Middle-Click (Supports Cruising)** and **Middle-Click Only (Cruising Disabled)** under **Trigger Key Combination**. Tapping Middle-Click within the deadzone passes through natively so opening links in new tabs and closing tabs keep working, while dragging past the deadzone scrolls smoothly without triggering built-in browser autoscroll.
- 🛡️ **Middle-Click Wheel Bounce Protection:** Automatically filters stray physical scroll-wheel ticks emitted while pressing, dragging, holding, or releasing the Middle Mouse Button so mechanical wheel rebound never interrupts cruising/inertia or triggers accidental browser zoom.

### ⚡ Improvements

- ⚓ **Unified Cruising Anchor Labels:** Updated **Cruising Anchor Key** to button-agnostic labels (**Hold Ctrl (Release Mouse Button)**, **Hold Mouse Button (Release Ctrl)**, and **Either**) so hands-free cruising works seamlessly across both `Ctrl + Right-Click` and `Ctrl + Middle-Click` while preserving existing saved settings.
- 🧩 **Smarter Non-Scrollable & Shell Bypass:** Automatically bypasses non-scrollable Win32 text inputs (such as File Explorer inline rename boxes in both Details and wrapped Icon views, address bars, and single-line dialog inputs), popup menus, and Windows Taskbar / thumbnail preview / tray overflow surfaces so clicks and context menus work natively with zero delay — while keeping scrollable editors (including classic and Windows 11 Notepad) fully active.
- 🧹 **Refactored Input & Dispatch Pipeline:** Consolidated trigger-button handling, vertical/horizontal dispatch, and cruise cancellation/rollback paths into shared helpers for cleaner, more consistent state transitions.

### 🛠️ Bug Fixes & Stability

- **Fixed Blocked Context Menus While Renaming:** Fixed an issue in both `Right-Click Only` and `Ctrl + Right-Click` modes where right-clicking inside File Explorer rename boxes and Win32 Edit controls failed to open the context menu, and stopped emitting spurious discrete scroll-end messages on stationary deadzone taps or abandoned pending gestures.
- **Preserved Native Cursors on Taps & Stops:** Stationary taps in `Right-Click Only` and `Middle-Click Only` modes no longer snap I-beam or hand cursors to a standard arrow, and native cursors now refresh immediately after cruise cancellation, lost-capture recovery, or trailing button releases during inertial coasting.
- **Safer Failure & Unload Cleanup:** Hardened rollback if cruising worker-thread startup fails, guarded shared-memory window tagging against partial initialization failure, and ensured `lastMmbUpTime` and pending targets reset cleanly on mod unload.

### 📝 Documentation

- Updated the README (**Quick Start**, **Recommended Setup**, **Key Highlights**, and **Compatibility & Good to Know**) and settings descriptions to document `Ctrl + Middle-Click` and `Middle-Click Only` modes, Middle-Click trade-offs, unified cruising anchor wording, and bypassed non-scrollable inputs and Taskbar surfaces.

## 1.3.0 ([Dec 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/83e1a30b927f0ff0bee9e4463c19cbf1530a1a33/mods/drag-to-scroll.wh.cpp))

### ✨ New Features
- 🌊 **Inertial (Momentum) Scrolling:** Turn on **Inertial (Momentum) Scrolling** in Settings (with adjustable **Inertia Glide Distance** from `1`–`100`, default `30`) to let pages glide smoothly to a natural stop after releasing a drag or ending hands-free cruising. Pause briefly before releasing for an instant dead stop, or left-click, right-click, press a key, or spin your scroll wheel mid-glide to stop and interact on the very first try — with automatic `Ctrl` zoom shielding built in.
- 🎯 **Dynamic Axis Switch:** Choose between **Locked Axis** (default) and **Dynamic Axis Switch** under **Axis Mode** to smoothly turn between vertical and horizontal scrolling mid-drag without ever releasing the mouse button (requires **Enable Horizontal Scrolling**; light hand wobble stays locked on track).

### ⚡ Improvements
- 🖥️ **Smoother, Refresh-Rate-Synced Motion:** Continuous cruising and inertial gliding now sync with your monitor's refresh rate with finer scroll steps, delivering noticeably silkier motion on both 60 Hz and high-refresh displays.
- 🖱️ **Consistent Flick Speed Across All Mice:** Rebuilt **Dynamic Velocity Mode** to track speed by time rather than mouse events, so flicks feel smooth and consistent whether you use a 125 Hz office mouse or a 1000 Hz gaming mouse.

### 🛠️ Bug Fixes & Stability
- **Instant Physical Scroll Wheel & Zoom:** Spinning your physical scroll wheel now immediately stops cruising or inertial gliding, letting native scrolling and `Ctrl + Wheel` zoom work on the very first notch — even on 1000 Hz mice.
- **More Reliable Right-Clicks & Early Releases:** Enforced a `3 px` minimum on **Drag Deadzone** so stationary right-click taps never misfire into scrolling. Lifting `Ctrl` early inside the deadzone now exits cleanly and opens your normal context menu on release, and lifting `Ctrl` slightly before Right-Click during a drag stops or glides cleanly without popping up stray menus.
- **Safer Cruising & Gliding:** Pressing `Ctrl` now stops Right-Click-anchored cruising cleanly, and inertial gliding automatically stops if the window closes, minimizes, loses focus, or you click another app or the taskbar.
- **Cleaner Focus Recovery & Unload:** Fixed edge cases where `Ctrl` could stay masked after `Alt+Tab` or popups, eliminated cursor flicker on release, and ensured active mouse capture and scrollbars reset cleanly when unloading or updating the mod.

### 📝 Documentation
- Updated the README (**Quick Start**, **Recommended Setup**, **Key Highlights**, and **Compatibility**) with refreshed preview demos, **Inertial Scrolling** click-through details, and **Dynamic Axis Switch** in the Recommended Setup.
- Fixed the cruising anchor wording in **Quick Start** and **Continuous Cruising** settings, noted the `3 px` minimum for **Drag Deadzone**, and simplified wording throughout for everyday users.

## 1.2.0 ([Nov 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d1647770bf67559be8d1eb209b6a9876a1c56f32/mods/drag-to-scroll.wh.cpp))

### ✨ New Features
- **Right-Click Only Trigger Mode:** Added a `trigger_mode` setting to switch between `Ctrl + Right-Click` and `Right-Click Only` (cruising is automatically disabled in Right-Click Only mode).
- **5-Tier Dynamic Velocity Mode:** Replaced the old `enable_velocity` toggle with `velocity_mode` (`Off`, `Gentle`, `Standard`, `Fast`, `UltraFast`). *Note for upgrading users: the new `Standard` default is gentler and more controlled than v1.1.0; select `Ultra Fast` if you prefer the stronger v1.1.0 flick boost.*
- **Configurable Cruising Anchor:** Added `cruise_anchor` to start hands-free cruising by holding `Right-Click` (default), `Ctrl`, or `Either`. *Note for upgrading users: If you used cruising in v1.1.0, select Hold Ctrl to keep the old gesture.*
- **Out-of-Bounds Dragging:** Added `allow_out_of_bounds` to keep scrolling even when the cursor leaves the target window.

### 🛠️ Bug Fixes & Stability
- **Cross-Process Cruise Cancellation:** Added per-session shared-memory coordination so clicking on other hooked desktop apps during `Ctrl`-anchored cruising stops the glide cleanly and swallows the stop-click (with instant fallback for unhooked, UWP, or elevated surfaces).
- **Swapped Mouse Button Support:** Added `SM_SWAPBUTTON` handling so right-click tap replay, RMB-anchored cruising, and cancel checks work properly for left-handed mouse setups.
- **Scroll Target & Capture Reliability:** Locked wheel scroll delivery to the initial target window via `PostMessageW`, deferred window activation until past the deadzone, and added `GetCapture()` loss recovery (e.g., on `Alt+Tab` or modal dialogs) without rogue context menus.
- **Cursor & Modifier Polish:** Suppressed deadzone cursor changes in Right-Click Only mode, improved arrow cursor restoration when scrolling ends, and refined `Ctrl` masking during scroll drain to prevent accidental browser zooming.
- **Thread & Unload Safety:** Refactored state synchronization with `CRITICAL_SECTION` and atomics, hardened Base64 cursor bounds and alignment checks, joined the cruise worker in `Wh_ModBeforeUninit`, and updated `@exclude` entries (`conhost.exe`, `ShellExperienceHost.exe`, `Widgets.exe`).

### 📝 Documentation
- Added a **Recommended Settings** section to the README (highlighting why the `Hold Right-Click` cruising anchor prevents click leaks across elevated, UWP, and system windows) and updated settings descriptions to cover trigger trade-offs and compatibility notes.

## 1.1.0 ([Nov 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d13d325a5443ddd931928f05762566bec3c0ac99/mods/drag-to-scroll.wh.cpp))

- ⚠️ **Important for v1.0.0 Users:** 
- Due to an unloading bug in v1.0.0, clicking "Update" to install this version may cause active applications to freeze or close as the old version unloads. To avoid losing work, please save your open apps before updating, or restart your computer after the update completes. This issue is fully resolved in v1.1.0 and will not happen on future updates.

* **Horizontal & 2D Scrolling:** Added full sideways drag-to-scroll with automatic directional snapping to keep vertical and horizontal movement straight and prevent diagonal drift.
* **Custom Dual-Contour Cursors:** Added built-in, high-contrast dynamic drag cursors (vertical, horizontal, and cruising) with centered hotspots that automatically scale to match system display metrics without external assets.
* **Accidental Browser Zoom Prevention:** Implemented a 250ms compositor drain shield that prevents browsers (Chrome, Edge, Firefox) from zooming in or out when letting go of the scroll gesture.
* **Motion Smoothing & Velocity Curve:** Added a low-pass motion filter to eliminate sensor jitter and micro-stutter, paired with dynamic velocity scaling for responsive crawls and rapid flicks.
* **Initialization & Stability Hardening:** Moved cursor loading to on-demand initialization and excluded non-interactive desktop sessions and sandboxed processes to eliminate mod load hangs.
* **Refined Discrete & Sub-Notch Scrolling:** Optimized legacy Win32 line-stepping message dispatch and fine-tuned fractional wheel deltas for fluid modern app scrolling.
* **Clearer Documentation:** Redesigned the README with everyday quick-start instructions, feature highlights, and clarified capability notes.

## 1.0.0 ([Oct 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/365a77bb8705c9f36705cf265a395a7c499780a8/mods/drag-to-scroll.wh.cpp))

Initial release.

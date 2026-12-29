## 3.2026.2812 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c425af3c268b6b1f3848fda1053e4b84a0c8ebd2/mods/taskbar-quick-pin.wh.cpp))

- Start button detection & alignment: Removed the false-positive InputSite
  match in FindStartCallback, added HKCU\...\Explorer\Advanced\TaskbarAl
  alignment detection (treats early boot startLeft <= tbr.left as PENDING
  when centered), and added a Shell_TrayWnd-anchored UIA StartButton fallback
  with event-invalidated caching (skipped on confirmed left-aligned taskbars).
- Validation-first layout & state machine: Moved QpDecideTaskbarLayout ahead
  of g_fixedDockWidth and g_dockPositionLocked commits, changed width gates
  from > to >= MIN_VALID_DOCK_WIDTH, and added full STATE_BOOT resets when
  recovering from QP_LAYOUT_UNSUPPORTED or QpScheduleFullRecovery.
- Single geometry State Owner: Called RefreshDpiScale() and LoadPinnedApps()
  before thread startup in WhTool_ModInit, removed the synchronous init-thread
  RefreshTaskbarCache() call, marshaled recovery resets onto WorkerThread,
  and added bounded cache-invalidating backoff to the boot watchdog.
- Event-driven boot wake: Added a UI-thread-owned scoped SetWinEventHook
  (EVENT_OBJECT_LOCATIONCHANGE) on Shell_TrayWnd during STATE_BOOT /
  STATE_STABILIZING that wakes WorkerThread via g_bootGeomWakeEvent and
  disarms automatically in STATE_STABLE.

## 3.2026.1811 ([Nov 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9a3d29d7181c754ff9f84cb57e67325313f7e0cf/mods/taskbar-quick-pin.wh.cpp))

- Add  Sticky Workspace Pill with auto-render on startup and a partial-circle Arc Carousel for saved window layouts.
- Add read-only hover Thumbnail Preview for Arc Cards and single/double right-click Customize Mode to add (`+` / drag-and-drop) or remove (`×` / double-click) apps and adjust split ratios.
- Add top-right `×` delete badge on each Arc Card and symmetrical circular `+` / `×` badges inside the Thumbnail Preview.
- Prevent duplicate apps when pinning or capturing workspaces on both the Left Taskbar Dock and Edge Pill.
- Add floating animated status toast above the Thumbnail Preview without mutating Edge Pill geometry.
- Fix screenshot-reveal flicker, dual-process Tool Mod mutex handoff, and unnecessary Arc/Pill repaints.
- Update README preview images to raw GitHub links for the Left Taskbar Dock and Edge Pill.

## 2.5.4 ([Sep 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b8bf716e6f97ed3c13dacc7ae7f68bfc615bea6c/mods/taskbar-quick-pin.wh.cpp))

Initial release.

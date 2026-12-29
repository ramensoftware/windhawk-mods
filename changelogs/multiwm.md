## 1.18.3 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/887d8729dd3d516022687f4b7c5edac425e156fc/mods/multiwm.wh.cpp))

**Compatibility note**
- **Update MultiWM Companion to 0.6.0 together with this version.** The two mods
  share data in a new format; an older companion gives no placement hints.

**New**
- **Also Leave Room for Auto-hidden Taskbar** (off by default) keeps tiles clear of
  where the taskbar slides out.
- Works with MultiWM Animations, a separate mod: new windows are tiled while
  they animate in, and the tiles of a layout move together.

**Fixes and improvements**
- Switching to BSP for the first time keeps the order of the windows.
- Changing the layout while the master is minimized no longer resets the sizes
  of the stack.
- After Tile Workspace, the next window to open gets a proper share of the space.
- Reset Window Size is no longer undone by an earlier step the app was slow to
  answer.
- The readme says that desktops made by Overflow Action stay after the mod is
  removed.
- Minor bug fixes and improvements.

## 1.18.2 ([Dec 11, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bff281f60053e7e24c90fe72825037066ab238e4/mods/multiwm.wh.cpp))

**Fixes and improvements**
- MultiWM no longer keeps one CPU core busy from startup until the first
  window drag or toast.

## 1.18.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/76072a38ecd798633866c3d6fc1e99898af751e8/mods/multiwm.wh.cpp))

**Compatibility note**
- **Update MultiWM Companion to 0.5.1 together with this version.** The two mods
  share data in a new format; an older companion gives no placement hints.
- **Window rules moved to a new Window Rules section.** Old rules still work
  until 1.19; the tray menu's Convert Old Window Rules saves them in the new
  format.

**New**
- **Window Rules** match by app, class or title (regex too), and can float,
  tile, move, maximize, minimize or close windows, or keep them on top.
- **Border colors** for the focused window and pinned windows.
- **Pause tiling** per workspace with Alt+U.
- **Arrow key shortcuts** (off by default) and **Close Focused Window**.
- Pinned windows float, and stay on top.
- The tray icon can be hidden.

**Changes**
- Floating windows are held in place and retried when the app is busy, as
  tiled windows are.
- A window floated at its own size keeps the size the app gives it.
- Switching to Floating leaves windows without a saved spot where they are.

**Fixes and improvements**
- Rule actions on a minimized window take effect when it is restored.
- Minor bug fixes and improvements.

## 1.17.0 ([Nov 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7eeec825a6a705f2e9a24f52a4bf6e8fc10d6dea/mods/multiwm.wh.cpp))

**Compatibility note**
- **Update MultiWM Companion to 0.4.0 together with this version.** The two mods
  share data in a new format; an older companion gives no placement hints.

**New**
- **Resize hotkeys work on any window.** Alt+= and Alt+- also grow and shrink
  windows MultiWM doesn't manage, and Alt+0 gives them the default floating
  size, centered.

**Changes**
- **BSP tries every tile before giving up.** A new window that doesn't fit the
  tile it splits now tries each other tile, nearest the focused tile first (or
  biggest first), in both directions. If none fits, it goes to Overflow like in
  the other layouts, following the Overflow settings, instead of floating.
- When a window floats because no tile can hold it, the toast says whether no
  tile was wide enough or tall enough.
- A hotkey pressed while you drag or resize a window ends that drag if the
  hotkey moves the window's tile, so the change isn't applied twice.

**Fixes and improvements**
- A window moved to a desktop that uses the Floating layout returns to its
  floating frame, even when the desktop switch lands after the move (for
  example, Virtual Desktop Helper's animated move with Follow Moved Window). It
  used to keep the tile it had on the other desktop.
- Fewer shell queries while windows appear and desktops switch.
- Minor bug fixes and improvements.

## 1.16.1 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a0a4a5b54e1b5e87f118e46f69058c0b699343cb/mods/multiwm.wh.cpp))

**Functionality note**
- **The `bsp` layout setting now means the new BSP layout.** Configurations
  saved before 1.13.29 used `bsp` for Dwindle; those now open in BSP. Choose
  Dwindle again in the layout settings to keep the old behaviour.

**New**
- **BSP layout.** New windows split the focused or biggest tile. Drag a window near a tile's edge to split it there, or drop it in the center to swap.
- **Resize hotkeys.** Alt+= grows the focused window, Alt+- shrinks it and Alt+0 resets it. You can hold a key to repeat, and set the step size.
- **Drag preview.** While you drag a tiled window, MultiWM shows where it will land. You can change the opacity, outline, corner radius, app icon size and fade time.
- **Clearer hotkey feedback.** If another program already uses one of MultiWM's shortcuts, a toast names that program. A hotkey that can't do anything now tells you why.
- **Support for the MultiWM Companion mod.**

**Changes**
- "Set Master Window" (Alt+M) is now **Layout Action**. It rotates the focused split in BSP and still promotes the focused window in other layouts.
- "Adaptive Dwindle" settings are now **Adaptive Split** settings and apply to BSP as well. Splits go back to normal when the extra space is no longer needed, unless you've resized a window.
- If you change the management mode with the hotkey or tray menu, it stays that way until MultiWM restarts or you change the setting.
- The Floating default size now applies whenever a window floats for the first time, not only in Automatic mode.

**Fixes and improvements**
- Windows of apps that stop responding are handled better.
- Minor bug fixes and improvements.

## 1.13.59 ([Oct 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b039ab01c4b034c0adea8c12b213192e8085bec9/mods/multiwm.wh.cpp))

- added contributing section 
- added WHAM delimiters for multi-file workflows

## 1.13.58 ([Oct 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9195db122f6e8340b19d69aa1b776a49930d8434/mods/multiwm.wh.cpp))

- Updated BSP to Dwindle layout with adaptive splits and reversible growth direction.
- Starting-layout rules based on desktop name, desktop number, or monitor.
- Number / Constraint-based tiled-window limits, including separate limits for each monitor.
- Overflow handling: float the window or move it to a new desktop with an animated switch. Optionally try another monitor first.
- Window rules to open apps on a chosen monitor or virtual desktop.
- Configurable tray-click action and an option to disable toasts.
- Improved settings with conditional fields, sliders, and file pickers on Windhawk 2.0, while remaining compatible with older versions.
- Bug fixes and improvements

## 1.13.20 ([Sep 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/de3547deee4febfd63a689621a62b6167c23de5f/mods/multiwm.wh.cpp))

* Updated the author's GitHub profile URL after the username changed from `Meteony` to `Meteoni`.
* Updated screenshot and GIF URLs to use the renamed `Meteoni/meteoni-assets` repository.

## 1.13.19 ([Aug 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/128aed34e3f45734daf90ba9c1ef8923c42f61e4/mods/multiwm.wh.cpp))

Initial release.

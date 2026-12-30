## 1.9 ([Dec 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b20aa5e3942784e9f400e0d2e5610831f6813014/mods/desktop-window-cards.wh.cpp))

- Improved: fall, rise and disappearing animations run inside the compositor (DirectComposition) on Windows 11: smoother on high refresh rate displays, almost no CPU while they play. Based on a contribution by BMS.
- New: "GPU animations" setting, to go back to the classic animation.
- Fixed: a blank entry in the exclusion list no longer hides the entries after it; full paths with forward slashes are accepted.

## 1.8.1 ([Nov 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/47e9614d53032425caead5d34b842c8125812e22/mods/desktop-window-cards.wh.cpp))

- Excluded programs: a blank entry hides the entries after it. Windhawk returns "" both for a blank array entry and past the end of the list, so the break on an empty entry ended the list at the first blank one. Every program listed after it stopped being excluded, with no warning. The loop now reads the bounded range (256 entries, only on start and on reload) and skips blank entries.
- Excluded programs: normalization. \r/\n are trimmed along with spaces and quotes, / is accepted in full paths (C:/Program Files/...), and duplicate entries are ignored.
- Worker: no busy loop on init failure. If the frame timer can't be created, handles[0] is null and MsgWaitForMultipleObjectsEx fails immediately, so the loop spins at 100% CPU. The worker now checks the window classes, controller and frame timer before it starts, logs which one failed, and leaves the loop on WAIT_FAILED.

THANKS TO @MayconDIS

## 1.8 ([Oct 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/15eab1d96589bcbec11e4d9e8aeb2659510e1206/mods/desktop-window-cards.wh.cpp))

- New: hold a modifier key (Shift, Ctrl or Alt) while minimizing to send the window to the taskbar without a card.
- New: option to invert the modifier key, so that only windows minimized while holding it become cards.
- New: exclusion list of programs whose windows never become cards.

## 1.7 ([Oct 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/128938b0170236340ac149a6dddb1a6860e78eee/mods/desktop-window-cards.wh.cpp))

## Desktop Window Cards 1.7

### New
- **Drag & drop onto cards** – hold a dragged file, text or image over a card and its window opens, ready for the drop, just like taskbar buttons. The app handles the drop natively (copy/move into an Explorer folder, attach to an e-mail, open in an editor...). The delay is adjustable, or 0 to disable it.
- **Multi-monitor** – dropping a card on another monitor moves its window there too, centered, while it's still minimized. It opens there however it's restored (card, taskbar, Alt+Tab). In grid layout the card joins that monitor's grid where it's dropped.
- **Grid layout (optional)** – a Task View-style grid per monitor, with cards as large as the space allows. Drag cards to reorder them; with "Remember the position of moved cards" they return to their place the next time their window is minimized.
- **Hover zoom (optional)** – resting cards grow slightly under the mouse with a springy motion and rise above their neighbors.

### Improved
- **Smoother animations** – on Windows 11, frames are synchronized with the compositor clock (`DCompositionWaitForCompositorClock`), with the high-resolution timer as fallback. Grid rearrangements use a critically damped spring, so cards that get a new destination mid-motion keep their speed instead of restarting, and falling cards are redirected mid-air without jumps.
- **Virtual desktops** – cards follow their window's virtual desktop (windows pinned to all desktops keep their card everywhere). On Ctrl+Win+Arrow switches, cards of the desktop being left are hidden at the key press instead of after the shell's slide animation, so they no longer linger on the new desktop.

### Fixed
- **Content shift when a card hands over to the restored window** – cards used the system frame metrics to crop the invisible resize borders, which don't match apps that draw their own frame (browsers, WinUI/XAML, Electron...), and assumed the wrong layout for the thumbnail source on recent Windows builds. The mod now measures each window's real borders (window rect vs. `DWMWA_EXTENDED_FRAME_BOUNDS`) when it's activated, moved or restored, and crops the thumbnail 1:1, so the card lines up with the real window to the pixel.
- If a restored window still doesn't land exactly where the card ended, the smooth-reveal snapshot fades out quickly instead of showing both images side by side, and the mismatch is logged.
- Cards no longer slide underneath other cards while being dragged.

## 1.5 ([Oct 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e720a2611fdcaad46cf05cbe608b24526a74493e/mods/desktop-window-cards.wh.cpp))

- grid layout 
- virtual desktop support

## 1.3 ([Sep 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/651e01908512da9fa4935a9ef2859741c7e69240/mods/desktop-window-cards.wh.cpp))

Initial release.

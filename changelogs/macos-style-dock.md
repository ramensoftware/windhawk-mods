## 1.2.7 ([Dec 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/61a6431a95229c312602fff9ad75eb7f1a2b8ceb/mods/macos-style-dock.wh.cpp))

* **Dock shrinks to fit:** with more apps open than fit, the icons get smaller instead of the dock running into the tray or going off-center. They grow back as apps close. With the tray hidden for good, the dock also gets the room Windows was keeping for it.
* **Sliding icons:** icons, dividers, the Recycle Bin and the dock's ends now ease into their new places as apps open, close or are dragged, instead of jumping. This follows Animation Speed (0 turns it off).
* **macOS-style launch bounce** (new "MacOS Style Bounce" setting, on by default): clicking an app that isn't open bounces its icon until its window appears, up to five bounces.
* **Icons darken while pressed** (new "Shade Icons When Clicked" setting, on by default), including the Recycle Bin.
* New "Bounce Recycle Bin Icon" and "Bounce File Explorer Icon" settings, both off by default. When "Keep File Explorer First" keeps File Explorer on the far left, it no longer bounces or squishes, like Finder.
* **Custom icons for any app:** a new "App Icons" list under Custom Icons. Each entry matches an app by its ID, name or .exe.
* **Ctrl+I info card:** hover over a dock icon and press Ctrl+I to see the app's name, ID and .exe. The ID is copied; press Ctrl+I again to copy the .exe. This uses a low-level keyboard hook in Explorer that only acts on Ctrl+I and Esc while the pointer is on a dock icon.
* **New "Squircle Icons" section:** light, dark and custom tile colors, vibrance, a sheen, a glow or shadow on each side, and drop shadow spread, distance, opacity and direction. Corners can be squircle or rounded, with a radius setting. By default, tiles now get a highlight along the top and left and shading along the bottom and right.
* Custom File Explorer, Start and app icons now go in squircle tiles too, each with an "Ignores Squircle" option. With Squircle Icons on, Start shows a blue tile modeled on Windows' logo.
* **New "Tooltips" section:** color (blank now matches the dock), font (an installed font or a font file), font size, corner radius, the tail, and a glow or shadow on each side.
* **Mac border:** each side has its own glow or shadow color, opacity and size, following the corners round, on both the dock and the tray.
* **Start and the tray's menus:**
  * Start opens centered on the screen, fading in as it grows. Search typed into Start opens in its place.
  * Quick Settings and the Notification Center open at the right edge just above the dock and slide in from the right. Sliding in from the right needs Windows 11 26H2 for Quick Settings.
  * Their drop shadows are removed.
  * A new "Start and Tray Menus" section turns either part off.
  * To do this, the mod now also loads into StartMenuExperienceHost.exe, SearchHost.exe, ShellHost.exe and ShellExperienceHost.exe. It stays out of them when the matching setting is off.
* Quick Settings and the clock now open from a click anywhere on them, including the gaps between their icons.
* With "Use High Resolution Icons" on, apps that only give Windows a small icon now get Start's icon or an enlarged one, instead of a tiny one.
* A newly opened app's icon now appears once its tile is ready, instead of showing Windows' icon first.
* **Liquid Glass:** now works on HDR screens, matched to their SDR content brightness. The Lens style also stretches what's just inside the fold, as on macOS.
* **Liquid Glass fixes:**
  * The mouse pointer no longer shows in the glass.
  * If capturing or drawing fails on one screen, only that screen falls back to frosted glass, and it tries again later.
  * Capture now works on PCs that only allow the newer screen-capture API.
* Fixed squircle tiles flickering as an app's windows open and close.
* Fixed tiles showing the wrong app's icon when the taskbar reuses a button for another app.
* Fixed a thin light line along the bottom of some tiles.
* Tooltips and tiles are now drawn with Direct2D and DirectWrite instead of GDI+.
* **Settings changes for existing users:**
  * "Keep Icons Still" is replaced by "Windows Bounce and Squish", which is off by default. Windows' own icon bounce is now off unless you turn it on.
  * "Squircle Icons" and "Squircle Color" moved to the new Squircle Icons section.
  * "Additional Settings" (the glow and tooltip color) was removed.
  * The moved and removed values aren't carried over, so set them again if you had changed them.

## 1.2.0 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7454669d26ffd162e4a663d4e420069b70227117/mods/macos-style-dock.wh.cpp))

* New: Liquid Glass (off by default). The dock's rim bends what's behind it like real glass, instead of only a frosted blur. Turn it on by picking Lens, Reflection or Stretch in "Edge Style", and adjust "Edge Depth", "Edge Strength" and its own "Liquid Glass Blur".
* Liquid Glass has two downsides: it trails the screen behind the dock by a frame or two, and while it's on, the taskbar is hidden from screenshots, screen recordings and screen sharing. If either is a problem, set "Edge Style" to Off for the plain frosted glass.
* New shortcuts while Liquid Glass is on: Win+Ctrl+Shift+G freezes the glass so the taskbar shows up in screen captures, and Win+Ctrl+Shift+K turns Liquid Glass off at once in an emergency, until the mod's settings are saved again.
* New: the system tray gets a background. By default it matches the dock (its glass, Liquid Glass, border and glow) as a smaller pill. Turn off "Match Dock Style" to give it its own color, opacity, blur and border. "Tray Padding" sets the room around its icons and clock.
* New: per-pixel brightness limits behind the dock and the tray, on by default at 80, so bright windows behind them are dimmed and the tray's clock and icons stay readable. Under dark text it becomes a minimum brightness instead.
* The tray's text and icon shadow can now be adjusted: color, opacity, blur and offset.
* The tray now slides in and out of its hot corner without fading.
* New dock options: "No Background", a Custom border (color, width and opacity), and None for "App Activity Indicators".
* New dividers: one before the Recycle Bin (on by default), and up to 5 more at positions of your choice with "Custom Index Dividers".
* New "Keep Icons Still" option, which turns off the bounce Windows gives icons as apps open, close, minimize or are restored.
* Start can now stay in the dock: turn off "Hide Windows Start Button" to keep it at the front, with Windows' icon or your own ("Start Menu Icon").
* "Squircle Color" has new options: Always Light, Prefer Light, Prefer Dark and Always Dark.
* Custom icons now accept Mac .icns files as well as PNG and other images, at any size. Each icon now has a single "Margins" setting (-50 to 50) instead of a margin and a size.
* Squircle icons: fixed icons showing another app's icon and icons that never got their tile. As a last resort, a tile is now made from the app's icon as Start shows it.
* Fixed the dock and hot corners staying blocked after an exclusive full screen game was minimized or switched away from.
* Settings are reorganized into new groups (Dock Size, Dock Color, Liquid Glass, Tray Color, Dock Items, Custom Icons, Hot Corners, Additional Settings). Settings saved in 1.1.2 don't carry over, so the mod starts from its defaults once. This is intended.
* New defaults: "Magnification" 60 (was 70), "Dock Glow Spread" 8 (was 6), "Dock Glow Opacity" 63 (was 60).
* The readme has a new Liquid Glass section near the top, links to macOS icon resources, and a new section on the system tray.

## 1.1.2 ([Nov 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/eb317fa97233903f7cf5e1cb5d703debe7ecb248/mods/macos-style-dock.wh.cpp))

* New: macOS-style app name labels on hover
* New: hot corners for Task View or Start (bottom left) and the system tray (bottom right)
* New: Auto-hide, either Off, On, or Hybrid (hides while a window is maximized or snapped)
* New: in Hybrid, a window dropped with its title bar under the dock moves back up
* New: Task View hides the dock and shows its row of desktops at the bottom
* New: squircle icons, drawing app icons as macOS-style tiles, with a Squircle color setting
* New: your own File Explorer and Recycle Bin icons from image files, with margin and size settings; they're named Finder and Trash
* New: running indicator styles: round dots, Hybrid dots, or Windows 11's own
* New: dock edge styles (macOS, Standard, None) with an adjustable inner glow
* New: custom dock color, spacing settings and a high resolution icons setting
* New: soft shadow on the system tray's icons and clock
* New: "Keep File Explorer first" setting, on by default; turn it off to leave your pinned order alone
* New: ARM64 builds (not yet tested on an ARM64 PC)
* Improved: Apple's squircle corners on the dock
* Improved: round running dots, the same size at any dock size
* Improved: File Explorer is now truly moved first and stays there
* Improved: smoother dragging; apps stay between File Explorer and the Recycle Bin, and nothing jumps on release
* Improved: the app name label uses less CPU while icons animate
* Improved: the log names any feature whose hook failed to install
* Improved: rewritten readme, with a "Will it work on my PC?" compatibility guide
* Changed: Start is no longer in the dock; use the bottom-left corner or the Windows key
* Changed: window previews open on click; turn on "Window previews" to also show them on hover
* Changed: magnifying over maximized windows is always on; Auto-hide replaces "Magnify over windows"
* Changed: "Tint" is now "Opacity", with new defaults for size, magnification, blur, color and the divider after File Explorer
* Fixed: clicks and file drops on the Recycle Bin now work wherever its label shows
* Fixed: at Size 40 and below, clicking near an icon's edge could open the app next to it
* Fixed: the tray keeps the taskbar's height on SystemTray.dll 2609.4001 and later
* Fixed: the system tray kept the dock's height after turning the mod off
* Fixed: the taskbar could end up behind windows at startup

## 1.0 ([Oct 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c89ca2c9981682990720394ed651bcc0d5d717d5/mods/macos-style-dock.wh.cpp))

Initial release.

## 1.0.5 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/33f1b8ef309ea9636ab9a26246d2c7255f99cae3/mods/file-explorer-content-animation.wh.cpp))

* Fixed the folder area flashing black during navigation on monitors with HDR or automatic color management (#8714).
* Fixed the background briefly turning solid during navigation with the Blur effect of Windows 11 File Explorer Styler or Translucent Windows.
* The animations now use a frozen DWM thumbnail of the window instead of a screen capture, which is also faster. Screen capture is kept only as a fallback, and for the Blur effect.
* Page transitions: going back, forward or up now slides the previous folder out before the new one slides in.
* Refreshing, sorting or grouping a folder, and changing the icon size or the view mode, now use the content transition of the Windows theme. Ctrl + mouse wheel keeps the native behavior.
* Expanding and collapsing groups now uses the Windows theme duration and easing instead of linear motion (x64 only).
* Staggered item reveal: files added to the open folder and the box for renaming now animate in, and the other items and group headers slide to their new places when files are added or deleted.
* Staggered item reveal: the add and delete animations now read their timing from the Windows theme.
* Fixed items that were only updated being animated as if they had been deleted.

## 1.0.4 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/302773b14cbaf9993c514ad7fe7c7e7578aafb77/mods/file-explorer-content-animation.wh.cpp))

* Fix wrong colors in the fade and at the end of the animation with HDR or Windows automatic color management: the screen copy now keeps the display's color format.
* Opening a new window no longer fades out a copy of whatever was behind it, or a black frame.
* Deleting items no longer darkens the list background and the column header with translucent backgrounds such as the Win32 UI Modernizer's Mica pane.
* Updated the author's GitHub username to DanIsOnGit and the preview GIF URL.

## 1.0.3 ([Nov 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9b70a24771cfbad240c70881b7b1e97baf57b20a/mods/file-explorer-content-animation.wh.cpp))

- Keep DirectUI text visible during animations: in light mode it could vanish or turn into faint white artifacts until the animation ended.
- Move only the scrollable area on page entrance, so the column header no longer turns opaque or changes color during the animation with translucent backgrounds.
- Hand the content back under a copy that follows the scroll when scrolling during an animation, so it no longer flashes empty, also with smooth scrolling mods.
- Add an optional Styler text compatibility setting, off by default. It's only needed if the text changes after the animation ends with the entire-window effect of Windows 11 File Explorer Styler.

## 1.0.2 ([Oct 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a0fb63a19b61b5169b38433d5b72357cd84d9f3e/mods/file-explorer-content-animation.wh.cpp))

- Rewrote most of the mod: DirectUI pages now animate through DirectUI's standard layer mechanism and run on the compositor, staying smooth while thumbnails and large folders load.
- New WinUI defaults: 450 ms timeline and 140 DIP entrance; entering a folder uses the entrance transition.
- Optional staggered item reveal with WinUI AddDelete curves, plus a short exit for deleted items.
- Pages wait for the first files to appear instead of animating an empty view.
- Clicking or pressing a key finishes the animation quickly; scrolling hands the content back at once, including with smooth scrolling mods.
- The mod no longer loads in the Control Panel process.
- The DirectComposition fade now also plays when opening Explorer, new tabs and the navigation pane.

## 1.0.1 ([Jun 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ff269b026fa0e4628a625cbfb59da891642bb872/mods/file-explorer-content-animation.wh.cpp))

- GPU-accelerated fade - The fade effect now uses a DirectComposition overlay capturing the previous folder's content (including Mica/Acrylic). The overlay fades out on the GPU compositor thread, fully independent of CPU load from thumbnail rendering.
- Page transitions - Detects the navigation type and applies a different animation for each context:
Entrance (slide up) - Opening Explorer, new tabs, and general navigation.
Enter folder (short fast slide from right) - Navigating into subfolders.
Back slide (slide from left) - Going back via button, breadcrumb, or Up arrow.
Forward slide (slide from right) - Going forward after going back.
Reverse direction - Content can slide down instead of up.
- Navigation pane animation - The nav pane tree slides in from the left when opening Explorer or a new tab.
- Property page animation - Animates tab switching in folder and file Properties windows.
- Requires symbol resolution on explorerframe.dll (handled automatically by Windhawk).

## 1.0 ([Mar 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d474c7f1b77392ec9794d915f1b707a54e81164d/mods/file-explorer-content-animation.wh.cpp))

Initial release.

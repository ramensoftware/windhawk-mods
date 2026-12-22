## 1.2.0 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2d42bd08504aab91e9c2ba95db6ed89c80856618/mods/explorer-new-look.wh.cpp))

- Expand folders in This PC: an arrow next to each drive in the sidebar shows its folders as a tree, like File Explorer's navigation pane (on by default)
- Show folder sizes in the file list: the Size column shows the size of folders on local drives too, counted in the background (off by default)
- Show organizational OneDrive: your work or school OneDrive and your organization's synced folders in the sidebar after This PC (off by default)

## 1.1.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8cb3ebc771c060e67c997acef2d94326546fa4fb/mods/explorer-new-look.wh.cpp))

### New
- Terminal (beta): a terminal in the current folder below the file list, opened with the new terminal button or Ctrl+`. Command Prompt, Windows PowerShell, PowerShell 7, WSL or Git Bash, with a shell picker in its header, and optionally the font and colors of your Windows Terminal profile. Off by default (Show the terminal button (beta)).
- Which program is using a file: when File Explorer says a file or folder is in use, a second window lists the programs using it with their paths, and can end them and try again, or open Task Manager.
- Languages: the mod is now in English, German, Spanish, French, Italian, Polish, Portuguese, Romanian and Russian, or follows the Windows display language (Language on the General page). Windhawk's settings page for the mod is translated too.
- Hide parts of the header: the address bar, the search box and the command bar can each be hidden, and the address bar can show the full path as text instead of the breadcrumb.
- Color mode: dark (default), light, or follow Windows, whatever the Windows app mode is.
- AMOLED theme: a solid, pure black panel in dark mode.
- Home page address row: an Up button and an editable address bar that opens folders, files, programs and URLs. Up, the mouse back button, a swipe or a double-click on empty space returns to the folder Home was opened from.
- Touchpad swipe navigation: swipe sideways with two fingers to go back or forward.
- Folder sizes: the item count bar includes the size of selected folders, counted in the background.
- Git pull and push in the branch popover, with ahead/behind arrows, tooltips and a result or conflict banner.
- Sidebar:
  - OneDrive, Network and other devices (WSL, Phone Link, cloud providers) after This PC, all off by default.
  - Hidden drives to hide drive letters from This PC.
  - An "Open This PC" button on the This PC header.
  - Drop files and folders on a favorite to move or copy them into it, like in the navigation pane.
  - Separators after This PC and after the shelf.
- Shelf:
  - Select several items with Ctrl/Shift+click and drag them out together.
  - Choose whether dragging out moves or copies, and whether moved files are cleared from the shelf.
  - Show the shelf at the bottom pins it above the Settings button.
- Tabs alignment: line the tabs up with the window or with the content panel.
- Navigation buttons position: main view, sidebar or tab row.
- Modern drive usage bars color: a custom color for the drive bars.
- Turn off the change file extension warning (off by default).

### Changed
- The Layout settings page is now called General.
- Sharper text in the sidebar and panel, and full-opacity text in dark mode.
- The "Open Remote URL" row in the Git popover is now an icon button with the URL in its tooltip.
- Navigation buttons position replaces the "navigation buttons in the sidebar" checkbox. Your old choice is kept.
- The Forest theme was removed. If you used it, you now get Green.

### Fixed
- Tabs no longer move by a pixel on hover.
- File Explorer's own context menu no longer opens as well as the custom one.
- Pinned favorites show "Unpin from Quick access" instead of "Pin to Quick access" in their context menu.
- Light mode: the address bar and search box get a faint fill, and the panel keeps its rounded top corners.
- Header rows are no longer squeezed after the mod reloads.

## 1.0.0 ([Dec 9, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a13a4fe2d56b770ddc71168aff9cdd29208092e0/mods/explorer-new-look.wh.cpp))

Initial release.

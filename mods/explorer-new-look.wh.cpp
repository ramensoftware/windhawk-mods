// ==WindhawkMod==
// @id              explorer-new-look
// @name            Explorer New Look
// @description     A modern Windows 11 File Explorer layout: a Mica sidebar with a Home page, favorites, drives and a shelf, a rounded content panel, themes, a custom context menu and the git branch
// @version         1.0.0
// @author          DanRotaru
// @github          https://github.com/DanRotaru
// @donateUrl       https://buymeacoffee.com/widget/page/danrotaru
// @homepage        https://dan13.me/
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lcomdlg32 -ld2d1 -ldwmapi -ldwrite -lgdi32 -lmsimg32 -lole32 -loleaut32 -lpropsys -lruntimeobject -lshell32 -lshlwapi -lshcore -luser32 -luuid -lurlmon -luxtheme -lwindowscodecs
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer New Look

Give the **Windows 11 File Explorer** a modern two-part layout: a **Mica sidebar** with your Home page, favorites, drives and a shelf, and a **rounded content panel** with the address bar, the command bar and a roomier file list.

![Explorer New Look](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/explorer-new-look/screenshots/main.webp)

Designed for Windows 11 24H2 / 25H2 / 26H2 with the WinAppSDK (WinUI 3) File Explorer.

---

## Features

- **Mica sidebar** - replaces the navigation pane with Home, your Quick access **favorites** as a grid of tiles, your **drives**, a **shelf** and a Settings button. Collapse it to an icon rail with the button left of the tabs or **Ctrl+B**, or hide every section to keep only the panel.
- **Your own Home page** - pin folders, files, apps, commands and websites, grouped by type, with custom names, icons, arguments and *Run as administrator*.
- **Rounded content panel** - holds the address bar, the command bar and the file list, with the backdrop showing through it and around it.
- **Themes** - 20 accent and tint themes (Windows, Arke orange, Blue, Ocean, Midnight, Mocha, Onyx, Slate, …) on top of Mica, Mica Alt or Acrylic.
- **Shelf** - drop files on it from any window and drag them out again into another folder later.
- **Custom context menu** - **Alt+right-click** in the file list for your own menu of programs, folders, URLs and built-in actions, with placeholders for the selection and the current folder.
- **Git branch** - the branch of the current folder at the bottom left of the panel. Click it to search, switch, create or fetch branches.
- **Item count bar** - `14 items   5 selected · 5.6 KB` at the bottom of the panel, with Details and Large icons view buttons.
- **Roomier rows & rounded selections** - extra row padding in the Details, List and Content views, and rounded hover, selection and drag-selection rectangles in the accent color.
- **Home-style drag image** - dragged files follow the pointer as a rounded tile with their icon and name instead of File Explorer's white box.
- **Modern drive usage bars** - thin rounded bars in the accent color in This PC, red when a drive is nearly full.
- **Double-click empty space to go up** - opens the parent folder.
- **Default folder & single window** - open new windows on Home, This PC or a folder of your choice, and optionally open folders as tabs of the existing window.
- **Split view (beta)** - two panes side by side in one window.
- **Settings window** - a Windows 11 (WinUI 3) style settings window, opened from the sidebar, with import / export of your settings.

---

## Home page

**Home** in the sidebar opens the mod's own Home page in the panel. Use **Add** or right-click empty space to add folders, files, apps, commands or websites, or drop folders and files on the page or on the Home button in the sidebar. A new install starts with a few examples (C:\\Program Files, Notepad, a Command Prompt in C:\\ and two websites), which can be removed.

![Home page](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/explorer-new-look/screenshots/home.gif)

- Items are grouped into Folders, Apps, Files, Commands and Websites, or shown all together (choose with the dropdown next to **Add**).
- Double-click an item to open or start it. Select items with a click, Ctrl+click or by dragging a rectangle over them, and drag items to reorder them.
- Right-click an item for *Run as administrator*, *Remove* and *Properties*: target, arguments, start folder, a custom label, a custom icon, *Run as administrator* and how the window starts (normal, minimized, maximized or hidden).
- A custom icon can be an image, app or `.ico` file, `favicon:https://example.com` for a website's icon (on any item), or `glyph:E734` from Segoe Fluent Icons. Favicons are downloaded from the website itself and cached in `%LOCALAPPDATA%\ExplorerNewLook\Favicons`.

---

## Sidebar

- **Favorites** are the folders pinned to Quick access. Click one to open it in the current tab, middle-click to open it in a new window, and right-click for its shell context menu (including *Unpin from Quick access*). Drop folders on the favorites to pin them, and drag a favorite to move it; the order is kept by the mod (newly pinned folders go last). Show them as a grid or a list, with or without names.
- **This PC** lists your drives (collapsible), and optionally your user name above them, which opens your profile folder.
- **Shelf** - see below.
- **Settings** opens the mod's settings window.
- Right-click empty space in the sidebar, or Home, to show or hide Home, the favorites, This PC, the shelf and the Settings button. With all sections turned off, the sidebar is only as wide as the rail, and collapsing it hides it completely.
- The current folder is highlighted, and the mouse wheel scrolls the sidebar when it doesn't fit.

![Sidebar customization](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/explorer-new-look/screenshots/sidebar-customization.gif)

---

## Themes

Pick a theme from the gallery of tiles at the top of the **Appearance** page. A theme sets the accent color (selection, highlights) and the tint of the sidebar, the top bar and the file list: Windows (system accent, neutral backdrop), Arke orange, Blue, Indigo, Purple, Pink, Red, Amber, Green, Teal, Graphite, Ocean, Forest, Sunset, Midnight, Mocha and Darken. The solid File Explorer, Onyx and Slate themes cover the backdrop instead of tinting it.

The window backdrop can be Mica, Mica Alt, Acrylic or File Explorer's own, and the backdrop darkness, panel style (dark or light), panel darkness, spacing, corner radius and color are all adjustable.

![Themes](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/explorer-new-look/screenshots/themes.gif)

---

## Shelf

The shelf is a temporary holding area: drop files on it from any window, then drag them out again into another folder. Double-click a shelf item to open it, right-click for more options. The shelf is shared by all File Explorer windows and is cleared when File Explorer restarts.

![Shelf](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/explorer-new-look/screenshots/shelf.gif)

---

## Custom context menu

Hold **Alt** and right-click (or middle-click, when turned on) in the file list to show your own menu instead of File Explorer's. The click selects items the same way a normal right-click does, and the menu works on the selection (or on the current folder when nothing is selected).

Hold **Ctrl+Alt** and right-click to show File Explorer's own context menu, even when a menu-replacing extension such as Nilesoft Shell is installed (can be turned off at the end of the **Custom Context Menu** page).

![Custom context menu](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/explorer-new-look/screenshots/custom-context-menu.gif)

Edit the items on the **Custom Context Menu** page of the settings window: select an item in the list to edit it below, drag items to reorder them, use the buttons above the list to add, move, duplicate or delete items, or restore the defaults, and **Save**. The same list is also in Windhawk's settings for the mod (**Custom context menu items**). Each item has an action:

* **Run a program** with arguments, started in the current folder, optionally as administrator.
* **Open** a folder (in the current tab), a file or a URL.
* **Copy path**, **Copy name**, **New folder**, **New text document**, **Show hidden items**, **Show file name extensions**, **Refresh**, **Properties**, and **Separator**.

Items can be shown always or only for a selection, no selection, only files or
only folders, and grouped into submenus by giving them the same submenu name.

### Placeholders

The program, path and arguments can use:

* `%folder%` - the current folder.
* `%selected%` - all selected items, each in quotes.
* `%first%` - the first selected item.
* `%name%` - its name.
* `%path%` - the first selected item, or the current folder when nothing is selected.
* `%count%` - the number of selected items.
* Environment variables such as `%USERPROFILE%`.

---

## Git branch

When Git is installed and the current folder is in a Git repository (local drives only), the Git icon and the branch are shown at the bottom left of the panel. Click it for a popover listing the local and remote branches: search, switch to a branch, create a new one or fetch.

![Git branches](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/explorer-new-look/screenshots/git-branches.gif)

---

## Split view (beta)

Off by default: turn on **Show the split view button (beta)**. The button in the bottom right corner of the panel, after the view buttons, shows the current folder in two panes side by side. The right pane is a new tab opened to the same folder (both tabs show in the tab row), with an address row of its own (back, forward, up, refresh and the path); the left pane keeps File Explorer's address bar and command bar. Keyboard shortcuts and the mouse's back and forward buttons work in either pane. Drag the gap between the panes to resize them, or double-click it to make them the same width again. Click the button again to close the right pane. This feature is still being tested and may not work well in every case.

---

## Settings window

**Settings** in the sidebar opens a Windows 11 (WinUI 3) style settings window with the settings grouped into pages: **Layout**, **Appearance**, **Sidebar**, **File list** and **Custom Context Menu**. Its left pane also has **Import** and **Export** (YAML or JSON files) and **Donate**.

The window edits the same settings as Windhawk, so both always show the same configuration. Windhawk stores mod settings in a protected registry key, so **Save** shows an administrator (UAC) prompt, and File Explorer applies the new settings right after. The portable version of Windhawk isn't supported by the window.

---

## How it works

- The File Explorer window's frame is extended into the client area (`DwmExtendFrameIntoClientArea`) and the system backdrop is set to Mica. With a translucent panel, the file list is drawn as a translucent layer over the backdrop; at 100% opacity only the area around the panel is glass.
- A child window drawn with Direct2D covers the sidebar and the panel's bottom edge. The tab windows (`ShellTabWindowClass`) are shifted so that the native navigation pane and status bar end up under it.
- The address bar and the command bar get a margin and the panel's background in File Explorer's XAML. The XAML root is found through the same `FileExplorerExtensions.dll` symbols as [Explorer Command Bar](https://windhawk.net/mods/explorer-command-bar), not XAML Diagnostics, so it coexists with Windows 11 File Explorer Styler.
- Rounded selections replace the `ListView` list-item theme parts drawn by DirectUI, and the drag-selection rectangle is drawn instead of DirectUI's `UIMarqueeSelector`.
- Rows get extra padding just before `ItemRowLayout` measures them (`ExplorerFrame.dll` symbols).

---

## Notes

- If the address bar and command bar can't be found (for example on a different File Explorer version), the sidebar starts below them instead and the rest of the mod keeps working.
- Extra row padding applies to rows laid out after the mod is enabled. Rows that were already shown return to their normal height when you navigate away after disabling the mod.
- **Windows 11 File Explorer Styler**: themes or a translucent background effect on the *entire window* change the same parts of the window. Turn the Styler's translucent background effect off (or limit it to the File Explorer frame) while using this mod.

---

### Author

* **Created and maintained by DanRotaru ([GitHub](https://github.com/DanRotaru)).**
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showSettings: true
  $name: Show the Settings button
  $description: >-
    The Settings button at the bottom of the sidebar, which opens the mod's
    settings window
- sidebarWidth: 200
  $name: Sidebar width
  $description: In pixels at 100% scaling
- theme: windows
  $name: Theme
  $description: >-
    The accent color (selection, drop zones, highlights) and the tint of the
    sidebar, the top bar and the file list. Windows follows the system accent
    color and keeps the backdrop neutral. File Explorer, Onyx and Slate are
    solid: they cover the backdrop (no Mica) with fixed colors; File Explorer
    uses its own colors and the system accent. The panel color and selection
    color settings override it.
  $options:
  - windows: Windows
  - arkeOrange: Arke orange
  - blue: Blue
  - indigo: Indigo
  - purple: Purple
  - pink: Pink
  - red: Red
  - amber: Amber
  - green: Green
  - teal: Teal
  - graphite: Graphite
  - ocean: Ocean
  - forest: Forest
  - sunset: Sunset
  - midnight: Midnight
  - mocha: Mocha
  - darken: Darken
  - explorer: File Explorer
  - onyx: Onyx
  - slate: Slate
- backdrop: mica
  $name: Window backdrop
  $options:
  - mica: Mica
  - micaAlt: Mica Alt
  - acrylic: Acrylic
  - default: Keep File Explorer's backdrop
- backdropDarkness: 15
  $name: Backdrop darkness
  $description: >-
    Darkens (or in light mode lightens) the backdrop behind the sidebar and the
    tabs, in percent
- panelStyle: dark
  $name: Panel style
  $description: >-
    The backdrop shows through the panel, including the file list (dark
    mode). Dark: darker than the backdrop. Light: a bit lighter.
  $options:
  - dark: Dark
  - light: Light
- panelDarkness: 65
  $name: Panel darkness
  $description: For the Dark panel style, in percent
- panelGap: 4
  $name: Panel spacing
  $description: Space between the content panel and the right and bottom edges of the window, in pixels at 100% scaling
- panelRadius: 8
  $name: Panel corner radius
- panelColor: ""
  $name: Panel color
  $description: >-
    Background of the panel as RRGGBB. Leave empty to match the file list
    (191919 in dark mode, FFFFFF in light mode).
- headerInPanel: true
  $name: Move the address bar and command bar into the panel
  $description: >-
    Uses File Explorer's own address bar and command bar, and draws the tabs
    as rounded pills
- showStatusBar: true
  $name: Show the item count at the bottom of the panel
- showGitBranch: true
  $name: Show the git branch at the bottom of the panel
  $description: >-
    The Git icon and the branch of the current folder in the bottom left
    corner of the panel, when Git is installed and the folder is in a Git
    repository
- showViewButtons: true
  $name: Show the view buttons at the bottom of the panel
  $description: >-
    Details and Large icons buttons in the bottom right corner of the panel
    (not shown in This PC)
- showSplitButton: false
  $name: Show the split view button (beta)
  $description: >-
    A button in the bottom right corner of the panel which shows two folders
    side by side. Still in testing.
- navButtonsInSidebar: false
  $name: Navigation buttons in the sidebar
  $description: >-
    Moves the back, forward, up and refresh buttons next to Home in the
    sidebar, making the address bar longer
- navButtonGap: -10
  $name: Gap between the navigation buttons
  $description: >-
    Extra space between the back, forward, up and refresh buttons, in pixels.
    Negative values bring them closer together.
- sidebar:
  - showHome: true
    $name: Show Home
    $description: >-
      The Home button at the top of the sidebar (and the separator below it)
  - showFavorites: true
    $name: Show favorites
  - showFavoritesLabel: false
    $name: Show the Favorites label
  - favoritesLayout: grid
    $name: Favorites layout
    $options:
    - grid: Grid of tiles
    - list: List
  - favoriteColumns: 3
    $name: Favorite columns
    $description: For the grid layout
  - favoriteLabels: true
    $name: Show favorite names
    $description: For the grid layout. Hidden names show as tooltips.
  - favoriteSpecialIcons: true
    $name: Show special icons
    $description: >-
      Colored icons for Desktop, Downloads, Documents, Pictures, Videos and
      Music instead of the regular folder icons.
  - showDrives: true
    $name: Show This PC
  - showUserFolder: false
    $name: Show the user item in This PC
    $description: >-
      Your user name above the drives; click it to open your profile folder
  - showShelf: true
    $name: Show the shelf
  $name: Sidebar
- separators:
  - afterHome: true
    $name: After Home
  - afterFavorites: false
    $name: After the favorites
  - afterNavigationBar: false
    $name: Between the address bar and the command bar
  - afterCommandBar: true
    $name: Below the command bar
  $name: Separators
- itemFont: ""
  $name: Item font
  $description: >-
    Font family of the file list (e.g. Segoe UI Variable Text). Leave empty to
    keep File Explorer's font
- itemFontSize: 0
  $name: Item font size
  $description: In points. 0 keeps File Explorer's size
- itemPadding:
  - left: 2
    $name: Left
  - right: 2
    $name: Right
  - top: 4
    $name: Top
  - bottom: 4
    $name: Bottom
  $name: Item padding
  $description: >-
    Added inside each row of the Details and List views, in pixels at 100%
    scaling. 0 keeps File Explorer's spacing.
- selection:
  - rounded: true
    $name: Rounded selection
  - radius: 6
    $name: Selection corner radius
  - color: ""
    $name: Selection color
    $description: RRGGBB. Leave empty to use the Windows accent color.
  - roundedMarquee: true
    $name: Rounded drag-selection rectangle
  $name: Selection
- homeStyleDragImage: true
  $name: Home-style drag image
  $description: >-
    Files and folders dragged from the file list follow the pointer as a
    rounded tile with their icon and name, like on the Home page, instead of
    File Explorer's white box
- modernDriveBars: true
  $name: Modern drive usage bars
  $description: >-
    Draws the drive usage bars in This PC as thin rounded bars in the accent
    color
- doubleClickUp: true
  $name: Double-click empty space to go up
  $description: >-
    A double-click on an empty part of the file list opens the parent folder
- defaultFolder: explorer
  $name: Default folder
  $description: >-
    What new File Explorer windows and tabs open to, instead of the folder set
    in File Explorer's "Open File Explorer to" option
  $options:
  - explorer: File Explorer's setting
  - home: Home (the mod's Home page)
  - thisPC: This PC
  - custom: A specific folder
- defaultFolderPath: ""
  $name: Specific folder
  $description: >-
    For "A specific folder". A path or a shell: location; environment
    variables such as %USERPROFILE% can be used.
- singleWindow: false
  $name: Use a single File Explorer window
  $description: >-
    Folders opened from outside File Explorer open as tabs of the open window
- customMenu: true
  $name: Custom context menu (Alt+right-click)
  $description: >-
    Hold Alt and right-click in the file list to show your own menu instead of
    File Explorer's. Its items are set below.
- customMenuMiddleClick: false
  $name: Open the custom context menu with a middle-click
  $description: >-
    Shows the custom context menu without holding Alt, replacing File
    Explorer's middle-click (open in a new tab).
- customMenuItems:
  - - name: Open in Terminal
      $name: Name
      $description: >-
        Text of the item. An & before a letter makes it the access key.
    - action: run
      $name: Action
      $options:
      - run: Run a program
      - open: Open a folder, file or URL
      - copyPath: Copy path
      - copyName: Copy name
      - newFolder: New folder
      - newTextFile: New text document
      - toggleHidden: Show hidden items (on/off)
      - toggleExtensions: Show file name extensions (on/off)
      - refresh: Refresh
      - properties: Properties
      - separator: Separator
    - command: wt.exe
      $name: Program or path
      $description: >-
        For "Run a program" and "Open". Placeholders and environment variables
        such as %USERPROFILE% can be used.
    - arguments: '-d "%folder%"'
      $name: Arguments
      $description: >-
        For "Run a program". Placeholders: %folder% the current folder,
        %selected% all selected items (each in quotes), %first% the first
        selected item, %name% its name, %path% the first selected item or else
        the current folder, %count% the number of selected items.
    - showFor: always
      $name: Show
      $options:
      - always: Always
      - selection: When items are selected
      - noSelection: When nothing is selected
      - files: When only files are selected
      - folders: When only folders are selected
    - submenu: ""
      $name: Submenu
      $description: >-
        Items with the same submenu name are grouped into a submenu. Leave
        empty to show the item in the main menu.
    - icon: ""
      $name: Icon
      $description: >-
        An .ico, .exe or .dll file with an optional ",index", for example
        "shell32.dll,4", or a shell item such as
        "shell:AppsFolder\Microsoft.WindowsTerminal_8wekyb3d8bbwe!App". Empty
        picks one automatically (the program's icon for "Run a program" and
        "Open"); "none" shows no icon. A submenu shows the icon of its first
        item.
    - admin: false
      $name: Run as administrator
      $description: For "Run a program"
  - - name: Command Prompt
    - action: run
    - command: cmd.exe
    - arguments: ""
    - showFor: always
    - submenu: Open shell here
    - icon: ""
    - admin: false
  - - name: PowerShell
    - action: run
    - command: powershell.exe
    - arguments: -NoExit
    - showFor: always
    - submenu: Open shell here
    - icon: ""
    - admin: false
  - - name: PowerShell (administrator)
    - action: run
    - command: powershell.exe
    - arguments: '-NoExit -Command "Set-Location -LiteralPath ''%folder%''"'
    - showFor: always
    - submenu: Open shell here
    - icon: ""
    - admin: true
  - - name: Open with Notepad
    - action: run
    - command: notepad.exe
    - arguments: '"%first%"'
    - showFor: files
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: ""
    - action: separator
    - command: ""
    - arguments: ""
    - showFor: always
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: Copy path
    - action: copyPath
    - command: ""
    - arguments: ""
    - showFor: always
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: Copy name
    - action: copyName
    - command: ""
    - arguments: ""
    - showFor: selection
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: ""
    - action: separator
    - command: ""
    - arguments: ""
    - showFor: always
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: New folder
    - action: newFolder
    - command: ""
    - arguments: ""
    - showFor: noSelection
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: New text document
    - action: newTextFile
    - command: ""
    - arguments: ""
    - showFor: noSelection
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: ""
    - action: separator
    - command: ""
    - arguments: ""
    - showFor: always
    - submenu: ""
    - icon: ""
    - admin: false
  - - name: Properties
    - action: properties
    - command: ""
    - arguments: ""
    - showFor: always
    - submenu: ""
    - icon: ""
    - admin: false
  $name: Custom context menu items
- defaultMenuCtrlAlt: true
  $name: Windows context menu (Ctrl+Alt+right-click)
  $description: >-
    Hold Ctrl+Alt and right-click in the file list to show File Explorer's own
    context menu instead of the one of a menu-replacing extension such as
    Nilesoft Shell.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <array>
#include <windowsx.h>
#include <UIAutomationClient.h>

#include <commctrl.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <oleidl.h>
#include <propsys.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <urlmon.h>
#include <wincodec.h>
#include <shcore.h>

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <cmath>
#include <functional>
#include <ctime>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

// clang-format off
#pragma region winrt_hpp
#include <Unknwn.h>
#include <weakreference.h>
#undef GetCurrentTime
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Documents.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Microsoft.UI.Text.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

namespace wf = winrt::Windows::Foundation;
namespace mux = winrt::Microsoft::UI::Xaml;
namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace muxm = winrt::Microsoft::UI::Xaml::Media;
#pragma endregion
// clang-format on

////////////////////////////////////////////////////////////////////////////////
// Settings

constexpr DWORD kDwmwaSystemBackdropType = 38;
constexpr int kBackdropDefault = -1;
constexpr int kBackdropMica = 2;     // DWMSBT_MAINWINDOW
constexpr int kBackdropAcrylic = 3;  // DWMSBT_TRANSIENTWINDOW
constexpr int kBackdropMicaAlt = 4;  // DWMSBT_TABBEDWINDOW
constexpr int kBackdropNone = 1;     // DWMSBT_NONE
constexpr DWORD kDwmwaCaptionColor = 35;
constexpr COLORREF kDwmColorDefault = 0xFFFFFFFF;

// The themes: the accent color (selection, highlights) and the hue of the
// background tint (sidebar, top bar, file list), as 0xRRGGBB.
struct ColorPreset {
    PCWSTR value;
    UINT32 color;
    UINT32 tint;
    // Solid themes cover the backdrop (no Mica showing through) with exact
    // colors: the sidebar and top bar, and the panel (file list), in dark and
    // light mode. The dark panel can't be darker than File Explorer's file
    // list (0x191919): the mod only adds to its color (see GlassTint).
    bool solid = false;
    UINT32 darkBackdrop = 0;
    UINT32 darkPanel = 0;
    UINT32 lightBackdrop = 0;
    UINT32 lightPanel = 0;
    // The accent in light mode, if `color` would be too light there.
    UINT32 lightColor = 0;
    // The accent follows the system's, like the Windows theme.
    bool systemAccent = false;
};

// The first theme (Windows) follows the system accent color and has no tint.
const ColorPreset kThemes[] = {
    {L"windows", 0, 0},
    {L"arkeOrange", 0xFF8A3D, 0xFF8A3D},
    {L"blue", 0x1E88E5, 0x1E88E5},
    {L"indigo", 0x6C70E0, 0x6C70E0},
    {L"purple", 0xA55EE0, 0xA55EE0},
    {L"pink", 0xE83E8C, 0xE83E8C},
    {L"red", 0xE5484D, 0xE5484D},
    {L"amber", 0xD4860B, 0xD4860B},
    {L"green", 0x3A9A44, 0x3A9A44},
    {L"teal", 0x1E9494, 0x1E9494},
    {L"graphite", 0x7E868C, 0x7E868C},
    {L"ocean", 0x22B8E0, 0x1C6FA8},
    {L"forest", 0x6CCB5F, 0x2E7D4A},
    {L"sunset", 0xFF7A59, 0xB0407A},
    {L"midnight", 0x7AA2FF, 0x2C3AA8},
    {L"mocha", 0xD39A62, 0x8A5A3C},
    // Neutral near-black surfaces with a light gray accent (shadcn/ui-like).
    {L"darken", 0xD4D4D4, 0x0A0A0A, false, 0, 0, 0, 0, 0x404040},
    // File Explorer's own colors without Mica, with the system accent.
    {L"explorer", 0, 0, true, 0x202020, 0x191919, 0xF3F3F3, 0xFFFFFF, 0,
     true},
    // Black sidebar and top bar (OLED), light gray accent.
    {L"onyx", 0xE5E5E5, 0, true, 0x000000, 0x191919, 0xEDEDED, 0xFFFFFF,
     0x3A3A3A},
    // Cool blue-gray surfaces, soft blue accent.
    {L"slate", 0x8AB4F8, 0, true, 0x15181E, 0x1C2028, 0xE8ECF2, 0xFAFBFD,
     0x3A62B0},
};

bool IsSolidTheme(int theme) {
    return theme > 0 && theme < (int)ARRAYSIZE(kThemes) && kThemes[theme].solid;
}

// The index of a preset by its value, the first one if unknown.
template <size_t N>
int FindPreset(const ColorPreset (&presets)[N], PCWSTR value) {
    for (size_t i = 0; value && i < N; i++) {
        if (wcscmp(presets[i].value, value) == 0)
            return static_cast<int>(i);
    }
    return 0;
}

struct Settings {
    int sidebarWidth = 200;
    int theme = 0;
    int backdrop = kBackdropMica;
    int backdropDarkness = 15;
    bool panelTranslucent = true;  // The Mica panel style.
    int panelDarkness = 65;

    int panelGap = 4;
    int panelRadius = 8;
    bool panelColorAuto = true;
    COLORREF panelColor = RGB(0x19, 0x19, 0x19);
    bool headerInPanel = true;
    bool roundedTabs = true;
    bool showStatusBar = true;
    bool showGitBranch = true;
    bool showViewButtons = true;
    bool showSplitButton = false;
    bool navButtonsInSidebar = false;
    int navButtonGap = -10;
    bool favoriteLabels = true;
    bool favoriteSpecialIcons = true;
    bool showHome = true;
    bool showFavorites = true;
    bool showFavoritesLabel = false;
    bool favoritesList = false;
    int favoriteColumns = 3;
    bool showDrives = true;
    bool showUserFolder = false;
    bool showShelf = true;
    bool showSettings = true;
    WCHAR itemFont[LF_FACESIZE] = {};  // Empty: File Explorer's font.
    int itemFontSize = 0;              // In points; 0: File Explorer's size.
    int itemPaddingLeft = 2;
    int itemPaddingRight = 2;
    int itemPaddingTop = 4;
    int itemPaddingBottom = 4;
    bool roundedSelection = true;
    int selectionRadius = 6;
    bool selectionColorAuto = true;
    COLORREF selectionColor = RGB(0x00, 0x78, 0xD4);
    bool roundedMarquee = true;
    bool modernDriveBars = true;
    bool homeStyleDragImage = true;
    bool separatorAfterHome = true;
    bool separatorAfterFavorites = false;
    bool separatorAfterNavigationBar = false;
    bool separatorAfterCommandBar = true;
    bool customMenu = true;
    bool customMenuMiddleClick = false;
    bool defaultMenuCtrlAlt = true;
    bool doubleClickUp = true;
    bool singleWindow = false;
    int defaultFolder = 0;  // kDefaultFolder*
};

constexpr int kDefaultFolderExplorer = 0;
constexpr int kDefaultFolderHome = 1;
constexpr int kDefaultFolderThisPc = 2;
constexpr int kDefaultFolderCustom = 3;

// The path of the "A specific folder" default folder; a string, so it's
// guarded like the menu items.
std::mutex g_defaultFolderMutex;
std::wstring g_defaultFolderPath;

enum class MenuAction {
    Run,
    Open,
    CopyPath,
    CopyName,
    NewFolder,
    NewTextFile,
    ToggleHidden,
    ToggleExtensions,
    Refresh,
    Properties,
    Separator,
};

enum class MenuShowFor {
    Always,
    Selection,
    NoSelection,
    Files,
    Folders,
};

struct CustomMenuItem {
    std::wstring name;
    MenuAction action = MenuAction::Run;
    std::wstring command;
    std::wstring arguments;
    MenuShowFor showFor = MenuShowFor::Always;
    std::wstring submenu;
    std::wstring icon;
    bool admin = false;

    bool operator==(CustomMenuItem const& o) const {
        return name == o.name && action == o.action && command == o.command &&
               arguments == o.arguments && showFor == o.showFor &&
               submenu == o.submenu && icon == o.icon && admin == o.admin;
    }
};

// Setting values and labels, in the order of the enums.
struct MenuActionInfo {
    PCWSTR key;
    PCWSTR label;
};
const MenuActionInfo kMenuActions[] = {
    {L"run", L"Run a program"},
    {L"open", L"Open a folder, file or URL"},
    {L"copyPath", L"Copy path"},
    {L"copyName", L"Copy name"},
    {L"newFolder", L"New folder"},
    {L"newTextFile", L"New text document"},
    {L"toggleHidden", L"Show hidden items (on/off)"},
    {L"toggleExtensions", L"Show file name extensions (on/off)"},
    {L"refresh", L"Refresh"},
    {L"properties", L"Properties"},
    {L"separator", L"Separator"},
};
const MenuActionInfo kMenuShowFor[] = {
    {L"always", L"Always"},
    {L"selection", L"When items are selected"},
    {L"noSelection", L"When nothing is selected"},
    {L"files", L"When only files are selected"},
    {L"folders", L"When only folders are selected"},
};
static_assert(ARRAYSIZE(kMenuActions) == (int)MenuAction::Separator + 1);
static_assert(ARRAYSIZE(kMenuShowFor) == (int)MenuShowFor::Folders + 1);

// Read on the windows' threads while the settings can change on another one.
std::mutex g_customMenuMutex;
std::vector<CustomMenuItem> g_customMenuItems;

Settings g_settings;
std::atomic<bool> g_unloading;
std::atomic<bool> g_darkMode{true};
std::atomic<COLORREF> g_accentColor{RGB(0x00, 0x78, 0xD4)};

bool ParseRgb(PCWSTR text, COLORREF* color) {
    if (!text)
        return false;
    while (*text == L' ' || *text == L'#')
        text++;
    if (wcslen(text) < 6)
        return false;
    wchar_t* end = nullptr;
    unsigned long value = wcstoul(text, &end, 16);
    if (end != text + 6)
        return false;
    *color = RGB((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF);
    return true;
}

std::wstring GetItemString(PCWSTR key, int index) {
    WCHAR name[96];
    swprintf_s(name, ARRAYSIZE(name), L"customMenuItems[%d].%s", index, key);
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

void LoadCustomMenuItems() {
    std::vector<CustomMenuItem> items;
    for (int i = 0; i < 200; i++) {
        CustomMenuItem item;
        item.name = GetItemString(L"name", i);
        std::wstring action = GetItemString(L"action", i);
        item.command = GetItemString(L"command", i);
        if (item.name.empty() && action.empty() && item.command.empty())
            break;
        item.arguments = GetItemString(L"arguments", i);
        item.submenu = GetItemString(L"submenu", i);
        item.icon = GetItemString(L"icon", i);
        WCHAR key[96];
        swprintf_s(key, ARRAYSIZE(key), L"customMenuItems[%d].admin", i);
        item.admin = Wh_GetIntSetting(key) != 0;

        if (action.empty())
            action = L"run";
        bool known = false;
        for (int a = 0; a < (int)ARRAYSIZE(kMenuActions); a++) {
            if (_wcsicmp(action.c_str(), kMenuActions[a].key) == 0) {
                item.action = static_cast<MenuAction>(a);
                known = true;
            }
        }
        if (!known) {
            Wh_Log(L"Menu item %d: unknown action %s", i, action.c_str());
            continue;
        }
        // A name of "-" is a separator too.
        if (item.name == L"-")
            item.action = MenuAction::Separator;
        std::wstring showFor = GetItemString(L"showFor", i);
        for (int f = 0; f < (int)ARRAYSIZE(kMenuShowFor); f++) {
            if (_wcsicmp(showFor.c_str(), kMenuShowFor[f].key) == 0)
                item.showFor = static_cast<MenuShowFor>(f);
        }
        items.push_back(std::move(item));
    }

    std::lock_guard<std::mutex> lock(g_customMenuMutex);
    g_customMenuItems = std::move(items);
}

// Sidebar sections shown or hidden from the sidebar's context menu. The
// settings are in a registry key File Explorer can only read, so the choice is
// kept in the mod's storage along with the setting value it was made over,
// and dropped once that setting changes (in Windhawk or the settings window).
struct SidebarSection {
    PCWSTR key;
    bool Settings::*field;
};

const SidebarSection kSidebarSections[] = {
    {L"sidebar.showHome", &Settings::showHome},
    {L"sidebar.showFavorites", &Settings::showFavorites},
    {L"sidebar.showDrives", &Settings::showDrives},
    {L"sidebar.showShelf", &Settings::showShelf},
    {L"showSettings", &Settings::showSettings},
};

std::wstring SidebarSectionValueName(PCWSTR key, PCWSTR suffix) {
    return std::wstring(L"sectionOverride.") + key + suffix;
}

// The shown state chosen in the sidebar (0 or 1), or -1 to use the setting.
int SidebarSectionOverride(PCWSTR key, bool setting) {
    auto shownName = SidebarSectionValueName(key, L".shown");
    auto overName = SidebarSectionValueName(key, L".over");
    int shown = Wh_GetIntValue(shownName.c_str(), -1);
    if (shown < 0)
        return -1;
    if (Wh_GetIntValue(overName.c_str(), -1) != (setting ? 1 : 0)) {
        Wh_DeleteValue(shownName.c_str());
        Wh_DeleteValue(overName.c_str());
        return -1;
    }
    return shown != 0 ? 1 : 0;
}

void StoreSidebarSectionOverride(PCWSTR key, bool shown) {
    bool setting = Wh_GetIntSetting(key) != 0;
    auto shownName = SidebarSectionValueName(key, L".shown");
    auto overName = SidebarSectionValueName(key, L".over");
    if (shown == setting) {
        Wh_DeleteValue(shownName.c_str());
        Wh_DeleteValue(overName.c_str());
    } else {
        Wh_SetIntValue(shownName.c_str(), shown ? 1 : 0);
        Wh_SetIntValue(overName.c_str(), setting ? 1 : 0);
    }
}

void LoadSettings() {
    LoadCustomMenuItems();
    Settings s;
    s.sidebarWidth = std::clamp(Wh_GetIntSetting(L"sidebarWidth"), 120, 600);
    // Left by the sidebar resizing, which was removed.
    Wh_DeleteValue(L"widthOverride.value");
    Wh_DeleteValue(L"widthOverride.over");

    PCWSTR backdrop = Wh_GetStringSetting(L"backdrop");
    if (wcscmp(backdrop, L"micaAlt") == 0)
        s.backdrop = kBackdropMicaAlt;
    else if (wcscmp(backdrop, L"acrylic") == 0)
        s.backdrop = kBackdropAcrylic;
    else if (wcscmp(backdrop, L"default") == 0)
        s.backdrop = kBackdropDefault;
    else
        s.backdrop = kBackdropMica;
    Wh_FreeStringSetting(backdrop);

    s.backdropDarkness =
        std::clamp(Wh_GetIntSetting(L"backdropDarkness"), 0, 90);
    PCWSTR theme = Wh_GetStringSetting(L"theme");
    s.theme = FindPreset(kThemes, theme);
    Wh_FreeStringSetting(theme);
    PCWSTR panelStyle = Wh_GetStringSetting(L"panelStyle");
    // "mica" is the old name of the Light style.
    s.panelTranslucent = wcscmp(panelStyle, L"light") == 0 ||
                         wcscmp(panelStyle, L"mica") == 0;
    Wh_FreeStringSetting(panelStyle);
    s.panelDarkness = std::clamp(Wh_GetIntSetting(L"panelDarkness"), 0, 90);

    s.panelGap = std::clamp(Wh_GetIntSetting(L"panelGap"), 0, 48);
    s.panelRadius = std::clamp(Wh_GetIntSetting(L"panelRadius"), 0, 24);

    PCWSTR panelColor = Wh_GetStringSetting(L"panelColor");
    s.panelColorAuto = !ParseRgb(panelColor, &s.panelColor);
    Wh_FreeStringSetting(panelColor);

    s.headerInPanel = Wh_GetIntSetting(L"headerInPanel") != 0;
    // One toggle for both: the rounded tabs need the header in the panel.
    s.roundedTabs = s.headerInPanel;
    s.showStatusBar = Wh_GetIntSetting(L"showStatusBar") != 0;
    s.showGitBranch = Wh_GetIntSetting(L"showGitBranch") != 0;
    s.showViewButtons = Wh_GetIntSetting(L"showViewButtons") != 0;
    s.showSplitButton = Wh_GetIntSetting(L"showSplitButton") != 0;
    s.navButtonsInSidebar = Wh_GetIntSetting(L"navButtonsInSidebar") != 0;
    s.navButtonGap = std::clamp(Wh_GetIntSetting(L"navButtonGap"), -24, 32);
    s.favoriteLabels = Wh_GetIntSetting(L"sidebar.favoriteLabels") != 0;
    s.favoriteSpecialIcons =
        Wh_GetIntSetting(L"sidebar.favoriteSpecialIcons") != 0;
    s.showHome = Wh_GetIntSetting(L"sidebar.showHome") != 0;
    s.showFavorites = Wh_GetIntSetting(L"sidebar.showFavorites") != 0;
    s.showFavoritesLabel =
        Wh_GetIntSetting(L"sidebar.showFavoritesLabel") != 0;
    PCWSTR favoritesLayout = Wh_GetStringSetting(L"sidebar.favoritesLayout");
    s.favoritesList = wcscmp(favoritesLayout, L"list") == 0;
    Wh_FreeStringSetting(favoritesLayout);
    s.favoriteColumns =
        std::clamp(Wh_GetIntSetting(L"sidebar.favoriteColumns"), 1, 6);
    s.showDrives = Wh_GetIntSetting(L"sidebar.showDrives") != 0;
    s.showUserFolder = Wh_GetIntSetting(L"sidebar.showUserFolder") != 0;
    s.showShelf = Wh_GetIntSetting(L"sidebar.showShelf") != 0;
    s.showSettings = Wh_GetIntSetting(L"showSettings") != 0;
    for (auto const& section : kSidebarSections) {
        int shown = SidebarSectionOverride(section.key, s.*section.field);
        if (shown >= 0)
            s.*section.field = shown != 0;
    }
    PCWSTR itemFont = Wh_GetStringSetting(L"itemFont");
    if (itemFont) {
        std::wstring face = itemFont;
        face.erase(0, face.find_first_not_of(L" \t"));
        face.erase(face.find_last_not_of(L" \t") + 1);
        wcsncpy_s(s.itemFont, face.c_str(), _TRUNCATE);
    }
    Wh_FreeStringSetting(itemFont);
    s.itemFontSize = std::clamp(Wh_GetIntSetting(L"itemFontSize"), 0, 36);
    s.itemPaddingLeft = std::clamp(Wh_GetIntSetting(L"itemPadding.left"), 0, 48);
    s.itemPaddingRight =
        std::clamp(Wh_GetIntSetting(L"itemPadding.right"), 0, 48);
    s.itemPaddingTop = std::clamp(Wh_GetIntSetting(L"itemPadding.top"), 0, 24);
    s.itemPaddingBottom =
        std::clamp(Wh_GetIntSetting(L"itemPadding.bottom"), 0, 24);
    s.roundedSelection = Wh_GetIntSetting(L"selection.rounded") != 0;
    s.selectionRadius = std::clamp(Wh_GetIntSetting(L"selection.radius"), 0, 12);

    PCWSTR selectionColor = Wh_GetStringSetting(L"selection.color");
    s.selectionColorAuto = !ParseRgb(selectionColor, &s.selectionColor);
    Wh_FreeStringSetting(selectionColor);

    s.roundedMarquee = Wh_GetIntSetting(L"selection.roundedMarquee") != 0;
    s.modernDriveBars = Wh_GetIntSetting(L"modernDriveBars") != 0;
    s.homeStyleDragImage = Wh_GetIntSetting(L"homeStyleDragImage") != 0;
    s.separatorAfterHome = Wh_GetIntSetting(L"separators.afterHome") != 0;
    s.separatorAfterFavorites =
        Wh_GetIntSetting(L"separators.afterFavorites") != 0;
    s.separatorAfterNavigationBar =
        Wh_GetIntSetting(L"separators.afterNavigationBar") != 0;
    s.separatorAfterCommandBar =
        Wh_GetIntSetting(L"separators.afterCommandBar") != 0;
    s.customMenu = Wh_GetIntSetting(L"customMenu") != 0;
    s.customMenuMiddleClick = Wh_GetIntSetting(L"customMenuMiddleClick") != 0;
    s.defaultMenuCtrlAlt = Wh_GetIntSetting(L"defaultMenuCtrlAlt") != 0;
    s.doubleClickUp = Wh_GetIntSetting(L"doubleClickUp") != 0;
    // Before, a string ("off", "on" or "auto"), which reads as 0 (off).
    s.singleWindow = Wh_GetIntSetting(L"singleWindow") != 0;

    PCWSTR defaultFolder = Wh_GetStringSetting(L"defaultFolder");
    if (wcscmp(defaultFolder, L"home") == 0)
        s.defaultFolder = kDefaultFolderHome;
    else if (wcscmp(defaultFolder, L"thisPC") == 0)
        s.defaultFolder = kDefaultFolderThisPc;
    else if (wcscmp(defaultFolder, L"custom") == 0)
        s.defaultFolder = kDefaultFolderCustom;
    else
        s.defaultFolder = kDefaultFolderExplorer;
    Wh_FreeStringSetting(defaultFolder);
    PCWSTR defaultFolderPath = Wh_GetStringSetting(L"defaultFolderPath");
    {
        std::lock_guard<std::mutex> lock(g_defaultFolderMutex);
        g_defaultFolderPath = defaultFolderPath ? defaultFolderPath : L"";
    }
    Wh_FreeStringSetting(defaultFolderPath);

    g_settings = s;
}

DWORD ReadUserDword(PCWSTR subKey, PCWSTR value, DWORD fallback) {
    DWORD data = 0;
    DWORD size = sizeof(data);
    if (RegGetValueW(HKEY_CURRENT_USER, subKey, value, RRF_RT_REG_DWORD,
                     nullptr, &data, &size) != ERROR_SUCCESS) {
        return fallback;
    }
    return data;
}

void LoadThemeColors() {
    g_darkMode = ReadUserDword(
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                     L"Personalize",
                     L"AppsUseLightTheme", 1) == 0;

    // ABGR.
    DWORD accent = ReadUserDword(L"Software\\Microsoft\\Windows\\DWM",
                                 L"AccentColor", 0xFFD47800);
    g_accentColor = RGB(accent & 0xFF, (accent >> 8) & 0xFF,
                        (accent >> 16) & 0xFF);
}

COLORREF PresetColor(UINT32 color) {
    return RGB((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
}

// a blended toward b by t (0..1).
COLORREF MixColor(COLORREF a, COLORREF b, float t) {
    auto mix = [t](BYTE x, BYTE y) {
        return static_cast<BYTE>(std::lround(x + (y - x) * t));
    };
    return RGB(mix(GetRValue(a), GetRValue(b)), mix(GetGValue(a), GetGValue(b)),
               mix(GetBValue(a), GetBValue(b)));
}

// a + b and a - b, per channel, clamped.
COLORREF AddColor(COLORREF a, COLORREF b) {
    return RGB(std::min(255, GetRValue(a) + GetRValue(b)),
               std::min(255, GetGValue(a) + GetGValue(b)),
               std::min(255, GetBValue(a) + GetBValue(b)));
}

COLORREF SubtractColor(COLORREF a, COLORREF b) {
    return RGB(std::max(0, GetRValue(a) - GetRValue(b)),
               std::max(0, GetGValue(a) - GetGValue(b)),
               std::max(0, GetBValue(a) - GetBValue(b)));
}

COLORREF ThemeAccent(int theme, COLORREF systemAccent) {
    if (theme <= 0 || theme >= (int)ARRAYSIZE(kThemes) ||
        kThemes[theme].systemAccent) {
        return systemAccent;
    }
    // A light gray accent would vanish on light surfaces.
    if (kThemes[theme].lightColor && !g_darkMode)
        return PresetColor(kThemes[theme].lightColor);
    return PresetColor(kThemes[theme].color);
}

// The hue of a theme's background tint; false for none (Windows) and for
// solid themes, which have exact colors instead.
bool ThemeTint(int theme, COLORREF* hue) {
    if (theme <= 0 || theme >= (int)ARRAYSIZE(kThemes) || kThemes[theme].solid)
        return false;
    *hue = PresetColor(kThemes[theme].tint);
    return true;
}

// The file list color, with the theme's tint.
COLORREF ThemePanel(int theme, bool dark) {
    if (IsSolidTheme(theme)) {
        return PresetColor(dark ? kThemes[theme].darkPanel
                                : kThemes[theme].lightPanel);
    }
    COLORREF base = dark ? RGB(0x19, 0x19, 0x19) : RGB(0xFF, 0xFF, 0xFF);
    COLORREF hue;
    if (!ThemeTint(theme, &hue))
        return base;
    return MixColor(base, hue, dark ? 0.08f : 0.05f);
}

// Drawn over the backdrop of the sidebar and the top bar.
struct BackdropTintColor {
    COLORREF color;
    float alpha;
};

BackdropTintColor ComputeBackdropTint(int theme, bool dark, int darkness) {
    // Opaque: the backdrop doesn't show at all.
    if (IsSolidTheme(theme)) {
        return {PresetColor(dark ? kThemes[theme].darkBackdrop
                                 : kThemes[theme].lightBackdrop),
                1.0f};
    }
    COLORREF hue;
    if (!ThemeTint(theme, &hue)) {
        return {dark ? RGB(0, 0, 0) : RGB(0xFF, 0xFF, 0xFF),
                darkness / 100.0f};
    }
    // Strong enough for the color to show; the backdrop darkness adds to it.
    float alpha = 0.7f + 0.3f * darkness / 100.0f;
    return {dark ? MixColor(RGB(0, 0, 0), hue, 0.2f)
                 : MixColor(RGB(0xFF, 0xFF, 0xFF), hue, 0.12f),
            alpha};
}

COLORREF PanelColor() {
    if (!g_settings.panelColorAuto)
        return g_settings.panelColor;
    return ThemePanel(g_settings.theme, g_darkMode);
}

COLORREF SelectionColor() {
    return g_settings.selectionColorAuto
               ? ThemeAccent(g_settings.theme, g_accentColor.load())
               : g_settings.selectionColor;
}

BackdropTintColor BackdropTint() {
    return ComputeBackdropTint(g_settings.theme, g_darkMode,
                               g_settings.backdropDarkness);
}

// The window's backdrop: none for solid themes, which cover it anyway.
int EffectiveBackdrop() {
    return IsSolidTheme(g_settings.theme) ? kBackdropNone : g_settings.backdrop;
}

////////////////////////////////////////////////////////////////////////////////
// Helpers

HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle),
                       &module);
    return module;
}

bool IsWindowClass(HWND hWnd, PCWSTR className) {
    WCHAR buffer[64];
    return hWnd && GetClassNameW(hWnd, buffer, ARRAYSIZE(buffer)) &&
           _wcsicmp(buffer, className) == 0;
}

RECT GetChildRectInParent(HWND hWnd) {
    RECT rect{};
    GetWindowRect(hWnd, &rect);
    MapWindowPoints(nullptr, GetParent(hWnd), reinterpret_cast<POINT*>(&rect),
                    2);
    return rect;
}

winrt::weak_ref<wf::IInspectable> TryMakeWeak(wf::IInspectable const& object) {
    if (!object || !object.try_as<::IWeakReferenceSource>())
        return nullptr;
    return winrt::make_weak(object);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0)
        return false;

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook)
        return false;

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return true;
}

std::vector<HWND> GetExplorerWindows() {
    std::vector<HWND> result;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (pid == GetCurrentProcessId() &&
                IsWindowClass(hWnd, L"CabinetWClass")) {
                ((std::vector<HWND>*)lParam)->push_back(hWnd);
            }
            return TRUE;
        },
        (LPARAM)&result);
    return result;
}

// Number of File Explorer windows handled on the current thread, and the DPI
// of the last one laid out. The DirectUI drawing hooks only act on threads
// with a handled window, which leaves the desktop and other hosts alone.
thread_local int t_attachedWindows;
thread_local UINT t_dpi = 96;

////////////////////////////////////////////////////////////////////////////////
// Rounded rectangles drawn into GDI device contexts (file list selection and
// the drag-selection rectangle). A small premultiplied sample with
// antialiased corners is stretched as a nine-patch with AlphaBlend.

namespace NinePatch {

enum Style {
    kHot,
    kSelected,
    kSelectedHot,
    kSelectedInactive,
    kMarquee,
    kMarqueeBorder,
    kProgressTrack,
    kProgressFill,
    kProgressError,
    kProgressPaused,
    kStyleCount,
};

struct Rgba {
    float r, g, b, a;
};

struct Resource {
    int style;
    int radius;
    int border;
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ oldBitmap;
    int margin;
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::vector<Resource> g_resources;
Rgba g_fill[kStyleCount];
Rgba g_border[kStyleCount];

Rgba FromColor(COLORREF color, float alpha) {
    return {GetRValue(color) / 255.0f, GetGValue(color) / 255.0f,
            GetBValue(color) / 255.0f, alpha};
}

void FreeLocked() {
    for (auto& resource : g_resources) {
        SelectObject(resource.dc, resource.oldBitmap);
        DeleteObject(resource.bitmap);
        DeleteDC(resource.dc);
    }
    g_resources.clear();
}

void UpdateColors() {
    COLORREF accent = SelectionColor();
    COLORREF neutral = g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    bool dark = g_darkMode;

    // With a translucent panel, the file list is drawn over the backdrop,
    // which makes these a bit weaker; they're made a bit stronger.
    bool strong = dark;

    AcquireSRWLockExclusive(&g_lock);
    g_fill[kHot] = FromColor(neutral, strong ? 0.09f : dark ? 0.06f : 0.045f);
    g_border[kHot] = FromColor(neutral, strong ? 0.03f : 0.0f);
    g_fill[kSelected] = FromColor(accent, strong ? 0.32f : dark ? 0.26f : 0.16f);
    g_border[kSelected] = FromColor(accent, strong ? 0.5f : dark ? 0.42f : 0.36f);
    g_fill[kSelectedHot] =
        FromColor(accent, strong ? 0.38f : dark ? 0.32f : 0.21f);
    g_border[kSelectedHot] =
        FromColor(accent, strong ? 0.68f : dark ? 0.62f : 0.5f);
    g_fill[kSelectedInactive] =
        FromColor(neutral, strong ? 0.12f : dark ? 0.09f : 0.07f);
    g_border[kSelectedInactive] =
        FromColor(neutral, strong ? 0.08f : dark ? 0.08f : 0.06f);
    g_fill[kMarquee] = FromColor(accent, dark ? 0.2f : 0.14f);
    g_border[kMarquee] = FromColor(accent, 0.75f);
    g_fill[kMarqueeBorder] = FromColor(accent, 0.0f);
    g_border[kMarqueeBorder] = FromColor(accent, 0.9f);
    // Drive usage bars: a faint track and a solid fill.
    g_fill[kProgressTrack] = FromColor(neutral, dark ? 0.16f : 0.12f);
    g_border[kProgressTrack] = g_fill[kProgressTrack];
    g_fill[kProgressFill] = FromColor(accent, 1.0f);
    g_border[kProgressFill] = g_fill[kProgressFill];
    COLORREF error = dark ? RGB(0xFF, 0x99, 0xA4) : RGB(0xC4, 0x2B, 0x1C);
    g_fill[kProgressError] = FromColor(error, 1.0f);
    g_border[kProgressError] = g_fill[kProgressError];
    COLORREF paused = dark ? RGB(0xFC, 0xE1, 0x00) : RGB(0x9D, 0x5D, 0x00);
    g_fill[kProgressPaused] = FromColor(paused, 1.0f);
    g_border[kProgressPaused] = g_fill[kProgressPaused];
    FreeLocked();
    ReleaseSRWLockExclusive(&g_lock);
}

void Uninitialize() {
    AcquireSRWLockExclusive(&g_lock);
    FreeLocked();
    ReleaseSRWLockExclusive(&g_lock);
}

// The sample is (2 * margin + 1) pixels square: the corners are margin pixels
// big and the middle row and column are stretched.
bool CreateResourceLocked(int style, int radius, int border, Resource* out) {
    int margin = std::max(radius, border) + 1;
    int size = 2 * margin + 1;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size;
    bmi.bmiHeader.biHeight = -size;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        return false;
    }

    const Rgba fill = g_fill[style];
    const Rgba line = g_border[style];
    auto* pixels = static_cast<BYTE*>(bits);
    float s = static_cast<float>(size);
    float r = static_cast<float>(radius);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float px = x + 0.5f;
            float py = y + 0.5f;
            float inside;
            if (r > 0 && (px < r || px > s - r) && (py < r || py > s - r)) {
                float cx = std::clamp(px, r, s - r);
                float cy = std::clamp(py, r, s - r);
                inside = r - std::hypot(px - cx, py - cy);
            } else {
                inside = std::min(std::min(px, s - px), std::min(py, s - py));
            }
            float coverage = std::clamp(inside + 0.5f, 0.0f, 1.0f);
            float t = border > 0 ? std::clamp(border - inside + 0.5f, 0.0f,
                                              1.0f)
                                 : 0.0f;
            float a = fill.a * (1 - t) + line.a * t;
            float pr = fill.r * fill.a * (1 - t) + line.r * line.a * t;
            float pg = fill.g * fill.a * (1 - t) + line.g * line.a * t;
            float pb = fill.b * fill.a * (1 - t) + line.b * line.a * t;
            BYTE* p = pixels + (y * size + x) * 4;
            p[0] = static_cast<BYTE>(std::lround(pb * coverage * 255));
            p[1] = static_cast<BYTE>(std::lround(pg * coverage * 255));
            p[2] = static_cast<BYTE>(std::lround(pr * coverage * 255));
            p[3] = static_cast<BYTE>(std::lround(a * coverage * 255));
        }
    }

    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        DeleteObject(bitmap);
        return false;
    }

    *out = {style, radius, border, dc, bitmap, SelectObject(dc, bitmap),
            margin};
    return true;
}

// Draws the style into the rectangle. Returns false if nothing was drawn.
bool Draw(HDC hdc, RECT rect, int style, int radius, const RECT* clip) {
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0)
        return true;

    int border = 1;
    AcquireSRWLockExclusive(&g_lock);

    Resource* resource = nullptr;
    for (auto& r : g_resources) {
        if (r.style == style && r.radius == radius && r.border == border) {
            resource = &r;
            break;
        }
    }
    if (!resource) {
        if (g_resources.size() > 32)
            FreeLocked();
        Resource created;
        if (!CreateResourceLocked(style, radius, border, &created)) {
            ReleaseSRWLockExclusive(&g_lock);
            return false;
        }
        g_resources.push_back(created);
        resource = &g_resources.back();
    }

    int saved = SaveDC(hdc);
    if (clip) {
        IntersectClipRect(hdc, clip->left, clip->top, clip->right,
                          clip->bottom);
    }

    HDC src = resource->dc;
    int m = resource->margin;
    int d = std::min({m, width / 2, height / 2});
    int midW = width - 2 * d;
    int midH = height - 2 * d;
    int x = rect.left;
    int y = rect.top;
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

    // Corners.
    AlphaBlend(hdc, x, y, d, d, src, 0, 0, m, m, blend);
    AlphaBlend(hdc, x + width - d, y, d, d, src, m + 1, 0, m, m, blend);
    AlphaBlend(hdc, x, y + height - d, d, d, src, 0, m + 1, m, m, blend);
    AlphaBlend(hdc, x + width - d, y + height - d, d, d, src, m + 1, m + 1,
               m, m, blend);
    // Edges.
    if (midW > 0) {
        AlphaBlend(hdc, x + d, y, midW, d, src, m, 0, 1, m, blend);
        AlphaBlend(hdc, x + d, y + height - d, midW, d, src, m, m + 1, 1, m,
                   blend);
    }
    if (midH > 0) {
        AlphaBlend(hdc, x, y + d, d, midH, src, 0, m, m, 1, blend);
        AlphaBlend(hdc, x + width - d, y + d, d, midH, src, m + 1, m, m, 1,
                   blend);
    }
    // Center.
    if (midW > 0 && midH > 0)
        AlphaBlend(hdc, x + d, y + d, midW, midH, src, m, m, 1, 1, blend);

    RestoreDC(hdc, saved);
    ReleaseSRWLockExclusive(&g_lock);
    return true;
}

}  // namespace NinePatch

////////////////////////////////////////////////////////////////////////////////
// File list hooks (uxtheme and DirectUI)

using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
GetThemeClass_t g_getThemeClass;

// Matches "ListView", "ItemsView::ListView", "DarkMode_ItemsView::ListView"...
bool IsThemeClass(HTHEME theme, PCWSTR expected) {
    WCHAR className[96];
    if (!g_getThemeClass ||
        FAILED(g_getThemeClass(theme, className, ARRAYSIZE(className)))) {
        return false;
    }
    size_t length = wcslen(className);
    size_t expectedLength = wcslen(expected);
    if (length < expectedLength)
        return false;
    PCWSTR tail = className + length - expectedLength;
    if (_wcsicmp(tail, expected) != 0)
        return false;
    return tail == className || (tail - className >= 2 && tail[-1] == L':');
}

int SelectionRadiusPx() {
    return MulDiv(g_settings.selectionRadius, t_dpi, 96);
}

// Set while DirectUI paints the drag-selection rectangle.
thread_local bool t_paintingMarquee;

// Diagnostics: how the file list draws, written to
// %TEMP%\explorer-new-look-diag.txt. Used while developing.
namespace Diag {
constexpr bool kEnabled = true;
std::mutex g_mutex;
std::map<std::wstring, int> g_entries;
ULONGLONG g_lastWrite;

void Note(std::wstring const& key) {
    if (!kEnabled)
        return;
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_entries.size() < 400 || g_entries.count(key))
        g_entries[key]++;
}

std::wstring WindowDescription(HWND hWnd) {
    WCHAR name[64] = L"-";
    WCHAR parent[64] = L"-";
    if (hWnd) {
        GetClassNameW(hWnd, name, ARRAYSIZE(name));
        if (HWND p = GetParent(hWnd))
            GetClassNameW(p, parent, ARRAYSIZE(parent));
    }
    return std::wstring(name) + L"<" + parent;
}

void Flush() {
    if (!kEnabled)
        return;
    ULONGLONG now = GetTickCount64();
    std::wstring text;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (now - g_lastWrite < 3000)
            return;
        g_lastWrite = now;
        for (auto const& [key, count] : g_entries) {
            text += key;
            text += L"  x";
            text += std::to_wstring(count);
            text += L"\r\n";
        }
    }
    WCHAR path[MAX_PATH];
    DWORD length = GetTempPathW(ARRAYSIZE(path), path);
    if (!length || length > MAX_PATH - 40)
        return;
    wcscat_s(path, L"explorer-new-look-diag.txt");
    HANDLE file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                              CREATE_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    int bytes = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                                    nullptr, 0, nullptr, nullptr);
    std::string utf8(bytes, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                        utf8.data(), bytes, nullptr, nullptr);
    DWORD written;
    WriteFile(file, utf8.data(), (DWORD)utf8.size(), &written, nullptr);
    CloseHandle(file);
}
}  // namespace Diag

void NoteThemeDraw(HTHEME theme, HDC hdc, int partId, int stateId,
                   const RECT* rect, PCWSTR api) {
    if (!Diag::kEnabled || t_attachedWindows <= 0 || !hdc)
        return;
    WCHAR className[96] = L"?";
    if (g_getThemeClass)
        g_getThemeClass(theme, className, ARRAYSIZE(className));
    WCHAR key[300];
    swprintf_s(key, ARRAYSIZE(key), L"%s %s part=%d state=%d h=%d wnd=%s%s",
               api, className, partId, stateId,
               rect ? (int)(rect->bottom - rect->top) : -1,
               Diag::WindowDescription(WindowFromDC(hdc)).c_str(),
               t_paintingMarquee ? L" [marquee]" : L"");
    Diag::Note(key);
    if (partId == 1 && rect) {
        swprintf_s(key, ARRAYSIZE(key), L"listitem rect l=%d w=%d padL=%d padR=%d",
                   (int)rect->left, (int)(rect->right - rect->left),
                   g_settings.itemPaddingLeft, g_settings.itemPaddingRight);
        Diag::Note(key);
    }
}

BYTE PanelDarkAlpha();
COLORREF GlassTint();
std::atomic<COLORREF> g_viewKey{RGB(0x19, 0x19, 0x19)};
// Fills a rectangle with a color and an alpha (GDI fills leave the alpha at
// zero), as the file list's background is shown on glass.
bool FillGlassRect(HDC hdc, RECT rect, COLORREF color, BYTE alpha);
// Draws a scroll bar thumb as a rounded line on a glass background (see
// FillGlassRect). rect and clip are in logical coordinates.
bool DrawGlassThumb(HDC hdc,
                    RECT rect,
                    const RECT* clip,
                    bool vertical,
                    int stateId,
                    COLORREF background,
                    BYTE backgroundAlpha);

// The theme part DirectUI uses for its fading transition between the hot and
// selected states. It's square, so it's hidden when selections are rounded.
constexpr int kItemsViewTransitionPart = 3;

int SelectionRadiusPx();

// With the Mica panel style, the file list is drawn on glass, where the
// column header's opaque background would show as a dark band. Its normal
// states are replaced by a divider line; hot and pressed stay as they are.
bool TryDrawColumnHeader(HTHEME theme,
                         HDC hdc,
                         int partId,
                         int stateId,
                         const RECT* rect,
                         const RECT* clip) {
    if (!g_darkMode)
        return false;
    // The header's background (part 0) and the normal state of the column
    // dropdown areas are left out.
    bool skip = partId == 0 ||
                (partId == HP_HEADERDROPDOWN && stateId == HDDS_NORMAL);
    bool item = partId == HP_HEADERITEM &&
                (stateId == HIS_NORMAL || stateId == HIS_SORTEDNORMAL ||
                 stateId == HIS_ICONNORMAL || stateId == HIS_ICONSORTEDNORMAL);
    if ((!skip && !item) || !IsThemeClass(theme, L"Header"))
        return false;
    if (skip)
        return true;

    // GDI colors on glass are added to the backdrop: a dim gray shows as a
    // slightly lighter line.
    int saved = SaveDC(hdc);
    if (clip)
        IntersectClipRect(hdc, clip->left, clip->top, clip->right, clip->bottom);
    int inset = MulDiv(6, t_dpi, 96);
    RECT line{rect->right - 1, rect->top + inset, rect->right,
              rect->bottom - inset};
    HBRUSH brush = CreateSolidBrush(RGB(0x30, 0x30, 0x30));
    FillRect(hdc, &line, brush);
    DeleteObject(brush);
    RestoreDC(hdc, saved);
    return true;
}

// The drive usage bars of This PC (DirectUI Progress elements): the track
// (PP_BAR / PP_TRANSPARENTBAR) and the fill (PP_FILL) are drawn as thin
// rounded bars, vertically centered in the theme's rectangle.
bool TryDrawProgress(HTHEME theme,
                     HDC hdc,
                     int partId,
                     int stateId,
                     const RECT* rect,
                     const RECT* clip) {
    bool track = partId == PP_BAR || partId == PP_TRANSPARENTBAR;
    if (!g_settings.modernDriveBars || (!track && partId != PP_FILL) ||
        !IsThemeClass(theme, L"Progress")) {
        return false;
    }

    int height = rect->bottom - rect->top;
    int thickness =
        std::min(height, std::max(4, MulDiv(6, t_dpi, 96)));
    RECT r = *rect;
    r.top += (height - thickness) / 2;
    r.bottom = r.top + thickness;
    int radius = std::max(0, thickness / 2 - 1);

    if (track)
        return NinePatch::Draw(hdc, r, NinePatch::kProgressTrack, radius, clip);

    // The fill can come as the filled part, or as the whole bar clipped to
    // it. Either way it gets rounded ends of its own.
    if (clip) {
        r.left = std::max(r.left, clip->left);
        r.right = std::min(r.right, clip->right);
    }
    if (r.right <= r.left)
        return true;
    if (r.right - r.left < thickness)
        r.right = std::min(rect->right, r.left + thickness);

    int style = stateId == PBFS_ERROR    ? NinePatch::kProgressError
                : stateId == PBFS_PAUSED ? NinePatch::kProgressPaused
                                         : NinePatch::kProgressFill;
    return NinePatch::Draw(hdc, r, style, radius, nullptr);
}

bool TryDrawListItem(HTHEME theme,
                     HDC hdc,
                     int partId,
                     int stateId,
                     const RECT* rect,
                     const RECT* clip) {
    if (t_attachedWindows <= 0 || g_unloading || !hdc || !rect)
        return false;

    if (TryDrawColumnHeader(theme, hdc, partId, stateId, rect, clip))
        return true;

    if (TryDrawProgress(theme, hdc, partId, stateId, rect, clip))
        return true;

    // Over glass, the scroll bar's opaque tracks would show as dark bands.
    // The tracks, the corner box and the arrow buttons' normal background are
    // replaced by the file list's background, so that only the thumb (and the
    // arrows when hot or pressed) shows. With the Dark panel style, that's the
    // list's color with the panel's alpha: the scroll bar paints straight to
    // its window, so its pixels don't get the darkening of BitBlt_Hook, and
    // left empty they'd show the bare backdrop, a darker band than the list.
    // With the Mica style, the list's background is the bare backdrop, so the
    // parts are cleared to zero (fully transparent). They can't just be left
    // out: the window keeps whatever was painted there before, e.g. the light
    // track drawn while Windows was in light mode.
    // Disabled arrows, and the hover states (the mouse over the scroll bar
    // but not over the arrow), get the same background: their theme images
    // are opaque tiles, which showed as boxes at the ends of the scroll bar.
    bool arrowNormal =
        partId == SBP_ARROWBTN &&
        (stateId == ABS_UPNORMAL || stateId == ABS_DOWNNORMAL ||
         stateId == ABS_LEFTNORMAL || stateId == ABS_RIGHTNORMAL ||
         stateId == ABS_UPDISABLED || stateId == ABS_DOWNDISABLED ||
         stateId == ABS_LEFTDISABLED || stateId == ABS_RIGHTDISABLED ||
         stateId == ABS_UPHOVER || stateId == ABS_DOWNHOVER ||
         stateId == ABS_LEFTHOVER || stateId == ABS_RIGHTHOVER);
    if (g_darkMode &&
        (partId == SBP_LOWERTRACKHORZ || partId == SBP_UPPERTRACKHORZ ||
         partId == SBP_LOWERTRACKVERT || partId == SBP_UPPERTRACKVERT ||
         partId == SBP_SIZEBOX || arrowNormal) &&
        IsThemeClass(theme, L"ScrollBar")) {
        BYTE alpha = PanelDarkAlpha();
        RECT r = *rect;
        if (clip && !IntersectRect(&r, &r, clip))
            return true;
        POINT corners[2] = {{r.left, r.top}, {r.right, r.bottom}};
        LPtoDP(hdc, corners, 2);
        int saved = SaveDC(hdc);
        SetViewportOrgEx(hdc, 0, 0, nullptr);
        SetWindowOrgEx(hdc, 0, 0, nullptr);
        FillGlassRect(hdc,
                      {corners[0].x, corners[0].y, corners[1].x, corners[1].y},
                      alpha ? AddColor(g_viewKey, GlassTint()) : 0, alpha);
        RestoreDC(hdc, saved);
        return true;
    }

    // The thumb's theme image is a thin line on an opaque dark tile, which
    // would show as a band beside it. It's drawn instead as a rounded line on
    // the same background as the tracks: thin at rest, wider while the mouse
    // is over the scroll bar, like overlay scroll bars.
    if (g_darkMode &&
        (partId == SBP_THUMBBTNVERT || partId == SBP_THUMBBTNHORZ ||
         partId == SBP_GRIPPERVERT || partId == SBP_GRIPPERHORZ) &&
        IsThemeClass(theme, L"ScrollBar")) {
        if (partId == SBP_GRIPPERVERT || partId == SBP_GRIPPERHORZ)
            return true;
        BYTE alpha = PanelDarkAlpha();
        return DrawGlassThumb(hdc, *rect, clip, partId == SBP_THUMBBTNVERT,
                              stateId,
                              alpha ? AddColor(g_viewKey, GlassTint()) : 0,
                              alpha);
    }

    // The drag-selection rectangle, when DirectUI draws it with a theme part.
    if (t_paintingMarquee) {
        if (!g_settings.roundedMarquee)
            return false;
        int radius = std::max(2, SelectionRadiusPx() - MulDiv(2, t_dpi, 96));
        return NinePatch::Draw(hdc, *rect, NinePatch::kMarquee, radius, clip);
    }

    if (!g_settings.roundedSelection)
        return false;

    if (partId == kItemsViewTransitionPart &&
        IsThemeClass(theme, L"ItemsView")) {
        return true;
    }

    if (partId != LVP_LISTITEM)
        return false;

    int style;
    switch (stateId) {
        case LISS_HOT:
            style = NinePatch::kHot;
            break;
        case LISS_SELECTED:
            style = NinePatch::kSelected;
            break;
        case LISS_HOTSELECTED:
            style = NinePatch::kSelectedHot;
            break;
        case LISS_SELECTEDNOTFOCUS:
            style = NinePatch::kSelectedInactive;
            break;
        default:
            return false;
    }

    if (!IsThemeClass(theme, L"ListView"))
        return false;

    RECT r = *rect;
    int inset = std::max(1, MulDiv(1, t_dpi, 96));
    InflateRect(&r, -inset, -inset);
    return NinePatch::Draw(hdc, r, style, SelectionRadiusPx(), clip);
}

using DrawThemeBackground_t = decltype(&DrawThemeBackground);
DrawThemeBackground_t DrawThemeBackground_Original;
HRESULT WINAPI DrawThemeBackground_Hook(HTHEME theme,
                                        HDC hdc,
                                        int partId,
                                        int stateId,
                                        const RECT* rect,
                                        const RECT* clip) {
    NoteThemeDraw(theme, hdc, partId, stateId, rect, L"DTB");
    if (TryDrawListItem(theme, hdc, partId, stateId, rect, clip))
        return S_OK;
    return DrawThemeBackground_Original(theme, hdc, partId, stateId, rect,
                                        clip);
}

using DrawThemeBackgroundEx_t = decltype(&DrawThemeBackgroundEx);
DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original;
HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME theme,
                                          HDC hdc,
                                          int partId,
                                          int stateId,
                                          const RECT* rect,
                                          const DTBGOPTS* options) {
    const RECT* clip =
        options && (options->dwFlags & DTBG_CLIPRECT) ? &options->rcClip
                                                       : nullptr;
    NoteThemeDraw(theme, hdc, partId, stateId, rect, L"DTBEx");
    if (TryDrawListItem(theme, hdc, partId, stateId, rect, clip))
        return S_OK;
    return DrawThemeBackgroundEx_Original(theme, hdc, partId, stateId, rect,
                                          options);
}

// DirectUI (dui70.dll exports).
using Element_Paint_t = void(WINAPI*)(void* element,
                                      HDC hdc,
                                      const RECT* bounds,
                                      const RECT* invalid,
                                      RECT* skipBorder,
                                      RECT* skipContent);
using Element_GetChildren_t = void*(WINAPI*)(void* element, void** value);
using Element_GetPadding_t = const RECT*(WINAPI*)(void* element, void** value);
using Element_SetPadding_t =
    HRESULT(WINAPI*)(void* element, int left, int top, int right, int bottom);
using Value_Release_t = void(WINAPI*)(void* value);

Element_Paint_t Element_Paint_Original;
Element_GetChildren_t Element_GetChildren;
Element_GetPadding_t Element_GetPadding;
Element_SetPadding_t Element_SetPadding;
Value_Release_t Value_Release;

// The vtable of ExplorerFrame's UIMarqueeSelector, the drag-selection
// rectangle. It doesn't override Element::Paint.
void* g_marqueeVtable;

// Split view: File Explorer's own tab functions (CExplorerFrame's
// IFileExplorerTabActions2), resolved from ExplorerFrame.dll's symbols and
// called with the interface found in the frame object.
void* g_frameWndProcVtable;
void* g_tabActionsVtable;
using AddTabAtIndex_t = HRESULT(WINAPI*)(void* self,
                                         PCIDLIST_ABSOLUTE pidl,
                                         int entryPoint,
                                         int index,
                                         GUID* id);
using TabIdCall_t = HRESULT(WINAPI*)(void* self, GUID id);
AddTabAtIndex_t g_addTabAtIndex;
TabIdCall_t g_selectTab;
TabIdCall_t g_removeTab;

void WINAPI Element_Paint_Hook(void* element,
                               HDC hdc,
                               const RECT* bounds,
                               const RECT* invalid,
                               RECT* skipBorder,
                               RECT* skipContent) {
    bool marquee = g_marqueeVtable && element && hdc && bounds &&
                   t_attachedWindows > 0 && !g_unloading &&
                   g_settings.roundedMarquee &&
                   *reinterpret_cast<void**>(element) == g_marqueeVtable;
    if (!marquee) {
        Element_Paint_Original(element, hdc, bounds, invalid, skipBorder,
                               skipContent);
        return;
    }

    // Drawn by the mod instead of DirectUI: a rounded fill and border. The
    // out rectangles, when requested, are left empty, as for an element
    // without a border or content.
    Diag::Note(L"marquee paint");
    int radius = std::max(2, MulDiv(4, t_dpi, 96));
    if (skipBorder)
        SetRectEmpty(skipBorder);
    if (skipContent)
        SetRectEmpty(skipContent);
    NinePatch::Draw(hdc, *bounds, NinePatch::kMarquee, radius, nullptr);
}

// Row padding. DirectUI reads an element's padding inline while measuring it,
// so instead of hooking the getter, the rows of an ItemRowLayout (Details,
// List and Content views) get a local padding value right before the layout
// measures them. The padding a row had before is remembered for each value the
// mod set, so a change of the setting is applied to rows already padded.
namespace RowPadding {

struct RectKey {
    int l, t, r, b;
    bool operator<(RectKey const& o) const {
        return std::tie(l, t, r, b) < std::tie(o.l, o.t, o.r, o.b);
    }
    bool operator==(RectKey const& o) const {
        return l == o.l && t == o.t && r == o.r && b == o.b;
    }
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::map<RectKey, RectKey> g_baseForPadded;
bool g_loaded;

// The map is also kept in the process's environment, which outlives the mod:
// rows padded by an earlier load (before the mod was updated or its settings
// reloaded) keep their padding, and without the map it would be taken for
// their own and padded again, making them taller each time.
constexpr WCHAR kEnvName[] = L"EXPLORER_NEW_LOOK_ROW_PADDING";

// Under g_lock.
void LoadShared() {
    if (g_loaded)
        return;
    g_loaded = true;
    WCHAR text[8192];
    DWORD length = GetEnvironmentVariableW(kEnvName, text, ARRAYSIZE(text));
    if (!length || length >= ARRAYSIZE(text))
        return;
    PCWSTR p = text;
    while (*p) {
        RectKey padded, base;
        int read = 0;
        if (swscanf_s(p, L"%d,%d,%d,%d=%d,%d,%d,%d;%n", &padded.l, &padded.t,
                      &padded.r, &padded.b, &base.l, &base.t, &base.r,
                      &base.b, &read) != 8 ||
            read <= 0) {
            break;
        }
        g_baseForPadded[padded] = base;
        p += read;
    }
}

// Under g_lock.
void SaveShared() {
    std::wstring text;
    for (auto const& [padded, base] : g_baseForPadded) {
        WCHAR entry[128];
        swprintf_s(entry, L"%d,%d,%d,%d=%d,%d,%d,%d;", padded.l, padded.t,
                   padded.r, padded.b, base.l, base.t, base.r, base.b);
        text += entry;
    }
    if (text.size() < 8000)
        SetEnvironmentVariableW(kEnvName, text.c_str());
}

RectKey Padded(RectKey base) {
    return {base.l + g_settings.itemPaddingLeft,
            base.t + g_settings.itemPaddingTop,
            base.r + g_settings.itemPaddingRight,
            base.b + g_settings.itemPaddingBottom};
}

void Apply(void* layout) {
    if (!Element_GetChildren || !Element_GetPadding || !Element_SetPadding ||
        !Value_Release) {
        return;
    }

    void* childrenValue = nullptr;
    void* children = Element_GetChildren(layout, &childrenValue);
    if (children) {
        DWORD header = *reinterpret_cast<DWORD*>(children);
        DWORD count = std::min<DWORD>(header & 0x0FFFFFFF, 10000);
        void** items =
            (header & 0x10000000)
                ? *reinterpret_cast<void***>(static_cast<BYTE*>(children) + 8)
                : reinterpret_cast<void**>(static_cast<BYTE*>(children) + 8);
        for (DWORD i = 0; items && i < count; i++) {
            void* element = items[i];
            if (!element)
                continue;

            void* paddingValue = nullptr;
            const RECT* padding = Element_GetPadding(element, &paddingValue);
            RectKey current = padding ? RectKey{padding->left, padding->top,
                                                padding->right, padding->bottom}
                                      : RectKey{0, 0, 0, 0};
            if (paddingValue)
                Value_Release(paddingValue);

            RectKey want;
            AcquireSRWLockExclusive(&g_lock);
            LoadShared();
            auto it = g_baseForPadded.find(current);
            RectKey base = it != g_baseForPadded.end() ? it->second : current;
            want = Padded(base);
            if (!(want == base) && g_baseForPadded.size() < 256) {
                auto known = g_baseForPadded.find(want);
                if (known == g_baseForPadded.end() || !(known->second == base)) {
                    g_baseForPadded[want] = base;
                    SaveShared();
                }
            }
            ReleaseSRWLockExclusive(&g_lock);

            if (!(want == current))
                Element_SetPadding(element, want.l, want.t, want.r, want.b);
        }
    }
    if (childrenValue)
        Value_Release(childrenValue);
}

}  // namespace RowPadding

using ItemRowLayout_SelfLayoutUpdateDesiredSize_t =
    SIZE*(WINAPI*)(void* pThis, SIZE* result, int cx, int cy, void* surface);
ItemRowLayout_SelfLayoutUpdateDesiredSize_t
    ItemRowLayout_SelfLayoutUpdateDesiredSize_Original;
SIZE* WINAPI ItemRowLayout_SelfLayoutUpdateDesiredSize_Hook(void* pThis,
                                                            SIZE* result,
                                                            int cx,
                                                            int cy,
                                                            void* surface) {
    if (t_attachedWindows > 0 && !g_unloading && pThis)
        RowPadding::Apply(pThis);
    return ItemRowLayout_SelfLayoutUpdateDesiredSize_Original(pThis, result, cx,
                                                              cy, surface);
}

// Horizontal row padding. In the Details view the cells of a row are placed
// at the positions of the header's columns, so a row's left and right padding
// doesn't move them. Instead, while an ItemRowLayout which stacks its rows
// vertically lays them out, each row is placed further left by the left
// padding (its width already includes both paddings, from the padding set
// above): the cells stay under their columns and the row - its hover and
// selection - reaches past them on both sides.
using ItemLayout_GetVirtualDirection_t = int(WINAPI*)(void* pThis);
ItemLayout_GetVirtualDirection_t ItemLayout_GetVirtualDirection;

using Layout_UpdateLayoutRect_t = void(WINAPI*)(void* container,
                                                int cxContainer,
                                                int cyContainer,
                                                void* child,
                                                int x,
                                                int y,
                                                int cx,
                                                int cy);
Layout_UpdateLayoutRect_t Layout_UpdateLayoutRect_Original;

thread_local void* t_rowLayoutInDoLayout;
// File Explorer's inset before the first cell's icon, in DIPs.
constexpr int kRowEndInset = 4;

void WINAPI Layout_UpdateLayoutRect_Hook(void* container,
                                         int cxContainer,
                                         int cyContainer,
                                         void* child,
                                         int x,
                                         int y,
                                         int cx,
                                         int cy) {
    if (Diag::kEnabled && t_rowLayoutInDoLayout) {
        WCHAR key[128];
        swprintf_s(key, L"row ulr match=%d x=%d y0=%d", container == t_rowLayoutInDoLayout,
                   x, y == 0);
        Diag::Note(key);
    }
    if (container && container == t_rowLayoutInDoLayout && x == 0) {
        int left = g_settings.itemPaddingLeft;
        int right = g_settings.itemPaddingRight;
        if (Diag::kEnabled) {
            WCHAR key[96];
            swprintf_s(key, L"row rect container=%d row=%d", cxContainer, cx);
            Diag::Note(key);
        }
        // A row as wide as the list (no item width) doesn't include the
        // padding: it's widened by it.
        if (cx >= cxContainer) {
            cx += left + right;
        } else {
            // The first cell has an inset of its own before its icon, the
            // last one none after its text (Size is right aligned): the row
            // reaches that much further right, so both ends look the same.
            cx += MulDiv(kRowEndInset, t_dpi, 96);
        }
        x -= left;
    }
    Layout_UpdateLayoutRect_Original(container, cxContainer, cyContainer, child,
                                     x, y, cx, cy);
}

using ItemRowLayout_SelfLayoutDoLayout_t = void(WINAPI*)(void* pThis,
                                                         int cx,
                                                         int cy);
ItemRowLayout_SelfLayoutDoLayout_t ItemRowLayout_SelfLayoutDoLayout_Original;
void WINAPI ItemRowLayout_SelfLayoutDoLayout_Hook(void* pThis, int cx, int cy) {
    // Direction 1 places the items in columns (the List view); the others
    // stack rows from the top.
    bool apply = t_attachedWindows > 0 && !g_unloading && pThis &&
                 Layout_UpdateLayoutRect_Original &&
                 ItemLayout_GetVirtualDirection &&
                 (g_settings.itemPaddingLeft || g_settings.itemPaddingRight) &&
                 ItemLayout_GetVirtualDirection(pThis) != 1;
    if (Diag::kEnabled) {
        WCHAR key[128];
        swprintf_s(key, L"row dolayout attached=%d ulr=%d dir=%d l=%d r=%d",
                   t_attachedWindows, Layout_UpdateLayoutRect_Original != nullptr,
                   ItemLayout_GetVirtualDirection && pThis
                       ? ItemLayout_GetVirtualDirection(pThis)
                       : -9,
                   g_settings.itemPaddingLeft, g_settings.itemPaddingRight);
        Diag::Note(key);
    }
    void* previous = t_rowLayoutInDoLayout;
    t_rowLayoutInDoLayout = apply ? pThis : nullptr;
    ItemRowLayout_SelfLayoutDoLayout_Original(pThis, cx, cy);
    t_rowLayoutInDoLayout = previous;
}

////////////////////////////////////////////////////////////////////////////////
// Rendering resources shared by all windows

winrt::com_ptr<ID2D1Factory> g_d2dFactory;
winrt::com_ptr<IDWriteFactory> g_dwriteFactory;

struct TextFormats {
    winrt::com_ptr<IDWriteTextFormat> label;     // 13, left
    winrt::com_ptr<IDWriteTextFormat> header;    // 13 semibold, left
    winrt::com_ptr<IDWriteTextFormat> tile;      // 12, centered
    winrt::com_ptr<IDWriteTextFormat> status;    // 12, left
    winrt::com_ptr<IDWriteTextFormat> center;    // 13, centered
    winrt::com_ptr<IDWriteTextFormat> title;     // 22 semibold, left
    winrt::com_ptr<IDWriteTextFormat> section;   // 14 semibold, left
    winrt::com_ptr<IDWriteTextFormat> icon14;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> icon16;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> icon18;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> icon32;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> chevron;   // glyphs
    winrt::com_ptr<IDWriteInlineObject> ellipsis;
} g_text;

PCWSTR IconFontFamily() {
    static PCWSTR family = []() -> PCWSTR {
        winrt::com_ptr<IDWriteFontCollection> fonts;
        if (g_dwriteFactory &&
            SUCCEEDED(g_dwriteFactory->GetSystemFontCollection(fonts.put(),
                                                               FALSE))) {
            UINT32 index;
            BOOL exists = FALSE;
            if (SUCCEEDED(fonts->FindFamilyName(L"Segoe Fluent Icons", &index,
                                                &exists)) &&
                exists) {
                return L"Segoe Fluent Icons";
            }
        }
        return L"Segoe MDL2 Assets";
    }();
    return family;
}

winrt::com_ptr<IDWriteTextFormat> CreateFormat(PCWSTR family,
                                               float size,
                                               DWRITE_FONT_WEIGHT weight,
                                               DWRITE_TEXT_ALIGNMENT align) {
    winrt::com_ptr<IDWriteTextFormat> format;
    if (FAILED(g_dwriteFactory->CreateTextFormat(
            family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", format.put()))) {
        return nullptr;
    }
    format->SetTextAlignment(align);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (g_text.ellipsis) {
        DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        format->SetTrimming(&trimming, g_text.ellipsis.get());
    }
    return format;
}

bool InitRendering() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
                                 g_d2dFactory.put()))) {
        return false;
    }
    if (FAILED(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(g_dwriteFactory.put())))) {
        return false;
    }

    PCWSTR uiFont = L"Segoe UI Variable Text";
    auto base = CreateFormat(uiFont, 14, DWRITE_FONT_WEIGHT_NORMAL,
                             DWRITE_TEXT_ALIGNMENT_LEADING);
    if (!base)
        return false;
    g_dwriteFactory->CreateEllipsisTrimmingSign(base.get(),
                                                g_text.ellipsis.put());

    auto icon = [](float size) {
        return CreateFormat(IconFontFamily(), size, DWRITE_FONT_WEIGHT_NORMAL,
                            DWRITE_TEXT_ALIGNMENT_CENTER);
    };
    g_text.label = CreateFormat(uiFont, 13, DWRITE_FONT_WEIGHT_NORMAL,
                                DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.header = CreateFormat(uiFont, 13, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                 DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.tile = CreateFormat(uiFont, 12, DWRITE_FONT_WEIGHT_NORMAL,
                               DWRITE_TEXT_ALIGNMENT_CENTER);
    g_text.status = CreateFormat(uiFont, 12, DWRITE_FONT_WEIGHT_NORMAL,
                                 DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.center = CreateFormat(uiFont, 13, DWRITE_FONT_WEIGHT_NORMAL,
                                 DWRITE_TEXT_ALIGNMENT_CENTER);
    g_text.title = CreateFormat(L"Segoe UI Variable Display", 22,
                                DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.section = CreateFormat(uiFont, 14, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                  DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.icon14 = icon(14);
    g_text.icon16 = icon(16);
    g_text.icon18 = icon(18);
    g_text.icon32 = icon(32);
    g_text.chevron = icon(10);
    return g_text.label && g_text.header && g_text.tile && g_text.status &&
           g_text.center && g_text.title && g_text.section && g_text.icon14 &&
           g_text.icon16 && g_text.icon18 && g_text.icon32 && g_text.chevron;
}

void UninitRendering() {
    g_text = {};
    g_dwriteFactory = nullptr;
    g_d2dFactory = nullptr;
}

D2D1_COLOR_F ColorF(COLORREF color, float alpha = 1.0f) {
    return D2D1::ColorF(GetRValue(color) / 255.0f, GetGValue(color) / 255.0f,
                        GetBValue(color) / 255.0f, alpha);
}

D2D1_COLOR_F ColorF(UINT32 rgb, float alpha = 1.0f) {
    return D2D1::ColorF(((rgb >> 16) & 0xFF) / 255.0f,
                        ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f,
                        alpha);
}

struct Palette {
    D2D1_COLOR_F text;
    D2D1_COLOR_F textSecondary;
    D2D1_COLOR_F hover;
    D2D1_COLOR_F pressed;
    D2D1_COLOR_F selectedFill;
    D2D1_COLOR_F selectedBorder;
    D2D1_COLOR_F separator;
    D2D1_COLOR_F panel;
    D2D1_COLOR_F dropFill;
    D2D1_COLOR_F dropBorder;
    D2D1_COLOR_F tint;
    D2D1_COLOR_F card;
    D2D1_COLOR_F accent;
};

Palette GetPalette() {
    bool dark = g_darkMode;
    COLORREF neutral = dark ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    Palette p;
    p.text = ColorF(neutral, dark ? 0.92f : 0.9f);
    p.textSecondary = ColorF(neutral, dark ? 0.6f : 0.6f);
    p.hover = ColorF(neutral, dark ? 0.055f : 0.045f);
    p.pressed = ColorF(neutral, dark ? 0.035f : 0.03f);
    p.selectedFill = ColorF(neutral, dark ? 0.075f : 0.06f);
    p.selectedBorder = ColorF(neutral, dark ? 0.07f : 0.06f);
    p.separator = ColorF(neutral, dark ? 0.09f : 0.1f);
    p.panel = ColorF(PanelColor());
    BackdropTintColor tint = BackdropTint();
    p.tint = ColorF(tint.color, tint.alpha);
    p.card = dark ? ColorF(neutral, 0.05f)
                  : ColorF(RGB(0xFF, 0xFF, 0xFF), 0.6f);
    p.accent = ColorF(SelectionColor());
    p.dropFill = ColorF(SelectionColor(), 0.16f);
    p.dropBorder = ColorF(SelectionColor(), 0.6f);
    return p;
}

////////////////////////////////////////////////////////////////////////////////
// Sidebar data

struct SideItem {
    std::wstring name;
    std::wstring parsing;
    PIDLIST_ABSOLUTE pidl = nullptr;
    HICON icon = nullptr;
    PCWSTR glyph = nullptr;
    UINT32 glyphColor = 0;
};

void FreeItems(std::vector<SideItem>& items) {
    for (auto& item : items) {
        if (item.pidl)
            ILFree(item.pidl);
        if (item.icon)
            DestroyIcon(item.icon);
    }
    items.clear();
}

struct SideData {
    std::vector<SideItem> favorites;
    std::vector<SideItem> drives;
};

struct KnownFolderGlyph {
    const KNOWNFOLDERID* id;
    PCWSTR glyph;
    UINT32 color;
};

const KnownFolderGlyph kKnownFolderGlyphs[] = {
    {&FOLDERID_Desktop, L"\uE7F4", 0x4CC2FF},
    {&FOLDERID_Downloads, L"\uE896", 0x6CCB5F},
    {&FOLDERID_Documents, L"\uE8A5", 0x7AA7FF},
    {&FOLDERID_Pictures, L"\uEB9F", 0xC890F0},
    {&FOLDERID_Videos, L"\uE714", 0xF5739A},
    {&FOLDERID_Music, L"\uE8D6", 0xFF9C5A},
};

HICON GetPidlIcon(PCIDLIST_ABSOLUTE pidl) {
    SHFILEINFOW info{};
    if (!SHGetFileInfoW(reinterpret_cast<PCWSTR>(pidl), 0, &info,
                        sizeof(info),
                        SHGFI_PIDL | SHGFI_ICON | SHGFI_LARGEICON)) {
        return nullptr;
    }
    return info.hIcon;
}

std::wstring GetPidlName(PCIDLIST_ABSOLUTE pidl, SIGDN type) {
    std::wstring result;
    PWSTR name = nullptr;
    if (SUCCEEDED(SHGetNameFromIDList(pidl, type, &name)) && name) {
        result = name;
        CoTaskMemFree(name);
    }
    return result;
}

void LoadFavorites(std::vector<SideItem>& favorites) {
    // The Frequent Places folder lists the pinned folders first, followed by
    // the frequently used ones; only pinned items are shown.
    PIDLIST_ABSOLUTE folderPidl = nullptr;
    if (FAILED(SHParseDisplayName(
            L"shell:::{3936E9E4-D92C-4EEE-A85A-BC16D5EA0819}", nullptr,
            &folderPidl, 0, nullptr))) {
        return;
    }

    winrt::com_ptr<IShellFolder> folder;
    HRESULT hr = SHBindToObject(nullptr, folderPidl, nullptr,
                                IID_PPV_ARGS(folder.put()));
    winrt::com_ptr<IEnumIDList> enumerator;
    if (SUCCEEDED(hr)) {
        hr = folder->EnumObjects(nullptr, SHCONTF_FOLDERS | SHCONTF_NONFOLDERS,
                                 enumerator.put());
    }
    if (FAILED(hr) || !enumerator) {
        ILFree(folderPidl);
        return;
    }

    PROPERTYKEY isPinnedKey{};
    bool haveIsPinned =
        SUCCEEDED(PSGetPropertyKeyFromName(L"System.Home.IsPinned",
                                           &isPinnedKey));

    std::vector<std::pair<std::wstring, std::wstring>> knownPaths;
    for (auto const& known : kKnownFolderGlyphs) {
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(*known.id, KF_FLAG_DEFAULT, nullptr,
                                           &path)) &&
            path) {
            knownPaths.push_back({path, known.glyph});
            CoTaskMemFree(path);
        } else {
            knownPaths.push_back({L"", known.glyph});
        }
    }

    PITEMID_CHILD child = nullptr;
    while (favorites.size() < 48 && enumerator->Next(1, &child, nullptr) == S_OK) {
        PIDLIST_ABSOLUTE pidl = ILCombine(folderPidl, child);
        CoTaskMemFree(child);
        if (!pidl)
            continue;

        winrt::com_ptr<IShellItem2> item;
        if (FAILED(SHCreateItemFromIDList(pidl, IID_PPV_ARGS(item.put())))) {
            ILFree(pidl);
            continue;
        }

        if (haveIsPinned) {
            BOOL pinned = FALSE;
            if (SUCCEEDED(item->GetBool(isPinnedKey, &pinned)) && !pinned) {
                ILFree(pidl);
                continue;
            }
        }

        // Use the target's own ID list, so that navigating and context menus
        // act on the folder itself rather than on the Quick access entry.
        SideItem side;
        side.name = GetPidlName(pidl, SIGDN_NORMALDISPLAY);
        side.parsing = GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
        PIDLIST_ABSOLUTE target = nullptr;
        if (!side.parsing.empty() &&
            SUCCEEDED(SHParseDisplayName(side.parsing.c_str(), nullptr,
                                         &target, 0, nullptr)) &&
            target) {
            ILFree(pidl);
            side.pidl = target;
        } else {
            side.pidl = pidl;
        }

        for (size_t i = 0; i < knownPaths.size(); i++) {
            if (!knownPaths[i].first.empty() &&
                _wcsicmp(knownPaths[i].first.c_str(), side.parsing.c_str()) ==
                    0) {
                side.glyph = kKnownFolderGlyphs[i].glyph;
                side.glyphColor = kKnownFolderGlyphs[i].color;
                break;
            }
        }
        // The shell icon is loaded even for special folders, so that the
        // "Show special icons" setting applies without reloading.
        side.icon = GetPidlIcon(side.pidl);

        favorites.push_back(std::move(side));
    }

    ILFree(folderPidl);
}

void LoadDrives(std::vector<SideItem>& drives, bool userFolder) {
    // The user, above the drives: opens the profile folder.
    PIDLIST_ABSOLUTE profile = nullptr;
    if (userFolder &&
        SUCCEEDED(SHGetKnownFolderIDList(FOLDERID_Profile, 0, nullptr,
                                         &profile)) &&
        profile) {
        SideItem item;
        item.pidl = profile;
        item.parsing = GetPidlName(profile, SIGDN_DESKTOPABSOLUTEPARSING);
        WCHAR user[257] = {};
        DWORD length = ARRAYSIZE(user);
        if (GetUserNameW(user, &length) && user[0])
            item.name = user;
        else
            item.name = GetPidlName(profile, SIGDN_NORMALDISPLAY);
        item.glyph = L"\uE77B";
        item.glyphColor = 0xC890F0;
        item.icon = GetPidlIcon(profile);
        drives.push_back(std::move(item));
    }

    DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if (!(mask & (1u << i)))
            continue;
        WCHAR root[] = {static_cast<WCHAR>(L'A' + i), L':', L'\\', 0};
        UINT type = GetDriveTypeW(root);
        if (type == DRIVE_NO_ROOT_DIR || type == DRIVE_UNKNOWN)
            continue;

        SideItem drive;
        drive.parsing = root;
        drive.pidl = ILCreateFromPathW(root);
        if (!drive.pidl)
            continue;
        drive.name = GetPidlName(drive.pidl, SIGDN_NORMALDISPLAY);
        if (drive.name.empty())
            drive.name = root;
        drive.icon = GetPidlIcon(drive.pidl);
        drives.push_back(std::move(drive));
    }
}

// Sidebar data is loaded on worker threads, which can block on slow drives.
// The count lets unloading wait for them.
std::atomic<int> g_workerCount;

// The shelf is shared by all windows of the process.
std::mutex g_shelfMutex;
std::vector<std::wstring> g_shelf;

std::vector<std::wstring> GetShelf() {
    std::lock_guard<std::mutex> lock(g_shelfMutex);
    return g_shelf;
}

////////////////////////////////////////////////////////////////////////////////
// Home page items, shared by all windows and kept in the mod's storage

enum class HomeKind { Folder, App, File, Command, Website };
constexpr int kHomeKindCount = 5;

// How the window of a started program shows.
enum HomeShow { kShowNormal, kShowMinimized, kShowMaximized, kShowHidden };

struct HomeItem {
    UINT id = 0;  // Identifies the item in this process; not stored.
    HomeKind kind = HomeKind::File;
    std::wstring target;   // A path, a program or command, or a URL.
    std::wstring args;
    std::wstring startIn;  // Working directory.
    std::wstring label;    // Custom name; empty for the default one.
    std::wstring icon;     // "file[,index]", an image, or "glyph:E8B7".
    bool admin = false;
    int show = kShowNormal;
};

struct HomeEntry {
    HomeItem item;
    std::wstring name;  // Shown under the tile.
};

std::mutex g_homeMutex;
std::vector<HomeItem> g_homeItems;
std::atomic<UINT> g_homeNextId{1};

HomeKind ClassifyHomeItem(std::wstring const& path);

// Each item is stored in a value of its own ("homeItem0", "homeItem1", ...)
// with their number in "homeItemCount", as
// "v2|kind|target|args|startIn|label|icon|admin|show|". The fields are escaped
// so that no value holds a line break, a quote or a "|", and none starts or
// ends with a space: the portable Windhawk keeps mod storage in an INI file.
std::wstring EscapeHomeField(std::wstring const& value) {
    std::wstring out;
    for (WCHAR c : value) {
        if (c == L'\\') {
            out += L"\\\\";
        } else if (c == L'|') {
            out += L"\\p";
        } else if (c == L'"') {
            out += L"\\q";
        } else if (c < 0x20) {
            WCHAR buffer[8];
            swprintf_s(buffer, ARRAYSIZE(buffer), L"\\u%04X", c);
            out += buffer;
        } else {
            out += c;
        }
    }
    return out;
}

std::wstring UnescapeHomeField(std::wstring const& value) {
    std::wstring out;
    for (size_t i = 0; i < value.size(); i++) {
        WCHAR c = value[i];
        if (c != L'\\' || i + 1 >= value.size()) {
            out += c;
            continue;
        }
        WCHAR next = value[++i];
        if (next == L'p') {
            out += L'|';
        } else if (next == L'q') {
            out += L'"';
        } else if (next == L'u' && i + 4 < value.size()) {
            out += static_cast<WCHAR>(
                wcstoul(value.substr(i + 1, 4).c_str(), nullptr, 16));
            i += 4;
        } else {
            out += next;
        }
    }
    return out;
}

std::wstring EncodeHomeItem(HomeItem const& item) {
    std::wstring out =
        L"v2|" + std::to_wstring(static_cast<int>(item.kind)) + L"|";
    for (auto const* field :
         {&item.target, &item.args, &item.startIn, &item.label, &item.icon}) {
        out += EscapeHomeField(*field);
        out += L'|';
    }
    out += item.admin ? L"1|" : L"0|";
    out += std::to_wstring(item.show) + L"|";
    return out;
}

bool DecodeHomeItem(std::wstring const& value, HomeItem& item) {
    std::vector<std::wstring> fields;
    size_t start = 0;
    for (size_t i = 0; i <= value.size(); i++) {
        if (i == value.size() || value[i] == L'|') {
            fields.push_back(value.substr(start, i - start));
            start = i + 1;
        }
    }
    if (fields.size() < 9 || fields[0] != L"v2")
        return false;
    int kind = _wtoi(fields[1].c_str());
    if (kind < 0 || kind >= kHomeKindCount)
        return false;
    item.kind = static_cast<HomeKind>(kind);
    item.target = UnescapeHomeField(fields[2]);
    item.args = UnescapeHomeField(fields[3]);
    item.startIn = UnescapeHomeField(fields[4]);
    item.label = UnescapeHomeField(fields[5]);
    item.icon = UnescapeHomeField(fields[6]);
    item.admin = fields[7] == L"1";
    item.show = std::clamp(_wtoi(fields[8].c_str()), 0, 3);
    return !item.target.empty();
}

std::wstring HomeValueName(int index) {
    return L"homeItem" + std::to_wstring(index);
}

std::wstring ReadStoredString(PCWSTR name) {
    std::vector<WCHAR> buffer(65536);
    Wh_GetStringValue(name, buffer.data(), buffer.size());
    buffer.back() = 0;
    return buffer.data();
}

void SaveHomeItemsLocked();

std::vector<HomeItem> DefaultHomeItems() {
    std::vector<HomeItem> items;
    auto add = [&](HomeKind kind, PCWSTR target, PCWSTR args,
                   PCWSTR startIn, PCWSTR label) {
        HomeItem item;
        item.kind = kind;
        item.target = target;
        item.args = args;
        item.startIn = startIn;
        item.label = label;
        items.push_back(std::move(item));
    };
    add(HomeKind::Folder, L"C:\\Program Files", L"", L"", L"");
    add(HomeKind::App, L"%WINDIR%\\System32\\notepad.exe", L"", L"", L"Notepad");
    add(HomeKind::Command, L"cmd.exe", L"/k cd /d C:\\", L"C:\\",
        L"Command Prompt");
    add(HomeKind::Website, L"https://example.com/", L"", L"", L"");
    add(HomeKind::Website, L"https://dan13.me/?utm_source=explorer-new-look",
        L"", L"", L"");
    return items;
}

void LoadHomeItems() {
    std::vector<HomeItem> items;
    int count = Wh_GetIntValue(L"homeItemCount", -1);
    if (count >= 0) {
        for (int i = 0; i < count && i < 1000; i++) {
            HomeItem item;
            if (DecodeHomeItem(ReadStoredString(HomeValueName(i).c_str()),
                               item)) {
                items.push_back(std::move(item));
            }
        }
    } else {
        // Before: just paths, one per line, in "homeItems".
        std::wstring legacy = ReadStoredString(L"homeItems");
        size_t start = 0;
        for (size_t i = 0; i <= legacy.size(); i++) {
            if (i == legacy.size() || legacy[i] == L'\n') {
                std::wstring path = legacy.substr(start, i - start);
                start = i + 1;
                if (path.empty())
                    continue;
                HomeItem item;
                item.kind = ClassifyHomeItem(path);
                item.target = std::move(path);
                items.push_back(std::move(item));
            }
        }
        // Nothing stored yet: start with a few examples, one of each kind.
        // They're saved right away, so removing them sticks.
        if (legacy.empty())
            items = DefaultHomeItems();
    }
    for (auto& item : items)
        item.id = g_homeNextId++;

    std::lock_guard<std::mutex> lock(g_homeMutex);
    g_homeItems = std::move(items);
    if (count < 0)
        SaveHomeItemsLocked();
}

void SaveHomeItemsLocked() {
    int previous = Wh_GetIntValue(L"homeItemCount", 0);
    int count = static_cast<int>(g_homeItems.size());
    for (int i = 0; i < count; i++) {
        Wh_SetStringValue(HomeValueName(i).c_str(),
                          EncodeHomeItem(g_homeItems[i]).c_str());
    }
    // The count last, so that a reader doesn't see items not written yet.
    Wh_SetIntValue(L"homeItemCount", count);
    for (int i = count; i < previous; i++)
        Wh_DeleteValue(HomeValueName(i).c_str());
    Wh_DeleteValue(L"homeItems");
}

std::vector<HomeItem> GetHomeItems() {
    std::lock_guard<std::mutex> lock(g_homeMutex);
    return g_homeItems;
}

HomeKind ClassifyHomeItem(std::wstring const& path) {
    if (_wcsnicmp(path.c_str(), L"shell:AppsFolder", 16) == 0)
        return HomeKind::App;
    DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES &&
        (attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return HomeKind::Folder;
    }
    if (_wcsnicmp(path.c_str(), L"shell:", 6) == 0 ||
        _wcsnicmp(path.c_str(), L"::", 2) == 0) {
        return HomeKind::Folder;
    }
    PCWSTR extension = PathFindExtensionW(path.c_str());
    for (PCWSTR app : {L".exe", L".lnk", L".url", L".appref-ms", L".msc",
                       L".bat", L".cmd", L".ps1"}) {
        if (_wcsicmp(extension, app) == 0)
            return HomeKind::App;
    }
    return HomeKind::File;
}

std::wstring HomeDisplayName(std::wstring const& path) {
    SHFILEINFOW info{};
    if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                       SHGFI_DISPLAYNAME) &&
        info.szDisplayName[0]) {
        return info.szDisplayName;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (SUCCEEDED(SHParseDisplayName(path.c_str(), nullptr, &pidl, 0,
                                     nullptr))) {
        PWSTR name = nullptr;
        std::wstring result;
        if (SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_NORMALDISPLAY, &name))) {
            result = name;
            CoTaskMemFree(name);
        }
        ILFree(pidl);
        if (!result.empty())
            return result;
    }
    return PathFindFileNameW(path.c_str());
}

////////////////////////////////////////////////////////////////////////////////
// Window state

constexpr WCHAR kOverlayClassName[] = L"ExplorerNewLook_" WH_MOD_ID;
constexpr UINT kMsgRelayout = WM_APP + 1;
constexpr UINT kMsgSideData = WM_APP + 2;
constexpr UINT kMsgShelfChanged = WM_APP + 3;
constexpr UINT kMsgHomeChanged = WM_APP + 4;
constexpr UINT kMsgFavoritesChanged = WM_APP + 5;
constexpr UINT kMsgFavoritesReordered = WM_APP + 7;
// A double-click on empty space in the file list: go to the parent folder.
constexpr UINT kMsgGoUp = WM_APP + 8;
// Split view: turn it on or off, and make a pane (wParam) the active tab.
constexpr UINT kMsgSplitToggle = WM_APP + 14;
constexpr UINT kMsgSplitActivate = WM_APP + 15;
// A command of the other pane's address row (wParam: CloneCommand, lParam:
// the breadcrumb index or a heap std::wstring*).
constexpr UINT kMsgCloneCommand = WM_APP + 16;
constexpr UINT_PTR kTimerTick = 1;
constexpr UINT_PTR kTimerUnnudge = 2;
constexpr UINT_PTR kTimerReloadFavorites = 3;
// Starts renaming an item the custom context menu created.
constexpr UINT_PTR kTimerEditNewItem = 4;
// Single window: a folder of a window that was closed, opened in a new tab
// (lParam: PIDLIST_ABSOLUTE, freed by the receiver), and the timer waiting
// for the new tab.
constexpr UINT kMsgOpenInTab = WM_APP + 11;
constexpr UINT_PTR kTimerOpenInTab = 5;
// After the active tab changes: File Explorer resets the command bar's
// background, which is styled again right away instead of on the next tick.
constexpr UINT_PTR kTimerSettle = 7;
// Follows the mouse over the caption buttons (UpdateCaptionTint).
constexpr UINT_PTR kTimerCaption = 8;
constexpr UINT kMsgGetShellBrowser = WM_USER + 7;

// Width of the collapsed sidebar, and room made left of the tabs for the
// sidebar button, in DIPs.
constexpr int kRailWidth = 52;
constexpr int kToggleSize = 34;
constexpr double kTabsShift = 48;

enum HitKind {
    kHitNone,
    kHitHome,
    kHitFavorite,
    kHitDrive,
    kHitShelfItem,
    kHitFavoritesHeader,
    kHitDrivesHeader,
    kHitShelfHeader,
    kHitShelfClear,  // The trash button on the Shelf header.
    kHitSettings,
    kHitToggle,
    kHitHomeItem,
    kHitHomeDrive,  // A drive on the Home page; index into `drives`.
    kHitHomeAdd,
    kHitHomeGroup,
    kHitNav,
    kHitViewMode,
    kHitGit,  // The git branch in the bottom bar: opens the branch popover.
};

struct Hit {
    D2D1_RECT_F rect;
    HitKind kind;
    int index;
};

struct SavedValue {
    winrt::weak_ref<wf::IInspectable> object;
    mux::DependencyProperty property{nullptr};
    wf::IInspectable value{nullptr};
};

struct ShelfDropTarget;

struct WindowState {
    HWND hWnd = nullptr;
    // An item made by the custom context menu, renamed once the view shows
    // it.
    std::wstring editPath;
    int editTries = 0;
    HWND overlay = nullptr;
    HWND tooltip = nullptr;
    UINT dpi = 96;

    // Geometry in client pixels of the File Explorer window.
    int clientW = 0;
    int clientH = 0;
    int asideW = 0;
    int tabTop = 0;
    int panelTop = 0;
    // The top of the address bar row; with the glass panel, the panel starts
    // a few pixels below it, level with the top of the sidebar.
    int zoneTop = 0;
    // The selected tab, which gets the panel's background (glass panel).
    RECT selectedTabRect{};
    int panelRight = 0;
    int panelBottom = 0;
    int contentBottom = 0;
    bool translucent = false;
    // The backdrop and caption color were applied again once the window was
    // shown (see OnTick).
    bool backdropShown = false;
    RECT regionKey[12] = {};
    RECT geometryKey[2] = {};

    // Measured from the active tab: the width of the native navigation pane
    // with its splitter, and the height of the native status bar. Both are
    // pushed out of view.
    int navOffset = 0;
    int statusH = 0;

    // The rectangle File Explorer wants for each tab window, and what the mod
    // changed about the tab windows for a translucent panel.
    std::unordered_map<HWND, RECT> intended;
    std::unordered_map<HWND, LONG> tabExStyle;
    std::unordered_map<HWND, LONG> tabStyle;
    std::unordered_map<HWND, RECT> tabRegion;
    std::unordered_map<HWND, COLORREF> tabKey;

    // With a translucent panel: the file list background color, which is made
    // transparent in the tab window, and the window drawing the panel color
    // underneath it.
    COLORREF viewKey = 0;
    ULONGLONG lastKeyCheck = 0;
    HWND backing = nullptr;
    BYTE backingAlpha = 0;
    IDropTarget* backingDrop = nullptr;
    bool backingTracking = false;
    // A WM_MOUSELEAVE of the file list held back while the mouse is over a
    // transparent part of it (see SuppressViewLeave).
    HWND suppressedLeave = nullptr;
    bool islandHover = false;

    // XAML elements of the mod over File Explorer's XAML island: the top of
    // the sidebar (Home, the navigation buttons, the Favorites header), the
    // sidebar button in the tab row, and the backdrop tint right of the
    // panel. Elements drawn by the sidebar window can't be clicked there.
    muxc::Primitives::Popup zonePopup{nullptr};
    // Over the top of the Home page, where the hidden address bar and command
    // bar are: their island would take the clicks otherwise.
    muxc::Primitives::Popup homeHeaderPopup{nullptr};
    SIZE homeHeaderSize{};
    muxc::Primitives::Popup togglePopup{nullptr};
    muxc::Primitives::Popup rightPopup{nullptr};
    std::vector<std::pair<winrt::weak_ref<wf::IInspectable>,
                          winrt::event_token>>
        xamlClicks;
    winrt::weak_ref<wf::IInspectable> xamlHome;
    winrt::weak_ref<wf::IInspectable> xamlNav[4];
    std::wstring xamlKey;
    // Removes the XAML event handlers of the input catcher.
    std::vector<std::function<void()>> xamlRevokers;

    // Rounded tabs: the tab items styled so far, the hovered ones, and the
    // event handlers to remove.
    std::vector<winrt::weak_ref<wf::IInspectable>> styledTabs;
    // The rounded background added to each tab: (tab item, pill).
    std::vector<std::pair<winrt::weak_ref<wf::IInspectable>,
                          winrt::weak_ref<wf::IInspectable>>>
        tabPills;
    winrt::weak_ref<wf::IInspectable> addButton;
    double addButtonShift = 0;
    RECT addButtonRect{};      // In client pixels, measured with the shift.
    HWND hookedTitleBar = nullptr;  // The subclassed title bar window.
    // The passthrough region added for the new tab button, if any.
    RECT addButtonPassthrough{};
    std::set<void*> hoveredTabs;
    std::vector<std::tuple<winrt::weak_ref<wf::IInspectable>,
                           winrt::event_token, winrt::event_token>>
        tabPointerTokens;
    winrt::weak_ref<wf::IInspectable> tabSelector;
    winrt::event_token tabSelectionToken{};
    bool xamlZone = false;       // The top of the sidebar is XAML.
    bool xamlFavHeader = false;  // Including the Favorites header.
    bool xamlToggle = false;     // The sidebar button in the tab row is XAML.

    MARGINS appliedMargins{-2, -2, -2, -2};
    MARGINS explorerMargins{};
    bool haveExplorerMargins = false;
    int explorerBackdrop = -1;

    // XAML header.
    bool headerApplied = false;
    // Revokes the LayoutUpdated handler of the header.
    std::function<void()> layoutRevoker;
    // The tab row's tint, cleared under the caption button the mouse is
    // over (see UpdateCaptionTint).
    muxm::LinearGradientBrush tintGradient{nullptr};
    winrt::weak_ref<wf::IInspectable> tintRow;
    // An element of the mod at the bottom of the tab row which puts the tint
    // back under the cleared band below the caption buttons.
    winrt::weak_ref<wf::IInspectable> captionPatch;
    int captionHover = -1;
    // Solid themes: where the tint was last kept off the caption buttons, in
    // the row's 0..1 range (left) and DIPs (top).
    double captionBand[2]{-1, -1};
    // Where the caption buttons start and end, in pixels from the left of
    // their bounds: minimize, maximize and close start, close ends. Measured
    // once for bounds of this size (see MeasureCaptionButtons).
    SIZE captionLayoutSize{};
    int captionEdges[4]{};
    bool layoutPosted = false;
    std::vector<SavedValue> saved;
    winrt::weak_ref<wf::IInspectable> navBar;
    winrt::weak_ref<wf::IInspectable> commandBarControl;
    // The command bar given the address bar's background while the header
    // stays above the panel.
    winrt::weak_ref<wf::IInspectable> clearedCommandBar;
    muxm::Brush commandBarBrush{nullptr};  // The address bar's background.
    winrt::weak_ref<wf::IInspectable> tabList;
    mux::Thickness tabListBase{};  // Its margin before the mod.
    double tabListShift = 0;       // The room left of the tabs, in DIPs.
    // An empty TabStripHeader of that width, if the TabView had none.
    winrt::weak_ref<wf::IInspectable> tabSpacer;
    // Back, forward, up and refresh in the address bar row, and whether File
    // Explorer has them enabled.
    winrt::weak_ref<wf::IInspectable> navButtons[4];
    mux::Thickness navButtonBase[4]{};  // Their margins before the mod.
    bool navEnabled[4] = {true, true, true, true};
    mux::Thickness navBase{};
    mux::Thickness commandBase{};
    bool islandTinted = false;  // The whole island has the backdrop tint.
    bool tabRowTinted = false;  // Only the tab row has it.
    int headerTopPx = -1;
    RECT toggleRect{};  // In client pixels; empty while the tabs aren't moved.

    // Split view: two tabs of the window shown side by side in the panel.
    // The left pane is the tab that was active when the split started, the
    // right one a new tab opened to the same folder. File Explorer's address
    // bar and command bar work on the active tab, so a click in a pane makes
    // its tab the active one.
    bool split = false;
    // Laid out split right now: one of the panes is the active tab. With
    // another tab in front, the window is laid out as usual.
    bool splitOn = false;
    HWND panes[2] = {};
    int activePane = -1;
    // The right pane's tab until its window shows up.
    GUID pendingPaneId{};
    std::set<HWND> splitBefore;
    ULONGLONG splitStart = 0;
    double splitRatio = 0.5;
    // The rectangle File Explorer wants for the active tab.
    RECT splitBase{};
    // In client pixels: the visible part of each pane, the gap between them
    // (which can be dragged) and the line marking the active pane.
    RECT paneRect[2] = {};
    RECT dividerRect{};
    // The sides of the active pane's border, over the file list.
    RECT borderRects[2] = {};
    RECT splitGeometryKey[4] = {};
    // The header (address bar, command bar) is over the active pane only;
    // the other pane's header area shows its folder's name.
    double headerExtraLeft = 0;
    double headerExtraRight = 0;
    std::wstring inactivePaneName;
    // File Explorer has one address bar and command bar per window, on the
    // active tab. The other pane gets an address row of the mod's own,
    // working on that pane's tab directly.
    muxc::Primitives::Popup clonePopup{nullptr};
    std::wstring cloneKey;
    winrt::weak_ref<wf::IInspectable> cloneRoot;
    winrt::weak_ref<wf::IInspectable> cloneCrumbs;
    winrt::weak_ref<wf::IInspectable> clonePathBorder;
    double cloneRightInset = 0;
    double cloneAddressLeft = 0;
    winrt::weak_ref<wf::IInspectable> clonePathBox;
    winrt::weak_ref<wf::IInspectable> cloneSearch;
    winrt::weak_ref<wf::IInspectable> cloneUp;
    HWND clonePane = nullptr;
    // The folder shown, and the breadcrumb's folders, outermost first.
    std::wstring cloneParsing;
    std::vector<PIDLIST_ABSOLUTE> cloneCrumbPidls;
    bool cloneEditing = false;
    bool cloneShown = false;
    bool dividerDragging = false;
    // File Explorer's id of each tab the mod knows it for.
    std::unordered_map<HWND, GUID> tabIds;
    // The left edge of the region given to a pane's window (its navigation
    // pane is cut off), by window.
    std::unordered_map<HWND, int> paneRegion;
    // The split button left of the caption buttons.
    RECT splitRect{};
    muxc::Primitives::Popup splitPopup{nullptr};
    winrt::weak_ref<wf::IInspectable> splitButton;
    int splitButtonState = -1;
    bool splitHover = false;
    // The bottom of File Explorer's address row, in client pixels.
    int navBottomPx = -1;
    // The other pane's file list starts right below its address row, higher
    // than the active pane's (which has the command bar above it): its top,
    // and the part of the header area it takes.
    int otherTop = 0;
    RECT raiseHole{};
    RECT islandHole{};
    bool islandRegion = false;
    // The pane with the keyboard focus (or last clicked), which has the
    // border.
    int focusPane = 0;
    HWND lastActiveTab = nullptr;
    ULONGLONG settleUntil = 0;
    ULONGLONG attachTime = 0;
    // Default folder: the window was just created (not open before the mod
    // loaded), the tabs seen so far, and a new tab waiting for its folder.
    bool fresh = false;
    bool tabsSeen = false;
    std::set<HWND> knownTabs;
    HWND pendingTab = nullptr;
    ULONGLONG pendingTime = 0;
    // Single window: folders waiting to be opened in new tabs, and the tabs
    // that were there before the new tab was asked for.
    std::vector<PIDLIST_ABSOLUTE> tabQueue;
    std::set<HWND> tabsBefore;
    bool tabWaiting = false;
    ULONGLONG tabTime = 0;
    bool nudged = false;
    HWND nudgedIsland = nullptr;
    SIZE nudgedSize{};

    // Sidebar.
    bool collapsed = false;
    std::vector<SideItem> favorites;
    std::vector<SideItem> drives;
    bool loading = false;
    ULONGLONG lastLoad = 0;
    std::wstring currentParsing;
    std::wstring statusText;
    // The git branch of the current folder (empty when not in a repository
    // or Git isn't installed), the folder it was read for and when.
    std::wstring gitBranch;
    std::wstring gitFolder;
    ULONGLONG gitTime = 0;
    int gitGeneration = 0;
    // The active folder view's mode: 0 Details, 1 Large icons, 2 another
    // mode, -1 no folder view.
    int viewMode = -1;
    // The view buttons in the status bar, in client pixels.
    RECT viewButtonsRect{};
    // The git branch in the status bar (clickable), in client pixels.
    RECT gitRect{};
    struct {
        int count = -1;
        int selected = -1;
        int first = -2;
        int focused = -2;
        std::wstring folder;
        ULONGLONG time = 0;
    } statusKey;
    std::map<std::wstring, HICON> shelfIcons;

    // Home page.
    bool homeOpen = false;
    std::wstring homeOpenedAt;
    std::vector<HomeEntry> home;
    std::unordered_map<std::wstring, winrt::com_ptr<ID2D1Bitmap>> homeBitmaps;
    std::set<int> homeSelection;  // Indexes into `home`.
    int homeDriveSelected = -1;   // Index into `drives`.
    // The drag-selection rectangle on the Home page, in DIPs.
    bool homeMarquee = false;
    D2D1_POINT_2F homeMarqueeStart{};
    D2D1_POINT_2F homeMarqueeEnd{};
    std::set<int> homeMarqueeBase;
    // Reordering items by dragging them.
    bool homeDragging = false;
    std::vector<UINT> homeDragIds;
    int homeDragIndex = -1;       // The item that was pressed.
    int homeDropAnchor = -1;      // Dropped before or after this item.
    bool homeDropAfter = false;
    D2D1_POINT_2F homeDragPoint{};
    D2D1_POINT_2F homeGrabOffset{};  // Pointer from the tile's corner.
    float homeScroll = 0;
    float homeMaxScroll = 0;
    D2D1_RECT_F homeZone{};

    // Reordering favorites by dragging them.
    bool favDragging = false;
    int favDragIndex = -1;    // The favorite being dragged.
    int favDropAnchor = -1;   // Dropped before or after this favorite.
    bool favDropAfter = false;
    D2D1_POINT_2F favDragPoint{};
    D2D1_POINT_2F favGrabOffset{};  // Pointer from the tile's corner.
    D2D1_SIZE_F favDragSize{};      // The tile's size.

    // Rendering.
    winrt::com_ptr<ID2D1DCRenderTarget> rt;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    std::unordered_map<HICON, winrt::com_ptr<ID2D1Bitmap>> bitmaps;

    // Interaction.
    std::vector<Hit> hits;
    D2D1_RECT_F shelfZone{};
    D2D1_RECT_F favoritesZone{};
    D2D1_RECT_F homeButtonZone{};  // The sidebar's Home button; files drop.
    bool homeButtonDropHover = false;
    int hover = -1;
    int pressed = -1;
    POINT pressPoint{};
    bool trackingMouse = false;
    float scrollY = 0;
    float maxScroll = 0;
    bool favoritesExpanded = true;
    bool drivesExpanded = true;
    bool shelfExpanded = true;
    bool dropHover = false;
    bool favoritesDropHover = false;
    bool sideLoaded = false;
    winrt::com_ptr<IContextMenu2> menu2;
    winrt::com_ptr<IContextMenu3> menu3;
    ShelfDropTarget* dropTarget = nullptr;
};

std::mutex g_windowsMutex;
std::unordered_map<HWND, WindowState*> g_windows;

// Set while the mod moves a tab window itself, so that the move isn't taken
// for File Explorer's layout.
thread_local bool t_ownTabMove;
thread_local HHOOK t_keyboardHook;
thread_local HHOOK t_messageHook;
thread_local bool t_inRelayout;
// Set while mouse input taken from the XAML island is handed to the sidebar.
thread_local bool t_forwardingInput;

// Whether the Home page shows folders, apps and files in their own sections
// (the default) or all items together.
// Read once and cached: it's checked on every paint.
std::atomic<int> g_homeGrouped{-1};

bool HomeGrouped() {
    int value = g_homeGrouped.load();
    if (value < 0) {
        value = Wh_GetIntValue(L"homeGrouped", 0) != 0;
        g_homeGrouped = value;
    }
    return value != 0;
}

// Whether the Home page shows the drives at its top.
std::atomic<int> g_homeShowDrives{-1};

bool HomeShowDrives() {
    int value = g_homeShowDrives.load();
    if (value < 0) {
        value = Wh_GetIntValue(L"homeShowDrives", 0) != 0;
        g_homeShowDrives = value;
    }
    return value != 0;
}

int Scale(WindowState* s, int value) {
    return MulDiv(value, s->dpi, 96);
}

float PxToDip(WindowState* s, int px) {
    return px * 96.0f / s->dpi;
}

LONG DipToPx(WindowState* s, float dip) {
    return static_cast<LONG>(std::lround(dip * s->dpi / 96.0f));
}

void UpdateXamlSidebar(WindowState* s);
void TeardownXamlSidebar(WindowState* s);

bool NavButtonsInSidebar(WindowState* s);

// With every section of the sidebar turned off, the expanded sidebar is only
// as wide as the collapsed one, and the collapsed one is hidden: the panel
// then starts the panel gap from the window's edge, as on the right. Only
// while the toggle is in the title bar, where it can bring the sidebar back.
bool SidebarCanHide(WindowState* s) {
    return !g_settings.showHome && !g_settings.showFavorites &&
           !g_settings.showDrives && !g_settings.showShelf &&
           !g_settings.showSettings && !IsRectEmpty(&s->toggleRect) &&
           !NavButtonsInSidebar(s);
}

int SidebarDip(WindowState* s) {
    if (SidebarCanHide(s))
        return s->collapsed ? g_settings.panelGap : kRailWidth;
    if (s->collapsed)
        return kRailWidth;
    return g_settings.sidebarWidth;
}

WindowState* FindWindowState(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    auto it = g_windows.find(hWnd);
    return it != g_windows.end() ? it->second : nullptr;
}

constexpr UINT kMsgTryHeader = WM_APP + 9;
// The header was laid out again: the panel follows it right away.
constexpr UINT kMsgHeaderLayout = WM_APP + 10;

// Where the tabs and the new tab button were moved to, in DIPs, remembered
// across windows and sessions so that a new window puts them there from the
// start instead of moving them once they're measured.
constexpr double kUnknownShift = -1e9;
double g_tabShiftDip = kUnknownShift;
double g_addButtonShiftDip = kUnknownShift;

double LoadShift(PCWSTR name, double* cache) {
    if (*cache == kUnknownShift) {
        int value = Wh_GetIntValue(name, INT_MIN);
        *cache = value == INT_MIN ? 0 : value / 10.0;
        if (value == INT_MIN)
            *cache = kUnknownShift;
    }
    return *cache;
}

void StoreShift(PCWSTR name, double* cache, double value) {
    int stored = static_cast<int>(std::lround(value * 10));
    int previous = *cache == kUnknownShift
                       ? INT_MIN
                       : static_cast<int>(std::lround(*cache * 10));
    *cache = value;
    if (stored != previous)
        Wh_SetIntValue(name, stored);
}

void PostToThreadOverlays(DWORD threadId) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    for (auto const& [hWnd, s] : g_windows) {
        if (s->overlay &&
            GetWindowThreadProcessId(s->overlay, nullptr) == threadId) {
            PostMessageW(s->overlay, kMsgTryHeader, 0, 0);
        }
    }
}

void PostToAllOverlays(UINT message) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    for (auto const& [hWnd, s] : g_windows) {
        if (s->overlay)
            PostMessageW(s->overlay, message, 0, 0);
    }
}

// The order of the favorites, by parsing name. Quick access has no API to
// reorder its pins, so the order the favorites were dragged into is kept in
// the mod's storage ("favoriteOrder0", "favoriteOrder1", ... and their count
// in "favoriteOrderCount") and applied on top of Quick access's order.
// Folders not in it (pinned later) come after the others.
std::mutex g_favoriteOrderMutex;
std::vector<std::wstring> g_favoriteOrder;

std::wstring FavoriteOrderValueName(int index) {
    return L"favoriteOrder" + std::to_wstring(index);
}

void LoadFavoriteOrder() {
    std::vector<std::wstring> order;
    int count = Wh_GetIntValue(L"favoriteOrderCount", 0);
    for (int i = 0; i < count && i < 200; i++) {
        WCHAR buffer[1024];
        buffer[0] = 0;
        Wh_GetStringValue(FavoriteOrderValueName(i).c_str(), buffer,
                          ARRAYSIZE(buffer));
        buffer[ARRAYSIZE(buffer) - 1] = 0;
        if (*buffer)
            order.push_back(buffer);
    }
    std::lock_guard<std::mutex> lock(g_favoriteOrderMutex);
    g_favoriteOrder = std::move(order);
}

void SaveFavoriteOrder(std::vector<std::wstring> order) {
    {
        std::lock_guard<std::mutex> lock(g_favoriteOrderMutex);
        if (order == g_favoriteOrder)
            return;
        int previous = Wh_GetIntValue(L"favoriteOrderCount", 0);
        int count = static_cast<int>(order.size());
        for (int i = 0; i < count; i++) {
            Wh_SetStringValue(FavoriteOrderValueName(i).c_str(),
                              order[i].c_str());
        }
        Wh_SetIntValue(L"favoriteOrderCount", count);
        for (int i = count; i < previous; i++)
            Wh_DeleteValue(FavoriteOrderValueName(i).c_str());
        g_favoriteOrder = std::move(order);
    }
    PostToAllOverlays(kMsgFavoritesReordered);
}

bool IsPathKind(HomeKind kind) {
    return kind == HomeKind::Folder || kind == HomeKind::App ||
           kind == HomeKind::File;
}

// Adds items at the end. A path already on the page (without arguments) isn't
// added again.
void AddHomeItemList(std::vector<HomeItem> items) {
    {
        std::lock_guard<std::mutex> lock(g_homeMutex);
        for (auto& item : items) {
            if (item.target.empty() || g_homeItems.size() >= 300)
                continue;
            bool exists = false;
            if (IsPathKind(item.kind) && item.args.empty()) {
                for (auto const& existing : g_homeItems) {
                    if (IsPathKind(existing.kind) && existing.args.empty() &&
                        _wcsicmp(existing.target.c_str(),
                                 item.target.c_str()) == 0) {
                        exists = true;
                        break;
                    }
                }
            }
            if (exists)
                continue;
            item.id = g_homeNextId++;
            g_homeItems.push_back(std::move(item));
        }
        SaveHomeItemsLocked();
    }
    PostToAllOverlays(kMsgHomeChanged);
}

// Adds paths as items of `kind`, or of the kind they look like when it's null.
void AddHomeItems(std::vector<std::wstring> const& paths,
                  HomeKind const* kind = nullptr) {
    std::vector<HomeItem> items;
    for (auto const& path : paths) {
        HomeItem item;
        item.kind = kind ? *kind : ClassifyHomeItem(path);
        item.target = path;
        items.push_back(std::move(item));
    }
    AddHomeItemList(std::move(items));
}

void RemoveHomeItems(std::set<UINT> const& ids) {
    {
        std::lock_guard<std::mutex> lock(g_homeMutex);
        g_homeItems.erase(std::remove_if(g_homeItems.begin(),
                                         g_homeItems.end(),
                                         [&](HomeItem const& item) {
                                             return ids.count(item.id) > 0;
                                         }),
                          g_homeItems.end());
        SaveHomeItemsLocked();
    }
    PostToAllOverlays(kMsgHomeChanged);
}

void UpdateHomeItem(HomeItem const& updated) {
    {
        std::lock_guard<std::mutex> lock(g_homeMutex);
        bool found = false;
        for (auto& item : g_homeItems) {
            if (item.id == updated.id) {
                item = updated;
                found = true;
            }
        }
        if (!found)
            return;
        SaveHomeItemsLocked();
    }
    PostToAllOverlays(kMsgHomeChanged);
}

// Moves the items `ids` (keeping their order) before or after `anchor`.
void MoveHomeItems(std::vector<UINT> const& ids, UINT anchor, bool after) {
    {
        std::lock_guard<std::mutex> lock(g_homeMutex);
        std::vector<HomeItem> moving;
        std::vector<HomeItem> rest;
        for (auto const& item : g_homeItems) {
            bool moved =
                std::find(ids.begin(), ids.end(), item.id) != ids.end();
            (moved ? moving : rest).push_back(item);
        }
        auto it = std::find_if(rest.begin(), rest.end(),
                               [&](HomeItem const& item) {
                                   return item.id == anchor;
                               });
        if (moving.empty() || it == rest.end())
            return;
        if (after)
            ++it;
        rest.insert(it, moving.begin(), moving.end());
        bool changed = false;
        for (size_t i = 0; i < rest.size(); i++) {
            if (rest[i].id != g_homeItems[i].id)
                changed = true;
        }
        if (!changed)
            return;
        g_homeItems = std::move(rest);
        SaveHomeItemsLocked();
    }
    PostToAllOverlays(kMsgHomeChanged);
}

////////////////////////////////////////////////////////////////////////////////
// DWM

using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original;
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hWnd,
                                                 const MARGINS* margins) {
    MARGINS ours{};
    bool replace = false;
    if (!g_unloading && margins) {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        auto it = g_windows.find(hWnd);
        if (it != g_windows.end()) {
            WindowState* s = it->second;
            s->explorerMargins = *margins;
            s->haveExplorerMargins = true;
            if (s->appliedMargins.cxLeftWidth != -2) {
                ours = s->appliedMargins;
                replace = true;
            }
        }
    }
    return DwmExtendFrameIntoClientArea_Original(hWnd,
                                                 replace ? &ours : margins);
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
bool IsAttachedWindow(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    return g_windows.count(hWnd) != 0;
}

// Solid themes: the caption color, the theme's (see ApplyBackdrop).
void ApplyCaptionColor(HWND hWnd) {
    COLORREF caption = kDwmColorDefault;
    if (IsSolidTheme(g_settings.theme))
        caption = BackdropTint().color;
    DwmSetWindowAttribute_Original(hWnd, kDwmwaCaptionColor, &caption,
                                   sizeof(caption));
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hWnd,
                                          DWORD attribute,
                                          LPCVOID value,
                                          DWORD size) {
    // Solid themes: File Explorer setting its frame up (dark mode, the
    // caption color) while a window opens would undo the theme's caption
    // color, which the buttons are drawn on: it's set again after.
    if (!g_unloading && IsSolidTheme(g_settings.theme) &&
        (attribute == kDwmwaCaptionColor ||
         attribute == 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */) &&
        IsAttachedWindow(hWnd)) {
        HRESULT result = S_OK;
        if (attribute != kDwmwaCaptionColor) {
            result =
                DwmSetWindowAttribute_Original(hWnd, attribute, value, size);
        }
        ApplyCaptionColor(hWnd);
        return result;
    }
    if (!g_unloading && attribute == kDwmwaSystemBackdropType && value &&
        size == sizeof(int) && EffectiveBackdrop() != kBackdropDefault) {
        bool replace = false;
        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            auto it = g_windows.find(hWnd);
            if (it != g_windows.end()) {
                it->second->explorerBackdrop = *static_cast<const int*>(value);
                replace = true;
            }
        }
        if (replace) {
            int backdrop = EffectiveBackdrop();
            HRESULT result = DwmSetWindowAttribute_Original(
                hWnd, attribute, &backdrop, sizeof(backdrop));
            if (IsSolidTheme(g_settings.theme))
                ApplyCaptionColor(hWnd);
            return result;
        }
    }
    return DwmSetWindowAttribute_Original(hWnd, attribute, value, size);
}

void ApplyBackdrop(WindowState* s) {
    // Solid themes: the caption buttons are drawn on the window's own
    // background, which the theme's opaque tint can't cover without hiding
    // them; without a backdrop it's the caption color, set to the theme's.
    ApplyCaptionColor(s->hWnd);
    int backdrop = EffectiveBackdrop();
    if (backdrop == kBackdropDefault) {
        if (s->explorerBackdrop < 0)
            return;
        backdrop = s->explorerBackdrop;
    }
    DwmSetWindowAttribute_Original(s->hWnd, kDwmwaSystemBackdropType,
                                   &backdrop, sizeof(backdrop));
}

////////////////////////////////////////////////////////////////////////////////
// XAML header (tabs, address bar and command bar)

// XAML elements reported by the File Explorer hooks, with their thread. A
// window's tick looks for its own header among the ones of its thread.
struct XamlSource {
    DWORD threadId;
    winrt::weak_ref<wf::IInspectable> object;
};
std::mutex g_xamlSourcesMutex;
std::vector<XamlSource> g_xamlSources;
std::atomic<bool> g_xamlHooked;

// Asks the windows of a thread to look for their header right away, instead
// of at the next tick, so that it doesn't visibly move after the window is
// shown.
void PostToThreadOverlays(DWORD threadId);

void AddXamlSourceLocked(wf::IInspectable const& object);
void ApplyHeaderNow(DWORD threadId);

// Styles the header the moment File Explorer reports a part of it, before
// the window shows it. A window which isn't handled yet is attached first.
void AddXamlSource(wf::IInspectable const& object) {
    if (g_unloading || !object)
        return;
    AddXamlSourceLocked(object);
    ApplyHeaderNow(GetCurrentThreadId());
    // Again once the element is in the tree, if it isn't yet.
    PostToThreadOverlays(GetCurrentThreadId());
}

void AddXamlSourceLocked(wf::IInspectable const& object) {
    winrt::weak_ref<wf::IInspectable> weak;
    try {
        weak = TryMakeWeak(object);
    } catch (...) {
        return;
    }
    if (!weak)
        return;

    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
    if (g_xamlSources.size() > 64) {
        g_xamlSources.erase(
            std::remove_if(g_xamlSources.begin(), g_xamlSources.end(),
                           [](XamlSource const& source) {
                               return !source.object.get();
                           }),
            g_xamlSources.end());
    }
    g_xamlSources.push_back({threadId, std::move(weak)});
}

mux::XamlRoot GetXamlRootOf(wf::IInspectable const& object) {
    if (auto root = object.try_as<mux::XamlRoot>())
        return root;
    if (auto element = object.try_as<mux::UIElement>())
        return element.XamlRoot();
    return nullptr;
}

HWND GetXamlRootWindow(mux::XamlRoot const& xamlRoot) {
    auto environment = xamlRoot.ContentIslandEnvironment();
    if (!environment)
        return nullptr;
    HWND hWnd = reinterpret_cast<HWND>(
        static_cast<uintptr_t>(environment.AppWindowId().Value));
    return hWnd ? GetAncestor(hWnd, GA_ROOT) : nullptr;
}

mux::FrameworkElement FindElement(mux::DependencyObject const& root,
                                  std::initializer_list<PCWSTR> classNames,
                                  PCWSTR name,
                                  int depth = 0) {
    if (!root || depth > 48)
        return nullptr;
    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (!child)
            continue;
        if (auto element = child.try_as<mux::FrameworkElement>()) {
            bool match = false;
            if (name) {
                match = element.Name() == name;
            } else {
                auto className = winrt::get_class_name(child);
                for (PCWSTR candidate : classNames) {
                    if (className == candidate) {
                        match = true;
                        break;
                    }
                }
            }
            if (match)
                return element;
        }
        if (auto found = FindElement(child, classNames, name, depth + 1))
            return found;
    }
    return nullptr;
}

mux::FrameworkElement FindByName(mux::DependencyObject const& root,
                                 PCWSTR name) {
    return FindElement(root, {}, name);
}

void SaveAndSet(WindowState* s,
                mux::DependencyObject const& object,
                mux::DependencyProperty const& property,
                wf::IInspectable const& value) {
    bool known = false;
    for (auto const& saved : s->saved) {
        auto savedObject = saved.object.get();
        if (savedObject && savedObject == object &&
            saved.property == property) {
            known = true;
            break;
        }
    }
    if (!known) {
        auto weak = TryMakeWeak(object);
        if (!weak)
            return;
        s->saved.push_back(
            {std::move(weak), property, object.ReadLocalValue(property)});
    }
    object.SetValue(property, value);
}

void TeardownRoundedTabs(WindowState* s);
void UpdateRoundedTabs(WindowState* s);
void UpdateHeaderForHome(WindowState* s);

void RestoreHeader(WindowState* s) {
    if (s->layoutRevoker) {
        try {
            s->layoutRevoker();
        } catch (...) {
        }
        s->layoutRevoker = nullptr;
    }
    try {
        auto object = s->captionPatch.get();
        auto patch = object ? object.try_as<mux::UIElement>() : nullptr;
        auto parent =
            patch ? muxm::VisualTreeHelper::GetParent(patch).try_as<muxc::Panel>()
                  : nullptr;
        uint32_t index;
        if (parent && parent.Children().IndexOf(patch, index))
            parent.Children().RemoveAt(index);
    } catch (...) {
    }
    s->captionPatch = nullptr;
    s->tintGradient = nullptr;
    s->tintRow = nullptr;
    s->captionHover = -1;
    TeardownXamlSidebar(s);
    TeardownRoundedTabs(s);
    for (auto it = s->saved.rbegin(); it != s->saved.rend(); ++it) {
        try {
            auto object = it->object.get();
            auto dependencyObject =
                object ? object.try_as<mux::DependencyObject>() : nullptr;
            if (!dependencyObject)
                continue;
            if (it->value == mux::DependencyProperty::UnsetValue())
                dependencyObject.ClearValue(it->property);
            else
                dependencyObject.SetValue(it->property, it->value);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }
    s->saved.clear();
    s->navBar = nullptr;
    s->commandBarControl = nullptr;
    s->clearedCommandBar = nullptr;
    s->commandBarBrush = nullptr;
    s->tabList = nullptr;
    for (auto& button : s->navButtons)
        button = nullptr;
    for (bool& enabled : s->navEnabled)
        enabled = true;
    s->headerApplied = false;
    s->islandTinted = false;
    s->tabRowTinted = false;
    s->headerTopPx = -1;
    s->toggleRect = {};
    s->splitRect = {};
    s->tabSpacer = nullptr;
}

mux::Thickness AddThickness(mux::Thickness t, double left, double right) {
    t.Left += left;
    t.Right += right;
    return t;
}

// Makes s->tabListShift DIPs of room left of the tabs. Through the TabView's
// header when it has none: the TabView leaves the header's width out of the
// room it gives the tabs, so with many tabs the new tab button still ends
// where File Explorer's drag area starts. A left margin on the tab list would
// push the button into the drag area, where it can't be clicked.
void ApplyTabShift(WindowState* s, mux::FrameworkElement const& tabList) {
    if (!s->tabSpacer) {
        mux::DependencyObject node = tabList;
        muxc::TabView tabView{nullptr};
        while (node && !tabView) {
            node = muxm::VisualTreeHelper::GetParent(node);
            tabView = node ? node.try_as<muxc::TabView>() : nullptr;
        }
        if (tabView && !tabView.TabStripHeader()) {
            muxc::Border spacer;
            spacer.IsHitTestVisible(false);
            SaveAndSet(s, tabView, muxc::TabView::TabStripHeaderProperty(),
                       spacer);
            s->tabSpacer = TryMakeWeak(spacer);
        }
    }
    auto object = s->tabSpacer.get();
    if (auto spacer = object ? object.try_as<muxc::Border>() : nullptr) {
        // A negative shift (never expected) goes to the margin.
        spacer.Width(std::max(0.0, s->tabListShift));
        tabList.Margin(AddThickness(s->tabListBase,
                                    std::min(0.0, s->tabListShift), 0));
        return;
    }
    tabList.Margin(AddThickness(s->tabListBase, s->tabListShift, 0));
}

winrt::Windows::UI::Color XamlColor(COLORREF color, BYTE alpha) {
    return {alpha, GetRValue(color), GetGValue(color), GetBValue(color)};
}

// Updates the parts of the header which depend on the sidebar width.
bool HeaderGapActive();
constexpr int kHeaderGapDip = 6;

void UpdateHeaderMargins(WindowState* s) {
    if (!s->headerApplied)
        return;
    // In the split view, over the active pane.
    double left = SidebarDip(s) + s->headerExtraLeft;
    double right = g_settings.panelGap + s->headerExtraRight;
    try {
        if (auto object = s->navBar.get()) {
            auto margin = AddThickness(s->navBase, left, right);
            if (HeaderGapActive())
                margin.Top += kHeaderGapDip;
            object.as<mux::FrameworkElement>().Margin(margin);
        }
        if (auto object = s->commandBarControl.get()) {
            object.as<mux::FrameworkElement>().Margin(
                AddThickness(s->commandBase, left, right));
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

// The leftmost and rightmost controls inside a bar (buttons, the search box),
// with their left and right edges in the bar's coordinates. Controls nearly
// as wide as the bar (the bar's own parts) are skipped.
struct BarExtents {
    mux::FrameworkElement first{nullptr};
    mux::FrameworkElement last{nullptr};
    double left = 0;
    double right = 0;
};

void FindBarExtents(mux::FrameworkElement const& bar,
                    mux::DependencyObject const& node,
                    BarExtents& extents,
                    int depth = 0) {
    if (depth > 40)
        return;
    double barWidth = bar.ActualWidth();
    int count = muxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(node, i)
                         .try_as<mux::FrameworkElement>();
        if (!child || child.Visibility() != mux::Visibility::Visible)
            continue;
        double width = child.ActualWidth();
        // Containers of items (the command bar's CommandBars, holding e.g.
        // Details) are wider than what they show; only their items count.
        bool container = child.try_as<muxc::CommandBar>() ||
                         (child.try_as<muxc::ItemsControl>() &&
                          !child.try_as<muxc::AutoSuggestBox>());
        if (!container && child.try_as<muxc::Control>() && width > 0 &&
            child.ActualHeight() > 0 && width < barWidth * 0.8) {
            auto origin = child.TransformToVisual(bar).TransformPoint({0, 0});
            double left = origin.X;
            double right = left + width;
            if (right > 0 && left < barWidth) {
                if (!extents.first || left < extents.left - 0.5) {
                    extents.first = child;
                    extents.left = left;
                }
                if (!extents.last || right > extents.right + 0.5) {
                    extents.last = child;
                    extents.right = right;
                }
            }
        }
        FindBarExtents(bar, child, extents, depth + 1);
    }
}

// The visible left edge of a control in `bar`'s coordinates. A command bar
// button draws its background on an inner border, inset from its bounds.
double VisibleLeft(mux::FrameworkElement const& control,
                   mux::FrameworkElement const& bar) {
    mux::FrameworkElement visible = control;
    for (PCWSTR name : {L"AppBarButtonInnerBorder",
                        L"AppBarToggleButtonInnerBorder"}) {
        if (auto inner = FindByName(control, name)) {
            if (inner.Visibility() == mux::Visibility::Visible &&
                inner.ActualWidth() > 0) {
                visible = inner;
                break;
            }
        }
    }
    return visible.TransformToVisual(bar).TransformPoint({0, 0}).X;
}

// File Explorer pads the address bar row differently from the command bar,
// so its first button and the search box are moved to leave the same space
// to the panel's edges as the command bar's first button (from its visible
// background, not its bounds). Checked each time the header is laid out, so
// that it follows the command bar's items as they load; once lined up, the
// differences are 0 and nothing changes.
void AlignHeaderInsets(WindowState* s) {
    if (!s->headerApplied)
        return;
    try {
        auto navObject = s->navBar.get();
        auto commandObject = s->commandBarControl.get();
        if (!navObject || !commandObject)
            return;
        auto navBar = navObject.as<mux::FrameworkElement>();
        auto commandBar = commandObject.as<mux::FrameworkElement>();
        double commandWidth = commandBar.ActualWidth();
        if (navBar.ActualWidth() <= 0 || commandWidth <= 0)
            return;
        BarExtents nav, command;
        FindBarExtents(navBar, navBar, nav);
        FindBarExtents(commandBar, commandBar, command);
        if (!nav.first || !nav.last || !command.first || !command.last)
            return;
        // Everything in the command bar's coordinates, whose edges are the
        // panel's.
        double inset = VisibleLeft(command.first, commandBar);
        double navLeft =
            nav.first.TransformToVisual(commandBar).TransformPoint({0, 0}).X;
        double navRight = nav.last.TransformToVisual(commandBar)
                              .TransformPoint({0, 0})
                              .X +
                          nav.last.ActualWidth();
        double leftDelta = navLeft - inset;
        double rightDelta = (commandWidth - navRight) - inset;
        if (std::abs(leftDelta) >= 1) {
            auto margin = nav.first.Margin();
            margin.Left -= leftDelta;
            SaveAndSet(s, nav.first, mux::FrameworkElement::MarginProperty(),
                       winrt::box_value(margin));
        }
        if (std::abs(rightDelta) >= 1) {
            auto margin = nav.last.Margin();
            margin.Right -= rightDelta;
            SaveAndSet(s, nav.last, mux::FrameworkElement::MarginProperty(),
                       winrt::box_value(margin));
        }
        if (std::abs(leftDelta) >= 1 || std::abs(rightDelta) >= 1) {
            Wh_Log(L"Address bar insets moved by %.1f, %.1f to %.1f (%s .. "
                   L"%s, %s .. %s)",
                   leftDelta, rightDelta, inset,
                   winrt::get_class_name(nav.first).c_str(),
                   winrt::get_class_name(nav.last).c_str(),
                   winrt::get_class_name(command.first).c_str(),
                   winrt::get_class_name(command.last).c_str());
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

void SetBackgroundOf(WindowState* s,
                     mux::DependencyObject const& object,
                     muxm::Brush const& brush) {
    if (auto panel = object.try_as<muxc::Panel>())
        SaveAndSet(s, panel, muxc::Panel::BackgroundProperty(), brush);
    else if (auto control = object.try_as<muxc::Control>())
        SaveAndSet(s, control, muxc::Control::BackgroundProperty(), brush);
    else if (auto border = object.try_as<muxc::Border>())
        SaveAndSet(s, border, muxc::Border::BackgroundProperty(), brush);
}

void StyleCommandBar(WindowState* s,
                     mux::FrameworkElement const& commandBarControl);
void TryApplyHeader(WindowState* s);
void Relayout(WindowState* s);

HWND FindIsland(HWND hWnd);
HWND WindowFromPointReal(POINT pt);

constexpr WCHAR kCaptionPatchName[] = L"ExplorerNewLookCaptionPatch";

// A horizontal gradient: `color` between `left` and `right` (fractions of the
// width), transparent elsewhere.
muxm::LinearGradientBrush BandBrush(double left, double right,
                                   winrt::Windows::UI::Color color) {
    muxm::LinearGradientBrush brush;
    brush.StartPoint(wf::Point{0, 0});
    brush.EndPoint(wf::Point{1, 0});
    auto clear = color;
    clear.A = 0;
    double offsets[4] = {left, left, right, right};
    for (int i = 0; i < 4; i++) {
        muxm::GradientStop stop;
        stop.Color(i == 1 || i == 2 ? color : clear);
        stop.Offset(offsets[i]);
        brush.GradientStops().Append(stop);
    }
    return brush;
}

// The element of the mod at the bottom of the tab row (see captionPatch),
// found by its name so there's only one.
muxc::Border EnsureCaptionPatch(WindowState* s,
                                mux::FrameworkElement const& row) {
    auto grid = row.try_as<muxc::Grid>();
    if (!grid)
        return nullptr;
    auto children = grid.Children();
    for (uint32_t i = 0; i < children.Size(); i++) {
        auto border = children.GetAt(i).try_as<muxc::Border>();
        if (border && border.Name() == kCaptionPatchName)
            return border;
    }
    muxc::Border patch;
    patch.Name(kCaptionPatchName);
    patch.IsHitTestVisible(false);
    patch.Visibility(mux::Visibility::Collapsed);
    // The background inside the border only: the border is the part below
    // the caption buttons.
    patch.BackgroundSizing(muxc::BackgroundSizing::InnerBorderEdge);
    // Covers the whole row like its background, padding included.
    auto padding = grid.Padding();
    patch.Margin(mux::Thickness{-padding.Left, -padding.Top, -padding.Right,
                                -padding.Bottom});
    muxc::Grid::SetRowSpan(patch, 16);
    muxc::Grid::SetColumnSpan(patch, 16);
    children.InsertAt(0, patch);
    s->captionPatch = TryMakeWeak(patch);
    return patch;
}

// The window of File Explorer's title bar which handles the caption buttons:
// it hit-tests them as HTMINBUTTON, HTMAXBUTTON and HTCLOSE, at the same
// places the system draws them and their hover.
HWND FindTitleBarWindow(HWND hWnd) {
    for (HWND child = GetWindow(hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (IsWindowVisible(child) &&
            IsWindowClass(child, L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS")) {
            return child;
        }
    }
    return nullptr;
}

// The caption button at a point in screen pixels: 0 minimize, 1 maximize,
// 2 close, -1 none.
int CaptionButtonAt(HWND titleBar, int x, int y) {
    DWORD_PTR result = HTNOWHERE;
    if (!SendMessageTimeoutW(titleBar, WM_NCHITTEST, 0, MAKELPARAM(x, y),
                             SMTO_ABORTIFHUNG, 50, &result)) {
        return -1;
    }
    switch (static_cast<LRESULT>(result)) {
        case HTMINBUTTON:
            return 0;
        case HTMAXBUTTON:
            return 1;
        case HTCLOSE:
            return 2;
    }
    return -1;
}

// Without the title bar window: the buttons are at the right of their
// bounds, which have some extra room left of them (about 8 DIPs at 125%).
double EstimateCaptionButtonWidth(HWND hWnd, RECT const& bounds) {
    UINT dpi = GetDpiForWindow(hWnd);
    double extra = 8.0 * (dpi ? dpi : 96) / 96;
    int width = bounds.right - bounds.left;
    return (width > extra * 2 ? width - extra : width) / 3.0;
}

// Finds the caption buttons' edges (captionEdges) by hit-testing the title
// bar, once for each size of their bounds. Hit-testing also moves the title
// bar's hover to the point tested, so this tests as few points as it can
// (a binary search per edge) and then tests the cursor again, which puts the
// hover back on the button under it before anything is drawn.
bool MeasureCaptionButtons(WindowState* s,
                           HWND titleBar,
                           RECT const& bounds,
                           POINT cursor) {
    SIZE size{bounds.right - bounds.left, bounds.bottom - bounds.top};
    if (size.cx == s->captionLayoutSize.cx &&
        size.cy == s->captionLayoutSize.cy) {
        return true;
    }
    // Along a row the hit-test goes: caption, minimize, maximize, close.
    // Edge k is the first x whose button is k or further right.
    int edges[4];
    for (int k = 0; k < 3; k++) {
        int lo = bounds.left, hi = bounds.right;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CaptionButtonAt(titleBar, mid, cursor.y) >= k)
                hi = mid;
            else
                lo = mid + 1;
        }
        edges[k] = lo - bounds.left;
    }
    edges[3] = size.cx;
    CaptionButtonAt(titleBar, cursor.x, cursor.y);
    for (int k = 0; k < 3; k++) {
        if (edges[k] >= edges[k + 1])
            return false;
    }
    std::copy(std::begin(edges), std::end(edges), s->captionEdges);
    s->captionLayoutSize = size;
    return true;
}

// Clears the tab row's tint under the caption button the mouse is over
// (minimize, maximize, close), and puts it back once the mouse leaves.
// Solid themes: their opaque tint would hide the buttons, which the system
// draws under the island. It's kept off all three for good (kCaptionAll):
// there the window's caption color is the theme's (ApplyBackdrop), and the
// buttons and their own hover show as they are.
constexpr int kCaptionAll = 3;

void UpdateCaptionTint(WindowState* s) {
    if (!s->tintGradient)
        return;
    int hover = -1;
    RECT bounds{};
    RECT window{};
    POINT cursor{};
    HWND titleBar = nullptr;
    double buttonWidth = 0;
    bool haveBounds =
        GetWindowRect(s->hWnd, &window) &&
        SUCCEEDED(DwmGetWindowAttribute(s->hWnd, DWMWA_CAPTION_BUTTON_BOUNDS,
                                        &bounds, sizeof(bounds))) &&
        bounds.right > bounds.left;
    if (haveBounds)
        OffsetRect(&bounds, window.left, window.top);
    if (haveBounds && GetCursorPos(&cursor) &&
        GetAncestor(WindowFromPointReal(cursor), GA_ROOT) == s->hWnd) {
        if (PtInRect(&bounds, cursor)) {
            titleBar = FindTitleBarWindow(s->hWnd);
            if (titleBar) {
                hover = CaptionButtonAt(titleBar, cursor.x, cursor.y);
            } else {
                buttonWidth = EstimateCaptionButtonWidth(s->hWnd, bounds);
                int fromRight =
                    buttonWidth > 0
                        ? (int)((bounds.right - cursor.x) / buttonWidth)
                        : 3;
                if (fromRight < 3)
                    hover = 2 - fromRight;
            }
        }
    }
    if (IsSolidTheme(g_settings.theme)) {
        if (!haveBounds)
            return;
        hover = kCaptionAll;
    }
    // The band under all three buttons follows the window's size (below).
    if (hover == s->captionHover && hover != kCaptionAll)
        return;

    // The hovered button's left and right edges, in screen pixels.
    double buttonLeft = 0, buttonRight = 0;
    if (hover == kCaptionAll) {
        buttonLeft = bounds.left;
        buttonRight = bounds.right;
    } else if (hover >= 0 && titleBar && MeasureCaptionButtons(s, titleBar, bounds,
                                                        cursor)) {
        buttonLeft = bounds.left + s->captionEdges[hover];
        buttonRight = bounds.left + s->captionEdges[hover + 1];
    } else if (hover >= 0) {
        if (buttonWidth <= 0)
            buttonWidth = EstimateCaptionButtonWidth(s->hWnd, bounds);
        buttonLeft = bounds.right - (3 - hover) * buttonWidth;
        buttonRight = bounds.right - (2 - hover) * buttonWidth;
    }

    try {
        auto object = s->tintRow.get();
        auto row = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        HWND island = FindIsland(s->hWnd);
        RECT islandRect{};
        double width = row ? row.ActualWidth() : 0;
        double height = row ? row.ActualHeight() : 0;
        if (!row || !row.XamlRoot() || !island ||
            !GetWindowRect(island, &islandRect) || width <= 0) {
            return;
        }
        auto stops = s->tintGradient.GradientStops();
        if (stops.Size() != 6)
            return;
        auto tintColor = stops.GetAt(0).Color();
        auto clearColor = tintColor;
        clearColor.A = 0;
        // Close: cleared, its own red is opaque. Minimize and maximize: their
        // hover is a faint white, so cleared they'd show the bare backdrop;
        // the tint stays there, lighter and weaker, so the button brightens
        // while keeping the theme's color.
        auto hoverColor = clearColor;
        if (hover != 2 && hover != kCaptionAll) {
            COLORREF lighter = MixColor(
                RGB(tintColor.R, tintColor.G, tintColor.B),
                g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0), 0.08f);
            hoverColor = XamlColor(
                lighter, static_cast<BYTE>(std::lround(tintColor.A * 0.55)));
        }
        double left = 1, right = 1, top = 0;
        if (hover >= 0) {
            double scale = row.XamlRoot().RasterizationScale();
            auto origin = row.TransformToVisual(nullptr).TransformPoint(
                wf::Point{0, 0});
            auto toRow = [&](double screenX) {
                double x = (screenX - islandRect.left) / scale - origin.X;
                return std::clamp(x / width, 0.0, 1.0);
            };
            left = toRow(buttonLeft);
            right = hover == 2 || hover == kCaptionAll ? 1.0
                                                       : toRow(buttonRight);
            // The tab row is taller than the buttons.
            top = std::clamp(
                (bounds.bottom - islandRect.top) / scale - origin.Y, 0.0,
                std::max(height, 0.0));
        }
        if (hover == kCaptionAll && s->captionHover == kCaptionAll &&
            std::abs(left - s->captionBand[0]) < 1e-4 &&
            std::abs(top - s->captionBand[1]) < 0.5) {
            return;
        }
        s->captionHover = hover;
        s->captionBand[0] = left;
        s->captionBand[1] = top;

        // The row's gradient is cleared between left and right, over its
        // whole height. The patch puts the hover color back above the
        // buttons' bottom and the tint below it. Without the patch the hover
        // color is used over the whole height.
        muxc::Border patch{nullptr};
        try {
            patch = EnsureCaptionPatch(s, row);
        } catch (...) {
        }
        auto bandColor = patch ? clearColor : hoverColor;
        double offsets[6] = {0, left, left, right, right, 1};
        for (uint32_t i = 0; i < 6; i++) {
            auto stop = stops.GetAt(i);
            stop.Offset(offsets[i]);
            stop.Color(hover >= 0 && (i == 2 || i == 3) ? bandColor : tintColor);
        }
        if (patch) {
            if (hover < 0) {
                patch.Visibility(mux::Visibility::Collapsed);
            } else {
                patch.Background(BandBrush(left, right, hoverColor));
                patch.BorderBrush(BandBrush(left, right, tintColor));
                patch.BorderThickness(
                    mux::Thickness{0, 0, 0, std::max(height - top, 0.0)});
                patch.Visibility(mux::Visibility::Visible);
            }
        }
    } catch (...) {
    }
}

// Hides the address bar's navigation buttons, or sets the gap between them.
// Also run each time the header is laid out: when the header is first
// applied the buttons may not be created yet, and they may be recreated.
void ApplyNavButtons(WindowState* s, mux::FrameworkElement const& navBar) {
    static PCWSTR const kNavButtonNames[] = {L"backButton", L"forwardButton",
                                             L"upButton", L"refreshButton"};
    for (int i = 0; i < 4; i++) try {
        mux::FrameworkElement button{nullptr};
        if (auto object = s->navButtons[i].get())
            button = object.try_as<mux::FrameworkElement>();
        if (!button || !muxm::VisualTreeHelper::GetParent(button)) {
            button = FindByName(navBar, kNavButtonNames[i]);
            s->navButtons[i] = button ? TryMakeWeak(button) : nullptr;
            s->navButtonBase[i] = button ? button.Margin() : mux::Thickness{};
        }
        if (!button)
            continue;
        if (g_settings.navButtonsInSidebar) {
            if (button.Visibility() != mux::Visibility::Collapsed) {
                SaveAndSet(s, button, mux::UIElement::VisibilityProperty(),
                           winrt::box_value(mux::Visibility::Collapsed));
            }
        } else if (g_settings.navButtonGap != 0 && i < 3) {
            // Only the right side: AlignHeaderInsets moves the first
            // button's left side.
            auto margin = button.Margin();
            double right = s->navButtonBase[i].Right + g_settings.navButtonGap;
            if (margin.Right != right) {
                margin.Right = right;
                SaveAndSet(s, button, mux::FrameworkElement::MarginProperty(),
                           winrt::box_value(margin));
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

bool ApplyHeader(WindowState* s, mux::XamlRoot const& xamlRoot) {
    auto content = xamlRoot.Content();
    if (!content)
        return false;

    auto navBar =
        FindElement(content, {L"FileExplorerExtensions.NavigationBarControl"},
                    nullptr);
    if (!navBar)
        return false;
    auto commandBarControl = FindElement(
        content,
        {L"FileExplorerExtensions.CommandBarControl_Wave1",
         L"FileExplorerExtensions.CommandBarControl"},
        nullptr);

    double radius = g_settings.panelRadius;
    muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));
    // A translucent panel is drawn as a whole by the sidebar window, behind
    // the header.
    muxm::SolidColorBrush panelBrush =
        g_darkMode ? transparent
                   : muxm::SolidColorBrush(XamlColor(PanelColor(), 255));

    s->navBase = navBar.Margin();
    SaveAndSet(s, navBar, mux::FrameworkElement::MarginProperty(),
               winrt::box_value(s->navBase));
    s->navBar = TryMakeWeak(navBar);

    ApplyNavButtons(s, navBar);
    if (auto grid = FindByName(navBar, L"NavigationBarControlGrid")
                        .try_as<muxc::Grid>()) {
        SaveAndSet(s, grid, muxc::Panel::BackgroundProperty(), panelBrush);
        SaveAndSet(s, grid, muxc::Grid::CornerRadiusProperty(),
                   winrt::box_value(mux::CornerRadius{radius, radius, 0, 0}));
    }

    s->headerApplied = true;
    if (commandBarControl)
        StyleCommandBar(s, commandBarControl);
    // The Home page may have opened before the header was found.
    if (s->homeOpen)
        UpdateHeaderForHome(s);

    // Room for the sidebar button left of the tabs, where the tabs were last
    // lined up.
    if (auto tabList = FindByName(content, L"TabListView")) {
        s->tabListBase = tabList.Margin();
        double cached = LoadShift(L"tabShift10", &g_tabShiftDip);
        s->tabListShift = cached != kUnknownShift ? cached : kTabsShift;
        // Saved for the restore; ApplyTabShift sets it.
        SaveAndSet(s, tabList, mux::FrameworkElement::MarginProperty(),
                   winrt::box_value(s->tabListBase));
        ApplyTabShift(s, tabList);
        s->tabList = TryMakeWeak(tabList);
    }

    // The tab row shows the backdrop directly; give it the same tint as the
    // sidebar.
    if (BackdropTintColor tint = BackdropTint(); tint.alpha > 0) {
        muxm::SolidColorBrush tintBrush(XamlColor(
            tint.color, static_cast<BYTE>(std::lround(tint.alpha * 255))));
        // Only the tab row, so that the panel part of the header has the same
        // backdrop under it as the file list. The whole island otherwise.
        size_t before = s->saved.size();
        if (auto tabRow = FindByName(content, L"TabContainerGrid")) {
            // The caption buttons are drawn by the system under the island,
            // so the tint dims them, hover colors included. The tint is a
            // gradient whose middle stops (hard edges) are moved under the
            // caption button the mouse is over and made transparent there,
            // so its hover and pressed colors show (UpdateCaptionTint).
            auto color = XamlColor(
                tint.color, static_cast<BYTE>(std::lround(tint.alpha * 255)));
            muxm::LinearGradientBrush gradient;
            // Horizontal: the default is diagonal, which slants the edges.
            gradient.StartPoint(wf::Point{0, 0});
            gradient.EndPoint(wf::Point{1, 0});
            for (double offset : {0.0, 1.0, 1.0, 1.0, 1.0, 1.0}) {
                muxm::GradientStop stop;
                stop.Color(color);
                stop.Offset(offset);
                gradient.GradientStops().Append(stop);
            }
            SetBackgroundOf(s, tabRow, gradient);
            s->tabRowTinted = s->saved.size() > before;
            if (s->tabRowTinted) {
                s->tintGradient = gradient;
                s->tintRow = TryMakeWeak(tabRow);
                s->captionHover = -1;
            }
        }
        if (!s->tabRowTinted) {
            SetBackgroundOf(s, content, tintBrush);
            s->islandTinted = s->saved.size() > before;
        }
    }

    // The panel follows the header as soon as it's laid out.
    try {
        HWND hWnd = s->hWnd;
        auto token = navBar.LayoutUpdated(
            [hWnd](wf::IInspectable const&, wf::IInspectable const&) {
                if (g_unloading)
                    return;
                WindowState* state = FindWindowState(hWnd);
                if (!state || state->layoutPosted || !state->overlay)
                    return;
                state->layoutPosted = true;
                PostMessageW(state->overlay, kMsgHeaderLayout, 0, 0);
            });
        auto weakNav = TryMakeWeak(navBar);
        s->layoutRevoker = [weakNav, token]() {
            if (auto object = weakNav.get())
                object.as<mux::FrameworkElement>().LayoutUpdated(token);
        };
    } catch (...) {
    }

    UpdateHeaderMargins(s);
    UpdateRoundedTabs(s);
    Wh_Log(L"Header moved into the panel for window %08X",
           (DWORD)(ULONG_PTR)s->hWnd);
    return true;
}

muxc::Grid CommandBarRootGrid(mux::FrameworkElement const& commandBarControl) {
    muxc::Grid rootGrid =
        FindByName(commandBarControl, L"CommandBarControlRootGrid")
            .try_as<muxc::Grid>();
    if (!rootGrid &&
        muxm::VisualTreeHelper::GetChildrenCount(commandBarControl) > 0) {
        rootGrid = muxm::VisualTreeHelper::GetChild(commandBarControl, 0)
                       .try_as<muxc::Grid>();
    }
    return rootGrid;
}

// Whether a background is still the one the mod set: transparent, or the
// panel color in light mode.
bool IsPanelBackground(muxm::Brush const& brush, bool allowPanel) {
    auto solid = brush ? brush.try_as<muxm::SolidColorBrush>() : nullptr;
    if (!solid)
        return false;
    auto color = solid.Color();
    if (color.A == 0)
        return true;
    COLORREF panel = PanelColor();
    return allowPanel && color.A == 255 && color.R == GetRValue(panel) &&
           color.G == GetGValue(panel) && color.B == GetBValue(panel);
}

// File Explorer may give the command bar its background back (it's dark
// then, instead of showing the panel), or replace it.
bool CommandBarStillStyled(mux::FrameworkElement const& commandBarControl) {
    if (!muxm::VisualTreeHelper::GetParent(commandBarControl))
        return false;
    bool light = !g_darkMode;
    if (auto rootGrid = CommandBarRootGrid(commandBarControl)) {
        if (!IsPanelBackground(rootGrid.Background(), light))
            return false;
    }
    for (PCWSTR name :
         {L"FileExplorerCommandBar", L"FileExplorerSecondaryCommandBar"}) {
        if (auto commandBar = FindByName(commandBarControl, name)
                                  .try_as<muxc::Control>()) {
            if (!IsPanelBackground(commandBar.Background(), false))
                return false;
        }
    }
    return true;
}

// The command bar can be created after the address bar.
void StyleCommandBar(WindowState* s,
                     mux::FrameworkElement const& commandBarControl) {
    double radius = g_settings.panelRadius;
    (void)radius;
    muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));
    muxm::SolidColorBrush panelBrush =
        g_darkMode ? transparent
                   : muxm::SolidColorBrush(XamlColor(PanelColor(), 255));
    {
        // Styled again when File Explorer resets its background; the margin
        // it had before is kept then, as the current one includes the
        // sidebar.
        auto previous = s->commandBarControl.get();
        if (!previous || previous != commandBarControl) {
            s->commandBase = commandBarControl.Margin();
            SaveAndSet(s, commandBarControl,
                       mux::FrameworkElement::MarginProperty(),
                       winrt::box_value(s->commandBase));
            s->commandBarControl = TryMakeWeak(commandBarControl);
            if (s->homeOpen)
                UpdateHeaderForHome(s);
        }
        muxc::Grid rootGrid = CommandBarRootGrid(commandBarControl);
        if (rootGrid) {
            SaveAndSet(s, rootGrid, muxc::Panel::BackgroundProperty(),
                       panelBrush);
            SaveAndSet(s, rootGrid, muxc::Grid::CornerRadiusProperty(),
                       winrt::box_value(mux::CornerRadius{0, 0, 0, 0}));
            if (!g_settings.separatorAfterNavigationBar ||
                !g_settings.separatorAfterCommandBar) {
                // Its top edge is the line between the address bar and the
                // command bar, its bottom edge the line below the command bar.
                auto border = rootGrid.BorderThickness();
                if (!g_settings.separatorAfterNavigationBar)
                    border.Top = 0;
                if (!g_settings.separatorAfterCommandBar)
                    border.Bottom = 0;
                SaveAndSet(s, rootGrid, muxc::Grid::BorderThicknessProperty(),
                           winrt::box_value(border));
            }
        }
        for (PCWSTR name :
             {L"FileExplorerCommandBar", L"FileExplorerSecondaryCommandBar"}) {
            if (auto commandBar = FindByName(commandBarControl, name)
                                      .try_as<muxc::Control>()) {
                SaveAndSet(s, commandBar, muxc::Control::BackgroundProperty(),
                           transparent);
            }
        }
    }
    UpdateHeaderMargins(s);
}

// The background of the address bar row (the navigation bar's grid), or
// null.
muxm::Brush AddressBarBackground(mux::DependencyObject const& content) {
    auto navBar = FindElement(
        content, {L"FileExplorerExtensions.NavigationBarControl"}, nullptr);
    if (!navBar)
        return nullptr;
    auto grid =
        FindByName(navBar, L"NavigationBarControlGrid").try_as<muxc::Grid>();
    return grid ? grid.Background() : nullptr;
}

// Whether the command bar still has the background the mod gave it.
bool CommandBarHasBackground(mux::FrameworkElement const& commandBarControl,
                             muxm::Brush const& brush) {
    if (!muxm::VisualTreeHelper::GetParent(commandBarControl))
        return false;
    if (auto rootGrid = CommandBarRootGrid(commandBarControl)) {
        if (rootGrid.Background() != brush)
            return false;
    }
    for (PCWSTR name :
         {L"FileExplorerCommandBar", L"FileExplorerSecondaryCommandBar"}) {
        if (auto commandBar = FindByName(commandBarControl, name)
                                  .try_as<muxc::Control>()) {
            if (!IsPanelBackground(commandBar.Background(), false))
                return false;
        }
    }
    return true;
}

// While the header stays above the panel, the command bar gets the address
// bar's background, so both rows look the same.
void TryClearCommandBar(WindowState* s) {
    try {
        if (auto object = s->clearedCommandBar.get()) {
            auto current = object.try_as<mux::FrameworkElement>();
            if (current && s->commandBarBrush &&
                CommandBarHasBackground(current, s->commandBarBrush))
                return;
        }
        std::vector<wf::IInspectable> candidates;
        {
            DWORD threadId = GetCurrentThreadId();
            std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
            for (auto const& source : g_xamlSources) {
                if (source.threadId != threadId)
                    continue;
                if (auto object = source.object.get())
                    candidates.push_back(std::move(object));
            }
        }
        for (auto const& candidate : candidates) {
            auto xamlRoot = GetXamlRootOf(candidate);
            if (!xamlRoot || GetXamlRootWindow(xamlRoot) != s->hWnd)
                continue;
            auto content = xamlRoot.Content();
            if (!content)
                continue;
            auto commandBarControl = FindElement(
                content,
                {L"FileExplorerExtensions.CommandBarControl_Wave1",
                 L"FileExplorerExtensions.CommandBarControl"},
                nullptr);
            if (!commandBarControl)
                continue;
            muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));
            muxm::Brush brush = AddressBarBackground(content);
            if (!brush)
                brush = transparent;
            if (muxc::Grid rootGrid = CommandBarRootGrid(commandBarControl)) {
                SaveAndSet(s, rootGrid, muxc::Panel::BackgroundProperty(),
                           brush);
            }
            for (PCWSTR name : {L"FileExplorerCommandBar",
                                L"FileExplorerSecondaryCommandBar"}) {
                if (auto commandBar = FindByName(commandBarControl, name)
                                          .try_as<muxc::Control>()) {
                    SaveAndSet(s, commandBar,
                               muxc::Control::BackgroundProperty(),
                               transparent);
                }
            }
            s->clearedCommandBar = TryMakeWeak(commandBarControl);
            s->commandBarBrush = brush;
            return;
        }
    } catch (...) {
    }
}

// Styles a command bar created after the header was styled.
void TryStyleCommandBar(WindowState* s) {
    if (!s->headerApplied) {
        if (!g_settings.headerInPanel && !g_unloading)
            TryClearCommandBar(s);
        return;
    }
    try {
        if (auto object = s->commandBarControl.get()) {
            auto current = object.try_as<mux::FrameworkElement>();
            if (current && CommandBarStillStyled(current))
                return;
            if (current && muxm::VisualTreeHelper::GetParent(current)) {
                Diag::Note(L"command bar restyled");
                StyleCommandBar(s, current);
                return;
            }
            Diag::Note(L"command bar replaced");
        }
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto xamlRoot = navBar ? navBar.XamlRoot() : nullptr;
        auto content = xamlRoot ? xamlRoot.Content() : nullptr;
        if (!content)
            return;
        auto commandBarControl = FindElement(
            content,
            {L"FileExplorerExtensions.CommandBarControl_Wave1",
             L"FileExplorerExtensions.CommandBarControl"},
            nullptr);
        if (commandBarControl)
            StyleCommandBar(s, commandBarControl);
    } catch (...) {
    }
}

void ApplyHeaderNow(DWORD threadId) {
    if (g_unloading || !g_settings.headerInPanel)
        return;
    std::vector<WindowState*> states;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        for (auto const& [hWnd, s] : g_windows) {
            if (GetWindowThreadProcessId(hWnd, nullptr) == threadId)
                states.push_back(s);
        }
    }
    // A window is attached once it's created, before it's shown, and looks
    // for its header then.
    for (WindowState* s : states) {
        if (!s->headerApplied) {
            TryApplyHeader(s);
            if (s->headerApplied)
                Relayout(s);
        } else {
            TryStyleCommandBar(s);
        }
    }
}

// Rounded tabs. The template's own selected background (curved shapes on a
// canvas) is hidden, and the item's root gets a rounded background which
// follows the selection and the mouse.
void* AbiKey(wf::IInspectable const& object) {
    return winrt::get_abi(object.as<winrt::Windows::Foundation::IUnknown>());
}

void FindTabItems(mux::DependencyObject const& root,
                  std::vector<muxc::TabViewItem>& items,
                  int depth = 0) {
    if (!root || depth > 32)
        return;
    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (auto item = child.try_as<muxc::TabViewItem>()) {
            items.push_back(item);
            continue;
        }
        FindTabItems(child, items, depth + 1);
    }
}

muxc::Grid TabLayoutRoot(muxc::TabViewItem const& item) {
    if (muxm::VisualTreeHelper::GetChildrenCount(item) == 0)
        return nullptr;
    auto root = muxm::VisualTreeHelper::GetChild(item, 0).try_as<muxc::Grid>();
    if (root && root.Name() == L"LayoutRoot")
        return root;
    return FindByName(item, L"LayoutRoot").try_as<muxc::Grid>();
}

// The tab's rounded background: an element of the mod at the bottom of the
// tab's layout root, which the tab's template never touches, so its own
// visual states can't override it. Added again if the template is
// re-applied.
muxm::SolidColorBrush XamlBrush(COLORREF color, float alpha);

constexpr WCHAR kTabPillName[] = L"ExplorerNewLookTabPill";

// The tab's rounded background: an element of the mod at the bottom of the
// tab's layout root, which the tab's template never touches, so its own
// visual states can't override it. Found by its name, so there's exactly one
// even if the template is re-applied; extra ones are removed.
muxc::Border EnsureTabPill(WindowState* s, muxc::TabViewItem const& item) {
    auto root = TabLayoutRoot(item);
    if (!root)
        return nullptr;
    SaveAndSet(s, root, muxc::Panel::BackgroundProperty(),
               XamlBrush(RGB(0, 0, 0), 0));

    muxc::Border pill{nullptr};
    auto children = root.Children();
    for (int i = (int)children.Size() - 1; i >= 0; i--) {
        auto border = children.GetAt(i).try_as<muxc::Border>();
        if (!border)
            continue;
        bool ours = border.Name() == kTabPillName;
        // Unnamed ones were added by an earlier build of the mod.
        bool leftover = border.Name().empty() && !border.IsHitTestVisible() &&
                        border.CornerRadius().TopLeft == 8;
        if (!ours && !leftover)
            continue;
        if (ours && !pill) {
            pill = border;
            continue;
        }
        children.RemoveAt(i);
    }
    if (pill)
        return pill;

    pill = muxc::Border();
    pill.Name(kTabPillName);
    pill.CornerRadius(mux::CornerRadius{8, 8, 8, 8});
    pill.Margin(mux::Thickness{1, 0, 1, 1});
    pill.IsHitTestVisible(false);
    muxc::Grid::SetRowSpan(pill, 16);
    muxc::Grid::SetColumnSpan(pill, 16);
    root.Children().InsertAt(0, pill);
    s->tabPills.push_back({TryMakeWeak(item), TryMakeWeak(pill)});
    return pill;
}

bool MeasureXamlElement(WindowState* s,
                        winrt::weak_ref<wf::IInspectable> const& weak,
                        RECT* rect);
void UpdateRegion(WindowState* s);

void UpdateTabBackgrounds(WindowState* s) {
    COLORREF neutral = g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    RECT selectedRect{};
    for (auto const& weak : s->styledTabs) {
        try {
            auto object = weak.get();
            auto item = object ? object.try_as<muxc::TabViewItem>() : nullptr;
            auto pill = item ? EnsureTabPill(s, item) : nullptr;
            if (!pill)
                continue;
            bool selected = item.IsSelected();
            // Over glass, the sidebar window draws the selected tab's
            // background, in the panel's color.
            float alpha = selected ? (g_darkMode ? 0.1f : 0.08f)
                          : s->hoveredTabs.count(AbiKey(item))
                              ? (g_darkMode ? 0.05f : 0.04f)
                              : 0.0f;
            auto color =
                XamlColor(neutral, static_cast<BYTE>(std::lround(alpha * 255)));
            auto brush = pill.Background().try_as<muxm::SolidColorBrush>();
            if (!brush || brush.Color() != color)
                pill.Background(muxm::SolidColorBrush(color));
        } catch (...) {
        }
    }
    if (!EqualRect(&selectedRect, &s->selectedTabRect)) {
        s->selectedTabRect = selectedRect;
        if (s->overlay) {
            UpdateRegion(s);
            InvalidateRect(s->overlay, nullptr, FALSE);
        }
    }
}

std::wstring DescribeBrush(muxm::Brush const& brush) {
    if (!brush)
        return L"null";
    if (auto solid = brush.try_as<muxm::SolidColorBrush>()) {
        auto c = solid.Color();
        WCHAR text[32];
        swprintf_s(text, ARRAYSIZE(text), L"#%02X%02X%02X%02X", c.A, c.R, c.G,
                   c.B);
        return text;
    }
    return std::wstring(winrt::get_class_name(brush));
}

void DumpBorders(mux::DependencyObject const& node,
                 int depth,
                 std::wstring& out) {
    if (!node || depth > 14)
        return;
    auto element = node.try_as<mux::FrameworkElement>();
    if (element) {
        mux::Thickness border{};
        muxm::Brush brush{nullptr};
        if (auto b = node.try_as<muxc::Border>()) {
            border = b.BorderThickness();
            brush = b.BorderBrush();
        } else if (auto g = node.try_as<muxc::Grid>()) {
            border = g.BorderThickness();
            brush = g.BorderBrush();
        } else if (auto c = node.try_as<muxc::Control>()) {
            border = c.BorderThickness();
            brush = c.BorderBrush();
        }
        bool hasBorder = border.Left || border.Top || border.Right ||
                         border.Bottom;
        bool thin = element.ActualHeight() > 0 && element.ActualHeight() <= 2;
        if (hasBorder || thin) {
            WCHAR line[400];
            swprintf_s(line, ARRAYSIZE(line),
                       L"%d %s #%s %.0fx%.0f border=%.0f,%.0f,%.0f,%.0f "
                       L"brush=%s vis=%d",
                       depth, winrt::get_class_name(node).c_str(),
                       element.Name().c_str(), element.ActualWidth(),
                       element.ActualHeight(), border.Left, border.Top,
                       border.Right, border.Bottom,
                       DescribeBrush(brush).c_str(), (int)element.Visibility());
            out += line;
            out += L"\r\n";
        }
    }
    int count = muxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++)
        DumpBorders(muxm::VisualTreeHelper::GetChild(node, i), depth + 1, out);
}

void DumpTree(mux::DependencyObject const& node, int depth, std::wstring& out) {
    if (!node || depth > 9)
        return;
    std::wstring line(depth * 2, L' ');
    line += winrt::get_class_name(node);
    if (auto element = node.try_as<mux::FrameworkElement>()) {
        WCHAR size[120];
        auto margin = element.Margin();
        swprintf_s(size, ARRAYSIZE(size), L" #%s %.0fx%.0f m=%.0f,%.0f,%.0f,%.0f vis=%d",
                   element.Name().c_str(), element.ActualWidth(),
                   element.ActualHeight(), margin.Left, margin.Top,
                   margin.Right, margin.Bottom,
                   (int)element.Visibility());
        line += size;
    }
    if (auto panel = node.try_as<muxc::Panel>())
        line += L" bg=" + DescribeBrush(panel.Background());
    else if (auto border = node.try_as<muxc::Border>())
        line += L" bg=" + DescribeBrush(border.Background());
    else if (auto control = node.try_as<muxc::Control>())
        line += L" bg=" + DescribeBrush(control.Background());
    out += line + L"\r\n";
    int count = muxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count && i < 12; i++)
        DumpTree(muxm::VisualTreeHelper::GetChild(node, i), depth + 1, out);
}

bool MeasureXamlElement(WindowState* s,
                        winrt::weak_ref<wf::IInspectable> const& weak,
                        RECT* rect);

// Lines the first tab up with the panel's left edge of the collapsed
// sidebar, whether the sidebar is collapsed or not, so that the tabs never
// move.
void AlignTabs(WindowState* s) {
    try {
        auto object = s->tabList.get();
        auto tabList = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!tabList || IsRectEmpty(&s->toggleRect))
            return;
        // The leftmost tab, measured by its current rounded background.
        RECT pillRect{};
        bool found = false;
        for (auto const& weak : s->styledTabs) {
            auto object = weak.get();
            auto item = object ? object.try_as<muxc::TabViewItem>() : nullptr;
            auto pill = item ? EnsureTabPill(s, item) : nullptr;
            RECT r;
            if (pill && MeasureXamlElement(s, TryMakeWeak(pill), &r) &&
                (!found || r.left < pillRect.left)) {
                pillRect = r;
                found = true;
            }
        }
        if (!found)
            return;
        int target = Scale(s, kRailWidth);
        int difference = target - pillRect.left;
        if (std::abs(difference) <= 1) {
            StoreShift(L"tabShift10", &g_tabShiftDip, s->tabListShift);
            return;
        }
        double scale = s->dpi / 96.0;
        s->tabListShift += difference / scale;
        ApplyTabShift(s, tabList);
    } catch (...) {
    }
}

void HookTitleBar(WindowState* s);

bool SameRect(winrt::Windows::Graphics::RectInt32 const& a, RECT const& b) {
    return a.X == b.left && a.Y == b.top && a.Width == b.right - b.left &&
           a.Height == b.bottom - b.top;
}

// File Explorer marks the tab row right of the tabs as caption (the drag
// area) for the XAML island too, from the tabs without the room the mod makes
// for the sidebar button, so the island turns clicks on most of the new tab
// button into window drags. A passthrough region wins over the caption
// region. `rect` is in client pixels; an empty one removes the region.
void SetAddButtonPassthrough(WindowState* s, RECT rect) {
    namespace mui = winrt::Microsoft::UI::Input;
    try {
        auto source = mui::InputNonClientPointerSource::GetForWindowId(
            winrt::Microsoft::UI::WindowId{
                reinterpret_cast<uint64_t>(s->hWnd)});
        auto current = source.GetRegionRects(mui::NonClientRegionKind::Passthrough);
        bool present = false;
        std::vector<winrt::Windows::Graphics::RectInt32> rects;
        for (auto const& r : current) {
            if (!IsRectEmpty(&rect) && SameRect(r, rect)) {
                present = true;
            } else if (!IsRectEmpty(&s->addButtonPassthrough) &&
                       SameRect(r, s->addButtonPassthrough)) {
                continue;  // The button's previous place.
            }
            rects.push_back(r);
        }
        bool stale = !IsRectEmpty(&s->addButtonPassthrough) &&
                     !EqualRect(&s->addButtonPassthrough, &rect);
        if ((present || IsRectEmpty(&rect)) && !stale)
            return;
        if (!present && !IsRectEmpty(&rect)) {
            rects.push_back({rect.left, rect.top, rect.right - rect.left,
                             rect.bottom - rect.top});
        }
        source.SetRegionRects(mui::NonClientRegionKind::Passthrough, rects);
        s->addButtonPassthrough = rect;

        auto caption = source.GetRegionRects(mui::NonClientRegionKind::Caption);
        Wh_Log(L"add button passthrough %d,%d-%d,%d; %u caption rects",
               rect.left, rect.top, rect.right, rect.bottom,
               static_cast<unsigned>(caption.size()));
        for (auto const& r : caption) {
            Wh_Log(L"  caption %d,%d %dx%d", r.X, r.Y, r.Width, r.Height);
        }
    } catch (...) {
        Wh_Log(L"add button passthrough: error %08X",
               winrt::to_hresult().value);
    }
}

// Centers File Explorer's new tab button on the rounded tabs.
void AlignAddButton(WindowState* s, mux::UIElement const& content) {
    try {
        auto object = s->addButton.get();
        auto button = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!button) {
            button = FindByName(content, L"AddButton");
            if (!button)
                return;
            s->addButton = TryMakeWeak(button);
            s->addButtonShift = 0;
            if (auto control = button.try_as<muxc::Control>()) {
                SaveAndSet(s, control, muxc::Control::CornerRadiusProperty(),
                           winrt::box_value(mux::CornerRadius{8, 8, 8, 8}));
            }
            double cached = LoadShift(L"addButtonShift10", &g_addButtonShiftDip);
            if (cached != kUnknownShift && cached != 0) {
                muxm::TranslateTransform transform;
                transform.Y(cached);
                SaveAndSet(s, button, mux::UIElement::RenderTransformProperty(),
                           transform);
                s->addButtonShift = cached;
            }
        }
        // Where the button is, for the title bar's hit test.
        if (!MeasureXamlElement(s, s->addButton, &s->addButtonRect))
            s->addButtonRect = {};
        HookTitleBar(s);
        SetAddButtonPassthrough(s, s->addButtonRect);
        muxc::Border pill{nullptr};
        for (auto const& [itemWeak, pillWeak] : s->tabPills) {
            if (auto pillObject = pillWeak.get()) {
                pill = pillObject.try_as<muxc::Border>();
                if (pill && pill.ActualHeight() > 0)
                    break;
            }
        }
        if (!pill || button.ActualHeight() <= 0)
            return;
        double pillCenter =
            pill.TransformToVisual(nullptr).TransformPoint({0, 0}).Y +
            pill.ActualHeight() / 2;
        // The position includes the shift applied so far.
        double buttonCenter =
            button.TransformToVisual(nullptr).TransformPoint({0, 0}).Y +
            button.ActualHeight() / 2;
        double shift = s->addButtonShift + pillCenter - buttonCenter;
        if (std::abs(shift - s->addButtonShift) < 0.5) {
            StoreShift(L"addButtonShift10", &g_addButtonShiftDip,
                       s->addButtonShift);
            return;
        }
        muxm::TranslateTransform transform;
        transform.Y(shift);
        SaveAndSet(s, button, mux::UIElement::RenderTransformProperty(),
                   transform);
        s->addButtonShift = shift;
    } catch (...) {
    }
}

// File Explorer covers the tab row right of the tabs with its title bar
// window, which is the drag area. It sizes that window from the tabs without
// the room the mod makes for the sidebar button, so the window covers the
// new tab button too, except for a few pixels at its bottom. Clicks on the
// button go through it to the XAML island below.
LRESULT CALLBACK TitleBarSubclassProc(HWND hWnd,
                                      UINT uMsg,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      UINT_PTR uIdSubclass,
                                      DWORD_PTR dwRefData) {
    auto* s = reinterpret_cast<WindowState*>(dwRefData);
    switch (uMsg) {
        case WM_NCHITTEST: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (!IsRectEmpty(&s->addButtonRect) &&
                ScreenToClient(s->hWnd, &pt) &&
                PtInRect(&s->addButtonRect, pt)) {
                return HTTRANSPARENT;
            }
            break;
        }

        case WM_NCDESTROY:
            if (s->hookedTitleBar == hWnd)
                s->hookedTitleBar = nullptr;
            RemoveWindowSubclass(hWnd, TitleBarSubclassProc, uIdSubclass);
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void UnhookTitleBar(WindowState* s);

void HookTitleBar(WindowState* s) {
    HWND titleBar = FindTitleBarWindow(s->hWnd);
    if (!titleBar || titleBar == s->hookedTitleBar)
        return;
    UnhookTitleBar(s);
    if (SetWindowSubclass(titleBar, TitleBarSubclassProc, 0,
                          reinterpret_cast<DWORD_PTR>(s))) {
        s->hookedTitleBar = titleBar;
    }
}

void UnhookTitleBar(WindowState* s) {
    if (s->hookedTitleBar && IsWindow(s->hookedTitleBar))
        RemoveWindowSubclass(s->hookedTitleBar, TitleBarSubclassProc, 0);
    s->hookedTitleBar = nullptr;
}

void RefreshTabsOfWindow(HWND hWnd) {
    if (g_unloading)
        return;
    if (WindowState* s = FindWindowState(hWnd))
        UpdateTabBackgrounds(s);
}

void StyleTab(WindowState* s, muxc::TabViewItem const& item) {
    auto root = TabLayoutRoot(item);
    if (!root)
        return;
    muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));

    // File Explorer's own tab background is hidden: the rounded pill of the
    // mod (EnsureTabPill) is the only one.
    SaveAndSet(s, root, muxc::Panel::BackgroundProperty(), transparent);

    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (auto canvas = child.try_as<muxc::Canvas>()) {
            SaveAndSet(s, canvas, mux::UIElement::VisibilityProperty(),
                       winrt::box_value(mux::Visibility::Collapsed));
        }
    }
    if (auto container =
            FindByName(item, L"TabContainer").try_as<muxc::Grid>()) {
        SaveAndSet(s, container, muxc::Panel::BackgroundProperty(),
                   transparent);
        SaveAndSet(s, container, muxc::Grid::CornerRadiusProperty(),
                   winrt::box_value(mux::CornerRadius{8, 8, 8, 8}));
        SaveAndSet(s, container, muxc::Grid::BorderThicknessProperty(),
                   winrt::box_value(mux::Thickness{0, 0, 0, 0}));
    }

    HWND hWnd = s->hWnd;
    void* key = AbiKey(item);
    auto entered = item.PointerEntered(
        [hWnd, key](wf::IInspectable const&,
                    mux::Input::PointerRoutedEventArgs const&) {
            if (WindowState* st = g_unloading ? nullptr : FindWindowState(hWnd)) {
                st->hoveredTabs.insert(key);
                UpdateTabBackgrounds(st);
            }
        });
    auto exited = item.PointerExited(
        [hWnd, key](wf::IInspectable const&,
                    mux::Input::PointerRoutedEventArgs const&) {
            if (WindowState* st = g_unloading ? nullptr : FindWindowState(hWnd)) {
                st->hoveredTabs.erase(key);
                UpdateTabBackgrounds(st);
            }
        });
    s->tabPointerTokens.push_back({TryMakeWeak(item), entered, exited});
    s->styledTabs.push_back(TryMakeWeak(item));
}

void UpdateRoundedTabs(WindowState* s) {
    if (!s->headerApplied || !g_settings.roundedTabs || g_unloading)
        return;
    try {
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto xamlRoot = navBar ? navBar.XamlRoot() : nullptr;
        auto content = xamlRoot ? xamlRoot.Content() : nullptr;
        if (!content)
            return;

        // The selection changes the backgrounds right away.
        if (!s->tabSelector.get()) {
            if (auto list = FindByName(content, L"TabListView")
                                .try_as<muxc::Primitives::Selector>()) {
                HWND hWnd = s->hWnd;
                s->tabSelectionToken = list.SelectionChanged(
                    [hWnd](wf::IInspectable const&,
                           muxc::SelectionChangedEventArgs const&) {
                        RefreshTabsOfWindow(hWnd);
                    });
                s->tabSelector = TryMakeWeak(list);

                for (PCWSTR name :
                     {L"LeftBottomBorderLine", L"RightBottomBorderLine"}) {
                    if (auto line = FindByName(content, name)) {
                        SaveAndSet(
                            s, line, mux::UIElement::VisibilityProperty(),
                            winrt::box_value(mux::Visibility::Collapsed));
                    }
                }
            }
        }

        // Tabs opened since the last time.
        std::vector<muxc::TabViewItem> items;
        FindTabItems(content, items);

        bool added = false;
        for (auto const& item : items) {
            bool known = false;
            for (auto const& weak : s->styledTabs) {
                auto styled = weak.get();
                if (styled && AbiKey(styled) == AbiKey(item)) {
                    known = true;
                    break;
                }
            }
            if (!known) {
                StyleTab(s, item);
                added = true;
            }
        }
        // Closed tabs.
        s->styledTabs.erase(
            std::remove_if(s->styledTabs.begin(), s->styledTabs.end(),
                           [](auto const& weak) { return !weak.get(); }),
            s->styledTabs.end());
        // Every time: the tab's template can be re-applied, and the selection
        // can change without an event the mod sees.
        UpdateTabBackgrounds(s);
        AlignAddButton(s, content);
        AlignTabs(s);


        (void)added;
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
        Diag::Note(L"rounded tabs: error " +
                   std::to_wstring((unsigned)winrt::to_hresult().value));
    }
}

void TeardownRoundedTabs(WindowState* s) {
    for (auto& [weak, entered, exited] : s->tabPointerTokens) {
        try {
            if (auto object = weak.get()) {
                if (auto item = object.try_as<mux::UIElement>()) {
                    item.PointerEntered(entered);
                    item.PointerExited(exited);
                }
            }
        } catch (...) {
        }
    }
    s->tabPointerTokens.clear();
    try {
        if (auto object = s->tabSelector.get()) {
            if (auto list = object.try_as<muxc::Primitives::Selector>())
                list.SelectionChanged(s->tabSelectionToken);
        }
    } catch (...) {
    }
    s->tabSelector = nullptr;
    for (auto const& [itemWeak, pillWeak] : s->tabPills) {
        try {
            auto object = pillWeak.get();
            auto pill = object ? object.try_as<mux::UIElement>() : nullptr;
            auto parent =
                pill ? muxm::VisualTreeHelper::GetParent(pill).try_as<muxc::Panel>()
                     : nullptr;
            uint32_t index;
            if (parent && parent.Children().IndexOf(pill, index))
                parent.Children().RemoveAt(index);
        } catch (...) {
        }
    }
    s->tabPills.clear();
    s->selectedTabRect = {};
    s->addButton = nullptr;
    s->addButtonShift = 0;
    s->addButtonRect = {};
    SetAddButtonPassthrough(s, {});
    UnhookTitleBar(s);
    s->styledTabs.clear();
    s->hoveredTabs.clear();
}

void TryApplyHeader(WindowState* s) {
    if (s->headerApplied || !g_settings.headerInPanel)
        return;

    std::vector<wf::IInspectable> candidates;
    {
        DWORD threadId = GetCurrentThreadId();
        std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
        for (auto const& source : g_xamlSources) {
            if (source.threadId != threadId)
                continue;
            if (auto object = source.object.get())
                candidates.push_back(std::move(object));
        }
    }

    for (auto const& candidate : candidates) {
        try {
            auto xamlRoot = GetXamlRootOf(candidate);
            if (!xamlRoot || GetXamlRootWindow(xamlRoot) != s->hWnd)
                continue;
            if (ApplyHeader(s, xamlRoot))
                return;
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }
}

HWND FindIsland(HWND hWnd) {
    for (HWND child = GetWindow(hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (IsWindowVisible(child) &&
            IsWindowClass(child,
                          L"Microsoft.UI.Content.DesktopChildSiteBridge")) {
            return child;
        }
    }
    return nullptr;
}

// The position of a XAML element in client pixels of the File Explorer
// window.
bool MeasureXamlElement(WindowState* s,
                        winrt::weak_ref<wf::IInspectable> const& weak,
                        RECT* rect) {
    try {
        auto object = weak.get();
        auto element = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!element || element.ActualHeight() <= 0)
            return false;
        auto xamlRoot = element.XamlRoot();
        HWND island = FindIsland(s->hWnd);
        if (!xamlRoot || !island)
            return false;
        double scale = xamlRoot.RasterizationScale();
        auto point = element.TransformToVisual(nullptr).TransformPoint({0, 0});
        RECT islandRect = GetChildRectInParent(island);
        rect->left = islandRect.left + static_cast<LONG>(std::lround(point.X * scale));
        rect->top = islandRect.top + static_cast<LONG>(std::lround(point.Y * scale));
        rect->right =
            rect->left +
            static_cast<LONG>(std::lround(element.ActualWidth() * scale));
        rect->bottom =
            rect->top +
            static_cast<LONG>(std::lround(element.ActualHeight() * scale));
        return true;
    } catch (...) {
        return false;
    }
}

// The split button, left of the caption buttons in the tab row.
RECT SplitButtonRect(WindowState* s, int centerY) {
    int right = s->clientW - Scale(s, 46 * 3);
    RECT bounds{};
    RECT window;
    POINT origin{0, 0};
    if (SUCCEEDED(DwmGetWindowAttribute(s->hWnd, DWMWA_CAPTION_BUTTON_BOUNDS,
                                        &bounds, sizeof(bounds))) &&
        bounds.right > bounds.left && GetWindowRect(s->hWnd, &window) &&
        ClientToScreen(s->hWnd, &origin)) {
        // Window coordinates to client coordinates.
        right = bounds.left + window.left - origin.x;
    }
    int size = Scale(s, kToggleSize);
    int left = right - Scale(s, 4) - size;
    if (left <= s->asideW)
        return {};
    return {left, centerY - size / 2, left + size, centerY - size / 2 + size};
}

void MeasureHeader(WindowState* s) {
    // While the header is applied, a failed measurement (the address bar
    // being rebuilt for a moment) keeps the last position: dropping it moves
    // the panel's top down to the file list for a frame, which flickers.
    int lastTop = s->headerApplied ? s->headerTopPx : -1;
    int lastBottom = s->headerApplied ? s->navBottomPx : -1;
    s->headerTopPx = -1;
    s->toggleRect = {};
    s->splitRect = {};
    if (!s->headerApplied)
        return;

    RECT navRect;
    s->navBottomPx = -1;
    if (MeasureXamlElement(s, s->navBar, &navRect)) {
        s->headerTopPx = navRect.top;
        s->navBottomPx = navRect.bottom;
    } else {
        s->headerTopPx = lastTop;
        s->navBottomPx = lastBottom;
    }

    RECT tabsRect;
    if (s->tabList && MeasureXamlElement(s, s->tabList, &tabsRect)) {
        int size = Scale(s, kToggleSize);
        int left = Scale(s, (kRailWidth - kToggleSize) / 2);
        int centerY = (tabsRect.top + tabsRect.bottom) / 2;
        s->toggleRect = {left, centerY - size / 2, left + size,
                         centerY - size / 2 + size};
    }
}

// An already open window doesn't rebuild its header, so the hooks might not
// see it. Resizing its XAML island by a pixel raises XamlRoot.Changed, which
// File Explorer handles with the XamlRoot as a parameter.
void NudgeIsland(WindowState* s) {
    s->nudged = true;
    HWND island = FindIsland(s->hWnd);
    RECT rect;
    if (!island || !GetWindowRect(island, &rect))
        return;
    s->nudgedIsland = island;
    s->nudgedSize = {rect.right - rect.left, rect.bottom - rect.top};
    SetWindowPos(island, nullptr, 0, 0, s->nudgedSize.cx + 1,
                 s->nudgedSize.cy,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_NOOWNERZORDER);
    SetTimer(s->overlay, kTimerUnnudge, 150, nullptr);
}

void Unnudge(WindowState* s) {
    if (s->overlay)
        KillTimer(s->overlay, kTimerUnnudge);
    if (s->nudgedIsland && IsWindow(s->nudgedIsland)) {
        SetWindowPos(s->nudgedIsland, nullptr, 0, 0, s->nudgedSize.cx,
                     s->nudgedSize.cy,
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_NOOWNERZORDER);
    }
    s->nudgedIsland = nullptr;
}

// FileExplorerExtensions.dll hooks.

using CommandBarManager_CommandBar_t = void(WINAPI*)(void* pThis,
                                                     void* commandBar);
CommandBarManager_CommandBar_t CommandBarManager_CommandBar_Original;
void WINAPI CommandBarManager_CommandBar_Hook(void* pThis, void* commandBar) {
    CommandBarManager_CommandBar_Original(pThis, commandBar);
    if (g_unloading || !commandBar)
        return;
    try {
        auto const& element =
            *reinterpret_cast<muxc::CommandBar const*>(commandBar);
        AddXamlSource(element);
    } catch (...) {
    }
}

using NavigationBarControl_OnApplyTemplate_t = int(WINAPI*)(void* pThis);
NavigationBarControl_OnApplyTemplate_t
    NavigationBarControl_OnApplyTemplate_Original;
int WINAPI NavigationBarControl_OnApplyTemplate_Hook(void* pThis) {
    int result = NavigationBarControl_OnApplyTemplate_Original(pThis);
    if (g_unloading || !pThis)
        return result;
    try {
        wf::IInspectable object;
        winrt::copy_from_abi(object, pThis);
        AddXamlSource(object);
    } catch (...) {
    }
    return result;
}

// A member function returning a class type gets a hidden return pointer after
// `this`, and a by-value WinRT parameter is passed as a pointer to a
// temporary. The XamlRoot is read before the original runs, since the
// coroutine moves it into its frame.
using CommandBarControl_OnDpiChanged_t = void*(WINAPI*)(void* pThis,
                                                        void* pRet,
                                                        void* sender,
                                                        void* args);
CommandBarControl_OnDpiChanged_t CommandBarControl_OnDpiChanged_Original;
CommandBarControl_OnDpiChanged_t CommandBarControl_Wave1_OnDpiChanged_Original;

void AddXamlSourceFromByValueParam(void* param) {
    if (g_unloading || !param)
        return;
    try {
        wf::IInspectable object;
        winrt::copy_from_abi(object, *(void**)param);
        AddXamlSource(object);
    } catch (...) {
    }
}

void* WINAPI CommandBarControl_OnDpiChanged_Hook(void* pThis,
                                                 void* pRet,
                                                 void* sender,
                                                 void* args) {
    AddXamlSourceFromByValueParam(sender);
    return CommandBarControl_OnDpiChanged_Original(pThis, pRet, sender, args);
}

void* WINAPI CommandBarControl_Wave1_OnDpiChanged_Hook(void* pThis,
                                                       void* pRet,
                                                       void* sender,
                                                       void* args) {
    AddXamlSourceFromByValueParam(sender);
    return CommandBarControl_Wave1_OnDpiChanged_Original(pThis, pRet, sender,
                                                         args);
}

////////////////////////////////////////////////////////////////////////////////
// Layout

HWND GetActiveTab(HWND hWnd) {
    for (HWND child = GetWindow(hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (IsWindowVisible(child) &&
            IsWindowClass(child, L"ShellTabWindowClass")) {
            return child;
        }
    }
    return FindWindowExW(hWnd, nullptr, L"ShellTabWindowClass", nullptr);
}

HWND FindVisibleDescendant(HWND parent, PCWSTR className) {
    struct Param {
        PCWSTR className;
        HWND found;
    } param{className, nullptr};
    EnumChildWindows(
        parent,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* p = reinterpret_cast<Param*>(lParam);
            if (IsWindowVisible(hWnd) && IsWindowClass(hWnd, p->className)) {
                p->found = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&param);
    return param.found;
}

int BarHeight(WindowState* s) {
    return g_settings.showStatusBar || g_settings.showGitBranch ||
                   g_settings.showViewButtons || g_settings.showSplitButton
               ? Scale(s, 30)
                                    : Scale(s, g_settings.panelRadius);
}

// Split view: the pane a tab window is shown in, or -1.
int SplitPaneOf(WindowState* s, HWND tab) {
    if (!s->splitOn || !tab)
        return -1;
    for (int i = 0; i < 2; i++) {
        if (s->panes[i] == tab)
            return i;
    }
    return -1;
}

// The active pane's border, in pixels.
int BorderWidth(WindowState* s) {
    return std::max(1, Scale(s, 1));
}

int DividerWidth(WindowState* s) {
    return std::max(Scale(s, g_settings.panelGap), Scale(s, 6));
}

// The visible part of a pane, from the visible part of the whole file area.
void SplitSpan(WindowState* s,
               LONG left,
               LONG right,
               int pane,
               LONG* outLeft,
               LONG* outRight) {
    int divider = DividerWidth(s);
    LONG width = std::max<LONG>(right - left, 2);
    LONG mid = left + static_cast<LONG>(std::lround(width * s->splitRatio));
    if (pane == 0) {
        *outLeft = left;
        *outRight = std::max<LONG>(mid - divider / 2, left + 1);
    } else {
        *outLeft = std::min<LONG>(mid - divider / 2 + divider, right - 1);
        *outRight = right;
    }
}

RECT AdjustTabRect(WindowState* s, HWND tab, RECT r) {
    RECT adjusted;
    adjusted.left = r.left + s->asideW - s->navOffset;
    adjusted.top = r.top;
    adjusted.right = std::max<LONG>(r.right - Scale(s, g_settings.panelGap),
                                    adjusted.left + 1);
    adjusted.bottom = std::max<LONG>(
        r.bottom - Scale(s, g_settings.panelGap) - BarHeight(s) + s->statusH,
        adjusted.top + 1);

    // A pane's window: the native navigation pane stays left of the visible
    // part, under the sidebar for the left pane and cut off by the window's
    // region for the right one.
    int pane = SplitPaneOf(s, tab);
    if (pane >= 0) {
        LONG left, right;
        SplitSpan(s, adjusted.left + s->navOffset, adjusted.right, pane, &left,
                  &right);
        adjusted.left = left - s->navOffset;
        adjusted.right = std::max<LONG>(right, adjusted.left + 1);
        if (pane != s->activePane && s->otherTop > 0 &&
            s->otherTop < adjusted.top) {
            adjusted.top = s->otherTop;
        }
    }
    return adjusted;
}

// File Explorer lays out only the active tab's contents when it's resized:
// the other pane's view is fitted to its window here, and repainted.
void FitPaneContents(WindowState* s, HWND tab) {
    int pane = SplitPaneOf(s, tab);
    if (pane < 0 || pane == s->activePane)
        return;
    RECT client;
    if (!GetClientRect(tab, &client))
        return;
    bool moved = false;
    for (HWND child = GetWindow(tab, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (!IsWindowVisible(child) ||
            !IsWindowClass(child, L"DUIViewWndClassName")) {
            continue;
        }
        RECT rect = GetChildRectInParent(child);
        if (!EqualRect(&rect, &client)) {
            SetWindowPos(child, nullptr, 0, 0, client.right, client.bottom,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            moved = true;
        }
    }
    if (moved) {
        RedrawWindow(tab, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
    }
}

// The right pane's window shows only the part right of its navigation pane.
void ApplyPaneRegion(WindowState* s, HWND tab) {
    int want = SplitPaneOf(s, tab) == 1 ? std::max(s->navOffset, 0) : -1;
    auto it = s->paneRegion.find(tab);
    int have = it == s->paneRegion.end() ? -1 : it->second;
    if (want == have)
        return;
    if (want < 0) {
        SetWindowRgn(tab, nullptr, TRUE);
        s->paneRegion.erase(tab);
        return;
    }
    HRGN region = CreateRectRgn(want, 0, 0x7FFF, 0x7FFF);
    if (SetWindowRgn(tab, region, TRUE))
        s->paneRegion[tab] = want;
    else
        DeleteObject(region);
}

void ClearPaneRegions(WindowState* s) {
    for (auto const& [tab, left] : s->paneRegion) {
        if (IsWindow(tab))
            SetWindowRgn(tab, nullptr, TRUE);
    }
    s->paneRegion.clear();
}

LRESULT CALLBACK TabSubclassProc(HWND hWnd,
                                 UINT uMsg,
                                 WPARAM wParam,
                                 LPARAM lParam,
                                 UINT_PTR uIdSubclass,
                                 DWORD_PTR dwRefData);

void MoveTab(WindowState* s, HWND tab) {
    auto it = s->intended.find(tab);
    if (it == s->intended.end())
        return;
    // File Explorer only resizes the active tab; the other pane follows it.
    RECT base = SplitPaneOf(s, tab) >= 0 && !IsRectEmpty(&s->splitBase)
                    ? s->splitBase
                    : it->second;
    RECT want = AdjustTabRect(s, tab, base);
    RECT current = GetChildRectInParent(tab);
    if (EqualRect(&want, &current))
        return;
    t_ownTabMove = true;
    SetWindowPos(tab, nullptr, want.left, want.top, want.right - want.left,
                 want.bottom - want.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    t_ownTabMove = false;
}

void RestoreTabStyle(WindowState* s, HWND tab) {
    auto it = s->tabExStyle.find(tab);
    if (it != s->tabExStyle.end()) {
        if (IsWindow(tab)) {
            SetWindowLongW(tab, GWL_EXSTYLE, it->second);
            auto styleIt = s->tabStyle.find(tab);
            if (styleIt != s->tabStyle.end())
                SetWindowLongW(tab, GWL_STYLE, styleIt->second);
            SetWindowRgn(tab, nullptr, TRUE);
            RedrawWindow(tab, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_FRAME |
                             RDW_ALLCHILDREN);
        }
        s->tabExStyle.erase(it);
    }
    s->tabStyle.erase(tab);
    s->tabRegion.erase(tab);
    s->tabKey.erase(tab);
}

COLORREF DefaultViewKey() {
    return g_darkMode ? RGB(0x19, 0x19, 0x19) : RGB(0xFF, 0xFF, 0xFF);
}

// The file list's background color, sampled from a few points near the
// bottom of the view, which are empty in most folders. Text and icons stay
// opaque; only pixels of exactly this color become transparent.
bool DetectViewKey(WindowState* s, HWND tab, COLORREF* key) {
    HWND defView = FindVisibleDescendant(tab, L"SHELLDLL_DefView");
    HWND view =
        defView ? FindWindowExW(defView, nullptr, L"DirectUIHWND", nullptr)
                : nullptr;
    RECT rect;
    if (!view || !GetClientRect(view, &rect) || rect.right < 120 ||
        rect.bottom < 120) {
        return false;
    }
    int w = rect.right;
    int h = rect.bottom;
    int margin = Scale(s, 28);
    // A grid of points, so a selected or hovered row near the bottom (e.g. the
    // file "Open file location" selects) can't be taken for the background.
    POINT points[9];
    int xs[] = {margin, w / 2 + margin, w - margin};
    int ys[] = {h - 3, h * 3 / 4, h * 5 / 8};
    for (int i = 0; i < 9; i++)
        points[i] = {xs[i % 3], ys[i / 3]};
    HDC dc = GetDC(view);
    if (!dc)
        return false;
    std::map<COLORREF, int> counts;
    for (auto const& point : points) {
        COLORREF color = GetPixel(dc, point.x, point.y);
        if (color != CLR_INVALID)
            counts[color]++;
    }
    ReleaseDC(view, dc);
    for (auto const& [color, count] : counts) {
        if (count < 5)
            continue;
        // The pixels have the panel's tint added (see DarkenedBlit).
        COLORREF candidate = SubtractColor(color, GlassTint());
        // The list's background is a gray; the selection is the accent color.
        int r = GetRValue(candidate), g = GetGValue(candidate),
            b = GetBValue(candidate);
        if (std::max({r, g, b}) - std::min({r, g, b}) > 8)
            return false;
        *key = candidate;
        return true;
    }
    return false;
}

// With a translucent panel, the frame covers the whole window, and the active
// tab window is a layered child whose background color is keyed out, so the
// backing window's translucent panel color shows through it while text and
// icons stay opaque. Its region leaves out the parts hidden under the sidebar
// and the bottom bar. File Explorer keeps inactive tabs visible behind the
// active one, so they get an empty region.
// The tab windows are left as they are: with a translucent panel, the whole
// window is glass, and the file list's background, drawn with GDI, shows the
// backdrop through it (see PaintPanelOverGlass). Restores what older
// versions of this function changed.
void ApplyTabStyle(WindowState* s, HWND tab, HWND activeTab) {
    RestoreTabStyle(s, tab);
}

winrt::com_ptr<IDropTarget> GetViewDropTarget(WindowState* s);

// Drops on a transparent part of the file list arrive at the backing window,
// and are handed to the file list's own drop target (the shell view).
struct ViewDropForwarder : public IDropTarget {
    LONG refCount = 1;
    WindowState* s;
    winrt::com_ptr<IDropTarget> inner;

    explicit ViewDropForwarder(WindowState* state) : s(state) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppv) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *ppv = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&refCount);
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG count = InterlockedDecrement(&refCount);
        if (count == 0)
            delete this;
        return count;
    }

    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data,
                                        DWORD keys,
                                        POINTL pt,
                                        DWORD* effect) override {
        inner = s ? GetViewDropTarget(s) : nullptr;
        if (!inner) {
            *effect = DROPEFFECT_NONE;
            return S_OK;
        }
        return inner->DragEnter(data, keys, pt, effect);
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD keys,
                                       POINTL pt,
                                       DWORD* effect) override {
        if (!inner) {
            *effect = DROPEFFECT_NONE;
            return S_OK;
        }
        return inner->DragOver(keys, pt, effect);
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {
        HRESULT hr = inner ? inner->DragLeave() : S_OK;
        inner = nullptr;
        return hr;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data,
                                   DWORD keys,
                                   POINTL pt,
                                   DWORD* effect) override {
        if (!inner) {
            *effect = DROPEFFECT_NONE;
            return S_OK;
        }
        HRESULT hr = inner->Drop(data, keys, pt, effect);
        inner = nullptr;
        return hr;
    }
};

// The deepest window of the active tab at a screen point, ignoring that parts
// of it are transparent.
HWND FindViewTarget(WindowState* s, POINT screen) {
    HWND current = GetActiveTab(s->hWnd);
    for (int depth = 0; current && depth < 16; depth++) {
        POINT pt = screen;
        ScreenToClient(current, &pt);
        HWND child = ChildWindowFromPointEx(
            current, pt, CWP_SKIPINVISIBLE | CWP_SKIPDISABLED);
        if (!child || child == current)
            break;
        current = child;
    }
    return current;
}

// The window under the mouse without the WindowFromPoint hook's substitution.
HWND WindowFromPointReal(POINT pt);

// Sends the held back WM_MOUSELEAVE once the mouse has really left the file
// list.
void ReleaseSuppressedLeave(WindowState* s) {
    HWND target = s->suppressedLeave;
    if (!target)
        return;
    if (!IsWindow(target)) {
        s->suppressedLeave = nullptr;
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    HWND under = WindowFromPointReal(pt);
    if (under == s->backing || under == target || IsChild(target, under))
        return;
    s->suppressedLeave = nullptr;
    PostMessageW(target, WM_MOUSELEAVE, 0, 0);
}

// With a translucent panel, the backing window lies under the active tab
// window and draws the panel color, as a layered window with a constant
// opacity. The tab window's keyed-out background lets the mouse through too,
// so the backing window gets the input there and hands it to the file list.
LRESULT CALLBACK BackingWndProc(HWND hWnd,
                                UINT uMsg,
                                WPARAM wParam,
                                LPARAM lParam) {
    if (uMsg == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                          (LONG_PTR)create->lpCreateParams);
    }
    auto* s =
        reinterpret_cast<WindowState*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    if (!s)
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);

    switch (uMsg) {
        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // Nearly invisible: it's only there to take the input which falls
            // through the keyed-out background.
            if (hdc) {
                RECT rect;
                GetClientRect(hWnd, &rect);
                FillRect(hdc, &rect,
                         static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            }
            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            HWND target = FindViewTarget(s, pt);
            if (target && target != hWnd &&
                SendMessageW(target, WM_SETCURSOR, (WPARAM)target, lParam)) {
                return TRUE;
            }
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
        }

        case WM_MOUSELEAVE:
            s->backingTracking = false;
            ReleaseSuppressedLeave(s);
            return 0;

        case WM_MOUSEMOVE:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_RBUTTONDBLCLK:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP:
        case WM_MBUTTONDBLCLK:
        case WM_XBUTTONDOWN:
        case WM_XBUTTONUP:
        case WM_XBUTTONDBLCLK:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL: {
            if (uMsg == WM_MOUSEMOVE && !s->backingTracking) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hWnd, 0};
                s->backingTracking = TrackMouseEvent(&track);
            }
            bool wheel = uMsg == WM_MOUSEWHEEL || uMsg == WM_MOUSEHWHEEL;
            POINT screen{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (!wheel)
                ClientToScreen(hWnd, &screen);
            HWND target = FindViewTarget(s, screen);
            if (!target || target == hWnd)
                return 0;
            if (wheel) {
                SendMessageW(target, uMsg, wParam, lParam);
            } else {
                POINT client = screen;
                ScreenToClient(target, &client);
                SendMessageW(target, uMsg, wParam,
                             MAKELPARAM(client.x, client.y));
            }
            return 0;
        }

        case WM_DESTROY:
            if (s->backingDrop) {
                RevokeDragDrop(hWnd);
                static_cast<ViewDropForwarder*>(s->backingDrop)->s = nullptr;
                s->backingDrop->Release();
                s->backingDrop = nullptr;
            }
            return 0;

        case WM_NCDESTROY:
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            s->backing = nullptr;
            break;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

constexpr WCHAR kBackingClassName[] = L"ExplorerNewLookBacking_" WH_MOD_ID;

void UpdateBacking(WindowState* s) {
    // Not used any more: the file list isn't layered, and takes its input
    // itself.
    if (true) {
        if (s->backing)
            ShowWindow(s->backing, SW_HIDE);
        return;
    }
    if (!s->backing) {
        s->backing = CreateWindowExW(WS_EX_NOPARENTNOTIFY | WS_EX_LAYERED,
                                     kBackingClassName, L"", WS_CHILD, 0, 0, 0,
                                     0, s->hWnd, nullptr,
                                     GetCurrentModuleHandle(), s);
        if (!s->backing)
            return;
        s->backingAlpha = 0;
        auto* forwarder = new ViewDropForwarder(s);
        if (SUCCEEDED(RegisterDragDrop(s->backing, forwarder)))
            s->backingDrop = forwarder;
        else
            forwarder->Release();
    }
    BYTE alpha = 1;
    if (alpha != s->backingAlpha) {
        SetLayeredWindowAttributes(s->backing, 0, alpha, LWA_ALPHA);
        s->backingAlpha = alpha;
        InvalidateRect(s->backing, nullptr, FALSE);
    }
    RECT want{s->asideW, s->tabTop, s->panelRight, s->contentBottom};
    RECT current = GetChildRectInParent(s->backing);
    if (!EqualRect(&want, &current) || !IsWindowVisible(s->backing)) {
        SetWindowPos(s->backing, HWND_BOTTOM, want.left, want.top,
                     want.right - want.left, want.bottom - want.top,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
    }
}

// How long after a tab is added or comes in front the layout is checked
// every few milliseconds.
constexpr ULONGLONG kSettleMs = 3000;

void TrackTabs(WindowState* s) {
    for (HWND child = GetWindow(s->hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (s->intended.count(child) ||
            !IsWindowClass(child, L"ShellTabWindowClass")) {
            continue;
        }
        s->intended[child] = GetChildRectInParent(child);
        SetWindowSubclass(child, TabSubclassProc, 0, (DWORD_PTR)s);
        // A new tab: its contents show up over the next moments (slowly on
        // a slow PC), and the measurements are checked again meanwhile.
        if (s->overlay) {
            s->settleUntil = GetTickCount64() + kSettleMs;
            SetTimer(s->overlay, kTimerSettle, 15, nullptr);
        }
    }
    for (auto it = s->intended.begin(); it != s->intended.end();) {
        if (!IsWindow(it->first)) {
            s->tabExStyle.erase(it->first);
            s->tabStyle.erase(it->first);
            s->tabRegion.erase(it->first);
            s->tabKey.erase(it->first);
            it = s->intended.erase(it);
        } else {
            ++it;
        }
    }
}

// Returns whether navOffset or statusH changed. While a tab is still being
// created (a new tab on a slow PC), neither its file list nor its navigation
// pane is there or laid out yet: the last measurement is kept then, instead
// of moving every tab so that the navigation pane shows.
bool MeasureActiveTab(WindowState* s, HWND tab) {
    RECT tabRect;
    if (!GetWindowRect(tab, &tabRect) || tabRect.right <= tabRect.left)
        return false;
    int oldNav = s->navOffset;
    int oldStatus = s->statusH;

    RECT viewRect{};
    HWND defView = FindVisibleDescendant(tab, L"SHELLDLL_DefView");
    if (defView && GetWindowRect(GetParent(defView), &viewRect) &&
        viewRect.right > viewRect.left && viewRect.bottom > viewRect.top) {
        int nav = viewRect.left - tabRect.left;
        RECT treeRect{};
        HWND tree = FindVisibleDescendant(tab, L"NamespaceTreeControl");
        bool treeLaidOut = tree &&
                           GetWindowRect(GetParent(tree), &treeRect) &&
                           treeRect.right > treeRect.left;
        // The file list at the tab's left edge while the navigation pane is
        // visible: not laid out yet.
        if (!(nav <= 0 && treeLaidOut)) {
            s->navOffset = std::clamp<int>(nav, 0, Scale(s, 800));
            s->statusH = std::clamp<int>(tabRect.bottom - viewRect.bottom, 0,
                                         Scale(s, 80));
        }
    } else {
        RECT treeRect{};
        HWND tree = FindVisibleDescendant(tab, L"NamespaceTreeControl");
        if (tree && GetWindowRect(GetParent(tree), &treeRect) &&
            treeRect.right > treeRect.left) {
            s->navOffset = std::clamp<int>(
                treeRect.right - tabRect.left + Scale(s, 4), 0, Scale(s, 800));
        }
    }
    return s->navOffset != oldNav || s->statusH != oldStatus;
}

RECT HomeRect(WindowState* s) {
    // The address bar and the command bar are hidden while the Home page is
    // open (UpdateHeaderForHome); the page takes their place.
    LONG top = s->headerApplied && s->panelTop < s->tabTop
                   ? s->panelTop
                   : s->tabTop;
    // In the split view, over the active pane only.
    if (s->splitOn && s->activePane >= 0) {
        RECT pane = s->paneRect[s->activePane];
        pane.top = top;
        return pane;
    }
    return {s->asideW, top, s->panelRight, s->contentBottom};
}

// The part of the Home page over the hidden address bar and command bar
// (empty when the Home page is closed).
RECT HomeHeaderRect(WindowState* s) {
    if (!s->homeOpen)
        return {};
    RECT area = HomeRect(s);
    area.bottom = std::min<LONG>(area.bottom, s->tabTop);
    return area.bottom > area.top ? area : RECT{};
}

// Where the sidebar window's part of the sidebar starts.
int SidebarTop(WindowState* s) {
    return s->xamlZone ? s->tabTop : s->panelTop;
}

// Where the sidebar window's area (sidebar, backdrop tint) starts.
int AreaTop(WindowState* s) {
    return s->xamlZone ? s->tabTop : s->zoneTop;
}

RECT PanelRect(WindowState* s) {
    return {s->asideW, s->panelTop, s->panelRight, s->panelBottom};
}

// Where a panel's header area ends: the other pane's file list starts right
// below its address row.
LONG HeaderBottom(WindowState* s, int index) {
    if (s->splitOn && index == 1 - s->activePane && s->otherTop > 0)
        return s->otherTop;
    return s->tabTop;
}

// The rounded panels: the whole panel, or each pane in the split view.
int PanelShapeCount(WindowState* s) {
    return s->splitOn ? 2 : 1;
}

RECT PanelShape(WindowState* s, int index) {
    if (s->splitOn && index >= 0 && index < 2) {
        return {s->paneRect[index].left, s->panelTop, s->paneRect[index].right,
                s->panelBottom};
    }
    return PanelRect(s);
}

void UpdateRegion(WindowState* s) {
    RECT parts[12] = {
        s->translucent ? RECT{s->asideW, s->zoneTop, s->panelRight, s->tabTop}
                       : RECT{},
        s->translucent ? s->selectedTabRect : RECT{},
        {0, AreaTop(s), s->asideW, s->clientH},
        {s->panelRight, AreaTop(s), s->clientW, s->clientH},
        RECT{},
        {s->asideW, s->contentBottom, s->panelRight, s->clientH},
        s->xamlToggle ? RECT{} : s->toggleRect,
        s->homeOpen ? HomeRect(s) : RECT{},
        s->dividerRect,
        s->borderRects[0],
        s->borderRects[1],
        s->raiseHole,
    };
    if (memcmp(parts, s->regionKey, sizeof(parts)) == 0)
        return;
    memcpy(s->regionKey, parts, sizeof(parts));

    HRGN region = CreateRectRgn(0, 0, 0, 0);
    auto add = [region](RECT const& part, int mode) {
        if (IsRectEmpty(&part))
            return;
        HRGN piece = CreateRectRgnIndirect(&part);
        CombineRgn(region, region, piece, mode);
        DeleteObject(piece);
    };
    for (int i = 0; i < 9; i++)
        add(parts[i], RGN_OR);
    // The other pane's file list, reaching up into the header area.
    add(s->raiseHole, RGN_DIFF);
    add(s->borderRects[0], RGN_OR);
    add(s->borderRects[1], RGN_OR);
    // The system owns the region from here on.
    if (!SetWindowRgn(s->overlay, region, TRUE))
        DeleteObject(region);
}

void RelayoutNow(WindowState* s);

// Keeps the split view in step with the tabs: finds the window of the right
// pane's new tab, ends the split when a pane is closed, and works out where
// the panes go while one of them is the active tab.
void UpdateSplit(WindowState* s, HWND activeTab) {
    s->splitOn = false;
    s->activePane = -1;
    if (s->split && !s->panes[1]) {
        HWND found = nullptr;
        for (HWND child = FindWindowExW(s->hWnd, nullptr,
                                        L"ShellTabWindowClass", nullptr);
             child; child = FindWindowExW(s->hWnd, child,
                                          L"ShellTabWindowClass", nullptr)) {
            if (!s->splitBefore.count(child)) {
                found = child;
                if (child == activeTab)
                    break;
            }
        }
        if (found) {
            s->panes[1] = found;
            s->tabIds[found] = s->pendingPaneId;
            s->splitBefore.clear();
            // The new tab came in front; the left pane keeps File Explorer's
            // address bar and command bar.
            if (s->overlay)
                PostMessageW(s->overlay, kMsgSplitActivate, 0, 0);
            Wh_Log(L"Split view: right pane %08X",
                   (DWORD)(ULONG_PTR)found);
        } else if (GetTickCount64() - s->splitStart > 5000) {
            Wh_Log(L"Split view: the new tab's window didn't show up");
            s->split = false;
        }
    }
    if (s->split && (!IsWindow(s->panes[0]) ||
                     (s->panes[1] && !IsWindow(s->panes[1])))) {
        Wh_Log(L"Split view: a pane was closed");
        s->split = false;
    }
    if (!s->split) {
        s->panes[0] = s->panes[1] = nullptr;
        s->splitBefore.clear();
    } else if (s->panes[1]) {
        for (int i = 0; i < 2; i++) {
            if (s->panes[i] == activeTab)
                s->activePane = i;
        }
        s->splitOn = s->activePane >= 0;
    }

    s->paneRect[0] = s->paneRect[1] = {};
    s->dividerRect = {};
    s->borderRects[0] = s->borderRects[1] = {};
    if (!s->splitOn)
        return;
    LONG left = s->splitBase.left + s->asideW;
    LONG right = s->panelRight;
    for (int i = 0; i < 2; i++) {
        LONG paneLeft, paneRight;
        SplitSpan(s, left, right, i, &paneLeft, &paneRight);
        s->paneRect[i] = {paneLeft, s->tabTop, paneRight, s->contentBottom};
    }
    // The gap runs the whole height of the panel: each pane is a panel of
    // its own.
    s->dividerRect = {s->paneRect[0].right, s->panelTop, s->paneRect[1].left,
                      s->panelBottom};
}

// The other pane's raised top, and the focused pane's border.
void UpdateSplitDecor(WindowState* s) {
    s->otherTop = s->tabTop;
    s->raiseHole = {};
    s->borderRects[0] = s->borderRects[1] = {};
    if (!s->splitOn)
        return;
    int other = 1 - s->activePane;
    if (s->navBottomPx > 0) {
        s->otherTop = std::clamp(s->navBottomPx + Scale(s, 6), s->panelTop,
                                 s->tabTop);
    }
    if (s->otherTop < s->tabTop) {
        RECT pane = s->paneRect[other];
        s->raiseHole = {pane.left, s->otherTop, pane.right, s->tabTop};
    }
    if (s->focusPane < 0 || s->focusPane > 1)
        return;
    RECT focused = s->paneRect[s->focusPane];
    int top = s->focusPane == other ? s->otherTop : s->tabTop;
    int border = BorderWidth(s);
    s->borderRects[0] = {focused.left, top, focused.left + border,
                         s->contentBottom};
    s->borderRects[1] = {focused.right - border, top, focused.right,
                         s->contentBottom};
}

// File Explorer's XAML island covers the header area and takes the mouse
// input there, also where the other pane's file list now reaches up; that
// part is cut out of the island's region.
void UpdateIslandRegion(WindowState* s) {
    HWND island = FindIsland(s->hWnd);
    RECT hole{};
    if (island && !IsRectEmpty(&s->raiseHole) && !g_unloading) {
        RECT islandRect = GetChildRectInParent(island);
        hole = s->raiseHole;
        OffsetRect(&hole, -islandRect.left, -islandRect.top);
        RECT bounds{0, 0, islandRect.right - islandRect.left,
                    islandRect.bottom - islandRect.top};
        if (!IntersectRect(&hole, &hole, &bounds)) {
            hole = {};
        }
    }
    if (EqualRect(&hole, &s->islandHole) &&
        s->islandRegion == !IsRectEmpty(&hole)) {
        return;
    }
    s->islandHole = hole;
    if (!island)
        return;
    if (IsRectEmpty(&hole)) {
        if (s->islandRegion)
            SetWindowRgn(island, nullptr, TRUE);
        s->islandRegion = false;
        return;
    }
    RECT islandRect = GetChildRectInParent(island);
    HRGN region = CreateRectRgn(0, 0, islandRect.right - islandRect.left,
                                islandRect.bottom - islandRect.top);
    HRGN cut = CreateRectRgnIndirect(&hole);
    CombineRgn(region, region, cut, RGN_DIFF);
    DeleteObject(cut);
    if (SetWindowRgn(island, region, TRUE))
        s->islandRegion = true;
    else
        DeleteObject(region);
}

void ClearIslandRegion(WindowState* s) {
    if (s->islandRegion) {
        if (HWND island = FindIsland(s->hWnd))
            SetWindowRgn(island, nullptr, TRUE);
    }
    s->islandRegion = false;
    s->islandHole = {};
}

void SetFocusPane(WindowState* s, int pane) {
    if (pane == s->focusPane || pane < 0 || pane > 1)
        return;
    s->focusPane = pane;
    Relayout(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
}

void Relayout(WindowState* s) {
    if (t_inRelayout || !s->overlay || IsIconic(s->hWnd))
        return;
    t_inRelayout = true;
    RelayoutNow(s);
    t_inRelayout = false;
}

void RelayoutNow(WindowState* s) {
    UINT dpi = GetDpiForWindow(s->hWnd);
    if (dpi && dpi != s->dpi) {
        s->dpi = dpi;
        s->bitmaps.clear();
        s->homeBitmaps.clear();
    }
    t_dpi = s->dpi;

    TrackTabs(s);
    HWND activeTab = GetActiveTab(s->hWnd);
    if (!activeTab)
        return;

    RECT client;
    GetClientRect(s->hWnd, &client);
    s->clientW = client.right;
    s->clientH = client.bottom;
    if (s->clientW <= 0 || s->clientH <= 0)
        return;

    MeasureActiveTab(s, activeTab);

    RECT intended = s->intended.count(activeTab)
                        ? s->intended[activeTab]
                        : GetChildRectInParent(activeTab);
    int gap = Scale(s, g_settings.panelGap);
    bool wasTranslucent = s->translucent;
    s->translucent = g_darkMode;
    // The file list and its scroll bars may have painted before (e.g. a
    // window opened from another app's "Open file location"), opaque, and
    // they keep that until something repaints them.
    if (s->translucent != wasTranslucent) {
        RedrawWindow(activeTab, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }
    s->asideW = std::min(Scale(s, SidebarDip(s)), s->clientW / 2);
    s->tabTop = intended.top;
    s->panelRight = std::max<int>(intended.right - gap, s->asideW + 1);
    s->panelBottom = std::max<int>(intended.bottom - gap, s->tabTop + 1);
    s->contentBottom = std::max(s->panelBottom - BarHeight(s), s->tabTop);
    s->splitBase = intended;
    UpdateSplit(s, activeTab);
    if (activeTab != s->lastActiveTab) {
        s->lastActiveTab = activeTab;
        s->settleUntil = GetTickCount64() + kSettleMs;
        SetTimer(s->overlay, kTimerSettle, 15, nullptr);
    }
    {
        double extraLeft = 0;
        double extraRight = 0;
        if (s->splitOn) {
            RECT active = s->paneRect[s->activePane];
            extraLeft = PxToDip(s, active.left - s->asideW);
            extraRight = PxToDip(s, s->panelRight - active.right);
        }
        if (extraLeft != s->headerExtraLeft ||
            extraRight != s->headerExtraRight) {
            s->headerExtraLeft = extraLeft;
            s->headerExtraRight = extraRight;
            UpdateHeaderMargins(s);
        }
    }

    MeasureHeader(s);
    // The toggle was just measured, which can hide the sidebar.
    if (int asideW = std::min(Scale(s, SidebarDip(s)), s->clientW / 2);
        asideW != s->asideW) {
        s->asideW = asideW;
        s->panelRight = std::max<int>(intended.right - gap, s->asideW + 1);
        UpdateHeaderMargins(s);
    }
    s->panelTop = s->headerTopPx >= 0 && s->headerTopPx < s->tabTop
                      ? s->headerTopPx
                      : s->tabTop;
    s->zoneTop = s->panelTop;
    if (s->translucent && s->panelTop < s->tabTop) {
        if (HeaderGapActive() && s->headerApplied) {
            // The address bar was moved down by the gap; the gap is above it.
            s->zoneTop = std::max(s->panelTop - Scale(s, kHeaderGapDip), 0);
        } else {
            s->panelTop = std::min(s->zoneTop + Scale(s, 6), s->tabTop);
        }
    }
    UpdateSplitDecor(s);
    UpdateXamlSidebar(s);

    if (s->translucent && !s->viewKey)
        s->viewKey = DefaultViewKey();
    for (auto const& [tab, rect] : s->intended) {
        MoveTab(s, tab);
        FitPaneContents(s, tab);
        ApplyPaneRegion(s, tab);
        ApplyTabStyle(s, tab, activeTab);
    }
    UpdateIslandRegion(s);
    UpdateBacking(s);

    // Keep the overlay above File Explorer's windows. Its region only covers
    // the sidebar, the edges of the panel and the sidebar button.
    bool raise = false;
    for (HWND child = GetWindow(s->hWnd, GW_CHILD);
         child && child != s->overlay; child = GetWindow(child, GW_HWNDNEXT)) {
        if (child != s->backing && IsWindowVisible(child)) {
            raise = true;
            break;
        }
    }
    RECT overlayRect = GetChildRectInParent(s->overlay);
    if (raise || overlayRect.right != s->clientW ||
        overlayRect.bottom != s->clientH || overlayRect.left != 0 ||
        overlayRect.top != 0) {
        SetWindowPos(s->overlay, HWND_TOP, 0, 0, s->clientW, s->clientH,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                         (raise ? 0 : SWP_NOZORDER));
    }
    UpdateRegion(s);

    // Anything drawn depends on these; a partial repaint after they change
    // leaves stale pixels, which show through the file list too.
    RECT geometry[2] = {
        {s->clientW, s->clientH, s->asideW, s->panelTop},
        {s->tabTop, s->panelRight, s->panelBottom, s->contentBottom},
    };
    if (memcmp(geometry, s->geometryKey, sizeof(geometry)) != 0) {
        memcpy(s->geometryKey, geometry, sizeof(geometry));
        InvalidateRect(s->overlay, nullptr, FALSE);
    }
    RECT splitGeometry[4] = {s->dividerRect, s->borderRects[0],
                             s->borderRects[1], s->splitRect};
    if (memcmp(splitGeometry, s->splitGeometryKey, sizeof(splitGeometry)) !=
        0) {
        memcpy(s->splitGeometryKey, splitGeometry, sizeof(splitGeometry));
        InvalidateRect(s->overlay, nullptr, FALSE);
    }

    MARGINS margins = s->translucent
                          ? MARGINS{-1, -1, -1, -1}
                          : MARGINS{s->asideW, s->clientW - s->panelRight,
                                    s->tabTop, s->clientH - s->contentBottom};
    bool changed;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        changed = memcmp(&margins, &s->appliedMargins, sizeof(margins)) != 0;
        s->appliedMargins = margins;
    }
    if (changed) {
        DwmExtendFrameIntoClientArea_Original(s->hWnd, &margins);
        InvalidateRect(s->overlay, nullptr, FALSE);
    }
}

LRESULT CALLBACK TabSubclassProc(HWND hWnd,
                                 UINT uMsg,
                                 WPARAM wParam,
                                 LPARAM lParam,
                                 UINT_PTR uIdSubclass,
                                 DWORD_PTR dwRefData) {
    auto* s = reinterpret_cast<WindowState*>(dwRefData);
    switch (uMsg) {
        case WM_WINDOWPOSCHANGING: {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
            // Both panes stay visible while split.
            if (!g_unloading && SplitPaneOf(s, hWnd) >= 0)
                pos->flags &= ~SWP_HIDEWINDOW;
            if (t_ownTabMove || g_unloading ||
                ((pos->flags & SWP_NOMOVE) && (pos->flags & SWP_NOSIZE))) {
                break;
            }
            auto found = s->intended.find(hWnd);
            if (found == s->intended.end())
                break;
            RECT& intended = found->second;
            int width = intended.right - intended.left;
            int height = intended.bottom - intended.top;
            if (!(pos->flags & SWP_NOMOVE)) {
                intended.left = pos->x;
                intended.top = pos->y;
            }
            if (!(pos->flags & SWP_NOSIZE)) {
                width = pos->cx;
                height = pos->cy;
            }
            intended.right = intended.left + width;
            intended.bottom = intended.top + height;

            RECT adjusted = AdjustTabRect(s, hWnd, intended);
            pos->x = adjusted.left;
            pos->y = adjusted.top;
            pos->cx = adjusted.right - adjusted.left;
            pos->cy = adjusted.bottom - adjusted.top;
            pos->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
            break;
        }

        case WM_WINDOWPOSCHANGED: {
            // Right away, so that a tab brought to the front doesn't show the
            // previous one through it.
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
            if (!t_ownTabMove && !(pos->flags & SWP_NOZORDER))
                Relayout(s);
            else if (s->overlay)
                PostMessageW(s->overlay, kMsgRelayout, 0, 0);
            return result;
        }

        case WM_SHOWWINDOW:
            if (s->overlay)
                PostMessageW(s->overlay, kMsgRelayout, 0, 0);
            break;

        case WM_NCDESTROY:
            s->intended.erase(hWnd);
            s->paneRegion.erase(hWnd);
            s->tabIds.erase(hWnd);
            if (s->split && s->overlay &&
                (hWnd == s->panes[0] || hWnd == s->panes[1])) {
                PostMessageW(s->overlay, kMsgRelayout, 0, 0);
            }
            s->tabExStyle.erase(hWnd);
            s->tabRegion.erase(hWnd);
            s->tabKey.erase(hWnd);
            RemoveWindowSubclass(hWnd, TabSubclassProc, uIdSubclass);
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Shell view: navigation, current folder and the status text

winrt::com_ptr<IShellBrowser> GetShellBrowser(WindowState* s) {
    HWND tab = GetActiveTab(s->hWnd);
    if (!tab)
        return nullptr;
    auto* browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(tab, kMsgGetShellBrowser, 0, 0));
    winrt::com_ptr<IShellBrowser> result;
    result.copy_from(browser);
    return result;
}

winrt::com_ptr<IDropTarget> GetViewDropTarget(WindowState* s) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return nullptr;
    return view.try_as<IDropTarget>();
}

void Navigate(WindowState* s, PCIDLIST_ABSOLUTE pidl, bool newWindow) {
    if (!pidl)
        return;
    auto browser = GetShellBrowser(s);
    if (!browser)
        return;
    browser->BrowseObject(
        pidl, (newWindow ? SBSP_NEWBROWSER : SBSP_SAMEBROWSER) | SBSP_ABSOLUTE);
}

void NavigateParsingName(WindowState* s, PCWSTR name, bool newWindow) {
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (SUCCEEDED(SHParseDisplayName(name, nullptr, &pidl, 0, nullptr))) {
        Navigate(s, pidl, newWindow);
        ILFree(pidl);
    }
}

PROPERTYKEY GetSizeKey() {
    static PROPERTYKEY key = []() {
        PROPERTYKEY k{};
        PSGetPropertyKeyFromName(L"System.Size", &k);
        return k;
    }();
    return key;
}

std::wstring FormatStatus(int count,
                          int selected,
                          ULONGLONG size,
                          bool haveSize) {
    WCHAR buffer[128];
    swprintf_s(buffer, ARRAYSIZE(buffer), L"%d %s", count,
               count == 1 ? L"item" : L"items");
    std::wstring text = buffer;
    if (selected > 0) {
        swprintf_s(buffer, ARRAYSIZE(buffer), L"%d selected", selected);
        text += L"     ";
        text += buffer;
        if (haveSize) {
            WCHAR sizeText[64];
            if (StrFormatByteSizeEx(size,
                                    SFBS_FLAGS_ROUND_TO_NEAREST_DISPLAYED_DIGIT,
                                    sizeText, ARRAYSIZE(sizeText)) == S_OK) {
                text += L" \u00B7 ";
                text += sizeText;
            }
        }
    }
    return text;
}

// Hides File Explorer's address bar and command bar while the Home page is
// open, and shows them again when it closes. They keep their place (only
// invisible), so nothing else moves; the Home page's top takes their clicks
// (homeHeaderPopup).
void UpdateHeaderForHome(WindowState* s) {
    if (!s->headerApplied)
        return;
    bool hide = s->homeOpen;
    try {
        for (auto const* weak : {&s->navBar, &s->commandBarControl}) {
            auto object = weak->get();
            auto element =
                object ? object.try_as<mux::FrameworkElement>() : nullptr;
            if (!element)
                continue;
            if (element.Opacity() != (hide ? 0.0 : 1.0)) {
                SaveAndSet(s, element, mux::UIElement::OpacityProperty(),
                           winrt::box_value(hide ? 0.0 : 1.0));
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

void CloseHome(WindowState* s) {
    if (!s->homeOpen)
        return;
    s->homeOpen = false;
    UpdateHeaderForHome(s);
    s->hover = -1;
    Relayout(s);
    UpdateRegion(s);
    // Painted right away: the address bar and the command bar show again at
    // once, over what the Home page left under them, and File Explorer is
    // usually busy opening a folder now, which would hold the paint back.
    RedrawWindow(s->overlay, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_UPDATENOW);
}

////////////////////////////////////////////////////////////////////////////////
// Split view
//
// The panes are two of the window's own tabs, laid out side by side (see
// AdjustTabRect). Tabs are added, selected and closed with File Explorer's
// own functions: CExplorerFrame implements IFileExplorerTabActions2, whose
// methods take the tab's id (a GUID). The frame object is what File
// Explorer's window procedure keeps in the window's extra bytes.

void* GetTabActions(WindowState* s) {
    if (!g_frameWndProcVtable || !g_tabActionsVtable)
        return nullptr;
    auto* frame = reinterpret_cast<BYTE*>(GetWindowLongPtrW(s->hWnd, 0));
    if (!frame || *reinterpret_cast<void**>(frame) != g_frameWndProcVtable)
        return nullptr;
    for (size_t offset = sizeof(void*); offset < 0x400;
         offset += sizeof(void*)) {
        if (*reinterpret_cast<void**>(frame + offset) == g_tabActionsVtable)
            return frame + offset;
    }
    return nullptr;
}

// The id of the active tab. SelectTab keeps a copy of the active tab's entry
// (pointers, then the id) in the frame, at an offset read from its code:
// lea r14, [rdi + offset]; mov r8, r14.
bool GetActiveTabId(void* actions, GUID* id) {
    static LONG s_offset = -1;
    if (s_offset < 0 && g_selectTab) {
        auto* code = reinterpret_cast<BYTE const*>(g_selectTab);
        for (int i = 0; i < 0x200; i++) {
            if (code[i] == 0x4C && code[i + 1] == 0x8D && code[i + 2] == 0xB7 &&
                code[i + 7] == 0x4D && code[i + 8] == 0x8B &&
                code[i + 9] == 0xC6) {
                LONG offset;
                memcpy(&offset, code + i + 3, sizeof(offset));
                s_offset = offset;
                break;
            }
        }
        if (s_offset < 0)
            s_offset = 0;
        Wh_Log(L"Split view: active tab entry at +%X", s_offset);
    }
    if (s_offset < 0x100 || s_offset > 0x10000)
        return false;
    auto* entry = reinterpret_cast<BYTE*>(actions) + s_offset;
    if (!*reinterpret_cast<void**>(entry))
        return false;
    memcpy(id, entry + 2 * sizeof(void*), sizeof(GUID));
    return *id != GUID{};
}

PIDLIST_ABSOLUTE GetTabFolder(HWND tab) {
    auto* browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(tab, kMsgGetShellBrowser, 0, 0));
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return nullptr;
    auto folderView = view.try_as<IFolderView>();
    winrt::com_ptr<IPersistFolder2> folder;
    if (!folderView ||
        FAILED(folderView->GetFolder(IID_PPV_ARGS(folder.put()))) || !folder) {
        return nullptr;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(folder->GetCurFolder(&pidl)))
        return nullptr;
    return pidl;
}

int SelectedTabIndex(WindowState* s) {
    try {
        auto object = s->tabList.get();
        if (auto selector =
                object ? object.try_as<muxc::Primitives::Selector>() : nullptr) {
            return selector.SelectedIndex();
        }
    } catch (...) {
    }
    return -1;
}

void UpdateXamlSidebar(WindowState* s);
void UpdateInactivePaneName(WindowState* s);

void StartSplit(WindowState* s) {
    void* actions = GetTabActions(s);
    HWND active = GetActiveTab(s->hWnd);
    if (!actions || !g_addTabAtIndex || !active) {
        Wh_Log(L"Split view: File Explorer's tab functions weren't found "
               L"(actions %p)",
               actions);
        return;
    }
    if (s->homeOpen)
        CloseHome(s);

    GUID activeId;
    if (GetActiveTabId(actions, &activeId))
        s->tabIds[active] = activeId;
    else
        Wh_Log(L"Split view: the active tab's id wasn't found");

    s->splitBefore.clear();
    for (HWND child =
             FindWindowExW(s->hWnd, nullptr, L"ShellTabWindowClass", nullptr);
         child;
         child = FindWindowExW(s->hWnd, child, L"ShellTabWindowClass",
                               nullptr)) {
        s->splitBefore.insert(child);
    }

    // The new tab goes right after the active one, in the same folder.
    int index = SelectedTabIndex(s);
    PIDLIST_ABSOLUTE pidl = GetTabFolder(active);
    GUID newId{};
    HRESULT hr = g_addTabAtIndex(actions, pidl, 0, index >= 0 ? index + 1 : -1,
                                 &newId);
    if (pidl)
        ILFree(pidl);
    if (FAILED(hr)) {
        Wh_Log(L"Split view: AddTabAtIndex failed: %08X", hr);
        s->splitBefore.clear();
        return;
    }

    s->split = true;
    s->panes[0] = active;
    s->panes[1] = nullptr;
    s->pendingPaneId = newId;
    s->splitStart = GetTickCount64();
    s->splitRatio = 0.5;
    s->focusPane = 0;
    Wh_Log(L"Split view: started from tab %08X at index %d",
           (DWORD)(ULONG_PTR)active, index);
    Relayout(s);
    if (!s->panes[1])
        PostMessageW(s->overlay, kMsgRelayout, 0, 0);
    UpdateXamlSidebar(s);
}

bool SelectTabWindow(WindowState* s, HWND tab) {
    auto it = s->tabIds.find(tab);
    void* actions = GetTabActions(s);
    if (it == s->tabIds.end() || !actions || !g_selectTab)
        return false;
    HRESULT hr = g_selectTab(actions, it->second);
    if (FAILED(hr))
        Wh_Log(L"Split view: SelectTab failed: %08X", hr);
    return SUCCEEDED(hr);
}

// Ends the split view, closing the right pane's tab or leaving it open as an
// ordinary tab.
void EndSplit(WindowState* s, bool closeRight) {
    HWND left = s->panes[0];
    HWND right = s->panes[1];
    bool wasOn = s->splitOn;
    s->split = false;
    s->splitOn = false;
    s->activePane = -1;
    s->panes[0] = s->panes[1] = nullptr;
    s->splitBefore.clear();
    s->dividerDragging = false;
    ClearPaneRegions(s);
    ClearIslandRegion(s);
    s->raiseHole = {};
    s->focusPane = 0;

    if (closeRight && wasOn && right && IsWindow(right)) {
        auto it = s->tabIds.find(right);
        void* actions = GetTabActions(s);
        if (it != s->tabIds.end() && actions && g_removeTab) {
            GUID id = it->second;
            if (left && IsWindow(left))
                SelectTabWindow(s, left);
            HRESULT hr = g_removeTab(actions, id);
            if (FAILED(hr))
                Wh_Log(L"Split view: RemoveTab failed: %08X", hr);
        }
    }
    Wh_Log(L"Split view: ended");
    Relayout(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
    UpdateXamlSidebar(s);
}

void ToggleSplit(WindowState* s) {
    if (g_unloading)
        return;
    // The split view is a beta feature, behind a setting.
    if (!s->split && !g_settings.showSplitButton)
        return;
    if (s->split && (s->splitOn || !s->panes[1])) {
        EndSplit(s, true);
        return;
    }
    // A split whose panes are both in the background is left as two tabs,
    // and the active tab is split instead.
    if (s->split)
        EndSplit(s, false);
    StartSplit(s);
}

// A click in the pane that isn't the active tab makes it the active one, so
// that the address bar and the command bar work on it.
void ActivatePaneNow(WindowState* s, int pane) {
    if (!s->splitOn || pane < 0 || pane > 1 || pane == s->activePane)
        return;
    HWND tab = s->panes[pane];
    if (!tab || !IsWindow(tab))
        return;
    if (s->homeOpen)
        CloseHome(s);
    // SelectTab moves the keyboard focus to the view; keep it where the
    // click put it.
    HWND focus = GetFocus();
    if (SelectTabWindow(s, tab)) {
        if (focus && IsChild(tab, focus) && GetFocus() != focus)
            SetFocus(focus);
        Relayout(s);
    }
}

void ActivatePane(WindowState* s, int pane) {
    ActivatePaneNow(s, pane);
}

// The right pane is never made the active tab (nothing moves when it's
// clicked), so File Explorer would send its keyboard shortcuts and the mouse's
// back and forward buttons to the left pane. They're handed to the pane's own
// browser and view instead, before File Explorer sees them.
// A click in a pane (its file list, or its part of the header) gives it the
// border.
void HandlePaneFocusClick(const MSG* msg) {
    UINT message = msg->message;
    if (message != WM_LBUTTONDOWN && message != WM_RBUTTONDOWN &&
        message != WM_MBUTTONDOWN && message != WM_POINTERDOWN &&
        message != WM_NCLBUTTONDOWN) {
        return;
    }
    if (!msg->hwnd)
        return;
    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->splitOn || msg->hwnd == s->overlay)
        return;
    POINT pt = msg->pt;
    ScreenToClient(s->hWnd, &pt);
    if (pt.y < s->panelTop || pt.y >= s->panelBottom)
        return;
    for (int i = 0; i < 2; i++) {
        if (pt.x >= s->paneRect[i].left && pt.x < s->paneRect[i].right) {
            SetFocusPane(s, i);
            return;
        }
    }
}

void HandleOtherPaneInput(MSG* msg) {
    UINT message = msg->message;
    if (message != WM_KEYDOWN && message != WM_SYSKEYDOWN &&
        message != WM_XBUTTONUP && message != WM_XBUTTONDOWN) {
        return;
    }
    if (!msg->hwnd)
        return;
    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->splitOn || s->activePane < 0)
        return;
    HWND pane = s->panes[1 - s->activePane];
    if (!pane || (msg->hwnd != pane && !IsChild(pane, msg->hwnd)))
        return;
    auto* browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(pane, kMsgGetShellBrowser, 0, 0));
    if (!browser)
        return;

    UINT flags = 0;
    bool refresh = false;
    if (message == WM_XBUTTONDOWN || message == WM_XBUTTONUP) {
        WORD button = GET_XBUTTON_WPARAM(msg->wParam);
        if (button != XBUTTON1 && button != XBUTTON2)
            return;
        msg->message = WM_NULL;
        if (message == WM_XBUTTONUP) {
            browser->BrowseObject(nullptr, (button == XBUTTON1
                                                ? SBSP_NAVIGATEBACK
                                                : SBSP_NAVIGATEFORWARD) |
                                               SBSP_SAMEBROWSER);
        }
        return;
    }

    // Typing in the rename box is left alone.
    bool inEdit = IsWindowClass(msg->hwnd, L"Edit");
    bool alt = GetKeyState(VK_MENU) & 0x8000;
    bool ctrl = GetKeyState(VK_CONTROL) & 0x8000;
    switch (msg->wParam) {
        case VK_LEFT:
            if (alt)
                flags = SBSP_NAVIGATEBACK;
            break;
        case VK_RIGHT:
            if (alt)
                flags = SBSP_NAVIGATEFORWARD;
            break;
        case VK_UP:
            if (alt)
                flags = SBSP_PARENT;
            break;
        case VK_BACK:
            if (!inEdit && !alt && !ctrl)
                flags = SBSP_NAVIGATEBACK;
            break;
        case VK_BROWSER_BACK:
            flags = SBSP_NAVIGATEBACK;
            break;
        case VK_BROWSER_FORWARD:
            flags = SBSP_NAVIGATEFORWARD;
            break;
        case VK_F5:
            refresh = !inEdit;
            break;
    }
    winrt::com_ptr<IShellView> view;
    if (flags) {
        msg->message = WM_NULL;
        browser->BrowseObject(nullptr, flags | SBSP_SAMEBROWSER);
    } else if (refresh) {
        msg->message = WM_NULL;
        if (SUCCEEDED(browser->QueryActiveShellView(view.put())) && view)
            view->Refresh();
    } else if (!inEdit &&
               SUCCEEDED(browser->QueryActiveShellView(view.put())) && view &&
               view->TranslateAccelerator(msg) == S_OK) {
        // Copy, cut, paste, delete, rename, select all and so on.
        msg->message = WM_NULL;
    }
}

// The split button lies over the empty part of the tab row, which File
// Explorer hands to the system as a caption (drag) area, so the button never
// gets the mouse there. Every press over it, whichever form it takes (mouse
// or pointer, client or non-client, to the frame or to the island), is taken
// from the thread's queue before it's dispatched, and the hover highlight is
// set from here too.
void SetSplitButtonHover(WindowState* s, bool hover);

bool IsSplitButtonPress(UINT message) {
    switch (message) {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONDBLCLK:
        case WM_POINTERDOWN:
        case 0x0242:  // WM_NCPOINTERDOWN
            return true;
    }
    return false;
}

bool IsSplitButtonRelease(UINT message) {
    switch (message) {
        case WM_LBUTTONUP:
        case WM_NCLBUTTONUP:
        case WM_POINTERUP:
        case 0x0243:  // WM_NCPOINTERUP
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_NCRBUTTONDOWN:
        case WM_NCRBUTTONUP:
            return true;
    }
    return false;
}

bool IsSplitButtonMove(UINT message) {
    return message == WM_MOUSEMOVE || message == WM_NCMOUSEMOVE ||
           message == WM_POINTERUPDATE || message == 0x0241;  // NCPOINTERUPDATE
}

void HandleSplitButtonInput(MSG* msg) {
    UINT message = msg->message;
    bool press = IsSplitButtonPress(message);
    bool release = IsSplitButtonRelease(message);
    bool move = IsSplitButtonMove(message);
    if ((!press && !release && !move) || !msg->hwnd)
        return;
    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->overlay || IsRectEmpty(&s->splitRect) || !s->splitPopup)
        return;
    if (msg->hwnd == s->overlay)
        return;
    POINT pt = msg->pt;
    ScreenToClient(s->hWnd, &pt);
    bool inside = PtInRect(&s->splitRect, pt);
    if (move) {
        SetSplitButtonHover(s, inside);
        return;
    }
    if (!inside)
        return;
    msg->message = WM_NULL;
    if (press) {
        static ULONGLONG s_lastPress;
        ULONGLONG now = GetTickCount64();
        // A double-click also brings a second (double-click) press.
        if (now - s_lastPress > 350)
            PostMessageW(s->overlay, kMsgSplitToggle, 0, 0);
        s_lastPress = now;
    }
}

void ReloadSettingsAsync();
void UpdateTooltipRect(WindowState* s);

// The gap between the panes, part of the sidebar window: drag it to resize
// the panes, double-click it to make them the same width again.
bool HandleDividerMouse(WindowState* s,
                        UINT message,
                        WPARAM wParam,
                        LPARAM lParam,
                        LRESULT* result) {
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    switch (message) {
        case WM_SETCURSOR: {
            if (!s->splitOn)
                return false;
            POINT cursor;
            GetCursorPos(&cursor);
            ScreenToClient(s->overlay, &cursor);
            if (!s->dividerDragging && !PtInRect(&s->dividerRect, cursor))
                return false;
            SetCursor(LoadCursorW(nullptr, IDC_SIZEWE));
            *result = TRUE;
            return true;
        }

        case WM_LBUTTONDOWN:
            if (!s->splitOn || !PtInRect(&s->dividerRect, pt))
                return false;
            s->dividerDragging = true;
            SetCapture(s->overlay);
            *result = 0;
            return true;

        case WM_LBUTTONDBLCLK:
            if (!s->splitOn || !PtInRect(&s->dividerRect, pt))
                return false;
            s->splitRatio = 0.5;
            Relayout(s);
            *result = 0;
            return true;

        case WM_MOUSEMOVE: {
            if (!s->dividerDragging)
                return false;
            LONG left = s->splitBase.left + s->asideW;
            LONG right = s->panelRight;
            if (s->splitOn && right - left > 0) {
                double ratio = (pt.x - left) / static_cast<double>(right - left);
                ratio = std::clamp(ratio, 0.15, 0.85);
                if (std::abs(ratio - s->splitRatio) > 0.0005) {
                    s->splitRatio = ratio;
                    Relayout(s);
                }
            }
            *result = 0;
            return true;
        }

        case WM_LBUTTONUP:
        case WM_CAPTURECHANGED:
            if (!s->dividerDragging)
                return false;
            s->dividerDragging = false;
            if (message == WM_LBUTTONUP && GetCapture() == s->overlay)
                ReleaseCapture();
            *result = 0;
            return true;
    }
    return false;
}

// The icon size File Explorer's "Large icons" command uses.
constexpr int kLargeIconSize = 96;

int ViewModeIndex(FOLDERVIEWMODE mode, int iconSize) {
    if (mode == FVM_DETAILS)
        return 0;
    if (mode == FVM_ICON && iconSize >= kLargeIconSize &&
        iconSize < 2 * kLargeIconSize) {
        return 1;
    }
    return 2;
}

bool IsThisPc(std::wstring const& parsing) {
    return _wcsicmp(parsing.c_str(),
                    L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}") == 0;
}

// Earlier builds could switch This PC to Details or Large icons with the view
// buttons, and File Explorer remembers that. Put it back to its own Tiles
// layout once.
void RestoreThisPcView(IFolderView2* folderView, int viewMode) {
    if (viewMode != 0 && viewMode != 1)
        return;
    if (Wh_GetIntValue(L"thisPcViewRestored", 0))
        return;
    Wh_SetIntValue(L"thisPcViewRestored", 1);
    HRESULT hr = folderView->SetViewModeAndIconSize(FVM_TILE, 48);
    Wh_Log(L"Restored the This PC view: %08X", (UINT)hr);
}

// The status bar's view buttons: 0 Details, 1 Large icons.
void SetViewMode(WindowState* s, int index) {
    // This PC keeps File Explorer's own layout.
    if (IsThisPc(s->currentParsing))
        return;
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return;
    auto folderView = view.try_as<IFolderView2>();
    if (!folderView)
        return;
    HRESULT hr = index == 0
                     ? folderView->SetViewModeAndIconSize(FVM_DETAILS, -1)
                     : folderView->SetViewModeAndIconSize(FVM_ICON,
                                                          kLargeIconSize);
    if (FAILED(hr)) {
        Wh_Log(L"SetViewModeAndIconSize failed: %08X", (UINT)hr);
        return;
    }
    s->viewMode = index;
    InvalidateRect(s->overlay, nullptr, FALSE);
}

////////////////////////////////////////////////////////////////////////////////
// Git branch of the current folder

// Whether Git is installed: git.exe on the PATH or in one of its usual
// install folders. Checked again once a minute, so installing Git while
// Explorer runs is picked up (Explorer's PATH isn't updated then).
// The git.exe found by IsGitInstalled(), for running git commands. Only
// used on window threads.
std::wstring g_gitExe;

// Bumped after a git command changed the branch, so that the bottom bars
// read it again right away.
std::atomic<int> g_gitGeneration{0};

bool IsGitInstalled() {
    static bool installed = false;
    static ULONGLONG checked = 0;
    ULONGLONG now = GetTickCount64();
    if (checked && now - checked < 60000)
        return installed;
    checked = now;

    WCHAR found[MAX_PATH];
    installed = SearchPathW(nullptr, L"git.exe", nullptr, ARRAYSIZE(found),
                            found, nullptr) != 0;
    g_gitExe = installed ? found : L"";
    static PCWSTR const candidates[] = {
        L"%ProgramFiles%\\Git\\cmd\\git.exe",
        L"%ProgramFiles(x86)%\\Git\\cmd\\git.exe",
        L"%LOCALAPPDATA%\\Programs\\Git\\cmd\\git.exe",
        L"%USERPROFILE%\\scoop\\shims\\git.exe",
    };
    for (PCWSTR candidate : candidates) {
        if (installed)
            break;
        WCHAR path[MAX_PATH];
        DWORD len = ExpandEnvironmentStringsW(candidate, path, ARRAYSIZE(path));
        if (len && len <= ARRAYSIZE(path)) {
            DWORD attributes = GetFileAttributesW(path);
            installed = attributes != INVALID_FILE_ATTRIBUTES &&
                        !(attributes & FILE_ATTRIBUTE_DIRECTORY);
            if (installed)
                g_gitExe = path;
        }
    }
    return installed;
}

// The start of a small text file (HEAD, a .git file), first line only.
std::string ReadFirstLine(std::wstring const& path) {
    HANDLE file =
        CreateFileW(path.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return {};
    char buffer[1024];
    DWORD read = 0;
    BOOL ok = ReadFile(file, buffer, sizeof(buffer), &read, nullptr);
    CloseHandle(file);
    if (!ok)
        return {};
    std::string line(buffer, read);
    size_t end = line.find_first_of("\r\n");
    if (end != std::string::npos)
        line.resize(end);
    while (!line.empty() && (line.back() == ' ' || line.back() == '\t'))
        line.pop_back();
    return line;
}

std::wstring Utf8ToWide(std::string const& text) {
    if (text.empty())
        return {};
    int len = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(),
                                  nullptr, 0);
    std::wstring result(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(),
                        result.data(), len);
    return result;
}

// The branch checked out in the repository containing `folder`, read from
// .git\HEAD without starting git.exe. A detached HEAD gives the short
// commit hash. Empty if the folder isn't in a repository. Only local drives
// are looked at: walking up a network path could block the window.
std::wstring FindGitBranch(std::wstring const& folder) {
    if (folder.size() < 3 || folder[1] != L':' || folder[2] != L'\\')
        return {};
    WCHAR root[] = {folder[0], L':', L'\\', 0};
    UINT driveType = GetDriveTypeW(root);
    if (driveType == DRIVE_REMOTE || driveType == DRIVE_NO_ROOT_DIR ||
        driveType == DRIVE_UNKNOWN) {
        return {};
    }

    std::wstring dir = folder;
    while (dir.size() > 3 && dir.back() == L'\\')
        dir.pop_back();
    for (int depth = 0; depth < 64; depth++) {
        std::wstring dotGit = dir;
        if (dotGit.back() != L'\\')
            dotGit += L'\\';
        dotGit += L".git";
        DWORD attributes = GetFileAttributesW(dotGit.c_str());
        if (attributes != INVALID_FILE_ATTRIBUTES) {
            std::wstring gitDir;
            if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
                gitDir = dotGit;
            } else {
                // A worktree or submodule: "gitdir: <path>".
                std::string line = ReadFirstLine(dotGit);
                if (line.rfind("gitdir:", 0) == 0) {
                    std::string path = line.substr(7);
                    size_t start = path.find_first_not_of(" \t");
                    path = start == std::string::npos ? "" : path.substr(start);
                    gitDir = Utf8ToWide(path);
                    std::replace(gitDir.begin(), gitDir.end(), L'/', L'\\');
                    if (!gitDir.empty() && PathIsRelativeW(gitDir.c_str())) {
                        std::wstring base = dir;
                        if (base.back() != L'\\')
                            base += L'\\';
                        gitDir = base + gitDir;
                    }
                }
            }
            if (!gitDir.empty()) {
                std::string head = ReadFirstLine(gitDir + L"\\HEAD");
                if (head.rfind("ref:", 0) == 0) {
                    std::string ref = head.substr(4);
                    size_t start = ref.find_first_not_of(" \t");
                    ref = start == std::string::npos ? "" : ref.substr(start);
                    if (ref.rfind("refs/heads/", 0) == 0)
                        ref = ref.substr(11);
                    return Utf8ToWide(ref);
                }
                if (head.size() >= 7 &&
                    head.find_first_not_of("0123456789abcdefABCDEF") ==
                        std::string::npos) {
                    return Utf8ToWide(head.substr(0, 7));
                }
            }
            // An unreadable .git: keep looking further up, like git does.
        }
        if (dir.size() <= 3)
            break;
        size_t slash = dir.find_last_of(L'\\');
        if (slash == std::wstring::npos)
            break;
        dir.resize(slash < 3 ? 3 : slash);
    }
    return {};
}

// Re-reads the branch when the folder changes and every 2 seconds (a
// checkout in a terminal changes it). Returns whether it changed.
bool UpdateGitBranch(WindowState* s, std::wstring const& parsing) {
    std::wstring branch;
    ULONGLONG now = GetTickCount64();
    if (g_settings.showGitBranch) {
        int generation = g_gitGeneration;
        if (parsing == s->gitFolder && now - s->gitTime < 2000 &&
            generation == s->gitGeneration) {
            return false;
        }
        s->gitGeneration = generation;
        if (IsGitInstalled())
            branch = FindGitBranch(parsing);
    }
    s->gitFolder = parsing;
    s->gitTime = now;
    if (branch == s->gitBranch)
        return false;
    s->gitBranch = std::move(branch);
    return true;
}

void UpdateViewInfo(WindowState* s) {
    std::wstring parsing;
    std::wstring status = s->statusText;
    int viewMode = -1;

    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (browser)
        browser->QueryActiveShellView(view.put());
    auto folderView = view ? view.try_as<IFolderView2>() : nullptr;

    if (folderView) {
        winrt::com_ptr<IPersistFolder2> folder;
        if (SUCCEEDED(folderView->GetFolder(IID_PPV_ARGS(folder.put())))) {
            PIDLIST_ABSOLUTE pidl = nullptr;
            if (SUCCEEDED(folder->GetCurFolder(&pidl)) && pidl) {
                parsing = GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
                ILFree(pidl);
            }
        }

        int count = 0;
        int selected = 0;
        int first = -1;
        int focused = -1;
        folderView->ItemCount(SVGIO_ALLVIEW, &count);
        folderView->ItemCount(SVGIO_SELECTION, &selected);
        if (selected > 0)
            folderView->GetSelectedItem(-1, &first);
        folderView->GetFocusedItem(&focused);

        FOLDERVIEWMODE mode = FVM_AUTO;
        int iconSize = 0;
        if (SUCCEEDED(folderView->GetViewModeAndIconSize(&mode, &iconSize)))
            viewMode = ViewModeIndex(mode, iconSize);
        // No view buttons on This PC.
        if (IsThisPc(parsing)) {
            RestoreThisPcView(folderView.get(), viewMode);
            viewMode = -1;
        }

        auto& key = s->statusKey;
        ULONGLONG now = GetTickCount64();
        if (key.count != count || key.selected != selected ||
            key.first != first || key.focused != focused ||
            key.folder != parsing || now - key.time > 2000) {
            key.count = count;
            key.selected = selected;
            key.first = first;
            key.focused = focused;
            key.folder = parsing;
            key.time = now;

            ULONGLONG size = 0;
            bool haveSize = false;
            winrt::com_ptr<IShellItemArray> selection;
            if (selected > 0 && selected <= 2000 &&
                SUCCEEDED(folderView->GetSelection(FALSE, selection.put())) &&
                selection) {
                DWORD items = 0;
                selection->GetCount(&items);
                for (DWORD i = 0; i < items; i++) {
                    winrt::com_ptr<IShellItem> item;
                    if (FAILED(selection->GetItemAt(i, item.put())))
                        continue;
                    SFGAOF attributes = 0;
                    if (SUCCEEDED(item->GetAttributes(SFGAO_FOLDER,
                                                      &attributes)) &&
                        (attributes & SFGAO_FOLDER)) {
                        continue;
                    }
                    auto item2 = item.try_as<IShellItem2>();
                    ULONGLONG itemSize = 0;
                    if (item2 &&
                        SUCCEEDED(item2->GetUInt64(GetSizeKey(), &itemSize))) {
                        size += itemSize;
                        haveSize = true;
                    }
                }
            }
            status = FormatStatus(count, selected, size, haveSize);
        }
    } else {
        status.clear();
    }

    // Navigating away closes the Home page.
    if (s->homeOpen && parsing != s->homeOpenedAt)
        CloseHome(s);

    bool branchChanged = UpdateGitBranch(s, parsing);

    if (branchChanged || parsing != s->currentParsing ||
        status != s->statusText || viewMode != s->viewMode) {
        s->viewMode = viewMode;
        s->currentParsing = std::move(parsing);
        s->statusText = std::move(status);
        InvalidateRect(s->overlay, nullptr, FALSE);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Sidebar data loading

struct LoadParams {
    HWND overlay;
    bool favorites;
    bool drives;
    bool userFolder;
};

DWORD WINAPI LoadThread(LPVOID param) {
    auto* p = static_cast<LoadParams*>(param);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    auto* data = new SideData;
    if (p->favorites)
        LoadFavorites(data->favorites);
    if (p->drives)
        LoadDrives(data->drives, p->userFolder);

    if (g_unloading ||
        !PostMessageW(p->overlay, kMsgSideData, 0, (LPARAM)data)) {
        FreeItems(data->favorites);
        FreeItems(data->drives);
        delete data;
    }

    if (SUCCEEDED(hr))
        CoUninitialize();
    delete p;
    g_workerCount--;
    return 0;
}

void RequestLoad(WindowState* s, bool force) {
    if (g_unloading || s->loading || !s->overlay)
        return;
    ULONGLONG now = GetTickCount64();
    if (!force && now - s->lastLoad < 3000)
        return;

    auto* params = new LoadParams{s->overlay, g_settings.showFavorites,
                                  g_settings.showDrives || HomeShowDrives(),
                                  g_settings.showUserFolder};
    g_workerCount++;
    HANDLE thread = CreateThread(nullptr, 0, LoadThread, params, 0, nullptr);
    if (!thread) {
        g_workerCount--;
        delete params;
        return;
    }
    CloseHandle(thread);
    s->loading = true;
    s->lastLoad = now;
}

void ReleaseIconBitmaps(WindowState* s, std::vector<SideItem> const& items) {
    for (auto const& item : items) {
        if (item.icon)
            s->bitmaps.erase(item.icon);
    }
}

// Sorts the favorites by the stored order; the others keep Quick access's
// order after them.
void ApplyFavoriteOrder(std::vector<SideItem>& favorites) {
    std::vector<std::wstring> order;
    {
        std::lock_guard<std::mutex> lock(g_favoriteOrderMutex);
        order = g_favoriteOrder;
    }
    if (order.empty())
        return;
    auto rank = [&](SideItem const& item) {
        for (size_t i = 0; i < order.size(); i++) {
            if (!item.parsing.empty() &&
                _wcsicmp(order[i].c_str(), item.parsing.c_str()) == 0) {
                return i;
            }
        }
        return order.size();
    };
    std::vector<std::pair<size_t, size_t>> keys;  // Rank, index.
    for (size_t i = 0; i < favorites.size(); i++)
        keys.push_back({rank(favorites[i]), i});
    std::stable_sort(keys.begin(), keys.end(),
                     [](auto const& a, auto const& b) {
                         return a.first < b.first;
                     });
    std::vector<SideItem> sorted;
    sorted.reserve(favorites.size());
    for (auto const& key : keys)
        sorted.push_back(std::move(favorites[key.second]));
    favorites = std::move(sorted);
}

void CancelFavoriteDrag(WindowState* s) {
    if (!s->favDragging)
        return;
    s->favDragging = false;
    s->favDragIndex = -1;
    s->favDropAnchor = -1;
    if (GetCapture() == s->overlay)
        ReleaseCapture();
    InvalidateRect(s->overlay, nullptr, FALSE);
}

void OnSideData(WindowState* s, SideData* data) {
    // The indexes of a drag in progress would no longer match.
    CancelFavoriteDrag(s);
    ApplyFavoriteOrder(data->favorites);
    s->loading = false;
    s->sideLoaded = true;
    ReleaseIconBitmaps(s, s->favorites);
    ReleaseIconBitmaps(s, s->drives);
    FreeItems(s->favorites);
    FreeItems(s->drives);
    s->favorites = std::move(data->favorites);
    s->drives = std::move(data->drives);
    s->homeDriveSelected = -1;
    delete data;
    InvalidateRect(s->overlay, nullptr, FALSE);
}

void SyncShelfIcons(WindowState* s) {
    auto shelf = GetShelf();
    for (auto it = s->shelfIcons.begin(); it != s->shelfIcons.end();) {
        if (std::find(shelf.begin(), shelf.end(), it->first) == shelf.end()) {
            s->bitmaps.erase(it->second);
            if (it->second)
                DestroyIcon(it->second);
            it = s->shelfIcons.erase(it);
        } else {
            ++it;
        }
    }
    for (auto const& path : shelf) {
        if (s->shelfIcons.count(path))
            continue;
        SHFILEINFOW info{};
        SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                       SHGFI_ICON | SHGFI_LARGEICON);
        s->shelfIcons[path] = info.hIcon;
    }
}

std::wstring ExpandEnv(std::wstring const& value) {
    if (value.find(L'%') == std::wstring::npos)
        return value;
    WCHAR buffer[4096];
    DWORD length =
        ExpandEnvironmentStringsW(value.c_str(), buffer, ARRAYSIZE(buffer));
    return length && length <= ARRAYSIZE(buffer) ? buffer : value;
}

std::wstring Trimmed(std::wstring value) {
    size_t start = value.find_first_not_of(L" \t");
    if (start == std::wstring::npos)
        return {};
    size_t end = value.find_last_not_of(L" \t");
    return value.substr(start, end - start + 1);
}

// A command typed with its arguments in one line is split, unless the line
// is the path of an existing file.
void SplitCommand(std::wstring& file, std::wstring& args) {
    file = Trimmed(file);
    if (args.empty() && !PathFileExistsW(file.c_str())) {
        PCWSTR rest = PathGetArgsW(file.c_str());
        if (*rest) {
            args = rest;
            file = Trimmed(file.substr(0, rest - file.c_str()));
        }
    }
    if (file.size() >= 2 && file.front() == L'"' && file.back() == L'"')
        file = file.substr(1, file.size() - 2);
}

std::wstring WebsiteHost(std::wstring const& url) {
    size_t scheme = url.find(L"://");
    size_t start = scheme == std::wstring::npos ? 0 : scheme + 3;
    size_t end = url.find_first_of(L"/?#:", start);
    std::wstring host = url.substr(start, end == std::wstring::npos
                                              ? std::wstring::npos
                                              : end - start);
    if (_wcsnicmp(host.c_str(), L"www.", 4) == 0)
        host = host.substr(4);
    return host.empty() ? url : host;
}

std::wstring HomeItemName(HomeItem const& item) {
    if (!item.label.empty())
        return item.label;
    switch (item.kind) {
        case HomeKind::Website:
            return WebsiteHost(item.target);
        case HomeKind::Command: {
            std::wstring file = ExpandEnv(item.target);
            std::wstring args;
            SplitCommand(file, args);
            std::wstring name = PathFindFileNameW(file.c_str());
            size_t dot = name.rfind(L'.');
            if (dot != std::wstring::npos && dot > 0)
                name.resize(dot);
            return name.empty() ? L"Command" : name;
        }
        default:
            return HomeDisplayName(ExpandEnv(item.target));
    }
}

// The key of an item's cached icon.
std::wstring HomeIconKey(HomeItem const& item) {
    return std::to_wstring(static_cast<int>(item.kind)) + L"|" + item.target +
           L"|" + item.icon;
}

// The glyph of an item's "glyph:E8B7" icon (or "glyph:" + the character).
std::wstring HomeGlyph(HomeItem const& item) {
    if (_wcsnicmp(item.icon.c_str(), L"glyph:", 6) != 0)
        return {};
    std::wstring value = Trimmed(item.icon.substr(6));
    if (value.size() >= 2 && value.size() <= 5) {
        WCHAR* end = nullptr;
        unsigned long code = wcstoul(value.c_str(), &end, 16);
        if (end && !*end && code > 0 && code <= 0xFFFF)
            return std::wstring(1, static_cast<WCHAR>(code));
    }
    return value;
}

PCWSTR DefaultHomeGlyph(HomeKind kind) {
    switch (kind) {
        case HomeKind::Folder:
            return L"\uE8B7";
        case HomeKind::Command:
            return L"\uE756";
        case HomeKind::Website:
            return L"\uE774";
        default:
            return L"\uE7C3";
    }
}

void SyncHome(WindowState* s) {
    auto items = GetHomeItems();
    // The selection follows the items, also when they were reordered.
    std::set<UINT> selected;
    for (int index : s->homeSelection) {
        if (index >= 0 && index < (int)s->home.size())
            selected.insert(s->home[index].item.id);
    }
    std::vector<HomeEntry> home;
    std::set<std::wstring> keys;
    for (auto& item : items) {
        HomeEntry entry;
        entry.name = HomeItemName(item);
        keys.insert(HomeIconKey(item));
        entry.item = std::move(item);
        home.push_back(std::move(entry));
    }
    for (auto it = s->homeBitmaps.begin(); it != s->homeBitmaps.end();) {
        if (!keys.count(it->first))
            it = s->homeBitmaps.erase(it);
        else
            ++it;
    }
    s->home = std::move(home);
    s->homeSelection.clear();
    for (int i = 0; i < (int)s->home.size(); i++) {
        if (selected.count(s->home[i].item.id))
            s->homeSelection.insert(i);
    }
    s->homeMarquee = false;
    s->homeDragging = false;
    InvalidateRect(s->overlay, nullptr, FALSE);
}

void AddToShelf(std::vector<std::wstring> const& paths) {
    {
        std::lock_guard<std::mutex> lock(g_shelfMutex);
        for (auto const& path : paths) {
            bool exists = false;
            for (auto const& existing : g_shelf) {
                if (_wcsicmp(existing.c_str(), path.c_str()) == 0) {
                    exists = true;
                    break;
                }
            }
            if (!exists && g_shelf.size() < 200)
                g_shelf.push_back(path);
        }
    }
    PostToAllOverlays(kMsgShelfChanged);
}

void RemoveFromShelf(std::wstring const& path) {
    {
        std::lock_guard<std::mutex> lock(g_shelfMutex);
        g_shelf.erase(std::remove(g_shelf.begin(), g_shelf.end(), path),
                      g_shelf.end());
    }
    PostToAllOverlays(kMsgShelfChanged);
}

void ClearShelf() {
    {
        std::lock_guard<std::mutex> lock(g_shelfMutex);
        g_shelf.clear();
    }
    PostToAllOverlays(kMsgShelfChanged);
}

////////////////////////////////////////////////////////////////////////////////
// Pinning folders to Quick access

// Runs the folder's "Pin to Quick access" verb, the same one as in its
// context menu.
bool PinToQuickAccess(PCWSTR parsing) {
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(parsing, nullptr, &pidl, 0, nullptr)) ||
        !pidl) {
        return false;
    }
    winrt::com_ptr<IShellItem> item;
    HRESULT hr = SHCreateItemFromIDList(pidl, IID_PPV_ARGS(item.put()));
    ILFree(pidl);
    winrt::com_ptr<IContextMenu> menu;
    if (SUCCEEDED(hr)) {
        hr = item->BindToHandler(nullptr, BHID_SFUIObject,
                                 IID_PPV_ARGS(menu.put()));
    }
    if (FAILED(hr) || !menu)
        return false;

    HMENU popup = CreatePopupMenu();
    if (popup)
        menu->QueryContextMenu(popup, 0, 1, 0x7FFF, CMF_NORMAL);
    CMINVOKECOMMANDINFOEX info{sizeof(info)};
    info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_FLAG_NO_UI;
    info.lpVerb = "pintohome";
    info.lpVerbW = L"pintohome";
    info.nShow = SW_SHOWNORMAL;
    hr = menu->InvokeCommand(reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
    if (popup)
        DestroyMenu(popup);
    return SUCCEEDED(hr);
}

DWORD WINAPI PinThread(LPVOID param) {
    auto* paths = static_cast<std::vector<std::wstring>*>(param);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    for (auto const& path : *paths) {
        if (g_unloading)
            break;
        if (!PinToQuickAccess(path.c_str()))
            Wh_Log(L"Pinning %s failed", path.c_str());
    }
    if (!g_unloading)
        PostToAllOverlays(kMsgFavoritesChanged);
    if (SUCCEEDED(hr))
        CoUninitialize();
    delete paths;
    g_workerCount--;
    return 0;
}

// Pinning goes through the shell, which may take a moment, so it's done off
// the window's thread, and outside of the drag and drop loop.
void PinFolders(std::vector<std::wstring> paths) {
    if (paths.empty() || g_unloading)
        return;
    auto* param = new std::vector<std::wstring>(std::move(paths));
    g_workerCount++;
    HANDLE thread = CreateThread(nullptr, 0, PinThread, param, 0, nullptr);
    if (!thread) {
        g_workerCount--;
        delete param;
        return;
    }
    CloseHandle(thread);
}

////////////////////////////////////////////////////////////////////////////////
// Drag and drop onto the favorites, the shelf and the Home page

// {4657278A-411B-11D2-839A-00C04FD918D0}
constexpr CLSID kClsidDragDropHelper = {
    0x4657278a,
    0x411b,
    0x11d2,
    {0x83, 0x9a, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0xd0}};

struct ShelfDropTarget : public IDropTarget {
    LONG refCount = 1;
    WindowState* s;
    winrt::com_ptr<IDropTargetHelper> helper;
    bool hasFiles = false;
    // Folders of the dragged items that can be added to the favorites.
    std::vector<std::wstring> folders;

    enum Zone { kNone, kFavorites, kShelf, kHome, kHomeButton };

    explicit ShelfDropTarget(WindowState* state) : s(state) {
        CoCreateInstance(kClsidDragDropHelper, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(helper.put()));
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppv) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *ppv = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&refCount);
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG count = InterlockedDecrement(&refCount);
        if (count == 0)
            delete this;
        return count;
    }

    static bool InRect(D2D1_RECT_F const& r, float x, float y) {
        return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
    }

    Zone ZoneAt(POINTL pt) {
        if (!s || (!hasFiles && folders.empty()))
            return kNone;
        POINT p{pt.x, pt.y};
        ScreenToClient(s->overlay, &p);
        float x = PxToDip(s, p.x);
        float y = PxToDip(s, p.y);
        if (s->homeOpen && InRect(s->homeZone, x, y))
            return hasFiles ? kHome : kNone;
        if (g_settings.showHome && InRect(s->homeButtonZone, x, y))
            return hasFiles ? kHomeButton : kNone;
        if (g_settings.showFavorites && InRect(s->favoritesZone, x, y))
            return folders.empty() ? kNone : kFavorites;
        if (g_settings.showShelf && InRect(s->shelfZone, x, y))
            return hasFiles ? kShelf : kNone;
        return kNone;
    }

    // Folders, libraries and the like, but not zip files, which are folders
    // too. Those already pinned are left out.
    void CollectFolders(IDataObject* data) {
        folders.clear();
        winrt::com_ptr<IShellItemArray> items;
        if (!s || !data ||
            FAILED(SHCreateShellItemArrayFromDataObject(
                data, IID_PPV_ARGS(items.put())))) {
            return;
        }
        DWORD count = 0;
        items->GetCount(&count);
        for (DWORD i = 0; i < count && i < 100; i++) {
            winrt::com_ptr<IShellItem> item;
            if (FAILED(items->GetItemAt(i, item.put())))
                continue;
            SFGAOF attributes = 0;
            item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM, &attributes);
            if (!(attributes & SFGAO_FOLDER) || (attributes & SFGAO_STREAM))
                continue;
            PWSTR name = nullptr;
            if (FAILED(item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,
                                            &name)) ||
                !name) {
                continue;
            }
            std::wstring parsing = name;
            CoTaskMemFree(name);
            auto same = [&](std::wstring const& other) {
                return _wcsicmp(other.c_str(), parsing.c_str()) == 0;
            };
            bool known =
                std::any_of(folders.begin(), folders.end(), same) ||
                std::any_of(s->favorites.begin(), s->favorites.end(),
                            [&](SideItem const& f) { return same(f.parsing); });
            if (!known)
                folders.push_back(std::move(parsing));
        }
    }

    DWORD Effect(POINTL pt) {
        switch (ZoneAt(pt)) {
            case kHome:
            case kHomeButton:
            case kFavorites:
                return DROPEFFECT_LINK;
            case kShelf:
                return DROPEFFECT_COPY;
            default:
                return DROPEFFECT_NONE;
        }
    }

    void SetHover(Zone zone) {
        if (!s)
            return;
        bool shelf = zone == kShelf;
        bool favorites = zone == kFavorites;
        bool homeButton = zone == kHomeButton;
        if (s->dropHover != shelf || s->favoritesDropHover != favorites ||
            s->homeButtonDropHover != homeButton) {
            s->dropHover = shelf;
            s->favoritesDropHover = favorites;
            s->homeButtonDropHover = homeButton;
            InvalidateRect(s->overlay, nullptr, FALSE);
        }
    }

    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data,
                                        DWORD,
                                        POINTL pt,
                                        DWORD* effect) override {
        FORMATETC format{CF_HDROP, nullptr, DVASPECT_CONTENT, -1,
                         TYMED_HGLOBAL};
        hasFiles = data && data->QueryGetData(&format) == S_OK;
        if (g_settings.showFavorites)
            CollectFolders(data);
        else
            folders.clear();
        *effect = Effect(pt);
        SetHover(ZoneAt(pt));
        if (helper && s) {
            POINT p{pt.x, pt.y};
            helper->DragEnter(s->overlay, data, &p, *effect);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE DragOver(DWORD,
                                       POINTL pt,
                                       DWORD* effect) override {
        *effect = Effect(pt);
        SetHover(ZoneAt(pt));
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragOver(&p, *effect);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE DragLeave() override {
        SetHover(kNone);
        folders.clear();
        if (helper)
            helper->DragLeave();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data,
                                   DWORD,
                                   POINTL pt,
                                   DWORD* effect) override {
        Zone zone = ZoneAt(pt);
        *effect = Effect(pt);
        SetHover(kNone);
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->Drop(data, &p, *effect);
        }
        if (zone == kFavorites) {
            PinFolders(std::move(folders));
            folders.clear();
            return S_OK;
        }
        folders.clear();
        if (zone == kNone || !data)
            return S_OK;

        FORMATETC format{CF_HDROP, nullptr, DVASPECT_CONTENT, -1,
                         TYMED_HGLOBAL};
        STGMEDIUM medium{};
        if (FAILED(data->GetData(&format, &medium)))
            return S_OK;
        std::vector<std::wstring> paths;
        HDROP drop = static_cast<HDROP>(medium.hGlobal);
        UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
        for (UINT i = 0; i < count; i++) {
            UINT length = DragQueryFileW(drop, i, nullptr, 0);
            std::wstring path(length, L'\0');
            DragQueryFileW(drop, i, path.data(), length + 1);
            if (!path.empty())
                paths.push_back(std::move(path));
        }
        ReleaseStgMedium(&medium);

        if (zone == kHome || zone == kHomeButton) {
            AddHomeItems(paths);
        } else {
            if (s)
                s->shelfExpanded = true;
            AddToShelf(paths);
        }
        return S_OK;
    }
};

void DragShelfItem(WindowState* s, std::wstring const& path) {
    PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(path.c_str());
    if (!pidl)
        return;
    PIDLIST_ABSOLUTE parent = ILClone(pidl);
    if (parent && ILRemoveLastID(parent)) {
        PCUITEMID_CHILD child = ILFindLastID(pidl);
        winrt::com_ptr<IDataObject> data;
        if (SUCCEEDED(SHCreateDataObject(parent, 1, &child, nullptr,
                                         IID_PPV_ARGS(data.put())))) {
            DWORD effect = DROPEFFECT_NONE;
            SHDoDragDrop(s->overlay, data.get(), nullptr,
                         DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK,
                         &effect);
            if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES)
                RemoveFromShelf(path);
        }
    }
    if (parent)
        ILFree(parent);
    ILFree(pidl);
}

////////////////////////////////////////////////////////////////////////////////
// Navigation buttons in the sidebar

bool NavButtonsInSidebar(WindowState* s) {
    return g_settings.navButtonsInSidebar && s->headerApplied;
}

// The enabled state of File Explorer's own (hidden) buttons.
void UpdateNavEnabled(WindowState* s) {
    if (!NavButtonsInSidebar(s))
        return;
    bool changed = false;
    for (int i = 0; i < 4; i++) {
        bool enabled = true;
        try {
            auto object = s->navButtons[i].get();
            if (auto control =
                    object ? object.try_as<muxc::Control>() : nullptr) {
                enabled = control.IsEnabled();
            }
        } catch (...) {
        }
        if (enabled != s->navEnabled[i]) {
            s->navEnabled[i] = enabled;
            changed = true;
        }
    }
    if (changed)
        InvalidateRect(s->overlay, nullptr, FALSE);
}

void CloseHome(WindowState* s);

void RunNavCommand(WindowState* s, int command) {
    if (command < 0 || command > 3 || !s->navEnabled[command])
        return;
    auto browser = GetShellBrowser(s);
    if (!browser)
        return;
    switch (command) {
        case 0:
            browser->BrowseObject(nullptr, SBSP_NAVIGATEBACK);
            break;
        case 1:
            browser->BrowseObject(nullptr, SBSP_NAVIGATEFORWARD);
            break;
        case 2:
            browser->BrowseObject(nullptr, SBSP_PARENT | SBSP_SAMEBROWSER);
            break;
        case 3: {
            winrt::com_ptr<IShellView> view;
            if (SUCCEEDED(browser->QueryActiveShellView(view.put())) && view)
                view->Refresh();
            return;
        }
    }
    CloseHome(s);
}

PCWSTR const kNavGlyphs[] = {L"\uE72B", L"\uE72A", L"\uE74A", L"\uE72C"};
PCWSTR const kNavTooltips[] = {L"Back (Alt+Left)", L"Forward (Alt+Right)",
                               L"Up (Alt+Up)", L"Refresh (F5)"};

////////////////////////////////////////////////////////////////////////////////
// Painting

winrt::com_ptr<ID2D1Bitmap> CreateBitmapFromPixels(ID2D1RenderTarget* rt,
                                                   DWORD* pixels,
                                                   int width,
                                                   int height) {
    // Images without an alpha channel leave it empty.
    bool hasAlpha = false;
    for (int i = 0; i < width * height; i++) {
        if (pixels[i] & 0xFF000000) {
            hasAlpha = true;
            break;
        }
    }
    if (!hasAlpha) {
        for (int i = 0; i < width * height; i++)
            pixels[i] |= 0xFF000000;
    }

    // Some images (shell thumbnails and icons from the image factory) have a
    // straight alpha channel, recognizable by colors brighter than their
    // alpha. Direct2D takes premultiplied alpha.
    bool straight = false;
    for (int i = 0; i < width * height && !straight; i++) {
        DWORD pixel = pixels[i];
        BYTE a = pixel >> 24;
        straight = ((pixel >> 16) & 0xFF) > a || ((pixel >> 8) & 0xFF) > a ||
                   (pixel & 0xFF) > a;
    }
    if (straight) {
        for (int i = 0; i < width * height; i++) {
            DWORD pixel = pixels[i];
            DWORD a = pixel >> 24;
            DWORD r = ((pixel >> 16) & 0xFF) * a / 255;
            DWORD g = ((pixel >> 8) & 0xFF) * a / 255;
            DWORD b = (pixel & 0xFF) * a / 255;
            pixels[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }

    winrt::com_ptr<ID2D1Bitmap> bitmap;
    rt->CreateBitmap(
        D2D1::SizeU(width, height), pixels, width * 4,
        D2D1::BitmapProperties(D2D1::PixelFormat(
            DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
        bitmap.put());
    return bitmap;
}

ID2D1Bitmap* GetIconBitmap(WindowState* s, HICON icon) {
    if (!icon || !s->rt)
        return nullptr;
    auto it = s->bitmaps.find(icon);
    if (it != s->bitmaps.end())
        return it->second.get();

    ICONINFO info{};
    if (!GetIconInfo(icon, &info))
        return nullptr;
    BITMAP bm{};
    int width = 32;
    int height = 32;
    if (info.hbmColor && GetObjectW(info.hbmColor, sizeof(bm), &bm)) {
        width = bm.bmWidth;
        height = bm.bmHeight;
    } else if (info.hbmMask && GetObjectW(info.hbmMask, sizeof(bm), &bm)) {
        width = bm.bmWidth;
        height = bm.bmHeight / 2;
    }
    if (info.hbmColor)
        DeleteObject(info.hbmColor);
    if (info.hbmMask)
        DeleteObject(info.hbmMask);
    if (width <= 0 || height <= 0 || width > 256 || height > 256)
        return nullptr;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib)
            DeleteObject(dib);
        return nullptr;
    }
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, dib);
    DrawIconEx(dc, 0, 0, icon, width, height, 0, nullptr, DI_NORMAL);
    GdiFlush();

    auto bitmap = CreateBitmapFromPixels(s->rt.get(),
                                         static_cast<DWORD*>(bits), width,
                                         height);
    SelectObject(dc, old);
    DeleteDC(dc);
    DeleteObject(dib);
    if (!bitmap)
        return nullptr;
    s->bitmaps[icon] = bitmap;
    return bitmap.get();
}

////////////////////////////////////////////////////////////////////////////////
// Website favicons, downloaded from the site itself and cached on disk

constexpr UINT kMsgFaviconReady = WM_APP + 6;

std::mutex g_faviconMutex;
std::set<std::wstring> g_faviconRequested;  // Hosts fetched or being fetched.

// The website whose favicon is an item's icon: "favicon:<link>" (for any
// item), or just "favicon" for a website item's own link.
std::wstring FaviconUrl(HomeItem const& item) {
    std::wstring icon = Trimmed(item.icon);
    std::wstring url;
    if (_wcsnicmp(icon.c_str(), L"favicon:", 8) == 0)
        url = Trimmed(icon.substr(8));
    else if (_wcsicmp(icon.c_str(), L"favicon") == 0 &&
             item.kind == HomeKind::Website)
        url = Trimmed(item.target);
    if (url.empty() || url == L"https://" || url == L"http://")
        return {};
    if (url.find(L"://") == std::wstring::npos)
        url = L"https://" + url;
    return url;
}

bool IsFaviconIcon(HomeItem const& item) {
    return !FaviconUrl(item).empty();
}

// A bare "favicon" of a website spelled out with its link, so that the icon
// field shows which site it is.
std::wstring ExpandFaviconIcon(std::wstring const& icon,
                               HomeKind kind,
                               std::wstring const& target) {
    if (kind == HomeKind::Website && !Trimmed(target).empty() &&
        _wcsicmp(Trimmed(icon).c_str(), L"favicon") == 0) {
        return L"favicon:" + Trimmed(target);
    }
    return icon;
}

// The icon field's text for the "Website favicon" choice: the website's own
// link, or "favicon:https://" to complete.
std::wstring FaviconChoice(HomeKind kind, std::wstring target) {
    target = Trimmed(target);
    if (kind == HomeKind::Website && !target.empty()) {
        if (target.find(L':') == std::wstring::npos)
            target = L"https://" + target;
        return L"favicon:" + target;
    }
    return L"favicon:https://";
}

// A file name safe form of a host.
std::wstring SafeFileName(std::wstring const& host) {
    std::wstring name;
    for (WCHAR c : host) {
        bool ok = (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
                  (c >= L'0' && c <= L'9') || c == L'.' || c == L'-';
        name += ok ? c : L'_';
    }
    return name.empty() ? L"_" : name;
}

std::wstring FaviconCachePath(std::wstring const& host) {
    return ExpandEnv(L"%LOCALAPPDATA%\\ExplorerNewLook\\Favicons\\") +
           SafeFileName(host) + L".img";
}

// The value of attribute `name` in a lowercased HTML tag.
std::wstring TagAttribute(std::wstring const& tag,
                          std::wstring const& original,
                          PCWSTR name) {
    std::wstring key = std::wstring(L" ") + name + L"=";
    size_t pos = tag.find(key);
    if (pos == std::wstring::npos) {
        key[0] = L'\t';
        pos = tag.find(key);
        if (pos == std::wstring::npos)
            return {};
    }
    pos += key.size();
    if (pos >= tag.size())
        return {};
    size_t end;
    if (tag[pos] == L'"' || tag[pos] == L'\'') {
        WCHAR quote = tag[pos++];
        end = tag.find(quote, pos);
    } else {
        end = tag.find_first_of(L" \t>", pos);
    }
    if (end == std::wstring::npos)
        end = tag.size();
    return original.substr(pos, end - pos);
}

// The best icon a page links to: an apple-touch-icon, else the largest
// "icon", skipping SVG (which WIC can't decode).
std::wstring FindIconLink(std::wstring const& html) {
    std::wstring lower = html;
    std::transform(lower.begin(), lower.end(), lower.begin(), towlower);
    std::wstring best;
    int bestScore = 0;
    size_t pos = 0;
    while ((pos = lower.find(L"<link", pos)) != std::wstring::npos) {
        size_t end = lower.find(L'>', pos);
        if (end == std::wstring::npos)
            break;
        std::wstring tag = lower.substr(pos, end - pos);
        std::wstring original = html.substr(pos, end - pos);
        pos = end;
        std::wstring rel = TagAttribute(tag, tag, L"rel");
        std::wstring href = TagAttribute(tag, original, L"href");
        if (rel.find(L"icon") == std::wstring::npos || href.empty() ||
            rel.find(L"mask-icon") != std::wstring::npos ||
            TagAttribute(tag, tag, L"type").find(L"svg") !=
                std::wstring::npos) {
            continue;
        }
        std::wstring lowerHref = TagAttribute(tag, tag, L"href");
        if (lowerHref.find(L".svg") != std::wstring::npos)
            continue;
        int score = 1;
        if (rel.find(L"apple-touch-icon") != std::wstring::npos) {
            score = 180;
        } else {
            int size = _wtoi(TagAttribute(tag, tag, L"sizes").c_str());
            score = std::max(score, std::min(size, 256));
        }
        if (score > bestScore) {
            bestScore = score;
            best = href;
        }
    }
    // Entities in the URL.
    size_t amp;
    while ((amp = best.find(L"&amp;")) != std::wstring::npos)
        best.replace(amp, 5, L"&");
    return best;
}

std::wstring DownloadText(std::wstring const& url, size_t limit) {
    winrt::com_ptr<IStream> stream;
    if (FAILED(URLOpenBlockingStreamW(nullptr, url.c_str(), stream.put(), 0,
                                      nullptr))) {
        return {};
    }
    std::string bytes;
    char buffer[16384];
    ULONG read = 0;
    while (bytes.size() < limit &&
           SUCCEEDED(stream->Read(buffer, sizeof(buffer), &read)) && read) {
        bytes.append(buffer, read);
    }
    // Only the ASCII markup matters.
    std::wstring text(bytes.size(), L'\0');
    for (size_t i = 0; i < bytes.size(); i++)
        text[i] = static_cast<unsigned char>(bytes[i]);
    return text;
}

bool IsDecodableImage(std::wstring const& path) {
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    return SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                      CLSCTX_INPROC_SERVER,
                                      IID_PPV_ARGS(factory.put()))) &&
           SUCCEEDED(factory->CreateDecoderFromFilename(
               path.c_str(), nullptr, GENERIC_READ,
               WICDecodeMetadataCacheOnDemand, decoder.put()));
}

struct FaviconJob {
    std::wstring url;
    std::wstring host;
};

DWORD WINAPI FaviconThread(LPVOID param) {
    auto* job = static_cast<FaviconJob*>(param);
    HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    std::wstring target = FaviconCachePath(job->host);
    std::wstring folder = target.substr(0, target.rfind(L'\\'));
    SHCreateDirectoryExW(nullptr, folder.c_str(), nullptr);
    std::wstring temp = target + L".part";

    std::vector<std::wstring> candidates;
    std::wstring link = FindIconLink(DownloadText(job->url, 512 * 1024));
    if (!link.empty()) {
        WCHAR combined[2084];
        DWORD length = ARRAYSIZE(combined);
        if (SUCCEEDED(UrlCombineW(job->url.c_str(), link.c_str(), combined,
                                  &length, 0))) {
            candidates.push_back(combined);
        }
    }
    {
        WCHAR combined[2084];
        DWORD length = ARRAYSIZE(combined);
        if (SUCCEEDED(UrlCombineW(job->url.c_str(), L"/favicon.ico", combined,
                                  &length, 0))) {
            candidates.push_back(combined);
        }
    }
    bool found = false;
    for (auto const& url : candidates) {
        DeleteFileW(temp.c_str());
        if (SUCCEEDED(URLDownloadToFileW(nullptr, url.c_str(), temp.c_str(),
                                         0, nullptr)) &&
            IsDecodableImage(temp)) {
            found = MoveFileExW(temp.c_str(), target.c_str(),
                                MOVEFILE_REPLACE_EXISTING);
            if (found)
                break;
        }
    }
    DeleteFileW(temp.c_str());
    Wh_Log(L"Favicon for %s: %s", job->host.c_str(),
           found ? L"saved" : L"not found");
    if (found)
        PostToAllOverlays(kMsgFaviconReady);

    if (SUCCEEDED(init))
        CoUninitialize();
    delete job;
    g_workerCount--;
    return 0;
}

// The cached favicon of a website item; starts downloading it (once per
// process) when there's none, and returns "" until it's there.
std::wstring GetFaviconPath(HomeItem const& item, bool refresh = false) {
    std::wstring url = FaviconUrl(item);
    std::wstring host = WebsiteHost(url);
    std::wstring path = FaviconCachePath(host);
    if (!refresh && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES)
        return path;
    {
        std::lock_guard<std::mutex> lock(g_faviconMutex);
        if (!refresh && !g_faviconRequested.insert(host).second)
            return {};
        g_faviconRequested.insert(host);
    }
    auto* job = new FaviconJob{url, host};
    g_workerCount++;
    HANDLE thread = CreateThread(nullptr, 0, FaviconThread, job, 0, nullptr);
    if (!thread) {
        g_workerCount--;
        delete job;
        return {};
    }
    CloseHandle(thread);
    return {};
}

winrt::com_ptr<ID2D1Bitmap> CreateBitmapFromIcon(ID2D1RenderTarget* rt,
                                                 HICON icon) {
    ICONINFO info{};
    if (!icon || !GetIconInfo(icon, &info))
        return nullptr;
    BITMAP bm{};
    int width = 32;
    int height = 32;
    if (info.hbmColor && GetObjectW(info.hbmColor, sizeof(bm), &bm)) {
        width = bm.bmWidth;
        height = bm.bmHeight;
    } else if (info.hbmMask && GetObjectW(info.hbmMask, sizeof(bm), &bm)) {
        width = bm.bmWidth;
        height = bm.bmHeight / 2;
    }
    if (info.hbmColor)
        DeleteObject(info.hbmColor);
    if (info.hbmMask)
        DeleteObject(info.hbmMask);
    if (width <= 0 || height <= 0 || width > 256 || height > 256)
        return nullptr;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib)
            DeleteObject(dib);
        return nullptr;
    }
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, dib);
    DrawIconEx(dc, 0, 0, icon, width, height, 0, nullptr, DI_NORMAL);
    GdiFlush();
    auto bitmap = CreateBitmapFromPixels(rt, static_cast<DWORD*>(bits), width,
                                         height);
    SelectObject(dc, old);
    DeleteDC(dc);
    DeleteObject(dib);
    return bitmap;
}

// An image of a shell item from its image factory, `size` pixels large.
winrt::com_ptr<ID2D1Bitmap> CreateImageFactoryBitmap(
    ID2D1RenderTarget* rt,
    IShellItemImageFactory* factory,
    int size,
    SIIGBF flags) {
    winrt::com_ptr<ID2D1Bitmap> result;
    HBITMAP hBitmap = nullptr;
    if (factory && SUCCEEDED(factory->GetImage({size, size}, flags, &hBitmap)) &&
        hBitmap) {
        BITMAP bm{};
        GetObjectW(hBitmap, sizeof(bm), &bm);
        int width = bm.bmWidth;
        int height = std::abs(bm.bmHeight);
        if (width > 0 && height > 0 && width <= 512 && height <= 512) {
            std::vector<DWORD> pixels(width * height);
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = width;
            bmi.bmiHeader.biHeight = -height;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            HDC dc = GetDC(nullptr);
            if (GetDIBits(dc, hBitmap, 0, height, pixels.data(), &bmi,
                          DIB_RGB_COLORS)) {
                result =
                    CreateBitmapFromPixels(rt, pixels.data(), width, height);
            }
            ReleaseDC(nullptr, dc);
        }
        DeleteObject(hBitmap);
    }
    return result;
}

// The shell's icon of a path, `size` pixels large.
winrt::com_ptr<ID2D1Bitmap> CreateShellItemBitmap(ID2D1RenderTarget* rt,
                                                  std::wstring const& path,
                                                  int size) {
    winrt::com_ptr<IShellItemImageFactory> factory;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           IID_PPV_ARGS(factory.put())))) {
        return nullptr;
    }
    return CreateImageFactoryBitmap(rt, factory.get(), size,
                                    SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK);
}

// An image file, scaled down to fit `size` pixels.
winrt::com_ptr<ID2D1Bitmap> CreateImageBitmap(ID2D1RenderTarget* rt,
                                              std::wstring const& path,
                                              int size) {
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put()))) ||
        FAILED(factory->CreateDecoderFromFilename(
            path.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnDemand, decoder.put()))) {
        return nullptr;
    }
    // The largest frame: an .ico holds several sizes.
    UINT frames = 0;
    decoder->GetFrameCount(&frames);
    UINT bestArea = 0;
    for (UINT i = 0; i < frames && i < 32; i++) {
        winrt::com_ptr<IWICBitmapFrameDecode> candidate;
        UINT w = 0, h = 0;
        if (SUCCEEDED(decoder->GetFrame(i, candidate.put())) &&
            SUCCEEDED(candidate->GetSize(&w, &h)) && w * h > bestArea) {
            bestArea = w * h;
            frame = candidate;
        }
    }
    if (!frame)
        return nullptr;
    UINT width = 0;
    UINT height = 0;
    if (FAILED(frame->GetSize(&width, &height)) || !width || !height)
        return nullptr;
    winrt::com_ptr<IWICBitmapSource> source = frame;
    double scale = std::min(1.0, static_cast<double>(size) /
                                     std::max(width, height));
    if (scale < 1) {
        winrt::com_ptr<IWICBitmapScaler> scaler;
        if (FAILED(factory->CreateBitmapScaler(scaler.put())) ||
            FAILED(scaler->Initialize(
                frame.get(),
                std::max(1u, static_cast<UINT>(std::lround(width * scale))),
                std::max(1u, static_cast<UINT>(std::lround(height * scale))),
                WICBitmapInterpolationModeFant))) {
            return nullptr;
        }
        source = scaler;
    }
    winrt::com_ptr<IWICFormatConverter> converter;
    if (FAILED(factory->CreateFormatConverter(converter.put())) ||
        FAILED(converter->Initialize(source.get(),
                                     GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeMedianCut))) {
        return nullptr;
    }
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    rt->CreateBitmapFromWicBitmap(converter.get(), nullptr, bitmap.put());
    return bitmap;
}

// A custom icon: "file,index" (an exe, dll or ico), an image, or any other
// file (its own icon).
winrt::com_ptr<ID2D1Bitmap> CreateCustomIconBitmap(ID2D1RenderTarget* rt,
                                                   std::wstring const& spec,
                                                   int size) {
    std::wstring path = Trimmed(ExpandEnv(spec));
    int index = 0;
    bool hasIndex = false;
    size_t comma = path.rfind(L',');
    if (comma != std::wstring::npos) {
        std::wstring tail = Trimmed(path.substr(comma + 1));
        WCHAR* end = nullptr;
        long value = wcstol(tail.c_str(), &end, 10);
        if (!tail.empty() && end && !*end) {
            index = static_cast<int>(value);
            hasIndex = true;
            path = Trimmed(path.substr(0, comma));
        }
    }
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"')
        path = path.substr(1, path.size() - 2);

    PCWSTR extension = PathFindExtensionW(path.c_str());
    if (!hasIndex) {
        for (PCWSTR image : {L".png", L".jpg", L".jpeg", L".bmp", L".gif",
                             L".tif", L".tiff", L".webp", L".jxr"}) {
            if (_wcsicmp(extension, image) == 0) {
                if (auto bitmap = CreateImageBitmap(rt, path, size))
                    return bitmap;
                break;
            }
        }
    }
    HICON icon = nullptr;
    UINT count = PrivateExtractIconsW(path.c_str(), index, size, size, &icon,
                                      nullptr, 1, 0);
    if (count && count != 0xFFFFFFFF && icon) {
        auto bitmap = CreateBitmapFromIcon(rt, icon);
        DestroyIcon(icon);
        if (bitmap)
            return bitmap;
    }
    return CreateShellItemBitmap(rt, path, size);
}

// A Home page item's icon, or null for a glyph.
winrt::com_ptr<ID2D1Bitmap> CreateHomeBitmap(ID2D1RenderTarget* rt,
                                             HomeItem const& item,
                                             int size) {
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    if (!HomeGlyph(item).empty()) {
        // Drawn as text.
    } else if (IsFaviconIcon(item)) {
        std::wstring path = GetFaviconPath(item);
        if (!path.empty())
            bitmap = CreateImageBitmap(rt, path, size);
    } else if (!item.icon.empty()) {
        bitmap = CreateCustomIconBitmap(rt, item.icon, size);
    } else if (item.kind == HomeKind::Command) {
        std::wstring file = ExpandEnv(item.target);
        std::wstring args;
        SplitCommand(file, args);
        WCHAR found[MAX_PATH];
        if (SearchPathW(nullptr, file.c_str(), L".exe", ARRAYSIZE(found),
                        found, nullptr)) {
            bitmap = CreateShellItemBitmap(rt, found, size);
        }
    } else if (item.kind != HomeKind::Website) {
        bitmap = CreateShellItemBitmap(rt, ExpandEnv(item.target), size);
    }
    return bitmap;
}

// A large icon for a Home page item, or null for a glyph.
ID2D1Bitmap* GetHomeBitmap(WindowState* s, HomeItem const& item, int size) {
    if (!s->rt)
        return nullptr;
    std::wstring key = HomeIconKey(item);
    auto it = s->homeBitmaps.find(key);
    if (it != s->homeBitmaps.end())
        return it->second.get();
    // Remember failures too, so that they aren't retried on every paint.
    winrt::com_ptr<ID2D1Bitmap> bitmap = CreateHomeBitmap(s->rt.get(), item, size);
    auto& slot = s->homeBitmaps[key];
    slot = std::move(bitmap);
    return slot.get();
}

struct Painter {
    WindowState* s;
    ID2D1RenderTarget* rt;
    ID2D1SolidColorBrush* brush;
    Palette palette;

    void Fill(D2D1_RECT_F r, D2D1_COLOR_F color, float radius) {
        brush->SetColor(color);
        if (radius > 0)
            rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius),
                                     brush);
        else
            rt->FillRectangle(r, brush);
    }

    void Stroke(D2D1_RECT_F r, D2D1_COLOR_F color, float radius) {
        brush->SetColor(color);
        D2D1_RECT_F inner{r.left + 0.5f, r.top + 0.5f, r.right - 0.5f,
                          r.bottom - 0.5f};
        rt->DrawRoundedRectangle(D2D1::RoundedRect(inner, radius, radius),
                                 brush, 1.0f);
    }

    void Text(PCWSTR text,
              IDWriteTextFormat* format,
              D2D1_RECT_F r,
              D2D1_COLOR_F color) {
        if (!text || !*text || r.right <= r.left)
            return;
        brush->SetColor(color);
        rt->DrawText(text, static_cast<UINT32>(wcslen(text)), format, r, brush,
                     D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }

    void Bitmap(ID2D1Bitmap* bitmap, D2D1_RECT_F r, float opacity = 1.0f) {
        if (bitmap) {
            rt->DrawBitmap(bitmap, r, opacity,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
    }

    // Draws a bitmap centered in `r`, keeping its aspect ratio.
    void BitmapFit(ID2D1Bitmap* bitmap, D2D1_RECT_F r, float opacity = 1.0f) {
        if (!bitmap)
            return;
        D2D1_SIZE_U size = bitmap->GetPixelSize();
        if (!size.width || !size.height)
            return;
        float w = r.right - r.left;
        float h = r.bottom - r.top;
        float scale = std::min(w / size.width, h / size.height);
        float bw = size.width * scale;
        float bh = size.height * scale;
        float x = r.left + (w - bw) / 2;
        float y = r.top + (h - bh) / 2;
        Bitmap(bitmap, {x, y, x + bw, y + bh}, opacity);
    }

    void Icon(HICON icon, D2D1_RECT_F r) { Bitmap(GetIconBitmap(s, icon), r); }

    // Draws what's painted until PopOpacity() with the given opacity.
    void PushOpacity(float opacity) {
        rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                            D2D1::IdentityMatrix(), opacity),
                      nullptr);
    }
    void PopOpacity() { rt->PopLayer(); }

    // Hover, pressed and current-location backgrounds.
    void ItemBackground(int hitIndex,
                        D2D1_RECT_F r,
                        bool current,
                        float radius) {
        if (current) {
            Fill(r, palette.selectedFill, radius);
            Stroke(r, palette.selectedBorder, radius);
        } else if (hitIndex >= 0 && hitIndex == s->pressed &&
                   hitIndex == s->hover) {
            Fill(r, palette.pressed, radius);
        } else if (hitIndex >= 0 && hitIndex == s->hover) {
            Fill(r, palette.hover, radius);
        }
    }

    int AddHit(D2D1_RECT_F r, HitKind kind, int index) {
        s->hits.push_back({r, kind, index});
        return static_cast<int>(s->hits.size()) - 1;
    }
};

bool IsCurrent(WindowState* s, std::wstring const& parsing) {
    return !s->homeOpen && !parsing.empty() && !s->currentParsing.empty() &&
           _wcsicmp(parsing.c_str(), s->currentParsing.c_str()) == 0;
}

// The sidebar button's icon matches the caption buttons' glyphs (minimize,
// maximize, close): a 1 DIP stroke and the same gray, a bit larger.
constexpr float kToggleIconW = 14;
constexpr float kToggleIconH = 12;
constexpr float kToggleIconRadius = 1.5f;

// Font glyphs are hinted and look heavier than a 1 DIP border at the same
// color, so the outline is drawn close to full strength to match them.
float ToggleIconAlpha() {
    return 0.9f;
}

// The sidebar button's glyph: DockLeft from Segoe Fluent Icons, a window
// outline with a full-height sidebar line.
constexpr PCWSTR kToggleGlyph = L"";
constexpr float kToggleGlyphSize = 16;

void PaintToggle(Painter& p, D2D1_RECT_F r) {
    int hit = p.AddHit(r, kHitToggle, 0);
    p.ItemBackground(hit, r, false, 6);
    D2D1_COLOR_F color = ColorF(g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0),
                                ToggleIconAlpha());
    p.Text(kToggleGlyph, g_text.icon16.get(), r, color);
}

// Back, forward, up and refresh, right-aligned to `right`. Returns the left
// edge of the first button.
float PaintNavButtonsRow(Painter& p,
                         float right,
                         float top,
                         float height,
                         float width = 28) {
    float left = right - 4 * width;
    for (int i = 0; i < 4; i++) {
        D2D1_RECT_F r{left + i * width, top, left + (i + 1) * width,
                      top + height};
        bool enabled = p.s->navEnabled[i];
        int hit = enabled ? p.AddHit(r, kHitNav, i) : -1;
        p.ItemBackground(hit, r, false, 6);
        D2D1_COLOR_F color = p.palette.text;
        if (!enabled)
            color.a *= 0.35f;
        p.Text(kNavGlyphs[i], g_text.icon14.get(), r, color);
    }
    return left;
}

// Records the sidebar's Home button as a drop zone (files dropped on it are
// added to the Home page) and highlights it while files are dragged over it.
// `top` is where the scrolled part of the sidebar starts.
void PaintHomeButtonDrop(Painter& p, D2D1_RECT_F r, float radius, float top) {
    WindowState* s = p.s;
    D2D1_RECT_F zone = r;
    zone.top = std::max(zone.top, top);
    s->homeButtonZone = zone.bottom > zone.top ? zone : D2D1_RECT_F{};
    if (s->homeButtonDropHover) {
        p.Fill(r, p.palette.dropFill, radius);
        p.Stroke(r, p.palette.dropBorder, radius);
    }
}

// Draws an item's glyph or icon centered in the rectangle.
void PaintItemIcon(Painter& p, SideItem const& item, D2D1_RECT_F r,
                   float size) {
    float cx = (r.left + r.right) / 2;
    float cy = (r.top + r.bottom) / 2;
    if (item.glyph && (g_settings.favoriteSpecialIcons || !item.icon)) {
        p.Text(item.glyph, g_text.icon18.get(),
               {cx - size, cy - size, cx + size, cy + size},
               ColorF(item.glyphColor));
    } else if (item.icon) {
        p.Icon(item.icon, {cx - size / 2, cy - size / 2, cx + size / 2,
                           cy + size / 2});
    } else {
        p.Text(L"\uE8B7", g_text.icon18.get(),
               {cx - size, cy - size, cx + size, cy + size},
               ColorF(0xF8C847U));
    }
}

// Hits outside the visible scroll area can't be clicked.
void ClipHits(WindowState* s, size_t first, float top, float bottom) {
    for (size_t i = first; i < s->hits.size(); i++) {
        auto& hit = s->hits[i];
        hit.rect.top = std::max(hit.rect.top, top);
        hit.rect.bottom = std::min(hit.rect.bottom, bottom);
    }
}

bool FavoriteDragged(WindowState* s, size_t index) {
    return s->favDragging && static_cast<int>(index) == s->favDragIndex;
}

// Favorites are laid out in a single column (list, rail, or a grid of one
// column), so the drop position is above or below a favorite.
bool FavoritesVertical(WindowState* s) {
    return s->collapsed || g_settings.favoritesList ||
           g_settings.favoriteColumns == 1;
}

// Where the dragged favorite goes: a bar in the gap before or after the anchor,
// among the hits from `firstHit` on.
void PaintFavoriteDropBar(Painter& p, size_t firstHit) {
    WindowState* s = p.s;
    if (!s->favDragging || s->favDropAnchor < 0)
        return;
    bool vertical = FavoritesVertical(s);
    D2D1_COLOR_F color = ColorF(SelectionColor(), 1.0f);
    for (size_t i = firstHit; i < s->hits.size(); i++) {
        auto const& hit = s->hits[i];
        if (hit.kind != kHitFavorite || hit.index != s->favDropAnchor)
            continue;
        auto const& r = hit.rect;
        if (vertical) {
            float y = s->favDropAfter ? r.bottom + 1 : r.top - 1;
            p.Fill({r.left + 4, y - 1.5f, r.right - 4, y + 1.5f}, color, 1.5f);
        } else {
            float x = s->favDropAfter ? r.right + 2 : r.left - 2;
            p.Fill({x - 1.5f, r.top + 6, x + 1.5f, r.bottom - 6}, color, 1.5f);
        }
        break;
    }
}

// The dragged favorite follows the pointer.
void PaintFavoriteDragGhost(Painter& p) {
    WindowState* s = p.s;
    if (!s->favDragging || s->favDragIndex < 0 ||
        s->favDragIndex >= (int)s->favorites.size()) {
        return;
    }
    // A translucent copy of the tile, held where it was grabbed.
    auto const& item = s->favorites[s->favDragIndex];
    D2D1_POINT_2F pt = s->favDragPoint;
    float left = pt.x - s->favGrabOffset.x;
    float top = pt.y - s->favGrabOffset.y;
    D2D1_RECT_F r{left, top, left + s->favDragSize.width,
                  top + s->favDragSize.height};
    bool grid = !s->collapsed && !g_settings.favoritesList;
    float radius = grid ? 8 : 6;
    p.PushOpacity(0.75f);
    p.Fill(r, p.palette.selectedFill, radius);
    p.Stroke(r, p.palette.selectedBorder, radius);
    if (s->collapsed) {
        PaintItemIcon(p, item, r, 18);
    } else if (g_settings.favoritesList) {
        PaintItemIcon(p, item, {r.left + 4, r.top, r.left + 28, r.bottom}, 16);
        p.Text(item.name.c_str(), g_text.label.get(),
               {r.left + 36, r.top, r.right - 8, r.bottom}, p.palette.text);
    } else if (g_settings.favoriteLabels) {
        PaintItemIcon(p, item, {r.left, r.top + 8, r.right, r.top + 30}, 18);
        p.Text(item.name.c_str(), g_text.tile.get(),
               {r.left + 4, r.top + 33, r.right - 4, r.top + 52},
               p.palette.text);
    } else {
        PaintItemIcon(p, item, r, 18);
    }
    p.PopOpacity();
}

void PaintSidebarExpanded(Painter& p, float width, float top, float bottom) {
    WindowState* s = p.s;
    const float x0 = 8;
    const float x1 = width - 8;
    const float radius = 6;
    bool toggleInSidebar = IsRectEmpty(&s->toggleRect);

    float scrollBottom = bottom - 6;
    if (g_settings.showSettings) {
        D2D1_RECT_F r{x0, bottom - 8 - 34, x1, bottom - 8};
        int hit = p.AddHit(r, kHitSettings, 0);
        p.ItemBackground(hit, r, false, radius);
        p.Text(L"\uE9E9", g_text.icon16.get(),
               {r.left + 4, r.top, r.left + 28, r.bottom}, p.palette.text);
        p.Text(L"Settings", g_text.label.get(),
               {r.left + 36, r.top, r.right - 8, r.bottom}, p.palette.text);
        scrollBottom = r.top - 4;
    }

    p.rt->PushAxisAlignedClip({0, top, width, scrollBottom},
                              D2D1_ANTIALIAS_MODE_ALIASED);
    size_t firstHit = s->hits.size();
    // Right below the Favorites label when it's part of the XAML area.
    float y = top - s->scrollY;

    // Home, with the sidebar button next to it when the tabs couldn't make
    // room for it.
    // and the navigation buttons when they're moved to the sidebar. Drawn by
    // XAML when the top of the sidebar lies over the XAML island.
    // Hidden Home: the row stays for the sidebar and navigation buttons.
    s->homeButtonZone = {};
    if (!s->xamlZone && (g_settings.showHome || toggleInSidebar ||
                         NavButtonsInSidebar(s))) {
        float right = x1;
        if (toggleInSidebar) {
            PaintToggle(p, {right - 34, y, right, y + 34});
            right -= 38;
        }
        if (NavButtonsInSidebar(s)) {
            // Without Home, the buttons share the row's whole width.
            float navWidth = g_settings.showHome
                                 ? 28.0f
                                 : std::max((right - x0) / 4, 28.0f);
            right = PaintNavButtonsRow(p, right, y, 34, navWidth) - 4;
        }
        if (g_settings.showHome) {
            D2D1_RECT_F r{x0, y, std::max(right, x0 + 34), y + 34};
            int hit = p.AddHit(r, kHitHome, 0);
            p.ItemBackground(hit, r, s->homeOpen, radius);
            PaintHomeButtonDrop(p, r, radius, top);
            p.Text(L"\uE80F", g_text.icon16.get(),
                   {r.left + 4, r.top, r.left + 28, r.bottom},
                   ColorF(0xF7894AU));
            p.Text(L"Home", g_text.label.get(),
                   {r.left + 36, r.top, r.right - 4, r.bottom},
                   p.palette.text);
        }
        y += 34 + 6;
        if (g_settings.showHome && g_settings.separatorAfterHome) {
            p.Fill({x0 + 6, y, x1 - 6, y + 1}, p.palette.separator, 0);
            y += 7;
        }
    }

    // hoverAlso: a button on the header whose hover highlights it too.
    auto sectionHeader = [&](PCWSTR glyph, PCWSTR title, bool expanded,
                             HitKind kind, int hoverAlso = -1) {
        D2D1_RECT_F r{x0, y, x1, y + 32};
        int hit = p.AddHit(r, kind, 0);
        p.ItemBackground(hoverAlso >= 0 && s->hover == hoverAlso ? hoverAlso
                                                                 : hit,
                         r, false, radius);
        p.Text(expanded ? L"\uE70D" : L"\uE76C", g_text.chevron.get(),
               {r.left + 2, r.top, r.left + 16, r.bottom},
               p.palette.textSecondary);
        p.Text(glyph, g_text.icon14.get(),
               {r.left + 18, r.top, r.left + 38, r.bottom}, p.palette.text);
        p.Text(title, g_text.header.get(),
               {r.left + 44, r.top, r.right - 8, r.bottom}, p.palette.text);
        y = r.bottom + 1;
    };

    auto listRow = [&](HICON icon, PCWSTR name, HitKind kind, int index,
                       bool current) {
        D2D1_RECT_F r{x0, y, x1, y + 28};
        int hit = p.AddHit(r, kind, index);
        p.ItemBackground(hit, r, current, radius);
        p.Icon(icon, {r.left + 21, r.top + 6, r.left + 37, r.top + 22});
        p.Text(name, g_text.label.get(),
               {r.left + 44, r.top, r.right - 8, r.bottom}, p.palette.text);
        y = r.bottom + 1;
    };

    if (g_settings.showFavorites) {
        float favoritesTop = y;
        // With the label shown, it collapses the items like This PC.
        bool favoritesHeader =
            !s->xamlFavHeader && g_settings.showFavoritesLabel;
        bool favoritesShown = !favoritesHeader || s->favoritesExpanded;
        if (favoritesHeader) {
            sectionHeader(L"\uE718", L"Favorites", s->favoritesExpanded,
                          kHitFavoritesHeader);
            y += 2;
        }

        size_t firstFavoriteHit = s->hits.size();
        if (favoritesShown && g_settings.favoritesList) {
            for (size_t i = 0; i < s->favorites.size(); i++) {
                auto const& item = s->favorites[i];
                D2D1_RECT_F r{x0, y, x1, y + 28};
                int hit = p.AddHit(r, kHitFavorite, static_cast<int>(i));
                bool dragged = FavoriteDragged(s, i);
                if (dragged)
                    p.PushOpacity(0.4f);
                p.ItemBackground(dragged ? -1 : hit, r,
                                 IsCurrent(s, item.parsing), radius);
                PaintItemIcon(p, item, {r.left + 4, r.top, r.left + 28,
                                        r.bottom},
                              16);
                p.Text(item.name.c_str(), g_text.label.get(),
                       {r.left + 36, r.top, r.right - 8, r.bottom},
                       p.palette.text);
                if (dragged)
                    p.PopOpacity();
                y = r.bottom + 1;
            }
            y += 4;
        }

        int columns = g_settings.favoriteColumns;
        float cellW = (x1 - x0) / columns;
        const float cellH = g_settings.favoriteLabels ? 60 : 40;
        for (size_t i = 0;
             favoritesShown && !g_settings.favoritesList &&
             i < s->favorites.size();
             i++) {
            auto const& item = s->favorites[i];
            int row = static_cast<int>(i) / columns;
            int column = static_cast<int>(i) % columns;
            D2D1_RECT_F r{x0 + column * cellW + 2, y + row * cellH + 2,
                          x0 + (column + 1) * cellW - 2,
                          y + (row + 1) * cellH - 2};
            int hit = p.AddHit(r, kHitFavorite, static_cast<int>(i));
            bool dragged = FavoriteDragged(s, i);
            if (dragged)
                p.PushOpacity(0.4f);
            p.ItemBackground(dragged ? -1 : hit, r,
                             IsCurrent(s, item.parsing), 8);
            if (g_settings.favoriteLabels) {
                PaintItemIcon(p, item,
                              {r.left, r.top + 8, r.right, r.top + 30}, 18);
                p.Text(item.name.c_str(), g_text.tile.get(),
                       {r.left + 4, r.top + 33, r.right - 4, r.top + 52},
                       p.palette.text);
            } else {
                PaintItemIcon(p, item, r, 18);
            }
            if (dragged)
                p.PopOpacity();
        }
        PaintFavoriteDropBar(p, firstFavoriteHit);
        if (favoritesShown && !g_settings.favoritesList) {
            int rows = static_cast<int>(
                (s->favorites.size() + columns - 1) / columns);
            y += rows * cellH + 4;
        }
        if (favoritesShown && s->favorites.empty() && s->sideLoaded) {
            p.Text(L"Drop folders here", g_text.label.get(),
                   {x0 + 36, y, x1 - 8, y + 30}, p.palette.textSecondary);
            y += 30;
        }
        // In painted (scrolled) coordinates, like the mouse position.
        D2D1_RECT_F favoritesZone{x0, favoritesTop, x1, y};
        s->favoritesZone = favoritesZone;
        if (s->favoritesDropHover) {
            p.Fill(favoritesZone, p.palette.dropFill, 8);
            p.Stroke(favoritesZone, p.palette.dropBorder, 8);
        }
        if (g_settings.separatorAfterFavorites) {
            p.Fill({x0 + 6, y + 2, x1 - 6, y + 3}, p.palette.separator, 0);
            y += 9;
        }
    }

    if (g_settings.showDrives) {
        sectionHeader(L"\uE7F8", L"This PC", s->drivesExpanded,
                      kHitDrivesHeader);
        if (s->drivesExpanded) {
            for (size_t i = 0; i < s->drives.size(); i++) {
                auto const& drive = s->drives[i];
                if (!drive.glyph) {
                    listRow(drive.icon, drive.name.c_str(), kHitDrive,
                            static_cast<int>(i), IsCurrent(s, drive.parsing));
                    continue;
                }
                // The user folder, with a glyph like the special favorites.
                D2D1_RECT_F r{x0, y, x1, y + 28};
                int hit = p.AddHit(r, kHitDrive, static_cast<int>(i));
                p.ItemBackground(hit, r, IsCurrent(s, drive.parsing), radius);
                // icon16, like the drives' 16 px icons (PaintItemIcon's
                // glyphs are 18).
                if (g_settings.favoriteSpecialIcons || !drive.icon) {
                    p.Text(drive.glyph, g_text.icon16.get(),
                           {r.left + 17, r.top, r.left + 41, r.bottom},
                           ColorF(drive.glyphColor));
                } else {
                    PaintItemIcon(p, drive,
                                  {r.left + 17, r.top, r.left + 41, r.bottom},
                                  16);
                }
                p.Text(drive.name.c_str(), g_text.label.get(),
                       {r.left + 44, r.top, r.right - 8, r.bottom},
                       p.palette.text);
                y = r.bottom + 1;
            }
        }
        y += 4;
    }

    if (g_settings.showShelf) {
        float zoneTop = y;
        auto shelf = GetShelf();
        // A trash button which clears the shelf, shown while the header is
        // hovered. Its hit comes first so that it wins over the header's.
        int clearHit = -1;
        D2D1_RECT_F trash{x1 - 32, y + 3, x1 - 4, y + 29};
        if (!shelf.empty())
            clearHit = p.AddHit(trash, kHitShelfClear, 0);
        sectionHeader(L"\uE7B8", L"Shelf", s->shelfExpanded, kHitShelfHeader,
                      clearHit);
        if (clearHit >= 0 &&
            (s->hover == clearHit || s->hover == clearHit + 1)) {
            p.ItemBackground(clearHit, trash, false, 4);
            p.Text(L"\uE74D", g_text.icon14.get(), trash,
                   s->hover == clearHit ? p.palette.text
                                        : p.palette.textSecondary);
        }
        if (s->shelfExpanded) {
            if (shelf.empty()) {
                p.Text(L"Drop files here", g_text.label.get(),
                       {x0 + 44, y, x1 - 8, y + 30}, p.palette.textSecondary);
                y += 30;
            } else {
                for (size_t i = 0; i < shelf.size(); i++) {
                    auto icon = s->shelfIcons.count(shelf[i])
                                    ? s->shelfIcons[shelf[i]]
                                    : nullptr;
                    listRow(icon, PathFindFileNameW(shelf[i].c_str()),
                            kHitShelfItem, static_cast<int>(i), false);
                }
            }
        }
        // In painted (scrolled) coordinates, like the mouse position.
        D2D1_RECT_F zone{x0, zoneTop, x1, y + 4};
        s->shelfZone = zone;
        if (s->dropHover) {
            p.Fill(zone, p.palette.dropFill, 8);
            p.Stroke(zone, p.palette.dropBorder, 8);
        }
        y += 8;
    }

    p.rt->PopAxisAlignedClip();
    PaintFavoriteDragGhost(p);

    float contentHeight = y + s->scrollY - top;
    s->maxScroll = std::max(0.0f, contentHeight - (scrollBottom - top));
    if (s->scrollY > s->maxScroll)
        s->scrollY = s->maxScroll;
    ClipHits(s, firstHit, top, scrollBottom);
}

// The collapsed sidebar: a column of icon buttons.
void PaintSidebarRail(Painter& p, float width, float top, float bottom) {
    WindowState* s = p.s;
    const float size = 36;
    const float x0 = (width - size) / 2;
    const float x1 = x0 + size;
    const float radius = 6;
    bool toggleInSidebar = IsRectEmpty(&s->toggleRect);

    float scrollBottom = bottom - 6;
    if (g_settings.showSettings) {
        D2D1_RECT_F r{x0, bottom - 8 - size, x1, bottom - 8};
        int hit = p.AddHit(r, kHitSettings, 0);
        p.ItemBackground(hit, r, false, radius);
        p.Text(L"\uE9E9", g_text.icon16.get(), r, p.palette.text);
        scrollBottom = r.top - 4;
    }

    p.rt->PushAxisAlignedClip({0, top, width, scrollBottom},
                              D2D1_ANTIALIAS_MODE_ALIASED);
    size_t firstHit = s->hits.size();
    float y = top - s->scrollY;

    if (toggleInSidebar && !s->xamlZone) {
        PaintToggle(p, {x0, y, x1, y + size});
        y += size + 4;
    }

    if (NavButtonsInSidebar(s)) {
        for (int i = 0; i < 4; i++) {
            D2D1_RECT_F r{x0, y, x1, y + 32};
            bool enabled = s->navEnabled[i];
            int hit = enabled ? p.AddHit(r, kHitNav, i) : -1;
            p.ItemBackground(hit, r, false, radius);
            D2D1_COLOR_F color = p.palette.text;
            if (!enabled)
                color.a *= 0.35f;
            p.Text(kNavGlyphs[i], g_text.icon14.get(), r, color);
            y += 32;
        }
        p.Fill({x0 + 6, y + 3, x1 - 6, y + 4}, p.palette.separator, 0);
        y += 10;
    }

    auto separator = [&]() {
        p.Fill({x0 + 6, y, x1 - 6, y + 1}, p.palette.separator, 0);
        y += 7;
    };
    s->homeButtonZone = {};
    if (!s->xamlZone && g_settings.showHome) {
        D2D1_RECT_F r{x0, y, x1, y + size};
        int hit = p.AddHit(r, kHitHome, 0);
        p.ItemBackground(hit, r, s->homeOpen, radius);
        PaintHomeButtonDrop(p, r, radius, top);
        p.Text(L"\uE80F", g_text.icon16.get(), r, ColorF(0xF7894AU));
        y += size + 6;
        if (g_settings.separatorAfterHome)
            separator();
    }

    if (g_settings.showFavorites) {
        float favoritesTop = y;
        if (g_settings.showFavoritesLabel) {
            p.Text(L"\uE718", g_text.icon14.get(), {x0, y, x1, y + 26},
                   p.palette.textSecondary);
            y += 28;
        }
        size_t firstFavoriteHit = s->hits.size();
        for (size_t i = 0; i < s->favorites.size(); i++) {
            auto const& item = s->favorites[i];
            D2D1_RECT_F r{x0, y, x1, y + size};
            int hit = p.AddHit(r, kHitFavorite, static_cast<int>(i));
            bool dragged = FavoriteDragged(s, i);
            if (dragged)
                p.PushOpacity(0.4f);
            p.ItemBackground(dragged ? -1 : hit, r,
                             IsCurrent(s, item.parsing), radius);
            PaintItemIcon(p, item, r, 18);
            if (dragged)
                p.PopOpacity();
            y += size + 2;
        }
        PaintFavoriteDropBar(p, firstFavoriteHit);
        if (s->favorites.empty())
            y += size;
        D2D1_RECT_F favoritesZone{x0, favoritesTop, x1, y};
        s->favoritesZone = favoritesZone;
        if (s->favoritesDropHover) {
            p.Fill(favoritesZone, p.palette.dropFill, radius);
            p.Stroke(favoritesZone, p.palette.dropBorder, radius);
        }
        separator();
    }

    if (g_settings.showDrives) {
        for (size_t i = 0; i < s->drives.size(); i++) {
            auto const& drive = s->drives[i];
            D2D1_RECT_F r{x0, y, x1, y + size};
            int hit = p.AddHit(r, kHitDrive, static_cast<int>(i));
            p.ItemBackground(hit, r, IsCurrent(s, drive.parsing), radius);
            PaintItemIcon(p, drive, r, 18);
            y += size + 2;
        }
        separator();
    }

    if (g_settings.showShelf) {
        D2D1_RECT_F r{x0, y, x1, y + size};
        int hit = p.AddHit(r, kHitShelfHeader, 0);
        p.ItemBackground(hit, r, false, radius);
        p.Text(L"\uE7B8", g_text.icon16.get(), r, p.palette.text);
        s->shelfZone = r;
        if (s->dropHover) {
            p.Fill(r, p.palette.dropFill, radius);
            p.Stroke(r, p.palette.dropBorder, radius);
        }
        y += size + 2;
    }

    p.rt->PopAxisAlignedClip();
    PaintFavoriteDragGhost(p);

    float contentHeight = y + s->scrollY - top;
    s->maxScroll = std::max(0.0f, contentHeight - (scrollBottom - top));
    if (s->scrollY > s->maxScroll)
        s->scrollY = s->maxScroll;
    ClipHits(s, firstHit, top, scrollBottom);
}

// The translucent panel: one rounded rectangle under the header, the file
// list and the item count, and the backdrop tint in its corners.
void PaintTranslucentPanelShape(Painter& p, RECT shape);

void PaintTranslucentPanel(Painter& p) {
    for (int i = 0; i < PanelShapeCount(p.s); i++)
        PaintTranslucentPanelShape(p, PanelShape(p.s, i));
}

void PaintTranslucentPanelShape(Painter& p, RECT shape) {
    WindowState* s = p.s;
    D2D1_RECT_F r{PxToDip(s, shape.left), PxToDip(s, shape.top),
                  PxToDip(s, shape.right), PxToDip(s, shape.bottom)};
    if (r.right <= r.left || r.bottom <= r.top)
        return;
    float radius = static_cast<float>(g_settings.panelRadius);

    if (radius > 0 && BackdropTint().alpha > 0) {
        winrt::com_ptr<ID2D1Factory> factory;
        p.rt->GetFactory(factory.put());
        struct Corner {
            float x, y, dx, dy;
        } corners[] = {{r.left, r.top, 1, 1},
                       {r.right, r.top, -1, 1},
                       {r.left, r.bottom, 1, -1},
                       {r.right, r.bottom, -1, -1}};
        for (auto const& c : corners) {
            winrt::com_ptr<ID2D1PathGeometry> path;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            if (FAILED(factory->CreatePathGeometry(path.put())) ||
                FAILED(path->Open(sink.put()))) {
                continue;
            }
            // The corner square minus the quarter circle.
            sink->BeginFigure({c.x, c.y}, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine({c.x + c.dx * radius, c.y});
            sink->AddArc(D2D1::ArcSegment(
                {c.x, c.y + c.dy * radius}, {radius, radius}, 0,
                c.dx * c.dy > 0 ? D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE
                                : D2D1_SWEEP_DIRECTION_CLOCKWISE,
                D2D1_ARC_SIZE_SMALL));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            p.brush->SetColor(p.palette.tint);
            p.rt->FillGeometry(path.get(), p.brush);
        }
    }

}

BYTE PanelDarkAlpha();

// Coverage of a pixel by a rounded rectangle, for antialiased edges.
float RoundedRectCoverage(float px,
                          float py,
                          float left,
                          float top,
                          float right,
                          float bottom,
                          float radius) {
    float inside;
    if (radius > 0 && (px < left + radius || px > right - radius) &&
        (py < top + radius || py > bottom - radius)) {
        float cx = std::clamp(px, left + radius, right - radius);
        float cy = std::clamp(py, top + radius, bottom - radius);
        inside = radius - std::hypot(px - cx, py - cy);
    } else {
        inside = std::min(std::min(px - left, right - px),
                          std::min(py - top, bottom - py));
    }
    return std::clamp(inside + 0.5f, 0.0f, 1.0f);
}

// With a translucent panel, the window is glass and the file list's
// background is drawn with GDI, which leaves the alpha at zero: DWM adds such
// colors to the backdrop. The parts of the panel drawn here (the header area
// under the address bar and the command bar, the item count, the Home page)
// get the same color added, so the panel looks the same everywhere. That
// can't be expressed with Direct2D's premultiplied colors, so it's written
// into the paint buffer directly.
void PaintPanelOverGlass(WindowState* s, HPAINTBUFFER buffer,
                         RECT const& dirty) {
    RGBQUAD* bits = nullptr;
    int rowPixels = 0;
    if (FAILED(GetBufferedPaintBits(buffer, &bits, &rowPixels)) || !bits)
        return;
    // Only the part being repainted: the per-pixel pass over the whole Home
    // page made dragging the selection rectangle lag.
    RECT client;
    GetClientRect(s->overlay, &client);
    IntersectRect(&client, &client, &dirty);

    COLORREF color =
        s->viewKey ? AddColor(s->viewKey, GlassTint()) : PanelColor();
    int addR = GetRValue(color);
    int addG = GetGValue(color);
    int addB = GetBValue(color);
    int addA = PanelDarkAlpha();
    if (!addR && !addG && !addB && !addA)
        return;

    float left = static_cast<float>(s->asideW);
    float top = static_cast<float>(s->panelTop);
    float right = static_cast<float>(s->panelRight);
    float bottom = static_cast<float>(s->panelBottom);
    float radius = static_cast<float>(Scale(s, g_settings.panelRadius));

    struct Area {
        RECT rect;
        float left, top, right, bottom, radius;
    };
    RECT tab = s->selectedTabRect;
    // The header and bottom bar areas of each panel (two in the split view).
    RECT shapes[2] = {PanelShape(s, 0), PanelShape(s, 1)};
    bool two = PanelShapeCount(s) == 2;
    auto edges = [](RECT const& r) {
        return std::array<float, 4>{(float)r.left, (float)r.top,
                                    (float)r.right, (float)r.bottom};
    };
    auto e0 = edges(shapes[0]);
    auto e1 = edges(shapes[1]);
    RECT home = s->homeOpen ? HomeRect(s) : RECT{};
    // The Home page reaches up over the (hidden) header; that part has its
    // color added already by the header area, and adding it twice shows a
    // lighter band.
    home.top = std::max<LONG>(
        home.top, HeaderBottom(s, s->splitOn ? s->activePane : 0));
    auto eh = s->splitOn ? edges(shapes[s->activePane]) : edges(shapes[0]);
    Area areas[] = {
        {{shapes[0].left, s->panelTop, shapes[0].right, HeaderBottom(s, 0)},
         e0[0], e0[1], e0[2], e0[3], radius},
        {{shapes[0].left, s->contentBottom, shapes[0].right, s->panelBottom},
         e0[0], e0[1], e0[2], e0[3], radius},
        {two ? RECT{shapes[1].left, s->panelTop, shapes[1].right,
                    HeaderBottom(s, 1)}
             : RECT{},
         e1[0], e1[1], e1[2], e1[3], radius},
        {two ? RECT{shapes[1].left, s->contentBottom, shapes[1].right,
                    s->panelBottom}
             : RECT{},
         e1[0], e1[1], e1[2], e1[3], radius},
        {home, eh[0], eh[1], eh[2], eh[3], radius},
        // The selected tab has the panel's background.
        {tab, (float)tab.left, (float)tab.top, (float)tab.right,
         (float)tab.bottom, (float)Scale(s, 8)},
    };
    for (Area const& shape : areas) {
        RECT area = shape.rect;
        IntersectRect(&area, &area, &client);
        for (int y = area.top; y < area.bottom; y++) {
            RGBQUAD* row = bits + static_cast<size_t>(y) * rowPixels;
            for (int x = area.left; x < area.right; x++) {
                float coverage = RoundedRectCoverage(
                    x + 0.5f, y + 0.5f, shape.left, shape.top, shape.right,
                    shape.bottom, shape.radius);
                if (coverage <= 0)
                    continue;
                RGBQUAD& pixel = row[x];
                pixel.rgbRed = static_cast<BYTE>(
                    std::min(255, pixel.rgbRed + (int)(addR * coverage)));
                pixel.rgbGreen = static_cast<BYTE>(
                    std::min(255, pixel.rgbGreen + (int)(addG * coverage)));
                pixel.rgbBlue = static_cast<BYTE>(
                    std::min(255, pixel.rgbBlue + (int)(addB * coverage)));
                int a = (int)(addA * coverage);
                pixel.rgbReserved = static_cast<BYTE>(
                    pixel.rgbReserved + a * (255 - pixel.rgbReserved) / 255);
            }
        }
    }
}

// A git branch icon, `size` DIPs large, centered on (cx, cy), drawn in
// `color`: ring-shaped commits at the top and bottom of a thick line and a
// third one at the top right, whose branch bends down and runs into the line
// a bit below its middle. Laid out on a 24 x 24 grid.
void PaintGitIcon(Painter& p,
                  float cx,
                  float cy,
                  float size,
                  D2D1_COLOR_F color) {
    float k = size / 24;
    auto at = [&](float x, float y) {
        return D2D1::Point2F(cx + (x - 12) * k, cy + (y - 12) * k);
    };
    // The line and the branch are thicker than the rings.
    float stem = std::max(1.2f, 3.0f * k);
    float ring = std::max(1.0f, 2.0f * k);
    float r = 2.4f * k;
    p.brush->SetColor(color);
    p.rt->DrawLine(at(7, 3.3f + 2.4f), at(7, 20.7f - 2.4f), p.brush, stem);
    p.rt->DrawEllipse(D2D1::Ellipse(at(7, 3.3f), r, r), p.brush, ring);
    p.rt->DrawEllipse(D2D1::Ellipse(at(7, 20.7f), r, r), p.brush, ring);
    p.rt->DrawEllipse(D2D1::Ellipse(at(17, 7), r, r), p.brush, ring);

    // The branch: down from the right commit, then bending left into the
    // line.
    winrt::com_ptr<ID2D1PathGeometry> path;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (g_d2dFactory &&
        SUCCEEDED(g_d2dFactory->CreatePathGeometry(path.put())) &&
        SUCCEEDED(path->Open(sink.put()))) {
        sink->BeginFigure(at(17, 7 + 2.4f), D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddBezier(D2D1::BezierSegment(at(17, 13), at(11, 12.5f),
                                            at(7, 15)));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        if (SUCCEEDED(sink->Close()))
            p.rt->DrawGeometry(path.get(), p.brush, stem);
    }
}

bool GitPopoverOpenFor(HWND window);

// The git icon and branch at the left of the bottom bar. Returns where the
// item count starts.
float PaintGitBranch(Painter& p,
                     float left,
                     float top,
                     float bottom,
                     float right) {
    WindowState* s = p.s;
    const float iconSize = 14;
    if (right - left < iconSize + 24)
        return left;
    float textLeft = left + iconSize + 6;

    // Long branch names get at most 40% of the bar.
    float maxWidth = std::max(0.0f, (right - left) * 0.4f);
    float width = maxWidth;
    winrt::com_ptr<IDWriteTextLayout> layout;
    if (g_dwriteFactory &&
        SUCCEEDED(g_dwriteFactory->CreateTextLayout(
            s->gitBranch.c_str(), static_cast<UINT32>(s->gitBranch.size()),
            g_text.status.get(), 10000.0f, bottom - top, layout.put()))) {
        DWRITE_TEXT_METRICS metrics{};
        if (SUCCEEDED(layout->GetMetrics(&metrics)))
            width = std::min(maxWidth, std::ceil(metrics.width));
    }
    // Clicking the icon or the name opens the branch popover.
    float cy = std::round((top + bottom) / 2);
    D2D1_RECT_F area{left - 6, cy - 11, textLeft + width + 6, cy + 11};
    int hit = p.AddHit(area, kHitGit, 0);
    s->gitRect = {DipToPx(s, area.left), DipToPx(s, area.top),
                  DipToPx(s, area.right), DipToPx(s, area.bottom)};
    p.ItemBackground(hit, area, GitPopoverOpenFor(s->hWnd), 4);
    PaintGitIcon(p, left + iconSize / 2, cy, iconSize,
                 p.palette.textSecondary);
    p.Text(s->gitBranch.c_str(), g_text.status.get(),
           {textLeft, top, textLeft + width, bottom}, p.palette.textSecondary);
    return textLeft + width + 16;
}

void PaintStatusBar(Painter& p) {
    WindowState* s = p.s;
    // In the split view, the active pane's.
    RECT span = PanelShape(s, s->splitOn ? s->activePane : 0);
    float left = PxToDip(s, span.left);
    float right = PxToDip(s, span.right);
    float top = PxToDip(s, s->contentBottom);
    float bottom = PxToDip(s, s->panelBottom);
    if (bottom <= top || right <= left)
        return;

    if (!s->translucent) {
        float radius = static_cast<float>(g_settings.panelRadius);
        p.rt->PushAxisAlignedClip({left, top, right, bottom},
                                  D2D1_ANTIALIAS_MODE_ALIASED);
        p.Fill({left, top - radius - 1, right, bottom}, p.palette.panel,
               radius);
        p.rt->PopAxisAlignedClip();
    }

    s->viewButtonsRect = {};
    s->gitRect = {};
    float textRight = right - 14;
    const float margin = 4;
    // The split view button (beta, off by default), in the corner, after
    // the view buttons.
    // Not on This PC or Home (no folder view, like the view buttons), unless
    // split already, so that the split can still be closed.
    bool splitButton = g_settings.showSplitButton &&
                       ((!s->homeOpen && s->viewMode >= 0) ||
                        (s->split && s->splitOn));
    if (splitButton) {
        const float width = 26;
        const float height = 24;
        float y = std::round((top + bottom - height) / 2);
        D2D1_RECT_F r{right - margin - width, y, right - margin, y + height};
        int hit = p.AddHit(r, kHitViewMode, 2);
        bool on = s->split && s->splitOn;
        D2D1_COLOR_F color = p.palette.text;
        if (on) {
            color.a = 1.0f;
        } else if (hit == s->hover) {
            color.a = hit == s->pressed ? 0.5f : 0.7f;
        } else {
            color.a = 0.4f;
        }
        // A window outline split in two.
        float cx = std::round((r.left + r.right) / 2);
        float cy = std::round((r.top + r.bottom) / 2);
        D2D1_RECT_F frame{cx - 7, cy - 6, cx + 7, cy + 6};
        p.Stroke(frame, color, 1.5f);
        p.Fill({cx - 0.5f, frame.top + 0.5f, cx + 0.5f, frame.bottom - 0.5f},
               color, 0);
        s->viewButtonsRect = {DipToPx(s, r.left), DipToPx(s, r.top),
                              DipToPx(s, r.right), DipToPx(s, r.bottom)};
        right = r.left;
        textRight = right - 8;
    }
    if (g_settings.showViewButtons && !s->homeOpen && s->viewMode >= 0) {
        // Details and Large icons, like File Explorer's own status bar.
        static PCWSTR const glyphs[] = {L"\uE8FD", L"\uE8A9"};
        const float width = 26;
        const float height = 24;
        float x = right - (splitButton ? 0 : margin) - 2 * width;
        float y = std::round((top + bottom - height) / 2);
        textRight = x - 8;
        if (splitButton) {
            s->viewButtonsRect.left = DipToPx(s, x);
        } else {
            s->viewButtonsRect = {DipToPx(s, x), DipToPx(s, y),
                                  DipToPx(s, right - margin),
                                  DipToPx(s, y + height)};
        }
        for (int i = 0; i < 2; i++) {
            D2D1_RECT_F r{x, y, x + width, y + height};
            int hit = p.AddHit(r, kHitViewMode, i);
            // No backgrounds: the current view is bright, the other one dim
            // and brightens on hover.
            D2D1_COLOR_F color = p.palette.text;
            if (s->viewMode == i) {
                color.a = 1.0f;
            } else if (hit == s->hover) {
                color.a = hit == s->pressed ? 0.5f : 0.7f;
            } else {
                color.a = 0.4f;
            }
            p.Text(glyphs[i], g_text.icon14.get(), r, color);
            x += width;
        }
    }

    float textLeft = left + 14;
    if (g_settings.showGitBranch && !s->homeOpen && !s->gitBranch.empty()) {
        textLeft = PaintGitBranch(p, textLeft, top, bottom, textRight);
    }

    if (g_settings.showStatusBar) {
        std::wstring text = s->statusText;
        if (s->homeOpen) {
            WCHAR buffer[64];
            swprintf_s(buffer, ARRAYSIZE(buffer), L"%u %s",
                       static_cast<unsigned>(s->home.size()),
                       s->home.size() == 1 ? L"item" : L"items");
            text = buffer;
        }
        p.Text(text.c_str(), g_text.status.get(),
               {textLeft, top, std::max(textLeft, textRight), bottom},
               p.palette.textSecondary);
    }
}

D2D1_RECT_F HomeMarqueeRect(WindowState* s);

// An item's icon, 40 DIPs large, centered on `cx` below `top`.
void PaintHomeIcon(Painter& p,
                   HomeItem const& item,
                   float cx,
                   float top,
                   int iconPx,
                   float opacity) {
    std::wstring glyph = HomeGlyph(item);
    ID2D1Bitmap* bitmap =
        glyph.empty() ? GetHomeBitmap(p.s, item, iconPx) : nullptr;
    if (bitmap) {
        p.BitmapFit(bitmap, {cx - 20, top, cx + 20, top + 40}, opacity);
    } else {
        D2D1_COLOR_F color =
            glyph.empty() ? p.palette.textSecondary : p.palette.text;
        color.a *= opacity;
        if (glyph.empty())
            glyph = DefaultHomeGlyph(item.kind);
        p.Text(glyph.c_str(), g_text.icon32.get(),
               {cx - 24, top - 4, cx + 24, top + 44}, color);
    }
    if (item.admin && item.kind != HomeKind::Folder &&
        item.kind != HomeKind::Website) {
        // A shield for "Run as administrator".
        D2D1_RECT_F badge{cx + 8, top + 24, cx + 26, top + 42};
        D2D1_COLOR_F back = p.palette.panel;
        back.a = opacity;
        p.Fill(badge, back, 9);
        D2D1_COLOR_F color = p.palette.text;
        color.a *= opacity;
        p.Text(L"\uEA18", g_text.icon14.get(), badge, color);
    }
}

constexpr float kHomeTileW = 104;
constexpr float kHomeTileH = 96;

// Where the dragged tile is drawn, in DIPs: held where it was grabbed.
D2D1_RECT_F HomeDragGhostRect(WindowState* s) {
    float left = s->homeDragPoint.x - s->homeGrabOffset.x;
    float top = s->homeDragPoint.y - s->homeGrabOffset.y;
    return {left, top, left + kHomeTileW, top + kHomeTileH};
}

void PaintHome(Painter& p) {
    WindowState* s = p.s;
    RECT area = HomeRect(s);
    float left = PxToDip(s, area.left);
    float top = PxToDip(s, area.top);
    float right = PxToDip(s, area.right);
    float bottom = PxToDip(s, area.bottom);
    if (right <= left || bottom <= top)
        return;

    s->homeZone = {left, top, right, bottom};
    // A translucent panel is drawn already.
    if (!s->translucent)
        p.Fill(s->homeZone, p.palette.panel, 0);
    p.rt->PushAxisAlignedClip(s->homeZone, D2D1_ANTIALIAS_MODE_ALIASED);
    size_t firstHit = s->hits.size();

    const float padding = 28;
    float x0 = left + padding;
    float x1 = right - padding;
    float y = top + 20 - s->homeScroll;

    p.Text(L"Home", g_text.title.get(), {x0, y, x1 - 170, y + 40},
           p.palette.text);
    {
        // Grouping options, right of Add.
        D2D1_RECT_F r{x1 - 52, y + 4, x1, y + 36};
        int hit = p.AddHit(r, kHitHomeGroup, 0);
        p.Fill(r, p.palette.card, 6);
        p.ItemBackground(hit, r, false, 6);
        p.Stroke(r, p.palette.separator, 6);
        p.Text(HomeGrouped() ? L"\uF168" : L"\uE8A9", g_text.icon14.get(),
               {r.left + 8, r.top, r.left + 28, r.bottom}, p.palette.text);
        p.Text(L"\uE70D", g_text.chevron.get(),
               {r.left + 28, r.top, r.right - 8, r.bottom},
               p.palette.textSecondary);
    }
    {
        // Opens a menu, so it has a chevron like the grouping button.
        D2D1_RECT_F r{x1 - 52 - 8 - 94, y + 4, x1 - 52 - 8, y + 36};
        int hit = p.AddHit(r, kHitHomeAdd, 0);
        p.Fill(r, p.palette.card, 6);
        p.ItemBackground(hit, r, false, 6);
        p.Stroke(r, p.palette.separator, 6);
        p.Text(L"\uE710", g_text.icon14.get(),
               {r.left + 10, r.top, r.left + 30, r.bottom}, p.palette.text);
        p.Text(L"Add", g_text.label.get(),
               {r.left + 36, r.top, r.right - 24, r.bottom}, p.palette.text);
        p.Text(L"\uE70D", g_text.chevron.get(),
               {r.right - 24, r.top, r.right - 8, r.bottom},
               p.palette.textSecondary);
    }
    y += 52;

    const float tileW = kHomeTileW;
    const float tileH = kHomeTileH;
    const float tileGap = 8;
    int columns = std::max(1, static_cast<int>((x1 - x0 + tileGap) /
                                               (tileW + tileGap)));
    int iconPx = MulDiv(40, s->dpi, 96);
    bool grouped = HomeGrouped();

    // The drives, at the top. Like the items, a click selects one and a
    // double click opens it.
    if (HomeShowDrives()) {
        std::vector<int> drives;
        for (size_t i = 0; i < s->drives.size(); i++) {
            if (!s->drives[i].glyph)  // Not the user folder.
                drives.push_back(static_cast<int>(i));
        }
        if (!drives.empty()) {
            if (grouped) {
                p.Text(L"Drives", g_text.section.get(), {x0, y, x1, y + 28},
                       p.palette.text);
                y += 32;
            } else {
                y += 4;
            }
            for (size_t n = 0; n < drives.size(); n++) {
                auto const& drive = s->drives[drives[n]];
                int row = static_cast<int>(n) / columns;
                int column = static_cast<int>(n) % columns;
                D2D1_RECT_F r{x0 + column * (tileW + tileGap),
                              y + row * (tileH + tileGap),
                              x0 + column * (tileW + tileGap) + tileW,
                              y + row * (tileH + tileGap) + tileH};
                int hit = p.AddHit(r, kHitHomeDrive, drives[n]);
                p.ItemBackground(hit, r, s->homeDriveSelected == drives[n],
                                 8);
                float cx = (r.left + r.right) / 2;
                ID2D1Bitmap* bitmap = nullptr;
                if (s->rt) {
                    std::wstring key = L"drive:" + drive.parsing;
                    auto it = s->homeBitmaps.find(key);
                    if (it == s->homeBitmaps.end()) {
                        it = s->homeBitmaps
                                 .emplace(key, CreateShellItemBitmap(
                                                   s->rt.get(), drive.parsing,
                                                   iconPx))
                                 .first;
                    }
                    bitmap = it->second.get();
                }
                if (bitmap) {
                    p.BitmapFit(bitmap,
                                {cx - 20, r.top + 12, cx + 20, r.top + 52},
                                1.0f);
                } else if (drive.icon) {
                    p.Icon(drive.icon,
                           {cx - 16, r.top + 16, cx + 16, r.top + 48});
                }
                p.Text(drive.name.c_str(), g_text.tile.get(),
                       {r.left + 6, r.top + 60, r.right - 6, r.top + 82},
                       p.palette.text);
            }
            int rows = static_cast<int>((drives.size() + columns - 1) / columns);
            y += rows * (tileH + tileGap) + 16;
        }
    }

    if (s->home.empty()) {
        p.Text(L"\uE718", g_text.icon32.get(), {x0, y + 40, x1, y + 90},
               p.palette.textSecondary);
        p.Text(L"Nothing here yet", g_text.center.get(),
               {x0, y + 96, x1, y + 120}, p.palette.text);
        p.Text(L"Use Add, right-click, or drop files and folders here.",
               g_text.center.get(),
               {x0, y + 120, x1, y + 144}, p.palette.textSecondary);
        y += 160;
    }

    struct Section {
        HomeKind kind;
        PCWSTR title;  // null: all items, without a heading
    };
    static const Section kGrouped[] = {{HomeKind::Folder, L"Folders"},
                                       {HomeKind::App, L"Apps"},
                                       {HomeKind::File, L"Files"},
                                       {HomeKind::Command, L"Commands"},
                                       {HomeKind::Website, L"Websites"}};
    static const Section kTogether[] = {{HomeKind::Folder, nullptr}};
    Section const* sectionsBegin = grouped ? kGrouped : kTogether;
    Section const* sectionsEnd =
        grouped ? std::end(kGrouped) : std::end(kTogether);
    for (Section const* it = sectionsBegin; it != sectionsEnd; ++it) {
        Section const& section = *it;
        std::vector<int> indices;
        for (size_t i = 0; i < s->home.size(); i++) {
            if (!section.title || s->home[i].item.kind == section.kind)
                indices.push_back(static_cast<int>(i));
        }
        if (indices.empty())
            continue;

        if (section.title) {
            p.Text(section.title, g_text.section.get(), {x0, y, x1, y + 28},
                   p.palette.text);
            y += 32;
        } else {
            y += 4;
        }

        for (size_t n = 0; n < indices.size(); n++) {
            auto const& entry = s->home[indices[n]];
            int row = static_cast<int>(n) / columns;
            int column = static_cast<int>(n) % columns;
            D2D1_RECT_F r{x0 + column * (tileW + tileGap),
                          y + row * (tileH + tileGap),
                          x0 + column * (tileW + tileGap) + tileW,
                          y + row * (tileH + tileGap) + tileH};
            int hit = p.AddHit(r, kHitHomeItem, indices[n]);
            bool dragged =
                s->homeDragging &&
                std::find(s->homeDragIds.begin(), s->homeDragIds.end(),
                          entry.item.id) != s->homeDragIds.end();
            float opacity = dragged ? 0.4f : 1.0f;
            p.ItemBackground(dragged ? -1 : hit, r,
                             !dragged && s->homeSelection.count(indices[n]),
                             8);
            float cx = (r.left + r.right) / 2;
            PaintHomeIcon(p, entry.item, cx, r.top + 12, iconPx, opacity);
            D2D1_COLOR_F textColor = p.palette.text;
            textColor.a *= opacity;
            p.Text(entry.name.c_str(), g_text.tile.get(),
                   {r.left + 6, r.top + 60, r.right - 6, r.top + 82},
                   textColor);
        }
        int rows = static_cast<int>((indices.size() + columns - 1) / columns);
        y += rows * (tileH + tileGap) + 16;
    }

    if (s->homeMarquee) {
        D2D1_RECT_F r = HomeMarqueeRect(s);
        if (r.right - r.left >= 1 || r.bottom - r.top >= 1) {
            float radius = 4;
            p.Fill(r, ColorF(SelectionColor(), 0.2f), radius);
            p.Stroke(r, ColorF(SelectionColor(), 0.75f), radius);
        }
    }

    if (s->homeDragging) {
        // Where the items go: a bar in the gap before or after the anchor.
        for (size_t i = firstHit; i < s->hits.size(); i++) {
            auto const& hit = s->hits[i];
            if (hit.kind != kHitHomeItem || hit.index != s->homeDropAnchor)
                continue;
            float x = s->homeDropAfter ? hit.rect.right + tileGap / 2
                                       : hit.rect.left - tileGap / 2;
            p.Fill({x - 1.5f, hit.rect.top + 8, x + 1.5f, hit.rect.bottom - 8},
                   ColorF(SelectionColor(), 1.0f), 1.5f);
            break;
        }
        // The pressed item follows the pointer: a translucent copy of its
        // tile, like a dragged favorite in the sidebar.
        if (s->homeDragIndex >= 0 && s->homeDragIndex < (int)s->home.size()) {
            auto const& entry = s->home[s->homeDragIndex];
            D2D1_RECT_F r = HomeDragGhostRect(s);
            p.PushOpacity(0.75f);
            p.Fill(r, p.palette.selectedFill, 8);
            p.Stroke(r, p.palette.selectedBorder, 8);
            PaintHomeIcon(p, entry.item, (r.left + r.right) / 2, r.top + 12,
                          iconPx, 1.0f);
            p.Text(entry.name.c_str(), g_text.tile.get(),
                   {r.left + 6, r.top + 60, r.right - 6, r.top + 82},
                   p.palette.text);
            p.PopOpacity();
            if (s->homeDragIds.size() > 1) {
                WCHAR count[16];
                swprintf_s(count, ARRAYSIZE(count), L"%zu",
                           s->homeDragIds.size());
                D2D1_RECT_F badge{r.right - 14, r.top - 8, r.right + 10,
                                  r.top + 12};
                p.Fill(badge, ColorF(SelectionColor(), 1.0f), 10);
                p.Text(count, g_text.tile.get(), badge,
                       D2D1::ColorF(1, 1, 1, 1));
            }
        }
    }

    p.rt->PopAxisAlignedClip();

    float contentHeight = y + s->homeScroll - top;
    s->homeMaxScroll = std::max(0.0f, contentHeight - (bottom - top));
    if (s->homeScroll > s->homeMaxScroll)
        s->homeScroll = s->homeMaxScroll;
    ClipHits(s, firstHit, top, bottom);
}

////////////////////////////////////////////////////////////////////////////////
// Home-style drag image
//
// Windows draws dragged items in a window of its own (SysDragImage), which in
// File Explorer puts them on a white box, whatever image it is given. So for
// drags started in the file list that window is cloaked, and the mod shows a
// layered window of its own instead, a tile like a dragged item on the Home
// page with the drop description ("Move to ...") below it. DoDragDrop calls
// the drop source's GiveFeedback after every pointer move, which is where the
// window follows the pointer.

constexpr float kDragImageMargin = 12;  // Room for the count badge.
constexpr float kDragCaptionGap = 6;
constexpr float kDragCaptionH = 26;
constexpr PCWSTR kDragImageClassName = L"ExplorerNewLookDragImage";
std::atomic<bool> g_dragImageClassRegistered;
std::atomic<int> g_customDrags;  // Drags showing the mod's window.

struct DragImage {
    HWND hWnd = nullptr;
    winrt::com_ptr<IDataObject> data;
    winrt::com_ptr<IShellItem> first;
    std::wstring name;
    UINT count = 0;
    float scale = 1;
    std::wstring caption;
    bool rendered = false;
    SIZE size{};
    POINT hotspot{};  // The pointer in the window.
    std::vector<HWND> cloaked;
};

// "Move to %1" with its insert, as the drop target set it.
std::wstring ReadDropDescription(IDataObject* data) {
    static CLIPFORMAT format = static_cast<CLIPFORMAT>(
        RegisterClipboardFormatW(CFSTR_DROPDESCRIPTION));
    FORMATETC fe{format, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM medium{};
    if (!data || FAILED(data->GetData(&fe, &medium)))
        return {};
    std::wstring text;
    if (medium.tymed == TYMED_HGLOBAL && medium.hGlobal &&
        GlobalSize(medium.hGlobal) >= sizeof(DROPDESCRIPTION)) {
        if (auto* desc =
                static_cast<DROPDESCRIPTION*>(GlobalLock(medium.hGlobal))) {
            if (desc->type != DROPIMAGE_INVALID &&
                desc->type != DROPIMAGE_NONE) {
                WCHAR message[MAX_PATH];
                WCHAR insert[MAX_PATH];
                wcsncpy_s(message, desc->szMessage, _TRUNCATE);
                wcsncpy_s(insert, desc->szInsert, _TRUNCATE);
                text = message;
                size_t at = text.find(L"%1");
                if (at != std::wstring::npos)
                    text.replace(at, 2, insert);
            }
            GlobalUnlock(medium.hGlobal);
        }
    }
    ReleaseStgMedium(&medium);
    return text;
}

// Draws the tile (and the caption) into the window, sized to fit.
void RenderDragImage(DragImage* d) {
    float scale = d->scale;
    float tileW = kHomeTileW + 2 * kDragImageMargin;
    float tileH = kHomeTileH + 2 * kDragImageMargin;

    winrt::com_ptr<IDWriteTextLayout> layout;
    float captionW = 0;
    if (!d->caption.empty() && g_dwriteFactory && g_text.status) {
        if (SUCCEEDED(g_dwriteFactory->CreateTextLayout(
                d->caption.c_str(), static_cast<UINT32>(d->caption.size()),
                g_text.status.get(), 480, kDragCaptionH, layout.put()))) {
            DWRITE_TEXT_METRICS metrics{};
            layout->GetMetrics(&metrics);
            captionW = std::min(480.0f, metrics.width) + 20;
            layout->SetMaxWidth(captionW - 20);
            layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
    }
    float widthDip = std::max(tileW, captionW + 2);
    float heightDip =
        tileH + (layout ? kDragCaptionGap + kDragCaptionH + 2 - kDragImageMargin
                        : 0);
    UINT width = static_cast<UINT>(std::ceil(widthDip * scale));
    UINT height = static_cast<UINT>(std::ceil(heightDip * scale));

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = static_cast<LONG>(width);
    bmi.bmiHeader.biHeight = -static_cast<LONG>(height);
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP dib =
        CreateDIBSection(screen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib)
            DeleteObject(dib);
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
        return;
    }
    HGDIOBJ old = SelectObject(dc, dib);

    winrt::com_ptr<ID2D1DCRenderTarget> rt;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    bool drawn = false;
    auto props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        96 * scale, 96 * scale);
    RECT bounds{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
    if (g_d2dFactory &&
        SUCCEEDED(g_d2dFactory->CreateDCRenderTarget(&props, rt.put())) &&
        SUCCEEDED(rt->BindDC(dc, &bounds)) &&
        SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0),
                                            brush.put()))) {
        rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

        // Fetched again only when the caption changes.
        int iconPx = static_cast<int>(std::lround(40 * scale));
        winrt::com_ptr<ID2D1Bitmap> icon;
        winrt::com_ptr<IShellItemImageFactory> imageFactory;
        if (d->first && SUCCEEDED(d->first->QueryInterface(
                            IID_PPV_ARGS(imageFactory.put())))) {
            icon = CreateImageFactoryBitmap(rt.get(), imageFactory.get(),
                                            iconPx, SIIGBF_BIGGERSIZEOK);
        }

        Palette palette = GetPalette();
        COLORREF neutral = g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
        auto fill = [&](D2D1_RECT_F rect, D2D1_COLOR_F color, float radius) {
            brush->SetColor(color);
            rt->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius),
                                     brush.get());
        };
        auto stroke = [&](D2D1_RECT_F rect, float radius) {
            brush->SetColor(ColorF(neutral, g_darkMode ? 0.12f : 0.1f));
            D2D1_RECT_F inner{rect.left + 0.5f, rect.top + 0.5f,
                              rect.right - 0.5f, rect.bottom - 0.5f};
            rt->DrawRoundedRectangle(D2D1::RoundedRect(inner, radius, radius),
                                     brush.get(), 1);
        };
        float tileLeft = (widthDip - tileW) / 2 + kDragImageMargin;
        D2D1_RECT_F r{tileLeft, kDragImageMargin, tileLeft + kHomeTileW,
                      kDragImageMargin + kHomeTileH};

        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));
        // Like the Home page's dragged tile, translucent over the panel; here
        // the panel color is part of the tile, so it reads on any backdrop.
        rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                            D2D1::IdentityMatrix(), 0.9f),
                      nullptr);
        fill(r, palette.panel, 8);
        fill(r, palette.selectedFill, 8);
        stroke(r, 8);
        float cx = (r.left + r.right) / 2;
        ID2D1Bitmap* iconBitmap = icon.get();
        if (iconBitmap) {
            D2D1_SIZE_U px = iconBitmap->GetPixelSize();
            float fit = std::min(40.0f / std::max(1u, px.width),
                                 40.0f / std::max(1u, px.height));
            float w = px.width * fit;
            float h = px.height * fit;
            float top = r.top + 12 + (40 - h) / 2;
            rt->DrawBitmap(iconBitmap, {cx - w / 2, top, cx + w / 2, top + h},
                           1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else if (g_text.icon32) {
            brush->SetColor(palette.textSecondary);
            PCWSTR glyph = L"\uE8A5";  // Document.
            rt->DrawText(glyph, 1, g_text.icon32.get(),
                         {cx - 24, r.top + 8, cx + 24, r.top + 56},
                         brush.get());
        }
        if (!d->name.empty() && g_text.tile) {
            brush->SetColor(palette.text);
            rt->DrawText(d->name.c_str(), static_cast<UINT32>(d->name.size()),
                         g_text.tile.get(),
                         {r.left + 6, r.top + 60, r.right - 6, r.top + 82},
                         brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        rt->PopLayer();

        if (d->count > 1 && g_text.tile) {
            WCHAR text[16];
            swprintf_s(text, ARRAYSIZE(text), L"%u", d->count);
            float badgeW = std::max(24.0f, 12.0f + 7.0f * wcslen(text));
            D2D1_RECT_F badge{r.right - badgeW + 10, r.top - 8, r.right + 10,
                              r.top + 12};
            fill(badge, ColorF(SelectionColor(), 1.0f), 10);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
            rt->DrawText(text, static_cast<UINT32>(wcslen(text)),
                         g_text.tile.get(), badge, brush.get(),
                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }

        if (layout) {
            float top = r.bottom + kDragCaptionGap;
            float left = (widthDip - captionW) / 2;
            D2D1_RECT_F pill{left, top, left + captionW, top + kDragCaptionH};
            D2D1_COLOR_F back = palette.panel;
            back.a = 0.95f;
            fill(pill, back, 6);
            fill(pill, palette.selectedFill, 6);
            stroke(pill, 6);
            brush->SetColor(palette.text);
            rt->DrawTextLayout({left + 10, top}, layout.get(), brush.get(),
                               D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        drawn = SUCCEEDED(rt->EndDraw());
    }

    if (drawn) {
        float tileCenter = widthDip / 2;
        d->hotspot = {static_cast<LONG>(tileCenter * scale),
                      static_cast<LONG>((kDragImageMargin + 58) * scale)};
        d->size = {static_cast<LONG>(width), static_cast<LONG>(height)};
        POINT cursor{};
        GetCursorPos(&cursor);
        POINT dst{cursor.x - d->hotspot.x, cursor.y - d->hotspot.y};
        POINT src{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(d->hWnd, screen, &dst, &d->size, dc, &src, 0,
                            &blend, ULW_ALPHA);
        d->rendered = true;
    }
    SelectObject(dc, old);
    DeleteObject(dib);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

void MoveDragImage(DragImage* d) {
    std::wstring caption = ReadDropDescription(d->data.get());
    if (!d->rendered || caption != d->caption) {
        d->caption = std::move(caption);
        RenderDragImage(d);
        if (d->rendered)
            ShowWindow(d->hWnd, SW_SHOWNOACTIVATE);
        return;
    }
    POINT cursor{};
    GetCursorPos(&cursor);
    SetWindowPos(d->hWnd, HWND_TOPMOST, cursor.x - d->hotspot.x,
                 cursor.y - d->hotspot.y, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void CloakWindow(HWND hWnd, bool cloak) {
    BOOL value = cloak;
    auto set = DwmSetWindowAttribute_Original ? DwmSetWindowAttribute_Original
                                              : DwmSetWindowAttribute;
    set(hWnd, DWMWA_CLOAK, &value, sizeof(value));
}

// Windows' drag image windows of this process.
std::vector<HWND> SystemDragImageWindows() {
    std::vector<HWND> result;
    EnumWindows(
        [](HWND hWnd, LPARAM param) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (pid == GetCurrentProcessId() &&
                IsWindowClass(hWnd, L"SysDragImage")) {
                reinterpret_cast<std::vector<HWND>*>(param)->push_back(hWnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

// Wraps File Explorer's drop source to move the window with the pointer.
class DragImageDropSource : public IDropSource {
   public:
    DragImageDropSource(IDropSource* inner, DragImage* image)
        : image(image) {
        this->inner.copy_from(inner);
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppv) override {
        if (!ppv)
            return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IDropSource) {
            *ppv = static_cast<IDropSource*>(this);
            AddRef();
            return S_OK;
        }
        // IDropSourceNotify and the like go to File Explorer's.
        return inner->QueryInterface(riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --refs;
        if (!count)
            delete this;
        return count;
    }
    HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL escape,
                                                DWORD keys) override {
        return inner->QueryContinueDrag(escape, keys);
    }
    HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD effect) override {
        if (image && image->hWnd)
            MoveDragImage(image);
        return inner->GiveFeedback(effect);
    }

    DragImage* image;

   private:
    std::atomic<ULONG> refs{1};
    winrt::com_ptr<IDropSource> inner;
};

LRESULT CALLBACK DragImageWndProc(HWND hWnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    if (msg == WM_NCHITTEST)
        return HTTRANSPARENT;
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

// The File Explorer window a drag on this thread starts from, if any.
HWND DragSourceExplorerWindow() {
    HWND hWnd = GetForegroundWindow();
    if (!hWnd ||
        GetWindowThreadProcessId(hWnd, nullptr) != GetCurrentThreadId()) {
        return nullptr;
    }
    return IsWindowClass(hWnd, L"CabinetWClass") ? hWnd : nullptr;
}

// Sets the drag up, or returns false to leave it to Windows.
bool BeginDragImage(DragImage* d, IDataObject* data) {
    HWND explorer = DragSourceExplorerWindow();
    if (!explorer)
        return false;
    winrt::com_ptr<IShellItemArray> items;
    DWORD count = 0;
    if (FAILED(SHCreateShellItemArrayFromDataObject(
            data, IID_PPV_ARGS(items.put()))) ||
        FAILED(items->GetCount(&count)) || count == 0 ||
        FAILED(items->GetItemAt(0, d->first.put()))) {
        return false;
    }
    PWSTR display = nullptr;
    if (SUCCEEDED(d->first->GetDisplayName(SIGDN_NORMALDISPLAY, &display)) &&
        display) {
        d->name = display;
        CoTaskMemFree(display);
    }
    d->count = count;
    d->data.copy_from(data);
    UINT dpi = GetDpiForWindow(explorer);
    d->scale = (dpi ? dpi : 96) / 96.0f;

    if (!g_dragImageClassRegistered.exchange(true)) {
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = DragImageWndProc;
        wc.hInstance = GetCurrentModuleHandle();
        wc.lpszClassName = kDragImageClassName;
        RegisterClassExW(&wc);
    }
    d->hWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        kDragImageClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        GetCurrentModuleHandle(), nullptr);
    if (!d->hWnd)
        return false;

    g_customDrags++;
    d->cloaked = SystemDragImageWindows();
    for (HWND hWnd : d->cloaked)
        CloakWindow(hWnd, true);
    MoveDragImage(d);
    return true;
}

void EndDragImage(DragImage* d) {
    if (d->hWnd)
        DestroyWindow(d->hWnd);
    d->hWnd = nullptr;
    if (--g_customDrags == 0) {
        for (HWND hWnd : SystemDragImageWindows())
            CloakWindow(hWnd, false);
    }
}

// Called for each new window: one Windows creates for a drag the mod shows.
void OnWindowCreatedForDrag(HWND hWnd) {
    if (g_customDrags > 0 && IsWindowClass(hWnd, L"SysDragImage"))
        CloakWindow(hWnd, true);
}

using DoDragDrop_t = decltype(&DoDragDrop);
DoDragDrop_t DoDragDrop_Original;
HRESULT WINAPI DoDragDrop_Hook(LPDATAOBJECT data,
                               LPDROPSOURCE source,
                               DWORD okEffects,
                               LPDWORD effect) {
    if (!g_settings.homeStyleDragImage || g_unloading || !data || !source)
        return DoDragDrop_Original(data, source, okEffects, effect);
    DragImage image;
    if (!BeginDragImage(&image, data))
        return DoDragDrop_Original(data, source, okEffects, effect);
    auto* wrapper = new DragImageDropSource(source, &image);
    HRESULT hr = DoDragDrop_Original(data, wrapper, okEffects, effect);
    wrapper->image = nullptr;
    wrapper->Release();
    EndDragImage(&image);
    return hr;
}

void PaintBackdropTint(Painter& p) {
    WindowState* s = p.s;
    if (p.palette.tint.a <= 0)
        return;
    // The island draws the tint itself where it has it.
    int tintTop = s->islandTinted  ? s->tabTop
                  : s->tabRowTinted ? s->zoneTop
                                    : 0;
    RECT parts[] = {
        {s->asideW, s->zoneTop, s->panelRight, s->panelTop},
        {0, std::max(AreaTop(s), tintTop), s->asideW, s->clientH},
        {s->panelRight, std::max(AreaTop(s), tintTop), s->clientW,
         s->clientH},
        {s->asideW, s->panelBottom, s->panelRight, s->clientH},
        s->xamlToggle ? RECT{} : s->toggleRect,
    };
    for (auto const& part : parts) {
        RECT r = part;
        r.top = std::max<LONG>(r.top, tintTop);
        if (r.right <= r.left || r.bottom <= r.top)
            continue;
        p.Fill({PxToDip(s, r.left), PxToDip(s, r.top), PxToDip(s, r.right),
                PxToDip(s, r.bottom)},
               p.palette.tint, 0);
    }
}

COLORREF NeutralColor();

// The split view's gap between the panes, with the same tint as around the
// panel, the other pane's folder name and the active pane's border.
void PaintSplit(Painter& p) {
    WindowState* s = p.s;
    if (!s->splitOn)
        return;
    auto dip = [s](RECT const& r) {
        return D2D1_RECT_F{PxToDip(s, r.left), PxToDip(s, r.top),
                           PxToDip(s, r.right), PxToDip(s, r.bottom)};
    };
    float radius = static_cast<float>(g_settings.panelRadius);

    // The gap: the backdrop between the two panels, tinted like around them.
    if (!IsRectEmpty(&s->dividerRect)) {
        D2D1_COLOR_F color =
            s->translucent ? p.palette.tint
                           : ColorF(g_darkMode ? RGB(0x20, 0x20, 0x20)
                                               : RGB(0xEE, 0xEE, 0xEE));
        RECT gap = s->dividerRect;
        // Above the file lists, the panels' own corners are drawn by
        // PaintTranslucentPanel; the tint only goes between them.
        if (color.a > 0)
            p.Fill(dip(gap), color, 0);
        if (s->dividerDragging) {
            D2D1_RECT_F r = dip(gap);
            float cx = (r.left + r.right) / 2;
            float cy = (r.top + r.bottom) / 2;
            p.Fill({cx - 1, cy - 14, cx + 1, cy + 14},
                   ColorF(NeutralColor(), 0.45f), 1);
        }
    }

    // The focused pane's border, in the accent color.
    if (s->focusPane >= 0 && s->focusPane <= 1) {
        RECT focused = PanelShape(s, s->focusPane);
        float width = PxToDip(s, BorderWidth(s));
        D2D1_RECT_F r = dip(focused);
        r = {r.left + width / 2, r.top + width / 2, r.right - width / 2,
             r.bottom - width / 2};
        p.brush->SetColor(
            ColorF(ThemeAccent(g_settings.theme, g_accentColor.load())));
        float corner = std::max(0.0f, radius - width / 2);
        p.rt->DrawRoundedRectangle(D2D1::RoundedRect(r, corner, corner),
                                   p.brush, width);
    }
}

void Paint(WindowState* s, HDC hdc, RECT const& paintRect) {
    RECT client;
    GetClientRect(s->overlay, &client);
    if (IsRectEmpty(&client))
        return;
    // Everything is still laid out (the hit list is rebuilt), but Direct2D
    // renders and reads back only the invalid part.
    RECT dirty;
    if (!IntersectRect(&dirty, &client, &paintRect))
        return;
    ULONGLONG startTime = GetTickCount64();

    BP_PAINTPARAMS params{sizeof(params), BPPF_ERASE, nullptr, nullptr};
    HDC memDc = nullptr;
    HPAINTBUFFER buffer = BeginBufferedPaint(hdc, &client, BPBF_TOPDOWNDIB,
                                             &params, &memDc);
    if (!buffer)
        return;

    if (!s->rt) {
        // Software: a hardware DC target reads the whole bound area back from
        // the GPU on every paint, which made dragging on the Home page lag.
        auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (FAILED(g_d2dFactory->CreateDCRenderTarget(&properties,
                                                      s->rt.put()))) {
            s->rt = nullptr;
        } else {
            s->rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0),
                                         s->brush.put());
            s->bitmaps.clear();
            s->homeBitmaps.clear();
        }
    }

    if (s->rt && s->brush && SUCCEEDED(s->rt->BindDC(memDc, &dirty))) {
        s->rt->SetDpi(static_cast<float>(s->dpi), static_cast<float>(s->dpi));
        s->rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        s->rt->BeginDraw();
        // The target's origin is the dirty rect's corner; keep drawing in
        // client coordinates.
        s->rt->SetTransform(D2D1::Matrix3x2F::Translation(
            -PxToDip(s, dirty.left), -PxToDip(s, dirty.top)));
        s->rt->Clear(D2D1::ColorF(0, 0, 0, 0));

        Painter painter{s, s->rt.get(), s->brush.get(), GetPalette()};
        s->hits.clear();
        PaintBackdropTint(painter);
        if (s->translucent)
            PaintTranslucentPanel(painter);
        PaintStatusBar(painter);
        PaintSplit(painter);
        if (s->homeOpen)
            PaintHome(painter);
        if (!IsRectEmpty(&s->toggleRect) && !s->xamlToggle) {
            PaintToggle(painter, {PxToDip(s, s->toggleRect.left),
                                  PxToDip(s, s->toggleRect.top),
                                  PxToDip(s, s->toggleRect.right),
                                  PxToDip(s, s->toggleRect.bottom)});
        }
        float width = PxToDip(s, s->asideW);
        float top = PxToDip(s, SidebarTop(s));
        float bottom = PxToDip(s, s->clientH);
        if (s->collapsed)
            PaintSidebarRail(painter, width, top, bottom);
        else
            PaintSidebarExpanded(painter, width, top, bottom);

        if (s->rt->EndDraw() == D2DERR_RECREATE_TARGET) {
            s->bitmaps.clear();
            s->homeBitmaps.clear();
            s->brush = nullptr;
            s->rt = nullptr;
        }
    }

    if (s->translucent) {
        GdiFlush();
        PaintPanelOverGlass(s, buffer, dirty);
    }
    EndBufferedPaint(buffer, TRUE);
    ULONGLONG elapsed = GetTickCount64() - startTime;
    if (elapsed >= 16) {
        Wh_Log(L"Slow overlay paint: %llu ms for %dx%d", elapsed,
               dirty.right - dirty.left, dirty.bottom - dirty.top);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Settings window
//
// A WinUI 3 window laid out like the settings window of Explorer Command Bar:
// a navigation pane with the mod name, the pages, Import / Export, Donate and
// the credit line, and a content area with a card per setting and a footer
// with Save. It runs on the thread of the File Explorer window it was opened
// from, which already has WinUI set up: WinUI can't be initialized on a
// thread of the mod's own in File Explorer.

namespace SettingsUi {

namespace muxh = winrt::Microsoft::UI::Xaml::Hosting;
namespace muxd = winrt::Microsoft::UI::Xaml::Documents;
namespace wdj = winrt::Windows::Data::Json;

constexpr WCHAR kClassName[] = L"ExplorerNewLookSettings_" WH_MOD_ID;
constexpr WCHAR kModRegistryPath[] =
    L"SOFTWARE\\Windhawk\\Engine\\Mods\\" WH_MOD_ID;
constexpr WCHAR kModName[] = L"Explorer New Look";
constexpr WCHAR kDonateUrl[] = L"https://buymeacoffee.com/widget/page/danrotaru";
constexpr WCHAR kHomepageUrl[] = L"https://dan13.me/?utm_source=" WH_MOD_ID;

constexpr UINT kMsgSaved = WM_APP + 20;
constexpr UINT kMsgClose = WM_APP + 21;
constexpr UINT kMsgPickColor = WM_APP + 22;
constexpr UINT kMsgImport = WM_APP + 23;
constexpr UINT kMsgExport = WM_APP + 24;
constexpr UINT kMsgBrowseCommand = WM_APP + 25;
constexpr UINT kMsgBrowseIcon = WM_APP + 26;
constexpr UINT kMsgBrowseFolder = WM_APP + 27;

////////////////////////////////////////////////////////////////////////////////
// The settings, page by page

// Used as a field's glyph for the git branch icon of the bottom bar (see
// MakeGitIcon).
constexpr WCHAR kGitGlyph[] = L"git";

enum class Kind { Page, Header, Bool, Int, Choice, Color, Folder, Font, MenuItems };

struct Choice {
    PCWSTR value;
    PCWSTR label;
};

const Choice kBackdropChoices[] = {
    {L"mica", L"Mica"},
    {L"micaAlt", L"Mica Alt"},
    {L"acrylic", L"Acrylic"},
    {L"default", L"Keep File Explorer's backdrop"},
};

// In the order of kThemes.
const Choice kThemeChoices[] = {
    {L"windows", L"Windows"}, {L"arkeOrange", L"Arke orange"},
    {L"blue", L"Blue"},       {L"indigo", L"Indigo"},
    {L"purple", L"Purple"},   {L"pink", L"Pink"},
    {L"red", L"Red"},         {L"amber", L"Amber"},
    {L"green", L"Green"},     {L"teal", L"Teal"},
    {L"graphite", L"Graphite"}, {L"ocean", L"Ocean"},
    {L"forest", L"Forest"},   {L"sunset", L"Sunset"},
    {L"midnight", L"Midnight"}, {L"mocha", L"Mocha"},
    {L"darken", L"Darken"},   {L"explorer", L"File Explorer"},
    {L"onyx", L"Onyx"},       {L"slate", L"Slate"},
};

static_assert(ARRAYSIZE(kThemeChoices) == ARRAYSIZE(kThemes));

const Choice kPanelStyleChoices[] = {
    {L"dark", L"Dark"},
    {L"light", L"Light"},
};

const Choice kDefaultFolderChoices[] = {
    {L"explorer", L"File Explorer's setting"},
    {L"home", L"Home"},
    {L"thisPC", L"This PC"},
    {L"custom", L"A specific folder"},
};

const Choice kLayoutChoices[] = {
    {L"grid", L"Grid of tiles"},
    {L"list", L"List"},
};

// A page starts with a Page entry (key = its tag) and runs until the next.
struct Field {
    Kind kind;
    PCWSTR key;
    PCWSTR title;
    PCWSTR description;
    PCWSTR glyph;
    int min;
    int max;
    const Choice* choices;
    int choiceCount;
};

constexpr Field Page(PCWSTR tag,
                     PCWSTR title,
                     PCWSTR description,
                     PCWSTR glyph) {
    return {Kind::Page, tag, title, description, glyph, 0, 0, nullptr, 0};
}

constexpr Field Header(PCWSTR title) {
    return {Kind::Header, nullptr, title, nullptr, nullptr, 0, 0, nullptr, 0};
}

constexpr Field Bool(PCWSTR key,
                     PCWSTR title,
                     PCWSTR description,
                     PCWSTR glyph) {
    return {Kind::Bool, key, title, description, glyph, 0, 1, nullptr, 0};
}

constexpr Field Int(PCWSTR key,
                    PCWSTR title,
                    PCWSTR description,
                    PCWSTR glyph,
                    int min,
                    int max) {
    return {Kind::Int, key, title, description, glyph, min, max, nullptr, 0};
}

template <size_t N>
constexpr Field Pick(PCWSTR key,
                     PCWSTR title,
                     PCWSTR description,
                     PCWSTR glyph,
                     const Choice (&choices)[N]) {
    return {Kind::Choice, key,     title, description, glyph,
            0,            0,       choices, (int)N};
}

constexpr Field Color(PCWSTR key,
                      PCWSTR title,
                      PCWSTR description,
                      PCWSTR glyph) {
    return {Kind::Color, key, title, description, glyph, 0, 0, nullptr, 0};
}

// A path, with a button which opens a folder picker.
constexpr Field Folder(PCWSTR key,
                       PCWSTR title,
                       PCWSTR description,
                       PCWSTR glyph) {
    return {Kind::Folder, key, title, description, glyph, 0, 0, nullptr, 0};
}

// A font family, chosen from the installed fonts.
constexpr Field Font(PCWSTR key,
                     PCWSTR title,
                     PCWSTR description,
                     PCWSTR glyph) {
    return {Kind::Font, key, title, description, glyph, 0, 0, nullptr, 0};
}

// The list of the custom context menu items, edited on its own.
constexpr Field MenuList() {
    return {Kind::MenuItems, nullptr, nullptr, nullptr, nullptr, 0, 0, nullptr, 0};
}

// The installed font families, sorted, without the vertical (@) ones.
std::vector<std::wstring> InstalledFontFamilies() {
    std::set<std::wstring> names;
    HDC dc = GetDC(nullptr);
    if (dc) {
        LOGFONTW filter{};
        filter.lfCharSet = DEFAULT_CHARSET;
        EnumFontFamiliesExW(
            dc, &filter,
            [](const LOGFONTW* font, const TEXTMETRICW*, DWORD,
               LPARAM param) -> int {
                if (font->lfFaceName[0] && font->lfFaceName[0] != L'@') {
                    reinterpret_cast<std::set<std::wstring>*>(param)->insert(
                        font->lfFaceName);
                }
                return 1;
            },
            reinterpret_cast<LPARAM>(&names), 0);
        ReleaseDC(nullptr, dc);
    }
    std::vector<std::wstring> sorted(names.begin(), names.end());
    std::sort(sorted.begin(), sorted.end(),
              [](std::wstring const& a, std::wstring const& b) {
                  return _wcsicmp(a.c_str(), b.c_str()) < 0;
              });
    return sorted;
}

const Field kFields[] = {
    Page(L"layout", L"Layout",
         L"New windows and tabs, the navigation buttons, what is shown at the "
         L"bottom of the panel and the mouse.",
         L"\xE8A9"),
    Header(L"New windows and tabs"),
    Pick(L"defaultFolder", L"Default folder",
         L"What new File Explorer windows and tabs open to, instead of the "
         L"folder set in File Explorer's \"Open File Explorer to\" option.",
         L"\xE80F", kDefaultFolderChoices),
    Folder(L"defaultFolderPath", L"Specific folder",
           L"A path or a shell: location; environment variables such as "
           L"%USERPROFILE% can be used.",
           L"\xE8B7"),
    Bool(L"singleWindow", L"Use a single File Explorer window",
         L"Folders opened from outside File Explorer open as tabs of the "
         L"open window.",
         L"\xE8A7"),
    Header(L"Navigation buttons"),
    Bool(L"navButtonsInSidebar", L"Navigation buttons in the sidebar",
         L"Moves the back, forward, up and refresh buttons next to Home in "
         L"the sidebar, making the address bar longer.",
         L"\xE72B"),
    Int(L"navButtonGap", L"Gap between the navigation buttons",
        L"Extra space between the back, forward, up and refresh buttons, in "
        L"pixels. Negative values bring them closer together.",
        L"\xE72A", -24, 32),
    Header(L"Bottom of the panel"),
    Bool(L"showStatusBar", L"Show the item count",
         L"The item count and selection size, replacing File Explorer's "
         L"status bar.",
         L"\xE946"),
    Bool(L"showGitBranch", L"Show the git branch",
         L"The Git icon and the branch of the current folder in the bottom "
         L"left corner of the panel, when Git is installed and the folder is "
         L"in a Git repository.",
         kGitGlyph),
    Bool(L"showViewButtons", L"Show the view buttons",
         L"Details and Large icons buttons in the bottom right corner of the "
         L"panel (not shown in This PC).",
         L"\xE8FD"),
    Bool(L"showSplitButton", L"Show the split view button (beta)",
         L"A button in the bottom right corner of the panel which shows two "
         L"folders side by side. Still in testing.",
         L"\xE89A"),
    Header(L"Mouse"),
    Bool(L"doubleClickUp", L"Double-click empty space to go up",
         L"A double-click on an empty part of the file list opens the parent "
         L"folder.",
         L"\xE74A"),

    Page(L"appearance", L"Appearance",
         L"The backdrop of the window, the content panel and its separators, "
         L"the selection, the row padding and the drive bars of This PC.",
         L"\xE790"),
    // Shown as a gallery of tiles under a "Themes" header.
    Pick(L"theme", L"Theme",
         L"The accent color and the tint of the sidebar, the top bar and the "
         L"file list. Choosing one resets the panel and selection colors.",
         L"\xE790", kThemeChoices),
    Header(L"Backdrop"),
    Pick(L"backdrop", L"Window backdrop", L"", L"\xE771", kBackdropChoices),
    Int(L"backdropDarkness", L"Backdrop darkness",
        L"Darkens (or in light mode lightens) the backdrop behind the sidebar "
        L"and the tabs, in percent.",
        L"\xE793", 0, 90),
    Header(L"Panel"),
    Pick(L"panelStyle", L"Panel style",
         L"The backdrop shows through the panel, including the file list "
         L"(dark mode). Dark: darker than the backdrop. Light: a bit lighter.",
         L"\xE790", kPanelStyleChoices),
    Int(L"panelDarkness", L"Panel darkness",
        L"For the Dark panel style, in percent.", L"\xE793", 0, 90),
    Color(L"panelColor", L"Panel color",
          L"Background of the panel. Auto matches the file list (191919 in "
          L"dark mode, FFFFFF in light mode).",
          L"\xE771"),
    Int(L"panelRadius", L"Panel corner radius", L"In pixels at 100% scaling.",
        L"\xE739", 0, 24),
    Int(L"panelGap", L"Panel spacing",
        L"Space between the content panel and the right and bottom edges of "
        L"the window, in pixels at 100% scaling.",
        L"\xE740", 0, 48),
    Bool(L"headerInPanel",
         L"Move the address bar and command bar into the panel",
         L"Uses File Explorer's own address bar and command bar, and draws "
         L"the tabs as rounded pills.",
         L"\xE71B"),
    Header(L"Panel separators"),
    Bool(L"separators.afterNavigationBar",
         L"Between the address bar and the command bar", L"", L"\xE76F"),
    Bool(L"separators.afterCommandBar", L"Below the command bar", L"",
         L"\xE76F"),
    Header(L"Selection"),
    Bool(L"selection.rounded", L"Rounded selection",
         L"Hover, selection and focus are drawn as rounded rectangles.",
         L"\xE762"),
    Int(L"selection.radius", L"Selection corner radius",
        L"In pixels at 100% scaling.", L"\xE739", 0, 12),
    Color(L"selection.color", L"Selection color",
          L"Auto uses the Windows accent color.", L"\xE790"),
    Bool(L"selection.roundedMarquee", L"Rounded drag-selection rectangle",
         L"", L"\xE8B3"),
    Header(L"Item font"),
    Font(L"itemFont", L"Font family",
         L"The font of the file list.",
         L"\xE8D2"),
    Int(L"itemFontSize", L"Font size",
        L"In points. 0 keeps File Explorer's size.", L"\xE8E9", 0, 36),
    Header(L"Item padding"),
    Int(L"itemPadding.left", L"Left",
        L"Added inside each row of the Details and List views, in pixels at "
        L"100% scaling. 0 keeps File Explorer's spacing.",
        L"\xE76B", 0, 48),
    Int(L"itemPadding.right", L"Right", L"", L"\xE76C", 0, 48),
    Int(L"itemPadding.top", L"Top", L"", L"\xE70E", 0, 24),
    Int(L"itemPadding.bottom", L"Bottom", L"", L"\xE70D", 0, 24),
    Header(L"This PC"),
    Bool(L"modernDriveBars", L"Modern drive usage bars",
         L"Draws the drive usage bars in This PC as thin rounded bars in the "
         L"accent color.",
         L"\xEDA2"),
    Header(L"Dragging"),
    Bool(L"homeStyleDragImage", L"Home-style drag image",
         L"Files and folders dragged from the file list follow the pointer as "
         L"a rounded tile with their icon and name, like on the Home page, "
         L"instead of File Explorer's white box.",
         L"\xE7C2"),

    Page(L"sidebar", L"Sidebar",
         L"The size of the Mica sidebar, what it shows and its separators.",
         L"\xE90C"),
    Int(L"sidebarWidth", L"Width",
        L"In pixels at 100% scaling.", L"\xE799", 120, 600),
    Header(L"Favorites"),
    Bool(L"sidebar.showFavorites", L"Show favorites",
         L"The folders pinned to Quick access.", L"\xE734"),
    Bool(L"sidebar.showFavoritesLabel", L"Show the Favorites label", L"",
         L"\xE8D2"),
    Pick(L"sidebar.favoritesLayout", L"Favorites layout", L"", L"\xE8A9",
         kLayoutChoices),
    Int(L"sidebar.favoriteColumns", L"Favorite columns",
        L"For the grid layout.", L"\xE80A", 1, 6),
    Bool(L"sidebar.favoriteLabels", L"Show favorite names",
         L"For the grid layout. Hidden names show as tooltips.", L"\xE8AC"),
    Bool(L"sidebar.favoriteSpecialIcons", L"Show special icons",
         L"Colored icons for Desktop, Downloads, Documents, Pictures, Videos "
         L"and Music instead of the regular folder icons.",
         L"\xE790"),
    Header(L"Sections"),
    Bool(L"sidebar.showHome", L"Show Home",
         L"The Home button at the top of the sidebar, and the separator "
         L"below it.",
         L"\xE80F"),
    Bool(L"sidebar.showDrives", L"Show This PC", L"This PC and its drives.",
         L"\xEDA2"),
    Bool(L"sidebar.showUserFolder", L"Show the user item in This PC",
         L"Your user name in the sidebar's This PC group, above the drives. "
         L"Click it to open your profile folder.",
         L"\xE77B"),
    Bool(L"sidebar.showShelf", L"Show the shelf",
         L"A temporary holding area for files.", L"\xE7B8"),
    Bool(L"showSettings", L"Show the Settings button",
         L"Opens this window. When hidden, the settings can still be changed "
         L"in Windhawk.",
         L"\xE713"),
    Header(L"Separators"),
    Bool(L"separators.afterHome", L"After Home", L"", L"\xE76F"),
    Bool(L"separators.afterFavorites", L"After the favorites", L"",
         L"\xE76F"),

    Page(L"customMenu", L"Custom Context Menu",
         L"Hold Alt and right-click in the file list to show your own menu "
         L"instead of File Explorer's. It works on the selected items, or on "
         L"the current folder when nothing is selected.",
         L"\xE712"),
    Bool(L"customMenu", L"Custom context menu (Alt+right-click)",
         L"Show the menu below on Alt+right-click. A normal right-click still "
         L"shows File Explorer's menu.",
         L"\xE8FD"),
    Bool(L"customMenuMiddleClick", L"Open it with a middle-click",
         L"Shows the menu without holding Alt, replacing File Explorer's "
         L"middle-click (open in a new tab). Needs the menu to be on.",
         L"\xE962"),
    Header(L"Items"),
    MenuList(),
    Header(L"Windows context menu"),
    Bool(L"defaultMenuCtrlAlt",
         L"Windows context menu (Ctrl+Alt+right-click)",
         L"Hold Ctrl+Alt and right-click in the file list to show File "
         L"Explorer's own context menu instead of the one of a "
         L"menu-replacing extension such as Nilesoft Shell.",
         L"\xE8FD"),
};

constexpr int kFieldCount = ARRAYSIZE(kFields);

bool IsValueField(Field const& field) {
    return field.kind != Kind::Page && field.kind != Kind::Header &&
           field.kind != Kind::MenuItems;
}

bool IsStringField(Field const& field) {
    return field.kind == Kind::Choice || field.kind == Kind::Color ||
           field.kind == Kind::Folder || field.kind == Kind::Font;
}

struct Value {
    int number = 0;
    std::wstring text;
    bool operator==(Value const&) const = default;
};

using Values = std::vector<Value>;

// The defaults of the settings, as in the settings block at the top.
struct FieldDefault {
    PCWSTR key;
    int number;
    PCWSTR text;
};

const FieldDefault kFieldDefaults[] = {
    {L"sidebarWidth", 200, L""},
    {L"theme", 0, L"windows"},
    {L"backdrop", 0, L"mica"},
    {L"backdropDarkness", 15, L""},
    {L"panelStyle", 0, L"dark"},
    {L"panelDarkness", 65, L""},
    {L"panelGap", 4, L""},
    {L"panelRadius", 8, L""},
    {L"panelColor", 0, L""},
    {L"headerInPanel", 1, L""},
    {L"showStatusBar", 1, L""},
    {L"showGitBranch", 1, L""},
    {L"showViewButtons", 1, L""},
    {L"showSplitButton", 0, L""},
    {L"navButtonsInSidebar", 0, L""},
    {L"navButtonGap", -10, L""},
    {L"sidebar.showHome", 1, L""},
    {L"sidebar.showFavorites", 1, L""},
    {L"sidebar.showFavoritesLabel", 0, L""},
    {L"sidebar.favoritesLayout", 0, L"grid"},
    {L"sidebar.favoriteColumns", 3, L""},
    {L"sidebar.favoriteLabels", 1, L""},
    {L"sidebar.favoriteSpecialIcons", 1, L""},
    {L"sidebar.showDrives", 1, L""},
    {L"sidebar.showUserFolder", 0, L""},
    {L"sidebar.showShelf", 1, L""},
    {L"showSettings", 1, L""},
    {L"separators.afterHome", 1, L""},
    {L"separators.afterFavorites", 0, L""},
    {L"separators.afterNavigationBar", 0, L""},
    {L"separators.afterCommandBar", 1, L""},
    {L"itemFont", 0, L""},
    {L"itemFontSize", 0, L""},
    {L"itemPadding.left", 2, L""},
    {L"itemPadding.right", 2, L""},
    {L"itemPadding.top", 4, L""},
    {L"itemPadding.bottom", 4, L""},
    {L"selection.rounded", 1, L""},
    {L"selection.radius", 6, L""},
    {L"selection.color", 0, L""},
    {L"selection.roundedMarquee", 1, L""},
    {L"modernDriveBars", 1, L""},
    {L"homeStyleDragImage", 1, L""},
    {L"doubleClickUp", 1, L""},
    {L"defaultFolder", 0, L"explorer"},
    {L"defaultFolderPath", 0, L""},
    {L"singleWindow", 0, L""},
    {L"customMenu", 1, L""},
    {L"customMenuMiddleClick", 0, L""},
    {L"defaultMenuCtrlAlt", 1, L""},
};

// False for a field without a known default (no reset button then).
bool GetDefaultValue(Field const& field, Value* value) {
    if (!IsValueField(field))
        return false;
    for (auto const& entry : kFieldDefaults) {
        if (wcscmp(entry.key, field.key) == 0) {
            *value = {};
            if (IsStringField(field))
                value->text = entry.text;
            else
                value->number = entry.number;
            return true;
        }
    }
    return false;
}

// The default as shown in the tooltip of the reset button.
std::wstring DescribeDefaultValue(Field const& field, Value const& value) {
    switch (field.kind) {
        case Kind::Bool:
            return value.number ? L"On" : L"Off";
        case Kind::Int:
            return std::to_wstring(value.number);
        case Kind::Choice:
            for (int i = 0; i < field.choiceCount; i++) {
                if (value.text == field.choices[i].value)
                    return field.choices[i].label;
            }
            return value.text;
        case Kind::Color:
            return value.text.empty() ? L"Auto" : value.text;
        case Kind::Folder:
            return value.text.empty() ? L"Empty" : value.text;
        case Kind::Font:
            return value.text.empty() ? L"File Explorer's font" : value.text;
        default:
            return L"";
    }
}

Values LoadValues() {
    Values values(kFieldCount);
    for (int i = 0; i < kFieldCount; i++) {
        auto const& field = kFields[i];
        if (!IsValueField(field))
            continue;
        if (IsStringField(field)) {
            PCWSTR text = Wh_GetStringSetting(field.key);
            values[i].text = text;
            Wh_FreeStringSetting(text);
        } else {
            values[i].number = Wh_GetIntSetting(field.key);
            // A section shown or hidden from the sidebar's menu.
            for (auto const& section : kSidebarSections) {
                if (wcscmp(section.key, field.key) != 0)
                    continue;
                int shown = SidebarSectionOverride(section.key,
                                                   values[i].number != 0);
                if (shown >= 0)
                    values[i].number = shown;
            }
        }
    }
    return values;
}

////////////////////////////////////////////////////////////////////////////////
// Saving

struct RegEntry {
    std::wstring name;
    bool isString = false;
    bool isBool = false;
    DWORD number = 0;
    std::wstring text;
    bool remove = false;  // A value to delete.
};

using MenuItems = std::vector<CustomMenuItem>;

MenuItems SnapshotMenuItems() {
    std::lock_guard<std::mutex> lock(g_customMenuMutex);
    return g_customMenuItems;
}

// The default items, as in the settings of the mod.
MenuItems DefaultMenuItems() {
    auto item = [](PCWSTR name, MenuAction action, PCWSTR command,
                   PCWSTR arguments, MenuShowFor showFor, PCWSTR submenu,
                   bool admin) {
        CustomMenuItem result;
        result.name = name;
        result.action = action;
        result.command = command;
        result.arguments = arguments;
        result.showFor = showFor;
        result.submenu = submenu;
        result.admin = admin;
        return result;
    };
    auto separator = [&item]() {
        return item(L"", MenuAction::Separator, L"", L"", MenuShowFor::Always,
                    L"", false);
    };
    using A = MenuAction;
    using S = MenuShowFor;
    return {
        item(L"Open in Terminal", A::Run, L"wt.exe", L"-d \"%folder%\"",
             S::Always, L"", false),
        item(L"Command Prompt", A::Run, L"cmd.exe", L"", S::Always,
             L"Open shell here", false),
        item(L"PowerShell", A::Run, L"powershell.exe", L"-NoExit", S::Always,
             L"Open shell here", false),
        item(L"PowerShell (administrator)", A::Run, L"powershell.exe",
             L"-NoExit -Command \"Set-Location -LiteralPath '%folder%'\"",
             S::Always, L"Open shell here", true),
        item(L"Open with Notepad", A::Run, L"notepad.exe", L"\"%first%\"",
             S::Files, L"", false),
        separator(),
        item(L"Copy path", A::CopyPath, L"", L"", S::Always, L"", false),
        item(L"Copy name", A::CopyName, L"", L"", S::Selection, L"", false),
        separator(),
        item(L"New folder", A::NewFolder, L"", L"", S::NoSelection, L"",
             false),
        item(L"New text document", A::NewTextFile, L"", L"", S::NoSelection,
             L"", false),
        separator(),
        item(L"Properties", A::Properties, L"", L"", S::Always, L"", false),
    };
}

std::wstring MenuItemKey(size_t index, PCWSTR name) {
    return L"customMenuItems[" + std::to_wstring(index) + L"]." + name;
}

// The items as Windhawk stores an array: customMenuItems[i].key.
void AddMenuItemEntries(MenuItems const& items,
                        std::vector<RegEntry>& entries) {
    auto text = [&entries](size_t i, PCWSTR name, std::wstring const& value) {
        RegEntry entry;
        entry.name = MenuItemKey(i, name);
        entry.isString = true;
        for (WCHAR c : value) {
            if (c != L'\r' && c != L'\n')
                entry.text += c;
        }
        entries.push_back(std::move(entry));
    };
    for (size_t i = 0; i < items.size(); i++) {
        auto const& item = items[i];
        text(i, L"name", item.name);
        text(i, L"action", kMenuActions[(int)item.action].key);
        text(i, L"command", item.command);
        text(i, L"arguments", item.arguments);
        text(i, L"showFor", kMenuShowFor[(int)item.showFor].key);
        text(i, L"submenu", item.submenu);
        text(i, L"icon", item.icon);
        RegEntry admin;
        admin.name = MenuItemKey(i, L"admin");
        admin.isBool = true;
        admin.number = item.admin ? 1 : 0;
        entries.push_back(std::move(admin));
    }
}

// Values of items past the end (removed ones) are deleted, or they would be
// read back.
void AddStaleMenuItemRemovals(size_t itemCount,
                              std::vector<RegEntry>& entries) {
    std::wstring settingsPath = std::wstring(kModRegistryPath) + L"\\Settings";
    HKEY settingsKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, settingsPath.c_str(), 0,
                      KEY_QUERY_VALUE, &settingsKey) != ERROR_SUCCESS) {
        return;
    }
    constexpr WCHAR kPrefix[] = L"customMenuItems[";
    constexpr size_t kPrefixLength = ARRAYSIZE(kPrefix) - 1;
    for (DWORD index = 0;; index++) {
        WCHAR name[256];
        DWORD nameLength = ARRAYSIZE(name);
        LSTATUS status = RegEnumValueW(settingsKey, index, name, &nameLength,
                                       nullptr, nullptr, nullptr, nullptr);
        if (status == ERROR_MORE_DATA)
            continue;
        if (status != ERROR_SUCCESS)
            break;
        if (_wcsnicmp(name, kPrefix, kPrefixLength) != 0)
            continue;
        if (wcstoul(name + kPrefixLength, nullptr, 10) >= itemCount) {
            RegEntry entry;
            entry.name = name;
            entry.remove = true;
            entries.push_back(std::move(entry));
        }
    }
    RegCloseKey(settingsKey);
}

std::vector<RegEntry> BuildRegEntries(Values const& values,
                                      MenuItems const& items) {
    std::vector<RegEntry> entries;
    for (int i = 0; i < kFieldCount; i++) {
        auto const& field = kFields[i];
        if (!IsValueField(field))
            continue;
        RegEntry entry;
        entry.name = field.key;
        entry.isString = IsStringField(field);
        entry.isBool = field.kind == Kind::Bool;
        entry.number = (DWORD)values[i].number;
        for (WCHAR c : values[i].text) {
            if (c != L'\r' && c != L'\n')
                entry.text += c;
        }
        entries.push_back(std::move(entry));
    }
    AddMenuItemEntries(items, entries);
    return entries;
}

std::wstring EscapeRegFileString(std::wstring const& value) {
    std::wstring result;
    for (WCHAR c : value) {
        if (c == L'\\' || c == L'"')
            result += L'\\';
        result += c;
    }
    return result;
}

LSTATUS WriteDirectly(std::vector<RegEntry> const& entries, DWORD changeTime) {
    HKEY modKey;
    LSTATUS status = RegOpenKeyExW(HKEY_LOCAL_MACHINE, kModRegistryPath, 0,
                                   KEY_SET_VALUE | KEY_CREATE_SUB_KEY, &modKey);
    if (status != ERROR_SUCCESS)
        return status;
    HKEY settingsKey;
    status = RegCreateKeyExW(modKey, L"Settings", 0, nullptr, 0, KEY_SET_VALUE,
                             nullptr, &settingsKey, nullptr);
    if (status == ERROR_SUCCESS) {
        for (auto const& entry : entries) {
            if (entry.remove) {
                LSTATUS deleted =
                    RegDeleteValueW(settingsKey, entry.name.c_str());
                if (deleted != ERROR_SUCCESS && deleted != ERROR_FILE_NOT_FOUND)
                    status = deleted;
            } else if (entry.isString) {
                status = RegSetValueExW(
                    settingsKey, entry.name.c_str(), 0, REG_SZ,
                    (BYTE const*)entry.text.c_str(),
                    (DWORD)((entry.text.size() + 1) * sizeof(WCHAR)));
            } else {
                status = RegSetValueExW(settingsKey, entry.name.c_str(), 0,
                                        REG_DWORD, (BYTE const*)&entry.number,
                                        sizeof(entry.number));
            }
            if (status != ERROR_SUCCESS)
                break;
        }
        RegCloseKey(settingsKey);
    }
    if (status == ERROR_SUCCESS) {
        status = RegSetValueExW(modKey, L"SettingsChangeTime", 0, REG_DWORD,
                                (BYTE const*)&changeTime, sizeof(changeTime));
    }
    RegCloseKey(modKey);
    return status;
}

// Windhawk keeps mod settings in a registry key which File Explorer can only
// read, so unless the process happens to be elevated, the settings are
// imported with an elevated reg.exe. Bumping SettingsChangeTime makes the
// engine call Wh_ModSettingsChanged, just like a change made in Windhawk.
DWORD WriteModSettings(std::vector<RegEntry> const& entries, HWND owner) {
    HKEY modKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, kModRegistryPath, 0, KEY_READ,
                      &modKey) != ERROR_SUCCESS) {
        return ERROR_FILE_NOT_FOUND;
    }
    DWORD changeTime = 0;
    DWORD size = sizeof(changeTime);
    RegGetValueW(modKey, nullptr, L"SettingsChangeTime", RRF_RT_REG_DWORD,
                 nullptr, &changeTime, &size);
    RegCloseKey(modKey);
    DWORD newChangeTime = std::max((DWORD)time(nullptr), changeTime + 1);

    LSTATUS status = WriteDirectly(entries, newChangeTime);
    if (status != ERROR_ACCESS_DENIED)
        return status;

    std::wstring modKeyPath =
        std::wstring(L"HKEY_LOCAL_MACHINE\\") + kModRegistryPath;
    std::wstring text = L"Windows Registry Editor Version 5.00\r\n\r\n";
    text += L"[" + modKeyPath + L"\\Settings]\r\n";
    for (auto const& entry : entries) {
        text += L"\"" + EscapeRegFileString(entry.name) + L"\"=";
        if (entry.remove) {
            text += L"-";
        } else if (entry.isString) {
            text += L"\"" + EscapeRegFileString(entry.text) + L"\"";
        } else {
            WCHAR number[24];
            swprintf_s(number, ARRAYSIZE(number), L"dword:%08x", entry.number);
            text += number;
        }
        text += L"\r\n";
    }
    WCHAR timeText[24];
    swprintf_s(timeText, ARRAYSIZE(timeText), L"dword:%08x", newChangeTime);
    text += L"\r\n[" + modKeyPath + L"]\r\n\"SettingsChangeTime\"=" +
            timeText + L"\r\n";

    WCHAR tempDir[MAX_PATH];
    if (!GetTempPathW(ARRAYSIZE(tempDir), tempDir))
        return GetLastError();
    std::wstring regPath = std::wstring(tempDir) +
                           L"explorer-new-look-settings-" +
                           std::to_wstring(GetTickCount64()) + L".reg";
    HANDLE file = CreateFileW(regPath.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();
    WCHAR bom = 0xFEFF;
    DWORD written = 0;
    bool ok = WriteFile(file, &bom, sizeof(bom), &written, nullptr) &&
              WriteFile(file, text.data(),
                        (DWORD)(text.size() * sizeof(WCHAR)), &written,
                        nullptr);
    CloseHandle(file);
    if (!ok)
        return ERROR_WRITE_FAULT;

    WCHAR systemDir[MAX_PATH];
    GetSystemDirectoryW(systemDir, ARRAYSIZE(systemDir));
    std::wstring regExe = std::wstring(systemDir) + L"\\reg.exe";
    std::wstring parameters = L"import \"" + regPath + L"\"";
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
    info.hwnd = owner;
    info.lpVerb = L"runas";
    info.lpFile = regExe.c_str();
    info.lpParameters = parameters.c_str();
    info.nShow = SW_HIDE;
    DWORD result = ERROR_SUCCESS;
    if (!ShellExecuteExW(&info)) {
        result = GetLastError();
    } else if (info.hProcess) {
        WaitForSingleObject(info.hProcess, INFINITE);
        DWORD exitCode = 1;
        GetExitCodeProcess(info.hProcess, &exitCode);
        CloseHandle(info.hProcess);
        if (exitCode != 0)
            result = ERROR_GEN_FAILURE;
    }
    DeleteFileW(regPath.c_str());
    return result;
}

std::wstring DescribeSaveError(DWORD error) {
    switch (error) {
        case ERROR_CANCELLED:
            return L"The administrator prompt was canceled. Windhawk keeps "
                   L"mod settings in a protected registry key, so saving them "
                   L"needs administrator approval.";
        case ERROR_FILE_NOT_FOUND:
            return L"The settings of this mod weren't found in the registry. "
                   L"Saving from this window requires the installed (not "
                   L"portable) version of Windhawk.";
        default:
            return L"Writing the settings failed (error " +
                   std::to_wstring(error) + L").";
    }
}

struct SaveJob {
    HWND hWnd;
    std::vector<RegEntry> entries;
    size_t itemCount;
};

DWORD WINAPI SaveThread(LPVOID param) {
    auto* job = static_cast<SaveJob*>(param);
    AddStaleMenuItemRemovals(job->itemCount, job->entries);
    DWORD result = WriteModSettings(job->entries, job->hWnd);
    PostMessageW(job->hWnd, kMsgSaved, result, 0);
    delete job;
    g_workerCount--;
    return 0;
}

DWORD WINAPI OpenUrlThread(LPVOID param) {
    auto* url = static_cast<std::wstring*>(param);
    ShellExecuteW(nullptr, L"open", url->c_str(), nullptr, nullptr,
                  SW_SHOWNORMAL);
    delete url;
    g_workerCount--;
    return 0;
}

void OpenUrl(std::wstring const& url) {
    auto* param = new std::wstring(url);
    g_workerCount++;
    HANDLE thread = CreateThread(nullptr, 0, OpenUrlThread, param, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_workerCount--;
        delete param;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Export and import, as YAML laid out like the settings in Windhawk, or flat
// JSON. Both convert from and to the keys Windhawk stores the settings under,
// e.g. sidebar.showFavorites.

using FlatSettings = std::unordered_map<std::wstring, std::wstring>;

std::wstring LowerText(std::wstring text) {
    for (auto& c : text)
        c = towlower(c);
    return text;
}

std::wstring TrimText(std::wstring const& text) {
    size_t first = text.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos)
        return std::wstring();
    size_t last = text.find_last_not_of(L" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool YamlStringNeedsQuotes(std::wstring const& value) {
    if (value.empty() || value.front() == L' ' || value.back() == L' ' ||
        value.back() == L':')
        return true;
    if (wcschr(L"-?:,[]{}#&*!|>'\"%@`+.", value.front()) ||
        iswdigit(value.front()))
        return true;
    if (value.find(L": ") != std::wstring::npos ||
        value.find(L" #") != std::wstring::npos)
        return true;
    for (WCHAR c : value) {
        if (c < 0x20)
            return true;
    }
    std::wstring lower = LowerText(value);
    for (PCWSTR word : {L"true", L"false", L"yes", L"no", L"on", L"off", L"y",
                        L"n", L"null", L"~"}) {
        if (lower == word)
            return true;
    }
    return false;
}

std::wstring FormatYamlString(std::wstring const& value) {
    if (!YamlStringNeedsQuotes(value))
        return value;
    if (value.find(L'\'') == std::wstring::npos)
        return L"'" + value + L"'";
    std::wstring result = L"\"";
    for (WCHAR c : value) {
        if (c == L'\\' || c == L'"')
            result += L'\\';
        result += c;
    }
    return result + L"\"";
}

std::wstring FormatYamlValue(RegEntry const& entry) {
    if (entry.isString)
        return FormatYamlString(entry.text);
    if (entry.isBool)
        return entry.number ? L"true" : L"false";
    return std::to_wstring((int)entry.number);
}

// The keys have at most one dot, which makes a group like "sidebar:".
std::wstring BuildSettingsYaml(std::vector<RegEntry> const& entries) {
    std::wstring yaml = std::wstring(L"# ") + kModName + L" settings";
#ifdef WH_MOD_VERSION
    yaml += L" (v" WH_MOD_VERSION L")";
#endif
    yaml +=
        L"\n# Import them with the Import button of the mod's settings "
        L"window.\n\n";
    std::wstring group;
    int listIndex = -1;
    for (auto const& entry : entries) {
        if (entry.remove)
            continue;
        // "list[i].key": a list of maps.
        size_t bracket = entry.name.find(L'[');
        size_t close = entry.name.find(L"].");
        if (bracket != std::wstring::npos && close != std::wstring::npos &&
            bracket < close) {
            std::wstring listName = entry.name.substr(0, bracket);
            int index = _wtoi(entry.name.c_str() + bracket + 1);
            if (listName != group) {
                yaml += L"\n" + listName + L":\n";
                group = listName;
                listIndex = -1;
            }
            yaml += index != listIndex ? L"  - " : L"    ";
            listIndex = index;
            yaml += entry.name.substr(close + 2) + L": " +
                    FormatYamlValue(entry) + L"\n";
            continue;
        }
        listIndex = -1;
        size_t dot = entry.name.find(L'.');
        if (dot == std::wstring::npos) {
            if (!group.empty())
                yaml += L"\n";
            group.clear();
            yaml += entry.name + L": " + FormatYamlValue(entry) + L"\n";
            continue;
        }
        std::wstring entryGroup = entry.name.substr(0, dot);
        if (entryGroup != group) {
            yaml += L"\n" + entryGroup + L":\n";
            group = entryGroup;
        }
        yaml += L"  " + entry.name.substr(dot + 1) + L": " +
                FormatYamlValue(entry) + L"\n";
    }
    return yaml;
}

// Finds the first `target` character outside of quotes. A '#' only counts at
// the start or after a space, a ':' only before a space or at the end.
size_t FindYamlUnquoted(std::wstring const& text, WCHAR target) {
    bool inSingle = false;
    bool inDouble = false;
    for (size_t i = 0; i < text.size(); i++) {
        WCHAR c = text[i];
        if (inDouble) {
            if (c == L'\\')
                i++;
            else if (c == L'"')
                inDouble = false;
            continue;
        }
        if (inSingle) {
            if (c == L'\'')
                inSingle = false;
            continue;
        }
        if (c == L'"' && (i == 0 || text[i - 1] == L' ')) {
            inDouble = true;
        } else if (c == L'\'' && (i == 0 || text[i - 1] == L' ')) {
            inSingle = true;
        } else if (c == target) {
            if (target == L'#' && (i == 0 || text[i - 1] == L' '))
                return i;
            if (target == L':' && (i + 1 == text.size() || text[i + 1] == L' '))
                return i;
        }
    }
    return std::wstring::npos;
}

bool ParseYamlScalar(std::wstring const& text, std::wstring* value) {
    value->clear();
    if (text.empty())
        return true;
    if (text[0] == L'\'') {
        size_t i = 1;
        for (; i < text.size(); i++) {
            if (text[i] == L'\'') {
                if (i + 1 < text.size() && text[i + 1] == L'\'') {
                    *value += L'\'';
                    i++;
                    continue;
                }
                break;
            }
            *value += text[i];
        }
        return i < text.size() && TrimText(text.substr(i + 1)).empty();
    }
    if (text[0] == L'"') {
        size_t i = 1;
        for (; i < text.size() && text[i] != L'"'; i++) {
            if (text[i] != L'\\') {
                *value += text[i];
                continue;
            }
            if (++i >= text.size())
                return false;
            switch (text[i]) {
                case L'n':
                    *value += L'\n';
                    break;
                case L't':
                    *value += L'\t';
                    break;
                default:
                    *value += text[i];
                    break;
            }
        }
        return i < text.size() && TrimText(text.substr(i + 1)).empty();
    }
    *value = text;
    return true;
}

// Reads "key: value" lines, one level of "group:" maps and lists of maps
// ("list:" followed by "- key: value" items), which is all the settings of
// this mod need. Windhawk's own syntax ("- key: value" for every setting,
// "- - key: value" for the first key of a list item) is accepted too, so the
// settings YAML of the Windhawk editor can be imported.
bool ReadSettingsYaml(std::wstring const& yaml,
                      FlatSettings* settings,
                      std::wstring* error) {
    std::wstring group;
    size_t groupIndent = 0;
    // Items of a list group: the index, and the keys of the current item.
    int listIndex = -1;
    std::set<std::wstring> itemKeys;
    int number = 0;
    size_t start = 0;
    while (start <= yaml.size()) {
        size_t end = yaml.find(L'\n', start);
        if (end == std::wstring::npos)
            end = yaml.size();
        std::wstring line = yaml.substr(start, end - start);
        start = end + 1;
        number++;

        size_t comment = FindYamlUnquoted(line, L'#');
        if (comment != std::wstring::npos)
            line.resize(comment);
        size_t indent = line.find_first_not_of(L" \t");
        if (indent == std::wstring::npos)
            continue;
        // "- " markers.
        size_t pos = indent;
        int dashes = 0;
        while (pos < line.size() && line[pos] == L'-' &&
               (pos + 1 == line.size() || line[pos + 1] == L' ')) {
            dashes++;
            pos = line.find_first_not_of(L' ', pos + 1);
            if (pos == std::wstring::npos)
                pos = line.size();
        }
        std::wstring text = TrimText(line.substr(pos));
        if (text.empty() || text == L"---" || text == L"...")
            continue;
        if (text[0] == L'$')
            continue;  // $name and the like, from Windhawk's settings YAML.

        size_t colon = FindYamlUnquoted(text, L':');
        if (colon == std::wstring::npos) {
            *error = L"Line " + std::to_wstring(number) +
                     L": expected \"name: value\".";
            return false;
        }
        std::wstring key = TrimText(text.substr(0, colon));
        std::wstring rest = TrimText(text.substr(colon + 1));
        if (!group.empty() && indent <= groupIndent)
            group.clear();
        if (rest.empty()) {
            group = key;
            groupIndent = indent;
            listIndex = -1;
            itemKeys.clear();
            continue;
        }
        std::wstring value;
        if (!ParseYamlScalar(rest, &value)) {
            *error = L"Line " + std::to_wstring(number) +
                     L": the quoted value isn't closed.";
            return false;
        }
        if (rest == L"[]" || rest == L"{}")
            continue;
        std::wstring path;
        if (group.empty()) {
            path = key;
        } else if (group == L"customMenuItems") {
            // A new item starts with "- - key" (Windhawk), or with a key the
            // current item already has.
            if (listIndex < 0 || dashes >= 2 || itemKeys.count(key)) {
                listIndex++;
                itemKeys.clear();
            }
            itemKeys.insert(key);
            path = group + L"[" + std::to_wstring(listIndex) + L"]." + key;
        } else {
            path = group + L"." + key;
        }
        (*settings)[path] = value;
    }
    return true;
}

std::wstring BuildSettingsJson(std::vector<RegEntry> const& entries) {
    std::wstring json = L"{\n";
    for (size_t i = 0; i < entries.size(); i++) {
        auto const& entry = entries[i];
        json += L"  ";
        json += wdj::JsonValue::CreateStringValue(entry.name).Stringify();
        json += L": ";
        if (entry.isString)
            json += wdj::JsonValue::CreateStringValue(entry.text).Stringify();
        else if (entry.isBool)
            json += entry.number ? L"true" : L"false";
        else
            json += std::to_wstring((int)entry.number);
        json += i + 1 < entries.size() ? L",\n" : L"\n";
    }
    return json + L"}\n";
}

void FlattenJsonSettings(wdj::IJsonValue const& value,
                         std::wstring const& path,
                         FlatSettings* settings) {
    switch (value.ValueType()) {
        case wdj::JsonValueType::Object:
            for (auto const& pair : value.GetObject()) {
                std::wstring key{pair.Key()};
                FlattenJsonSettings(pair.Value(),
                                    path.empty() ? key : path + L"." + key,
                                    settings);
            }
            break;
        case wdj::JsonValueType::Array: {
            auto array = value.GetArray();
            for (uint32_t i = 0; i < array.Size(); i++) {
                FlattenJsonSettings(array.GetAt(i),
                                    path + L"[" + std::to_wstring(i) + L"]",
                                    settings);
            }
            break;
        }
        case wdj::JsonValueType::String:
            (*settings)[path] = std::wstring(value.GetString());
            break;
        case wdj::JsonValueType::Number:
            (*settings)[path] =
                std::to_wstring((long long)std::llround(value.GetNumber()));
            break;
        case wdj::JsonValueType::Boolean:
            (*settings)[path] = value.GetBoolean() ? L"true" : L"false";
            break;
        default:
            break;
    }
}

bool IsJsonSettingsFile(std::wstring const& path, std::wstring const& text) {
    std::wstring extension = LowerText(PathFindExtensionW(path.c_str()));
    if (extension == L".json")
        return true;
    if (extension == L".yaml" || extension == L".yml")
        return false;
    size_t first = text.find_first_not_of(L" \t\r\n");
    return first != std::wstring::npos && text[first] == L'{';
}

bool ParseFlatInt(std::wstring const& text, int* value) {
    std::wstring lower = LowerText(TrimText(text));
    if (lower == L"true" || lower == L"yes" || lower == L"on") {
        *value = 1;
        return true;
    }
    if (lower == L"false" || lower == L"no" || lower == L"off") {
        *value = 0;
        return true;
    }
    WCHAR* end = nullptr;
    long number = wcstol(lower.c_str(), &end, 10);
    if (lower.empty() || *end)
        return false;
    *value = (int)number;
    return true;
}

// Reads exported settings over `values`. Settings missing from the file keep
// their values.
// Mirrors LoadCustomMenuItems.
bool ImportMenuItems(FlatSettings const& root, MenuItems* items) {
    bool any = false;
    for (auto const& [key, value] : root) {
        if (key.starts_with(L"customMenuItems["))
            any = true;
    }
    if (!any)
        return false;
    auto get = [&root](size_t i, PCWSTR name) {
        auto it = root.find(MenuItemKey(i, name));
        return it != root.end() ? it->second : std::wstring();
    };
    items->clear();
    for (size_t i = 0; i < 200; i++) {
        CustomMenuItem item;
        item.name = get(i, L"name");
        std::wstring action = get(i, L"action");
        item.command = get(i, L"command");
        if (item.name.empty() && action.empty() && item.command.empty())
            break;
        item.arguments = get(i, L"arguments");
        item.submenu = get(i, L"submenu");
        item.icon = get(i, L"icon");
        int admin = 0;
        ParseFlatInt(get(i, L"admin"), &admin);
        item.admin = admin != 0;
        if (action.empty())
            action = L"run";
        bool known = false;
        for (int a = 0; a < (int)ARRAYSIZE(kMenuActions); a++) {
            if (_wcsicmp(action.c_str(), kMenuActions[a].key) == 0) {
                item.action = static_cast<MenuAction>(a);
                known = true;
            }
        }
        if (!known)
            continue;
        if (item.name == L"-")
            item.action = MenuAction::Separator;
        std::wstring showFor = get(i, L"showFor");
        for (int f = 0; f < (int)ARRAYSIZE(kMenuShowFor); f++) {
            if (_wcsicmp(showFor.c_str(), kMenuShowFor[f].key) == 0)
                item.showFor = static_cast<MenuShowFor>(f);
        }
        items->push_back(std::move(item));
    }
    return true;
}

bool ImportSettingsText(std::wstring const& text,
                        bool isJson,
                        Values* values,
                        MenuItems* items,
                        std::wstring* error) {
    FlatSettings root;
    if (isJson) {
        wdj::JsonValue value{nullptr};
        if (!wdj::JsonValue::TryParse(text, value) ||
            value.ValueType() != wdj::JsonValueType::Object) {
            *error = L"The file isn't a valid JSON object.";
            return false;
        }
        FlattenJsonSettings(value, std::wstring(), &root);
    } else {
        std::wstring parseError;
        if (!ReadSettingsYaml(text, &root, &parseError)) {
            *error = L"The file isn't valid YAML. " + parseError;
            return false;
        }
    }

    int recognized = 0;
    for (int i = 0; i < kFieldCount; i++) {
        auto const& field = kFields[i];
        if (!IsValueField(field))
            continue;
        auto it = root.find(field.key);
        if (it == root.end())
            continue;
        Value& value = (*values)[i];
        switch (field.kind) {
            case Kind::Bool: {
                int number;
                if (!ParseFlatInt(it->second, &number))
                    continue;
                value.number = number != 0;
                break;
            }
            case Kind::Int: {
                int number;
                if (!ParseFlatInt(it->second, &number))
                    continue;
                value.number = std::clamp(number, field.min, field.max);
                break;
            }
            case Kind::Choice: {
                bool known = false;
                for (int c = 0; c < field.choiceCount; c++)
                    known = known || it->second == field.choices[c].value;
                if (!known)
                    continue;
                value.text = it->second;
                break;
            }
            case Kind::Color:
            case Kind::Folder:
            case Kind::Font:
                value.text = TrimText(it->second);
                break;
            default:
                continue;
        }
        recognized++;
    }
    if (ImportMenuItems(root, items))
        recognized++;
    if (recognized == 0) {
        *error = std::wstring(L"The file doesn't contain ") + kModName +
                 L" settings.";
        return false;
    }
    return true;
}

// UTF-8 (with or without a BOM) or UTF-16 LE with a BOM, up to 1 MB.
std::wstring ReadTextFile(std::wstring const& path) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return std::wstring();
    LARGE_INTEGER size{};
    std::string bytes;
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 &&
        size.QuadPart <= 1024 * 1024) {
        bytes.resize((size_t)size.QuadPart);
        DWORD read = 0;
        if (!ReadFile(file, bytes.data(), (DWORD)bytes.size(), &read,
                      nullptr)) {
            read = 0;
        }
        bytes.resize(read);
    }
    CloseHandle(file);

    if (bytes.size() >= 2 && (BYTE)bytes[0] == 0xFF && (BYTE)bytes[1] == 0xFE) {
        return std::wstring((PCWSTR)(bytes.data() + 2),
                            (bytes.size() - 2) / sizeof(WCHAR));
    }
    size_t offset = bytes.size() >= 3 && (BYTE)bytes[0] == 0xEF &&
                            (BYTE)bytes[1] == 0xBB && (BYTE)bytes[2] == 0xBF
                        ? 3
                        : 0;
    int length = MultiByteToWideChar(CP_UTF8, 0, bytes.data() + offset,
                                     (int)(bytes.size() - offset), nullptr, 0);
    std::wstring text((size_t)std::max(length, 0), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, bytes.data() + offset,
                        (int)(bytes.size() - offset), text.data(), length);
    return text;
}

bool WriteUtf8File(std::wstring const& path, std::wstring const& text) {
    int length = WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(),
                                     nullptr, 0, nullptr, nullptr);
    std::string bytes((size_t)std::max(length, 0), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), bytes.data(),
                        length, nullptr, nullptr);
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    DWORD written = 0;
    bool ok = WriteFile(file, bytes.data(), (DWORD)bytes.size(), &written,
                        nullptr) &&
              written == bytes.size();
    CloseHandle(file);
    return ok;
}

std::wstring ShellItemPath(IShellItem* item) {
    PWSTR path = nullptr;
    if (!item || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) ||
        !path) {
        return std::wstring();
    }
    std::wstring result = path;
    CoTaskMemFree(path);
    return result;
}

constexpr COMDLG_FILTERSPEC kExportFileFilters[] = {
    {L"YAML", L"*.yaml;*.yml"},
    {L"JSON", L"*.json"},
};

constexpr COMDLG_FILTERSPEC kImportFileFilters[] = {
    {L"Explorer New Look settings (YAML, JSON)", L"*.yaml;*.yml;*.json"},
    {L"YAML", L"*.yaml;*.yml"},
    {L"JSON", L"*.json"},
    {L"All files", L"*.*"},
};

std::wstring BrowseForOpenFile(HWND owner) {
    winrt::com_ptr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dialog.put())))) {
        return std::wstring();
    }
    dialog->SetTitle(L"Import settings");
    dialog->SetFileTypes(ARRAYSIZE(kImportFileFilters), kImportFileFilters);
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST |
                       FOS_NOCHANGEDIR);
    if (FAILED(dialog->Show(owner)))
        return std::wstring();
    winrt::com_ptr<IShellItem> result;
    if (FAILED(dialog->GetResult(result.put())))
        return std::wstring();
    return ShellItemPath(result.get());
}

std::wstring BrowseForProgram(HWND owner) {
    winrt::com_ptr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dialog.put())))) {
        return std::wstring();
    }
    COMDLG_FILTERSPEC filters[] = {
        {L"Programs", L"*.exe;*.bat;*.cmd;*.ps1;*.msc;*.com;*.lnk"},
        {L"All files", L"*.*"},
    };
    dialog->SetTitle(L"Choose a program, file or folder");
    dialog->SetFileTypes(ARRAYSIZE(filters), filters);
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST |
                       FOS_NOCHANGEDIR | FOS_NODEREFERENCELINKS);
    if (FAILED(dialog->Show(owner)))
        return std::wstring();
    winrt::com_ptr<IShellItem> result;
    if (FAILED(dialog->GetResult(result.put())))
        return std::wstring();
    return ShellItemPath(result.get());
}

// Starts in `current` when it's an existing folder.
std::wstring BrowseForFolder(HWND owner, std::wstring const& current) {
    winrt::com_ptr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dialog.put())))) {
        return std::wstring();
    }
    dialog->SetTitle(L"Choose a folder");
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM |
                       FOS_NOCHANGEDIR);
    if (!current.empty()) {
        WCHAR expanded[MAX_PATH * 4];
        DWORD length = ExpandEnvironmentStringsW(current.c_str(), expanded,
                                                 ARRAYSIZE(expanded));
        winrt::com_ptr<IShellItem> folder;
        if (length && length <= ARRAYSIZE(expanded) &&
            SUCCEEDED(SHCreateItemFromParsingName(
                expanded, nullptr, IID_PPV_ARGS(folder.put())))) {
            dialog->SetFolder(folder.get());
        }
    }
    if (FAILED(dialog->Show(owner)))
        return std::wstring();
    winrt::com_ptr<IShellItem> result;
    if (FAILED(dialog->GetResult(result.put())))
        return std::wstring();
    return ShellItemPath(result.get());
}

// The extension of the chosen file type picks the format.
std::wstring BrowseForSaveFile(HWND owner) {
    winrt::com_ptr<IFileSaveDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileSaveDialog, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dialog.put())))) {
        return std::wstring();
    }
    dialog->SetTitle(L"Export settings");
    dialog->SetFileTypes(ARRAYSIZE(kExportFileFilters), kExportFileFilters);
    dialog->SetDefaultExtension(L"yaml");
    dialog->SetFileName(L"explorer-new-look-settings.yaml");
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_OVERWRITEPROMPT |
                       FOS_NOCHANGEDIR);
    if (FAILED(dialog->Show(owner)))
        return std::wstring();
    winrt::com_ptr<IShellItem> result;
    if (FAILED(dialog->GetResult(result.put())))
        return std::wstring();
    return ShellItemPath(result.get());
}

////////////////////////////////////////////////////////////////////////////////
// XAML helpers

wf::IInspectable BoxString(std::wstring_view text) {
    return winrt::box_value(winrt::hstring{text});
}

mux::GridLength StarLength(double value = 1) {
    return {value, mux::GridUnitType::Star};
}

mux::GridLength AutoLength() {
    return {1, mux::GridUnitType::Auto};
}

mux::GridLength PixelLength(double value) {
    return {value, mux::GridUnitType::Pixel};
}

void AddGridColumn(muxc::Grid const& grid, mux::GridLength length) {
    muxc::ColumnDefinition column;
    column.Width(length);
    grid.ColumnDefinitions().Append(column);
}

void AddGridRow(muxc::Grid const& grid, mux::GridLength length) {
    muxc::RowDefinition row;
    row.Height(length);
    grid.RowDefinitions().Append(row);
}

muxc::FontIcon MakeGlyph(PCWSTR glyph, double size) {
    muxc::FontIcon icon;
    icon.FontFamily(muxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(glyph);
    icon.FontSize(size);
    return icon;
}

// The bottom bar's git branch icon (see PaintGitIcon), `size` DIPs large: on
// the same 24 x 24 grid, the line and the branch thicker than the rings.
mux::FrameworkElement MakeGitIcon(double size) {
    std::wstring xaml =
        L"<Viewbox xmlns='http://schemas.microsoft.com/winfx/2006/xaml/"
        L"presentation' Width='" +
        std::to_wstring(size) + L"' Height='" + std::to_wstring(size) +
        L"'><Canvas Width='24' Height='24'>"
        L"<Path Stroke='{ThemeResource TextFillColorPrimaryBrush}' "
        L"StrokeThickness='3' "
        L"Data='M7,5.7 L7,18.3 M17,9.4 C17,13 11,12.5 7,15'/>"
        L"<Path Stroke='{ThemeResource TextFillColorPrimaryBrush}' "
        L"StrokeThickness='2' "
        L"Data='M9.4,3.3 A2.4,2.4 0 1 1 4.6,3.3 A2.4,2.4 0 1 1 9.4,3.3 "
        L"M9.4,20.7 A2.4,2.4 0 1 1 4.6,20.7 A2.4,2.4 0 1 1 9.4,20.7 "
        L"M19.4,7 A2.4,2.4 0 1 1 14.6,7 A2.4,2.4 0 1 1 19.4,7'/>"
        L"</Canvas></Viewbox>";
    return mux::Markup::XamlReader::Load(xaml).as<mux::FrameworkElement>();
}

muxc::Button MakeTextButton(PCWSTR text) {
    muxc::Button button;
    button.Content(BoxString(text));
    return button;
}

winrt::Windows::UI::Color ToXamlColor(COLORREF color) {
    return {255, GetRValue(color), GetGValue(color), GetBValue(color)};
}

bool IsSystemDarkMode() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
                 &size);
    return value == 0;
}

// The color an empty (auto) color setting stands for, with a theme.
COLORREF AutoColor(Field const& field, int theme) {
    if (wcscmp(field.key, L"panelColor") == 0)
        return ThemePanel(theme, IsSystemDarkMode());
    return ThemeAccent(theme, g_accentColor.load());
}

////////////////////////////////////////////////////////////////////////////////
// The window

class Window;

// Only accessed on the thread of the window.
Window* g_instance;

std::atomic<HWND> g_window;
std::atomic<bool> g_creating;
bool g_classRegistered;

class Window {
   public:
    ~Window() { Shutdown(); }

    bool Create(HWND hHintWnd);
    HWND Hwnd() const { return m_hwnd; }
    LRESULT HandleMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

   private:
    void Shutdown();
    void CloseXaml();
    void LoadStyles();
    mux::Style FindStyle(PCWSTR key);
    mux::UIElement BuildRoot();
    void ApplyTheme();
    void ShowPage(std::wstring const& tag);

    muxc::TextBlock MakeText(std::wstring const& text, mux::Style const& style);
    muxc::StackPanel MakePageHeader(std::wstring const& title,
                                    std::wstring const& description);
    muxc::Border MakeCard(PCWSTR glyph,
                          std::wstring const& title,
                          std::wstring const& description,
                          mux::FrameworkElement const& control,
                          int fieldIndex = -1);
    void ResetField(int index);
    void UpdateResetButtons();
    mux::FrameworkElement MakeFieldControl(int index);
    mux::FrameworkElement MakeColorControl(int index);
    void UpdateColorSwatch(int index);
    mux::FrameworkElement BuildPage(int pageIndex);

    // The theme and background tint galleries.
    int FieldIndex(PCWSTR key) const;
    int SelectedPreset(PCWSTR key) const;
    mux::FrameworkElement MakePresetTile(int index, int preset);
    mux::FrameworkElement BuildPresetGallery(int index);
    mux::FrameworkElement BuildThemesHeader(int index);
    muxc::Border MakeGroup(mux::UIElement const& content);
    void SelectPreset(int index, int preset);
    void UpdateGalleries();

    void OnModelChanged();
    void UpdateCardVisibility();
    void OnRootPointerPressed(mux::Input::PointerRoutedEventArgs const& args);
    void UpdateFooter();
    void ShowMessage(muxc::InfoBarSeverity severity,
                     std::wstring const& title,
                     std::wstring const& message);
    void Save(bool closeAfter);
    void OnSaveCompleted(DWORD result);
    void Discard();
    void RequestClose();
    void ShowUnsavedChangesDialog();
    void ForceClose();
    void PickColor(int index);
    void ExportSettings();
    void ImportSettings();

    // The custom context menu items.
    mux::FrameworkElement BuildMenuItemsEditor();
    mux::UIElement MakeMenuItemRow(int index);
    void UpdateMenuItemRow(int index);
    void RebuildMenuItemList(int select);
    void SelectMenuItem(int index);
    void BuildMenuItemEditor();
    void UpdateMenuItemEditorState();
    void UpdateMenuItemButtons();
    void OnMenuItemEdited();
    void AddMenuItem(bool separator);
    void MoveMenuItem(int delta);
    void DuplicateMenuItem();
    void DeleteMenuItem();
    void BrowseMenuItemCommand(int index);
    void BrowseMenuItemIcon(int index);
    void BrowseFolderField(int index);
    CustomMenuItem* SelectedMenuItem();

    struct ColorControls {
        muxc::TextBox box{nullptr};
        muxc::Border swatch{nullptr};
    };

    struct MenuItemRow {
        muxc::FontIcon icon{nullptr};
        muxc::TextBlock title{nullptr};
        muxc::TextBlock details{nullptr};
    };

    HWND m_hwnd = nullptr;
    HWND m_hostWnd = nullptr;
    HICON m_hIconLarge = nullptr;
    HICON m_hIconSmall = nullptr;
    muxh::DesktopWindowXamlSource m_source{nullptr};
    mux::ResourceDictionary m_resources{nullptr};
    mux::Style m_cardStyle{nullptr};
    mux::Style m_secondaryTextStyle{nullptr};
    mux::Style m_sectionHeaderStyle{nullptr};
    mux::Style m_pageTitleStyle{nullptr};
    muxc::Grid m_root{nullptr};
    muxc::ContentControl m_focusSink{nullptr};
    muxc::Grid m_pageHost{nullptr};
    muxc::InfoBar m_infoBar{nullptr};
    muxc::TextBlock m_statusText{nullptr};
    muxc::ProgressRing m_savingRing{nullptr};
    muxc::Button m_saveButton{nullptr};
    muxc::Button m_discardButton{nullptr};
    muxc::ContentDialog m_dialog{nullptr};

    std::wstring m_currentPage;
    std::vector<std::pair<std::wstring, muxc::RadioButton>> m_navButtons;
    std::map<int, ColorControls> m_colorControls;
    std::map<int, muxc::TextBox> m_folderBoxes;
    // The controls and reset buttons of the fields on the current page.
    std::map<int, mux::FrameworkElement> m_fieldControls;
    std::map<int, muxc::Button> m_resetButtons;
    // The cards of the current page, to hide the ones that don't apply.
    std::map<int, mux::FrameworkElement> m_cards;
    // The tiles of the galleries on the current page, by field.
    struct PresetTile {
        muxc::Border border{nullptr};
        muxc::Border preview{nullptr};
        muxc::TextBlock label{nullptr};
        bool hover = false;
    };
    std::map<int, std::vector<PresetTile>> m_presetTiles;
    // The theme and tint the tiles were drawn with.
    std::wstring m_galleryKey;
    Values m_values;
    Values m_saved;
    Values m_savingValues;
    MenuItems m_items;
    MenuItems m_savedItems;
    MenuItems m_savingItems;

    int m_selectedItem = -1;
    bool m_loadingItemEditor = false;
    int m_draggedItem = -1;  // Index of the item being dragged in the list.
    muxc::ListView m_itemList{nullptr};
    std::vector<MenuItemRow> m_itemRows;
    muxc::StackPanel m_itemEditorHost{nullptr};
    muxc::TextBox m_itemName{nullptr};
    muxc::ComboBox m_itemAction{nullptr};
    muxc::TextBox m_itemCommand{nullptr};
    muxc::TextBox m_itemArguments{nullptr};
    muxc::ComboBox m_itemShowFor{nullptr};
    muxc::TextBox m_itemSubmenu{nullptr};
    muxc::TextBox m_itemIcon{nullptr};
    muxc::ToggleSwitch m_itemAdmin{nullptr};
    std::vector<mux::Controls::Control> m_itemCommandControls;
    std::vector<mux::Controls::Control> m_itemRunControls;
    std::vector<mux::Controls::Control> m_itemNamedControls;
    muxc::Button m_itemUpButton{nullptr};
    muxc::Button m_itemDownButton{nullptr};
    muxc::Button m_itemDuplicateButton{nullptr};
    muxc::Button m_itemDeleteButton{nullptr};
    bool m_dirty = false;
    bool m_saving = false;
    bool m_closeAfterSave = false;
    int m_modalDepth = 0;
};

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_NCCREATE) {
        auto* createStruct = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                          (LONG_PTR)createStruct->lpCreateParams);
    }
    auto* window = (Window*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
    if (!window)
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);

    LRESULT result;
    try {
        result = window->HandleMessage(hWnd, uMsg, wParam, lParam);
    } catch (...) {
        Wh_Log(L"Settings window error %08X", winrt::to_hresult().value);
        result = DefWindowProcW(hWnd, uMsg, wParam, lParam);
    }

    // The window object lives as long as its window.
    if (uMsg == WM_NCDESTROY) {
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
        delete window;
    }
    return result;
}

// Closes the settings window before the File Explorer window whose thread it
// runs on goes away.
LRESULT CALLBACK HostSubclassProc(HWND hWnd,
                                  UINT uMsg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  UINT_PTR subclassId,
                                  DWORD_PTR refData) {
    if (uMsg == WM_DESTROY) {
        RemoveWindowSubclass(hWnd, HostSubclassProc, subclassId);
        HWND hSettingsWnd = (HWND)refData;
        if (IsWindow(hSettingsWnd))
            DestroyWindow(hSettingsWnd);
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Must be called from a catch block.
std::wstring DescribeCurrentException() {
    WCHAR buffer[64];
    try {
        throw;
    } catch (winrt::hresult_error const& e) {
        swprintf_s(buffer, ARRAYSIZE(buffer), L"%08X",
                   (DWORD)e.code().value);
        return std::wstring(buffer) + L": " + std::wstring(e.message());
    } catch (std::exception const& e) {
        std::string what = e.what();
        return std::wstring(what.begin(), what.end());
    } catch (...) {
        swprintf_s(buffer, ARRAYSIZE(buffer), L"%08X",
                   (DWORD)winrt::to_hresult().value);
        return buffer;
    }
}

bool Window::Create(HWND hHintWnd) {
    m_values = LoadValues();
    m_saved = m_values;
    m_items = SnapshotMenuItems();
    m_savedItems = m_items;

    HMONITOR monitor = MonitorFromWindow(hHintWnd, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO monitorInfo{sizeof(monitorInfo)};
    GetMonitorInfoW(monitor, &monitorInfo);
    RECT work = monitorInfo.rcWork;

    std::wstring title = std::wstring(kModName) + L" Settings";
    m_hwnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP, kClassName,
                             title.c_str(), WS_OVERLAPPEDWINDOW, work.left,
                             work.top, 800, 600, nullptr, nullptr,
                             GetCurrentModuleHandle(), this);
    if (!m_hwnd) {
        Wh_Log(L"CreateWindowEx failed for the settings window: %u",
               GetLastError());
        return false;
    }

    UINT dpi = GetDpiForWindow(m_hwnd);
    if (!dpi)
        dpi = 96;
    int workWidth = work.right - work.left;
    int workHeight = work.bottom - work.top;
    int width = std::min(MulDiv(1040, dpi, 96), workWidth);
    int height = std::min(MulDiv(740, dpi, 96), workHeight);
    SetWindowPos(m_hwnd, nullptr, work.left + (workWidth - width) / 2,
                 work.top + (workHeight - height) / 2, width, height,
                 SWP_NOZORDER | SWP_NOACTIVATE);

    WCHAR explorerPath[MAX_PATH];
    if (GetModuleFileNameW(nullptr, explorerPath, ARRAYSIZE(explorerPath)) &&
        ExtractIconExW(explorerPath, 0, &m_hIconLarge, &m_hIconSmall, 1)) {
        SendMessageW(m_hwnd, WM_SETICON, ICON_BIG, (LPARAM)m_hIconLarge);
        SendMessageW(m_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)m_hIconSmall);
    }

    // No XAML system backdrop: setting one on the island can crash the WinUI
    // version File Explorer ships with. The content has a solid background,
    // and the caption is colored to match it.
    try {
        m_source = muxh::DesktopWindowXamlSource();
        m_source.Initialize(
            winrt::Microsoft::UI::WindowId{reinterpret_cast<uint64_t>(m_hwnd)});
        m_source.Content(BuildRoot());
        RECT client;
        GetClientRect(m_hwnd, &client);
        m_source.SiteBridge().MoveAndResize(
            {0, 0, client.right - client.left, client.bottom - client.top});
        m_source.SiteBridge().Show();
    } catch (...) {
        std::wstring error = DescribeCurrentException();
        Wh_Log(L"The settings window couldn't be opened: %s", error.c_str());
        std::wstring text =
            L"The settings window couldn't be opened.\n\nError: " + error;
        MessageBoxW(nullptr, text.c_str(), title.c_str(),
                    MB_ICONERROR | MB_SETFOREGROUND);
        return false;
    }

    if (hHintWnd &&
        GetWindowThreadProcessId(hHintWnd, nullptr) == GetCurrentThreadId() &&
        SetWindowSubclass(hHintWnd, HostSubclassProc, 0, (DWORD_PTR)m_hwnd)) {
        m_hostWnd = hHintWnd;
    }

    ShowWindow(m_hwnd, SW_SHOWNORMAL);
    SetForegroundWindow(m_hwnd);
    return true;
}

void Window::CloseXaml() {
    if (m_dialog) {
        try {
            m_dialog.Hide();
        } catch (...) {
        }
        m_dialog = nullptr;
    }
    if (m_source) {
        try {
            m_source.Close();
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
        m_source = nullptr;
    }
}

void Window::Shutdown() {
    CloseXaml();
    if (m_hwnd && IsWindow(m_hwnd))
        DestroyWindow(m_hwnd);
    m_hwnd = nullptr;
    if (m_hIconLarge) {
        DestroyIcon(m_hIconLarge);
        m_hIconLarge = nullptr;
    }
    if (m_hIconSmall) {
        DestroyIcon(m_hIconSmall);
        m_hIconSmall = nullptr;
    }
}

LRESULT Window::HandleMessage(HWND hWnd,
                              UINT uMsg,
                              WPARAM wParam,
                              LPARAM lParam) {
    switch (uMsg) {
        case WM_SIZE:
            if (m_source) {
                m_source.SiteBridge().MoveAndResize(
                    {0, 0, LOWORD(lParam), HIWORD(lParam)});
            }
            break;

        case WM_GETMINMAXINFO: {
            UINT dpi = GetDpiForWindow(hWnd);
            if (!dpi)
                dpi = 96;
            auto* info = (MINMAXINFO*)lParam;
            info->ptMinTrackSize.x = MulDiv(820, dpi, 96);
            info->ptMinTrackSize.y = MulDiv(540, dpi, 96);
            return 0;
        }

        case WM_DPICHANGED: {
            auto* rect = (RECT*)lParam;
            SetWindowPos(hWnd, nullptr, rect->left, rect->top,
                         rect->right - rect->left, rect->bottom - rect->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }

        case WM_SETFOCUS:
            if (HWND hChildWnd = GetWindow(hWnd, GW_CHILD))
                SetFocus(hChildWnd);
            return 0;

        case WM_SETTINGCHANGE:
            if (lParam && wcscmp((PCWSTR)lParam, L"ImmersiveColorSet") == 0)
                ApplyTheme();
            break;

        case WM_ERASEBKGND:
            return 1;

        case WM_CLOSE:
            RequestClose();
            return 0;

        case kMsgClose:
            ForceClose();
            return 0;

        case kMsgSaved:
            OnSaveCompleted((DWORD)wParam);
            return 0;

        // File and color dialogs run a nested message loop, so they are
        // opened from here instead of from XAML event handlers.
        case kMsgPickColor:
            PickColor((int)wParam);
            return 0;

        case kMsgImport:
            ImportSettings();
            return 0;

        case kMsgExport:
            ExportSettings();
            return 0;

        case kMsgBrowseCommand:
            BrowseMenuItemCommand((int)wParam);
            return 0;

        case kMsgBrowseIcon:
            BrowseMenuItemIcon((int)wParam);
            return 0;

        case kMsgBrowseFolder:
            BrowseFolderField((int)wParam);
            return 0;

        case WM_DESTROY:
            CloseXaml();
            if (m_hostWnd && IsWindow(m_hostWnd)) {
                RemoveWindowSubclass(m_hostWnd, HostSubclassProc, 0);
                m_hostWnd = nullptr;
            }
            return 0;

        case WM_NCDESTROY:
            m_hwnd = nullptr;
            if (g_instance == this)
                g_instance = nullptr;
            g_window.compare_exchange_strong(hWnd, nullptr);
            break;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

void Window::LoadStyles() {
    bool needsControlsResources = true;
    try {
        if (auto app = mux::Application::Current()) {
            needsControlsResources = !app.Resources().TryLookup(
                BoxString(L"CardBackgroundFillColorDefaultBrush"));
        }
    } catch (...) {
    }

    std::wstring xaml =
        LR"XAML(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml">)XAML";
    if (needsControlsResources) {
        xaml +=
            LR"XAML(
    <ResourceDictionary.MergedDictionaries>
        <XamlControlsResources xmlns="using:Microsoft.UI.Xaml.Controls"/>
    </ResourceDictionary.MergedDictionaries>)XAML";
    }
    xaml +=
        LR"XAML(
    <Style x:Key="CardStyle" TargetType="Border">
        <Setter Property="Background" Value="{ThemeResource CardBackgroundFillColorDefaultBrush}"/>
        <Setter Property="BorderBrush" Value="{ThemeResource CardStrokeColorDefaultBrush}"/>
        <Setter Property="BorderThickness" Value="1"/>
        <Setter Property="CornerRadius" Value="{ThemeResource ControlCornerRadius}"/>
        <Setter Property="Padding" Value="16,12"/>
        <Setter Property="MinHeight" Value="66"/>
        <Setter Property="Margin" Value="0,0,0,4"/>
    </Style>
    <Style x:Key="SecondaryTextStyle" TargetType="TextBlock">
        <Setter Property="FontSize" Value="12"/>
        <Setter Property="Foreground" Value="{ThemeResource TextFillColorSecondaryBrush}"/>
        <Setter Property="TextWrapping" Value="Wrap"/>
    </Style>
    <Style x:Key="SectionHeaderStyle" TargetType="TextBlock">
        <Setter Property="FontSize" Value="14"/>
        <Setter Property="FontWeight" Value="SemiBold"/>
        <Setter Property="Margin" Value="1,28,0,8"/>
    </Style>
    <Style x:Key="PageTitleStyle" TargetType="TextBlock">
        <Setter Property="FontSize" Value="28"/>
        <Setter Property="FontWeight" Value="SemiBold"/>
    </Style>
    <Style x:Key="ContentAreaStyle" TargetType="Border">
        <Setter Property="Background" Value="{ThemeResource LayerFillColorDefaultBrush}"/>
        <Setter Property="BorderBrush" Value="{ThemeResource CardStrokeColorDefaultBrush}"/>
        <Setter Property="BorderThickness" Value="1,1,0,0"/>
        <Setter Property="CornerRadius" Value="8,0,0,0"/>
    </Style>
    <Style x:Key="NavItemStyle" TargetType="RadioButton">
        <Setter Property="Height" Value="36"/>
        <Setter Property="Margin" Value="4,2,4,2"/>
        <Setter Property="HorizontalAlignment" Value="Stretch"/>
        <Setter Property="Foreground" Value="{ThemeResource TextFillColorPrimaryBrush}"/>
        <Setter Property="UseSystemFocusVisuals" Value="True"/>
        <Setter Property="FocusVisualMargin" Value="0"/>
        <Setter Property="Template">
            <Setter.Value>
                <ControlTemplate TargetType="RadioButton">
                    <Grid x:Name="RootGrid" Background="Transparent" CornerRadius="{ThemeResource ControlCornerRadius}">
                        <VisualStateManager.VisualStateGroups>
                            <VisualStateGroup x:Name="CommonStates">
                                <VisualState x:Name="Normal"/>
                                <VisualState x:Name="PointerOver">
                                    <VisualState.Setters>
                                        <Setter Target="HoverBackground.Background" Value="{ThemeResource SubtleFillColorSecondaryBrush}"/>
                                    </VisualState.Setters>
                                </VisualState>
                                <VisualState x:Name="Pressed">
                                    <VisualState.Setters>
                                        <Setter Target="HoverBackground.Background" Value="{ThemeResource SubtleFillColorTertiaryBrush}"/>
                                        <Setter Target="ContentPresenter.Foreground" Value="{ThemeResource TextFillColorSecondaryBrush}"/>
                                    </VisualState.Setters>
                                </VisualState>
                                <VisualState x:Name="Disabled">
                                    <VisualState.Setters>
                                        <Setter Target="ContentPresenter.Foreground" Value="{ThemeResource TextFillColorDisabledBrush}"/>
                                    </VisualState.Setters>
                                </VisualState>
                            </VisualStateGroup>
                            <VisualStateGroup x:Name="CheckStates">
                                <VisualState x:Name="Checked">
                                    <VisualState.Setters>
                                        <Setter Target="SelectedBackground.Opacity" Value="1"/>
                                        <Setter Target="SelectionPill.Opacity" Value="1"/>
                                    </VisualState.Setters>
                                </VisualState>
                                <VisualState x:Name="Unchecked"/>
                                <VisualState x:Name="Indeterminate"/>
                            </VisualStateGroup>
                        </VisualStateManager.VisualStateGroups>
                        <Border x:Name="SelectedBackground" Background="{ThemeResource SubtleFillColorSecondaryBrush}" Opacity="0"/>
                        <Border x:Name="HoverBackground" Background="Transparent"/>
                        <Border x:Name="SelectionPill" Width="3" Height="16" CornerRadius="1.5" HorizontalAlignment="Left" VerticalAlignment="Center" Background="{ThemeResource AccentFillColorDefaultBrush}" Opacity="0"/>
                        <ContentPresenter x:Name="ContentPresenter" Content="{TemplateBinding Content}" Foreground="{TemplateBinding Foreground}" Margin="16,0,12,0" HorizontalAlignment="Left" VerticalAlignment="Center"/>
                    </Grid>
                </ControlTemplate>
            </Setter.Value>
        </Setter>
    </Style>
    <Style x:Key="FooterStyle" TargetType="Border">
        <Setter Property="BorderBrush" Value="{ThemeResource CardStrokeColorDefaultBrush}"/>
        <Setter Property="BorderThickness" Value="0,1,0,0"/>
        <Setter Property="Padding" Value="24,12"/>
    </Style>
    <Style x:Key="ResetButtonStyle" TargetType="Button">
        <Setter Property="Background" Value="{ThemeResource SubtleFillColorTransparentBrush}"/>
        <Setter Property="BorderThickness" Value="0"/>
        <Setter Property="Padding" Value="5,3"/>
        <Setter Property="MinWidth" Value="0"/>
        <Setter Property="MinHeight" Value="0"/>
        <Setter Property="Foreground" Value="{ThemeResource TextFillColorSecondaryBrush}"/>
    </Style>
    <Style x:Key="SwatchStyle" TargetType="Border">
        <Setter Property="BorderBrush" Value="{ThemeResource ControlStrokeColorDefaultBrush}"/>
        <Setter Property="BorderThickness" Value="1"/>
        <Setter Property="CornerRadius" Value="{ThemeResource ControlCornerRadius}"/>
    </Style>
    <Style x:Key="RootStyle" TargetType="Grid">
        <Setter Property="Background" Value="{ThemeResource SolidBackgroundFillColorBaseBrush}"/>
    </Style>
</ResourceDictionary>)XAML";

    try {
        m_resources =
            mux::Markup::XamlReader::Load(xaml).as<mux::ResourceDictionary>();
    } catch (...) {
        Wh_Log(L"Loading the styles failed: %08X", winrt::to_hresult().value);
        m_resources = nullptr;
    }

    m_cardStyle = FindStyle(L"CardStyle");
    m_secondaryTextStyle = FindStyle(L"SecondaryTextStyle");
    m_sectionHeaderStyle = FindStyle(L"SectionHeaderStyle");
    m_pageTitleStyle = FindStyle(L"PageTitleStyle");
}

mux::Style Window::FindStyle(PCWSTR key) {
    auto boxedKey = BoxString(key);
    try {
        if (m_resources) {
            if (auto value = m_resources.TryLookup(boxedKey))
                return value.try_as<mux::Style>();
        }
        if (auto app = mux::Application::Current()) {
            if (auto value = app.Resources().TryLookup(boxedKey))
                return value.try_as<mux::Style>();
        }
    } catch (...) {
    }
    return nullptr;
}

void Window::ApplyTheme() {
    bool dark = IsSystemDarkMode();
    BOOL useDarkMode = dark;
    DwmSetWindowAttribute_Original(m_hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */,
                                   &useDarkMode, sizeof(useDarkMode));
    // SolidBackgroundFillColorBase of the dark and light themes.
    COLORREF captionColor =
        dark ? RGB(0x20, 0x20, 0x20) : RGB(0xF3, 0xF3, 0xF3);
    DwmSetWindowAttribute_Original(m_hwnd, 35 /* DWMWA_CAPTION_COLOR */,
                                   &captionColor, sizeof(captionColor));
    auto theme = dark ? mux::ElementTheme::Dark : mux::ElementTheme::Light;
    if (m_root)
        m_root.RequestedTheme(theme);
    if (m_dialog)
        m_dialog.RequestedTheme(theme);
    for (auto const& [index, controls] : m_colorControls)
        UpdateColorSwatch(index);
}

mux::UIElement Window::BuildRoot() {
    LoadStyles();

    m_root = muxc::Grid();
    if (m_resources)
        m_root.Resources(m_resources);
    if (auto style = FindStyle(L"RootStyle"))
        m_root.Style(style);

    // A navigation pane drawn the way the WinUI 3 NavigationView draws its
    // left pane: 36px items with a subtle fill on hover and selection, and an
    // accent pill for the selected one.
    AddGridColumn(m_root, PixelLength(280));
    AddGridColumn(m_root, StarLength());

    muxc::Grid pane;
    AddGridRow(pane, AutoLength());
    AddGridRow(pane, StarLength());
    AddGridRow(pane, AutoLength());
    m_root.Children().Append(pane);

    muxc::TextBlock appTitle;
    appTitle.Text(kModName);
    appTitle.FontSize(20);
    appTitle.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    appTitle.TextWrapping(mux::TextWrapping::Wrap);
    appTitle.Margin({20, 20, 16, 16});
    appTitle.TextAlignment(mux::TextAlignment::Left);
    appTitle.HorizontalAlignment(mux::HorizontalAlignment::Left);
    pane.Children().Append(appTitle);

    // An inline Hyperlink crashes File Explorer's XAML when clicked, so the
    // link is a HyperlinkButton next to the text.
    muxc::StackPanel credit;
    credit.Orientation(muxc::Orientation::Horizontal);
    auto creditText = MakeText(L"", m_secondaryTextStyle);
    creditText.VerticalAlignment(mux::VerticalAlignment::Center);
    auto creditInlines = creditText.Inlines();
    muxd::Run createdWith;
#ifdef WH_MOD_VERSION
    createdWith.Text(L"v" WH_MOD_VERSION L" | Created with ");
#else
    createdWith.Text(L"Created with ");
#endif
    creditInlines.Append(createdWith);
    muxd::Run heart;
    heart.Text(L"\x2665");
    heart.Foreground(
        muxm::SolidColorBrush(winrt::Windows::UI::Color{255, 0xF0, 0x4A, 0x5E}));
    creditInlines.Append(heart);
    muxd::Run by;
    by.Text(L" by\xA0");
    creditInlines.Append(by);
    credit.Children().Append(creditText);

    muxc::HyperlinkButton authorLink;
    muxc::TextBlock authorName;
    authorName.Text(L"DanRotaru");
    authorName.FontSize(12);
    authorName.TextDecorations(
        winrt::Windows::UI::Text::TextDecorations::Underline);
    authorLink.Content(authorName);
    authorLink.Padding({0, 0, 0, 0});
    authorLink.MinHeight(0);
    authorLink.VerticalAlignment(mux::VerticalAlignment::Center);
    muxc::ToolTipService::SetToolTip(authorLink,
                                     BoxString(L"Developer homepage"));
    authorLink.Click([](wf::IInspectable const&, mux::RoutedEventArgs const&) {
        OpenUrl(kHomepageUrl);
    });
    credit.Children().Append(authorLink);

    auto donateButton = MakeTextButton(L"Donate");
    donateButton.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
    donateButton.Margin({16, 8, 16, 0});
    muxc::ToolTipService::SetToolTip(
        donateButton, BoxString(L"Support the development of this mod"));
    donateButton.Click(
        [](wf::IInspectable const&, mux::RoutedEventArgs const&) {
            OpenUrl(kDonateUrl);
        });

    muxc::Grid transferButtons;
    transferButtons.ColumnSpacing(8);
    transferButtons.Margin({16, 8, 16, 0});
    AddGridColumn(transferButtons, StarLength());
    AddGridColumn(transferButtons, StarLength());
    auto importButton = MakeTextButton(L"Import");
    importButton.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
    muxc::ToolTipService::SetToolTip(importButton,
                                     BoxString(L"Import settings from a file"));
    importButton.Click(
        [this](wf::IInspectable const&, mux::RoutedEventArgs const&) {
            PostMessageW(m_hwnd, kMsgImport, 0, 0);
        });
    transferButtons.Children().Append(importButton);
    auto exportButton = MakeTextButton(L"Export");
    exportButton.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
    muxc::ToolTipService::SetToolTip(
        exportButton, BoxString(L"Export all settings to a file"));
    exportButton.Click(
        [this](wf::IInspectable const&, mux::RoutedEventArgs const&) {
            PostMessageW(m_hwnd, kMsgExport, 0, 0);
        });
    muxc::Grid::SetColumn(exportButton, 1);
    transferButtons.Children().Append(exportButton);

    muxc::StackPanel paneFooter;
    paneFooter.Children().Append(transferButtons);
    paneFooter.Children().Append(donateButton);
    credit.Margin({16, 10, 16, 16});
    credit.HorizontalAlignment(mux::HorizontalAlignment::Center);
    paneFooter.Children().Append(credit);
    muxc::Grid::SetRow(paneFooter, 2);
    pane.Children().Append(paneFooter);

    muxc::StackPanel navItems;
    navItems.Margin({0, 0, 0, 8});
    muxc::ScrollViewer navScroller;
    navScroller.VerticalScrollBarVisibility(muxc::ScrollBarVisibility::Auto);
    navScroller.Content(navItems);
    muxc::Grid::SetRow(navScroller, 1);
    pane.Children().Append(navScroller);

    auto navItemStyle = FindStyle(L"NavItemStyle");
    muxc::RadioButton firstItem{nullptr};
    for (int i = 0; i < kFieldCount; i++) {
        auto const& page = kFields[i];
        if (page.kind != Kind::Page)
            continue;
        std::wstring tag = page.key;

        muxc::StackPanel itemContent;
        itemContent.Orientation(muxc::Orientation::Horizontal);
        itemContent.Spacing(16);
        auto icon = MakeGlyph(page.glyph, 16);
        icon.VerticalAlignment(mux::VerticalAlignment::Center);
        itemContent.Children().Append(icon);
        muxc::TextBlock text;
        text.Text(page.title);
        text.FontSize(14);
        text.VerticalAlignment(mux::VerticalAlignment::Center);
        itemContent.Children().Append(text);

        muxc::RadioButton navItem;
        if (navItemStyle)
            navItem.Style(navItemStyle);
        navItem.GroupName(L"SettingsNavigation");
        navItem.Content(itemContent);
        mux::Automation::AutomationProperties::SetName(navItem, page.title);
        navItem.Checked(
            [this, tag](wf::IInspectable const&, mux::RoutedEventArgs const&) {
                if (tag != m_currentPage)
                    ShowPage(tag);
            });
        navItems.Children().Append(navItem);
        m_navButtons.push_back({tag, navItem});
        if (!firstItem)
            firstItem = navItem;
    }

    muxc::Grid content;
    AddGridRow(content, StarLength());
    AddGridRow(content, AutoLength());
    AddGridRow(content, AutoLength());

    m_pageHost = muxc::Grid();
    content.Children().Append(m_pageHost);

    m_infoBar = muxc::InfoBar();
    m_infoBar.IsOpen(false);
    m_infoBar.Margin({24, 0, 24, 12});
    muxc::Grid::SetRow(m_infoBar, 1);
    content.Children().Append(m_infoBar);

    muxc::Border footer;
    if (auto style = FindStyle(L"FooterStyle"))
        footer.Style(style);
    else
        footer.Padding({24, 12, 24, 12});
    muxc::Grid::SetRow(footer, 2);

    muxc::Grid footerGrid;
    footerGrid.ColumnSpacing(12);
    AddGridColumn(footerGrid, StarLength());
    AddGridColumn(footerGrid, AutoLength());
    AddGridColumn(footerGrid, AutoLength());
    AddGridColumn(footerGrid, AutoLength());

    m_statusText = MakeText(L"", m_secondaryTextStyle);
    m_statusText.VerticalAlignment(mux::VerticalAlignment::Center);
    footerGrid.Children().Append(m_statusText);

    m_savingRing = muxc::ProgressRing();
    m_savingRing.Width(20);
    m_savingRing.Height(20);
    m_savingRing.IsActive(false);
    muxc::Grid::SetColumn(m_savingRing, 1);
    footerGrid.Children().Append(m_savingRing);

    m_discardButton = MakeTextButton(L"Discard changes");
    m_discardButton.Click([this](wf::IInspectable const&,
                                 mux::RoutedEventArgs const&) { Discard(); });
    muxc::Grid::SetColumn(m_discardButton, 2);
    footerGrid.Children().Append(m_discardButton);

    m_saveButton = MakeTextButton(L"Save");
    m_saveButton.MinWidth(120);
    if (auto style = FindStyle(L"AccentButtonStyle"))
        m_saveButton.Style(style);
    m_saveButton.Click([this](wf::IInspectable const&,
                              mux::RoutedEventArgs const&) { Save(false); });
    muxc::ToolTipService::SetToolTip(m_saveButton, BoxString(L"Ctrl+S"));
    muxc::Grid::SetColumn(m_saveButton, 3);
    footerGrid.Children().Append(m_saveButton);

    footer.Child(footerGrid);
    content.Children().Append(footer);

    muxc::Border contentArea;
    if (auto style = FindStyle(L"ContentAreaStyle"))
        contentArea.Style(style);
    contentArea.Child(content);
    muxc::Grid::SetColumn(contentArea, 1);
    m_root.Children().Append(contentArea);

    mux::Input::KeyboardAccelerator saveAccelerator;
    saveAccelerator.Key(winrt::Windows::System::VirtualKey::S);
    saveAccelerator.Modifiers(
        winrt::Windows::System::VirtualKeyModifiers::Control);
    saveAccelerator.Invoked(
        [this](mux::Input::KeyboardAccelerator const&,
               mux::Input::KeyboardAcceleratorInvokedEventArgs const& args) {
            args.Handled(true);
            if (m_dirty)
                Save(false);
        });
    m_root.KeyboardAccelerators().Append(saveAccelerator);
    // Otherwise the root shows a "Ctrl+S" tooltip wherever the pointer
    // rests. The Save button has the tooltip instead.
    m_root.KeyboardAcceleratorPlacementMode(
        mux::Input::KeyboardAcceleratorPlacementMode::Hidden);

    // Clicking empty space doesn't move focus in XAML, so a text or number
    // box kept its caret (and a number box its spin buttons) after a click
    // elsewhere. An invisible control takes focus on such clicks instead.
    m_focusSink = muxc::ContentControl();
    m_focusSink.IsTabStop(true);
    m_focusSink.UseSystemFocusVisuals(false);
    m_focusSink.IsHitTestVisible(false);
    m_focusSink.Width(0);
    m_focusSink.Height(0);
    m_focusSink.HorizontalAlignment(mux::HorizontalAlignment::Left);
    m_focusSink.VerticalAlignment(mux::VerticalAlignment::Top);
    m_root.Children().Append(m_focusSink);
    m_root.AddHandler(
        mux::UIElement::PointerPressedEvent(),
        winrt::box_value(mux::Input::PointerEventHandler(
            [this](wf::IInspectable const&,
                   mux::Input::PointerRoutedEventArgs const& args) {
                OnRootPointerPressed(args);
            })),
        true);

    ApplyTheme();
    if (firstItem)
        firstItem.IsChecked(true);
    if (m_currentPage.empty() && !m_navButtons.empty())
        ShowPage(m_navButtons.front().first);
    UpdateFooter();
    return m_root;
}

void Window::ShowPage(std::wstring const& tag) {
    m_currentPage = tag;
    m_colorControls.clear();
    m_folderBoxes.clear();
    m_fieldControls.clear();
    m_resetButtons.clear();
    m_cards.clear();
    m_presetTiles.clear();
    m_galleryKey.clear();
    m_itemList = nullptr;
    m_itemRows.clear();
    m_itemEditorHost = nullptr;
    m_itemName = nullptr;
    m_itemAction = nullptr;
    m_itemCommand = nullptr;
    m_itemArguments = nullptr;
    m_itemShowFor = nullptr;
    m_itemSubmenu = nullptr;
    m_itemIcon = nullptr;
    m_itemAdmin = nullptr;
    m_itemUpButton = nullptr;
    m_itemDownButton = nullptr;
    m_itemDuplicateButton = nullptr;
    m_itemDeleteButton = nullptr;
    auto children = m_pageHost.Children();
    children.Clear();
    for (int i = 0; i < kFieldCount; i++) {
        if (kFields[i].kind == Kind::Page && tag == kFields[i].key) {
            children.Append(BuildPage(i));
            return;
        }
    }
}

muxc::TextBlock Window::MakeText(std::wstring const& text,
                                 mux::Style const& style) {
    muxc::TextBlock textBlock;
    if (style)
        textBlock.Style(style);
    textBlock.Text(text);
    return textBlock;
}

muxc::StackPanel Window::MakePageHeader(std::wstring const& title,
                                        std::wstring const& description) {
    muxc::StackPanel header;
    header.Spacing(4);
    auto titleText = MakeText(title, m_pageTitleStyle);
    if (!m_pageTitleStyle) {
        titleText.FontSize(28);
        titleText.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    }
    header.Children().Append(titleText);
    if (!description.empty()) {
        auto descriptionText = MakeText(description, m_secondaryTextStyle);
        descriptionText.FontSize(14);
        descriptionText.TextWrapping(mux::TextWrapping::Wrap);
        header.Children().Append(descriptionText);
    }
    return header;
}

muxc::Border Window::MakeCard(PCWSTR glyph,
                              std::wstring const& title,
                              std::wstring const& description,
                              mux::FrameworkElement const& control,
                              int fieldIndex) {
    muxc::Border card;
    if (m_cardStyle) {
        card.Style(m_cardStyle);
    } else {
        card.Padding({16, 12, 16, 12});
        card.Margin({0, 0, 0, 4});
    }

    muxc::Grid grid;
    grid.ColumnSpacing(16);
    int textColumn = 0;
    if (glyph) {
        AddGridColumn(grid, AutoLength());
        mux::FrameworkElement icon = wcscmp(glyph, kGitGlyph) == 0
                                         ? MakeGitIcon(20)
                                         : MakeGlyph(glyph, 20);
        icon.VerticalAlignment(mux::VerticalAlignment::Center);
        grid.Children().Append(icon);
        textColumn = 1;
    }
    AddGridColumn(grid, StarLength());
    AddGridColumn(grid, AutoLength());

    muxc::StackPanel text;
    text.VerticalAlignment(mux::VerticalAlignment::Center);
    muxc::TextBlock titleText;
    titleText.Text(title);
    titleText.TextWrapping(mux::TextWrapping::Wrap);
    titleText.VerticalAlignment(mux::VerticalAlignment::Center);
    Value defaultValue;
    if (fieldIndex >= 0 &&
        GetDefaultValue(kFields[fieldIndex], &defaultValue)) {
        // The title, then a reset button right after its text, shown only
        // while the value differs from the default.
        muxc::Grid titleRow;
        titleRow.HorizontalAlignment(mux::HorizontalAlignment::Left);
        titleRow.ColumnSpacing(4);
        AddGridColumn(titleRow, StarLength());
        AddGridColumn(titleRow, AutoLength());
        titleRow.Children().Append(titleText);

        muxc::Button resetButton;
        if (auto style = FindStyle(L"ResetButtonStyle")) {
            resetButton.Style(style);
        } else {
            resetButton.Padding({4, 2, 4, 2});
            resetButton.BorderThickness({0, 0, 0, 0});
            resetButton.Background(
                muxm::SolidColorBrush(winrt::Microsoft::UI::Colors::Transparent()));
        }
        resetButton.VerticalAlignment(mux::VerticalAlignment::Center);
        resetButton.Content(MakeGlyph(L"\xE777", 12));
        std::wstring tooltip =
            L"Restore the default (" +
            DescribeDefaultValue(kFields[fieldIndex], defaultValue) + L")";
        muxc::ToolTipService::SetToolTip(resetButton, BoxString(tooltip));
        winrt::Microsoft::UI::Xaml::Automation::AutomationProperties::SetName(
            resetButton, tooltip);
        resetButton.Visibility(m_values[fieldIndex] == defaultValue
                                   ? mux::Visibility::Collapsed
                                   : mux::Visibility::Visible);
        resetButton.Click([this, fieldIndex](wf::IInspectable const&,
                                             mux::RoutedEventArgs const&) {
            ResetField(fieldIndex);
        });
        muxc::Grid::SetColumn(resetButton, 1);
        titleRow.Children().Append(resetButton);
        m_resetButtons[fieldIndex] = resetButton;
        if (control)
            m_fieldControls.insert_or_assign(fieldIndex, control);
        text.Children().Append(titleRow);
    } else {
        text.Children().Append(titleText);
    }
    if (!description.empty()) {
        // At most 3 lines; the full text is in a tooltip when it's cut off.
        auto descriptionText = MakeText(description, m_secondaryTextStyle);
        descriptionText.FontSize(11);
        descriptionText.MaxLines(3);
        descriptionText.TextTrimming(mux::TextTrimming::CharacterEllipsis);
        descriptionText.IsTextTrimmedChanged(
            [](muxc::TextBlock const& sender, auto const&) {
                muxc::ToolTipService::SetToolTip(
                    sender,
                    sender.IsTextTrimmed() ? BoxString(sender.Text()) : nullptr);
            });
        text.Children().Append(descriptionText);
    }
    muxc::Grid::SetColumn(text, textColumn);
    grid.Children().Append(text);

    if (control) {
        control.VerticalAlignment(mux::VerticalAlignment::Center);
        muxc::Grid::SetColumn(control, textColumn + 1);
        grid.Children().Append(control);
    }

    card.Child(grid);
    return card;
}

mux::FrameworkElement Window::MakeFieldControl(int index) {
    auto const& field = kFields[index];
    switch (field.kind) {
        case Kind::Bool: {
            muxc::ToggleSwitch toggle;
            toggle.IsOn(m_values[index].number != 0);
            toggle.MinWidth(0);
            toggle.Toggled([this, index](wf::IInspectable const& sender,
                                         mux::RoutedEventArgs const&) {
                m_values[index].number =
                    sender.as<muxc::ToggleSwitch>().IsOn() ? 1 : 0;
                OnModelChanged();
            });
            return toggle;
        }

        case Kind::Int: {
            int minimum = field.min;
            int maximum = field.max;
            muxc::NumberBox numberBox;
            numberBox.Minimum(minimum);
            numberBox.Maximum(maximum);
            numberBox.Value(std::clamp(m_values[index].number, minimum, maximum));
            numberBox.SmallChange(1);
            numberBox.LargeChange(10);
            numberBox.Width(170);
            numberBox.SpinButtonPlacementMode(
                muxc::NumberBoxSpinButtonPlacementMode::Compact);
            numberBox.ValueChanged(
                [this, index, minimum, maximum](
                    muxc::NumberBox const& sender,
                    muxc::NumberBoxValueChangedEventArgs const& args) {
                    double newValue = args.NewValue();
                    if (std::isnan(newValue)) {
                        sender.Value(m_values[index].number);
                        return;
                    }
                    m_values[index].number = std::clamp(
                        (int)std::lround(newValue), minimum, maximum);
                    OnModelChanged();
                });
            return numberBox;
        }

        case Kind::Choice: {
            muxc::ComboBox comboBox;
            comboBox.MinWidth(200);
            int selected = 0;
            for (int i = 0; i < field.choiceCount; i++) {
                comboBox.Items().Append(BoxString(field.choices[i].label));
                if (m_values[index].text == field.choices[i].value)
                    selected = i;
            }
            comboBox.SelectedIndex(selected);
            comboBox.SelectionChanged(
                [this, index](wf::IInspectable const& sender,
                              muxc::SelectionChangedEventArgs const&) {
                    int selected =
                        sender.as<muxc::ComboBox>().SelectedIndex();
                    auto const& field = kFields[index];
                    if (selected < 0 || selected >= field.choiceCount)
                        return;
                    m_values[index].text = field.choices[selected].value;
                    OnModelChanged();
                });
            return comboBox;
        }

        case Kind::Color:
            return MakeColorControl(index);

        case Kind::Font: {
            // The first entry keeps File Explorer's font.
            muxc::ComboBox comboBox;
            comboBox.MinWidth(240);
            comboBox.MaxDropDownHeight(400);
            std::vector<std::wstring> families = InstalledFontFamilies();
            std::wstring current = m_values[index].text;
            if (!current.empty() &&
                std::find_if(families.begin(), families.end(),
                             [&](std::wstring const& family) {
                                 return _wcsicmp(family.c_str(),
                                                 current.c_str()) == 0;
                             }) == families.end()) {
                families.insert(families.begin(), current);
            }
            comboBox.Items().Append(BoxString(L"File Explorer's font"));
            int selected = 0;
            for (size_t i = 0; i < families.size(); i++) {
                comboBox.Items().Append(BoxString(families[i]));
                if (!current.empty() &&
                    _wcsicmp(families[i].c_str(), current.c_str()) == 0) {
                    selected = static_cast<int>(i) + 1;
                }
            }
            comboBox.SelectedIndex(selected);
            comboBox.SelectionChanged(
                [this, index, families](wf::IInspectable const& sender,
                                        muxc::SelectionChangedEventArgs const&) {
                    int selected =
                        sender.as<muxc::ComboBox>().SelectedIndex();
                    if (selected < 0 ||
                        selected > static_cast<int>(families.size())) {
                        return;
                    }
                    m_values[index].text =
                        selected == 0 ? L"" : families[selected - 1];
                    OnModelChanged();
                });
            return comboBox;
        }

        case Kind::Folder: {
            muxc::StackPanel panel;
            panel.Orientation(muxc::Orientation::Horizontal);
            panel.Spacing(8);
            muxc::TextBox box;
            box.Width(260);
            box.PlaceholderText(L"%USERPROFILE%\\Documents");
            box.Text(m_values[index].text);
            box.TextChanged([this, index](wf::IInspectable const& sender,
                                          muxc::TextChangedEventArgs const&) {
                m_values[index].text =
                    std::wstring(sender.as<muxc::TextBox>().Text());
                OnModelChanged();
            });
            panel.Children().Append(box);
            auto browseButton = MakeTextButton(L"Browse");
            muxc::ToolTipService::SetToolTip(browseButton,
                                             BoxString(L"Choose a folder"));
            browseButton.Click([this, index](wf::IInspectable const&,
                                             mux::RoutedEventArgs const&) {
                PostMessageW(m_hwnd, kMsgBrowseFolder, (WPARAM)index, 0);
            });
            panel.Children().Append(browseButton);
            m_folderBoxes[index] = box;
            return panel;
        }

        default:
            break;
    }
    return nullptr;
}

// A swatch which opens the color dialog, the RRGGBB text, and Auto.
mux::FrameworkElement Window::MakeColorControl(int index) {
    muxc::StackPanel panel;
    panel.Orientation(muxc::Orientation::Horizontal);
    panel.Spacing(8);

    muxc::Button swatchButton;
    swatchButton.Padding({4, 4, 4, 4});
    swatchButton.VerticalAlignment(mux::VerticalAlignment::Stretch);
    muxc::Border swatch;
    swatch.Width(40);
    swatch.Height(22);
    if (auto style = FindStyle(L"SwatchStyle"))
        swatch.Style(style);
    swatchButton.Content(swatch);
    muxc::ToolTipService::SetToolTip(swatchButton,
                                     BoxString(L"Choose a color"));
    swatchButton.Click(
        [this, index](wf::IInspectable const&, mux::RoutedEventArgs const&) {
            PostMessageW(m_hwnd, kMsgPickColor, (WPARAM)index, 0);
        });
    panel.Children().Append(swatchButton);

    muxc::TextBox box;
    box.Width(120);
    box.MaxLength(7);
    box.PlaceholderText(L"Auto");
    box.Text(m_values[index].text);
    box.TextChanged([this, index](wf::IInspectable const& sender,
                                  muxc::TextChangedEventArgs const&) {
        m_values[index].text =
            TrimText(std::wstring(sender.as<muxc::TextBox>().Text()));
        UpdateColorSwatch(index);
        OnModelChanged();
    });
    panel.Children().Append(box);

    auto autoButton = MakeTextButton(L"Auto");
    muxc::ToolTipService::SetToolTip(autoButton,
                                     BoxString(L"Use the automatic color"));
    autoButton.Click(
        [this, index](wf::IInspectable const&, mux::RoutedEventArgs const&) {
            auto it = m_colorControls.find(index);
            if (it != m_colorControls.end())
                it->second.box.Text(L"");
        });
    panel.Children().Append(autoButton);

    m_colorControls[index] = {box, swatch};
    UpdateColorSwatch(index);
    return panel;
}

int Window::FieldIndex(PCWSTR key) const {
    for (int i = 0; i < kFieldCount; i++) {
        if (IsValueField(kFields[i]) && wcscmp(kFields[i].key, key) == 0)
            return i;
    }
    return -1;
}

// The index in kThemes of the value being edited.
int Window::SelectedPreset(PCWSTR key) const {
    int index = FieldIndex(key);
    if (index < 0)
        return 0;
    PCWSTR value = m_values[index].text.c_str();
    return FindPreset(kThemes, value);
}

namespace {

winrt::Windows::UI::Color PreviewColor(COLORREF color, float alpha = 1.0f) {
    return {static_cast<BYTE>(std::lround(alpha * 255)), GetRValue(color),
            GetGValue(color), GetBValue(color)};
}

muxc::Border PreviewBar(double width,
                        double height,
                        winrt::Windows::UI::Color color,
                        mux::Thickness margin) {
    muxc::Border bar;
    bar.Width(width);
    bar.Height(height);
    bar.CornerRadius({height / 2, height / 2, height / 2, height / 2});
    bar.Background(muxm::SolidColorBrush(color));
    bar.HorizontalAlignment(mux::HorizontalAlignment::Left);
    bar.VerticalAlignment(mux::VerticalAlignment::Top);
    bar.Margin(margin);
    return bar;
}

// A small picture of the window: the sidebar, and the panel with a selected
// row and an accent button.
mux::UIElement MakeWindowPreview(COLORREF sidebar,
                                 COLORREF panel,
                                 COLORREF accent,
                                 bool dark) {
    COLORREF neutral = dark ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    muxc::Grid root;
    root.Background(muxm::SolidColorBrush(PreviewColor(sidebar)));

    auto lines = PreviewColor(neutral, 0.28f);
    root.Children().Append(PreviewBar(22, 3, lines, {10, 16, 0, 0}));
    root.Children().Append(PreviewBar(16, 3, lines, {10, 26, 0, 0}));
    root.Children().Append(PreviewBar(20, 3, lines, {10, 36, 0, 0}));

    muxc::Border panelBorder;
    panelBorder.Margin({48, 10, 10, 10});
    panelBorder.CornerRadius({5, 5, 5, 5});
    panelBorder.Background(muxm::SolidColorBrush(PreviewColor(panel)));
    muxc::Grid content;

    muxc::Border row;
    row.Height(10);
    row.Margin({8, 8, 8, 0});
    row.VerticalAlignment(mux::VerticalAlignment::Top);
    row.CornerRadius({5, 5, 5, 5});
    row.Background(muxm::SolidColorBrush(PreviewColor(accent, 0.22f)));
    auto rowText = PreviewBar(40, 3, PreviewColor(neutral, 0.75f),
                              {10, 0, 0, 0});
    rowText.VerticalAlignment(mux::VerticalAlignment::Center);
    row.Child(rowText);
    content.Children().Append(row);

    auto text = PreviewColor(neutral, 0.3f);
    content.Children().Append(PreviewBar(52, 3, text, {10, 25, 0, 0}));
    content.Children().Append(PreviewBar(36, 3, text, {10, 34, 0, 0}));

    muxc::Border button;
    button.Width(22);
    button.Height(10);
    button.CornerRadius({5, 5, 5, 5});
    button.Background(muxm::SolidColorBrush(PreviewColor(accent)));
    button.HorizontalAlignment(mux::HorizontalAlignment::Right);
    button.VerticalAlignment(mux::VerticalAlignment::Bottom);
    button.Margin({0, 0, 8, 8});
    content.Children().Append(button);

    panelBorder.Child(content);
    root.Children().Append(panelBorder);
    return root;
}

// The backdrop behind the sidebar, roughly, before the tint.
COLORREF PreviewBackdrop(bool dark) {
    return dark ? RGB(0x20, 0x20, 0x20) : RGB(0xF3, 0xF3, 0xF3);
}

}  // namespace

mux::FrameworkElement Window::MakePresetTile(int index, int preset) {
    auto const& field = kFields[index];
    muxc::Border border;
    border.Height(102);
    border.CornerRadius({6, 6, 6, 6});
    border.BorderThickness({2, 2, 2, 2});

    muxc::Grid grid;
    muxc::RowDefinition previewRow;
    previewRow.Height({68, mux::GridUnitType::Pixel});
    grid.RowDefinitions().Append(previewRow);
    muxc::RowDefinition labelRow;
    labelRow.Height({1, mux::GridUnitType::Star});
    grid.RowDefinitions().Append(labelRow);

    muxc::Border preview;
    preview.CornerRadius({4, 4, 0, 0});
    grid.Children().Append(preview);

    muxc::TextBlock label;
    label.Text(field.choices[preset].label);
    label.HorizontalAlignment(mux::HorizontalAlignment::Center);
    label.VerticalAlignment(mux::VerticalAlignment::Center);
    label.TextTrimming(mux::TextTrimming::CharacterEllipsis);
    label.FontSize(12);
    label.Margin({4, 0, 4, 0});
    muxc::Grid::SetRow(label, 1);
    grid.Children().Append(label);
    border.Child(grid);

    winrt::Microsoft::UI::Xaml::Automation::AutomationProperties::SetName(
        border, field.choices[preset].label);
    border.Tapped([this, index, preset](wf::IInspectable const&,
                                        mux::Input::TappedRoutedEventArgs const&) {
        SelectPreset(index, preset);
    });
    auto setHover = [this, index, preset](bool hover) {
        auto it = m_presetTiles.find(index);
        if (it == m_presetTiles.end() || preset >= (int)it->second.size())
            return;
        it->second[preset].hover = hover;
        UpdateGalleries();
    };
    border.PointerEntered(
        [setHover](wf::IInspectable const&,
                   mux::Input::PointerRoutedEventArgs const&) {
            setHover(true);
        });
    border.PointerExited(
        [setHover](wf::IInspectable const&,
                   mux::Input::PointerRoutedEventArgs const&) {
            setHover(false);
        });

    m_presetTiles[index].push_back({border, preview, label});
    return border;
}

// The "Themes" section header, with a button which restores the default
// theme, shown while another one is selected.
mux::FrameworkElement Window::BuildThemesHeader(int index) {
    auto header = MakeText(L"Themes", m_sectionHeaderStyle);
    if (!m_sectionHeaderStyle)
        header.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    muxc::StackPanel row;
    row.Orientation(muxc::Orientation::Horizontal);
    row.Spacing(4);
    // The margin of the header goes to the row, so that the button is
    // centered on the text.
    row.Margin(m_sectionHeaderStyle ? header.Margin()
                                    : mux::Thickness{1, 28, 0, 8});
    header.Margin({0, 0, 0, 0});
    header.VerticalAlignment(mux::VerticalAlignment::Center);
    row.Children().Append(header);

    Value defaultValue;
    if (!GetDefaultValue(kFields[index], &defaultValue))
        return row;
    muxc::Button resetButton;
    if (auto style = FindStyle(L"ResetButtonStyle")) {
        resetButton.Style(style);
    } else {
        resetButton.Padding({4, 2, 4, 2});
        resetButton.BorderThickness({0, 0, 0, 0});
        resetButton.Background(muxm::SolidColorBrush(
            winrt::Microsoft::UI::Colors::Transparent()));
    }
    resetButton.VerticalAlignment(mux::VerticalAlignment::Center);
    resetButton.Content(MakeGlyph(L"\xE777", 12));
    std::wstring tooltip =
        L"Restore the default (" +
        DescribeDefaultValue(kFields[index], defaultValue) + L")";
    muxc::ToolTipService::SetToolTip(resetButton, BoxString(tooltip));
    winrt::Microsoft::UI::Xaml::Automation::AutomationProperties::SetName(
        resetButton, tooltip);
    resetButton.Visibility(m_values[index] == defaultValue
                               ? mux::Visibility::Collapsed
                               : mux::Visibility::Visible);
    std::wstring defaultTheme = defaultValue.text;
    resetButton.Click([this, index, defaultTheme](
                          wf::IInspectable const&,
                          mux::RoutedEventArgs const&) {
        // Like picking its tile, which also resets the panel and selection
        // colors.
        SelectPreset(index, FindPreset(kThemes, defaultTheme.c_str()));
    });
    row.Children().Append(resetButton);
    m_resetButtons[index] = resetButton;
    return row;
}

// Four tiles in a row, sharing the width.
mux::FrameworkElement Window::BuildPresetGallery(int index) {
    constexpr int kColumns = 4;
    muxc::Grid gallery;
    gallery.ColumnSpacing(8);
    gallery.RowSpacing(8);
    for (int c = 0; c < kColumns; c++)
        AddGridColumn(gallery, StarLength());
    int count = kFields[index].choiceCount;
    for (int r = 0; r < (count + kColumns - 1) / kColumns; r++)
        AddGridRow(gallery, AutoLength());
    m_presetTiles[index].clear();
    for (int i = 0; i < count; i++) {
        auto tile = MakePresetTile(index, i);
        tile.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
        muxc::Grid::SetRow(tile, i / kColumns);
        muxc::Grid::SetColumn(tile, i % kColumns);
        gallery.Children().Append(tile);
    }
    return gallery;
}

// A group with the background of the cards.
muxc::Border Window::MakeGroup(mux::UIElement const& content) {
    muxc::Border group;
    if (m_cardStyle) {
        group.Style(m_cardStyle);
    } else {
        group.Padding({16, 12, 16, 12});
        group.Margin({0, 0, 0, 4});
    }
    group.Child(content);
    return group;
}

void Window::SelectPreset(int index, int preset) {
    auto const& field = kFields[index];
    if (preset < 0 || preset >= field.choiceCount)
        return;
    m_values[index].text = field.choices[preset].value;
    // A theme stands for the panel and selection colors.
    if (wcscmp(field.key, L"theme") == 0) {
        for (PCWSTR key : {L"panelColor", L"selection.color"}) {
            int color = FieldIndex(key);
            if (color < 0)
                continue;
            m_values[color].text.clear();
            if (auto it = m_colorControls.find(color);
                it != m_colorControls.end()) {
                it->second.box.Text(L"");
            }
        }
        for (auto const& [color, controls] : m_colorControls)
            UpdateColorSwatch(color);
    }
    OnModelChanged();
}

// Draws the tiles with the theme being edited, and marks the selected one.
void Window::UpdateGalleries() {
    if (m_presetTiles.empty())
        return;
    int theme = SelectedPreset(L"theme");
    bool dark = IsSystemDarkMode();
    int darknessIndex = FieldIndex(L"backdropDarkness");
    int darkness = darknessIndex >= 0 ? m_values[darknessIndex].number : 15;
    // The previews are only redrawn when what they show changes.
    std::wstring key = std::to_wstring(darkness) + L"|" + std::to_wstring(dark);
    bool redraw = key != m_galleryKey;
    m_galleryKey = key;
    COLORREF neutral = dark ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    COLORREF systemAccent = g_accentColor.load();

    for (auto& [index, tiles] : m_presetTiles) {
        for (int i = 0; i < (int)tiles.size(); i++) {
            auto& tile = tiles[i];
            COLORREF accent = ThemeAccent(i, systemAccent);
            if (redraw) {
                COLORREF panel = ThemePanel(i, dark);
                BackdropTintColor tint = ComputeBackdropTint(i, dark, darkness);
                COLORREF sidebar =
                    MixColor(PreviewBackdrop(dark), tint.color, tint.alpha);
                tile.preview.Child(
                    MakeWindowPreview(sidebar, panel, accent, dark));
            }

            bool current = i == theme;
            tile.border.BorderBrush(muxm::SolidColorBrush(
                current ? PreviewColor(accent)
                        : PreviewColor(neutral, tile.hover ? 0.2f : 0.1f)));
            tile.border.Background(muxm::SolidColorBrush(
                PreviewColor(neutral, tile.hover ? 0.08f : 0.045f)));
            tile.label.FontWeight(winrt::Windows::UI::Text::FontWeight{
                static_cast<uint16_t>(current ? 600 : 400)});
        }
    }
}

void Window::UpdateColorSwatch(int index) {
    auto it = m_colorControls.find(index);
    if (it == m_colorControls.end())
        return;
    COLORREF color;
    if (!ParseRgb(m_values[index].text.c_str(), &color))
        color = AutoColor(kFields[index], SelectedPreset(L"theme"));
    it->second.swatch.Background(muxm::SolidColorBrush(ToXamlColor(color)));
}

mux::FrameworkElement Window::BuildPage(int pageIndex) {
    auto const& page = kFields[pageIndex];
    muxc::StackPanel panel;
    panel.Margin({36, 24, 36, 36});
    panel.MaxWidth(1000);
    panel.Children().Append(
        MakePageHeader(page.title, page.description ? page.description : L""));

    bool first = true;
    for (int i = pageIndex + 1; i < kFieldCount; i++) {
        auto const& field = kFields[i];
        if (field.kind == Kind::Page)
            break;
        if (field.kind == Kind::MenuItems) {
            panel.Children().Append(BuildMenuItemsEditor());
        } else if (field.kind == Kind::Choice &&
                   wcscmp(field.key, L"theme") == 0) {
            panel.Children().Append(BuildThemesHeader(i));
            auto gallery = BuildPresetGallery(i);
            gallery.Margin({0, 4, 0, 4});
            panel.Children().Append(MakeGroup(gallery));
        } else if (field.kind == Kind::Header) {
            auto header = MakeText(field.title, m_sectionHeaderStyle);
            if (!m_sectionHeaderStyle) {
                header.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
                header.Margin({1, 28, 0, 8});
            }
            panel.Children().Append(header);
        } else {
            auto card = MakeCard(field.glyph, field.title,
                                 field.description ? field.description : L"",
                                 MakeFieldControl(i), i);
            if (first)
                card.Margin({0, 24, 0, 4});
            panel.Children().Append(card);
            m_cards.insert_or_assign(i, card);
        }
        first = false;
    }
    UpdateCardVisibility();
    UpdateGalleries();

    muxc::ScrollViewer scroller;
    scroller.VerticalScrollBarVisibility(muxc::ScrollBarVisibility::Auto);
    scroller.Content(panel);
    return scroller;
}

// Settings that only apply with a certain value of another one are hidden
// otherwise: the specific folder only for "A specific folder".
void Window::UpdateCardVisibility() {
    int defaultFolder = -1;
    for (int i = 0; i < kFieldCount; i++) {
        if (IsValueField(kFields[i]) &&
            wcscmp(kFields[i].key, L"defaultFolder") == 0) {
            defaultFolder = i;
            break;
        }
    }
    for (auto const& [index, card] : m_cards) {
        bool visible = true;
        if (wcscmp(kFields[index].key, L"defaultFolderPath") == 0) {
            visible = defaultFolder >= 0 &&
                      m_values[defaultFolder].text == L"custom";
        }
        auto visibility =
            visible ? mux::Visibility::Visible : mux::Visibility::Collapsed;
        if (card.Visibility() != visibility)
            card.Visibility(visibility);
    }
}

void Window::OnModelChanged() {
    m_dirty = m_values != m_saved || m_items != m_savedItems;
    UpdateCardVisibility();
    UpdateGalleries();
    UpdateResetButtons();
    UpdateFooter();
}

void Window::UpdateResetButtons() {
    for (auto const& [index, button] : m_resetButtons) {
        Value defaultValue;
        if (!GetDefaultValue(kFields[index], &defaultValue))
            continue;
        auto visibility = m_values[index] == defaultValue
                              ? mux::Visibility::Collapsed
                              : mux::Visibility::Visible;
        if (button.Visibility() != visibility)
            button.Visibility(visibility);
    }
}

// Moves focus off a text or number box when the click landed outside it on
// something that doesn't take focus itself (labels, card backgrounds, empty
// space). Clicks inside popups (the number box spin buttons, combo box
// lists) aren't under the root and are left alone.
void Window::OnRootPointerPressed(
    mux::Input::PointerRoutedEventArgs const& args) {
    if (!m_focusSink || !m_root.XamlRoot())
        return;
    auto focused = mux::Input::FocusManager::GetFocusedElement(m_root.XamlRoot())
                       .try_as<mux::DependencyObject>();
    if (!focused || !focused.try_as<muxc::TextBox>())
        return;

    // The control that owns the focused text box, e.g. its NumberBox.
    mux::DependencyObject owner = focused;
    for (auto node = muxm::VisualTreeHelper::GetParent(focused); node;
         node = muxm::VisualTreeHelper::GetParent(node)) {
        if (node.try_as<muxc::NumberBox>()) {
            owner = node;
            break;
        }
    }

    auto source = args.OriginalSource().try_as<mux::DependencyObject>();
    bool underRoot = false;
    for (auto node = source; node; node = muxm::VisualTreeHelper::GetParent(node)) {
        if (node == owner)
            return;
        if (node == m_root) {
            underRoot = true;
            break;
        }
    }
    if (!underRoot)
        return;

    // Let the press finish first: a focusable control that was clicked
    // takes focus itself, and only an unchanged focus is moved.
    // Weak references: the window may be gone by the time this runs.
    m_root.DispatcherQueue().TryEnqueue(
        [weakSink = winrt::make_weak(m_focusSink),
         weakFocused = winrt::make_weak(focused)]() {
            auto sink = weakSink.get();
            auto focused = weakFocused.get();
            if (!sink || !focused || !sink.XamlRoot())
                return;
            auto now = mux::Input::FocusManager::GetFocusedElement(sink.XamlRoot())
                           .try_as<mux::DependencyObject>();
            if (now == focused)
                sink.Focus(mux::FocusState::Programmatic);
        });
}

void Window::ResetField(int index) {
    if (index < 0 || index >= kFieldCount)
        return;
    auto const& field = kFields[index];
    Value defaultValue;
    if (!GetDefaultValue(field, &defaultValue))
        return;
    m_values[index] = defaultValue;

    // Show it in the control too. Their change handlers store the same value.
    auto it = m_fieldControls.find(index);
    if (it != m_fieldControls.end()) {
        auto const& control = it->second;
        switch (field.kind) {
            case Kind::Bool:
                if (auto toggle = control.try_as<muxc::ToggleSwitch>())
                    toggle.IsOn(defaultValue.number != 0);
                break;
            case Kind::Int:
                if (auto numberBox = control.try_as<muxc::NumberBox>())
                    numberBox.Value(defaultValue.number);
                break;
            case Kind::Choice:
                if (auto comboBox = control.try_as<muxc::ComboBox>()) {
                    for (int i = 0; i < field.choiceCount; i++) {
                        if (defaultValue.text == field.choices[i].value) {
                            comboBox.SelectedIndex(i);
                            break;
                        }
                    }
                }
                break;
            case Kind::Font:
                // The first entry is File Explorer's font.
                if (auto comboBox = control.try_as<muxc::ComboBox>()) {
                    int selected = 0;
                    auto items = comboBox.Items();
                    for (uint32_t i = 1;
                         !defaultValue.text.empty() && i < items.Size(); i++) {
                        if (winrt::unbox_value_or<winrt::hstring>(
                                items.GetAt(i), L"") == defaultValue.text) {
                            selected = static_cast<int>(i);
                            break;
                        }
                    }
                    comboBox.SelectedIndex(selected);
                }
                break;
            default:
                break;
        }
    }
    if (auto color = m_colorControls.find(index);
        color != m_colorControls.end()) {
        color->second.box.Text(defaultValue.text);
        UpdateColorSwatch(index);
    }
    if (auto folder = m_folderBoxes.find(index);
        folder != m_folderBoxes.end()) {
        folder->second.Text(defaultValue.text);
    }
    OnModelChanged();
}

void Window::UpdateFooter() {
    if (!m_statusText)
        return;
    m_statusText.Text(m_saving  ? L"Saving\x2026"
                      : m_dirty ? L"You have unsaved changes."
                                : L"No unsaved changes.");
    m_savingRing.IsActive(m_saving);
    m_savingRing.Visibility(m_saving ? mux::Visibility::Visible
                                     : mux::Visibility::Collapsed);
    m_saveButton.IsEnabled(m_dirty && !m_saving);
    m_discardButton.IsEnabled(m_dirty && !m_saving);
}

void Window::ShowMessage(muxc::InfoBarSeverity severity,
                         std::wstring const& title,
                         std::wstring const& message) {
    m_infoBar.Severity(severity);
    m_infoBar.Title(title);
    m_infoBar.Message(message);
    m_infoBar.IsOpen(true);
}

void Window::Save(bool closeAfter) {
    if (m_saving) {
        m_closeAfterSave = m_closeAfterSave || closeAfter;
        return;
    }

    auto* job =
        new SaveJob{m_hwnd, BuildRegEntries(m_values, m_items), m_items.size()};
    g_workerCount++;
    HANDLE thread = CreateThread(nullptr, 0, SaveThread, job, 0, nullptr);
    if (!thread) {
        g_workerCount--;
        delete job;
        ShowMessage(muxc::InfoBarSeverity::Error,
                    L"Couldn't save the settings",
                    L"The save thread couldn't be started.");
        return;
    }
    CloseHandle(thread);

    m_saving = true;
    m_closeAfterSave = closeAfter;
    m_savingValues = m_values;
    m_savingItems = m_items;
    m_infoBar.IsOpen(false);
    UpdateFooter();
}

void Window::OnSaveCompleted(DWORD result) {
    m_saving = false;
    if (result == ERROR_SUCCESS) {
        m_saved = m_savingValues;
        m_savedItems = m_savingItems;
        m_dirty = m_values != m_saved || m_items != m_savedItems;
        if (m_closeAfterSave) {
            DestroyWindow(m_hwnd);
            return;
        }
        ShowMessage(muxc::InfoBarSeverity::Success, L"Settings saved",
                    L"File Explorer applies them in a moment.");
    } else {
        std::wstring error = DescribeSaveError(result);
        Wh_Log(L"Saving failed: %s", error.c_str());
        ShowMessage(muxc::InfoBarSeverity::Error,
                    L"Couldn't save the settings", error);
    }
    m_closeAfterSave = false;
    UpdateFooter();
}

void Window::Discard() {
    m_values = m_saved;
    m_items = m_savedItems;
    m_selectedItem = -1;
    m_infoBar.IsOpen(false);
    ShowPage(m_currentPage);
    OnModelChanged();
}

void Window::RequestClose() {
    if (g_unloading) {
        ForceClose();
        return;
    }
    if (m_saving) {
        m_closeAfterSave = true;
        return;
    }
    if (!m_dirty) {
        DestroyWindow(m_hwnd);
        return;
    }
    if (!m_dialog)
        ShowUnsavedChangesDialog();
}

void Window::ShowUnsavedChangesDialog() {
    try {
        muxc::ContentDialog dialog;
        if (auto style = FindStyle(L"DefaultContentDialogStyle"))
            dialog.Style(style);
        dialog.XamlRoot(m_root.XamlRoot());
        dialog.RequestedTheme(m_root.RequestedTheme());
        dialog.Title(BoxString(L"Save your changes?"));
        dialog.Content(BoxString(std::wstring(L"Your changes to the ") +
                                 kModName +
                                 L" settings haven't been saved yet."));
        dialog.PrimaryButtonText(L"Save");
        dialog.SecondaryButtonText(L"Don't save");
        dialog.CloseButtonText(L"Cancel");
        dialog.DefaultButton(muxc::ContentDialogButton::Primary);
        m_dialog = dialog;

        dialog.ShowAsync().Completed(
            [this](
                wf::IAsyncOperation<muxc::ContentDialogResult> const& operation,
                wf::AsyncStatus status) {
                if (g_instance != this)
                    return;
                m_dialog = nullptr;
                if (status != wf::AsyncStatus::Completed)
                    return;
                switch (operation.GetResults()) {
                    case muxc::ContentDialogResult::Primary:
                        Save(true);
                        break;
                    case muxc::ContentDialogResult::Secondary:
                        DestroyWindow(m_hwnd);
                        break;
                    default:
                        break;
                }
            });
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
        m_dialog = nullptr;
    }
}

void Window::ForceClose() {
    // A file or color dialog runs a nested message loop with this window as
    // its owner, cancel it first. The close message is posted again until
    // the window is gone.
    if (m_modalDepth > 0) {
        if (HWND hPopupWnd = GetWindow(m_hwnd, GW_ENABLEDPOPUP))
            PostMessageW(hPopupWnd, WM_CLOSE, 0, 0);
        return;
    }
    DestroyWindow(m_hwnd);
}

void Window::PickColor(int index) {
    if (index < 0 || index >= kFieldCount ||
        kFields[index].kind != Kind::Color) {
        return;
    }
    static COLORREF customColors[16];
    CHOOSECOLORW cc{sizeof(cc)};
    cc.hwndOwner = m_hwnd;
    cc.lpCustColors = customColors;
    COLORREF current;
    cc.rgbResult = ParseRgb(m_values[index].text.c_str(), &current)
                       ? current
                       : AutoColor(kFields[index], SelectedPreset(L"theme"));
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    m_modalDepth++;
    BOOL chosen = ChooseColorW(&cc);
    m_modalDepth--;
    if (!chosen || g_unloading || g_instance != this)
        return;
    WCHAR text[8];
    swprintf_s(text, ARRAYSIZE(text), L"%02X%02X%02X", GetRValue(cc.rgbResult),
               GetGValue(cc.rgbResult), GetBValue(cc.rgbResult));
    auto it = m_colorControls.find(index);
    if (it != m_colorControls.end()) {
        it->second.box.Text(text);  // Updates the value.
    } else {
        m_values[index].text = text;
        OnModelChanged();
    }
}

void Window::ExportSettings() {
    m_modalDepth++;
    std::wstring path = BrowseForSaveFile(m_hwnd);
    m_modalDepth--;
    if (path.empty() || g_unloading || g_instance != this)
        return;

    auto entries = BuildRegEntries(m_values, m_items);
    bool isJson = LowerText(PathFindExtensionW(path.c_str())) == L".json";
    if (WriteUtf8File(path, isJson ? BuildSettingsJson(entries)
                                   : BuildSettingsYaml(entries))) {
        ShowMessage(muxc::InfoBarSeverity::Success, L"Settings exported", path);
    } else {
        ShowMessage(muxc::InfoBarSeverity::Error,
                    L"Couldn't export the settings",
                    L"Writing " + path + L" failed (error " +
                        std::to_wstring(GetLastError()) + L").");
    }
}

void Window::ImportSettings() {
    m_modalDepth++;
    std::wstring path = BrowseForOpenFile(m_hwnd);
    m_modalDepth--;
    if (path.empty() || g_unloading || g_instance != this)
        return;

    std::wstring text = ReadTextFile(path);
    Values imported = m_values;
    MenuItems importedItems = m_items;
    std::wstring error;
    if (text.empty()) {
        error =
            L"The file couldn't be read, or it's empty or larger than 1 MB.";
    } else if (ImportSettingsText(text, IsJsonSettingsFile(path, text),
                                  &imported, &importedItems, &error)) {
        m_values = imported;
        m_items = importedItems;
        m_selectedItem = -1;
        ShowPage(m_currentPage);
        OnModelChanged();
        ShowMessage(muxc::InfoBarSeverity::Success, L"Settings imported",
                    L"Review them, then click Save to apply them.");
        return;
    }
    ShowMessage(muxc::InfoBarSeverity::Error, L"Couldn't import the settings",
                error);
}

////////////////////////////////////////////////////////////////////////////////
// The custom context menu items

PCWSTR MenuActionGlyph(MenuAction action) {
    switch (action) {
        case MenuAction::Run:
            return L"\xE756";
        case MenuAction::Open:
            return L"\xE8E5";
        case MenuAction::CopyPath:
        case MenuAction::CopyName:
            return L"\xE8C8";
        case MenuAction::NewFolder:
            return L"\xE8F4";
        case MenuAction::NewTextFile:
            return L"\xE8A5";
        case MenuAction::ToggleHidden:
            return L"\xE7B3";
        case MenuAction::ToggleExtensions:
            return L"\xE8AC";
        case MenuAction::Refresh:
            return L"\xE72C";
        case MenuAction::Properties:
            return L"\xE946";
        case MenuAction::Separator:
            return L"\xE76F";
    }
    return L"\xE8FD";
}

std::wstring DescribeMenuItem(CustomMenuItem const& item) {
    std::wstring text = kMenuActions[(int)item.action].label;
    if ((item.action == MenuAction::Run || item.action == MenuAction::Open) &&
        !item.command.empty()) {
        text += L": " + item.command;
        if (item.action == MenuAction::Run && !item.arguments.empty())
            text += L" " + item.arguments;
    }
    if (!item.submenu.empty())
        text += L" \xB7 in " + item.submenu;
    if (item.showFor != MenuShowFor::Always)
        text += std::wstring(L" \xB7 ") + kMenuShowFor[(int)item.showFor].label;
    if (item.admin && item.action == MenuAction::Run)
        text += L" \xB7 as administrator";
    return text;
}

muxc::Button MakeIconButton(PCWSTR glyph, PCWSTR text, PCWSTR tooltip) {
    muxc::StackPanel content;
    content.Orientation(muxc::Orientation::Horizontal);
    content.Spacing(8);
    auto icon = MakeGlyph(glyph, 14);
    icon.VerticalAlignment(mux::VerticalAlignment::Center);
    content.Children().Append(icon);
    if (text) {
        muxc::TextBlock label;
        label.Text(text);
        label.VerticalAlignment(mux::VerticalAlignment::Center);
        content.Children().Append(label);
    }
    muxc::Button button;
    button.Content(content);
    if (tooltip)
        muxc::ToolTipService::SetToolTip(button, BoxString(tooltip));
    return button;
}

CustomMenuItem* Window::SelectedMenuItem() {
    if (m_selectedItem < 0 || m_selectedItem >= (int)m_items.size())
        return nullptr;
    return &m_items[m_selectedItem];
}

mux::FrameworkElement Window::BuildMenuItemsEditor() {
    muxc::StackPanel editor;
    editor.Spacing(8);

    // Toolbar.
    muxc::Grid toolbar;
    toolbar.ColumnSpacing(8);
    AddGridColumn(toolbar, StarLength());
    AddGridColumn(toolbar, AutoLength());
    muxc::StackPanel commands;
    commands.Orientation(muxc::Orientation::Horizontal);
    commands.Spacing(8);
    auto addButton = MakeIconButton(L"\xE710", L"Add item", nullptr);
    if (auto style = FindStyle(L"AccentButtonStyle"))
        addButton.Style(style);
    addButton.Click([this](auto&&, auto&&) { AddMenuItem(false); });
    commands.Children().Append(addButton);
    auto separatorButton = MakeIconButton(L"\xE76F", L"Add separator", nullptr);
    separatorButton.Click([this](auto&&, auto&&) { AddMenuItem(true); });
    commands.Children().Append(separatorButton);
    m_itemUpButton = MakeIconButton(L"\xE74A", nullptr, L"Move up");
    m_itemUpButton.Click([this](auto&&, auto&&) { MoveMenuItem(-1); });
    commands.Children().Append(m_itemUpButton);
    m_itemDownButton = MakeIconButton(L"\xE74B", nullptr, L"Move down");
    m_itemDownButton.Click([this](auto&&, auto&&) { MoveMenuItem(1); });
    commands.Children().Append(m_itemDownButton);
    m_itemDuplicateButton = MakeIconButton(L"\xE8C8", nullptr, L"Duplicate");
    m_itemDuplicateButton.Click([this](auto&&, auto&&) { DuplicateMenuItem(); });
    commands.Children().Append(m_itemDuplicateButton);
    m_itemDeleteButton = MakeIconButton(L"\xE74D", nullptr, L"Delete");
    m_itemDeleteButton.Click([this](auto&&, auto&&) { DeleteMenuItem(); });
    commands.Children().Append(m_itemDeleteButton);
    toolbar.Children().Append(commands);
    auto defaultsButton =
        MakeIconButton(L"\xE777", L"Restore defaults",
                       L"Replace the items with the default ones");
    defaultsButton.Click([this](auto&&, auto&&) {
        m_items = DefaultMenuItems();
        m_selectedItem = -1;
        RebuildMenuItemList(-1);
        OnModelChanged();
    });
    muxc::Grid::SetColumn(defaultsButton, 1);
    toolbar.Children().Append(defaultsButton);
    editor.Children().Append(toolbar);

    // The list, on a card.
    muxc::Border listCard;
    if (m_cardStyle)
        listCard.Style(m_cardStyle);
    listCard.Padding({4, 4, 4, 4});
    m_itemList = muxc::ListView();
    m_itemList.SelectionMode(muxc::ListViewSelectionMode::Single);
    m_itemList.SelectionChanged([this](auto&&, auto&&) {
        if (m_loadingItemEditor || !m_itemList)
            return;
        SelectMenuItem(m_itemList.SelectedIndex());
    });
    // Items are reordered by dragging them. The list moves the row itself;
    // the item is then moved to the row's new place and the list rebuilt.
    m_itemList.CanDragItems(true);
    m_itemList.CanReorderItems(true);
    m_itemList.AllowDrop(true);
    m_itemList.DragItemsStarting(
        [this](auto&&, muxc::DragItemsStartingEventArgs const& args) {
            m_draggedItem = -1;
            auto dragged = args.Items();
            uint32_t index = 0;
            if (m_itemList && dragged.Size() == 1 &&
                m_itemList.Items().IndexOf(dragged.GetAt(0), index)) {
                m_draggedItem = (int)index;
            } else {
                args.Cancel(true);
            }
        });
    m_itemList.DragItemsCompleted(
        [this](auto&&, muxc::DragItemsCompletedEventArgs const& args) {
            int from = m_draggedItem;
            m_draggedItem = -1;
            if (!m_itemList || from < 0 || from >= (int)m_items.size())
                return;
            auto dragged = args.Items();
            uint32_t index = 0;
            int to = from;
            if (dragged.Size() == 1 &&
                m_itemList.Items().IndexOf(dragged.GetAt(0), index)) {
                to = std::min((int)index, (int)m_items.size() - 1);
            }
            // The list is rebuilt after its own drag handling is done.
            m_itemList.DispatcherQueue().TryEnqueue([this, from, to]() {
                if (!m_itemList || from >= (int)m_items.size() ||
                    to >= (int)m_items.size()) {
                    return;
                }
                if (to != from) {
                    CustomMenuItem moved = std::move(m_items[from]);
                    m_items.erase(m_items.begin() + from);
                    m_items.insert(m_items.begin() + to, std::move(moved));
                }
                RebuildMenuItemList(to);
                if (to != from)
                    OnModelChanged();
            });
        });
    listCard.Child(m_itemList);
    editor.Children().Append(listCard);

    // The selected item's properties.
    m_itemEditorHost = muxc::StackPanel();
    editor.Children().Append(m_itemEditorHost);

    RebuildMenuItemList(m_selectedItem);
    return editor;
}

mux::UIElement Window::MakeMenuItemRow(int index) {
    muxc::Grid row;
    row.ColumnSpacing(14);
    row.Padding({4, 6, 4, 6});
    AddGridColumn(row, AutoLength());
    AddGridColumn(row, StarLength());
    MenuItemRow parts;
    parts.icon = MakeGlyph(L"\xE8FD", 16);
    parts.icon.VerticalAlignment(mux::VerticalAlignment::Center);
    row.Children().Append(parts.icon);
    muxc::StackPanel text;
    text.VerticalAlignment(mux::VerticalAlignment::Center);
    parts.title = muxc::TextBlock();
    parts.title.TextTrimming(mux::TextTrimming::CharacterEllipsis);
    text.Children().Append(parts.title);
    parts.details = MakeText(L"", m_secondaryTextStyle);
    parts.details.TextWrapping(mux::TextWrapping::NoWrap);
    parts.details.TextTrimming(mux::TextTrimming::CharacterEllipsis);
    text.Children().Append(parts.details);
    muxc::Grid::SetColumn(text, 1);
    row.Children().Append(text);
    if (index >= (int)m_itemRows.size())
        m_itemRows.resize(index + 1);
    m_itemRows[index] = parts;
    UpdateMenuItemRow(index);
    return row;
}

void Window::UpdateMenuItemRow(int index) {
    if (index < 0 || index >= (int)m_itemRows.size() ||
        index >= (int)m_items.size() || !m_itemRows[index].title) {
        return;
    }
    auto const& item = m_items[index];
    auto& row = m_itemRows[index];
    row.icon.Glyph(MenuActionGlyph(item.action));
    bool separator = item.action == MenuAction::Separator;
    std::wstring title = separator ? L"Separator"
                         : item.name.empty() ? L"(unnamed)"
                                             : item.name;
    if (!separator) {
        // Without the access key marker.
        std::wstring shown;
        for (size_t i = 0; i < title.size(); i++) {
            if (title[i] == L'&' && i + 1 < title.size()) {
                i++;
                shown += title[i];
                continue;
            }
            shown += title[i];
        }
        title = shown;
    }
    row.title.Text(title);
    row.title.Opacity(separator ? 0.7 : 1.0);
    row.details.Text(separator ? (item.submenu.empty()
                                      ? std::wstring(L"Between items")
                                      : L"In " + item.submenu)
                               : DescribeMenuItem(item));
}

void Window::RebuildMenuItemList(int select) {
    if (!m_itemList)
        return;
    m_loadingItemEditor = true;
    m_itemRows.clear();
    auto items = m_itemList.Items();
    items.Clear();
    for (int i = 0; i < (int)m_items.size(); i++)
        items.Append(MakeMenuItemRow(i));
    if (select >= (int)m_items.size())
        select = (int)m_items.size() - 1;
    m_itemList.SelectedIndex(select);
    m_loadingItemEditor = false;
    SelectMenuItem(select);
}

void Window::SelectMenuItem(int index) {
    m_selectedItem = index >= 0 && index < (int)m_items.size() ? index : -1;
    if (m_itemList && m_itemList.SelectedIndex() != m_selectedItem) {
        m_loadingItemEditor = true;
        m_itemList.SelectedIndex(m_selectedItem);
        m_loadingItemEditor = false;
    }
    BuildMenuItemEditor();
    UpdateMenuItemButtons();
}

void Window::UpdateMenuItemButtons() {
    if (!m_itemUpButton)
        return;
    bool selected = m_selectedItem >= 0;
    m_itemUpButton.IsEnabled(selected && m_selectedItem > 0);
    m_itemDownButton.IsEnabled(selected &&
                               m_selectedItem + 1 < (int)m_items.size());
    m_itemDuplicateButton.IsEnabled(selected);
    m_itemDeleteButton.IsEnabled(selected);
}

void Window::BuildMenuItemEditor() {
    if (!m_itemEditorHost)
        return;
    m_itemEditorHost.Children().Clear();
    m_itemName = nullptr;
    m_itemAction = nullptr;
    m_itemCommand = nullptr;
    m_itemArguments = nullptr;
    m_itemShowFor = nullptr;
    m_itemSubmenu = nullptr;
    m_itemIcon = nullptr;
    m_itemAdmin = nullptr;
    m_itemCommandControls.clear();
    m_itemRunControls.clear();
    m_itemNamedControls.clear();

    CustomMenuItem* item = SelectedMenuItem();
    if (!item) {
        auto hint = MakeText(m_items.empty()
                                 ? L"The menu has no items. Add one with Add "
                                   L"item, or click Restore defaults."
                                 : L"Select an item to edit it.",
                             m_secondaryTextStyle);
        hint.Margin({2, 4, 0, 0});
        m_itemEditorHost.Children().Append(hint);
        return;
    }
    m_loadingItemEditor = true;
    int index = m_selectedItem;

    auto header = MakeText(L"Item", m_sectionHeaderStyle);
    if (!m_sectionHeaderStyle) {
        header.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
        header.Margin({1, 20, 0, 8});
    }
    m_itemEditorHost.Children().Append(header);

    muxc::Border card;
    if (m_cardStyle)
        card.Style(m_cardStyle);
    card.Padding({16, 16, 16, 16});
    muxc::Grid grid;
    grid.ColumnSpacing(16);
    grid.RowSpacing(12);
    AddGridColumn(grid, PixelLength(150));
    AddGridColumn(grid, StarLength());
    card.Child(grid);
    m_itemEditorHost.Children().Append(card);

    int row = 0;
    auto addRow = [&](PCWSTR label, PCWSTR description,
                      mux::FrameworkElement const& control) {
        AddGridRow(grid, AutoLength());
        muxc::StackPanel labels;
        labels.VerticalAlignment(mux::VerticalAlignment::Center);
        muxc::TextBlock title;
        title.Text(label);
        labels.Children().Append(title);
        if (description)
            labels.Children().Append(MakeText(description, m_secondaryTextStyle));
        muxc::Grid::SetRow(labels, row);
        grid.Children().Append(labels);
        control.VerticalAlignment(mux::VerticalAlignment::Center);
        muxc::Grid::SetRow(control, row);
        muxc::Grid::SetColumn(control, 1);
        grid.Children().Append(control);
        row++;
    };
    // A text box with buttons right of it.
    auto withButtons = [](muxc::TextBox const& box,
                          std::vector<mux::FrameworkElement> buttons) {
        muxc::Grid line;
        line.ColumnSpacing(8);
        AddGridColumn(line, StarLength());
        line.Children().Append(box);
        int column = 1;
        for (auto const& button : buttons) {
            AddGridColumn(line, AutoLength());
            muxc::Grid::SetColumn(button, column++);
            line.Children().Append(button);
        }
        return line;
    };
    auto onText = [this, index](std::function<void(CustomMenuItem&,
                                                   std::wstring const&)> set) {
        return [this, index, set](wf::IInspectable const& sender,
                                  muxc::TextChangedEventArgs const&) {
            if (m_loadingItemEditor || index != m_selectedItem)
                return;
            set(m_items[index], std::wstring(sender.as<muxc::TextBox>().Text()));
            OnMenuItemEdited();
        };
    };

    m_itemName = muxc::TextBox();
    m_itemName.Text(item->name);
    m_itemName.PlaceholderText(L"Text of the item");
    m_itemName.TextChanged(onText(
        [](CustomMenuItem& it, std::wstring const& v) { it.name = v; }));
    addRow(L"Name", L"An & before a letter makes it the access key.",
           m_itemName);
    m_itemNamedControls.push_back(m_itemName);

    m_itemAction = muxc::ComboBox();
    m_itemAction.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
    for (auto const& action : kMenuActions)
        m_itemAction.Items().Append(BoxString(action.label));
    m_itemAction.SelectedIndex((int)item->action);
    m_itemAction.SelectionChanged([this, index](auto&&, auto&&) {
        if (m_loadingItemEditor || index != m_selectedItem)
            return;
        int selected = m_itemAction.SelectedIndex();
        if (selected < 0 || selected >= (int)ARRAYSIZE(kMenuActions))
            return;
        m_items[index].action = static_cast<MenuAction>(selected);
        UpdateMenuItemEditorState();
        OnMenuItemEdited();
    });
    addRow(L"Action", nullptr, m_itemAction);

    m_itemCommand = muxc::TextBox();
    m_itemCommand.Text(item->command);
    m_itemCommand.PlaceholderText(L"For example wt.exe, or a folder or URL");
    m_itemCommand.TextChanged(onText(
        [](CustomMenuItem& it, std::wstring const& v) { it.command = v; }));
    auto commandBrowse = MakeTextButton(L"Browse\x2026");
    commandBrowse.Click([this, index](auto&&, auto&&) {
        PostMessageW(m_hwnd, kMsgBrowseCommand, (WPARAM)index, 0);
    });
    addRow(L"Program or path",
           L"Placeholders and environment variables can be used.",
           withButtons(m_itemCommand, {commandBrowse}));
    m_itemCommandControls.push_back(m_itemCommand);
    m_itemCommandControls.push_back(commandBrowse);

    m_itemArguments = muxc::TextBox();
    m_itemArguments.Text(item->arguments);
    m_itemArguments.TextChanged(onText(
        [](CustomMenuItem& it, std::wstring const& v) { it.arguments = v; }));
    muxc::DropDownButton placeholders;
    placeholders.Content(BoxString(L"Insert"));
    muxc::ToolTipService::SetToolTip(placeholders,
                                     BoxString(L"Insert a placeholder"));
    muxc::MenuFlyout placeholderMenu;
    placeholderMenu.Placement(
        mux::Controls::Primitives::FlyoutPlacementMode::BottomEdgeAlignedRight);
    static const std::pair<PCWSTR, PCWSTR> kPlaceholders[] = {
        {L"\"%folder%\"", L"The current folder"},
        {L"%selected%", L"All selected items, each in quotes"},
        {L"\"%first%\"", L"The first selected item"},
        {L"%name%", L"The name of the first selected item"},
        {L"\"%path%\"", L"The first selected item, or the current folder"},
        {L"%count%", L"The number of selected items"},
    };
    for (auto const& [placeholder, label] : kPlaceholders) {
        muxc::MenuFlyoutItem entry;
        entry.Text(std::wstring(placeholder) + L"  \x2013  " + label);
        std::wstring value = placeholder;
        entry.Click([this, value](auto&&, auto&&) {
            if (!m_itemArguments)
                return;
            std::wstring text(m_itemArguments.Text());
            int start = std::clamp(m_itemArguments.SelectionStart(), 0,
                                   (int)text.size());
            int length = std::clamp(m_itemArguments.SelectionLength(), 0,
                                    (int)text.size() - start);
            std::wstring insert = value;
            if (start > 0 && text[start - 1] != L' ')
                insert = L" " + insert;
            text.replace(start, length, insert);
            m_itemArguments.Text(text);  // Updates the item.
            m_itemArguments.SelectionStart(start + (int)insert.size());
            m_itemArguments.Focus(mux::FocusState::Programmatic);
        });
        placeholderMenu.Items().Append(entry);
    }
    placeholders.Flyout(placeholderMenu);
    addRow(L"Arguments", L"For Run a program.",
           withButtons(m_itemArguments, {placeholders}));
    m_itemRunControls.push_back(m_itemArguments);
    m_itemRunControls.push_back(placeholders);

    m_itemShowFor = muxc::ComboBox();
    m_itemShowFor.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
    for (auto const& showFor : kMenuShowFor)
        m_itemShowFor.Items().Append(BoxString(showFor.label));
    m_itemShowFor.SelectedIndex((int)item->showFor);
    m_itemShowFor.SelectionChanged([this, index](auto&&, auto&&) {
        if (m_loadingItemEditor || index != m_selectedItem)
            return;
        int selected = m_itemShowFor.SelectedIndex();
        if (selected < 0 || selected >= (int)ARRAYSIZE(kMenuShowFor))
            return;
        m_items[index].showFor = static_cast<MenuShowFor>(selected);
        OnMenuItemEdited();
    });
    addRow(L"Show", nullptr, m_itemShowFor);

    m_itemSubmenu = muxc::TextBox();
    m_itemSubmenu.Text(item->submenu);
    m_itemSubmenu.PlaceholderText(L"The main menu");
    m_itemSubmenu.TextChanged(onText(
        [](CustomMenuItem& it, std::wstring const& v) { it.submenu = v; }));
    muxc::DropDownButton submenuChoose;
    submenuChoose.Content(BoxString(L"Choose"));
    muxc::MenuFlyout submenuMenu;
    submenuMenu.Placement(
        mux::Controls::Primitives::FlyoutPlacementMode::BottomEdgeAlignedRight);
    // Filled when it opens, with the submenus the items have then.
    submenuMenu.Opening([this](wf::IInspectable const& sender, auto&&) {
        auto entries = sender.as<muxc::MenuFlyout>().Items();
        entries.Clear();
        std::vector<std::wstring> names;
        for (auto const& it : m_items) {
            if (!it.submenu.empty() &&
                std::find(names.begin(), names.end(), it.submenu) ==
                    names.end()) {
                names.push_back(it.submenu);
            }
        }
        auto add = [this, &entries](std::wstring const& text,
                                    std::wstring const& value) {
            muxc::MenuFlyoutItem entry;
            entry.Text(text);
            entry.Click([this, value](auto&&, auto&&) {
                if (m_itemSubmenu)
                    m_itemSubmenu.Text(value);
            });
            entries.Append(entry);
        };
        add(L"The main menu (no submenu)", L"");
        if (!names.empty())
            entries.Append(muxc::MenuFlyoutSeparator());
        for (auto const& name : names)
            add(name, name);
    });
    submenuChoose.Flyout(submenuMenu);
    addRow(L"Submenu",
           L"Items with the same submenu name are grouped into a submenu.",
           withButtons(m_itemSubmenu, {submenuChoose}));

    m_itemIcon = muxc::TextBox();
    m_itemIcon.Text(item->icon);
    m_itemIcon.PlaceholderText(L"Automatic");
    m_itemIcon.TextChanged(onText(
        [](CustomMenuItem& it, std::wstring const& v) { it.icon = v; }));
    auto iconBrowse = MakeTextButton(L"Browse\x2026");
    iconBrowse.Click([this, index](auto&&, auto&&) {
        PostMessageW(m_hwnd, kMsgBrowseIcon, (WPARAM)index, 0);
    });
    auto iconNone = MakeTextButton(L"None");
    muxc::ToolTipService::SetToolTip(iconNone, BoxString(L"Show no icon"));
    iconNone.Click([this](auto&&, auto&&) {
        if (m_itemIcon)
            m_itemIcon.Text(L"none");
    });
    addRow(L"Icon",
           L"An .ico, .exe or .dll file with an optional \",index\". Empty "
           L"picks one automatically, \"none\" shows no icon.",
           withButtons(m_itemIcon, {iconBrowse, iconNone}));
    m_itemNamedControls.push_back(m_itemIcon);
    m_itemNamedControls.push_back(iconBrowse);
    m_itemNamedControls.push_back(iconNone);

    m_itemAdmin = muxc::ToggleSwitch();
    m_itemAdmin.IsOn(item->admin);
    m_itemAdmin.Toggled([this, index](auto&&, auto&&) {
        if (m_loadingItemEditor || index != m_selectedItem)
            return;
        m_items[index].admin = m_itemAdmin.IsOn();
        OnMenuItemEdited();
    });
    addRow(L"Run as administrator", L"For Run a program.", m_itemAdmin);
    m_itemRunControls.push_back(m_itemAdmin);

    UpdateMenuItemEditorState();
    m_loadingItemEditor = false;
}

// Only the fields the action uses are enabled.
void Window::UpdateMenuItemEditorState() {
    CustomMenuItem* item = SelectedMenuItem();
    if (!item)
        return;
    bool run = item->action == MenuAction::Run;
    bool open = item->action == MenuAction::Open;
    bool separator = item->action == MenuAction::Separator;
    for (auto const& control : m_itemCommandControls)
        control.IsEnabled(run || open);
    for (auto const& control : m_itemRunControls)
        control.IsEnabled(run);
    for (auto const& control : m_itemNamedControls)
        control.IsEnabled(!separator);
    if (m_itemShowFor)
        m_itemShowFor.IsEnabled(!separator);
}

void Window::OnMenuItemEdited() {
    UpdateMenuItemRow(m_selectedItem);
    OnModelChanged();
}

void Window::AddMenuItem(bool separator) {
    CustomMenuItem item;
    if (separator) {
        item.action = MenuAction::Separator;
    } else {
        item.name = L"New item";
        item.action = MenuAction::Run;
    }
    // After the selected item, in its submenu.
    int at = (int)m_items.size();
    if (CustomMenuItem* selected = SelectedMenuItem()) {
        item.submenu = selected->submenu;
        at = m_selectedItem + 1;
    }
    m_items.insert(m_items.begin() + at, item);
    RebuildMenuItemList(at);
    OnModelChanged();
    if (!separator && m_itemName) {
        m_itemName.Focus(mux::FocusState::Programmatic);
        m_itemName.SelectAll();
    }
}

void Window::MoveMenuItem(int delta) {
    int from = m_selectedItem;
    int to = from + delta;
    if (from < 0 || to < 0 || to >= (int)m_items.size())
        return;
    std::swap(m_items[from], m_items[to]);
    RebuildMenuItemList(to);
    OnModelChanged();
}

void Window::DuplicateMenuItem() {
    CustomMenuItem* selected = SelectedMenuItem();
    if (!selected)
        return;
    CustomMenuItem copy = *selected;
    int at = m_selectedItem + 1;
    m_items.insert(m_items.begin() + at, copy);
    RebuildMenuItemList(at);
    OnModelChanged();
}

void Window::DeleteMenuItem() {
    if (!SelectedMenuItem())
        return;
    int at = m_selectedItem;
    m_items.erase(m_items.begin() + at);
    RebuildMenuItemList(std::min(at, (int)m_items.size() - 1));
    OnModelChanged();
}

void Window::BrowseMenuItemCommand(int index) {
    if (index != m_selectedItem || !m_itemCommand)
        return;
    m_modalDepth++;
    std::wstring path = BrowseForProgram(m_hwnd);
    m_modalDepth--;
    if (path.empty() || g_unloading || g_instance != this ||
        index != m_selectedItem || !m_itemCommand) {
        return;
    }
    m_itemCommand.Text(path);  // Updates the item.
}

void Window::BrowseFolderField(int index) {
    if (index < 0 || index >= kFieldCount ||
        kFields[index].kind != Kind::Folder) {
        return;
    }
    m_modalDepth++;
    std::wstring path = BrowseForFolder(m_hwnd, m_values[index].text);
    m_modalDepth--;
    if (path.empty() || g_unloading || g_instance != this)
        return;
    auto it = m_folderBoxes.find(index);
    if (it != m_folderBoxes.end()) {
        it->second.Text(path);  // Updates the value.
    } else {
        m_values[index].text = path;
        OnModelChanged();
    }
}

void Window::BrowseMenuItemIcon(int index) {
    if (index != m_selectedItem || !m_itemIcon)
        return;
    std::wstring current(m_itemIcon.Text());
    WCHAR path[MAX_PATH] = L"%SystemRoot%\\System32\\shell32.dll";
    int iconIndex = 0;
    if (!current.empty() && _wcsicmp(current.c_str(), L"none") != 0) {
        size_t comma = current.rfind(L',');
        std::wstring file = current;
        if (comma != std::wstring::npos) {
            iconIndex = _wtoi(current.c_str() + comma + 1);
            file = current.substr(0, comma);
        }
        wcsncpy_s(path, ARRAYSIZE(path), file.c_str(), _TRUNCATE);
    }
    m_modalDepth++;
    int chosen = PickIconDlg(m_hwnd, path, ARRAYSIZE(path), &iconIndex);
    m_modalDepth--;
    if (!chosen || g_unloading || g_instance != this ||
        index != m_selectedItem || !m_itemIcon) {
        return;
    }
    m_itemIcon.Text(std::wstring(path) + L"," + std::to_wstring(iconIndex));
}

////////////////////////////////////////////////////////////////////////////////
// Entry points

// Runs on the thread of the File Explorer window `owner`.
void Open(HWND owner) {
    if (g_unloading || !g_classRegistered)
        return;
    if (HWND existing = g_window.load()) {
        if (IsWindow(existing)) {
            if (IsIconic(existing))
                ShowWindowAsync(existing, SW_RESTORE);
            SetForegroundWindow(existing);
            return;
        }
    }
    if (g_creating.exchange(true))
        return;

    owner = owner ? GetAncestor(owner, GA_ROOT) : nullptr;
    auto* window = new Window();
    if (window->Create(owner)) {
        g_instance = window;
        g_window = window->Hwnd();
    } else if (HWND hWnd = window->Hwnd()) {
        // Deletes the window object.
        DestroyWindow(hWnd);
    } else {
        delete window;
    }
    g_creating = false;

    if (g_unloading) {
        if (HWND hWnd = g_window.load())
            PostMessageW(hWnd, kMsgClose, 0, 0);
    }
}

bool Register() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    g_classRegistered = RegisterClassExW(&wc) != 0;
    if (!g_classRegistered) {
        Wh_Log(L"RegisterClassEx failed for the settings window: %u",
               GetLastError());
    }
    return g_classRegistered;
}

// Closes the window on its own thread, waiting while a file or color dialog
// of it is being canceled, then unregisters the class.
void Unregister() {
    for (int i = 0; i < 100; i++) {
        HWND hWnd = g_window.load();
        if (hWnd && !IsWindow(hWnd)) {
            g_window.compare_exchange_strong(hWnd, nullptr);
            hWnd = nullptr;
        }
        if (!hWnd && !g_creating)
            break;
        if (hWnd)
            PostMessageW(hWnd, kMsgClose, 0, 0);
        Sleep(100);
    }
    if (g_classRegistered) {
        UnregisterClassW(kClassName, GetCurrentModuleHandle());
        g_classRegistered = false;
    }
}

}  // namespace SettingsUi

////////////////////////////////////////////////////////////////////////////////
// Sidebar and Home page interaction

int HitTest(WindowState* s, LPARAM lParam) {
    float x = PxToDip(s, GET_X_LPARAM(lParam));
    float y = PxToDip(s, GET_Y_LPARAM(lParam));
    for (size_t i = 0; i < s->hits.size(); i++) {
        auto const& r = s->hits[i].rect;
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom)
            return static_cast<int>(i);
    }
    return -1;
}

void OpenPath(PCWSTR path) {
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.lpFile = path;
    info.nShow = SW_SHOWNORMAL;
    ShellExecuteExW(&info);
}

void ShowInFolder(PCWSTR path) {
    PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(path);
    if (pidl) {
        SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        ILFree(pidl);
    }
}

void OpenHome(WindowState* s) {
    s->homeOpen = true;
    s->homeOpenedAt = s->currentParsing;
    s->homeScroll = 0;
    s->homeSelection.clear();
    s->homeDriveSelected = -1;
    s->homeMarquee = false;
    SyncHome(s);
    UpdateHeaderForHome(s);
    Relayout(s);
    UpdateRegion(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
}

void UpdateTooltipRect(WindowState* s);

void ToggleSidebar(WindowState* s) {
    s->collapsed = !s->collapsed;
    Wh_SetIntValue(L"sidebarCollapsed", s->collapsed ? 1 : 0);
    s->scrollY = 0;
    s->hover = -1;
    UpdateHeaderMargins(s);
    Relayout(s);
    UpdateTooltipRect(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
}

// "::{4234D49B-...}\AUMID" (an item of the Apps folder) as
// "shell:AppsFolder\AUMID", which ShellExecute starts.
std::wstring NormalizeAppsFolderPath(std::wstring path) {
    constexpr WCHAR kAppsFolder[] = L"::{4234D49B-0245-4DF3-B780-3893943456E1}\\";
    size_t length = ARRAYSIZE(kAppsFolder) - 1;
    if (path.size() > length &&
        _wcsnicmp(path.c_str(), kAppsFolder, length) == 0) {
        return L"shell:AppsFolder\\" + path.substr(length);
    }
    return path;
}

enum class PickKind { Folder, File, App, Image };

// A file picker; returns the chosen paths (none when canceled).
std::vector<std::wstring> PickPaths(HWND owner,
                                    PickKind kind,
                                    bool multiple,
                                    PCWSTR title) {
    std::vector<std::wstring> paths;
    winrt::com_ptr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dialog.put())))) {
        return paths;
    }
    FILEOPENDIALOGOPTIONS options = 0;
    dialog->GetOptions(&options);
    if (multiple)
        options |= FOS_ALLOWMULTISELECT;
    switch (kind) {
        case PickKind::Folder:
            options |= FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM;
            break;
        case PickKind::App:
            // Not only file system items: apps of the Apps folder too.
            options |= FOS_NODEREFERENCELINKS | FOS_FILEMUSTEXIST;
            options &= ~FOS_FORCEFILESYSTEM;
            break;
        default:
            options |= FOS_NODEREFERENCELINKS | FOS_FILEMUSTEXIST |
                       FOS_FORCEFILESYSTEM;
            break;
    }
    dialog->SetOptions(options);
    dialog->SetTitle(title);
    if (kind == PickKind::App) {
        COMDLG_FILTERSPEC filters[] = {
            {L"Programs",
             L"*.exe;*.lnk;*.bat;*.cmd;*.ps1;*.msc;*.appref-ms;*.url;*.com"},
            {L"All files", L"*.*"},
        };
        dialog->SetFileTypes(ARRAYSIZE(filters), filters);
        winrt::com_ptr<IShellItem> folder;
        if (SUCCEEDED(SHGetKnownFolderItem(FOLDERID_CommonPrograms,
                                           KF_FLAG_DEFAULT, nullptr,
                                           IID_PPV_ARGS(folder.put())))) {
            dialog->SetDefaultFolder(folder.get());
        }
    } else if (kind == PickKind::Image) {
        COMDLG_FILTERSPEC filters[] = {
            {L"Icons and images",
             L"*.ico;*.exe;*.dll;*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.tif;*.tiff;"
             L"*.webp"},
            {L"All files", L"*.*"},
        };
        dialog->SetFileTypes(ARRAYSIZE(filters), filters);
    }
    if (dialog->Show(owner) != S_OK)
        return paths;

    winrt::com_ptr<IShellItemArray> results;
    if (FAILED(dialog->GetResults(results.put())))
        return paths;
    DWORD count = 0;
    results->GetCount(&count);
    for (DWORD i = 0; i < count; i++) {
        winrt::com_ptr<IShellItem> item;
        if (FAILED(results->GetItemAt(i, item.put())))
            continue;
        PWSTR path = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) ||
            SUCCEEDED(
                item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &path))) {
            paths.push_back(NormalizeAppsFolderPath(path));
            CoTaskMemFree(path);
        }
    }
    return paths;
}

////////////////////////////////////////////////////////////////////////////////
// The properties dialog of a Home item

namespace HomeEditor {

enum : WORD {
    kIdType = 100,
    kIdTargetLabel,
    kIdTarget,
    kIdTargetBrowse,
    kIdArgsLabel,
    kIdArgs,
    kIdStartInLabel,
    kIdStartIn,
    kIdStartInBrowse,
    kIdLabel,
    kIdIcon,
    kIdIconBrowse,
    kIdShowLabel,
    kIdShow,
    kIdAdmin,
    kIdAdminLabel,
};

// Builds an in-memory DLGTEMPLATE.
class Template {
   public:
    Template(PCWSTR title, short cx, short cy) {
        Dword(DS_SETFONT | DS_MODALFRAME | DS_CENTER | WS_POPUP | WS_CAPTION |
              WS_SYSMENU);
        Dword(0);
        countOffset_ = data_.size();
        Word(0);
        Word(0);
        Word(0);
        Word(static_cast<WORD>(cx));
        Word(static_cast<WORD>(cy));
        Word(0);  // No menu.
        Word(0);  // Default class.
        String(title);
        Word(9);
        String(L"Segoe UI");
    }

    // `atom`: 0x80 button, 0x81 edit, 0x82 static, 0x85 combo box.
    void Control(WORD atom,
                 WORD id,
                 PCWSTR text,
                 DWORD style,
                 short x,
                 short y,
                 short cx,
                 short cy,
                 DWORD exStyle = 0) {
        Align();
        Dword(style | WS_CHILD | WS_VISIBLE);
        Dword(exStyle);
        Word(static_cast<WORD>(x));
        Word(static_cast<WORD>(y));
        Word(static_cast<WORD>(cx));
        Word(static_cast<WORD>(cy));
        Word(id);
        Word(0xFFFF);
        Word(atom);
        String(text);
        Word(0);
        count_++;
    }

    DLGTEMPLATE const* Get() {
        memcpy(&data_[countOffset_], &count_, sizeof(count_));
        return reinterpret_cast<DLGTEMPLATE const*>(data_.data());
    }

   private:
    void Align() {
        while (data_.size() % 4)
            data_.push_back(0);
    }
    void Word(WORD value) {
        data_.push_back(static_cast<BYTE>(value));
        data_.push_back(static_cast<BYTE>(value >> 8));
    }
    void Dword(DWORD value) {
        Word(LOWORD(value));
        Word(HIWORD(value));
    }
    void String(PCWSTR text) {
        for (; *text; text++)
            Word(*text);
        Word(0);
    }

    std::vector<BYTE> data_;
    size_t countOffset_ = 0;
    WORD count_ = 0;
};

struct DialogState {
    HomeItem* item;
    bool dark;
    HBRUSH background = nullptr;
    HBRUSH field = nullptr;
};

// Black is where the Mica backdrop shows: GDI pixels on the extended frame
// are added to it.
constexpr COLORREF kDarkBackground = RGB(0, 0, 0);
constexpr COLORREF kDarkField = RGB(45, 45, 45);
constexpr COLORREF kDarkText = RGB(255, 255, 255);

std::wstring GetText(HWND dialog, int id) {
    HWND control = GetDlgItem(dialog, id);
    int length = GetWindowTextLengthW(control);
    std::wstring text(length, L'\0');
    if (length)
        GetWindowTextW(control, text.data(), length + 1);
    return Trimmed(text);
}

HomeKind SelectedKind(HWND dialog) {
    int index = static_cast<int>(
        SendDlgItemMessageW(dialog, kIdType, CB_GETCURSEL, 0, 0));
    return index >= 0 && index < kHomeKindCount ? static_cast<HomeKind>(index)
                                                : HomeKind::File;
}

// Labels and the fields that apply to the chosen type.
void UpdateFields(HWND dialog) {
    HomeKind kind = SelectedKind(dialog);
    static const PCWSTR kTargetLabels[] = {L"Folder:", L"Program:", L"File:",
                                           L"Command:", L"URL:"};
    SetDlgItemTextW(dialog, kIdTargetLabel,
                    kTargetLabels[static_cast<int>(kind)]);
    bool program = kind == HomeKind::App || kind == HomeKind::File ||
                   kind == HomeKind::Command;
    EnableWindow(GetDlgItem(dialog, kIdTargetBrowse),
                 kind != HomeKind::Website);
    for (int id : {kIdArgsLabel, kIdArgs, kIdStartInLabel, kIdStartIn,
                   kIdStartInBrowse, kIdShowLabel, kIdShow, kIdAdmin,
                   kIdAdminLabel}) {
        EnableWindow(GetDlgItem(dialog, id), program);
    }
}

void BrowseTarget(HWND dialog) {
    HomeKind kind = SelectedKind(dialog);
    PickKind pick = kind == HomeKind::Folder ? PickKind::Folder
                    : kind == HomeKind::File ? PickKind::File
                                             : PickKind::App;
    auto paths = PickPaths(dialog, pick, false,
                           kind == HomeKind::Folder ? L"Choose a folder"
                           : kind == HomeKind::File ? L"Choose a file"
                                                    : L"Choose an app");
    if (!paths.empty())
        SetDlgItemTextW(dialog, kIdTarget, paths[0].c_str());
}

void BrowseIcon(HWND dialog) {
    enum { kFile = 1, kFavicon, kGlyph, kDefault };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    AppendMenuW(popup, MF_STRING, kFile, L"Image, app or icon file\u2026");
        AppendMenuW(popup, MF_STRING, kFavicon, L"Website favicon");
    AppendMenuW(popup, MF_STRING, kGlyph, L"Glyph (Segoe Fluent Icons)");
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING, kDefault, L"Default icon");
    RECT button;
    GetWindowRect(GetDlgItem(dialog, kIdIconBrowse), &button);
    UINT command =
        TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON, button.left,
                         button.bottom, dialog, nullptr);
    DestroyMenu(popup);

    HWND icon = GetDlgItem(dialog, kIdIcon);
    switch (command) {
        case kFile: {
            auto paths =
                PickPaths(dialog, PickKind::Image, false, L"Choose an icon");
            if (!paths.empty())
                SetWindowTextW(icon, paths[0].c_str());
            break;
        }
                case kFavicon:
            SetWindowTextW(icon, FaviconChoice(SelectedKind(dialog),
                                               GetText(dialog, kIdTarget))
                                     .c_str());
            SetFocus(icon);
            SendMessageW(icon, EM_SETSEL, -1, -1);
            break;
        case kGlyph:
            // A code point to edit, e.g. E734 (a star).
            SetWindowTextW(icon, L"glyph:E734");
            SetFocus(icon);
            SendMessageW(icon, EM_SETSEL, 6, -1);
            break;
        case kDefault:
            SetWindowTextW(icon, L"");
            break;
    }
}

void ApplyDarkMode(HWND dialog) {
    using AllowDarkModeForWindow_t = BOOL(WINAPI*)(HWND, BOOL);
    static auto allowDarkMode = reinterpret_cast<AllowDarkModeForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"uxtheme.dll"),
                       MAKEINTRESOURCEA(133)));
    BOOL dark = TRUE;
    DwmSetWindowAttribute_Original(dialog,
                                   20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */,
                                   &dark, sizeof(dark));
    int backdrop = 2;  // DWMSBT_MAINWINDOW: Mica.
    DwmSetWindowAttribute_Original(dialog, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */,
                                   &backdrop, sizeof(backdrop));
    MARGINS margins{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea_Original(dialog, &margins);
    if (allowDarkMode)
        allowDarkMode(dialog, TRUE);
    for (HWND child = GetWindow(dialog, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        WCHAR className[32];
        GetClassNameW(child, className, ARRAYSIZE(className));
        if (allowDarkMode)
            allowDarkMode(child, TRUE);
        if (_wcsicmp(className, L"Button") == 0)
            SetWindowTheme(child, L"DarkMode_Explorer", nullptr);
        else if (_wcsicmp(className, L"Edit") == 0 ||
                 _wcsicmp(className, L"ComboBox") == 0)
            SetWindowTheme(child, L"DarkMode_CFD", nullptr);
        SendMessageW(child, WM_THEMECHANGED, 0, 0);
    }
}

INT_PTR CALLBACK DialogProc(HWND dialog, UINT msg, WPARAM wParam,
                            LPARAM lParam) {
    auto* state =
        reinterpret_cast<DialogState*>(GetWindowLongPtrW(dialog, DWLP_USER));
    switch (msg) {
        case WM_INITDIALOG: {
            state = reinterpret_cast<DialogState*>(lParam);
            SetWindowLongPtrW(dialog, DWLP_USER, lParam);
            HomeItem const& item = *state->item;
            for (PCWSTR type :
                 {L"Folder", L"App", L"File", L"Command", L"Website"}) {
                SendDlgItemMessageW(dialog, kIdType, CB_ADDSTRING, 0,
                                    reinterpret_cast<LPARAM>(type));
            }
            SendDlgItemMessageW(dialog, kIdType, CB_SETCURSEL,
                                static_cast<int>(item.kind), 0);
            for (PCWSTR show :
                 {L"Normal window", L"Minimized", L"Maximized", L"Hidden"}) {
                SendDlgItemMessageW(dialog, kIdShow, CB_ADDSTRING, 0,
                                    reinterpret_cast<LPARAM>(show));
            }
            SendDlgItemMessageW(dialog, kIdShow, CB_SETCURSEL, item.show, 0);
            SetDlgItemTextW(dialog, kIdTarget, item.target.c_str());
            SetDlgItemTextW(dialog, kIdArgs, item.args.c_str());
            SetDlgItemTextW(dialog, kIdStartIn, item.startIn.c_str());
            SetDlgItemTextW(dialog, kIdLabel, item.label.c_str());
                        SetDlgItemTextW(
                dialog, kIdIcon,
                ExpandFaviconIcon(item.icon, item.kind, item.target).c_str());
            CheckDlgButton(dialog, kIdAdmin,
                           item.admin ? BST_CHECKED : BST_UNCHECKED);
            SendDlgItemMessageW(dialog, kIdLabel, EM_SETCUEBANNER, TRUE,
                                reinterpret_cast<LPARAM>(L"Default name"));
            SendDlgItemMessageW(dialog, kIdStartIn, EM_SETCUEBANNER, TRUE,
                                reinterpret_cast<LPARAM>(L"The program's folder"));
            SendDlgItemMessageW(
                dialog, kIdIcon, EM_SETCUEBANNER, TRUE,
                reinterpret_cast<LPARAM>(L"Default icon"));
            if (state->dark) {
                state->background = CreateSolidBrush(kDarkBackground);
                state->field = CreateSolidBrush(kDarkField);
                ApplyDarkMode(dialog);
            }
            SetFocus(GetDlgItem(dialog, kIdTarget));
            return FALSE;
        }

        case WM_DESTROY:
            if (state) {
                if (state->background)
                    DeleteObject(state->background);
                if (state->field)
                    DeleteObject(state->field);
                state->background = state->field = nullptr;
            }
            break;

        case WM_CTLCOLORDLG:
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN:
            if (state && state->dark && state->background) {
                HDC hdc = reinterpret_cast<HDC>(wParam);
                SetTextColor(hdc, kDarkText);
                SetBkColor(hdc, kDarkBackground);
                return reinterpret_cast<INT_PTR>(state->background);
            }
            break;

        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            if (state && state->dark && state->field) {
                HDC hdc = reinterpret_cast<HDC>(wParam);
                SetTextColor(hdc, kDarkText);
                SetBkColor(hdc, kDarkField);
                return reinterpret_cast<INT_PTR>(state->field);
            }
            break;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case kIdType:
                    if (HIWORD(wParam) == CBN_SELCHANGE)
                        UpdateFields(dialog);
                    return TRUE;
                case kIdTargetBrowse:
                    BrowseTarget(dialog);
                    return TRUE;
                case kIdStartInBrowse: {
                    auto paths = PickPaths(dialog, PickKind::Folder, false,
                                           L"Choose the start folder");
                    if (!paths.empty())
                        SetDlgItemTextW(dialog, kIdStartIn, paths[0].c_str());
                    return TRUE;
                }
                case kIdIconBrowse:
                    BrowseIcon(dialog);
                    return TRUE;
                case kIdAdminLabel:
                    if (HIWORD(wParam) == STN_CLICKED &&
                        IsWindowEnabled(GetDlgItem(dialog, kIdAdmin))) {
                        CheckDlgButton(dialog, kIdAdmin,
                                       IsDlgButtonChecked(dialog, kIdAdmin)
                                           ? BST_UNCHECKED
                                           : BST_CHECKED);
                    }
                    return TRUE;
                case IDOK: {
                    HomeItem& item = *state->item;
                    std::wstring target = GetText(dialog, kIdTarget);
                    if (target.empty()) {
                        MessageBeep(MB_ICONWARNING);
                        SetFocus(GetDlgItem(dialog, kIdTarget));
                        return TRUE;
                    }
                    item.kind = SelectedKind(dialog);
                    if (item.kind == HomeKind::Website &&
                        target.find(L':') == std::wstring::npos) {
                        target = L"https://" + target;
                    }
                    item.target = target;
                    item.args = GetText(dialog, kIdArgs);
                    item.startIn = GetText(dialog, kIdStartIn);
                    item.label = GetText(dialog, kIdLabel);
                                        item.icon = ExpandFaviconIcon(GetText(dialog, kIdIcon),
                                                  item.kind, target);
                    item.admin = IsDlgButtonChecked(dialog, kIdAdmin) != 0;
                    item.show = std::clamp(
                        static_cast<int>(SendDlgItemMessageW(
                            dialog, kIdShow, CB_GETCURSEL, 0, 0)),
                        0, 3);
                    EndDialog(dialog, IDOK);
                    return TRUE;
                }
                case IDCANCEL:
                    EndDialog(dialog, IDCANCEL);
                    return TRUE;
            }
            break;
    }
    return FALSE;
}

// Shows the dialog for `item`; true when OK was chosen.
bool Edit(HWND owner, HomeItem& item, PCWSTR title) {
    constexpr WORD kButton = 0x80, kEdit = 0x81, kStatic = 0x82, kCombo = 0x85;
    constexpr DWORD kEditStyle = WS_TABSTOP | ES_AUTOHSCROLL;
    constexpr DWORD kComboStyle = WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST;
    constexpr short kLabelX = 8, kLabelW = 62, kFieldX = 74, kFieldW = 238,
                    kShortW = 186, kBrowseX = 264, kBrowseW = 48;

    Template t(title, 320, 190);
    short y = 8;
    t.Control(kStatic, 0xFFFF, L"Type:", 0, kLabelX, y + 2, kLabelW, 8);
    t.Control(kCombo, kIdType, L"", kComboStyle, kFieldX, y, 100, 120);
    y += 18;
    t.Control(kStatic, kIdTargetLabel, L"Target:", 0, kLabelX, y + 3, kLabelW,
              8);
    t.Control(kEdit, kIdTarget, L"", kEditStyle, kFieldX, y, kShortW, 14,
              WS_EX_CLIENTEDGE);
    t.Control(kButton, kIdTargetBrowse, L"Browse\u2026", WS_TABSTOP,
              kBrowseX, y, kBrowseW, 14);
    y += 18;
    t.Control(kStatic, kIdArgsLabel, L"Arguments:", 0, kLabelX, y + 3,
              kLabelW, 8);
    t.Control(kEdit, kIdArgs, L"", kEditStyle, kFieldX, y, kFieldW, 14,
              WS_EX_CLIENTEDGE);
    y += 18;
    t.Control(kStatic, kIdStartInLabel, L"Start in:", 0, kLabelX, y + 3,
              kLabelW, 8);
    t.Control(kEdit, kIdStartIn, L"", kEditStyle, kFieldX, y, kShortW, 14,
              WS_EX_CLIENTEDGE);
    t.Control(kButton, kIdStartInBrowse, L"Browse\u2026", WS_TABSTOP,
              kBrowseX, y, kBrowseW, 14);
    y += 18;
    t.Control(kStatic, 0xFFFF, L"Name:", 0, kLabelX, y + 3, kLabelW, 8);
    t.Control(kEdit, kIdLabel, L"", kEditStyle, kFieldX, y, kFieldW, 14,
              WS_EX_CLIENTEDGE);
    y += 18;
    t.Control(kStatic, 0xFFFF, L"Icon:", 0, kLabelX, y + 3, kLabelW, 8);
    t.Control(kEdit, kIdIcon, L"", kEditStyle, kFieldX, y, kShortW, 14,
              WS_EX_CLIENTEDGE);
    t.Control(kButton, kIdIconBrowse, L"Choose\u2026", WS_TABSTOP, kBrowseX,
              y, kBrowseW, 14);
    y += 22;
    t.Control(kStatic, kIdShowLabel, L"Run:", 0, kLabelX, y + 2, kLabelW,
              8);
    t.Control(kCombo, kIdShow, L"", kComboStyle, kFieldX, y, 100, 80);
    y += 20;
    // A checkbox without text and a label beside it: a dark themed checkbox
    // draws its own text black.
    t.Control(kButton, kIdAdmin, L"", WS_TABSTOP | BS_AUTOCHECKBOX, kFieldX,
              y, 10, 10);
    t.Control(kStatic, kIdAdminLabel, L"Run as administrator", SS_NOTIFY,
              kFieldX + 14, y + 1, 150, 8);
    y += 22;
    t.Control(kButton, IDOK, L"OK", WS_TABSTOP | BS_DEFPUSHBUTTON, 204, y, 50,
              14);
    t.Control(kButton, IDCANCEL, L"Cancel", WS_TABSTOP, 262, y, 50, 14);

    HomeItem edited = item;
    DialogState state{&edited, g_darkMode};
    INT_PTR result =
        DialogBoxIndirectParamW(GetCurrentModuleHandle(), t.Get(), owner,
                                DialogProc, reinterpret_cast<LPARAM>(&state));
    if (result != IDOK)
        return false;
    item = edited;
    return true;
}

}  // namespace HomeEditor

////////////////////////////////////////////////////////////////////////////////
// The properties window of a Home item, made of WinUI 3 controls on Mica.
// It's a XAML island in a window of its own, on the Explorer window's thread
// (which runs XAML already). It isn't modal in the message loop sense: the
// Explorer window is disabled while it's open, and `onOk` runs when OK is
// chosen. The Win32 dialog above is the fallback if XAML can't be used.

namespace XamlEditor {

namespace muxh = winrt::Microsoft::UI::Xaml::Hosting;

constexpr WCHAR kClassName[] = L"ExplorerNewLookItemEditor_" WH_MOD_ID;
constexpr UINT kMsgBrowse = WM_APP + 1;
enum Browse : WPARAM { kBrowseTarget = 1, kBrowseStartIn, kBrowseIcon };

struct Editor {
    HWND hWnd = nullptr;
    HWND owner = nullptr;
    HomeItem item;
    std::function<void(HomeItem const&)> onOk;
    bool accepted = false;

    muxh::DesktopWindowXamlSource source{nullptr};
    muxc::ComboBox type{nullptr};
    muxc::ComboBox show{nullptr};
    muxc::TextBlock targetLabel{nullptr};
    muxc::TextBox target{nullptr};
    muxc::TextBox args{nullptr};
    muxc::TextBox startIn{nullptr};
    muxc::TextBox label{nullptr};
    muxc::TextBox icon{nullptr};
    muxc::CheckBox admin{nullptr};
    muxc::MenuFlyoutItem faviconItem{nullptr};
    std::vector<mux::Controls::Control> programOnly;
    // The card at the top (item properties only): icon, name, type and target.
    bool header = false;
    muxc::Image headerImage{nullptr};
    muxc::FontIcon headerGlyph{nullptr};
    muxc::TextBlock headerName{nullptr};
    muxc::TextBlock headerInfo{nullptr};
    std::wstring headerIconKey;
};

constexpr UINT_PTR kTimerHeader = 1;

std::mutex g_editorsMutex;
std::set<HWND> g_editors;
bool g_classRegistered = false;

Editor* FromWindow(HWND hWnd) {
    return IsWindow(hWnd) ? reinterpret_cast<Editor*>(
                                GetWindowLongPtrW(hWnd, GWLP_USERDATA))
                          : nullptr;
}

std::wstring TextOf(muxc::TextBox const& box) {
    return Trimmed(std::wstring(box.Text()));
}

HomeKind SelectedKind(Editor* ed) {
    int index = ed->type.SelectedIndex();
    return index >= 0 && index < kHomeKindCount ? static_cast<HomeKind>(index)
                                                : HomeKind::File;
}

void UpdateFields(Editor* ed) {
    HomeKind kind = SelectedKind(ed);
    static const PCWSTR kTargetLabels[] = {L"Folder", L"Program", L"File",
                                           L"Command", L"URL"};
    ed->targetLabel.Text(kTargetLabels[static_cast<int>(kind)]);
    bool program = kind == HomeKind::App || kind == HomeKind::File ||
                   kind == HomeKind::Command;
    for (auto const& control : ed->programOnly)
        control.IsEnabled(program);
    
    ed->target.PlaceholderText(kind == HomeKind::Website
                                   ? L"https://example.com"
                               : kind == HomeKind::Command
                                   ? L"cmd.exe, or a whole command line"
                                   : L"");
}

// The item as the fields describe it now.
HomeItem FieldsItem(Editor* ed) {
    HomeItem item = ed->item;
    item.kind = SelectedKind(ed);
    std::wstring target = TextOf(ed->target);
    if (item.kind == HomeKind::Website && !target.empty() &&
        target.find(L':') == std::wstring::npos) {
        target = L"https://" + target;
    }
    item.target = target;
    item.label = TextOf(ed->label);
    item.icon = ExpandFaviconIcon(TextOf(ed->icon), item.kind, target);
    return item;
}

// The icon rendered like on the Home page, as a PNG for an Image.
muxm::ImageSource MakeItemImage(HomeItem const& item, UINT size) {
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::com_ptr<IWICBitmap> wicBitmap;
    winrt::com_ptr<ID2D1RenderTarget> rt;
    if (!g_d2dFactory ||
        FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put()))) ||
        FAILED(factory->CreateBitmap(size, size, GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapCacheOnLoad,
                                     wicBitmap.put())) ||
        FAILED(g_d2dFactory->CreateWicBitmapRenderTarget(
            wicBitmap.get(),
            D2D1::RenderTargetProperties(
                D2D1_RENDER_TARGET_TYPE_SOFTWARE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96, 96),
            rt.put()))) {
        return nullptr;
    }
    auto bitmap = CreateHomeBitmap(rt.get(), item, static_cast<int>(size));
    if (!bitmap)
        return nullptr;
    D2D1_SIZE_F bitmapSize = bitmap->GetSize();
    if (bitmapSize.width <= 0 || bitmapSize.height <= 0)
        return nullptr;
    float scale = std::min(size / bitmapSize.width, size / bitmapSize.height);
    float w = bitmapSize.width * scale;
    float h = bitmapSize.height * scale;
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0, 0, 0));
    rt->DrawBitmap(bitmap.get(),
                   D2D1::RectF((size - w) / 2, (size - h) / 2, (size + w) / 2,
                               (size + h) / 2),
                   1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    if (FAILED(rt->EndDraw()))
        return nullptr;

    winrt::com_ptr<IStream> stream;
    winrt::com_ptr<IWICBitmapEncoder> encoder;
    winrt::com_ptr<IWICBitmapFrameEncode> frame;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, stream.put())) ||
        FAILED(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr,
                                      encoder.put())) ||
        FAILED(encoder->Initialize(stream.get(), WICBitmapEncoderNoCache)) ||
        FAILED(encoder->CreateNewFrame(frame.put(), nullptr)) ||
        FAILED(frame->Initialize(nullptr)) ||
        FAILED(frame->SetSize(size, size)) ||
        FAILED(frame->SetPixelFormat(&format)) ||
        FAILED(frame->WriteSource(wicBitmap.get(), nullptr)) ||
        FAILED(frame->Commit()) || FAILED(encoder->Commit())) {
        return nullptr;
    }
    LARGE_INTEGER zero{};
    stream->Seek(zero, STREAM_SEEK_SET, nullptr);
    winrt::Windows::Storage::Streams::IRandomAccessStream randomAccess;
    if (FAILED(CreateRandomAccessStreamOverStream(
            stream.get(), BSOS_DEFAULT,
            winrt::guid_of<
                winrt::Windows::Storage::Streams::IRandomAccessStream>(),
            winrt::put_abi(randomAccess)))) {
        return nullptr;
    }
    muxm::Imaging::BitmapImage image;
    image.SetSource(randomAccess);
    return image;
}

// The name and the target follow the fields; the icon too, unless only the
// text changed (`withIcon`).
void UpdateHeader(Editor* ed, bool withIcon) {
    if (!ed->header)
        return;
    HomeItem item = FieldsItem(ed);
    static const PCWSTR kKindNames[] = {L"Folder", L"App", L"File",
                                        L"Command", L"Website"};
    ed->headerName.Text(item.target.empty() ? std::wstring(L"New item")
                                            : HomeItemName(item));
    std::wstring info = kKindNames[static_cast<int>(item.kind)];
    if (!item.target.empty())
        info += L" \u00B7 " + item.target;
    ed->headerInfo.Text(info);
    if (!withIcon)
        return;
    std::wstring key = HomeIconKey(item);
    if (key == ed->headerIconKey)
        return;
    ed->headerIconKey = key;
    muxm::ImageSource image{nullptr};
    std::wstring glyph = HomeGlyph(item);
    if (glyph.empty()) {
        try {
            UINT dpi = GetDpiForWindow(ed->hWnd);
            image = MakeItemImage(item, MulDiv(48, dpi ? dpi : 96, 96));
        } catch (...) {
            image = nullptr;
        }
        if (!image)
            glyph = DefaultHomeGlyph(item.kind);
    }
    ed->headerImage.Source(image);
    ed->headerImage.Visibility(image ? mux::Visibility::Visible
                                     : mux::Visibility::Collapsed);
    ed->headerGlyph.Glyph(glyph);
    ed->headerGlyph.Visibility(image ? mux::Visibility::Collapsed
                                     : mux::Visibility::Visible);
}

// Typing updates the icon after a pause.
void ScheduleHeader(Editor* ed) {
    if (!ed->header)
        return;
    UpdateHeader(ed, false);
    SetTimer(ed->hWnd, kTimerHeader, 400, nullptr);
}

void Close(Editor* ed, bool accepted) {
    if (!ed || !ed->hWnd)
        return;
    ed->accepted = accepted;
    PostMessageW(ed->hWnd, WM_CLOSE, 0, 0);
}

void Accept(Editor* ed) {
    std::wstring target = TextOf(ed->target);
    if (target.empty()) {
        ed->target.Focus(mux::FocusState::Programmatic);
        return;
    }
    HomeItem& item = ed->item;
    item.kind = SelectedKind(ed);
    if (item.kind == HomeKind::Website &&
        target.find(L':') == std::wstring::npos) {
        target = L"https://" + target;
    }
    item.target = target;
    item.args = TextOf(ed->args);
    item.startIn = TextOf(ed->startIn);
    item.label = TextOf(ed->label);
        item.icon = ExpandFaviconIcon(TextOf(ed->icon), item.kind, target);
    auto checked = ed->admin.IsChecked();
    item.admin = checked && checked.Value();
    item.show = std::clamp(ed->show.SelectedIndex(), 0, 3);
    Close(ed, true);
}

// Runs from the window procedure, outside of XAML event handlers: the file
// pickers run a nested message loop.
void OnBrowse(Editor* ed, WPARAM which) {
    switch (which) {
        case kBrowseTarget: {
            HomeKind kind = SelectedKind(ed);
            PickKind pick = kind == HomeKind::Folder ? PickKind::Folder
                            : kind == HomeKind::File ? PickKind::File
                                                     : PickKind::App;
            auto paths = PickPaths(ed->hWnd, pick, false,
                                   kind == HomeKind::Folder ? L"Choose a folder"
                                   : kind == HomeKind::File ? L"Choose a file"
                                                            : L"Choose an app");
            if (!paths.empty())
                ed->target.Text(paths[0]);
            break;
        }
        case kBrowseStartIn: {
            auto paths = PickPaths(ed->hWnd, PickKind::Folder, false,
                                   L"Choose the start folder");
            if (!paths.empty())
                ed->startIn.Text(paths[0]);
            break;
        }
        case kBrowseIcon: {
            auto paths =
                PickPaths(ed->hWnd, PickKind::Image, false, L"Choose an icon");
            if (!paths.empty())
                ed->icon.Text(paths[0]);
            break;
        }
    }
}

std::wstring Markup(bool dark) {
    // Labels | fields | buttons. The footer is like a ContentDialog's.
    std::wstring xaml = LR"XAML(
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
      Background="Transparent" RequestedTheme="THEME">
  <Grid.RowDefinitions>
    <RowDefinition Height="*"/>
    <RowDefinition Height="Auto"/>
  </Grid.RowDefinitions>
  <StackPanel Padding="24,20,24,16" Spacing="16">
  <Border x:Name="Header" Visibility="Collapsed" CornerRadius="8"
          Padding="16,12" BorderThickness="1"
          Background="{ThemeResource CardBackgroundFillColorDefaultBrush}"
          BorderBrush="{ThemeResource CardStrokeColorDefaultBrush}">
    <Grid ColumnSpacing="16">
      <Grid.ColumnDefinitions>
        <ColumnDefinition Width="48"/>
        <ColumnDefinition Width="*"/>
      </Grid.ColumnDefinitions>
      <Image x:Name="HeaderImage" Width="48" Height="48"/>
      <FontIcon x:Name="HeaderGlyph" FontSize="36" Visibility="Collapsed"/>
      <StackPanel Grid.Column="1" VerticalAlignment="Center" Spacing="2">
        <TextBlock x:Name="HeaderName" FontSize="18" FontWeight="SemiBold"
                   TextTrimming="CharacterEllipsis"/>
        <TextBlock x:Name="HeaderInfo" Opacity="0.7"
                   TextTrimming="CharacterEllipsis"/>
      </StackPanel>
    </Grid>
  </Border>
  <Grid ColumnSpacing="12" RowSpacing="12">
    <Grid.ColumnDefinitions>
      <ColumnDefinition Width="92"/>
      <ColumnDefinition Width="*"/>
      <ColumnDefinition Width="112"/>
    </Grid.ColumnDefinitions>
    <Grid.RowDefinitions>
      <RowDefinition Height="Auto"/><RowDefinition Height="Auto"/>
      <RowDefinition Height="Auto"/><RowDefinition Height="Auto"/>
      <RowDefinition Height="Auto"/><RowDefinition Height="Auto"/>
      <RowDefinition Height="Auto"/><RowDefinition Height="Auto"/>
    </Grid.RowDefinitions>

    <TextBlock Grid.Row="0" Text="Type" VerticalAlignment="Center"/>
    <ComboBox x:Name="Type" Grid.Row="0" Grid.Column="1" MinWidth="200">
      <ComboBoxItem Content="Folder"/>
      <ComboBoxItem Content="App"/>
      <ComboBoxItem Content="File"/>
      <ComboBoxItem Content="Command"/>
      <ComboBoxItem Content="Website"/>
    </ComboBox>

    <TextBlock x:Name="TargetLabel" Grid.Row="1" Text="Target"
               VerticalAlignment="Center"/>
    <TextBox x:Name="Target" Grid.Row="1" Grid.Column="1"/>
    <Button x:Name="TargetBrowse" Grid.Row="1" Grid.Column="2"
            Content="Browse&#x2026;" HorizontalAlignment="Stretch"/>

    <TextBlock x:Name="ArgsLabel" Grid.Row="2" Text="Arguments"
               VerticalAlignment="Center"/>
    <TextBox x:Name="Args" Grid.Row="2" Grid.Column="1" Grid.ColumnSpan="2"/>

    <TextBlock x:Name="StartInLabel" Grid.Row="3" Text="Start in"
               VerticalAlignment="Center"/>
    <TextBox x:Name="StartIn" Grid.Row="3" Grid.Column="1"
             PlaceholderText="The program's folder"/>
    <Button x:Name="StartInBrowse" Grid.Row="3" Grid.Column="2"
            Content="Browse&#x2026;" HorizontalAlignment="Stretch"/>

    <TextBlock Grid.Row="4" Text="Name" VerticalAlignment="Center"/>
    <TextBox x:Name="Label" Grid.Row="4" Grid.Column="1" Grid.ColumnSpan="2"
             PlaceholderText="Default name"/>

    <TextBlock Grid.Row="5" Text="Icon" VerticalAlignment="Center"/>
    <TextBox x:Name="Icon" Grid.Row="5" Grid.Column="1"
             PlaceholderText="Default icon"/>
    <DropDownButton x:Name="IconChoose" Grid.Row="5" Grid.Column="2"
                    Content="Choose" HorizontalAlignment="Stretch">
      <DropDownButton.Flyout>
        <MenuFlyout Placement="BottomEdgeAlignedRight">
          <MenuFlyoutItem x:Name="IconFile"
                          Text="Image, app or icon file&#x2026;">
            <MenuFlyoutItem.Icon><FontIcon Glyph="&#xE8B9;"/></MenuFlyoutItem.Icon>
          </MenuFlyoutItem>
          <MenuFlyoutItem x:Name="IconFavicon" Text="Website favicon">
            <MenuFlyoutItem.Icon><FontIcon Glyph="&#xE774;"/></MenuFlyoutItem.Icon>
          </MenuFlyoutItem>
          <MenuFlyoutItem x:Name="IconGlyph" Text="Glyph (Segoe Fluent Icons)">
            <MenuFlyoutItem.Icon><FontIcon Glyph="&#xE734;"/></MenuFlyoutItem.Icon>
          </MenuFlyoutItem>
          <MenuFlyoutSeparator/>
          <MenuFlyoutItem x:Name="IconDefault" Text="Default icon"/>
        </MenuFlyout>
      </DropDownButton.Flyout>
    </DropDownButton>

    <TextBlock x:Name="ShowLabel" Grid.Row="6" Text="Run"
               VerticalAlignment="Center"/>
    <ComboBox x:Name="Show" Grid.Row="6" Grid.Column="1" MinWidth="200">
      <ComboBoxItem Content="Normal window"/>
      <ComboBoxItem Content="Minimized"/>
      <ComboBoxItem Content="Maximized"/>
      <ComboBoxItem Content="Hidden"/>
    </ComboBox>

    <CheckBox x:Name="Admin" Grid.Row="7" Grid.Column="1"
              Content="Run as administrator"/>
  </Grid>
  </StackPanel>

  <Grid Grid.Row="1" Padding="24" ColumnSpacing="8" Background="FOOTER">
    <Grid.ColumnDefinitions>
      <ColumnDefinition Width="*"/>
      <ColumnDefinition Width="128"/>
      <ColumnDefinition Width="128"/>
    </Grid.ColumnDefinitions>
    <Button x:Name="Ok" Grid.Column="1" Content="OK"
            HorizontalAlignment="Stretch" ACCENT/>
    <Button x:Name="Cancel" Grid.Column="2" Content="Cancel"
            HorizontalAlignment="Stretch"/>
  </Grid>
</Grid>)XAML";
    auto replace = [&](std::wstring const& from, std::wstring const& to) {
        size_t pos = xaml.find(from);
        if (pos != std::wstring::npos)
            xaml.replace(pos, from.size(), to);
    };
    replace(L"THEME", dark ? L"Dark" : L"Light");
    replace(L"FOOTER", dark ? L"#33000000" : L"#66FFFFFF");
    replace(L"ACCENT", L"Style=\"{StaticResource AccentButtonStyle}\"");
    return xaml;
}

mux::FrameworkElement LoadContent(bool dark) {
    std::wstring xaml = Markup(dark);
    try {
        return winrt::Microsoft::UI::Xaml::Markup::XamlReader::Load(xaml)
            .as<mux::FrameworkElement>();
    } catch (...) {
        // Without the accent style, in case the app doesn't have it.
        size_t pos = xaml.find(L"Style=\"{StaticResource AccentButtonStyle}\"");
        if (pos == std::wstring::npos)
            throw;
        xaml.erase(pos, wcslen(L"Style=\"{StaticResource AccentButtonStyle}\""));
        return winrt::Microsoft::UI::Xaml::Markup::XamlReader::Load(xaml)
            .as<mux::FrameworkElement>();
    }
}

void Build(Editor* ed) {
    bool dark = g_darkMode;
    auto root = LoadContent(dark);
    auto find = [&](PCWSTR name) { return root.FindName(name); };
    ed->type = find(L"Type").as<muxc::ComboBox>();
    ed->show = find(L"Show").as<muxc::ComboBox>();
    ed->targetLabel = find(L"TargetLabel").as<muxc::TextBlock>();
    ed->target = find(L"Target").as<muxc::TextBox>();
    ed->args = find(L"Args").as<muxc::TextBox>();
    ed->startIn = find(L"StartIn").as<muxc::TextBox>();
    ed->label = find(L"Label").as<muxc::TextBox>();
    ed->icon = find(L"Icon").as<muxc::TextBox>();
    ed->admin = find(L"Admin").as<muxc::CheckBox>();
    ed->faviconItem = find(L"IconFavicon").as<muxc::MenuFlyoutItem>();
    ed->headerImage = find(L"HeaderImage").as<muxc::Image>();
    ed->headerGlyph = find(L"HeaderGlyph").as<muxc::FontIcon>();
    ed->headerName = find(L"HeaderName").as<muxc::TextBlock>();
    ed->headerInfo = find(L"HeaderInfo").as<muxc::TextBlock>();
    if (ed->header)
        find(L"Header").as<mux::UIElement>().Visibility(mux::Visibility::Visible);
    auto startInBrowse = find(L"StartInBrowse").as<muxc::Button>();
    ed->programOnly = {ed->args, ed->startIn, startInBrowse, ed->show,
                       ed->admin};

    HomeItem const& item = ed->item;
    ed->type.SelectedIndex(static_cast<int>(item.kind));
    ed->show.SelectedIndex(std::clamp(item.show, 0, 3));
    ed->target.Text(item.target);
    ed->args.Text(item.args);
    ed->startIn.Text(item.startIn);
    ed->label.Text(item.label);
        ed->icon.Text(ExpandFaviconIcon(item.icon, item.kind, item.target));
    ed->admin.IsChecked(item.admin);
    UpdateFields(ed);

    // Handlers find the editor through the window, which may be gone.
    HWND hWnd = ed->hWnd;
    UpdateHeader(ed, true);
    ed->type.SelectionChanged([hWnd](auto&&, auto&&) {
        if (Editor* ed = FromWindow(hWnd)) {
            UpdateFields(ed);
            UpdateHeader(ed, true);
        }
    });
    for (auto const& box : {ed->target, ed->label, ed->icon}) {
        box.TextChanged([hWnd](auto&&, auto&&) {
            if (Editor* ed = FromWindow(hWnd))
                ScheduleHeader(ed);
        });
    }
    auto onClick = [&](PCWSTR name, std::function<void(Editor*)> action) {
        find(name).as<muxc::Primitives::ButtonBase>().Click(
            [hWnd, action](auto&&, auto&&) {
                if (Editor* ed = FromWindow(hWnd))
                    action(ed);
            });
    };
    auto onMenu = [&](PCWSTR name, std::function<void(Editor*)> action) {
        find(name).as<muxc::MenuFlyoutItem>().Click(
            [hWnd, action](auto&&, auto&&) {
                if (Editor* ed = FromWindow(hWnd))
                    action(ed);
            });
    };
    onClick(L"Ok", [](Editor* ed) { Accept(ed); });
    onClick(L"Cancel", [](Editor* ed) { Close(ed, false); });
    onClick(L"TargetBrowse", [](Editor* ed) {
        PostMessageW(ed->hWnd, kMsgBrowse, kBrowseTarget, 0);
    });
    onClick(L"StartInBrowse", [](Editor* ed) {
        PostMessageW(ed->hWnd, kMsgBrowse, kBrowseStartIn, 0);
    });
    onMenu(L"IconFile", [](Editor* ed) {
        PostMessageW(ed->hWnd, kMsgBrowse, kBrowseIcon, 0);
    });
        onMenu(L"IconFavicon", [](Editor* ed) {
        ed->icon.Text(FaviconChoice(SelectedKind(ed), TextOf(ed->target)));
        // To type or check the link.
        ed->icon.Focus(mux::FocusState::Programmatic);
        ed->icon.Select(ed->icon.Text().size(), 0);
    });
    onMenu(L"IconGlyph", [](Editor* ed) {
        // A code point to edit, e.g. E734 (a star).
        ed->icon.Text(L"glyph:E734");
        ed->icon.Focus(mux::FocusState::Programmatic);
        ed->icon.Select(6, 4);
    });
    onMenu(L"IconDefault", [](Editor* ed) { ed->icon.Text(L""); });

    root.KeyDown([hWnd](auto&&, mux::Input::KeyRoutedEventArgs const& args) {
        Editor* ed = FromWindow(hWnd);
        if (!ed)
            return;
        auto key = args.Key();
        if (key == winrt::Windows::System::VirtualKey::Escape) {
            args.Handled(true);
            Close(ed, false);
        } else if (key == winrt::Windows::System::VirtualKey::Enter) {
            args.Handled(true);
            Accept(ed);
        }
    });
    root.Loaded([hWnd](auto&&, auto&&) {
        if (Editor* ed = FromWindow(hWnd)) {
            ed->target.Focus(mux::FocusState::Programmatic);
            ed->target.Select(ed->target.Text().size(), 0);
        }
    });

    ed->source = muxh::DesktopWindowXamlSource();
    ed->source.Initialize(
        winrt::Microsoft::UI::WindowId{reinterpret_cast<uint64_t>(ed->hWnd)});
    // The island is opaque (white) by itself, and Mica can't show through
    // it. Setting the source's SystemBackdrop (MicaBackdrop) crashes Explorer
    // (access violation in Microsoft.UI.Xaml.dll 3.2.3), so a solid
    // background in the theme's color.
    root.as<muxc::Panel>().Background(muxm::SolidColorBrush(
        dark ? winrt::Windows::UI::Color{255, 32, 32, 32}
             : winrt::Windows::UI::Color{255, 243, 243, 243}));
    ed->source.Content(root);
    RECT client;
    GetClientRect(ed->hWnd, &client);
    ed->source.SiteBridge().MoveAndResize(
        {0, 0, client.right, client.bottom});
    ed->source.SiteBridge().Show();
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    Editor* ed = FromWindow(hWnd);
    switch (msg) {
        case WM_TIMER:
            if (wParam == kTimerHeader) {
                KillTimer(hWnd, kTimerHeader);
                if (ed && ed->source)
                    UpdateHeader(ed, true);
                return 0;
            }
            break;
        case WM_ERASEBKGND: {
            // Black is where Mica shows on the extended frame.
            RECT rc;
            GetClientRect(hWnd, &rc);
            FillRect(reinterpret_cast<HDC>(wParam), &rc,
                     static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            return 1;
        }
        case WM_SIZE:
            if (ed && ed->source) {
                try {
                    ed->source.SiteBridge().MoveAndResize(
                        {0, 0, LOWORD(lParam), HIWORD(lParam)});
                } catch (...) {
                }
            }
            return 0;
        case WM_SETFOCUS:
            // Into the island.
            if (HWND child = GetWindow(hWnd, GW_CHILD))
                SetFocus(child);
            return 0;
        case kMsgBrowse:
            if (ed)
                OnBrowse(ed, wParam);
            return 0;
        case WM_CLOSE:
            if (ed && ed->owner) {
                // Before the window goes, so that activation returns to it.
                EnableWindow(ed->owner, TRUE);
                SetActiveWindow(ed->owner);
            }
            DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            if (ed && ed->source) {
                try {
                    ed->source.Close();
                } catch (...) {
                }
                ed->source = nullptr;
            }
            return 0;
        case WM_NCDESTROY: {
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            {
                std::lock_guard<std::mutex> lock(g_editorsMutex);
                g_editors.erase(hWnd);
            }
            if (ed) {
                if (ed->owner)
                    EnableWindow(ed->owner, TRUE);
                bool accepted = ed->accepted && !g_unloading;
                HomeItem item = ed->item;
                auto onOk = std::move(ed->onOk);
                delete ed;
                if (accepted && onOk)
                    onOk(item);
            }
            break;
        }
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

bool EnsureClass() {
    if (g_classRegistered)
        return true;
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    g_classRegistered = RegisterClassExW(&wc) != 0 ||
                        GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
    return g_classRegistered;
}

// Opens the properties window; false if it couldn't be made.
bool TryOpen(HWND owner,
             HomeItem const& item,
             PCWSTR title,
             std::function<void(HomeItem const&)> const& onOk) {
    if (!EnsureClass())
        return false;
    owner = GetAncestor(owner, GA_ROOT);
    UINT dpi = owner ? GetDpiForWindow(owner) : 96;
    if (!dpi)
        dpi = 96;
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
    // The card at the top is for an existing item, not a new one.
    bool header = !item.target.empty();
    RECT frame{0, 0, MulDiv(580, dpi, 96),
               MulDiv(header ? 612 : 520, dpi, 96)};
    AdjustWindowRectExForDpi(&frame, style, FALSE, WS_EX_DLGMODALFRAME, dpi);
    int width = frame.right - frame.left;
    int height = frame.bottom - frame.top;
    RECT ownerRect{};
    GetWindowRect(owner, &ownerRect);
    int x = (ownerRect.left + ownerRect.right - width) / 2;
    int y = (ownerRect.top + ownerRect.bottom - height) / 2;

    auto* ed = new Editor;
    ed->owner = owner;
    ed->item = item;
    ed->onOk = onOk;
    ed->header = header;
    // WS_EX_DLGMODALFRAME: no icon in the caption, like a dialog.
    HWND hWnd = CreateWindowExW(WS_EX_DLGMODALFRAME, kClassName, title, style,
                                x, y, width, height, owner, nullptr,
                                GetCurrentModuleHandle(), nullptr);
    if (!hWnd) {
        delete ed;
        return false;
    }
    ed->hWnd = hWnd;
    SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(ed));

    BOOL dark = g_darkMode;
    DwmSetWindowAttribute_Original(hWnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */,
                                   &dark, sizeof(dark));
    int backdrop = 2;  // DWMSBT_MAINWINDOW: Mica.
    DwmSetWindowAttribute_Original(hWnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */,
                                   &backdrop, sizeof(backdrop));
    MARGINS margins{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea_Original(hWnd, &margins);

    try {
        Build(ed);
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"XAML properties window failed: %08X %s",
               static_cast<unsigned>(e.code()), e.message().c_str());
        ed->onOk = nullptr;
        DestroyWindow(hWnd);
        return false;
    } catch (...) {
        Wh_Log(L"XAML properties window failed");
        ed->onOk = nullptr;
        DestroyWindow(hWnd);
        return false;
    }
    {
        std::lock_guard<std::mutex> lock(g_editorsMutex);
        g_editors.insert(hWnd);
    }
    EnableWindow(owner, FALSE);
    ShowWindow(hWnd, SW_SHOWNORMAL);
    return true;
}

// Closes the open windows (on their threads) and unregisters the class.
void Uninitialize() {
    std::vector<HWND> editors;
    {
        std::lock_guard<std::mutex> lock(g_editorsMutex);
        editors.assign(g_editors.begin(), g_editors.end());
    }
    for (HWND hWnd : editors) {
        if (IsWindow(hWnd))
            SendMessageW(hWnd, WM_CLOSE, 0, 0);
    }
    if (g_classRegistered) {
        UnregisterClassW(kClassName, GetCurrentModuleHandle());
        g_classRegistered = false;
    }
}

}  // namespace XamlEditor

////////////////////////////////////////////////////////////////////////////////
// The git branch popover, opened by clicking the branch in the bottom bar: a
// search box, a few actions (new branch, fetch), and the local and remote
// branches; clicking a branch switches to it. A XAML island in a popup window
// on the Explorer window's thread, like the properties window above. git.exe
// runs on worker threads and the results come back as window messages.

namespace GitPopover {

namespace muxh = winrt::Microsoft::UI::Xaml::Hosting;
using winrt::Windows::UI::Color;

constexpr WCHAR kClassName[] = L"ExplorerNewLookGitPopover_" WH_MOD_ID;
constexpr UINT kMsgJobDone = WM_APP + 1;

enum class Job { List, Switch, Create, Fetch };

struct Branch {
    std::wstring name;   // "main", or "origin/main" for a remote branch.
    std::wstring track;  // Ahead/behind its upstream, e.g. "\u21911 \u21932".
    bool current = false;
    bool remote = false;
};

struct JobData {
    HWND hWnd = nullptr;
    HMODULE module = nullptr;
    Job job = Job::List;
    std::wstring gitExe;
    std::wstring dir;
    std::wstring args;
    DWORD timeout = 15000;
    bool ran = false;
    DWORD exitCode = static_cast<DWORD>(-1);
    std::string output;
    // A second command run after the first one (the remote URLs, with the
    // branch list), and its output.
    std::wstring args2;
    std::string output2;
};

struct Popover {
    HWND hWnd = nullptr;
    HWND owner = nullptr;
    HWND overlay = nullptr;
    std::wstring dir;
    std::vector<Branch> branches;
    // The web page of the repository (origin's, or the first remote's), and
    // its host; empty without a remote that has a web URL.
    std::wstring remoteUrl;
    std::wstring remoteHost;
    bool loaded = false;
    bool busy = false;
    bool createMode = false;
    bool showLocal = true;
    bool showRemote = false;
    // Where the window is anchored: its bottom edge (above the branch), or
    // its top edge if there was no room above.
    bool above = true;
    int anchorY = 0;
    int rows = 0;
    int separators = 0;

    muxh::DesktopWindowXamlSource source{nullptr};
    mux::FrameworkElement root{nullptr};
    muxc::TextBox search{nullptr};
    muxc::TextBlock message{nullptr};
    muxc::StackPanel list{nullptr};
    muxc::ProgressRing ring{nullptr};
    muxc::Button refresh{nullptr};
};

// The open popover (at most one), and the window it belonged to when it
// closed last: the click on the branch that closes it by taking the focus
// away mustn't open it again.
std::atomic<HWND> g_open{nullptr};
std::atomic<HWND> g_lastOwner{nullptr};
std::atomic<ULONGLONG> g_lastClose{0};
bool g_classRegistered = false;

Popover* FromWindow(HWND hWnd) {
    return IsWindow(hWnd) ? reinterpret_cast<Popover*>(
                                GetWindowLongPtrW(hWnd, GWLP_USERDATA))
                          : nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Running git

// The environment of Explorer plus GIT_TERMINAL_PROMPT=0, so that a fetch
// that needs credentials fails instead of waiting for input nobody can give.
std::vector<WCHAR> GitEnvironment() {
    std::vector<WCHAR> block;
    if (LPWCH env = GetEnvironmentStringsW()) {
        for (LPCWCH p = env; *p; p += wcslen(p) + 1) {
            if (_wcsnicmp(p, L"GIT_TERMINAL_PROMPT=", 20) == 0)
                continue;
            block.insert(block.end(), p, p + wcslen(p) + 1);
        }
        FreeEnvironmentStringsW(env);
    }
    static WCHAR const extra[] = L"GIT_TERMINAL_PROMPT=0";
    block.insert(block.end(), extra, extra + ARRAYSIZE(extra));
    block.push_back(L'\0');
    return block;
}

// Runs git with `args` in `job->dir`; stdout and stderr go to job->output.
// Stops it after the timeout, or when the mod unloads.
void RunGit(JobData* job) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE readPipe = nullptr;
    HANDLE writePipe = nullptr;
    if (!CreatePipe(&readPipe, &writePipe, &sa, 0))
        return;
    SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT, 0);
    HANDLE input = CreateFileW(L"NUL", GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                               OPEN_EXISTING, 0, nullptr);

    // Only the pipe and NUL are inherited, not every inheritable handle
    // Explorer has.
    HANDLE inherit[2] = {writePipe, input};
    int inheritCount = input != INVALID_HANDLE_VALUE ? 2 : 1;
    SIZE_T attributeSize = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &attributeSize);
    std::vector<BYTE> attributeBuffer(attributeSize);
    auto* attributes =
        reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributeBuffer.data());
    bool haveAttributes =
        InitializeProcThreadAttributeList(attributes, 1, 0, &attributeSize) &&
        UpdateProcThreadAttribute(attributes, 0,
                                  PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherit,
                                  inheritCount * sizeof(HANDLE), nullptr,
                                  nullptr);

    STARTUPINFOEXW si{};
    si.StartupInfo.cb = sizeof(si);
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.StartupInfo.wShowWindow = SW_HIDE;
    si.StartupInfo.hStdInput = input != INVALID_HANDLE_VALUE ? input : nullptr;
    si.StartupInfo.hStdOutput = writePipe;
    si.StartupInfo.hStdError = writePipe;
    if (haveAttributes)
        si.lpAttributeList = attributes;

    // A trailing backslash would escape the closing quote.
    std::wstring dir = job->dir;
    if (!dir.empty() && dir.back() == L'\\')
        dir += L'\\';
    std::wstring commandLine = L"\"" + job->gitExe +
                               L"\" -c core.quotepath=off -c color.ui=false "
                               L"--no-optional-locks -C \"" +
                               dir + L"\" " + job->args;
    std::vector<WCHAR> environment = GitEnvironment();
    PROCESS_INFORMATION pi{};
    BOOL created = CreateProcessW(
        nullptr, commandLine.data(), nullptr, nullptr, TRUE,
        CREATE_NO_WINDOW | CREATE_UNICODE_ENVIRONMENT |
            (haveAttributes ? EXTENDED_STARTUPINFO_PRESENT : 0),
        environment.data(), nullptr, &si.StartupInfo, &pi);
    if (haveAttributes)
        DeleteProcThreadAttributeList(attributes);
    CloseHandle(writePipe);
    if (input != INVALID_HANDLE_VALUE)
        CloseHandle(input);
    if (!created) {
        Wh_Log(L"Starting git failed: %u", GetLastError());
        CloseHandle(readPipe);
        return;
    }

    auto drain = [&] {
        DWORD available = 0;
        while (PeekNamedPipe(readPipe, nullptr, 0, nullptr, &available,
                             nullptr) &&
               available) {
            char buffer[4096];
            DWORD read = 0;
            if (!ReadFile(readPipe, buffer,
                          std::min<DWORD>(available, sizeof(buffer)), &read,
                          nullptr) ||
                !read) {
                break;
            }
            if (job->output.size() < (1u << 20))
                job->output.append(buffer, read);
        }
    };
    ULONGLONG start = GetTickCount64();
    for (;;) {
        drain();
        if (WaitForSingleObject(pi.hProcess, 30) == WAIT_OBJECT_0) {
            drain();
            GetExitCodeProcess(pi.hProcess, &job->exitCode);
            job->ran = true;
            break;
        }
        if (g_unloading || GetTickCount64() - start > job->timeout) {
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 2000);
            job->output += "git didn't finish in time.";
            break;
        }
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    CloseHandle(readPipe);
}

// Holds a reference to the module, so that the code stays loaded until the
// thread is done even if the mod unloads meanwhile.
DWORD WINAPI JobThread(LPVOID param) {
    auto* job = static_cast<JobData*>(param);
    HMODULE module = job->module;
    RunGit(job);
    if (!job->args2.empty() && !g_unloading) {
        JobData second;
        second.gitExe = job->gitExe;
        second.dir = job->dir;
        second.args = job->args2;
        second.timeout = job->timeout;
        RunGit(&second);
        job->output2 = std::move(second.output);
    }
    if (g_unloading ||
        !PostMessageW(job->hWnd, kMsgJobDone, 0,
                      reinterpret_cast<LPARAM>(job))) {
        delete job;
    }
    FreeLibraryAndExitThread(module, 0);
}

////////////////////////////////////////////////////////////////////////////////
// The window's content

Color TextColor(bool dark, BYTE alpha) {
    return dark ? Color{alpha, 255, 255, 255} : Color{alpha, 0, 0, 0};
}

void Rebuild(Popover* pop);
void Close(Popover* pop);

void SetMessage(Popover* pop, std::wstring const& text, bool error) {
    pop->message.Text(text);
    pop->message.Visibility(text.empty() ? mux::Visibility::Collapsed
                                         : mux::Visibility::Visible);
    bool dark = g_darkMode;
    Color color = error ? (dark ? Color{255, 0xFF, 0x99, 0xA4}
                                : Color{255, 0xC4, 0x2B, 0x1C})
                        : TextColor(dark, 0xB0);
    pop->message.Foreground(muxm::SolidColorBrush(color));
}

void SetBusy(Popover* pop, bool busy) {
    pop->busy = busy;
    pop->ring.IsActive(busy);
    pop->ring.Visibility(busy ? mux::Visibility::Visible
                              : mux::Visibility::Collapsed);
    pop->refresh.Visibility(busy ? mux::Visibility::Collapsed
                                 : mux::Visibility::Visible);
}

// Runs a git command for the popover; false if one is running already.
bool StartJob(Popover* pop,
              Job kind,
              std::wstring const& args,
              std::wstring const& busyText,
              DWORD timeout = 15000,
              std::wstring const& args2 = L"") {
    if (pop->busy || g_unloading)
        return false;
    auto* job = new JobData;
    job->hWnd = pop->hWnd;
    job->job = kind;
    job->gitExe = g_gitExe;
    job->dir = pop->dir;
    job->args = args;
    job->args2 = args2;
    job->timeout = timeout;
    if (job->gitExe.empty() ||
        !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                            reinterpret_cast<LPCWSTR>(&JobThread),
                            &job->module)) {
        delete job;
        return false;
    }
    HANDLE thread = CreateThread(nullptr, 0, JobThread, job, 0, nullptr);
    if (!thread) {
        FreeLibrary(job->module);
        delete job;
        return false;
    }
    CloseHandle(thread);
    SetBusy(pop, true);
    SetMessage(pop, busyText, false);
    return true;
}

void LoadBranches(Popover* pop) {
    StartJob(pop, Job::List,
             L"for-each-ref "
             L"\"--format=%(HEAD)%09%(refname)%09%(upstream:track)\" "
             L"refs/heads refs/remotes",
             L"", 15000, L"config --get-regexp \"^remote\\..*\\.url$\"");
}

// A remote's URL as a web page: https URLs as they are (without the
// credentials and the .git), scp-like "git@host:owner/repo.git" and
// ssh:// or git:// URLs as https://host/owner/repo. Empty for local paths.
std::wstring RemoteWebUrl(std::wstring url, std::wstring* host) {
    url = Trimmed(url);
    std::wstring rest;
    auto startsWith = [&](PCWSTR prefix) {
        return _wcsnicmp(url.c_str(), prefix, wcslen(prefix)) == 0;
    };
    if (startsWith(L"https://") || startsWith(L"http://")) {
        rest = url.substr(url.find(L"://") + 3);
    } else if (startsWith(L"ssh://") || startsWith(L"git://") ||
               startsWith(L"git+ssh://") || startsWith(L"ssh+git://")) {
        rest = url.substr(url.find(L"://") + 3);
        // No port: the web page is on the default one.
        size_t slash = rest.find(L'/');
        size_t colon = rest.find(L':');
        if (colon != std::wstring::npos && colon < slash)
            rest.erase(colon, slash == std::wstring::npos ? std::wstring::npos
                                                          : slash - colon);
    } else {
        // scp-like: [user@]host:path, but not a drive letter (C:\...).
        size_t colon = url.find(L':');
        size_t slash = url.find_first_of(L"/\\");
        if (colon == std::wstring::npos || colon < 2 ||
            (slash != std::wstring::npos && slash < colon)) {
            return L"";
        }
        std::wstring path = url.substr(colon + 1);
        while (!path.empty() && path[0] == L'/')
            path.erase(0, 1);
        rest = url.substr(0, colon) + L"/" + path;
        url = L"https://";
    }
    // Credentials or the ssh user before the host.
    size_t slash = rest.find(L'/');
    size_t at = rest.rfind(L'@', slash);
    if (at != std::wstring::npos && (slash == std::wstring::npos || at < slash))
        rest.erase(0, at + 1);
    if (rest.size() > 4 &&
        _wcsicmp(rest.c_str() + rest.size() - 4, L".git") == 0) {
        rest.resize(rest.size() - 4);
    }
    while (!rest.empty() && rest.back() == L'/')
        rest.pop_back();
    slash = rest.find(L'/');
    if (rest.empty() || slash == 0)
        return L"";
    *host = rest.substr(0, slash);
    bool http = _wcsnicmp(url.c_str(), L"http://", 7) == 0;
    return (http ? L"http://" : L"https://") + rest;
}

// From "remote.<name>.url <url>" lines: origin's web page, or the first
// remote's that has one.
void ParseRemotes(Popover* pop, std::string const& output) {
    pop->remoteUrl.clear();
    pop->remoteHost.clear();
    std::wstring text = Utf8ToWide(output);
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find(L'\n', start);
        std::wstring line = Trimmed(text.substr(
            start, end == std::wstring::npos ? std::wstring::npos
                                             : end - start));
        start = end == std::wstring::npos ? text.size() : end + 1;
        size_t space = line.find(L' ');
        if (space == std::wstring::npos)
            continue;
        std::wstring host;
        std::wstring web = RemoteWebUrl(line.substr(space + 1), &host);
        if (web.empty())
            continue;
        bool origin = line.compare(0, space, L"remote.origin.url") == 0;
        if (pop->remoteUrl.empty() || origin) {
            pop->remoteUrl = web;
            pop->remoteHost = host;
        }
        if (origin)
            break;
    }
}

// Git rejects bad names itself; quotes and spaces would break the command
// line, so they're refused here.
bool IsSafeRefName(std::wstring const& name) {
    if (name.empty() || name[0] == L'-')
        return false;
    for (WCHAR c : name) {
        if (c <= L' ' || c == L'"' || c == L'\\' || c == L'^' || c == L'~' ||
            c == L':' || c == L'?' || c == L'*' || c == L'[') {
            return false;
        }
    }
    return true;
}

void SwitchTo(Popover* pop, Branch const& branch) {
    if (branch.current && !branch.remote) {
        Close(pop);
        return;
    }
    if (!branch.remote) {
        StartJob(pop, Job::Switch, L"switch \"" + branch.name + L"\"",
                 L"Switching to " + branch.name + L"\u2026");
        return;
    }
    // A remote branch: its local branch if there is one, or a new one that
    // tracks it.
    std::wstring local = branch.name.substr(branch.name.find(L'/') + 1);
    for (Branch const& b : pop->branches) {
        if (!b.remote && b.name == local) {
            Branch target = b;
            SwitchTo(pop, target);
            return;
        }
    }
    StartJob(pop, Job::Switch, L"switch --track \"" + branch.name + L"\"",
             L"Switching to " + local + L"\u2026");
}

void CreateBranch(Popover* pop, std::wstring name) {
    name = Trimmed(name);
    if (!IsSafeRefName(name)) {
        SetMessage(pop,
                   name.empty() ? L"Type a name for the new branch."
                                : L"A branch name can't contain spaces or "
                                  L"any of \" \\ ^ ~ : ? * [",
                   true);
        return;
    }
    StartJob(pop, Job::Create, L"switch -c \"" + name + L"\"",
             L"Creating " + name + L"\u2026");
}

void SetCreateMode(Popover* pop, bool on) {
    pop->createMode = on;
    pop->search.Text(L"");
    pop->search.PlaceholderText(on ? L"Name of the new branch"
                                   : L"Search for branches");
    SetMessage(pop,
               on ? L"Enter creates the branch from the current one and "
                    L"switches to it. Esc goes back."
                  : L"",
               false);
    pop->search.Focus(mux::FocusState::Programmatic);
    Rebuild(pop);
}

struct Row {
    PCWSTR glyph = L"";
    std::wstring text;
    std::wstring trailing;
    bool strong = false;
    bool header = false;
    bool glyphColored = false;
    Color glyphColor{};
    bool trailingGreen = false;
    std::function<void(Popover*)> action;
};

void AddRow(Popover* pop, Row const& row) {
    bool dark = g_darkMode;
    muxc::Grid grid;
    grid.ColumnSpacing(8);
    for (mux::GridLength width :
         {mux::GridLength{16, mux::GridUnitType::Pixel},
          mux::GridLength{1, mux::GridUnitType::Star},
          mux::GridLength{1, mux::GridUnitType::Auto}}) {
        muxc::ColumnDefinition column;
        column.Width(width);
        grid.ColumnDefinitions().Append(column);
    }

    muxc::FontIcon icon;
    icon.Glyph(row.glyph);
    icon.FontSize(row.header ? 9 : 13);
    icon.VerticalAlignment(mux::VerticalAlignment::Center);
    if (row.glyphColored)
        icon.Foreground(muxm::SolidColorBrush(row.glyphColor));
    else if (row.header)
        icon.Opacity(0.7);
    grid.Children().Append(icon);

    muxc::TextBlock text;
    text.Text(row.text);
    text.TextTrimming(mux::TextTrimming::CharacterEllipsis);
    text.VerticalAlignment(mux::VerticalAlignment::Center);
    if (row.strong)
        text.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    text.FontSize(row.header ? 11 : 13);
    if (row.header)
        text.Opacity(0.7);
    muxc::Grid::SetColumn(text, 1);
    grid.Children().Append(text);

    if (!row.trailing.empty()) {
        muxc::TextBlock trailing;
        trailing.Text(row.trailing);
        trailing.VerticalAlignment(mux::VerticalAlignment::Center);
        trailing.FontSize(11);
        if (row.trailingGreen) {
            trailing.Foreground(muxm::SolidColorBrush(
                dark ? Color{255, 0x6C, 0xCB, 0x5F}
                     : Color{255, 0x0F, 0x7B, 0x0F}));
        } else {
            trailing.Opacity(0.7);
        }
        muxc::Grid::SetColumn(trailing, 2);
        grid.Children().Append(trailing);
    }

    muxc::Button button;
    button.Content(grid);
    button.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(mux::HorizontalAlignment::Stretch);
    button.Background(muxm::SolidColorBrush(Color{0, 0, 0, 0}));
    button.BorderThickness(mux::Thickness{0, 0, 0, 0});
    button.Padding(mux::Thickness{10, 0, 10, 0});
    button.Height(28);
    button.CornerRadius(mux::CornerRadius{4, 4, 4, 4});
    HWND hWnd = pop->hWnd;
    auto action = row.action;
    button.Click([hWnd, action](auto&&, auto&&) {
        Popover* pop = FromWindow(hWnd);
        if (pop && !pop->busy && action)
            action(pop);
    });
    pop->list.Children().Append(button);
    pop->rows++;
}

void AddSeparator(Popover* pop) {
    muxc::Border line;
    line.Height(1);
    line.Margin(mux::Thickness{4, 3, 4, 3});
    line.Background(muxm::SolidColorBrush(TextColor(g_darkMode, 0x24)));
    pop->list.Children().Append(line);
    pop->separators++;
}

std::wstring Lower(std::wstring text) {
    for (WCHAR& c : text)
        c = towlower(c);
    return text;
}

// Sizes the window to its rows, keeping the edge next to the branch in
// place.
void FitWindow(Popover* pop) {
    UINT dpi = GetDpiForWindow(pop->hWnd);
    if (!dpi)
        dpi = 96;
    double height = 6 + 32 + 4 + 6;  // Padding, search box, spacing.
    if (pop->message.Visibility() == mux::Visibility::Visible) {
        size_t chars = pop->message.Text().size();
        height += 4 + 2 + 16.0 * (1 + chars / 40);
    }
    height += 28.0 * pop->rows + 7.0 * pop->separators;
    // Not taller than this: the list scrolls.
    height = std::clamp(height, 80.0, 250.0);
    int px = MulDiv(static_cast<int>(height), dpi, 96);
    RECT rc;
    GetWindowRect(pop->hWnd, &rc);
    int y = pop->above ? pop->anchorY - px : pop->anchorY;
    SetWindowPos(pop->hWnd, nullptr, rc.left, y, rc.right - rc.left, px,
                 SWP_NOZORDER | SWP_NOACTIVATE);
}

void Rebuild(Popover* pop) {
    pop->list.Children().Clear();
    pop->rows = 0;
    pop->separators = 0;

    if (pop->createMode) {
        FitWindow(pop);
        return;
    }

    std::wstring filter = Lower(Trimmed(std::wstring(pop->search.Text())));
    bool filtering = !filter.empty();
    std::vector<Branch const*> locals;
    std::vector<Branch const*> remotes;
    bool exact = false;
    for (Branch const& b : pop->branches) {
        if (filtering && Lower(b.name).find(filter) == std::wstring::npos)
            continue;
        if (!b.remote && Lower(b.name) == filter)
            exact = true;
        (b.remote ? remotes : locals).push_back(&b);
    }

    if (!filtering) {
        Row create;
        create.glyph = L"\xE710";
        create.text = L"New Branch\u2026";
        create.action = [](Popover* pop) { SetCreateMode(pop, true); };
        AddRow(pop, create);
        Row fetch;
        fetch.glyph = L"\xE896";
        fetch.text = L"Fetch";
        fetch.trailing = L"all remotes";
        fetch.action = [](Popover* pop) {
            StartJob(pop, Job::Fetch, L"fetch --all --prune",
                     L"Fetching\u2026", 120000);
        };
        AddRow(pop, fetch);
        if (!pop->remoteUrl.empty()) {
            Row open;
            open.glyph = L"\xE8A7";
            open.text = L"Open Remote URL";
            open.trailing = pop->remoteHost;
            open.action = [](Popover* pop) {
                ShellExecuteW(nullptr, L"open", pop->remoteUrl.c_str(),
                              nullptr, nullptr, SW_SHOWNORMAL);
                Close(pop);
            };
            AddRow(pop, open);
        }
        AddSeparator(pop);
    } else if (!exact && pop->loaded) {
        std::wstring name = Trimmed(std::wstring(pop->search.Text()));
        Row create;
        create.glyph = L"\xE710";
        create.text = L"New branch \u201C" + name + L"\u201D";
        create.action = [name](Popover* pop) { CreateBranch(pop, name); };
        AddRow(pop, create);
        AddSeparator(pop);
    }

    auto addGroup = [&](PCWSTR title, std::vector<Branch const*> const& items,
                        bool& expanded) {
        bool open = expanded || filtering;
        Row header;
        header.glyph = open ? L"\xE70D" : L"\xE76C";
        header.text = title;
        header.trailing = std::to_wstring(items.size());
        header.header = true;
        bool* flag = &expanded;
        header.action = [flag](Popover* pop) {
            *flag = !*flag;
            Rebuild(pop);
        };
        AddRow(pop, header);
        if (!open)
            return;
        for (Branch const* b : items) {
            Row row;
            row.text = b->name;
            row.trailing = b->track;
            row.trailingGreen = !b->track.empty() && b->track != L"gone";
            if (b->current) {
                // The current branch: a star, like in IDEs.
                row.glyph = L"\xE735";
                row.glyphColored = true;
                row.glyphColor = Color{255, 0xE3, 0xB3, 0x41};
                row.strong = true;
            } else if (b->remote) {
                row.glyph = L"\xE753";
            } else {
                row.glyph = L"";
            }
            Branch branch = *b;
            row.action = [branch](Popover* pop) { SwitchTo(pop, branch); };
            AddRow(pop, row);
        }
    };
    if (pop->loaded) {
        addGroup(L"LOCAL", locals, pop->showLocal);
        addGroup(L"REMOTE", remotes, pop->showRemote);
    }
    FitWindow(pop);
}

// "[ahead 1, behind 2]" -> "\u21911 \u21932"; "[gone]" -> "gone".
std::wstring FormatTrack(std::wstring const& track) {
    if (track.find(L"gone") != std::wstring::npos)
        return L"gone";
    std::wstring result;
    auto number = [&](PCWSTR word) -> std::wstring {
        size_t pos = track.find(word);
        if (pos == std::wstring::npos)
            return L"";
        pos += wcslen(word);
        size_t end = pos;
        while (end < track.size() && iswdigit(track[end]))
            end++;
        return track.substr(pos, end - pos);
    };
    std::wstring ahead = number(L"ahead ");
    std::wstring behind = number(L"behind ");
    if (!ahead.empty())
        result += L"\u2191" + ahead;
    if (!behind.empty())
        result += (result.empty() ? L"\u2193" : L" \u2193") + behind;
    return result;
}

// The last few lines of git's output, for an error message.
std::wstring ErrorText(JobData const* job) {
    std::wstring text = Trimmed(Utf8ToWide(job->output));
    if (text.empty())
        return job->ran ? L"git failed." : L"git couldn't be started.";
    std::vector<std::wstring> lines;
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(L'\n', start);
        std::wstring line = Trimmed(text.substr(
            start, end == std::wstring::npos ? std::wstring::npos
                                             : end - start));
        if (!line.empty() && line.rfind(L"hint:", 0) != 0)
            lines.push_back(line);
        if (end == std::wstring::npos)
            break;
        start = end + 1;
    }
    std::wstring result;
    size_t first = lines.size() > 4 ? lines.size() - 4 : 0;
    for (size_t i = first; i < lines.size(); i++) {
        if (!result.empty())
            result += L"\n";
        result += lines[i];
    }
    return result.empty() ? L"git failed." : result;
}

void OnJobDone(Popover* pop, JobData* job) {
    SetBusy(pop, false);
    bool ok = job->ran && job->exitCode == 0;
    switch (job->job) {
        case Job::List: {
            pop->branches.clear();
            if (!ok) {
                SetMessage(pop, ErrorText(job), true);
                break;
            }
            SetMessage(pop, L"", false);
            std::wstring text = Utf8ToWide(job->output);
            size_t start = 0;
            while (start < text.size()) {
                size_t end = text.find(L'\n', start);
                std::wstring line = text.substr(
                    start,
                    end == std::wstring::npos ? std::wstring::npos
                                              : end - start);
                start = end == std::wstring::npos ? text.size() : end + 1;
                if (!line.empty() && line.back() == L'\r')
                    line.pop_back();
                size_t tab1 = line.find(L'\t');
                size_t tab2 = tab1 == std::wstring::npos
                                  ? std::wstring::npos
                                  : line.find(L'\t', tab1 + 1);
                if (tab2 == std::wstring::npos)
                    continue;
                std::wstring ref = line.substr(tab1 + 1, tab2 - tab1 - 1);
                Branch b;
                if (ref.rfind(L"refs/heads/", 0) == 0) {
                    b.name = ref.substr(11);
                } else if (ref.rfind(L"refs/remotes/", 0) == 0) {
                    b.name = ref.substr(13);
                    b.remote = true;
                    // origin/HEAD is an alias, not a branch.
                    if (b.name.size() >= 5 &&
                        b.name.compare(b.name.size() - 5, 5, L"/HEAD") == 0) {
                        continue;
                    }
                } else {
                    continue;
                }
                b.current = line[0] == L'*';
                b.track = FormatTrack(line.substr(tab2 + 1));
                pop->branches.push_back(std::move(b));
            }
            // The current branch first, then by name.
            std::stable_sort(pop->branches.begin(), pop->branches.end(),
                             [](Branch const& a, Branch const& b) {
                                 return a.current > b.current;
                             });
            ParseRemotes(pop, job->output2);
            pop->loaded = true;
            break;
        }
        case Job::Switch:
        case Job::Create:
            g_gitGeneration++;
            if (ok) {
                Close(pop);
                return;
            }
            SetMessage(pop, ErrorText(job), true);
            if (job->job == Job::Create)
                pop->createMode = false;
            LoadBranches(pop);
            // Keep the error visible while the list reloads.
            if (pop->busy)
                SetMessage(pop, ErrorText(job), true);
            break;
        case Job::Fetch:
            LoadBranches(pop);
            if (!ok)
                SetMessage(pop, ErrorText(job), true);
            break;
    }
    Rebuild(pop);
}

// Enter in the search box: the first branch that matches, or a new branch
// with the typed name.
void OnEnter(Popover* pop) {
    if (pop->busy)
        return;
    std::wstring typed = Trimmed(std::wstring(pop->search.Text()));
    if (pop->createMode) {
        CreateBranch(pop, typed);
        return;
    }
    if (typed.empty())
        return;
    std::wstring filter = Lower(typed);
    Branch const* best = nullptr;
    for (Branch const& b : pop->branches) {
        std::wstring name = Lower(b.name);
        if (name == filter && !b.remote) {
            best = &b;
            break;
        }
        if (!best && name.find(filter) != std::wstring::npos)
            best = &b;
    }
    if (best) {
        Branch branch = *best;
        SwitchTo(pop, branch);
    } else {
        CreateBranch(pop, typed);
    }
}

std::wstring Markup(bool dark) {
    std::wstring xaml = LR"XAML(
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
      RequestedTheme="THEME" Padding="6" RowSpacing="4">
  <Grid.RowDefinitions>
    <RowDefinition Height="Auto"/>
    <RowDefinition Height="Auto"/>
    <RowDefinition Height="*"/>
  </Grid.RowDefinitions>
  <Grid ColumnSpacing="4">
    <Grid.ColumnDefinitions>
      <ColumnDefinition Width="*"/>
      <ColumnDefinition Width="32"/>
    </Grid.ColumnDefinitions>
    <TextBox x:Name="Search" PlaceholderText="Search for branches" FontSize="13"/>
    <Button x:Name="Refresh" Grid.Column="1" Width="32" Height="32"
            Padding="0" Background="Transparent" BorderThickness="0"
            ToolTipService.ToolTip="Refresh">
      <FontIcon Glyph="&#xE72C;" FontSize="13"/>
    </Button>
    <ProgressRing x:Name="Ring" Grid.Column="1" Width="16" Height="16"
                  IsActive="False" Visibility="Collapsed"/>
  </Grid>
  <TextBlock x:Name="Message" Grid.Row="1" Margin="10,1,10,1" FontSize="12"
             TextWrapping="Wrap" Visibility="Collapsed"/>
  <ScrollViewer Grid.Row="2" VerticalScrollBarVisibility="Auto">
    <StackPanel x:Name="List" XYFocusKeyboardNavigation="Enabled"/>
  </ScrollViewer>
</Grid>)XAML";
    size_t pos = xaml.find(L"THEME");
    xaml.replace(pos, 5, dark ? L"Dark" : L"Light");
    return xaml;
}

void Build(Popover* pop) {
    bool dark = g_darkMode;
    auto root = mux::Markup::XamlReader::Load(Markup(dark))
                    .as<mux::FrameworkElement>();
    pop->root = root;
    auto find = [&](PCWSTR name) { return root.FindName(name); };
    pop->search = find(L"Search").as<muxc::TextBox>();
    pop->message = find(L"Message").as<muxc::TextBlock>();
    pop->list = find(L"List").as<muxc::StackPanel>();
    pop->ring = find(L"Ring").as<muxc::ProgressRing>();
    pop->refresh = find(L"Refresh").as<muxc::Button>();

    HWND hWnd = pop->hWnd;
    pop->refresh.Click([hWnd](auto&&, auto&&) {
        if (Popover* pop = FromWindow(hWnd))
            LoadBranches(pop);
    });
    pop->search.TextChanged([hWnd](auto&&, auto&&) {
        Popover* pop = FromWindow(hWnd);
        if (pop && !pop->createMode)
            Rebuild(pop);
    });
    pop->search.KeyDown(
        [hWnd](auto&&, mux::Input::KeyRoutedEventArgs const& args) {
            Popover* pop = FromWindow(hWnd);
            if (!pop)
                return;
            auto key = args.Key();
            if (key == winrt::Windows::System::VirtualKey::Enter) {
                args.Handled(true);
                OnEnter(pop);
            } else if (key == winrt::Windows::System::VirtualKey::Down &&
                       pop->list.Children().Size() > 0) {
                // Into the list.
                args.Handled(true);
                pop->list.Children()
                    .GetAt(0)
                    .as<muxc::Control>()
                    .Focus(mux::FocusState::Keyboard);
            }
        });
    root.KeyDown([hWnd](auto&&, mux::Input::KeyRoutedEventArgs const& args) {
        Popover* pop = FromWindow(hWnd);
        if (!pop)
            return;
        if (args.Key() == winrt::Windows::System::VirtualKey::Escape) {
            args.Handled(true);
            if (pop->createMode)
                SetCreateMode(pop, false);
            else
                Close(pop);
        }
    });
    root.Loaded([hWnd](auto&&, auto&&) {
        if (Popover* pop = FromWindow(hWnd))
            pop->search.Focus(mux::FocusState::Programmatic);
    });

    pop->source = muxh::DesktopWindowXamlSource();
    pop->source.Initialize(
        winrt::Microsoft::UI::WindowId{reinterpret_cast<uint64_t>(pop->hWnd)});
    // A solid background: the island is opaque anyway (see the properties
    // window).
    root.as<muxc::Panel>().Background(muxm::SolidColorBrush(
        dark ? Color{255, 0x2B, 0x2B, 0x2B} : Color{255, 0xF9, 0xF9, 0xF9}));
    pop->source.Content(root);
    RECT client;
    GetClientRect(pop->hWnd, &client);
    pop->source.SiteBridge().MoveAndResize(
        {0, 0, client.right, client.bottom});
    pop->source.SiteBridge().Show();
}

void Close(Popover* pop) {
    if (pop && pop->hWnd)
        PostMessageW(pop->hWnd, WM_CLOSE, 0, 0);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    Popover* pop = FromWindow(hWnd);
    switch (msg) {
        case WM_ACTIVATE:
            // Clicking anywhere else closes it, like a flyout.
            if (LOWORD(wParam) == WA_INACTIVE)
                PostMessageW(hWnd, WM_CLOSE, 0, 0);
            break;
        case WM_SIZE:
            if (pop && pop->source) {
                try {
                    pop->source.SiteBridge().MoveAndResize(
                        {0, 0, LOWORD(lParam), HIWORD(lParam)});
                } catch (...) {
                }
            }
            return 0;
        case WM_SETFOCUS:
            if (HWND child = GetWindow(hWnd, GW_CHILD))
                SetFocus(child);
            return 0;
        case kMsgJobDone: {
            auto* job = reinterpret_cast<JobData*>(lParam);
            if (pop && pop->source) {
                try {
                    OnJobDone(pop, job);
                } catch (...) {
                    Wh_Log(L"Git popover update failed");
                }
            }
            delete job;
            return 0;
        }
        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            if (pop) {
                g_lastOwner = pop->owner;
                g_lastClose = GetTickCount64();
                if (pop->overlay)
                    InvalidateRect(pop->overlay, nullptr, FALSE);
                if (pop->source) {
                    try {
                        pop->source.Close();
                    } catch (...) {
                    }
                    pop->source = nullptr;
                }
            }
            {
                HWND expected = hWnd;
                g_open.compare_exchange_strong(expected, nullptr);
            }
            return 0;
        case WM_NCDESTROY:
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            delete pop;
            break;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

bool EnsureClass() {
    if (g_classRegistered)
        return true;
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    g_classRegistered = RegisterClassExW(&wc) != 0 ||
                        GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
    return g_classRegistered;
}

void Open(HWND overlay, RECT const& anchor, std::wstring const& dir) {
    if (!EnsureClass())
        return;
    HWND owner = GetAncestor(overlay, GA_ROOT);
    UINT dpi = GetDpiForWindow(overlay);
    if (!dpi)
        dpi = 96;
    int width = MulDiv(240, dpi, 96);
    int height = MulDiv(140, dpi, 96);
    int gap = MulDiv(6, dpi, 96);

    MONITORINFO monitor{sizeof(monitor)};
    GetMonitorInfoW(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST),
                    &monitor);
    RECT work = monitor.rcWork;
    int x = std::clamp(static_cast<int>(anchor.left),
                       static_cast<int>(work.left),
                       std::max<int>(work.left, work.right - width));
    // Above the branch, or below it if there's too little room above.
    bool above = anchor.top - work.top >= MulDiv(240, dpi, 96);
    int anchorY = above ? anchor.top - gap : anchor.bottom + gap;
    int y = above ? anchorY - height : anchorY;

    auto* pop = new Popover;
    pop->owner = owner;
    pop->overlay = overlay;
    pop->dir = dir;
    pop->above = above;
    pop->anchorY = anchorY;
    HWND hWnd = CreateWindowExW(WS_EX_TOOLWINDOW, kClassName, L"Git branches",
                                WS_POPUP | WS_CLIPCHILDREN, x, y, width,
                                height, owner, nullptr,
                                GetCurrentModuleHandle(), nullptr);
    if (!hWnd) {
        delete pop;
        return;
    }
    pop->hWnd = hWnd;
    SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pop));

    BOOL dark = g_darkMode;
    DwmSetWindowAttribute_Original(hWnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */,
                                   &dark, sizeof(dark));
    int corners = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute_Original(
        hWnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &corners,
        sizeof(corners));

    try {
        Build(pop);
        Rebuild(pop);
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Git popover failed: %08X %s", static_cast<unsigned>(e.code()),
               e.message().c_str());
        DestroyWindow(hWnd);
        return;
    } catch (...) {
        Wh_Log(L"Git popover failed");
        DestroyWindow(hWnd);
        return;
    }
    g_open = hWnd;
    ShowWindow(hWnd, SW_SHOW);
    SetForegroundWindow(hWnd);
    LoadBranches(pop);
    InvalidateRect(overlay, nullptr, FALSE);
}

// Clicking the branch: opens the popover, or closes it if it's open.
void Toggle(HWND overlay, RECT const& anchor, std::wstring const& dir) {
    HWND owner = GetAncestor(overlay, GA_ROOT);
    HWND open = g_open;
    if (open && IsWindow(open)) {
        bool same = GetWindow(open, GW_OWNER) == owner;
        PostMessageW(open, WM_CLOSE, 0, 0);
        if (same)
            return;
    }
    // The click that took the focus away and closed it.
    if (g_lastOwner == owner && GetTickCount64() - g_lastClose < 400)
        return;
    if (dir.empty() || !IsGitInstalled())
        return;
    Open(overlay, anchor, dir);
}

// Closes the open popover (on its thread) and unregisters the class.
void Uninitialize() {
    HWND open = g_open;
    if (open && IsWindow(open))
        SendMessageW(open, WM_CLOSE, 0, 0);
    if (g_classRegistered) {
        UnregisterClassW(kClassName, GetCurrentModuleHandle());
        g_classRegistered = false;
    }
}

}  // namespace GitPopover

bool GitPopoverOpenFor(HWND window) {
    HWND open = GitPopover::g_open;
    return open && IsWindow(open) &&
           GetWindow(open, GW_OWNER) == GetAncestor(window, GA_ROOT);
}

// The properties window: WinUI 3, or the Win32 dialog if that fails.
void OpenItemEditor(HWND owner,
                    HomeItem const& item,
                    PCWSTR title,
                    std::function<void(HomeItem const&)> onOk) {
    if (XamlEditor::TryOpen(owner, item, title, onOk))
        return;
    HomeItem edited = item;
    if (HomeEditor::Edit(owner, edited, title))
        onOk(edited);
}


// Adds items of `kind` from a file picker, or (commands and websites) from
// the properties dialog.
void AddHomeOfKind(WindowState* s, HomeKind kind) {
    if (kind == HomeKind::Command || kind == HomeKind::Website) {
        HomeItem item;
        item.kind = kind;
        if (kind == HomeKind::Website)
            item.icon = L"favicon";
        OpenItemEditor(s->hWnd, item,
                       kind == HomeKind::Command ? L"Add a command"
                                                 : L"Add a website",
                       [](HomeItem const& added) { AddHomeItemList({added}); });
        return;
    }
    PickKind pick = kind == HomeKind::Folder ? PickKind::Folder
                    : kind == HomeKind::App  ? PickKind::App
                                             : PickKind::File;
    PCWSTR title = kind == HomeKind::Folder ? L"Add folders to Home"
                   : kind == HomeKind::App  ? L"Add apps to Home"
                                            : L"Add files to Home";
    auto paths = PickPaths(s->hWnd, pick, true, title);
    AddHomeItems(paths, &kind);
}

// The "Add ..." commands of a menu, with ids first .. first + 4.
void AppendAddItems(HMENU popup, UINT first) {
    AppendMenuW(popup, MF_STRING, first, L"Add folders\u2026");
    AppendMenuW(popup, MF_STRING, first + 1, L"Add files\u2026");
    AppendMenuW(popup, MF_STRING, first + 2, L"Add apps\u2026");
    AppendMenuW(popup, MF_STRING, first + 3, L"Add a command\u2026");
    AppendMenuW(popup, MF_STRING, first + 4, L"Add a website\u2026");
}

bool HandleAddCommand(WindowState* s, UINT command, UINT first) {
    if (command < first || command > first + 4)
        return false;
    static const HomeKind kKinds[] = {HomeKind::Folder, HomeKind::File,
                                      HomeKind::App, HomeKind::Command,
                                      HomeKind::Website};
    AddHomeOfKind(s, kKinds[command - first]);
    return true;
}

void SetHomeGrouped(WindowState* s, bool grouped) {
    if (grouped == HomeGrouped())
        return;
    g_homeGrouped = grouped ? 1 : 0;
    Wh_SetIntValue(L"homeGrouped", grouped ? 1 : 0);
    s->homeSelection.clear();
    s->homeScroll = 0;
    // Other windows pick it up on their next paint; repaint them now.
    std::vector<HWND> overlays;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        for (auto const& [hWnd, other] : g_windows) {
            if (other->overlay)
                overlays.push_back(other->overlay);
        }
    }
    for (HWND overlay : overlays)
        InvalidateRect(overlay, nullptr, FALSE);
}

void SetHomeShowDrives(WindowState* s, bool show) {
    g_homeShowDrives = show ? 1 : 0;
    Wh_SetIntValue(L"homeShowDrives", show ? 1 : 0);
    s->homeScroll = 0;
    // The drives are loaded only for the sidebar's This PC otherwise.
    std::vector<HWND> overlays;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        for (auto const& [hWnd, other] : g_windows) {
            if (other->overlay)
                overlays.push_back(other->overlay);
        }
    }
    for (HWND overlay : overlays) {
        // On each window's own thread.
        if (show && !g_settings.showDrives)
            PostMessageW(overlay, kMsgFavoritesChanged, 0, 0);
        InvalidateRect(overlay, nullptr, FALSE);
    }
}

void AppendGroupingItems(HMENU popup, UINT groupedId, UINT togetherId) {
    bool grouped = HomeGrouped();
    AppendMenuW(popup, MF_STRING, groupedId, L"Group by type");
    AppendMenuW(popup, MF_STRING, togetherId, L"Show all together");
    CheckMenuRadioItem(popup, groupedId, togetherId,
                       grouped ? groupedId : togetherId, MF_BYCOMMAND);
}

// The dropdown right of Add.
void ShowHomeGroupMenu(WindowState* s, POINT pt) {
    enum { kGrouped = 1, kTogether, kShowDrives };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    AppendGroupingItems(popup, kGrouped, kTogether);
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING | (HomeShowDrives() ? MF_CHECKED : 0),
                kShowDrives, L"Show drives");
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    if (command == kGrouped || command == kTogether)
        SetHomeGrouped(s, command == kGrouped);
    else if (command == kShowDrives)
        SetHomeShowDrives(s, !HomeShowDrives());
}

// Right click on empty space of the Home page.
void ShowHomeBackgroundMenu(WindowState* s, POINT pt) {
    enum { kAdd = 1, kSelectAll = 10 };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    AppendAddItems(popup, kAdd);
    if (!s->home.empty()) {
        AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
        // Not "Select all": Explorer's menu drawing gives that caption an
        // icon, the only one in this menu.
        AppendMenuW(popup, MF_STRING, kSelectAll, L"Select all items");
    }
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    if (HandleAddCommand(s, command, kAdd)) {
        // Done.
    } else if (command == kSelectAll) {
        s->homeSelection.clear();
        for (int i = 0; i < (int)s->home.size(); i++)
            s->homeSelection.insert(i);
    }
    if (IsWindow(s->overlay))
        InvalidateRect(s->overlay, nullptr, FALSE);
}

void ShowAddMenu(WindowState* s, POINT pt) {
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    AppendAddItems(popup, 1);
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    HandleAddCommand(s, command, 1);
}

struct LaunchJob {
    HWND owner;
    std::wstring file;
    std::wstring args;
    std::wstring dir;
    bool admin;
    int show;
};

DWORD WINAPI LaunchThread(LPVOID param) {
    auto* job = static_cast<LaunchJob*>(param);
    HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED |
                                               COINIT_DISABLE_OLE1DDE);
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask = SEE_MASK_NOASYNC;
    info.hwnd = job->owner;
    info.lpVerb = job->admin ? L"runas" : nullptr;
    info.lpFile = job->file.c_str();
    info.lpParameters = job->args.empty() ? nullptr : job->args.c_str();
    info.lpDirectory = job->dir.empty() ? nullptr : job->dir.c_str();
    info.nShow = job->show;
    ShellExecuteExW(&info);
    if (SUCCEEDED(init))
        CoUninitialize();
    delete job;
    g_workerCount--;
    return 0;
}

// Starts an app, file, command or website with its settings. On a thread of
// its own: ShellExecute waits for the elevation prompt.
void LaunchHomeItem(WindowState* s, HomeItem const& item, bool forceAdmin) {
    auto* job = new LaunchJob{s->hWnd};
    job->file = ExpandEnv(item.target);
    job->args = ExpandEnv(item.args);
    job->dir = ExpandEnv(item.startIn);
    bool program = item.kind != HomeKind::Website;
    if (item.kind == HomeKind::Command)
        SplitCommand(job->file, job->args);
    if (job->dir.empty() && program) {
        if (item.kind == HomeKind::Command) {
            job->dir = ExpandEnv(L"%USERPROFILE%");
        } else if (PathFileExistsW(job->file.c_str())) {
            std::wstring parent = job->file;
            PathRemoveFileSpecW(parent.data());
            job->dir = parent.c_str();
        }
    }
    job->admin = program && (item.admin || forceAdmin);
    static const int kShow[] = {SW_SHOWNORMAL, SW_SHOWMINNOACTIVE,
                                SW_SHOWMAXIMIZED, SW_HIDE};
    job->show = program ? kShow[std::clamp(item.show, 0, 3)] : SW_SHOWNORMAL;
    g_workerCount++;
    HANDLE thread = CreateThread(nullptr, 0, LaunchThread, job, 0, nullptr);
    if (!thread) {
        g_workerCount--;
        delete job;
        return;
    }
    CloseHandle(thread);
}

void ActivateHomeItem(WindowState* s, int index, bool newWindow) {
    if (index < 0 || index >= (int)s->home.size())
        return;
    HomeItem item = s->home[index].item;
    if (item.kind == HomeKind::Folder) {
        NavigateParsingName(s, ExpandEnv(item.target).c_str(), newWindow);
        if (!newWindow)
            CloseHome(s);
    } else {
        LaunchHomeItem(s, item, false);
    }
}

void EditHomeItem(WindowState* s, int index) {
    if (index < 0 || index >= (int)s->home.size())
        return;
    HomeItem item = s->home[index].item;
    OpenItemEditor(s->hWnd, item, L"Item properties",
                   [](HomeItem const& edited) { UpdateHomeItem(edited); });
}

// Which item a drag would drop the dragged items next to: the nearest tile
// (of the same type when grouped) that isn't dragged itself.
void UpdateHomeDrop(WindowState* s, D2D1_POINT_2F pt) {
    s->homeDragPoint = pt;
    s->homeDropAnchor = -1;
    if (s->homeDragIndex < 0 || s->homeDragIndex >= (int)s->home.size())
        return;
    HomeKind kind = s->home[s->homeDragIndex].item.kind;
    bool grouped = HomeGrouped();
    float best = FLT_MAX;
    for (auto const& hit : s->hits) {
        if (hit.kind != kHitHomeItem || hit.index < 0 ||
            hit.index >= (int)s->home.size()) {
            continue;
        }
        auto const& item = s->home[hit.index].item;
        if (grouped && item.kind != kind)
            continue;
        if (std::find(s->homeDragIds.begin(), s->homeDragIds.end(),
                      item.id) != s->homeDragIds.end()) {
            continue;
        }
        float cx = (hit.rect.left + hit.rect.right) / 2;
        float cy = (hit.rect.top + hit.rect.bottom) / 2;
        float dx = std::max(0.0f, std::abs(pt.x - cx) -
                                      (hit.rect.right - hit.rect.left) / 2);
        float dy = std::max(0.0f, std::abs(pt.y - cy) -
                                      (hit.rect.bottom - hit.rect.top) / 2);
        // Rows count more, so that the end of a row wins over the next row.
        float distance = dx + dy * 4;
        if (distance < best) {
            best = distance;
            s->homeDropAnchor = hit.index;
            s->homeDropAfter = pt.x > cx;
        }
    }
}

void InvalidateHome(WindowState* s) {
    RECT area = HomeRect(s);
    InvalidateRect(s->overlay, &area, FALSE);
}

// The overlay is drawn in software, so repainting the whole Home page on
// every mouse move lagged: only the old and the new place of the dragged tile
// are repainted, and the whole page only when the drop position changes.
void MoveHomeDrag(WindowState* s, D2D1_POINT_2F pt) {
    auto ghostPx = [s]() {
        D2D1_RECT_F r = HomeDragGhostRect(s);
        // With the count badge and antialiasing.
        return RECT{DipToPx(s, r.left - 4), DipToPx(s, r.top - 12),
                    DipToPx(s, r.right + 14), DipToPx(s, r.bottom + 4)};
    };
    RECT before = ghostPx();
    int anchor = s->homeDropAnchor;
    bool after = s->homeDropAfter;
    UpdateHomeDrop(s, pt);
    if (anchor != s->homeDropAnchor ||
        (anchor >= 0 && after != s->homeDropAfter)) {
        InvalidateHome(s);
        return;
    }
    RECT now = ghostPx();
    InvalidateRect(s->overlay, &before, FALSE);
    InvalidateRect(s->overlay, &now, FALSE);
}

// Which favorite a drag would drop the dragged one next to: the nearest
// other favorite, while the pointer is over the favorites.
void UpdateFavoriteDrop(WindowState* s, D2D1_POINT_2F pt) {
    s->favDragPoint = pt;
    s->favDropAnchor = -1;
    auto const& zone = s->favoritesZone;
    if (pt.x < 0 || pt.x >= PxToDip(s, s->asideW) || pt.y < zone.top - 24 ||
        pt.y >= zone.bottom + 24) {
        return;
    }
    bool vertical = FavoritesVertical(s);
    float best = FLT_MAX;
    for (auto const& hit : s->hits) {
        if (hit.kind != kHitFavorite || hit.index < 0 ||
            hit.index >= (int)s->favorites.size() ||
            hit.index == s->favDragIndex || hit.rect.bottom <= hit.rect.top) {
            continue;
        }
        float cx = (hit.rect.left + hit.rect.right) / 2;
        float cy = (hit.rect.top + hit.rect.bottom) / 2;
        float dx = std::max(0.0f, std::abs(pt.x - cx) -
                                      (hit.rect.right - hit.rect.left) / 2);
        float dy = std::max(0.0f, std::abs(pt.y - cy) -
                                      (hit.rect.bottom - hit.rect.top) / 2);
        // Rows count more, so that the end of a row wins over the next row.
        float distance = vertical ? dy : dx + dy * 4;
        if (distance < best) {
            best = distance;
            s->favDropAnchor = hit.index;
            s->favDropAfter = vertical ? pt.y > cy : pt.x > cx;
        }
    }
    // Next to the dragged favorite's own place: nothing would change.
    int target = s->favDropAnchor + (s->favDropAfter ? 1 : 0);
    if (s->favDropAnchor >= 0 &&
        (target == s->favDragIndex || target == s->favDragIndex + 1)) {
        s->favDropAnchor = -1;
    }
}

void InvalidateSidebar(WindowState* s) {
    RECT area{0, 0, s->asideW, s->clientH};
    InvalidateRect(s->overlay, &area, FALSE);
}

// Moves the favorite `from` before or after `anchor`, and stores the order.
void MoveFavorite(WindowState* s, int from, int anchor, bool after) {
    int count = static_cast<int>(s->favorites.size());
    if (from < 0 || from >= count || anchor < 0 || anchor >= count ||
        from == anchor) {
        return;
    }
    SideItem moving = std::move(s->favorites[from]);
    s->favorites.erase(s->favorites.begin() + from);
    if (anchor > from)
        anchor--;
    s->favorites.insert(s->favorites.begin() + anchor + (after ? 1 : 0),
                        std::move(moving));
    std::vector<std::wstring> order;
    for (auto const& item : s->favorites) {
        if (!item.parsing.empty())
            order.push_back(item.parsing);
    }
    SaveFavoriteOrder(std::move(order));
}

void Activate(WindowState* s, Hit const& hit, bool newWindow, POINT screenPt) {
    switch (hit.kind) {
        case kHitHome:
            OpenHome(s);
            break;
        case kHitFavorite:
            if (hit.index < (int)s->favorites.size()) {
                Navigate(s, s->favorites[hit.index].pidl, newWindow);
                if (!newWindow)
                    CloseHome(s);
            }
            break;
        case kHitDrive:
            if (hit.index < (int)s->drives.size()) {
                Navigate(s, s->drives[hit.index].pidl, newWindow);
                if (!newWindow)
                    CloseHome(s);
            }
            break;
        case kHitFavoritesHeader:
            s->favoritesExpanded = !s->favoritesExpanded;
            break;
        case kHitDrivesHeader:
            s->drivesExpanded = !s->drivesExpanded;
            break;
        case kHitShelfHeader:
            if (s->collapsed) {
                s->shelfExpanded = true;
                ToggleSidebar(s);
            } else {
                s->shelfExpanded = !s->shelfExpanded;
            }
            break;
        case kHitShelfClear:
            ClearShelf();
            break;
        case kHitSettings:
            SettingsUi::Open(s->hWnd);
            break;
        case kHitToggle:
            ToggleSidebar(s);
            break;
        case kHitHomeDrive:
            if (hit.index >= (int)s->drives.size())
                break;
            if (newWindow) {
                Navigate(s, s->drives[hit.index].pidl, true);
            } else {
                s->homeDriveSelected = hit.index;
                s->homeSelection.clear();
            }
            break;
        case kHitHomeItem:
            s->homeDriveSelected = -1;
            if (newWindow) {
                ActivateHomeItem(s, hit.index, true);
            } else if (GetKeyState(VK_CONTROL) & 0x8000) {
                if (!s->homeSelection.erase(hit.index))
                    s->homeSelection.insert(hit.index);
            } else {
                s->homeSelection = {hit.index};
            }
            break;
        case kHitHomeAdd:
            ShowAddMenu(s, screenPt);
            break;
        case kHitHomeGroup:
            ShowHomeGroupMenu(s, screenPt);
            break;
        case kHitNav:
            RunNavCommand(s, hit.index);
            break;
        case kHitGit: {
            RECT anchor{DipToPx(s, hit.rect.left), DipToPx(s, hit.rect.top),
                        DipToPx(s, hit.rect.right),
                        DipToPx(s, hit.rect.bottom)};
            MapWindowPoints(s->overlay, nullptr,
                            reinterpret_cast<POINT*>(&anchor), 2);
            GitPopover::Toggle(s->overlay, anchor, s->currentParsing);
            break;
        }
        case kHitViewMode:
            if (hit.index == 2)
                PostMessageW(s->overlay, kMsgSplitToggle, 0, 0);
            else
                SetViewMode(s, hit.index);
            break;
        default:
            break;
    }
    if (s->overlay)
        InvalidateRect(s->overlay, nullptr, FALSE);
}

// Menu-replacing shell extensions (Nilesoft Shell) take over a context menu
// only when its owner window looks like a folder view: a SHELLDLL_DefView
// that answers WM_GETISHELLBROWSER with a browser whose active view reports
// the selection. The sidebar's menus are owned by such a window, made just
// for the menu, which reports the clicked item as the selection.
constexpr UINT kWmGetIShellBrowser = WM_USER + 7;
UINT TrackMenuWithAltHeld(HMENU menu, POINT pt, HWND owner);
constexpr WCHAR kMenuOwnerClassName[] = L"SHELLDLL_DefView";
bool g_menuOwnerClassRegistered;

// Lives on the stack while the menu is shown, so references aren't counted.
class MenuOwnerView final : public IShellView, public IFolderView2 {
   public:
    winrt::com_ptr<IShellItem> item;
    winrt::com_ptr<IShellItem> folder;
    HWND hWnd = nullptr;

    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IOleWindow) ||
            riid == __uuidof(IShellView)) {
            *ppv = static_cast<IShellView*>(this);
        } else if (riid == __uuidof(IFolderView) ||
                   riid == __uuidof(IFolderView2)) {
            *ppv = static_cast<IFolderView2*>(this);
        } else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        return S_OK;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override { return 1; }
    IFACEMETHODIMP_(ULONG) Release() override { return 1; }

    // IOleWindow
    IFACEMETHODIMP GetWindow(HWND* phwnd) override {
        if (!phwnd)
            return E_POINTER;
        *phwnd = hWnd;
        return S_OK;
    }
    IFACEMETHODIMP ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }

    // IShellView
    IFACEMETHODIMP TranslateAccelerator(MSG*) override { return S_FALSE; }
    IFACEMETHODIMP EnableModeless(BOOL) override { return E_NOTIMPL; }
    IFACEMETHODIMP UIActivate(UINT) override { return E_NOTIMPL; }
    IFACEMETHODIMP Refresh() override { return E_NOTIMPL; }
    IFACEMETHODIMP CreateViewWindow(IShellView*,
                                    LPCFOLDERSETTINGS,
                                    IShellBrowser*,
                                    RECT*,
                                    HWND*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP DestroyViewWindow() override { return E_NOTIMPL; }
    IFACEMETHODIMP GetCurrentInfo(LPFOLDERSETTINGS) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP AddPropertySheetPages(DWORD,
                                         LPFNSVADDPROPSHEETPAGE,
                                         LPARAM) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SaveViewState() override { return E_NOTIMPL; }
    IFACEMETHODIMP SelectItem(PCUITEMID_CHILD, SVSIF) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetItemObject(UINT, REFIID, void** ppv) override {
        if (ppv)
            *ppv = nullptr;
        return E_NOTIMPL;
    }

    // IFolderView
    IFACEMETHODIMP GetCurrentViewMode(UINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetCurrentViewMode(UINT) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetFolder(REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        *ppv = nullptr;
        if (!folder)
            return E_FAIL;
        if (riid == __uuidof(IShellItemArray)) {
            return SHCreateShellItemArrayFromShellItem(folder.get(), riid,
                                                       ppv);
        }
        return folder->QueryInterface(riid, ppv);
    }
    IFACEMETHODIMP Item(int, PITEMID_CHILD*) override { return E_NOTIMPL; }
    IFACEMETHODIMP ItemCount(UINT, int* pcItems) override {
        if (!pcItems)
            return E_POINTER;
        *pcItems = 1;
        return S_OK;
    }
    IFACEMETHODIMP Items(UINT, REFIID, void** ppv) override {
        if (ppv)
            *ppv = nullptr;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSelectionMarkedItem(int*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetFocusedItem(int*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetItemPosition(PCUITEMID_CHILD, POINT*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSpacing(POINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetDefaultSpacing(POINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetAutoArrange() override { return S_FALSE; }
    IFACEMETHODIMP SelectItem(int, DWORD) override { return E_NOTIMPL; }
    IFACEMETHODIMP SelectAndPositionItems(UINT,
                                          PCUITEMID_CHILD_ARRAY,
                                          POINT*,
                                          DWORD) override {
        return E_NOTIMPL;
    }

    // IFolderView2
    IFACEMETHODIMP SetGroupBy(REFPROPERTYKEY, BOOL) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetGroupBy(PROPERTYKEY*, BOOL*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetViewProperty(PCUITEMID_CHILD,
                                   REFPROPERTYKEY,
                                   REFPROPVARIANT) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetViewProperty(PCUITEMID_CHILD,
                                   REFPROPERTYKEY,
                                   PROPVARIANT*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetTileViewProperties(PCUITEMID_CHILD, LPCWSTR) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetExtendedTileViewProperties(PCUITEMID_CHILD,
                                                 LPCWSTR) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetText(FVTEXTTYPE, LPCWSTR) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetCurrentFolderFlags(DWORD, DWORD) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetCurrentFolderFlags(DWORD* pdwFlags) override {
        if (!pdwFlags)
            return E_POINTER;
        *pdwFlags = 0;
        return S_OK;
    }
    IFACEMETHODIMP GetSortColumnCount(int*) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetSortColumns(const SORTCOLUMN*, int) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSortColumns(SORTCOLUMN*, int) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetItem(int iItem, REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        *ppv = nullptr;
        if (iItem != 0 || !item)
            return E_INVALIDARG;
        return item->QueryInterface(riid, ppv);
    }
    IFACEMETHODIMP GetVisibleItem(int, BOOL, int*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSelectedItem(int iStart, int* piItem) override {
        if (!piItem)
            return E_POINTER;
        *piItem = -1;
        if (iStart > 0)
            return S_FALSE;
        *piItem = 0;
        return S_OK;
    }
    IFACEMETHODIMP GetSelection(BOOL, IShellItemArray** ppsia) override {
        if (!ppsia)
            return E_POINTER;
        *ppsia = nullptr;
        if (!item)
            return E_FAIL;
        return SHCreateShellItemArrayFromShellItem(item.get(),
                                                   IID_PPV_ARGS(ppsia));
    }
    IFACEMETHODIMP GetSelectionState(PCUITEMID_CHILD, DWORD*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP InvokeVerbOnSelection(LPCSTR) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetViewModeAndIconSize(FOLDERVIEWMODE, int) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetViewModeAndIconSize(FOLDERVIEWMODE*, int*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetGroupSubsetCount(UINT) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetGroupSubsetCount(UINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetRedraw(BOOL) override { return S_OK; }
    IFACEMETHODIMP IsMoveInSameFolder() override { return S_FALSE; }
    IFACEMETHODIMP DoRename() override { return E_NOTIMPL; }
};

// Also on the stack while the menu is shown. WM_GETISHELLBROWSER hands out
// the pointer without a reference.
class MenuOwnerBrowser final : public IShellBrowser {
   public:
    MenuOwnerView* view = nullptr;
    HWND hWnd = nullptr;

    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IOleWindow) ||
            riid == __uuidof(IShellBrowser)) {
            *ppv = static_cast<IShellBrowser*>(this);
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override { return 1; }
    IFACEMETHODIMP_(ULONG) Release() override { return 1; }

    IFACEMETHODIMP GetWindow(HWND* phwnd) override {
        if (!phwnd)
            return E_POINTER;
        *phwnd = hWnd;
        return S_OK;
    }
    IFACEMETHODIMP ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }
    IFACEMETHODIMP InsertMenusSB(HMENU, LPOLEMENUGROUPWIDTHS) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetMenuSB(HMENU, HOLEMENU, HWND) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP RemoveMenusSB(HMENU) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetStatusTextSB(LPCWSTR) override { return E_NOTIMPL; }
    IFACEMETHODIMP EnableModelessSB(BOOL) override { return E_NOTIMPL; }
    IFACEMETHODIMP TranslateAcceleratorSB(MSG*, WORD) override {
        return S_FALSE;
    }
    IFACEMETHODIMP BrowseObject(PCUIDLIST_RELATIVE, UINT) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetViewStateStream(DWORD, IStream** ppStrm) override {
        if (ppStrm)
            *ppStrm = nullptr;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetControlWindow(UINT, HWND* phwnd) override {
        if (phwnd)
            *phwnd = nullptr;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SendControlMsg(UINT,
                                  UINT,
                                  WPARAM,
                                  LPARAM,
                                  LRESULT* pret) override {
        if (pret)
            *pret = 0;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP QueryActiveShellView(IShellView** ppshv) override {
        if (!ppshv)
            return E_POINTER;
        *ppshv = view;
        return view ? S_OK : E_FAIL;
    }
    IFACEMETHODIMP OnViewWindowActive(IShellView*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetToolbarItems(LPTBBUTTONSB, UINT, UINT) override {
        return E_NOTIMPL;
    }
};

struct MenuOwnerData {
    WindowState* s = nullptr;
    MenuOwnerBrowser* browser = nullptr;
};

LRESULT CALLBACK MenuOwnerWndProc(HWND hWnd,
                                  UINT uMsg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    if (uMsg == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                          (LONG_PTR)create->lpCreateParams);
    }
    auto* data =
        reinterpret_cast<MenuOwnerData*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    if (!data)
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);

    if (uMsg == kWmGetIShellBrowser) {
        return (LRESULT) static_cast<IShellBrowser*>(data->browser);
    }

    // Owner-drawn items and submenus of the shell menu, like the overlay.
    WindowState* s = data->s;
    if (s && (s->menu3 || s->menu2) &&
        (uMsg == WM_INITMENUPOPUP || uMsg == WM_DRAWITEM ||
         uMsg == WM_MEASUREITEM || uMsg == WM_MENUCHAR)) {
        LRESULT result = 0;
        if (s->menu3 &&
            SUCCEEDED(s->menu3->HandleMenuMsg2(uMsg, wParam, lParam,
                                               &result))) {
            return result;
        }
        if (s->menu2 &&
            SUCCEEDED(s->menu2->HandleMenuMsg(uMsg, wParam, lParam))) {
            return 0;
        }
    }
    if (uMsg == WM_NCDESTROY)
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

bool EnsureMenuOwnerClass() {
    if (g_menuOwnerClassRegistered)
        return true;
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = MenuOwnerWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.lpszClassName = kMenuOwnerClassName;
    g_menuOwnerClassRegistered = RegisterClassExW(&wc) != 0 ||
                                 GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
    if (!g_menuOwnerClassRegistered)
        Wh_Log(L"RegisterClassEx failed for the menu owner: %u",
               GetLastError());
    return g_menuOwnerClassRegistered;
}

void ShowShellContextMenu(WindowState* s, PCIDLIST_ABSOLUTE pidl, POINT pt) {
    winrt::com_ptr<IShellFolder> parent;
    PCUITEMID_CHILD child = nullptr;
    if (!pidl ||
        FAILED(SHBindToParent(pidl, IID_PPV_ARGS(parent.put()), &child))) {
        return;
    }
    winrt::com_ptr<IContextMenu> menu;
    if (FAILED(parent->GetUIObjectOf(s->overlay, 1, &child,
                                     __uuidof(IContextMenu), nullptr,
                                     menu.put_void()))) {
        return;
    }

    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    if (SUCCEEDED(menu->QueryContextMenu(popup, 0, 1, 0x7FFF, CMF_NORMAL))) {
        // The clicked item is the view's selection, in its parent folder.
        MenuOwnerView view;
        MenuOwnerBrowser browser;
        MenuOwnerData data{s, &browser};
        SHCreateItemFromIDList(pidl, IID_PPV_ARGS(view.item.put()));
        if (PIDLIST_ABSOLUTE folderPidl = ILClone(pidl)) {
            if (ILRemoveLastID(folderPidl)) {
                SHCreateItemFromIDList(folderPidl,
                                       IID_PPV_ARGS(view.folder.put()));
            }
            ILFree(folderPidl);
        }
        // Ctrl+Alt+right-click: File Explorer's own menu, owned by the
        // overlay, which menu-replacing extensions leave alone.
        bool windowsMenu = g_settings.defaultMenuCtrlAlt &&
                           (GetKeyState(VK_MENU) & 0x8000) &&
                           (GetKeyState(VK_CONTROL) & 0x8000);
        HWND owner = nullptr;
        if (!windowsMenu && view.item && view.folder &&
            EnsureMenuOwnerClass()) {
            owner = CreateWindowExW(0, kMenuOwnerClassName, L"", WS_CHILD, 0,
                                    0, 0, 0, s->overlay, nullptr,
                                    GetCurrentModuleHandle(), &data);
        }
        view.hWnd = owner ? owner : s->overlay;
        browser.hWnd = view.hWnd;
        browser.view = &view;

        s->menu2 = menu.try_as<IContextMenu2>();
        s->menu3 = menu.try_as<IContextMenu3>();
        UINT command =
            windowsMenu
                ? TrackMenuWithAltHeld(popup, pt, s->overlay)
                : TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                   pt.x, pt.y, owner ? owner : s->overlay,
                                   nullptr);
        s->menu2 = nullptr;
        s->menu3 = nullptr;
        if (owner)
            DestroyWindow(owner);
        if (command) {
            CMINVOKECOMMANDINFOEX info{sizeof(info)};
            info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
            info.hwnd = s->hWnd;
            info.lpVerb = MAKEINTRESOURCEA(command - 1);
            info.lpVerbW = MAKEINTRESOURCEW(command - 1);
            info.nShow = SW_SHOWNORMAL;
            info.ptInvoke = pt;
            menu->InvokeCommand(reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
        }
    }
    DestroyMenu(popup);
    RequestLoad(s, true);
}

void ShowShelfMenu(WindowState* s, std::wstring const& path, POINT pt) {
    enum { kOpen = 1, kShowInFolder, kRemove, kClear };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    AppendMenuW(popup, MF_STRING, kOpen, L"Open");
    AppendMenuW(popup, MF_STRING, kShowInFolder, L"Show in folder");
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING, kRemove, L"Remove from shelf");
    AppendMenuW(popup, MF_STRING, kClear, L"Clear shelf");
    SetMenuDefaultItem(popup, kOpen, FALSE);
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    switch (command) {
        case kOpen:
            OpenPath(path.c_str());
            break;
        case kShowInFolder:
            ShowInFolder(path.c_str());
            break;
        case kRemove:
            RemoveFromShelf(path);
            break;
        case kClear:
            ClearShelf();
            break;
    }
}

void Wh_ModSettingsChanged();

// Right-click on the sidebar outside its items: show or hide the sections.
// On the Shelf header (onShelf) with items on the shelf, also clear it.
void ShowSidebarMenu(WindowState* s, POINT pt, bool onShelf) {
    enum { kClear = 1, kHome, kFavorites, kDrives, kShelf, kSettings };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    if (onShelf && g_settings.showShelf && !GetShelf().empty()) {
        AppendMenuW(popup, MF_STRING, kClear, L"Clear shelf");
        AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    }
    auto toggle = [&](UINT id, bool shown, PCWSTR text) {
        AppendMenuW(popup, MF_STRING | (shown ? MF_CHECKED : 0), id, text);
    };
    toggle(kHome, g_settings.showHome, L"Show Home");
    toggle(kFavorites, g_settings.showFavorites, L"Show favorites");
    toggle(kDrives, g_settings.showDrives, L"Show This PC");
    toggle(kShelf, g_settings.showShelf, L"Show the shelf");
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    toggle(kSettings, g_settings.showSettings, L"Show the settings");
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    if (g_unloading)
        return;

    PCWSTR key = nullptr;
    bool shown = false;
    switch (command) {
        case kClear:
            ClearShelf();
            return;
        case kHome:
            key = L"sidebar.showHome";
            shown = !g_settings.showHome;
            break;
        case kFavorites:
            key = L"sidebar.showFavorites";
            shown = !g_settings.showFavorites;
            break;
        case kDrives:
            key = L"sidebar.showDrives";
            shown = !g_settings.showDrives;
            break;
        case kShelf:
            key = L"sidebar.showShelf";
            shown = !g_settings.showShelf;
            break;
        case kSettings:
            key = L"showSettings";
            shown = !g_settings.showSettings;
            break;
        default:
            return;
    }
    StoreSidebarSectionOverride(key, shown);
    ReloadSettingsAsync();
}

// Reloads the settings and redraws every window, like a settings change,
// from a worker thread like Windhawk does.
void ReloadSettingsAsync() {
    g_workerCount++;
    HANDLE thread = CreateThread(
        nullptr, 0,
        [](LPVOID) -> DWORD {
            if (!g_unloading)
                Wh_ModSettingsChanged();
            g_workerCount--;
            return 0;
        },
        nullptr, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_workerCount--;
        Wh_ModSettingsChanged();
    }
}

D2D1_RECT_F HomeMarqueeRect(WindowState* s) {
    return {std::min(s->homeMarqueeStart.x, s->homeMarqueeEnd.x),
            std::min(s->homeMarqueeStart.y, s->homeMarqueeEnd.y),
            std::max(s->homeMarqueeStart.x, s->homeMarqueeEnd.x),
            std::max(s->homeMarqueeStart.y, s->homeMarqueeEnd.y)};
}

void UpdateHomeMarqueeSelection(WindowState* s) {
    D2D1_RECT_F r = HomeMarqueeRect(s);
    s->homeSelection = s->homeMarqueeBase;
    for (auto const& hit : s->hits) {
        if (hit.kind != kHitHomeItem)
            continue;
        if (hit.rect.left < r.right && hit.rect.right > r.left &&
            hit.rect.top < r.bottom && hit.rect.bottom > r.top) {
            s->homeSelection.insert(hit.index);
        }
    }
}

// Invalidates a DIP rect, grown by a couple of pixels for the stroke and
// antialiasing.
void InvalidateDipRect(WindowState* s, D2D1_RECT_F r) {
    RECT px{DipToPx(s, r.left) - 3, DipToPx(s, r.top) - 3,
            DipToPx(s, r.right) + 3, DipToPx(s, r.bottom) + 3};
    InvalidateRect(s->overlay, &px, FALSE);
}

// Moves the end of the Home drag-selection, repainting only the old and new
// rectangle and the tiles whose selection changed instead of the window.
void MoveHomeMarquee(WindowState* s, D2D1_POINT_2F end) {
    D2D1_RECT_F before = HomeMarqueeRect(s);
    std::set<int> selectedBefore = s->homeSelection;
    s->homeMarqueeEnd = end;
    UpdateHomeMarqueeSelection(s);
    D2D1_RECT_F after = HomeMarqueeRect(s);
    if (memcmp(&before, &after, sizeof(before)) == 0 &&
        selectedBefore == s->homeSelection) {
        return;
    }
    InvalidateDipRect(s, before);
    InvalidateDipRect(s, after);
    if (selectedBefore != s->homeSelection) {
        for (auto const& hit : s->hits) {
            if (hit.kind == kHitHomeItem &&
                selectedBefore.count(hit.index) !=
                    s->homeSelection.count(hit.index)) {
                InvalidateDipRect(s, hit.rect);
            }
        }
    }
}

void ShowHomeItemMenu(WindowState* s, int index, POINT pt) {
    if (index < 0 || index >= (int)s->home.size())
        return;
    HomeItem item = s->home[index].item;
    enum {
        kOpen = 1,
        kNewWindow,
        kRunAsAdmin,
        kShowInFolder,
        kProperties,
        kRemove
    };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    bool program = item.kind == HomeKind::App ||
                   item.kind == HomeKind::File ||
                   item.kind == HomeKind::Command;
    std::wstring path = ExpandEnv(item.target);
    AppendMenuW(popup, MF_STRING, kOpen, L"Open");
    if (item.kind == HomeKind::Folder)
        AppendMenuW(popup, MF_STRING, kNewWindow, L"Open in new window");
    if (program && !item.admin)
        AppendMenuW(popup, MF_STRING, kRunAsAdmin, L"Run as administrator");
    if (IsPathKind(item.kind) && PathFileExistsW(path.c_str()))
        AppendMenuW(popup, MF_STRING, kShowInFolder, L"Show in folder");
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING, kProperties, L"Properties\u2026");
    AppendMenuW(popup, MF_STRING, kRemove,
                s->homeSelection.count(index) && s->homeSelection.size() > 1
                    ? L"Remove selected from Home"
                    : L"Remove from Home");
    SetMenuDefaultItem(popup, kOpen, FALSE);
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    switch (command) {
        case kOpen:
            ActivateHomeItem(s, index, false);
            break;
        case kNewWindow:
            ActivateHomeItem(s, index, true);
            break;
        case kRunAsAdmin:
            LaunchHomeItem(s, item, true);
            break;
        case kShowInFolder:
            ShowInFolder(path.c_str());
            break;
        case kProperties:
            EditHomeItem(s, index);
            break;
        case kRemove: {
            std::set<UINT> ids;
            if (s->homeSelection.count(index)) {
                for (int selected : s->homeSelection) {
                    if (selected >= 0 && selected < (int)s->home.size())
                        ids.insert(s->home[selected].item.id);
                }
            } else {
                ids.insert(item.id);
            }
            RemoveHomeItems(ids);
            break;
        }
    }
}

std::wstring ShelfPathAt(int index) {
    auto shelf = GetShelf();
    return index >= 0 && index < (int)shelf.size() ? shelf[index]
                                                   : std::wstring();
}

PCWSTR SplitTooltip(WindowState* s);

std::wstring TooltipText(WindowState* s, Hit const& hit) {
    switch (hit.kind) {
        case kHitToggle:
            return s->collapsed ? L"Expand sidebar (Ctrl+B)"
                                : L"Collapse sidebar (Ctrl+B)";
        case kHitNav:
            return hit.index >= 0 && hit.index < 4 ? kNavTooltips[hit.index]
                                                   : L"";
        case kHitGit:
            return L"Branch " + s->gitBranch + L" \u00B7 click to switch branches";
        case kHitViewMode:
            if (hit.index == 2)
                return SplitTooltip(s);
            return hit.index == 0 ? L"Details (Ctrl+Shift+6)"
                                  : L"Large icons (Ctrl+Shift+2)";
        case kHitFavorite:
            return hit.index < (int)s->favorites.size()
                       ? s->favorites[hit.index].name
                       : L"";
        case kHitHomeItem:
            if (hit.index < (int)s->home.size()) {
                auto const& item = s->home[hit.index].item;
                return item.args.empty() ? item.target
                                         : item.target + L" " + item.args;
            }
            return L"";
        case kHitHomeDrive:
            return hit.index < (int)s->drives.size()
                       ? s->drives[hit.index].parsing
                       : L"";
        case kHitHomeGroup:
            return L"Grouping";
        case kHitShelfClear:
            return L"Clear shelf";
        default:
            break;
    }
    if (!s->collapsed)
        return L"";
    switch (hit.kind) {
        case kHitHome:
            return L"Home";
        case kHitDrive:
            return hit.index < (int)s->drives.size()
                       ? s->drives[hit.index].name
                       : L"";
        case kHitShelfHeader:
            return L"Shelf";
        case kHitSettings:
            return L"Settings";
        default:
            return L"";
    }
}

// The tooltip has a single tool which is moved to the hovered item, so that
// each item gets its own delay.
void UpdateTooltipRect(WindowState* s) {
    if (!s->tooltip)
        return;
    SendMessageW(s->tooltip, TTM_POP, 0, 0);
    TTTOOLINFOW info{sizeof(info)};
    info.hwnd = s->overlay;
    info.uId = 1;
    if (s->hover >= 0 && s->hover < (int)s->hits.size()) {
        auto const& r = s->hits[s->hover].rect;
        info.rect = {Scale(s, (int)r.left), Scale(s, (int)r.top),
                     Scale(s, (int)std::ceil(r.right)),
                     Scale(s, (int)std::ceil(r.bottom))};
    }
    SendMessageW(s->tooltip, TTM_NEWTOOLRECTW, 0, (LPARAM)&info);
}

void CreateTooltip(WindowState* s) {
    s->tooltip = CreateWindowExW(
        WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr,
        WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, CW_USEDEFAULT, CW_USEDEFAULT,
        CW_USEDEFAULT, CW_USEDEFAULT, s->overlay, nullptr,
        GetCurrentModuleHandle(), nullptr);
    if (!s->tooltip)
        return;
    if (g_darkMode)
        SetWindowTheme(s->tooltip, L"DarkMode_Explorer", nullptr);
    TTTOOLINFOW info{sizeof(info)};
    info.uFlags = TTF_SUBCLASS;
    info.hwnd = s->overlay;
    info.uId = 1;
    info.lpszText = LPSTR_TEXTCALLBACKW;
    SendMessageW(s->tooltip, TTM_ADDTOOLW, 0, (LPARAM)&info);
}

////////////////////////////////////////////////////////////////////////////////
// XAML part of the sidebar

enum XamlCommand {
    kCmdHome,
    kCmdBack,
    kCmdForward,
    kCmdUp,
    kCmdRefresh,
    kCmdToggle,
    kCmdSplit,
};

void RunXamlCommand(HWND hWnd, int command) {
    if (g_unloading)
        return;
    WindowState* s = FindWindowState(hWnd);
    if (!s)
        return;
    switch (command) {
        case kCmdHome:
            OpenHome(s);
            break;
        case kCmdToggle:
            ToggleSidebar(s);
            break;
        case kCmdSplit:
            // Not from within the click: it adds a tab to the tab row.
            if (s->overlay)
                PostMessageW(s->overlay, kMsgSplitToggle, 0, 0);
            break;
        default:
            RunNavCommand(s, command - kCmdBack);
            break;
    }
}

COLORREF NeutralColor() {
    return g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
}

muxm::SolidColorBrush XamlBrush(COLORREF color, float alpha) {
    return muxm::SolidColorBrush(
        XamlColor(color, static_cast<BYTE>(std::lround(alpha * 255))));
}

muxm::SolidColorBrush TintBrush() {
    BackdropTintColor tint = BackdropTint();
    return XamlBrush(tint.color, tint.alpha);
}

muxc::Button MakeXamlButton(WindowState* s,
                            int command,
                            double width,
                            double height,
                            PCWSTR tooltip) {
    muxc::Button button;
    if (width > 0)
        button.Width(width);
    button.Height(height);
    button.Padding(mux::Thickness{0, 0, 0, 0});
    button.CornerRadius(mux::CornerRadius{6, 6, 6, 6});
    button.BorderThickness(mux::Thickness{0, 0, 0, 0});
    auto transparent = XamlBrush(RGB(0, 0, 0), 0);
    auto resources = button.Resources();
    for (PCWSTR key : {L"ButtonBackground", L"ButtonBackgroundDisabled",
                       L"ButtonBorderBrush", L"ButtonBorderBrushPointerOver",
                       L"ButtonBorderBrushPressed",
                       L"ButtonBorderBrushDisabled"}) {
        resources.Insert(winrt::box_value(key), transparent);
    }
    if (tooltip)
        muxc::ToolTipService::SetToolTip(button, winrt::box_value(tooltip));
    HWND hWnd = s->hWnd;
    auto token = button.Click(
        [hWnd, command](wf::IInspectable const&, mux::RoutedEventArgs const&) {
            RunXamlCommand(hWnd, command);
        });
    s->xamlClicks.push_back({TryMakeWeak(button), token});
    return button;
}

muxc::FontIcon MakeGlyph(PCWSTR glyph, double size, muxm::Brush const& brush) {
    muxc::FontIcon icon;
    icon.Glyph(glyph);
    icon.FontSize(size);
    if (brush)
        icon.Foreground(brush);
    return icon;
}

// The sidebar button's glyph, like the sidebar window draws it.
mux::UIElement MakeToggleIcon(muxm::Brush const& brush) {
    return MakeGlyph(kToggleGlyph, kToggleGlyphSize, brush);
}

// A window outline split in two, for the split button.
mux::UIElement MakeSplitIcon(muxm::Brush const& brush) {
    muxc::Grid grid;
    grid.Width(kToggleIconW + 2);
    grid.Height(kToggleIconH);
    muxc::Border frame;
    frame.BorderThickness(mux::Thickness{1, 1, 1, 1});
    frame.CornerRadius(mux::CornerRadius{kToggleIconRadius, kToggleIconRadius,
                                         kToggleIconRadius,
                                         kToggleIconRadius});
    frame.BorderBrush(brush);
    muxc::Border line;
    line.Width(1);
    line.HorizontalAlignment(mux::HorizontalAlignment::Center);
    line.Margin(mux::Thickness{0, 1, 0, 1});
    line.Background(brush);
    grid.Children().Append(frame);
    grid.Children().Append(line);
    return grid;
}

PCWSTR SplitTooltip(WindowState* s) {
    return s->split && s->splitOn ? L"Close split view"
                                  : L"Split into two panes";
}

// The split button's background: lighter while split, and while the mouse
// is over it (set from the message hook, see HandleSplitButtonInput).
void UpdateSplitButtonVisual(WindowState* s) {
    int state = (s->split && s->splitOn ? 1 : 0) | (s->splitHover ? 2 : 0);
    if (state == s->splitButtonState)
        return;
    try {
        if (auto object = s->splitButton.get()) {
            if (auto button = object.try_as<muxc::Button>()) {
                float alpha = (state & 1 ? (g_darkMode ? 0.09f : 0.07f) : 0) +
                              (state & 2 ? (g_darkMode ? 0.06f : 0.05f) : 0);
                if (alpha > 0)
                    button.Background(XamlBrush(NeutralColor(), alpha));
                else
                    button.ClearValue(muxc::Control::BackgroundProperty());
                muxc::ToolTipService::SetToolTip(
                    button, winrt::box_value(SplitTooltip(s)));
            }
        }
    } catch (...) {
    }
    s->splitButtonState = state;
}

void SetSplitButtonHover(WindowState* s, bool hover) {
    if (s->splitHover == hover)
        return;
    s->splitHover = hover;
    UpdateSplitButtonVisual(s);
}

PCWSTR ToggleTooltip(WindowState* s) {
    return s->collapsed ? L"Expand sidebar (Ctrl+B)"
                        : L"Collapse sidebar (Ctrl+B)";
}

mux::UIElement BuildZoneContent(WindowState* s,
                                double width,
                                double height,
                                bool toggleInZone,
                                bool favHeader,
                                bool tint) {
    auto text = XamlBrush(NeutralColor(), g_darkMode ? 0.92f : 0.9f);
    auto secondary = XamlBrush(NeutralColor(), 0.6f);
    auto separator = XamlBrush(NeutralColor(), g_darkMode ? 0.09f : 0.1f);
    auto homeColor = XamlBrush(RGB(0xF7, 0x89, 0x4A), 1);

    muxc::Grid root;
    root.Width(width);
    root.Height(height);
    // A background makes the whole area take the input.
    root.Background(tint ? TintBrush() : XamlBrush(RGB(0, 0, 0), 0));

    muxc::StackPanel stack;
    if (s->collapsed) {
        stack.HorizontalAlignment(mux::HorizontalAlignment::Center);
        stack.Margin(mux::Thickness{0, 6, 0, 0});
        if (toggleInZone) {
            auto toggle =
                MakeXamlButton(s, kCmdToggle, 36, 36, ToggleTooltip(s));
            toggle.Content(MakeToggleIcon(
                XamlBrush(NeutralColor(), ToggleIconAlpha())));
            toggle.Margin(mux::Thickness{0, 0, 0, 4});
            stack.Children().Append(toggle);
        }
        auto home = MakeXamlButton(s, kCmdHome, 36, 36, L"Home");
        home.Content(MakeGlyph(L"\uE80F", 16, homeColor));
        stack.Children().Append(home);
        s->xamlHome = TryMakeWeak(home);
        muxc::Border line;
        line.Height(1);
        line.Width(24);
        line.Margin(mux::Thickness{0, 6, 0, 6});
        line.Background(separator);
        stack.Children().Append(line);
    } else {
        stack.Margin(mux::Thickness{8, 6, 8, 0});

        muxc::Grid row;
        row.Height(34);
        muxc::ColumnDefinition fill;
        fill.Width(mux::GridLengthHelper::FromValueAndType(
            1, mux::GridUnitType::Star));
        muxc::ColumnDefinition nav;
        nav.Width(mux::GridLengthHelper::Auto());
        muxc::ColumnDefinition toggleColumn;
        toggleColumn.Width(mux::GridLengthHelper::Auto());
        row.ColumnDefinitions().Append(fill);
        row.ColumnDefinitions().Append(nav);
        row.ColumnDefinitions().Append(toggleColumn);

        auto home = MakeXamlButton(s, kCmdHome, 0, 34, nullptr);
        home.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
        home.HorizontalContentAlignment(mux::HorizontalAlignment::Left);
        home.Padding(mux::Thickness{4, 0, 8, 0});
        muxc::StackPanel homeContent;
        homeContent.Orientation(muxc::Orientation::Horizontal);
        auto homeIcon = MakeGlyph(L"\uE80F", 16, homeColor);
        homeIcon.Width(24);
        homeContent.Children().Append(homeIcon);
        muxc::TextBlock homeText;
        homeText.Text(L"Home");
        homeText.FontSize(13);
        homeText.Margin(mux::Thickness{8, 0, 0, 0});
        homeText.VerticalAlignment(mux::VerticalAlignment::Center);
        homeText.TextTrimming(mux::TextTrimming::CharacterEllipsis);
        homeText.Foreground(text);
        homeContent.Children().Append(homeText);
        home.Content(homeContent);
        muxc::Grid::SetColumn(home, 0);
        row.Children().Append(home);
        s->xamlHome = TryMakeWeak(home);

        if (NavButtonsInSidebar(s)) {
            muxc::StackPanel navPanel;
            navPanel.Orientation(muxc::Orientation::Horizontal);
            navPanel.Margin(mux::Thickness{4, 0, 0, 0});
            for (int i = 0; i < 4; i++) {
                auto button = MakeXamlButton(s, kCmdBack + i, 28, 34,
                                             kNavTooltips[i]);
                // No explicit color, so that it dims when disabled.
                button.Content(MakeGlyph(kNavGlyphs[i], 14, nullptr));
                button.IsEnabled(s->navEnabled[i]);
                s->xamlNav[i] = TryMakeWeak(button);
                navPanel.Children().Append(button);
            }
            muxc::Grid::SetColumn(navPanel, 1);
            row.Children().Append(navPanel);
        }

        if (toggleInZone) {
            auto toggle =
                MakeXamlButton(s, kCmdToggle, 34, 34, ToggleTooltip(s));
            toggle.Content(MakeToggleIcon(
                XamlBrush(NeutralColor(), ToggleIconAlpha())));
            toggle.Margin(mux::Thickness{4, 0, 0, 0});
            muxc::Grid::SetColumn(toggle, 2);
            row.Children().Append(toggle);
        }
        stack.Children().Append(row);

        muxc::Border line;
        line.Height(1);
        line.Margin(mux::Thickness{6, 6, 6, 6});
        line.Background(separator);
        stack.Children().Append(line);

        // The label sits at the bottom of the area, right above the items.
        if (favHeader) {
            muxc::StackPanel header;
            header.Orientation(muxc::Orientation::Horizontal);
            header.Height(30);
            header.VerticalAlignment(mux::VerticalAlignment::Bottom);
            header.Margin(mux::Thickness{8, 0, 8, 0});
            auto pin = MakeGlyph(L"\uE718", 14, secondary);
            pin.Width(24);
            pin.Margin(mux::Thickness{4, 0, 0, 0});
            header.Children().Append(pin);
            muxc::TextBlock title;
            title.Text(L"Favorites");
            title.FontSize(13);
            title.FontWeight(winrt::Microsoft::UI::Text::FontWeights::SemiBold());
            title.Margin(mux::Thickness{8, 0, 0, 0});
            title.VerticalAlignment(mux::VerticalAlignment::Center);
            title.Foreground(text);
            header.Children().Append(title);
            root.Children().Append(header);
        }
    }
    root.Children().Append(stack);
    return root;
}

void RevokeXamlClicks(WindowState* s) {
    for (auto& [weak, token] : s->xamlClicks) {
        try {
            if (auto object = weak.get()) {
                if (auto button = object.try_as<muxc::Button>())
                    button.Click(token);
            }
        } catch (...) {
        }
    }
    s->xamlClicks.clear();
    s->xamlHome = nullptr;
    for (auto& button : s->xamlNav)
        button = nullptr;
}

// The top of the sidebar lies over File Explorer's XAML island, which takes
// the mouse input there. A transparent XAML element covers that area and
// hands its pointer input to the sidebar window, which draws everything.
enum class ZoneInput { Move, Press, Release, Leave, Wheel };

void ForwardZoneInput(HWND hWnd,
                      mux::UIElement const& root,
                      mux::Input::PointerRoutedEventArgs const& e,
                      ZoneInput kind,
                      bool homeHeader) {
    if (g_unloading)
        return;
    WindowState* s = FindWindowState(hWnd);
    if (!s || !s->overlay)
        return;
    auto point = e.GetCurrentPoint(root);
    auto position = point.Position();
    auto properties = point.Properties();
    double scale = root.XamlRoot() ? root.XamlRoot().RasterizationScale() : 1;
    POINT origin{0, s->zoneTop};
    if (homeHeader) {
        RECT area = HomeHeaderRect(s);
        origin = {area.left, area.top};
    }
    POINT client{origin.x + static_cast<LONG>(std::lround(position.X * scale)),
                 origin.y + static_cast<LONG>(std::lround(position.Y * scale))};

    WPARAM keys = 0;
    if (properties.IsLeftButtonPressed())
        keys |= MK_LBUTTON;
    if (GetKeyState(VK_CONTROL) & 0x8000)
        keys |= MK_CONTROL;
    if (GetKeyState(VK_SHIFT) & 0x8000)
        keys |= MK_SHIFT;

    UINT message = 0;
    WPARAM wParam = keys;
    LPARAM lParam = MAKELPARAM(client.x, client.y);
    using winrt::Microsoft::UI::Input::PointerUpdateKind;
    switch (kind) {
        case ZoneInput::Move:
            message = WM_MOUSEMOVE;
            break;
        case ZoneInput::Press:
            if (properties.IsLeftButtonPressed()) {
                message = WM_LBUTTONDOWN;
                root.CapturePointer(e.Pointer());
            }
            break;
        case ZoneInput::Release:
            switch (properties.PointerUpdateKind()) {
                case PointerUpdateKind::LeftButtonReleased:
                    message = WM_LBUTTONUP;
                    break;
                case PointerUpdateKind::RightButtonReleased:
                    message = WM_RBUTTONUP;
                    break;
                case PointerUpdateKind::MiddleButtonReleased:
                    message = WM_MBUTTONUP;
                    break;
                default:
                    break;
            }
            root.ReleasePointerCapture(e.Pointer());
            break;
        case ZoneInput::Leave:
            message = WM_MOUSELEAVE;
            break;
        case ZoneInput::Wheel: {
            POINT screen = client;
            ClientToScreen(s->hWnd, &screen);
            message = WM_MOUSEWHEEL;
            wParam = MAKEWPARAM(keys, properties.MouseWheelDelta());
            lParam = MAKELPARAM(screen.x, screen.y);
            break;
        }
    }
    if (!message)
        return;
    e.Handled(true);
    t_forwardingInput = true;
    SendMessageW(s->overlay, message, wParam, lParam);
    t_forwardingInput = false;
}

mux::UIElement BuildZoneCatcher(WindowState* s,
                                double width,
                                double height,
                                bool homeHeader = false) {
    muxc::Grid root;
    root.Width(width);
    root.Height(height);
    // A background makes the whole area take the input.
    root.Background(XamlBrush(RGB(0, 0, 0), 0));

    HWND hWnd = s->hWnd;
    auto weak = winrt::make_weak(root);
    auto handler = [hWnd, weak, homeHeader](ZoneInput kind) {
        return [hWnd, weak, kind, homeHeader](
                   wf::IInspectable const&,
                   mux::Input::PointerRoutedEventArgs const& e) {
            if (auto element = weak.get())
                ForwardZoneInput(hWnd, element, e, kind, homeHeader);
        };
    };
    auto moved = root.PointerMoved(handler(ZoneInput::Move));
    auto pressed = root.PointerPressed(handler(ZoneInput::Press));
    auto released = root.PointerReleased(handler(ZoneInput::Release));
    auto exited = root.PointerExited(handler(ZoneInput::Leave));
    auto wheel = root.PointerWheelChanged(handler(ZoneInput::Wheel));
    s->xamlRevokers.push_back([weak, moved, pressed, released, exited, wheel]() {
        if (auto element = weak.get()) {
            element.PointerMoved(moved);
            element.PointerPressed(pressed);
            element.PointerReleased(released);
            element.PointerExited(exited);
            element.PointerWheelChanged(wheel);
        }
    });
    return root;
}

void ClosePopup(muxc::Primitives::Popup& popup) {
    if (!popup)
        return;
    try {
        popup.IsOpen(false);
        popup.Child(nullptr);
    } catch (...) {
    }
    popup = nullptr;
}

void TeardownCloneHeader(WindowState* s);

void TeardownXamlSidebar(WindowState* s) {
    RevokeXamlClicks(s);
    for (auto& revoke : s->xamlRevokers) {
        try {
            revoke();
        } catch (...) {
        }
    }
    s->xamlRevokers.clear();
    ClosePopup(s->zonePopup);
    ClosePopup(s->homeHeaderPopup);
    s->homeHeaderSize = {};
    ClosePopup(s->togglePopup);
    ClosePopup(s->rightPopup);
    ClosePopup(s->splitPopup);
    s->splitButton = nullptr;
    s->splitButtonState = -1;
    TeardownCloneHeader(s);
    s->xamlKey.clear();
    s->xamlZone = false;
    s->xamlFavHeader = false;
    s->xamlToggle = false;
}

muxc::Primitives::Popup EnsurePopup(muxc::Primitives::Popup& popup,
                                    mux::XamlRoot const& xamlRoot) {
    if (!popup) {
        popup = muxc::Primitives::Popup();
        popup.XamlRoot(xamlRoot);
        popup.IsLightDismissEnabled(false);
    }
    return popup;
}

////////////////////////////////////////////////////////////////////////////////
// Split view: the other pane's address row
//
// File Explorer has one address bar and command bar per window, on the active
// tab. The other pane gets an address row of the mod's own, built from WinUI
// controls: back, forward, up, refresh, a breadcrumb (click its empty part to
// type a path) and a search box. They work on that pane's tab directly.

enum CloneCommand {
    kCloneBack,
    kCloneForward,
    kCloneUp,
    kCloneRefresh,
    kCloneCrumb,
    kCloneNavigate,
    kCloneSearch,
};

void FreeClonePidls(WindowState* s) {
    for (PIDLIST_ABSOLUTE pidl : s->cloneCrumbPidls)
        ILFree(pidl);
    s->cloneCrumbPidls.clear();
}

void TeardownCloneHeader(WindowState* s) {
    ClosePopup(s->clonePopup);
    s->cloneKey.clear();
    s->cloneRoot = nullptr;
    s->cloneCrumbs = nullptr;
    s->clonePathBorder = nullptr;
    s->clonePathBox = nullptr;
    s->cloneSearch = nullptr;
    s->cloneUp = nullptr;
    s->clonePane = nullptr;
    s->cloneParsing.clear();
    s->cloneEditing = false;
    FreeClonePidls(s);
    s->cloneShown = false;
}

std::wstring PidlName(PCIDLIST_ABSOLUTE pidl, SIGDN kind) {
    std::wstring result;
    PWSTR name = nullptr;
    if (pidl && SUCCEEDED(SHGetNameFromIDList(pidl, kind, &name))) {
        result = name;
        CoTaskMemFree(name);
    }
    return result;
}

void PostCloneCommand(HWND hWnd, CloneCommand command, LPARAM lParam) {
    WindowState* s = FindWindowState(hWnd);
    if (!s || !s->overlay ||
        !PostMessageW(s->overlay, kMsgCloneCommand, command, lParam)) {
        if (command == kCloneNavigate || command == kCloneSearch)
            delete reinterpret_cast<std::wstring*>(lParam);
    }
}

// Shows the pane's folder in the breadcrumb (takes the pidl).
void SetCloneFolder(WindowState* s, PIDLIST_ABSOLUTE pidl) {
    std::wstring parsing = PidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
    if (parsing == s->cloneParsing && !s->cloneCrumbPidls.empty()) {
        ILFree(pidl);
        return;
    }
    s->cloneParsing = parsing;
    FreeClonePidls(s);

    // The folder and its parents, outermost first, without the desktop.
    std::vector<PIDLIST_ABSOLUTE> chain;
    if (pidl) {
        PIDLIST_ABSOLUTE current = ILClone(pidl);
        while (current && !ILIsEmpty(current)) {
            chain.push_back(ILClone(current));
            if (!ILRemoveLastID(current))
                break;
        }
        ILFree(current);
        std::reverse(chain.begin(), chain.end());
        ILFree(pidl);
    }

    auto items = winrt::single_threaded_observable_vector<wf::IInspectable>();
    for (PIDLIST_ABSOLUTE item : chain)
        items.Append(winrt::box_value(PidlName(item, SIGDN_NORMALDISPLAY)));
    std::wstring last =
        chain.empty() ? L"" : PidlName(chain.back(), SIGDN_NORMALDISPLAY);
    bool canGoUp = !chain.empty();
    s->cloneCrumbPidls = std::move(chain);

    try {
        if (auto object = s->cloneCrumbs.get()) {
            if (auto bar = object.try_as<muxc::BreadcrumbBar>())
                bar.ItemsSource(items);
        }
        if (auto object = s->cloneUp.get()) {
            if (auto control = object.try_as<muxc::Control>())
                control.IsEnabled(canGoUp);
        }
        if (auto object = s->cloneSearch.get()) {
            if (auto box = object.try_as<muxc::TextBox>())
                box.PlaceholderText(last.empty() ? L"Search" : L"Search " + last);
        }
    } catch (...) {
    }
}

void UpdateCloneFolder(WindowState* s) {
    if (!s->cloneShown || !s->clonePane || s->cloneEditing ||
        !IsWindow(s->clonePane)) {
        return;
    }
    SetCloneFolder(s, GetTabFolder(s->clonePane));
}

std::wstring PercentEncode(std::wstring const& text) {
    std::wstring result;
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                                   nullptr, 0, nullptr, nullptr);
    std::string utf8(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), utf8.data(),
                        size, nullptr, nullptr);
    for (unsigned char c : utf8) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            result += static_cast<WCHAR>(c);
        } else {
            WCHAR hex[4];
            swprintf_s(hex, ARRAYSIZE(hex), L"%%%02X", c);
            result += hex;
        }
    }
    return result;
}

void RunCloneCommand(WindowState* s, int command, LPARAM lParam) {
    std::unique_ptr<std::wstring> text;
    if (command == kCloneNavigate || command == kCloneSearch)
        text.reset(reinterpret_cast<std::wstring*>(lParam));
    if (g_unloading || !s->clonePane || !IsWindow(s->clonePane))
        return;
    auto* browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(s->clonePane, kMsgGetShellBrowser, 0, 0));
    if (!browser)
        return;

    PIDLIST_ABSOLUTE target = nullptr;
    switch (command) {
        case kCloneBack:
            browser->BrowseObject(nullptr, SBSP_NAVIGATEBACK | SBSP_SAMEBROWSER);
            break;
        case kCloneForward:
            browser->BrowseObject(nullptr,
                                  SBSP_NAVIGATEFORWARD | SBSP_SAMEBROWSER);
            break;
        case kCloneUp:
            browser->BrowseObject(nullptr, SBSP_PARENT | SBSP_SAMEBROWSER);
            break;
        case kCloneRefresh: {
            winrt::com_ptr<IShellView> view;
            if (SUCCEEDED(browser->QueryActiveShellView(view.put())) && view)
                view->Refresh();
            break;
        }
        case kCloneCrumb:
            if (lParam >= 0 && lParam < (LPARAM)s->cloneCrumbPidls.size()) {
                browser->BrowseObject(s->cloneCrumbPidls[lParam],
                                      SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
            }
            break;
        case kCloneNavigate: {
            std::wstring path = ExpandEnv(Trimmed(*text));
            if (path.empty())
                break;
            if (SUCCEEDED(SHParseDisplayName(path.c_str(), nullptr, &target, 0,
                                             nullptr))) {
                browser->BrowseObject(target, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
            } else {
                MessageBeep(MB_ICONWARNING);
            }
            break;
        }
        case kCloneSearch: {
            std::wstring query = Trimmed(*text);
            if (query.empty() || s->cloneParsing.empty())
                break;
            std::wstring url = L"search-ms:displayname=" +
                               PercentEncode(L"Search Results") +
                               L"&crumb=System.Generic.String%3A" +
                               PercentEncode(query) + L"&crumb=location:" +
                               PercentEncode(s->cloneParsing);
            if (SUCCEEDED(SHParseDisplayName(url.c_str(), nullptr, &target, 0,
                                             nullptr))) {
                browser->BrowseObject(target, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
            }
            break;
        }
    }
    if (target)
        ILFree(target);
}

muxc::Button MakeCloneButton(HWND hWnd,
                             PCWSTR glyph,
                             PCWSTR tooltip,
                             CloneCommand command,
                             double height,
                             double width,
                             double glyphSize) {
    muxc::Button button;
    button.Width(width);
    button.Height(height);
    button.Padding(mux::Thickness{0, 0, 0, 0});
    button.CornerRadius(mux::CornerRadius{6, 6, 6, 6});
    button.BorderThickness(mux::Thickness{0, 0, 0, 0});
    auto transparent = XamlBrush(RGB(0, 0, 0), 0);
    auto resources = button.Resources();
    for (PCWSTR key : {L"ButtonBackground", L"ButtonBackgroundDisabled",
                       L"ButtonBorderBrush", L"ButtonBorderBrushPointerOver",
                       L"ButtonBorderBrushPressed",
                       L"ButtonBorderBrushDisabled"}) {
        resources.Insert(winrt::box_value(key), transparent);
    }
    button.Content(MakeGlyph(glyph, glyphSize, nullptr));
    muxc::ToolTipService::SetToolTip(button, winrt::box_value(tooltip));
    button.Click([hWnd, command](wf::IInspectable const&,
                                 mux::RoutedEventArgs const&) {
        PostCloneCommand(hWnd, command, 0);
    });
    return button;
}

void SetCloneEditing(HWND hWnd, bool editing) {
    WindowState* s = FindWindowState(hWnd);
    if (!s || s->cloneEditing == editing)
        return;
    try {
        auto crumbsObject = s->cloneCrumbs.get();
        auto boxObject = s->clonePathBox.get();
        auto crumbs = crumbsObject ? crumbsObject.try_as<mux::UIElement>()
                                   : nullptr;
        auto box = boxObject ? boxObject.try_as<muxc::TextBox>() : nullptr;
        if (!crumbs || !box)
            return;
        s->cloneEditing = editing;
        crumbs.Visibility(editing ? mux::Visibility::Collapsed
                                  : mux::Visibility::Visible);
        box.Visibility(editing ? mux::Visibility::Visible
                               : mux::Visibility::Collapsed);
        if (editing) {
            std::wstring text =
                s->cloneCrumbPidls.empty()
                    ? s->cloneParsing
                    : PidlName(s->cloneCrumbPidls.back(),
                               SIGDN_DESKTOPABSOLUTEEDITING);
            box.Text(text);
            box.Focus(mux::FocusState::Programmatic);
            box.SelectAll();
        } else {
            // The folder may have changed meanwhile.
            s->cloneParsing.clear();
            UpdateCloneFolder(s);
        }
    } catch (...) {
    }
}

// A text box without its own background and border, inside a rounded box
// like File Explorer's.
void MakeTextBoxFlat(muxc::TextBox const& box) {
    auto transparent = XamlBrush(RGB(0, 0, 0), 0);
    auto resources = box.Resources();
    for (PCWSTR key :
         {L"TextControlBackground", L"TextControlBackgroundPointerOver",
          L"TextControlBackgroundFocused", L"TextControlBorderBrush",
          L"TextControlBorderBrushPointerOver",
          L"TextControlBorderBrushFocused"}) {
        resources.Insert(winrt::box_value(key), transparent);
    }
    box.BorderThickness(mux::Thickness{0, 0, 0, 0});
    box.Background(transparent);
    box.MinHeight(0);
    box.VerticalAlignment(mux::VerticalAlignment::Center);
    box.VerticalContentAlignment(mux::VerticalAlignment::Center);
}

// Where File Explorer's own address row has its parts, in DIPs from its top
// left corner, so that the other pane's row matches it.
struct NavRowLayout {
    bool buttons = false;
    double buttonX[4] = {}, buttonY[4] = {}, buttonW[4] = {}, buttonH[4] = {};
    double glyphSize = 14;
    muxm::Brush iconBrush{nullptr};
    bool address = false;
    double addressX = 0, addressY = 0, addressH = 0;
    // From the address box's right edge to the row's right edge, without
    // the search box.
    double rightInset = 0;
    muxm::Brush addressBrush{nullptr};
    mux::CornerRadius addressRadius{6, 6, 6, 6};
    double width = 0, height = 0;
};

muxc::FontIcon FindFontIcon(mux::DependencyObject const& root) {
    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (auto icon = child.try_as<muxc::FontIcon>())
            return icon;
        if (auto icon = FindFontIcon(child))
            return icon;
    }
    return nullptr;
}

NavRowLayout MeasureNavRow(WindowState* s) {
    NavRowLayout layout;
    try {
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!navBar)
            return layout;
        layout.width = navBar.ActualWidth();
        layout.height = navBar.ActualHeight();
        auto offsetOf = [&navBar](mux::UIElement const& element) {
            return element.TransformToVisual(navBar).TransformPoint({0, 0});
        };

        // Back, forward, up, refresh: the first four visible buttons of the
        // row, from the left (none when they're in the sidebar).
        std::vector<std::pair<double, mux::FrameworkElement>> found;
        std::function<void(mux::DependencyObject const&, int)> collect =
            [&](mux::DependencyObject const& node, int depth) {
                if (auto element = node.try_as<mux::UIElement>()) {
                    if (element.Visibility() != mux::Visibility::Visible)
                        return;
                }
                if (node.try_as<muxc::Primitives::ButtonBase>()) {
                    auto button = node.as<mux::FrameworkElement>();
                    if (button.ActualWidth() > 0 && button.ActualHeight() > 0)
                        found.push_back({offsetOf(button).X, button});
                    return;
                }
                if (depth > 12)
                    return;
                int n = muxm::VisualTreeHelper::GetChildrenCount(node);
                for (int i = 0; i < n; i++)
                    collect(muxm::VisualTreeHelper::GetChild(node, i), depth + 1);
            };
        collect(navBar, 0);
        std::sort(found.begin(), found.end(),
                  [](auto const& x, auto const& y) { return x.first < y.first; });
        double buttonsRight = 0;
        layout.buttons = found.size() >= 4;
        for (int i = 0; layout.buttons && i < 4; i++) {
            auto const& button = found[i].second;
            auto point = offsetOf(button);
            layout.buttonX[i] = point.X;
            layout.buttonY[i] = point.Y;
            layout.buttonW[i] = button.ActualWidth();
            layout.buttonH[i] = button.ActualHeight();
            buttonsRight = std::max(buttonsRight, point.X + button.ActualWidth());
        }
        // A gap between two buttons means they're not next to each other:
        // the first four buttons aren't the navigation buttons.
        if (layout.buttons && layout.buttonX[3] - layout.buttonX[0] >
                                  4 * (layout.buttonW[0] + 40)) {
            layout.buttons = false;
            buttonsRight = 0;
        }
        if (layout.buttons) {
            // The icon: its glyph size, and the button's color.
            auto button = found[2].second;
            std::function<bool(mux::DependencyObject const&, int)> findIcon =
                [&](mux::DependencyObject const& node, int depth) {
                    if (auto icon = node.try_as<muxc::FontIcon>()) {
                        layout.glyphSize = icon.FontSize();
                        return true;
                    }
                    if (auto icon = node.try_as<muxc::IconElement>()) {
                        auto element = icon.as<mux::FrameworkElement>();
                        if (element.ActualWidth() > 0) {
                            layout.glyphSize = element.ActualWidth();
                            return true;
                        }
                    }
                    if (depth > 8)
                        return false;
                    int n = muxm::VisualTreeHelper::GetChildrenCount(node);
                    for (int i = 0; i < n; i++) {
                        if (findIcon(muxm::VisualTreeHelper::GetChild(node, i),
                                     depth + 1)) {
                            return true;
                        }
                    }
                    return false;
                };
            findIcon(button, 0);
            if (auto control = button.try_as<muxc::Control>())
                layout.iconBrush = control.Foreground();
        }

        // The address box: the widest part of the row's grid; the search
        // box is the part furthest right.
        auto grid = FindByName(navBar, L"NavigationBarControlGrid");
        if (grid) {
            mux::FrameworkElement widest{nullptr};
            double widestWidth = 0;
            double rightmost = 0;
            int count = muxm::VisualTreeHelper::GetChildrenCount(grid);
            for (int i = 0; i < count; i++) {
                auto child = muxm::VisualTreeHelper::GetChild(grid, i)
                                 .try_as<mux::FrameworkElement>();
                if (!child || child.Visibility() != mux::Visibility::Visible ||
                    child.ActualWidth() <= 0) {
                    continue;
                }
                auto point = offsetOf(child);
                rightmost = std::max(rightmost, point.X + child.ActualWidth());
                if (child.ActualWidth() > widestWidth &&
                    point.X >= buttonsRight - 1) {
                    widest = child;
                    widestWidth = child.ActualWidth();
                }
            }
            if (widest) {
                auto point = offsetOf(widest);
                layout.address = true;
                layout.addressX = point.X;
                layout.addressY = point.Y;
                layout.addressH = widest.ActualHeight();
                layout.rightInset =
                    std::max(0.0, layout.width - rightmost);
                // Its look: the first control or border with a background.
                std::function<bool(mux::DependencyObject const&, int)> findLook =
                    [&](mux::DependencyObject const& node, int depth) {
                        if (auto control = node.try_as<muxc::Control>()) {
                            if (control.Background()) {
                                layout.addressBrush = control.Background();
                                layout.addressRadius = control.CornerRadius();
                                return true;
                            }
                        } else if (auto border = node.try_as<muxc::Border>()) {
                            if (border.Background()) {
                                layout.addressBrush = border.Background();
                                layout.addressRadius = border.CornerRadius();
                                return true;
                            }
                        } else if (auto panel = node.try_as<muxc::Grid>()) {
                            if (panel.Background()) {
                                layout.addressBrush = panel.Background();
                                layout.addressRadius = panel.CornerRadius();
                                return true;
                            }
                        }
                        if (depth > 4)
                            return false;
                        int n = muxm::VisualTreeHelper::GetChildrenCount(node);
                        for (int i = 0; i < n; i++) {
                            if (findLook(
                                    muxm::VisualTreeHelper::GetChild(node, i),
                                    depth + 1)) {
                                return true;
                            }
                        }
                        return false;
                    };
                findLook(widest, 0);
            }
        }
    } catch (...) {
        Wh_Log(L"Split view: measuring the address row failed: %08X",
               winrt::to_hresult().value);
    }
    WCHAR note[256];
    swprintf_s(note, ARRAYSIZE(note),
               L"split row: buttons=%d x0=%.1f w=%.1f h=%.1f gap=%.1f "
               L"glyph=%.1f address=%d x=%.1f h=%.1f inset=%.1f row=%.1fx%.1f",
               layout.buttons, layout.buttonX[0], layout.buttonW[0],
               layout.buttonH[0], layout.buttonX[1] - layout.buttonX[0],
               layout.glyphSize, layout.address, layout.addressX,
               layout.addressH, layout.rightInset, layout.width, layout.height);
    Diag::Note(note);
    Wh_Log(L"%s", note);
    return layout;
}

mux::UIElement BuildCloneHeader(WindowState* s,
                                double width,
                                NavRowLayout const& layout) {
    HWND hWnd = s->hWnd;
    double height = layout.height;
    muxc::Canvas root;
    root.Width(width);
    root.Height(height);
    root.RequestedTheme(g_darkMode ? mux::ElementTheme::Dark
                                   : mux::ElementTheme::Light);

    struct ButtonInfo {
        PCWSTR glyph;
        PCWSTR tooltip;
        CloneCommand command;
    } buttons[] = {
        {L"\uE72B", L"Back", kCloneBack},
        {L"\uE72A", L"Forward", kCloneForward},
        {L"\uE74A", L"Up", kCloneUp},
        {L"\uE72C", L"Refresh", kCloneRefresh},
    };
    double x = 4;
    double buttonsRight = 0;
    for (int i = 0; i < 4; i++) {
        double w = layout.buttons ? layout.buttonW[i] : 44;
        double h = layout.buttons ? layout.buttonH[i]
                                  : std::min(height - 8, 36.0);
        double left = layout.buttons ? layout.buttonX[i] : x;
        double top = layout.buttons ? layout.buttonY[i] : (height - h) / 2;
        auto button = MakeCloneButton(hWnd, buttons[i].glyph,
                                      buttons[i].tooltip, buttons[i].command,
                                      h, w, layout.glyphSize);
        if (layout.iconBrush)
            button.Foreground(layout.iconBrush);
        if (buttons[i].command == kCloneUp)
            s->cloneUp = TryMakeWeak(button);
        muxc::Canvas::SetLeft(button, left);
        muxc::Canvas::SetTop(button, top);
        root.Children().Append(button);
        x = left + w + 4;
        buttonsRight = left + w;
    }

    // The path: a breadcrumb, or a text box while typing a path. It reaches
    // to where the search box ends in File Explorer's row.
    double addressLeft = layout.address ? layout.addressX : buttonsRight + 8;
    double addressH = layout.address ? layout.addressH
                                     : std::min(height - 8, 36.0);
    double addressTop = layout.address ? layout.addressY
                                       : (height - addressH) / 2;
    double addressW = std::max(
        40.0, width - (layout.address ? layout.rightInset : 8) - addressLeft);
    muxc::Border pathBorder;
    pathBorder.Width(addressW);
    pathBorder.Height(addressH);
    pathBorder.CornerRadius(layout.addressRadius);
    pathBorder.Background(layout.addressBrush
                              ? layout.addressBrush
                              : XamlBrush(NeutralColor(),
                                          g_darkMode ? 0.06f : 0.045f));
    muxc::Canvas::SetLeft(pathBorder, addressLeft);
    muxc::Canvas::SetTop(pathBorder, addressTop);
    muxc::Grid pathGrid;
    {
        muxc::ColumnDefinition iconColumn;
        iconColumn.Width(mux::GridLengthHelper::Auto());
        muxc::ColumnDefinition restColumn;
        restColumn.Width(
            mux::GridLengthHelper::FromValueAndType(1, mux::GridUnitType::Star));
        pathGrid.ColumnDefinitions().Append(iconColumn);
        pathGrid.ColumnDefinitions().Append(restColumn);
    }
    auto pcIcon = MakeGlyph(L"\uE7F4", layout.glyphSize, nullptr);
    pcIcon.Margin(mux::Thickness{14, 0, 4, 0});
    pcIcon.VerticalAlignment(mux::VerticalAlignment::Center);
    pathGrid.Children().Append(pcIcon);
    muxc::BreadcrumbBar crumbs;
    crumbs.VerticalAlignment(mux::VerticalAlignment::Center);
    crumbs.Margin(mux::Thickness{8, 0, 10, 0});
    muxc::Grid::SetColumn(crumbs, 1);
    crumbs.ItemClicked(
        [hWnd](muxc::BreadcrumbBar const&,
               muxc::BreadcrumbBarItemClickedEventArgs const& args) {
            PostCloneCommand(hWnd, kCloneCrumb, args.Index());
        });
    muxc::TextBox pathBox;
    MakeTextBoxFlat(pathBox);
    pathBox.Visibility(mux::Visibility::Collapsed);
    pathBox.Margin(mux::Thickness{2, 0, 6, 0});
    muxc::Grid::SetColumn(pathBox, 1);
    pathBox.KeyDown([hWnd](wf::IInspectable const& sender,
                           mux::Input::KeyRoutedEventArgs const& e) {
        auto key = e.Key();
        if (key == winrt::Windows::System::VirtualKey::Enter) {
            e.Handled(true);
            auto box = sender.try_as<muxc::TextBox>();
            if (box) {
                PostCloneCommand(
                    hWnd, kCloneNavigate,
                    (LPARAM) new std::wstring(box.Text().c_str()));
            }
            SetCloneEditing(hWnd, false);
        } else if (key == winrt::Windows::System::VirtualKey::Escape) {
            e.Handled(true);
            SetCloneEditing(hWnd, false);
        }
    });
    pathBox.LostFocus([hWnd](wf::IInspectable const&,
                             mux::RoutedEventArgs const&) {
        SetCloneEditing(hWnd, false);
    });
    pathGrid.Children().Append(crumbs);
    pathGrid.Children().Append(pathBox);
    pathBorder.Child(pathGrid);
    // A click on the empty part (the breadcrumb's items take their own).
    pathBorder.PointerPressed(
        [hWnd](wf::IInspectable const&,
               mux::Input::PointerRoutedEventArgs const& e) {
            WindowState* s = FindWindowState(hWnd);
            if (s && !s->cloneEditing) {
                e.Handled(true);
                SetCloneEditing(hWnd, true);
            }
        });
    root.Children().Append(pathBorder);

    s->cloneRoot = TryMakeWeak(root);
    s->clonePathBorder = TryMakeWeak(pathBorder);
    s->cloneCrumbs = TryMakeWeak(crumbs);
    s->clonePathBox = TryMakeWeak(pathBox);
    s->cloneSearch = nullptr;
    s->cloneRightInset = layout.address ? layout.rightInset : 8;
    s->cloneAddressLeft = addressLeft;
    return root;
}

void UpdateCloneHeader(WindowState* s,
                       mux::XamlRoot const& xamlRoot,
                       RECT islandRect,
                       double scale) {
    auto dip = [scale](int px) { return px / scale; };
    HWND other = s->splitOn ? s->panes[1 - s->activePane] : nullptr;
    RECT navRect;
    RECT active = s->splitOn ? s->paneRect[s->activePane] : RECT{};
    RECT pane = s->splitOn ? s->paneRect[1 - s->activePane] : RECT{};
    // Lined up with the real address row, the same distance from the pane's
    // edges.
    int left = 0;
    int width = 0;
    if (other && MeasureXamlElement(s, s->navBar, &navRect)) {
        left = pane.left + std::max<LONG>(navRect.left - active.left, 0);
        width = pane.right - std::max<LONG>(active.right - navRect.right, 0) -
                left;
    }
    if (!other || width < Scale(s, 200) || navRect.bottom <= navRect.top) {
        if (s->clonePopup)
            TeardownCloneHeader(s);
        return;
    }

    auto popup = EnsurePopup(s->clonePopup, xamlRoot);
    WCHAR key[64];
    swprintf_s(key, ARRAYSIZE(key), L"%p|%d|%d", other,
               (int)dip(navRect.bottom - navRect.top),
               g_darkMode.load() ? 1 : 0);
    if (s->cloneKey != key || !popup.Child()) {
        NavRowLayout layout = MeasureNavRow(s);
        if (layout.height <= 0)
            return;
        s->cloneKey = key;
        s->cloneEditing = false;
        popup.Child(BuildCloneHeader(s, dip(width), layout));
        s->clonePane = other;
        s->cloneParsing.clear();
        FreeClonePidls(s);
        s->cloneShown = true;
        UpdateCloneFolder(s);
    } else {
        // Only the width changes, with the panes.
        try {
            if (auto object = s->cloneRoot.get())
                object.as<mux::FrameworkElement>().Width(dip(width));
            if (auto object = s->clonePathBorder.get()) {
                object.as<mux::FrameworkElement>().Width(
                    std::max(40.0, dip(width) - s->cloneRightInset -
                                       s->cloneAddressLeft));
            }
        } catch (...) {
        }
    }
    popup.HorizontalOffset(dip(left - islandRect.left));
    popup.VerticalOffset(dip(navRect.top - islandRect.top));
    if (!popup.IsOpen())
        popup.IsOpen(true);
}

void UpdateXamlSidebar(WindowState* s) {
    if (!s->headerApplied || g_unloading) {
        if (s->zonePopup || s->togglePopup || s->rightPopup ||
            s->splitPopup || s->clonePopup)
            TeardownXamlSidebar(s);
        return;
    }

    try {
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto xamlRoot = navBar ? navBar.XamlRoot() : nullptr;
        HWND island = FindIsland(s->hWnd);
        if (!xamlRoot || !island) {
            TeardownXamlSidebar(s);
            return;
        }
        double scale = xamlRoot.RasterizationScale();
        RECT islandRect = GetChildRectInParent(island);
        auto dip = [scale](int px) { return px / scale; };

        bool toggleInZone = IsRectEmpty(&s->toggleRect);
        double zoneHeight = dip(s->tabTop - s->zoneTop);
        double needed = s->collapsed ? 6 + (toggleInZone ? 40 : 0) + 36 + 13
                                     : 6 + 34 + 13;
        bool zone = s->zoneTop < s->tabTop && zoneHeight >= 1 && needed > 0;
        bool favHeader = zone && !s->collapsed && g_settings.showFavorites &&
                         g_settings.showFavoritesLabel &&
                         zoneHeight >= needed + 30;
        bool toggle = !IsRectEmpty(&s->toggleRect);
        // Where only the tab row has the tint, the parts of the sidebar and
        // the gap right of the panel over the island get it from here.
        BackdropTintColor tintColor = BackdropTint();
        bool tint = s->tabRowTinted && tintColor.alpha > 0;

        WCHAR key[160];
        swprintf_s(key, ARRAYSIZE(key), L"%d%d%d%d%d%d%d|%d|%d|%d|%d|%06X",
                   zone, favHeader, toggle, toggleInZone, s->collapsed,
                   NavButtonsInSidebar(s), g_darkMode.load(),
                   (int)dip(s->asideW), (int)zoneHeight,
                   (int)dip(s->clientW - s->panelRight),
                   (int)std::lround(tintColor.alpha * 100),
                   (UINT)tintColor.color);
        bool rebuild = s->xamlKey != key;
        if (rebuild) {
            RevokeXamlClicks(s);
            for (auto& revoke : s->xamlRevokers) {
                try {
                    revoke();
                } catch (...) {
                }
            }
            s->xamlRevokers.clear();
            s->xamlKey = key;
        }

        // The top of the sidebar.
        if (zone) {
            auto popup = EnsurePopup(s->zonePopup, xamlRoot);
            if (rebuild || !popup.Child()) {
                popup.Child(
                    BuildZoneCatcher(s, dip(s->asideW), zoneHeight));
            }
            popup.HorizontalOffset(dip(0 - islandRect.left));
            popup.VerticalOffset(dip(s->zoneTop - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
        } else {
            ClosePopup(s->zonePopup);
        }

        // The top of the Home page, over the hidden header.
        RECT homeHeader = HomeHeaderRect(s);
        if (!IsRectEmpty(&homeHeader)) {
            SIZE size{homeHeader.right - homeHeader.left,
                      homeHeader.bottom - homeHeader.top};
            auto popup = EnsurePopup(s->homeHeaderPopup, xamlRoot);
            if (rebuild || !popup.Child() || size.cx != s->homeHeaderSize.cx ||
                size.cy != s->homeHeaderSize.cy) {
                popup.Child(BuildZoneCatcher(s, dip(size.cx), dip(size.cy),
                                             true));
                s->homeHeaderSize = size;
            }
            popup.HorizontalOffset(dip(homeHeader.left - islandRect.left));
            popup.VerticalOffset(dip(homeHeader.top - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
        } else {
            ClosePopup(s->homeHeaderPopup);
            s->homeHeaderSize = {};
        }

        // The tint right of the panel, over the island.
        double rightWidth = dip(s->clientW - s->panelRight);
        if (false && zone && tint && rightWidth > 0) {
            auto popup = EnsurePopup(s->rightPopup, xamlRoot);
            if (rebuild || !popup.Child()) {
                muxc::Border border;
                border.Width(rightWidth);
                border.Height(zoneHeight);
                border.Background(TintBrush());
                border.IsHitTestVisible(false);
                popup.Child(border);
            }
            popup.HorizontalOffset(dip(s->panelRight - islandRect.left));
            popup.VerticalOffset(dip(s->zoneTop - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
        } else {
            ClosePopup(s->rightPopup);
        }

        // The sidebar button in the tab row.
        if (toggle) {
            auto popup = EnsurePopup(s->togglePopup, xamlRoot);
            if (rebuild || !popup.Child()) {
                double size = dip(s->toggleRect.right - s->toggleRect.left);
                auto button =
                    MakeXamlButton(s, kCmdToggle, size, size, ToggleTooltip(s));
                button.Content(MakeToggleIcon(
                    XamlBrush(NeutralColor(), ToggleIconAlpha())));
                popup.Child(button);
            }
            popup.HorizontalOffset(dip(s->toggleRect.left - islandRect.left));
            popup.VerticalOffset(dip(s->toggleRect.top - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
        } else {
            ClosePopup(s->togglePopup);
        }

        // The split button left of the caption buttons.
        if (!IsRectEmpty(&s->splitRect)) {
            auto popup = EnsurePopup(s->splitPopup, xamlRoot);
            if (rebuild || !popup.Child()) {
                double size = dip(s->splitRect.right - s->splitRect.left);
                auto button = MakeXamlButton(s, kCmdSplit, size, size,
                                             SplitTooltip(s));
                button.Content(MakeSplitIcon(
                    XamlBrush(NeutralColor(), ToggleIconAlpha())));
                popup.Child(button);
                s->splitButton = TryMakeWeak(button);
                s->splitButtonState = -1;
            }
            popup.HorizontalOffset(dip(s->splitRect.left - islandRect.left));
            popup.VerticalOffset(dip(s->splitRect.top - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
            UpdateSplitButtonVisual(s);
        } else {
            ClosePopup(s->splitPopup);
            s->splitButton = nullptr;
            s->splitButtonState = -1;
        }

        UpdateCloneHeader(s, xamlRoot, islandRect, scale);

        s->xamlZone = false;
        s->xamlFavHeader = false;
        s->xamlToggle = toggle;

        // State.
        if (auto home = s->xamlHome.get()) {
            if (auto control = home.try_as<muxc::Control>()) {
                if (s->homeOpen) {
                    control.Background(
                        XamlBrush(NeutralColor(), g_darkMode ? 0.075f : 0.06f));
                } else {
                    control.ClearValue(muxc::Control::BackgroundProperty());
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            if (auto nav = s->xamlNav[i].get()) {
                if (auto control = nav.try_as<muxc::Control>()) {
                    if (control.IsEnabled() != s->navEnabled[i])
                        control.IsEnabled(s->navEnabled[i]);
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
        TeardownXamlSidebar(s);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Custom context menu (Alt+right-click)

// What the menu works on: the current folder and the selection.
struct MenuContext {
    std::wstring folder;  // File system path; empty for virtual folders.
    std::vector<std::wstring> selected;
    int files = 0;
    int folders = 0;
    winrt::com_ptr<IShellView> view;
    winrt::com_ptr<IFolderView2> folderView;
    winrt::com_ptr<IShellItemArray> selection;
};

std::wstring GetShellItemPath(IShellItem* item) {
    std::wstring result;
    PWSTR name = nullptr;
    if ((SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &name)) ||
         SUCCEEDED(item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,
                                        &name))) &&
        name) {
        result = name;
        CoTaskMemFree(name);
    }
    return result;
}

void GetMenuContext(WindowState* s, MenuContext& c) {
    auto browser = GetShellBrowser(s);
    if (!browser ||
        FAILED(browser->QueryActiveShellView(c.view.put())) || !c.view) {
        return;
    }
    c.folderView = c.view.try_as<IFolderView2>();
    if (!c.folderView)
        return;

    winrt::com_ptr<IPersistFolder2> folder;
    if (SUCCEEDED(c.folderView->GetFolder(IID_PPV_ARGS(folder.put())))) {
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (SUCCEEDED(folder->GetCurFolder(&pidl)) && pidl) {
            c.folder = GetPidlName(pidl, SIGDN_FILESYSPATH);
            ILFree(pidl);
        }
    }

    int selected = 0;
    c.folderView->ItemCount(SVGIO_SELECTION, &selected);
    if (selected <= 0 ||
        FAILED(c.folderView->GetSelection(FALSE, c.selection.put())) ||
        !c.selection) {
        c.selection = nullptr;
        return;
    }
    DWORD count = 0;
    c.selection->GetCount(&count);
    for (DWORD i = 0; i < count && i < 10000; i++) {
        winrt::com_ptr<IShellItem> item;
        if (FAILED(c.selection->GetItemAt(i, item.put())) || !item)
            continue;
        std::wstring path = GetShellItemPath(item.get());
        if (path.empty())
            continue;
        SFGAOF attributes = 0;
        // Zip files are folders and streams; they count as files here.
        if (SUCCEEDED(item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM,
                                          &attributes)) &&
            (attributes & SFGAO_FOLDER) && !(attributes & SFGAO_STREAM)) {
            c.folders++;
        } else {
            c.files++;
        }
        c.selected.push_back(std::move(path));
    }
}

bool IsItemShown(CustomMenuItem const& item, MenuContext const& c) {
    bool any = !c.selected.empty();
    switch (item.showFor) {
        case MenuShowFor::Always:
            return true;
        case MenuShowFor::Selection:
            return any;
        case MenuShowFor::NoSelection:
            return !any;
        case MenuShowFor::Files:
            return any && c.folders == 0;
        case MenuShowFor::Folders:
            return any && c.files == 0;
    }
    return true;
}

// A path in quotes. A trailing backslash ("C:\") would escape the closing
// quote for most programs, so it's doubled.
std::wstring QuotePath(std::wstring const& path) {
    std::wstring result = L"\"" + path;
    if (!path.empty() && path.back() == L'\\')
        result += L'\\';
    return result + L"\"";
}

std::wstring ExpandMenuText(std::wstring const& text, MenuContext const& c) {
    std::wstring source = text;
    if (source.find(L'%') != std::wstring::npos) {
        // Environment variables first, so that a path from the placeholders
        // isn't expanded again.
        DWORD size = ExpandEnvironmentStringsW(text.c_str(), nullptr, 0);
        if (size) {
            std::wstring expanded(size, L'\0');
            if (ExpandEnvironmentStringsW(text.c_str(), expanded.data(),
                                          size)) {
                expanded.resize(wcslen(expanded.c_str()));
                source = std::move(expanded);
            }
        }
    }

    std::wstring first = c.selected.empty() ? L"" : c.selected[0];
    std::wstring result;
    size_t i = 0;
    while (i < source.size()) {
        size_t end = source[i] == L'%' ? source.find(L'%', i + 1)
                                        : std::wstring::npos;
        if (end == std::wstring::npos) {
            result += source[i++];
            continue;
        }
        std::wstring key = source.substr(i + 1, end - i - 1);
        std::wstring value;
        bool known = true;
        bool path = true;
        if (_wcsicmp(key.c_str(), L"folder") == 0) {
            value = c.folder;
        } else if (_wcsicmp(key.c_str(), L"first") == 0) {
            value = first;
        } else if (_wcsicmp(key.c_str(), L"path") == 0) {
            value = first.empty() ? c.folder : first;
        } else if (_wcsicmp(key.c_str(), L"name") == 0) {
            value = first.empty() ? L"" : PathFindFileNameW(first.c_str());
            path = false;
        } else if (_wcsicmp(key.c_str(), L"selected") == 0) {
            for (auto const& item : c.selected) {
                if (!value.empty())
                    value += L' ';
                value += QuotePath(item);
            }
            path = false;
        } else if (_wcsicmp(key.c_str(), L"count") == 0) {
            value = std::to_wstring(c.selected.size());
            path = false;
        } else {
            known = false;
        }
        if (!known) {
            // Not a placeholder: keep the % and go on after it.
            result += source[i++];
            continue;
        }
        result += value;
        // "%folder%" in quotes: see QuotePath.
        if (path && !value.empty() && value.back() == L'\\' &&
            end + 1 < source.size() && source[end + 1] == L'"') {
            result += L'\\';
        }
        i = end + 1;
    }
    return result;
}

// Programs and shell items are started off the window's thread: a UAC prompt
// or a slow network path would otherwise freeze the window.
struct ShellExecuteJob {
    std::wstring file;
    std::wstring parameters;
    std::wstring directory;
    std::wstring verb;
    HWND owner;
};

DWORD WINAPI ShellExecuteThread(LPVOID param) {
    auto* job = static_cast<ShellExecuteJob*>(param);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED |
                                             COINIT_DISABLE_OLE1DDE);
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask = SEE_MASK_NOASYNC;
    info.hwnd = job->owner;
    info.lpVerb = job->verb.empty() ? nullptr : job->verb.c_str();
    info.lpFile = job->file.c_str();
    info.lpParameters =
        job->parameters.empty() ? nullptr : job->parameters.c_str();
    info.lpDirectory =
        job->directory.empty() ? nullptr : job->directory.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Wh_Log(L"Starting %s failed: %u", job->file.c_str(), GetLastError());
    }
    if (SUCCEEDED(hr))
        CoUninitialize();
    delete job;
    g_workerCount--;
    return 0;
}

void StartShellExecute(ShellExecuteJob job) {
    if (job.file.empty() || g_unloading)
        return;
    auto* param = new ShellExecuteJob(std::move(job));
    g_workerCount++;
    HANDLE thread =
        CreateThread(nullptr, 0, ShellExecuteThread, param, 0, nullptr);
    if (!thread) {
        g_workerCount--;
        delete param;
        return;
    }
    CloseHandle(thread);
}

void CopyTextToClipboard(HWND owner, std::wstring const& text) {
    if (!OpenClipboard(owner))
        return;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(WCHAR);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (memory) {
        if (void* data = GlobalLock(memory)) {
            memcpy(data, text.c_str(), bytes);
            GlobalUnlock(memory);
            if (!SetClipboardData(CF_UNICODETEXT, memory))
                GlobalFree(memory);
        } else {
            GlobalFree(memory);
        }
    }
    CloseClipboard();
}

// Selects the new item once the view lists it and starts renaming it.
bool TryEditNewItem(WindowState* s) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return false;
    auto folderView = view.try_as<IFolderView2>();
    if (!folderView)
        return false;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(s->editPath.c_str(), nullptr, &pidl, 0,
                                  nullptr)) ||
        !pidl) {
        return false;
    }
    PCUITEMID_CHILD child = ILFindLastID(pidl);
    bool done = false;
    view->SelectItem(child, SVSI_SELECT | SVSI_DESELECTOTHERS |
                                SVSI_ENSUREVISIBLE | SVSI_FOCUSED);
    winrt::com_ptr<IShellItemArray> selection;
    int selected = 0;
    folderView->ItemCount(SVGIO_SELECTION, &selected);
    if (selected == 1 &&
        SUCCEEDED(folderView->GetSelection(FALSE, selection.put())) &&
        selection) {
        winrt::com_ptr<IShellItem> item;
        if (SUCCEEDED(selection->GetItemAt(0, item.put())) && item &&
            _wcsicmp(GetShellItemPath(item.get()).c_str(),
                     s->editPath.c_str()) == 0) {
            view->SelectItem(child, SVSI_EDIT);
            done = true;
        }
    }
    ILFree(pidl);
    return done;
}

void OnEditNewItemTimer(WindowState* s) {
    if (s->editPath.empty() || TryEditNewItem(s) || ++s->editTries > 30) {
        KillTimer(s->overlay, kTimerEditNewItem);
        s->editPath.clear();
    }
}

void CreateNewItem(WindowState* s, MenuContext const& c, bool folder) {
    if (c.folder.empty()) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    std::wstring base = c.folder;
    if (base.back() != L'\\')
        base += L'\\';
    base += folder ? L"New folder" : L"New Text Document";
    PCWSTR extension = folder ? L"" : L".txt";
    for (int n = 1; n < 1000; n++) {
        std::wstring path = base;
        if (n > 1)
            path += L" (" + std::to_wstring(n) + L")";
        path += extension;
        bool created = false;
        if (folder) {
            created = CreateDirectoryW(path.c_str(), nullptr);
        } else {
            HANDLE file =
                CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                            CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file != INVALID_HANDLE_VALUE) {
                CloseHandle(file);
                created = true;
            }
        }
        if (created) {
            SHChangeNotify(folder ? SHCNE_MKDIR : SHCNE_CREATE,
                           SHCNF_PATHW | SHCNF_FLUSHNOWAIT, path.c_str(),
                           nullptr);
            s->editPath = path;
            s->editTries = 0;
            SetTimer(s->overlay, kTimerEditNewItem, 100, nullptr);
            return;
        }
        DWORD error = GetLastError();
        if (error != ERROR_ALREADY_EXISTS && error != ERROR_FILE_EXISTS) {
            Wh_Log(L"Creating %s failed: %u", path.c_str(), error);
            MessageBeep(MB_ICONWARNING);
            return;
        }
    }
}

bool IsShowingHidden() {
    SHELLSTATEW state{};
    SHGetSetSettings(&state, SSF_SHOWALLOBJECTS, FALSE);
    return state.fShowAllObjects;
}

bool IsShowingExtensions() {
    SHELLSTATEW state{};
    SHGetSetSettings(&state, SSF_SHOWEXTENSIONS, FALSE);
    return state.fShowExtensions;
}

void ToggleShellState(DWORD mask) {
    SHELLSTATEW state{};
    SHGetSetSettings(&state, mask, FALSE);
    if (mask == SSF_SHOWALLOBJECTS)
        state.fShowAllObjects = !state.fShowAllObjects;
    else
        state.fShowExtensions = !state.fShowExtensions;
    SHGetSetSettings(&state, mask, TRUE);
}

void ShowProperties(WindowState* s, MenuContext const& c) {
    if (c.selection) {
        winrt::com_ptr<IDataObject> data;
        if (SUCCEEDED(c.selection->BindToHandler(nullptr, BHID_DataObject,
                                                 IID_PPV_ARGS(data.put()))) &&
            data) {
            SHMultiFileProperties(data.get(), 0);
        }
        return;
    }
    if (!c.folder.empty())
        SHObjectProperties(s->hWnd, SHOP_FILEPATH, c.folder.c_str(), nullptr);
}

void RunMenuItem(WindowState* s,
                 CustomMenuItem const& item,
                 MenuContext const& c) {
    switch (item.action) {
        case MenuAction::Run: {
            ShellExecuteJob job;
            job.file = ExpandMenuText(item.command, c);
            job.parameters = ExpandMenuText(item.arguments, c);
            job.directory = c.folder;
            job.verb = item.admin ? L"runas" : L"";
            job.owner = s->hWnd;
            StartShellExecute(std::move(job));
            break;
        }
        case MenuAction::Open: {
            std::wstring target = ExpandMenuText(item.command, c);
            if (target.empty())
                break;
            DWORD attributes = GetFileAttributesW(target.c_str());
            bool folder = attributes != INVALID_FILE_ATTRIBUTES &&
                          (attributes & FILE_ATTRIBUTE_DIRECTORY);
            if (folder || _wcsnicmp(target.c_str(), L"shell:", 6) == 0 ||
                _wcsnicmp(target.c_str(), L"::", 2) == 0) {
                NavigateParsingName(s, target.c_str(), false);
                break;
            }
            ShellExecuteJob job;
            job.file = target;
            job.directory = c.folder;
            job.owner = s->hWnd;
            StartShellExecute(std::move(job));
            break;
        }
        case MenuAction::CopyPath:
        case MenuAction::CopyName: {
            std::vector<std::wstring> paths = c.selected;
            if (paths.empty() && !c.folder.empty())
                paths.push_back(c.folder);
            std::wstring text;
            for (auto const& path : paths) {
                if (!text.empty())
                    text += L"\r\n";
                text += item.action == MenuAction::CopyPath
                            ? path
                            : std::wstring(PathFindFileNameW(path.c_str()));
            }
            if (!text.empty())
                CopyTextToClipboard(s->hWnd, text);
            break;
        }
        case MenuAction::NewFolder:
        case MenuAction::NewTextFile:
            CreateNewItem(s, c, item.action == MenuAction::NewFolder);
            break;
        case MenuAction::ToggleHidden:
        case MenuAction::ToggleExtensions:
            ToggleShellState(item.action == MenuAction::ToggleHidden
                                 ? SSF_SHOWALLOBJECTS
                                 : SSF_SHOWEXTENSIONS);
            if (c.view)
                c.view->Refresh();
            break;
        case MenuAction::Refresh:
            if (c.view)
                c.view->Refresh();
            break;
        case MenuAction::Properties:
            ShowProperties(s, c);
            break;
        case MenuAction::Separator:
            break;
    }
}

// A 32 bpp bitmap with alpha, as menus want for hbmpItem.
HBITMAP IconToMenuBitmap(HICON icon, int size) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc)
        return nullptr;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bitmap) {
        HGDIOBJ old = SelectObject(dc, bitmap);
        DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
        SelectObject(dc, old);
    }
    DeleteDC(dc);
    return bitmap;
}

HICON FileIcon(PCWSTR path, DWORD attributes, bool useAttributes) {
    SHFILEINFOW info{};
    UINT flags = SHGFI_ICON | SHGFI_SMALLICON;
    if (useAttributes)
        flags |= SHGFI_USEFILEATTRIBUTES;
    if (!SHGetFileInfoW(path, attributes, &info, sizeof(info), flags))
        return nullptr;
    return info.hIcon;
}

HICON StockIcon(SHSTOCKICONID id) {
    SHSTOCKICONINFO info{sizeof(info)};
    if (FAILED(SHGetStockIconInfo(id, SHGSI_ICON | SHGSI_SMALLICON, &info)))
        return nullptr;
    return info.hIcon;
}

// The icon of a shell item from its parsing name, for example
// "shell:AppsFolder\Microsoft.WindowsTerminal_8wekyb3d8bbwe!App".
HICON ShellItemIcon(PCWSTR parsingName) {
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(parsingName, nullptr, &pidl, 0, nullptr)) ||
        !pidl) {
        return nullptr;
    }
    SHFILEINFOW info{};
    SHGetFileInfoW(reinterpret_cast<PCWSTR>(pidl), 0, &info, sizeof(info),
                   SHGFI_PIDL | SHGFI_ICON | SHGFI_SMALLICON);
    CoTaskMemFree(pidl);
    return info.hIcon;
}

// wt.exe is an app execution alias, whose own icon is a generic one; the
// Windows Terminal app's icon is used instead.
HICON WindowsTerminalIcon() {
    for (PCWSTR app : {L"Microsoft.WindowsTerminal_8wekyb3d8bbwe!App",
                       L"Microsoft.WindowsTerminalPreview_8wekyb3d8bbwe!App"}) {
        std::wstring name = std::wstring(L"shell:AppsFolder\\") + app;
        if (HICON icon = ShellItemIcon(name.c_str()))
            return icon;
    }
    return nullptr;
}

HICON LoadMenuItemIcon(CustomMenuItem const& item,
                       MenuContext const& c,
                       int size) {
    if (_wcsicmp(item.icon.c_str(), L"none") == 0)
        return nullptr;

    if (_wcsnicmp(item.icon.c_str(), L"shell:", 6) == 0)
        return ShellItemIcon(ExpandMenuText(item.icon, c).c_str());

    if (!item.icon.empty()) {
        std::wstring file = ExpandMenuText(item.icon, c);
        int index = 0;
        size_t comma = file.rfind(L',');
        if (comma != std::wstring::npos) {
            wchar_t* end = nullptr;
            long value = wcstol(file.c_str() + comma + 1, &end, 10);
            if (end && *end == L'\0' && end != file.c_str() + comma + 1) {
                index = (int)value;
                file.resize(comma);
            }
        }
        while (!file.empty() && file.back() == L' ')
            file.pop_back();
        if (file.size() >= 2 && file.front() == L'"' && file.back() == L'"')
            file = file.substr(1, file.size() - 2);
        HICON icon = nullptr;
        if (SHDefExtractIconW(file.c_str(), index, 0, &icon, nullptr,
                              (UINT)size) != S_OK) {
            return nullptr;
        }
        return icon;
    }

    switch (item.action) {
        case MenuAction::Run:
        case MenuAction::Open: {
            std::wstring target = ExpandMenuText(item.command, c);
            if (target.size() >= 2 && target.front() == L'"' &&
                target.back() == L'"') {
                target = target.substr(1, target.size() - 2);
            }
            if (target.empty() || PathIsURLW(target.c_str()))
                return nullptr;
            PCWSTR fileName = PathFindFileNameW(target.c_str());
            if (_wcsicmp(fileName, L"wt.exe") == 0 ||
                _wcsicmp(fileName, L"wt") == 0) {
                if (HICON icon = WindowsTerminalIcon())
                    return icon;
            }
            if (PathIsRelativeW(target.c_str()) &&
                !wcschr(target.c_str(), L'\\') &&
                !wcschr(target.c_str(), L':')) {
                WCHAR found[MAX_PATH];
                if (SearchPathW(nullptr, target.c_str(), L".exe",
                                ARRAYSIZE(found), found, nullptr)) {
                    target = found;
                } else {
                    return nullptr;
                }
            }
            return FileIcon(target.c_str(), 0, false);
        }
        case MenuAction::NewFolder:
            return StockIcon(SIID_FOLDER);
        case MenuAction::NewTextFile:
            return FileIcon(L"x.txt", FILE_ATTRIBUTE_NORMAL, true);
        case MenuAction::Properties:
            return StockIcon(SIID_INFO);
        default:
            return nullptr;
    }
}

// Separators only between items: none first, last or twice in a row.
void NormalizeSeparators(HMENU menu) {
    bool previousSeparator = true;  // Drops leading ones.
    for (int i = 0; i < GetMenuItemCount(menu);) {
        MENUITEMINFOW info{sizeof(info)};
        info.fMask = MIIM_FTYPE;
        bool separator = GetMenuItemInfoW(menu, i, TRUE, &info) &&
                         (info.fType & MFT_SEPARATOR);
        if (separator && previousSeparator) {
            DeleteMenu(menu, i, MF_BYPOSITION);
            continue;
        }
        previousSeparator = separator;
        i++;
    }
    int count = GetMenuItemCount(menu);
    if (count > 0 && previousSeparator)
        DeleteMenu(menu, count - 1, MF_BYPOSITION);
}

// Alt is usually still held when the menu opens. Releasing it would close
// the menu right away, and afterwards make File Explorer show its access
// keys, so the Alt key messages are kept from both until it's released.
thread_local bool t_swallowAltUp;

bool IsAltKeyMessage(MSG const* msg) {
    return (msg->message == WM_KEYDOWN || msg->message == WM_KEYUP ||
            msg->message == WM_SYSKEYDOWN || msg->message == WM_SYSKEYUP) &&
           msg->wParam == VK_MENU;
}

// Keeps the held Alt key (and its release) from the menu's modal loop.
LRESULT CALLBACK AltHeldMsgFilterProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == MSGF_MENU) {
        auto* msg = reinterpret_cast<MSG*>(lParam);
        if (IsAltKeyMessage(msg)) {
            if (msg->message == WM_KEYUP || msg->message == WM_SYSKEYUP)
                t_swallowAltUp = false;
            return TRUE;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// For a menu opened with Ctrl+Alt+right-click, while Alt is still held.
UINT TrackMenuWithAltHeld(HMENU menu, POINT pt, HWND owner) {
    t_swallowAltUp = (GetKeyState(VK_MENU) & 0x8000) != 0;
    HHOOK filter = SetWindowsHookExW(WH_MSGFILTER, AltHeldMsgFilterProc,
                                     nullptr, GetCurrentThreadId());
    UINT command = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, owner, nullptr);
    if (filter)
        UnhookWindowsHookEx(filter);
    return command;
}

// A middle-click outside the open custom menu: the menu's modal loop ignores
// the middle button, so the menu stayed open. The click closes it instead,
// and is replayed after the menu is gone (see ShowCustomMenu) so that a
// middle-click on the file list opens the menu again there.
struct CustomMenuReclick {
    bool pending = false;
    POINT pt{};
};
thread_local CustomMenuReclick t_customMenuReclick;

bool IsMenuWindowAt(POINT pt) {
    HWND hWnd = WindowFromPoint(pt);
    return hWnd && IsWindowClass(hWnd, L"#32768");
}

// Called by the menu's modal loop for each message it handles; TRUE makes it
// skip the message.
LRESULT CALLBACK CustomMenuMsgFilterProc(int code,
                                         WPARAM wParam,
                                         LPARAM lParam) {
    if (code == MSGF_MENU) {
        auto* msg = reinterpret_cast<MSG*>(lParam);
        if (IsAltKeyMessage(msg)) {
            if (msg->message == WM_KEYUP || msg->message == WM_SYSKEYUP)
                t_swallowAltUp = false;
            return TRUE;
        }
        switch (msg->message) {
            case WM_MBUTTONDOWN:
            case WM_MBUTTONDBLCLK:
            case WM_NCMBUTTONDOWN:
            case WM_NCMBUTTONDBLCLK:
                if (!t_customMenuReclick.pending && !IsMenuWindowAt(msg->pt)) {
                    t_customMenuReclick = {true, msg->pt};
                    EndMenu();
                }
                return TRUE;
            case WM_MBUTTONUP:
            case WM_NCMBUTTONUP:
                // Its release is replayed with the press if it comes now.
                return TRUE;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

bool IsInShellView(HWND hWnd);

// Replays the middle-click that closed the custom menu on the file list under
// it, which arms and opens the menu there again. Elsewhere the click only
// closed the menu.
void ReplayCustomMenuReclick() {
    CustomMenuReclick reclick = t_customMenuReclick;
    t_customMenuReclick = {};
    if (!reclick.pending || g_unloading || !g_settings.customMenu ||
        !g_settings.customMenuMiddleClick) {
        return;
    }
    HWND target = WindowFromPoint(reclick.pt);
    if (!target ||
        GetWindowThreadProcessId(target, nullptr) != GetCurrentThreadId() ||
        !IsWindowClass(target, L"DirectUIHWND") || !IsInShellView(target)) {
        return;
    }
    POINT client = reclick.pt;
    ScreenToClient(target, &client);
    LPARAM pos = MAKELPARAM(client.x, client.y);
    PostMessageW(target, WM_MBUTTONDOWN, MK_MBUTTON, pos);
    // Released while the menu was still closing: that release was skipped.
    if (!(GetAsyncKeyState(VK_MBUTTON) & 0x8000))
        PostMessageW(target, WM_MBUTTONUP, 0, pos);
}

void ShowCustomMenu(WindowState* s, POINT pt) {
    std::vector<CustomMenuItem> items;
    {
        std::lock_guard<std::mutex> lock(g_customMenuMutex);
        items = g_customMenuItems;
    }

    MenuContext c;
    GetMenuContext(s, c);

    HMENU root = CreatePopupMenu();
    if (!root)
        return;
    // A submenu is placed where its first item is, and shows the icon of its
    // first item that has one.
    struct Submenu {
        std::wstring name;
        HMENU menu;
        bool hasIcon = false;
    };
    std::vector<Submenu> submenus;
    std::vector<HBITMAP> bitmaps;
    int iconSize = GetSystemMetricsForDpi(SM_CXSMICON, s->dpi);
    bool hidden = IsShowingHidden();
    bool extensions = IsShowingExtensions();

    for (size_t i = 0; i < items.size(); i++) {
        auto const& item = items[i];
        if (!IsItemShown(item, c))
            continue;

        HMENU menu = root;
        Submenu* parent = nullptr;
        if (!item.submenu.empty()) {
            menu = nullptr;
            for (auto& submenu : submenus) {
                if (submenu.name == item.submenu) {
                    menu = submenu.menu;
                    parent = &submenu;
                }
            }
            if (!menu) {
                menu = CreatePopupMenu();
                if (!menu)
                    continue;
                if (!AppendMenuW(root, MF_POPUP, (UINT_PTR)menu,
                                 item.submenu.c_str())) {
                    DestroyMenu(menu);
                    continue;
                }
                submenus.push_back({item.submenu, menu});
                parent = &submenus.back();
            }
        }

        if (item.action == MenuAction::Separator) {
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            continue;
        }

        MENUITEMINFOW info{sizeof(info)};
        info.fMask = MIIM_ID | MIIM_STRING | MIIM_STATE;
        info.wID = (UINT)(i + 1);
        std::wstring text = item.name.empty() ? L"(unnamed)" : item.name;
        info.dwTypeData = text.data();
        if ((item.action == MenuAction::ToggleHidden && hidden) ||
            (item.action == MenuAction::ToggleExtensions && extensions)) {
            info.fState |= MFS_CHECKED;
        }
        bool needsFolder = item.action == MenuAction::NewFolder ||
                           item.action == MenuAction::NewTextFile;
        if (needsFolder && c.folder.empty())
            info.fState |= MFS_DISABLED;
        if (HICON icon = LoadMenuItemIcon(item, c, iconSize)) {
            if (HBITMAP bitmap = IconToMenuBitmap(icon, iconSize)) {
                bitmaps.push_back(bitmap);
                info.fMask |= MIIM_BITMAP;
                info.hbmpItem = bitmap;
                if (parent && !parent->hasIcon) {
                    parent->hasIcon = true;
                    for (int j = GetMenuItemCount(root) - 1; j >= 0; j--) {
                        if (GetSubMenu(root, j) != parent->menu)
                            continue;
                        MENUITEMINFOW header{sizeof(header)};
                        header.fMask = MIIM_BITMAP;
                        header.hbmpItem = bitmap;
                        SetMenuItemInfoW(root, j, TRUE, &header);
                    }
                }
            }
            DestroyIcon(icon);
        }
        InsertMenuItemW(menu, GetMenuItemCount(menu), TRUE, &info);
    }

    // Submenus left with only separators are removed (DeleteMenu destroys
    // them).
    for (auto const& submenu : submenus) {
        NormalizeSeparators(submenu.menu);
        if (GetMenuItemCount(submenu.menu) > 0)
            continue;
        for (int i = GetMenuItemCount(root) - 1; i >= 0; i--) {
            if (GetSubMenu(root, i) == submenu.menu)
                DeleteMenu(root, i, MF_BYPOSITION);
        }
    }
    NormalizeSeparators(root);

    if (GetMenuItemCount(root) <= 0) {
        AppendMenuW(root, MF_STRING | MF_GRAYED, 0,
                    L"No items (add them in the mod's settings)");
    }

    t_customMenuReclick = {};
    HHOOK filter = SetWindowsHookExW(WH_MSGFILTER, CustomMenuMsgFilterProc,
                                     nullptr, GetCurrentThreadId());
    UINT command = TrackPopupMenuEx(root, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    if (filter)
        UnhookWindowsHookEx(filter);
    DestroyMenu(root);
    for (HBITMAP bitmap : bitmaps)
        DeleteObject(bitmap);

    if (t_customMenuReclick.pending) {
        // Closed by a middle-click outside it; no item was chosen.
        ReplayCustomMenuReclick();
        return;
    }

    if (command >= 1 && command <= items.size() && !g_unloading &&
        FindWindowState(s->hWnd) == s) {
        RunMenuItem(s, items[command - 1], c);
    }
}

// Ctrl+Alt+right-click: File Explorer's own menu for the selection (or the
// folder's background menu), from the view itself. Owned by the overlay,
// which doesn't look like a folder view, so that menu-replacing extensions
// (Nilesoft Shell) leave it alone. The overlay passes the owner-drawn items
// and submenus on to s->menu2/menu3.
void ShowWindowsContextMenu(WindowState* s, POINT pt) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) ||
        !view) {
        return;
    }
    int selected = 0;
    if (auto folderView = view.try_as<IFolderView2>())
        folderView->ItemCount(SVGIO_SELECTION, &selected);
    winrt::com_ptr<IContextMenu> menu;
    if (FAILED(view->GetItemObject(
            selected > 0 ? SVGIO_SELECTION : SVGIO_BACKGROUND,
            __uuidof(IContextMenu), menu.put_void())) ||
        !menu) {
        return;
    }
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    UINT flags = CMF_NORMAL | CMF_CANRENAME;
    if (GetKeyState(VK_SHIFT) & 0x8000)
        flags |= CMF_EXTENDEDVERBS;
    if (SUCCEEDED(menu->QueryContextMenu(popup, 0, 1, 0x7FFF, flags))) {
        s->menu2 = menu.try_as<IContextMenu2>();
        s->menu3 = menu.try_as<IContextMenu3>();
        UINT command = TrackMenuWithAltHeld(popup, pt, s->overlay);
        s->menu2 = nullptr;
        s->menu3 = nullptr;
        if (command && !g_unloading) {
            CMINVOKECOMMANDINFOEX info{sizeof(info)};
            info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
            if (GetKeyState(VK_CONTROL) & 0x8000)
                info.fMask |= CMIC_MASK_CONTROL_DOWN;
            if (GetKeyState(VK_SHIFT) & 0x8000)
                info.fMask |= CMIC_MASK_SHIFT_DOWN;
            info.hwnd = s->hWnd;
            info.lpVerb = MAKEINTRESOURCEA(command - 1);
            info.lpVerbW = MAKEINTRESOURCEW(command - 1);
            info.nShow = SW_SHOWNORMAL;
            info.ptInvoke = pt;
            menu->InvokeCommand(reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
        }
    }
    DestroyMenu(popup);
}

// Alt+right-click: the right button going down is passed on, so that the
// file list selects the clicked item like it does for a normal right-click.
// The file list's context menu comes from the WM_CONTEXTMENU that follows the
// button going up, which the subclass below takes instead.
constexpr UINT_PTR kCustomMenuSubclassId = 0x4E4C3143;  // "NL1C"

struct CustomMenuArm {
    HWND view = nullptr;
    HWND root = nullptr;
    POINT pt{};
    bool middle = false;  // Armed by a middle-click.
    bool windowsMenu = false;  // Ctrl+Alt: File Explorer's own menu.
};
thread_local CustomMenuArm t_customMenuArm;

LRESULT CALLBACK CustomMenuSubclassProc(HWND hWnd,
                                        UINT uMsg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT_PTR uIdSubclass,
                                        DWORD_PTR dwRefData);

void DisarmCustomMenu() {
    if (t_customMenuArm.view && IsWindow(t_customMenuArm.view)) {
        RemoveWindowSubclass(t_customMenuArm.view, CustomMenuSubclassProc,
                             kCustomMenuSubclassId);
    }
    t_customMenuArm = {};
}

void FireCustomMenu() {
    HWND root = t_customMenuArm.root;
    POINT pt = t_customMenuArm.pt;
    bool windowsMenu = t_customMenuArm.windowsMenu;
    DisarmCustomMenu();
    if (g_unloading)
        return;
    if (WindowState* s = FindWindowState(root)) {
        if (windowsMenu)
            ShowWindowsContextMenu(s, pt);
        else
            ShowCustomMenu(s, pt);
    }
}

LRESULT CALLBACK CustomMenuSubclassProc(HWND hWnd,
                                        UINT uMsg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT_PTR uIdSubclass,
                                        DWORD_PTR dwRefData) {
    switch (uMsg) {
        case WM_CONTEXTMENU:
            if (t_customMenuArm.view == hWnd) {
                FireCustomMenu();
                return 0;
            }
            break;

        case WM_RBUTTONUP: {
            LRESULT result =
                DefSubclassProc(hWnd, uMsg, wParam, lParam);
            // No WM_CONTEXTMENU came while the button went up.
            if (t_customMenuArm.view == hWnd) {
                Wh_Log(L"No WM_CONTEXTMENU after the right button went up");
                FireCustomMenu();
            }
            return result;
        }

        case WM_NCDESTROY:
            if (t_customMenuArm.view == hWnd)
                DisarmCustomMenu();
            else
                RemoveWindowSubclass(hWnd, CustomMenuSubclassProc,
                                     uIdSubclass);
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

bool IsInShellView(HWND hWnd) {
    for (HWND parent = GetParent(hWnd); parent; parent = GetParent(parent)) {
        if (IsWindowClass(parent, L"SHELLDLL_DefView"))
            return true;
    }
    return false;
}

// A middle-click is handed to the file list as a right-click, so that it
// selects the clicked item and sends the WM_CONTEXTMENU which the subclass
// takes, just like for Alt+right-click. The file list never sees the middle
// button, which would open a folder in a new tab.
void HandleCustomMenuInput(MSG* msg) {
    if (msg->message == WM_MBUTTONUP) {
        if (t_customMenuArm.middle && t_customMenuArm.view == msg->hwnd) {
            msg->message = WM_RBUTTONUP;
            msg->wParam &= ~(WPARAM)MK_MBUTTON;
        }
        return;
    }
    bool middle = msg->message == WM_MBUTTONDOWN ||
                  msg->message == WM_MBUTTONDBLCLK;
    bool right = msg->message == WM_RBUTTONDOWN ||
                 msg->message == WM_RBUTTONDBLCLK;
    if (!middle && !right)
        return;
    bool windowsMenu = right && g_settings.defaultMenuCtrlAlt &&
                       (GetKeyState(VK_MENU) & 0x8000) &&
                       (GetKeyState(VK_CONTROL) & 0x8000);
    if (!windowsMenu && !g_settings.customMenu)
        return;
    if (right && !(GetKeyState(VK_MENU) & 0x8000))
        return;
    if (middle && !g_settings.customMenuMiddleClick)
        return;
    if (!IsWindowClass(msg->hwnd, L"DirectUIHWND") || !IsInShellView(msg->hwnd))
        return;
    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    if (!root || !FindWindowState(root))
        return;

    DisarmCustomMenu();
    if (!SetWindowSubclass(msg->hwnd, CustomMenuSubclassProc,
                           kCustomMenuSubclassId, 0)) {
        return;
    }
    t_customMenuArm.view = msg->hwnd;
    t_customMenuArm.root = root;
    // From the message's own coordinates: msg->pt isn't the click point for
    // the replayed click (see ReplayCustomMenuReclick), which is posted.
    POINT pt{GET_X_LPARAM(msg->lParam), GET_Y_LPARAM(msg->lParam)};
    ClientToScreen(msg->hwnd, &pt);
    t_customMenuArm.pt = pt;
    t_customMenuArm.middle = middle;
    t_customMenuArm.windowsMenu = windowsMenu;
    if (middle) {
        msg->message = msg->message == WM_MBUTTONDBLCLK ? WM_RBUTTONDBLCLK
                                                        : WM_RBUTTONDOWN;
        msg->wParam = (msg->wParam & ~(WPARAM)MK_MBUTTON) | MK_RBUTTON;
    } else {
        t_swallowAltUp = true;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Keyboard shortcut (Ctrl+B)

LRESULT CALLBACK KeyboardHookProc(int code, WPARAM wParam, LPARAM lParam) {
    // Alt held for the custom context menu (see t_swallowAltUp): its
    // repeats and its release are discarded.
    if (code == HC_ACTION && t_swallowAltUp) {
        if (wParam == VK_MENU) {
            if (lParam & 0x80000000)
                t_swallowAltUp = false;
            return 1;
        }
        if (!(GetAsyncKeyState(VK_MENU) & 0x8000))
            t_swallowAltUp = false;
    }
    if (code == HC_ACTION && wParam == 'B' && !g_unloading &&
        !(lParam & 0x80000000) && (GetKeyState(VK_CONTROL) & 0x8000) &&
        !(GetKeyState(VK_SHIFT) & 0x8000) && !(GetKeyState(VK_MENU) & 0x8000)) {
        HWND focus = GetFocus();
        HWND root = focus ? GetAncestor(focus, GA_ROOT) : GetActiveWindow();
        if (WindowState* s = root ? FindWindowState(root) : nullptr) {
            if (!(lParam & 0x40000000))
                ToggleSidebar(s);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Mouse input over the XAML island

// The sidebar's top part and the sidebar button lie over File Explorer's XAML
// island. The island takes the mouse input there even though the sidebar
// window is on top of it, so the input is taken from the thread's message
// queue before it's dispatched and handed to the sidebar window instead.
bool InIslandZone(WindowState* s, POINT pt) {
    if (PtInRect(&s->toggleRect, pt))
        return true;
    return pt.y >= s->panelTop && pt.y < s->tabTop && pt.x >= 0 &&
           pt.x < s->asideW;
}

bool IsPointerMessage(UINT message) {
    return message == WM_POINTERUPDATE || message == WM_POINTERDOWN ||
           message == WM_POINTERUP || message == WM_POINTERWHEEL;
}

bool IsNonClientMouseMessage(UINT message) {
    return message == WM_NCMOUSEMOVE ||
           (message >= WM_NCLBUTTONDOWN && message <= WM_NCMBUTTONDBLCLK);
}

bool IsClientMouseMessage(UINT message) {
    return message == WM_MOUSEMOVE ||
           (message >= WM_LBUTTONDOWN && message <= WM_MBUTTONDBLCLK) ||
           message == WM_MOUSEWHEEL;
}

void RedirectIslandInput(MSG* msg) {
    UINT message = msg->message;
    bool pointer = IsPointerMessage(message);
    bool nonClient = IsNonClientMouseMessage(message);
    if (!pointer && !nonClient && !IsClientMouseMessage(message))
        return;
    if (!msg->hwnd)
        return;

    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->overlay || msg->hwnd == s->overlay)
        return;

    POINT screen;
    if (pointer || nonClient || message == WM_MOUSEWHEEL) {
        screen = {GET_X_LPARAM(msg->lParam), GET_Y_LPARAM(msg->lParam)};
    } else {
        screen = {GET_X_LPARAM(msg->lParam), GET_Y_LPARAM(msg->lParam)};
        ClientToScreen(msg->hwnd, &screen);
    }
    POINT client = screen;
    ScreenToClient(s->hWnd, &client);

    if (!InIslandZone(s, client)) {
        if (s->islandHover) {
            s->islandHover = false;
            SendMessageW(s->overlay, WM_MOUSELEAVE, 0, 0);
        }
        return;
    }

    UINT target = 0;
    if (pointer) {
        POINTER_INFO info{};
        POINTER_BUTTON_CHANGE_TYPE change = POINTER_CHANGE_NONE;
        if (message != WM_POINTERWHEEL &&
            GetPointerInfo(GET_POINTERID_WPARAM(msg->wParam), &info)) {
            change = info.ButtonChangeType;
        }
        switch (message) {
            case WM_POINTERWHEEL:
                target = WM_MOUSEWHEEL;
                break;
            default:
                switch (change) {
                    case POINTER_CHANGE_FIRSTBUTTON_DOWN:
                        target = WM_LBUTTONDOWN;
                        break;
                    case POINTER_CHANGE_FIRSTBUTTON_UP:
                        target = WM_LBUTTONUP;
                        break;
                    case POINTER_CHANGE_SECONDBUTTON_UP:
                        target = WM_RBUTTONUP;
                        break;
                    case POINTER_CHANGE_THIRDBUTTON_UP:
                        target = WM_MBUTTONUP;
                        break;
                    case POINTER_CHANGE_NONE:
                        target = WM_MOUSEMOVE;
                        break;
                    default:
                        // Other buttons going down are only swallowed.
                        target = WM_NULL;
                        break;
                }
                break;
        }
    } else {
        switch (message) {
            case WM_MOUSEMOVE:
            case WM_NCMOUSEMOVE:
                target = WM_MOUSEMOVE;
                break;
            case WM_LBUTTONDOWN:
            case WM_LBUTTONDBLCLK:
            case WM_NCLBUTTONDOWN:
            case WM_NCLBUTTONDBLCLK:
                target = WM_LBUTTONDOWN;
                break;
            case WM_LBUTTONUP:
            case WM_NCLBUTTONUP:
                target = WM_LBUTTONUP;
                break;
            case WM_RBUTTONUP:
            case WM_NCRBUTTONUP:
                target = WM_RBUTTONUP;
                break;
            case WM_MBUTTONUP:
            case WM_NCMBUTTONUP:
                target = WM_MBUTTONUP;
                break;
            case WM_MOUSEWHEEL:
                target = WM_MOUSEWHEEL;
                break;
            default:
                target = WM_NULL;
                break;
        }
    }

    WPARAM keys = 0;
    if (GetKeyState(VK_LBUTTON) & 0x8000)
        keys |= MK_LBUTTON;
    if (GetKeyState(VK_CONTROL) & 0x8000)
        keys |= MK_CONTROL;
    if (GetKeyState(VK_SHIFT) & 0x8000)
        keys |= MK_SHIFT;

    msg->message = WM_NULL;
    if (target == WM_NULL)
        return;
    if (target == WM_MOUSEWHEEL) {
        SendMessageW(s->overlay, WM_MOUSEWHEEL,
                     MAKEWPARAM(keys, GET_WHEEL_DELTA_WPARAM(msg->wParam)),
                     MAKELPARAM(screen.x, screen.y));
        return;
    }
    s->islandHover = true;
    t_forwardingInput = true;
    SendMessageW(s->overlay, target, keys, MAKELPARAM(client.x, client.y));
    t_forwardingInput = false;
}

// The file list tracks the mouse to clear its hot item when the mouse leaves.
// Over a transparent part of it, the mouse is over the backing window, which
// hands the input on, so the leave is held back until the mouse really
// leaves (ReleaseSuppressedLeave).
void SuppressViewLeave(MSG* msg) {
    if (!msg->hwnd)
        return;
    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->backing || !s->translucent)
        return;
    POINT pt;
    GetCursorPos(&pt);
    if (WindowFromPointReal(pt) != s->backing)
        return;
    HWND tab = GetActiveTab(s->hWnd);
    if (!tab || !IsChild(tab, msg->hwnd))
        return;
    msg->message = WM_NULL;
    s->suppressedLeave = msg->hwnd;
}

////////////////////////////////////////////////////////////////////////////////
// Double-click on empty space goes up

// The file list doesn't report double-clicks on empty space, so every left
// click on it is hit-tested with UI Automation before it's dispatched: the
// element under the cursor is the view itself (UIItemsView) or a group
// (UIGroupItem) when no item is there. Two such clicks close enough in time
// and place make a double-click. Going up is posted to the overlay, so the
// view isn't replaced while it's handling the click.
struct EmptyClick {
    HWND view;
    DWORD time;
    POINT pt;
};
thread_local EmptyClick t_lastEmptyClick;
// UI Automation objects belong to the thread that made them. Released when
// the thread's last window is detached.
thread_local IUIAutomation* t_automation;

constexpr CLSID kClsidCUIAutomation = {
    0xff48dba4,
    0x60ef,
    0x4201,
    {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};

void ReleaseThreadAutomation() {
    if (t_automation) {
        t_automation->Release();
        t_automation = nullptr;
    }
    t_lastEmptyClick = {};
}

bool IsEmptyViewPoint(POINT pt) {
    if (!t_automation &&
        FAILED(CoCreateInstance(kClsidCUIAutomation, nullptr,
                                CLSCTX_INPROC_SERVER, __uuidof(IUIAutomation),
                                reinterpret_cast<void**>(&t_automation)))) {
        t_automation = nullptr;
        return false;
    }
    // ElementFromPoint may pump messages; keep our own reference.
    winrt::com_ptr<IUIAutomation> automation;
    automation.copy_from(t_automation);
    winrt::com_ptr<IUIAutomationElement> element;
    if (FAILED(automation->ElementFromPoint(pt, element.put())) || !element)
        return false;
    BSTR className = nullptr;
    if (FAILED(element->get_CurrentClassName(&className)) || !className)
        return false;
    bool empty = wcscmp(className, L"UIItemsView") == 0 ||
                 wcscmp(className, L"UIGroupItem") == 0;
    SysFreeString(className);
    return empty;
}

void HandleDoubleClickUp(const MSG* msg) {
    if (msg->message != WM_LBUTTONDOWN && msg->message != WM_LBUTTONDBLCLK)
        return;
    if (!g_settings.doubleClickUp)
        return;
    if (msg->wParam & (MK_CONTROL | MK_SHIFT | MK_RBUTTON | MK_MBUTTON) ||
        (GetKeyState(VK_MENU) & 0x8000)) {
        t_lastEmptyClick = {};
        return;
    }
    if (!IsWindowClass(msg->hwnd, L"DirectUIHWND") || !IsInShellView(msg->hwnd))
        return;
    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->overlay)
        return;

    if (!IsEmptyViewPoint(msg->pt)) {
        t_lastEmptyClick = {};
        return;
    }

    EmptyClick& last = t_lastEmptyClick;
    bool isDouble =
        last.view == msg->hwnd &&
        msg->time - last.time <= GetDoubleClickTime() &&
        abs(msg->pt.x - last.pt.x) <= GetSystemMetrics(SM_CXDOUBLECLK) / 2 &&
        abs(msg->pt.y - last.pt.y) <= GetSystemMetrics(SM_CYDOUBLECLK) / 2;
    if (isDouble) {
        // A third click starts over instead of going up again.
        last = {};
        PostMessageW(s->overlay, kMsgGoUp, 0, 0);
    } else {
        last = {msg->hwnd, msg->time, msg->pt};
    }
}

LRESULT CALLBACK GetMessageHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == PM_REMOVE && !g_unloading) {
        auto* msg = reinterpret_cast<MSG*>(lParam);
        HandleSplitButtonInput(msg);
        HandleCustomMenuInput(msg);
        HandleDoubleClickUp(msg);
        HandleOtherPaneInput(msg);
        HandlePaneFocusClick(msg);
        if (msg->message == WM_MOUSELEAVE)
            SuppressViewLeave(msg);
        else
            RedirectIslandInput(msg);
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Attach and detach

LRESULT CALLBACK OverlayWndProc(HWND hWnd,
                                UINT uMsg,
                                WPARAM wParam,
                                LPARAM lParam);
LRESULT CALLBACK CabinetSubclassProc(HWND hWnd,
                                     UINT uMsg,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     UINT_PTR uIdSubclass,
                                     DWORD_PTR dwRefData);

// File Explorer asks for its header's height when it lays out the window.
void RefreshHeaderHeight(HWND hWnd) {
    RECT client;
    if (!GetClientRect(hWnd, &client) || IsIconic(hWnd))
        return;
    SendMessageW(hWnd, WM_SIZE, SIZE_RESTORED,
                 MAKELPARAM(client.right, client.bottom));
}

void Attach(HWND hWnd, bool fresh = false) {
    if (g_unloading || !IsWindow(hWnd) ||
        GetWindowThreadProcessId(hWnd, nullptr) != GetCurrentThreadId()) {
        return;
    }
    if (FindWindowState(hWnd))
        return;

    auto* s = new WindowState;
    s->hWnd = hWnd;
    s->dpi = GetDpiForWindow(hWnd);
    if (!s->dpi)
        s->dpi = 96;
    s->attachTime = GetTickCount64();
    s->fresh = fresh;
    s->collapsed = Wh_GetIntValue(L"sidebarCollapsed", 0) != 0;

    s->overlay = CreateWindowExW(
        WS_EX_NOPARENTNOTIFY, kOverlayClassName, L"",
        WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, 0, 0, 0, 0, hWnd, nullptr,
        GetCurrentModuleHandle(), s);
    if (!s->overlay) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        delete s;
        return;
    }

    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        g_windows[hWnd] = s;
    }
    if (t_attachedWindows++ == 0) {
        if (!t_keyboardHook) {
            t_keyboardHook = SetWindowsHookExW(WH_KEYBOARD, KeyboardHookProc,
                                               nullptr, GetCurrentThreadId());
        }
        if (!t_messageHook) {
            t_messageHook = SetWindowsHookExW(WH_GETMESSAGE, GetMessageHookProc,
                                              nullptr, GetCurrentThreadId());
        }
    }
    BufferedPaintInit();

    SetWindowSubclass(hWnd, CabinetSubclassProc, 0, (DWORD_PTR)s);

    s->dropTarget = new ShelfDropTarget(s);
    if (FAILED(RegisterDragDrop(s->overlay, s->dropTarget))) {
        s->dropTarget->s = nullptr;
        s->dropTarget->Release();
        s->dropTarget = nullptr;
    }
    CreateTooltip(s);

    ApplyBackdrop(s);
    SyncShelfIcons(s);
    Relayout(s);
    TryApplyHeader(s);
    RequestLoad(s, true);
    SetTimer(s->overlay, kTimerTick, 300, nullptr);
    SetTimer(s->overlay, kTimerCaption, 40, nullptr);
    RefreshHeaderHeight(hWnd);
    RedrawWindow(hWnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);

    Wh_Log(L"Attached to window %08X", (DWORD)(ULONG_PTR)hWnd);
}

void Detach(WindowState* s, bool destroying) {
    if (t_customMenuArm.root == s->hWnd)
        DisarmCustomMenu();
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        g_windows.erase(s->hWnd);
    }

    if (s->overlay && IsWindow(s->overlay)) {
        Unnudge(s);
        // WM_DESTROY revokes the drop target and stops the timers. The tooltip
        // is owned by the overlay and goes with it.
        DestroyWindow(s->overlay);
    }
    s->overlay = nullptr;
    s->tooltip = nullptr;
    if (s->backing && IsWindow(s->backing))
        DestroyWindow(s->backing);
    s->backing = nullptr;

    // The panes of a split view stay open as ordinary tabs.
    s->split = false;
    s->splitOn = false;
    ClearPaneRegions(s);
    if (!destroying)
        ClearIslandRegion(s);
    for (auto const& [tab, rect] : s->intended) {
        if (!IsWindow(tab))
            continue;
        RemoveWindowSubclass(tab, TabSubclassProc, 0);
        if (!destroying) {
            t_ownTabMove = true;
            SetWindowPos(tab, nullptr, rect.left, rect.top,
                         rect.right - rect.left, rect.bottom - rect.top,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            t_ownTabMove = false;
        }
    }
    if (!destroying) {
        std::vector<HWND> styled;
        for (auto const& [tab, style] : s->tabExStyle)
            styled.push_back(tab);
        for (HWND tab : styled)
            RestoreTabStyle(s, tab);
    }
    s->intended.clear();
    s->tabExStyle.clear();
    s->tabStyle.clear();

    RestoreHeader(s);

    if (!destroying) {
        // Let File Explorer set its own frame and backdrop again.
        if (s->haveExplorerMargins)
            DwmExtendFrameIntoClientArea(s->hWnd, &s->explorerMargins);
        COLORREF caption = kDwmColorDefault;
        DwmSetWindowAttribute_Original(s->hWnd, kDwmwaCaptionColor, &caption,
                                       sizeof(caption));
        if (EffectiveBackdrop() != kBackdropDefault) {
            int backdrop = s->explorerBackdrop >= 0 ? s->explorerBackdrop
                                                    : kBackdropMicaAlt;
            DwmSetWindowAttribute(s->hWnd, kDwmwaSystemBackdropType, &backdrop,
                                  sizeof(backdrop));
        }
        SendMessageW(s->hWnd, WM_DWMCOMPOSITIONCHANGED, 0, 0);
        RefreshHeaderHeight(s->hWnd);
        RedrawWindow(s->hWnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }

    RemoveWindowSubclass(s->hWnd, CabinetSubclassProc, 0);

    FreeItems(s->favorites);
    FreeItems(s->drives);
    s->bitmaps.clear();
    s->homeBitmaps.clear();
    for (auto const& [path, icon] : s->shelfIcons) {
        if (icon)
            DestroyIcon(icon);
    }
    s->shelfIcons.clear();
    s->brush = nullptr;
    s->rt = nullptr;

    BufferedPaintUnInit();
    if (--t_attachedWindows == 0) {
        if (t_keyboardHook) {
            UnhookWindowsHookEx(t_keyboardHook);
            t_keyboardHook = nullptr;
        }
        if (t_messageHook) {
            UnhookWindowsHookEx(t_messageHook);
            t_messageHook = nullptr;
        }
        ReleaseThreadAutomation();
    }
    Wh_Log(L"Detached from window %08X", (DWORD)(ULONG_PTR)s->hWnd);
    for (PIDLIST_ABSOLUTE pidl : s->tabQueue)
        ILFree(pidl);
    delete s;
}

// Re-applies everything after a settings or theme change.
void Refresh(WindowState* s) {
    // The split view button was turned off: the split ends too.
    if (s->split && !g_settings.showSplitButton)
        EndSplit(s, true);
    RestoreHeader(s);
    memset(s->regionKey, 0, sizeof(s->regionKey));
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        s->appliedMargins = {-2, -2, -2, -2};
    }
    s->tabKey.clear();
    s->viewKey = 0;
    s->backingAlpha = 0;
    s->xamlKey.clear();
    s->bitmaps.clear();
    s->homeBitmaps.clear();
    s->brush = nullptr;
    s->rt = nullptr;
    if (s->tooltip)
        SetWindowTheme(s->tooltip, g_darkMode ? L"DarkMode_Explorer" : nullptr,
                       nullptr);
    ApplyBackdrop(s);
    Relayout(s);
    TryApplyHeader(s);
    Relayout(s);
    RequestLoad(s, true);
    InvalidateRect(s->overlay, nullptr, FALSE);
    RefreshHeaderHeight(s->hWnd);
    // The file list only repaints what changes, so everything it drew with
    // the previous darkness or colors is repainted.
    RedrawWindow(s->hWnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

////////////////////////////////////////////////////////////////////////////////
// Default folder

constexpr WCHAR kHomeFolderParsing[] =
    L"::{F874310E-B6B7-47DC-BC84-B9E6B38F5903}";
constexpr WCHAR kThisPcParsing[] = L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}";

// Where File Explorer opens new windows and tabs: its "Open File Explorer to"
// option (1 This PC, 2 Home, 3 Downloads).
std::wstring GetLaunchFolderParsing() {
    DWORD launchTo = ReadUserDword(
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        L"LaunchTo", 2);
    if (launchTo == 1)
        return kThisPcParsing;
    if (launchTo == 3) {
        PWSTR path = nullptr;
        std::wstring result;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr,
                                           &path))) {
            result = path;
        }
        CoTaskMemFree(path);
        if (!result.empty())
            return result;
    }
    return kHomeFolderParsing;
}

// A new window, or a new tab which opens in front, shows File Explorer's
// start folder; it's then replaced by the default folder of the mod. Tabs of
// windows that were open before the mod loaded, tabs opened in the
// background, and windows opened to another folder are left alone.
void ApplyDefaultFolder(WindowState* s) {
    HWND active = GetActiveTab(s->hWnd);
    ULONGLONG now = GetTickCount64();

    for (auto it = s->knownTabs.begin(); it != s->knownTabs.end();) {
        if (!IsWindow(*it))
            it = s->knownTabs.erase(it);
        else
            ++it;
    }
    for (HWND child = FindWindowExW(s->hWnd, nullptr, L"ShellTabWindowClass",
                                    nullptr);
         child;
         child = FindWindowExW(s->hWnd, child, L"ShellTabWindowClass",
                               nullptr)) {
        // The split view's new tab keeps the folder it was opened to.
        bool splitTab = s->split && (!s->panes[1] || child == s->panes[1]);
        if (s->knownTabs.insert(child).second && child == active &&
            (s->fresh || s->tabsSeen) && !splitTab) {
            s->pendingTab = child;
            s->pendingTime = now;
        }
    }
    s->tabsSeen = true;

    if (!s->pendingTab)
        return;
    if (s->pendingTab != active || now - s->pendingTime > 5000) {
        s->pendingTab = nullptr;
        return;
    }
    if (s->currentParsing.empty())
        return;  // The tab has no folder yet.
    s->pendingTab = nullptr;

    int mode = g_settings.defaultFolder;
    if (mode == kDefaultFolderExplorer)
        return;
    std::wstring launch = GetLaunchFolderParsing();
    if (_wcsicmp(s->currentParsing.c_str(), launch.c_str()) != 0) {
        Wh_Log(L"Default folder: the new tab shows %s, not the start folder "
               L"%s",
               s->currentParsing.c_str(), launch.c_str());
        return;
    }

    switch (mode) {
        case kDefaultFolderHome:
            if (!s->homeOpen)
                OpenHome(s);
            break;
        case kDefaultFolderThisPc:
            if (!IsThisPc(s->currentParsing))
                NavigateParsingName(s, kThisPcParsing, false);
            break;
        case kDefaultFolderCustom: {
            std::wstring path;
            {
                std::lock_guard<std::mutex> lock(g_defaultFolderMutex);
                path = g_defaultFolderPath;
            }
            while (!path.empty() && (path.back() == L' ' || path.back() == L'"'))
                path.pop_back();
            while (!path.empty() && (path.front() == L' ' || path.front() == L'"'))
                path.erase(0, 1);
            if (path.empty())
                break;
            WCHAR expanded[MAX_PATH * 4];
            DWORD length =
                ExpandEnvironmentStringsW(path.c_str(), expanded,
                                          ARRAYSIZE(expanded));
            if (length && length <= ARRAYSIZE(expanded))
                path = expanded;
            PIDLIST_ABSOLUTE pidl = nullptr;
            HRESULT hr = SHParseDisplayName(path.c_str(), nullptr, &pidl, 0,
                                            nullptr);
            if (FAILED(hr) || !pidl) {
                Wh_Log(L"Default folder: can't open %s: %08X", path.c_str(),
                       (UINT)hr);
                break;
            }
            if (_wcsicmp(GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING).c_str(),
                         s->currentParsing.c_str()) != 0) {
                Navigate(s, pidl, false);
            }
            ILFree(pidl);
            break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////
// Single window: folders opened in new tabs of this window

// File Explorer's "New tab" command, sent to a tab (ShellTabWindowClass).
constexpr WORD kCmdNewTab = 0xA21B;
// A window created before this time is left as a window: the mod opens one
// itself when a new tab couldn't be made.
std::atomic<ULONGLONG> g_singleWindowBypassUntil{0};

winrt::com_ptr<IShellBrowser> GetTabShellBrowser(HWND tab) {
    winrt::com_ptr<IShellBrowser> result;
    if (!tab)
        return result;
    result.copy_from(reinterpret_cast<IShellBrowser*>(
        SendMessageW(tab, kMsgGetShellBrowser, 0, 0)));
    return result;
}

std::set<HWND> GetTabs(HWND hWnd) {
    std::set<HWND> tabs;
    for (HWND child =
             FindWindowExW(hWnd, nullptr, L"ShellTabWindowClass", nullptr);
         child;
         child = FindWindowExW(hWnd, child, L"ShellTabWindowClass", nullptr)) {
        tabs.insert(child);
    }
    return tabs;
}

// Opens the queued folders one by one: asks for a new tab, waits until it
// exists and navigates it.
void OpenQueuedTabs(WindowState* s) {
    while (!s->tabQueue.empty() && !g_unloading) {
        ULONGLONG now = GetTickCount64();
        if (!s->tabWaiting) {
            HWND active = GetActiveTab(s->hWnd);
            s->tabsBefore = GetTabs(s->hWnd);
            s->tabWaiting = true;
            s->tabTime = now;
            if (active)
                SendMessageW(active, WM_COMMAND, kCmdNewTab, 0);
        }

        HWND newTab = nullptr;
        for (HWND tab : GetTabs(s->hWnd)) {
            if (!s->tabsBefore.count(tab)) {
                newTab = tab;
                break;
            }
        }
        auto browser = GetTabShellBrowser(newTab);
        if (!browser && now - s->tabTime < 3000) {
            SetTimer(s->overlay, kTimerOpenInTab, 50, nullptr);
            return;
        }

        PIDLIST_ABSOLUTE pidl = s->tabQueue.front();
        s->tabQueue.erase(s->tabQueue.begin());
        s->tabWaiting = false;
        s->tabsBefore.clear();

        if (!browser) {
            Wh_Log(L"Single window: no new tab, opening a window");
            g_singleWindowBypassUntil = GetTickCount64() + 3000;
            if (auto current = GetShellBrowser(s))
                current->BrowseObject(pidl, SBSP_NEWBROWSER | SBSP_ABSOLUTE);
            ILFree(pidl);
            continue;
        }

        // The default folder only replaces File Explorer's start folder, as
        // in a new window.
        s->knownTabs.insert(newTab);
        if (s->pendingTab == newTab)
            s->pendingTab = nullptr;
        if (g_settings.defaultFolder != kDefaultFolderExplorer &&
            _wcsicmp(GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING).c_str(),
                     GetLaunchFolderParsing().c_str()) == 0) {
            s->pendingTab = newTab;
            s->pendingTime = GetTickCount64();
        }
        browser->BrowseObject(pidl, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
        ILFree(pidl);
    }
    KillTimer(s->overlay, kTimerOpenInTab);
}

void OpenInNewTab(WindowState* s, PIDLIST_ABSOLUTE pidl) {
    if (g_unloading) {
        ILFree(pidl);
        return;
    }
    if (IsIconic(s->hWnd))
        ShowWindow(s->hWnd, SW_RESTORE);
    SetForegroundWindow(s->hWnd);
    s->tabQueue.push_back(pidl);
    if (!s->tabWaiting)
        OpenQueuedTabs(s);
}

void UpdateCloneFolder(WindowState* s);

void OnTick(WindowState* s) {
    UpdateCloneFolder(s);
    // Solid themes: a window that was attached before it was shown keeps the
    // black of no backdrop until its frame is applied again once visible.
    if (!s->backdropShown && IsWindowVisible(s->hWnd)) {
        s->backdropShown = true;
        if (IsSolidTheme(g_settings.theme)) {
            ApplyBackdrop(s);
            SetWindowPos(s->hWnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                             SWP_NOACTIVATE | SWP_FRAMECHANGED);
            RedrawWindow(s->hWnd, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN);
        }
    }
    // The keyboard focus may move between the panes with Tab.
    if (s->splitOn) {
        HWND focus = GetFocus();
        for (int i = 0; i < 2 && focus; i++) {
            if (s->panes[i] && IsChild(s->panes[i], focus))
                SetFocusPane(s, i);
        }
    }
    if (s->splitHover) {
        POINT cursor;
        GetCursorPos(&cursor);
        ScreenToClient(s->hWnd, &cursor);
        if (!PtInRect(&s->splitRect, cursor) ||
            WindowFromPoint(cursor) == nullptr) {
            SetSplitButtonHover(s, false);
        }
    }
    if (g_unloading || !IsWindowVisible(s->hWnd) || IsIconic(s->hWnd))
        return;

    TryStyleCommandBar(s);
    if (g_settings.headerInPanel && !s->headerApplied) {
        TryApplyHeader(s);
        if (!s->headerApplied && !s->nudged && g_xamlHooked &&
            GetTickCount64() - s->attachTime > 600) {
            NudgeIsland(s);
        }
    }

    if (s->translucent && GetTickCount64() - s->lastKeyCheck > 1000) {
        s->lastKeyCheck = GetTickCount64();
        COLORREF key;
        HWND activeTab = GetActiveTab(s->hWnd);
        if (activeTab && DetectViewKey(s, activeTab, &key) &&
            key != s->viewKey) {
            Wh_Log(L"File list background: %06X", (UINT)key);
            s->viewKey = key;
            g_viewKey = key;
        }
    }

    Relayout(s);
    UpdateViewInfo(s);
    if (!s->tabWaiting)
        ApplyDefaultFolder(s);
    UpdateNavEnabled(s);
    ReleaseSuppressedLeave(s);
    UpdateRoundedTabs(s);
    Diag::Flush();

    if (GetForegroundWindow() == s->hWnd &&
        GetTickCount64() - s->lastLoad > 20000) {
        RequestLoad(s, false);
    }
}

LRESULT CALLBACK CabinetSubclassProc(HWND hWnd,
                                     UINT uMsg,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     UINT_PTR uIdSubclass,
                                     DWORD_PTR dwRefData) {
    auto* s = reinterpret_cast<WindowState*>(dwRefData);
    switch (uMsg) {
        case WM_NCDESTROY: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            Detach(s, true);
            return result;
        }

        case WM_SIZE:
        case WM_WINDOWPOSCHANGED: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            Relayout(s);
            return result;
        }

        case WM_DPICHANGED: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            s->bitmaps.clear();
            s->homeBitmaps.clear();
            memset(s->regionKey, 0, sizeof(s->regionKey));
            Relayout(s);
            InvalidateRect(s->overlay, nullptr, FALSE);
            return result;
        }

        case WM_ACTIVATE: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (LOWORD(wParam) != WA_INACTIVE)
                RequestLoad(s, false);
            return result;
        }

        case WM_PARENTNOTIFY:
            if (LOWORD(wParam) == WM_CREATE && s->overlay)
                PostMessageW(s->overlay, kMsgRelayout, 0, 0);
            break;

        case WM_SETTINGCHANGE:
            if (lParam && wcscmp(reinterpret_cast<PCWSTR>(lParam),
                                 L"ImmersiveColorSet") == 0) {
                LoadThemeColors();
                NinePatch::UpdateColors();
                if (s->overlay)
                    PostMessageW(s->overlay, kMsgRelayout, 1, 0);
            }
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK OverlayWndProc(HWND hWnd,
                                UINT uMsg,
                                WPARAM wParam,
                                LPARAM lParam) {
    if (uMsg == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                          (LONG_PTR)create->lpCreateParams);
    }
    auto* s = reinterpret_cast<WindowState*>(
        GetWindowLongPtrW(hWnd, GWLP_USERDATA));

    // Shell context menu owner-drawn items and submenus.
    if (s && (s->menu3 || s->menu2) &&
        (uMsg == WM_INITMENUPOPUP || uMsg == WM_DRAWITEM ||
         uMsg == WM_MEASUREITEM || uMsg == WM_MENUCHAR)) {
        LRESULT result = 0;
        if (s->menu3 &&
            SUCCEEDED(s->menu3->HandleMenuMsg2(uMsg, wParam, lParam,
                                               &result))) {
            return result;
        }
        if (s->menu2 &&
            SUCCEEDED(s->menu2->HandleMenuMsg(uMsg, wParam, lParam))) {
            return 0;
        }
    }

    if (!s)
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);

    LRESULT dividerResult;
    if (HandleDividerMouse(s, uMsg, wParam, lParam, &dividerResult))
        return dividerResult;

    switch (uMsg) {
        case WM_ERASEBKGND:
            return 1;

        case WM_NCHITTEST: {
            // The gap between the split panes can be dragged.
            if (s->splitOn) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hWnd, &pt);
                if (PtInRect(&s->dividerRect, pt))
                    return HTCLIENT;
                if (PtInRect(&s->borderRects[0], pt) ||
                    PtInRect(&s->borderRects[1], pt)) {
                    return HTTRANSPARENT;
                }
            }
            // The translucent panel is drawn here, but the input goes to File
            // Explorer's windows below.
            if (s->translucent && !s->homeOpen) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hWnd, &pt);
                RECT panel = PanelRect(s);
                if (PtInRect(&panel, pt) &&
                    !PtInRect(&s->viewButtonsRect, pt) &&
                    !PtInRect(&s->gitRect, pt)) {
                    return HTTRANSPARENT;
                }
            }
            break;
        }

        case WM_DESTROY:
            // Also reached when File Explorer's window is closed, before its
            // own WM_NCDESTROY.
            KillTimer(hWnd, kTimerTick);
            KillTimer(hWnd, kTimerUnnudge);
            KillTimer(hWnd, kTimerSettle);
            KillTimer(hWnd, kTimerReloadFavorites);
            if (s->dropTarget) {
                RevokeDragDrop(hWnd);
                s->dropTarget->s = nullptr;
                s->dropTarget->Release();
                s->dropTarget = nullptr;
            }
            s->tooltip = nullptr;
            return 0;

        case WM_NCDESTROY:
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            s->overlay = nullptr;
            return 0;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            if (hdc)
                Paint(s, hdc, ps.rcPaint);
            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_NOTIFY: {
            auto* header = reinterpret_cast<NMHDR*>(lParam);
            if (header->hwndFrom == s->tooltip &&
                header->code == TTN_GETDISPINFOW) {
                auto* info = reinterpret_cast<NMTTDISPINFOW*>(lParam);
                static thread_local WCHAR text[512];
                text[0] = 0;
                if (s->hover >= 0 && s->hover < (int)s->hits.size()) {
                    wcsncpy_s(text, ARRAYSIZE(text),
                              TooltipText(s, s->hits[s->hover]).c_str(),
                              _TRUNCATE);
                }
                info->lpszText = text;
                return 0;
            }
            break;
        }

        case WM_TIMER:
            if (wParam == kTimerTick)
                OnTick(s);
            else if (wParam == kTimerCaption)
                UpdateCaptionTint(s);
            else if (wParam == kTimerUnnudge)
                Unnudge(s);
            else if (wParam == kTimerEditNewItem)
                OnEditNewItemTimer(s);
            else if (wParam == kTimerOpenInTab)
                OpenQueuedTabs(s);
            else if (wParam == kTimerSettle) {
                if (GetTickCount64() > s->settleUntil || g_unloading) {
                    KillTimer(hWnd, kTimerSettle);
                    // A new tab's file list can paint before its layout
                    // settles, with the wrong background and scroll bars,
                    // until it's scrolled.
                    HWND settledTab =
                        g_unloading ? nullptr : GetActiveTab(s->hWnd);
                    if (settledTab && s->translucent) {
                        RedrawWindow(settledTab, nullptr, nullptr,
                                     RDW_INVALIDATE | RDW_ERASE | RDW_FRAME |
                                         RDW_ALLCHILDREN);
                    }
                }
                if (!g_unloading) {
                    TryStyleCommandBar(s);
                    UpdateHeaderMargins(s);
                    // The new tab's navigation pane and file list laid out:
                    // move the tabs right away rather than at the next tick.
                    HWND activeTab = GetActiveTab(s->hWnd);
                    if (activeTab && !IsIconic(s->hWnd) &&
                        MeasureActiveTab(s, activeTab)) {
                        Relayout(s);
                    }
                }
            }
            else if (wParam == kTimerReloadFavorites) {
                KillTimer(hWnd, kTimerReloadFavorites);
                RequestLoad(s, true);
            }
            return 0;

        case kMsgRelayout:
            if (wParam == 1)
                Refresh(s);
            else
                Relayout(s);
            return 0;

        case kMsgTryHeader:
            if (!s->headerApplied && g_settings.headerInPanel) {
                TryApplyHeader(s);
                if (s->headerApplied)
                    Relayout(s);
            } else {
                TryStyleCommandBar(s);
            }
            return 0;

        case kMsgHeaderLayout: {
            s->layoutPosted = false;
            if (!s->headerApplied)
                return 0;
            if (auto object = s->navBar.get())
                ApplyNavButtons(s, object.as<mux::FrameworkElement>());
            AlignHeaderInsets(s);
            RECT navRect;
            if (MeasureXamlElement(s, s->navBar, &navRect) &&
                navRect.top != s->headerTopPx) {
                Relayout(s);
            }
            UpdateRoundedTabs(s);
            return 0;
        }

        case kMsgSideData:
            OnSideData(s, reinterpret_cast<SideData*>(lParam));
            return 0;

        case kMsgFavoritesChanged:
            // The shell may finish pinning a little later, so load the
            // favorites again once it surely has.
            RequestLoad(s, true);
            SetTimer(hWnd, kTimerReloadFavorites, 1500, nullptr);
            return 0;

        case kMsgFavoritesReordered:
            if (!s->favDragging) {
                ApplyFavoriteOrder(s->favorites);
                s->hover = -1;
                s->pressed = -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case kMsgShelfChanged:
            SyncShelfIcons(s);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case kMsgHomeChanged:
            SyncHome(s);
            return 0;

        case kMsgOpenInTab:
            OpenInNewTab(s, reinterpret_cast<PIDLIST_ABSOLUTE>(lParam));
            return 0;

        case kMsgGoUp:
            if (!g_unloading) {
                if (auto browser = GetShellBrowser(s))
                    browser->BrowseObject(nullptr,
                                          SBSP_PARENT | SBSP_SAMEBROWSER);
            }
            return 0;

        case kMsgFaviconReady:
            s->homeBitmaps.clear();
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case kMsgSplitToggle:
            ToggleSplit(s);
            return 0;

        case kMsgSplitActivate:
            if (!g_unloading)
                ActivatePane(s, static_cast<int>(wParam));
            return 0;

        case kMsgCloneCommand:
            RunCloneCommand(s, static_cast<int>(wParam), lParam);
            return 0;

        case WM_MOUSEMOVE: {
            if (s->favDragging) {
                UpdateFavoriteDrop(s, {PxToDip(s, GET_X_LPARAM(lParam)),
                                       PxToDip(s, GET_Y_LPARAM(lParam))});
                InvalidateSidebar(s);
                return 0;
            }
            if (s->homeDragging) {
                MoveHomeDrag(s, {PxToDip(s, GET_X_LPARAM(lParam)),
                                 PxToDip(s, GET_Y_LPARAM(lParam))});
                return 0;
            }
            if (s->homeMarquee) {
                MoveHomeMarquee(s, {PxToDip(s, GET_X_LPARAM(lParam)),
                                    PxToDip(s, GET_Y_LPARAM(lParam))});
                return 0;
            }
            // Forwarded input arrives while the mouse is over the island, where
            // tracking would report a leave at once.
            if (!s->trackingMouse && !t_forwardingInput) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hWnd, 0};
                s->trackingMouse = TrackMouseEvent(&track);
            }
            int hit = HitTest(s, lParam);
            if (hit != s->hover) {
                s->hover = hit;
                UpdateTooltipRect(s);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            if ((wParam & MK_LBUTTON) && s->pressed >= 0 &&
                s->pressed < (int)s->hits.size() &&
                s->hits[s->pressed].kind == kHitShelfItem) {
                int dx = std::abs(GET_X_LPARAM(lParam) - s->pressPoint.x);
                int dy = std::abs(GET_Y_LPARAM(lParam) - s->pressPoint.y);
                if (dx > GetSystemMetrics(SM_CXDRAG) ||
                    dy > GetSystemMetrics(SM_CYDRAG)) {
                    std::wstring path = ShelfPathAt(s->hits[s->pressed].index);
                    s->pressed = -1;
                    ReleaseCapture();
                    if (!path.empty())
                        DragShelfItem(s, path);
                }
            }
            if ((wParam & MK_LBUTTON) && s->pressed >= 0 &&
                s->pressed < (int)s->hits.size() &&
                s->hits[s->pressed].kind == kHitFavorite) {
                int dx = std::abs(GET_X_LPARAM(lParam) - s->pressPoint.x);
                int dy = std::abs(GET_Y_LPARAM(lParam) - s->pressPoint.y);
                int index = s->hits[s->pressed].index;
                if ((dx > GetSystemMetrics(SM_CXDRAG) ||
                     dy > GetSystemMetrics(SM_CYDRAG)) &&
                    index >= 0 && index < (int)s->favorites.size() &&
                    s->favorites.size() > 1) {
                    D2D1_RECT_F tile = s->hits[s->pressed].rect;
                    s->favGrabOffset = {PxToDip(s, s->pressPoint.x) - tile.left,
                                        PxToDip(s, s->pressPoint.y) - tile.top};
                    s->favDragSize = {tile.right - tile.left,
                                      tile.bottom - tile.top};
                    s->favDragging = true;
                    s->favDragIndex = index;
                    s->pressed = -1;
                    s->hover = -1;
                    UpdateTooltipRect(s);
                    if (GetCapture() != hWnd)
                        SetCapture(hWnd);
                    UpdateFavoriteDrop(s, {PxToDip(s, GET_X_LPARAM(lParam)),
                                           PxToDip(s, GET_Y_LPARAM(lParam))});
                    InvalidateSidebar(s);
                    return 0;
                }
            }
            if ((wParam & MK_LBUTTON) && s->homeOpen && s->pressed >= 0 &&
                s->pressed < (int)s->hits.size() &&
                s->hits[s->pressed].kind == kHitHomeItem) {
                int dx = std::abs(GET_X_LPARAM(lParam) - s->pressPoint.x);
                int dy = std::abs(GET_Y_LPARAM(lParam) - s->pressPoint.y);
                int index = s->hits[s->pressed].index;
                if ((dx > GetSystemMetrics(SM_CXDRAG) ||
                     dy > GetSystemMetrics(SM_CYDRAG)) &&
                    index >= 0 && index < (int)s->home.size()) {
                    // Reorder: drag the selection, or just this item.
                    if (!s->homeSelection.count(index))
                        s->homeSelection = {index};
                    s->homeDragIds.clear();
                    for (int selected : s->homeSelection) {
                        if (selected >= 0 && selected < (int)s->home.size())
                            s->homeDragIds.push_back(
                                s->home[selected].item.id);
                    }
                    s->homeDragIndex = index;
                    // The hit is cut off where the page scrolls out of view.
                    auto const& tile = s->hits[s->pressed].rect;
                    float tileTop = tile.top <= s->homeZone.top + 0.5f
                                        ? tile.bottom - kHomeTileH
                                        : tile.top;
                    s->homeGrabOffset = {
                        std::clamp(PxToDip(s, s->pressPoint.x) - tile.left,
                                   0.0f, kHomeTileW),
                        std::clamp(PxToDip(s, s->pressPoint.y) - tileTop,
                                   0.0f, kHomeTileH)};
                    s->homeDragging = true;
                    s->pressed = -1;
                    s->hover = -1;
                    UpdateHomeDrop(s, {PxToDip(s, GET_X_LPARAM(lParam)),
                                       PxToDip(s, GET_Y_LPARAM(lParam))});
                    InvalidateHome(s);
                }
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            s->trackingMouse = false;
            if (s->hover != -1) {
                s->hover = -1;
                UpdateTooltipRect(s);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            int hit = HitTest(s, lParam);
            if (uMsg == WM_LBUTTONDBLCLK && hit >= 0 &&
                s->hits[hit].kind == kHitShelfItem) {
                std::wstring path = ShelfPathAt(s->hits[hit].index);
                if (!path.empty())
                    OpenPath(path.c_str());
                return 0;
            }
            if (uMsg == WM_LBUTTONDBLCLK && hit >= 0 &&
                s->hits[hit].kind == kHitHomeDrive) {
                int index = s->hits[hit].index;
                if (index >= 0 && index < (int)s->drives.size()) {
                    s->homeDriveSelected = -1;
                    Navigate(s, s->drives[index].pidl, false);
                    CloseHome(s);
                }
                if (IsWindow(hWnd))
                    InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            if (uMsg == WM_LBUTTONDBLCLK && hit >= 0 &&
                s->hits[hit].kind == kHitHomeItem) {
                int index = s->hits[hit].index;
                s->homeSelection = {index};
                ActivateHomeItem(s, index, false);
                if (IsWindow(hWnd))
                    InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            if (s->homeOpen && hit < 0) {
                float x = PxToDip(s, GET_X_LPARAM(lParam));
                float y = PxToDip(s, GET_Y_LPARAM(lParam));
                auto const& zone = s->homeZone;
                if (x >= zone.left && x < zone.right && y >= zone.top &&
                    y < zone.bottom) {
                    bool add = GetKeyState(VK_CONTROL) & 0x8000;
                    s->homeDriveSelected = -1;
                    if (!add)
                        s->homeSelection.clear();
                    s->homeMarqueeBase = s->homeSelection;
                    s->homeMarquee = true;
                    s->homeMarqueeStart = {x, y};
                    s->homeMarqueeEnd = {x, y};
                    s->pressed = -1;
                    SetCapture(hWnd);
                    InvalidateRect(hWnd, nullptr, FALSE);
                    return 0;
                }
            }
            s->pressed = hit;
            s->pressPoint = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (hit >= 0)
                SetCapture(hWnd);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_LBUTTONUP: {
            if (s->favDragging) {
                s->favDragging = false;
                int from = s->favDragIndex;
                int anchor = s->favDropAnchor;
                bool after = s->favDropAfter;
                s->favDragIndex = -1;
                s->favDropAnchor = -1;
                if (GetCapture() == hWnd)
                    ReleaseCapture();
                if (anchor >= 0)
                    MoveFavorite(s, from, anchor, after);
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            if (s->homeDragging) {
                s->homeDragging = false;
                int anchor = s->homeDropAnchor;
                bool after = s->homeDropAfter;
                std::vector<UINT> ids = s->homeDragIds;
                if (GetCapture() == hWnd)
                    ReleaseCapture();
                if (anchor >= 0 && anchor < (int)s->home.size())
                    MoveHomeItems(ids, s->home[anchor].item.id, after);
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            if (s->homeMarquee) {
                s->homeMarquee = false;
                if (GetCapture() == hWnd)
                    ReleaseCapture();
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            int hit = HitTest(s, lParam);
            int pressed = s->pressed;
            s->pressed = -1;
            if (GetCapture() == hWnd)
                ReleaseCapture();
            if (hit >= 0 && hit == pressed) {
                Hit target = s->hits[hit];
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hWnd, &pt);
                Activate(s, target, false, pt);
            }
            if (IsWindow(hWnd))
                InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_CAPTURECHANGED:
            s->pressed = -1;
            if (s->favDragging) {
                s->favDragging = false;
                s->favDragIndex = -1;
                s->favDropAnchor = -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            if (s->homeDragging) {
                s->homeDragging = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            if (s->homeMarquee) {
                s->homeMarquee = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case WM_MBUTTONUP: {
            int hit = HitTest(s, lParam);
            if (hit >= 0) {
                Hit target = s->hits[hit];
                if (target.kind == kHitFavorite || target.kind == kHitDrive ||
                    target.kind == kHitHomeItem ||
                    target.kind == kHitHomeDrive) {
                    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    ClientToScreen(hWnd, &pt);
                    Activate(s, target, true, pt);
                }
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            int hit = HitTest(s, lParam);
            if (hit < 0) {
                float x = PxToDip(s, GET_X_LPARAM(lParam));
                float y = PxToDip(s, GET_Y_LPARAM(lParam));
                auto const& zone = s->homeZone;
                if (s->homeOpen && x >= zone.left && x < zone.right &&
                    y >= zone.top && y < zone.bottom) {
                    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    ClientToScreen(hWnd, &pt);
                    s->homeSelection.clear();
                    InvalidateRect(hWnd, nullptr, FALSE);
                    ShowHomeBackgroundMenu(s, pt);
                } else if (GET_X_LPARAM(lParam) < s->asideW) {
                    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    ClientToScreen(hWnd, &pt);
                    ShowSidebarMenu(s, pt, false);
                }
                return 0;
            }
            Hit target = s->hits[hit];
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hWnd, &pt);
            if (target.kind == kHitHome ||
                target.kind == kHitFavoritesHeader ||
                target.kind == kHitDrivesHeader ||
                target.kind == kHitShelfHeader ||
                target.kind == kHitShelfClear) {
                ShowSidebarMenu(s, pt,
                                target.kind == kHitShelfHeader ||
                                    target.kind == kHitShelfClear);
            } else if (target.kind == kHitFavorite &&
                target.index < (int)s->favorites.size()) {
                ShowShellContextMenu(s, s->favorites[target.index].pidl, pt);
            } else if ((target.kind == kHitDrive ||
                        target.kind == kHitHomeDrive) &&
                       target.index < (int)s->drives.size()) {
                if (target.kind == kHitHomeDrive) {
                    s->homeDriveSelected = target.index;
                    s->homeSelection.clear();
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
                ShowShellContextMenu(s, s->drives[target.index].pidl, pt);
            } else if (target.kind == kHitShelfItem) {
                std::wstring path = ShelfPathAt(target.index);
                if (!path.empty())
                    ShowShelfMenu(s, path, pt);
            } else if (target.kind == kHitHomeItem) {
                // A right click on a selected item keeps the selection.
                if (!s->homeSelection.count(target.index))
                    s->homeSelection = {target.index};
                InvalidateRect(hWnd, nullptr, FALSE);
                ShowHomeItemMenu(s, target.index, pt);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hWnd, &pt);
            float delta = GET_WHEEL_DELTA_WPARAM(wParam) / 120.0f * 48.0f;
            if (s->homeOpen && pt.x >= s->asideW) {
                s->homeScroll =
                    std::clamp(s->homeScroll - delta, 0.0f, s->homeMaxScroll);
            } else if (s->maxScroll > 0) {
                s->scrollY =
                    std::clamp(s->scrollY - delta, 0.0f, s->maxScroll);
            }
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Dark panel style

// The opacity of black under the panel, for the Dark panel style.
BYTE PanelDarkAlpha() {
    if (!g_darkMode)
        return 0;
    // Solid themes: opaque, whatever the panel style.
    if (IsSolidTheme(g_settings.theme) && g_settings.panelColorAuto)
        return 255;
    if (g_settings.panelTranslucent)
        return 0;
    return static_cast<BYTE>(MulDiv(g_settings.panelDarkness, 255, 100));
}

// Added to the colors of the file list with the Dark panel style, so that it
// has the theme's tint like the sidebar. Premultiplied by the panel's alpha.
COLORREF GlassTint() {
    BYTE alpha = PanelDarkAlpha();
    // Solid themes: what makes File Explorer's file list the panel color.
    if (alpha && g_settings.panelColorAuto && IsSolidTheme(g_settings.theme)) {
        return SubtractColor(ThemePanel(g_settings.theme, true),
                             g_viewKey.load());
    }
    COLORREF hue;
    if (!alpha || !g_settings.panelColorAuto ||
        !ThemeTint(g_settings.theme, &hue)) {
        return 0;
    }
    return MixColor(RGB(0, 0, 0), hue, 0.2f * alpha / 255);
}

// Whether a window is a file list (or another DirectUI part of a File
// Explorer tab) of a window with the glass panel.
bool IsGlassPanelWindow(HWND hWnd) {
    if (!hWnd || (!IsWindowClass(hWnd, L"DirectUIHWND") &&
                  !IsWindowClass(hWnd, L"ScrollBar"))) {
        return false;
    }
    WindowState* s = FindWindowState(GetAncestor(hWnd, GA_ROOT));
    return s && s->translucent;
}

// The file list and the rest of a tab are drawn with GDI into a buffer and
// copied to the window, all with an alpha of zero, which glass adds to the
// backdrop. For the Dark style, the copy goes through a 32-bit buffer of the
// mod (File Explorer's is a device bitmap without accessible bits), where
// those pixels get an alpha, so the backdrop is darkened under them; their
// colors keep being added.
struct GlassBuffer {
    DWORD threadId;
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ oldBitmap;
    DWORD* bits;
    int width;
    int height;
};
std::mutex g_glassBuffersMutex;
std::vector<GlassBuffer> g_glassBuffers;

using BitBlt_t = decltype(&BitBlt);
BitBlt_t BitBlt_Original;

GlassBuffer* GetGlassBuffer(int width, int height) {
    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(g_glassBuffersMutex);
    GlassBuffer* buffer = nullptr;
    for (auto& candidate : g_glassBuffers) {
        if (candidate.threadId == threadId) {
            buffer = &candidate;
            break;
        }
    }
    if (buffer && buffer->width >= width && buffer->height >= height)
        return buffer;

    // Grown with some room, so that resizing doesn't reallocate each time.
    int newWidth = std::max(width + 256, buffer ? buffer->width : 0);
    int newHeight = std::max(height + 256, buffer ? buffer->height : 0);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = newWidth;
    bmi.bmiHeader.biHeight = -newHeight;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        return nullptr;
    }
    if (!buffer) {
        HDC dc = CreateCompatibleDC(nullptr);
        if (!dc) {
            DeleteObject(bitmap);
            return nullptr;
        }
        g_glassBuffers.push_back(
            {threadId, dc, bitmap, SelectObject(dc, bitmap),
             static_cast<DWORD*>(bits), newWidth, newHeight});
        return &g_glassBuffers.back();
    }
    SelectObject(buffer->dc, bitmap);
    DeleteObject(buffer->bitmap);
    buffer->bitmap = bitmap;
    buffer->bits = static_cast<DWORD*>(bits);
    buffer->width = newWidth;
    buffer->height = newHeight;
    return buffer;
}

bool FillGlassRect(HDC hdc, RECT rect, COLORREF color, BYTE alpha) {
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0)
        return true;
    if (width > 8192 || height > 8192)
        return false;
    GlassBuffer* buffer = GetGlassBuffer(width, height);
    if (!buffer)
        return false;
    DWORD pixel = (static_cast<DWORD>(alpha) << 24) |
                  (GetRValue(color) << 16) | (GetGValue(color) << 8) |
                  GetBValue(color);
    for (int row = 0; row < height; row++) {
        DWORD* line = buffer->bits + static_cast<size_t>(row) * buffer->width;
        std::fill_n(line, width, pixel);
    }
    return BitBlt_Original(hdc, rect.left, rect.top, width, height,
                           buffer->dc, 0, 0, SRCCOPY);
}

bool DrawGlassThumb(HDC hdc,
                    RECT rect,
                    const RECT* clip,
                    bool vertical,
                    int stateId,
                    COLORREF background,
                    BYTE backgroundAlpha) {
    if (stateId == SCRBS_DISABLED)
        stateId = SCRBS_NORMAL;
    RECT painted = rect;
    if (clip && !IntersectRect(&painted, &painted, clip))
        return true;

    // To device coordinates, where the buffer is copied.
    POINT corners[4] = {{rect.left, rect.top},
                        {rect.right, rect.bottom},
                        {painted.left, painted.top},
                        {painted.right, painted.bottom}};
    LPtoDP(hdc, corners, 4);
    RECT full{corners[0].x, corners[0].y, corners[1].x, corners[1].y};
    RECT area{corners[2].x, corners[2].y, corners[3].x, corners[3].y};
    int width = area.right - area.left;
    int height = area.bottom - area.top;
    if (width <= 0 || height <= 0)
        return true;
    if (width > 8192 || height > 8192)
        return false;

    bool wide = stateId != SCRBS_NORMAL;
    float thickness = static_cast<float>(MulDiv(wide ? 6 : 2, t_dpi, 96));
    COLORREF color = stateId == SCRBS_PRESSED ? RGB(0xC8, 0xC8, 0xC8)
                     : wide                   ? RGB(0xA8, 0xA8, 0xA8)
                                              : RGB(0x8C, 0x8C, 0x8C);
    float radius = thickness / 2;
    float pad = static_cast<float>(MulDiv(2, t_dpi, 96));
    // The line's axis, as a segment whose ends are the caps' centers.
    float ax, ay, bx, by;
    if (vertical) {
        ax = bx = (full.left + full.right) / 2.0f;
        ay = full.top + pad + radius;
        by = std::max(ay, full.bottom - pad - radius);
    } else {
        ay = by = (full.top + full.bottom) / 2.0f;
        ax = full.left + pad + radius;
        bx = std::max(ax, full.right - pad - radius);
    }

    GlassBuffer* buffer = GetGlassBuffer(width, height);
    if (!buffer)
        return false;
    // As FillGlassRect stores it: glass adds the color to the backdrop dimmed
    // by the alpha, so the color isn't scaled by the alpha.
    float bgA = backgroundAlpha / 255.0f;
    float bgR = GetRValue(background), bgG = GetGValue(background),
          bgB = GetBValue(background);
    for (int row = 0; row < height; row++) {
        DWORD* line = buffer->bits + static_cast<size_t>(row) * buffer->width;
        float py = area.top + row + 0.5f;
        for (int column = 0; column < width; column++) {
            float px = area.left + column + 0.5f;
            float cx = std::clamp(px, std::min(ax, bx), std::max(ax, bx));
            float cy = std::clamp(py, std::min(ay, by), std::max(ay, by));
            float d = std::hypot(px - cx, py - cy);
            float t = std::clamp(radius + 0.5f - d, 0.0f, 1.0f);
            auto mix = [t](float bg, float fg) {
                return static_cast<DWORD>(bg * (1 - t) + fg * t + 0.5f);
            };
            line[column] = (mix(bgA * 255, 255) << 24) |
                           (mix(bgR, GetRValue(color)) << 16) |
                           (mix(bgG, GetGValue(color)) << 8) |
                           mix(bgB, GetBValue(color));
        }
    }
    int saved = SaveDC(hdc);
    SetViewportOrgEx(hdc, 0, 0, nullptr);
    SetWindowOrgEx(hdc, 0, 0, nullptr);
    BOOL done = BitBlt_Original(hdc, area.left, area.top, width, height,
                                buffer->dc, 0, 0, SRCCOPY);
    RestoreDC(hdc, saved);
    return done;
}

void FreeGlassBuffers() {
    std::lock_guard<std::mutex> lock(g_glassBuffersMutex);
    for (auto& buffer : g_glassBuffers) {
        SelectObject(buffer.dc, buffer.oldBitmap);
        DeleteObject(buffer.bitmap);
        DeleteDC(buffer.dc);
    }
    g_glassBuffers.clear();
}

// Returns false if the copy wasn't made.
bool DarkenedBlit(HDC hdc,
                  int x,
                  int y,
                  int cx,
                  int cy,
                  HDC hdcSrc,
                  int x1,
                  int y1,
                  BYTE alpha) {
    if (cx <= 0 || cy <= 0 || cx > 8192 || cy > 8192)
        return false;
    GlassBuffer* buffer = GetGlassBuffer(cx, cy);
    if (!buffer)
        return false;
    if (!BitBlt_Original(buffer->dc, 0, 0, cx, cy, hdcSrc, x1, y1, SRCCOPY))
        return false;
    GdiFlush();
    DWORD alphaBits = static_cast<DWORD>(alpha) << 24;
    COLORREF tint = GlassTint();
    int tintR = GetRValue(tint);
    int tintG = GetGValue(tint);
    int tintB = GetBValue(tint);
    for (int row = 0; row < cy; row++) {
        DWORD* line = buffer->bits + static_cast<size_t>(row) * buffer->width;
        for (int column = 0; column < cx; column++) {
            DWORD pixel = line[column];
            DWORD pixelAlpha = pixel >> 24;
            // Opaque pixels, and ones already made like the panel
            // (FillGlassRect), are kept.
            if (pixelAlpha == 255 || pixelAlpha == alpha)
                continue;
            if (pixelAlpha) {
                // Translucent pixels, like the rounded hover and selection
                // (AlphaBlend over the list's background): drawn over the
                // darkened and tinted panel, not over the bare backdrop,
                // which would show the wallpaper's hue through them.
                float keep = 1.0f - pixelAlpha / 255.0f;
                int r = std::min(255, (int)((pixel >> 16) & 0xFF) +
                                          (int)(tintR * keep + 0.5f));
                int g = std::min(255, (int)((pixel >> 8) & 0xFF) +
                                          (int)(tintG * keep + 0.5f));
                int b = std::min(255, (int)(pixel & 0xFF) +
                                          (int)(tintB * keep + 0.5f));
                DWORD a = 255 - (DWORD)std::lround(keep * (255 - alpha));
                line[column] = (a << 24) | (r << 16) | (g << 8) | b;
                continue;
            }
            if (tint) {
                int r = std::min(255, (int)((pixel >> 16) & 0xFF) + tintR);
                int g = std::min(255, (int)((pixel >> 8) & 0xFF) + tintG);
                int b = std::min(255, (int)(pixel & 0xFF) + tintB);
                pixel = (r << 16) | (g << 8) | b;
            }
            line[column] = pixel | alphaBits;
        }
    }
    return BitBlt_Original(hdc, x, y, cx, cy, buffer->dc, 0, 0, SRCCOPY);
}

BOOL WINAPI BitBlt_Hook(HDC hdc,
                        int x,
                        int y,
                        int cx,
                        int cy,
                        HDC hdcSrc,
                        int x1,
                        int y1,
                        DWORD rop) {
    if (t_attachedWindows > 0 && !g_unloading && hdcSrc && rop == SRCCOPY) {
        HWND hWnd = WindowFromDC(hdc);
        if (hWnd && IsGlassPanelWindow(hWnd)) {
            Diag::Note(L"BitBlt to " + Diag::WindowDescription(hWnd));
            if (BYTE alpha = PanelDarkAlpha()) {
                if (DarkenedBlit(hdc, x, y, cx, cy, hdcSrc, x1, y1, alpha)) {
                    Diag::Note(L"darken: ok");
                    return TRUE;
                }
                Diag::Note(L"darken: failed");
            }
        }
    }
    return BitBlt_Original(hdc, x, y, cx, cy, hdcSrc, x1, y1, rop);
}

////////////////////////////////////////////////////////////////////////////////
// Item font

// File Explorer's item font (the icon title font) at 96 DPI, read once.
WCHAR g_iconFontFace[LF_FACESIZE];
float g_iconFontPt;
std::once_flag g_iconFontOnce;

void ReadIconFont() {
    LOGFONTW font{};
    if (SystemParametersInfoForDpi(SPI_GETICONTITLELOGFONT, sizeof(font),
                                   &font, 0, 96)) {
        wcscpy_s(g_iconFontFace, font.lfFaceName);
        g_iconFontPt = std::abs(font.lfHeight) * 72.0f / 96;
    }
}

// The fonts of the mod which replace File Explorer's, by the font they
// replace. Keyed by what the font looks like rather than its handle, as
// handles are reused once a font is deleted. Replaced when the settings
// change; the old ones are kept, as a device context may still use them.
struct ItemFontKey {
    LONG height, width, weight;
    BYTE italic, underline, strikeOut, charSet, quality;
    UINT dpi;
    auto operator<=>(ItemFontKey const&) const = default;
};
std::mutex g_itemFontMutex;
std::map<ItemFontKey, HFONT> g_itemFonts;
std::vector<HFONT> g_oldItemFonts;

bool ItemFontActive() {
    return g_settings.itemFont[0] || g_settings.itemFontSize > 0;
}

// The font to draw with instead of `font`, or null to keep it: fonts in the
// item font's family get the chosen family, and those of its size the chosen
// size.
HFONT ItemFontFor(HFONT font) {
    LOGFONTW logFont;
    if (GetObjectW(font, sizeof(logFont), &logFont) != sizeof(logFont))
        return nullptr;
    std::call_once(g_iconFontOnce, ReadIconFont);
    if (!g_iconFontFace[0] ||
        _wcsicmp(logFont.lfFaceName, g_iconFontFace) != 0) {
        return nullptr;
    }
    UINT dpi = t_dpi ? t_dpi : 96;
    ItemFontKey key{logFont.lfHeight,    logFont.lfWidth,
                    logFont.lfWeight,    logFont.lfItalic,
                    logFont.lfUnderline, logFont.lfStrikeOut,
                    logFont.lfCharSet,   logFont.lfQuality,
                    dpi};
    std::lock_guard<std::mutex> lock(g_itemFontMutex);
    auto it = g_itemFonts.find(key);
    if (it != g_itemFonts.end())
        return it->second;
    bool changed = false;
    if (g_settings.itemFontSize > 0 && logFont.lfHeight < 0) {
        float pt = -logFont.lfHeight * 72.0f / dpi;
        if (std::abs(pt - g_iconFontPt) < 0.6f) {
            logFont.lfHeight = -MulDiv(g_settings.itemFontSize, dpi, 72);
            logFont.lfWidth = 0;
            changed = true;
        }
    }
    if (g_settings.itemFont[0]) {
        wcscpy_s(logFont.lfFaceName, g_settings.itemFont);
        changed = true;
    }
    HFONT replacement = changed ? CreateFontIndirectW(&logFont) : nullptr;
    g_itemFonts[key] = replacement;
    return replacement;
}

// Called when the item font settings change.
void ResetItemFonts() {
    std::lock_guard<std::mutex> lock(g_itemFontMutex);
    for (auto const& [key, font] : g_itemFonts) {
        if (font)
            g_oldItemFonts.push_back(font);
    }
    g_itemFonts.clear();
}

// The file list draws and measures its text with the font selected into the
// device context, so the font is replaced there. That way a change applies
// to the open windows too (DirectUI keeps the fonts it created).
using SelectObject_t = decltype(&SelectObject);
SelectObject_t SelectObject_Original;
HGDIOBJ WINAPI SelectObject_Hook(HDC hdc, HGDIOBJ object) {
    if (t_attachedWindows > 0 && !g_unloading && object && ItemFontActive() &&
        GetObjectType(object) == OBJ_FONT) {
        if (HFONT replacement = ItemFontFor(static_cast<HFONT>(object)))
            object = replacement;
    }
    return SelectObject_Original(hdc, object);
}

bool IsTabPartWindow(HWND hWnd) {
    for (PCWSTR className : {L"SHELLDLL_DefView", L"DirectUIHWND",
                             L"DUIViewWndClassName", L"ShellTabWindowClass",
                             L"CtrlNotifySink"}) {
        if (IsWindowClass(hWnd, className))
            return true;
    }
    return false;
}

COLORREF GetBrushColor(HBRUSH brush, bool* ok) {
    *ok = false;
    UINT_PTR value = reinterpret_cast<UINT_PTR>(brush);
    if (value > 0 && value <= COLOR_MENUBAR + 1) {
        *ok = true;
        return GetSysColor(static_cast<int>(value - 1));
    }
    LOGBRUSH logBrush{};
    if (GetObjectW(brush, sizeof(logBrush), &logBrush) == sizeof(logBrush) &&
        logBrush.lbStyle == BS_SOLID) {
        *ok = true;
        return logBrush.lbColor;
    }
    return 0;
}

using FillRect_t = decltype(&FillRect);
FillRect_t FillRect_Original;
int WINAPI FillRect_Hook(HDC hdc, const RECT* rect, HBRUSH brush) {
    if (t_attachedWindows > 0 && !g_unloading && hdc && rect && brush) {
        BYTE alpha = PanelDarkAlpha();
        HWND hWnd = alpha ? WindowFromDC(hdc) : nullptr;
        if (hWnd && IsTabPartWindow(hWnd)) {
            WindowState* s = FindWindowState(GetAncestor(hWnd, GA_ROOT));
            bool ok;
            GetBrushColor(brush, &ok);
            // Erased like the file list's background, which the rest of the
            // panel matches.
            COLORREF color = AddColor(g_viewKey, GlassTint());
            if (s && s->translucent && ok) {
                RECT r = *rect;
                POINT corners[2] = {{r.left, r.top}, {r.right, r.bottom}};
                LPtoDP(hdc, corners, 2);
                int saved = SaveDC(hdc);
                SetViewportOrgEx(hdc, 0, 0, nullptr);
                SetWindowOrgEx(hdc, 0, 0, nullptr);
                bool done = FillGlassRect(
                    hdc, {corners[0].x, corners[0].y, corners[1].x,
                          corners[1].y},
                    color, alpha);
                RestoreDC(hdc, saved);
                if (done) {
                    Diag::Note(L"fill with alpha: " +
                               Diag::WindowDescription(hWnd));
                    return 1;
                }
            }
        }
    }
    return FillRect_Original(hdc, rect, brush);
}

////////////////////////////////////////////////////////////////////////////////
// WindowFromPoint

// Over a keyed-out part of the file list, the window under the mouse is the
// backing window (or the sidebar window, where it draws the panel). The file
// list checks which window is under the mouse for hot tracking, and OLE looks
// up drop targets the same way, so they're given the file list's window.
using WindowFromPoint_t = decltype(&WindowFromPoint);
WindowFromPoint_t WindowFromPoint_Original;

HWND WindowFromPointReal(POINT pt) {
    return WindowFromPoint_Original ? WindowFromPoint_Original(pt)
                                    : WindowFromPoint(pt);
}
HWND WINAPI WindowFromPoint_Hook(POINT point) {
    HWND hWnd = WindowFromPoint_Original(point);
    if (!hWnd || g_unloading || t_attachedWindows <= 0)
        return hWnd;
    WindowState* s = FindWindowState(GetAncestor(hWnd, GA_ROOT));
    if (!s || !s->translucent || s->homeOpen ||
        (hWnd != s->backing && hWnd != s->overlay)) {
        return hWnd;
    }
    POINT client = point;
    ScreenToClient(s->hWnd, &client);
    RECT content{s->asideW, s->tabTop, s->panelRight, s->contentBottom};
    if (!PtInRect(&content, client))
        return hWnd;
    HWND target = FindViewTarget(s, point);
    return target ? target : hWnd;
}

////////////////////////////////////////////////////////////////////////////////
// Single window: a new File Explorer window is hidden (cloaked) until it shows
// its folder, then closed, and the folder is opened in a new tab of the
// window in front.

constexpr UINT_PTR kTimerMerge = 0x534E474C;

struct MergeSource {
    ULONGLONG start;
    DWORD exStyle;  // Before it was hidden from the taskbar.
};

std::mutex g_mergeMutex;
std::unordered_map<HWND, MergeSource> g_mergeSources;

bool IsMergeSource(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_mergeMutex);
    return g_mergeSources.count(hWnd) != 0;
}

bool IsCloaked(HWND hWnd) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}

void SetCloak(HWND hWnd, BOOL cloak) {
    auto set = DwmSetWindowAttribute_Original ? DwmSetWindowAttribute_Original
                                              : DwmSetWindowAttribute;
    set(hWnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
}

// The topmost File Explorer window of this process on the current virtual
// desktop handled by the mod, and its overlay which receives kMsgOpenInTab.
HWND FindMergeTarget(HWND exclude, HWND* overlay) {
    struct Ctx {
        HWND exclude;
        HWND target;
        HWND overlay;
    } ctx{exclude, nullptr, nullptr};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* ctx = reinterpret_cast<Ctx*>(lParam);
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (hWnd == ctx->exclude || pid != GetCurrentProcessId() ||
                !IsWindowVisible(hWnd) ||
                !IsWindowClass(hWnd, L"CabinetWClass") || IsCloaked(hWnd) ||
                IsMergeSource(hWnd)) {
                return TRUE;
            }
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            auto it = g_windows.find(hWnd);
            if (it == g_windows.end() || !it->second->overlay)
                return TRUE;
            ctx->target = hWnd;
            ctx->overlay = it->second->overlay;
            return FALSE;
        },
        (LPARAM)&ctx);
    if (overlay)
        *overlay = ctx.overlay;
    return ctx.target;
}

// Shows the window again; with attach, it's then handled as a normal window.
void EndMerge(HWND hWnd, bool attach) {
    KillTimer(hWnd, kTimerMerge);
    MergeSource source{};
    {
        std::lock_guard<std::mutex> lock(g_mergeMutex);
        auto it = g_mergeSources.find(hWnd);
        if (it == g_mergeSources.end())
            return;
        source = it->second;
        g_mergeSources.erase(it);
    }
    if (!IsWindow(hWnd))
        return;
    bool visible = IsWindowVisible(hWnd);
    if (visible)
        ShowWindow(hWnd, SW_HIDE);
    DWORD exStyle = GetWindowLongW(hWnd, GWL_EXSTYLE);
    exStyle = (exStyle & ~(WS_EX_TOOLWINDOW | WS_EX_APPWINDOW)) |
              (source.exStyle & (WS_EX_TOOLWINDOW | WS_EX_APPWINDOW));
    SetWindowLongW(hWnd, GWL_EXSTYLE, exStyle);
    SetCloak(hWnd, FALSE);
    if (visible)
        ShowWindow(hWnd, SW_SHOW);
    if (attach)
        Attach(hWnd, true);
}

void CALLBACK MergeTimerProc(HWND hWnd, UINT, UINT_PTR, DWORD) {
    ULONGLONG start = 0;
    {
        std::lock_guard<std::mutex> lock(g_mergeMutex);
        auto it = g_mergeSources.find(hWnd);
        if (it == g_mergeSources.end()) {
            KillTimer(hWnd, kTimerMerge);
            return;
        }
        start = it->second.start;
    }
    if (g_unloading) {
        EndMerge(hWnd, false);
        return;
    }

    PIDLIST_ABSOLUTE pidl = GetTabFolder(GetActiveTab(hWnd));
    if (!pidl) {
        if (GetTickCount64() - start > 5000) {
            Wh_Log(L"Single window: the new window shows no folder, keeping "
                   L"it");
            EndMerge(hWnd, true);
        }
        return;
    }

    HWND overlay = nullptr;
    HWND target = FindMergeTarget(hWnd, &overlay);
    if (!target ||
        !PostMessageW(overlay, kMsgOpenInTab, 0, (LPARAM)pidl)) {
        ILFree(pidl);
        Wh_Log(L"Single window: no window to open a tab in, keeping the new "
               L"window");
        EndMerge(hWnd, true);
        return;
    }

    KillTimer(hWnd, kTimerMerge);
    {
        std::lock_guard<std::mutex> lock(g_mergeMutex);
        g_mergeSources.erase(hWnd);
    }
    Wh_Log(L"Single window: window %08X opened as a tab of %08X",
           (DWORD)(ULONG_PTR)hWnd, (DWORD)(ULONG_PTR)target);
    PostMessageW(hWnd, WM_CLOSE, 0, 0);
}

// Called for a File Explorer window which was just created.
bool StartMerge(HWND hWnd) {
    if (!g_settings.singleWindow)
        return false;
    ULONGLONG bypass = g_singleWindowBypassUntil.exchange(0);
    if (GetTickCount64() < bypass)
        return false;
    if (!FindMergeTarget(hWnd, nullptr))
        return false;

    DWORD exStyle = GetWindowLongW(hWnd, GWL_EXSTYLE);
    {
        std::lock_guard<std::mutex> lock(g_mergeMutex);
        g_mergeSources[hWnd] = {GetTickCount64(), exStyle};
    }
    SetCloak(hWnd, TRUE);
    SetWindowLongW(hWnd, GWL_EXSTYLE,
                   (exStyle | WS_EX_TOOLWINDOW) & ~WS_EX_APPWINDOW);
    if (!SetTimer(hWnd, kTimerMerge, 50, MergeTimerProc)) {
        EndMerge(hWnd, false);
        return false;
    }
    return true;
}

// Shows the windows still waiting to be merged, when the mod unloads.
void EndAllMerges() {
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_mergeMutex);
        for (auto const& [hWnd, source] : g_mergeSources)
            windows.push_back(hWnd);
    }
    for (HWND hWnd : windows) {
        if (!RunFromWindowThread(
                hWnd,
                [](PVOID param) { EndMerge(static_cast<HWND>(param), false); },
                hWnd)) {
            std::lock_guard<std::mutex> lock(g_mergeMutex);
            g_mergeSources.erase(hWnd);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Window creation

// The rename box of the file list: an Edit in a CtrlNotifySink over the
// DirectUIHWND. It gets the theme's colors (background, text, and the accent
// for its border and the selected text), rounded corners (a window region),
// and is painted through a 32-bit buffer made opaque, since GDI pixels on the
// glass panel have an alpha of zero and would be added to the backdrop.
namespace RenameBox {

// Set while a rename box handles a message: GetSysColor_Hook then gives the
// theme's selection colors.
thread_local int t_depth;

std::mutex g_mutex;
std::set<HWND> g_edits;
// When each rename box was made, for the diagnostics.
std::map<HWND, ULONGLONG> g_created;
// The window each rename box's rounded region was given to (ApplyRegion),
// and the size and radius it was made for.
struct RegionState {
    HWND target;
    int width, height, radius;
};
std::map<HWND, RegionState> g_regions;
HBRUSH g_brush;
COLORREF g_brushColor = CLR_INVALID;

COLORREF Accent() {
    return SelectionColor();
}

// The panel's color with a touch of the accent, a bit lighter in dark mode.
COLORREF Background() {
    if (!g_darkMode)
        return MixColor(RGB(0xFF, 0xFF, 0xFF), Accent(), 0.05f);
    return MixColor(MixColor(PanelColor(), RGB(0xFF, 0xFF, 0xFF), 0.06f),
                    Accent(), 0.14f);
}

COLORREF TextColor() {
    return g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x1A, 0x1A, 0x1A);
}

COLORREF BorderColor() {
    return Accent();
}

double Luminance(COLORREF color) {
    auto channel = [](BYTE value) {
        double c = value / 255.0;
        return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * channel(GetRValue(color)) +
           0.7152 * channel(GetGValue(color)) +
           0.0722 * channel(GetBValue(color));
}

// The selected text's background: the accent, darkened as needed for white
// text to have a contrast of at least 4.5:1 (many theme accents, like Arke
// Orange, are too light for it). The selected text is always white: the edit
// doesn't reliably take its color from GetSysColor.
COLORREF SelectionBackground() {
    COLORREF accent = Accent();
    for (int step = 0; step <= 20; step++) {
        COLORREF color = MixColor(accent, RGB(0, 0, 0), step * 0.05f);
        if (1.05 / (Luminance(color) + 0.05) >= 4.5)
            return color;
    }
    return RGB(0, 0, 0);
}

COLORREF AccentText() {
    return RGB(0xFF, 0xFF, 0xFF);
}

HBRUSH BackgroundBrush() {
    COLORREF color = Background();
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_brush || g_brushColor != color) {
        if (g_brush)
            DeleteObject(g_brush);
        g_brush = CreateSolidBrush(color);
        g_brushColor = color;
    }
    return g_brush;
}

bool IsRenameBox(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_edits.count(hWnd) != 0;
}

// The box DirectUI draws around the edit window (the Edit element's border
// and background), drawn instead as a rounded box in the theme's colors.
void PaintFrame(HDC hdc, RECT const& bounds) {
    int width = bounds.right - bounds.left;
    int height = bounds.bottom - bounds.top;
    if (width <= 0 || height <= 0 || width > 4096 || height > 1024)
        return;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC memDc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap =
        memDc ? CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr,
                                 0)
              : nullptr;
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        if (memDc)
            DeleteDC(memDc);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(memDc, bitmap);

    COLORREF fill = Background();
    COLORREF line = BorderColor();
    float radius = static_cast<float>(MulDiv(4, t_dpi, 96));
    float border = 1.0f;
    float w = static_cast<float>(width);
    float h = static_cast<float>(height);
    auto* pixels = static_cast<DWORD*>(bits);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float px = x + 0.5f;
            float py = y + 0.5f;
            float inside;
            if (radius > 0 && (px < radius || px > w - radius) &&
                (py < radius || py > h - radius)) {
                float cx = std::clamp(px, radius, w - radius);
                float cy = std::clamp(py, radius, h - radius);
                inside = radius - std::hypot(px - cx, py - cy);
            } else {
                inside = std::min(std::min(px, w - px), std::min(py, h - py));
            }
            float coverage = std::clamp(inside + 0.5f, 0.0f, 1.0f);
            float t = std::clamp(border - inside + 0.5f, 0.0f, 1.0f);
            COLORREF color = MixColor(fill, line, t);
            auto premul = [coverage](BYTE c) {
                return static_cast<DWORD>(std::lround(c * coverage));
            };
            pixels[y * width + x] =
                (static_cast<DWORD>(std::lround(coverage * 255)) << 24) |
                (premul(GetRValue(color)) << 16) |
                (premul(GetGValue(color)) << 8) | premul(GetBValue(color));
        }
    }

    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    AlphaBlend(hdc, bounds.left, bounds.top, width, height, memDc, 0, 0, width,
               height, blend);

    SelectObject(memDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memDc);
}

// The rounded box DirectUI draws around the rename box (PaintFrame) was
// covered at its corners: the edit sits in a CtrlNotifySink as big as the
// inside of that box, both square and opaque. The sink, which also clips the
// edit, is cut to the box's inner rounded shape (inside its 1-pixel border).
void ApplyRegion(HWND hWnd) {
    HWND parent = GetParent(hWnd);
    HWND target = parent && IsWindowClass(parent, L"CtrlNotifySink") ? parent
                                                                     : hWnd;
    RECT rect{};
    if (!GetWindowRect(target, &rect) || IsRectEmpty(&rect))
        return;
    UINT dpi = GetDpiForWindow(hWnd);
    RegionState state{target, rect.right - rect.left, rect.bottom - rect.top,
                      std::max(MulDiv(4, dpi ? dpi : 96, 96) - 1, 1)};
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_regions.find(hWnd);
        if (it != g_regions.end() && it->second.target == state.target &&
            it->second.width == state.width &&
            it->second.height == state.height &&
            it->second.radius == state.radius) {
            return;
        }
        g_regions[hWnd] = state;
    }
    HRGN region =
        CreateRoundRectRgn(0, 0, state.width + 1, state.height + 1,
                           state.radius * 2, state.radius * 2);
    if (region && !SetWindowRgn(target, region, TRUE))
        DeleteObject(region);
}

// The region given for a rename box is taken off again (the sink may be
// used again for something else).
void RemoveRegion(HWND hWnd) {
    HWND target = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_regions.find(hWnd);
        if (it == g_regions.end())
            return;
        target = it->second.target;
        g_regions.erase(it);
    }
    if (target && IsWindow(target))
        SetWindowRgn(target, nullptr, TRUE);
}

// Paints the edit window through an opaque buffer: GDI pixels on the glass
// panel have an alpha of zero and would be added to the backdrop.
void Render(HWND hWnd) {
    ApplyRegion(hWnd);
    RECT client{};
    GetClientRect(hWnd, &client);
    int width = client.right;
    int height = client.bottom;
    if (width <= 0 || height <= 0 || width > 8192 || height > 8192)
        return;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC memDc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap =
        memDc ? CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr,
                                 0)
              : nullptr;
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        if (memDc)
            DeleteDC(memDc);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(memDc, bitmap);

    HBRUSH brush = CreateSolidBrush(Background());
    FillRect_Original(memDc, &client, brush);
    DeleteObject(brush);
    DefSubclassProc(hWnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(memDc),
                    PRF_CLIENT);
    GdiFlush();

    auto* pixels = static_cast<DWORD*>(bits);
    for (int i = 0; i < width * height; i++)
        pixels[i] |= 0xFF000000;

    HideCaret(hWnd);
    if (HDC hdc = GetDC(hWnd)) {
        BitBlt_Original(hdc, 0, 0, width, height, memDc, 0, 0, SRCCOPY);
        ReleaseDC(hWnd, hdc);
    }
    ShowCaret(hWnd);

    SelectObject(memDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memDc);
}

// Messages after which the edit may have drawn by itself (typing, selecting
// with the mouse or keyboard): it's painted again through the buffer, once
// the message is done.
bool MayHaveDrawn(HWND hWnd, UINT uMsg) {
    switch (uMsg) {
        case WM_CHAR:
        case WM_KEYDOWN:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_SETFOCUS:
        case WM_SETTEXT:
        case WM_PASTE:
        case WM_CUT:
        case WM_CLEAR:
        case WM_UNDO:
        case WM_IME_COMPOSITION:
        case WM_IME_ENDCOMPOSITION:
        case EM_SETSEL:
        case EM_REPLACESEL:
        case EM_UNDO:
            return true;
        case WM_MOUSEMOVE:
        case WM_TIMER:
            return GetCapture() == hWnd;
    }
    return false;
}

LRESULT CALLBACK ParentSubclassProc(HWND hWnd,
                                    UINT uMsg,
                                    WPARAM wParam,
                                    LPARAM lParam,
                                    UINT_PTR uIdSubclass,
                                    DWORD_PTR dwRefData) {
    if (uMsg == WM_CTLCOLOREDIT && !g_unloading &&
        IsRenameBox(reinterpret_cast<HWND>(lParam))) {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        SetTextColor(hdc, TextColor());
        SetBkColor(hdc, Background());
        return reinterpret_cast<LRESULT>(BackgroundBrush());
    }
    if (uMsg == WM_NCDESTROY)
        RemoveWindowSubclass(hWnd, ParentSubclassProc, uIdSubclass);
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void Forget(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_edits.erase(hWnd);
    auto it = g_created.find(hWnd);
    if (it != g_created.end()) {
        ULONGLONG ms = GetTickCount64() - it->second;
        g_created.erase(it);
        Diag::Note(ms < 1000 ? L"rename box closed < 1s"
                             : L"rename box closed >= 1s");
    }
}

LRESULT CALLBACK EditSubclassProc(HWND hWnd,
                                  UINT uMsg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  UINT_PTR uIdSubclass,
                                  DWORD_PTR dwRefData) {
    if (uMsg == WM_NCDESTROY || g_unloading) {
        RemoveRegion(hWnd);
        Forget(hWnd);
        RemoveWindowSubclass(hWnd, EditSubclassProc, uIdSubclass);
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == WM_KEYDOWN)
        Diag::Note(L"rename box key " + std::to_wstring(wParam));
    else if (uMsg == WM_KILLFOCUS)
        Diag::Note(L"rename box killfocus");

    t_depth++;
    LRESULT result;
    if (uMsg == WM_PAINT) {
        PAINTSTRUCT ps;
        if (BeginPaint(hWnd, &ps))
            EndPaint(hWnd, &ps);
        Render(hWnd);
        result = 0;
    } else {
        result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        if (MayHaveDrawn(hWnd, uMsg) && IsWindow(hWnd))
            InvalidateRect(hWnd, nullptr, FALSE);
    }
    t_depth--;
    return result;
}

void TryAttach(HWND hWnd, HWND parent) {
    if (!IsWindowClass(hWnd, L"Edit"))
        return;
    // The sink isn't always under the file list yet when the edit is made,
    // so its own parent isn't checked; only threads with a handled File
    // Explorer window get here.
    if (t_attachedWindows <= 0 ||
        (!IsWindowClass(parent, L"CtrlNotifySink") &&
         !IsWindowClass(parent, L"DirectUIHWND"))) {
        return;
    }
    Diag::Note(L"rename box attached");
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_edits.insert(hWnd);
        g_created[hWnd] = GetTickCount64();
    }
    SetWindowSubclass(parent, ParentSubclassProc, 0, 0);
    if (!SetWindowSubclass(hWnd, EditSubclassProc, 0, 0))
        Forget(hWnd);
}

// Rename boxes still open when the mod unloads: plain again.
void Uninitialize() {
    std::vector<HWND> edits;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        edits.assign(g_edits.begin(), g_edits.end());
    }
    for (HWND hWnd : edits) {
        RunFromWindowThread(
            hWnd,
            [](PVOID param) {
                HWND hWnd = static_cast<HWND>(param);
                if (HWND parent = GetParent(hWnd))
                    RemoveWindowSubclass(parent, ParentSubclassProc, 0);
                RemoveWindowSubclass(hWnd, EditSubclassProc, 0);
                RemoveRegion(hWnd);
                Forget(hWnd);
                InvalidateRect(hWnd, nullptr, TRUE);
            },
            hWnd);
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    g_edits.clear();
    g_created.clear();
    g_regions.clear();
    if (g_brush) {
        DeleteObject(g_brush);
        g_brush = nullptr;
    }
}

}  // namespace RenameBox

// DirectUI's HWNDHost (the Edit element around the rename box): its border
// and background are drawn by the mod.
using HWNDHost_GetHWND_t = HWND(WINAPI*)(void* host);
HWNDHost_GetHWND_t HWNDHost_GetHWND;
Element_Paint_t HWNDHost_Paint_Original;
void WINAPI HWNDHost_Paint_Hook(void* element,
                                HDC hdc,
                                const RECT* bounds,
                                const RECT* invalid,
                                RECT* skipBorder,
                                RECT* skipContent) {
    if (HWNDHost_GetHWND && element && hdc && bounds &&
        t_attachedWindows > 0 && !g_unloading) {
        HWND control = HWNDHost_GetHWND(element);
        if (control && RenameBox::IsRenameBox(control)) {
            Diag::Note(L"rename host paint");
            if (skipBorder)
                SetRectEmpty(skipBorder);
            if (skipContent)
                SetRectEmpty(skipContent);
            RenameBox::PaintFrame(hdc, *bounds);
            return;
        }
    }
    HWNDHost_Paint_Original(element, hdc, bounds, invalid, skipBorder,
                            skipContent);
}

using GetSysColor_t = decltype(&GetSysColor);
GetSysColor_t GetSysColor_Original;
DWORD WINAPI GetSysColor_Hook(int index) {
    if (RenameBox::t_depth > 0 && !g_unloading) {
        if (index == COLOR_HIGHLIGHT)
            return RenameBox::SelectionBackground();
        if (index == COLOR_HIGHLIGHTTEXT)
            return RenameBox::AccentText();
    }
    return GetSysColor_Original(index);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (hWnd && !hWndParent && !g_unloading &&
        IsWindowClass(hWnd, L"CabinetWClass") && !StartMerge(hWnd)) {
        Attach(hWnd, true);
    }
    if (hWnd && hWndParent && !g_unloading)
        RenameBox::TryAttach(hWnd, hWndParent);
    if (hWnd)
        OnWindowCreatedForDrag(hWnd);
    return hWnd;
}

////////////////////////////////////////////////////////////////////////////////
// Symbol hooks

// The gap between the tabs and the panel (glass panel), in DIPs. File
// Explorer's header (the XAML island) is made taller by it, and the address bar
// moved down by it, so the address bar keeps its padding inside the panel.
constexpr int kHeaderGap = 6;
std::atomic<bool> g_headerGapHooked;

bool HeaderGapActive() {
    return g_headerGapHooked && g_darkMode && g_settings.headerInPanel;
}

using XamlIslandViewAdapter_GetDesiredSize_t = HRESULT(WINAPI*)(void* pThis,
                                                                 SIZE* size);
XamlIslandViewAdapter_GetDesiredSize_t
    XamlIslandViewAdapter_GetDesiredSize_Original;
HRESULT WINAPI XamlIslandViewAdapter_GetDesiredSize_Hook(void* pThis,
                                                         SIZE* size) {
    HRESULT hr = XamlIslandViewAdapter_GetDesiredSize_Original(pThis, size);
    if (SUCCEEDED(hr) && size && !g_unloading && HeaderGapActive()) {
        // Also before the mod handles the window, so that the header doesn't
        // change its height after the window is shown. The DPI is the one of
        // the thread's File Explorer window.
        struct Find {
            HWND hWnd;
        } find{nullptr};
        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND hWnd, LPARAM lParam) -> BOOL {
                if (IsWindowClass(hWnd, L"CabinetWClass")) {
                    reinterpret_cast<Find*>(lParam)->hWnd = hWnd;
                    return FALSE;
                }
                return TRUE;
            },
            (LPARAM)&find);
        if (find.hWnd) {
            UINT dpi = GetDpiForWindow(find.hWnd);
            size->cy += MulDiv(kHeaderGap, dpi ? dpi : 96, 96);
        }
    }
    return hr;
}

bool HookFileExplorerFrameSymbols() {
    HMODULE module = LoadLibraryExW(L"Windows.UI.FileExplorer.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return false;
    // clang-format off
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                LR"(public: virtual long __cdecl XamlIslandViewAdapter::get_DesiredSizeInPhysicalPixels(struct tagSIZE *))",
                LR"(public: virtual long __cdecl XamlIslandViewAdapter::get_DesiredSizeInPhysicalPixels(struct tagSIZE * __ptr64) __ptr64)",
            },
            &XamlIslandViewAdapter_GetDesiredSize_Original,
            XamlIslandViewAdapter_GetDesiredSize_Hook,
            true,
        },
    };
    // clang-format on
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"HookSymbols failed for Windows.UI.FileExplorer.dll");
        return false;
    }
    g_headerGapHooked = XamlIslandViewAdapter_GetDesiredSize_Original != nullptr;
    return true;
}

bool HookExplorerFrameSymbols() {
    HMODULE module = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Couldn't load ExplorerFrame.dll");
        return false;
    }

    // clang-format off
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                LR"(public: virtual struct tagSIZE __cdecl ItemRowLayout::_SelfLayoutUpdateDesiredSize(int,int,class DirectUI::Surface *))",
                LR"(public: virtual struct tagSIZE __cdecl ItemRowLayout::_SelfLayoutUpdateDesiredSize(int,int,class DirectUI::Surface * __ptr64) __ptr64)",
            },
            &ItemRowLayout_SelfLayoutUpdateDesiredSize_Original,
            ItemRowLayout_SelfLayoutUpdateDesiredSize_Hook,
            true,
        },
        {
            {
                LR"(public: virtual void __cdecl ItemRowLayout::_SelfLayoutDoLayout(int,int))",
                LR"(public: virtual void __cdecl ItemRowLayout::_SelfLayoutDoLayout(int,int) __ptr64)",
            },
            &ItemRowLayout_SelfLayoutDoLayout_Original,
            ItemRowLayout_SelfLayoutDoLayout_Hook,
            true,
        },
        {
            {
                LR"(public: enum VIRTUALDIRECTION __cdecl ItemLayout::GetVirtualDirection(void))",
                LR"(public: enum VIRTUALDIRECTION __cdecl ItemLayout::GetVirtualDirection(void) __ptr64)",
            },
            &ItemLayout_GetVirtualDirection,
            nullptr,
            true,
        },
        {
            {
                LR"(const UIMarqueeSelector::`vftable'{for `DirectUI::Element'})",
            },
            &g_marqueeVtable,
            nullptr,
            true,
        },
        // Split view.
        {
            {
                LR"(const CExplorerFrame::`vftable'{for `CImpWndProc'})",
            },
            &g_frameWndProcVtable,
            nullptr,
            true,
        },
        {
            {
                LR"(const CExplorerFrame::`vftable'{for `IFileExplorerTabActions2'})",
            },
            &g_tabActionsVtable,
            nullptr,
            true,
        },
        {
            {
                LR"(public: virtual long __cdecl CExplorerFrame::AddTabAtIndex(struct _ITEMIDLIST_ABSOLUTE const *,enum NewTabEntryPoint,int,struct _GUID *))",
                LR"(public: virtual long __cdecl CExplorerFrame::AddTabAtIndex(struct _ITEMIDLIST_ABSOLUTE const * __ptr64,enum NewTabEntryPoint,int,struct _GUID * __ptr64) __ptr64)",
            },
            (void**)&g_addTabAtIndex,
            nullptr,
            true,
        },
        {
            {
                LR"(public: virtual long __cdecl CExplorerFrame::SelectTab(struct _GUID))",
                LR"(public: virtual long __cdecl CExplorerFrame::SelectTab(struct _GUID) __ptr64)",
            },
            (void**)&g_selectTab,
            nullptr,
            true,
        },
        {
            {
                LR"(public: virtual long __cdecl CExplorerFrame::RemoveTab(struct _GUID))",
                LR"(public: virtual long __cdecl CExplorerFrame::RemoveTab(struct _GUID) __ptr64)",
            },
            (void**)&g_removeTab,
            nullptr,
            true,
        },
    };
    // clang-format on

    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"HookSymbols failed for ExplorerFrame.dll");
        return false;
    }
    Wh_Log(L"Row layout hooks: %d %d %d, marquee vtable: %p",
           ItemRowLayout_SelfLayoutUpdateDesiredSize_Original != nullptr,
           ItemRowLayout_SelfLayoutDoLayout_Original != nullptr,
           ItemLayout_GetVirtualDirection != nullptr,
           g_marqueeVtable);
    Wh_Log(L"Split view: frame %p, tab actions %p, add %p, select %p, "
           L"remove %p",
           g_frameWndProcVtable, g_tabActionsVtable, g_addTabAtIndex,
           g_selectTab, g_removeTab);
    return true;
}

std::atomic<bool> g_fileExplorerExtensionsHooked;

bool HookFileExplorerExtensionsIfLoaded(bool applyHooks) {
    if (g_fileExplorerExtensionsHooked)
        return true;
    HMODULE module = GetModuleHandleW(L"FileExplorerExtensions.dll");
    if (!module)
        return true;
    if (g_fileExplorerExtensionsHooked.exchange(true))
        return true;

    // clang-format off
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarManager::CommandBar(struct winrt::Microsoft::UI::Xaml::Controls::CommandBar const &))",
            },
            &CommandBarManager_CommandBar_Original,
            CommandBarManager_CommandBar_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::NavigationBarControl,struct winrt::Microsoft::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))",
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::NavigationBarControl,struct winrt::Microsoft::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void) __ptr64)",
            },
            &NavigationBarControl_OnApplyTemplate_Original,
            NavigationBarControl_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(public: struct winrt::fire_and_forget __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl::OnDpiChanged(struct winrt::Microsoft::UI::Xaml::XamlRoot,struct winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs))",
            },
            &CommandBarControl_OnDpiChanged_Original,
            CommandBarControl_OnDpiChanged_Hook,
            true,
        },
        {
            {
                LR"(public: struct winrt::fire_and_forget __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl_Wave1::OnDpiChanged(struct winrt::Microsoft::UI::Xaml::XamlRoot,struct winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs))",
            },
            &CommandBarControl_Wave1_OnDpiChanged_Original,
            CommandBarControl_Wave1_OnDpiChanged_Hook,
            true,
        },
    };
    // clang-format on

    Wh_Log(L"Hooking FileExplorerExtensions.dll");
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"HookSymbols failed for FileExplorerExtensions.dll");
        g_fileExplorerExtensionsHooked = false;
        return false;
    }

    g_xamlHooked = CommandBarManager_CommandBar_Original ||
                   NavigationBarControl_OnApplyTemplate_Original ||
                   CommandBarControl_OnDpiChanged_Original ||
                   CommandBarControl_Wave1_OnDpiChanged_Original;
    if (applyHooks)
        Wh_ApplyHookOperations();
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module || g_unloading || !lpLibFileName ||
        g_fileExplorerExtensionsHooked) {
        return module;
    }
    PCWSTR fileName = lpLibFileName;
    for (PCWSTR p = lpLibFileName; *p; p++) {
        if (*p == L'\\' || *p == L'/')
            fileName = p + 1;
    }
    if (_wcsicmp(fileName, L"FileExplorerExtensions.dll") == 0 ||
        _wcsicmp(fileName, L"FileExplorerExtensions") == 0) {
        HookFileExplorerExtensionsIfLoaded(true);
    }
    return module;
}

bool HookDirectUI() {
    HMODULE dui = LoadLibraryExW(L"dui70.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!dui)
        return false;

    Element_GetChildren = reinterpret_cast<Element_GetChildren_t>(GetProcAddress(
        dui,
        "?GetChildren@Element@DirectUI@@QEAAPEAV?$DynamicArray@PEAVElement@"
        "DirectUI@@$0A@@2@PEAPEAVValue@2@@Z"));
    Element_GetPadding = reinterpret_cast<Element_GetPadding_t>(GetProcAddress(
        dui, "?GetPadding@Element@DirectUI@@QEAAPEBUtagRECT@@PEAPEAVValue@2@@Z"));
    Element_SetPadding = reinterpret_cast<Element_SetPadding_t>(
        GetProcAddress(dui, "?SetPadding@Element@DirectUI@@QEAAJHHHH@Z"));
    Value_Release = reinterpret_cast<Value_Release_t>(
        GetProcAddress(dui, "?Release@Value@DirectUI@@QEAAXXZ"));

    if (void* updateLayoutRect = reinterpret_cast<void*>(GetProcAddress(
            dui, "?UpdateLayoutRect@Layout@DirectUI@@SAXPEAVElement@2@HH0HHHH@Z"))) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<Layout_UpdateLayoutRect_t>(updateLayoutRect),
            Layout_UpdateLayoutRect_Hook, &Layout_UpdateLayoutRect_Original);
    }

    HWNDHost_GetHWND = reinterpret_cast<HWNDHost_GetHWND_t>(GetProcAddress(
        dui, "?GetHWND@HWNDHost@DirectUI@@UEAAPEAUHWND__@@XZ"));
    if (void* hostPaint = reinterpret_cast<void*>(GetProcAddress(
            dui,
            "?Paint@HWNDHost@DirectUI@@UEAAXPEAUHDC__@@PEBUtagRECT@@1PEAU4@2@Z"));
        hostPaint && HWNDHost_GetHWND) {
        Wh_SetFunctionHook(hostPaint,
                           reinterpret_cast<void*>(HWNDHost_Paint_Hook),
                           reinterpret_cast<void**>(&HWNDHost_Paint_Original));
    }

    void* paint = reinterpret_cast<void*>(GetProcAddress(
        dui,
        "?Paint@Element@DirectUI@@UEAAXPEAUHDC__@@PEBUtagRECT@@1PEAU4@2@Z"));
    if (paint) {
        Wh_SetFunctionHook(paint, reinterpret_cast<void*>(Element_Paint_Hook),
                           reinterpret_cast<void**>(&Element_Paint_Original));
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Mod entry points

bool g_overlayClassRegistered;

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();
    LoadThemeColors();
    NinePatch::UpdateColors();
    LoadHomeItems();
    LoadFavoriteOrder();

    if (!InitRendering()) {
        Wh_Log(L"Couldn't initialize Direct2D");
        return FALSE;
    }

    WNDCLASSEXW wc{sizeof(wc)};
    // Everything moves when the window is resized, so it's always redrawn as a
    // whole.
    wc.style = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kOverlayClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassEx failed: %u", GetLastError());
        return FALSE;
    }
    g_overlayClassRegistered = true;
    WNDCLASSEXW backingClass{sizeof(backingClass)};
    backingClass.style = CS_DBLCLKS;
    backingClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    backingClass.lpfnWndProc = BackingWndProc;
    backingClass.hInstance = GetCurrentModuleHandle();
    backingClass.lpszClassName = kBackingClassName;
    RegisterClassExW(&backingClass);
    SettingsUi::Register();

    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme)
        uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (uxtheme) {
        // Private export: GetThemeClass.
        g_getThemeClass = reinterpret_cast<GetThemeClass_t>(
            GetProcAddress(uxtheme, MAKEINTRESOURCEA(74)));
    }

    WindhawkUtils::SetFunctionHook(DrawThemeBackground,
                                   DrawThemeBackground_Hook,
                                   &DrawThemeBackground_Original);
    WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx,
                                   DrawThemeBackgroundEx_Hook,
                                   &DrawThemeBackgroundEx_Original);
    WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea,
                                   DwmExtendFrameIntoClientArea_Hook,
                                   &DwmExtendFrameIntoClientArea_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                   DwmSetWindowAttribute_Hook,
                                   &DwmSetWindowAttribute_Original);
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(WindowFromPoint, WindowFromPoint_Hook,
                                   &WindowFromPoint_Original);
    WindhawkUtils::SetFunctionHook(BitBlt, BitBlt_Hook, &BitBlt_Original);
    WindhawkUtils::SetFunctionHook(SelectObject, SelectObject_Hook,
                                   &SelectObject_Original);
    WindhawkUtils::SetFunctionHook(FillRect, FillRect_Hook, &FillRect_Original);
    WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_Hook,
                                   &GetSysColor_Original);
    WindhawkUtils::SetFunctionHook(DoDragDrop, DoDragDrop_Hook,
                                   &DoDragDrop_Original);

    HookDirectUI();
    HookExplorerFrameSymbols();
    HookFileExplorerFrameSymbols();

    if (GetModuleHandleW(L"FileExplorerExtensions.dll")) {
        HookFileExplorerExtensionsIfLoaded(false);
    } else {
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto loadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
            GetProcAddress(kernelBase, "LoadLibraryExW"));
        if (loadLibraryExW) {
            WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    HookFileExplorerExtensionsIfLoaded(true);
    for (HWND hWnd : GetExplorerWindows()) {
        RunFromWindowThread(
            hWnd, [](PVOID param) { Attach(static_cast<HWND>(param)); }, hWnd);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;

    SettingsUi::Unregister();
    XamlEditor::Uninitialize();
    GitPopover::Uninitialize();
    EndAllMerges();
    RenameBox::Uninitialize();

    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        for (auto const& [hWnd, s] : g_windows)
            windows.push_back(hWnd);
    }
    for (HWND hWnd : windows) {
        RunFromWindowThread(
            hWnd,
            [](PVOID param) {
                if (WindowState* s = FindWindowState(static_cast<HWND>(param)))
                    Detach(s, false);
            },
            hWnd);
    }

    // Worker threads run code of this module.
    for (int i = 0; i < 200 && g_workerCount > 0; i++)
        Sleep(50);

    {
        std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
        g_xamlSources.clear();
    }

    if (g_menuOwnerClassRegistered)
        UnregisterClassW(kMenuOwnerClassName, GetCurrentModuleHandle());
    if (g_overlayClassRegistered) {
        UnregisterClassW(kOverlayClassName, GetCurrentModuleHandle());
        UnregisterClassW(kBackingClassName, GetCurrentModuleHandle());
    }
    if (g_dragImageClassRegistered)
        UnregisterClassW(kDragImageClassName, GetCurrentModuleHandle());

    NinePatch::Uninitialize();
    FreeGlassBuffers();
    UninitRendering();
}

// Set while windows refresh after a settings change in which the item
// padding changed (see Wh_ModSettingsChanged).
std::atomic<bool> g_rowPaddingChanged;

// Rows only get their padding when they're measured, which a settings change
// alone doesn't cause: each tab's file list is refreshed (like F5), which
// lays its rows out again.
void RelayoutRows(WindowState* s) {
    for (HWND tab : GetTabs(s->hWnd)) {
        auto browser = GetTabShellBrowser(tab);
        winrt::com_ptr<IShellView> view;
        if (browser && SUCCEEDED(browser->QueryActiveShellView(view.put())) &&
            view) {
            view->Refresh();
        }
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    int oldPadding[4] = {g_settings.itemPaddingLeft, g_settings.itemPaddingTop,
                         g_settings.itemPaddingRight,
                         g_settings.itemPaddingBottom};
    std::wstring oldFont = g_settings.itemFont;
    int oldFontSize = g_settings.itemFontSize;
    LoadSettings();
    bool fontChanged = oldFont != g_settings.itemFont ||
                       oldFontSize != g_settings.itemFontSize;
    if (fontChanged)
        ResetItemFonts();
    // The rows are measured again for the new padding or font.
    g_rowPaddingChanged =
        fontChanged || oldPadding[0] != g_settings.itemPaddingLeft ||
        oldPadding[1] != g_settings.itemPaddingTop ||
        oldPadding[2] != g_settings.itemPaddingRight ||
        oldPadding[3] != g_settings.itemPaddingBottom;
    LoadThemeColors();
    NinePatch::UpdateColors();

    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        for (auto const& [hWnd, s] : g_windows)
            windows.push_back(hWnd);
    }
    for (HWND hWnd : windows) {
        RunFromWindowThread(
            hWnd,
            [](PVOID param) {
                if (WindowState* s =
                        FindWindowState(static_cast<HWND>(param))) {
                    Refresh(s);
                    if (g_rowPaddingChanged)
                        RelayoutRows(s);
                }
            },
            hWnd);
    }
}

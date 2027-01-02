// ==WindhawkMod==
// @id              quick-launch
// @name            Quick Launch for Windows 11
// @description     Brings the classic Quick Launch bar of Windows 98 and XP back to the Windows 11 taskbar, with many optional extras and customizations.
// @version         1.1.0
// @author          Jonathan Poulin
// @github          https://github.com/jonathanp12
// @donateUrl       https://ko-fi.com/jonathanp12
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lole32 -loleaut32 -lruntimeobject -lshell32 -lshlwapi -luuid -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick Launch for Windows 11

Shows your Quick Launch directory as icons on the Windows 11 taskbar, as in
Windows 98 and XP. A click opens an item, a right click shows its File Explorer
menu.

![Quick Launch next to Start, on a default Windows 11 taskbar](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/01-default.png)

![The look of Windows 98: grippers and the Quick Launch title](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/05-windows98.png)

## Why Quick Launch?

Pins and Quick Launch work side by side; Quick Launch differs in that:

- A click *always starts* its item. A pin turns into the button of the running
  app and switches to it.
- It holds *any item*, not only apps: documents, directories, scripts and other
  files.
- Each shortcut keeps *its own icon*, even several for one program, such as
  with other arguments or profiles. Pins of one app merge into one button.
- Each item has *the name you give it*. A pin keeps the name of its app.
- Its items are *plain files* in one directory, easy to back up, copy to another
  PC or edit by script.
- Its small icons take *little room* next to the app buttons.

If you used Quick Launch in Windows 98 or XP, it works as you remember. After
an upgrade from Windows 10, your old shortcuts are usually still in its
directory.

## Content

As in Windows 98 and XP, the bar shows everything in the Quick Launch
directory: shortcuts, subdirectories, programs, batch files and other files.

`%AppData%\Microsoft\Internet Explorer\Quick Launch`

The bar follows the changes made there. Hidden and system items, such as
`desktop.ini`, are not shown. Tooltips show the names File Explorer shows,
localized if `desktop.ini` gives one. Items open as in File Explorer; programs
and batch files start in the Quick Launch directory.

![The tooltip of an item](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/02-tooltip.png)

## Order

At first, the items are in alphabetical order. Drag an icon along the bar to
move it; released off the bar, it stays. A new item comes last, after the ones
added before it. Several added at once, such as by pasting or dragging two or
more shortcuts into the directory, come in alphabetical order. An item renamed
from the bar keeps its place; renamed elsewhere, it comes last.

## Rename

Rename, in an item's menu, opens a dialog like the one of Open-Shell. The
extensions File Explorer hides, such as `.lnk`, are kept, and the rename can be
undone in File Explorer.

![The menu of an item, with Rename](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/03-menu.png)

![The Rename dialog](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/04-rename.png)

## Edit bar

With **Edit bar › Enabled**, Shift + right click on an item, on the bar or in
the chevron's menu, adds Edit Quick Launch bar before Properties, named after
**Title › Text** if set. It opens the Quick Launch directory in File Explorer,
or runs **Edit bar › Command**, such as Total Commander; variables such as
`%AppData%` are expanded. A right click elsewhere on the bar does nothing.

![Edit Apps bar in the menu of an item, for a bar titled Apps](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/16-edit-bar.png)

## Position

**Position** places the bar next to Start, where Windows 98 and XP showed it
by default, or next to the notification area, where you could drag it in them
too. Either way, the taskbar buttons make room for it.

![Quick Launch next to Start, on a taskbar aligned left](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/18-left-aligned.png)

![Quick Launch next to the notification area](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/12-next-to-tray.png)

On a vertical taskbar, the bar is vertical too, as in Windows 98 and XP: the
title on top, grippers across, and icons in rows, or one per line with item
names. Next to Start is then below it, next to the notification area above it.

![Quick Launch on a vertical taskbar, its icons in rows](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/19-vertical.png)
![The look of Windows 98 on a vertical taskbar](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/20-vertical-windows98.png)

## Display

The defaults match Windows 98 and XP. Changing a color, the weight, italic or
the button widths no longer looks like them.

- **Icon size**: 16 pixels by default, the small icons of Windows 98 and XP;
  their large icons were 32. It sets the icons on the bar; the chevron menu
  keeps the small icons of Windows.

  ![Large icons, 32 pixels](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/14-large-icons.png)
- **Item names › Show** shows each item's name next to its icon. As in Windows
  98 and XP, the buttons are as wide as the widest, up to **Max width**, 96
  pixels; unlike them, only the names on the bar count, not those in the
  chevron. **Width › Autosize** fits each to its name. Longer names end with
  "...", and the tooltip shows them whole.

  ![Item names, with the grippers of Windows XP](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/06-windowsxp-names.png)

  ![Item names with Width set to Autosize and Max width to 200](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/07-autosize.png)

  ![Item names with Max width set to 60](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/08-max-width-60.png)
- **Title › Show** shows, before the icons, the name File Explorer gives the
  directory; **Title › Text** replaces it, up to 20 characters.
- **Background color** fills the bar, as #RRGGBB or #AARRGGBB, such as
  #40FFFFFF. Empty by default: the taskbar shows through.

  ![A background color, with the Modern grippers](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/13-modern.png)
- **Font family**, **Font size**, **Font color**, **Weight** and **Italic**, in
  **Title** and **Item names**, style each text. By default, the taskbar's
  font, size and text color, normal, not italic. To match a mod such as
  Taskbar Labels, give the names the same font and size.

  ![A title set to Apps, bold and blue](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/15-custom-title.png)

## Grippers and spacing

In Windows 98 and XP, each taskbar band started with a gripper, dragged to
resize it. Windows 98 always showed them; Windows XP hid them on a locked
taskbar. Here, they are for looks only.

- **Grippers › Style**: None looks like a locked taskbar; Windows 98 or XP
  like an unlocked one, with a gripper on each side of the bar, or only before
  it next to the notification area. Modern, neither Windows 98 nor XP, draws
  the dots of Windows 11. Custom draws **Custom character**, in **Custom
  font family** if set; icon fonts such as Segoe Fluent Icons must be named.

  ![A custom gripper character](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/17-custom-gripper.png)
- **End spacing** is the gap after the icons, below them on a vertical taskbar:
  the one you made by dragging the next gripper. Negative, it narrows the bar:
  the icons that no longer fit whole are hidden, and a chevron lists them in a
  menu, folders as submenus, as in Windows 98 and XP. As then, a long name is
  cut with "..." in that menu. The bar keeps at least its title, else its first
  item, else its first 4 icons; the mod's log tells when a value is raised to
  that. Once narrowed, the bar keeps its length, as the band did, until you
  change **End spacing**: new items are hidden. A bar too long for the taskbar
  is hidden, so that the taskbar buttons keep their room; the mod's log tells
  by how much.

  ![A narrowed bar and its chevron](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/09-chevron.png)

  ![The menu of the chevron, with the hidden items](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/10-chevron-menu.png)

  ![On a vertical taskbar, the menu of the chevron opens below it](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/21-vertical-chevron-menu.png)
- **Chevron** can draw a **Custom character**, in its **Custom font family**,
  instead of its arrows, and fill its button with **Background color** and
  **Hover color**. Empty by default, as in Windows 98 and XP. **Menu min
  width** and **Menu max width** bound the width of its menu, 210 and 250
  pixels by default; **Submenu min width** and **Submenu max width**, that of
  the submenus of its folders, none and 250. All as in Windows 98 and XP.

  ![A custom chevron character on a background color](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/11-custom-chevron.png)

## Make it yours

The defaults stay those of Windows 98 and XP, but the settings mix freely:
an emoji in the title, fonts and colors, a gripper or a chevron of your own.
Two playful examples, over the top on purpose:

- **Space**: 🚀 Launch, in Bahnschrift bold; item names shown; a dark blue
  background; ✨ grippers; a 🪐 chevron on green.

  ![A space theme: a rocket in the title, item names, star grippers and a planet chevron](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/22-fun-launch.gif)
- **Retro**: 💾 Programs 💾, in Courier New bold; icons only; a dark purple
  background; ⚡ grippers; a ► chevron in Courier New, on cyan.

  ![A retro theme: floppy disks in the title, lightning grippers and an arrow chevron](https://raw.githubusercontent.com/jonathanp12/my-windhawk-mods/c92eb1c3bec72dc61bedd502114c2c042c9d887b/screenshots/quick-launch/23-fun-retro.gif)

## Notes

- Windows 11 only. Windows 10 can still show this directory as a toolbar.
- Only the primary taskbar is supported.
- The Rename dialog, Edit bar and the (Empty) of a folder's submenu are in
  English, or in French on a French Windows (Modifier la barre de lancement
  rapide, (Vide)).
- Large icons need buttons 40 pixels high, which a lowered taskbar may not
  give.
- The bar is shown only whole, between Start and the notification area. When
  it would run past them, such as with large icons, item names or many items
  on a small screen, it is hidden until there is room again. A negative **End
  spacing** shortens it instead: its last items go to the chevron.
- Renamed or moved in File Explorer, the Quick Launch directory stays the one
  Windows uses, and the bar follows it. Without it, such as once deleted, the
  bar is hidden until it is back.
- Next to Start, the bar moves Start with a transform to make room for itself.
  A mod that moves Start the same way, such as Windows 11 Taskbar Styler,
  replaces it: the bar may then cover the taskbar buttons.

## Feedback

Report a bug or suggest an idea in the
[issues](https://github.com/jonathanp12/my-windhawk-mods/issues) of the
author's mods repository.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Position: start
  $name: Position
  $description: >-
    Next to Start, as in Windows 98/XP. On a vertical taskbar, below Start or
    above the notification area.
  $options:
  - start: Next to Start
  - notificationArea: Next to the notification area
- IconSize: 16
  $name: Icon size
  $description: >-
    The icons on the bar, not those of the chevron menu. In pixels. Windows
    98/XP: 16 (small) or 32 (large).
- BackgroundColor: ""
  $name: Background color
  $description: >-
    #RRGGBB or #AARRGGBB. Empty for none, as in Windows 98/XP: a color breaks
    that look.
- Title:
  - Show: false
    $name: Show
    $description: >-
      Shows the title before the icons.
  - Text: ""
    $name: Text
    $description: >-
      Up to 20 characters. Empty for Quick Launch, as in Windows 98/XP. Also
      names Edit bar, even with the title hidden.
  - FontFamily: ""
    $name: Font family
    $description: >-
      Such as Arial Narrow. Empty for the taskbar's font.
  - FontSize: 0
    $name: Font size
    $description: >-
      In pixels. 0 for the taskbar's size (12).
  - FontColor: ""
    $name: Font color
    $description: >-
      #RRGGBB or #AARRGGBB. Empty for the taskbar's text color, as in Windows
      98/XP: another color breaks that look.
  - Weight: normal
    $name: Weight
    $description: >-
      Normal, as in Windows 98/XP: another weight breaks that look.
    $options:
    - thin: Thin
    - extraLight: Extra light
    - light: Light
    - semiLight: Semilight
    - normal: Normal
    - medium: Medium
    - semiBold: Semibold
    - bold: Bold
    - extraBold: Extra bold
    - black: Black
  - Italic: false
    $name: Italic
    $description: >-
      Breaks the look of Windows 98/XP.
  $name: Title
- ItemNames:
  - Show: false
    $name: Show
    $description: >-
      Shows each item's name next to its icon.
  - Width: same
    $name: Width
    $description: >-
      Same for all: as wide as the widest on the bar, as in Windows 98/XP
      (which also counted the items in the chevron). Autosize: each fits its
      name, which breaks that look.
    $options:
    - same: Same for all
    - autosize: Autosize
  - MaxWidth: 96
    $name: Max width
    $description: >-
      A button's width with its icon, in pixels. Windows 98/XP: 96. Longer
      names end with "...".
  - FontFamily: ""
    $name: Font family
    $description: >-
      Such as Arial Narrow. Empty for the taskbar's font.
  - FontSize: 0
    $name: Font size
    $description: >-
      In pixels. 0 for the taskbar's size (12).
  - FontColor: ""
    $name: Font color
    $description: >-
      #RRGGBB or #AARRGGBB. Empty for the taskbar's text color, as in Windows
      98/XP: another color breaks that look.
  - Weight: normal
    $name: Weight
    $description: >-
      Normal, as in Windows 98/XP: another weight breaks that look.
    $options:
    - thin: Thin
    - extraLight: Extra light
    - light: Light
    - semiLight: Semilight
    - normal: Normal
    - medium: Medium
    - semiBold: Semibold
    - bold: Bold
    - extraBold: Extra bold
    - black: Black
  - Italic: false
    $name: Italic
    $description: >-
      Breaks the look of Windows 98/XP.
  $name: Item names
- Grippers:
  - Style: none
    $name: Style
    $description: >-
      For looks only. None: a locked taskbar. Windows 98/XP: an unlocked one.
      Modern: Windows 11 dots, not Windows 98/XP. Custom: your own character.
    $options:
    - none: None
    - windows98: Windows 98
    - windowsXP: Windows XP
    - modern: Modern
    - custom: Custom
  - Custom: "|"
    $name: Custom character
    $description: >-
      For the Custom style, such as | or a Segoe Fluent Icons glyph.
  - CustomFontFamily: ""
    $name: Custom font family
    $description: >-
      Such as Segoe Fluent Icons. Empty for the taskbar's font.
  $name: Grippers
- EditMenu:
  - Enabled: false
    $name: Enabled
    $description: >-
      Shift + right click on an item adds Edit Quick Launch bar, or Edit
      <Title › Text> bar, before Properties.
  - Command: ""
    $name: Command
    $description: >-
      Run by Edit bar. Empty to open the folder in File Explorer. For Total
      Commander, for example:
      "C:\Program Files\totalcmd\TOTALCMD64.EXE" /O /T /L="%AppData%\Microsoft\Internet Explorer\Quick Launch"
  $name: Edit bar
- EndSpacing: 4
  $name: End spacing
  $description: >-
    In pixels, after the icons. Like dragging the next gripper in Windows
    98/XP: negative narrows the bar, and a chevron lists the hidden icons.
- Chevron:
  - Custom: ""
    $name: Custom character
    $description: >-
      Instead of the arrows, such as > or a Segoe Fluent Icons glyph. Empty
      for the arrows of Windows 98/XP: a character breaks that look.
  - CustomFontFamily: ""
    $name: Custom font family
    $description: >-
      Such as Segoe Fluent Icons. Empty for the taskbar's font.
  - BackgroundColor: ""
    $name: Background color
    $description: >-
      #RRGGBB or #AARRGGBB. Empty for none, as in Windows 98/XP: a color
      breaks that look.
  - HoverColor: ""
    $name: Hover color
    $description: >-
      #RRGGBB or #AARRGGBB, under the pointer. Empty for the taskbar's hover:
      a color breaks the look of Windows 98/XP.
  - MenuMinWidth: 210
    $name: Menu min width
    $description: >-
      In pixels. Windows 98/XP: 210. 0 for none.
  - MenuMaxWidth: 250
    $name: Menu max width
    $description: >-
      In pixels. Windows 98/XP: 250. Longer names end with "...". 0 for none.
  - SubmenuMinWidth: 0
    $name: Submenu min width
    $description: >-
      In pixels, for the submenus of folders. Windows 98/XP: 0, none.
  - SubmenuMaxWidth: 250
    $name: Submenu max width
    $description: >-
      In pixels, for the submenus of folders. Windows 98/XP: 250. Longer names
      end with "...". 0 for none.
  $name: Chevron
  $description: >-
    Shown when End spacing hides items.
*/
// ==/WindhawkModSettings==

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>

#include <commctrl.h>
#include <robuffer.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstring>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;
using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::UI::Xaml::Automation::AutomationProperties;

// In DIP. kBarMargin is the free space between the bar and Start, or the
// notification area.
constexpr int kDefaultIconSize = 16;  // the small icons of Windows 98 and XP
constexpr int kMaxIconSize = 256;     // the largest icons of Windows
constexpr double kButtonPadding = 4;  // around the icon
constexpr double kTextGap = 4;        // between the icon and the text
constexpr int kDefaultMaxButtonWidth = 96;  // with text, as in Windows 98
constexpr double kTitleMargin = 4;    // on each side of the title
constexpr size_t kMaxTitleLength = 20;  // characters of the Title setting
constexpr int kDefaultTextSize = 12;  // of the taskbar button labels
constexpr double kBarMargin = 4;
constexpr double kGripperWidth = 12;
constexpr double kGripperEndGap = 4;  // end gripper to taskbar buttons
constexpr double kChevronLength = 14;  // along the bar
constexpr double kChevronInset = 5;    // above the arrows of the chevron
constexpr double kChevronTextMargin = 2;  // around a custom chevron
// Before the end gripper's custom character, from the chevron: as much as a
// narrow character such as | leaves in the width of a gripper.
constexpr double kGripperChevronGap = 8;

constexpr int kRetryCount = 40;
constexpr DWORD kRetryDelayMs = 1500;
// The width of the chevron's menu at 96 DPI, as in Windows 98 and XP, where it
// measures from 210 to 250 pixels: the longer names are cut. Its submenus have
// the same maximum, but no minimum. Windows 11 adds about 81 pixels to the
// names, measured on its menus: borders, icon, margins and the arrow of a
// submenu. A maximum leaves at least 20 pixels for a name.
constexpr int kDefaultMenuMinWidth = 210;
constexpr int kDefaultMenuMaxWidth = 250;
constexpr int kMenuFrameWidth = 81;
constexpr int kMenuMinTextWidth = 20;
// Without the parent of the Quick Launch directory to watch, how often to look
// for the directory.
constexpr DWORD kDirectoryPollMs = 5000;

static HANDLE g_stopEvent;
static HANDLE g_reloadEvent;
static HANDLE g_worker;

// The threads of RunOnNewThread, which Wh_ModUninit closes and waits for: none
// starts once the mod unloads, and no menu or dialog opens.
static std::mutex g_threadsMutex;
static std::vector<HANDLE> g_threads;
static std::atomic<bool> g_unloading;  // set under g_threadsMutex

static void LogCurrentException() {
    Wh_Log(L"Error 0x%08X", static_cast<unsigned>(winrt::to_hresult().value));
}

// ============================================================
// Items
// ============================================================

struct Item {
    std::wstring path;
    std::wstring name;         // file name: the key of the order
    std::wstring displayName;  // as File Explorer shows it, maybe localized
    int order = INT_MAX;       // position in the saved order
    int iconSize = 0;          // in pixels
    std::vector<BYTE> pixels{};  // premultiplied BGRA, empty if unavailable
};

static std::wstring GetQuickLaunchPath() {
    PWSTR path = nullptr;
    SHGetKnownFolderPath(FOLDERID_QuickLaunch, 0, nullptr, &path);
    std::wstring result = path ? path : L"";
    CoTaskMemFree(path);
    return result;
}

static bool IsDirectory(std::wstring const& path) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

// The name File Explorer shows: localized by desktop.ini, as for Show Desktop,
// and without the extensions it hides. Else fallback.
static std::wstring DisplayName(std::wstring const& path,
                                std::wstring const& fallback) {
    SHFILEINFOW info{};
    if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                       SHGFI_DISPLAYNAME) &&
        *info.szDisplayName)
        return info.szDisplayName;
    return fallback;
}

// Everything in a directory, as the folder toolbar of Windows 98 and XP shows
// it: without the hidden and system entries, such as desktop.ini. False if the
// directory cannot be read: "." is always found, so that is not an empty one.
static bool ForEachEntry(
    std::wstring const& directory,
    std::function<void(WIN32_FIND_DATAW const&)> const& visit) {
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((directory + L"\\*").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return false;
    do {
        if (!(data.dwFileAttributes &
              (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) &&
            wcscmp(data.cFileName, L".") != 0 &&
            wcscmp(data.cFileName, L"..") != 0)
            visit(data);
    } while (FindNextFileW(find, &data));
    FindClose(find);
    return true;
}

// The names of the items, in the order of the bar. A single value so that
// names of deleted items can be removed: the storage cannot list its values.
// File names cannot contain the separator.
static std::vector<std::wstring> LoadOrder() {
    std::wstring value(32768, L'\0');
    value.resize(Wh_GetStringValue(L"Order", value.data(), value.size()));
    std::vector<std::wstring> names;
    for (size_t start = 0; start < value.size();) {
        size_t end = std::min(value.find(L'|', start), value.size());
        names.push_back(value.substr(start, end - start));
        start = end + 1;
    }
    return names;
}

static void SaveOrder(std::vector<std::wstring> const& names) {
    std::wstring value;
    for (auto const& name : names)
        value += (value.empty() ? L"" : L"|") + name;
    Wh_SetStringValue(L"Order", value.c_str());
}

// A rename from the bar under way: the old file name, then the new one. Until
// RenameItem saves the order, the new name takes the place of the old one, so
// that a reload meanwhile does not put the item last.
static std::mutex g_renamingMutex;
static std::pair<std::wstring, std::wstring> g_renaming;

static std::pair<std::wstring, std::wstring> Renaming() {
    std::lock_guard lock(g_renamingMutex);
    return g_renaming;
}

static void SetRenaming(std::wstring const& oldName,
                        std::wstring const& newName) {
    std::lock_guard lock(g_renamingMutex);
    g_renaming = {oldName, newName};
}

static std::vector<Item> FindItems() {
    std::vector<Item> items;
    auto directory = GetQuickLaunchPath();
    auto order = LoadOrder();
    auto renaming = Renaming();
    // An error may be temporary: keep the saved order.
    bool read = ForEachEntry(directory, [&](WIN32_FIND_DATAW const& data) {
        std::wstring path = directory + L"\\" + data.cFileName;
        // The whole file name is the key, so that Vim.lnk and a Vim directory
        // stay apart in the saved order.
        std::wstring name = data.cFileName;
        bool shortcut =
            !(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            _wcsicmp(PathFindExtensionW(name.c_str()), L".lnk") == 0;
        auto saved = std::find(order.begin(), order.end(), name);
        if (saved == order.end() && !name.empty() && name == renaming.second)
            saved = std::find(order.begin(), order.end(), renaming.first);
        items.push_back(
            {.path = path,
             .name = name,
             .displayName = DisplayName(
                 path, shortcut ? name.substr(0, name.size() - 4) : name),
             .order = saved == order.end()
                          ? INT_MAX
                          : static_cast<int>(saved - order.begin())});
    });
    if (!read)
        return items;

    std::sort(items.begin(), items.end(),
              [](Item const& a, Item const& b) {
                  if (a.order != b.order)
                      return a.order < b.order;
                  return StrCmpLogicalW(a.displayName.c_str(),
                                        b.displayName.c_str()) < 0;
              });

    // Save the order of the bar: without the deleted items, with the new ones
    // at the end. The first time, that is the alphabetical order.
    std::vector<std::wstring> names;
    for (auto const& item : items)
        names.push_back(item.name);
    if (names != order)
        SaveOrder(names);
    return items;
}

enum class GripperStyle { None, Windows98, WindowsXP, Modern, Custom };

// The bounds of the width of the chevron's menu and of its submenus, in pixels
// at 96 DPI: 0 for none.
struct MenuWidths {
    int min = kDefaultMenuMinWidth;
    int max = kDefaultMenuMaxWidth;
    int submenuMin = 0;
    int submenuMax = kDefaultMenuMaxWidth;
};

// The settings of the content of the bar.
struct BarOptions {
    int iconSize = kDefaultIconSize;  // in DIP
    bool nextToTray = false;  // next to the notification area
    bool showText = false;
    bool sameWidth = true;  // the buttons with text, as wide as the widest
    int maxButtonWidth = kDefaultMaxButtonWidth;  // with text
    std::wstring title;  // empty if not shown
    std::wstring titleFont;  // empty for the default font
    int titleSize = kDefaultTextSize;
    std::wstring textFont;  // of the item names, empty for the default font
    int textSize = kDefaultTextSize;
    // None if empty.
    std::optional<winrt::Windows::UI::Color> background;
    std::optional<winrt::Windows::UI::Color> titleColor;
    std::optional<winrt::Windows::UI::Color> textColor;
    std::optional<winrt::Windows::UI::Color> chevronBackground;
    std::optional<winrt::Windows::UI::Color> chevronHover;
    std::wstring chevronText;  // empty for the arrows
    std::wstring chevronFont;  // empty for the default font
    MenuWidths menuWidths;
    // None for the default: normal.
    std::optional<winrt::Windows::UI::Text::FontWeight> titleWeight;
    std::optional<winrt::Windows::UI::Text::FontWeight> textWeight;
    bool titleItalic = false;
    bool textItalic = false;
    std::wstring name;  // of the bar, for its title and Edit bar
    bool titleText = false;  // name from Title › Text
    bool editMenu = false;
    std::wstring editCommand;  // empty for File Explorer
    GripperStyle gripperStyle = GripperStyle::None;
    std::wstring gripperText;  // for Custom
    std::wstring gripperFont;  // for Custom, empty for the default
    int endSpacing = 0;
};

// #RRGGBB or #AARRGGBB, the # optional. None if empty or not a color.
static std::optional<winrt::Windows::UI::Color> ParseColor(PCWSTR text) {
    std::wstring hex = text;
    if (hex.starts_with(L'#'))
        hex.erase(0, 1);
    if ((hex.size() != 6 && hex.size() != 8) ||
        hex.find_first_not_of(L"0123456789abcdefABCDEF") != std::wstring::npos)
        return std::nullopt;
    auto value = static_cast<uint32_t>(std::wcstoul(hex.c_str(), nullptr, 16));
    if (hex.size() == 6)
        value |= 0xFF000000;  // opaque
    return winrt::Windows::UI::Color{
        .A = static_cast<uint8_t>(value >> 24),
        .R = static_cast<uint8_t>(value >> 16),
        .G = static_cast<uint8_t>(value >> 8),
        .B = static_cast<uint8_t>(value)};
}

static std::optional<winrt::Windows::UI::Color> LoadColorSetting(
    PCWSTR name) {
    auto text = WindhawkUtils::StringSetting::make(name);
    auto color = ParseColor(text);
    if (*text.get() && !color)
        Wh_Log(L"%s %s is not #RRGGBB or #AARRGGBB", name, text.get());
    return color;
}

static std::wstring LoadStringSetting(PCWSTR name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

// None for normal, the default.
static std::optional<winrt::Windows::UI::Text::FontWeight> LoadWeightSetting(
    PCWSTR name) {
    static constexpr std::pair<PCWSTR, uint16_t> kWeights[] = {
        {L"thin", 100},     {L"extraLight", 200}, {L"light", 300},
        {L"semiLight", 350}, {L"medium", 500},     {L"semiBold", 600},
        {L"bold", 700},     {L"extraBold", 800},  {L"black", 900},
    };
    auto value = LoadStringSetting(name);
    for (auto const& [weightName, weight] : kWeights) {
        if (value == weightName)
            return winrt::Windows::UI::Text::FontWeight{weight};
    }
    return std::nullopt;
}

static BarOptions LoadBarOptions() {
    BarOptions options;
    if (int size = Wh_GetIntSetting(L"IconSize"); size > 0)
        options.iconSize = std::min(size, kMaxIconSize);
    options.nextToTray = LoadStringSetting(L"Position") == L"notificationArea";
    options.showText = Wh_GetIntSetting(L"ItemNames.Show");
    options.sameWidth = LoadStringSetting(L"ItemNames.Width") != L"autosize";
    if (int width = Wh_GetIntSetting(L"ItemNames.MaxWidth"); width > 0)
        options.maxButtonWidth = width;
    // At least the icon and its margins: the name is then cut whole.
    int minWidth = options.iconSize + static_cast<int>(2 * kButtonPadding);
    if (options.maxButtonWidth < minWidth) {
        Wh_Log(L"Max width %d is below its minimum, %d is used instead",
               options.maxButtonWidth, minWidth);
        options.maxButtonWidth = minWidth;
    }
    options.titleFont = LoadStringSetting(L"Title.FontFamily");
    if (int size = Wh_GetIntSetting(L"Title.FontSize"); size > 0)
        options.titleSize = size;
    options.textFont = LoadStringSetting(L"ItemNames.FontFamily");
    if (int size = Wh_GetIntSetting(L"ItemNames.FontSize"); size > 0)
        options.textSize = size;
    options.background = LoadColorSetting(L"BackgroundColor");
    options.titleColor = LoadColorSetting(L"Title.FontColor");
    options.textColor = LoadColorSetting(L"ItemNames.FontColor");
    options.chevronBackground = LoadColorSetting(L"Chevron.BackgroundColor");
    options.chevronHover = LoadColorSetting(L"Chevron.HoverColor");
    options.chevronText = LoadStringSetting(L"Chevron.Custom");
    options.chevronFont = LoadStringSetting(L"Chevron.CustomFontFamily");
    auto& widths = options.menuWidths;
    widths.min = std::max(Wh_GetIntSetting(L"Chevron.MenuMinWidth"), 0);
    widths.max = std::max(Wh_GetIntSetting(L"Chevron.MenuMaxWidth"), 0);
    widths.submenuMin =
        std::max(Wh_GetIntSetting(L"Chevron.SubmenuMinWidth"), 0);
    widths.submenuMax =
        std::max(Wh_GetIntSetting(L"Chevron.SubmenuMaxWidth"), 0);
    for (auto [name, width] : {std::pair{L"Menu", &widths.max},
                               std::pair{L"Submenu", &widths.submenuMax}}) {
        int lowest = kMenuFrameWidth + kMenuMinTextWidth;
        if (*width && *width < lowest) {
            Wh_Log(L"%s max width %d is below its minimum, %d is used instead",
                   name, *width, lowest);
            *width = lowest;
        }
    }
    options.titleWeight = LoadWeightSetting(L"Title.Weight");
    options.textWeight = LoadWeightSetting(L"ItemNames.Weight");
    options.titleItalic = Wh_GetIntSetting(L"Title.Italic");
    options.textItalic = Wh_GetIntSetting(L"ItemNames.Italic");
    options.editMenu = Wh_GetIntSetting(L"EditMenu.Enabled");
    options.editCommand = LoadStringSetting(L"EditMenu.Command");
    options.endSpacing = Wh_GetIntSetting(L"EndSpacing");

    static constexpr std::pair<PCWSTR, GripperStyle> kGripperStyles[] = {
        {L"windows98", GripperStyle::Windows98},
        {L"windowsXP", GripperStyle::WindowsXP},
        {L"modern", GripperStyle::Modern},
        {L"custom", GripperStyle::Custom},
    };
    auto style = LoadStringSetting(L"Grippers.Style");
    for (auto const& [styleName, value] : kGripperStyles) {
        if (style == styleName)
            options.gripperStyle = value;
    }
    options.gripperText = LoadStringSetting(L"Grippers.Custom");
    options.gripperFont = LoadStringSetting(L"Grippers.CustomFontFamily");
    if (options.gripperStyle == GripperStyle::Custom &&
        options.gripperText.empty())
        options.gripperStyle = GripperStyle::None;

    // Title › Text, or the name File Explorer gives the directory.
    options.name = LoadStringSetting(L"Title.Text");
    options.titleText = !options.name.empty();
    if (!options.titleText) {
        auto path = GetQuickLaunchPath();
        options.name = DisplayName(path, PathFindFileNameW(path.c_str()));
    } else {
        // Cut after kMaxTitleLength characters, never inside one.
        size_t end = 0;
        for (size_t count = 0;
             end < options.name.size() && count < kMaxTitleLength; ++count) {
            bool pair = IS_HIGH_SURROGATE(options.name[end]) &&
                        end + 1 < options.name.size();
            end += pair ? 2 : 1;
        }
        options.name.resize(end);
    }
    if (Wh_GetIntSetting(L"Title.Show"))
        options.title = options.name;
    return options;
}

// A 32 bits bitmap of size by size pixels, from the top row down.
static BITMAPINFO IconBitmapInfo(int size) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;  // top-down
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    return info;
}

// Can block if the item, or the target of a shortcut, is on a slow network
// location, so it never runs on the taskbar's thread.
static void LoadIconPixels(Item& item, int size) {
    winrt::com_ptr<IShellItemImageFactory> factory;
    HBITMAP bitmap = nullptr;
    if (FAILED(SHCreateItemFromParsingName(item.path.c_str(), nullptr,
                                           IID_PPV_ARGS(factory.put()))) ||
        FAILED(factory->GetImage({size, size}, SIIGBF_ICONONLY, &bitmap))) {
        Wh_Log(L"No icon for %s", item.path.c_str());
        return;
    }

    auto& pixels = item.pixels;
    pixels.resize(size * size * 4);
    item.iconSize = size;
    BITMAPINFO info = IconBitmapInfo(size);
    HDC dc = GetDC(nullptr);
    GetDIBits(dc, bitmap, 0, size, pixels.data(), &info, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    DeleteObject(bitmap);

    // The Shell returns straight alpha, WriteableBitmap expects premultiplied.
    for (size_t i = 0; i < pixels.size(); ++i)
        if (i % 4 != 3)
            pixels[i] = pixels[i] * pixels[i | 3] / 255;
}

// Opening an item or its menu can block, so it gets its own thread. It holds
// no reference to this module: Wh_ModUninit waits for it instead. False if the
// thread could not start.
static bool RunOnNewThread(std::function<void()> proc) {
    auto thread = [](void* parameter) -> DWORD {
        std::unique_ptr<std::function<void()>> proc(
            static_cast<std::function<void()>*>(parameter));
        HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        (*proc)();
        if (SUCCEEDED(hr))
            CoUninitialize();
        return 0;
    };
    std::lock_guard lock(g_threadsMutex);
    if (g_unloading)
        return false;
    // Forget the threads that have ended.
    std::erase_if(g_threads, [](HANDLE handle) {
        if (WaitForSingleObject(handle, 0) != WAIT_OBJECT_0)
            return false;
        CloseHandle(handle);
        return true;
    });
    auto parameter = new std::function<void()>(std::move(proc));
    HANDLE handle = CreateThread(nullptr, 0, thread, parameter, 0, nullptr);
    if (!handle) {
        delete parameter;  // otherwise deleted by the thread
        return false;
    }
    g_threads.push_back(handle);
    return true;
}

// Closes the menus and dialogs of the threads of RunOnNewThread, such as Rename
// or an error of Windows on opening an item, then waits for these threads. Lets
// no other start.
static void StopThreads() {
    std::vector<HANDLE> threads;
    {
        std::lock_guard lock(g_threadsMutex);
        g_unloading = true;
        threads.swap(g_threads);
    }
    for (HANDLE handle : threads) {
        EnumThreadWindows(
            GetThreadId(handle),
            [](HWND window, LPARAM) -> BOOL {
                PostMessageW(window, WM_CANCELMODE, 0, 0);  // ends a menu
                WCHAR name[8];
                if (GetClassNameW(window, name, ARRAYSIZE(name)) &&
                    wcscmp(name, L"#32770") == 0)  // a dialog
                    PostMessageW(window, WM_COMMAND, IDCANCEL, 0);
                return TRUE;
            },
            0);
    }
    for (HANDLE handle : threads) {
        WaitForSingleObject(handle, INFINITE);
        CloseHandle(handle);
    }
}

static void Launch(std::wstring const& path) {
    // Other items start in the Quick Launch directory, as when opened from File
    // Explorer. A shortcut keeps its Start in directory, or else the one of
    // Explorer.
    bool shortcut = _wcsicmp(PathFindExtensionW(path.c_str()), L".lnk") == 0;
    std::wstring directory = path;
    PathRemoveFileSpecW(directory.data());
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOASYNC;  // this thread ends right after
    info.lpFile = path.c_str();
    info.lpDirectory = shortcut ? nullptr : directory.c_str();
    info.nShow = SW_SHOWNORMAL;
    ShellExecuteExW(&info);
}

// A std::function<bool(UINT, WPARAM, LPARAM)> on the owner window, given its
// messages first: true if it handled one.
constexpr WCHAR kMenuHandlerProperty[] = L"QuickLaunchMenuHandler";

// The owner of the chevron's menu while it is open, and when it last closed.
// A click on the chevron while its menu is open closes it rather than opening
// it again.
static std::atomic<HWND> g_chevronMenuOwner;
static std::atomic<DWORD> g_chevronMenuClosed;

// Submenus such as "Send to" are filled and drawn by the menu's own handlers,
// through the messages of the owner window.
static LRESULT CALLBACK MenuOwnerProc(HWND window, UINT message, WPARAM wParam,
                                      LPARAM lParam, UINT_PTR, DWORD_PTR) {
    if (auto handler =
            static_cast<std::function<bool(UINT, WPARAM, LPARAM)>*>(
                GetPropW(window, kMenuHandlerProperty));
        handler && (*handler)(message, wParam, lParam))
        return 0;
    auto menu = reinterpret_cast<IContextMenu*>(
        GetWindowLongPtrW(window, GWLP_USERDATA));
    if (menu && (message == WM_INITMENUPOPUP || message == WM_DRAWITEM ||
                 message == WM_MEASUREITEM || message == WM_MENUCHAR)) {
        winrt::com_ptr<IContextMenu3> menu3;
        LRESULT result = 0;
        if (SUCCEEDED(menu->QueryInterface(IID_PPV_ARGS(menu3.put()))) &&
            SUCCEEDED(menu3->HandleMenuMsg2(message, wParam, lParam, &result)))
            return result;
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

// The texts of the mod, in the language of Windows.
struct Texts {
    LANGID language;
    PCWSTR editBefore;  // Edit bar: the text before the name of the bar
    PCWSTR editAfter;   // and after it
    PCWSTR editQuickLaunch;  // Edit bar without Title › Text, or null to use
                             // the name of the directory
    PCWSTR rename;      // the title of the Rename dialog
    PCWSTR newName;     // its label
    WORD newNameWidth;  // in dialog units
    PCWSTR cancel;
    PCWSTR empty;       // the submenu of an empty folder
};

// English for the languages missing here.
static Texts const& LocalTexts() {
    static constexpr Texts kTexts[] = {
        {LANG_ENGLISH, L"Edit ", L" bar", nullptr, L"Rename", L"&New name:",
         44, L"Cancel", L"(Empty)"},
        {LANG_FRENCH, L"Modifier la barre ", L"",
         L"Modifier la barre de &lancement rapide", L"Renommer",
         L"&Nouveau nom :", 52, L"Annuler", L"(Vide)"},
    };
    LANGID language = PRIMARYLANGID(GetUserDefaultUILanguage());
    for (auto const& texts : kTexts) {
        if (texts.language == language)
            return texts;
    }
    return kTexts[0];
}

// The Rename dialog of Open-Shell, in dialog units. Its template is built in
// memory: a mod has no resources.
constexpr int kRenameLabelId = 100;
constexpr int kRenameEditId = 101;

static std::vector<WORD> RenameDialogTemplate() {
    Texts const& texts = LocalTexts();
    std::vector<WORD> data;
    auto word = [&](WORD value) { data.push_back(value); };
    auto dword = [&](DWORD value) {
        word(LOWORD(value));
        word(HIWORD(value));
    };
    auto string = [&](PCWSTR text) {
        do
            word(*text);
        while (*text++);
    };

    // DLGTEMPLATEEX
    word(1);       // version
    word(0xFFFF);  // extended template
    dword(0);      // help ID
    dword(WS_EX_TOPMOST);
    dword(DS_SETFONT | DS_MODALFRAME | DS_SETFOREGROUND | DS_FIXEDSYS |
          WS_POPUP | WS_CAPTION | WS_SYSMENU);
    word(4);  // controls
    for (WORD value : {0, 0, 227, 54})  // x, y, width, height
        word(value);
    word(0);  // no menu
    word(0);  // default class
    string(texts.rename);
    word(8);                                 // point size
    word(FW_NORMAL);                         // weight
    word(MAKEWORD(FALSE, DEFAULT_CHARSET));  // italic, charset
    string(L"MS Shell Dlg");

    // DLGITEMTEMPLATEEX, each aligned on a DWORD.
    auto control = [&](DWORD style, std::initializer_list<WORD> rect, DWORD id,
                       WORD classAtom, PCWSTR text) {
        if (data.size() % 2)
            word(0);
        dword(0);  // help ID
        dword(0);  // extended style
        dword(WS_CHILD | WS_VISIBLE | style);
        for (WORD value : rect)
            word(value);
        dword(id);
        word(0xFFFF);  // predefined class
        word(classAtom);
        string(text);
        word(0);  // no creation data
    };
    // The box of the name follows its label, up to the right margin.
    WORD labelWidth = texts.newNameWidth;
    WORD editX = 7 + labelWidth + 5;
    control(SS_LEFT | SS_CENTERIMAGE | WS_GROUP, {7, 7, labelWidth, 14},
            kRenameLabelId, 0x0082, texts.newName);
    control(ES_LEFT | ES_AUTOHSCROLL | WS_BORDER | WS_TABSTOP,
            {editX, 7, static_cast<WORD>(219 - editX), 14}, kRenameEditId,
            0x0081, L"");
    control(BS_DEFPUSHBUTTON | WS_TABSTOP, {116, 33, 50, 14}, IDOK, 0x0080,
            L"OK");
    control(BS_PUSHBUTTON | WS_TABSTOP, {170, 33, 50, 14}, IDCANCEL, 0x0080,
            texts.cancel);
    return data;
}

struct RenameDialogData {
    std::wstring name;
    size_t selectionEnd;  // the part of the name selected first
    POINT point;          // the click on the bar
};

static INT_PTR CALLBACK RenameDialogProc(HWND dialog, UINT message,
                                         WPARAM wParam, LPARAM lParam) {
    auto data = reinterpret_cast<RenameDialogData*>(
        GetWindowLongPtrW(dialog, DWLP_USER));
    if (message == WM_INITDIALOG) {
        data = reinterpret_cast<RenameDialogData*>(lParam);
        SetWindowLongPtrW(dialog, DWLP_USER, lParam);
        if (g_unloading) {  // too late for StopThreads to close it
            EndDialog(dialog, IDCANCEL);
            return TRUE;
        }
        HWND edit = GetDlgItem(dialog, kRenameEditId);
        SetWindowTextW(edit, data->name.c_str());

        // Against the bar at the click, in the work area of its monitor: above
        // the taskbar at the bottom of the screen, below it at the top.
        RECT rect{};
        GetWindowRect(dialog, &rect);
        int width = rect.right - rect.left;
        int height = rect.bottom - rect.top;
        MONITORINFO monitor{};
        monitor.cbSize = sizeof(monitor);
        GetMonitorInfoW(MonitorFromPoint(data->point, MONITOR_DEFAULTTONEAREST),
                        &monitor);
        RECT const& work = monitor.rcWork;
        int x = std::clamp<int>(data->point.x - width / 2, work.left,
                                work.right - width);
        int y = std::clamp<int>(data->point.y - height, work.top,
                                work.bottom - height);
        SetWindowPos(dialog, nullptr, x, y, 0, 0, SWP_NOZORDER | SWP_NOSIZE);

        SetFocus(edit);
        SendMessageW(edit, EM_SETSEL, 0, data->selectionEnd);
        return FALSE;  // the focus is set
    }
    if (message == WM_COMMAND && LOWORD(wParam) == IDOK) {
        HWND edit = GetDlgItem(dialog, kRenameEditId);
        std::wstring text(GetWindowTextLengthW(edit) + 1, L'\0');
        text.resize(
            GetWindowTextW(edit, text.data(), static_cast<int>(text.size())));
        data->name = text;
        EndDialog(dialog, IDOK);
        return TRUE;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == IDCANCEL) {
        EndDialog(dialog, IDCANCEL);
        return TRUE;
    }
    return FALSE;
}

// Shows the Rename dialog with name, its first selectionEnd characters
// selected. Returns the name typed, or nothing if canceled.
static std::optional<std::wstring> AskNewName(HWND owner,
                                              std::wstring const& name,
                                              size_t selectionEnd,
                                              POINT point) {
    RenameDialogData data{
        .name = name, .selectionEnd = selectionEnd, .point = point};
    auto dialogTemplate = RenameDialogTemplate();
    if (DialogBoxIndirectParamW(
            GetModuleHandleW(nullptr),
            reinterpret_cast<LPCDLGTEMPLATEW>(dialogTemplate.data()), owner,
            RenameDialogProc, reinterpret_cast<LPARAM>(&data)) != IDOK)
        return std::nullopt;
    return data.name;
}

// Rename in the menu needs a folder view to edit the name in place, which the
// bar does not have: the name is asked in the Rename dialog, then the item
// renamed as File Explorer would, with its undo.
static void RenameItem(HWND owner, IShellItem* item, std::wstring const& path,
                       POINT point) {
    PWSTR editingName = nullptr;
    if (FAILED(item->GetDisplayName(SIGDN_PARENTRELATIVEEDITING, &editingName)))
        return;
    std::wstring oldEdit = editingName;
    CoTaskMemFree(editingName);

    // The name to edit is without the extensions File Explorer hides, as .lnk,
    // and maybe localized. A hidden extension is added back to the new name.
    // Visible, it is left out of the selection.
    std::wstring oldName = PathFindFileNameW(path.c_str());
    std::wstring extension =
        IsDirectory(path) ? L"" : PathFindExtensionW(oldName.c_str());
    bool extensionShown =
        oldEdit.size() >= extension.size() &&
        _wcsicmp(oldEdit.c_str() + oldEdit.size() - extension.size(),
                 extension.c_str()) == 0;
    auto newEdit = AskNewName(owner, oldEdit,
                              oldEdit.size() -
                                  (extensionShown ? extension.size() : 0),
                              point);
    if (!newEdit || newEdit->empty() || *newEdit == oldEdit)
        return;
    std::wstring newName = *newEdit + (extensionShown ? L"" : extension);

    // Name conflicts and invalid names show File Explorer's messages.
    SetRenaming(oldName, newName);
    winrt::com_ptr<IFileOperation> operation;
    BOOL aborted = TRUE;
    bool failed =
        FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(operation.put()))) ||
        FAILED(operation->SetOwnerWindow(owner)) ||
        FAILED(operation->SetOperationFlags(FOF_ALLOWUNDO |
                                            FOFX_ADDUNDORECORD)) ||
        FAILED(operation->RenameItem(item, newName.c_str(), nullptr)) ||
        FAILED(operation->PerformOperations()) ||
        FAILED(operation->GetAnyOperationsAborted(&aborted)) || aborted;

    // The new name takes the place of the old one in the bar, unless a reload
    // has already done it.
    std::wstring newPath =
        path.substr(0, path.size() - oldName.size()) + newName;
    if (failed ||
        GetFileAttributesW(newPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        SetRenaming({}, {});
        return;
    }
    auto order = LoadOrder();
    auto saved = std::find(order.begin(), order.end(), oldName);
    if (saved != order.end() &&
        std::find(order.begin(), order.end(), newName) == order.end()) {
        *saved = newName;
        SaveOrder(order);
    }
    SetRenaming({}, {});
}

// Edit bar, in the menu of an item: its text, and its command, empty for File
// Explorer.
struct EditEntry {
    std::wstring text;
    std::wstring command;
};

// None if Edit bar is off.
using EditCommand = std::optional<EditEntry>;

// Edit <name> bar in the language of Windows, its name accessed with its first
// letter. Without Title › Text, the language may name the Quick Launch bar.
static std::wstring EditText(std::wstring const& name, bool titleText) {
    Texts const& texts = LocalTexts();
    if (!titleText && texts.editQuickLaunch)
        return texts.editQuickLaunch;
    std::wstring text = texts.editBefore + std::wstring(L"&");
    for (wchar_t c : name)
        text += c == L'&' ? L"&&" : std::wstring(1, c);
    return text + texts.editAfter;
}

// The Quick Launch directory in File Explorer, or the command of the settings,
// its environment variables expanded, started in that directory.
static void RunEditCommand(std::wstring const& command) {
    std::wstring directory = GetQuickLaunchPath();
    if (command.empty()) {
        Launch(directory);
        return;
    }
    std::wstring line(32768, L'\0');
    DWORD length = ExpandEnvironmentStringsW(command.c_str(), line.data(),
                                             static_cast<DWORD>(line.size()));
    if (!length || length > line.size())
        line = command;
    else
        line.resize(length - 1);
    // The program, maybe quoted, then its arguments.
    std::wstring arguments = PathGetArgsW(line.c_str());
    std::wstring program = line;
    PathRemoveArgsW(program.data());
    PathUnquoteSpacesW(program.data());
    program.resize(wcslen(program.c_str()));
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
    info.lpFile = program.c_str();
    info.lpParameters = arguments.empty() ? nullptr : arguments.c_str();
    info.lpDirectory = directory.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info))
        Wh_Log(L"Edit command failed (%lu): %s", GetLastError(), line.c_str());
}

// An item's menu, its command chosen, not run yet.
struct ItemCommand {
    std::wstring path;
    EditCommand edit;  // adds Edit bar to the menu with Shift
    winrt::com_ptr<IShellItem> item;
    winrt::com_ptr<IContextMenu> menu;
    HMENU popup = nullptr;
    UINT id = 0;  // 0 if none was chosen

    ItemCommand() = default;
    ItemCommand(ItemCommand const&) = delete;
    ItemCommand& operator=(ItemCommand const&) = delete;
    ~ItemCommand() {
        if (popup)
            DestroyMenu(popup);
    }
};

constexpr UINT kFirstCommandId = 1;
constexpr UINT kLastCommandId = 0x7FFF;
constexpr UINT kEditCommandId = kLastCommandId + 1;  // after the Shell's

// Whether a Shell command of the menu of an item has this verb.
static bool IsVerb(IContextMenu* menu, UINT id, wchar_t const* verb) {
    WCHAR name[64]{};
    return id >= kFirstCommandId && id <= kLastCommandId &&
           SUCCEEDED(menu->GetCommandString(
               id - kFirstCommandId, GCS_VERBW, nullptr,
               reinterpret_cast<LPSTR>(name), ARRAYSIZE(name))) &&
           _wcsicmp(name, verb) == 0;
}

// Adds Edit bar in its own group before Properties, or at the end without it.
static void AddEditCommand(HMENU popup, IContextMenu* menu,
                           std::wstring const& text) {
    int count = GetMenuItemCount(popup);
    for (int i = 0; i < count; i++) {
        if (IsVerb(menu, GetMenuItemID(popup, i), L"properties")) {
            InsertMenuW(popup, i, MF_BYPOSITION | MF_STRING, kEditCommandId,
                        text.c_str());
            InsertMenuW(popup, i + 1, MF_BYPOSITION | MF_SEPARATOR, 0, nullptr);
            return;
        }
    }
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING, kEditCommandId, text.c_str());
}

// Shows the menu of an item. With TPM_RECURSE in flags, over another menu.
static void ChooseItemCommand(HWND owner, std::wstring const& path,
                              POINT point, UINT flags, ItemCommand& command) {
    command.path = path;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           IID_PPV_ARGS(command.item.put()))) ||
        FAILED(command.item->BindToHandler(nullptr, BHID_SFUIObject,
                                           IID_PPV_ARGS(command.menu.put()))))
        return;

    command.popup = CreatePopupMenu();
    if (!command.popup)
        return;
    bool shift = GetAsyncKeyState(VK_SHIFT) < 0;
    // CMF_CANRENAME adds Rename to the menu.
    UINT menuFlags = CMF_NORMAL | CMF_ITEMMENU | CMF_CANRENAME |
                     (shift ? CMF_EXTENDEDVERBS : 0);
    if (FAILED(command.menu->QueryContextMenu(command.popup, 0,
                                              kFirstCommandId, kLastCommandId,
                                              menuFlags)))
        return;
    if (shift && command.edit)
        AddEditCommand(command.popup, command.menu.get(), command.edit->text);
    SetWindowLongPtrW(owner, GWLP_USERDATA,
                      reinterpret_cast<LONG_PTR>(command.menu.get()));
    // Without the foreground, the menu would not close on a click outside.
    SetForegroundWindow(owner);
    UINT id = TrackPopupMenuEx(command.popup,
                               TPM_RETURNCMD | TPM_RIGHTBUTTON | flags,
                               point.x, point.y, owner, nullptr);
    SetWindowLongPtrW(owner, GWLP_USERDATA, 0);
    if (id >= kFirstCommandId)
        command.id = id;
}

static void RunItemCommand(HWND owner, ItemCommand const& command,
                           POINT point) {
    if (!command.id)
        return;
    if (command.id == kEditCommandId) {
        RunEditCommand(command.edit->command);
        return;
    }
    if (IsVerb(command.menu.get(), command.id, L"rename")) {
        RenameItem(owner, command.item.get(), command.path, point);
        return;
    }
    CMINVOKECOMMANDINFO info{};
    info.cbSize = sizeof(info);
    if (GetAsyncKeyState(VK_SHIFT) < 0)
        info.fMask = CMIC_MASK_SHIFT_DOWN;  // e.g. permanent delete
    info.hwnd = owner;
    info.lpVerb = MAKEINTRESOURCEA(command.id - kFirstCommandId);
    info.nShow = SW_SHOWNORMAL;
    command.menu->InvokeCommand(&info);
}

static void TrackItemMenu(HWND owner, std::wstring const& path,
                          POINT point, EditCommand const& edit) {
    ItemCommand command;
    command.edit = edit;
    ChooseItemCommand(owner, path, point, 0, command);
    RunItemCommand(owner, command, point);
}

// Runs a menu on this thread, with an owner window that is never shown,
// placed at point so that dialogs open on that monitor.
static void RunMenuThread(POINT point, std::function<void(HWND)> const& track) {
    // Cut and Copy need OLE, not only COM.
    if (FAILED(OleInitialize(nullptr)))
        return;

    HWND owner = CreateWindowExW(WS_EX_TOOLWINDOW, L"Static", nullptr, WS_POPUP,
                                 point.x, point.y, 0, 0, nullptr, nullptr,
                                 nullptr, nullptr);
    // Once the mod unloads, no menu opens: StopThreads may have missed it.
    if (owner && !g_unloading &&
        SetWindowSubclass(owner, MenuOwnerProc, 0, 0)) {
        // Commands that continue in the background hold a reference to this
        // thread. The last release wakes up GetMessage.
        LONG references = 0;
        winrt::com_ptr<IUnknown> threadRef;
        if (SUCCEEDED(SHCreateThreadRef(&references, threadRef.put())))
            SHSetThreadRef(threadRef.get());
        track(owner);
        SHSetThreadRef(nullptr);
        threadRef = nullptr;
        MSG message;
        while (InterlockedCompareExchange(&references, 0, 0) > 0 &&
               GetMessageW(&message, nullptr, 0, 0) > 0) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        RemoveWindowSubclass(owner, MenuOwnerProc, 0);
    }
    if (owner)
        DestroyWindow(owner);
    OleFlushClipboard();  // keeps what was copied after this thread ends
    OleUninitialize();
}

static void ShowItemMenu(std::wstring const& path, POINT point,
                         EditCommand const& edit) {
    RunMenuThread(point, [&](HWND owner) {
        TrackItemMenu(owner, path, point, edit);
    });
}

// On a right click: show runs on its own thread, at the pointer.
static void ShowMenuAtPointer(std::function<void(POINT)> show) {
    POINT point{};
    GetCursorPos(&point);
    RunOnNewThread([show = std::move(show), point] {
        show(point);
    });
}

// The entries of the chevron's menu and of the submenus of its folders.
struct LauncherMenu {
    UINT dpi = USER_DEFAULT_SCREEN_DPI;
    MenuWidths widths;
    int iconSize = 0;
    HFONT font = nullptr;  // of menus, to measure their names
    std::vector<std::wstring> paths;  // by item data - 1, also the ID
    std::vector<HMENU> menus;         // the menu and its submenus
    // Submenus of folders, filled when they first open.
    std::vector<std::pair<HMENU, std::wstring>> unfilled;
    std::vector<HBITMAP> bitmaps;

    LauncherMenu() = default;
    LauncherMenu(LauncherMenu const&) = delete;
    LauncherMenu& operator=(LauncherMenu const&) = delete;
    ~LauncherMenu() {
        for (HBITMAP bitmap : bitmaps)
            DeleteObject(bitmap);
        if (font)
            DeleteObject(font);
    }
};

// The width of a text in the font of menus, in pixels, or -1.
static int MenuTextWidth(LauncherMenu& launcher, std::wstring const& text) {
    if (!launcher.font) {
        NONCLIENTMETRICSW metrics{};
        metrics.cbSize = sizeof(metrics);
        if (SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS,
                                       sizeof(metrics), &metrics, 0,
                                       launcher.dpi))
            launcher.font = CreateFontIndirectW(&metrics.lfMenuFont);
    }
    HDC dc = launcher.font ? GetDC(nullptr) : nullptr;
    if (!dc)
        return -1;
    HGDIOBJ oldFont = SelectObject(dc, launcher.font);
    SIZE size{};
    GetTextExtentPoint32W(dc, text.c_str(), static_cast<int>(text.size()),
                          &size);
    SelectObject(dc, oldFont);
    ReleaseDC(nullptr, dc);
    return size.cx;
}

// The name of an entry, cut with "..." as in Windows 98 to fit a menu at most
// that wide, in pixels at 96 DPI, or 0: else a long one makes the menu as
// wide, and past 259 characters, a folder loses its arrow. An & is doubled, so
// that it is shown, not taken for a keyboard shortcut.
static std::wstring MenuText(LauncherMenu& launcher, std::wstring const& name,
                             int menuWidth) {
    std::wstring text = name;
    int maxWidth = MulDiv(menuWidth - kMenuFrameWidth, launcher.dpi,
                          USER_DEFAULT_SCREEN_DPI);
    if (menuWidth && MenuTextWidth(launcher, text) > maxWidth) {
        // The longest start of the name that fits with "...".
        size_t low = 0;
        size_t high = name.size();
        while (low < high) {
            size_t middle = (low + high + 1) / 2;
            if (MenuTextWidth(launcher, name.substr(0, middle) + L"...") <=
                maxWidth)
                low = middle;
            else
                high = middle - 1;
        }
        // Never inside a character.
        if (low && IS_HIGH_SURROGATE(name[low - 1]))
            --low;
        text = name.substr(0, low) + L"...";
    }
    std::wstring escaped;
    for (WCHAR c : text)
        escaped += c == L'&' ? L"&&" : std::wstring(1, c);
    return escaped;
}

// Makes a menu at least that wide, in pixels at 96 DPI: its widest name is
// padded with no-break spaces, which the menu measures but does not show. An
// entry drawn by the mod would do it too, but would lose the theme of the
// whole menu.
static void PadMenuToMinWidth(LauncherMenu& launcher, HMENU menu,
                              int menuWidth) {
    int minWidth = MulDiv(menuWidth - kMenuFrameWidth, launcher.dpi,
                          USER_DEFAULT_SCREEN_DPI);
    if (minWidth <= 0)
        return;
    int widest = -1;
    int widestWidth = 0;
    std::wstring widestText;
    for (int i = 0, count = GetMenuItemCount(menu); i < count; i++) {
        WCHAR buffer[512];
        int length =
            GetMenuStringW(menu, i, buffer, ARRAYSIZE(buffer), MF_BYPOSITION);
        std::wstring text(buffer, std::max(length, 0));
        std::wstring shown;  // a doubled & shows one
        for (size_t j = 0; j < text.size(); j++) {
            shown += text[j];
            if (text[j] == L'&' && j + 1 < text.size() && text[j + 1] == L'&')
                j++;
        }
        int width = MenuTextWidth(launcher, shown);
        if (width < 0)
            return;
        if (widest < 0 || width > widestWidth) {
            widest = i;
            widestWidth = width;
            widestText = std::move(text);
        }
    }
    int spaceWidth = MenuTextWidth(launcher, L"\u00A0");
    if (widest < 0 || widestWidth >= minWidth || spaceWidth <= 0)
        return;
    widestText.append(
        (minWidth - widestWidth + spaceWidth - 1) / spaceWidth, L'\u00A0');
    MENUITEMINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = MIIM_STRING;
    info.dwTypeData = widestText.data();
    SetMenuItemInfoW(menu, widest, TRUE, &info);
}

// An entry with its small icon and name, in a menu at most that wide. A folder
// opens a submenu; a shortcut to one, as in Windows 98, opens it in File
// Explorer like any other entry.
static void AppendLauncherEntry(LauncherMenu& launcher, HMENU menu, Item& item,
                                int menuWidth) {
    auto data = static_cast<UINT>(launcher.paths.size() + 1);
    launcher.paths.push_back(item.path);

    int size = launcher.iconSize;
    LoadIconPixels(item, size);
    // Menus blend a 32 bits bitmap with its premultiplied alpha.
    HBITMAP bitmap = nullptr;
    if (!item.pixels.empty()) {
        BITMAPINFO info = IconBitmapInfo(size);
        void* bits = nullptr;
        bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits,
                                  nullptr, 0);
        if (bitmap) {
            memcpy(bits, item.pixels.data(), item.pixels.size());
            launcher.bitmaps.push_back(bitmap);
        }
    }

    std::wstring text = MenuText(launcher, item.displayName, menuWidth);
    MENUITEMINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = MIIM_ID | MIIM_STRING | MIIM_BITMAP | MIIM_DATA;
    info.wID = data;
    info.dwItemData = data;
    info.dwTypeData = text.data();
    info.hbmpItem = bitmap;
    if (IsDirectory(item.path)) {
        if (HMENU submenu = CreatePopupMenu()) {
            info.fMask |= MIIM_SUBMENU;
            info.hSubMenu = submenu;
            launcher.menus.push_back(submenu);
            launcher.unfilled.emplace_back(submenu, item.path);
        }
    }
    InsertMenuItemW(menu, GetMenuItemCount(menu), TRUE, &info);
}

// As in the Start menu of Windows 98: the folders first, then the files, each
// by name, without the hidden ones, or "(Empty)".
static void FillFolderMenu(LauncherMenu& launcher, HMENU menu,
                           std::wstring const& folder) {
    std::vector<std::pair<bool, Item>> entries;  // folder first
    ForEachEntry(folder, [&](WIN32_FIND_DATAW const& data) {
        std::wstring path = folder + L"\\" + data.cFileName;
        entries.emplace_back(
            (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0,
            Item{.path = path,
                 .name = data.cFileName,
                 .displayName = DisplayName(path, data.cFileName)});
    });

    std::sort(entries.begin(), entries.end(),
              [](auto const& a, auto const& b) {
                  if (a.first != b.first)
                      return a.first;
                  return StrCmpLogicalW(a.second.displayName.c_str(),
                                        b.second.displayName.c_str()) < 0;
              });
    if (entries.empty())
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, LocalTexts().empty);
    for (auto& entry : entries)
        AppendLauncherEntry(launcher, menu, entry.second,
                            launcher.widths.submenuMax);
    PadMenuToMinWidth(launcher, menu, launcher.widths.submenuMin);
}

// The buttons hidden by a negative end spacing, as a menu of their small icons
// and names, as the chevron of Windows 98 showed them. Choosing one opens it,
// and a folder shows its content in a submenu. As then, the menu opens above
// the chevron, from its top left corner, or below it if there is no room; on a
// vertical taskbar, below it first. The chevron is in screen pixels. A right
// click on an entry shows its menu over this one; the command chosen there
// runs once both are closed, after closed is called.
static void TrackHiddenItemsMenu(HWND owner, std::vector<Item>& items,
                                 UINT dpi, RECT chevron, bool vertical,
                                 EditCommand const& edit, MenuWidths widths,
                                 std::function<void()> const& closed) {
    HMENU menu = CreatePopupMenu();
    if (!menu)
        return;
    LauncherMenu launcher;
    launcher.dpi = dpi;
    launcher.widths = widths;
    launcher.iconSize = GetSystemMetricsForDpi(SM_CXSMICON, dpi);
    launcher.menus.push_back(menu);
    for (auto& item : items)
        AppendLauncherEntry(launcher, menu, item, launcher.widths.max);
    PadMenuToMinWidth(launcher, menu, launcher.widths.min);

    // Called by MenuOwnerProc. Messages about other menus, such as the
    // submenus of an item's menu, are left to it.
    std::unique_ptr<ItemCommand> command;
    POINT commandPoint{};
    std::function<bool(UINT, WPARAM, LPARAM)> handler =
        [&](UINT message, WPARAM wParam, LPARAM lParam) {
            if (message == WM_INITMENUPOPUP) {
                auto popup = reinterpret_cast<HMENU>(wParam);
                auto unfilled = std::find_if(
                    launcher.unfilled.begin(), launcher.unfilled.end(),
                    [popup](auto const& entry) {
                        return entry.first == popup;
                    });
                if (unfilled == launcher.unfilled.end())
                    return false;
                std::wstring folder = std::move(unfilled->second);
                launcher.unfilled.erase(unfilled);
                FillFolderMenu(launcher, popup, folder);
                return true;
            }
            if (message == WM_MENURBUTTONUP) {
                auto popup = reinterpret_cast<HMENU>(lParam);
                if (std::find(launcher.menus.begin(), launcher.menus.end(),
                              popup) == launcher.menus.end())
                    return false;
                MENUITEMINFOW info{};
                info.cbSize = sizeof(info);
                info.fMask = MIIM_DATA;
                if (command ||
                    !GetMenuItemInfoW(popup, static_cast<UINT>(wParam), TRUE,
                                      &info) ||
                    !info.dwItemData)
                    return true;  // e.g. (Empty)
                auto chosen = std::make_unique<ItemCommand>();
                chosen->edit = edit;
                GetCursorPos(&commandPoint);
                ChooseItemCommand(owner, launcher.paths[info.dwItemData - 1],
                                  commandPoint, TPM_RECURSE, *chosen);
                if (chosen->id) {
                    command = std::move(chosen);
                    EndMenu();  // closes this menu too
                }
                return true;
            }
            return false;
        };
    SetPropW(owner, kMenuHandlerProperty, &handler);

    POINT point = {chevron.left, vertical ? chevron.bottom : chevron.top};
    // Without the foreground, the menu would not close on a click outside.
    SetForegroundWindow(owner);
    // Without TPM_RIGHTBUTTON, a right click is not a choice but a menu.
    UINT flags = TPM_RETURNCMD | TPM_LEFTALIGN | TPM_VERTICAL |
                 (vertical ? TPM_TOPALIGN : TPM_BOTTOMALIGN);
    TPMPARAMS params{sizeof(params), chevron};  // never covered
    g_chevronMenuOwner = owner;
    UINT id = TrackPopupMenuEx(menu, flags, point.x, point.y, owner, &params);
    g_chevronMenuOwner = nullptr;
    g_chevronMenuClosed = GetTickCount();
    closed();
    RemovePropW(owner, kMenuHandlerProperty);
    DestroyMenu(menu);  // and its submenus

    if (command)
        RunItemCommand(owner, *command, commandPoint);
    else if (id && id <= launcher.paths.size())
        Launch(launcher.paths[id - 1]);
}

static void ShowHiddenItemsMenu(std::vector<Item> items, UINT dpi,
                                RECT chevron, bool vertical,
                                EditCommand const& edit, MenuWidths widths,
                                std::function<void()> const& closed) {
    POINT point = {chevron.left, vertical ? chevron.bottom : chevron.top};
    RunMenuThread(point, [&](HWND owner) {
        TrackHiddenItemsMenu(owner, items, dpi, chevron, vertical, edit,
                             widths, closed);
    });
}

// ============================================================
// Taskbar access
// ============================================================

static HWND FindTaskbarWindow() {
    HWND window = nullptr;
    while ((window =
                FindWindowExW(nullptr, window, L"Shell_TrayWnd", nullptr))) {
        DWORD processId = 0;
        GetWindowThreadProcessId(window, &processId);
        if (processId == GetCurrentProcessId())
            break;
    }
    return window;
}

static const UINT g_dispatchMessage =
    RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

// One call of RunFromWindowThread. Calls from two threads can overlap: each
// installs its hook, and each hook sees both messages, so a call is marked done
// by the first hook that runs it. The hooks all run on the window's thread.
struct DispatchCall {
    std::function<void()> const* proc;
    bool done = false;
};

// Runs proc on the window's thread and waits for it.
static void RunFromWindowThread(HWND window,
                                std::function<void()> const& proc) {
    DWORD threadId = GetWindowThreadProcessId(window, nullptr);
    if (!threadId || !g_dispatchMessage)
        return;

    // The hook sees every message sent on that thread. lParam is only ours when
    // the message is, so check that first.
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto call = reinterpret_cast<CWPSTRUCT const*>(lParam);
                if (call->message == g_dispatchMessage) {
                    auto dispatch =
                        reinterpret_cast<DispatchCall*>(call->lParam);
                    if (!std::exchange(dispatch->done, true)) {
                        try {
                            (*dispatch->proc)();
                        } catch (...) {
                            LogCurrentException();
                        }
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook)
        return;

    DispatchCall dispatch{&proc};
    SendMessageW(window, g_dispatchMessage, 0,
                 reinterpret_cast<LPARAM>(&dispatch));
    UnhookWindowsHookEx(hook);
}

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
static CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

using TaskbarHost_FrameHeight_t = int(WINAPI*)(void*);
static TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original;

using Ref_count_base_Decref_t = void(WINAPI*)(void*);
static Ref_count_base_Decref_t Ref_count_base_Decref_Original;

static void* CTaskBand_ITaskListWndSite_vftable;

static FrameworkElement GetTaskbarContent(HWND taskbar) {
    auto taskBand = static_cast<HWND>(GetPropW(taskbar, L"TaskbandHWND"));
    if (!taskBand)
        return nullptr;
    auto site = reinterpret_cast<void**>(GetWindowLongPtrW(taskBand, 0));
    if (!site)
        return nullptr;
    for (int i = 0; *site != CTaskBand_ITaskListWndSite_vftable; ++i, ++site)
        if (i == 20)
            return nullptr;

    // The offset of the XAML element in TaskbarHost changes between Windows
    // builds, so read it from the code of TaskbarHost::FrameHeight.
    size_t offset = 0x10;
#if defined(_M_X64)
    // sub rsp, XX; add rcx, <offset>
    auto code = reinterpret_cast<BYTE const*>(TaskbarHost_FrameHeight_Original);
    if (code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xEC &&
        code[4] == 0x48 && code[5] == 0x83 && code[6] == 0xC1 &&
        code[7] <= 0x7F)
        offset = code[7];
    else
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
#elif defined(_M_ARM64)
    // pacibsp; stp fp, lr, [sp, #-0x10]!; mov fp, sp; ldr x8, [x0, #<offset>]!
    auto code =
        reinterpret_cast<DWORD const*>(TaskbarHost_FrameHeight_Original);
    if (code[0] == 0xD503237F && (code[1] & 0xFFC07FFF) == 0xA9807BFD &&
        code[2] == 0x910003FD && (code[3] & 0xFFF00FE0) == 0xF8400C00)
        offset = (code[3] >> 12) & 0xFF;
    else
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
#else
#error "Unsupported architecture"
#endif

    void* host[2]{};  // std::shared_ptr<TaskbarHost>
    CTaskBand_GetTaskbarHost_Original(site, host);
    FrameworkElement element{nullptr};
    if (host[0] && host[1]) {
        auto unknown = *reinterpret_cast<IUnknown**>(
            static_cast<BYTE*>(host[0]) + offset);
        if (unknown)
            unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                    winrt::put_abi(element));
    }
    if (host[1])
        Ref_count_base_Decref_Original(host[1]);

    auto xamlRoot = element ? element.XamlRoot() : nullptr;
    return xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
}

// Finds an element by its name or automation ID.
static FrameworkElement FindDescendant(FrameworkElement const& parent,
                                       PCWSTR id) {
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child =
            VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child)
            continue;
        if (child.Name() == id ||
            AutomationProperties::GetAutomationId(child) == id)
            return child;
        if (auto found = FindDescendant(child, id))
            return found;
    }
    return nullptr;
}

// ============================================================
// The bar. Everything here runs on the taskbar's thread.
// ============================================================

// Start and the app buttons share one container, the repeater. Its left margin
// shifts them all to the right, then a transform moves Start back. The bar sits
// in the gap this opens.
struct Bar {
    HWND taskbar = nullptr;
    UINT dpi = 0;
    Grid root{nullptr};
    FrameworkElement repeater{nullptr};
    FrameworkElement tray{nullptr};
    FrameworkElement start{nullptr};
    DependencyObject startParent{nullptr};  // when the bar was built
    TranslateTransform startTransform{nullptr};
    StackPanel panel{nullptr};    // grippers, title, buttons and chevron
    Button backdrop{nullptr};     // behind the panel and its margin
    Panel buttons{nullptr};       // one button per item, nothing else
    bool nextToTray = false;  // next to the notification area
    bool vertical = false;    // on the left or right edge of the screen
    double rowWidth = 0;    // of a vertical taskbar, for the buttons
    int perRow = 0;         // icons per row, if they wrap
    double gap = 0;  // currently added to the repeater's margin
    // Where the notification area began when the bar was found too long for
    // the taskbar: hidden, without its gap, until that room changes.
    std::optional<double> tooLongAt;
    std::vector<Item> hidden;  // by the end spacing, without their icons
    bool chevronPressCloses = false;  // its menu, rather than opening it
    EditCommand edit;  // for the menus of the items
    MenuWidths menuWidths;  // of the chevron's menu
    // These remove their event handler when destroyed.
    std::vector<Button::Click_revoker> clicks;
    std::vector<UIElement::ContextRequested_revoker> menuRequests;
    UIElement::ContextRequested_revoker emptyMenuRequest;
    std::vector<UIElement::PointerCaptureLost_revoker> moves;
    Grid::LayoutUpdated_revoker layoutUpdated;
    FrameworkElement::ActualThemeChanged_revoker themeChanged;
    // The chevron's PointerPressed handler, which has no revoker.
    UIElement chevron{nullptr};
    IInspectable chevronPressed{nullptr};
};

// Not destroyed at process exit: XAML objects must be released on their own
// thread, which RemoveBar takes care of.
[[clang::no_destroy]] static std::optional<Bar> g_bar;

// Explorer places the menu of a taskbar button (its jump list) from the
// taskbar's frame, without the margin the bar adds before the buttons (see
// SetGap): it would open where the button was without the bar. The hook of
// CTaskListWnd::_ComputeJumpViewPosition moves it by that margin, in physical
// pixels, on the bar's display only. Written on the taskbar's thread.
static std::atomic<int> g_jumpViewOffset;  // 0 for none
static std::atomic<bool> g_jumpViewVertical;
static std::atomic<HMONITOR> g_jumpViewMonitor;

// Without a font in the settings, the default one of the taskbar is the one of
// the labels of its buttons. The family, size, weight and italic are those of
// the title or of the names of the items.
static void ApplyFont(
    TextBlock const& text, std::wstring const& family, int size,
    std::optional<winrt::Windows::UI::Text::FontWeight> weight,
    bool italic) {
    if (!family.empty())
        text.FontFamily(FontFamily(family));
    text.FontSize(size);
    if (weight)
        text.FontWeight(*weight);
    if (italic)
        text.FontStyle(winrt::Windows::UI::Text::FontStyle::Italic);
}

// The background of a button at rest, which its template takes from its
// resources.
static void SetRestBackground(Button const& button, Brush const& brush) {
    button.Background(brush);
    button.Resources().Insert(winrt::box_value(L"ButtonBackground"), brush);
}

// Only shows a background on hover and press.
static void MakeFlat(Button const& button) {
    button.BorderThickness({});
    button.AllowFocusOnInteraction(false);
    SetRestBackground(
        button, SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
}

// Lengths are along the bar: heights on a vertical one.
static double LengthOf(FrameworkElement const& element, bool vertical) {
    return vertical ? element.Height() : element.Width();
}

// The length an element asks for, unbounded.
static double MeasuredLength(UIElement const& element, bool vertical) {
    element.Measure({INFINITY, INFINITY});
    auto size = element.DesiredSize();
    return vertical ? size.Height : size.Width;
}

// A custom gripper or chevron: text in the taskbar's text color, which
// follows its theme.
static TextBlock CreateSymbol(std::wstring const& text,
                              std::wstring const& font) {
    TextBlock symbol;
    symbol.Text(text);
    if (!font.empty())
        symbol.FontFamily(FontFamily(font));
    return symbol;
}

// On a vertical taskbar, the button takes rowWidth, its text cut to fit.
// Otherwise, with text, CreateBar sets the width of the button: it is measured
// in the taskbar.
static Button CreateButton(Item const& item, BarOptions const& options,
                           double rowWidth) {
    Button button;
    AutomationProperties::SetName(button, item.displayName);
    ToolTipService::SetToolTip(button, winrt::box_value(item.displayName));
    button.Tag(winrt::box_value(item.name));  // the key of the order

    FrameworkElement icon{nullptr};
    if (item.pixels.empty()) {
        TextBlock letter;
        letter.Text(item.displayName.substr(0, 1));
        letter.TextAlignment(TextAlignment::Center);
        letter.VerticalAlignment(VerticalAlignment::Center);
        icon = letter;
    } else {
        Imaging::WriteableBitmap bitmap(item.iconSize, item.iconSize);
        BYTE* bytes = nullptr;
        winrt::check_hresult(
            bitmap.PixelBuffer()
                .as<::Windows::Storage::Streams::IBufferByteAccess>()
                ->Buffer(&bytes));
        memcpy(bytes, item.pixels.data(), item.pixels.size());
        Image image;
        image.Source(bitmap);
        image.Height(options.iconSize);
        icon = image;
    }
    icon.Width(options.iconSize);

    double buttonSize = options.iconSize + 2 * kButtonPadding;
    if (options.showText) {
        TextBlock text;
        text.Text(item.displayName);
        text.Margin({kTextGap, 0, 0, 0});
        text.MaxWidth(rowWidth ? std::max(0.0, rowWidth - buttonSize -
                                                   kTextGap)
                               : std::max(0.0, options.maxButtonWidth -
                                                   buttonSize - kTextGap));
        text.TextTrimming(TextTrimming::CharacterEllipsis);
        text.VerticalAlignment(VerticalAlignment::Center);
        ApplyFont(text, options.textFont, options.textSize, options.textWeight,
                  options.textItalic);
        if (options.textColor)
            text.Foreground(SolidColorBrush(*options.textColor));
        StackPanel content;
        content.Orientation(Orientation::Horizontal);
        content.Children().Append(icon);
        content.Children().Append(text);
        button.Content(content);
        button.HorizontalContentAlignment(HorizontalAlignment::Left);
    } else {
        button.Content(icon);
        button.Width(buttonSize);
    }
    if (rowWidth)
        button.Width(rowWidth);

    button.Height(buttonSize);
    button.Padding({kButtonPadding, 0, kButtonPadding, 0});
    MakeFlat(button);
    return button;
}

struct GripperOptions {
    GripperStyle style = GripperStyle::None;
    bool lightTheme = false;
    bool vertical = false;  // the grip lies across a vertical taskbar
    double height = 0;      // of a horizontal gripper
    std::wstring text;  // for Custom
    std::wstring font;  // for Custom, empty for the default
};

// Translucent black and white rather than the colors of Windows 98 and XP, so
// that the relief blends with the taskbar. One set per taskbar theme: on a
// light taskbar, white barely shows and black stands out, so the shadow is
// lighter and the highlight stronger.
struct GripColors {
    winrt::Windows::UI::Color shadow;
    winrt::Windows::UI::Color highlight;
    winrt::Windows::UI::Color face;
};
constexpr GripColors kDarkGripColors{
    .shadow = {0x80, 0x00, 0x00, 0x00},
    .highlight = {0x90, 0xFF, 0xFF, 0xFF},
    .face = {0x20, 0xFF, 0xFF, 0xFF},
};
constexpr GripColors kLightGripColors{
    .shadow = {0x50, 0x00, 0x00, 0x00},
    .highlight = {0xFF, 0xFF, 0xFF, 0xFF},
    .face = {0x80, 0xFF, 0xFF, 0xFF},
};

// The size in DIP of a line of whole physical pixels, about 1 DIP thick, so
// that grips stay sharp at any scale.
static double GripPixel(UINT dpi) {
    double pixel = static_cast<double>(USER_DEFAULT_SCREEN_DPI) / dpi;
    return std::max(1.0, std::round(1.0 / pixel)) * pixel;
}

// Along the bar: longer for a custom character that needs it.
static double ChevronLength(BarOptions const& options, bool vertical) {
    if (options.chevronText.empty())
        return kChevronLength;
    auto symbol = CreateSymbol(options.chevronText, options.chevronFont);
    return std::max(kChevronLength,
                    std::ceil(MeasuredLength(symbol, vertical)) +
                        2 * kChevronTextMargin);
}

// The chevron of a Windows 98 toolbar band too short for its buttons, after
// those still shown: two arrows with strokes 2 pixels wide, pointing right
// even on a vertical taskbar, black or white for the taskbar's theme. As in
// Windows 98 and XP, the arrows are at the top of the chevron, not centered,
// except on a vertical taskbar.
static Button CreateChevron(UINT dpi, bool lightTheme, bool vertical,
                            double buttonSize, BarOptions const& options,
                            double length) {
    static constexpr char const* kArrows[] = {
        "XX  XX  ",
        " XX  XX ",
        "  XX  XX",
        " XX  XX ",
        "XX  XX  ",
    };
    constexpr int kRows = ARRAYSIZE(kArrows);
    constexpr int kColumns = 8;
    double p = GripPixel(dpi);
    SolidColorBrush ink(lightTheme ? winrt::Windows::UI::Colors::Black()
                                   : winrt::Windows::UI::Colors::White());
    Canvas arrows;
    for (int row = 0; row < kRows; ++row) {
        for (int column = 0; column < kColumns; ++column) {
            if (kArrows[row][column] != 'X')
                continue;
            Border dot;
            dot.Width(p);
            dot.Height(p);
            dot.Background(ink);
            Canvas::SetLeft(dot, column * p);
            Canvas::SetTop(dot, row * p);
            arrows.Children().Append(dot);
        }
    }
    arrows.Width(kColumns * p);
    arrows.Height(kRows * p);

    Button chevron;
    AutomationProperties::SetName(chevron, L"More buttons");
    // A custom character is centered.
    bool custom = !options.chevronText.empty();
    if (custom)
        chevron.Content(CreateSymbol(options.chevronText, options.chevronFont));
    else
        chevron.Content(arrows);
    if (vertical) {
        chevron.Padding({});
        chevron.HorizontalContentAlignment(HorizontalAlignment::Center);
        chevron.VerticalContentAlignment(VerticalAlignment::Center);
        chevron.Height(length);
        chevron.HorizontalAlignment(HorizontalAlignment::Stretch);
    } else {
        chevron.Padding(custom ? Thickness{}
                               : Thickness{0, kChevronInset, 0, 0});
        chevron.HorizontalContentAlignment(HorizontalAlignment::Center);
        chevron.VerticalContentAlignment(custom ? VerticalAlignment::Center
                                                : VerticalAlignment::Top);
        chevron.Width(length);
        chevron.Height(buttonSize);
        chevron.VerticalAlignment(VerticalAlignment::Center);
    }
    MakeFlat(chevron);
    if (options.chevronBackground)
        SetRestBackground(chevron, SolidColorBrush(*options.chevronBackground));
    if (options.chevronHover) {
        // Also while pressed: the theme's color would flash at each click.
        SolidColorBrush hover(*options.chevronHover);
        for (auto key : {L"ButtonBackgroundPointerOver",
                         L"ButtonBackgroundPressed"})
            chevron.Resources().Insert(winrt::box_value(key), hover);
    }
    return chevron;
}

// The start of a Windows 98 toolbar band: the full height etched edge of the
// band, a space, then its shorter raised gripper, lit from the top left.
// Modernized: translucent colors, a soft face and rounded corners on the grip.
static FrameworkElement CreateWindows98Grip(UINT dpi, GripColors const& colors,
                                           bool vertical) {
    constexpr double kGripInset = 3;  // in DIP, at both ends of the grip
    double p = GripPixel(dpi);

    // Across a vertical taskbar, the same lines turned a quarter, still lit
    // from the top left.
    auto line = [p, vertical](winrt::Windows::UI::Color color) {
        Border border;
        if (vertical)
            border.Height(p);
        else
            border.Width(p);
        border.Background(SolidColorBrush(color));
        return border;
    };

    StackPanel content;
    content.Orientation(vertical ? Orientation::Vertical
                                 : Orientation::Horizontal);
    content.Children().Append(line(colors.shadow));  // groove
    content.Children().Append(line(colors.highlight));
    Border space;
    if (vertical)
        space.Height(3 * p);
    else
        space.Width(3 * p);
    content.Children().Append(space);

    // The grip: a face under a lit top left edge and a shaded bottom right one.
    Grid grip;
    if (vertical) {
        grip.Height(3 * p);
        grip.Margin({kGripInset, 0, kGripInset, 0});
    } else {
        grip.Width(3 * p);
        grip.Margin({0, kGripInset, 0, kGripInset});
    }
    CornerRadius corners{p, p, p, p};
    Border face;
    face.Background(SolidColorBrush(colors.face));
    face.CornerRadius(corners);
    Border lit;
    lit.BorderBrush(SolidColorBrush(colors.highlight));
    lit.BorderThickness({p, p, 0, 0});
    lit.CornerRadius(corners);
    Border shaded;
    shaded.BorderBrush(SolidColorBrush(colors.shadow));
    shaded.BorderThickness({0, 0, p, p});
    shaded.CornerRadius(corners);
    grip.Children().Append(face);
    grip.Children().Append(lit);
    grip.Children().Append(shaded);
    content.Children().Append(grip);
    return content;
}

// The gripper of a Windows XP toolbar band: 7 raised dots in a zigzag on two
// columns. Each dot is a 2 by 2 pixel shadow over a highlight shifted 1 pixel
// down and right. Each next dot is 3 pixels lower, in the other column, 3
// pixels apart. Across a vertical taskbar, rows replace the columns.
static FrameworkElement CreateWindowsXPGrip(UINT dpi, GripColors const& colors,
                                           bool vertical) {
    constexpr int kDotCount = 7;
    constexpr int kDotSize = 2;  // in pixels, as are the others
    constexpr int kDotStep = 3;  // down to the next dot, and between columns
    constexpr int kDotExtent = kDotSize + 1;  // with its highlight
    double p = GripPixel(dpi);
    double length = ((kDotCount - 1) * kDotStep + kDotExtent) * p;
    double depth = (kDotStep + kDotExtent) * p;

    Grid content;
    content.Width(vertical ? length : depth);
    content.Height(vertical ? depth : length);
    content.HorizontalAlignment(HorizontalAlignment::Center);
    content.VerticalAlignment(VerticalAlignment::Center);
    auto addSquare = [&](double left, double top,
                         winrt::Windows::UI::Color color) {
        Border square;
        square.Width(kDotSize * p);
        square.Height(kDotSize * p);
        square.HorizontalAlignment(HorizontalAlignment::Left);
        square.VerticalAlignment(VerticalAlignment::Top);
        square.Margin({left, top, 0, 0});
        square.Background(SolidColorBrush(color));
        content.Children().Append(square);
    };
    for (int i = 0; i < kDotCount; ++i) {
        double along = i * kDotStep * p;
        double across = (i % 2) * kDotStep * p;
        double left = vertical ? along : across;
        double top = vertical ? across : along;
        addSquare(left + p, top + p, colors.highlight);
        addSquare(left, top, colors.shadow);
    }
    return content;
}

// Neither Windows 98 nor XP: the drag handle of Windows 11, 6 round dots in 2
// columns, in the color of the taskbar's text, softened. Across a vertical
// taskbar, 2 rows of 3.
static FrameworkElement CreateModernGrip(UINT dpi, bool lightTheme,
                                         bool vertical) {
    constexpr int kAlong = 3;   // dots along the grip
    constexpr int kAcross = 2;  // and across it
    constexpr int kDotSize = 2;  // in pixels, as is the step
    constexpr int kDotStep = 4;  // from a dot to the next
    double p = GripPixel(dpi);
    double length = ((kAlong - 1) * kDotStep + kDotSize) * p;
    double depth = ((kAcross - 1) * kDotStep + kDotSize) * p;
    auto color = lightTheme ? winrt::Windows::UI::Color{0x99, 0x00, 0x00, 0x00}
                            : winrt::Windows::UI::Color{0x99, 0xFF, 0xFF, 0xFF};
    SolidColorBrush ink(color);

    Canvas content;
    content.Width(vertical ? length : depth);
    content.Height(vertical ? depth : length);
    content.HorizontalAlignment(HorizontalAlignment::Center);
    content.VerticalAlignment(VerticalAlignment::Center);
    for (int along = 0; along < kAlong; ++along) {
        for (int across = 0; across < kAcross; ++across) {
            Border dot;
            dot.Width(kDotSize * p);
            dot.Height(kDotSize * p);
            dot.CornerRadius({p, p, p, p});
            dot.Background(ink);
            double x = (vertical ? along : across) * kDotStep * p;
            double y = (vertical ? across : along) * kDotStep * p;
            Canvas::SetLeft(dot, x);
            Canvas::SetTop(dot, y);
            content.Children().Append(dot);
        }
    }
    return content;
}

// The grip is centered in the gripper, or at its end, against the taskbar
// buttons that follow the bar. The gripper is kGripperWidth thick, or as thick
// as its custom character and kGripperChevronGap. Across a vertical taskbar,
// it takes its width.
static FrameworkElement CreateGripper(UINT dpi,
                                      GripperOptions const& options,
                                      bool atEnd) {
    auto const& colors =
        options.lightTheme ? kLightGripColors : kDarkGripColors;
    bool vertical = options.vertical;
    double thickness = kGripperWidth;
    FrameworkElement content{nullptr};
    if (options.style == GripperStyle::Custom) {
        auto text = CreateSymbol(options.text, options.font);
        text.HorizontalAlignment(HorizontalAlignment::Center);
        text.VerticalAlignment(VerticalAlignment::Center);
        // Both grippers get the character and the gap. At the end, the gap is
        // all on the side of the chevron, the same whatever its width, as on
        // the other side the first button leaves; at the beginning, it is
        // split around the character, and the margin of the bar completes it
        // on the side of Start.
        double length = std::ceil(MeasuredLength(text, vertical));
        thickness = length + kGripperChevronGap;
        content = text;
    } else if (options.style == GripperStyle::WindowsXP) {
        content = CreateWindowsXPGrip(dpi, colors, vertical);
    } else if (options.style == GripperStyle::Modern) {
        content = CreateModernGrip(dpi, options.lightTheme, vertical);
    } else {
        content = CreateWindows98Grip(dpi, colors, vertical);
    }

    Grid gripper;
    if (vertical) {
        content.VerticalAlignment(atEnd ? VerticalAlignment::Bottom
                                        : VerticalAlignment::Center);
        gripper.Height(thickness);
    } else {
        content.HorizontalAlignment(atEnd ? HorizontalAlignment::Right
                                          : HorizontalAlignment::Center);
        gripper.Width(thickness);
        gripper.Height(options.height);
        gripper.VerticalAlignment(VerticalAlignment::Center);
    }
    gripper.IsHitTestVisible(false);
    gripper.Children().Append(content);
    return gripper;
}

// A pressed button keeps the pointer captured until it is released. Released
// over another button, it is not a click but a move to its place; before the
// first button or after the last, to the start or the end. Along the bar:
// down a vertical one. Released off the bar, nothing moves.
static void OnCaptureLost(IInspectable const& sender,
                          Input::PointerRoutedEventArgs const& args) {
    if (!g_bar)
        return;
    auto button = sender.as<UIElement>();
    auto buttons = g_bar->buttons.Children();
    uint32_t from;
    if (!buttons.IndexOf(button, from))
        return;

    // Still pressed, the capture was taken away, such as by Alt+Tab: no move.
    auto current = args.GetCurrentPoint(g_bar->buttons);
    if (current.IsInContact())
        return;
    // Released off the bar: no move either.
    auto panel = g_bar->panel;
    auto onPanel = args.GetCurrentPoint(panel).Position();
    if (onPanel.X < 0 || onPanel.Y < 0 || onPanel.X >= panel.ActualWidth() ||
        onPanel.Y >= panel.ActualHeight())
        return;

    // The buttons have their own widths when they show text.
    bool vertical = g_bar->vertical;
    auto point = current.Position();
    double position = vertical ? point.Y : point.X;
    std::vector<std::wstring> names;
    size_t to = 0;
    double end = 0;
    for (auto const& child : buttons) {
        auto element = child.as<FrameworkElement>();
        names.emplace_back(winrt::unbox_value<winrt::hstring>(element.Tag()));
        end += LengthOf(element, vertical);
        if (end <= position)
            ++to;
    }
    // Icons in rows are all the same size: the row, then the column.
    if (int perRow = g_bar->perRow) {
        double size = buttons.GetAt(0).as<FrameworkElement>().Width();
        auto row = static_cast<int>(std::floor(point.Y / size));
        auto column = std::clamp(static_cast<int>(std::floor(point.X / size)),
                                 0, perRow - 1);
        to = row < 0 ? 0 : static_cast<size_t>(row * perRow + column);
    }
    // Hidden by a negative spacing, the last buttons cannot be a destination.
    size_t shown = 0;
    for (auto const& child : buttons) {
        if (child.as<UIElement>().Visibility() == Visibility::Visible)
            ++shown;
    }
    to = std::min(to, std::max<size_t>(shown, 1) - 1);
    if (to == from)
        return;
    auto name = names[from];
    names.erase(names.begin() + from);
    names.insert(names.begin() + to, name);
    SaveOrder(names);
    SetEvent(g_reloadEvent);
}

// Returns whether the gap changed, so the next layout pass measures it.
static bool SetGap(Bar& bar, double gap) {
    if (bar.gap == gap)
        return false;
    // Adjust by the difference, to preserve what others add to the margin.
    // Next to the notification area, the margin keeps the taskbar buttons away
    // from the bar. On a vertical taskbar, the same above or below them.
    double delta = gap - bar.gap;
    auto margin = bar.repeater.Margin();
    if (bar.nextToTray) {
        (bar.vertical ? margin.Bottom : margin.Right) += delta;
    } else {
        (bar.vertical ? margin.Top : margin.Left) += delta;
        if (bar.vertical)
            bar.startTransform.Y(-gap);
        else
            bar.startTransform.X(-gap);
    }
    bar.repeater.Margin(margin);
    bar.gap = gap;
    // Next to the notification area, the margin follows the buttons, which
    // keep their place.
    g_jumpViewMonitor =
        MonitorFromWindow(bar.taskbar, MONITOR_DEFAULTTONEAREST);
    g_jumpViewVertical = bar.vertical;
    g_jumpViewOffset =
        bar.nextToTray ? 0
                       : static_cast<int>(std::lround(
                             gap * bar.dpi / USER_DEFAULT_SCREEN_DPI));
    return true;
}

// Runs on every layout pass of the taskbar, so it only writes what changed:
// each write triggers another pass.
static void UpdateBarLayout() {
    if (!g_bar)
        return;
    auto& bar = *g_bar;
    try {
        // Build a new bar if Explorer has recreated Start, if the DPI is no
        // longer the one the icons were made for, or if the taskbar has moved
        // to an edge of the other direction, or changed its vertical width.
        bool vertical = bar.root.ActualHeight() > bar.root.ActualWidth();
        if (VisualTreeHelper::GetParent(bar.start) != bar.startParent ||
            GetDpiForWindow(bar.taskbar) != bar.dpi ||
            vertical != bar.vertical ||
            (vertical && bar.root.ActualWidth() != bar.rowWidth)) {
            SetEvent(g_reloadEvent);
            return;
        }

        // Along the taskbar: down a vertical one.
        double length = LengthOf(bar.panel, vertical);
        // The notification area does not move with the margin.
        auto trayPoint =
            bar.tray.TransformToVisual(bar.root).TransformPoint({});
        double trayBegin = vertical ? trayPoint.Y : trayPoint.X;
        // Too long, the bar stays hidden until the notification area moves.
        if (bar.tooLongAt == trayBegin)
            return;
        bar.tooLongAt.reset();
        bool moved = SetGap(bar, kBarMargin + length);

        // Where Start will be drawn: its place in the layout, which follows
        // the margin at once, less the transform that moves it back, which
        // the drawing applies only later. Before the new margin has gone
        // through a layout pass, that is off screen.
        auto offset = bar.start.ActualOffset();
        auto startPoint =
            bar.startParent.as<UIElement>().TransformToVisual(bar.root)
                .TransformPoint({offset.x, offset.y});
        double startBegin = (vertical ? startPoint.Y : startPoint.X) -
                            (bar.nextToTray ? 0 : bar.gap);
        double startEnd =
            startBegin + (vertical ? bar.start.ActualHeight()
                                   : bar.start.ActualWidth());
        double begin = bar.nextToTray ? trayBegin - kBarMargin - length
                                      : startEnd + kBarMargin;
        bool show = startBegin >= -1 && begin >= startEnd &&
                    begin + length <= trayBegin;
        // Measured with its margin, a bar too long for the room between Start
        // and the notification area gives that room back to the taskbar
        // buttons: its gap would push them over the notification area.
        double over = std::max(startEnd - begin, begin + length - trayBegin);
        if (!moved && over > 0) {
            bar.tooLongAt = trayBegin;
            SetGap(bar, 0);
            Wh_Log(L"The bar is %d pixels too long for the taskbar: hidden",
                   static_cast<int>(std::ceil(over)));
        }

        auto visibility = show ? Visibility::Visible : Visibility::Collapsed;
        auto place = [&](FrameworkElement const& element, double at) {
            if (element.Visibility() != visibility)
                element.Visibility(visibility);
            auto margin = element.Margin();
            if (show && (vertical ? margin.Top : margin.Left) != at) {
                element.Margin(vertical ? Thickness{0, at, 0, 0}
                                        : Thickness{at, 0, 0, 0});
            }
        };
        place(bar.panel, begin);
        // Also over the margin between the bar and Start or the notification
        // area, so that no click there goes to the taskbar either.
        place(bar.backdrop, bar.nextToTray ? begin : begin - kBarMargin);
    } catch (...) {
        LogCurrentException();
    }
}

static void RemoveBar() {
    if (!g_bar)
        return;
    // Taken out first, so that no event reaches a half removed bar.
    Bar bar = std::move(*g_bar);
    g_bar.reset();
    try {
        uint32_t index;
        if (bar.root.Children().IndexOf(bar.panel, index))
            bar.root.Children().RemoveAt(index);
        if (bar.root.Children().IndexOf(bar.backdrop, index))
            bar.root.Children().RemoveAt(index);
        SetGap(bar, 0);
        bar.start.ClearValue(UIElement::RenderTransformProperty());
        if (bar.chevron) {
            bar.chevron.RemoveHandler(UIElement::PointerPressedEvent(),
                                      bar.chevronPressed);
        }
    } catch (...) {
        LogCurrentException();  // Explorer may have discarded this taskbar
    }
}

// The clicks that close the chevron's menu also reach the chevron: pressed
// while the menu is open, or as it closes, it does not open it again.
constexpr DWORD kChevronCloseMs = 200;

// While its menu is open, the chevron keeps its hover color, as the chevron of
// the notification area does, though the menu takes the pointer from it; then
// it gets back its color at rest. Its background shows in every state.
static void HoldChevronHover(bool hold) {
    if (!g_bar || !g_bar->chevron)
        return;
    auto chevron = g_bar->chevron.as<Button>();
    auto key = winrt::box_value(hold ? L"ButtonBackgroundPointerOver"
                                     : L"ButtonBackground");
    IInspectable value = chevron.Resources().TryLookup(key);
    if (!value && hold) {
        try {  // the theme's, if Explorer gives it
            value = Application::Current().Resources().TryLookup(key);
        } catch (...) {
        }
    }
    if (auto brush = value.try_as<Brush>())
        chevron.Background(brush);
}

static void OnChevronPressed(IInspectable const&,
                             Input::PointerRoutedEventArgs const&) {
    if (!g_bar)
        return;
    HWND owner = g_chevronMenuOwner;
    g_bar->chevronPressCloses =
        owner || GetTickCount() - g_chevronMenuClosed < kChevronCloseMs;
    if (owner)
        PostMessageW(owner, WM_CANCELMODE, 0, 0);  // ends the menu
}

// On a left or a right click, as in Windows 98.
static void OpenChevronMenu(FrameworkElement const& chevron) {
    if (!g_bar)
        return;
    if (std::exchange(g_bar->chevronPressCloses, false) || g_chevronMenuOwner)
        return;
    // From the taskbar's DIP to screen pixels: its content starts at the top
    // left corner of its window.
    auto origin = chevron.TransformToVisual(nullptr).TransformPoint({});
    RECT window{};
    GetWindowRect(g_bar->taskbar, &window);
    double scale = static_cast<double>(g_bar->dpi) / USER_DEFAULT_SCREEN_DPI;
    RECT rect;
    rect.left = window.left + std::lround(origin.X * scale);
    rect.top = window.top + std::lround(origin.Y * scale);
    rect.right = rect.left + std::lround(chevron.ActualWidth() * scale);
    rect.bottom = rect.top + std::lround(chevron.ActualHeight() * scale);
    // The hover is released as soon as the menu closes, not once the command
    // chosen in it, such as Rename or Properties, is done; or at the end, if
    // the menu could not open. It is set here, on the taskbar's thread, before
    // the new thread can release it.
    bool started = RunOnNewThread([items = g_bar->hidden, dpi = g_bar->dpi,
                                   rect, vertical = g_bar->vertical,
                                   edit = g_bar->edit,
                                   widths = g_bar->menuWidths,
                                   taskbar = g_bar->taskbar] {
        bool released = false;
        auto release = [&] {
            if (!std::exchange(released, true))
                RunFromWindowThread(taskbar, [] { HoldChevronHover(false); });
        };
        ShowHiddenItemsMenu(items, dpi, rect, vertical, edit, widths, release);
        release();
    });
    if (started)
        HoldChevronHover(true);
}

// As in Windows 98 and XP, a band narrowed to its minimum still shows its title
// if it has one, else its first button with text, else its first 4 icons, and
// the chevron if others are hidden. Icons in rows keep the rows of those 4.
// shownLength(n) is the length of the first n buttons, shown alone.
template <typename ShownLength>
static double MinimumEndSpacing(size_t count, BarOptions const& options,
                                ShownLength const& shownLength,
                                double buttonsLength, double chevronLength) {
    size_t shown = !options.title.empty() ? 0 : options.showText ? 1 : 4;
    if (shown >= count)
        return 0;  // nothing to hide
    return std::ceil(shownLength(shown) + chevronLength - buttonsLength);
}

// The settings that make the buttons longer or shorter, as a key: the stored
// length of the bar holds only for the same buttons. Icons in rows also
// depend on how many fit across a vertical taskbar.
static std::wstring ButtonsLayout(BarOptions const& options, int perRow) {
    auto weight = options.textWeight ? options.textWeight->Weight : 400;
    return std::to_wstring(options.iconSize) + L"|" +
           std::to_wstring(options.showText) + L"|" +
           std::to_wstring(options.sameWidth) + L"|" +
           std::to_wstring(options.maxButtonWidth) + L"|" + options.textFont +
           L"|" + std::to_wstring(options.textSize) + L"|" +
           std::to_wstring(weight) + L"|" +
           std::to_wstring(options.textItalic) + L"|" +
           std::to_wstring(perRow);
}

// Behind the bar, a button that draws nothing but the background color, if
// any, as large as the bar with its margin on the side of Start or of the
// notification area. The color leaves that margin out, and the gripper of the
// taskbar buttons. Clicks that no button of the bar takes, on its title,
// grippers and empty space, reach it rather than the taskbar. UI Automation
// then finds this button there, not the taskbar: mods such as Taskbar empty
// space clicks, which ask it whether a click is on the empty space of the
// taskbar, leave them alone.
// Behind the bar rather than around it, so that the bar keeps the font and
// colors of the taskbar rather than those of a button.
static Button CreateBackdrop(BarOptions const& options, bool vertical) {
    auto empty = Markup::XamlReader::Load(
                     LR"(<ControlTemplate
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    TargetType="Button">
    <Grid Background="Transparent">
        <Border Background="{TemplateBinding Background}"
                Margin="{TemplateBinding Padding}"/>
    </Grid>
</ControlTemplate>)")
                     .as<ControlTemplate>();
    Button backdrop;
    backdrop.Template(empty);
    auto color = options.background.value_or(
        winrt::Windows::UI::Colors::Transparent());
    backdrop.Background(SolidColorBrush(color));
    // The margin, on the side of Start or of the notification area.
    if (vertical) {
        backdrop.Padding(options.nextToTray ? Thickness{0, 0, 0, kBarMargin}
                                            : Thickness{0, kBarMargin, 0, 0});
    } else {
        backdrop.Padding(options.nextToTray ? Thickness{0, 0, kBarMargin, 0}
                                            : Thickness{kBarMargin, 0, 0, 0});
    }
    backdrop.IsTabStop(false);
    backdrop.AllowFocusOnInteraction(false);
    backdrop.UseSystemFocusVisuals(false);
    AutomationProperties::SetName(backdrop, L"Quick Launch");
    return backdrop;
}

// Returns false if the taskbar is not ready yet.
static bool CreateBar(HWND taskbar, UINT dpi, std::vector<Item> const& items,
                      BarOptions const& options) {
    RemoveBar();
    if (items.empty())
        return true;

    auto content = GetTaskbarContent(taskbar);
    if (!content)
        return false;
    auto repeater = FindDescendant(content, L"TaskbarFrameRepeater");
    auto tray = FindDescendant(content, L"SystemTrayFrameGrid");
    if (!repeater || !tray)
        return false;
    auto start = FindDescendant(repeater, L"StartButton");
    auto root = VisualTreeHelper::GetParent(repeater).try_as<Grid>();
    if (!start || !root)
        return false;

    auto& bar = g_bar.emplace();
    bar.taskbar = taskbar;
    bar.dpi = dpi;
    bar.nextToTray = options.nextToTray;
    bar.root = root;
    bar.repeater = repeater;
    bar.tray = tray;
    bar.start = start;
    bar.startParent = VisualTreeHelper::GetParent(start);
    // On the left or right edge of the screen, the bar is vertical, its
    // buttons as wide as the taskbar.
    bool vertical = root.ActualHeight() > root.ActualWidth();
    double rowWidth = vertical ? root.ActualWidth() : 0;
    bar.vertical = vertical;
    bar.rowWidth = rowWidth;
    auto orientation =
        vertical ? Orientation::Vertical : Orientation::Horizontal;
    // Without text, the icons of a vertical bar follow each other in rows, as
    // many as fit, from the left.
    double buttonSize = options.iconSize + 2 * kButtonPadding;
    if (vertical && !options.showText) {
        bar.perRow = std::max(1, static_cast<int>(rowWidth / buttonSize));
        VariableSizedWrapGrid rows;
        rows.Orientation(Orientation::Horizontal);
        rows.ItemWidth(buttonSize);
        rows.ItemHeight(buttonSize);
        rows.MaximumRowsOrColumns(bar.perRow);
        rows.HorizontalAlignment(HorizontalAlignment::Left);
        bar.buttons = rows;
    } else {
        StackPanel line;
        line.Orientation(orientation);
        bar.buttons = line;
    }
    bar.startTransform = TranslateTransform();
    bar.panel = StackPanel();
    start.RenderTransform(bar.startTransform);

    // The taskbar's theme, which can differ from the one of apps.
    bool lightTheme = root.ActualTheme() == ElementTheme::Light;
    GripperOptions gripperOptions{.style = options.gripperStyle,
                                  .lightTheme = lightTheme,
                                  .vertical = vertical,
                                  .text = options.gripperText,
                                  .font = options.gripperFont};
    // A little taller than the buttons, but not than the taskbar.
    gripperOptions.height = buttonSize + 4;
    if (root.ActualHeight() > 0)
        gripperOptions.height =
            std::min(gripperOptions.height, root.ActualHeight());

    bool grippers = gripperOptions.style != GripperStyle::None;
    FrameworkElement beginGripper{nullptr};
    FrameworkElement endGripper{nullptr};
    if (grippers) {
        beginGripper = CreateGripper(dpi, gripperOptions, false);
        // The one of the taskbar buttons, which follow the bar next to Start.
        if (!options.nextToTray) {
            endGripper = CreateGripper(dpi, gripperOptions, true);
            endGripper.Margin(vertical
                                  ? Thickness{0, 0, 0, kGripperEndGap}
                                  : Thickness{0, 0, kGripperEndGap, 0});
        }
    }

    // Before the buttons, as the title of a toolbar band.
    TextBlock title{nullptr};
    if (!options.title.empty()) {
        title = TextBlock();
        title.Text(options.title);
        if (vertical) {
            // Centered above the buttons.
            title.Margin({0, kTitleMargin, 0, kTitleMargin});
            title.HorizontalAlignment(HorizontalAlignment::Center);
            title.MaxWidth(rowWidth);
            title.TextTrimming(TextTrimming::CharacterEllipsis);
        } else {
            title.Margin({kTitleMargin, 0, kTitleMargin, 0});
        }
        title.VerticalAlignment(VerticalAlignment::Center);
        title.IsHitTestVisible(false);
        ApplyFont(title, options.titleFont, options.titleSize,
                  options.titleWeight, options.titleItalic);
        if (options.titleColor)
            title.Foreground(SolidColorBrush(*options.titleColor));
    }

    bar.panel.Name(L"QuickLaunchBar");
    bar.panel.Orientation(orientation);
    bar.backdrop = CreateBackdrop(options, vertical);
    for (FrameworkElement element : {FrameworkElement(bar.backdrop),
                                     FrameworkElement(bar.panel)}) {
        // Across the whole taskbar, its content still centered.
        element.HorizontalAlignment(vertical ? HorizontalAlignment::Stretch
                                             : HorizontalAlignment::Left);
        element.VerticalAlignment(vertical ? VerticalAlignment::Top
                                           : VerticalAlignment::Stretch);
        element.Visibility(Visibility::Collapsed);
        Grid::SetColumnSpan(
            element,
            std::max(1, static_cast<int>(root.ColumnDefinitions().Size())));
        Grid::SetRowSpan(
            element,
            std::max(1, static_cast<int>(root.RowDefinitions().Size())));
    }

    // A right click in the empty space of the bar, on its title or grippers,
    // shows nothing, rather than the menu of the taskbar.
    bar.emptyMenuRequest = bar.backdrop.ContextRequested(
        winrt::auto_revoke,
        [](UIElement const&, Input::ContextRequestedEventArgs const& args) {
            args.Handled(true);
        });
    if (options.editMenu)
        bar.edit = EditEntry{EditText(options.name, options.titleText),
                             options.editCommand};
    bar.menuWidths = options.menuWidths;

    for (auto const& item : items) {
        auto button =
            CreateButton(item, options, bar.perRow ? 0 : rowWidth);
        bar.clicks.push_back(button.Click(
            winrt::auto_revoke,
            [path = item.path](IInspectable const&, RoutedEventArgs const&) {
                RunOnNewThread([path] {
                    Launch(path);
                });
            }));
        bar.menuRequests.push_back(button.ContextRequested(
            winrt::auto_revoke,
            [path = item.path, edit = bar.edit](
                UIElement const&,
                Input::ContextRequestedEventArgs const& args) {
                args.Handled(true);  // or the taskbar shows its own menu
                ShowMenuAtPointer([path, edit](POINT point) {
                    ShowItemMenu(path, point, edit);
                });
            }));
        bar.moves.push_back(
            button.PointerCaptureLost(winrt::auto_revoke, OnCaptureLost));
        bar.buttons.Children().Append(button);
    }

    if (grippers)
        bar.panel.Children().Append(beginGripper);
    if (title)
        bar.panel.Children().Append(title);
    bar.panel.Children().Append(bar.buttons);
    if (endGripper)
        bar.panel.Children().Append(endGripper);
    root.Children().Append(bar.backdrop);
    root.Children().Append(bar.panel);

    // Texts are measured once in the taskbar, with the font they get from it
    // and the template of the buttons, so that the widths match the drawing.
    // As in Windows 98 and XP, the buttons then all take the widest width:
    // unlike them, that of the buttons shown only, so that the items hidden
    // in the chevron change nothing on the bar.
    std::vector<double> lengths;  // of each button, alone
    for (auto const& child : bar.buttons.Children()) {
        auto button = child.as<FrameworkElement>();
        if (options.showText && !vertical)
            button.Width(std::ceil(MeasuredLength(button, false)));
        lengths.push_back(LengthOf(button, vertical));
    }
    bool sameWidth = options.showText && !vertical && options.sameWidth;
    auto perRow = static_cast<size_t>(bar.perRow);
    // The length of the first n buttons, shown alone: icons in rows go by
    // whole rows, and buttons of the same width take the widest of those n.
    auto shownLength = [&](size_t n) {
        if (perRow) {
            size_t rows = (n + perRow - 1) / perRow;  // rounded up
            return static_cast<double>(rows) * buttonSize;
        }
        double length = 0;
        double widest = 0;
        for (size_t i = 0; i < n; ++i) {
            length += lengths[i];
            widest = std::max(widest, lengths[i]);
        }
        return sameWidth ? static_cast<double>(n) * widest : length;
    };
    size_t count = lengths.size();
    double buttonsLength = shownLength(count);

    // The spacing follows the buttons, so that the end gripper, if any,
    // stays against the taskbar buttons. Negative, it takes the room of the
    // last buttons, and the chevron the end of that room: the buttons that no
    // longer fit whole before it are hidden, and the rest of the room stays
    // empty. Icons in rows go by whole rows. It has a minimum.
    // Negative, the setting gives the length of the bar once: as the band of
    // Windows 98 and XP, the bar keeps it when items come and go, until the
    // setting changes, or one that changes the length of the buttons. That
    // length, with the settings it came from, is stored.
    int spacingSetting = options.endSpacing;
    double endSpacing = spacingSetting;
    std::wstring layout = ButtonsLayout(options, bar.perRow);
    WCHAR storedLayout[512]{};
    Wh_GetStringValue(L"BandLayout", storedLayout, ARRAYSIZE(storedLayout));
    bool storedLength = spacingSetting < 0 &&
                        Wh_GetIntValue(L"BandSetting", 0) == spacingSetting &&
                        layout == storedLayout;
    if (storedLength)
        endSpacing = Wh_GetIntValue(L"BandLength", 0) - buttonsLength;
    double chevronLength = ChevronLength(options, vertical);
    double minimum = MinimumEndSpacing(count, options, shownLength,
                                       buttonsLength, chevronLength);
    if (endSpacing < minimum) {
        // The setting cannot be changed from here: only reported.
        Wh_Log(L"End spacing %d is below its minimum, %d is used instead",
               static_cast<int>(endSpacing), static_cast<int>(minimum));
        endSpacing = minimum;
    }
    if (spacingSetting >= 0) {
        Wh_DeleteValue(L"BandSetting");
        Wh_DeleteValue(L"BandLength");
        Wh_DeleteValue(L"BandLayout");
    } else if (!storedLength) {
        Wh_SetIntValue(L"BandSetting", spacingSetting);
        Wh_SetStringValue(L"BandLayout", layout.c_str());
        auto length = std::lround(buttonsLength + endSpacing);
        Wh_SetIntValue(L"BandLength", static_cast<int>(length));
    }
    double buttonsRoom = buttonsLength;
    size_t shown = count;
    Button chevron{nullptr};
    if (endSpacing < 0) {
        buttonsRoom = buttonsLength + endSpacing - chevronLength;
        // As many first buttons as fit whole. Their length only grows with
        // their number: the first that no longer fits ends them.
        shown = 0;
        while (shown < count && shownLength(shown + 1) <= buttonsRoom)
            ++shown;
        for (size_t index = shown; index < count; ++index) {
            bar.buttons.Children()
                .GetAt(static_cast<uint32_t>(index))
                .as<UIElement>()
                .Visibility(Visibility::Collapsed);
            auto& item = bar.hidden.emplace_back(items[index]);
            item.pixels = {};
        }

        chevron = CreateChevron(dpi, lightTheme, vertical, buttonSize, options,
                                chevronLength);
        bar.clicks.push_back(chevron.Click(
            winrt::auto_revoke,
            [](IInspectable const& sender, RoutedEventArgs const&) {
                OpenChevronMenu(sender.as<FrameworkElement>());
            }));
        bar.menuRequests.push_back(chevron.ContextRequested(
            winrt::auto_revoke,
            [](UIElement const& sender,
               Input::ContextRequestedEventArgs const& args) {
                args.Handled(true);  // or the taskbar shows its own menu
                OpenChevronMenu(sender.as<FrameworkElement>());
            }));
        // Also when the button has handled the press, as it does a left one.
        bar.chevronPressed =
            winrt::box_value(Input::PointerEventHandler(OnChevronPressed));
        chevron.AddHandler(UIElement::PointerPressedEvent(),
                           bar.chevronPressed, true);
        bar.chevron = chevron;
        uint32_t buttonsIndex;
        if (bar.panel.Children().IndexOf(bar.buttons, buttonsIndex))
            bar.panel.Children().InsertAt(buttonsIndex + 1, chevron);
    }
    if (sameWidth && shown) {
        double widest = shownLength(shown) / static_cast<double>(shown);
        for (auto const& child : bar.buttons.Children())
            child.as<FrameworkElement>().Width(widest);
    }
    double emptySpace = std::max(0.0, endSpacing);
    if (vertical) {
        bar.buttons.Height(buttonsRoom);
        bar.buttons.Margin({0, 0, 0, emptySpace});
    } else {
        bar.buttons.Width(buttonsRoom);
        bar.buttons.Margin({0, 0, emptySpace, 0});
    }
    double panelLength = buttonsLength + endSpacing;
    if (title) {
        panelLength += std::ceil(MeasuredLength(title, vertical));
    }
    if (beginGripper)
        panelLength += LengthOf(beginGripper, vertical);
    if (endGripper) {
        double length = LengthOf(endGripper, vertical) + kGripperEndGap;
        panelLength += length;
        // As in Windows 98 and XP, that gripper starts the band of the
        // taskbar buttons: the background color stops before it, as far from
        // its grip as the color starts from the grip of the first gripper,
        // which is centered in its room.
        auto grip = endGripper.as<Grid>().Children().GetAt(0);
        double room = std::max(0.0, LengthOf(endGripper, vertical) -
                                        MeasuredLength(grip, vertical));
        auto padding = bar.backdrop.Padding();
        (vertical ? padding.Bottom : padding.Right) += length - room / 2;
        bar.backdrop.Padding(padding);
    }
    if (vertical) {
        bar.panel.Height(panelLength);
        bar.backdrop.Height(panelLength + kBarMargin);
    } else {
        bar.panel.Width(panelLength);
        bar.backdrop.Width(panelLength + kBarMargin);
    }

    if (grippers || chevron) {
        // Rebuild with the colors of the new theme.
        bar.themeChanged = root.ActualThemeChanged(
            winrt::auto_revoke, [](auto const&, auto const&) {
                SetEvent(g_reloadEvent);
            });
    }

    bar.layoutUpdated = root.LayoutUpdated(
        winrt::auto_revoke, [](auto const&, auto const&) {
            UpdateBarLayout();
        });
    UpdateBarLayout();
    return true;
}

// ============================================================
// Worker: loads the items and icons, then has the taskbar's thread build the
// bar. Retries while the taskbar is still being created, and starts over when
// the Quick Launch directory, the settings or the order change.
// ============================================================

static bool Reload() {
    HWND taskbar = FindTaskbarWindow();
    if (!taskbar)
        return false;

    UINT dpi = GetDpiForWindow(taskbar);
    if (!dpi)
        return false;
    auto options = LoadBarOptions();
    int iconPixels = MulDiv(options.iconSize, dpi, USER_DEFAULT_SCREEN_DPI);
    auto items = FindItems();
    for (auto& item : items)
        LoadIconPixels(item, iconPixels);

    bool done = false;
    RunFromWindowThread(taskbar, [&] {
        done = CreateBar(taskbar, dpi, items, options);
    });
    return done;
}

// The volume and file index of a directory, if it is there. The handle shares
// everything, so that it never keeps the directory from being renamed, moved or
// deleted.
using DirectoryId = std::optional<std::tuple<DWORD, DWORD, DWORD>>;

static DirectoryId GetDirectoryId(std::wstring const& path) {
    HANDLE handle = CreateFileW(
        path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (handle == INVALID_HANDLE_VALUE)
        return std::nullopt;
    BY_HANDLE_FILE_INFORMATION info;
    bool found = GetFileInformationByHandle(handle, &info) &&
                 (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
    CloseHandle(handle);
    if (!found)
        return std::nullopt;
    return std::tuple{info.dwVolumeSerialNumber, info.nFileIndexHigh,
                      info.nFileIndexLow};
}

// Watches the content of the Quick Launch directory, and its parent for the
// directory itself being renamed, moved, deleted or created. A notification
// follows the directory it was opened on, wherever it goes: the ID tells when
// the path names another one, or none.
struct DirectoryWatch {
    HANDLE content = INVALID_HANDLE_VALUE;
    HANDLE parent = INVALID_HANDLE_VALUE;
    DirectoryId id;

    void Open(std::wstring const& path) {
        Close();
        content = FindFirstChangeNotificationW(
            path.c_str(), FALSE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
                FILE_NOTIFY_CHANGE_LAST_WRITE);
        id = GetDirectoryId(path);
        std::wstring parentPath = path;
        PathRemoveFileSpecW(parentPath.data());
        parentPath.resize(wcslen(parentPath.c_str()));
        parent = FindFirstChangeNotificationW(parentPath.c_str(), FALSE,
                                              FILE_NOTIFY_CHANGE_DIR_NAME);
    }

    void Close() {
        for (HANDLE* handle : {&content, &parent}) {
            if (*handle != INVALID_HANDLE_VALUE)
                FindCloseChangeNotification(*handle);
            *handle = INVALID_HANDLE_VALUE;
        }
    }

    ~DirectoryWatch() { Close(); }
};

static DWORD WINAPI WorkerThread(void*) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    auto directory = GetQuickLaunchPath();
    DirectoryWatch watch;
    watch.Open(directory);
    // Renamed or moved in File Explorer, the Quick Launch directory stays the
    // known folder: Windows saves its new path here.
    HKEY shellFolders = nullptr;
    RegOpenKeyExW(HKEY_CURRENT_USER,
                  L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\"
                  L"User Shell Folders",
                  0, KEY_NOTIFY, &shellFolders);
    HANDLE shellFoldersChange = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    auto watchShellFolders = [&] {
        return shellFolders && shellFoldersChange &&
               RegNotifyChangeKeyValue(shellFolders, FALSE,
                                       REG_NOTIFY_CHANGE_LAST_SET,
                                       shellFoldersChange,
                                       TRUE) == ERROR_SUCCESS;
    };
    bool watchingShellFolders = watchShellFolders();
    int attemptsLeft = 0;
    for (;;) {
        HANDLE events[5] = {g_stopEvent, g_reloadEvent};
        DWORD count = 2;
        DWORD shellFoldersIndex = MAXDWORD;
        if (watchingShellFolders) {
            shellFoldersIndex = count;
            events[count++] = shellFoldersChange;
        }
        DWORD contentIndex = MAXDWORD;
        DWORD parentIndex = MAXDWORD;
        if (watch.content != INVALID_HANDLE_VALUE) {
            contentIndex = count;
            events[count++] = watch.content;
        }
        if (watch.parent != INVALID_HANDLE_VALUE) {
            parentIndex = count;
            events[count++] = watch.parent;
        }
        DWORD timeout = INFINITE;
        if (attemptsLeft > 0)
            timeout = kRetryDelayMs;
        else if (parentIndex == MAXDWORD)
            timeout = kDirectoryPollMs;
        DWORD result = WaitForMultipleObjects(count, events, FALSE, timeout);
        if (result == WAIT_FAILED)
            break;
        DWORD index = result - WAIT_OBJECT_0;
        bool reload = false;
        if (result == WAIT_TIMEOUT) {
            reload = attemptsLeft > 0;
        } else if (index == 1) {
            reload = true;
        } else if (index == shellFoldersIndex) {
            watchingShellFolders = watchShellFolders();
        } else if (index == contentIndex || index == parentIndex) {
            // Let a copy or a series of changes finish.
            if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0)
                break;
            FindNextChangeNotification(events[index]);
            reload = index == contentIndex;
        } else {
            break;
        }

        // The directory itself renamed, moved, deleted or created, or the
        // known folder moved: watch the directory its path names now. Without
        // one, the bar is hidden.
        bool fresh = result != WAIT_TIMEOUT;
        auto path = GetQuickLaunchPath();
        if (path != directory || GetDirectoryId(path) != watch.id) {
            directory = path;
            watch.Open(directory);
            reload = fresh = true;
        }
        if (!reload)
            continue;
        if (fresh)
            attemptsLeft = kRetryCount;

        bool done = Reload();
        attemptsLeft = done ? 0 : attemptsLeft - 1;
        if (!done && !attemptsLeft)
            Wh_Log(L"Giving up, taskbar not ready");
    }
    watch.Close();
    if (shellFolders)
        RegCloseKey(shellFolders);
    if (shellFoldersChange)
        CloseHandle(shellFoldersChange);
    if (SUCCEEDED(hr))
        CoUninitialize();
    return 0;
}

// ============================================================
// Windhawk callbacks
// ============================================================

using TrayUI_StartTaskbar_t = void(WINAPI*)(void*);
static TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original;
static void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    SetEvent(g_reloadEvent);  // Explorer has just rebuilt the taskbar
}

using CTaskListWnd_ComputeJumpViewPosition_t =
    HRESULT(WINAPI*)(void*, void*, int, winrt::Windows::Foundation::Point*,
                     void*, void*);
static CTaskListWnd_ComputeJumpViewPosition_t
    CTaskListWnd_ComputeJumpViewPosition_Original;
static HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(
    void* pThis, void* group, int param,
    winrt::Windows::Foundation::Point* point, void* hAlign, void* vAlign) {
    HRESULT hr = CTaskListWnd_ComputeJumpViewPosition_Original(
        pThis, group, param, point, hAlign, vAlign);
    int offset = g_jumpViewOffset;
    if (FAILED(hr) || !point || !offset)
        return hr;
    POINT at{std::lround(point->X), std::lround(point->Y)};
    if (MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST) != g_jumpViewMonitor)
        return hr;  // another display's taskbar, without the bar
    (g_jumpViewVertical ? point->Y : point->X) += static_cast<float>(offset);
    return hr;
}

BOOL Wh_ModInit() {
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return FALSE;

    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &Ref_count_base_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
         &TrayUI_StartTaskbar_Original,
         TrayUI_StartTaskbar_Hook},
        // Optional: without it, only the menus of the taskbar buttons are off.
        {{LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
         &CTaskListWnd_ComputeJumpViewPosition_Original,
         CTaskListWnd_ComputeJumpViewPosition_Hook,
         true},
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)))
        return FALSE;

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    // Signaled, so that the worker starts by building the bar.
    g_reloadEvent = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    return g_stopEvent && g_reloadEvent;
}

void Wh_ModAfterInit() {
    g_worker = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
}

void Wh_ModSettingsChanged() {
    SetEvent(g_reloadEvent);
}

void Wh_ModUninit() {
    SetEvent(g_stopEvent);
    if (g_worker) {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
    }
    // No click starts a thread once the bar is gone.
    if (HWND taskbar = FindTaskbarWindow())
        RunFromWindowThread(taskbar, RemoveBar);
    StopThreads();
    CloseHandle(g_reloadEvent);
    CloseHandle(g_stopEvent);
}

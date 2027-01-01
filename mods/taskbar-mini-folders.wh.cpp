// ==WindhawkMod==
// @id              taskbar-mini-folders
// @name            Taskbar Mini Folders
// @description     Adds mini folders with a 2x2 icon preview to the Windows 11 taskbar. Click one to open a panel with all its apps, files and shortcuts.
// @version         1.6.0
// @author          Sanekx Arcs
// @github          https://github.com/SanekxArcs
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -lshlwapi -lgdi32 -lmsimg32 -ldwmapi -lshcore -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Mini Folders

Adds mini folders to the Windows 11 taskbar, like the app folders on a phone.
Each mini folder is a small tile that shows the first four icons inside it.
Click the tile and a panel opens above the taskbar (or beside it, if the
taskbar is on the side of the screen) with everything in the folder. Click an
icon to launch it.

Use it to group apps (Work, Games, Tools) and keep the taskbar short.

![An open mini folder with its apps, files and folders](https://raw.githubusercontent.com/SanekxArcs/windhawk-mods/432c8c32ee7acce98576e52994c4f739e43944c0/taskbar-mini-folders-1.4.0/panel.png)

* **Drag and drop**: hold an item from the desktop or Explorer over a mini
  folder. The panel opens and you drop the item inside. Drag an item out of the
  panel to move it somewhere else.
* **Sorting**: by type or by name, with two buttons in the panel.
* **Folder icons**: a folder with its own icon shows it on the tile. The mod
  **Automatic Folder Icons** is supported too.

![A file is dragged from Explorer into a mini folder, then the items are sorted by name](https://raw.githubusercontent.com/SanekxArcs/windhawk-mods/432c8c32ee7acce98576e52994c4f739e43944c0/taskbar-mini-folders-1.4.0/drag-and-drop.gif)

## How it works

Every mini folder is a real folder on disk. By default it is
`%USERPROFILE%\TaskbarFolders\<folder name>`. The mod creates the folder the
first time you use **+ Add...** or **Open folder** in it, or drag something
into its panel, not before. Whatever is in that folder shows up in the mini
folder: shortcuts, programs, files and other folders. Hidden and system files
are skipped.

The **Type** and **Name** buttons in the panel choose the order. **Type** (the
default) shows folders first, then files, then shortcuts and programs, each
group sorted by name. **Name** sorts everything together by name. The choice is
remembered, applies to all mini folders, and also decides which four icons the
tile shows.

A folder inside a mini folder opens in the same panel. Go back with the arrow
button, the Backspace key or the back button of the mouse. If there are more
items than fit on the screen, scroll with the mouse wheel or the Page Up and
Page Down keys.

If a folder has its own icon (Properties > Customize > Change Icon), the tile
on the taskbar shows that icon instead of the four small icons. This can be
turned off in the settings.

![A mini folder with its own icon on the tile](https://raw.githubusercontent.com/SanekxArcs/windhawk-mods/432c8c32ee7acce98576e52994c4f739e43944c0/taskbar-mini-folders-1.4.0/folder-icon.png)

The mod **Automatic Folder Icons** is supported too. If it is enabled, a
`folder.ico` (or `favicon.ico`, if that mod uses it) inside a folder is shown on
the tile, in the 2x2 preview and in the panel, the same as in Explorer. The
`folder.ico` that is used as the icon is then not listed as an item of the
folder.

### Adding folders automatically

Turn on **Add every folder from TaskbarFolders automatically**, and every
folder inside `%USERPROFILE%\TaskbarFolders` that has something in it becomes
a mini folder. Put a new folder there and it shows up on the taskbar right
away. Delete or rename it, and the taskbar follows. An empty folder is left
out until you put something in it.

To leave one of these folders out, add it to the **Mini folders** list with
the same name and turn on **Hide this mini folder**. Folders from the list
come first, then the automatic ones, sorted by name.

### Placing every folder separately

With the position **Between the apps, as real taskbar buttons**, every mini
folder is a button like the button of an app. Drag each one where you want it:
one next to the Start button, another one at the end.

* **Pin it to keep its place**: right-click the button and choose **Pin to
  taskbar**. Buttons that are not pinned go to the end when Explorer restarts,
  and may change their order when you switch the virtual desktop.
* A pinned button is a taskbar pin of Windows, so it stays when you turn the mod
  off, choose another position or remove the mod. A click then opens the folder
  in Explorer. The mod can't unpin it: do that yourself if you no longer need
  it, also after you rename or move the folder.
* You can also drop an item right on the button, without waiting for the panel.
  To pin a shortcut to the taskbar next to a mini folder, drop it beside the
  button.
* The taskbar draws these buttons, so they have a line below the icon like a
  running app, and the folders are in Alt+Tab too. **Close window** does
  nothing: use **Hide this mini folder** in the settings. Don't use **End task**
  (only there if you turned it on in the Windows settings): the buttons belong
  to Explorer, so it restarts Explorer.

## Using it

| Action | Result |
|---|---|
| Click a mini folder | Opens its panel. Click it again, press Esc or click elsewhere to close the panel |
| Click an icon in the panel | Opens the app or file. A folder opens inside the panel |
| Right-click an icon | Open, Open in Explorer (folders), Open file location, Remove from this folder (Delete for real files and folders) |
| Drag an item onto a mini folder and wait a moment | Opens the panel, so you can drop the item inside. Hold it over a folder or the back button in the panel to go there |
| Drag an item out of the panel | Moves or copies it to where you drop it: the desktop, an Explorer window, another mini folder or a program. Esc cancels |
| **Type** / **Name** | Changes the order of the items |
| **+ Add...** | Pick apps or files. A shortcut to each one is created in the folder |
| **Open folder** | Opens the folder in Explorer, so you can drag items in, rename or delete them |

Dragging works like in Explorer, in both directions: on the same drive (for
example between a mini folder and the desktop) an item is moved, to another
drive it is copied. Hold Ctrl to copy, or Alt to create a shortcut. A program
that you drop an item on decides itself what to do with it.

"Remove from this folder" sends a shortcut to the Recycle Bin without asking.
For a real file or folder (not a shortcut) the menu item is called "Delete",
because it removes the real item: it goes to the Recycle Bin, and Windows may
ask you to confirm first. On a drive without a Recycle Bin (for example a
network drive) the item is deleted permanently, and Windows asks first.

The file picker of **+ Add...** starts in the Start menu programs folder, where
most installed apps have a shortcut.

## Settings

| Setting | Default | What it does |
|---|---|---|
| Mini folders | Apps, Work, Games | The list of mini folders. Each has a name and an optional path |
| Hide this mini folder | off | Hides one mini folder from the taskbar without deleting it. Its name, path and files stay, so you can show it again later |
| Add every folder from TaskbarFolders automatically | off | Every folder in `%USERPROFILE%\TaskbarFolders` that is not empty becomes a mini folder, also new ones |
| Show the folder's own icon on the tile | on | A folder with a custom icon shows that icon instead of the 2x2 preview |
| Folder path | empty | Leave empty to use `%USERPROFILE%\TaskbarFolders\<name>`. Any existing folder works, and environment variables are expanded |
| Position in the taskbar | Next to the Start button | Can also be after the last taskbar app, after a chosen number of taskbar icons, at the far left edge of the taskbar, or between the apps as real taskbar buttons |
| Number of taskbar icons before the mini folders | 3 | Only for "After a chosen number of taskbar icons". Start, Search and Task View count too. 0 = the same as "Next to the Start button" |
| Mini folder button size | 40 | Size of the tile, from 28 to 56. Real taskbar buttons have the size of the other icons |
| Icons per row in the opened folder | 4 | Width of the panel, from 1 to 10 icons |

Renaming a mini folder that uses the default path points it to a new, empty
folder. The old folder and its contents stay on disk.

The mini folders also work when the taskbar is on the left or right side of
the screen. Then the tiles form a column, "left" means "top", and the panel
opens beside the taskbar.

## Files and folders the mod creates

* The folder of a mini folder (by default inside `%USERPROFILE%\TaskbarFolders`),
  created when you first use **+ Add...** or **Open folder** in it, or drag
  something into its panel.
* The items you drop into the panel.
* The shortcuts that **+ Add...** puts into that folder.
* The icons of real taskbar buttons, in the mod's own storage folder. Windhawk
  deletes them when you remove the mod. A button that is still pinned then loses
  its icon, so unpin the buttons first.
* `%USERPROFILE%\TaskbarFolders` itself, if it doesn't exist yet when you turn
  on **Add every folder from TaskbarFolders automatically**.

Apart from these icons, they are your files. The mod never deletes them, so they stay on disk after
the mod is disabled or removed. Delete the `TaskbarFolders` folder yourself if
you no longer need it.

## Performance

* Folder contents and icons are read on a background thread, never on the
  taskbar thread, so a slow disk or a network folder can't freeze the taskbar.
* The mod doesn't scan anything in the background. It reads folders again only
  when something happens:
  * With **Add every folder from TaskbarFolders automatically** on, Windows
    tells the mod when files or folders are added, removed or renamed inside
    `TaskbarFolders`. The mod then reads only the top level of
    `TaskbarFolders` again, half a second after the last change.
  * When Windows reports that icons have changed (for example when Automatic
    Folder Icons is turned on or off), and once 10 seconds after the start, the
    icons on the tiles are read again.
  * After you drop something into a panel or drag something out of it, that
    folder is checked for up to 30 seconds, because Windows may still be
    copying.
* The tile preview is refreshed when you open the mini folder or change it
  from the panel.
* Icons are read only for the items you can see. A big folder opens fast, and
  the other icons are read when you scroll to them.
* Opening the same mini folder again reuses the icons that are already loaded.

## Limitations

* Windows 11 with the new taskbar only. It doesn't work with the old taskbar
  restored by ExplorerPatcher or similar tools.
* If you change a folder in Explorer, the tile preview updates the next time
  you open that mini folder.
* Items can't be dropped on the tile itself: wait until the panel opens and
  drop them there. Items are dragged out of the panel one at a time.
* The mini folders stay together as one group, and they can't be dragged
  between the taskbar icons, unless you choose the position **Between the apps,
  as real taskbar buttons**.
* With that position, and two monitors of the same size whose taskbars have
  different buttons, the first drag over a mini folder can take 1 to 2 seconds
  to open it. After that the mod knows which taskbar is which.
* Pictures show the icon of their file type, not a preview of the picture.
* If another mod or a Windows 11 Taskbar Styler theme already moves the
  taskbar buttons (with a render transform), the mini folders don't move the
  buttons aside, and they can cover the first buttons. Then use the position
  "After a chosen number of taskbar icons".

Tip: unpin the normal taskbar icons and keep everything in mini folders.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- folders:
  - - name: Apps
      $name: Folder name
    - path: ""
      $name: Folder path (empty = %USERPROFILE%\TaskbarFolders\<name>)
    - hidden: false
      $name: Hide this mini folder
      $description: Hides it from the taskbar but keeps its name, path and files, so you can show it again later
  - - name: Work
      $name: Folder name
    - path: ""
      $name: Folder path (empty = %USERPROFILE%\TaskbarFolders\<name>)
    - hidden: false
      $name: Hide this mini folder
      $description: Hides it from the taskbar but keeps its name, path and files, so you can show it again later
  - - name: Games
      $name: Folder name
    - path: ""
      $name: Folder path (empty = %USERPROFILE%\TaskbarFolders\<name>)
    - hidden: false
      $name: Hide this mini folder
      $description: Hides it from the taskbar but keeps its name, path and files, so you can show it again later
  $name: Mini folders
- autoAdd: false
  $name: Add every folder from TaskbarFolders automatically
  $description: >-
    Every folder inside %USERPROFILE%\TaskbarFolders becomes a mini folder,
    also new ones you put there later. Empty folders are left out. To leave
    one out, add it to the list above with the same name and turn on "Hide
    this mini folder".
- folderIcon: true
  $name: Show the folder's own icon on the tile
  $description: >-
    If a folder has a custom icon (Properties > Customize > Change Icon, saved
    in desktop.ini), the tile shows that icon instead of the 2x2 preview. Icons
    from the mod "Automatic Folder Icons" (folder.ico) work too.
- position: left
  $name: Position in the taskbar
  $options:
  - left: Next to the Start button (with the apps)
  - right: After the last taskbar app
  - after: After a chosen number of taskbar icons
  - edge: Far left edge of the taskbar (top edge if the taskbar is vertical)
  - buttons: Between the apps, as real taskbar buttons (drag them anywhere)
- afterIcons: 3
  $name: Number of taskbar icons before the mini folders
  $description: >-
    Only for the position "After a chosen number of taskbar icons". Counted
    from the left (from the top on a vertical taskbar). Start, Search and Task
    View count as icons too. 0 puts the mini folders before the first icon,
    the same as "Next to the Start button".
- buttonSize: 40
  $name: Mini folder button size (28 to 56)
- columns: 4
  $name: Icons per row in the opened folder (1 to 10)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <propsys.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <windowsx.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>  // ButtonBase::Click
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

// ============================================================================
//  Settings
// ============================================================================

struct FolderDef {
    std::wstring name;
    std::wstring dir;  // expanded, absolute

    bool operator==(const FolderDef&) const = default;
};

enum PositionMode { kPosStart = 0, kPosEnd = 1, kPosEdge = 2, kPosAfter = 3, kPosButtons = 4 };

struct Settings {
    // What the taskbar shows: the visible folders of the list, then (with
    // autoAdd) the other folders found in autoRoot.
    std::vector<FolderDef> folders;
    std::vector<FolderDef> listed;          // visible folders of the list
    std::vector<std::wstring> listedDirs;   // all folders of the list, hidden too
    bool autoAdd = false;
    std::wstring autoRoot;
    bool folderIcon = true;
    int mode = 0;  // PositionMode
    int afterIcons = 3;  // for kPosAfter
    int buttonSize = 40;
    int columns = 4;
    unsigned generation = 0;
};

std::mutex g_settingsMutex;
Settings g_settings;

Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

std::wstring ExpandEnv(const std::wstring& s) {
    WCHAR buf[2048];
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), buf, ARRAYSIZE(buf));
    if (n == 0 || n > ARRAYSIZE(buf)) {
        return s;
    }
    return buf;
}

std::wstring SanitizeFileName(std::wstring s) {
    for (auto& c : s) {
        if (wcschr(L"\\/:*?\"<>|", c) || c < 32) {
            c = L'_';
        }
    }
    while (!s.empty() && (s.back() == L' ' || s.back() == L'.')) {
        s.pop_back();
    }
    return s.empty() ? L"Folder" : s;
}

// The visible subfolders of `root`, sorted by name.
std::vector<FolderDef> ListSubfolders(const std::wstring& root) {
    std::vector<FolderDef> result;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((root + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return result;
    }
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
            (fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) ||
            wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
            continue;
        }
        result.push_back({fd.cFileName, root + L"\\" + fd.cFileName});
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    std::sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
    });
    return result;
}

// True if the folder has at least one item that a mini folder would show.
bool HasVisibleItems(const std::wstring& dir) {
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    bool found = false;
    do {
        found = wcscmp(fd.cFileName, L".") != 0 && wcscmp(fd.cFileName, L"..") != 0 &&
                // Usually only the folder's icon, see ListFolder.
                _wcsicmp(fd.cFileName, L"folder.ico") != 0 &&
                !(fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM));
    } while (!found && FindNextFileW(h, &fd));
    FindClose(h);
    return found;
}

// The list folders, then the auto-added ones that are not in the list (a
// hidden list entry keeps its folder out). Reads the disk: never call it on
// the taskbar thread.
std::vector<FolderDef> BuildFolderList(const Settings& s) {
    std::vector<FolderDef> folders = s.listed;
    if (s.autoAdd) {
        for (auto& f : ListSubfolders(s.autoRoot)) {
            bool known = std::any_of(s.listedDirs.begin(), s.listedDirs.end(),
                                     [&](const std::wstring& d) {
                                         return _wcsicmp(d.c_str(), f.dir.c_str()) == 0;
                                     });
            // Empty folders are left out until something is put in them.
            if (!known && HasVisibleItems(f.dir)) {
                folders.push_back(std::move(f));
            }
        }
    }
    return folders;
}

// Reads the auto-added folders again. Returns true if the list changed.
bool UpdateAutoFolders() {
    Settings s = GetSettings();
    if (!s.autoAdd) {
        return false;
    }
    std::vector<FolderDef> folders = BuildFolderList(s);
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    if (g_settings.generation != s.generation || g_settings.folders == folders) {
        return false;  // settings reloaded meanwhile, or nothing new
    }
    g_settings.folders = std::move(folders);
    return true;
}

// scanAutoFolders: false in Wh_ModInit, which runs on Explorer's own thread
// while Explorer starts, so it must not read the disk. The popup thread adds
// the automatic folders a moment later (kTimerAutoScan).
void LoadSettings(bool scanAutoFolders) {
    Settings s;
    for (int i = 0; i < 64; i++) {
        std::wstring n = WindhawkUtils::StringSetting::make(L"folders[%d].name", i).get();
        std::wstring p = WindhawkUtils::StringSetting::make(L"folders[%d].path", i).get();
        if (n.empty() && p.empty()) {
            break;
        }

        FolderDef f;
        if (p.empty()) {
            p = L"%USERPROFILE%\\TaskbarFolders\\" + SanitizeFileName(n);
        }
        f.dir = ExpandEnv(p);
        while (f.dir.size() > 3 && (f.dir.back() == L'\\' || f.dir.back() == L'/')) {
            f.dir.pop_back();
        }
        f.name = n.empty() ? std::wstring(PathFindFileNameW(f.dir.c_str())) : n;
        s.listedDirs.push_back(f.dir);

        // "Hide this mini folder": skipped, but its settings and files stay.
        // A missing value (settings saved by version 1.0.0) reads as 0, shown.
        if (Wh_GetIntSetting(L"folders[%d].hidden", i)) {
            continue;
        }

        // The folder is not created here: see EnsureFolderExists.
        s.listed.push_back(std::move(f));
    }

    s.autoAdd = Wh_GetIntSetting(L"autoAdd") != 0;
    s.autoRoot = ExpandEnv(L"%USERPROFILE%\\TaskbarFolders");
    s.folderIcon = Wh_GetIntSetting(L"folderIcon") != 0;
    s.folders = scanAutoFolders ? BuildFolderList(s) : s.listed;

    WindhawkUtils::StringSetting position = WindhawkUtils::StringSetting::make(L"position");
    s.mode = wcscmp(position.get(), L"right") == 0   ? kPosEnd
             : wcscmp(position.get(), L"edge") == 0  ? kPosEdge
             : wcscmp(position.get(), L"after") == 0 ? kPosAfter
             : wcscmp(position.get(), L"buttons") == 0 ? kPosButtons
                                                     : kPosStart;
    s.afterIcons = std::clamp(Wh_GetIntSetting(L"afterIcons"), 0, 99);
    if (s.mode == kPosAfter && s.afterIcons == 0) {
        // "Before the first icon" is the same place as "next to the Start
        // button". Giving the first taskbar icon a leading margin instead
        // could make the taskbar lay out forever and crash explorer.exe.
        s.mode = kPosStart;
    }

    s.buttonSize = std::clamp(Wh_GetIntSetting(L"buttonSize"), 28, 56);
    s.columns = std::clamp(Wh_GetIntSetting(L"columns"), 1, 10);

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    s.generation = g_settings.generation + 1;
    g_settings = std::move(s);
}

// ============================================================================
//  Folder contents + icons
// ============================================================================

// A mini folder's directory is created only when the user acts on it
// ("+ Add...", "Open folder"), so the mod leaves nothing on disk for folders
// that are never used.
void EnsureFolderExists(const std::wstring& dir) {
    SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
}

bool IsShortcutExt(PCWSTR path) {
    PCWSTR ext = PathFindExtensionW(path);
    return _wcsicmp(ext, L".lnk") == 0 || _wcsicmp(ext, L".url") == 0;
}

std::wstring DisplayNameOf(const std::wstring& path) {
    std::wstring name = PathFindFileNameW(path.c_str());
    PCWSTR ext = PathFindExtensionW(name.c_str());
    if (_wcsicmp(ext, L".lnk") == 0 || _wcsicmp(ext, L".url") == 0 ||
        _wcsicmp(ext, L".exe") == 0) {
        name.resize(ext - name.c_str());
    }
    return name;
}

// The icon file that the mod "Automatic Folder Icons" uses for a folder
// (folder.ico or favicon.ico inside it), or empty. The shell is asked, and that
// mod answers if it's enabled, so its own settings and checks apply. Without
// it the shell never names these files. Needs COM: popup thread only.
std::wstring GetAutoFolderIconFile(const std::wstring& dir) {
    std::wstring result;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(dir.c_str(), nullptr, &pidl, 0, nullptr))) {
        return result;
    }
    winrt::com_ptr<IShellFolder> parent;
    PCUITEMID_CHILD child = nullptr;
    winrt::com_ptr<IExtractIconW> extract;
    if (SUCCEEDED(SHBindToParent(pidl, IID_PPV_ARGS(parent.put()), &child)) &&
        SUCCEEDED(parent->GetUIObjectOf(nullptr, 1, &child, IID_IExtractIconW, nullptr,
                                        extract.put_void())) &&
        extract) {
        WCHAR file[MAX_PATH] = L"";
        int index = 0;
        UINT flags = 0;
        if (extract->GetIconLocation(0, file, ARRAYSIZE(file), &index, &flags) == S_OK) {
            for (PCWSTR name : {L"\\folder.ico", L"\\favicon.ico"}) {
                if (_wcsicmp(file, (dir + name).c_str()) == 0) {
                    result = file;
                }
            }
        }
    }
    ILFree(pidl);
    return result;
}

enum SortMode { kSortType = 0, kSortName = 1 };

// Chosen with the buttons in the panel, saved in the mod's storage.
std::atomic<int> g_sortMode{kSortType};

// The groups of kSortType: folders, files, shortcuts and programs.
int TypeRank(const std::wstring& path, bool isDir) {
    if (isDir) {
        return 0;
    }
    return IsShortcutExt(path.c_str()) ||
                   _wcsicmp(PathFindExtensionW(path.c_str()), L".exe") == 0
               ? 2
               : 1;
}

// Lists the visible items of a folder in the chosen order. `stamp`
// receives a value that changes when an item is added, removed, renamed or
// modified.
std::vector<std::wstring> ListFolder(const std::wstring& dir, ULONGLONG* stamp = nullptr) {
    struct Entry {
        std::wstring path;
        std::wstring name;
        int rank;
    };
    std::vector<Entry> entries;
    std::vector<std::wstring> items;
    bool byType = g_sortMode == kSortType;
    if (stamp) {
        *stamp = 0;
    }
    ULONGLONG sum = 0;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return items;
    }
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
            continue;
        }
        if (fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) {
            continue;
        }
        // Not an item if it's only there to be this folder's icon.
        if (_wcsicmp(fd.cFileName, L"folder.ico") == 0 &&
            _wcsicmp(GetAutoFolderIconFile(dir).c_str(), (dir + L"\\folder.ico").c_str()) == 0) {
            continue;
        }
        ULONGLONG written = ((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) |
                            fd.ftLastWriteTime.dwLowDateTime;
        sum += (written ^ std::hash<std::wstring_view>{}(fd.cFileName)) * 0x9E3779B97F4A7C15ULL;
        std::wstring path = dir + L"\\" + fd.cFileName;
        bool isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        int rank = byType ? TypeRank(path, isDir) : 0;
        entries.push_back({path, DisplayNameOf(path), rank});
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    if (stamp) {
        *stamp = sum;
    }

    std::sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) {
        if (a.rank != b.rank) {
            return a.rank < b.rank;
        }
        return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
    });
    for (auto& e : entries) {
        items.push_back(std::move(e.path));
    }
    return items;
}

// Premultiplied BGRA pixels, top-down.
struct IconPixels {
    int w = 0;
    int h = 0;
    std::vector<BYTE> bgra;

    bool operator==(const IconPixels&) const = default;
};

void NormalizeAlpha(IconPixels& out);

bool GetIconPixels(const std::wstring& path, int size, IconPixels& out) {
    winrt::com_ptr<IShellItemImageFactory> factory;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           IID_PPV_ARGS(factory.put())))) {
        return false;
    }

    HBITMAP hbm = nullptr;
    if (FAILED(factory->GetImage({size, size}, SIIGBF_ICONONLY, &hbm)) || !hbm) {
        return false;
    }

    BITMAP bm{};
    GetObject(hbm, sizeof(bm), &bm);
    if (bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        DeleteObject(hbm);
        return false;
    }

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = bm.bmWidth;
    bi.bmiHeader.biHeight = -bm.bmHeight;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    out.w = bm.bmWidth;
    out.h = bm.bmHeight;
    out.bgra.assign((size_t)out.w * out.h * 4, 0);

    HDC dc = GetDC(nullptr);
    int lines = GetDIBits(dc, hbm, 0, out.h, out.bgra.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    DeleteObject(hbm);
    if (lines == 0) {
        return false;
    }
    NormalizeAlpha(out);
    return true;
}

// Reads a 32-bit bitmap (top-down) into `bgra`. Returns false on failure.
bool ReadBitmap32(HBITMAP hbm, int w, int h, std::vector<BYTE>& bgra) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    bgra.assign((size_t)w * h * 4, 0);
    HDC dc = GetDC(nullptr);
    int lines = GetDIBits(dc, hbm, 0, h, bgra.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    return lines != 0;
}

bool IconToPixels(HICON icon, IconPixels& out) {
    ICONINFO ii{};
    if (!GetIconInfo(icon, &ii)) {
        return false;
    }
    bool ok = false;
    BITMAP bm{};
    if (ii.hbmColor && GetObject(ii.hbmColor, sizeof(bm), &bm) && bm.bmWidth > 0 &&
        bm.bmHeight > 0) {
        out.w = bm.bmWidth;
        out.h = bm.bmHeight;
        ok = ReadBitmap32(ii.hbmColor, out.w, out.h, out.bgra);
        bool anyAlpha = false;
        for (size_t i = 3; ok && i < out.bgra.size(); i += 4) {
            anyAlpha = anyAlpha || out.bgra[i];
        }
        // An old icon without alpha: the mask says what is transparent.
        std::vector<BYTE> mask;
        if (ok && !anyAlpha && ii.hbmMask && ReadBitmap32(ii.hbmMask, out.w, out.h, mask)) {
            for (size_t i = 0; i < out.bgra.size(); i += 4) {
                bool transparent = mask[i] != 0;
                out.bgra[i + 3] = transparent ? 0 : 255;
                if (transparent) {
                    out.bgra[i] = out.bgra[i + 1] = out.bgra[i + 2] = 0;
                }
            }
        }
    }
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    if (ok) {
        NormalizeAlpha(out);
    }
    return ok;
}

bool LoadIconFile(const std::wstring& file, int index, int size, IconPixels& out) {
    HICON icon = nullptr;
    if (SHDefExtractIconW(file.c_str(), index, 0, &icon, nullptr, MAKELONG(size, size)) != S_OK ||
        !icon) {
        return false;
    }
    bool ok = IconToPixels(icon, out);
    DestroyIcon(icon);
    return ok;
}

// The custom icon of a folder: the one from "Automatic Folder Icons", which
// also wins in Explorer, else the one set in its desktop.ini (IconResource, or
// IconFile + IconIndex). If the icon path no longer exists (the folder was
// moved) but a file with that name is inside the folder, that file is used.
bool GetFolderCustomIcon(const std::wstring& dir, int size, IconPixels& out) {
    std::wstring autoIcon = GetAutoFolderIconFile(dir);
    if (!autoIcon.empty() && LoadIconFile(autoIcon, 0, size, out)) {
        return true;
    }

    std::wstring ini = dir + L"\\desktop.ini";
    if (GetFileAttributesW(ini.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return false;
    }
    WCHAR buf[1024] = L"";
    std::wstring file;
    int index = 0;
    if (GetPrivateProfileStringW(L".ShellClassInfo", L"IconResource", L"", buf, ARRAYSIZE(buf),
                                 ini.c_str()) &&
        *buf) {
        file = buf;
        size_t comma = file.rfind(L',');
        if (comma != std::wstring::npos) {
            index = _wtoi(file.c_str() + comma + 1);
            file.resize(comma);
        }
    } else if (GetPrivateProfileStringW(L".ShellClassInfo", L"IconFile", L"", buf, ARRAYSIZE(buf),
                                        ini.c_str()) &&
               *buf) {
        file = buf;
        index = GetPrivateProfileIntW(L".ShellClassInfo", L"IconIndex", 0, ini.c_str());
    }
    while (!file.empty() && (file.back() == L' ' || file.back() == L'"')) {
        file.pop_back();
    }
    while (!file.empty() && (file.front() == L' ' || file.front() == L'"')) {
        file.erase(0, 1);
    }
    if (file.empty()) {
        return false;
    }
    file = ExpandEnv(file);
    if (PathIsRelativeW(file.c_str())) {
        file = dir + L"\\" + file;
    }
    if (GetFileAttributesW(file.c_str()) == INVALID_FILE_ATTRIBUTES) {
        std::wstring local = dir + L"\\" + PathFindFileNameW(file.c_str());
        if (GetFileAttributesW(local.c_str()) == INVALID_FILE_ATTRIBUTES) {
            return false;
        }
        file = local;
    }

    return LoadIconFile(file, index, size, out);
}

// The icon of a folder item: its own custom icon if it has one, else what
// the shell shows.
bool GetItemIconPixels(const std::wstring& path, int size, IconPixels& out) {
    DWORD attr = GetFileAttributesW(path.c_str());
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) &&
        GetFolderCustomIcon(path, size, out)) {
        return true;
    }
    return GetIconPixels(path, size, out);
}

// Makes the pixels premultiplied, with alpha. Pixels without any alpha are
// made opaque.
void NormalizeAlpha(IconPixels& out) {
    bool anyAlpha = false;
    bool premultiplied = true;
    for (size_t i = 0; i < out.bgra.size(); i += 4) {
        BYTE a = out.bgra[i + 3];
        if (a) {
            anyAlpha = true;
        }
        if (out.bgra[i] > a || out.bgra[i + 1] > a || out.bgra[i + 2] > a) {
            premultiplied = false;
        }
    }
    for (size_t i = 0; i < out.bgra.size(); i += 4) {
        if (!anyAlpha) {
            out.bgra[i + 3] = 255;
        } else if (!premultiplied) {
            BYTE a = out.bgra[i + 3];
            out.bgra[i] = (BYTE)(out.bgra[i] * a / 255);
            out.bgra[i + 1] = (BYTE)(out.bgra[i + 1] * a / 255);
            out.bgra[i + 2] = (BYTE)(out.bgra[i + 2] * a / 255);
        }
    }
}

// ============================================================================
//  Taskbar helpers
// ============================================================================

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid;
            WCHAR cls[32];
            if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId() &&
                GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

HWND GetTaskbarUiWnd() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }
    return FindWindowEx(hTaskbarWnd, nullptr,
                        L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param{proc, procParam};
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return true;
}

FrameworkElement EnumChildElements(FrameworkElement element,
                                   std::function<bool(FrameworkElement)> callback) {
    int count = wuxm::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (child && callback(child)) {
            return child;
        }
    }
    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

// ============================================================================
//  XAML injection (runs on the taskbar UI thread)
// ============================================================================

constexpr WCHAR kPanelName[] = L"WhMiniFoldersPanel";
constexpr double kSpacing = 4;
constexpr double kPanelSideMargin = 4;

const UINT WM_APP_SHOW_FOLDER = WM_APP + 0x51;
const UINT WM_APP_DRAG_ENTER = WM_APP + 0x55;
const UINT WM_APP_DRAG_LEAVE = WM_APP + 0x56;

std::atomic<bool> g_unloading;
std::atomic<HWND> g_popupWnd;

// Counts the queued injection callbacks that still exist, run or not, so
// Wh_ModUninit can wait until none of them is left in the dispatcher.
std::atomic<int> g_pendingDispatch;

struct PendingDispatchGuard {
    PendingDispatchGuard() { g_pendingDispatch++; }
    ~PendingDispatchGuard() { g_pendingDispatch--; }
    PendingDispatchGuard(const PendingDispatchGuard&) = delete;
    PendingDispatchGuard& operator=(const PendingDispatchGuard&) = delete;
};

struct FrameState {
    winrt::weak_ref<FrameworkElement> frame;
    bool queued = false;
    bool injected = false;
    int attempts = 0;
    HWND bar = nullptr;  // see FindButtonPlaces
};

// The taskbar icon that got extra margin to make a gap for the mini folders
// (position "after a chosen number of taskbar icons").
struct GapState {
    winrt::weak_ref<FrameworkElement> item;
    Thickness originalMargin{};
    // Moving the gap to another icon makes the taskbar lay out again. If
    // that keeps happening, the layout never settles: give up instead.
    // After giving up, the panel stays next to the icon that has the gap,
    // and the mod tries again a while later.
    ULONGLONG windowStart = 0;
    int moves = 0;
    bool gaveUp = false;
    ULONGLONG gaveUpAt = 0;

    // Moves of the panel (or of the buttons at the edge) in a short time.
    ULONGLONG panelWindowStart = 0;
    int panelMoves = 0;

    // Every move makes XAML lay out again, and Explorer crashes ("layout cycle")
    // if that never ends. So stop after many moves in a row, for a moment.
    bool MayMove() {
        ULONGLONG now = GetTickCount64();
        if (now - panelWindowStart > 1000) {
            panelWindowStart = now;
            panelMoves = 0;
        }
        return ++panelMoves <= 100;
    }
};

// Positions are whole pixels here, but XAML rounds them to the pixels of the
// screen: with a scale like 125% the result is up to 0.9 off. Following such a
// difference would move the panel back and forth forever.
bool NeedsMove(double current, double wanted) {
    return std::abs(wanted - current) > 1.0;
}

void RestoreGap(GapState& gap) {
    if (auto item = gap.item.get()) {
        item.Margin(gap.originalMargin);
    }
    gap.item = nullptr;
}

struct Injected {
    winrt::weak_ref<FrameworkElement> frame;
    winrt::weak_ref<wuxc::Panel> rootGrid;
    winrt::weak_ref<FrameworkElement> repeater;
    winrt::weak_ref<wuxc::StackPanel> panel;
    bool setTransform = false;
    winrt::event_token layoutToken{};
    std::shared_ptr<GapState> gap;
    // Boxed DragEventHandlers of the frame, see WatchDrags.
    winrt::Windows::Foundation::IInspectable dragOverHandler;
    winrt::Windows::Foundation::IInspectable dragEndHandler;
};

struct ClickReg {
    winrt::weak_ref<wuxc::Button> button;
    winrt::event_token token;
};

// UI thread only.
std::vector<FrameState> g_frames;
std::vector<Injected> g_injected;
std::vector<ClickReg> g_clickRegs;

// What a mini folder button shows: the first items of the folder and their
// icons. Filled on the popup thread (RefreshPreviews), so the taskbar thread
// never touches the disk.
struct FolderPreview {
    std::wstring dir;
    bool loaded = false;
    std::vector<std::wstring> paths;
    std::vector<IconPixels> icons;  // same size as paths; w == 0 if no icon
    IconPixels folderIcon;  // the folder's own icon (desktop.ini); w == 0 if none

    bool operator==(const FolderPreview&) const = default;
};

constexpr size_t kPreviewCount = 4;
constexpr int kPreviewIconPx = 32;
constexpr int kFolderIconPx = 64;
// For kPosButtons: a whole button icon, and each of the four items in it.
constexpr int kButtonIconPx = 48;
constexpr int kButtonItemPx = 19;
constexpr WCHAR kButtonAppIdPrefix[] = L"Windhawk.TaskbarMiniFolders.";

std::mutex g_previewMutex;
std::vector<FolderPreview> g_previews;  // by folder index

// The taskbar thread's dispatcher queue. Other threads use it to ask the
// taskbar thread to do something later, without sending it a message: a sent
// message can arrive in the middle of the taskbar's own work.
std::mutex g_uiQueueMutex;
// Released with `g_uiQueue = nullptr;` in Wh_ModUninit. No destructor at
// process exit: the taskbar thread is already gone then.
[[clang::no_destroy]] winrt::Windows::System::DispatcherQueue g_uiQueue{nullptr};

std::wstring HashText(const void* data, size_t size) {
    ULONGLONG hash = 14695981039346656037ull;  // FNV-1a
    for (size_t i = 0; i < size; i++) {
        hash = (hash ^ ((const BYTE*)data)[i]) * 1099511628211ull;
    }
    WCHAR text[17];
    swprintf_s(text, L"%016llX", hash);
    return text;
}

// The last part of the app ID of a folder's taskbar button. Pinning remembers
// it, so it must never change for a folder.
std::wstring ButtonId(std::wstring dir) {
    CharUpperBuffW(dir.data(), (DWORD)dir.size());
    return HashText(dir.data(), dir.size() * sizeof(WCHAR));
}

FrameState* FindFrameState(FrameworkElement const& frame) {
    for (auto& s : g_frames) {
        if (auto f = s.frame.get(); f && f == frame) {
            return &s;
        }
    }
    return nullptr;
}

wuxm::ImageSource MakeImageSource(const IconPixels& px) {
    wuxm::Imaging::WriteableBitmap wb(px.w, px.h);
    auto buffer = wb.PixelBuffer();

    // Windows::Storage::Streams::IBufferByteAccess
    static constexpr GUID IID_IBufferByteAccess = {
        0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
    struct IBufferByteAccessLocal : ::IUnknown {
        virtual HRESULT STDMETHODCALLTYPE Buffer(BYTE** value) = 0;
    };

    winrt::com_ptr<IBufferByteAccessLocal> access;
    winrt::check_hresult(static_cast<::IUnknown*>(winrt::get_abi(buffer))
                             ->QueryInterface(IID_IBufferByteAccess, access.put_void()));
    BYTE* data = nullptr;
    winrt::check_hresult(access->Buffer(&data));
    memcpy(data, px.bgra.data(), std::min<size_t>(px.bgra.size(), buffer.Capacity()));
    wb.Invalidate();
    return wb;
}

void OnFolderButtonClick(int folderIndex) {
    POINT pt;
    GetCursorPos(&pt);
    if (g_popupWnd) {
        PostMessage(g_popupWnd, WM_APP_SHOW_FOLDER, folderIndex, MAKELPARAM(pt.x, pt.y));
    }
}

wuxc::Button MakeFolderButton(int index, const FolderDef& folder, int size,
                              const FolderPreview* preview) {
    wuxc::Button button;
    button.Width(size);
    button.Height(size);
    button.Padding(Thickness{0, 0, 0, 0});
    button.BorderThickness(Thickness{0, 0, 0, 0});
    button.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
    button.CornerRadius(CornerRadius{4, 4, 4, 4});
    button.HorizontalContentAlignment(HorizontalAlignment::Center);
    button.VerticalContentAlignment(VerticalAlignment::Center);
    wuxc::ToolTipService::SetToolTip(button, winrt::box_value(folder.name));
    Automation::AutomationProperties::SetName(button, folder.name);

    double tile = std::round(size * 0.78);
    double gap = 2;
    double pad = 3;
    double mini = std::floor((tile - pad * 2 - gap) / 2);

    wuxc::Border border;
    border.Width(tile);
    border.Height(tile);
    border.CornerRadius(CornerRadius{6, 6, 6, 6});
    border.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Color{0x40, 0x80, 0x80, 0x80}));
    border.Padding(Thickness{pad, pad, pad, pad});

    if (!preview || !preview->loaded || preview->dir != folder.dir) {
        // Not read yet: an empty tile. The panel is rebuilt once it's ready.
    } else if (preview->folderIcon.w > 0 && preview->folderIcon.h > 0) {
        // The folder's own icon, like a normal taskbar app icon.
        border.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
        border.Padding(Thickness{0, 0, 0, 0});
        wuxc::Image image;
        double iconSize = std::round(tile * 0.85);
        image.Width(iconSize);
        image.Height(iconSize);
        image.Stretch(wuxm::Stretch::Uniform);
        image.Source(MakeImageSource(preview->folderIcon));
        border.Child(image);
    } else if (preview->paths.empty()) {
        wuxc::FontIcon icon;
        icon.Glyph(L"\uE8B7");  // folder
        icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
        icon.FontSize(std::round(tile * 0.5));
        border.Child(icon);
    } else {
        wuxc::Grid grid;
        grid.RowSpacing(gap);
        grid.ColumnSpacing(gap);
        for (int i = 0; i < 2; i++) {
            wuxc::RowDefinition row;
            row.Height(GridLengthHelper::FromPixels(mini));
            grid.RowDefinitions().Append(row);
            wuxc::ColumnDefinition col;
            col.Width(GridLengthHelper::FromPixels(mini));
            grid.ColumnDefinitions().Append(col);
        }
        for (size_t i = 0; i < preview->icons.size(); i++) {
            const IconPixels& px = preview->icons[i];
            if (px.w <= 0 || px.h <= 0) {
                continue;
            }
            wuxc::Image image;
            image.Width(mini);
            image.Height(mini);
            image.Stretch(wuxm::Stretch::Uniform);
            image.Source(MakeImageSource(px));
            wuxc::Grid::SetRow(image, (int)(i / 2));
            wuxc::Grid::SetColumn(image, (int)(i % 2));
            grid.Children().Append(image);
        }
        border.Child(grid);
    }

    button.Content(border);

    auto token = button.Click([index](auto const&, auto const&) {
        OnFolderButtonClick(index);
    });

    g_clickRegs.push_back({winrt::make_weak(button), token});

    return button;
}

// Are the taskbar icons aligned to the left (Settings > Personalization >
// Taskbar > Taskbar behaviors)? Asked on every layout pass, so the registry is
// read at most twice a second.
bool IsTaskbarLeftAligned() {
    static ULONGLONG lastRead;
    static bool leftAligned;
    ULONGLONG now = GetTickCount64();
    if (!lastRead || now - lastRead >= 500) {
        DWORD value = 1, size = sizeof(value);
        RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
                     L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &value, &size);
        leftAligned = value == 0;
        lastRead = now;
    }
    return leftAligned;
}

// How far the app buttons are moved to make room for the mini folders.
// Centered icons: half the panel width, so folders + apps stay centered.
// Left-aligned icons: the whole width when the folders come first, nothing
// when they come last. At the far left edge this is only the first guess:
// the layout handler then moves the buttons just as far as needed to clear
// the mini folders.
double RepeaterShift(int mode, double width, bool leftAligned) {
    if (mode == kPosEdge) {
        return leftAligned ? width : 0;
    }
    if (mode == kPosStart) {
        return leftAligned ? width : width / 2;
    }
    return leftAligned ? 0 : -width / 2;
}

void RebuildAllPanels();

// The taskbar is vertical when it's placed on the left or right side of the
// screen. Unknown (not laid out yet) counts as horizontal; the LayoutUpdated
// handler rebuilds the panel once the real size is known.
bool IsVerticalLayout(FrameworkElement const& rootGrid) {
    double w = rootGrid.ActualWidth(), h = rootGrid.ActualHeight();
    return w > 0 && h > 0 && h > w;
}

// UI thread. Rebuilds the panels from the dispatcher, not from inside a
// layout event. Several requests in a row become one rebuild.
bool g_rebuildQueued = false;

void QueuePreviewRefresh();

void QueueRebuildOnUiThread() {
    if (g_rebuildQueued || g_unloading) {
        return;
    }
    auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    if (!queue) {
        return;
    }
    auto pending = std::make_shared<PendingDispatchGuard>();
    g_rebuildQueued = true;
    bool queued = queue.TryEnqueue([pending]() {
        g_rebuildQueued = false;
        if (g_unloading) {
            return;
        }
        try {
            RebuildAllPanels();
        } catch (...) {
            Wh_Log(L"Rebuild error %08X", winrt::to_hresult());
        }
    });
    if (!queued) {
        g_rebuildQueued = false;
    }
}

// When something is dragged over a tile, tells the popup thread, which opens the
// panel after a moment.
//
// This only listens to the drag events of the taskbar frame. The tiles must not
// be drop targets (AllowDrop) themselves: the frame starts its own drag
// handling only in a DragEnter that was raised on the frame itself, and a
// DragOver without it terminates Explorer.
//
// folderAt returns the index of the mini folder at the event's position, or -1.
void WatchDrags(Injected& inj, FrameworkElement const& frame,
                std::function<int(DragEventArgs const&)> folderAt) {
    auto hovered = std::make_shared<int>(-1);
    auto setHovered = [hovered](int index) {
        if (*hovered == index) {
            return;
        }
        if (g_popupWnd && *hovered >= 0) {
            PostMessage(g_popupWnd, WM_APP_DRAG_LEAVE, *hovered, 0);
        }
        *hovered = index;
        if (g_popupWnd && index >= 0) {
            POINT pt;
            GetCursorPos(&pt);
            PostMessage(g_popupWnd, WM_APP_DRAG_ENTER, index, MAKELPARAM(pt.x, pt.y));
        }
    };

    inj.dragOverHandler = winrt::box_value(DragEventHandler(
        [setHovered, folderAt = std::move(folderAt)](auto const&, DragEventArgs const& e) {
            try {
                setHovered(g_unloading ? -1 : folderAt(e));
            } catch (...) {
                Wh_Log(L"Drag error %08X", winrt::to_hresult());
            }
        }));
    inj.dragEndHandler = winrt::box_value(
        DragEventHandler([setHovered](auto const&, auto const&) { setHovered(-1); }));

    // The frame marks the events as handled.
    frame.AddHandler(UIElement::DragOverEvent(), inj.dragOverHandler, true);
    frame.AddHandler(UIElement::DragLeaveEvent(), inj.dragEndHandler, true);
    frame.AddHandler(UIElement::DropEvent(), inj.dragEndHandler, true);
}

bool IsDragOver(FrameworkElement const& element, DragEventArgs const& e) {
    auto pt = e.GetPosition(element);
    return pt.X >= 0 && pt.Y >= 0 && pt.X < element.ActualWidth() && pt.Y < element.ActualHeight();
}

// The mini folder whose tile is under the dragged item.
int DraggedOverTile(wuxc::Panel const& panel, DragEventArgs const& e) {
    auto tiles = panel.Children();
    for (uint32_t i = 0; i < tiles.Size(); i++) {
        if (auto tile = tiles.GetAt(i).try_as<FrameworkElement>(); tile && IsDragOver(tile, e)) {
            return (int)i;
        }
    }
    return -1;
}

// Where the taskbar buttons of the mini folders (kPosButtons) are on the screen.
struct ButtonPlace {
    std::wstring id;  // see ButtonId
    RECT rc{};

    // The same button, not farther away than a quarter of it: the positions on
    // two taskbars may differ by a pixel.
    bool IsNear(const ButtonPlace& other) const {
        return id == other.id && std::abs(rc.left - other.rc.left) <= (rc.right - rc.left) / 4 &&
               std::abs(rc.top - other.rc.top) <= (rc.bottom - rc.top) / 4;
    }
};

const UINT WM_APP_BUTTON_PLACES = WM_APP + 0x59;
std::mutex g_buttonPlacesMutex;
std::vector<ButtonPlace> g_buttonPlaces;
std::atomic<bool> g_buttonPlacesQueued;

bool IsTaskbarWnd(HWND hWnd) {
    WCHAR cls[32] = L"";
    GetClassNameW(hWnd, cls, ARRAYSIZE(cls));
    return wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

bool FitsTaskbar(FrameworkElement const& frame, HWND bar) {
    auto root = frame.XamlRoot();  // null while its taskbar is being removed
    RECT rc;
    return root && IsWindow(bar) && GetWindowRect(bar, &rc) &&
           std::abs(frame.ActualWidth() * root.RasterizationScale() - (rc.right - rc.left)) < 3;
}

// Something is dragged over the frame: remembers which taskbar window it belongs to.
void LearnTaskbar(FrameworkElement const& frame) {
    POINT pt;
    GetCursorPos(&pt);
    HWND bar = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    if (!bar || !IsTaskbarWnd(bar) || !FitsTaskbar(frame, bar)) {
        return;
    }
    if (FrameState* state = FindFrameState(frame)) {
        state->bar = bar;
    }
}

// The buttons of a frame, in pixels from the corner of its taskbar.
std::vector<ButtonPlace> FindButtonsInFrame(FrameworkElement const& frame,
                                            FrameworkElement const& repeater) {
    std::vector<ButtonPlace> places;
    auto root = frame.XamlRoot();
    if (!root) {
        return places;
    }
    double scale = root.RasterizationScale();
    EnumChildElements(repeater, [&](FrameworkElement child) {
        // The taskbar puts the app ID of a button in its automation ID.
        std::wstring id{Automation::AutomationProperties::GetAutomationId(child)};
        size_t at = id.find(kButtonAppIdPrefix);
        if (at != std::wstring::npos) {
            auto b = child.TransformToVisual(frame).TransformBounds(
                {0, 0, (float)child.ActualWidth(), (float)child.ActualHeight()});
            // The repeater keeps unused elements outside of the taskbar.
            if (b.X >= 0 && b.Y >= 0) {
                places.push_back({id.substr(at + wcslen(kButtonAppIdPrefix)),
                                  {std::lround(b.X * scale), std::lround(b.Y * scale),
                                   std::lround((b.X + b.Width) * scale),
                                   std::lround((b.Y + b.Height) * scale)}});
            }
        }
        return false;
    });
    std::sort(places.begin(), places.end(), [](const ButtonPlace& a, const ButtonPlace& b) {
        return std::tie(a.rc.left, a.rc.top) < std::tie(b.rc.left, b.rc.top);
    });
    return places;
}

// XAML knows only positions inside a taskbar window, and not which window that
// is. It's known once something was dragged over it (LearnTaskbar). Before that
// the size tells. Taskbars of the same size mostly have the same buttons at the
// same places, so then it doesn't matter which one is which. If they differ,
// nothing is returned for them.
std::vector<ButtonPlace> FindButtonPlaces() {
    struct Found {
        FrameworkElement frame{nullptr};
        HWND bar = nullptr;
        std::vector<ButtonPlace> places;
    };
    std::vector<Found> all;
    for (auto& inj : g_injected) {
        auto frame = inj.frame.get();
        auto repeater = inj.repeater.get();
        if (frame && repeater) {
            FrameState* state = FindFrameState(frame);
            HWND bar = state && state->bar && FitsTaskbar(frame, state->bar) ? state->bar : nullptr;
            all.push_back({frame, bar, FindButtonsInFrame(frame, repeater)});
        }
    }

    auto guess = [&all](HWND bar) {
        Found* first = nullptr;
        for (auto& f : all) {
            if (f.bar == bar) {
                return;
            }
            if (f.bar || !FitsTaskbar(f.frame, bar)) {
                continue;
            }
            if (!first) {
                first = &f;
            } else if (!std::equal(f.places.begin(), f.places.end(), first->places.begin(),
                                   first->places.end(), [](const ButtonPlace& a, const ButtonPlace& b) {
                                       return a.IsNear(b);
                                   })) {
                return;
            }
        }
        if (first) {
            first->bar = bar;
        }
    };
    if (HWND bar = FindCurrentProcessTaskbarWnd()) {
        guess(bar);
    }
    for (HWND bar = nullptr;
         (bar = FindWindowExW(nullptr, bar, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr;) {
        guess(bar);
    }

    std::vector<ButtonPlace> places;
    for (auto& f : all) {
        RECT rcBar;
        if (!f.bar || !GetWindowRect(f.bar, &rcBar)) {
            continue;
        }
        for (auto& place : f.places) {
            OffsetRect(&place.rc, rcBar.left, rcBar.top);
            if (RECT visible; IntersectRect(&visible, &place.rc, &rcBar)) {
                places.push_back({place.id, visible});
            }
        }
    }
    return places;
}

// Popup thread, which gets the answer as WM_APP_BUTTON_PLACES.
void RequestButtonPlaces() {
    winrt::Windows::System::DispatcherQueue queue{nullptr};
    {
        std::lock_guard<std::mutex> lock(g_uiQueueMutex);
        queue = g_uiQueue;
    }
    if (g_unloading || !queue || g_buttonPlacesQueued.exchange(true)) {
        return;
    }
    auto pending = std::make_shared<PendingDispatchGuard>();
    bool queued = false;
    try {
        queued = queue.TryEnqueue([pending]() {
            g_buttonPlacesQueued = false;
            if (g_unloading) {
                return;
            }
            try {
                auto places = FindButtonPlaces();
                std::lock_guard<std::mutex> lock(g_buttonPlacesMutex);
                g_buttonPlaces = std::move(places);
            } catch (...) {
                Wh_Log(L"Button places error %08X", winrt::to_hresult());
                return;
            }
            PostMessage(g_popupWnd, WM_APP_BUTTON_PLACES, 0, 0);
        });
    } catch (...) {
        Wh_Log(L"Queue error %08X", winrt::to_hresult());
    }
    if (!queued) {
        g_buttonPlacesQueued = false;
    }
}

bool InjectIntoFrame(FrameworkElement frame) {
    auto rootGridElement = FindChildByName(frame, L"RootGrid");
    if (!rootGridElement) {
        Wh_Log(L"RootGrid not found");
        return false;
    }
    auto rootGrid = rootGridElement.try_as<wuxc::Panel>();
    auto repeater = FindChildByName(rootGridElement, L"TaskbarFrameRepeater");
    if (!rootGrid || !repeater) {
        Wh_Log(L"TaskbarFrameRepeater not found");
        return false;
    }
    if (FindChildByName(rootGridElement, kPanelName)) {
        return true;  // already there
    }

    Settings s = GetSettings();
    if (s.folders.empty()) {
        return true;
    }

    if (s.mode == kPosButtons) {
        // The taskbar draws the buttons itself. While Explorer starts, they
        // have to wait for it.
        QueuePreviewRefresh();
        auto& inj = g_injected.emplace_back();
        inj.frame = winrt::make_weak(frame);
        inj.repeater = winrt::make_weak(repeater);
        WatchDrags(inj, frame, [weak = winrt::make_weak(frame)](DragEventArgs const&) {
            if (auto f = weak.get()) {
                LearnTaskbar(f);
            }
            return -1;  // the windows over the buttons do the rest, see ButtonCover
        });
        return true;
    }

    // On a vertical taskbar everything below works along the Y axis instead
    // of the X axis: the tiles form a column, and "left" means "top".
    bool vertical = IsVerticalLayout(rootGridElement);

    wuxc::StackPanel panel;
    panel.Name(kPanelName);
    panel.Spacing(kSpacing);
    if (vertical) {
        panel.Orientation(wuxc::Orientation::Vertical);
        panel.HorizontalAlignment(HorizontalAlignment::Center);
        panel.VerticalAlignment(VerticalAlignment::Top);
        panel.Margin(Thickness{0, kPanelSideMargin, 0, kPanelSideMargin});
    } else {
        panel.Orientation(wuxc::Orientation::Horizontal);
        panel.HorizontalAlignment(HorizontalAlignment::Left);
        panel.VerticalAlignment(VerticalAlignment::Center);
        panel.Margin(Thickness{kPanelSideMargin, 0, kPanelSideMargin, 0});
    }
    if (s.mode != kPosEdge) {
        panel.Opacity(0);  // shown once it's positioned
    }

    std::vector<FolderPreview> previews;
    {
        std::lock_guard<std::mutex> lock(g_previewMutex);
        previews = g_previews;
    }
    for (size_t i = 0; i < s.folders.size(); i++) {
        panel.Children().Append(MakeFolderButton((int)i, s.folders[i], s.buttonSize,
                                                 i < previews.size() ? &previews[i] : nullptr));
    }

    if (auto grid = rootGrid.try_as<wuxc::Grid>()) {
        wuxc::Grid::SetRow(panel, wuxc::Grid::GetRow(repeater));
        wuxc::Grid::SetColumn(panel, wuxc::Grid::GetColumn(repeater));
        wuxc::Grid::SetRowSpan(panel, wuxc::Grid::GetRowSpan(repeater));
        wuxc::Grid::SetColumnSpan(panel, wuxc::Grid::GetColumnSpan(repeater));
    }

    // Size of the tiles along the taskbar (width, or height if vertical).
    double contentLength = s.folders.size() * s.buttonSize + (s.folders.size() - 1) * kSpacing;
    double length = kPanelSideMargin * 2 + contentLength;

    // Recorded before anything is registered: if a call below throws,
    // RemoveAllPanels can still undo what was done so far.
    Injected& inj = g_injected.emplace_back();
    inj.frame = winrt::make_weak(frame);
    inj.rootGrid = winrt::make_weak(rootGrid);
    inj.repeater = winrt::make_weak(repeater);
    inj.panel = winrt::make_weak(panel);
    inj.gap = std::make_shared<GapState>();

    rootGrid.Children().Append(panel);

    wuxm::TranslateTransform shift = nullptr;
    if (s.mode != kPosAfter && !repeater.RenderTransform()) {
        // Shift the app buttons to make room (see RepeaterShift). Next to
        // the Start button / after the last app, the panel is then kept
        // glued to the first/last button. A render transform doesn't change
        // the layout, so the system tray stays where it is. (A margin on
        // the buttons moved the tray on a taskbar at the top of the screen.)
        shift = wuxm::TranslateTransform();
        double shiftBy = RepeaterShift(s.mode, length, vertical || IsTaskbarLeftAligned());
        vertical ? shift.Y(shiftBy) : shift.X(shiftBy);
        repeater.RenderTransform(shift);
        inj.setTransform = true;
    } else if (s.mode != kPosAfter) {
        Wh_Log(L"The taskbar buttons already have a render transform, not shifting them");
    }

    int mode = s.mode;
    int afterIcons = s.afterIcons;
    auto gap = inj.gap;
    auto weakRoot = winrt::make_weak(rootGridElement);
    auto weakRepeater = winrt::make_weak(repeater);
    auto weakPanel = winrt::make_weak(panel);
    inj.layoutToken = repeater.LayoutUpdated(
        [weakRoot, weakRepeater, weakPanel, shift, gap, mode, afterIcons, vertical, length,
         contentLength](auto const&, auto const&) {
            if (g_unloading) {
                return;
            }
            try {
                auto root = weakRoot.get();
                auto rep = weakRepeater.get();
                auto pnl = weakPanel.get();
                if (!root || !rep || !pnl) {
                    return;
                }

                // The taskbar was moved between a side and the top/bottom
                // of the screen (or wasn't laid out yet): build it again.
                double rootW = root.ActualWidth(), rootH = root.ActualHeight();
                if (rootW > 0 && rootH > 0 && (rootH > rootW) != vertical) {
                    QueueRebuildOnUiThread();
                    return;
                }
                if (mode == kPosEdge && !shift) {
                    return;  // nothing to move (see InjectIntoFrame)
                }

                // The taskbar alignment can be changed at any time.
                if (shift && mode != kPosEdge) {
                    double shiftBy = RepeaterShift(mode, length, vertical || IsTaskbarLeftAligned());
                    double current = vertical ? shift.Y() : shift.X();
                    if (current != shiftBy) {
                        vertical ? shift.Y(shiftBy) : shift.X(shiftBy);
                    }
                }

                // Visible buttons (Start + apps): where each one starts
                // along the taskbar, and its size along the taskbar.
                // Positions come from the layout (ActualOffset), without the
                // buttons' own render transforms: other mods (like Taskbar
                // Dock Animation) scale and move the buttons on every frame,
                // and following that would move the mini folders on every
                // frame too.
                struct Item {
                    double pos;
                    double size;
                    FrameworkElement element;
                };
                std::vector<Item> items;
                double rootLength = vertical ? rootH : rootW;
                auto repPt = rep.TransformToVisual(root).TransformPoint(
                    winrt::Windows::Foundation::Point{0, 0});
                double repPos = vertical ? repPt.Y : repPt.X;
                int count = wuxm::VisualTreeHelper::GetChildrenCount(rep);
                for (int i = 0; i < count; i++) {
                    auto item = wuxm::VisualTreeHelper::GetChild(rep, i)
                                    .try_as<FrameworkElement>();
                    if (!item || item.Visibility() != Visibility::Visible) {
                        continue;
                    }
                    double size = vertical ? item.ActualHeight() : item.ActualWidth();
                    if (size <= 0) {
                        continue;
                    }
                    auto offset = item.ActualOffset();
                    double pos = repPos + (vertical ? offset.y : offset.x);
                    if (pos < -1 || pos > rootLength) {
                        continue;  // recycled, off-screen
                    }
                    // Newer Windows builds keep the system tray in here too.
                    if (mode != kPosEdge &&
                        winrt::get_class_name(item) == L"Taskbar.TaskbarExtensionElement") {
                        continue;
                    }
                    items.push_back({pos, size, item});
                }
                if (items.empty()) {
                    return;
                }

                if (mode == kPosEdge) {
                    // The panel stays at the edge by itself. Move the
                    // buttons only as far as needed to clear it.
                    double current = vertical ? shift.Y() : shift.X();
                    double minPos = 1e9;
                    for (auto& it : items) {
                        minPos = std::min(minPos, it.pos);
                    }
                    auto pp = pnl.TransformToVisual(root).TransformPoint(
                        winrt::Windows::Foundation::Point{0, 0});
                    double panelEnd = (vertical ? pp.Y : pp.X) + contentLength + kPanelSideMargin;
                    double shiftBy = std::max(0.0, panelEnd - (minPos - current));
                    if (NeedsMove(current, shiftBy) && gap->MayMove()) {
                        shiftBy = std::round(shiftBy);
                        vertical ? shift.Y(shiftBy) : shift.X(shiftBy);
                    }
                    return;
                }

                double target;
                if (mode == kPosAfter) {
                    // Make a gap after icon number `afterIcons` by giving
                    // that icon extra margin. The taskbar then lays out and
                    // centers the icons itself. (0 icons is handled as
                    // kPosStart when the settings are read.)
                    std::sort(items.begin(), items.end(),
                              [](const Item& a, const Item& b) { return a.pos < b.pos; });
                    int n = std::clamp(afterIcons, 1, (int)items.size());
                    const Item* anchor = &items[n - 1];
                    if (gap->item.get() != anchor->element) {
                        ULONGLONG now = GetTickCount64();
                        if (gap->gaveUp && now - gap->gaveUpAt > 10000) {
                            // Try again: the taskbar may have settled by now.
                            gap->gaveUp = false;
                            gap->windowStart = now;
                            gap->moves = 0;
                        }
                        if (gap->gaveUp) {
                            // Keep the panel next to the icon that has the
                            // gap, so the mini folders don't stay hidden.
                            auto gapItem = gap->item.get();
                            auto it = std::find_if(items.begin(), items.end(),
                                                   [&](const Item& i) { return i.element == gapItem; });
                            if (!gapItem || it == items.end()) {
                                return;
                            }
                            anchor = &*it;
                        } else {
                            if (now - gap->windowStart > 2000) {
                                gap->windowStart = now;
                                gap->moves = 0;
                            }
                            if (++gap->moves > 20) {
                                // Keep the last gap and stop moving it for
                                // a while.
                                gap->gaveUp = true;
                                gap->gaveUpAt = now;
                                Wh_Log(L"The taskbar layout doesn't settle, not moving the gap for now");
                                return;
                            }
                            RestoreGap(*gap);
                            Thickness m = anchor->element.Margin();
                            gap->originalMargin = m;
                            gap->item = winrt::make_weak(anchor->element);
                            (vertical ? m.Bottom : m.Right) += length;
                            anchor->element.Margin(m);
                            return;  // the taskbar lays out again
                        }
                    }
                    target = anchor->pos + anchor->size + kPanelSideMargin;
                } else {
                    double minPos = 1e9, maxPos = -1e9;
                    for (auto& it : items) {
                        minPos = std::min(minPos, it.pos);
                        maxPos = std::max(maxPos, it.pos + it.size);
                    }
                    target = mode == kPosStart ? minPos - kPanelSideMargin - contentLength
                                               : maxPos + kPanelSideMargin;
                }
                target = std::max(0.0, target);

                // Where the panel's layout slot starts (without its margin).
                Thickness m = pnl.Margin();
                auto cur = pnl.TransformToVisual(root).TransformPoint(
                    winrt::Windows::Foundation::Point{0, 0});
                double slot = vertical ? cur.Y - m.Top : cur.X - m.Left;
                double newStart = target - slot;
                double& start = vertical ? m.Top : m.Left;
                if (NeedsMove(start, newStart) && gap->MayMove()) {
                    start = std::round(newStart);
                    (vertical ? m.Bottom : m.Right) = 0;
                    pnl.Margin(m);
                } else if (pnl.Opacity() < 1) {
                    pnl.Opacity(1);
                }
            } catch (...) {
                Wh_Log(L"Position error %08X", winrt::to_hresult());
            }
        });

    WatchDrags(inj, frame, [weak = winrt::make_weak(panel)](DragEventArgs const& e) {
        auto p = weak.get();
        return p ? DraggedOverTile(p, e) : -1;
    });

    Wh_Log(L"Injected %zu mini folders, mode %d, vertical %d", s.folders.size(), s.mode,
           vertical);
    return true;
}

void RemoveAllPanels() {
    for (auto& reg : g_clickRegs) {
        if (auto b = reg.button.get()) {
            b.Click(reg.token);
        }
    }
    g_clickRegs.clear();

    for (auto& inj : g_injected) {
        try {
            auto rootGrid = inj.rootGrid.get();
            auto panel = inj.panel.get();
            if (rootGrid && panel) {
                uint32_t index;
                if (rootGrid.Children().IndexOf(panel, index)) {
                    rootGrid.Children().RemoveAt(index);
                }
            }
            if (auto repeater = inj.repeater.get()) {
                if (inj.layoutToken) {
                    repeater.LayoutUpdated(inj.layoutToken);
                }
                if (inj.setTransform) {
                    repeater.RenderTransform(nullptr);
                }
            }
            if (inj.gap) {
                RestoreGap(*inj.gap);
            }
            if (auto frame = inj.frame.get(); frame && inj.dragOverHandler) {
                frame.RemoveHandler(UIElement::DragOverEvent(), inj.dragOverHandler);
                frame.RemoveHandler(UIElement::DragLeaveEvent(), inj.dragEndHandler);
                frame.RemoveHandler(UIElement::DropEvent(), inj.dragEndHandler);
            }
        } catch (...) {
            Wh_Log(L"Remove error %08X", winrt::to_hresult());
        }
    }
    g_injected.clear();
}

// Builds the panels again in every taskbar frame seen so far, also the ones
// that had no mini folders before.
void RebuildAllPanels() {
    std::vector<FrameworkElement> frames;
    for (auto& s : g_frames) {
        if (auto f = s.frame.get()) {
            frames.push_back(f);
        }
    }
    RemoveAllPanels();
    for (auto& f : frames) {
        bool ok = false;
        try {
            ok = InjectIntoFrame(f);
        } catch (...) {
            Wh_Log(L"Inject error %08X", winrt::to_hresult());
        }
        if (FrameState* s = FindFrameState(f)) {
            s->injected = ok;
            s->attempts = 0;
        }
    }
}

void QueueInject(FrameworkElement const& frame) {
    // Called on every taskbar layout pass: keep the common path short.
    FrameState* state = FindFrameState(frame);
    if (!state) {
        std::erase_if(g_frames, [](FrameState& s) { return !s.frame.get(); });
        g_frames.push_back({winrt::make_weak(frame)});
        state = &g_frames.back();
    }
    if (state->queued || state->injected || state->attempts >= 5) {
        return;
    }
    state->queued = true;
    state->attempts++;

    // Each copy of the callback holds `pending`, so the counter drops only
    // when the last copy is gone: after it ran, or if it was dropped unrun.
    auto pending = std::make_shared<PendingDispatchGuard>();
    auto weak = winrt::make_weak(frame);
    auto run = [weak, pending]() {
        if (!g_unloading) {
            try {
                if (auto f = weak.get()) {
                    bool ok = InjectIntoFrame(f);
                    if (FrameState* s = FindFrameState(f)) {
                        s->queued = false;
                        s->injected = ok;
                    }
                }
            } catch (...) {
                Wh_Log(L"Inject error %08X", winrt::to_hresult());
                if (auto f = weak.get()) {
                    if (FrameState* s = FindFrameState(f)) {
                        s->queued = false;
                    }
                }
            }
        }
    };

    bool queued = false;
    try {
        // XAML islands (the Windows 11 taskbar) use DispatcherQueue.
        auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        if (queue) {
            {
                std::lock_guard<std::mutex> lock(g_uiQueueMutex);
                if (!g_uiQueue) {
                    g_uiQueue = queue;
                }
            }
            queued = queue.TryEnqueue(run);
        }
        if (!queued) {
            auto dispatcher = frame.Dispatcher();
            if (dispatcher) {
                dispatcher.TryRunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
                                       run);
                queued = true;
            }
        }
    } catch (...) {
        Wh_Log(L"Queue error %08X", winrt::to_hresult());
    }
    if (!queued) {
        state->queued = false;
    }
}

using TaskbarFrame_MeasureOverride_t = int(WINAPI*)(void* pThis,
                                                    winrt::Windows::Foundation::Size size,
                                                    winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
int WINAPI TaskbarFrame_MeasureOverride_Hook(void* pThis,
                                             winrt::Windows::Foundation::Size size,
                                             winrt::Windows::Foundation::Size* resultSize) {
    if (!g_unloading) {
        try {
            FrameworkElement frame = nullptr;
            ((::IUnknown*)pThis)->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                                 winrt::put_abi(frame));
            if (frame) {
                QueueInject(frame);
            }
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }
    return TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);
}

// Backup trigger: taskbar app buttons update their visual state often
// (hover, window opened/closed). Walk up to the TaskbarFrame from there.
// Every monitor has its own frame, so this stays on after the first one gets
// the mini folders. QueueInject returns early for a frame that has them.
using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    TaskListButton_UpdateVisualStates_Original(pThis);

    if (g_unloading) {
        return;
    }

    try {
        void* buttonIUnknownPtr = (void**)pThis + 3;
        winrt::Windows::Foundation::IUnknown buttonIUnknown;
        winrt::copy_from_abi(buttonIUnknown, buttonIUnknownPtr);
        auto element = buttonIUnknown.try_as<FrameworkElement>();

        // TaskListButton -> TaskbarFrameRepeater -> RootGrid -> TaskbarFrame
        for (int i = 0; element && i < 6; i++) {
            auto parent = wuxm::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
            if (!parent) {
                return;
            }
            if (parent.Name() == L"TaskbarFrame") {
                if (i == 2) {
                    QueueInject(parent);
                }
                return;
            }
            element = parent;
        }
    } catch (...) {
        Wh_Log(L"UpdateVisualStates error %08X", winrt::to_hresult());
    }
}

// Any thread. Rebuilds the panels later, from the taskbar thread's
// dispatcher, and returns at once. Does nothing if no taskbar frame was seen
// yet: the first injection then reads the current settings and previews.
void RequestRebuild() {
    if (g_unloading) {
        return;
    }
    winrt::Windows::System::DispatcherQueue queue{nullptr};
    {
        std::lock_guard<std::mutex> lock(g_uiQueueMutex);
        queue = g_uiQueue;
    }
    if (!queue) {
        return;
    }
    auto pending = std::make_shared<PendingDispatchGuard>();
    try {
        queue.TryEnqueue([pending]() {
            if (g_unloading) {
                return;
            }
            try {
                RebuildAllPanels();
            } catch (...) {
                Wh_Log(L"Rebuild error %08X", winrt::to_hresult());
            }
        });
    } catch (...) {
        Wh_Log(L"Queue error %08X", winrt::to_hresult());
    }
}

// ============================================================================
//  Button previews (read on the popup thread)
// ============================================================================

const UINT WM_APP_REFRESH_PREVIEWS = WM_APP + 0x52;
const UINT WM_APP_HIDE = WM_APP + 0x53;

std::atomic<bool> g_refreshQueued;

// Any thread. Several requests in a row become one refresh.
void QueuePreviewRefresh() {
    if (g_popupWnd && !g_refreshQueued.exchange(true) &&
        !PostMessage(g_popupWnd, WM_APP_REFRESH_PREVIEWS, 0, 0)) {
        g_refreshQueued = false;
    }
}

void UpdateButtons();

// Popup thread. Reads the first items of every folder and their icons, and
// rebuilds the taskbar buttons only if something changed.
void RefreshPreviews() {
    g_refreshQueued = false;

    Settings s = GetSettings();
    bool buttons = s.mode == kPosButtons;
    std::vector<FolderPreview> fresh(s.folders.size());
    for (size_t i = 0; i < s.folders.size(); i++) {
        if (g_unloading) {
            return;
        }
        FolderPreview& p = fresh[i];
        p.dir = s.folders[i].dir;
        p.loaded = true;
        p.paths = ListFolder(p.dir);
        if (p.paths.size() > kPreviewCount) {
            p.paths.resize(kPreviewCount);
        }
        if (s.folderIcon && GetFolderCustomIcon(p.dir, buttons ? kButtonIconPx : kFolderIconPx, p.folderIcon)) {
            continue;  // the tile shows only this icon
        }
        p.folderIcon = {};
        if (buttons && p.paths.empty()) {
            // A button can't be blank: an empty folder shows the usual icon.
            GetIconPixels(p.dir, kButtonIconPx, p.folderIcon);
        }
        for (auto& path : p.paths) {
            if (g_unloading) {
                return;
            }
            IconPixels px;
            if (!GetItemIconPixels(path, buttons ? kButtonItemPx : kPreviewIconPx, px)) {
                px = {};
            }
            p.icons.push_back(std::move(px));
        }
    }

    bool changed;
    {
        std::lock_guard<std::mutex> lock(g_previewMutex);
        changed = g_previews != fresh;
        if (changed) {
            g_previews = std::move(fresh);
        }
    }
    if (changed && !buttons && !g_unloading) {
        RequestRebuild();
    }
    UpdateButtons();
}

// ============================================================================
//  Popup panel (own thread, plain Win32)
// ============================================================================

struct PopupItem {
    std::wstring path;
    std::wstring label;
    bool isDir = false;
    bool loaded = false;  // icon read (icons are read when first visible)
    HBITMAP bmp = nullptr;
    int bw = 0;
    int bh = 0;
    RECT rc{};  // in content coordinates: y = 0 is the top of the item area
};

enum HitId { kHitNone = -1, kHitAdd = 100000, kHitOpen = 100001, kHitBack = 100002,
             kHitSortType = 100003, kHitSortName = 100004 };

const UINT WM_APP_SETTINGS = WM_APP + 0x54;
const UINT WM_APP_SHELL_CHANGE = WM_APP + 0x57;
constexpr UINT_PTR kTimerAutoScan = 1;
constexpr UINT_PTR kTimerDragOpen = 2;     // waits over a tile, then opens it
constexpr UINT_PTR kTimerFloating = 3;     // see PopupState::floating
constexpr UINT_PTR kTimerDragSpring = 4;   // waits over a folder in the panel
constexpr UINT_PTR kTimerDropRefresh = 5;  // shows the dropped items
constexpr UINT_PTR kTimerIconRefresh = 6;  // reads the icons again
constexpr UINT_PTR kTimerButtonCovers = 7;   // see ButtonCover
constexpr UINT_PTR kTimerButtonDesktop = 8;  // see ButtonsFollowDesktop

// See PopupState::dropChecks.
struct DropCheck {
    std::wstring dir;
    ULONGLONG seen = 0;
    ULONGLONG done = 0;
};

struct PopupState {
    int folder = -1;
    std::wstring name;     // the mini folder's name
    std::wstring rootDir;  // the mini folder's directory
    std::wstring dir;      // the directory shown now (rootDir or a subfolder)
    std::wstring title;
    POINT anchor{};
    UINT dpi = 96;
    std::vector<PopupItem> items;
    RECT rcAdd{};
    RECT rcOpen{};
    RECT rcBack{};
    RECT rcEmpty{};
    RECT rcSortLabel{};
    RECT rcSortType{};
    RECT rcSortName{};
    int hover = kHitNone;
    bool trackingLeave = false;
    bool light = false;
    HFONT font = nullptr;
    HFONT fontTitle = nullptr;
    int iconPx = 40;
    DWORD hiddenTick = 0;
    int hiddenFolder = -1;
    // The item area, below the header. It scrolls when the items don't fit.
    int viewTop = 0;
    int viewH = 0;
    int contentH = 0;
    int cellH = 0;
    int scrollY = 0;
    // What `items` was loaded from, to reuse it when nothing changed.
    std::wstring itemsDir;
    ULONGLONG itemsStamp = 0;
    // Drag and drop. While something is dragged, the panel is shown without
    // being activated, so it can't close by being deactivated: a timer
    // (kTimerFloating) closes it instead.
    bool floating = false;
    ULONGLONG insideTick = 0;  // when the cursor was last on or near the panel
    bool activateTried = false;
    // While the shell handles a drop, its progress window may take the focus.
    // That must not close the panel.
    bool dropping = false;
    ULONGLONG dropGraceEnd = 0;
    int dragFolder = -1;       // the tile under the dragged item
    POINT dragAnchor{};
    int springHit = kHitNone;
    // The folders of the last drop or drag. The shell may move files in the
    // background, so they are checked for a while.
    std::vector<DropCheck> dropChecks;
    int dropChecksLeft = 0;
    // Dragging an item out of the panel. pressHit is what the left button was
    // pressed on; pressPath is its path if it's an item.
    int pressHit = kHitNone;
    std::wstring pressPath;
    POINT pressPt{};
    std::wstring dragPath;  // the item being dragged, empty if none
    ULONG shellNotify = 0;  // SHChangeNotifyRegister
    // Folder watching for "add every folder automatically".
    HANDLE watch = INVALID_HANDLE_VALUE;
    std::wstring watchDir;
} g_popup;

HANDLE g_popupThread;

int Px(int dip) {
    return MulDiv(dip, g_popup.dpi, 96);
}

bool SystemUsesLightTheme() {
    DWORD value = 0, size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

void PopupFreeItems() {
    for (auto& it : g_popup.items) {
        if (it.bmp) {
            DeleteObject(it.bmp);
        }
    }
    g_popup.items.clear();
    g_popup.itemsDir.clear();
}

HBITMAP MakeDib(const IconPixels& px) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = px.w;
    bi.bmiHeader.biHeight = -px.h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp && bits) {
        memcpy(bits, px.bgra.data(), px.bgra.size());
    }
    return bmp;
}

void PopupForgetPress() {
    g_popup.pressHit = kHitNone;
    g_popup.pressPath.clear();
    if (GetCapture() == g_popupWnd) {
        ReleaseCapture();
    }
}

void PopupHide() {
    if (IsWindowVisible(g_popupWnd)) {
        ShowWindow(g_popupWnd, SW_HIDE);
        g_popup.hiddenTick = GetTickCount();
        g_popup.hiddenFolder = g_popup.folder;
    }
    g_popup.hover = kHitNone;
    g_popup.floating = false;
    KillTimer(g_popupWnd, kTimerFloating);
    KillTimer(g_popupWnd, kTimerDragSpring);
    PopupForgetPress();
}

bool SameDir(const std::wstring& a, const std::wstring& b) {
    return _wcsicmp(a.c_str(), b.c_str()) == 0;
}

bool PopupInSubfolder() {
    return !g_popup.dir.empty() && !SameDir(g_popup.dir, g_popup.rootDir);
}

// Reads the icons of the items that are visible now (plus one row), so a big
// folder opens fast. Icons of the other items are read when scrolled to.
void PopupLoadVisibleIcons() {
    int top = g_popup.scrollY - g_popup.cellH;
    int bottom = g_popup.scrollY + g_popup.viewH + g_popup.cellH;
    for (auto& it : g_popup.items) {
        if (g_unloading) {
            return;
        }
        if (it.loaded || it.rc.bottom < top || it.rc.top > bottom) {
            continue;
        }
        it.loaded = true;
        IconPixels px;
        if (GetItemIconPixels(it.path, g_popup.iconPx, px)) {
            it.bmp = MakeDib(px);
            it.bw = px.w;
            it.bh = px.h;
        }
    }
}

// Lists g_popup.dir, lays the panel out and shows it.
void PopupLayout(int columnsSetting, bool resetScroll) {
    HMONITOR mon = MonitorFromPoint(g_popup.anchor, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96, dpiY = 96;
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        dpiX = 96;
    }
    g_popup.dpi = dpiX;

    if (g_popup.font) DeleteObject(g_popup.font);
    if (g_popup.fontTitle) DeleteObject(g_popup.fontTitle);
    g_popup.font = CreateFontW(-Px(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH, L"Segoe UI");
    g_popup.fontTitle = CreateFontW(-Px(14), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

    // Title: the mini folder's name, then the subfolders opened in it.
    g_popup.title = g_popup.name;
    if (PopupInSubfolder() && g_popup.dir.size() > g_popup.rootDir.size()) {
        size_t skip = g_popup.rootDir.size();
        if (g_popup.rootDir.back() != L'\\') {
            skip++;  // the backslash after the root ("D:\" already ends with one)
        }
        std::wstring rel = g_popup.dir.substr(std::min(skip, g_popup.dir.size()));
        size_t start = 0;
        while (start <= rel.size()) {
            size_t end = rel.find(L'\\', start);
            if (end == std::wstring::npos) {
                end = rel.size();
            }
            g_popup.title += L"  \u203A  " + rel.substr(start, end - start);
            start = end + 1;
        }
    }

    // The panel must fit the work area of the monitor; more items scroll.
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(mon, &mi);
    RECT work = mi.rcWork;
    int gapPx = Px(10);
    int pad = Px(12), headerH = Px(44), cellW = Px(84), cellH = Px(82);
    int sortH = Px(30);
    int itemsTop = headerH + sortH;
    int maxCols = std::max(1, (int)(work.right - work.left - gapPx * 2 - pad * 2) / cellW);
    int maxRows = std::max(1, (int)(work.bottom - work.top - gapPx * 2 - itemsTop - pad) / cellH);

    // Items. Showing the same, unchanged folder again reuses them and their
    // icons.
    int iconPx = Px(40);
    ULONGLONG stamp = 0;
    auto paths = ListFolder(g_popup.dir, &stamp);
    bool reuse = SameDir(g_popup.itemsDir, g_popup.dir) && g_popup.itemsStamp == stamp &&
                 g_popup.iconPx == iconPx && g_popup.items.size() == paths.size();
    for (size_t i = 0; reuse && i < paths.size(); i++) {
        reuse = g_popup.items[i].path == paths[i];
    }
    if (!reuse) {
        PopupFreeItems();
        g_popup.iconPx = iconPx;
        for (auto& p : paths) {
            PopupItem it;
            it.path = p;
            it.label = DisplayNameOf(p);
            DWORD attr = GetFileAttributesW(p.c_str());
            it.isDir = attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY);
            g_popup.items.push_back(std::move(it));
        }
        g_popup.itemsDir = g_popup.dir;
        g_popup.itemsStamp = stamp;
    }

    // The taskbar tile may be out of date (files or the folder icon changed
    // in Explorer): read it again. It is rebuilt only if something changed.
    if (!PopupInSubfolder()) {
        QueuePreviewRefresh();
    }

    // Layout. A folder with too many rows for the screen gets more columns,
    // and if that is not enough, the item area scrolls.
    int n = (int)g_popup.items.size();
    int cols = std::max(1, std::min({columnsSetting, maxCols, std::max(n, 1)}));
    int rows = n ? (n + cols - 1) / cols : 1;
    if (rows > maxRows) {
        cols = std::min(maxCols, (n + maxRows - 1) / maxRows);
        rows = (n + cols - 1) / cols;
    }
    int visibleRows = std::min(rows, maxRows);
    int w = std::max(pad * 2 + cols * cellW, Px(320));
    int h = itemsTop + visibleRows * cellH + pad;
    g_popup.viewTop = itemsTop;
    g_popup.viewH = visibleRows * cellH;
    g_popup.contentH = rows * cellH;
    g_popup.cellH = cellH;
    if (resetScroll) {
        g_popup.scrollY = 0;
    }
    g_popup.scrollY = std::clamp(g_popup.scrollY, 0, g_popup.contentH - g_popup.viewH);

    HDC dc = GetDC(g_popupWnd);
    HFONT old = (HFONT)SelectObject(dc, g_popup.font);
    SIZE szOpen{}, szAdd{}, szSort{}, szType{}, szName{};
    GetTextExtentPoint32W(dc, L"Sort by", 7, &szSort);
    GetTextExtentPoint32W(dc, L"Type", 4, &szType);
    GetTextExtentPoint32W(dc, L"Name", 4, &szName);
    GetTextExtentPoint32W(dc, L"Open folder", 11, &szOpen);
    GetTextExtentPoint32W(dc, L"+ Add...", 8, &szAdd);
    SelectObject(dc, old);
    ReleaseDC(g_popupWnd, dc);

    int btnPadX = Px(10);
    int btnTop = Px(10), btnBottom = headerH - Px(6);
    g_popup.rcOpen = {w - pad - szOpen.cx - btnPadX * 2, btnTop, w - pad, btnBottom};
    g_popup.rcAdd = {g_popup.rcOpen.left - Px(6) - szAdd.cx - btnPadX * 2, btnTop,
                     g_popup.rcOpen.left - Px(6), btnBottom};
    int sortTop = headerH - Px(1), sortBottom = itemsTop - Px(5);
    g_popup.rcSortLabel = {Px(16), sortTop, Px(16) + szSort.cx, sortBottom};
    int sortX = g_popup.rcSortLabel.right + Px(8);
    g_popup.rcSortType = {sortX, sortTop, sortX + szType.cx + btnPadX * 2, sortBottom};
    sortX = g_popup.rcSortType.right + Px(4);
    g_popup.rcSortName = {sortX, sortTop, sortX + szName.cx + btnPadX * 2, sortBottom};
    if (PopupInSubfolder()) {
        g_popup.rcBack = {Px(8), btnTop, Px(8) + (btnBottom - btnTop) + Px(4), btnBottom};
    } else {
        g_popup.rcBack = {};
    }

    int startX = (w - cols * cellW) / 2;
    for (int i = 0; i < n; i++) {
        int c = i % cols, r = i / cols;
        g_popup.items[i].rc = {startX + c * cellW, r * cellH, startX + (c + 1) * cellW,
                               (r + 1) * cellH};
    }
    g_popup.rcEmpty = {pad, itemsTop, w - pad, itemsTop + cellH};

    PopupLoadVisibleIcons();
    if (g_unloading) {
        return;
    }

    // Position above (or below) the taskbar, centered on the click. Beside
    // it if the taskbar is on the left or right side of the screen.
    POINT anchor = g_popup.anchor;
    int x = anchor.x - w / 2;
    x = std::max((int)work.left + gapPx, std::min(x, (int)work.right - w - gapPx));
    int yCentered = anchor.y - h / 2;
    yCentered = std::max((int)work.top + gapPx, std::min(yCentered, (int)work.bottom - h - gapPx));
    int y;
    if (anchor.y >= work.bottom) {
        y = work.bottom - h - gapPx;  // taskbar at the bottom
    } else if (anchor.y < work.top) {
        y = work.top + gapPx;  // taskbar at the top
    } else if (anchor.x < work.left) {
        x = work.left + gapPx;  // taskbar on the left
        y = yCentered;
    } else if (anchor.x >= work.right) {
        x = work.right - w - gapPx;  // taskbar on the right
        y = yCentered;
    } else {
        y = anchor.y - h - Px(30);  // auto-hide taskbar
        y = std::max((int)work.top + gapPx, y);
    }

    BOOL dark = !g_popup.light;
    DwmSetWindowAttribute(g_popupWnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &dark, sizeof(dark));
    int corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(g_popupWnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &corner, sizeof(corner));

    SetWindowPos(g_popupWnd, HWND_TOPMOST, x, y, w, h,
                 SWP_SHOWWINDOW | (g_popup.floating ? SWP_NOACTIVATE : 0));
    InvalidateRect(g_popupWnd, nullptr, TRUE);
    if (!g_popup.floating) {
        // Taking the focus in the middle of a drag could cancel it.
        SetForegroundWindow(g_popupWnd);
    }
}

// Opens a mini folder's panel. With keepPlace, the subfolder and the scroll
// position shown before stay (after "+ Add..." or a delete).
void PopupShow(int folder, POINT anchor, bool force, bool keepPlace = false) {
    // The window may already be gone when a file picker, a menu or a
    // confirmation returns while the mod is being unloaded.
    if (g_unloading || !IsWindow(g_popupWnd)) {
        return;
    }

    if (!force) {
        if (IsWindowVisible(g_popupWnd) && g_popup.folder == folder) {
            PopupHide();
            return;
        }
        // The click that closed the popup (by deactivating it) also arrives
        // here: treat it as a toggle.
        if (!IsWindowVisible(g_popupWnd) && g_popup.hiddenFolder == folder &&
            GetTickCount() - g_popup.hiddenTick < 400) {
            return;
        }
    }

    Settings s = GetSettings();
    if (folder < 0 || folder >= (int)s.folders.size()) {
        return;
    }

    const std::wstring& root = s.folders[folder].dir;
    keepPlace = keepPlace && g_popup.folder == folder && SameDir(g_popup.rootDir, root) &&
                GetFileAttributesW(g_popup.dir.c_str()) != INVALID_FILE_ATTRIBUTES;
    g_popup.folder = folder;
    g_popup.anchor = anchor;
    g_popup.name = s.folders[folder].name;
    g_popup.rootDir = root;
    if (!keepPlace) {
        g_popup.dir = root;
    }
    g_popup.light = SystemUsesLightTheme();
    g_popup.hover = kHitNone;
    PopupLayout(s.columns, !keepPlace);
}

// Shows a subfolder (or the parent folder) inside the panel.
// dir is a copy: the caller may pass a string from g_popup.items, which
// PopupLayout frees.
void PopupNavigate(std::wstring dir) {
    g_popup.dir = std::move(dir);
    g_popup.hover = kHitNone;
    PopupLayout(GetSettings().columns, true);
}

void PopupBack() {
    if (!PopupInSubfolder()) {
        return;
    }
    std::wstring parent = g_popup.dir;
    size_t slash = parent.rfind(L'\\');
    if (slash == std::wstring::npos || slash < g_popup.rootDir.size()) {
        parent = g_popup.rootDir;
    } else {
        parent.resize(slash);
    }
    PopupNavigate(parent);
}

void PopupScrollBy(int dy) {
    int maxScroll = std::max(0, g_popup.contentH - g_popup.viewH);
    int y = std::clamp(g_popup.scrollY + dy, 0, maxScroll);
    if (y == g_popup.scrollY) {
        return;
    }
    g_popup.scrollY = y;
    PopupLoadVisibleIcons();
    InvalidateRect(g_popupWnd, nullptr, FALSE);
}

int PopupHitTest(POINT pt) {
    if (PtInRect(&g_popup.rcBack, pt)) return kHitBack;
    if (PtInRect(&g_popup.rcAdd, pt)) return kHitAdd;
    if (PtInRect(&g_popup.rcOpen, pt)) return kHitOpen;
    if (PtInRect(&g_popup.rcSortType, pt)) return kHitSortType;
    if (PtInRect(&g_popup.rcSortName, pt)) return kHitSortName;
    if (pt.y < g_popup.viewTop || pt.y >= g_popup.viewTop + g_popup.viewH) {
        return kHitNone;
    }
    POINT content{pt.x, pt.y - g_popup.viewTop + g_popup.scrollY};
    for (int i = 0; i < (int)g_popup.items.size(); i++) {
        if (PtInRect(&g_popup.items[i].rc, content)) return i;
    }
    return kHitNone;
}

void PopupUpdateHover(HWND hWnd) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    RECT rc;
    GetClientRect(hWnd, &rc);
    int hit = PtInRect(&rc, pt) ? PopupHitTest(pt) : kHitNone;
    if (hit != g_popup.hover) {
        g_popup.hover = hit;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

void FillRound(HDC dc, RECT rc, COLORREF color, int radius) {
    HBRUSH br = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HGDIOBJ ob = SelectObject(dc, br), op = SelectObject(dc, pen);
    RoundRect(dc, rc.left, rc.top, rc.right, rc.bottom, radius, radius);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(br);
    DeleteObject(pen);
}

void PopupPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    RECT rc;
    GetClientRect(hWnd, &rc);

    HDC dc = CreateCompatibleDC(hdc);
    HBITMAP buf = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HGDIOBJ oldBuf = SelectObject(dc, buf);

    bool light = g_popup.light;
    COLORREF bg = light ? RGB(249, 249, 249) : RGB(32, 32, 32);
    COLORREF hoverBg = light ? RGB(232, 232, 232) : RGB(55, 55, 55);
    COLORREF btnBg = light ? RGB(238, 238, 238) : RGB(45, 45, 45);
    COLORREF text = light ? RGB(25, 25, 25) : RGB(240, 240, 240);
    COLORREF dim = light ? RGB(95, 95, 95) : RGB(165, 165, 165);
    COLORREF thumb = light ? RGB(190, 190, 190) : RGB(90, 90, 90);

    HBRUSH bgBrush = CreateSolidBrush(bg);
    FillRect(dc, &rc, bgBrush);
    DeleteObject(bgBrush);
    SetBkMode(dc, TRANSPARENT);

    // Back button (in a subfolder).
    SelectObject(dc, g_popup.fontTitle);
    if (PopupInSubfolder()) {
        FillRound(dc, g_popup.rcBack, g_popup.hover == kHitBack ? hoverBg : btnBg, Px(8));
        SetTextColor(dc, text);
        RECT r = g_popup.rcBack;
        DrawTextW(dc, L"\u2190", -1, &r, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
    }

    // Title.
    SetTextColor(dc, text);
    int titleLeft = PopupInSubfolder() ? g_popup.rcBack.right + Px(10) : Px(16);
    RECT rt = {titleLeft, 0, g_popup.rcAdd.left - Px(8), Px(44)};
    DrawTextW(dc, g_popup.title.c_str(), -1, &rt,
              DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);

    // Header buttons.
    SelectObject(dc, g_popup.font);
    struct {
        RECT rc;
        int id;
        PCWSTR label;
    } buttons[] = {{g_popup.rcAdd, kHitAdd, L"+ Add..."}, {g_popup.rcOpen, kHitOpen, L"Open folder"}};
    for (auto& b : buttons) {
        FillRound(dc, b.rc, g_popup.hover == b.id ? hoverBg : btnBg, Px(8));
        SetTextColor(dc, text);
        RECT r = b.rc;
        DrawTextW(dc, b.label, -1, &r, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
    }

    // Sort buttons. The current order is highlighted.
    SetTextColor(dc, dim);
    RECT sl = g_popup.rcSortLabel;
    DrawTextW(dc, L"Sort by", -1, &sl, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    struct {
        RECT rc;
        int id;
        int mode;
        PCWSTR label;
    } sorts[] = {{g_popup.rcSortType, kHitSortType, kSortType, L"Type"},
                 {g_popup.rcSortName, kHitSortName, kSortName, L"Name"}};
    for (auto& b : sorts) {
        bool selected = g_sortMode == b.mode;
        if (selected || g_popup.hover == b.id) {
            FillRound(dc, b.rc, selected ? hoverBg : btnBg, Px(8));
        }
        SetTextColor(dc, selected ? text : dim);
        RECT r = b.rc;
        DrawTextW(dc, b.label, -1, &r, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
    }

    // Items, clipped to the item area.
    int saved = SaveDC(dc);
    IntersectClipRect(dc, 0, g_popup.viewTop, rc.right, g_popup.viewTop + g_popup.viewH);
    int offsetY = g_popup.viewTop - g_popup.scrollY;
    HDC iconDc = CreateCompatibleDC(dc);
    for (int i = 0; i < (int)g_popup.items.size(); i++) {
        auto& it = g_popup.items[i];
        RECT ir = it.rc;
        OffsetRect(&ir, 0, offsetY);
        if (ir.bottom < g_popup.viewTop || ir.top > g_popup.viewTop + g_popup.viewH) {
            continue;
        }
        if (g_popup.hover == i) {
            RECT hr = ir;
            InflateRect(&hr, -Px(3), -Px(3));
            FillRound(dc, hr, hoverBg, Px(10));
        }
        int iconTop = ir.top + Px(10);
        if (it.bmp) {
            HGDIOBJ ob = SelectObject(iconDc, it.bmp);
            int ix = (ir.left + ir.right - g_popup.iconPx) / 2;
            BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            AlphaBlend(dc, ix, iconTop, g_popup.iconPx, g_popup.iconPx, iconDc, 0, 0, it.bw, it.bh, bf);
            SelectObject(iconDc, ob);
        }
        SetTextColor(dc, text);
        RECT lr = {ir.left + Px(4), iconTop + g_popup.iconPx + Px(6), ir.right - Px(4),
                   ir.bottom - Px(4)};
        DrawTextW(dc, it.label.c_str(), -1, &lr,
                  DT_SINGLELINE | DT_CENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    }
    DeleteDC(iconDc);
    RestoreDC(dc, saved);

    // Scroll bar.
    if (g_popup.contentH > g_popup.viewH && g_popup.viewH > 0) {
        int maxScroll = g_popup.contentH - g_popup.viewH;
        int thumbH = std::max(Px(24), MulDiv(g_popup.viewH, g_popup.viewH, g_popup.contentH));
        int thumbY = g_popup.viewTop + MulDiv(g_popup.viewH - thumbH, g_popup.scrollY, maxScroll);
        RECT tr = {rc.right - Px(7), thumbY, rc.right - Px(3), thumbY + thumbH};
        FillRound(dc, tr, thumb, Px(4));
    }

    if (g_popup.items.empty()) {
        SetTextColor(dc, dim);
        RECT er = g_popup.rcEmpty;
        PCWSTR msg = PopupInSubfolder()
                         ? L"This folder is empty."
                         : L"Empty. Drag something here or click \"+ Add...\".";
        DrawTextW(dc, msg, -1, &er,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    BitBlt(hdc, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, oldBuf);
    DeleteObject(buf);
    DeleteDC(dc);
    EndPaint(hWnd, &ps);
}

std::wstring UniquePath(const std::wstring& dir, const std::wstring& base, const std::wstring& ext) {
    std::wstring path = dir + L"\\" + base + ext;
    for (int i = 2; GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES && i < 1000; i++) {
        path = dir + L"\\" + base + L" (" + std::to_wstring(i) + L")" + ext;
    }
    return path;
}

void AddToFolder(const std::wstring& dir, const std::wstring& target) {
    std::wstring fileName = PathFindFileNameW(target.c_str());
    PCWSTR ext = PathFindExtensionW(fileName.c_str());
    std::wstring base(fileName.c_str(), ext);

    if (IsShortcutExt(target.c_str())) {
        CopyFileW(target.c_str(), UniquePath(dir, base, ext).c_str(), TRUE);
        return;
    }

    winrt::com_ptr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(link.put())))) {
        return;
    }
    link->SetPath(target.c_str());
    std::wstring workDir = target;
    PathRemoveFileSpecW(workDir.data());
    workDir.resize(wcslen(workDir.c_str()));
    link->SetWorkingDirectory(workDir.c_str());
    if (auto file = link.try_as<IPersistFile>()) {
        file->Save(UniquePath(dir, base.empty() ? fileName : base, L".lnk").c_str(), TRUE);
    }
}

void PopupAddFiles() {
    int folder = g_popup.folder;
    POINT anchor = g_popup.anchor;
    std::wstring dir = g_popup.dir;
    std::wstring title = g_popup.title;
    PopupHide();

    winrt::com_ptr<IFileOpenDialog> dlg;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dlg.put())))) {
        return;
    }
    DWORD opts = 0;
    dlg->GetOptions(&opts);
    dlg->SetOptions(opts | FOS_ALLOWMULTISELECT | FOS_NODEREFERENCELINKS | FOS_FILEMUSTEXIST |
                    FOS_FORCEFILESYSTEM);
    dlg->SetTitle((L"Add to \"" + title + L"\"").c_str());

    winrt::com_ptr<IShellItem> startFolder;
    std::wstring programs = ExpandEnv(L"%ProgramData%\\Microsoft\\Windows\\Start Menu\\Programs");
    if (SUCCEEDED(SHCreateItemFromParsingName(programs.c_str(), nullptr,
                                              IID_PPV_ARGS(startFolder.put())))) {
        dlg->SetFolder(startFolder.get());
    }

    if (SUCCEEDED(dlg->Show(nullptr))) {
        winrt::com_ptr<IShellItemArray> results;
        if (SUCCEEDED(dlg->GetResults(results.put()))) {
            DWORD count = 0;
            results->GetCount(&count);
            if (count) {
                EnsureFolderExists(dir);
            }
            for (DWORD i = 0; i < count; i++) {
                winrt::com_ptr<IShellItem> item;
                PWSTR path = nullptr;
                if (SUCCEEDED(results->GetItemAt(i, item.put())) &&
                    SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
                    AddToFolder(dir, path);
                    CoTaskMemFree(path);
                }
            }
        }
    }

    // PopupShow also refreshes the taskbar preview if the first items changed.
    PopupShow(folder, anchor, true, true);
}

// path is a copy: ShellExecuteExW can handle window messages, and one of them
// may free g_popup.items.
void PopupOpenItem(std::wstring path) {
    PopupHide();
    SHELLEXECUTEINFOW sei{sizeof(sei)};
    sei.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
    sei.lpFile = path.c_str();
    sei.nShow = SW_SHOWNORMAL;
    // No second try when the user cancelled (e.g. a UAC prompt).
    if (!ShellExecuteExW(&sei) && GetLastError() != ERROR_CANCELLED) {
        ShellExecuteW(nullptr, nullptr, path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
}

void PopupItemMenu(int index, POINT screenPt) {
    if (index < 0 || index >= (int)g_popup.items.size()) {
        return;
    }
    std::wstring path = g_popup.items[index].path;
    bool isDir = g_popup.items[index].isDir;
    // A shortcut is only removed from the mini folder. Anything else is the
    // real file or folder, so the menu says what happens to it.
    bool shortcut = IsShortcutExt(path.c_str());

    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, 1, L"Open");
    if (isDir) {
        AppendMenuW(menu, MF_STRING, 4, L"Open in Explorer");
    }
    AppendMenuW(menu, MF_STRING, 2, L"Open file location");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 3, shortcut ? L"Remove from this folder" : L"Delete");
    int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, screenPt.x, screenPt.y, 0,
                             g_popupWnd, nullptr);
    DestroyMenu(menu);

    if (cmd == 1 && isDir) {
        PopupNavigate(path);
    } else if (cmd == 1) {
        PopupHide();
        ShellExecuteW(nullptr, nullptr, path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    } else if (cmd == 4) {
        PopupHide();
        ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    } else if (cmd == 2) {
        PopupHide();
        // For shortcuts, show the target; otherwise the item itself.
        std::wstring target = path;
        if (_wcsicmp(PathFindExtensionW(path.c_str()), L".lnk") == 0) {
            winrt::com_ptr<IShellLinkW> link;
            if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                           IID_PPV_ARGS(link.put())))) {
                if (auto file = link.try_as<IPersistFile>();
                    file && SUCCEEDED(file->Load(path.c_str(), STGM_READ))) {
                    WCHAR buf[MAX_PATH] = L"";
                    if (SUCCEEDED(link->GetPath(buf, MAX_PATH, nullptr, 0)) && *buf) {
                        target = buf;
                    }
                }
            }
        }
        if (PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(target.c_str())) {
            SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
            ILFree(pidl);
        }
    } else if (cmd == 3) {
        int folder = g_popup.folder;
        POINT anchor = g_popup.anchor;
        std::wstring from = path;
        from.push_back(L'\0');  // double null terminated
        SHFILEOPSTRUCTW op{};
        op.hwnd = g_popupWnd;
        op.wFunc = FO_DELETE;
        op.pFrom = from.c_str();
        // Recycle Bin; ask first unless it's just a shortcut. Always ask when
        // the item can't be recycled and would be deleted permanently.
        op.fFlags = FOF_ALLOWUNDO | FOF_SILENT | FOF_WANTNUKEWARNING |
                    (shortcut ? FOF_NOCONFIRMATION : 0);
        SHFileOperationW(&op);
        PopupShow(folder, anchor, true, true);
    }
}

// "Add every folder automatically": watches TaskbarFolders and the folders
// in it for items that are added, removed or renamed, so a new folder, or an
// empty one that gets its first item, shows up. Popup thread only.
void PopupUpdateWatch() {
    Settings s = GetSettings();
    std::wstring want = s.autoAdd ? s.autoRoot : std::wstring();
    if (want == g_popup.watchDir && (want.empty() || g_popup.watch != INVALID_HANDLE_VALUE)) {
        return;
    }
    if (g_popup.watch != INVALID_HANDLE_VALUE) {
        FindCloseChangeNotification(g_popup.watch);
        g_popup.watch = INVALID_HANDLE_VALUE;
    }
    g_popup.watchDir = want;
    if (!want.empty()) {
        // The user asked for this folder to be used, so it may be created.
        EnsureFolderExists(want);
        g_popup.watch = FindFirstChangeNotificationW(
            want.c_str(), TRUE, FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_FILE_NAME);
        if (g_popup.watch == INVALID_HANDLE_VALUE) {
            Wh_Log(L"Can't watch %s: %u", want.c_str(), GetLastError());
        }
        // Folders added while nothing was watching.
        SetTimer(g_popupWnd, kTimerAutoScan, 100, nullptr);
    }
}

// ============================================================================
//  Drag and drop into and out of the panel (popup thread)
// ============================================================================

constexpr UINT kDragOpenDelay = 400;
constexpr UINT kDragSpringDelay = 800;
constexpr ULONGLONG kFloatingCloseDelay = 1000;

bool MouseButtonDown() {
    return (GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON)) & 0x8000;
}

// The dragged item stayed over a tile: opens its panel.
void PopupDragOpen() {
    if (g_popup.dragFolder < 0 || !MouseButtonDown()) {
        return;
    }
    if (IsWindowVisible(g_popupWnd)) {
        if (g_popup.folder == g_popup.dragFolder) {
            return;
        }
        PopupHide();
    }
    g_popup.floating = true;
    g_popup.activateTried = false;
    g_popup.insideTick = GetTickCount64();
    PopupShow(g_popup.dragFolder, g_popup.dragAnchor, true);
    if (IsWindowVisible(g_popupWnd)) {
        SetTimer(g_popupWnd, kTimerFloating, 100, nullptr);
    } else {
        g_popup.floating = false;
    }
}

// Closes a panel that was opened by a drag once the drag ends elsewhere or
// moves away, and scrolls it while the item is held at its top or bottom.
void PopupFloatingTick() {
    if (!g_popup.floating || GetForegroundWindow() == g_popupWnd) {
        // Activated: from now on it closes like a panel opened by a click.
        g_popup.floating = false;
        KillTimer(g_popupWnd, kTimerFloating);
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    RECT rc;
    GetWindowRect(g_popupWnd, &rc);
    bool inside = PtInRect(&rc, pt);
    bool dragging = MouseButtonDown();
    if (!dragging) {
        if (!inside) {
            PopupHide();
        } else if (!g_popup.activateTried) {
            // Only once, to not take the focus back from a shell dialog.
            g_popup.activateTried = true;
            SetForegroundWindow(g_popupWnd);
        }
        return;
    }

    // The way from the tile to the panel counts as inside.
    RECT near_ = rc;
    InflateRect(&near_, Px(40), Px(40));
    RECT tile{g_popup.anchor.x - Px(24), g_popup.anchor.y - Px(48), g_popup.anchor.x + Px(24),
              g_popup.anchor.y + Px(48)};
    ULONGLONG now = GetTickCount64();
    if (PtInRect(&near_, pt) || PtInRect(&tile, pt) || g_popup.dragFolder == g_popup.folder) {
        g_popup.insideTick = now;
    } else if (now - g_popup.insideTick > kFloatingCloseDelay) {
        PopupHide();
        return;
    }

    if (inside) {
        ScreenToClient(g_popupWnd, &pt);
        int edge = Px(20);
        if (pt.y >= g_popup.viewTop && pt.y < g_popup.viewTop + edge) {
            PopupScrollBy(-g_popup.cellH / 4);
        } else if (pt.y >= g_popup.viewTop + g_popup.viewH - edge) {
            PopupScrollBy(g_popup.cellH / 4);
        }
    }
}

// The dragged item stayed over a folder or the back button in the panel.
void PopupDragSpring() {
    int hit = g_popup.springHit;
    g_popup.springHit = kHitNone;
    if (!IsWindowVisible(g_popupWnd) || !MouseButtonDown()) {
        return;
    }
    if (hit == kHitBack) {
        PopupBack();
    } else if (hit >= 0 && hit < (int)g_popup.items.size() && g_popup.items[hit].isDir &&
               !SameDir(g_popup.items[hit].path, g_popup.dragPath)) {
        PopupNavigate(g_popup.items[hit].path);
    }
}

// Checks a folder for changes for a while. stamp is from before the change.
void PopupWatchDrop(const std::wstring& dir, ULONGLONG stamp) {
    auto& checks = g_popup.dropChecks;
    std::erase_if(checks, [&](const DropCheck& c) { return SameDir(c.dir, dir); });
    checks.push_back({dir, stamp, stamp});
    g_popup.dropChecksLeft = 100;  // 30 seconds
    SetTimer(g_popupWnd, kTimerDropRefresh, 300, nullptr);
}

void PopupDropRefresh() {
    bool changed = false, shown = false;
    for (auto& check : g_popup.dropChecks) {
        ULONGLONG stamp = 0;
        ListFolder(check.dir, &stamp);
        // Wait until two checks in a row see the same, so a long copy doesn't
        // redraw the panel all the time.
        if (stamp == check.seen && stamp != check.done) {
            check.done = stamp;
            changed = true;
            shown = shown || SameDir(g_popup.dir, check.dir);
        }
        check.seen = stamp;
    }
    // The items are replaced, so a pressed one is forgotten.
    if (shown && IsWindowVisible(g_popupWnd)) {
        PopupForgetPress();
        PopupLayout(GetSettings().columns, false);
    }
    if (changed) {
        QueuePreviewRefresh();
    }
    if (--g_popup.dropChecksLeft <= 0) {
        KillTimer(g_popupWnd, kTimerDropRefresh);
        g_popup.dropChecks.clear();
    }
}

// Drops into a folder. The drop itself is done by the shell's own drop target
// of the folder, so it works like in Explorer: move or copy, the
// Ctrl/Shift/Alt keys, the right button menu, name conflicts and undo.
class FolderDropTarget : public IDropTarget {
   public:
    // A static object: not deleted by its reference count.
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *ppv = static_cast<IDropTarget*>(this);
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHODIMP DragEnter(IDataObject* data, DWORD keys, POINTL pt, DWORD* effect) override {
        Reset();
        m_data.copy_from(data);
        m_enterKeys = keys;
        DWORD allowed = *effect;
        Update(keys, pt, allowed, effect);
        CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(m_helper.put()));
        if (m_helper) {
            POINT p{pt.x, pt.y};
            m_helper->DragEnter(Window(pt), data, &p, *effect);
        }
        return S_OK;
    }

    STDMETHODIMP DragOver(DWORD keys, POINTL pt, DWORD* effect) override {
        DWORD allowed = *effect;
        Update(keys, pt, allowed, effect);
        if (m_helper) {
            POINT p{pt.x, pt.y};
            m_helper->DragOver(&p, *effect);
        }
        return S_OK;
    }

    STDMETHODIMP DragLeave() override {
        if (m_helper) {
            m_helper->DragLeave();
        }
        Reset();
        return S_OK;
    }

    STDMETHODIMP Drop(IDataObject* data, DWORD keys, POINTL pt, DWORD* effect) override {
        DWORD allowed = *effect;
        // The item may have moved since the last DragOver. The button is
        // already released here, but a new shell drop target must know which
        // one it was.
        Update(keys | (m_enterKeys & (MK_LBUTTON | MK_RBUTTON)), pt, allowed, effect);
        if (m_helper) {
            POINT p{pt.x, pt.y};
            m_helper->Drop(data, &p, *effect);
        }

        auto inner = std::move(m_inner);
        m_inner = nullptr;
        std::wstring dir = m_dir;
        Reset();
        if (!inner) {
            *effect = DROPEFFECT_NONE;
            return S_OK;
        }

        // Now the panel may take the focus, and close like any other.
        g_popup.activateTried = true;
        if (IsWindowVisible(g_popupWnd)) {
            SetForegroundWindow(g_popupWnd);
        }

        ULONGLONG stamp = 0;
        ListFolder(dir, &stamp);
        PopupWatchDrop(dir, stamp);

        *effect = allowed;
        g_popup.dropping = true;
        HRESULT hr = inner->Drop(data, keys, pt, effect);
        g_popup.dropping = false;
        // The shell may still be working in the background.
        g_popup.dropGraceEnd = GetTickCount64() + 2000;
        if (IsWindowVisible(g_popupWnd)) {
            SetForegroundWindow(g_popupWnd);
        }
        return hr;
    }

    void Reset() {
        if (m_inner) {
            m_inner->DragLeave();
        }
        m_inner = nullptr;
        m_data = nullptr;
        m_helper = nullptr;
        m_dir = std::wstring();  // also frees the buffer
        m_failedDir = std::wstring();
        Left();
    }

   protected:
    // The window at the point, and the folder that gets the items (may be empty).
    virtual HWND Window(POINTL pt) = 0;
    virtual std::wstring Locate(POINTL pt) = 0;
    // The dragged item left the window, or was dropped.
    virtual void Left() = 0;

   private:
    // True if the item dragged out of the panel is already in the folder, or if
    // the folder is that item or inside it.
    static bool IsPointlessDrop(const std::wstring& dir) {
        const std::wstring& path = g_popup.dragPath;
        if (path.empty()) {
            return false;
        }
        size_t slash = path.rfind(L'\\');
        return SameDir(path.substr(0, slash), dir) || SameDir(path, dir) ||
               (dir.size() > path.size() && dir[path.size()] == L'\\' &&
                SameDir(dir.substr(0, path.size()), path));
    }

    // Asks the shell drop target of the folder under the cursor for the effect.
    void Update(DWORD keys, POINTL pt, DWORD allowed, DWORD* effect) {
        *effect = DROPEFFECT_NONE;
        std::wstring dir = Locate(pt);
        if (dir != m_dir) {
            if (m_inner) {
                m_inner->DragLeave();
                m_inner = nullptr;
            }
            if (!SameDir(dir, m_failedDir)) {
                m_failedDir = dir;
                m_failures = 0;
            }
            m_dir = dir;
            if (dir.empty() || IsPointlessDrop(dir)) {
                return;
            }
            EnsureFolderExists(dir);
            winrt::com_ptr<IShellItem> item;
            winrt::com_ptr<IShellFolder> folder;
            if (SUCCEEDED(SHCreateItemFromParsingName(dir.c_str(), nullptr,
                                                      IID_PPV_ARGS(item.put()))) &&
                SUCCEEDED(item->BindToHandler(nullptr, BHID_SFObject,
                                              IID_PPV_ARGS(folder.put()))) &&
                SUCCEEDED(folder->CreateViewObject(g_popupWnd, IID_PPV_ARGS(m_inner.put())))) {
                DWORD e = allowed;
                if (FAILED(m_inner->DragEnter(m_data.get(), keys, pt, &e))) {
                    m_inner = nullptr;
                }
            }
            if (!m_inner && ++m_failures < 5) {
                m_dir.clear();  // fails now and then: try again at the next move
            }
        }
        if (m_inner) {
            DWORD e = allowed;
            if (SUCCEEDED(m_inner->DragOver(keys, pt, &e))) {
                *effect = e;
            }
        }
    }

    winrt::com_ptr<IDataObject> m_data;
    winrt::com_ptr<IDropTarget> m_inner;  // the shell's, for m_dir
    winrt::com_ptr<IDropTargetHelper> m_helper;  // draws the drag image
    std::wstring m_dir;
    std::wstring m_failedDir;
    int m_failures = 0;
    DWORD m_enterKeys = 0;
};

// The drop target of the panel: the folder item under the cursor, else the
// folder that is shown.
class PopupDropTarget : public FolderDropTarget {
   protected:
    HWND Window(POINTL) override { return g_popupWnd; }

    std::wstring Locate(POINTL pt) override {
        POINT client{pt.x, pt.y};
        ScreenToClient(g_popupWnd, &client);
        int hit = PopupHitTest(client);
        bool onFolder = hit >= 0 && hit < (int)g_popup.items.size() && g_popup.items[hit].isDir;
        if (!onFolder && hit != kHitBack) {
            hit = kHitNone;
        }
        SetHover(hit);
        if (hit != g_popup.springHit) {
            g_popup.springHit = hit;
            if (hit == kHitNone) {
                KillTimer(g_popupWnd, kTimerDragSpring);
            } else {
                SetTimer(g_popupWnd, kTimerDragSpring, kDragSpringDelay, nullptr);
            }
        }
        return onFolder ? g_popup.items[hit].path : g_popup.dir;
    }

    void Left() override {
        g_popup.springHit = kHitNone;
        KillTimer(g_popupWnd, kTimerDragSpring);
        SetHover(kHitNone);
    }

   private:
    static void SetHover(int hit) {
        if (g_popup.hover != hit) {
            g_popup.hover = hit;
            InvalidateRect(g_popupWnd, nullptr, FALSE);
        }
    }
};

// Its COM pointers are released on the popup thread (Reset), so there is
// nothing left to do at process exit.
[[clang::no_destroy]] PopupDropTarget g_dropTarget;

// Decides when dragging an item out of the panel ends.
class PopupDropSource : public IDropSource {
   public:
    // A static object: not deleted by its reference count.
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == IID_IUnknown || riid == IID_IDropSource) {
            *ppv = static_cast<IDropSource*>(this);
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHODIMP QueryContinueDrag(BOOL escapePressed, DWORD keys) override {
        if (g_unloading || escapePressed || (keys & MK_RBUTTON)) {
            return DRAGDROP_S_CANCEL;
        }
        return keys & MK_LBUTTON ? S_OK : DRAGDROP_S_DROP;
    }

    STDMETHODIMP GiveFeedback(DWORD) override { return DRAGDROP_S_USEDEFAULTCURSORS; }
};

PopupDropSource g_dropSource;

// Drags an item out of the panel; returns when it is dropped or cancelled. The
// data comes from the shell, as when dragging from Explorer. The target moves
// the item, so nothing is ever deleted here. path is a copy: the items may be
// reloaded during the drag.
void PopupDragOut(std::wstring path) {
    winrt::com_ptr<IShellItem> item;
    winrt::com_ptr<IDataObject> data;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(item.put()))) ||
        FAILED(item->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(data.put())))) {
        return;  // the item is gone
    }

    std::wstring dir = g_popup.dir;
    ULONGLONG stamp = 0;
    ListFolder(dir, &stamp);

    g_popup.dragPath = path;
    DWORD effect = DROPEFFECT_NONE;
    HRESULT hr = SHDoDragDrop(g_popupWnd, data.get(), &g_dropSource,
                              DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK, &effect);
    g_popup.dragPath.clear();

    if (g_unloading) {
        // WM_CLOSE waited for the end of the drag.
        PostMessage(g_popupWnd, WM_CLOSE, 0, 0);
        return;
    }
    if (hr == DRAGDROP_S_DROP) {
        PopupWatchDrop(dir, stamp);
    }
    if (!IsWindowVisible(g_popupWnd)) {
        return;
    }
    if (!g_popup.floating && GetForegroundWindow() != g_popupWnd) {
        PopupHide();  // the target took the focus
        return;
    }
    PopupUpdateHover(g_popupWnd);
}

void PopupSetSort(int mode) {
    if (g_sortMode == mode) {
        return;
    }
    g_sortMode = mode;
    Wh_SetIntValue(L"sortMode", mode);
    PopupLayout(GetSettings().columns, true);
    QueuePreviewRefresh();  // the tiles show the first four items
}

// ============================================================================
//  Mini folders as real taskbar buttons (popup thread)
// ============================================================================
//
// Every folder gets a window that always stays minimized, with an app ID of its
// own. So the taskbar shows a button for it, which the user can drag and pin
// like the button of any app. Windows asks the window to open (WM_QUERYOPEN)
// when its button is clicked. The answer is always no; the panel opens instead.

const UINT WM_APP_BUTTON_OPEN = WM_APP + 0x58;
constexpr WCHAR kButtonClass[] = L"WhTaskbarMiniFoldersButton";

struct FolderButton {
    HWND wnd = nullptr;
    FolderDef folder;
    std::wstring id;  // names the app ID and the icon files
    std::vector<BYTE> image;
    std::wstring iconFile;
    HICON icon = nullptr;
    bool shown = false;
};

std::vector<FolderButton> g_buttons;
HWND g_lastApp;  // the window the user worked in before using a button
HWINEVENTHOOK g_foregroundHook;

bool ButtonsMode() {
    return GetSettings().mode == kPosButtons;
}

// Tells the taskbar that the window is an app of its own. The command, name and
// icon are for the pinned button while the mod is off: it opens the folder in
// Explorer.
void SetButtonIdentity(const FolderButton& b, bool clear) {
    winrt::com_ptr<IPropertyStore> store;
    if (FAILED(SHGetPropertyStoreForWindow(b.wnd, IID_PPV_ARGS(store.put())))) {
        return;
    }
    // System.AppUserModel.*
    constexpr DWORD kRelaunchCommand = 2, kRelaunchIcon = 3, kRelaunchName = 4, kAppId = 5;
    auto put = [&](DWORD pid, std::wstring value) {
        PROPERTYKEY key{{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
                        pid};
        PROPVARIANT v{};
        if (!value.empty()) {
            v.vt = VT_LPWSTR;
            v.pwszVal = value.data();  // copied by the store
        }
        store->SetValue(key, v);
    };
    std::wstring dir = b.folder.dir;
    if (dir.back() == L'\\') {
        dir.push_back(L'\\');  // "D:\": the backslash must not escape the quote
    }
    put(kAppId, clear ? L"" : kButtonAppIdPrefix + b.id);
    put(kRelaunchCommand, clear ? L"" : ExpandEnv(L"%SystemRoot%\\explorer.exe") + L" \"" + dir + L"\"");
    put(kRelaunchIcon, clear || b.iconFile.empty() ? L"" : b.iconFile + L",0");
    put(kRelaunchName, clear ? L"" : b.folder.name);
    store->Commit();
}

// Draws an icon in the middle of a square. A smaller icon keeps its size.
void DrawOver(IconPixels& canvas, const IconPixels& icon, int left, int top, int size) {
    if (icon.w <= 0 || icon.h <= 0) {
        return;
    }
    double scale = std::max(1.0, std::max(icon.w, icon.h) / (double)size);
    int w = (int)(icon.w / scale), h = (int)(icon.h / scale);
    left += (size - w) / 2;
    top += (size - h) / 2;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            const BYTE* from = &icon.bgra[((size_t)(int)(y * scale) * icon.w + (int)(x * scale)) * 4];
            BYTE* to = &canvas.bgra[((size_t)(top + y) * canvas.w + left + x) * 4];
            int below = 255 - from[3];
            for (int c = 0; c < 4; c++) {
                to[c] = (BYTE)std::min(255, from[c] + to[c] * below / 255);
            }
        }
    }
}

// The icon of a button: the folder's own icon, or its first four items on a plate.
IconPixels ComposeButtonIcon(const FolderPreview& p) {
    constexpr int size = kButtonIconPx;
    IconPixels canvas{size, size, std::vector<BYTE>(size * size * 4)};
    if (p.folderIcon.w > 0) {
        DrawOver(canvas, p.folderIcon, 0, 0, size);
        return canvas;
    }
    constexpr double radius = 9;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            double dx = std::max({0.0, radius - x - 0.5, x + 0.5 - (size - radius)});
            double dy = std::max({0.0, radius - y - 0.5, y + 0.5 - (size - radius)});
            double inside = std::clamp(radius + 0.5 - std::sqrt(dx * dx + dy * dy), 0.0, 1.0);
            BYTE a = (BYTE)(0x60 * inside);
            BYTE* px = &canvas.bgra[(y * size + x) * 4];
            px[0] = px[1] = px[2] = a / 2;
            px[3] = a;
        }
    }
    constexpr int cell = kButtonItemPx, edge = (size - cell * 2 - 2) / 2;
    for (int i = 0; i < (int)std::min(kPreviewCount, p.icons.size()); i++) {
        DrawOver(canvas, p.icons[i], edge + i % 2 * (cell + 2), edge + i / 2 * (cell + 2), cell);
    }
    return canvas;
}

// One image in the format of icon resources and .ico files.
std::vector<BYTE> IconImage(const IconPixels& px) {
    BITMAPINFOHEADER bi{sizeof(bi), px.w, px.h * 2 /* the colors and the mask */, 1, 32};
    std::vector<BYTE> image(sizeof(bi));
    memcpy(image.data(), &bi, sizeof(bi));
    for (int y = px.h - 1; y >= 0; y--) {
        for (int x = 0; x < px.w; x++) {
            const BYTE* p = &px.bgra[((size_t)y * px.w + x) * 4];
            for (int c = 0; c < 3; c++) {
                image.push_back(p[3] ? (BYTE)std::min(255, p[c] * 255 / p[3]) : 0);  // not premultiplied
            }
            image.push_back(p[3]);
        }
    }
    image.resize(image.size() + (size_t)(px.w + 31) / 32 * 4 * px.h);
    return image;
}

bool WriteIconFile(const std::wstring& file, const std::vector<BYTE>& image) {
#pragma pack(push, 2)
    struct {
        WORD reserved = 0, type = 1, count = 1;
        BYTE w = kButtonIconPx, h = kButtonIconPx, colors = 0, reserved2 = 0;
        WORD planes = 1, bits = 32;
        DWORD size, offset = 22;
    } header;
#pragma pack(pop)
    static_assert(sizeof(header) == 22);
    header.size = (DWORD)image.size();
    HANDLE h = CreateFileW(file.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD n1 = 0, n2 = 0;
    WriteFile(h, &header, sizeof(header), &n1, nullptr);
    WriteFile(h, image.data(), header.size, &n2, nullptr);
    CloseHandle(h);
    if (n1 != sizeof(header) || n2 != header.size) {
        DeleteFileW(file.c_str());
        return false;
    }
    return true;
}

// Saves the icon in the storage folder of the mod. Returns the file, or empty.
// The taskbar takes the icon of a button from this file, not from the window, if
// the button is pinned or was made again (after a change of monitors). It keeps
// the icon it has read, so it must be told about every change of the file.
std::wstring SaveButtonIcon(const std::wstring& id, const std::vector<BYTE>& image) {
    WCHAR storage[MAX_PATH];
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) {
        return {};
    }
    std::wstring dir = std::wstring(storage) + L"\\icons\\";
    EnsureFolderExists(dir);
    std::wstring file = dir + id + L".ico", fresh = file + L".new";
    if (!WriteIconFile(fresh, image) ||
        !MoveFileExW(fresh.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        return {};
    }
    int index = Shell_GetCachedImageIndexW(file.c_str(), 0, 0);
    if (index >= 0) {
        SHUpdateImageW(file.c_str(), 0, 0, index);
    }
    return file;
}

void SetButtonIcon(FolderButton& b, const IconPixels& px) {
    std::vector<BYTE> image = IconImage(px);
    if (b.icon && b.image == image) {
        return;
    }
    HICON icon = CreateIconFromResourceEx(image.data(), (DWORD)image.size(), TRUE, 0x30000, px.w,
                                          px.h, 0);
    if (!icon) {
        return;
    }
    SendMessageW(b.wnd, WM_SETICON, ICON_BIG, (LPARAM)icon);
    SendMessageW(b.wnd, WM_SETICON, ICON_SMALL, (LPARAM)icon);
    if (b.icon) {
        DestroyIcon(b.icon);
    }
    b.icon = icon;
    b.iconFile = SaveButtonIcon(b.id, image);
    b.image = std::move(image);
    if (!b.shown) {
        b.shown = true;
        SetButtonIdentity(b, false);
        ShowWindow(b.wnd, SW_SHOWMINNOACTIVE);
    }
}

void DestroyButton(FolderButton& b) {
    SetButtonIdentity(b, true);  // Windows frees the values only this way
    DestroyWindow(b.wnd);
    if (b.icon) {
        DestroyIcon(b.icon);
    }
}

LRESULT CALLBACK ButtonWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_QUERYOPEN:
            // Later, when the taskbar is done with the click.
            PostMessage(g_popupWnd, WM_APP_BUTTON_OPEN, (WPARAM)hWnd, 0);
            return FALSE;  // stay minimized
        case WM_CLOSE:
            return 0;  // "Close window": the settings decide which folders are shown
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

bool IsButtonWnd(HWND hWnd) {
    return std::any_of(g_buttons.begin(), g_buttons.end(),
                       [&](const FolderButton& b) { return b.wnd == hWnd; });
}

// A window is on one virtual desktop only, so the buttons follow the user to
// the desktop that is shown now.
void ButtonsFollowDesktop(HWND foreground) {
    winrt::com_ptr<IVirtualDesktopManager> desktops;
    if (g_buttons.empty() || FAILED(CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_ALL,
                                                     IID_PPV_ARGS(desktops.put())))) {
        return;
    }
    BOOL here = TRUE;
    if (FAILED(desktops->IsWindowOnCurrentVirtualDesktop(g_buttons[0].wnd, &here)) || here) {
        return;
    }
    GUID id{};
    DWORD size = sizeof(id);
    if (FAILED(desktops->IsWindowOnCurrentVirtualDesktop(foreground, &here)) || !here ||
        FAILED(desktops->GetWindowDesktopId(foreground, &id)) || id == GUID{}) {
        // No window to ask, as on an empty desktop.
        if (RegGetValueW(HKEY_CURRENT_USER,
                         L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops",
                         L"CurrentVirtualDesktop", RRF_RT_REG_BINARY, nullptr, &id, &size) != ERROR_SUCCESS) {
            return;
        }
    }
    for (auto& b : g_buttons) {
        desktops->MoveWindowToDesktop(b.wnd, id);
    }
}

void CALLBACK OnForegroundChange(HWINEVENTHOOK, DWORD, HWND hWnd, LONG, LONG, DWORD, DWORD) {
    if (hWnd && hWnd != g_popupWnd && !IsTaskbarWnd(hWnd) && !IsButtonWnd(hWnd)) {
        g_lastApp = hWnd;
    }
    SetTimer(g_popupWnd, kTimerButtonDesktop, 300, nullptr);
}

// Gives the focus back after a panel was closed without choosing anything. Else
// it stays on the minimized window of the button.
void ButtonsReturnFocus() {
    HWND now = GetForegroundWindow();
    if (g_lastApp && IsWindow(g_lastApp) && !IsIconic(g_lastApp) &&
        (!now || now == g_popupWnd || IsTaskbarWnd(now) || IsButtonWnd(now))) {
        SetForegroundWindow(g_lastApp);
    }
}

// An invisible window over a taskbar button, there only while something is being
// dragged. It takes the drop itself. Without it the taskbar makes room to pin a
// dragged shortcut or program, and the button moves away from the cursor
// instead of opening its folder.
struct ButtonCover {
    HWND wnd = nullptr;
    std::wstring id;
    RECT rc{};
    bool shown = false;
};

std::vector<ButtonCover> g_buttonCovers;
HWND g_coverUnderDrag;
bool g_coverDragEnded;   // the item was dropped on a cover, or the drag was cancelled there
int g_coverTicksLeft;    // how long the covers wait for the drop, see ButtonCoversTick
HWINEVENTHOOK g_captureHook;

class ButtonDropTarget : public FolderDropTarget {
   protected:
    HWND Window(POINTL pt) override {
        auto cover = At(pt);
        return cover ? cover->wnd : g_popupWnd.load();
    }

    std::wstring Locate(POINTL pt) override {
        auto cover = At(pt);
        if (!cover) {
            Left();
            return {};
        }
        std::vector<FolderDef> folders = GetSettings().folders;
        auto folder = std::find_if(folders.begin(), folders.end(),
                                   [&](const FolderDef& f) { return ButtonId(f.dir) == cover->id; });
        if (folder == folders.end()) {
            Left();
            return {};
        }
        if (g_coverUnderDrag != cover->wnd) {
            g_coverUnderDrag = cover->wnd;
            g_popup.dragFolder = (int)(folder - folders.begin());
            g_popup.dragAnchor = {(cover->rc.left + cover->rc.right) / 2,
                                  (cover->rc.top + cover->rc.bottom) / 2};
            SetTimer(g_popupWnd, kTimerDragOpen, kDragOpenDelay, nullptr);
        }
        return folder->dir;
    }

    void Left() override {
        if (g_coverUnderDrag) {
            g_coverUnderDrag = nullptr;
            g_coverDragEnded = !MouseButtonDown();
            g_popup.dragFolder = -1;
            KillTimer(g_popupWnd, kTimerDragOpen);
        }
    }

   private:
    static const ButtonCover* At(POINTL pt) {
        for (auto& c : g_buttonCovers) {
            if (c.shown && PtInRect(&c.rc, {pt.x, pt.y})) {
                return &c;
            }
        }
        return nullptr;
    }
};

// See g_dropTarget.
[[clang::no_destroy]] ButtonDropTarget g_buttonDropTarget;

void HideButtonCovers() {
    KillTimer(g_popupWnd, kTimerButtonCovers);
    for (auto& c : g_buttonCovers) {
        if (c.shown) {
            c.shown = false;
            ShowWindow(c.wnd, SW_HIDE);
        }
    }
}

void RemoveButtonCovers() {
    HideButtonCovers();
    if (g_captureHook) {
        UnhookWinEvent(g_captureHook);
        g_captureHook = nullptr;
    }
    if (g_buttonCovers.empty()) {
        return;
    }
    for (auto& c : g_buttonCovers) {
        RevokeDragDrop(c.wnd);
        DestroyWindow(c.wnd);
    }
    // Also frees the buffer: nothing destroys it when the mod is unloaded.
    std::vector<ButtonCover>().swap(g_buttonCovers);
    // A drag from another process may still hold a reference.
    CoDisconnectObject(&g_buttonDropTarget, 0);
    g_buttonDropTarget.Reset();
}

// On a taskbar, or so close that a quick drop can reach it before the next tick.
bool IsCursorNearTaskbar() {
    POINT pt;
    GetCursorPos(&pt);
    for (PCWSTR cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        for (HWND bar = nullptr; (bar = FindWindowExW(nullptr, bar, cls, nullptr)) != nullptr;) {
            RECT rc;
            if (GetWindowRect(bar, &rc)) {
                int margin = 6 * (int)std::min(rc.right - rc.left, rc.bottom - rc.top);
                InflateRect(&rc, margin, margin);
                if (PtInRect(&rc, pt)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool IsCursorOnCover() {
    POINT pt;
    GetCursorPos(&pt);
    return std::any_of(g_buttonCovers.begin(), g_buttonCovers.end(),
                       [&](const ButtonCover& c) { return c.shown && PtInRect(&c.rc, pt); });
}

// Runs from the start of a drag until the mouse button is released. A busy
// program notices the release later than we do, and only then drops the item on
// what is under the cursor: wait for that up to a second, or the taskbar gets it.
void ButtonCoversTick(bool start = false) {
    if (g_unloading) {
        HideButtonCovers();
    } else if (!MouseButtonDown()) {
        if (g_coverDragEnded || g_coverTicksLeft-- <= 0 || !IsCursorOnCover()) {
            HideButtonCovers();
        }
    } else if (start || IsCursorNearTaskbar()) {
        RequestButtonPlaces();
    }
}

void PlaceButtonCovers() {
    if (g_unloading || g_buttons.empty() || !MouseButtonDown()) {
        return;
    }
    std::vector<ButtonPlace> places;
    {
        std::lock_guard<std::mutex> lock(g_buttonPlacesMutex);
        places = g_buttonPlaces;
    }
    for (size_t i = 0; i < places.size(); i++) {
        if (i == g_buttonCovers.size()) {
            ButtonCover c;
            // SS_NOTIFY: else a static control lets the mouse through.
            c.wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                    L"Static", nullptr, WS_POPUP | SS_NOTIFY, 0, 0, 0, 0, nullptr, nullptr,
                                    nullptr, nullptr);
            if (!c.wnd) {
                return;
            }
            // Not 0: Windows gives the mouse to a window only where it's not
            // fully transparent.
            SetLayeredWindowAttributes(c.wnd, 0, 1, LWA_ALPHA);
            RegisterDragDrop(c.wnd, &g_buttonDropTarget);
            g_buttonCovers.push_back(std::move(c));
        }
        ButtonCover& c = g_buttonCovers[i];
        // Over other buttons a dragged shortcut still makes room, and the button
        // moves. Once the cursor is over the cover the button moves back: the
        // cover must not leave the cursor then.
        if (c.wnd == g_coverUnderDrag || (c.shown && c.id == places[i].id && EqualRect(&c.rc, &places[i].rc))) {
            continue;
        }
        c.id = places[i].id;
        c.rc = places[i].rc;
        c.shown = true;
        SetWindowPos(c.wnd, HWND_TOPMOST, c.rc.left, c.rc.top, c.rc.right - c.rc.left,
                     c.rc.bottom - c.rc.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    // Fewer buttons than before: something else may be at the old place now.
    for (size_t i = places.size(); i < g_buttonCovers.size(); i++) {
        ButtonCover& c = g_buttonCovers[i];
        if (c.shown && c.wnd != g_coverUnderDrag) {
            c.shown = false;
            ShowWindow(c.wnd, SW_HIDE);
        }
    }
}

// Every drag of files, in any program, gives the mouse to a window of OLE. The
// taskbar itself notices a dragged shortcut only after a second or so.
void CALLBACK OnCaptureStart(HWINEVENTHOOK, DWORD, HWND hWnd, LONG, LONG, DWORD, DWORD) {
    WCHAR cls[32] = L"";
    if (hWnd && GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) && wcscmp(cls, L"CLIPBRDWNDCLASS") == 0) {
        g_coverDragEnded = false;
        g_coverTicksLeft = 10;
        SetTimer(g_popupWnd, kTimerButtonCovers, 100, nullptr);
        ButtonCoversTick(true);
    }
}

// Makes the buttons match the settings and the previews.
void UpdateButtons() {
    Settings s = GetSettings();
    // Explorer may run in several processes, and the mod is in all of them. Only
    // the one with the taskbar makes the buttons.
    if (s.mode != kPosButtons || g_unloading || !FindCurrentProcessTaskbarWnd()) {
        s.folders.clear();
    }

    std::erase_if(g_buttons, [&](FolderButton& b) {
        bool keep = std::find(s.folders.begin(), s.folders.end(), b.folder) != s.folders.end();
        if (!keep) {
            DestroyButton(b);
        }
        return !keep;
    });

    if (s.folders.empty()) {
        if (g_foregroundHook) {
            UnhookWinEvent(g_foregroundHook);
            g_foregroundHook = nullptr;
        }
        RemoveButtonCovers();
        return;
    }
    if (!g_captureHook) {
        g_captureHook = SetWinEventHook(EVENT_SYSTEM_CAPTURESTART, EVENT_SYSTEM_CAPTURESTART, nullptr,
                                        OnCaptureStart, 0, 0, WINEVENT_OUTOFCONTEXT);
    }
    if (!g_foregroundHook) {
        HWND now = GetForegroundWindow();
        g_lastApp = IsTaskbarWnd(now) ? nullptr : now;
        g_foregroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                           OnForegroundChange, 0, 0, WINEVENT_OUTOFCONTEXT);
    }

    std::vector<FolderPreview> previews;
    {
        std::lock_guard<std::mutex> lock(g_previewMutex);
        previews = g_previews;
    }
    HINSTANCE instance = (HINSTANCE)GetWindowLongPtrW(g_popupWnd, GWLP_HINSTANCE);
    for (auto& folder : s.folders) {
        auto preview = std::find_if(previews.begin(), previews.end(), [&](const FolderPreview& p) {
            return p.loaded && SameDir(p.dir, folder.dir);
        });
        if (preview == previews.end()) {
            continue;  // comes with the next refresh
        }
        std::wstring id = ButtonId(folder.dir);
        auto button = std::find_if(g_buttons.begin(), g_buttons.end(),
                                   [&](const FolderButton& b) { return b.id == id; });
        if (button == g_buttons.end()) {
            FolderButton b;
            b.folder = folder;
            b.id = id;
            b.wnd = CreateWindowExW(WS_EX_APPWINDOW, kButtonClass, folder.name.c_str(),
                                    WS_OVERLAPPEDWINDOW, 0, 0, 0, 0, nullptr, nullptr, instance, nullptr);
            if (!b.wnd) {
                Wh_Log(L"Button window not created: %u", GetLastError());
                continue;
            }
            g_buttons.push_back(std::move(b));
            button = g_buttons.end() - 1;
        }
        SetButtonIcon(*button, ComposeButtonIcon(*preview));
    }
}

// A button was clicked, or something is held over it.
void PopupButtonOpen(HWND hWnd) {
    auto button = std::find_if(g_buttons.begin(), g_buttons.end(),
                               [&](const FolderButton& b) { return b.wnd == hWnd; });
    if (button == g_buttons.end()) {
        return;
    }
    Settings s = GetSettings();
    auto folder = std::find(s.folders.begin(), s.folders.end(), button->folder);
    if (folder == s.folders.end()) {
        return;
    }
    int index = (int)(folder - s.folders.begin());

    // The panel opens at the cursor, or at the nearest place on the taskbar: the
    // cursor is somewhere else after Alt+Tab, Win+number or a click on a thumbnail.
    POINT pt;
    GetCursorPos(&pt);
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    HWND bar = FindCurrentProcessTaskbarWnd();
    for (HWND other = nullptr;
         (other = FindWindowExW(nullptr, other, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr;) {
        if (MonitorFromWindow(other, MONITOR_DEFAULTTONEAREST) == monitor) {
            bar = other;
        }
    }
    RECT rc;
    if (bar && GetWindowRect(bar, &rc)) {
        pt.x = std::clamp(pt.x, rc.left, rc.right - 1);
        pt.y = std::clamp(pt.y, rc.top, rc.bottom - 1);
    }

    if (MouseButtonDown()) {
        int hovered = g_popup.dragFolder;
        g_popup.dragFolder = index;
        g_popup.dragAnchor = pt;
        PopupDragOpen();
        g_popup.dragFolder = hovered;
        return;
    }
    PopupShow(index, pt, false);
    if (!IsWindowVisible(g_popupWnd)) {
        ButtonsReturnFocus();  // the click closed the panel
    }
}

void ApplyFolderListChange();

LRESULT CALLBACK PopupWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_SHOW_FOLDER:
            PopupShow((int)wParam, {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)}, false);
            return 0;

        case WM_APP_DRAG_ENTER:
            g_popup.dragFolder = (int)wParam;
            g_popup.dragAnchor = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            SetTimer(hWnd, kTimerDragOpen, kDragOpenDelay, nullptr);
            return 0;

        case WM_APP_DRAG_LEAVE:
            if (g_popup.dragFolder == (int)wParam) {
                g_popup.dragFolder = -1;
                KillTimer(hWnd, kTimerDragOpen);
            }
            return 0;

        case WM_APP_BUTTON_OPEN:
            PopupButtonOpen((HWND)wParam);
            return 0;

        case WM_APP_BUTTON_PLACES:
            PlaceButtonCovers();
            return 0;

        case WM_APP_REFRESH_PREVIEWS:
            RefreshPreviews();
            return 0;

        case WM_APP_HIDE:
            PopupHide();
            return 0;

        case WM_APP_SETTINGS:
            PopupHide();
            PopupUpdateWatch();
            return 0;

        case WM_APP_SHELL_CHANGE: {
            // The shell's icons changed, for example because "Automatic
            // Folder Icons" was turned on or off.
            HANDLE lock = SHChangeNotification_Lock((HANDLE)wParam, (DWORD)lParam, nullptr, nullptr);
            if (lock) {
                SHChangeNotification_Unlock(lock);
            }
            SetTimer(hWnd, kTimerIconRefresh, 1000, nullptr);
            return 0;
        }

        case WM_TIMER:
            if (wParam == kTimerIconRefresh) {
                KillTimer(hWnd, wParam);
                if (!IsWindowVisible(hWnd)) {
                    PopupFreeItems();  // read again when the panel opens
                }
                QueuePreviewRefresh();
                return 0;
            }
            if (wParam == kTimerAutoScan) {
                KillTimer(hWnd, kTimerAutoScan);
                if (!g_unloading && UpdateAutoFolders()) {
                    PopupHide();
                    ApplyFolderListChange();
                }
                return 0;
            }
            if (wParam == kTimerButtonCovers) {
                ButtonCoversTick();
                return 0;
            }
            if (wParam == kTimerButtonDesktop) {
                KillTimer(hWnd, wParam);
                ButtonsFollowDesktop(GetForegroundWindow());
                return 0;
            }
            if (wParam == kTimerDragOpen) {
                KillTimer(hWnd, wParam);
                PopupDragOpen();
                return 0;
            }
            if (wParam == kTimerDragSpring) {
                KillTimer(hWnd, wParam);
                PopupDragSpring();
                return 0;
            }
            if (wParam == kTimerFloating) {
                PopupFloatingTick();
                return 0;
            }
            if (wParam == kTimerDropRefresh) {
                PopupDropRefresh();
                return 0;
            }
            break;

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                if (!g_popup.dragPath.empty() && !g_popup.dropping) {
                    break;  // PopupDragOut closes the panel after the drag
                }
                if (IsWindowVisible(hWnd) &&
                    (g_popup.dropping || GetTickCount64() < g_popup.dropGraceEnd)) {
                    // Closes once the cursor is outside: see PopupFloatingTick.
                    g_popup.floating = true;
                    SetTimer(hWnd, kTimerFloating, 100, nullptr);
                } else {
                    PopupHide();
                }
            }
            break;

        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                PopupHide();
                if (ButtonsMode()) {
                    ButtonsReturnFocus();
                }
                return 0;
            }
            if (wParam == VK_BACK) {
                PopupBack();
                return 0;
            }
            if (wParam == VK_PRIOR || wParam == VK_NEXT) {
                PopupScrollBy(wParam == VK_PRIOR ? -g_popup.viewH : g_popup.viewH);
                PopupUpdateHover(hWnd);
                return 0;
            }
            break;

        case WM_MOUSEWHEEL:
            // One wheel notch scrolls one row.
            PopupScrollBy(-MulDiv(GET_WHEEL_DELTA_WPARAM(wParam), g_popup.cellH, WHEEL_DELTA));
            PopupUpdateHover(hWnd);
            return 0;

        case WM_XBUTTONUP:
            // The "back" button of the mouse.
            if (GET_XBUTTON_WPARAM(wParam) == XBUTTON1) {
                PopupBack();
            }
            return TRUE;

        case WM_MOUSEMOVE: {
            if (!g_popup.trackingLeave) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
                TrackMouseEvent(&tme);
                g_popup.trackingLeave = true;
            }
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (!g_popup.pressPath.empty() && (wParam & MK_LBUTTON) &&
                (abs(pt.x - g_popup.pressPt.x) > Px(GetSystemMetricsForDpi(SM_CXDRAG, 96)) ||
                 abs(pt.y - g_popup.pressPt.y) > Px(GetSystemMetricsForDpi(SM_CYDRAG, 96)))) {
                std::wstring path = g_popup.pressPath;
                PopupForgetPress();
                PopupDragOut(path);
                return 0;
            }
            int hit = PopupHitTest(pt);
            if (hit != g_popup.hover) {
                g_popup.hover = hit;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_popup.trackingLeave = false;
            if (g_popup.hover != kHitNone) {
                g_popup.hover = kHitNone;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case WM_LBUTTONDOWN: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int hit = PopupHitTest(pt);
            g_popup.pressHit = hit;
            g_popup.pressPt = pt;
            g_popup.pressPath.clear();
            if (hit >= 0 && hit < (int)g_popup.items.size()) {
                g_popup.pressPath = g_popup.items[hit].path;
                SetCapture(hWnd);  // a fast drag may leave the panel at once
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            g_popup.pressPath.clear();
            g_popup.pressHit = kHitNone;
            return 0;

        case WM_LBUTTONUP: {
            int hit = PopupHitTest({GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            // Not a click if the button was pressed somewhere else, for example
            // before a drag that was cancelled with Esc.
            bool click = hit == g_popup.pressHit;
            PopupForgetPress();
            if (!click) {
                return 0;
            }
            if (hit == kHitBack) {
                PopupBack();
            } else if (hit == kHitAdd) {
                PopupAddFiles();
            } else if (hit == kHitSortType || hit == kHitSortName) {
                PopupSetSort(hit == kHitSortType ? kSortType : kSortName);
            } else if (hit == kHitOpen) {
                std::wstring dir = g_popup.dir;
                PopupHide();
                EnsureFolderExists(dir);
                ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            } else if (hit >= 0 && hit < (int)g_popup.items.size()) {
                if (g_popup.items[hit].isDir) {
                    PopupNavigate(g_popup.items[hit].path);
                } else {
                    PopupOpenItem(g_popup.items[hit].path);
                }
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int hit = PopupHitTest(pt);
            ClientToScreen(hWnd, &pt);
            PopupItemMenu(hit, pt);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
            PopupPaint(hWnd);
            return 0;

        case WM_CLOSE:
            if (!g_popup.dragPath.empty()) {
                // The mod is being unloaded during a drag. OLE's loop asks
                // PopupDropSource when its window gets a mouse message, so send
                // it one: the drag is cancelled, then PopupDragOut closes the
                // window.
                if (HWND ole = GetCapture()) {
                    POINT pt;
                    GetCursorPos(&pt);
                    ScreenToClient(ole, &pt);
                    PostMessage(ole, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(pt.x, pt.y));
                }
                return 0;
            }
            DestroyWindow(hWnd);
            return 0;

        case WM_DESTROY:
            if (g_popup.shellNotify) {
                SHChangeNotifyDeregister(g_popup.shellNotify);
                g_popup.shellNotify = 0;
            }
            RevokeDragDrop(hWnd);
            // A drag from another process may still hold a reference.
            CoDisconnectObject(&g_dropTarget, 0);
            g_dropTarget.Reset();
            KillTimer(hWnd, kTimerAutoScan);
            UpdateButtons();  // removes them all: the mod is being unloaded
            PopupFreeItems();
            if (g_popup.font) DeleteObject(g_popup.font);
            if (g_popup.fontTitle) DeleteObject(g_popup.fontTitle);
            g_popup.font = g_popup.fontTitle = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI PopupThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT hrOle = OleInitialize(nullptr);  // drag and drop needs OLE, not only COM

    // The class belongs to the mod's own module, not to explorer.exe, so it
    // can never be mixed up with a class left by another instance.
    HMODULE modModule = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)PopupThreadProc, &modModule);

    WNDCLASSEXW wc{sizeof(wc)};
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = PopupWndProc;
    wc.hInstance = modModule;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"WhTaskbarMiniFoldersPopup";
    bool registered = modModule && RegisterClassExW(&wc);
    WNDCLASSEXW wcButton{sizeof(wcButton)};
    wcButton.lpfnWndProc = ButtonWndProc;
    wcButton.hInstance = modModule;
    wcButton.lpszClassName = kButtonClass;
    bool buttonRegistered = registered && RegisterClassExW(&wcButton);
    if (registered) {
        g_popupWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, wc.lpszClassName,
                                     L"Mini folder", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr,
                                     wc.hInstance, nullptr);
    } else {
        Wh_Log(L"Popup window class not registered: %u", GetLastError());
    }

    if (g_popupWnd && g_unloading) {
        // The mod was unloaded before the window existed, so nobody will
        // close it.
        DestroyWindow(g_popupWnd);
    } else if (g_popupWnd) {
        HRESULT hr = RegisterDragDrop(g_popupWnd, &g_dropTarget);
        if (FAILED(hr)) {
            Wh_Log(L"RegisterDragDrop failed: %08X", hr);
        }
        SHChangeNotifyEntry entry{nullptr, TRUE};
        g_popup.shellNotify =
            SHChangeNotifyRegister(g_popupWnd, SHCNRF_ShellLevel | SHCNRF_NewDelivery,
                                   SHCNE_ASSOCCHANGED, WM_APP_SHELL_CHANGE, 1, &entry);
        PopupUpdateWatch();
        QueuePreviewRefresh();
        // While Explorer starts, "Automatic Folder Icons" may be loaded after
        // the first read. Nothing is redrawn if the icons are the same.
        SetTimer(g_popupWnd, kTimerIconRefresh, 10000, nullptr);
    }

    if (g_popupWnd) {
        // A message loop that also wakes up when the watched folder changes.
        // Messages are handled on every turn, so the window always answers,
        // also while the folder keeps changing.
        bool quit = false;
        while (!quit) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    quit = true;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (quit) {
                break;
            }

            HANDLE watch = g_popup.watch;
            DWORD count = watch != INVALID_HANDLE_VALUE ? 1 : 0;
            DWORD r = MsgWaitForMultipleObjectsEx(count, &watch, INFINITE, QS_ALLINPUT,
                                                  MWMO_INPUTAVAILABLE);
            if (!count) {
                continue;
            }
            if (r == WAIT_OBJECT_0 && FindNextChangeNotification(watch)) {
                // Wait a moment: copying many files or creating and naming a
                // folder are many changes, read once at the end.
                SetTimer(g_popupWnd, kTimerAutoScan, 500, nullptr);
            } else if (r == WAIT_OBJECT_0 || r == WAIT_FAILED) {
                // The watched folder is gone (deleted, renamed, drive
                // removed). Stop watching, or the loop would never rest. The
                // watch starts again when the settings are saved.
                Wh_Log(L"Stopped watching: %u", GetLastError());
                FindCloseChangeNotification(watch);
                g_popup.watch = INVALID_HANDLE_VALUE;
                SetTimer(g_popupWnd, kTimerAutoScan, 500, nullptr);
            }
        }
    }

    if (g_popup.watch != INVALID_HANDLE_VALUE) {
        FindCloseChangeNotification(g_popup.watch);
        g_popup.watch = INVALID_HANDLE_VALUE;
    }
    g_popup.watchDir.clear();
    g_popupWnd = nullptr;
    if (registered) {
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
    }
    if (buttonRegistered) {
        UnregisterClassW(wcButton.lpszClassName, wcButton.hInstance);
    }
    if (SUCCEEDED(hrOle)) {
        OleUninitialize();
    }
    return 0;
}

// Does not wait for the thread: this runs while Explorer starts. The thread
// reads the previews by itself once its window exists.
void StartPopupThread() {
    g_popupThread = CreateThread(nullptr, 0, PopupThreadProc, nullptr, 0, nullptr);
}

void StopPopupThread() {
    if (g_popupWnd) {
        PostMessage(g_popupWnd, WM_CLOSE, 0, 0);
    }
    if (g_popupThread) {
        // No time limit: the mod must not be unloaded while this thread still
        // runs its code. The thread never waits for the caller, and its slow
        // loops stop early once g_unloading is set.
        WaitForSingleObject(g_popupThread, INFINITE);
        CloseHandle(g_popupThread);
        g_popupThread = nullptr;
    }
}

// ============================================================================
//  Hooking Taskbar.View.dll
// ============================================================================

std::atomic<bool> g_taskbarViewHooked;

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

bool HookTaskbarViewSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
            true,  // optional
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
            true,  // optional
        },
    };
    return WindhawkUtils::HookSymbols(module, taskbarViewHooks,
                                      ARRAYSIZE(taskbarViewHooks));
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_taskbarViewHooked && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);
        if (HookTaskbarViewSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}

// Makes the taskbar lay itself out again, which calls MeasureOverride.
// Only for a taskbar that already has its XAML content (the mod was turned on
// while Explorer runs). A taskbar that is still being created lays itself out
// anyway, and must not get messages in the middle of that.
void TriggerTaskbarLayout() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd && GetTaskbarUiWnd()) {
        DWORD_PTR result = 0;
        SendMessageTimeout(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0,
                           SMTO_ABORTIFHUNG, 2000, &result);
    }
}

// ============================================================================
//  Windhawk entry points
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings(false);
    g_sortMode = Wh_GetIntValue(L"sortMode", kSortType) == kSortName ? kSortName : kSortType;

    if (HMODULE module = GetTaskbarViewModuleHandle()) {
        g_taskbarViewHooked = true;
        if (!HookTaskbarViewSymbols(module)) {
            Wh_Log(L"HookSymbols failed");
            return FALSE;
        }
    } else {
        HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibraryExW = (LoadLibraryExW_t)GetProcAddress(kernelBase, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    StartPopupThread();
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_taskbarViewHooked) {
        if (HMODULE module = GetTaskbarViewModuleHandle();
            module && !g_taskbarViewHooked.exchange(true)) {
            if (HookTaskbarViewSymbols(module)) {
                Wh_ApplyHookOperations();
            }
        }
    }

    TriggerTaskbarLayout();
}

void Wh_ModUninit() {
    Wh_Log(L">");

    g_unloading = true;

    // No time limit: a callback that is still queued on the taskbar thread
    // points into this mod. The taskbar thread never waits for this thread.
    while (g_pendingDispatch > 0) {
        Sleep(20);
    }

    StopPopupThread();

    // The popup thread may have queued one more callback just before it
    // stopped.
    while (g_pendingDispatch > 0) {
        Sleep(20);
    }

    // Removes the panels. Also a fence: the taskbar thread handles this sent
    // message only after it has left, and released, the last queued callback,
    // so none of this mod's code is still running there when the mod unloads.
    if (HWND ui = GetTaskbarUiWnd()) {
        RunFromWindowThread(ui, [](PVOID) { RemoveAllPanels(); }, nullptr);
    }

    std::lock_guard<std::mutex> lock(g_uiQueueMutex);
    g_uiQueue = nullptr;
}

// Shows a new list of mini folders (settings changed, or a folder was added
// to or removed from TaskbarFolders). Any thread; it never waits.
void ApplyFolderListChange() {
    // Also covers a frame that had no folders before: see RebuildAllPanels.
    RequestRebuild();

    // The folder list may have changed: read the previews again.
    QueuePreviewRefresh();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    // Not Explorer's thread, so the disk may be read here.
    LoadSettings(true);

    if (g_popupWnd) {
        // Hides the panel and starts or stops watching TaskbarFolders.
        PostMessage(g_popupWnd, WM_APP_SETTINGS, 0, 0);
    }

    ApplyFolderListChange();
}

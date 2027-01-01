// ==WindhawkMod==
// @id              storage-explorer
// @name            Storage Explorer
// @description     See what takes up space on your drives (Ctrl+Shift+P) and search files and folders (Ctrl+Shift+F) in a window for File Explorer, with a folder tree that shows sizes
// @version         1.1.0
// @author          DanRotaru
// @github          https://github.com/DanRotaru
// @donateUrl       https://buymeacoffee.com/widget/page/danrotaru
// @homepage        https://dan13.me/
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lcomctl32 -ldwmapi -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshell32 -lshlwapi -luser32 -luuid
// @license         MIT
// ==/WindhawkMod==

// clang-format off

// ==WindhawkModReadme==
/*
# Storage Explorer

A storage analyzer, charts and a file search for **File Explorer**, in one
Windows 11 (WinUI 3) style window:

1. **Storage** (**Ctrl+Shift+P**) - see what takes up the space on your
   drives, and delete what you don't need.
2. **Search** (**Ctrl+Shift+F**) - find files and folders in a folder,
   on a drive or on the whole PC, with results while you type.
3. **Charts** - see the folder that's open in Storage as a treemap, as rings,
   by file type or by age.

Press a shortcut in File Explorer to open the window. All tabs share a folder
tree with the size of each folder.

Designed for Windows 11 24H2 / 25H2 / 26H2 with the WinAppSDK (WinUI 3) File
Explorer.

## Storage

See which folders and files are the largest, go into them, and free up space. Open
it with **Ctrl+Shift+P**, or with the **Storage** tab.

![Storage](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/storage-explorer/screenshots/storage.gif)

- **Drives open right away** - click a drive to see what's on it, without waiting
  for a scan, and open its folders in the same way. Click **Analyze sizes** to
  count the sizes of the folders in the one you're in.
- **Folders are analyzed first** when you open them from the sidebar or the Home
  page: the folder open in File Explorer, your user folder, Downloads, or any
  other folder. **All drives** analyzes the whole PC.
- **Details table** - name, share of the folder, size on disk, size, number of
  items, type and modified date.
- **Browse the results** - double-click a folder to open it, and use the Back,
  Forward and Up buttons or the address bar to move around, like in File
  Explorer. Click the empty part of the address bar to type or paste a path.
- **Largest files** - the 1,000 largest files in the current folder and all of
  its subfolders, in one list.
- **Filter** by name or extension.
- **Selection rectangle** - drag over the list to select items. Hold Ctrl to
  toggle them, or Shift to add them to the selection.
- **Delete** files and folders, to the Recycle Bin or permanently. The sizes are
  updated without a new scan.

## Charts

The folder that's open in Storage, as a picture. The buttons and the address bar
above it work like in Storage, and both tabs always show the same folder.

- **Treemap** - folders and files as tiles: the larger the tile, the more space
  it uses. Large folders show what's inside of them.
- **Rings** - the folder is in the middle, with a ring for each level of
  subfolders, next to a list of what's largest. Click the middle to go up.
- **File types** - the space used by documents, pictures, videos and other types,
  and by the 20 largest extensions.
- **Age** - the space used by files, by when they were last changed, and how much
  wasn't changed for more than a year.

In the treemap and the rings, click a folder to open it, double-click a file to
show it in File Explorer, or right-click either of them for more, like deleting
it. Point at any part of a chart to see its details.

The charts need the sizes of the folders, so a drive which you open in this tab
is analyzed first. The chart you chose is remembered.

## Search

Find any file or folder by its name, type or extension. Open it with
**Ctrl+Shift+F**, or with the **Search** tab.

![Search](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/storage-explorer/screenshots/search.gif)

- **Location** - type or paste a path, like `C:\Users` or `%TEMP%`, or choose
  from the list: the folder open in File Explorer, a drive, all drives (This PC),
  your user folder, Downloads, the last folders, or any other folder.
- **Navigation** - Home shows the drives and folders to choose from. Back,
  Forward and Up open other locations, and Refresh reads the location again.
- **Without a search** - you see what's in the folder. Double-click a subfolder to
  open it in the list.
- **Name** - all of the words must be in the name, in any order. `*` and `?` are
  wildcards for the whole name, like `*.pdf` or `report*`.
- **Type** - files, folders, documents, pictures, audio, video, archives, code
  or applications. Fills in the extensions of the type, which you can change.
- **Extensions** - one or more, like `pdf, docx`.
- **Regex** - off by default. Searches the name with a regular
  expression, ignoring case, like `^IMG_\d+\.jpe?g$`.
- **Results** - name, folder, size, type and modified date. Click a column header
  to sort by it. Right-click to open, show in File Explorer, copy the path,
  analyze the storage of a folder, see the properties, or delete.
- **Delete** the selected files and folders, to the Recycle Bin or permanently:
  right-click them, press Delete, or use the button above the list.
- **Selection rectangle** - drag over the list to select items, like in Storage.

The location is read once when you choose it, without an index which has to be
kept up to date. You see the progress meanwhile, and can cancel it. After that,
searches in it and in its subfolders only take a moment. Press F5 to see files
which were added or changed since.

## Sidebar

- **Folder tree** - your drives and their folders, with the space they use. Click
  the arrow to expand a folder without opening it.
- **Click a folder** to open it in the tab that's shown: to see what's in it in
  Storage or Charts, or to search in it in Search.
- **Right-click a folder** to analyze its storage, search in it, open it in File
  Explorer, copy its path, see its properties or delete it.
- The sizes of folders show up once you analyze them. To count them in the
  background whenever you expand a folder, turn on **Calculate sizes in the
  sidebar** in the settings.
- The drive stays at the top while you scroll through its folders.
- All tabs share the tree: it stays as it is when you switch to a tab without an
  open folder.

## Table and grid

The lists of Search and Storage are shown as a table with details, or as a grid with large
icons. Switch with the two buttons above the list; the choice is remembered.

## App settings

The **Settings** button at the bottom of the sidebar opens them, and the back
button next to the title closes them:

- **App theme** - Auto (like Windows), Light or Dark.
- **Density** - Normal, or Compact with smaller rows, like the compact view of
  File Explorer.
- **Open with** - the tab of the shortcut you pressed, or the last used tab.
- **Hidden files and folders** - show or hide them in the lists and in the tree.
- **Maximum search results** - 20,000 by default, up to 200,000.
- **Folders to skip** - the contents of folders with these names aren't searched,
  like `node_modules, .git`.
- **Analyze drives when they open** - off by default.
- **Calculate sizes in the sidebar** - count the sizes of folders when you expand
  a drive or a folder in the sidebar. Off by default.
- **Confirm before deleting** - on by default. Deleting permanently, or in the
  Windows folder, always asks.

## Keys

| Key | Search | Storage |
| --- | --- | --- |
| Ctrl+Shift+F, Ctrl+Shift+P | Open it from File Explorer | Open it from File Explorer |
| Enter, double-click | Open the file or folder. Without a search, open the folder in the list | Open the folder, or show the file in File Explorer |
| Ctrl+Enter | Show in File Explorer | |
| Ctrl+C | Copy the paths | |
| Ctrl+F | Go to the search box | Filter |
| Ctrl+L, Alt+D | Go to the location box | Enter a path in the address bar |
| Enter, Alt+Down in the location box | Open the path, show the list | |
| F5 | Read the location again | Read or scan the current folder again |
| Alt+Left, mouse back button | Go back | Go back |
| Alt+Right, mouse forward button | Go forward | Go forward |
| Backspace, Alt+Up in the list | Search in the parent folder | Go to the parent folder |
| Delete, Shift+Delete in the list | Delete, delete permanently | Delete, delete permanently |

In the folder tree, the Right and Left arrow keys expand and collapse folders,
Enter opens the folder and Delete deletes it.

Charts has the keys of Storage which aren't for its list or its filter.

The shortcuts which open the window can be changed in the mod's settings in
Windhawk.

## Notes

- At most 20,000 results are shown, unless you change that in the settings. All
  of them are counted.
- **Size on disk** is the space a file really uses, so online-only OneDrive
  files count as 0.
- Files moved to the Recycle Bin use space until the Recycle Bin is emptied.
- File Explorer doesn't run as administrator, so some system folders can't be
  read. The status bar shows how many.
- Files with several hard links (mostly in `C:\Windows\WinSxS`) are counted once
  for each link, like in File Explorer's Properties window.
- Links to other folders (junctions and symbolic links) aren't followed, and
  aren't in the folder tree.
- On network drives, the folder tree only shows the sizes of folders which you
  analyzed, as counting them can take very long.
- Folders which were scanned before open with the sizes from then. Press F5 to
  scan them again.
- The list of files is kept in memory while the window is open (about 150 MB for
  1 million files and folders).
- The window runs in the File Explorer window it was opened from, and closes
  together with it.
- Drives, the Windows folder, Program Files and your user folder itself can't be
  deleted from the window.

---

### Author

* **Created and maintained by DanRotaru ([GitHub](https://github.com/DanRotaru)).**
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- searchShortcut: Ctrl+Shift+F
  $name: Search shortcut
  $description: >-
    Opens the Search tab while a File Explorer window is active. Use Ctrl, Alt,
    Shift or Win with a letter, a digit or F1-F24, for example Ctrl+Shift+F or
    Ctrl+Alt+F9. Leave it empty for no shortcut.
- storageShortcut: Ctrl+Shift+P
  $name: Storage shortcut
  $description: Opens the Storage tab while a File Explorer window is active.
*/
// ==/WindhawkModSettings==

// clang-format on

#include <windhawk_utils.h>
#include <windows.h>

#include <commctrl.h>
#include <commoncontrols.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <regex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// clang-format off

#pragma region winrt_hpp
#include <Unknwn.h>
#undef GetCurrentTime
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <winrt/Microsoft.UI.Xaml.Documents.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Interop.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

namespace wf = winrt::Windows::Foundation;
namespace mux = winrt::Microsoft::UI::Xaml;
namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace muxd = winrt::Microsoft::UI::Xaml::Documents;
namespace muxh = winrt::Microsoft::UI::Xaml::Hosting;
namespace muxi = winrt::Microsoft::UI::Xaml::Input;
namespace muxm = winrt::Microsoft::UI::Xaml::Media;
using winrt::Windows::System::VirtualKey;
#pragma endregion

// clang-format on

constexpr WCHAR kWindowTitle[] = L"Storage Explorer";
constexpr WCHAR kWindowClassName[] = L"WindhawkStorageExplorer_" WH_MOD_ID;
constexpr size_t kLargestFilesCount = 1000;

std::atomic<bool> g_unloading;

HINSTANCE GetCurrentModuleHandle() {
    HINSTANCE instance = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&GetCurrentModuleHandle, &instance);
    return instance;
}

////////////////////////////////////////////////////////////////////////////////
// Worker threads. They run code of the mod, so all of them are waited for
// before it's unloaded.

struct WorkerThread {
    HANDLE handle;
    // Its blocking file calls can be canceled on unload.
    bool cancelIo;
};

std::mutex g_workersMutex;
std::vector<WorkerThread> g_workers;

bool RunOnWorkerThread(std::function<void()> work, bool cancelIo = false) {
    auto* param = new std::function<void()>(std::move(work));
    std::lock_guard<std::mutex> lock(g_workersMutex);
    std::erase_if(g_workers, [](WorkerThread const& worker) {
        if (WaitForSingleObject(worker.handle, 0) != WAIT_OBJECT_0)
            return false;
        CloseHandle(worker.handle);
        return true;
    });

    HANDLE thread = CreateThread(
        nullptr, 0,
        [](LPVOID param) -> DWORD {
            std::unique_ptr<std::function<void()>> work(
                (std::function<void()>*)param);
            HRESULT hr = CoInitializeEx(
                nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
            try {
                (*work)();
            } catch (...) {
                Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult().value);
            }
            work.reset();
            if (SUCCEEDED(hr))
                CoUninitialize();
            return 0;
        },
        param, 0, nullptr);
    if (!thread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        delete param;
        return false;
    }
    g_workers.push_back({thread, cancelIo});
    return true;
}

void WaitForWorkerThreads() {
    std::vector<WorkerThread> workers;
    {
        std::lock_guard<std::mutex> lock(g_workersMutex);
        workers.swap(g_workers);
    }
    for (auto const& worker : workers) {
        while (WaitForSingleObject(worker.handle, 200) == WAIT_TIMEOUT) {
            if (worker.cancelIo)
                CancelSynchronousIo(worker.handle);
        }
        CloseHandle(worker.handle);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Text.

std::wstring FormatSize(uint64_t size) {
    WCHAR buffer[64];
    if (!StrFormatByteSizeW((LONGLONG)size, buffer, ARRAYSIZE(buffer)))
        return {};
    return buffer;
}

std::wstring LocaleText(LCTYPE type, PCWSTR fallback) {
    WCHAR buffer[8];
    return GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, type, buffer,
                           ARRAYSIZE(buffer))
               ? buffer
               : fallback;
}

std::wstring FormatCount(uint64_t count) {
    static const std::wstring separator = LocaleText(LOCALE_STHOUSAND, L",");
    std::wstring text = std::to_wstring(count);
    for (size_t i = text.size(); i > 3;) {
        i -= 3;
        text.insert(i, separator);
    }
    return text;
}

std::wstring FormatCountOf(uint64_t count, PCWSTR one, PCWSTR many) {
    return FormatCount(count) + L" " + (count == 1 ? one : many);
}

// The share is from 0 to 1.
std::wstring FormatPercent(double share) {
    static const std::wstring separator = LocaleText(LOCALE_SDECIMAL, L".");
    int tenths = (int)(share * 1000 + 0.5);
    return std::to_wstring(tenths / 10) + separator +
           std::to_wstring(tenths % 10) + L"%";
}

std::wstring FormatFileTime(uint64_t time) {
    if (!time)
        return {};
    FILETIME fileTime{(DWORD)time, (DWORD)(time >> 32)};
    SYSTEMTIME utc, local;
    if (!FileTimeToSystemTime(&fileTime, &utc) ||
        !SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local))
        return {};
    WCHAR date[64], clock[64];
    if (!GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &local,
                         nullptr, date, ARRAYSIZE(date), nullptr) ||
        !GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local,
                         nullptr, clock, ARRAYSIZE(clock)))
        return {};
    return std::wstring(date) + L" " + clock;
}

std::wstring FormatDuration(uint64_t ms) {
    uint64_t seconds = ms / 1000;
    if (seconds < 60)
        return std::to_wstring(seconds) + L" s";
    return std::to_wstring(seconds / 60) + L" min " +
           std::to_wstring(seconds % 60) + L" s";
}

////////////////////////////////////////////////////////////////////////////////
// The tree of scanned files and folders. A drive can have millions of them, so
// the nodes are plain structs without allocations of their own. They live in
// the arenas of the tree and are only freed together with it.

enum NodeFlags : uint8_t {
    kNodeFolder = 1,
    kNodeHidden = 2,
    // A junction or symbolic link, not followed.
    kNodeLink = 4,
    // The contents couldn't be read.
    kNodeDenied = 8,
    kNodeRemoved = 16,
    // The parent of all drives.
    kNodeAllDrives = 32,
    // Only in the cloud, so the contents weren't read.
    kNodeCloud = 64,
    // In a tree which is only listed: the contents weren't read yet.
    kNodeUnread = 128,
};

struct Node {
    Node* parent;
    Node* children;
    PCWSTR name;  // The full path for the root, and for drives.
    uint64_t size;
    uint64_t allocated;
    uint64_t modified;
    // The totals of a folder are for everything in it, at any depth.
    uint32_t files;
    uint32_t folders;
    uint32_t denied;
    uint32_t childCount;
    uint32_t nameLength;
    uint8_t flags;

    bool IsFolder() const { return flags & kNodeFolder; }
    std::wstring_view Name() const { return {name, nameLength}; }
    uint64_t Items() const { return (uint64_t)files + folders; }
};

class Arena {
   public:
    void* Allocate(size_t bytes) {
        bytes = (bytes + 7) & ~(size_t)7;
        if (bytes > m_left) {
            size_t blockSize = std::max(bytes, kBlockSize);
            m_blocks.push_back(
                std::make_unique_for_overwrite<uint64_t[]>(blockSize / 8));
            m_next = (uint8_t*)m_blocks.back().get();
            m_left = blockSize;
        }
        void* result = m_next;
        m_next += bytes;
        m_left -= bytes;
        return result;
    }

    PCWSTR CopyString(std::wstring_view text) {
        auto* copy = (PWSTR)Allocate((text.size() + 1) * sizeof(WCHAR));
        memcpy(copy, text.data(), text.size() * sizeof(WCHAR));
        copy[text.size()] = L'\0';
        return copy;
    }

   private:
    static constexpr size_t kBlockSize = 1024 * 1024;
    std::vector<std::unique_ptr<uint64_t[]>> m_blocks;
    uint8_t* m_next = nullptr;
    size_t m_left = 0;
};

struct Tree {
    Node* root = nullptr;
    // Opened without a scan: only the folders which were opened have contents,
    // and the sizes of folders aren't known.
    bool listed = false;
    ULONGLONG scanDuration = 0;
    std::mutex arenasMutex;
    std::vector<std::unique_ptr<Arena>> arenas;

    Arena* NewArena() {
        std::lock_guard<std::mutex> lock(arenasMutex);
        arenas.push_back(std::make_unique<Arena>());
        return arenas.back().get();
    }
};

Node* NewFolderNode(Arena* arena, std::wstring const& path, Node* parent) {
    auto* node = (Node*)arena->Allocate(sizeof(Node));
    *node = {};
    node->parent = parent;
    node->name = arena->CopyString(path);
    node->nameLength = (uint32_t)path.size();
    node->flags = kNodeFolder;
    return node;
}

// Empty for the parent of all drives. Relative to a folder above it if given.
std::wstring NodePath(Node const* node, Node const* relativeTo = nullptr) {
    std::vector<Node const*> chain;
    for (; node && node != relativeTo && !(node->flags & kNodeAllDrives);
         node = node->parent)
        chain.push_back(node);
    std::wstring path;
    for (size_t i = chain.size(); i-- > 0;) {
        if (!path.empty() && path.back() != L'\\')
            path += L'\\';
        path += chain[i]->Name();
    }
    return path;
}

// Without the limit of MAX_PATH characters.
std::wstring ExtendedPath(std::wstring const& path) {
    if (path.starts_with(L"\\\\?\\") || path.starts_with(L"\\\\.\\"))
        return path;
    if (path.starts_with(L"\\\\"))
        return L"\\\\?\\UNC\\" + path.substr(2);
    return L"\\\\?\\" + path;
}

// False only if the path surely doesn't exist.
bool PathMayExist(std::wstring const& path) {
    if (GetFileAttributesW(ExtendedPath(path).c_str()) !=
        INVALID_FILE_ATTRIBUTES)
        return true;
    DWORD error = GetLastError();
    return error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND;
}

void SubtractFromAncestors(Node* node, uint32_t files, uint32_t folders) {
    for (Node* p = node->parent; p; p = p->parent) {
        p->size -= node->size;
        p->allocated -= node->allocated;
        p->files -= files;
        p->folders -= folders;
        p->denied -= node->denied;
    }
}

void RemoveNode(Node* node) {
    if (node->flags & kNodeRemoved)
        return;
    bool folder = node->IsFolder();
    SubtractFromAncestors(node, node->files + (folder ? 0 : 1),
                          node->folders + (folder ? 1 : 0));
    node->flags |= kNodeRemoved;
}

// Chosen on the settings page.
struct AppSettings {
    // The tab which was used last, instead of the one of the shortcut.
    bool openLastTab = false;
    bool compact = false;
    bool showHidden = true;
    size_t maxShownHits = 20000;
    std::wstring skippedFolders;
    bool analyzeDrives = false;
    // Counts the sizes when a folder of the folder tree is expanded.
    bool countExpanded = false;
    bool confirmDelete = true;
};

constexpr int kMinShownHits = 100;
constexpr int kMaxShownHits = 200000;

// Forgets the contents of a folder, before it's scanned again.
void ResetFolder(Node* node) {
    SubtractFromAncestors(node, node->files, node->folders);
    node->size = node->allocated = 0;
    node->files = node->folders = node->denied = 0;
    node->children = nullptr;
    node->childCount = 0;
    node->flags &= ~kNodeDenied;
}

// The largest files below a folder whose name contains the filter.
std::vector<Node*> FindLargestFiles(Node* folder,
                                    std::wstring const& filter,
                                    bool showHidden,
                                    size_t count) {
    auto larger = [](Node const* a, Node const* b) {
        return a->allocated > b->allocated;
    };
    // A heap with the smallest of them on top.
    std::vector<Node*> found;
    std::vector<Node*> pending{folder};
    while (!pending.empty()) {
        Node* parent = pending.back();
        pending.pop_back();
        for (uint32_t i = 0; i < parent->childCount; i++) {
            Node* node = &parent->children[i];
            if ((node->flags & kNodeRemoved) ||
                (!showHidden && (node->flags & kNodeHidden)))
                continue;
            if (node->IsFolder()) {
                pending.push_back(node);
                continue;
            }
            bool full = found.size() >= count;
            if (full && node->allocated <= found.front()->allocated)
                continue;
            if (!filter.empty() && !StrStrIW(node->name, filter.c_str()))
                continue;
            if (full) {
                std::pop_heap(found.begin(), found.end(), larger);
                found.back() = node;
            } else {
                found.push_back(node);
            }
            std::push_heap(found.begin(), found.end(), larger);
        }
    }
    return found;
}

////////////////////////////////////////////////////////////////////////////////
// The scanner: a few threads take folders from a shared stack, and add the
// subfolders they find to it.

constexpr UINT kMsgInitialize = WM_APP + 1;
constexpr UINT kMsgForceClose = WM_APP + 2;
constexpr UINT kMsgScanDone = WM_APP + 3;  // wParam: the ID of the scan.
constexpr UINT kMsgDeleteDone = WM_APP + 4;
constexpr UINT kMsgDrivesLoaded = WM_APP + 5;
constexpr UINT kMsgQueryDone = WM_APP + 6;  // wParam: the ID of the query.
constexpr UINT kMsgBrowse = WM_APP + 7;
// wParam: the section, lParam: the folder of File Explorer, a std::wstring* to
// delete.
constexpr UINT kMsgShowSection = WM_APP + 8;
constexpr UINT kMsgFoldersListed = WM_APP + 9;
// wParam: the number of the check, lParam: the folder, a std::wstring* to
// delete. Empty if it wasn't found.
constexpr UINT kMsgLocationChecked = WM_APP + 10;
constexpr UINT kMsgFolderSelected = WM_APP + 11;

class Scan {
   public:
    UINT id = 0;
    HWND notifyWnd = nullptr;
    std::shared_ptr<Tree> tree;
    ULONGLONG startTime = GetTickCount64();
    // The expected size on disk, or 0 if it isn't known.
    uint64_t expected = 0;
    // Doesn't go into the subfolders.
    bool listOnly = false;

    std::atomic<bool> canceled{false};
    std::atomic<uint64_t> allocated{0};
    std::atomic<uint64_t> files{0};
    std::atomic<uint64_t> folders{0};

    std::wstring CurrentPath() {
        std::lock_guard<std::mutex> lock(m_pathMutex);
        return m_currentPath;
    }

    void Cancel() {
        std::lock_guard<std::mutex> lock(m_mutex);
        canceled = true;
        m_changed.notify_all();
    }

    // Posts kMsgScanDone in the end, also if no thread could be started.
    static void Start(std::shared_ptr<Scan> const& scan,
                      std::vector<Node*> folders) {
        scan->m_unfinished = folders.size();
        scan->m_stack = std::move(folders);
        // They mostly wait for the drive, so more than a few pay off.
        int count = std::clamp(
            (int)GetActiveProcessorCount(ALL_PROCESSOR_GROUPS), 4, 16);
        if (scan->listOnly)
            count = 1;
        scan->m_workersLeft = count;
        for (int i = 0; i < count; i++) {
            if (!RunOnWorkerThread([scan, i]() { scan->Work(i == 0); }, true))
                scan->OnWorkerExit();
        }
    }

   private:
    struct Entry {
        PCWSTR name;
        uint32_t nameLength;
        uint32_t attributes;
        uint32_t reparseTag;
        uint64_t size;
        uint64_t allocated;
        uint64_t modified;
    };

    void Work(bool reportsPath) {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
        Arena* arena = tree->NewArena();
        std::vector<Entry> entries;
        auto buffer =
            std::make_unique_for_overwrite<uint64_t[]>(kBufferSize / 8);
        ULONGLONG lastReport = 0;

        while (true) {
            Node* folder;
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                m_changed.wait(lock, [this]() {
                    return canceled || !m_stack.empty() || m_unfinished == 0;
                });
                if (canceled || m_stack.empty())
                    break;
                folder = m_stack.back();
                m_stack.pop_back();
            }

            std::wstring path = NodePath(folder);
            if (reportsPath && GetTickCount64() - lastReport >= 50) {
                lastReport = GetTickCount64();
                std::lock_guard<std::mutex> lock(m_pathMutex);
                m_currentPath = path;
            }

            entries.clear();
            bool readable = ReadFolder(path, arena, buffer.get(), entries);
            AddEntries(folder, readable, arena, entries);
        }
        OnWorkerExit();
    }

    void OnWorkerExit() {
        if (--m_workersLeft == 0)
            PostMessageW(notifyWnd, kMsgScanDone, id, 0);
    }

    bool ReadFolder(std::wstring const& path,
                    Arena* arena,
                    void* buffer,
                    std::vector<Entry>& entries) {
        HANDLE handle = CreateFileW(
            ExtendedPath(path).c_str(), FILE_LIST_DIRECTORY,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
            OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
        if (handle == INVALID_HANDLE_VALUE)
            return false;

        DWORD error = ERROR_SUCCESS;
        while (!canceled) {
            if (!GetFileInformationByHandleEx(handle, FileFullDirectoryInfo,
                                              buffer, kBufferSize)) {
                error = GetLastError();
                break;
            }
            auto* info = (FILE_FULL_DIR_INFO*)buffer;
            while (true) {
                std::wstring_view name(info->FileName,
                                       info->FileNameLength / sizeof(WCHAR));
                if (name != L"." && name != L"..") {
                    bool reparse =
                        info->FileAttributes & FILE_ATTRIBUTE_REPARSE_POINT;
                    entries.push_back({
                        arena->CopyString(name),
                        (uint32_t)name.size(),
                        info->FileAttributes,
                        // Where a reparse point has its tag.
                        reparse ? (uint32_t)info->EaSize : 0,
                        (uint64_t)info->EndOfFile.QuadPart,
                        (uint64_t)info->AllocationSize.QuadPart,
                        (uint64_t)info->LastWriteTime.QuadPart,
                    });
                }
                if (!info->NextEntryOffset)
                    break;
                info = (FILE_FULL_DIR_INFO*)((uint8_t*)info +
                                             info->NextEntryOffset);
            }
        }
        CloseHandle(handle);

        if (error == ERROR_SUCCESS || error == ERROR_NO_MORE_FILES ||
            error == ERROR_FILE_NOT_FOUND)
            return true;
        // Some network and virtual file systems don't support the query above.
        if ((error == ERROR_INVALID_PARAMETER || error == ERROR_NOT_SUPPORTED ||
             error == ERROR_INVALID_FUNCTION || error == ERROR_INVALID_LEVEL) &&
            entries.empty())
            return ReadFolderWithFind(path, arena, entries);
        return false;
    }

    // Without the size on disk.
    bool ReadFolderWithFind(std::wstring const& path,
                            Arena* arena,
                            std::vector<Entry>& entries) {
        std::wstring pattern = ExtendedPath(path);
        pattern += pattern.back() == L'\\' ? L"*" : L"\\*";
        WIN32_FIND_DATAW data;
        HANDLE find = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &data,
                                       FindExSearchNameMatch, nullptr,
                                       FIND_FIRST_EX_LARGE_FETCH);
        if (find == INVALID_HANDLE_VALUE)
            return GetLastError() == ERROR_FILE_NOT_FOUND;
        do {
            std::wstring_view name(data.cFileName);
            if (name == L"." || name == L"..")
                continue;
            uint64_t size =
                (uint64_t)data.nFileSizeHigh << 32 | data.nFileSizeLow;
            bool reparse = data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT;
            entries.push_back(
                {arena->CopyString(name), (uint32_t)name.size(),
                 (uint32_t)data.dwFileAttributes,
                 reparse ? (uint32_t)data.dwReserved0 : 0, size, size,
                 (uint64_t)data.ftLastWriteTime.dwHighDateTime << 32 |
                     data.ftLastWriteTime.dwLowDateTime});
        } while (!canceled && FindNextFileW(find, &data));
        FindClose(find);
        return true;
    }

    void AddEntries(Node* folder,
                    bool readable,
                    Arena* arena,
                    std::vector<Entry> const& entries) {
        uint64_t size = 0, allocatedSize = 0;
        uint32_t fileCount = 0, folderCount = 0;
        Node* children =
            entries.empty()
                ? nullptr
                : (Node*)arena->Allocate(entries.size() * sizeof(Node));
        std::vector<Node*> subfolders;

        for (size_t i = 0; i < entries.size(); i++) {
            Entry const& entry = entries[i];
            Node& node = children[i];
            node = {};
            node.parent = folder;
            node.name = entry.name;
            node.nameLength = entry.nameLength;
            node.modified = entry.modified;
            if (entry.attributes & FILE_ATTRIBUTE_HIDDEN)
                node.flags |= kNodeHidden;
            bool link = IsReparseTagNameSurrogate(entry.reparseTag);
            if (link)
                node.flags |= kNodeLink;

            if (entry.attributes & FILE_ATTRIBUTE_DIRECTORY) {
                node.flags |= kNodeFolder;
                folderCount++;
                // A folder with this attribute is only in the cloud: reading
                // it would download its list of files.
                if (entry.attributes & FILE_ATTRIBUTE_RECALL_ON_OPEN)
                    node.flags |= kNodeCloud;
                else if (listOnly && !link)
                    node.flags |= kNodeUnread;
                else if (!link)
                    subfolders.push_back(&node);
            } else {
                fileCount++;
                node.size = entry.size;
                node.allocated = entry.allocated;
                size += entry.size;
                allocatedSize += entry.allocated;
            }
        }

        // The results read the nodes only when all threads are done. The folder
        // tree already looks at them during the scan, with FindNode, so the
        // children are published when they're complete.
        if (!readable)
            folder->flags |= kNodeDenied;
        folder->children = children;
        __atomic_store_n(&folder->childCount, (uint32_t)entries.size(),
                         __ATOMIC_RELEASE);
        for (Node* p = folder; p; p = p->parent) {
            __atomic_fetch_add(&p->size, size, __ATOMIC_RELAXED);
            __atomic_fetch_add(&p->allocated, allocatedSize, __ATOMIC_RELAXED);
            __atomic_fetch_add(&p->files, fileCount, __ATOMIC_RELAXED);
            __atomic_fetch_add(&p->folders, folderCount, __ATOMIC_RELAXED);
            if (!readable)
                __atomic_fetch_add(&p->denied, 1, __ATOMIC_RELAXED);
        }
        allocated += allocatedSize;
        files += fileCount;
        folders += folderCount;

        std::lock_guard<std::mutex> lock(m_mutex);
        m_stack.insert(m_stack.end(), subfolders.begin(), subfolders.end());
        m_unfinished += subfolders.size();
        m_unfinished--;
        // This thread takes one of them itself.
        if (m_unfinished == 0 || subfolders.size() > 1)
            m_changed.notify_all();
    }

    static constexpr DWORD kBufferSize = 64 * 1024;

    std::mutex m_mutex;
    std::condition_variable m_changed;
    std::vector<Node*> m_stack;
    // Folders in the stack or being read by a thread.
    size_t m_unfinished = 0;
    std::atomic<int> m_workersLeft{0};

    std::mutex m_pathMutex;
    std::wstring m_currentPath;
};

////////////////////////////////////////////////////////////////////////////////
// Shell helpers.

struct DriveDetails {
    std::wstring root;  // "C:\"
    std::wstring name;  // "Windows (C:)"
    UINT type = DRIVE_UNKNOWN;
    uint64_t total = 0;
    uint64_t free = 0;

    bool IsLocal() const {
        return type == DRIVE_FIXED || type == DRIVE_REMOVABLE ||
               type == DRIVE_RAMDISK;
    }
};

struct DriveList {
    std::mutex mutex;
    std::vector<DriveDetails> drives;
};

// Network drives can take long, so they come last. The window is notified when
// there are drives to show.
void LoadDrives(DriveList& list, HWND notifyWnd) {
    // No "insert a disk" messages.
    DWORD oldMode = 0;
    SetThreadErrorMode(SEM_FAILCRITICALERRORS, &oldMode);
    DWORD mask = GetLogicalDrives();
    for (bool remote : {false, true}) {
        for (int i = 0; i < 26 && !g_unloading; i++) {
            if (!(mask & (1u << i)))
                continue;
            DriveDetails drive;
            drive.root = std::wstring(1, (WCHAR)(L'A' + i)) + L":\\";
            drive.type = GetDriveTypeW(drive.root.c_str());
            if ((drive.type == DRIVE_REMOTE) != remote)
                continue;
            ULARGE_INTEGER total{}, free{};
            // Fails without a disk in the drive.
            if (!GetDiskFreeSpaceExW(drive.root.c_str(), nullptr, &total,
                                     &free))
                continue;
            drive.total = total.QuadPart;
            drive.free = free.QuadPart;
            SHFILEINFOW info{};
            if (SHGetFileInfoW(drive.root.c_str(), 0, &info, sizeof(info),
                               SHGFI_DISPLAYNAME) &&
                info.szDisplayName[0])
                drive.name = info.szDisplayName;
            else
                drive.name = drive.root;
            {
                std::lock_guard<std::mutex> lock(list.mutex);
                list.drives.push_back(std::move(drive));
            }
            if (remote)
                PostMessageW(notifyWnd, kMsgDrivesLoaded, 0, 0);
        }
        if (!remote)
            PostMessageW(notifyWnd, kMsgDrivesLoaded, 0, 0);
    }
    SetThreadErrorMode(oldMode, nullptr);
}

std::wstring KnownFolderPath(REFKNOWNFOLDERID id) {
    PWSTR path = nullptr;
    std::wstring result;
    if (SUCCEEDED(
            SHGetKnownFolderPath(id, KF_FLAG_DONT_VERIFY, nullptr, &path)))
        result = path;
    CoTaskMemFree(path);
    return result;
}

bool IsSameOrInside(std::wstring_view path, std::wstring_view folder) {
    while (!folder.empty() && folder.back() == L'\\')
        folder.remove_suffix(1);
    return !folder.empty() && path.size() >= folder.size() &&
           _wcsnicmp(path.data(), folder.data(), folder.size()) == 0 &&
           (path.size() == folder.size() || path[folder.size()] == L'\\');
}

// A folder typed by the user, like "c:" or %TEMP%. Empty if it isn't a full
// path.
std::wstring ParseFolder(std::wstring text) {
    auto isSpace = [](WCHAR c) { return iswspace(c) || c == L'"'; };
    while (!text.empty() && isSpace(text.back()))
        text.pop_back();
    while (!text.empty() && isSpace(text.front()))
        text.erase(0, 1);
    DWORD size = ExpandEnvironmentStringsW(text.c_str(), nullptr, 0);
    std::wstring path(size, L'\0');
    size = ExpandEnvironmentStringsW(text.c_str(), path.data(), size);
    path.resize(size ? size - 1 : 0);
    std::replace(path.begin(), path.end(), L'/', L'\\');

    if (path.starts_with(L"\\\\"))
        return path.size() > 2 && path[2] != L'?' && path[2] != L'.'
                   ? path
                   : std::wstring();
    WCHAR drive = path.empty() ? 0 : (WCHAR)towupper(path[0]);
    if (path.size() < 2 || drive < L'A' || drive > L'Z' || path[1] != L':' ||
        (path.size() > 2 && path[2] != L'\\'))
        return {};
    path[0] = drive;
    if (path.size() == 2)
        path += L'\\';
    return path;
}

// The folder as it's shown elsewhere, or empty if it doesn't exist. Slow if its
// drive is.
std::wstring ResolveFolder(std::wstring const& path) {
    auto read = [](std::wstring const& from, auto function) {
        DWORD size = function(from.c_str(), nullptr, 0);
        std::wstring to(size, L'\0');
        size = size ? function(from.c_str(), to.data(), size) : 0;
        to.resize(std::min<size_t>(size, to.size()));
        return to;
    };
    std::wstring full = read(path, [](PCWSTR from, PWSTR to, DWORD size) {
        return GetFullPathNameW(from, size, to, nullptr);
    });
    while (full.size() > 3 && full.back() == L'\\')
        full.pop_back();
    if (full.empty())
        return {};
    DWORD attributes = GetFileAttributesW(ExtendedPath(full).c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        !(attributes & FILE_ATTRIBUTE_DIRECTORY))
        return {};
    std::wstring longPath = read(full, GetLongPathNameW);
    return longPath.empty() ? full : longPath;
}

// Whether the path is in the scanned location of the tree.
bool TreeCovers(Tree const& tree, std::wstring_view path) {
    Node const* root = tree.root;
    if (!(root->flags & kNodeAllDrives))
        return IsSameOrInside(path, root->Name());
    for (uint32_t i = 0; i < root->childCount; i++) {
        if (IsSameOrInside(path, root->children[i].Name()))
            return true;
    }
    return false;
}

// The node of a path, or null. Works while the tree is being scanned.
Node* FindNode(Tree const& tree, std::wstring_view path) {
    Node* node = tree.root;
    if (node->flags & kNodeAllDrives) {
        Node* drive = nullptr;
        for (uint32_t i = 0; i < node->childCount && !drive; i++) {
            if (IsSameOrInside(path, node->children[i].Name()))
                drive = &node->children[i];
        }
        node = drive;
    } else if (!IsSameOrInside(path, node->Name())) {
        node = nullptr;
    }
    if (!node)
        return nullptr;

    std::wstring_view root = node->Name();
    while (!root.empty() && root.back() == L'\\')
        root.remove_suffix(1);
    std::wstring_view rest = path.substr(root.size());
    while (true) {
        while (!rest.empty() && rest.front() == L'\\')
            rest.remove_prefix(1);
        if (rest.empty())
            return node;
        if (!node->IsFolder() || (node->flags & kNodeLink))
            return nullptr;
        std::wstring_view name = rest.substr(0, rest.find(L'\\'));
        rest.remove_prefix(name.size());
        uint32_t count = __atomic_load_n(&node->childCount, __ATOMIC_ACQUIRE);
        Node* found = nullptr;
        for (uint32_t i = 0; i < count && !found; i++) {
            Node* child = &node->children[i];
            if (child->nameLength == name.size() &&
                !(child->flags & kNodeRemoved) &&
                _wcsnicmp(child->name, name.data(), name.size()) == 0)
                found = child;
        }
        if (!found)
            return nullptr;
        node = found;
    }
}

// The same for folders which can be opened.
Node* FindFolderNode(Tree const& tree, std::wstring_view path) {
    Node* node = FindNode(tree, path);
    return node && node->IsFolder() && !(node->flags & kNodeLink) ? node
                                                                  : nullptr;
}

// A folder for the folder tree, which is listed when it's expanded.
struct FolderListing {
    struct Folder {
        std::wstring name;
        bool hidden;
    };
    int id = 0;
    std::vector<Folder> folders;
};

struct FolderListings {
    std::mutex mutex;
    std::vector<FolderListing> done;
};

// Links aren't followed, so they aren't listed either.
std::vector<FolderListing::Folder> ListSubfolders(std::wstring const& path) {
    std::vector<FolderListing::Folder> folders;
    std::wstring pattern = ExtendedPath(path);
    pattern += pattern.back() == L'\\' ? L"*" : L"\\*";
    DWORD oldMode = 0;
    SetThreadErrorMode(SEM_FAILCRITICALERRORS, &oldMode);
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &data,
                                   FindExSearchLimitToDirectories, nullptr,
                                   FIND_FIRST_EX_LARGE_FETCH);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            std::wstring_view name(data.cFileName);
            bool link =
                (data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
                IsReparseTagNameSurrogate(data.dwReserved0);
            if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || link ||
                name == L"." || name == L"..")
                continue;
            folders.push_back(
                {std::wstring(name),
                 (data.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN) != 0});
        } while (!g_unloading && FindNextFileW(find, &data));
        FindClose(find);
    }
    SetThreadErrorMode(oldMode, nullptr);
    return folders;
}

std::wstring JoinPath(std::wstring const& folder, std::wstring_view name) {
    std::wstring path = folder;
    if (!path.empty() && path.back() != L'\\')
        path += L'\\';
    path += name;
    return path;
}

// Drives, and folders Windows or the user account can't work without.
bool IsProtectedPath(std::wstring const& path) {
    if (path.empty() || PathIsRootW(path.c_str()))
        return true;
    static const std::vector<std::wstring> protectedFolders = [] {
        std::vector<std::wstring> folders;
        for (auto const* id :
             {&FOLDERID_Windows, &FOLDERID_System, &FOLDERID_SystemX86,
              &FOLDERID_ProgramFiles, &FOLDERID_ProgramFilesX86,
              &FOLDERID_ProgramData, &FOLDERID_UserProfiles, &FOLDERID_Profile,
              &FOLDERID_LocalAppData, &FOLDERID_RoamingAppData}) {
            auto folder = KnownFolderPath(*id);
            if (!folder.empty())
                folders.push_back(std::move(folder));
        }
        return folders;
    }();
    // Also if one of them is inside of it.
    return std::any_of(protectedFolders.begin(), protectedFolders.end(),
                       [&path](std::wstring const& folder) {
                           return IsSameOrInside(folder, path);
                       });
}

void ShowInFileExplorer(std::wstring path) {
    RunOnWorkerThread([path = std::move(path)]() {
        PIDLIST_ABSOLUTE pidl = nullptr;
        HRESULT hr =
            SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr);
        if (SUCCEEDED(hr))
            hr = SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        if (FAILED(hr))
            Wh_Log(L"Showing the item failed: %08X", (DWORD)hr);
        CoTaskMemFree(pidl);
    });
}

// With the default app, or in File Explorer for a folder.
void OpenFile(std::wstring path) {
    RunOnWorkerThread([path = std::move(path)]() {
        SHELLEXECUTEINFOW info{};
        info.cbSize = sizeof(info);
        info.fMask = SEE_MASK_NOASYNC;
        info.lpFile = path.c_str();
        info.nShow = SW_SHOWNORMAL;
        // Where programs expect to be started.
        std::wstring folder = path.substr(0, path.find_last_of(L'\\') + 1);
        info.lpDirectory = folder.c_str();
        if (!ShellExecuteExW(&info))
            Wh_Log(L"Opening the file failed: %u", GetLastError());
    });
}

void OpenUrl(std::wstring url) {
    RunOnWorkerThread([url = std::move(url)]() {
        ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr,
                      SW_SHOWNORMAL);
    });
}

void CopyToClipboard(HWND owner, std::wstring const& text) {
    if (!OpenClipboard(owner))
        return;
    size_t bytes = (text.size() + 1) * sizeof(WCHAR);
    if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
        memcpy(GlobalLock(memory), text.c_str(), bytes);
        GlobalUnlock(memory);
        EmptyClipboard();
        if (!SetClipboardData(CF_UNICODETEXT, memory))
            GlobalFree(memory);
    }
    CloseClipboard();
}

std::wstring BrowseForFolder(HWND owner, PCWSTR title) {
    winrt::com_ptr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(dialog.put()))))
        return {};
    FILEOPENDIALOGOPTIONS options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM |
                       FOS_NOCHANGEDIR);
    dialog->SetTitle(title);
    winrt::com_ptr<IShellItem> item;
    PWSTR path = nullptr;
    std::wstring result;
    if (SUCCEEDED(dialog->Show(owner)) &&
        SUCCEEDED(dialog->GetResult(item.put())) &&
        SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)))
        result = path;
    CoTaskMemFree(path);
    return result;
}

// The folder of a File Explorer window's active tab. Must be called on the
// window's thread.
std::wstring GetExplorerFolder(HWND explorerWnd) {
    HWND tabWnd = explorerWnd
                      ? FindWindowExW(explorerWnd, nullptr,
                                      L"ShellTabWindowClass", nullptr)
                      : nullptr;
    if (!tabWnd ||
        GetWindowThreadProcessId(tabWnd, nullptr) != GetCurrentThreadId())
        return {};
    // Answered with an IShellBrowser, without a reference.
    auto* browser = (IShellBrowser*)SendMessageW(tabWnd, WM_USER + 7, 0, 0);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return {};
    auto folderView = view.try_as<IFolderView>();
    winrt::com_ptr<IPersistFolder2> folder;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (!folderView ||
        FAILED(folderView->GetFolder(IID_PPV_ARGS(folder.put()))) ||
        FAILED(folder->GetCurFolder(&pidl)) || !pidl)
        return {};
    WCHAR path[MAX_PATH];
    bool isFileSystem = SHGetPathFromIDListW(pidl, path);
    CoTaskMemFree(pidl);
    return isFileSystem ? std::wstring(path) : std::wstring();
}

bool IsDarkMode() {
    DWORD light = 1;
    DWORD size = sizeof(light);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    return light == 0;
}

struct DeleteJob {
    struct Item {
        std::wstring path;
        std::wstring name;
        // Unknown for a folder of the folder tree which wasn't counted.
        std::optional<uint64_t> size;
        uint64_t items = 0;
        bool gone = false;
    };
    std::vector<Item> items;
    bool permanently = false;
    HRESULT result = S_OK;
    bool aborted = false;
};

// Stops deleting when the mod is unloaded, which waits for the thread.
struct DeleteProgressSink
    : winrt::implements<DeleteProgressSink, IFileOperationProgressSink> {
    static HRESULT Continue() {
        return g_unloading ? HRESULT_FROM_WIN32(ERROR_CANCELLED) : S_OK;
    }

    STDMETHODIMP StartOperations() override { return S_OK; }
    STDMETHODIMP FinishOperations(HRESULT) override { return S_OK; }
    STDMETHODIMP PreRenameItem(DWORD, IShellItem*, LPCWSTR) override {
        return S_OK;
    }
    STDMETHODIMP PostRenameItem(DWORD,
                                IShellItem*,
                                LPCWSTR,
                                HRESULT,
                                IShellItem*) override {
        return S_OK;
    }
    STDMETHODIMP PreMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR)
        override {
        return S_OK;
    }
    STDMETHODIMP PostMoveItem(DWORD,
                              IShellItem*,
                              IShellItem*,
                              LPCWSTR,
                              HRESULT,
                              IShellItem*) override {
        return S_OK;
    }
    STDMETHODIMP PreCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR)
        override {
        return S_OK;
    }
    STDMETHODIMP PostCopyItem(DWORD,
                              IShellItem*,
                              IShellItem*,
                              LPCWSTR,
                              HRESULT,
                              IShellItem*) override {
        return S_OK;
    }
    STDMETHODIMP PreDeleteItem(DWORD, IShellItem*) override {
        return Continue();
    }
    STDMETHODIMP PostDeleteItem(DWORD, IShellItem*, HRESULT, IShellItem*)
        override {
        return S_OK;
    }
    STDMETHODIMP PreNewItem(DWORD, IShellItem*, LPCWSTR) override {
        return S_OK;
    }
    STDMETHODIMP PostNewItem(DWORD,
                             IShellItem*,
                             LPCWSTR,
                             LPCWSTR,
                             DWORD,
                             HRESULT,
                             IShellItem*) override {
        return S_OK;
    }
    STDMETHODIMP UpdateProgress(UINT, UINT) override { return Continue(); }
    STDMETHODIMP ResetTimer() override { return S_OK; }
    STDMETHODIMP PauseTimer() override { return S_OK; }
    STDMETHODIMP ResumeTimer() override { return S_OK; }
};

HRESULT DeleteItems(HWND owner, DeleteJob& job) {
    winrt::com_ptr<IFileOperation> operation;
    HRESULT hr = CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                  IID_PPV_ARGS(operation.put()));
    if (FAILED(hr))
        return hr;
    // The window has asked already. Windows still asks before it deletes
    // something permanently because it doesn't fit in the Recycle Bin.
    DWORD flags = FOF_NOCONFIRMATION | FOFX_SHOWELEVATIONPROMPT;
    if (!job.permanently)
        flags |= FOF_ALLOWUNDO | FOF_WANTNUKEWARNING | FOFX_RECYCLEONDELETE |
                 FOFX_ADDUNDORECORD;
    hr = operation->SetOperationFlags(flags);
    // Without the flags, items would be deleted in another way than chosen.
    if (FAILED(hr))
        return hr;
    operation->SetOwnerWindow(owner);
    DWORD cookie = 0;
    auto sink = winrt::make<DeleteProgressSink>();
    if (HRESULT adviseResult = operation->Advise(sink.get(), &cookie);
        FAILED(adviseResult))
        Wh_Log(L"Advise failed: %08X", (DWORD)adviseResult);

    bool any = false;
    for (auto const& item : job.items) {
        winrt::com_ptr<IShellItem> shellItem;
        HRESULT itemResult = SHCreateItemFromParsingName(
            item.path.c_str(), nullptr, IID_PPV_ARGS(shellItem.put()));
        if (SUCCEEDED(itemResult))
            itemResult = operation->DeleteItem(shellItem.get(), nullptr);
        if (SUCCEEDED(itemResult))
            any = true;
        else
            hr = itemResult;
    }
    if (!any)
        return hr;
    HRESULT performResult = operation->PerformOperations();
    BOOL aborted = FALSE;
    operation->GetAnyOperationsAborted(&aborted);
    job.aborted = aborted;
    return FAILED(performResult) ? performResult : hr;
}

////////////////////////////////////////////////////////////////////////////////
// Searching. A location is read into a tree once, by the scanner above, and
// each search then only looks through this tree in memory.

struct TypeCategory {
    PCWSTR name;
    PCWSTR extensions;
};

constexpr int kTypeAny = 0;
constexpr int kTypeFiles = 1;
constexpr int kTypeFolders = 2;
constexpr int kTypeFirstCategory = 3;

constexpr TypeCategory kTypeCategories[] = {
    {L"All types", nullptr},
    {L"Files", nullptr},
    {L"Folders", nullptr},
    {L"Documents",
     L"doc docx docm dot dotx odt rtf txt md pdf xps oxps epub mobi azw3 djvu "
     L"xls xlsx xlsm xlsb xlt xltx ods csv tsv ppt pptx pptm pps ppsx odp one "
     L"pub vsd vsdx pages numbers key tex log"},
    {L"Pictures",
     L"jpg jpeg jpe jfif png gif bmp dib tif tiff webp heic heif avif jxl ico "
     L"svg psd ai eps xcf raw cr2 cr3 nef arw dng orf rw2 raf"},
    {L"Audio",
     L"mp3 wav flac aac m4a m4b ogg oga opus wma aiff aif alac ape mid midi "
     L"amr"},
    {L"Video",
     L"mp4 m4v mkv avi mov wmv webm flv mpg mpeg mpe 3gp 3g2 ts mts m2ts vob "
     L"ogv"},
    {L"Archives",
     L"zip rar 7z tar gz tgz bz2 tbz2 xz txz zst lz lzma cab arj z iso img vhd "
     L"vhdx wim"},
    {L"Code",
     L"c cc cpp cxx h hh hpp hxx cs java kt kts go rs py pyw rb php js mjs cjs "
     L"jsx ts tsx vue svelte html htm css scss sass less json xml yaml yml "
     L"toml ini sql sh bash ps1 psm1 bat cmd lua swift m mm dart r pl scala fs "
     L"vb"},
    {L"Applications",
     L"exe msi msix msixbundle appx appxbundle com scr lnk jar apk"},
};

// Splits text like "pdf, .docx; *.txt" into lowercase extensions.
std::vector<std::wstring> SplitExtensions(std::wstring_view text) {
    std::vector<std::wstring> extensions;
    std::wstring current;
    auto flush = [&]() {
        size_t start = current.find_first_not_of(L"*.");
        if (start != std::wstring::npos) {
            std::wstring extension = current.substr(start);
            CharLowerBuffW(extension.data(), (DWORD)extension.size());
            if (std::find(extensions.begin(), extensions.end(), extension) ==
                extensions.end())
                extensions.push_back(std::move(extension));
        }
        current.clear();
    };
    for (WCHAR c : text) {
        if (c == L',' || c == L';' || c == L'|' || iswspace(c))
            flush();
        else
            current += c;
    }
    flush();
    return extensions;
}

struct SearchCriteria {
    std::wstring text;
    bool regex = false;
    int type = kTypeAny;
    std::wstring extensions;

    bool Empty() const {
        return text.find_first_not_of(L" \t") == std::wstring::npos &&
               type == kTypeAny && SplitExtensions(extensions).empty();
    }
};

// Uppercase letters for comparing names. The functions of Windows for this take
// seconds for the names on a whole drive.
WCHAR FoldCase(WCHAR c) {
    static const std::vector<WCHAR> table = [] {
        std::vector<WCHAR> table(0x10000);
        for (size_t i = 0; i < table.size(); i++)
            table[i] = (WCHAR)i;
        // Without the null character and the surrogates.
        CharUpperBuffW(table.data() + 1, 0xD800 - 1);
        CharUpperBuffW(table.data() + 0xE000, 0x2000);
        return table;
    }();
    return table[c];
}

// The text must be in uppercase already.
bool ContainsFolded(std::wstring_view name, std::wstring_view text) {
    for (size_t i = 0; i + text.size() <= name.size(); i++) {
        size_t length = 0;
        while (length < text.size() &&
               FoldCase(name[i + length]) == text[length])
            length++;
        if (length == text.size())
            return true;
    }
    return false;
}

// Like StrCmpLogicalW: ignores case, and "file2" is before "file10".
int CompareNames(std::wstring_view a, std::wstring_view b) {
    auto isDigit = [](WCHAR c) { return c >= L'0' && c <= L'9'; };
    // Takes a number without its leading zeros.
    auto takeNumber = [&](std::wstring_view text, size_t& pos) {
        while (pos < text.size() && text[pos] == L'0')
            pos++;
        size_t start = pos;
        while (pos < text.size() && isDigit(text[pos]))
            pos++;
        return text.substr(start, pos - start);
    };
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (isDigit(a[i]) && isDigit(b[j])) {
            auto x = takeNumber(a, i), y = takeNumber(b, j);
            if (x.size() != y.size())
                return x.size() < y.size() ? -1 : 1;
            if (int result = x.compare(y))
                return result;
            continue;
        }
        int result = (int)FoldCase(a[i++]) - (int)FoldCase(b[j++]);
        if (result)
            return result;
    }
    return (int)(i < a.size()) - (int)(j < b.size());
}

class Matcher {
   public:
    // Returns a message if the criteria aren't valid.
    std::wstring Prepare(SearchCriteria const& criteria) {
        if (criteria.regex) {
            if (!criteria.text.empty()) {
                try {
                    m_regex.emplace(criteria.text,
                                    std::regex_constants::ECMAScript |
                                        std::regex_constants::icase |
                                        std::regex_constants::optimize);
                } catch (std::regex_error const& e) {
                    return L"The regular expression isn't valid: " +
                           std::wstring(winrt::to_hstring(e.what()));
                }
            }
        } else {
            // All of the words must be in the name, in any order.
            std::wstring word;
            for (WCHAR c : criteria.text + L" ") {
                if (!iswspace(c)) {
                    word += c;
                } else if (!word.empty()) {
                    bool wildcard =
                        word.find_first_of(L"*?") != std::wstring::npos;
                    for (WCHAR& letter : word)
                        letter = FoldCase(letter);
                    m_terms.push_back({word, wildcard});
                    word.clear();
                }
            }
        }
        m_extensions = SplitExtensions(criteria.extensions);
        // Choosing a type fills in its extensions, which the user can change.
        if (criteria.type >= kTypeFirstCategory && m_extensions.empty())
            m_extensions =
                SplitExtensions(kTypeCategories[criteria.type].extensions);
        m_folders = (criteria.type == kTypeAny ||
                     criteria.type == kTypeFolders) &&
                    m_extensions.empty();
        m_files = criteria.type != kTypeFolders;
        return {};
    }

    bool Matches(Node const* node) const {
        if (node->IsFolder() ? !m_folders : !m_files)
            return false;
        if (!m_extensions.empty() && !Contains(m_extensions, ExtensionOf(node)))
            return false;
        for (auto const& term : m_terms) {
            // Wildcards are for the whole name, like in File Explorer.
            if (term.wildcard
                    ? PathMatchSpecExW(node->name, term.text.c_str(),
                                       PMSF_NORMAL) != S_OK
                    : !ContainsFolded(node->Name(), term.text))
                return false;
        }
        return !m_regex || std::regex_search(node->name,
                                             node->name + node->nameLength,
                                             *m_regex);
    }

    static std::wstring_view ExtensionOf(Node const* node) {
        std::wstring_view name = node->Name();
        size_t dot = name.rfind(L'.');
        return dot == std::wstring_view::npos ? std::wstring_view()
                                              : name.substr(dot + 1);
    }

   private:
    struct Term {
        std::wstring text;
        bool wildcard;
    };

    static bool Contains(std::vector<std::wstring> const& extensions,
                         std::wstring_view extension) {
        return std::any_of(extensions.begin(), extensions.end(),
                           [&](std::wstring const& other) {
                               return other.size() == extension.size() &&
                                      _wcsnicmp(other.data(), extension.data(),
                                                extension.size()) == 0;
                           });
    }

    std::vector<Term> m_terms;
    std::optional<std::wregex> m_regex;
    std::vector<std::wstring> m_extensions;
    bool m_folders = true;
    bool m_files = true;
};

enum class SearchSort { Name, Folder, Size, Type, Modified };

struct SearchQuery {
    UINT id = 0;
    std::shared_ptr<Tree> tree;
    // The folder of the tree to search in.
    Node* folder = nullptr;
    Matcher matcher;
    SearchSort sort = SearchSort::Name;
    bool descending = false;
    // Without criteria: only what's directly in the folder.
    bool contents = false;
    bool showHidden = true;
    size_t maxHits = 0;
    // Only for the window: the hit to scroll to, or -1 for the top.
    int scrollTo = -1;
    // The names of folders to stay out of.
    std::vector<std::wstring> skippedFolders;
    std::atomic<bool> canceled{false};

    bool Shows(Node const& node) const {
        return !(node.flags & kNodeRemoved) &&
               (showHidden || !(node.flags & kNodeHidden));
    }
    bool Enters(Node const& folder) const {
        return folder.childCount && Shows(folder) &&
               std::none_of(skippedFolders.begin(), skippedFolders.end(),
                            [&](std::wstring const& name) {
                                return _wcsicmp(name.c_str(), folder.name) == 0;
                            });
    }

    // The results. Only the first hits are kept, but all of them are counted.
    std::vector<Node*> hits;
    size_t total = 0;
    std::wstring error;
    ULONGLONG duration = 0;
};

// Keeps the first hits, as many as are shown.
void SortHits(std::vector<Node*>& hits, SearchQuery const& query) {
    bool descending = query.descending;
    // Equal hits are sorted by name.
    auto sortBy = [&](auto const& compare) {
        auto less = [&](Node const* a, Node const* b) {
            if (query.contents && a->IsFolder() != b->IsFolder())
                return a->IsFolder();
            int result = compare(a, b);
            if (result)
                return descending ? result > 0 : result < 0;
            result = CompareNames(a->Name(), b->Name());
            return result ? result < 0 : a < b;
        };
        if (hits.size() > query.maxHits) {
            std::partial_sort(hits.begin(), hits.begin() + query.maxHits,
                              hits.end(), less);
            hits.resize(query.maxHits);
        } else {
            std::sort(hits.begin(), hits.end(), less);
        }
    };
    auto compareValues = [](uint64_t a, uint64_t b) {
        return a < b ? -1 : a > b ? 1 : 0;
    };
    switch (query.sort) {
        case SearchSort::Name:
            sortBy([](Node const* a, Node const* b) {
                return CompareNames(a->Name(), b->Name());
            });
            break;
        case SearchSort::Folder: {
            std::unordered_map<Node const*, std::wstring> paths;
            for (Node const* node : hits) {
                auto [it, added] = paths.try_emplace(node->parent);
                if (added)
                    it->second = NodePath(node->parent);
            }
            sortBy([&](Node const* a, Node const* b) {
                return a->parent == b->parent
                           ? 0
                           : CompareNames(paths.at(a->parent),
                                          paths.at(b->parent));
            });
            break;
        }
        case SearchSort::Size:
            sortBy([&](Node const* a, Node const* b) {
                return compareValues(a->size, b->size);
            });
            break;
        case SearchSort::Type:
            // By extension, with the folders first.
            sortBy([](Node const* a, Node const* b) {
                if (a->IsFolder() || b->IsFolder())
                    return (int)b->IsFolder() - (int)a->IsFolder();
                auto x = Matcher::ExtensionOf(a), y = Matcher::ExtensionOf(b);
                int result =
                    _wcsnicmp(x.data(), y.data(), std::min(x.size(), y.size()));
                return result ? result : (int)x.size() - (int)y.size();
            });
            break;
        case SearchSort::Modified:
            sortBy([&](Node const* a, Node const* b) {
                return compareValues(a->modified, b->modified);
            });
            break;
    }
}

void RunQuery(SearchQuery& query) {
    ULONGLONG start = GetTickCount64();
    if (query.contents) {
        for (uint32_t i = 0; i < query.folder->childCount; i++) {
            if (query.Shows(query.folder->children[i]))
                query.hits.push_back(&query.folder->children[i]);
        }
        query.total = query.hits.size();
        SortHits(query.hits, query);
        query.duration = GetTickCount64() - start;
        return;
    }
    std::vector<Node const*> folders{query.folder};
    for (size_t i = 0; i < folders.size(); i++) {
        if ((i & 0xFFF) == 0 && query.canceled)
            return;
        Node const* folder = folders[i];
        for (uint32_t j = 0; j < folder->childCount; j++) {
            if (query.Enters(folder->children[j]))
                folders.push_back(&folder->children[j]);
        }
    }

    // Several threads take folders from the list. Regular expressions are slow.
    constexpr size_t kFoldersAtOnce = 256;
    std::atomic<size_t> next{0};
    std::atomic<bool> failed{false};
    std::mutex hitsMutex;
    std::vector<Node*> hits;
    auto work = [&]() {
        try {
            std::vector<Node*> found;
            while (!query.canceled && !failed) {
                size_t first = next.fetch_add(kFoldersAtOnce);
                if (first >= folders.size())
                    break;
                size_t last = std::min(first + kFoldersAtOnce, folders.size());
                for (size_t i = first; i < last; i++) {
                    Node const* folder = folders[i];
                    // Drives aren't results.
                    if (folder->flags & kNodeAllDrives)
                        continue;
                    for (uint32_t j = 0; j < folder->childCount; j++) {
                        if ((j & 0xFFF) == 0xFFF && query.canceled)
                            return;
                        if (query.Shows(folder->children[j]) &&
                            query.matcher.Matches(&folder->children[j]))
                            found.push_back(&folder->children[j]);
                    }
                }
            }
            std::lock_guard<std::mutex> lock(hitsMutex);
            hits.insert(hits.end(), found.begin(), found.end());
        } catch (...) {
            failed = true;
        }
    };
    {
        // Waited for at the end of the block.
        std::vector<std::jthread> threads;
        int count = std::clamp(
            (int)GetActiveProcessorCount(ALL_PROCESSOR_GROUPS) - 1, 1, 12);
        try {
            while ((int)threads.size() < count - 1)
                threads.emplace_back(work);
        } catch (std::system_error const&) {
            // Then with fewer of them.
        }
        work();
    }
    if (query.canceled)
        return;
    if (failed) {
        query.error = L"The search failed. The regular expression may be too "
                      L"complex.";
        return;
    }
    query.total = hits.size();
    SortHits(hits, query);
    query.hits = std::move(hits);
    query.duration = GetTickCount64() - start;
}

////////////////////////////////////////////////////////////////////////////////
// The window's content.

constexpr double kUsageBarWidth = 92;
constexpr int kShareColumn = 2;
constexpr double kShareColumnWidth = 146;
constexpr int kItemsColumn = 5;
constexpr double kItemsColumnWidth = 76;
// Hidden when the window is narrow.
constexpr int kSizeColumn = 4;
constexpr double kSizeColumnWidth = 76;
constexpr int kTypeColumn = 6;
constexpr double kTypeColumnWidth = 140;
constexpr int kSearchTypeColumn = 4;
constexpr double kSearchTypeColumnWidth = 150;
constexpr double kNarrowWidth = 1000;

constexpr double kTileBarWidth = 88;

// The background of a list item keeps 4 px to its sides and 2 px above and
// below. The items overlap in the compact view, so that 1 px is left.
constexpr double kCompactRowHeight = 28;
constexpr mux::Thickness kCompactRowMargin{0, -1.5, 0, -1.5};
constexpr mux::Thickness kCompactTileMargin{-3.5, -1.5, -3.5, -1.5};
constexpr double kFolderIndent = 14;

// The columns of the table's header and of its rows, in place of {COLUMNS}.
constexpr WCHAR kColumnsXaml[] = LR"(
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="16"/>
            <ColumnDefinition Width="*"/>
            <ColumnDefinition Width="146"/>
            <ColumnDefinition Width="76"/>
            <ColumnDefinition Width="76"/>
            <ColumnDefinition Width="76"/>
            <ColumnDefinition Width="140"/>
            <ColumnDefinition Width="132"/>
        </Grid.ColumnDefinitions>)";

// The same for the search results, in place of {SEARCHCOLUMNS}.
constexpr WCHAR kSearchColumnsXaml[] = LR"(
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="16"/>
            <ColumnDefinition Width="*"/>
            <ColumnDefinition Width="*"/>
            <ColumnDefinition Width="80"/>
            <ColumnDefinition Width="150"/>
            <ColumnDefinition Width="132"/>
        </Grid.ColumnDefinitions>)";

// The parts which both tabs have. {P} is "Search" in the names of the search tab.
constexpr WCHAR kNavigationXaml[] = LR"xaml(
        <Button x:Name="{P}HomeButton" Style="{StaticResource NavigationButton}" ToolTipService.ToolTip="{HOME}" AutomationProperties.Name="{HOME}">
            <FontIcon Glyph="&#xE80F;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
        </Button>
        <Button x:Name="{P}BackButton" Grid.Column="1" Style="{StaticResource NavigationButton}" ToolTipService.ToolTip="Back (Alt+Left)" AutomationProperties.Name="Back">
            <Button.Resources>
                <SolidColorBrush x:Key="ButtonBackgroundDisabled" Color="Transparent"/>
                <SolidColorBrush x:Key="ButtonBorderBrushDisabled" Color="Transparent"/>
            </Button.Resources>
            <FontIcon Glyph="&#xE72B;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
        </Button>
        <Button x:Name="{P}ForwardButton" Grid.Column="2" Style="{StaticResource NavigationButton}" ToolTipService.ToolTip="Forward (Alt+Right)" AutomationProperties.Name="Forward">
            <Button.Resources>
                <SolidColorBrush x:Key="ButtonBackgroundDisabled" Color="Transparent"/>
                <SolidColorBrush x:Key="ButtonBorderBrushDisabled" Color="Transparent"/>
            </Button.Resources>
            <FontIcon Glyph="&#xE72A;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
        </Button>
        <Button x:Name="{P}UpButton" Grid.Column="3" Style="{StaticResource NavigationButton}" ToolTipService.ToolTip="Up one folder (Backspace)" AutomationProperties.Name="Up">
            <Button.Resources>
                <SolidColorBrush x:Key="ButtonBackgroundDisabled" Color="Transparent"/>
                <SolidColorBrush x:Key="ButtonBorderBrushDisabled" Color="Transparent"/>
            </Button.Resources>
            <FontIcon Glyph="&#xE74A;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
        </Button>
        <Button x:Name="{P}RefreshButton" Grid.Column="4" Style="{StaticResource NavigationButton}" ToolTipService.ToolTip="{REFRESH}" AutomationProperties.Name="Refresh">
            <Button.Resources>
                <SolidColorBrush x:Key="ButtonBackgroundDisabled" Color="Transparent"/>
                <SolidColorBrush x:Key="ButtonBorderBrushDisabled" Color="Transparent"/>
            </Button.Resources>
            <FontIcon Glyph="&#xE72C;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
        </Button>)xaml";

constexpr WCHAR kStorageWelcome[] =
    L"See what takes up space, and delete what you don't need. Drives open "
    L"right away, the sizes in folders are counted first.";

constexpr WCHAR kWelcomeXaml[] = LR"xaml(
<ScrollViewer x:Name="{P}WelcomePage" Visibility="Collapsed">
    <!-- Without the Grid, the ScrollViewer centers the content twice. -->
    <Grid>
    <StackPanel MaxWidth="1000" Padding="32,16,32,24">
        <TextBlock x:Name="{P}WelcomeTitle" Text="{TITLE}" FontSize="28" FontWeight="SemiBold"/>
        <TextBlock x:Name="{P}WelcomeText" Text="{TEXT}" Margin="0,4,0,0" TextWrapping="Wrap" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
        <TextBlock Text="Drives" Style="{StaticResource SectionHeader}"/>
        <Grid x:Name="{P}Drives" ColumnSpacing="8" RowSpacing="8">
            <Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
        </Grid>
        <TextBlock Text="Folders" Style="{StaticResource SectionHeader}"/>
        <Grid x:Name="{P}Folders" ColumnSpacing="8" RowSpacing="8">
            <Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
        </Grid>
    </StackPanel>
    </Grid>
</ScrollViewer>)xaml";

constexpr WCHAR kScanXaml[] = LR"xaml(
<StackPanel x:Name="{P}ScanPage" Visibility="Collapsed" VerticalAlignment="Center" HorizontalAlignment="Center" Width="560" Spacing="12">
    <ProgressRing x:Name="{P}ScanRing" Width="48" Height="48" IsActive="False" Margin="0,0,0,8"/>
    <TextBlock x:Name="{P}ScanTitle" FontSize="20" FontWeight="SemiBold" HorizontalAlignment="Center" TextTrimming="CharacterEllipsis"/>
    <TextBlock x:Name="{P}ScanTotals" HorizontalAlignment="Center"/>
    <ProgressBar x:Name="{P}ScanBar" Maximum="100" Margin="0,4"/>
    <TextBlock x:Name="{P}ScanPath" Style="{StaticResource Secondary}" HorizontalAlignment="Center" TextWrapping="NoWrap" Height="18"/>
    <Button x:Name="{P}ScanCancel" Content="Cancel" MinWidth="120" HorizontalAlignment="Center" Margin="0,8,0,0"/>
</StackPanel>)xaml";

// A row of the settings page.
constexpr WCHAR kSettingXaml[] = LR"xaml(
        <Border Padding="16,14" MinHeight="68" CornerRadius="{ThemeResource ControlCornerRadius}" BorderThickness="1" Background="{ThemeResource CardBackgroundFillColorDefaultBrush}" BorderBrush="{ThemeResource CardStrokeColorDefaultBrush}">
            <Grid ColumnSpacing="16">
                <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
                <FontIcon Glyph="{ICON}" FontSize="20" FontFamily="Segoe Fluent Icons" VerticalAlignment="Center"/>
                <StackPanel Grid.Column="1" VerticalAlignment="Center">
                    <TextBlock Text="{TITLE}"/>
                    <TextBlock Text="{TEXT}" Style="{StaticResource Secondary}" TextWrapping="Wrap"/>
                </StackPanel>
                <Grid Grid.Column="2" VerticalAlignment="Center">{CONTROL}</Grid>
            </Grid>
        </Border>)xaml";

constexpr WCHAR kMarqueeXaml[] = LR"xaml(
            <Canvas IsHitTestVisible="False">
                <Border x:Name="{P}Marquee" Opacity="0" BorderThickness="1" CornerRadius="4">
                    <Border.Background><SolidColorBrush Color="{ThemeResource SystemAccentColor}" Opacity="0.25"/></Border.Background>
                    <Border.BorderBrush><SolidColorBrush Color="{ThemeResource SystemAccentColor}"/></Border.BorderBrush>
                </Border>
            </Canvas>)xaml";

constexpr WCHAR kContentXaml[] = LR"xaml(<Grid
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    Background="{ThemeResource SolidBackgroundFillColorBaseBrush}">
<Grid.Resources>
    <Style x:Key="Secondary" TargetType="TextBlock">
        <Setter Property="FontSize" Value="12"/>
        <Setter Property="Foreground" Value="{ThemeResource TextFillColorSecondaryBrush}"/>
        <Setter Property="TextTrimming" Value="CharacterEllipsis"/>
    </Style>
    <Style x:Key="Cell" TargetType="TextBlock">
        <Setter Property="FontSize" Value="13"/>
        <Setter Property="VerticalAlignment" Value="Center"/>
        <Setter Property="TextTrimming" Value="CharacterEllipsis"/>
        <Setter Property="TextWrapping" Value="NoWrap"/>
    </Style>
    <Style x:Key="SectionHeader" TargetType="TextBlock">
        <Setter Property="FontSize" Value="14"/>
        <Setter Property="FontWeight" Value="SemiBold"/>
        <Setter Property="Margin" Value="1,28,0,8"/>
    </Style>
    <Style x:Key="SubtleButton" TargetType="Button" BasedOn="{StaticResource DefaultButtonStyle}">
        <Setter Property="Background" Value="Transparent"/>
        <Setter Property="BorderBrush" Value="Transparent"/>
        <Setter Property="Padding" Value="9,8"/>
    </Style>
    <Style x:Key="NavigationButton" TargetType="Button" BasedOn="{StaticResource SubtleButton}">
        <Setter Property="Width" Value="34"/>
        <Setter Property="Height" Value="32"/>
        <Setter Property="Padding" Value="0"/>
        <Setter Property="VerticalAlignment" Value="Center"/>
    </Style>
    <Style x:Key="ColumnHeader" TargetType="Button" BasedOn="{StaticResource DefaultButtonStyle}">
        <Setter Property="Background" Value="Transparent"/>
        <Setter Property="BorderBrush" Value="Transparent"/>
        <Setter Property="Foreground" Value="{ThemeResource TextFillColorSecondaryBrush}"/>
        <Setter Property="HorizontalAlignment" Value="Stretch"/>
        <Setter Property="FontSize" Value="12"/>
        <Setter Property="Padding" Value="6,5"/>
        <Setter Property="Margin" Value="-7,0"/>
    </Style>
    <DataTemplate x:Key="Row">
        <Grid ColumnSpacing="16" Height="34">{COLUMNS}
            <Image Width="16" Height="16"/>
            <TextBlock Grid.Column="1" Style="{StaticResource Cell}"><Run/><Run Foreground="{ThemeResource TextFillColorSecondaryBrush}" FontSize="12"/></TextBlock>
            <Grid Grid.Column="2">
                <Border Width="92" Height="6" CornerRadius="3" HorizontalAlignment="Left" Background="{ThemeResource SubtleFillColorSecondaryBrush}"/>
                <Border Height="6" CornerRadius="3" HorizontalAlignment="Left" Background="{ThemeResource AccentFillColorDefaultBrush}"/>
                <TextBlock Style="{StaticResource Cell}" FontSize="12" HorizontalAlignment="Right" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            </Grid>
            <TextBlock Grid.Column="3" Style="{StaticResource Cell}" HorizontalAlignment="Right"/>
            <TextBlock Grid.Column="4" Style="{StaticResource Cell}" HorizontalAlignment="Right" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            <TextBlock Grid.Column="5" Style="{StaticResource Cell}" HorizontalAlignment="Right" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            <TextBlock Grid.Column="6" Style="{StaticResource Cell}" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            <TextBlock Grid.Column="7" Style="{StaticResource Cell}" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
        </Grid>
    </DataTemplate>
    <DataTemplate x:Key="Tile">
        <Grid Height="136" Padding="0,12,0,0">
            <Grid.RowDefinitions>
                <RowDefinition Height="54"/>
                <RowDefinition Height="36"/>
                <RowDefinition Height="10"/>
                <RowDefinition Height="20"/>
            </Grid.RowDefinitions>
            <Image Width="48" Height="48" VerticalAlignment="Top"/>
            <TextBlock Grid.Row="1" FontSize="12" LineHeight="16" MaxLines="2" TextAlignment="Center" TextWrapping="Wrap" TextTrimming="CharacterEllipsis" HorizontalAlignment="Center"/>
            <Grid Grid.Row="2" Width="88" Height="4" VerticalAlignment="Center">
                <Border CornerRadius="2" Background="{ThemeResource SubtleFillColorSecondaryBrush}"/>
                <Border CornerRadius="2" HorizontalAlignment="Left" Background="{ThemeResource AccentFillColorDefaultBrush}"/>
            </Grid>
            <TextBlock Grid.Row="3" Style="{StaticResource Secondary}" HorizontalAlignment="Center" VerticalAlignment="Center"/>
        </Grid>
    </DataTemplate>
    <SolidColorBrush x:Key="TileSelected" Color="{ThemeResource SystemAccentColor}" Opacity="0.3"/>
    <SolidColorBrush x:Key="TileSelectedHover" Color="{ThemeResource SystemAccentColor}" Opacity="0.4"/>
    <ItemsPanelTemplate x:Key="ListPanel"><ItemsStackPanel/></ItemsPanelTemplate>
    <ItemsPanelTemplate x:Key="TilePanel"><ItemsWrapGrid Orientation="Horizontal" ItemWidth="132" ItemHeight="140"/></ItemsPanelTemplate>
    <ItemsPanelTemplate x:Key="CompactTilePanel"><ItemsWrapGrid Orientation="Horizontal" ItemWidth="116" ItemHeight="127"/></ItemsPanelTemplate>
    <DataTemplate x:Key="FolderRow">
        <Grid Height="36">
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="24"/>
                <ColumnDefinition Width="28"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="Auto"/>
            </Grid.ColumnDefinitions>
            <Button Style="{StaticResource SubtleButton}" Width="22" Height="22" MinWidth="0" MinHeight="0" Padding="0" HorizontalAlignment="Left" IsTabStop="False">
                <FontIcon Glyph="&#xE76C;" FontSize="9" FontFamily="Segoe Fluent Icons"/>
            </Button>
            <Image Grid.Column="1" Width="16" Height="16" HorizontalAlignment="Left" Margin="3,0,0,0"/>
            <TextBlock Grid.Column="2" Style="{StaticResource Cell}"/>
            <TextBlock Grid.Column="3" Style="{StaticResource Cell}" FontSize="12" Margin="8,0,0,0" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            <Grid Grid.Column="2" Grid.ColumnSpan="2" Height="2" VerticalAlignment="Bottom" Margin="0,0,0,3">
                <Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
                <Border Grid.ColumnSpan="2" CornerRadius="1" Background="{ThemeResource SubtleFillColorSecondaryBrush}"/>
                <Border CornerRadius="1" Background="{ThemeResource AccentFillColorDefaultBrush}"/>
            </Grid>
        </Grid>
    </DataTemplate>
    <Style x:Key="ViewButton" TargetType="RadioButton">
        <Setter Property="Width" Value="34"/>
        <Setter Property="Height" Value="32"/>
        <Setter Property="MinWidth" Value="0"/>
        <Setter Property="UseSystemFocusVisuals" Value="True"/>
        <Setter Property="Template">
            <Setter.Value>
                <ControlTemplate TargetType="RadioButton">
                    <Grid Background="Transparent" CornerRadius="{ThemeResource ControlCornerRadius}">
                        <VisualStateManager.VisualStateGroups>
                            <VisualStateGroup x:Name="CommonStates">
                                <VisualState x:Name="Normal"/>
                                <VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Hover.Background" Value="{ThemeResource SubtleFillColorSecondaryBrush}"/></VisualState.Setters></VisualState>
                                <VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Hover.Background" Value="{ThemeResource SubtleFillColorTertiaryBrush}"/></VisualState.Setters></VisualState>
                                <VisualState x:Name="Disabled"/>
                            </VisualStateGroup>
                            <VisualStateGroup x:Name="CheckStates">
                                <VisualState x:Name="Checked"><VisualState.Setters><Setter Target="Presenter.Foreground" Value="{ThemeResource TextFillColorPrimaryBrush}"/><Setter Target="Selected.Opacity" Value="1"/></VisualState.Setters></VisualState>
                                <VisualState x:Name="Unchecked"/>
                                <VisualState x:Name="Indeterminate"/>
                            </VisualStateGroup>
                        </VisualStateManager.VisualStateGroups>
                        <Border x:Name="Selected" Background="{ThemeResource SubtleFillColorSecondaryBrush}" Opacity="0"/>
                        <Border x:Name="Hover" Background="Transparent"/>
                        <ContentPresenter x:Name="Presenter" Content="{TemplateBinding Content}" Foreground="{ThemeResource TextFillColorTertiaryBrush}" HorizontalAlignment="Center" VerticalAlignment="Center"/>
                    </Grid>
                </ControlTemplate>
            </Setter.Value>
        </Setter>
    </Style>
    <DataTemplate x:Key="SearchRow">
        <Grid ColumnSpacing="16" Height="34">{SEARCHCOLUMNS}
            <Image Width="16" Height="16"/>
            <TextBlock Grid.Column="1" Style="{StaticResource Cell}"/>
            <TextBlock Grid.Column="2" Style="{StaticResource Cell}" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            <TextBlock Grid.Column="3" Style="{StaticResource Cell}" HorizontalAlignment="Right"/>
            <TextBlock Grid.Column="4" Style="{StaticResource Cell}" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            <TextBlock Grid.Column="5" Style="{StaticResource Cell}" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
        </Grid>
    </DataTemplate>
    <DataTemplate x:Key="ChartBar">
        <Grid Height="32" ColumnSpacing="12" Background="Transparent">
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="100"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="68"/>
                <ColumnDefinition Width="48"/>
            </Grid.ColumnDefinitions>
            <TextBlock Style="{StaticResource Cell}"/>
            <Grid Grid.Column="1" Height="8" VerticalAlignment="Center">
                <Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
                <Border Grid.ColumnSpan="2" CornerRadius="4" Background="{ThemeResource SubtleFillColorSecondaryBrush}"/>
                <Border CornerRadius="4" Background="{ThemeResource AccentFillColorDefaultBrush}"/>
            </Grid>
            <TextBlock Grid.Column="2" Style="{StaticResource Cell}" HorizontalAlignment="Right"/>
            <TextBlock Grid.Column="3" Style="{StaticResource Cell}" FontSize="12" HorizontalAlignment="Right" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
        </Grid>
    </DataTemplate>
    <DataTemplate x:Key="ChartLegendRow">
        <Button Style="{StaticResource SubtleButton}" Height="36" Padding="8,0" HorizontalAlignment="Stretch" HorizontalContentAlignment="Stretch">
            <Grid ColumnSpacing="10">
                <Grid.ColumnDefinitions>
                    <ColumnDefinition Width="10"/>
                    <ColumnDefinition Width="*"/>
                    <ColumnDefinition Width="Auto"/>
                    <ColumnDefinition Width="48"/>
                </Grid.ColumnDefinitions>
                <Border Width="10" Height="10" CornerRadius="3" VerticalAlignment="Center"/>
                <TextBlock Grid.Column="1" Style="{StaticResource Cell}"/>
                <TextBlock Grid.Column="2" Style="{StaticResource Cell}"/>
                <TextBlock Grid.Column="3" Style="{StaticResource Cell}" FontSize="12" HorizontalAlignment="Right" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
            </Grid>
        </Button>
    </DataTemplate>
</Grid.Resources>
<Grid.ColumnDefinitions><ColumnDefinition Width="300"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>

<Grid>
    <Grid.RowDefinitions>
        <RowDefinition Height="Auto"/>
        <RowDefinition Height="*"/>
        <RowDefinition Height="Auto"/>
    </Grid.RowDefinitions>
    <TextBlock Text="Storage Explorer" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap" Margin="20,20,16,16"/>
    <Grid Grid.Row="1">
    <ListView x:Name="FolderTree" SelectionMode="Single" IsItemClickEnabled="True" ItemTemplate="{StaticResource FolderRow}" Padding="0,0,0,8" AutomationProperties.Name="Folders">
        <ListView.ItemContainerTransitions><TransitionCollection/></ListView.ItemContainerTransitions>
    </ListView>
    <Border x:Name="PinnedBar" Visibility="Collapsed" VerticalAlignment="Top" Background="{ThemeResource SolidBackgroundFillColorBaseBrush}" BorderThickness="0,0,0,1" BorderBrush="{ThemeResource DividerStrokeColorDefaultBrush}">
        <ListView x:Name="PinnedFolder" SelectionMode="Single" IsItemClickEnabled="True" IsTabStop="False" ItemTemplate="{StaticResource FolderRow}" ScrollViewer.VerticalScrollMode="Disabled" ScrollViewer.VerticalScrollBarVisibility="Hidden" AutomationProperties.AccessibilityView="Raw">
            <ListView.ItemContainerTransitions><TransitionCollection/></ListView.ItemContainerTransitions>
        </ListView>
    </Border>
    </Grid>
    <StackPanel Grid.Row="2">
        <Grid Margin="16,8,16,0" ColumnSpacing="8">
            <Grid.ColumnDefinitions><ColumnDefinition Width="3*"/><ColumnDefinition Width="2*"/></Grid.ColumnDefinitions>
            <ToggleButton x:Name="SettingsButton" HorizontalAlignment="Stretch" AutomationProperties.Name="Settings">
                <StackPanel Orientation="Horizontal" Spacing="8">
                    <FontIcon Glyph="&#xE713;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
                    <TextBlock Text="Settings"/>
                </StackPanel>
            </ToggleButton>
            <Button x:Name="DonateButton" Grid.Column="1" Content="Donate" HorizontalAlignment="Stretch" ToolTipService.ToolTip="Support the development of this mod"/>
        </Grid>
        <StackPanel x:Name="Credit" Orientation="Horizontal" HorizontalAlignment="Center" Margin="16,10,16,16"/>
    </StackPanel>
</Grid>

<Grid x:Name="Main" Grid.Column="1">
<Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="*"/></Grid.RowDefinitions>

<TabView x:Name="Tabs" Margin="0,8,0,0" IsAddTabButtonVisible="False" CanDragTabs="False" CanReorderTabs="False" AllowDropTabs="False" TabWidthMode="SizeToContent">
    <TabView.Resources>
        <SolidColorBrush x:Key="TabViewBorderBrush" Color="Transparent"/>
        <SolidColorBrush x:Key="TabViewItemSeparator" Color="Transparent"/>
    </TabView.Resources>
    <TabView.TabItems>
        <TabViewItem Header="Search" IsClosable="False" MinWidth="130">
            <TabViewItem.IconSource><FontIconSource Glyph="&#xE721;" FontFamily="Segoe Fluent Icons"/></TabViewItem.IconSource>
        </TabViewItem>
        <TabViewItem Header="Storage" IsClosable="False" MinWidth="130">
            <TabViewItem.IconSource><FontIconSource Glyph="&#xEDA2;" FontFamily="Segoe Fluent Icons"/></TabViewItem.IconSource>
        </TabViewItem>
        <TabViewItem Header="Charts" IsClosable="False" MinWidth="130">
            <TabViewItem.IconSource><FontIconSource Glyph="&#xEB05;" FontFamily="Segoe Fluent Icons"/></TabViewItem.IconSource>
        </TabViewItem>
    </TabView.TabItems>
</TabView>

<Grid Grid.Row="1" CornerRadius="8,0,0,0" Background="{ThemeResource SolidBackgroundFillColorTertiaryBrush}">
<Grid.RowDefinitions><RowDefinition Height="*"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>

<Grid x:Name="SearchPage" Visibility="Collapsed" Padding="16,12,16,0" Background="Transparent">
    <Grid.RowDefinitions>
        <RowDefinition Height="Auto"/>
        <RowDefinition Height="Auto"/>
        <RowDefinition Height="Auto"/>
        <RowDefinition Height="*"/>
        <RowDefinition Height="Auto"/>
    </Grid.RowDefinitions>
    <Grid ColumnSpacing="4">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="*"/>
        </Grid.ColumnDefinitions>
{SEARCHNAVIGATION}
        <TextBox x:Name="LocationBox" Grid.Column="5" Margin="8,0,0,0" Padding="10,5,40,6" VerticalAlignment="Center" PlaceholderText="Where to search: enter a path, or choose from the list" IsSpellCheckEnabled="False" AutomationProperties.Name="Location"/>
        <Button x:Name="LocationList" Grid.Column="5" Style="{StaticResource SubtleButton}" Width="32" Height="26" Padding="0" Margin="0,0,3,0" HorizontalAlignment="Right" VerticalAlignment="Center" ToolTipService.ToolTip="Choose a location (Alt+Down)" AutomationProperties.Name="Choose a location">
            <FontIcon Glyph="&#xE70D;" FontSize="12" FontFamily="Segoe Fluent Icons"/>
        </Button>
    </Grid>
    <Grid Grid.Row="1" Margin="0,12,0,0" ColumnSpacing="16">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="*"/>
            <ColumnDefinition Width="Auto"/>
        </Grid.ColumnDefinitions>
        <TextBox x:Name="SearchBox" ToolTipService.ToolTip="Use * and ? as wildcards, like *.pdf or report*" PlaceholderText="Search for files and folders" VerticalAlignment="Center" IsSpellCheckEnabled="False" AutomationProperties.Name="Name"/>
        <CheckBox x:Name="RegexBox" Grid.Column="1" Content="Regex" MinWidth="0" ToolTipService.ToolTip="Search with a regular expression" VerticalAlignment="Center"/>
    </Grid>
    <Grid Grid.Row="2" Margin="0,8,0,8" ColumnSpacing="8">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="130"/>
            <ColumnDefinition Width="8*" MaxWidth="560"/>
            <ColumnDefinition Width="*" MinWidth="28"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
        </Grid.ColumnDefinitions>
        <ComboBox x:Name="TypeBox" HorizontalAlignment="Stretch" ToolTipService.ToolTip="Type" AutomationProperties.Name="Type"/>
        <TextBox x:Name="ExtensionBox" Grid.Column="1" PlaceholderText="Extensions: pdf, docx" VerticalAlignment="Center" IsSpellCheckEnabled="False" AutomationProperties.Name="Extensions"/>
        <ProgressRing x:Name="SearchRing" Grid.Column="2" Width="20" Height="20" HorizontalAlignment="Right" IsActive="False"/>
        <Button x:Name="SearchShowButton" Grid.Column="3" IsEnabled="False">
            <StackPanel Orientation="Horizontal" Spacing="8">
                <FontIcon Glyph="&#xE838;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
                <TextBlock Text="Show in File Explorer"/>
            </StackPanel>
        </Button>
        <Button x:Name="SearchDeleteButton" Grid.Column="4" IsEnabled="False">
            <StackPanel Orientation="Horizontal" Spacing="8">
                <FontIcon Glyph="&#xE74D;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
                <TextBlock Text="Delete"/>
            </StackPanel>
        </Button>
        <StackPanel Grid.Column="5" Orientation="Horizontal" Spacing="4" VerticalAlignment="Center">
            <Button x:Name="SearchSort" Style="{StaticResource SubtleButton}" Width="34" Height="32" Padding="0" Visibility="Collapsed" ToolTipService.ToolTip="Sort by" AutomationProperties.Name="Sort by">
                <FontIcon Glyph="&#xE8CB;" FontSize="16" FontFamily="Segoe Fluent Icons"/>
            </Button>
            <RadioButton x:Name="SearchTable" GroupName="SearchView" Style="{StaticResource ViewButton}" ToolTipService.ToolTip="Table" AutomationProperties.Name="Table view">
                <FontIcon Glyph="&#xE8FD;" FontSize="16" FontFamily="Segoe Fluent Icons"/>
            </RadioButton>
            <RadioButton x:Name="SearchGrid" GroupName="SearchView" Style="{StaticResource ViewButton}" ToolTipService.ToolTip="Grid" AutomationProperties.Name="Grid view">
                <FontIcon Glyph="&#xF0E2;" FontSize="16" FontFamily="Segoe Fluent Icons"/>
            </RadioButton>
        </StackPanel>
    </Grid>
    <Grid Grid.Row="3">
    <Border x:Name="SearchResults" CornerRadius="8" BorderThickness="1" Background="{ThemeResource LayerFillColorDefaultBrush}" BorderBrush="{ThemeResource CardStrokeColorDefaultBrush}">
        <Grid>
            <Grid.RowDefinitions>
                <RowDefinition Height="Auto"/>
                <RowDefinition Height="*"/>
            </Grid.RowDefinitions>
            <Border x:Name="SearchHeaderBar" BorderThickness="0,0,0,1" BorderBrush="{ThemeResource DividerStrokeColorDefaultBrush}" Padding="16,4,20,4">
                <Grid x:Name="SearchHeader" ColumnSpacing="16">{SEARCHCOLUMNS}
                </Grid>
            </Border>
            <Grid x:Name="SearchListHost" Grid.Row="1" Background="Transparent">
            <ListView x:Name="SearchList" SelectionMode="Extended" ItemTemplate="{StaticResource SearchRow}" Padding="0,4,0,4">
                <ListView.ItemContainerTransitions><TransitionCollection/></ListView.ItemContainerTransitions>
            </ListView>
{SEARCHMARQUEE}
            </Grid>
            <TextBlock x:Name="SearchMessage" Grid.Row="1" IsHitTestVisible="False" HorizontalAlignment="Center" VerticalAlignment="Center" TextAlignment="Center" TextWrapping="Wrap" MaxWidth="560" LineHeight="24" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
        </Grid>
    </Border>
{SEARCHWELCOME}
{SEARCHSCAN}
    </Grid>
    <Grid Grid.Row="4" Height="28" ColumnSpacing="16" Margin="4,0">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="*"/>
        </Grid.ColumnDefinitions>
        <TextBlock x:Name="SearchStatusLeft" Style="{StaticResource Secondary}" VerticalAlignment="Center"/>
        <TextBlock x:Name="SearchStatusRight" Grid.Column="1" Style="{StaticResource Secondary}" TextWrapping="NoWrap" HorizontalAlignment="Right" VerticalAlignment="Center"/>
    </Grid>
</Grid>

{WELCOME}

{SCAN}

<Grid x:Name="ResultsPage" Visibility="Collapsed" Padding="16,12,16,0" Background="Transparent">
    <Grid.RowDefinitions>
        <RowDefinition Height="Auto"/>
        <RowDefinition Height="Auto"/>
        <RowDefinition Height="*"/>
        <RowDefinition Height="Auto"/>
    </Grid.RowDefinitions>

    <Grid ColumnSpacing="4">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="*"/>
            <ColumnDefinition Width="Auto"/>
        </Grid.ColumnDefinitions>
{NAVIGATION}
        <Border x:Name="AddressBar" Grid.Column="5" Height="32" Margin="8,0,8,0" Padding="10,0,4,0" CornerRadius="{ThemeResource ControlCornerRadius}" BorderThickness="1" VerticalAlignment="Center" Background="{ThemeResource ControlFillColorDefaultBrush}" BorderBrush="{ThemeResource ControlStrokeColorDefaultBrush}" ToolTipService.ToolTip="Click to enter a path (Ctrl+L)">
            <BreadcrumbBar x:Name="Breadcrumb" VerticalAlignment="Center"/>
        </Border>
        <TextBox x:Name="AddressBox" Grid.Column="5" Margin="8,0,8,0" Visibility="Collapsed" VerticalAlignment="Center" PlaceholderText="Enter the path of a folder" IsSpellCheckEnabled="False" AutomationProperties.Name="Address"/>
        <TextBox x:Name="Filter" Grid.Column="6" Width="240" PlaceholderText="Filter by name, extension" VerticalAlignment="Center"/>
    </Grid>

    <Grid Grid.Row="1" Margin="0,8,0,8" ColumnSpacing="8">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="*"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
            <ColumnDefinition Width="Auto"/>
        </Grid.ColumnDefinitions>
        <StackPanel Orientation="Horizontal" Spacing="4">
            <StackPanel x:Name="ModeButtons" Orientation="Horizontal" Spacing="4">
            <RadioButton x:Name="FolderMode" GroupName="StorageExplorerMode" Content="Folder contents" MinWidth="0" Style="{StaticResource DefaultToggleButtonStyle}" IsChecked="True"/>
            <RadioButton x:Name="LargestMode" GroupName="StorageExplorerMode" Content="Largest files" MinWidth="0" Style="{StaticResource DefaultToggleButtonStyle}" ToolTipService.ToolTip="The largest files in this folder and its subfolders"/>
            </StackPanel>
            <StackPanel x:Name="ChartButtons" Orientation="Horizontal" Spacing="4" Visibility="Collapsed">
                <RadioButton x:Name="TreemapChart" GroupName="StorageExplorerChart" Content="Treemap" MinWidth="0" Style="{StaticResource DefaultToggleButtonStyle}" ToolTipService.ToolTip="Folders and files as tiles, the larger the more space they use"/>
                <RadioButton x:Name="RingsChart" GroupName="StorageExplorerChart" Content="Rings" MinWidth="0" Style="{StaticResource DefaultToggleButtonStyle}" ToolTipService.ToolTip="The folder in the middle, with a ring for each level of subfolders"/>
                <RadioButton x:Name="TypesChart" GroupName="StorageExplorerChart" Content="File types" MinWidth="0" Style="{StaticResource DefaultToggleButtonStyle}" ToolTipService.ToolTip="The space used by each type of file and by each extension"/>
                <RadioButton x:Name="AgeChart" GroupName="StorageExplorerChart" Content="Age" MinWidth="0" Style="{StaticResource DefaultToggleButtonStyle}" ToolTipService.ToolTip="The space used by files, by when they were last changed"/>
            </StackPanel>
            <Button x:Name="AnalyzeButton" Visibility="Collapsed" Style="{StaticResource AccentButtonStyle}" ToolTipService.ToolTip="Count the sizes of the folders in here">
                <StackPanel Orientation="Horizontal" Spacing="8">
                    <FontIcon Glyph="&#xEDA2;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
                    <TextBlock Text="Analyze sizes"/>
                </StackPanel>
            </Button>
        </StackPanel>
        <ProgressRing x:Name="DeleteRing" Grid.Column="1" Width="20" Height="20" IsActive="False"/>
        <Button x:Name="ShowButton" Grid.Column="2" IsEnabled="False">
            <StackPanel Orientation="Horizontal" Spacing="8">
                <FontIcon Glyph="&#xE838;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
                <TextBlock Text="Show in File Explorer"/>
            </StackPanel>
        </Button>
        <Button x:Name="DeleteButton" Grid.Column="3" IsEnabled="False">
            <StackPanel Orientation="Horizontal" Spacing="8">
                <FontIcon Glyph="&#xE74D;" FontSize="14" FontFamily="Segoe Fluent Icons"/>
                <TextBlock Text="Delete"/>
            </StackPanel>
        </Button>
        <StackPanel x:Name="StorageViews" Grid.Column="4" Orientation="Horizontal" Spacing="4" VerticalAlignment="Center">
            <Button x:Name="StorageSort" Style="{StaticResource SubtleButton}" Width="34" Height="32" Padding="0" Visibility="Collapsed" ToolTipService.ToolTip="Sort by" AutomationProperties.Name="Sort by">
                <FontIcon Glyph="&#xE8CB;" FontSize="16" FontFamily="Segoe Fluent Icons"/>
            </Button>
            <RadioButton x:Name="StorageTable" GroupName="StorageView" Style="{StaticResource ViewButton}" ToolTipService.ToolTip="Table" AutomationProperties.Name="Table view">
                <FontIcon Glyph="&#xE8FD;" FontSize="16" FontFamily="Segoe Fluent Icons"/>
            </RadioButton>
            <RadioButton x:Name="StorageGrid" GroupName="StorageView" Style="{StaticResource ViewButton}" ToolTipService.ToolTip="Grid" AutomationProperties.Name="Grid view">
                <FontIcon Glyph="&#xF0E2;" FontSize="16" FontFamily="Segoe Fluent Icons"/>
            </RadioButton>
        </StackPanel>
    </Grid>

    <Border x:Name="ChartArea" Grid.Row="2" Visibility="Collapsed" CornerRadius="8" BorderThickness="1" Background="{ThemeResource LayerFillColorDefaultBrush}" BorderBrush="{ThemeResource CardStrokeColorDefaultBrush}">
        <Grid>
            <ScrollViewer x:Name="ChartScroller" IsTabStop="True" UseSystemFocusVisuals="True" AutomationProperties.Name="Chart">
                <Grid x:Name="ChartHost"/>
            </ScrollViewer>
            <TextBlock x:Name="ChartEmpty" IsHitTestVisible="False" Visibility="Collapsed" HorizontalAlignment="Center" VerticalAlignment="Center" TextAlignment="Center" LineHeight="24" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
        </Grid>
    </Border>
    <Border x:Name="ListArea" Grid.Row="2" CornerRadius="8" BorderThickness="1" Background="{ThemeResource LayerFillColorDefaultBrush}" BorderBrush="{ThemeResource CardStrokeColorDefaultBrush}">
        <Grid>
            <Grid.RowDefinitions>
                <RowDefinition Height="Auto"/>
                <RowDefinition Height="*"/>
            </Grid.RowDefinitions>
            <Border x:Name="HeaderBar" BorderThickness="0,0,0,1" BorderBrush="{ThemeResource DividerStrokeColorDefaultBrush}" Padding="16,4,20,4">
                <Grid x:Name="Header" ColumnSpacing="16">{COLUMNS}
                </Grid>
            </Border>
            <Grid x:Name="ListHost" Grid.Row="1" Background="Transparent">
            <ListView x:Name="List" SelectionMode="Extended" ItemTemplate="{StaticResource Row}" Padding="0,4,0,4">
                <ListView.ItemContainerTransitions><TransitionCollection/></ListView.ItemContainerTransitions>
            </ListView>
{MARQUEE}
            </Grid>
            <TextBlock x:Name="EmptyText" Grid.Row="1" IsHitTestVisible="False" Visibility="Collapsed" HorizontalAlignment="Center" VerticalAlignment="Center" Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
        </Grid>
    </Border>

    <Grid Grid.Row="3" Height="28" ColumnSpacing="16" Margin="4,0">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="*"/>
            <ColumnDefinition Width="Auto"/>
        </Grid.ColumnDefinitions>
        <TextBlock x:Name="StatusLeft" Style="{StaticResource Secondary}" VerticalAlignment="Center"/>
        <TextBlock x:Name="StatusRight" Grid.Column="1" Style="{StaticResource Secondary}" VerticalAlignment="Center"/>
    </Grid>
</Grid>

<ScrollViewer x:Name="SettingsPage" Visibility="Collapsed">
    <Grid>
    <StackPanel MaxWidth="1000" Padding="32,16,32,24" Spacing="4">
        <StackPanel Orientation="Horizontal" Spacing="8">
            <Button x:Name="SettingsBack" Style="{StaticResource NavigationButton}" VerticalAlignment="Center" ToolTipService.ToolTip="Back" AutomationProperties.Name="Back">
                <FontIcon Glyph="&#xE72B;" FontSize="16" FontFamily="Segoe Fluent Icons"/>
            </Button>
            <TextBlock Text="Settings" FontSize="28" FontWeight="SemiBold" VerticalAlignment="Center"/>
        </StackPanel>
{SETTINGS}
    </StackPanel>
    </Grid>
</ScrollViewer>

<InfoBar x:Name="Info" Grid.Row="1" IsOpen="False" Visibility="Collapsed" Margin="16,4,16,12"/>
</Grid>
</Grid>
</Grid>)xaml";

using Replacements =
    std::initializer_list<std::pair<std::wstring_view, std::wstring_view>>;

std::wstring FillXaml(std::wstring xaml, Replacements replacements) {
    for (auto const& [placeholder, text] : replacements) {
        for (size_t pos = 0;
             (pos = xaml.find(placeholder, pos)) != std::wstring::npos;
             pos += text.size())
            xaml.replace(pos, placeholder.size(), text);
    }
    return xaml;
}

std::wstring SettingsXaml() {
    auto row = [](PCWSTR icon, PCWSTR title, PCWSTR text, PCWSTR control) {
        return FillXaml(kSettingXaml, {{L"{ICON}", icon},
                                       {L"{TITLE}", title},
                                       {L"{TEXT}", text},
                                       {L"{CONTROL}", control}});
    };
    auto header = [](PCWSTR title) {
        return std::wstring(L"<TextBlock Style=\"{StaticResource "
                            L"SectionHeader}\" Text=\"") +
               title + L"\"/>";
    };
    auto toggle = [](PCWSTR name, PCWSTR title) {
        return std::wstring(L"<ToggleSwitch x:Name=\"") + name +
               L"\" MinWidth=\"0\" OnContent=\"\" OffContent=\"\" "
               L"AutomationProperties.Name=\"" + title + L"\"/>";
    };
    return header(L"General") +
           row(L"&#xE790;", L"App theme",
               L"Auto uses the same theme as Windows",
               L"<ComboBox x:Name=\"ThemeBox\" MinWidth=\"180\" "
               L"AutomationProperties.Name=\"App theme\">"
               L"<x:String>Auto</x:String><x:String>Light</x:String>"
               L"<x:String>Dark</x:String></ComboBox>") +
           row(L"&#xE8FD;", L"Density",
               L"Compact has smaller rows, so that more of them fit",
               L"<ComboBox x:Name=\"DensityBox\" MinWidth=\"180\" "
               L"AutomationProperties.Name=\"Density\">"
               L"<x:String>Normal</x:String>"
               L"<x:String>Compact</x:String></ComboBox>") +
           row(L"&#xE7C4;", L"Open with",
               L"The tab that's shown when the app opens",
               L"<ComboBox x:Name=\"OpenWithBox\" MinWidth=\"180\" "
               L"AutomationProperties.Name=\"Open with\">"
               L"<x:String>Tab of the shortcut</x:String>"
               L"<x:String>Last used tab</x:String></ComboBox>") +
           row(L"&#xE7B3;", L"Hidden files and folders",
               L"Show them in the lists and in the folder tree. Their sizes are "
               L"always counted.",
               toggle(L"HiddenSwitch", L"Hidden files and folders").c_str()) +
           header(L"Search") +
           row(L"&#xE721;", L"Maximum search results",
               L"All results are counted, but only these are shown",
               L"<NumberBox x:Name=\"MaxHitsBox\" MinWidth=\"180\" "
               L"SpinButtonPlacementMode=\"Compact\" SmallChange=\"1000\" "
               L"LargeChange=\"10000\" "
               L"AutomationProperties.Name=\"Maximum search results\"/>") +
           row(L"&#xE8F6;", L"Folders to skip",
               L"What's in folders with these names isn't searched",
               L"<TextBox x:Name=\"SkipBox\" Width=\"260\" "
               L"IsSpellCheckEnabled=\"False\" "
               L"PlaceholderText=\"node_modules, .git\" "
               L"AutomationProperties.Name=\"Folders to skip\"/>") +
           header(L"Storage") +
           row(L"&#xEDA2;", L"Analyze drives when they open",
               L"Count the sizes of all folders right away, which can take a "
               L"minute",
               toggle(L"AnalyzeSwitch", L"Analyze drives when they open")
                   .c_str()) +
           row(L"&#xE8EF;", L"Calculate sizes in the sidebar",
               L"Count the sizes of folders when you expand a drive or a folder "
               L"in the sidebar",
               toggle(L"CountSwitch", L"Calculate sizes in the sidebar")
                   .c_str()) +
           row(L"&#xE74D;", L"Confirm before deleting",
               L"Ask before something is moved to the Recycle Bin. Deleting "
               L"permanently, or in the Windows folder, always asks.",
               toggle(L"ConfirmSwitch", L"Confirm before deleting").c_str());
}

std::wstring ContentXaml() {
    Replacements storage = {
        {L"{P}", L""},
        {L"{HOME}", L"Drives and folders"},
        {L"{REFRESH}", L"Read this folder again (F5)"},
        {L"{TITLE}", L"Storage"},
        {L"{TEXT}", kStorageWelcome},
    };
    Replacements search = {
        {L"{P}", L"Search"},
        {L"{HOME}", L"Choose where to search"},
        {L"{REFRESH}", L"Read this folder again (F5)"},
        {L"{TITLE}", L"Search"},
        {L"{TEXT}", L"Find files and folders by name. Choose where to search, "
                    L"or enter a path above."},
    };
    return FillXaml(
        kContentXaml,
        {
            {L"{SETTINGS}", SettingsXaml()},
            {L"{COLUMNS}", kColumnsXaml},
            {L"{SEARCHCOLUMNS}", kSearchColumnsXaml},
            {L"{NAVIGATION}", FillXaml(kNavigationXaml, storage)},
            {L"{WELCOME}", FillXaml(kWelcomeXaml, storage)},
            {L"{SCAN}", FillXaml(kScanXaml, storage)},
            {L"{MARQUEE}", FillXaml(kMarqueeXaml, storage)},
            {L"{SEARCHNAVIGATION}", FillXaml(kNavigationXaml, search)},
            {L"{SEARCHWELCOME}", FillXaml(kWelcomeXaml, search)},
            {L"{SEARCHSCAN}", FillXaml(kScanXaml, search)},
            {L"{SEARCHMARQUEE}", FillXaml(kMarqueeXaml, search)},
        });
}

wf::IInspectable BoxString(std::wstring_view text) {
    return winrt::box_value(winrt::hstring{text});
}

muxc::FontIcon MakeGlyph(PCWSTR glyph, double size) {
    muxc::FontIcon icon;
    icon.FontFamily(muxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(glyph);
    icon.FontSize(size);
    return icon;
}

// Returns a null source on failure.
muxm::ImageSource ImageFromIcon(HICON icon, int size) try {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    size_t pixelCount = (size_t)size * size;

    // Drawing an icon with an alpha channel on transparent black gives the
    // premultiplied pixels XAML needs.
    std::vector<uint32_t> pixels;
    HDC dc = CreateCompatibleDC(nullptr);
    uint32_t* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void**)&bits,
                                      nullptr, 0);
    if (bitmap) {
        HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
        if (DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL)) {
            GdiFlush();
            pixels.assign(bits, bits + pixelCount);
        }
        SelectObject(dc, oldBitmap);
        DeleteObject(bitmap);
    }
    DeleteDC(dc);
    if (pixels.empty())
        return nullptr;

    // Old icons have no alpha channel.
    if (std::none_of(pixels.begin(), pixels.end(),
                     [](uint32_t pixel) { return pixel >> 24; })) {
        for (uint32_t& pixel : pixels) {
            if (pixel)
                pixel |= 0xFF000000;
        }
    }

    muxm::Imaging::WriteableBitmap image(size, size);
    memcpy(image.PixelBuffer().data(), pixels.data(), pixelCount * 4);
    image.Invalidate();
    return image;
} catch (...) {
    Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult().value);
    return nullptr;
}

template <typename T>
T FindAncestor(wf::IInspectable const& element) {
    auto object = element.try_as<mux::DependencyObject>();
    while (object) {
        if (auto found = object.try_as<T>())
            return found;
        object = muxm::VisualTreeHelper::GetParent(object);
    }
    return nullptr;
}

enum class SortColumn { Name, Allocated, Size, Items, Type, Modified };

struct FileType {
    muxm::ImageSource icon{nullptr};
    // For the grid view, loaded when it's needed.
    muxm::ImageSource largeIcon{nullptr};
    bool largeIconLoaded = false;
    int iconIndex = -1;
    std::wstring name;
};

// A folder of the folder tree in the sidebar.
struct TreeFolder {
    int id = 0;
    std::wstring path;
    std::wstring name;
    TreeFolder* parent = nullptr;
    std::vector<std::unique_ptr<TreeFolder>> children;
    int depth = 0;
    bool hidden = false;
    bool expanded = false;
    bool listing = false;
    // Without subfolders.
    bool leaf = false;
    // For the drives at the top.
    UINT driveType = DRIVE_UNKNOWN;
    uint64_t driveTotal = 0;

    // The size on disk, once it's known. Grows while it's being counted.
    bool sized = false;
    bool counting = false;
    uint64_t allocated = 0;
    uint64_t items = 0;
    // Of the parent folder, or the used part of a drive. Negative if the size
    // of the parent folder isn't known.
    double share = 0;

    bool IsDrive() const { return !parent; }
};

// The items in the selection rectangle. A table has a single column.
struct MarqueeRegion {
    int columns = 1;
    int firstRow = 0;
    int lastRow = -1;
    int firstColumn = 0;
    int lastColumn = 0;

    bool Empty() const {
        return firstRow > lastRow || firstColumn > lastColumn;
    }
    bool Contains(int index) const {
        int row = index / columns, column = index % columns;
        return row >= firstRow && row <= lastRow && column >= firstColumn &&
               column <= lastColumn;
    }
    bool operator==(MarqueeRegion const&) const = default;
};

// Selects items by dragging a rectangle over a list.
class SelectionRectangle {
   public:
    void Attach(HWND hwnd,
                muxc::ListView const& list,
                muxc::Grid const& host,
                muxc::Border const& border,
                std::function<bool()> canStart,
                std::function<void()> selectionChanged);
    // While the rectangle is shown.
    bool Active() const { return m_active; }
    // While it changes the selection, which it reports once when that's done.
    bool Selecting() const { return m_selecting; }
    bool OnKey(muxi::KeyRoutedEventArgs const& args);
    void Update();
    void End();

   private:
    void OnPressed(muxi::PointerRoutedEventArgs const& args);
    void OnMoved(muxi::PointerRoutedEventArgs const& args);
    void OnReleased();
    void Begin(bool toggle, bool add);
    void Select(MarqueeRegion const& region);
    int Count() const { return (int)m_list.Items().Size(); }

    HWND m_hwnd = nullptr;
    muxc::ListView m_list{nullptr};
    muxc::Grid m_host{nullptr};
    muxc::Border m_border{nullptr};
    muxc::ScrollViewer m_scroller{nullptr};
    std::function<bool()> m_canStart;
    std::function<void()> m_selectionChanged;

    bool m_pressed = false;
    bool m_pressedOnRow = false;
    bool m_active = false;
    bool m_toggle = false;
    bool m_captured = false;
    bool m_selecting = false;
    // Relative to the list, except for the start, which scrolls with the rows.
    wf::Point m_start{};
    wf::Point m_point{};
    // The rows which were selected before, and the rows in the rectangle.
    std::vector<bool> m_base;
    MarqueeRegion m_region;
};

// A place to search in.
struct SearchLocation {
    std::wstring title;
    // The path, or "*" for all drives.
    std::wstring key;
    PCWSTR glyph;
};

// The folder that's searched.
struct SearchedPlace {
    // The path, "*" for all drives, or empty if none was chosen.
    std::wstring key;
    // Not while it's being read.
    std::shared_ptr<Tree> tree;
    Node* folder = nullptr;
    // For Back and Forward, the next one last.
    std::vector<std::wstring> back;
    std::vector<std::wstring> forward;
};

// The sections of the window. The first ones are in the order of their tabs.
enum class Section { Search, Storage, Charts, Settings };

// In the order of their buttons.
enum class Chart { Treemap, Rings, Types, Age };

struct ChartAge {
    PCWSTR name;
    // Younger than this, or 0 for all of the older ones.
    uint32_t days;
    // More than a year.
    bool old = false;
};

constexpr ChartAge kAges[] = {
    {L"Last week", 7},          {L"1-4 weeks", 30},
    {L"1-3 months", 91},        {L"3-6 months", 183},
    {L"6-12 months", 365},      {L"1-2 years", 730, true},
    {L"2-5 years", 1826, true}, {L"Over 5 years", 0, true},
    {L"No date", 0},
};
constexpr size_t kAgeCount = ARRAYSIZE(kAges);

struct ChartTotal {
    uint64_t size = 0;
    uint64_t files = 0;

    void Add(uint64_t fileSize) {
        size += fileSize;
        files++;
    }
};

// Of all files in a folder and its subfolders.
struct ChartStats {
    std::unordered_map<std::wstring, ChartTotal> extensions;
    // By the index in kTypeCategories, the first one for all other files.
    ChartTotal categories[ARRAYSIZE(kTypeCategories)];
    ChartTotal ages[kAgeCount];
};

struct Rings {
    wf::Point center{};
    // The radius of the middle, and the width of each ring.
    double hole = 0;
    double width = 0;
};

class MainWindow;

// The open window, only used on its thread.
MainWindow* g_window;

// Set until the window is gone and its object is deleted.
std::mutex g_windowMutex;
HWND g_windowHwnd;

// File Explorer windows which are in ExplorerSubclassProc while they close.
std::atomic<int> g_explorerWindowsClosing;

class MainWindow {
   public:
    LRESULT HandleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HWND m_hwnd = nullptr;
    HWND m_explorerWnd = nullptr;
    Section m_section = Section::Search;

   private:
    // A folder in one of the scanned trees.
    struct Place {
        std::shared_ptr<Tree> tree;
        Node* folder = nullptr;
    };

    // A folder which is being opened without a scan.
    struct Listing {
        std::shared_ptr<Scan> scan;
        Place place;
        // The path to select.
        std::wstring select;
        bool remember = false;
    };

    template <typename T>
    T Find(PCWSTR name) {
        return m_root.FindName(name).as<T>();
    }

    bool Initialize();
    void BuildContent();
    void BuildHeader();
    void CloseXaml();
    void ApplyTheme();
    void BuildSettingsPage();
    void LoadAppSettings();
    void ShowHidden(bool show);
    void ShowPage(std::wstring_view name);
    void BeginProgress(std::wstring const& prefix,
                       std::wstring const& title,
                       Scan& scan);
    void UpdateProgress(std::wstring const& prefix, Scan& scan);
    void UpdatePages();
    void UpdateTitle();

    void SetSection(Section section);
    void BuildSearchPage();
    void UpdateSearchHeader();
    std::vector<SearchLocation> SearchLocations();
    std::wstring LocationText();
    std::vector<std::wstring> LocationRoots(std::wstring const& key);
    void ShowLocationMenu();
    void SubmitLocation();
    bool OpenKnownLocation(std::wstring const& text);
    void CheckFolder(std::wstring text, Section section);
    void EditAddress();
    void CloseAddress();
    void SubmitAddress();
    void OnLocationChecked(UINT id, std::wstring const& path);
    void BrowseForLocation();
    void BrowseForScan();
    void ChooseLocation(std::wstring const& key);
    void OpenLocation(std::wstring const& key);
    void ShowSearched(SearchedPlace next, bool read = false);
    void ShowSearchHome();
    std::wstring SearchedParent();
    void SearchUp();
    void OpenHit(Node* node);
    void SearchBack();
    void SearchForward();
    void SearchInHistory(bool back);
    void UpdateSearchPage();
    void StartReading();
    void UpdateReadingTitle();
    void CancelReading();
    void Reread();
    void OnReadingDone();
    bool UsesRegex();
    void StartQuery();
    void CancelQuery();
    void OnQueryDone(UINT id);
    void ShowHits();
    void SortHitsBy(SearchSort sort);
    void ClearHits();
    void ShowSearchMessage(std::wstring const& text);
    void UpdateSearchStatus();
    void UpdateSearchRing();
    void FillHit(muxc::ContainerContentChangingEventArgs const& args);
    std::vector<Node*> SelectedHits();
    void CopyPaths(std::vector<Node*> const& nodes);
    void ShowHitMenu(muxi::ContextRequestedEventArgs const& args);
    void AskToDeleteHits(bool permanently);

    void BuildViewButtons();
    void SetGridView(bool grid);
    void SetCompact(bool compact);
    void ResetView();
    void SizeRow(muxc::Primitives::SelectorItem const& container,
                 muxc::Grid const& grid,
                 double height);
    void ApplyView();
    void UpdateNarrow();
    void ShowSearchColumns(muxc::Grid const& grid);
    void FillTile(muxc::Primitives::SelectorItem const& container,
                  Node const* node,
                  std::optional<uint64_t> size,
                  std::wstring const& details,
                  double share);

    void BuildFolderTree();
    void RebuildFolderRoots();
    TreeFolder* FolderById(int id);
    TreeFolder* FolderByPath(std::wstring_view path);
    TreeFolder* FolderAt(wf::IInspectable const& element);
    TreeFolder* SelectedFolder();
    void SetUpFolderRow(muxc::ContainerContentChangingEventArgs const& args,
                        TreeFolder const* item);
    std::unique_ptr<TreeFolder> NewTreeFolder(TreeFolder* parent,
                                              std::wstring const& path,
                                              std::wstring const& name);
    void ListFolder(TreeFolder& item);
    void ListFoldersAgain(std::wstring const& path);
    void OnFoldersListed();
    void SetFolderExpanded(TreeFolder& item, bool expanded);
    void RemoveTreeFolder(std::wstring const& path);
    void SyncFolderRows();
    void RefreshFolderRows();
    void FillFolderRow(muxc::Primitives::SelectorItem const& container,
                       TreeFolder const& item);
    void SelectFolder(TreeFolder const* item);
    void ContinueReveal();
    std::wstring ShownFolder();
    void SyncFolderTree();
    void UpdatePinnedFolder();
    void UncoverSelectedFolder();
    void UpdateFolderSizes();
    void CountExpanded(bool count);
    void CountExpandedFolder(TreeFolder const& item);
    void CountSizes(std::wstring const& path);
    void StartCounting();
    void OnCountingDone();
    void OpenFolder(std::wstring path);
    void OpenInStorage(std::wstring path, bool analyze = false);
    void AskToDeleteFolder(TreeFolder const& item, bool permanently);
    void ShowFolderMenu(muxi::ContextRequestedEventArgs const& args);
    void OnFolderKey(muxi::KeyRoutedEventArgs const& args);

    void ShowWelcome();
    void ClearResults();
    void RequestDrives();
    void RebuildDrives();
    void RebuildFolders();
    muxc::Button MakeCard(PCWSTR glyph,
                          std::wstring const& title,
                          std::wstring const& description,
                          double usage);
    void AddCard(muxc::Grid const& grid, muxc::Button const& card);

    void ScanPath(std::wstring const& path);
    void ScanAllDrives();
    static std::vector<Node*> AddDriveNodes(
        Tree& tree,
        std::vector<std::wstring> const& roots);
    void StartScan(std::vector<Node*> folders,
                   std::wstring const& title,
                   uint64_t expected,
                   bool rescan,
                   std::shared_ptr<Scan> running = nullptr);
    void StopScan();
    void Browse(std::wstring const& path, std::wstring const& select = {});
    void StartListing(Place const& place,
                      std::wstring const& select,
                      bool remember);
    void StopListing();
    void OnListed();
    void KeepTree(std::shared_ptr<Tree> const& tree);
    void CancelScan();
    void OnScanDone(UINT id);
    void Refresh();

    void Navigate(Node* folder, Node* select = nullptr);
    void NavigateUp();
    void ShowFolder(Node* folder, Node* select);
    void GoBack();
    void GoForward();
    void GoInHistory(std::vector<std::wstring>& from,
                     std::vector<std::wstring>& to);
    Place FindPlace(std::wstring const& key);
    void ShowPlace(Place const& place, Node* select = nullptr);
    void RememberFolder();
    void UpdateHistory();
    void OpenNode(Node* node);
    void ClearFilter();
    void RebuildRows(Node* select = nullptr);
    void SortRows();
    SortColumn ShownSortColumn() const;
    void ShowColumns(muxc::Grid const& grid);
    void SortBy(SortColumn column);
    void UpdateHeader();
    void UpdateBreadcrumb();
    void UpdateStatus();
    void FillRow(muxc::ContainerContentChangingEventArgs const& args);
    FileType& TypeOf(Node const* node);
    FileType& TypeFor(std::wstring const& key, bool folder, bool drive);
    muxm::ImageSource LargeIconOf(Node const* node);
    static std::vector<Node*> SelectedIn(muxc::ListView const& list,
                                         std::vector<Node*> const& rows);
    std::vector<Node*> SelectedNodes();
    void ShowContextMenu(muxi::ContextRequestedEventArgs const& args);
    void OnListKey(muxi::KeyRoutedEventArgs const& args);

    void BuildCharts();
    bool InStorage() const;
    void UpdateChartControls();
    void ResetChart();
    void DrawChart();
    ChartStats const& Stats();
    std::wstring DescribeNode(Node const* node);
    void SetUpChartPart(mux::FrameworkElement const& element,
                        Node* node,
                        std::wstring const& details);
    void OpenChartNode(size_t index, bool doubleClick);
    void ShowChartMenu(size_t index,
                       muxi::ContextRequestedEventArgs const& args);
    void AddTiles(muxc::Canvas const& canvas,
                  Node* folder,
                  wf::Rect bounds,
                  int depth);
    void DrawTreemap(muxc::Canvas const& canvas, double width, double height);
    void AddRingParts(muxc::Canvas const& canvas,
                      Node* folder,
                      Rings const& rings,
                      int ring,
                      double from,
                      double to,
                      uint32_t color);
    void DrawRings(muxc::Canvas const& canvas, double width, double height);
    mux::UIElement DrawTypes(double width);
    void DrawAges(muxc::Canvas const& canvas, double width, double height);

    DeleteJob::Item DeleteTarget(Node const* node);
    void AskToDeleteSelected(bool permanently);
    void AskToDelete(std::vector<DeleteJob::Item> targets, bool permanently);
    void Delete(std::vector<DeleteJob::Item> targets, bool permanently);
    bool RemoveFromSearch(std::wstring const& path);
    void UpdateSearchAfterDelete();
    void OnDeleteDone();
    void ShowInfo(muxc::InfoBarSeverity severity,
                  std::wstring const& title,
                  std::wstring const& message);

    muxh::DesktopWindowXamlSource m_source{nullptr};
    muxc::Grid m_root{nullptr};
    muxc::ListView m_list{nullptr};
    muxc::ContentDialog m_dialog{nullptr};
    HICON m_icon = nullptr;
    HICON m_smallIcon = nullptr;
    // The index in the list on the settings page.
    int m_theme = 0;
    AppSettings m_settings;
    // The one to go back to from the settings.
    Section m_lastSection = Section::Storage;

    std::wstring m_explorerFolder;
    std::shared_ptr<DriveList> m_driveList;
    std::vector<DriveDetails> m_drives;

    // Both lists are shown as a table or as a grid.
    bool m_gridView = false;
    // Some columns of the tables are hidden.
    bool m_narrow = false;

    // The folder tree in the sidebar. The list shows the expanded folders as
    // one flat list, whose items are the IDs of the folders.
    muxc::ListView m_folderList{nullptr};
    wf::Collections::IObservableVector<wf::IInspectable> m_folderSource{
        nullptr};
    std::vector<std::unique_ptr<TreeFolder>> m_folderRoots;
    std::vector<TreeFolder*> m_folderRows;
    // The IDs in the list, also of folders which are gone by now.
    std::vector<int> m_folderRowIds;
    int m_lastFolderId = 0;
    // The drive of the topmost row, over the list while it's scrolled.
    muxc::ListView m_pinnedList{nullptr};
    muxc::ScrollViewer m_folderScroller{nullptr};
    int m_pinnedId = 0;
    std::shared_ptr<FolderListings> m_folderListings =
        std::make_shared<FolderListings>();
    // The folder which is selected when its parents have been listed.
    std::wstring m_revealPath;
    // Counts the sizes for the folder tree, one folder after the other.
    std::shared_ptr<Scan> m_counting;
    std::vector<std::wstring> m_countingQueue;
    // Deleted while the sizes were being counted.
    std::vector<std::wstring> m_deletedPaths;

    // The search section.
    muxc::ListView m_searchList{nullptr};
    // The last folders which aren't in the list of locations anyway.
    std::vector<std::wstring> m_recentFolders;
    UINT m_locationCheck = 0;
    // The section whose address is checked.
    Section m_checkedSection = Section::Search;
    // Filled in for the chosen type.
    std::wstring m_filledExtensions;
    // The user wants to choose the location.
    bool m_searchHome = false;
    SearchedPlace m_searched;
    // Everything that was read completely. Not shared with the results of the
    // storage section, which change while a search may be running.
    std::vector<std::shared_ptr<Tree>> m_searchTrees;
    // While the location is being read.
    std::shared_ptr<Scan> m_reading;
    bool m_readingShown = false;
    // Deleted while the location was being read.
    std::vector<std::wstring> m_deletedWhileReading;
    // What was shown before, for canceling.
    SearchedPlace m_searchedBefore;
    std::shared_ptr<SearchQuery> m_query;
    UINT m_lastQueryId = 0;
    std::vector<Node*> m_hits;
    size_t m_hitCount = 0;
    // The hits are the contents of the folder, as nothing was typed.
    bool m_contentsShown = false;
    // For the list, when the next hits are there.
    bool m_focusHits = false;
    SearchSort m_searchSort = SearchSort::Name;
    bool m_searchDescending = false;
    std::vector<std::pair<SearchSort, muxc::FontIcon>> m_searchArrows;
    SelectionRectangle m_searchRectangle;

    // The storage section.
    std::wstring m_storagePage = L"WelcomePage";
    std::wstring m_storageTitle = kWindowTitle;

    // While a scan is running.
    std::shared_ptr<Scan> m_scan;
    UINT m_lastScanId = 0;
    // The scan updates a part of the results.
    bool m_rescan = false;

    // Everything that was scanned completely, also m_tree once it's done.
    std::vector<std::shared_ptr<Tree>> m_trees;
    // The ones which were opened without a scan.
    std::vector<std::shared_ptr<Tree>> m_listedTrees;
    std::optional<Listing> m_listing;
    bool m_listedShown = false;
    // The one with the current folder.
    std::shared_ptr<Tree> m_tree;
    Node* m_current = nullptr;
    std::vector<Node*> m_rows;
    std::vector<Node*> m_crumbs;
    // The paths of the folders above the first one, which weren't scanned.
    std::vector<std::wstring> m_parentCrumbs;
    // The folders for Back and Forward, the next one last. Not nodes, since
    // those are replaced when a folder is scanned again.
    std::vector<std::wstring> m_back;
    std::vector<std::wstring> m_forward;
    bool m_largest = false;
    // Only folders have a number of items.
    bool m_showItems = true;
    std::wstring m_filter;
    SortColumn m_sortColumn = SortColumn::Allocated;
    bool m_sortDescending = true;
    std::vector<std::pair<SortColumn, muxc::FontIcon>> m_sortArrows;
    std::unordered_map<std::wstring, FileType> m_types;

    SelectionRectangle m_rectangle;

    // The charts section.
    Chart m_chart = Chart::Treemap;
    // The nodes of the parts of the chart, in the tree of the current folder.
    std::vector<Node*> m_chartNodes;
    // Counted when a chart needs them.
    std::optional<ChartStats> m_chartStats;
    wf::Size m_chartSize{};
    ULONGLONG m_chartOpened = 0;

    // While items are being deleted.
    std::shared_ptr<DeleteJob> m_deleteJob;
    int m_modalDepth = 0;
};

constexpr UINT_PTR kTimerProgress = 1;
constexpr UINT_PTR kTimerMarquee = 2;
constexpr UINT_PTR kTimerReading = 3;
constexpr UINT_PTR kTimerQuery = 4;
constexpr UINT_PTR kTimerFolderSizes = 5;
constexpr UINT_PTR kTimerListing = 6;
constexpr UINT_PTR kTimerFilter = 7;
constexpr UINT_PTR kTimerChart = 8;

// Closes the window before the File Explorer window whose thread it runs on.
LRESULT CALLBACK ExplorerSubclassProc(HWND hwnd,
                                      UINT msg,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      UINT_PTR id,
                                      DWORD_PTR mainWnd) {
    if (msg == WM_DESTROY) {
        RemoveWindowSubclass(hwnd, ExplorerSubclassProc, id);
        g_explorerWindowsClosing++;
        if (IsWindow((HWND)mainWnd))
            DestroyWindow((HWND)mainWnd);
        LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
        g_explorerWindowsClosing--;
        return result;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

bool MainWindow::Initialize() {
    m_explorerFolder = GetExplorerFolder(m_explorerWnd);

    SHSTOCKICONINFO iconInfo{};
    iconInfo.cbSize = sizeof(iconInfo);
    if (SUCCEEDED(
            SHGetStockIconInfo(SIID_DRIVEFIXED, SHGSI_ICON, &iconInfo))) {
        m_icon = iconInfo.hIcon;
        SendMessageW(m_hwnd, WM_SETICON, ICON_BIG, (LPARAM)m_icon);
    }
    if (SUCCEEDED(SHGetStockIconInfo(
            SIID_DRIVEFIXED, SHGSI_ICON | SHGSI_SMALLICON, &iconInfo))) {
        m_smallIcon = iconInfo.hIcon;
        SendMessageW(m_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)m_smallIcon);
    }

    // No XAML system backdrop: setting one on the island crashes the WinUI
    // version File Explorer ships with.
    std::wstring error;
    try {
        m_source = muxh::DesktopWindowXamlSource();
        m_source.Initialize(
            winrt::Microsoft::UI::WindowId{reinterpret_cast<uint64_t>(m_hwnd)});
        BuildContent();
        m_source.Content(m_root);
        RECT client;
        GetClientRect(m_hwnd, &client);
        m_source.SiteBridge().MoveAndResize(
            {0, 0, (int32_t)client.right, (int32_t)client.bottom});
        m_source.SiteBridge().Show();
    } catch (winrt::hresult_error const& e) {
        WCHAR code[16];
        wsprintfW(code, L"%08X: ", (DWORD)e.code().value);
        error = code + std::wstring(e.message());
    } catch (...) {
        error = L"Unknown error";
    }
    if (!error.empty()) {
        Wh_Log(L"Creating the content failed: %s", error.c_str());
        // With an owner, so that it's closed first when the mod is unloaded.
        m_modalDepth++;
        MessageBoxW(
            m_hwnd,
            (L"Storage Explorer couldn't be opened.\n\n" + error).c_str(),
            kWindowTitle, MB_ICONERROR | MB_SETFOREGROUND);
        m_modalDepth--;
        return false;
    }

    if (m_explorerWnd && !SetWindowSubclass(m_explorerWnd, ExplorerSubclassProc,
                                            0, (DWORD_PTR)m_hwnd))
        m_explorerWnd = nullptr;

    ShowWelcome();
    SetSection(m_section);
    ShowWindow(m_hwnd, SW_SHOWNORMAL);
    SetForegroundWindow(m_hwnd);
    return true;
}

void MainWindow::CloseXaml() {
    if (m_scan)
        m_scan->Cancel();
    m_scan = nullptr;
    if (m_reading)
        m_reading->Cancel();
    m_reading = nullptr;
    if (m_listing)
        m_listing->scan->Cancel();
    m_listing.reset();
    if (m_counting)
        m_counting->Cancel();
    m_counting = nullptr;
    CancelQuery();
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
            Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult().value);
        }
        m_source = nullptr;
    }
}

LRESULT MainWindow::HandleMessage(HWND hwnd,
                                      UINT msg,
                                      WPARAM wParam,
                                      LPARAM lParam) {
    switch (msg) {
        case kMsgInitialize:
            if (g_unloading || !Initialize())
                DestroyWindow(hwnd);
            return 0;

        case kMsgScanDone:
            if (m_reading && m_reading->id == (UINT)wParam)
                OnReadingDone();
            else if (m_counting && m_counting->id == (UINT)wParam)
                OnCountingDone();
            else if (m_listing && m_listing->scan->id == (UINT)wParam)
                OnListed();
            else
                OnScanDone((UINT)wParam);
            return 0;

        case kMsgQueryDone:
            OnQueryDone((UINT)wParam);
            return 0;

        case kMsgBrowse:
            if ((Section)wParam == Section::Search)
                BrowseForLocation();
            else
                BrowseForScan();
            return 0;

        case kMsgShowSection: {
            std::unique_ptr<std::wstring> folder((std::wstring*)lParam);
            // Not while the content is still being created.
            if (!m_source || !m_root) {
                m_section = (Section)wParam;
                return 0;
            }
            if (!folder->empty() && *folder != m_explorerFolder) {
                m_explorerFolder = *folder;
                m_searchHome = false;
                RebuildFolders();
            }
            SetSection((Section)wParam);
            return 0;
        }

        case kMsgDeleteDone:
            OnDeleteDone();
            return 0;

        case kMsgDrivesLoaded:
            RebuildDrives();
            return 0;

        case kMsgFoldersListed:
            OnFoldersListed();
            return 0;

        case kMsgLocationChecked: {
            std::unique_ptr<std::wstring> path((std::wstring*)lParam);
            OnLocationChecked((UINT)wParam, *path);
            return 0;
        }

        case kMsgFolderSelected:
            UncoverSelectedFolder();
            UpdatePinnedFolder();
            return 0;

        case WM_TIMER:
            if (wParam == kTimerProgress) {
                if (m_scan)
                    UpdateProgress(L"", *m_scan);
                return 0;
            }
            if (wParam == kTimerMarquee) {
                m_rectangle.Update();
                m_searchRectangle.Update();
                return 0;
            }
            if (wParam == kTimerReading) {
                if (!m_reading)
                    return 0;
                // Not for a folder which is read in a moment.
                if (!m_readingShown) {
                    m_readingShown = true;
                    UpdateSearchPage();
                }
                UpdateProgress(L"Search", *m_reading);
                return 0;
            }
            if (wParam == kTimerListing) {
                // A slow drive.
                KillTimer(hwnd, kTimerListing);
                if (m_listing) {
                    Find<muxc::Button>(L"ScanCancel").IsEnabled(true);
                    BeginProgress(L"",
                                  L"Opening " + NodePath(m_listing->place.folder),
                                  *m_listing->scan);
                    ShowPage(L"ScanPage");
                }
                return 0;
            }
            if (wParam == kTimerQuery) {
                StartQuery();
                return 0;
            }
            if (wParam == kTimerFilter) {
                RebuildRows();
                return 0;
            }
            if (wParam == kTimerChart) {
                DrawChart();
                return 0;
            }
            if (wParam == kTimerFolderSizes) {
                if (!m_scan && !m_reading && !m_counting)
                    KillTimer(hwnd, kTimerFolderSizes);
                UpdateFolderSizes();
                return 0;
            }
            break;

        case WM_SIZE:
            if (m_source && wParam != SIZE_MINIMIZED)
                m_source.SiteBridge().MoveAndResize(
                    {0, 0, LOWORD(lParam), HIWORD(lParam)});
            break;

        case WM_GETMINMAXINFO: {
            UINT dpi = GetDpiForWindow(hwnd);
            auto* info = (MINMAXINFO*)lParam;
            info->ptMinTrackSize.x = MulDiv(1040, dpi, 96);
            info->ptMinTrackSize.y = MulDiv(520, dpi, 96);
            // Not larger than a small screen.
            MONITORINFO monitor{};
            monitor.cbSize = sizeof(monitor);
            if (GetMonitorInfoW(
                    MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST),
                    &monitor)) {
                RECT const& work = monitor.rcWork;
                info->ptMinTrackSize.x =
                    std::min(info->ptMinTrackSize.x, work.right - work.left);
                info->ptMinTrackSize.y =
                    std::min(info->ptMinTrackSize.y, work.bottom - work.top);
            }
            return 0;
        }

        case WM_DPICHANGED: {
            auto* rect = (RECT*)lParam;
            SetWindowPos(hwnd, nullptr, rect->left, rect->top,
                         rect->right - rect->left, rect->bottom - rect->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }

        case WM_SETFOCUS:
            if (HWND child = GetWindow(hwnd, GW_CHILD))
                SetFocus(child);
            return 0;

        case WM_SETTINGCHANGE:
            if (m_root && lParam &&
                wcscmp((PCWSTR)lParam, L"ImmersiveColorSet") == 0)
                ApplyTheme();
            break;

        case WM_ERASEBKGND:
            return 1;

        case WM_CLOSE:
            if (m_deleteJob && !g_unloading) {
                ShowInfo(muxc::InfoBarSeverity::Informational,
                         L"Still deleting",
                         L"The window can be closed when it's done.");
                return 0;
            }
            DestroyWindow(hwnd);
            return 0;

        case kMsgForceClose:
            // A folder dialog or an error message runs a message loop on this
            // thread, so it's closed first. This message is posted until the window is gone.
            if (m_modalDepth > 0) {
                if (HWND popup = GetWindow(hwnd, GW_ENABLEDPOPUP))
                    PostMessageW(popup, WM_CLOSE, 0, 0);
                return 0;
            }
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            KillTimer(hwnd, kTimerProgress);
            KillTimer(hwnd, kTimerMarquee);
            KillTimer(hwnd, kTimerReading);
            KillTimer(hwnd, kTimerQuery);
            KillTimer(hwnd, kTimerFolderSizes);
            KillTimer(hwnd, kTimerListing);
            KillTimer(hwnd, kTimerFilter);
            KillTimer(hwnd, kTimerChart);
            CloseXaml();
            if (m_explorerWnd)
                RemoveWindowSubclass(m_explorerWnd, ExplorerSubclassProc, 0);
            if (m_icon)
                DestroyIcon(m_icon);
            if (m_smallIcon)
                DestroyIcon(m_smallIcon);
            return 0;

        case WM_NCDESTROY:
            g_window = nullptr;
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void MainWindow::BuildContent() {
    m_root = mux::Markup::XamlReader::Load(ContentXaml()).as<muxc::Grid>();
    m_list = Find<muxc::ListView>(L"List");
    LoadAppSettings();
    BuildHeader();
    BuildSearchPage();
    BuildFolderTree();
    BuildViewButtons();
    BuildCharts();
    BuildSettingsPage();
    ApplyTheme();

    auto tabs = Find<muxc::TabView>(L"Tabs");
    tabs.SelectedIndex((int)m_section);
    tabs.SelectionChanged([this](wf::IInspectable const& sender, auto&&) {
        int index = sender.as<muxc::TabView>().SelectedIndex();
        if (index >= 0 && index != (int)m_section)
            SetSection((Section)index);
    });
    Find<muxc::Grid>(L"Main").SizeChanged(
        [this](auto&&, auto&&) { UpdateNarrow(); });
    Find<muxc::Primitives::ToggleButton>(L"SettingsButton")
        .Click([this](auto&&, auto&&) {
            SetSection(m_section == Section::Settings ? m_lastSection
                                                      : Section::Settings);
        });
    Find<muxc::Button>(L"SettingsBack").Click([this](auto&&, auto&&) {
        SetSection(m_lastSection);
    });

    // Otherwise its margin takes up space while it's closed.
    auto info = Find<muxc::InfoBar>(L"Info");
    info.RegisterPropertyChangedCallback(
        muxc::InfoBar::IsOpenProperty(),
        [](mux::DependencyObject const& sender, auto&&) {
            auto info = sender.as<muxc::InfoBar>();
            info.Visibility(info.IsOpen() ? mux::Visibility::Visible
                                          : mux::Visibility::Collapsed);
        });

    auto onClick = [this](PCWSTR name, void (MainWindow::*method)()) {
        Find<muxc::Button>(name).Click(
            [this, method](auto&&, auto&&) { (this->*method)(); });
    };
    onClick(L"ScanCancel", &MainWindow::CancelScan);
    onClick(L"HomeButton", &MainWindow::ShowWelcome);
    onClick(L"BackButton", &MainWindow::GoBack);
    onClick(L"ForwardButton", &MainWindow::GoForward);
    onClick(L"UpButton", &MainWindow::NavigateUp);
    onClick(L"RefreshButton", &MainWindow::Refresh);
    Find<muxc::Button>(L"AnalyzeButton").Click([this](auto&&, auto&&) {
        if (m_current)
            OpenInStorage(NodePath(m_current), true);
    });
    onClick(L"SearchScanCancel", &MainWindow::CancelReading);
    onClick(L"SearchHomeButton", &MainWindow::ShowSearchHome);
    onClick(L"SearchBackButton", &MainWindow::SearchBack);
    onClick(L"SearchForwardButton", &MainWindow::SearchForward);
    onClick(L"SearchUpButton", &MainWindow::SearchUp);
    onClick(L"SearchRefreshButton", &MainWindow::Reread);
    Find<muxc::Button>(L"DeleteButton").Click([this](auto&&, auto&&) {
        AskToDeleteSelected(false);
    });
    Find<muxc::Button>(L"ShowButton").Click([this](auto&&, auto&&) {
        auto nodes = SelectedNodes();
        if (nodes.size() == 1)
            ShowInFileExplorer(NodePath(nodes[0]));
    });

    Find<muxc::RadioButton>(L"LargestMode").Checked([this](auto&&, auto&&) {
        m_largest = true;
        RebuildRows();
    });
    Find<muxc::RadioButton>(L"FolderMode").Checked([this](auto&&, auto&&) {
        m_largest = false;
        RebuildRows();
    });
    Find<muxc::TextBox>(L"Filter").TextChanged(
        [this](wf::IInspectable const& sender, auto&&) {
            std::wstring filter(sender.as<muxc::TextBox>().Text());
            if (filter != m_filter) {
                m_filter = std::move(filter);
                // Looking through all of the subfolders can take a moment.
                if (m_largest)
                    SetTimer(m_hwnd, kTimerFilter, 150, nullptr);
                else
                    RebuildRows();
            }
        });
    Find<muxc::BreadcrumbBar>(L"Breadcrumb")
        .ItemClicked(
            [this](auto&&,
                   muxc::BreadcrumbBarItemClickedEventArgs const& args) {
                size_t index = (size_t)args.Index();
                size_t parents = m_parentCrumbs.size();
                if (index < parents) {
                    // Copies, as they change with the folder.
                    std::wstring path = m_parentCrumbs[index];
                    std::wstring next = index + 1 < parents
                                            ? m_parentCrumbs[index + 1]
                                            : NodePath(m_crumbs[0]);
                    if (!m_scan && !m_dialog)
                        Browse(path, next);
                } else if (index + 1 < parents + m_crumbs.size()) {
                    Navigate(m_crumbs[index - parents],
                             m_crumbs[index - parents + 1]);
                }
            });

    // Like in File Explorer: a click next to the folders, or on the last one,
    // makes it a text box.
    Find<muxc::Border>(L"AddressBar")
        .Tapped([this](auto&&, muxi::TappedRoutedEventArgs const& args) {
            if (!FindAncestor<muxc::Button>(args.OriginalSource())) {
                args.Handled(true);
                EditAddress();
            }
        });
    auto address = Find<muxc::TextBox>(L"AddressBox");
    address.LostFocus([this](auto&&, auto&&) {
        // Not for its context menu.
        auto popups = muxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(
            m_root.XamlRoot());
        if (!popups.Size())
            CloseAddress();
    });
    address.PreviewKeyDown(
        [this](auto&&, muxi::KeyRoutedEventArgs const& args) {
            if (args.Key() == VirtualKey::Enter) {
                args.Handled(true);
                SubmitAddress();
            } else if (args.Key() == VirtualKey::Escape) {
                args.Handled(true);
                // Also closes it, as it loses the focus.
                m_list.Focus(mux::FocusState::Programmatic);
                CloseAddress();
            }
        });

    m_list.ContainerContentChanging(
        [this](auto&&, muxc::ContainerContentChangingEventArgs const& args) {
            FillRow(args);
        });
    m_list.SelectionChanged([this](auto&&, auto&&) {
        if (!m_rectangle.Selecting())
            UpdateStatus();
    });
    m_rectangle.Attach(
        m_hwnd, m_list, Find<muxc::Grid>(L"ListHost"),
        Find<muxc::Border>(L"Marquee"),
        [this]() { return m_current && !m_scan; },
        [this]() { UpdateStatus(); });
    m_list.DoubleTapped(
        [this](auto&&, muxi::DoubleTappedRoutedEventArgs const& args) {
            auto item = FindAncestor<muxc::ListViewItem>(args.OriginalSource());
            int index = item ? m_list.IndexFromContainer(item) : -1;
            if (index >= 0 && index < (int)m_rows.size()) {
                args.Handled(true);
                OpenNode(m_rows[index]);
            }
        });
    m_list.ContextRequested(
        [this](auto&&, muxi::ContextRequestedEventArgs const& args) {
            ShowContextMenu(args);
        });
    m_list.PreviewKeyDown([this](auto&&, muxi::KeyRoutedEventArgs const& args) {
        OnListKey(args);
    });

    // Before the list or the filter handles the arrow keys.
    m_root.PreviewKeyDown([this](auto&&, muxi::KeyRoutedEventArgs const& args) {
        if (m_section == Section::Settings)
            return;
        bool search = m_section == Section::Search;
        bool back = args.Key() == VirtualKey::Left;
        if ((!back && args.Key() != VirtualKey::Right) ||
            GetKeyState(VK_MENU) >= 0 || GetKeyState(VK_CONTROL) < 0 ||
            GetKeyState(VK_SHIFT) < 0 || m_rectangle.Active() ||
            m_searchRectangle.Active() || (!search && (!m_current || m_scan)))
            return;
        args.Handled(true);
        if (search)
            SearchInHistory(back);
        else if (back)
            GoBack();
        else
            GoForward();
    });
    m_root.KeyDown([this](auto&&, muxi::KeyRoutedEventArgs const& args) {
        if (m_section == Section::Settings)
            return;
        bool address = (args.Key() == VirtualKey::L &&
                        GetKeyState(VK_CONTROL) < 0) ||
                       (args.Key() == VirtualKey::D && GetKeyState(VK_MENU) < 0);
        if (m_section == Section::Search) {
            if (address) {
                args.Handled(true);
                Find<muxc::TextBox>(L"LocationBox")
                    .Focus(mux::FocusState::Keyboard);
            } else if (args.Key() == VirtualKey::F5) {
                args.Handled(true);
                Reread();
            } else if (args.Key() == VirtualKey::F &&
                       GetKeyState(VK_CONTROL) < 0) {
                args.Handled(true);
                auto box = Find<muxc::TextBox>(L"SearchBox");
                box.Focus(mux::FocusState::Programmatic);
                box.SelectAll();
            }
            return;
        }
        if (!m_current || m_scan)
            return;
        if (address || args.Key() == VirtualKey::F4) {
            args.Handled(true);
            EditAddress();
        } else if (args.Key() == VirtualKey::F5) {
            args.Handled(true);
            Refresh();
        } else if (m_section == Section::Charts) {
            // The list handles these itself. A text box needs them for its text.
            if ((args.Key() == VirtualKey::Back ||
                 (args.Key() == VirtualKey::Up && GetKeyState(VK_MENU) < 0)) &&
                !args.OriginalSource().try_as<muxc::TextBox>()) {
                args.Handled(true);
                NavigateUp();
            }
        } else if (args.Key() == VirtualKey::F && GetKeyState(VK_CONTROL) < 0) {
            args.Handled(true);
            Find<muxc::TextBox>(L"Filter").Focus(mux::FocusState::Programmatic);
        }
    });
    // Also when a row has handled the event already.
    for (PCWSTR page : {L"SearchPage", L"ResultsPage"}) {
        Find<muxc::Grid>(page).AddHandler(
            mux::UIElement::PointerPressedEvent(),
            winrt::box_value(muxi::PointerEventHandler(
                [this](auto&&, muxi::PointerRoutedEventArgs const& args) {
                    auto properties =
                        args.GetCurrentPoint(m_root).Properties();
                    bool back = properties.IsXButton1Pressed();
                    if (!back && !properties.IsXButton2Pressed())
                        return;
                    args.Handled(true);
                    if (m_section == Section::Search)
                        SearchInHistory(back);
                    else if (back)
                        GoBack();
                    else
                        GoForward();
                })),
            true);
    }

    // The credit line. An inline Hyperlink crashes File Explorer's XAML when
    // clicked, so the link is a button.
    auto credit = Find<muxc::StackPanel>(L"Credit").Children();
    muxc::TextBlock text;
    text.Style(
        m_root.Resources().Lookup(BoxString(L"Secondary")).as<mux::Style>());
    text.VerticalAlignment(mux::VerticalAlignment::Center);
    auto addRun = [&text](PCWSTR runText) {
        muxd::Run run;
        run.Text(runText);
        text.Inlines().Append(run);
        return run;
    };
    addRun(L"v" WH_MOD_VERSION L" | ");
    addRun(L"Created with ");
    addRun(L"\u2665").Foreground(muxm::SolidColorBrush(
        winrt::Windows::UI::Color{255, 0xF0, 0x4A, 0x5E}));
    addRun(L" by");
    credit.Append(text);
    muxc::HyperlinkButton link;
    link.Content(BoxString(L"DanRotaru"));
    link.FontSize(12);
    link.Padding({0, 0, 0, 0});
    link.Margin({4, 0, 0, 0});
    link.MinHeight(0);
    muxc::ToolTipService::SetToolTip(link, BoxString(L"Author's page"));
    link.Click([](auto&&, auto&&) {
        OpenUrl(L"https://dan13.me/?utm_source=storage-explorer");
    });
    credit.Append(link);
    Find<muxc::Button>(L"DonateButton").Click([](auto&&, auto&&) {
        OpenUrl(L"https://buymeacoffee.com/widget/page/danrotaru");
    });
}

void MainWindow::BuildHeader() {
    auto header = Find<muxc::Grid>(L"Header");
    auto style = m_root.Resources()
                     .Lookup(BoxString(L"ColumnHeader"))
                     .as<mux::Style>();
    auto add = [&](int column, PCWSTR title, SortColumn sort, bool right) {
        muxc::TextBlock text;
        text.Text(title);
        auto arrow = MakeGlyph(L"\uE70D", 8);
        arrow.VerticalAlignment(mux::VerticalAlignment::Center);
        muxc::StackPanel content;
        content.Orientation(muxc::Orientation::Horizontal);
        content.Spacing(6);
        // The arrow of a right-aligned column is on its left, so that the
        // title stays above the numbers.
        if (right)
            content.Children().Append(arrow);
        content.Children().Append(text);
        if (!right)
            content.Children().Append(arrow);

        muxc::Button button;
        button.Style(style);
        button.Content(content);
        button.HorizontalContentAlignment(
            right ? mux::HorizontalAlignment::Right
                  : mux::HorizontalAlignment::Left);
        mux::Automation::AutomationProperties::SetName(
            button, std::wstring(L"Sort by ") + title);
        button.Click([this, sort](auto&&, auto&&) {
            SortBy(sort);
        });
        muxc::Grid::SetColumn(button, column);
        header.Children().Append(button);
        m_sortArrows.push_back({sort, arrow});
    };
    add(1, L"Name", SortColumn::Name, false);
    add(3, L"On disk", SortColumn::Allocated, true);
    add(4, L"Size", SortColumn::Size, true);
    add(5, L"Items", SortColumn::Items, true);
    add(6, L"Type", SortColumn::Type, false);
    add(7, L"Modified", SortColumn::Modified, false);

    muxc::TextBlock usage;
    usage.Style(
        m_root.Resources().Lookup(BoxString(L"Secondary")).as<mux::Style>());
    usage.Text(L"Share of folder");
    usage.VerticalAlignment(mux::VerticalAlignment::Center);
    muxc::Grid::SetColumn(usage, 2);
    header.Children().Append(usage);
}

void MainWindow::ApplyTheme() {
    BOOL dark = m_theme ? m_theme == 2 : IsDarkMode();
    DwmSetWindowAttribute(m_hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark,
                          sizeof(dark));
    // SolidBackgroundFillColorBase of the dark and light themes.
    COLORREF caption = dark ? RGB(0x20, 0x20, 0x20) : RGB(0xF3, 0xF3, 0xF3);
    DwmSetWindowAttribute(m_hwnd, 35 /* DWMWA_CAPTION_COLOR */, &caption,
                          sizeof(caption));
    auto theme = dark ? mux::ElementTheme::Dark : mux::ElementTheme::Light;
    m_root.RequestedTheme(theme);
    if (m_dialog)
        m_dialog.RequestedTheme(theme);
    // Its colors depend on the theme.
    DrawChart();
}

void MainWindow::LoadAppSettings() {
    m_settings.openLastTab = Wh_GetIntValue(L"openLastTab", 0) != 0;
    m_settings.compact = Wh_GetIntValue(L"compact", 0) != 0;
    m_settings.showHidden = Wh_GetIntValue(L"showHidden", 1) != 0;
    m_settings.maxShownHits = std::clamp(
        Wh_GetIntValue(L"maxResults", 20000), kMinShownHits, kMaxShownHits);
    WCHAR skipped[2048] = L"";
    Wh_GetStringValue(L"skippedFolders", skipped, ARRAYSIZE(skipped));
    m_settings.skippedFolders = skipped;
    m_settings.analyzeDrives = Wh_GetIntValue(L"analyzeDrives", 0) != 0;
    m_settings.countExpanded = Wh_GetIntValue(L"countExpanded", 0) != 0;
    m_settings.confirmDelete = Wh_GetIntValue(L"confirmDelete", 1) != 0;
}

void MainWindow::BuildSettingsPage() {
    auto density = Find<muxc::ComboBox>(L"DensityBox");
    density.SelectedIndex(m_settings.compact);
    density.SelectionChanged([this](wf::IInspectable const& sender, auto&&) {
        SetCompact(sender.as<muxc::ComboBox>().SelectedIndex() == 1);
    });

    auto openWith = Find<muxc::ComboBox>(L"OpenWithBox");
    openWith.SelectedIndex(m_settings.openLastTab);
    openWith.SelectionChanged([this](wf::IInspectable const& sender, auto&&) {
        m_settings.openLastTab =
            sender.as<muxc::ComboBox>().SelectedIndex() == 1;
        Wh_SetIntValue(L"openLastTab", m_settings.openLastTab);
    });

    auto addSwitch = [this](PCWSTR name, PCWSTR value, bool on,
                            std::function<void(bool)> changed) {
        auto toggle = Find<muxc::ToggleSwitch>(name);
        toggle.IsOn(on);
        toggle.Toggled([value, changed](wf::IInspectable const& sender,
                                        auto&&) {
            bool on = sender.as<muxc::ToggleSwitch>().IsOn();
            Wh_SetIntValue(value, on);
            changed(on);
        });
    };
    addSwitch(L"HiddenSwitch", L"showHidden", m_settings.showHidden,
              [this](bool on) { ShowHidden(on); });
    addSwitch(L"AnalyzeSwitch", L"analyzeDrives", m_settings.analyzeDrives,
              [this](bool on) { m_settings.analyzeDrives = on; });
    addSwitch(L"CountSwitch", L"countExpanded", m_settings.countExpanded,
              [this](bool on) { CountExpanded(on); });
    addSwitch(L"ConfirmSwitch", L"confirmDelete", m_settings.confirmDelete,
              [this](bool on) { m_settings.confirmDelete = on; });

    auto maxHits = Find<muxc::NumberBox>(L"MaxHitsBox");
    maxHits.Minimum(kMinShownHits);
    maxHits.Maximum(kMaxShownHits);
    maxHits.Value((double)m_settings.maxShownHits);
    maxHits.ValueChanged([this](muxc::NumberBox const& box, auto&&) {
        double value = box.Value();
        // Empty, or not a number.
        if (std::isnan(value)) {
            box.Value((double)m_settings.maxShownHits);
            return;
        }
        size_t count =
            (size_t)std::clamp((int)value, kMinShownHits, kMaxShownHits);
        if (count == m_settings.maxShownHits)
            return;
        m_settings.maxShownHits = count;
        Wh_SetIntValue(L"maxResults", (int)count);
        StartQuery();
    });

    auto skip = Find<muxc::TextBox>(L"SkipBox");
    skip.MaxLength(2000);
    skip.Text(m_settings.skippedFolders);
    skip.TextChanged([this](wf::IInspectable const& sender, auto&&) {
        std::wstring text(sender.as<muxc::TextBox>().Text());
        if (text == m_settings.skippedFolders)
            return;
        m_settings.skippedFolders = std::move(text);
        Wh_SetStringValue(L"skippedFolders", m_settings.skippedFolders.c_str());
        SetTimer(m_hwnd, kTimerQuery, 300, nullptr);
    });

    m_theme = std::clamp(Wh_GetIntValue(L"theme", 0), 0, 2);
    auto themes = Find<muxc::ComboBox>(L"ThemeBox");
    themes.SelectedIndex(m_theme);
    themes.SelectionChanged([this](wf::IInspectable const& sender, auto&&) {
        int theme = sender.as<muxc::ComboBox>().SelectedIndex();
        if (theme < 0 || theme == m_theme)
            return;
        m_theme = theme;
        Wh_SetIntValue(L"theme", theme);
        ApplyTheme();
    });
}

void MainWindow::ShowHidden(bool show) {
    m_settings.showHidden = show;
    RebuildRows();
    StartQuery();
    SyncFolderRows();
}

// Counts the folders which are expanded already, or stops counting.
void MainWindow::CountExpanded(bool count) {
    m_settings.countExpanded = count;
    if (count) {
        for (auto const& drive : m_folderRoots) {
            if (drive->expanded)
                CountExpandedFolder(*drive);
        }
    } else {
        m_countingQueue.clear();
        if (m_counting) {
            m_counting->Cancel();
            m_counting = nullptr;
            m_deletedPaths.clear();
        }
    }
    UpdateFolderSizes();
}

void MainWindow::ShowPage(std::wstring_view name) {
    m_storagePage = name;
    UpdatePages();
}

void MainWindow::UpdatePages() {
    std::wstring_view shown =
        m_section == Section::Search     ? L"SearchPage"
        : m_section == Section::Settings ? L"SettingsPage"
                                         : std::wstring_view(m_storagePage);
    for (PCWSTR page : {L"SearchPage", L"WelcomePage", L"ScanPage",
                        L"ResultsPage", L"SettingsPage"}) {
        Find<mux::FrameworkElement>(page).Visibility(
            page == shown ? mux::Visibility::Visible
                          : mux::Visibility::Collapsed);
    }
    UpdateChartControls();
}

void MainWindow::UpdateTitle() {
    SetWindowTextW(m_hwnd, InStorage() ? m_storageTitle.c_str() : kWindowTitle);
}

////////////////////////////////////////////////////////////////////////////////
// The welcome page.

void MainWindow::ShowWelcome() {
    if (m_deleteJob)
        return;
    ClearResults();
    m_back.clear();
    m_forward.clear();
    m_storageTitle = kWindowTitle;
    UpdateTitle();
    Find<muxc::InfoBar>(L"Info").IsOpen(false);
    RebuildFolders();
    RequestDrives();
    ShowPage(L"WelcomePage");
    if (InStorage()) {
        m_revealPath.clear();
        SelectFolder(nullptr);
    }
}

// The rows point to nodes of the tree, which may be dropped.
void MainWindow::ClearResults() {
    StopListing();
    m_rectangle.End();
    m_current = nullptr;
    ResetChart();
    m_rows.clear();
    m_crumbs.clear();
    m_list.ItemsSource(nullptr);
    m_tree = nullptr;
}

void MainWindow::RequestDrives() {
    auto list = std::make_shared<DriveList>();
    m_driveList = list;
    RunOnWorkerThread([list, hwnd = m_hwnd]() { LoadDrives(*list, hwnd); },
                      true);
}

static PCWSTR DriveGlyph(UINT type) {
    return type == DRIVE_REMOVABLE ? L"\uE88E"
           : type == DRIVE_REMOTE  ? L"\uE8CE"
           : type == DRIVE_CDROM   ? L"\uE958"
                                   : L"\uEDA2";
}

void MainWindow::RebuildDrives() {
    if (!m_driveList || !m_root)
        return;
    {
        std::lock_guard<std::mutex> lock(m_driveList->mutex);
        // From an earlier request, whose list was replaced by a new one.
        if (m_driveList->drives.empty())
            return;
        m_drives = m_driveList->drives;
    }
    RebuildFolderRoots();
    // It wasn't known yet how much there is to read.
    if (m_reading)
        UpdateReadingTitle();

    auto describe = [](uint64_t free, uint64_t total) {
        return FormatSize(free) + L" free of " + FormatSize(total);
    };
    uint64_t free = 0, total = 0;
    for (auto const& drive : m_drives) {
        if (drive.IsLocal()) {
            free += drive.free;
            total += drive.total;
        }
    }
    for (bool search : {false, true}) {
        auto grid = Find<muxc::Grid>(search ? L"SearchDrives" : L"Drives");
        grid.Children().Clear();
        grid.RowDefinitions().Clear();
        if (total) {
            auto card =
                MakeCard(L"\uE977", L"All drives", describe(free, total),
                         (double)(total - free) / total);
            card.Click([this, search](auto&&, auto&&) {
                if (search)
                    ChooseLocation(L"*");
                else
                    ScanAllDrives();
            });
            AddCard(grid, card);
        }
        for (auto const& drive : m_drives) {
            double usage = drive.total ? (double)(drive.total - drive.free) /
                                             drive.total
                                       : 0;
            auto card = MakeCard(DriveGlyph(drive.type), drive.name,
                                 describe(drive.free, drive.total), usage);
            card.Click([this, search, path = drive.root](auto&&, auto&&) {
                if (search)
                    ChooseLocation(path);
                else
                    OpenInStorage(path);
            });
            AddCard(grid, card);
        }
    }
}

void MainWindow::RebuildFolders() {
    for (bool search : {false, true}) {
        auto grid = Find<muxc::Grid>(search ? L"SearchFolders" : L"Folders");
        grid.Children().Clear();
        grid.RowDefinitions().Clear();
        auto add = [&](PCWSTR glyph, PCWSTR title, std::wstring const& path) {
            if (path.empty())
                return;
            auto card = MakeCard(glyph, title, path, -1);
            card.Click([this, search, path](auto&&, auto&&) {
                if (search)
                    ChooseLocation(path);
                else
                    ScanPath(path);
            });
            AddCard(grid, card);
        };
        add(L"\uE838", L"Current folder", m_explorerFolder);
        add(L"\uE77B", L"Your user folder", KnownFolderPath(FOLDERID_Profile));
        add(L"\uE896", L"Downloads", KnownFolderPath(FOLDERID_Downloads));

        auto browse = MakeCard(
            L"\uE8DA", L"Choose a folder\u2026",
            search ? L"Search in any other folder" : L"Analyze any other folder",
            -1);
        // Later, as this window may be closed while the dialog is open, which
        // mustn't happen inside of an event of its content.
        browse.Click([this, search](auto&&, auto&&) {
            PostMessageW(
                m_hwnd, kMsgBrowse,
                (WPARAM)(search ? Section::Search : Section::Storage), 0);
        });
        AddCard(grid, browse);
    }
}

void MainWindow::BrowseForScan() {
    if (m_modalDepth)
        return;
    m_modalDepth++;
    std::wstring path = BrowseForFolder(m_hwnd, L"Choose a folder to analyze");
    // The File Explorer window may have been closed meanwhile, and this window
    // with it.
    if (g_window != this)
        return;
    m_modalDepth--;
    if (!path.empty() && !g_unloading)
        ScanPath(path);
}

// The usage is from 0 to 1, or negative for a card without a usage bar.
muxc::Button MainWindow::MakeCard(PCWSTR glyph,
                                      std::wstring const& title,
                                      std::wstring const& description,
                                      double usage) {
    muxc::Grid grid;
    grid.ColumnSpacing(16);
    for (auto unit : {mux::GridUnitType::Auto, mux::GridUnitType::Star,
                      mux::GridUnitType::Auto}) {
        muxc::ColumnDefinition column;
        column.Width({1, unit});
        grid.ColumnDefinitions().Append(column);
    }
    auto icon = MakeGlyph(glyph, 20);
    icon.VerticalAlignment(mux::VerticalAlignment::Center);
    grid.Children().Append(icon);

    muxc::StackPanel text;
    text.VerticalAlignment(mux::VerticalAlignment::Center);
    muxc::TextBlock titleText;
    titleText.Text(title);
    titleText.TextTrimming(mux::TextTrimming::CharacterEllipsis);
    text.Children().Append(titleText);
    if (usage >= 0) {
        muxc::ProgressBar bar;
        bar.Maximum(1);
        bar.Value(usage);
        // Red when the drive is nearly full, like in This PC.
        if (usage >= 0.9) {
            bar.Foreground(muxm::SolidColorBrush(
                winrt::Windows::UI::Color{255, 0xD1, 0x34, 0x38}));
        }
        bar.Margin({0, 8, 0, 6});
        text.Children().Append(bar);
    }
    muxc::TextBlock descriptionText;
    descriptionText.Style(
        m_root.Resources().Lookup(BoxString(L"Secondary")).as<mux::Style>());
    descriptionText.Text(description);
    text.Children().Append(descriptionText);
    muxc::Grid::SetColumn(text, 1);
    grid.Children().Append(text);

    auto chevron = MakeGlyph(L"\uE76C", 12);
    chevron.VerticalAlignment(mux::VerticalAlignment::Center);
    muxc::Grid::SetColumn(chevron, 2);
    grid.Children().Append(chevron);

    muxc::Button card;
    card.Content(grid);
    card.Padding({16, 12, 16, 12});
    card.MinHeight(68);
    card.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
    card.VerticalAlignment(mux::VerticalAlignment::Stretch);
    card.HorizontalContentAlignment(mux::HorizontalAlignment::Stretch);
    mux::Automation::AutomationProperties::SetName(
        card, title + L", " + description);
    return card;
}

void MainWindow::AddCard(muxc::Grid const& grid, muxc::Button const& card) {
    int index = (int)grid.Children().Size();
    if (index % 2 == 0) {
        muxc::RowDefinition row;
        row.Height({1, mux::GridUnitType::Auto});
        grid.RowDefinitions().Append(row);
    }
    muxc::Grid::SetRow(card, index / 2);
    muxc::Grid::SetColumn(card, index % 2);
    grid.Children().Append(card);
}

////////////////////////////////////////////////////////////////////////////////
// Scanning.

void MainWindow::ScanPath(std::wstring const& path) {
    if (m_scan || m_deleteJob)
        return;
    ClearResults();
    // They are replaced by this scan.
    std::erase_if(m_trees, [&](std::shared_ptr<Tree> const& tree) {
        return IsSameOrInside(NodePath(tree->root), path);
    });

    uint64_t expected = 0;
    std::wstring title = path;
    for (auto const& drive : m_drives) {
        if (_wcsicmp(drive.root.c_str(), path.c_str()) == 0) {
            expected = drive.total - drive.free;
            title = drive.name;
        }
    }

    // The sizes for the folder tree may be counted in this folder already.
    std::shared_ptr<Scan> running;
    if (m_counting && IsSameOrInside(NodePath(m_counting->tree->root), path)) {
        if (TreeCovers(*m_counting->tree, path))
            running = m_counting;
        else
            m_counting->Cancel();
        m_counting = nullptr;
        m_deletedPaths.clear();
    }
    if (running) {
        m_tree = running->tree;
    } else {
        m_tree = std::make_shared<Tree>();
        m_tree->root = NewFolderNode(m_tree->NewArena(), path, nullptr);
    }
    m_current = m_tree->root;
    StartScan({m_current}, title, expected, false, running);
    StartCounting();
}

void MainWindow::ScanAllDrives() {
    if (m_scan || m_deleteJob)
        return;
    std::vector<std::wstring> roots;
    uint64_t expected = 0;
    for (auto const& drive : m_drives) {
        if (drive.IsLocal()) {
            roots.push_back(drive.root);
            expected += drive.total - drive.free;
        }
    }
    if (roots.empty())
        return;

    ClearResults();
    m_trees.clear();
    if (m_counting)
        m_counting->Cancel();
    m_counting = nullptr;
    m_deletedPaths.clear();
    m_countingQueue.clear();
    m_tree = std::make_shared<Tree>();
    auto folders = AddDriveNodes(*m_tree, roots);
    m_current = m_tree->root;
    StartScan(std::move(folders), L"all drives", expected, false);
}

// Makes a parent of all drives the root of the tree. Returns the drives.
std::vector<Node*> MainWindow::AddDriveNodes(
    Tree& tree,
    std::vector<std::wstring> const& roots) {
    Arena* arena = tree.NewArena();
    Node* parent = NewFolderNode(arena, L"All drives", nullptr);
    parent->flags |= kNodeAllDrives;
    parent->childCount = (uint32_t)roots.size();
    parent->children = (Node*)arena->Allocate(roots.size() * sizeof(Node));
    std::vector<Node*> drives;
    for (size_t i = 0; i < roots.size(); i++) {
        parent->children[i] = *NewFolderNode(arena, roots[i], parent);
        drives.push_back(&parent->children[i]);
    }
    tree.root = parent;
    return drives;
}

void MainWindow::StartScan(std::vector<Node*> folders,
                               std::wstring const& title,
                               uint64_t expected,
                               bool rescan,
                               std::shared_ptr<Scan> running) {
    m_rectangle.End();
    StopListing();
    if (running) {
        m_scan = running;
    } else {
        m_scan = std::make_shared<Scan>();
        m_scan->id = ++m_lastScanId;
        m_scan->notifyWnd = m_hwnd;
        m_scan->tree = m_tree;
    }
    m_scan->expected = expected;
    m_rescan = rescan;

    Find<muxc::Button>(L"ScanCancel").IsEnabled(true);
    BeginProgress(L"", L"Analyzing " + title, *m_scan);
    ShowPage(L"ScanPage");
    SetTimer(m_hwnd, kTimerProgress, 100, nullptr);
    SetTimer(m_hwnd, kTimerFolderSizes, 400, nullptr);
    if (!running)
        Scan::Start(m_scan, std::move(folders));
    SyncFolderTree();
}

// Only for a scan whose results aren't shown yet.
void MainWindow::StopScan() {
    m_scan->Cancel();
    m_scan = nullptr;
    KillTimer(m_hwnd, kTimerProgress);
    Find<muxc::ProgressRing>(L"ScanRing").IsActive(false);
    ClearResults();
}

// Keeps a complete tree, so that its folders can be opened without a scan. The
// trees which are a part of it aren't needed anymore, except for the current
// one.
static void AddTree(std::vector<std::shared_ptr<Tree>>& trees,
                    std::shared_ptr<Tree> const& tree,
                    std::shared_ptr<Tree> const& current) {
    std::erase_if(trees, [&](std::shared_ptr<Tree> const& other) {
        return other == tree ||
               (other != current && !(other->root->flags & kNodeAllDrives) &&
                TreeCovers(*tree, other->root->Name()));
    });
    trees.push_back(tree);
}

void MainWindow::KeepTree(std::shared_ptr<Tree> const& tree) {
    AddTree(m_trees, tree, m_tree);
}

// The page with the progress of a scan, which both sections have.
void MainWindow::BeginProgress(std::wstring const& prefix,
                               std::wstring const& title,
                               Scan& scan) {
    Find<muxc::TextBlock>((prefix + L"ScanTitle").c_str()).Text(title);
    Find<muxc::ProgressBar>((prefix + L"ScanBar").c_str())
        .IsIndeterminate(scan.expected == 0);
    Find<muxc::ProgressRing>((prefix + L"ScanRing").c_str()).IsActive(true);
    UpdateProgress(prefix, scan);
}

void MainWindow::UpdateProgress(std::wstring const& prefix, Scan& scan) {
    uint64_t allocated = scan.allocated;
    Find<muxc::TextBlock>((prefix + L"ScanTotals").c_str())
        .Text(FormatSize(allocated) + L" \u00B7 " +
              FormatCountOf(scan.files, L"file", L"files") + L" \u00B7 " +
              FormatCountOf(scan.folders, L"folder", L"folders") +
              L" \u00B7 " + FormatDuration(GetTickCount64() - scan.startTime));
    Find<muxc::TextBlock>((prefix + L"ScanPath").c_str())
        .Text(scan.CurrentPath());
    if (scan.expected) {
        Find<muxc::ProgressBar>((prefix + L"ScanBar").c_str())
            .Value(std::min(99.0, 100.0 * allocated / scan.expected));
    }
}

void MainWindow::CancelScan() {
    if (m_listing) {
        StopListing();
        SyncFolderTree();
        return;
    }
    if (!m_scan)
        return;
    if (m_rescan) {
        m_scan->Cancel();
        // The results are shown again when the threads no longer change them.
        Find<muxc::Button>(L"ScanCancel").IsEnabled(false);
        return;
    }
    StopScan();
    // Back to the folder from before, if the scan was started from one.
    while (!m_back.empty()) {
        Place place = FindPlace(m_back.back());
        m_back.pop_back();
        if (place.folder) {
            ShowPlace(place);
            return;
        }
    }
    ShowWelcome();
}

void MainWindow::OnScanDone(UINT id) {
    // The scan may have been canceled, or replaced by another one.
    if (!m_scan || m_scan->id != id)
        return;
    bool canceled = m_scan->canceled;
    m_tree->scanDuration = GetTickCount64() - m_scan->startTime;
    Wh_Log(L"Scanned %llu files and %llu folders in %llu ms",
           m_scan->files.load(), m_scan->folders.load(),
           m_tree->scanDuration);
    m_scan = nullptr;
    KillTimer(m_hwnd, kTimerProgress);
    Find<muxc::ProgressRing>(L"ScanRing").IsActive(false);

    if (!m_rescan) {
        ClearFilter();
        m_sortColumn = SortColumn::Allocated;
        m_sortDescending = true;
        m_largest = false;
        Find<muxc::RadioButton>(L"FolderMode").IsChecked(true);
    }
    KeepTree(m_tree);
    ShowPage(L"ResultsPage");
    Navigate(m_current);
    if (m_rescan)
        ListFoldersAgain(NodePath(m_current));
    UpdateFolderSizes();
    if (canceled) {
        ShowInfo(muxc::InfoBarSeverity::Warning, L"The scan was canceled",
                 L"The sizes are incomplete. Press F5 to scan this folder "
                 L"again.");
    }
}

void MainWindow::Refresh() {
    if (!m_current || m_scan || m_deleteJob || m_dialog)
        return;
    if (m_tree->listed) {
        auto selected = SelectedNodes();
        StartListing({m_tree, m_current},
                     selected.empty() ? L"" : NodePath(selected[0]), false);
        return;
    }
    // The folder may be gone by now.
    Node* gone = nullptr;
    Node* folder = m_current;
    while (folder->parent && !(folder->parent->flags & kNodeAllDrives) &&
           !PathMayExist(NodePath(folder))) {
        gone = folder;
        folder = folder->parent;
    }
    if (gone)
        RemoveNode(gone);
    m_current = folder;

    std::vector<Node*> folders;
    if (folder->flags & kNodeAllDrives) {
        for (uint32_t i = 0; i < folder->childCount; i++)
            folders.push_back(&folder->children[i]);
    } else {
        folders.push_back(folder);
    }
    uint64_t expected = folder->allocated;
    // The rows point to nodes which are about to be dropped.
    m_rows.clear();
    m_list.ItemsSource(nullptr);
    for (Node* node : folders)
        ResetFolder(node);
    Find<muxc::InfoBar>(L"Info").IsOpen(false);
    StartScan(std::move(folders), std::wstring(folder->Name()), expected, true);
}

////////////////////////////////////////////////////////////////////////////////
// Opening folders without a scan.

void MainWindow::Browse(std::wstring const& path, std::wstring const& select) {
    Place place = FindPlace(path);
    if (!place.folder) {
        place.tree = std::make_shared<Tree>();
        place.tree->listed = true;
        place.tree->root = place.folder =
            NewFolderNode(place.tree->NewArena(), path, nullptr);
        place.folder->flags |= kNodeUnread;
    }
    if (place.folder->flags & kNodeUnread) {
        StartListing(place, select, true);
        return;
    }
    RememberFolder();
    ShowPlace(place, FindNode(*place.tree, select));
}

// Reads the folder in the background, and shows it when that's done.
void MainWindow::StartListing(Place const& place,
                              std::wstring const& select,
                              bool remember) {
    StopListing();
    // In a tree of its own, so that a canceled thread can't change the results.
    auto scan = std::make_shared<Scan>();
    scan->id = ++m_lastScanId;
    scan->notifyWnd = m_hwnd;
    scan->listOnly = true;
    scan->tree = std::make_shared<Tree>();
    scan->tree->root = NewFolderNode(scan->tree->NewArena(),
                                     NodePath(place.folder), nullptr);
    m_listing = {scan, place, select, remember};
    SetTimer(m_hwnd, kTimerListing, 250, nullptr);
    Scan::Start(scan, {scan->tree->root});
}

void MainWindow::StopListing() {
    if (!m_listing)
        return;
    m_listing->scan->Cancel();
    m_listing.reset();
    KillTimer(m_hwnd, kTimerListing);
    if (m_storagePage == L"ScanPage" && !m_scan) {
        Find<muxc::ProgressRing>(L"ScanRing").IsActive(false);
        ShowPage(m_current ? L"ResultsPage" : L"WelcomePage");
    }
}

void MainWindow::OnListed() {
    Listing listing = std::move(*m_listing);
    m_listing.reset();
    KillTimer(m_hwnd, kTimerListing);
    Find<muxc::ProgressRing>(L"ScanRing").IsActive(false);

    // Moves the contents to the tree. Its earlier nodes stay in memory, as the
    // rows may still point to them.
    auto const& tree = listing.place.tree;
    Node* folder = listing.place.folder;
    Tree& source = *listing.scan->tree;
    for (auto& arena : source.arenas)
        tree->arenas.push_back(std::move(arena));
    folder->children = source.root->children;
    folder->childCount = source.root->childCount;
    for (uint32_t i = 0; i < folder->childCount; i++)
        folder->children[i].parent = folder;
    folder->flags &= ~(kNodeUnread | kNodeDenied);
    folder->flags |= source.root->flags & kNodeDenied;

    if (std::find(m_listedTrees.begin(), m_listedTrees.end(), tree) ==
        m_listedTrees.end()) {
        constexpr size_t kMaxListedTrees = 20;
        m_listedTrees.push_back(tree);
        if (m_listedTrees.size() > kMaxListedTrees)
            m_listedTrees.erase(m_listedTrees.begin());
    }
    if (listing.remember && folder != m_current)
        RememberFolder();
    bool again = folder == m_current;
    ShowPlace(listing.place, FindNode(*tree, listing.select));
    if (again)
        ListFoldersAgain(NodePath(folder));
}

////////////////////////////////////////////////////////////////////////////////
// The results.

void MainWindow::ClearFilter() {
    // Before the text, so that its change isn't handled.
    m_filter.clear();
    Find<muxc::TextBox>(L"Filter").Text(L"");
}

// The path of a folder, or "*" for all drives.
static std::wstring FolderKey(Node const* folder) {
    std::wstring path = NodePath(folder);
    return path.empty() ? L"*" : path;
}

// For Back, before another folder is opened.
void MainWindow::RememberFolder() {
    if (!m_current)
        return;
    constexpr size_t kMaxHistory = 100;
    m_back.push_back(FolderKey(m_current));
    if (m_back.size() > kMaxHistory)
        m_back.erase(m_back.begin());
    m_forward.clear();
}

// Empty for a drive.
static std::wstring ParentFolder(std::wstring const& path) {
    size_t slash = path.rfind(L'\\');
    if (slash == std::wstring::npos || PathIsRootW(path.c_str()))
        return {};
    std::wstring parent = path.substr(0, slash);
    if (parent.size() == 2)
        parent += L'\\';
    return parent;
}

void MainWindow::Navigate(Node* folder, Node* select) {
    if (folder->flags & kNodeUnread) {
        StartListing({m_tree, folder}, NodePath(select), true);
        return;
    }
    StopListing();
    if (folder != m_current)
        RememberFolder();
    ShowFolder(folder, select);
}

void MainWindow::ShowFolder(Node* folder, Node* select) {
    if (folder != m_current)
        ClearFilter();
    m_current = folder;
    CloseAddress();
    if (m_tree->listed != m_listedShown) {
        // Without the sizes, it's a plain list of names.
        bool listed = m_listedShown = m_tree->listed;
        m_sortColumn = listed ? SortColumn::Name : SortColumn::Allocated;
        m_sortDescending = !listed;
        m_largest = false;
        Find<muxc::RadioButton>(L"FolderMode").IsChecked(true);
        for (PCWSTR name : {L"FolderMode", L"LargestMode", L"AnalyzeButton"}) {
            bool shown = (name == std::wstring_view(L"AnalyzeButton")) == listed;
            Find<mux::FrameworkElement>(name).Visibility(
                shown ? mux::Visibility::Visible : mux::Visibility::Collapsed);
        }
    }
    UpdateBreadcrumb();
    RebuildRows(select);
    if (m_section == Section::Storage)
        m_list.Focus(mux::FocusState::Programmatic);
    else if (m_section == Section::Charts)
        Find<muxc::ScrollViewer>(L"ChartScroller")
            .Focus(mux::FocusState::Programmatic);
    SyncFolderTree();
}

void MainWindow::ShowPlace(Place const& place, Node* select) {
    if (place.folder->flags & kNodeUnread) {
        StartListing(place, NodePath(select), false);
        return;
    }
    StopListing();
    m_tree = place.tree;
    ShowPage(L"ResultsPage");
    ShowFolder(place.folder, select);
}

void MainWindow::NavigateUp() {
    if (!m_current || m_scan || m_dialog)
        return;
    if (m_current->parent) {
        Navigate(m_current->parent, m_current);
        return;
    }
    std::wstring path = NodePath(m_current);
    std::wstring parent = ParentFolder(path);
    if (!parent.empty())
        Browse(parent, path);
}

void MainWindow::GoBack() {
    GoInHistory(m_back, m_forward);
}

void MainWindow::GoForward() {
    GoInHistory(m_forward, m_back);
}

void MainWindow::GoInHistory(std::vector<std::wstring>& from,
                             std::vector<std::wstring>& to) {
    if (!m_current || m_scan || m_dialog || from.empty())
        return;
    Place place = FindPlace(from.back());
    if (!place.folder)
        return;
    from.pop_back();
    to.push_back(FolderKey(m_current));
    // When going to a parent folder, select the folder it was left through.
    Node* select = m_current;
    while (select && select->parent != place.folder)
        select = select->parent;
    ShowPlace(place, select);
}

// Looks in the trees which are complete, first in the current one, and then in
// the ones without sizes. Without a folder if it isn't in one of them.
MainWindow::Place MainWindow::FindPlace(std::wstring const& key) {
    auto find = [&](std::shared_ptr<Tree> const& tree) -> Node* {
        if (key == L"*")
            return (tree->root->flags & kNodeAllDrives) ? tree->root : nullptr;
        return FindFolderNode(*tree, key);
    };
    if (m_tree && !m_scan && !m_tree->listed) {
        if (Node* folder = find(m_tree))
            return {m_tree, folder};
    }
    for (size_t i = m_trees.size(); i-- > 0;) {
        // The current one is being scanned again.
        if (m_scan && m_trees[i] == m_tree)
            continue;
        if (Node* folder = find(m_trees[i]))
            return {m_trees[i], folder};
    }
    Place unread;
    for (size_t i = m_listedTrees.size(); i-- > 0;) {
        Node* folder = find(m_listedTrees[i]);
        if (folder && !(folder->flags & kNodeUnread))
            return {m_listedTrees[i], folder};
        if (folder && !unread.folder)
            unread = {m_listedTrees[i], folder};
    }
    return unread;
}

// Drops the folders which are gone after deleting or scanning again, and those
// which would lead to the folder that's shown already.
void MainWindow::UpdateHistory() {
    for (auto* history : {&m_back, &m_forward}) {
        std::erase_if(*history, [this](std::wstring const& key) {
            return !FindPlace(key).folder;
        });
        history->erase(std::unique(history->begin(), history->end()),
                       history->end());
        if (!history->empty() && history->back() == FolderKey(m_current))
            history->pop_back();
    }
    Find<muxc::Button>(L"BackButton").IsEnabled(!m_back.empty());
    Find<muxc::Button>(L"ForwardButton").IsEnabled(!m_forward.empty());
}

void MainWindow::OpenNode(Node* node) {
    // The contents of a link weren't scanned.
    if (node->IsFolder() && !(node->flags & kNodeLink))
        Navigate(node);
    else
        ShowInFileExplorer(NodePath(node));
}

void MainWindow::UpdateBreadcrumb() {
    m_crumbs.clear();
    for (Node* node = m_current; node; node = node->parent)
        m_crumbs.insert(m_crumbs.begin(), node);
    m_parentCrumbs.clear();
    std::wstring root = NodePath(m_crumbs[0]);
    for (std::wstring path = ParentFolder(root); !path.empty();
         path = ParentFolder(path))
        m_parentCrumbs.insert(m_parentCrumbs.begin(), path);
    std::vector<wf::IInspectable> names;
    for (auto const& path : m_parentCrumbs)
        names.push_back(BoxString(PathIsRootW(path.c_str())
                                      ? path.c_str()
                                      : PathFindFileNameW(path.c_str())));
    for (Node const* node : m_crumbs) {
        bool shorten = node == m_crumbs[0] && !m_parentCrumbs.empty();
        names.push_back(shorten ? BoxString(PathFindFileNameW(root.c_str()))
                                : BoxString(node->Name()));
    }
    Find<muxc::BreadcrumbBar>(L"Breadcrumb")
        .ItemsSource(
            winrt::single_threaded_vector<wf::IInspectable>(std::move(names)));
    Find<muxc::Button>(L"UpButton")
        .IsEnabled(m_current->parent ||
                   !ParentFolder(NodePath(m_current)).empty());
    UpdateHistory();

    std::wstring path = NodePath(m_current);
    if (path.empty())
        path = m_current->Name();
    m_storageTitle = path + L" - " + kWindowTitle;
    UpdateTitle();
}

SortColumn MainWindow::ShownSortColumn() const {
    return m_sortColumn == SortColumn::Items && !m_showItems
               ? SortColumn::Allocated
               : m_sortColumn;
}

void MainWindow::SortBy(SortColumn column) {
    if (m_sortColumn == column) {
        m_sortDescending = !m_sortDescending;
    } else {
        m_sortColumn = column;
        m_sortDescending =
            column != SortColumn::Name && column != SortColumn::Type;
    }
    RebuildRows();
}

static void ShowColumn(muxc::Grid const& grid,
                       int column,
                       double width,
                       bool shown) {
    grid.ColumnDefinitions().GetAt(column).Width(
        {shown ? width : 0, mux::GridUnitType::Pixel});
    for (auto const& child : grid.Children()) {
        if (muxc::Grid::GetColumn(child.as<mux::FrameworkElement>()) == column)
            child.Visibility(shown ? mux::Visibility::Visible
                                   : mux::Visibility::Collapsed);
    }
}

// For the header and for each row.
void MainWindow::ShowColumns(muxc::Grid const& grid) {
    ShowColumn(grid, kShareColumn, kShareColumnWidth, !m_listedShown);
    ShowColumn(grid, kItemsColumn, kItemsColumnWidth, m_showItems);
    ShowColumn(grid, kSizeColumn, kSizeColumnWidth, !m_narrow);
    ShowColumn(grid, kTypeColumn, kTypeColumnWidth, !m_narrow);
}

void MainWindow::SortRows() {
    bool descending = m_sortDescending;
    bool foldersFirst = m_tree->listed;
    // Equal rows are sorted by name.
    auto sortBy = [&](auto const& compare) {
        std::sort(m_rows.begin(), m_rows.end(),
                  [&](Node const* a, Node const* b) {
                      if (foldersFirst && a->IsFolder() != b->IsFolder())
                          return a->IsFolder();
                      int result = compare(a, b);
                      if (result)
                          return descending ? result > 0 : result < 0;
                      result = StrCmpLogicalW(a->name, b->name);
                      return result ? result < 0 : a < b;
                  });
    };
    auto compareValues = [](uint64_t a, uint64_t b) {
        return a < b ? -1 : a > b ? 1 : 0;
    };
    switch (ShownSortColumn()) {
        case SortColumn::Name:
            sortBy([](Node const* a, Node const* b) {
                return StrCmpLogicalW(a->name, b->name);
            });
            break;
        case SortColumn::Allocated:
            sortBy([&](Node const* a, Node const* b) {
                return compareValues(a->allocated, b->allocated);
            });
            break;
        case SortColumn::Size:
            sortBy([&](Node const* a, Node const* b) {
                return compareValues(a->size, b->size);
            });
            break;
        case SortColumn::Items:
            sortBy([&](Node const* a, Node const* b) {
                return compareValues(a->Items(), b->Items());
            });
            break;
        case SortColumn::Type:
            sortBy([&](Node const* a, Node const* b) {
                return _wcsicmp(TypeOf(a).name.c_str(), TypeOf(b).name.c_str());
            });
            break;
        case SortColumn::Modified:
            sortBy([&](Node const* a, Node const* b) {
                return compareValues(a->modified, b->modified);
            });
            break;
    }
}

void MainWindow::RebuildRows(Node* select) {
    KillTimer(m_hwnd, kTimerFilter);
    if (!m_current || m_scan)
        return;
    m_rectangle.End();
    if (m_largest) {
        m_rows = FindLargestFiles(m_current, m_filter, m_settings.showHidden,
                                  kLargestFilesCount);
    } else {
        m_rows.clear();
        for (uint32_t i = 0; i < m_current->childCount; i++) {
            Node* node = &m_current->children[i];
            if (!(node->flags & kNodeRemoved) &&
                (m_settings.showHidden || !(node->flags & kNodeHidden)) &&
                (m_filter.empty() || StrStrIW(node->name, m_filter.c_str())))
                m_rows.push_back(node);
        }
    }
    // Whatever the filter is, so that the columns don't move while typing.
    m_showItems = false;
    for (uint32_t i = 0; i < m_current->childCount && !m_largest &&
                         !m_tree->listed;
         i++) {
        Node const& node = m_current->children[i];
        if (node.IsFolder() && !(node.flags & kNodeRemoved)) {
            m_showItems = true;
            break;
        }
    }
    SortRows();
    UpdateHeader();

    // The items are only the indexes of the rows. A row gets its text when it
    // becomes visible, in FillRow.
    std::vector<wf::IInspectable> items;
    items.reserve(m_rows.size());
    for (size_t i = 0; i < m_rows.size(); i++)
        items.push_back(winrt::box_value((int32_t)i));
    auto source =
        winrt::single_threaded_vector<wf::IInspectable>(std::move(items));
    // Otherwise the focus moves to the sidebar with the row that had it.
    auto xamlRoot = m_root.XamlRoot();
    auto focused = xamlRoot
                       ? muxi::FocusManager::GetFocusedElement(xamlRoot)
                       : nullptr;
    bool hadFocus =
        focused && FindAncestor<muxc::ListView>(focused) == m_list;
    m_list.ItemsSource(source);
    if (hadFocus) {
        // A row gets the focus, so there must be one already.
        m_list.UpdateLayout();
        m_list.Focus(mux::FocusState::Programmatic);
    }

    auto found = std::find(m_rows.begin(), m_rows.end(), select);
    if (select && found != m_rows.end()) {
        int index = (int)(found - m_rows.begin());
        m_list.SelectedIndex(index);
        m_list.ScrollIntoView(source.GetAt(index));
    }

    auto empty = Find<muxc::TextBlock>(L"EmptyText");
    empty.Visibility(m_rows.empty() ? mux::Visibility::Visible
                                    : mux::Visibility::Collapsed);
    empty.Text(!m_filter.empty()                  ? L"Nothing matches the filter."
               : (m_current->flags & kNodeDenied) ? L"This folder can't be read."
               : m_largest                        ? L"There are no files here."
                                                  : L"This folder is empty.");
    UpdateStatus();
    ResetChart();
    DrawChart();
}

void MainWindow::UpdateHeader() {
    ShowColumns(Find<muxc::Grid>(L"Header"));
    for (auto const& [column, arrow] : m_sortArrows) {
        bool active = column == ShownSortColumn();
        arrow.Visibility(active ? mux::Visibility::Visible
                                : mux::Visibility::Collapsed);
        if (active)
            arrow.Glyph(m_sortDescending ? L"\uE70D" : L"\uE70E");
    }
}

// The icon and the type name only depend on the extension, so they can be
// cached and no file has to be read.
FileType& MainWindow::TypeOf(Node const* node) {
    if (node->parent && (node->parent->flags & kNodeAllDrives))
        return TypeFor(std::wstring(node->Name()), true, true);
    if (node->IsFolder())
        return TypeFor(L"\\", true, false);
    std::wstring extension = PathFindExtensionW(node->name);
    CharLowerBuffW(extension.data(), (DWORD)extension.size());
    return TypeFor(extension, false, false);
}

// The key is the root of a drive, a backslash for folders, or the extension of
// a file.
FileType& MainWindow::TypeFor(std::wstring const& key,
                              bool folder,
                              bool drive) {
    auto [it, added] = m_types.try_emplace(key);
    FileType& type = it->second;
    if (!added)
        return type;

    std::wstring path = drive    ? key
                        : folder ? std::wstring(L"folder")
                                 : L"file" + key;
    SHFILEINFOW info{};
    auto* list = (IImageList*)SHGetFileInfoW(
        path.c_str(),
        folder ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL, &info,
        sizeof(info),
        SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_TYPENAME |
            (drive ? 0 : SHGFI_USEFILEATTRIBUTES));
    type.name = info.szTypeName;
    if (!list)
        return type;
    type.iconIndex = info.iIcon;

    // The small system icons are sharp at 100%, the large ones above it.
    UINT dpi = GetDpiForWindow(m_hwnd);
    winrt::com_ptr<IImageList> largeList;
    if (dpi > 96 &&
        SUCCEEDED(SHGetImageList(SHIL_LARGE, IID_PPV_ARGS(largeList.put()))))
        list = largeList.get();
    HICON icon = nullptr;
    if (SUCCEEDED(list->GetIcon(info.iIcon, ILD_TRANSPARENT, &icon)) && icon) {
        type.icon = ImageFromIcon(icon, MulDiv(16, dpi, 96));
        DestroyIcon(icon);
    }
    return type;
}

muxm::ImageSource MainWindow::LargeIconOf(Node const* node) {
    FileType& type = TypeOf(node);
    if (type.largeIconLoaded)
        return type.largeIcon;
    type.largeIconLoaded = true;
    winrt::com_ptr<IImageList> list;
    int width = 0, height = 0;
    HICON icon = nullptr;
    if (type.iconIndex >= 0 &&
        SUCCEEDED(SHGetImageList(SHIL_EXTRALARGE, IID_PPV_ARGS(list.put()))) &&
        SUCCEEDED(list->GetIconSize(&width, &height)) &&
        SUCCEEDED(list->GetIcon(type.iconIndex, ILD_TRANSPARENT, &icon)) &&
        icon) {
        type.largeIcon = ImageFromIcon(icon, width);
        DestroyIcon(icon);
    }
    return type.largeIcon;
}

// The height is the one without the compact view.
void MainWindow::SizeRow(muxc::Primitives::SelectorItem const& container,
                         muxc::Grid const& grid,
                         double height) {
    if (m_settings.compact)
        height = kCompactRowHeight;
    container.MinHeight(height);
    container.Margin(m_settings.compact ? kCompactRowMargin : mux::Thickness{});
    grid.Height(height);
}

// A tile of the grid view. The share is negative for a tile without a bar.
void MainWindow::FillTile(muxc::Primitives::SelectorItem const& container,
                          Node const* node,
                          std::optional<uint64_t> size,
                          std::wstring const& details,
                          double share) {
    auto grid = container.ContentTemplateRoot().try_as<muxc::Grid>();
    if (!grid)
        return;
    bool compact = m_settings.compact;
    container.Padding({8, 0, 8, 0});
    container.Margin(compact ? kCompactTileMargin : mux::Thickness{});
    grid.Height(compact ? 130 : 136);
    grid.Padding({0, compact ? 7.0 : 12.0, 0, 0});
    // A tinted background looks better here than the bar of a table row.
    if (muxm::VisualTreeHelper::GetChildrenCount(container)) {
        auto presenter =
            muxm::VisualTreeHelper::GetChild(container, 0)
                .try_as<muxc::Primitives::ListViewItemPresenter>();
        if (presenter && presenter.SelectionIndicatorVisualEnabled()) {
            auto brush = [this](PCWSTR key) {
                return m_root.Resources()
                    .Lookup(BoxString(key))
                    .as<muxm::Brush>();
            };
            presenter.SelectionIndicatorVisualEnabled(false);
            // It stays for an item which is selected already.
            presenter.SelectionIndicatorBrush(
                muxm::SolidColorBrush(winrt::Windows::UI::Color{}));
            presenter.SelectedBackground(brush(L"TileSelected"));
            presenter.SelectedPointerOverBackground(
                brush(L"TileSelectedHover"));
            presenter.SelectedPressedBackground(brush(L"TileSelected"));
        }
    }
    auto cells = grid.Children();
    auto icon = cells.GetAt(0).as<muxc::Image>();
    icon.Source(LargeIconOf(node));
    icon.Opacity((node->flags & kNodeHidden) ? 0.5 : 1);
    cells.GetAt(1).as<muxc::TextBlock>().Text(node->Name());
    auto usage = cells.GetAt(2).as<muxc::Grid>();
    usage.Visibility(share >= 0 ? mux::Visibility::Visible
                                : mux::Visibility::Collapsed);
    usage.Children().GetAt(1).as<muxc::Border>().Width(
        share > 0 ? std::clamp(share * kTileBarWidth, 2.0, kTileBarWidth) : 0);
    cells.GetAt(3).as<muxc::TextBlock>().Text(size ? FormatSize(*size)
                                                   : std::wstring());
    muxc::ToolTipService::SetToolTip(
        container, BoxString(std::wstring(node->Name()) + L"\n" + details));
}

void MainWindow::FillRow(
    muxc::ContainerContentChangingEventArgs const& args) {
    int index = args.ItemIndex();
    if (args.InRecycleQueue() || index < 0 || index >= (int)m_rows.size())
        return;
    auto container = args.ItemContainer();
    container.HorizontalContentAlignment(mux::HorizontalAlignment::Stretch);
    Node const* node = m_rows[index];
    FileType const& type = TypeOf(node);
    double share = m_current->allocated
                       ? (double)node->allocated / m_current->allocated
                       : 0;
    bool listed = m_tree->listed;
    bool sized = !listed || !node->IsFolder();
    mux::Automation::AutomationProperties::SetName(
        container,
        std::wstring(node->Name()) +
            (sized ? L", " + FormatSize(node->allocated) : std::wstring()));
    if (m_gridView) {
        args.Handled(true);
        std::wstring details = type.name;
        if (sized)
            details += L"\n" + FormatSize(node->allocated) + L" on disk";
        if (!listed)
            details += L", " + FormatPercent(share) + L" of the folder";
        if (sized && node->IsFolder())
            details += L"\n" + FormatCountOf(node->Items(), L"item", L"items");
        if (m_largest && node->parent != m_current)
            details += L"\n" + NodePath(node->parent);
        if (node->modified)
            details += L"\nModified " + FormatFileTime(node->modified);
        FillTile(container, node,
                 sized ? std::optional(node->allocated) : std::nullopt,
                 details, listed ? -1 : share);
        return;
    }
    container.Padding({16, 0, 20, 0});
    auto grid = container.ContentTemplateRoot().try_as<muxc::Grid>();
    if (!grid)
        return;
    args.Handled(true);
    SizeRow(container, grid, 34);
    ShowColumns(grid);

    auto cells = grid.Children();
    auto setText = [&](uint32_t cell, std::wstring const& text) {
        cells.GetAt(cell).as<muxc::TextBlock>().Text(text);
    };

    auto icon = cells.GetAt(0).as<muxc::Image>();
    icon.Source(type.icon);
    icon.Opacity((node->flags & kNodeHidden) ? 0.5 : 1);

    std::wstring note;
    if (m_largest && node->parent != m_current)
        note = NodePath(node->parent, m_current);
    else if (node->flags & kNodeDenied)
        note = L"can't be read";
    else if (node->flags & kNodeLink)
        note = L"link";
    auto inlines = cells.GetAt(1).as<muxc::TextBlock>().Inlines();
    inlines.GetAt(0).as<muxd::Run>().Text(node->Name());
    inlines.GetAt(1).as<muxd::Run>().Text(note.empty() ? note
                                                       : L"    " + note);

    auto usage = cells.GetAt(2).as<muxc::Grid>().Children();
    usage.GetAt(1).as<muxc::Border>().Width(
        share > 0 ? std::clamp(share * kUsageBarWidth, 2.0, kUsageBarWidth)
                  : 0);
    usage.GetAt(2).as<muxc::TextBlock>().Text(FormatPercent(share));

    setText(3, sized ? FormatSize(node->allocated) : std::wstring());
    setText(4, sized ? FormatSize(node->size) : std::wstring());
    setText(5, node->IsFolder() ? FormatCount(node->Items()) : std::wstring());
    setText(6, type.name);
    setText(7, FormatFileTime(node->modified));
}

std::vector<Node*> MainWindow::SelectedIn(
    muxc::ListView const& list,
    std::vector<Node*> const& rows) {
    std::vector<Node*> nodes;
    for (auto const& range : list.SelectedRanges()) {
        for (int i = range.FirstIndex(); i <= range.LastIndex(); i++) {
            if (i >= 0 && i < (int)rows.size())
                nodes.push_back(rows[i]);
        }
    }
    return nodes;
}

std::vector<Node*> MainWindow::SelectedNodes() {
    return SelectedIn(m_list, m_rows);
}

void MainWindow::UpdateStatus() {
    if (!m_current || m_scan)
        return;
    auto selected = SelectedNodes();
    uint64_t selectedSize = 0;
    bool sized = true;
    for (Node const* node : selected) {
        selectedSize += node->allocated;
        if (m_tree->listed && node->IsFolder())
            sized = false;
    }

    std::wstring left = FormatCountOf(m_rows.size(), L"item", L"items");
    if (!selected.empty()) {
        left += L"    " + FormatCount(selected.size()) + L" selected";
        if (sized)
            left += L" \u00B7 " + FormatSize(selectedSize);
    }
    if (m_section == Section::Charts) {
        bool nodes = m_chart == Chart::Treemap || m_chart == Chart::Rings;
        left = nodes && !m_tree->listed
                   ? L"Click a folder to open it, right-click for more"
                   : L"";
    }
    Find<muxc::TextBlock>(L"StatusLeft").Text(left);

    std::wstring right =
        FormatSize(m_current->allocated) + L" on disk \u00B7 " +
        FormatCountOf(m_current->files, L"file", L"files") + L" \u00B7 " +
        FormatCountOf(m_current->folders, L"folder", L"folders");
    if (m_current->denied) {
        right += L" \u00B7 " +
                 FormatCountOf(m_current->denied, L"folder", L"folders") +
                 L" couldn't be read";
    }
    right += L" \u00B7 scanned in " +
             (m_tree->scanDuration < 1000
                  ? L"less than 1 s"
                  : FormatDuration(m_tree->scanDuration));
    if (m_tree->listed)
        right = L"The sizes of folders weren't analyzed";
    Find<muxc::TextBlock>(L"StatusRight").Text(right);
    Find<muxc::Button>(L"AnalyzeButton").IsEnabled(!m_deleteJob);

    bool drives = (m_current->flags & kNodeAllDrives) && !m_largest;
    Find<muxc::Button>(L"DeleteButton")
        .IsEnabled(!selected.empty() && !drives && !m_deleteJob);
    Find<muxc::Button>(L"ShowButton").IsEnabled(selected.size() == 1);
    Find<muxc::Button>(L"HomeButton").IsEnabled(!m_deleteJob);
    Find<muxc::Button>(L"RefreshButton").IsEnabled(!m_deleteJob);
}

void MainWindow::OnListKey(muxi::KeyRoutedEventArgs const& args) {
    if (m_rectangle.OnKey(args))
        return;
    switch (args.Key()) {
        case VirtualKey::Enter: {
            auto nodes = SelectedNodes();
            if (nodes.size() != 1)
                return;
            args.Handled(true);
            OpenNode(nodes[0]);
            break;
        }
        case VirtualKey::Up:
            // Alt+Up.
            if (GetKeyState(VK_MENU) >= 0)
                return;
            [[fallthrough]];
        case VirtualKey::Back:
            args.Handled(true);
            NavigateUp();
            break;
        case VirtualKey::Delete:
            args.Handled(true);
            AskToDeleteSelected(GetKeyState(VK_SHIFT) < 0);
            break;
        default:
            break;
    }
}

// The first one in the template of a list. Null before it was shown.
static muxc::ScrollViewer FindScroller(muxc::ListView const& list) {
    mux::DependencyObject object = list;
    while (object) {
        object = muxm::VisualTreeHelper::GetChildrenCount(object)
                     ? muxm::VisualTreeHelper::GetChild(object, 0)
                     : nullptr;
        if (auto scroller =
                object ? object.try_as<muxc::ScrollViewer>() : nullptr)
            return scroller;
    }
    return nullptr;
}

// The rows fill the whole width of the list, so a rectangle can also be started
// on a row, not only on the empty space below them.
void SelectionRectangle::Attach(HWND hwnd,
                                muxc::ListView const& list,
                                muxc::Grid const& host,
                                muxc::Border const& border,
                                std::function<bool()> canStart,
                                std::function<void()> selectionChanged) {
    m_hwnd = hwnd;
    m_list = list;
    m_host = host;
    m_border = border;
    m_canStart = std::move(canStart);
    m_selectionChanged = std::move(selectionChanged);
    // Rows mark these events as handled.
    auto on = [this](mux::RoutedEvent const& event, auto handler) {
        m_host.AddHandler(
            event, winrt::box_value(muxi::PointerEventHandler(handler)), true);
    };
    on(mux::UIElement::PointerPressedEvent(),
       [this](auto&&, muxi::PointerRoutedEventArgs const& args) {
           OnPressed(args);
       });
    on(mux::UIElement::PointerMovedEvent(),
       [this](auto&&, muxi::PointerRoutedEventArgs const& args) {
           OnMoved(args);
       });
    on(mux::UIElement::PointerReleasedEvent(),
       [this](auto&&, auto&&) { OnReleased(); });
    on(mux::UIElement::PointerCaptureLostEvent(),
       [this](auto&&, muxi::PointerRoutedEventArgs const& args) {
           // Not when a row loses the pointer to the rectangle.
           if (args.OriginalSource() == m_host)
               End();
       });
}

// Returns whether the key is for the rectangle, and not for the list.
bool SelectionRectangle::OnKey(muxi::KeyRoutedEventArgs const& args) {
    if (!m_active)
        return false;
    args.Handled(true);
    if (args.Key() == VirtualKey::Escape) {
        // Back to the selection from before.
        Select({});
        End();
    }
    return true;
}

void SelectionRectangle::OnPressed(muxi::PointerRoutedEventArgs const& args) {
    End();
    auto point = args.GetCurrentPoint(m_host);
    auto source = args.OriginalSource();
    if (!m_canStart() ||
        args.Pointer().PointerDeviceType() !=
            winrt::Microsoft::UI::Input::PointerDeviceType::Mouse ||
        !point.Properties().IsLeftButtonPressed() ||
        FindAncestor<muxc::Primitives::ScrollBar>(source))
        return;
    m_pressed = true;
    m_pressedOnRow = FindAncestor<muxc::ListViewItem>(source) != nullptr;
    m_point = point.Position();
    if (!m_scroller)
        m_scroller = FindScroller(m_list);
    m_start = m_point;
    if (m_scroller)
        m_start.Y += (float)m_scroller.VerticalOffset();
    if (!m_pressedOnRow)
        m_list.Focus(mux::FocusState::Programmatic);
}

void SelectionRectangle::OnMoved(muxi::PointerRoutedEventArgs const& args) {
    if (!m_pressed)
        return;
    auto point = args.GetCurrentPoint(m_host);
    if (!point.Properties().IsLeftButtonPressed()) {
        End();
        return;
    }
    wf::Point position = point.Position();
    if (!m_active) {
        constexpr float kThreshold = 4;
        if (!m_scroller ||
            (std::abs(position.X - m_point.X) < kThreshold &&
             std::abs(position.Y - m_point.Y) < kThreshold))
            return;
        // From a pressed row, which then isn't clicked.
        m_captured = m_host.CapturePointer(args.Pointer());
        Begin(GetKeyState(VK_CONTROL) < 0, GetKeyState(VK_SHIFT) < 0);
    }
    m_point = position;
    Update();
}

void SelectionRectangle::OnReleased() {
    if (m_pressed && !m_active && !m_pressedOnRow && Count() &&
        GetKeyState(VK_CONTROL) >= 0 && GetKeyState(VK_SHIFT) >= 0) {
        // A click on the empty space.
        m_list.DeselectRange({0, (uint32_t)Count()});
    } else if (m_active && !m_captured) {
        // The pressed row got the click and selected itself: select the rows
        // again.
        MarqueeRegion region = m_region;
        m_list.DeselectRange({0, (uint32_t)Count()});
        for (int i = 0; i < (int)m_base.size(); i++) {
            if (m_base[i])
                m_list.SelectRange({i, 1});
        }
        m_region = {};
        Select(region);
    }
    End();
}

void SelectionRectangle::Begin(bool toggle, bool add) {
    m_active = true;
    m_toggle = toggle;
    m_region = {};
    m_base.assign(Count(), false);
    if (toggle || add) {
        for (auto const& range : m_list.SelectedRanges()) {
            for (int i = range.FirstIndex(); i <= range.LastIndex(); i++) {
                if (i >= 0 && i < (int)m_base.size())
                    m_base[i] = true;
            }
        }
    } else if (Count()) {
        m_list.DeselectRange({0, (uint32_t)Count()});
    }
    // Scrolls at the edges, also while the pointer rests.
    SetTimer(m_hwnd, kTimerMarquee, 15, nullptr);
}

void SelectionRectangle::Update() {
    if (!m_active)
        return;
    double width = m_host.ActualWidth();
    double height = m_host.ActualHeight();
    double offset = m_scroller.VerticalOffset();

    // Faster further away from the list.
    constexpr double kEdge = 16;
    double outside = m_point.Y < kEdge ? m_point.Y - kEdge
                     : m_point.Y > height - kEdge
                         ? m_point.Y - (height - kEdge)
                         : 0;
    if (outside) {
        double target = std::clamp(offset + std::clamp(outside / 2, -40.0, 40.0),
                                   0.0, m_scroller.ScrollableHeight());
        if (target != offset)
            m_scroller.ChangeView(nullptr, target, nullptr, true);
    }

    double startY = m_start.Y - offset;
    double left = std::clamp<double>(
        std::min(m_start.X, m_point.X), 0, width);
    double right = std::clamp<double>(
        std::max(m_start.X, m_point.X), 0, width);
    double top = std::clamp(std::min<double>(startY, m_point.Y), 0.0,
                            height);
    double bottom = std::clamp(std::max<double>(startY, m_point.Y), 0.0,
                               height);
    muxc::Canvas::SetLeft(m_border, left);
    muxc::Canvas::SetTop(m_border, top);
    m_border.Width(right - left);
    m_border.Height(bottom - top);
    m_border.Opacity(1);

    // All items have the same size, so their positions follow from the ones on
    // screen. Other items don't have an element.
    auto panel = m_list.ItemsPanelRoot();
    if (!panel)
        return;
    auto tiles = panel.try_as<muxc::ItemsWrapGrid>();
    auto table = panel.try_as<muxc::ItemsStackPanel>();
    if (!tiles && !table)
        return;
    int firstVisible =
        tiles ? tiles.FirstVisibleIndex() : table.FirstVisibleIndex();
    int lastVisible =
        tiles ? tiles.LastVisibleIndex() : table.LastVisibleIndex();
    auto elementOf = [&](int index) {
        auto item = index >= 0 ? m_list.ContainerFromIndex(index) : nullptr;
        return item ? item.try_as<mux::FrameworkElement>() : nullptr;
    };
    auto positionOf = [&](mux::FrameworkElement const& item) {
        return item.TransformToVisual(m_host).TransformPoint({0, 0});
    };
    auto firstItem = elementOf(firstVisible);
    if (!firstItem)
        return;
    MarqueeRegion region;
    wf::Point firstPosition = positionOf(firstItem);
    double itemHeight = firstItem.ActualHeight();
    double itemWidth = width;
    if (tiles) {
        itemWidth = tiles.ItemWidth();
        itemHeight = tiles.ItemHeight();
        region.columns =
            std::max((int)((tiles.ActualWidth() + 0.5) / itemWidth), 1);
    } else if (lastVisible > firstVisible) {
        // More exact with a scaled display, where heights are rounded.
        if (auto lastItem = elementOf(lastVisible))
            itemHeight = (positionOf(lastItem).Y - firstPosition.Y) /
                         (lastVisible - firstVisible);
    }
    if (itemHeight <= 0 || itemWidth <= 0)
        return;
    auto rowAt = [&](double y) {
        return firstVisible / region.columns +
               (int)std::floor((y - firstPosition.Y) / itemHeight);
    };
    region.firstRow =
        std::max(rowAt(std::min<double>(startY, m_point.Y)), 0);
    region.lastRow =
        std::min(rowAt(std::max<double>(startY, m_point.Y)),
                 !Count() ? -1
                                : (Count() - 1) / region.columns);
    if (tiles) {
        auto columnAt = [&](double x) {
            return firstVisible % region.columns +
                   (int)std::floor((x - firstPosition.X) / itemWidth);
        };
        region.firstColumn = std::max(columnAt(left), 0);
        region.lastColumn = std::min(columnAt(right), region.columns - 1);
    }
    Select(region.Empty() ? MarqueeRegion() : region);
}

// Selects the items in the rectangle, and restores the ones which left it.
void SelectionRectangle::Select(MarqueeRegion const& region) {
    MarqueeRegion before = m_region;
    if (region == before)
        return;
    auto wanted = [&](int index, MarqueeRegion const& selected) -> bool {
        bool base = m_base[index];
        if (!selected.Contains(index))
            return base;
        return m_toggle ? !base : true;
    };
    int begin = INT_MAX, end = -1;
    for (MarqueeRegion const& changed : {before, region}) {
        if (changed.Empty())
            continue;
        begin = std::min(begin, changed.firstRow * changed.columns);
        end = std::max(end, (changed.lastRow + 1) * changed.columns - 1);
    }
    end = std::min(end, (int)m_base.size() - 1);

    m_selecting = true;
    // In runs of items with the same change.
    for (int i = begin; i <= end;) {
        bool select = wanted(i, region);
        bool changed = select != wanted(i, before);
        int next = i + 1;
        while (next <= end && wanted(next, region) == select &&
               (select != wanted(next, before)) == changed)
            next++;
        if (changed) {
            mux::Data::ItemIndexRange range(i, (uint32_t)(next - i));
            if (select)
                m_list.SelectRange(range);
            else
                m_list.DeselectRange(range);
        }
        i = next;
    }
    m_selecting = false;
    m_region = region;
    m_selectionChanged();
}

void SelectionRectangle::End() {
    m_pressed = false;
    if (!m_active)
        return;
    m_active = false;
    m_base.clear();
    KillTimer(m_hwnd, kTimerMarquee);
    m_border.Opacity(0);
    m_host.ReleasePointerCaptures();
}

void MainWindow::ShowContextMenu(
    muxi::ContextRequestedEventArgs const& args) {
    auto item = FindAncestor<muxc::ListViewItem>(args.OriginalSource());
    int index = item ? m_list.IndexFromContainer(item) : -1;
    if (index < 0 || index >= (int)m_rows.size())
        return;
    args.Handled(true);
    if (!item.IsSelected())
        m_list.SelectedIndex(index);
    auto nodes = SelectedNodes();
    if (nodes.empty())
        return;
    bool single = nodes.size() == 1;
    Node* node = nodes[0];

    // The actions look at the selection again: the rows can change while the
    // menu is open, when a deletion finishes.
    muxc::MenuFlyout menu;
    auto add = [this, &menu](PCWSTR text, PCWSTR glyph, bool enabled,
                             std::function<void(std::vector<Node*>)> action) {
        muxc::MenuFlyoutItem entry;
        entry.Text(text);
        entry.Icon(MakeGlyph(glyph, 16));
        entry.IsEnabled(enabled);
        entry.Click([this, action = std::move(action)](auto&&, auto&&) {
            auto nodes = SelectedNodes();
            if (!nodes.empty())
                action(std::move(nodes));
        });
        menu.Items().Append(entry);
    };
    if (single && node->IsFolder() && !(node->flags & kNodeLink)) {
        add(L"Open", L"\uE8E5", true,
            [this](std::vector<Node*> nodes) { OpenNode(nodes[0]); });
        if (m_tree->listed) {
            add(L"Analyze storage", L"\uEDA2", !m_deleteJob,
                [this](std::vector<Node*> nodes) {
                    OpenInStorage(NodePath(nodes[0]), true);
                });
        }
    }
    add(L"Show in File Explorer", L"\uE838", single,
        [](std::vector<Node*> nodes) {
            ShowInFileExplorer(NodePath(nodes[0]));
        });
    add(single ? L"Copy path" : L"Copy paths", L"\uE8C8", true,
        [this](std::vector<Node*> nodes) { CopyPaths(nodes); });
    add(L"Properties", L"\uE946", single, [this](std::vector<Node*> nodes) {
        SHObjectProperties(m_hwnd, SHOP_FILEPATH, NodePath(nodes[0]).c_str(),
                           nullptr);
    });
    menu.Items().Append(muxc::MenuFlyoutSeparator());
    bool canDelete = !m_deleteJob && node->parent &&
                     !(node->parent->flags & kNodeAllDrives);
    add(L"Delete", L"\uE74D", canDelete,
        [this](std::vector<Node*>) { AskToDeleteSelected(false); });

    wf::Point position{};
    muxc::Primitives::FlyoutShowOptions options;
    if (args.TryGetPosition(m_list, position)) {
        options.Position(position);
        menu.ShowAt(m_list, options);
    } else {
        // The menu key.
        menu.ShowAt(item, options);
    }
}

////////////////////////////////////////////////////////////////////////////////
// The charts. They show the current folder of the storage section, and share
// its navigation, its scans and its pages.

constexpr double kChartPadding = 12;
constexpr size_t kMaxTreemapTiles = 700;
constexpr size_t kMaxSlices = 6;
constexpr int kRingCount = 4;

using winrt::Windows::UI::Color;

static Color RgbColor(uint32_t rgb, uint8_t alpha = 255) {
    return {alpha, (uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb};
}

// Colors which can also be told apart by colorblind people, as long as they're
// used in this order. For light and dark.
constexpr uint32_t kSliceColors[][kMaxSlices] = {
    {0x257DE0, 0xF47230, 0x00B894, 0xF2A600, 0xEE7FAC, 0x008A17},
    {0x338CED, 0xE76624, 0x00A888, 0xD28E05, 0xE24D8B, 0x0AAC23},
};
constexpr uint32_t kOtherColors[] = {0xC4C4C4, 0x5C5C5C};
constexpr uint32_t kFolderTileColor = 0x2370CD;
constexpr uint32_t kFileTileColors[] = {0x00B894, 0x00A888};

// What takes up space in a folder, the largest first.
static std::vector<Node*> LargestChildren(Node const* folder, bool showHidden) {
    std::vector<Node*> nodes;
    for (uint32_t i = 0; i < folder->childCount; i++) {
        Node* node = &folder->children[i];
        if (!(node->flags & kNodeRemoved) && node->allocated &&
            (showHidden || !(node->flags & kNodeHidden)))
            nodes.push_back(node);
    }
    std::sort(nodes.begin(), nodes.end(), [](Node const* a, Node const* b) {
        return a->allocated != b->allocated ? a->allocated > b->allocated
                                            : a < b;
    });
    return nodes;
}

// The totals of all files below a folder.
static ChartStats CountChartStats(Node const* root) {
    static const std::unordered_map<std::wstring, int> categories = [] {
        std::unordered_map<std::wstring, int> map;
        // An extension in two of them, like ts, belongs to the last one.
        for (int i = kTypeFirstCategory; i < (int)ARRAYSIZE(kTypeCategories);
             i++) {
            for (auto& extension : SplitExtensions(kTypeCategories[i].extensions))
                map[extension] = i;
        }
        return map;
    }();
    FILETIME fileTime;
    GetSystemTimeAsFileTime(&fileTime);
    uint64_t now =
        ((uint64_t)fileTime.dwHighDateTime << 32) | fileTime.dwLowDateTime;

    ChartStats stats;
    std::vector<Node const*> pending{root};
    std::wstring extension;
    while (!pending.empty()) {
        Node const* parent = pending.back();
        pending.pop_back();
        for (uint32_t i = 0; i < parent->childCount; i++) {
            Node const* node = &parent->children[i];
            if (node->flags & kNodeRemoved)
                continue;
            if (node->IsFolder()) {
                pending.push_back(node);
                continue;
            }
            PCWSTR dot = PathFindExtensionW(node->name);
            extension = *dot ? dot + 1 : dot;
            CharLowerBuffW(extension.data(), (DWORD)extension.size());
            stats.extensions[extension].Add(node->allocated);

            size_t age = 0;
            if (!node->modified) {
                age = kAgeCount - 1;
            } else if (node->modified < now) {
                constexpr uint64_t kDay = 864000000000;
                uint64_t days = (now - node->modified) / kDay;
                while (kAges[age].days && days >= kAges[age].days)
                    age++;
            }
            stats.ages[age].Add(node->allocated);
        }
    }
    for (auto const& [name, total] : stats.extensions) {
        auto found = categories.find(name);
        auto& category =
            stats.categories[found != categories.end() ? found->second : 0];
        category.size += total.size;
        category.files += total.files;
    }
    return stats;
}

// Divides a rectangle into parts which are as square as possible. The sizes
// should be sorted, the largest first.
static std::vector<wf::Rect> SquarifiedTiles(std::vector<double> const& sizes,
                                             wf::Rect bounds) {
    std::vector<wf::Rect> tiles;
    double left = bounds.X, top = bounds.Y;
    double width = bounds.Width, height = bounds.Height;
    double total = 0;
    for (double size : sizes)
        total += size;
    if (total <= 0 || width <= 0 || height <= 0)
        return std::vector<wf::Rect>(sizes.size());
    double scale = width * height / total;

    for (size_t first = 0; first < sizes.size();) {
        // A row along the shorter side, with tiles as long as their shape gets
        // better.
        double side = std::min(width, height);
        double sum = 0, worst = 0;
        size_t last = first;
        for (; last < sizes.size(); last++) {
            double next = sum + sizes[last] * scale;
            double largest = sizes[first] * scale;
            double smallest = sizes[last] * scale;
            double ratio =
                smallest > 0
                    ? std::max(side * side * largest / (next * next),
                               next * next / (side * side * smallest))
                    : HUGE_VAL;
            if (last > first && ratio > worst)
                break;
            worst = ratio;
            sum = next;
        }
        double depth = side > 0 ? sum / side : 0;
        double offset = 0;
        for (size_t i = first; i < last; i++) {
            double length = sum > 0 ? sizes[i] * scale / sum * side : 0;
            if (width >= height)
                tiles.push_back({(float)left, (float)(top + offset),
                                 (float)depth, (float)length});
            else
                tiles.push_back({(float)(left + offset), (float)top,
                                 (float)length, (float)depth});
            offset += length;
        }
        if (width >= height) {
            left += depth;
            width = std::max(0.0, width - depth);
        } else {
            top += depth;
            height = std::max(0.0, height - depth);
        }
        first = last;
    }
    return tiles;
}

// A part of a ring. The angles are in radians, clockwise from the top.
static mux::Shapes::Path MakeRingPart(wf::Point center,
                                      double inner,
                                      double outer,
                                      double from,
                                      double to) {
    // The same gap on both sides, whatever the radius is.
    constexpr double kGap = 1;
    auto point = [&](double radius, double angle, double gap) {
        angle += gap / radius;
        return wf::Point{(float)(center.X + radius * std::sin(angle)),
                         (float)(center.Y - radius * std::cos(angle))};
    };
    bool large = to - from > 3.14159265358979;
    auto arc = [&](double radius, wf::Point end,
                   muxm::SweepDirection direction) {
        muxm::ArcSegment segment;
        segment.Size({(float)radius, (float)radius});
        segment.Point(end);
        segment.IsLargeArc(large);
        segment.SweepDirection(direction);
        return segment;
    };
    muxm::PathFigure figure;
    figure.IsClosed(true);
    figure.StartPoint(point(outer, from, kGap));
    auto segments = figure.Segments();
    segments.Append(arc(outer, point(outer, to, -kGap),
                        muxm::SweepDirection::Clockwise));
    muxm::LineSegment line;
    line.Point(point(inner, to, -kGap));
    segments.Append(line);
    segments.Append(arc(inner, point(inner, from, kGap),
                        muxm::SweepDirection::Counterclockwise));
    muxm::PathGeometry geometry;
    geometry.Figures().Append(figure);
    mux::Shapes::Path path;
    path.Data(geometry);
    return path;
}

static void PlaceOnCanvas(muxc::Canvas const& canvas,
                          mux::FrameworkElement const& element,
                          double left,
                          double top) {
    muxc::Canvas::SetLeft(element, left);
    muxc::Canvas::SetTop(element, top);
    canvas.Children().Append(element);
}

static muxc::TextBlock MakeText(std::wstring_view text, double size) {
    muxc::TextBlock block;
    block.Text(text);
    block.FontSize(size);
    block.TextWrapping(mux::TextWrapping::NoWrap);
    block.TextTrimming(mux::TextTrimming::CharacterEllipsis);
    return block;
}

static muxc::TextBlock MakeHeading(std::wstring_view text) {
    auto heading = MakeText(text, 14);
    heading.FontWeight({600});
    return heading;
}

void MainWindow::BuildCharts() {
    m_chart = (Chart)std::clamp(Wh_GetIntValue(L"chart", 0), 0,
                                (int)Chart::Age);
    constexpr PCWSTR kButtons[] = {L"TreemapChart", L"RingsChart",
                                   L"TypesChart", L"AgeChart"};
    for (int i = 0; i < (int)ARRAYSIZE(kButtons); i++) {
        auto button = Find<muxc::RadioButton>(kButtons[i]);
        button.IsChecked(i == (int)m_chart);
        button.Checked([this, i](auto&&, auto&&) {
            m_chart = (Chart)i;
            Wh_SetIntValue(L"chart", i);
            UpdateStatus();
            DrawChart();
        });
    }
    Find<muxc::Border>(L"ChartArea")
        .SizeChanged([this](auto&&, mux::SizeChangedEventArgs const& args) {
            if (args.NewSize() != m_chartSize)
                SetTimer(m_hwnd, kTimerChart, 50, nullptr);
        });
}

// The storage section or its charts, which show the same folder.
bool MainWindow::InStorage() const {
    return m_section == Section::Storage || m_section == Section::Charts;
}

// Shows either the list or the chart on the page with the results.
void MainWindow::UpdateChartControls() {
    if (!InStorage())
        return;
    bool charts = m_section == Section::Charts;
    auto show = [this](std::initializer_list<PCWSTR> names, bool shown) {
        for (PCWSTR name : names)
            Find<mux::FrameworkElement>(name).Visibility(
                shown ? mux::Visibility::Visible : mux::Visibility::Collapsed);
    };
    show({L"ListArea", L"ModeButtons", L"Filter", L"ShowButton",
          L"DeleteButton", L"StorageViews"},
         !charts);
    show({L"ChartArea", L"ChartButtons"}, charts);
    Find<muxc::TextBlock>(L"WelcomeTitle").Text(charts ? L"Charts" : L"Storage");
    Find<muxc::TextBlock>(L"WelcomeText")
        .Text(charts ? L"See what takes up space as a treemap, as rings, by "
                       L"file type or by age. The sizes are counted first, "
                       L"which can take a minute for a drive."
                     : kStorageWelcome);
    // Later, as the current folder may be about to change.
    if (charts && m_storagePage == L"ResultsPage")
        SetTimer(m_hwnd, kTimerChart, USER_TIMER_MINIMUM, nullptr);
}

// After the contents of the current folder have changed.
void MainWindow::ResetChart() {
    m_chartNodes.clear();
    m_chartStats.reset();
}

void MainWindow::DrawChart() {
    KillTimer(m_hwnd, kTimerChart);
    if (m_section != Section::Charts || !m_current || m_scan ||
        m_storagePage != L"ResultsPage")
        return;
    auto area = Find<muxc::Border>(L"ChartArea");
    area.UpdateLayout();
    double width = area.ActualWidth() - 2 * kChartPadding - 2;
    double height = area.ActualHeight() - 2 * kChartPadding - 2;
    m_chartSize = {(float)area.ActualWidth(), (float)area.ActualHeight()};

    auto host = Find<muxc::Grid>(L"ChartHost");
    host.Children().Clear();
    m_chartNodes.clear();
    bool listed = m_tree->listed;
    bool empty = listed || !m_current->allocated;
    auto message = Find<muxc::TextBlock>(L"ChartEmpty");
    message.Visibility(empty ? mux::Visibility::Visible
                             : mux::Visibility::Collapsed);
    message.Text(listed ? L"The sizes of these folders weren't counted yet.\n"
                          L"Click Analyze sizes to see the charts."
                 : (m_current->flags & kNodeDenied)
                     ? L"This folder can't be read."
                     : L"Nothing in this folder takes up space.");

    // Only the file types can need more space than there is.
    bool scrolls = m_chart == Chart::Types && !empty;
    auto scroller = Find<muxc::ScrollViewer>(L"ChartScroller");
    scroller.VerticalScrollBarVisibility(
        scrolls ? muxc::ScrollBarVisibility::Auto
                : muxc::ScrollBarVisibility::Disabled);
    scroller.ChangeView(nullptr, 0.0, nullptr, true);
    if (empty || width < 100 || height < 100)
        return;

    if (m_chart == Chart::Types) {
        host.Children().Append(DrawTypes(width));
        return;
    }
    muxc::Canvas canvas;
    canvas.Width(width);
    canvas.Height(height);
    canvas.Margin({kChartPadding, kChartPadding, kChartPadding, kChartPadding});
    if (m_chart == Chart::Treemap)
        DrawTreemap(canvas, width, height);
    else if (m_chart == Chart::Rings)
        DrawRings(canvas, width, height);
    else
        DrawAges(canvas, width, height);
    host.Children().Append(canvas);
}

ChartStats const& MainWindow::Stats() {
    if (!m_chartStats)
        m_chartStats = CountChartStats(m_current);
    return *m_chartStats;
}

std::wstring MainWindow::DescribeNode(Node const* node) {
    std::wstring text(node->Name());
    text += L"\n" + FormatSize(node->allocated) + L" on disk, " +
            FormatPercent((double)node->allocated / m_current->allocated) +
            L" of the open folder";
    if (node->IsFolder())
        text += L"\n" + FormatCountOf(node->Items(), L"item", L"items");
    else
        text += L"\n" + TypeOf(node).name;
    if (node->parent && node->parent != m_current && node != m_current)
        text += L"\nIn " + NodePath(node->parent, m_current);
    if (node->modified)
        text += L"\nModified " + FormatFileTime(node->modified);
    return text;
}

// The tooltip and the actions of a part of a chart. Without a node for a part
// which stands for several of them.
void MainWindow::SetUpChartPart(mux::FrameworkElement const& element,
                                Node* node,
                                std::wstring const& details) {
    muxc::ToolTipService::SetToolTip(element, BoxString(details));
    std::wstring name = details;
    std::replace(name.begin(), name.end(), L'\n', L',');
    mux::Automation::AutomationProperties::SetName(element, name);

    auto button = element.try_as<muxc::Button>();
    if (!button) {
        element.PointerEntered([](wf::IInspectable const& sender, auto&&) {
            sender.as<mux::UIElement>().Opacity(0.8);
        });
        element.PointerExited([](wf::IInspectable const& sender, auto&&) {
            sender.as<mux::UIElement>().Opacity(1);
        });
    }
    if (!node) {
        if (button)
            button.IsTabStop(false);
        return;
    }
    // Not the node itself: the chart may show another folder by then.
    size_t index = m_chartNodes.size();
    m_chartNodes.push_back(node);
    if (button) {
        button.Click(
            [this, index](auto&&, auto&&) { OpenChartNode(index, false); });
    } else {
        element.Tapped(
            [this, index](auto&&, muxi::TappedRoutedEventArgs const& args) {
                args.Handled(true);
                OpenChartNode(index, false);
            });
    }
    element.DoubleTapped(
        [this, index](auto&&, muxi::DoubleTappedRoutedEventArgs const& args) {
            args.Handled(true);
            OpenChartNode(index, true);
        });
    element.ContextRequested(
        [this, index](auto&&, muxi::ContextRequestedEventArgs const& args) {
            args.Handled(true);
            ShowChartMenu(index, args);
        });
}

// A click opens a folder, a double-click shows a file in File Explorer.
void MainWindow::OpenChartNode(size_t index, bool doubleClick) {
    if (index >= m_chartNodes.size() || !m_current || m_scan || m_dialog)
        return;
    // The second click of a double-click is already on the next chart.
    ULONGLONG now = GetTickCount64();
    if (now - m_chartOpened <= GetDoubleClickTime())
        return;
    Node* node = m_chartNodes[index];
    bool folder = node->IsFolder() && !(node->flags & kNodeLink);
    if (folder == doubleClick)
        return;
    m_chartOpened = now;
    if (!folder)
        ShowInFileExplorer(NodePath(node));
    else if (node == m_current)
        NavigateUp();
    else
        Navigate(node);
}

void MainWindow::ShowChartMenu(size_t index,
                               muxi::ContextRequestedEventArgs const& args) {
    if (index >= m_chartNodes.size() || m_scan)
        return;
    Node* node = m_chartNodes[index];
    std::wstring path = NodePath(node);
    // The parent of all drives.
    if (path.empty())
        return;

    muxc::MenuFlyout menu;
    // Keeps the tree, and with it the node, while the menu is open.
    auto add = [this, &menu, tree = m_tree, node](
                   PCWSTR text, PCWSTR glyph, bool enabled,
                   std::function<void(Node*)> action) {
        muxc::MenuFlyoutItem entry;
        entry.Text(text);
        entry.Icon(MakeGlyph(glyph, 16));
        entry.IsEnabled(enabled);
        entry.Click([this, tree, node, action = std::move(action)](auto&&,
                                                                   auto&&) {
            // The folder may have been closed, or scanned or deleted.
            if (tree == m_tree && !m_scan && !(node->flags & kNodeRemoved))
                action(node);
        });
        menu.Items().Append(entry);
    };
    if (node->IsFolder() && !(node->flags & kNodeLink) && node != m_current)
        add(L"Open", L"\uE8E5", true, [this](Node* node) { Navigate(node); });
    if (node->parent) {
        add(L"Show in the Storage list", L"\uE8FD", true, [this](Node* node) {
            SetSection(Section::Storage);
            Find<muxc::RadioButton>(L"FolderMode").IsChecked(true);
            Navigate(node->parent, node);
        });
    }
    add(L"Show in File Explorer", L"\uE838", true,
        [path](Node*) { ShowInFileExplorer(path); });
    add(L"Copy path", L"\uE8C8", true,
        [this, path](Node*) { CopyToClipboard(m_hwnd, path); });
    add(L"Properties", L"\uE946", true, [this, path](Node*) {
        SHObjectProperties(m_hwnd, SHOP_FILEPATH, path.c_str(), nullptr);
    });
    menu.Items().Append(muxc::MenuFlyoutSeparator());
    add(L"Delete", L"\uE74D",
        !m_deleteJob && node->parent &&
            !(node->parent->flags & kNodeAllDrives),
        [this](Node* node) { AskToDelete({DeleteTarget(node)}, false); });

    wf::Point position{};
    muxc::Primitives::FlyoutShowOptions options;
    if (args.TryGetPosition(m_root, position))
        options.Position(position);
    menu.ShowAt(m_root, options);
}

// The tiles of a folder, and inside of large ones the tiles of its subfolders.
void MainWindow::AddTiles(muxc::Canvas const& canvas,
                          Node* folder,
                          wf::Rect bounds,
                          int depth) {
    constexpr double kMinTileArea = 160;
    constexpr double kHeaderHeight = 20;
    constexpr int kMaxDepth = 3;
    bool dark = m_root.RequestedTheme() == mux::ElementTheme::Dark;

    auto nodes = LargestChildren(folder, m_settings.showHidden);
    // The sizes of a folder that's being read again may not add up.
    uint64_t total = folder->allocated;
    double area = (double)bounds.Width * bounds.Height;
    std::vector<double> sizes;
    uint64_t shown = 0;
    for (Node const* node : nodes) {
        if (area * node->allocated / std::max<uint64_t>(total, 1) <
                kMinTileArea ||
            m_chartNodes.size() + sizes.size() >= kMaxTreemapTiles)
            break;
        sizes.push_back((double)node->allocated);
        shown += node->allocated;
    }
    size_t count = sizes.size();
    uint64_t rest = total > shown ? total - shown : 0;
    if (rest)
        sizes.push_back((double)rest);
    auto tiles = SquarifiedTiles(sizes, bounds);

    for (size_t i = 0; i < tiles.size(); i++) {
        // With a gap of 2 px to the next tile.
        double left = tiles[i].X + 1, top = tiles[i].Y + 1;
        double width = tiles[i].Width - 2, height = tiles[i].Height - 2;
        if (width < 1 || height < 1)
            continue;
        Node* node = i < count ? nodes[i] : nullptr;
        bool open = node && node->IsFolder() && node->childCount &&
                    depth + 1 < kMaxDepth && width >= 90 && height >= 70;
        uint64_t size = node ? node->allocated : rest;
        std::wstring name(node ? node->Name()
                               : std::wstring_view(L"Smaller items"));

        muxc::Border tile;
        tile.Width(width);
        tile.Height(height);
        tile.CornerRadius({4, 4, 4, 4});
        Color fill = !node             ? RgbColor(kOtherColors[dark])
                     : open            ? RgbColor(kFolderTileColor, 0x38)
                     : node->IsFolder() ? RgbColor(kFolderTileColor)
                                        : RgbColor(kFileTileColors[dark]);
        tile.Background(muxm::SolidColorBrush(fill));
        if (open) {
            auto text = MakeText(name + L"  " + FormatSize(size), 12);
            text.Margin({6, 2, 6, 0});
            text.VerticalAlignment(mux::VerticalAlignment::Top);
            tile.Child(text);
        } else if (width >= 44 && height >= 20) {
            muxc::StackPanel texts;
            texts.Margin({6, 2, 4, 0});
            muxm::SolidColorBrush ink(
                (node ? node->IsFolder() : dark) ? RgbColor(0xFFFFFF)
                                                 : RgbColor(0));
            auto title = MakeText(name, 12);
            title.Foreground(ink);
            texts.Children().Append(title);
            if (height >= 38) {
                auto details = MakeText(FormatSize(size), 11);
                details.Foreground(ink);
                texts.Children().Append(details);
            }
            tile.Child(texts);
        }
        SetUpChartPart(
            tile, node,
            node ? DescribeNode(node)
                 : name + L"\n" + FormatSize(size) + L" on disk, in " +
                       (folder == m_current ? L"the open folder"
                                            : std::wstring(folder->Name())));
        PlaceOnCanvas(canvas, tile, left, top);
        if (open) {
            AddTiles(canvas, node,
                     {(float)(left + 3), (float)(top + kHeaderHeight),
                      (float)(width - 6), (float)(height - kHeaderHeight - 3)},
                     depth + 1);
        }
    }
}

void MainWindow::DrawTreemap(muxc::Canvas const& canvas,
                             double width,
                             double height) {
    constexpr double kLegendHeight = 26;
    bool dark = m_root.RequestedTheme() == mux::ElementTheme::Dark;
    muxc::StackPanel legend;
    legend.Orientation(muxc::Orientation::Horizontal);
    legend.Spacing(6);
    auto add = [&](PCWSTR title, uint32_t color) {
        muxc::Border swatch;
        swatch.Width(10);
        swatch.Height(10);
        swatch.CornerRadius({3, 3, 3, 3});
        swatch.Background(muxm::SolidColorBrush(RgbColor(color)));
        legend.Children().Append(swatch);
        auto text = MakeText(title, 12);
        text.Margin({0, 0, 12, 0});
        legend.Children().Append(text);
    };
    add(L"Folders", kFolderTileColor);
    add(L"Files", kFileTileColors[dark]);
    add(L"Smaller items", kOtherColors[dark]);
    PlaceOnCanvas(canvas, legend, 2, 0);
    AddTiles(canvas, m_current,
             {0, (float)kLegendHeight, (float)width,
              (float)(height - kLegendHeight)},
             0);
}

// The subfolders of a part of the rings, in the next ring.
void MainWindow::AddRingParts(muxc::Canvas const& canvas,
                              Node* folder,
                              Rings const& rings,
                              int ring,
                              double from,
                              double to,
                              uint32_t color) {
    if (ring >= kRingCount || !folder->allocated)
        return;
    // Thinner parts can't be seen or clicked.
    constexpr double kMinLength = 5;
    double inner = rings.hole + ring * rings.width;
    double outer = inner + rings.width - 2;
    constexpr uint8_t kAlphas[kRingCount] = {255, 190, 140, 100};
    for (Node* node : LargestChildren(folder, m_settings.showHidden)) {
        double end =
            from + (to - from) * std::min(1.0, (double)node->allocated /
                                                   folder->allocated);
        if ((end - from) * inner < kMinLength)
            break;
        auto part = MakeRingPart(rings.center, inner, outer, from, end);
        part.Fill(muxm::SolidColorBrush(RgbColor(color, kAlphas[ring])));
        SetUpChartPart(part, node, DescribeNode(node));
        canvas.Children().Append(part);
        if (node->IsFolder())
            AddRingParts(canvas, node, rings, ring + 1, from, end, color);
        from = end;
    }
}

void MainWindow::DrawRings(muxc::Canvas const& canvas,
                           double width,
                           double height) {
    constexpr double kListWidth = 320;
    constexpr double kFullCircle = 2 * 3.14159265358979;
    bool dark = m_root.RequestedTheme() == mux::ElementTheme::Dark;
    double chartWidth = width - kListWidth - 24;
    double radius = std::min(chartWidth, height) / 2;
    if (radius < 60)
        return;
    Rings rings;
    rings.center = {(float)(chartWidth / 2), (float)(height / 2)};
    rings.hole = radius * 0.34;
    rings.width = (radius - rings.hole) / kRingCount;

    muxc::StackPanel list;
    list.Width(kListWidth);
    list.Children().Append(MakeHeading(L"Largest in this folder"));
    list.Children().GetAt(0).as<muxc::TextBlock>().Margin({8, 0, 0, 8});
    auto rowTemplate = m_root.Resources()
                           .Lookup(BoxString(L"ChartLegendRow"))
                           .as<mux::DataTemplate>();
    double total = (double)m_current->allocated;
    auto addRow = [&](Node* node, std::wstring_view name, uint64_t size,
                      uint32_t color, std::wstring const& details) {
        auto row = rowTemplate.LoadContent().as<muxc::Button>();
        auto cells = row.Content().as<muxc::Grid>().Children();
        cells.GetAt(0).as<muxc::Border>().Background(
            muxm::SolidColorBrush(RgbColor(color)));
        cells.GetAt(1).as<muxc::TextBlock>().Text(name);
        cells.GetAt(2).as<muxc::TextBlock>().Text(FormatSize(size));
        cells.GetAt(3).as<muxc::TextBlock>().Text(FormatPercent(size / total));
        SetUpChartPart(row, node, details);
        list.Children().Append(row);
    };

    auto nodes = LargestChildren(m_current, m_settings.showHidden);
    double from = 0;
    uint64_t shown = 0;
    for (size_t i = 0; i < nodes.size() && i < kMaxSlices; i++) {
        Node* node = nodes[i];
        uint32_t color = kSliceColors[dark][i];
        double to = from + kFullCircle * std::min(1.0, node->allocated / total);
        std::wstring details = DescribeNode(node);
        // Too thin ones are only in the list.
        if ((to - from) * rings.hole > 2.5) {
            auto part =
                MakeRingPart(rings.center, rings.hole,
                             rings.hole + rings.width - 2, from, to);
            part.Fill(muxm::SolidColorBrush(RgbColor(color)));
            SetUpChartPart(part, node, details);
            canvas.Children().Append(part);
            if (node->IsFolder())
                AddRingParts(canvas, node, rings, 1, from, to, color);
        }
        addRow(node, node->Name(), node->allocated, color, details);
        from = to;
        shown += node->allocated;
    }
    if (m_current->allocated > shown) {
        uint64_t rest = m_current->allocated - shown;
        std::wstring details = L"Everything else\n" + FormatSize(rest) +
                               L" on disk, " + FormatPercent(rest / total) +
                               L" of the open folder";
        if ((kFullCircle - from) * rings.hole > 2.5) {
            auto part = MakeRingPart(rings.center, rings.hole,
                                     rings.hole + rings.width - 2, from,
                                     kFullCircle);
            part.Fill(muxm::SolidColorBrush(RgbColor(kOtherColors[dark])));
            SetUpChartPart(part, nullptr, details);
            canvas.Children().Append(part);
        }
        addRow(nullptr, L"Everything else", rest, kOtherColors[dark], details);
    }

    // The open folder is in the middle. A click on it goes up.
    double side = rings.hole * 2 - 8;
    muxc::Border middle;
    middle.Width(side);
    middle.Height(side);
    middle.CornerRadius({side / 2, side / 2, side / 2, side / 2});
    middle.Background(muxm::SolidColorBrush(Color{}));
    muxc::StackPanel texts;
    texts.VerticalAlignment(mux::VerticalAlignment::Center);
    texts.Margin({10, 0, 10, 0});
    auto size = MakeHeading(FormatSize(m_current->allocated));
    size.HorizontalAlignment(mux::HorizontalAlignment::Center);
    texts.Children().Append(size);
    std::wstring_view fullName = m_current->Name();
    size_t slash = fullName.rfind(L'\\');
    if (slash != fullName.npos && slash + 1 < fullName.size())
        fullName.remove_prefix(slash + 1);
    auto name = MakeText(fullName, 12);
    name.HorizontalAlignment(mux::HorizontalAlignment::Center);
    texts.Children().Append(name);
    middle.Child(texts);
    bool hasParent =
        m_current->parent || !ParentFolder(NodePath(m_current)).empty();
    SetUpChartPart(middle, m_current,
                   DescribeNode(m_current) +
                       (hasParent ? L"\nClick to go up one folder" : L""));
    PlaceOnCanvas(canvas, middle, rings.center.X - side / 2,
                  rings.center.Y - side / 2);

    PlaceOnCanvas(canvas, list, width - kListWidth,
                  std::max(0.0, (height - 36.0 * (kMaxSlices + 2)) / 2));
}

mux::UIElement MainWindow::DrawTypes(double width) {
    struct Bar {
        std::wstring name;
        ChartTotal total;
    };
    auto const& stats = Stats();
    auto rowTemplate = m_root.Resources()
                           .Lookup(BoxString(L"ChartBar"))
                           .as<mux::DataTemplate>();
    uint64_t all = 0;
    for (auto const& category : stats.categories)
        all += category.size;
    auto makeColumn = [&](PCWSTR title, std::vector<Bar> bars, size_t count) {
        std::sort(bars.begin(), bars.end(), [](Bar const& a, Bar const& b) {
            return a.total.size != b.total.size ? a.total.size > b.total.size
                                                : a.name < b.name;
        });
        if (bars.size() > count)
            bars.resize(count);
        muxc::StackPanel column;
        auto heading = MakeHeading(title);
        heading.Margin({0, 4, 0, 8});
        column.Children().Append(heading);
        for (auto const& bar : bars) {
            auto row = rowTemplate.LoadContent().as<muxc::Grid>();
            auto cells = row.Children();
            cells.GetAt(0).as<muxc::TextBlock>().Text(bar.name);
            uint64_t largest = std::max<uint64_t>(bars[0].total.size, 1);
            double length = (double)bar.total.size / largest;
            auto columns = cells.GetAt(1).as<muxc::Grid>().ColumnDefinitions();
            columns.GetAt(0).Width({length, mux::GridUnitType::Star});
            columns.GetAt(1).Width({1 - length, mux::GridUnitType::Star});
            double share = all ? (double)bar.total.size / all : 0;
            cells.GetAt(2).as<muxc::TextBlock>().Text(
                FormatSize(bar.total.size));
            cells.GetAt(3).as<muxc::TextBlock>().Text(FormatPercent(share));
            SetUpChartPart(row, nullptr,
                           bar.name + L"\n" + FormatSize(bar.total.size) +
                               L" on disk, " + FormatPercent(share) +
                               L"\n" +
                               FormatCountOf(bar.total.files, L"file",
                                             L"files"));
            column.Children().Append(row);
        }
        return column;
    };

    std::vector<Bar> types, extensions;
    for (int i = 0; i < (int)ARRAYSIZE(kTypeCategories); i++) {
        if (stats.categories[i].files)
            types.push_back({i ? kTypeCategories[i].name : L"Other files",
                             stats.categories[i]});
    }
    for (auto const& [name, total] : stats.extensions)
        extensions.push_back(
            {name.empty() ? std::wstring(L"No extension") : L"." + name,
             total});

    muxc::Grid grid;
    grid.Margin({kChartPadding + 8, kChartPadding, kChartPadding + 8,
                 kChartPadding});
    auto left = makeColumn(L"Types", std::move(types), 10);
    auto right = makeColumn(L"Largest extensions", std::move(extensions), 20);
    if (width >= 760) {
        grid.ColumnSpacing(40);
        for (int i = 0; i < 2; i++) {
            muxc::ColumnDefinition column;
            column.Width({1, mux::GridUnitType::Star});
            grid.ColumnDefinitions().Append(column);
        }
        muxc::Grid::SetColumn(right, 1);
    } else {
        grid.RowSpacing(20);
        for (int i = 0; i < 2; i++) {
            muxc::RowDefinition row;
            row.Height({1, mux::GridUnitType::Auto});
            grid.RowDefinitions().Append(row);
        }
        muxc::Grid::SetRow(right, 1);
    }
    grid.Children().Append(left);
    grid.Children().Append(right);
    return grid;
}

void MainWindow::DrawAges(muxc::Canvas const& canvas,
                          double width,
                          double height) {
    auto const& stats = Stats();
    bool dark = m_root.RequestedTheme() == mux::ElementTheme::Dark;
    uint64_t all = 0, largest = 1, old = 0;
    for (size_t i = 0; i < kAgeCount; i++) {
        uint64_t size = stats.ages[i].size;
        all += size;
        largest = std::max(largest, size);
        if (kAges[i].old)
            old += size;
    }
    PlaceOnCanvas(canvas, MakeHeading(L"Size on disk by last change"), 8, 4);
    auto summary = MakeText(
        FormatSize(old) + L" (" + FormatPercent(all ? (double)old / all : 0) +
            L") is in files which weren't changed for more than a year",
        12);
    summary.Width(width - 16);
    PlaceOnCanvas(canvas, summary, 8, 28);

    // Files without a date only have a column if there are some.
    size_t count = stats.ages[kAgeCount - 1].files ? kAgeCount : kAgeCount - 1;
    constexpr double kTop = 84;
    constexpr double kBottom = 46;
    double slot = width / count;
    double barWidth = std::min(56.0, slot * 0.6);
    double base = height - kBottom;
    double plot = std::max(20.0, base - kTop);

    muxc::Border line;
    line.Width(width);
    line.Height(1);
    line.Background(muxm::SolidColorBrush(RgbColor(0x808080, 0x80)));
    PlaceOnCanvas(canvas, line, 0, base);
    for (size_t i = 0; i < count; i++) {
        auto const& age = stats.ages[i];
        double barHeight =
            age.size ? std::max(2.0, plot * age.size / largest) : 0;
        double left = slot * i;
        auto addText = [&](std::wstring_view text, double size, double top) {
            auto block = MakeText(text, size);
            block.Width(slot);
            block.TextAlignment(mux::TextAlignment::Center);
            PlaceOnCanvas(canvas, block, left, top);
        };
        muxc::Border bar;
        bar.Width(barWidth);
        bar.Height(barHeight);
        double corner = std::min(4.0, barHeight);
        bar.CornerRadius({corner, corner, 0, 0});
        bar.Background(
            muxm::SolidColorBrush(RgbColor(kSliceColors[dark][0])));
        PlaceOnCanvas(canvas, bar, left + (slot - barWidth) / 2,
                      base - barHeight);
        addText(FormatSize(age.size), 12, base - barHeight - 20);
        addText(kAges[i].name, 12, base + 6);
        addText(FormatCountOf(age.files, L"file", L"files"), 11, base + 24);

        // Over the whole column, as a small bar is hard to hit.
        muxc::Border target;
        target.Width(slot);
        target.Height(height - kTop + 24);
        target.Background(muxm::SolidColorBrush(Color{}));
        SetUpChartPart(
            target, nullptr,
            std::wstring(kAges[i].name) + L"\n" + FormatSize(age.size) +
                L" on disk, " +
                FormatPercent(all ? (double)age.size / all : 0) + L"\n" +
                FormatCountOf(age.files, L"file", L"files"));
        PlaceOnCanvas(canvas, target, left, kTop - 24);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Deleting.

void MainWindow::ShowInfo(muxc::InfoBarSeverity severity,
                              std::wstring const& title,
                              std::wstring const& message) {
    auto info = Find<muxc::InfoBar>(L"Info");
    info.Severity(severity);
    info.Title(title);
    info.Message(message);
    info.IsOpen(true);
}

DeleteJob::Item MainWindow::DeleteTarget(Node const* node) {
    DeleteJob::Item target;
    target.path = NodePath(node);
    target.name = node->Name();
    if (!m_tree->listed || !node->IsFolder()) {
        target.size = node->allocated;
        target.items = node->Items();
    }
    return target;
}

void MainWindow::AskToDeleteSelected(bool permanently) {
    if (!m_current || m_scan)
        return;
    std::vector<DeleteJob::Item> targets;
    for (Node const* node : SelectedNodes())
        targets.push_back(DeleteTarget(node));
    AskToDelete(std::move(targets), permanently);
}

void MainWindow::AskToDelete(std::vector<DeleteJob::Item> targets,
                             bool permanently) {
    if (m_dialog || m_deleteJob || m_scan || targets.empty())
        return;

    uint64_t size = 0, items = 0;
    bool sizeKnown = true, inWindows = false;
    std::wstring windowsFolder = KnownFolderPath(FOLDERID_Windows);
    for (auto const& target : targets) {
        if (IsProtectedPath(target.path)) {
            ShowInfo(muxc::InfoBarSeverity::Warning, L"This can't be deleted",
                     target.path +
                         L" is needed by Windows or your user account. You can "
                         L"open it and delete things inside of it.");
            return;
        }
        if (IsSameOrInside(target.path, windowsFolder))
            inWindows = true;
        if (!target.size)
            sizeKnown = false;
        size += target.size.value_or(0);
        items += target.items;
    }

    if (!m_settings.confirmDelete && !permanently && !inWindows) {
        Delete(std::move(targets), false);
        return;
    }

    muxc::StackPanel content;
    content.Spacing(12);
    auto addText = [&content](std::wstring const& text) {
        muxc::TextBlock block;
        block.Text(text);
        block.TextWrapping(mux::TextWrapping::Wrap);
        content.Children().Append(block);
    };
    if (targets.size() == 1)
        addText(targets[0].path);
    if (sizeKnown) {
        std::wstring summary = FormatSize(size) + L" on disk";
        if (items)
            summary +=
                L", " + FormatCountOf(items, L"item", L"items") + L" inside";
        addText(summary);
    }
    if (inWindows) {
        addText(
            L"This is in the Windows folder. Windows or your apps may stop "
            L"working without it.");
    }
    addText(permanently ? L"You can't undo this."
                        : L"Items in the Recycle Bin can be restored, but use "
                          L"space until you empty it.");

    try {
        muxc::ContentDialog dialog;
        if (auto style = mux::Application::Current().Resources().TryLookup(
                BoxString(L"DefaultContentDialogStyle")))
            dialog.Style(style.as<mux::Style>());
        dialog.XamlRoot(m_root.XamlRoot());
        dialog.RequestedTheme(m_root.RequestedTheme());
        dialog.Title(BoxString(
            targets.size() == 1
                ? L"Delete \"" + targets[0].name + L"\"?"
                : L"Delete " + FormatCount(targets.size()) + L" items?"));
        dialog.Content(content);
        dialog.CloseButtonText(L"Cancel");
        if (permanently) {
            dialog.PrimaryButtonText(L"Delete permanently");
            dialog.DefaultButton(muxc::ContentDialogButton::Close);
        } else {
            dialog.PrimaryButtonText(L"Move to Recycle Bin");
            dialog.SecondaryButtonText(L"Delete permanently");
            dialog.DefaultButton(muxc::ContentDialogButton::Primary);
        }
        m_dialog = dialog;
        dialog.ShowAsync().Completed(
            [this, targets, permanently](
                wf::IAsyncOperation<muxc::ContentDialogResult> const& operation,
                wf::AsyncStatus status) {
                // The window may be gone.
                if (g_window != this)
                    return;
                m_dialog = nullptr;
                if (status != wf::AsyncStatus::Completed || !m_source)
                    return;
                auto result = operation.GetResults();
                if (result == muxc::ContentDialogResult::Primary)
                    Delete(targets, permanently);
                else if (result == muxc::ContentDialogResult::Secondary)
                    Delete(targets, true);
            });
    } catch (...) {
        Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult().value);
        m_dialog = nullptr;
    }
}

void MainWindow::Delete(std::vector<DeleteJob::Item> targets,
                        bool permanently) {
    if (m_scan || m_deleteJob)
        return;
    auto job = std::make_shared<DeleteJob>();
    job->items = std::move(targets);
    job->permanently = permanently;
    m_deleteJob = job;
    Find<muxc::InfoBar>(L"Info").IsOpen(false);
    Find<muxc::ProgressRing>(L"DeleteRing").IsActive(true);
    UpdateStatus();
    UpdateSearchRing();
    UpdateSearchStatus();
    bool started = RunOnWorkerThread([job, hwnd = m_hwnd]() {
        job->result = DeleteItems(hwnd, *job);
        // What's really gone counts, not the result: some of the items may
        // have been deleted.
        for (auto& item : job->items)
            item.gone = !PathMayExist(item.path);
        PostMessageW(hwnd, kMsgDeleteDone, 0, 0);
    });
    if (!started) {
        job->result = E_OUTOFMEMORY;
        OnDeleteDone();
    }
}

// Only marks what's gone, and keeps the sizes of the folders above: a search may
// be sorting by them on another thread.
// Returns whether the searched location has changed.
bool MainWindow::RemoveFromSearch(std::wstring const& path) {
    bool changed = false;
    std::erase_if(m_searchTrees, [&](std::shared_ptr<Tree> const& tree) {
        if (!IsSameOrInside(NodePath(tree->root), path))
            return false;
        changed |= tree == m_searched.tree;
        return true;
    });
    for (auto const& tree : m_searchTrees) {
        if (Node* node = FindNode(*tree, path)) {
            __atomic_fetch_or(&node->flags, kNodeRemoved, __ATOMIC_RELAXED);
            changed |= tree == m_searched.tree;
        }
    }
    return changed;
}

void MainWindow::UpdateSearchAfterDelete() {
    if (!m_searched.folder)
        return;
    bool gone = std::find(m_searchTrees.begin(), m_searchTrees.end(),
                          m_searched.tree) == m_searchTrees.end();
    for (Node* node = m_searched.folder; node && !gone; node = node->parent)
        gone = node->flags & kNodeRemoved;
    if (gone) {
        // The searched folder itself was deleted.
        m_searchHome = true;
        ShowSearched({});
    } else {
        // The list stays where the first deleted item was.
        auto removed = [](Node const* node) {
            for (; node; node = node->parent) {
                if (node->flags & kNodeRemoved)
                    return true;
            }
            return false;
        };
        auto first = std::find_if(m_hits.begin(), m_hits.end(), removed);
        int index = first != m_hits.end() ? (int)(first - m_hits.begin()) : -1;
        StartQuery();
        if (m_query)
            m_query->scrollTo = index;
    }
}

void MainWindow::OnDeleteDone() {
    auto job = std::move(m_deleteJob);
    m_deleteJob = nullptr;
    if (!job || !m_source)
        return;
    Find<muxc::ProgressRing>(L"DeleteRing").IsActive(false);
    UpdateSearchRing();
    UpdateSearchStatus();

    // The user may have opened another folder in the meantime, also one of
    // the deleted ones.
    auto leaveFolder = [this](Node* folder, Node* target) {
        for (Node* node = m_current; node; node = node->parent) {
            if (node == folder) {
                m_current = target;
                break;
            }
        }
    };

    uint64_t size = 0;
    size_t deleted = 0;
    bool resultsGone = false, searchChanged = false;
    Node* firstLeft = nullptr;
    std::vector<Node*> changedFolders;
    for (auto const& item : job->items) {
        if (item.gone) {
            deleted++;
            size += item.size.value_or(0);
            for (auto* trees : {&m_trees, &m_listedTrees}) {
                std::erase_if(*trees, [&](std::shared_ptr<Tree> const& tree) {
                    if (!IsSameOrInside(NodePath(tree->root), item.path))
                        return false;
                    if (tree == m_tree)
                        resultsGone = true;
                    return true;
                });
                for (auto const& tree : *trees) {
                    Node* node = FindNode(*tree, item.path);
                    if (!node)
                        continue;
                    if (tree == m_tree)
                        leaveFolder(node, node->parent);
                    RemoveNode(node);
                }
            }
            if (RemoveFromSearch(item.path))
                searchChanged = true;
            if (m_counting)
                m_deletedPaths.push_back(item.path);
            if (m_reading)
                m_deletedWhileReading.push_back(item.path);
            RemoveTreeFolder(item.path);
            continue;
        }
        ListFoldersAgain(item.path);
        Node* node = m_current && !resultsGone ? FindNode(*m_tree, item.path)
                                               : nullptr;
        if (!node)
            continue;
        if (!firstLeft)
            firstLeft = node;
        // Without sizes, there's nothing to count again.
        if (node->IsFolder() && !(node->flags & kNodeLink) && !m_tree->listed)
            changedFolders.push_back(node);
    }
    // The scanned folder itself was deleted.
    if (resultsGone) {
        firstLeft = nullptr;
        changedFolders.clear();
        ShowWelcome();
    }
    if (searchChanged)
        UpdateSearchAfterDelete();
    size_t left = job->items.size() - deleted;
    // The storage section reads these folders again by itself.
    std::wstring hint = m_section == Section::Search
                            ? L" Press F5 to update the results."
                            : L"";
    Wh_Log(L"Deleted %zu of %zu items, result %08X", deleted, job->items.size(),
           (DWORD)job->result);

    if (left == 0) {
        ShowInfo(muxc::InfoBarSeverity::Success,
                 FormatCountOf(deleted, L"item", L"items") + L" deleted" +
                     (size ? L", " + FormatSize(size) : L""),
                 job->permanently ? L""
                                  : L"Empty the Recycle Bin to free the space.");
    } else if (job->aborted) {
        ShowInfo(muxc::InfoBarSeverity::Informational,
                 L"Deleting was canceled",
                 L"Some of the files may have been deleted already." + hint);
    } else {
        ShowInfo(
            muxc::InfoBarSeverity::Warning,
            FormatCountOf(left, L"item", L"items") + L" couldn't be deleted",
            L"It may be in use, or need administrator rights." + hint);
    }

    // A part of the contents of these folders may be gone, so they are read
    // again.
    if (!changedFolders.empty()) {
        m_rows.clear();
        m_list.ItemsSource(nullptr);
        uint64_t expected = 0;
        for (Node* folder : changedFolders) {
            leaveFolder(folder, folder);
            expected += folder->allocated;
            ResetFolder(folder);
        }
        StartScan(std::move(changedFolders), L"the remaining files", expected,
                  true);
        return;
    }
    if (m_current) {
        UpdateBreadcrumb();
        RebuildRows(firstLeft);
        SyncFolderTree();
    }
    UpdateFolderSizes();
}

////////////////////////////////////////////////////////////////////////////////
// The search page.

// Shows one of the sections of the window.
void MainWindow::SetSection(Section section) {
    m_section = section;
    bool search = section == Section::Search;
    bool settings = section == Section::Settings;
    if (!settings) {
        m_lastSection = section;
        Wh_SetIntValue(L"lastTab", (int)section);
    }
    // The settings aren't one of the tabs.
    Find<muxc::TabView>(L"Tabs").SelectedIndex(settings ? -1 : (int)section);
    Find<muxc::Primitives::ToggleButton>(L"SettingsButton").IsChecked(settings);
    UpdatePages();
    UpdateTitle();
    SyncFolderTree();
    if (InStorage())
        UpdateStatus();
    if (!search)
        return;
    if (m_searched.key.empty() && !m_searchHome) {
        // The folder that's open in the storage section or in File Explorer.
        std::wstring key =
            m_current && !m_scan ? FolderKey(m_current) : m_explorerFolder;
        if (key.empty())
            UpdateSearchPage();
        else
            OpenLocation(key);
    }
    Find<muxc::TextBox>(L"SearchBox").Focus(mux::FocusState::Programmatic);
}

void MainWindow::BuildSearchPage() {
    m_searchList = Find<muxc::ListView>(L"SearchList");

    auto types = Find<muxc::ComboBox>(L"TypeBox");
    for (auto const& category : kTypeCategories)
        types.Items().Append(BoxString(category.name));
    types.SelectedIndex(kTypeAny);
    types.SelectionChanged([this](auto&&, auto&&) {
        int type = std::max(Find<muxc::ComboBox>(L"TypeBox").SelectedIndex(), 0);
        std::wstring extensions;
        if (type >= kTypeFirstCategory) {
            for (auto const& extension :
                 SplitExtensions(kTypeCategories[type].extensions))
                extensions += (extensions.empty() ? L"" : L", ") + extension;
        }
        // What the user typed stays if the new type has no extensions, except
        // for folders, which wouldn't be found then.
        auto box = Find<muxc::TextBox>(L"ExtensionBox");
        if (!extensions.empty() || type == kTypeFolders ||
            box.Text() == m_filledExtensions)
            box.Text(extensions);
        m_filledExtensions = extensions;
        StartQuery();
    });

    auto location = Find<muxc::TextBox>(L"LocationBox");
    location.Loaded([](wf::IInspectable const& sender, auto&&) {
        // Its button for clearing the text would be below the one for the list.
        auto hide = [](auto&& self, mux::DependencyObject const& parent) -> void {
            int count = muxm::VisualTreeHelper::GetChildrenCount(parent);
            for (int i = 0; i < count; i++) {
                auto child = muxm::VisualTreeHelper::GetChild(parent, i);
                auto button = child.try_as<muxc::Button>();
                if (button && button.Name() == L"DeleteButton")
                    button.MaxWidth(0);
                else
                    self(self, child);
            }
        };
        hide(hide, sender.as<mux::DependencyObject>());
    });
    location.GotFocus([](wf::IInspectable const& sender, auto&&) {
        auto box = sender.as<muxc::TextBox>();
        if (box.FocusState() != mux::FocusState::Pointer)
            box.SelectAll();
    });
    location.PreviewKeyDown(
        [this](auto&&, muxi::KeyRoutedEventArgs const& args) {
            bool list = args.Key() == VirtualKey::F4 ||
                        (args.Key() == VirtualKey::Down &&
                         GetKeyState(VK_MENU) < 0);
            if (list) {
                args.Handled(true);
                ShowLocationMenu();
            } else if (args.Key() == VirtualKey::Enter) {
                args.Handled(true);
                SubmitLocation();
            } else if (args.Key() == VirtualKey::Escape) {
                args.Handled(true);
                Find<muxc::TextBox>(L"LocationBox").Text(LocationText());
                Find<muxc::TextBox>(L"LocationBox").SelectAll();
            }
        });
    Find<muxc::Button>(L"LocationList").Click([this](auto&&, auto&&) {
        ShowLocationMenu();
    });
    Find<muxc::Button>(L"SearchShowButton").Click([this](auto&&, auto&&) {
        auto hits = SelectedHits();
        if (hits.size() == 1)
            ShowInFileExplorer(NodePath(hits[0]));
    });
    Find<muxc::Button>(L"SearchDeleteButton").Click([this](auto&&, auto&&) {
        AskToDeleteHits(false);
    });

    // Shortly after the last key, not after each one.
    auto onText = [this](auto&&, auto&&) {
        SetTimer(m_hwnd, kTimerQuery, 150, nullptr);
    };
    auto searchBox = Find<muxc::TextBox>(L"SearchBox");
    searchBox.TextChanged(onText);
    Find<muxc::TextBox>(L"ExtensionBox").TextChanged(onText);
    searchBox.KeyDown([this](auto&&, muxi::KeyRoutedEventArgs const& args) {
        if (args.Key() == VirtualKey::Down) {
            args.Handled(true);
            if (m_hits.empty())
                return;
            if (m_searchList.SelectedIndex() < 0)
                m_searchList.SelectedIndex(0);
            m_searchList.Focus(mux::FocusState::Keyboard);
        } else if (args.Key() == VirtualKey::Enter) {
            args.Handled(true);
            StartQuery();
        } else if (args.Key() == VirtualKey::Escape) {
            args.Handled(true);
            Find<muxc::TextBox>(L"SearchBox").Text(L"");
        }
    });

    auto onRegex = [this](auto&&, auto&&) {
        Find<muxc::TextBox>(L"SearchBox")
            .PlaceholderText(UsesRegex()
                                 ? L"Search with a regular expression, like "
                                   L"^IMG_\\d+\\.jpe?g$"
                                 : L"Search for files and folders");
        StartQuery();
    };
    auto regexBox = Find<muxc::CheckBox>(L"RegexBox");
    regexBox.Checked(onRegex);
    regexBox.Unchecked(onRegex);

    m_searchList.ContainerContentChanging(
        [this](auto&&, muxc::ContainerContentChangingEventArgs const& args) {
            FillHit(args);
        });
    m_searchList.SelectionChanged([this](auto&&, auto&&) {
        if (!m_searchRectangle.Selecting())
            UpdateSearchStatus();
    });
    m_searchRectangle.Attach(
        m_hwnd, m_searchList, Find<muxc::Grid>(L"SearchListHost"),
        Find<muxc::Border>(L"SearchMarquee"),
        [this]() { return !m_hits.empty(); },
        [this]() { UpdateSearchStatus(); });
    m_searchList.DoubleTapped(
        [this](auto&&, muxi::DoubleTappedRoutedEventArgs const& args) {
            auto item = FindAncestor<muxc::ListViewItem>(args.OriginalSource());
            int index = item ? m_searchList.IndexFromContainer(item) : -1;
            if (index >= 0 && index < (int)m_hits.size()) {
                args.Handled(true);
                OpenHit(m_hits[index]);
            }
        });
    m_searchList.ContextRequested(
        [this](auto&&, muxi::ContextRequestedEventArgs const& args) {
            ShowHitMenu(args);
        });
    m_searchList.PreviewKeyDown(
        [this](auto&&, muxi::KeyRoutedEventArgs const& args) {
            if (m_searchRectangle.OnKey(args))
                return;
            bool control = GetKeyState(VK_CONTROL) < 0;
            if (args.Key() == VirtualKey::Back ||
                (args.Key() == VirtualKey::Up && GetKeyState(VK_MENU) < 0)) {
                args.Handled(true);
                m_focusHits = true;
                SearchUp();
            } else if (args.Key() == VirtualKey::Enter) {
                auto hits = SelectedHits();
                if (hits.size() != 1)
                    return;
                args.Handled(true);
                if (control)
                    ShowInFileExplorer(NodePath(hits[0]));
                else
                    OpenHit(hits[0]);
            } else if (args.Key() == VirtualKey::C && control) {
                auto hits = SelectedHits();
                if (hits.empty())
                    return;
                args.Handled(true);
                CopyPaths(hits);
            } else if (args.Key() == VirtualKey::Delete) {
                args.Handled(true);
                AskToDeleteHits(GetKeyState(VK_SHIFT) < 0);
            }
        });

    auto header = Find<muxc::Grid>(L"SearchHeader");
    auto style = m_root.Resources()
                     .Lookup(BoxString(L"ColumnHeader"))
                     .as<mux::Style>();
    auto addHeader = [&](int column, PCWSTR title, SearchSort sort,
                         bool right) {
        muxc::TextBlock text;
        text.Text(title);
        auto arrow = MakeGlyph(L"\uE70D", 8);
        arrow.VerticalAlignment(mux::VerticalAlignment::Center);
        muxc::StackPanel content;
        content.Orientation(muxc::Orientation::Horizontal);
        content.Spacing(6);
        if (right)
            content.Children().Append(arrow);
        content.Children().Append(text);
        if (!right)
            content.Children().Append(arrow);

        muxc::Button button;
        button.Style(style);
        button.Content(content);
        button.HorizontalContentAlignment(
            right ? mux::HorizontalAlignment::Right
                  : mux::HorizontalAlignment::Left);
        mux::Automation::AutomationProperties::SetName(
            button, std::wstring(L"Sort by ") + title);
        button.Click([this, sort](auto&&, auto&&) {
            SortHitsBy(sort);
        });
        muxc::Grid::SetColumn(button, column);
        header.Children().Append(button);
        m_searchArrows.push_back({sort, arrow});
    };
    addHeader(1, L"Name", SearchSort::Name, false);
    addHeader(2, L"Folder", SearchSort::Folder, false);
    addHeader(3, L"Size", SearchSort::Size, true);
    addHeader(4, L"Type", SearchSort::Type, false);
    addHeader(5, L"Modified", SearchSort::Modified, false);
    UpdateSearchHeader();
}

void MainWindow::SortHitsBy(SearchSort sort) {
    if (m_searchSort == sort) {
        m_searchDescending = !m_searchDescending;
    } else {
        m_searchSort = sort;
        m_searchDescending =
            sort == SearchSort::Size || sort == SearchSort::Modified;
    }
    UpdateSearchHeader();
    StartQuery();
}

void MainWindow::ShowSearchColumns(muxc::Grid const& grid) {
    ShowColumn(grid, kSearchTypeColumn, kSearchTypeColumnWidth, !m_narrow);
}

void MainWindow::UpdateSearchHeader() {
    ShowSearchColumns(Find<muxc::Grid>(L"SearchHeader"));
    for (auto const& [sort, arrow] : m_searchArrows) {
        arrow.Visibility(sort == m_searchSort ? mux::Visibility::Visible
                                              : mux::Visibility::Collapsed);
        arrow.Glyph(m_searchDescending ? L"\uE70D" : L"\uE70E");
    }
}

// The places in the list of the location box.
std::vector<SearchLocation> MainWindow::SearchLocations() {
    std::vector<SearchLocation> locations;
    auto add = [&](std::wstring const& title, std::wstring const& key,
                   PCWSTR glyph) {
        bool known = std::any_of(
            locations.begin(), locations.end(),
            [&](SearchLocation const& other) {
                return _wcsicmp(other.key.c_str(), key.c_str()) == 0;
            });
        if (!key.empty() && !known)
            locations.push_back({title, key, glyph});
    };
    add(L"Current folder", m_explorerFolder, L"\uE838");
    if (!LocationRoots(L"*").empty())
        add(L"This PC (all drives)", L"*", L"\uE977");
    for (auto const& drive : m_drives)
        add(drive.name, drive.root, DriveGlyph(drive.type));
    add(L"Your user folder", KnownFolderPath(FOLDERID_Profile), L"\uE77B");
    add(L"Downloads", KnownFolderPath(FOLDERID_Downloads), L"\uE896");
    for (auto const& path : m_recentFolders)
        add(path, path, L"\uE8B7");
    return locations;
}

// What the location box shows when nothing is being typed.
std::wstring MainWindow::LocationText() {
    return m_searched.key == L"*" ? L"This PC (all drives)" : m_searched.key;
}

std::vector<std::wstring> MainWindow::LocationRoots(std::wstring const& key) {
    if (key != L"*")
        return {key};
    std::vector<std::wstring> roots;
    for (auto const& drive : m_drives) {
        if (drive.IsLocal())
            roots.push_back(drive.root);
    }
    return roots;
}

void MainWindow::ShowLocationMenu() {
    muxc::MenuFlyout menu;
    for (auto const& location : SearchLocations()) {
        muxc::MenuFlyoutItem entry;
        entry.Text(location.title);
        entry.Icon(MakeGlyph(location.glyph, 16));
        if (location.key != L"*" && location.key != location.title)
            entry.KeyboardAcceleratorTextOverride(location.key);
        entry.Click([this, key = location.key](auto&&, auto&&) {
            ChooseLocation(key);
        });
        menu.Items().Append(entry);
    }
    menu.Items().Append(muxc::MenuFlyoutSeparator());
    muxc::MenuFlyoutItem browse;
    browse.Text(L"Choose a folder\u2026");
    browse.Icon(MakeGlyph(L"\uE8DA", 16));
    // Later, when the menu has closed.
    browse.Click([this](auto&&, auto&&) {
        PostMessageW(m_hwnd, kMsgBrowse, (WPARAM)Section::Search, 0);
    });
    menu.Items().Append(browse);

    muxc::Primitives::FlyoutShowOptions options;
    options.Placement(
        muxc::Primitives::FlyoutPlacementMode::BottomEdgeAlignedRight);
    menu.ShowAt(Find<muxc::Button>(L"LocationList"), options);
}

// One of the places in the list, by its name or its path.
bool MainWindow::OpenKnownLocation(std::wstring const& text) {
    for (auto const& location : SearchLocations()) {
        if (_wcsicmp(location.title.c_str(), text.c_str()) != 0 &&
            _wcsicmp(location.key.c_str(), text.c_str()) != 0)
            continue;
        if (m_section == Section::Search) {
            ChooseLocation(location.key);
        } else if (location.key != L"*") {
            OpenInStorage(location.key);
        } else if (!m_scan && !m_deleteJob) {
            RememberFolder();
            ScanAllDrives();
        }
        return true;
    }
    return false;
}

// Opens what was typed in the location box.
void MainWindow::SubmitLocation() {
    std::wstring text(Find<muxc::TextBox>(L"LocationBox").Text());
    if (!OpenKnownLocation(text))
        CheckFolder(std::move(text), Section::Search);
}

// Looks for a typed folder. Doesn't wait for slow drives.
void MainWindow::CheckFolder(std::wstring text, Section section) {
    std::wstring path = ParseFolder(std::move(text));
    if (path.empty()) {
        ShowInfo(muxc::InfoBarSeverity::Warning, L"Enter the full path",
                 L"For example C:\\Users or %TEMP%.");
        return;
    }
    m_checkedSection = section;
    RunOnWorkerThread(
        [path, hwnd = m_hwnd, id = ++m_locationCheck]() {
            auto folder = std::make_unique<std::wstring>(ResolveFolder(path));
            if (PostMessageW(hwnd, kMsgLocationChecked, id,
                             (LPARAM)folder.get()))
                folder.release();
        },
        true);
}

void MainWindow::OnLocationChecked(UINT id, std::wstring const& path) {
    // Another location or tab may have been opened meanwhile.
    if (id != m_locationCheck || !m_source || m_section != m_checkedSection)
        return;
    bool search = m_checkedSection == Section::Search;
    if (path.empty()) {
        auto box = Find<muxc::TextBox>(search ? L"LocationBox" : L"AddressBox");
        ShowInfo(muxc::InfoBarSeverity::Error, L"This folder wasn't found",
                 std::wstring(box.Text()));
        return;
    }
    Find<muxc::InfoBar>(L"Info").IsOpen(false);
    if (search) {
        ChooseLocation(path);
        return;
    }
    CloseAddress();
    if (m_section == Section::Storage)
        m_list.Focus(mux::FocusState::Programmatic);
    OpenInStorage(path);
}

// Shows the path of the current folder in a text box.
void MainWindow::EditAddress() {
    if (!m_current || m_scan || m_dialog)
        return;
    auto box = Find<muxc::TextBox>(L"AddressBox");
    box.Text(NodePath(m_current));
    box.Visibility(mux::Visibility::Visible);
    Find<muxc::Border>(L"AddressBar").Visibility(mux::Visibility::Collapsed);
    box.Focus(mux::FocusState::Programmatic);
    box.SelectAll();
}

void MainWindow::CloseAddress() {
    Find<muxc::TextBox>(L"AddressBox").Visibility(mux::Visibility::Collapsed);
    Find<muxc::Border>(L"AddressBar").Visibility(mux::Visibility::Visible);
}

void MainWindow::SubmitAddress() {
    std::wstring text(Find<muxc::TextBox>(L"AddressBox").Text());
    // Without the text box, the keys go to the list again.
    if (OpenKnownLocation(text)) {
        CloseAddress();
        m_list.Focus(mux::FocusState::Programmatic);
    } else {
        CheckFolder(std::move(text), m_section);
    }
}

void MainWindow::BrowseForLocation() {
    if (m_modalDepth)
        return;
    m_modalDepth++;
    std::wstring path = BrowseForFolder(m_hwnd, L"Choose a folder to search");
    // The window may have been closed meanwhile.
    if (g_window != this)
        return;
    m_modalDepth--;
    if (!g_unloading && !path.empty())
        ChooseLocation(path);
}

void MainWindow::ChooseLocation(std::wstring const& key) {
    OpenLocation(key);
    Find<muxc::TextBox>(L"SearchBox").Focus(mux::FocusState::Programmatic);
}

void MainWindow::OpenLocation(std::wstring const& key) {
    if (_wcsicmp(key.c_str(), m_searched.key.c_str()) == 0) {
        UpdateSearchPage();
        return;
    }
    if (LocationRoots(key).empty())
        return;
    auto locations = SearchLocations();
    bool known = std::any_of(locations.begin(), locations.end(),
                             [&](SearchLocation const& location) {
                                 return _wcsicmp(location.key.c_str(),
                                                 key.c_str()) == 0;
                             });
    constexpr size_t kMaxRecentFolders = 6;
    if (!known) {
        m_recentFolders.insert(m_recentFolders.begin(), key);
        if (m_recentFolders.size() > kMaxRecentFolders)
            m_recentFolders.pop_back();
    }

    constexpr size_t kMaxHistory = 100;
    SearchedPlace next;
    next.key = key;
    next.back = m_searched.back;
    if (!m_searched.key.empty())
        next.back.push_back(m_searched.key);
    if (next.back.size() > kMaxHistory)
        next.back.erase(next.back.begin());
    ShowSearched(std::move(next));
}

// Reads the location first if that wasn't done yet, or if it should be done
// again. The search starts when that's done.
void MainWindow::ShowSearched(SearchedPlace next, bool read) {
    m_locationCheck++;
    CancelQuery();
    ClearHits();
    bool wasReading = m_reading != nullptr;
    if (m_reading)
        m_reading->Cancel();
    m_reading = nullptr;
    KillTimer(m_hwnd, kTimerReading);
    Find<muxc::ProgressRing>(L"SearchScanRing").IsActive(false);

    for (size_t i = m_searchTrees.size(); i-- > 0 && !next.folder && !read;) {
        auto const& tree = m_searchTrees[i];
        if (next.key == L"*") {
            if (tree->root->flags & kNodeAllDrives)
                next.folder = tree->root;
        } else if (!next.key.empty()) {
            next.folder = FindFolderNode(*tree, next.key);
        }
        if (next.folder)
            next.tree = tree;
    }
    if (next.key.empty() || (next.folder && !read)) {
        m_searched = std::move(next);
        m_searchedBefore = {};
    } else {
        // When another location is chosen while one is being read, canceling
        // still leads to the last one which was shown.
        if (!wasReading)
            m_searchedBefore = std::move(m_searched);
        next.tree = nullptr;
        next.folder = nullptr;
        m_searched = std::move(next);
        StartReading();
    }
    UpdateSearchPage();
    StartQuery();
    SyncFolderTree();
}

// Shows the drives and folders to choose from.
void MainWindow::ShowSearchHome() {
    m_searchHome = true;
    RequestDrives();
    ShowSearched({});
    m_revealPath.clear();
    SelectFolder(nullptr);
}

// Empty if there is none.
std::wstring MainWindow::SearchedParent() {
    if (m_searched.folder && m_searched.folder->parent)
        return FolderKey(m_searched.folder->parent);
    return ParentFolder(m_searched.key);
}

void MainWindow::SearchUp() {
    std::wstring parent = SearchedParent();
    if (!parent.empty())
        OpenLocation(parent);
}

// While the contents of the folder are shown, its subfolders open in the list
// too. Search results open in their own apps.
void MainWindow::OpenHit(Node* node) {
    std::wstring path = NodePath(node);
    if (m_contentsShown && node->IsFolder() && !(node->flags & kNodeLink)) {
        m_focusHits = true;
        OpenLocation(path);
    } else {
        OpenFile(path);
    }
}

void MainWindow::SearchBack() {
    SearchInHistory(true);
}

void MainWindow::SearchForward() {
    SearchInHistory(false);
}

void MainWindow::SearchInHistory(bool back) {
    SearchedPlace next;
    next.back = m_searched.back;
    next.forward = m_searched.forward;
    auto& from = back ? next.back : next.forward;
    auto& to = back ? next.forward : next.back;
    if (from.empty())
        return;
    next.key = from.back();
    from.pop_back();
    to.push_back(m_searched.key);
    ShowSearched(std::move(next));
}

// Shows the results, the progress of reading the location, or the choice of
// locations.
void MainWindow::UpdateSearchPage() {
    bool home = m_searched.key.empty();
    bool reading = m_reading && m_readingShown;
    auto show = [this](PCWSTR name, bool shown) {
        Find<mux::FrameworkElement>(name).Visibility(
            shown ? mux::Visibility::Visible : mux::Visibility::Collapsed);
    };
    show(L"SearchWelcomePage", home);
    show(L"SearchScanPage", reading);
    show(L"SearchResults", !home && !reading);
    if (home || m_reading) {
        ShowSearchMessage(L"");
        for (PCWSTR name : {L"SearchStatusLeft", L"SearchStatusRight"})
            Find<muxc::TextBlock>(name).Text(L"");
    }
    Find<muxc::Button>(L"SearchBackButton")
        .IsEnabled(!m_searched.back.empty());
    Find<muxc::Button>(L"SearchForwardButton")
        .IsEnabled(!m_searched.forward.empty());
    Find<muxc::Button>(L"SearchUpButton").IsEnabled(!SearchedParent().empty());
    Find<muxc::Button>(L"SearchRefreshButton").IsEnabled(!home);
    Find<muxc::TextBox>(L"LocationBox").Text(LocationText());
}

void MainWindow::StartReading() {
    auto roots = LocationRoots(m_searched.key);
    auto tree = std::make_shared<Tree>();
    std::vector<Node*> folders;
    if (m_searched.key == L"*") {
        folders = AddDriveNodes(*tree, roots);
    } else {
        tree->root = NewFolderNode(tree->NewArena(), roots[0], nullptr);
        folders.push_back(tree->root);
    }
    m_reading = std::make_shared<Scan>();
    m_reading->id = ++m_lastScanId;
    m_reading->notifyWnd = m_hwnd;
    m_reading->tree = tree;
    m_readingShown = false;
    m_deletedWhileReading.clear();
    UpdateReadingTitle();
    SetTimer(m_hwnd, kTimerReading, 100, nullptr);
    SetTimer(m_hwnd, kTimerFolderSizes, 400, nullptr);
    Scan::Start(m_reading, std::move(folders));
}

void MainWindow::UpdateReadingTitle() {
    std::wstring const& key = m_searched.key;
    std::wstring title = key == L"*" ? L"all drives" : key;
    uint64_t expected = 0;
    for (auto const& drive : m_drives) {
        bool same = _wcsicmp(drive.root.c_str(), key.c_str()) == 0;
        if (same)
            title = drive.name;
        if (same || (key == L"*" && drive.IsLocal()))
            expected += drive.total - drive.free;
    }
    // Another folder may have been read before.
    if (!expected) {
        if (m_searchedBefore.folder && m_searchedBefore.key == key)
            expected = m_searchedBefore.folder->allocated;
        else if (Place place = FindPlace(key);
                 place.folder && !place.tree->listed)
            expected = place.folder->allocated;
    }
    m_reading->expected = expected;
    BeginProgress(L"Search", L"Reading " + title, *m_reading);
}

// Back to what was shown before.
void MainWindow::CancelReading() {
    if (!m_reading)
        return;
    SearchedPlace before = std::move(m_searchedBefore);
    // Otherwise the next visit of the section would read the location again.
    if (before.key.empty())
        m_searchHome = true;
    ShowSearched(std::move(before));
    Find<muxc::TextBox>(L"SearchBox").Focus(mux::FocusState::Programmatic);
}

void MainWindow::Reread() {
    if (m_searched.key.empty() || m_reading)
        return;
    ShowSearched(m_searched, true);
}

void MainWindow::OnReadingDone() {
    auto tree = m_reading->tree;
    tree->scanDuration = GetTickCount64() - m_reading->startTime;
    Wh_Log(L"Read %llu files and %llu folders in %llu ms",
           m_reading->files.load(), m_reading->folders.load(),
           tree->scanDuration);
    m_reading = nullptr;
    m_searchedBefore = {};
    KillTimer(m_hwnd, kTimerReading);
    Find<muxc::ProgressRing>(L"SearchScanRing").IsActive(false);
    m_searched.tree = tree;
    m_searched.folder = tree->root;
    AddTree(m_searchTrees, tree, nullptr);
    constexpr size_t kMaxSearchTrees = 3;
    if (m_searchTrees.size() > kMaxSearchTrees)
        m_searchTrees.erase(m_searchTrees.begin());
    for (auto const& path : m_deletedWhileReading)
        RemoveFromSearch(path);
    m_deletedWhileReading.clear();
    UpdateSearchPage();
    UpdateSearchAfterDelete();
    UpdateFolderSizes();
}

bool MainWindow::UsesRegex() {
    auto checked = Find<muxc::CheckBox>(L"RegexBox").IsChecked();
    return checked && checked.Value();
}

void MainWindow::StartQuery() {
    KillTimer(m_hwnd, kTimerQuery);
    CancelQuery();
    UpdateSearchRing();
    // While the location is being read, the search waits for OnReadingDone.
    if (!m_searched.folder)
        return;

    SearchCriteria criteria;
    criteria.text = Find<muxc::TextBox>(L"SearchBox").Text();
    criteria.regex = UsesRegex();
    criteria.type =
        std::max(Find<muxc::ComboBox>(L"TypeBox").SelectedIndex(), 0);
    criteria.extensions = Find<muxc::TextBox>(L"ExtensionBox").Text();

    auto query = std::make_shared<SearchQuery>();
    query->contents = criteria.Empty();
    std::wstring message =
        query->contents ? std::wstring() : query->matcher.Prepare(criteria);
    if (!message.empty()) {
        ClearHits();
        ShowSearchMessage(message);
        UpdateSearchStatus();
        return;
    }
    query->id = ++m_lastQueryId;
    query->tree = m_searched.tree;
    query->folder = m_searched.folder;
    query->sort = m_searchSort;
    query->descending = m_searchDescending;
    query->showHidden = m_settings.showHidden;
    query->maxHits = m_settings.maxShownHits;
    std::wstring name;
    for (WCHAR c : m_settings.skippedFolders + L",") {
        if (c != L',' && c != L';') {
            name += c;
            continue;
        }
        StrTrimW(name.data(), L" \t\"\\");
        name.resize(wcslen(name.c_str()));
        if (!name.empty())
            query->skippedFolders.push_back(name);
        name.clear();
    }
    m_query = query;
    UpdateSearchRing();
    if (!RunOnWorkerThread([query, hwnd = m_hwnd]() {
            RunQuery(*query);
            PostMessageW(hwnd, kMsgQueryDone, query->id, 0);
        })) {
        m_query = nullptr;
        UpdateSearchRing();
    }
}

// The earlier results stay in the list until the next ones are there.
void MainWindow::CancelQuery() {
    if (m_query)
        m_query->canceled = true;
    m_query = nullptr;
}

void MainWindow::OnQueryDone(UINT id) {
    if (!m_query || m_query->id != id)
        return;
    auto query = std::move(m_query);
    m_query = nullptr;
    UpdateSearchRing();
    Wh_Log(L"Found %zu items in %llu ms", query->total, query->duration);

    // Otherwise the focus moves to the sidebar with the row that had it.
    if (auto xamlRoot = m_root.XamlRoot()) {
        auto focused = muxi::FocusManager::GetFocusedElement(xamlRoot);
        if (focused && FindAncestor<muxc::ListView>(focused) == m_searchList)
            m_focusHits = true;
    }

    // Before the rows change, as the list asks for them.
    m_searchRectangle.End();
    m_searchList.ItemsSource(nullptr);
    m_hits = std::move(query->hits);
    m_hitCount = query->total;
    m_contentsShown = query->contents;
    ShowHits();
    ShowSearchMessage(!query->error.empty() ? query->error
                      : !m_hits.empty()     ? L""
                      : !m_contentsShown    ? L"Nothing was found."
                      : (m_searched.folder->flags & kNodeDenied)
                          ? L"This folder can't be read."
                          : L"This folder is empty.");
    UpdateSearchStatus();
    if (m_focusHits && m_section == Section::Search) {
        // A row gets the focus, so there must be one already.
        m_searchList.UpdateLayout();
        m_searchList.Focus(mux::FocusState::Programmatic);
    }
    m_focusHits = false;
    if (query->scrollTo >= 0 && !m_hits.empty()) {
        int index = std::min(query->scrollTo, (int)m_hits.size() - 1);
        m_searchList.ScrollIntoView(m_searchList.Items().GetAt(index));
    }
}

void MainWindow::ShowHits() {
    std::vector<wf::IInspectable> items;
    items.reserve(m_hits.size());
    for (size_t i = 0; i < m_hits.size(); i++)
        items.push_back(winrt::box_value((int32_t)i));
    m_searchList.ItemsSource(
        winrt::single_threaded_vector<wf::IInspectable>(std::move(items)));
}

void MainWindow::ClearHits() {
    m_searchRectangle.End();
    m_searchList.ItemsSource(nullptr);
    m_hits.clear();
    m_hitCount = 0;
    UpdateSearchStatus();
}

void MainWindow::ShowSearchMessage(std::wstring const& text) {
    auto message = Find<muxc::TextBlock>(L"SearchMessage");
    message.Text(text);
    message.Visibility(text.empty() ? mux::Visibility::Collapsed
                                    : mux::Visibility::Visible);
}

void MainWindow::UpdateSearchRing() {
    Find<muxc::ProgressRing>(L"SearchRing").IsActive(m_query || m_deleteJob);
}

void MainWindow::UpdateSearchStatus() {
    auto selected = SelectedHits();
    Find<muxc::Button>(L"SearchShowButton").IsEnabled(selected.size() == 1);
    Find<muxc::Button>(L"SearchDeleteButton")
        .IsEnabled(!selected.empty() && !m_deleteJob &&
                   !(selected[0]->parent->flags & kNodeAllDrives));
    if (!m_searched.folder)
        return;
    std::wstring left;
    if (m_hitCount) {
        left = m_contentsShown
                   ? FormatCountOf(m_hitCount, L"item", L"items")
                   : FormatCountOf(m_hitCount, L"result", L"results");
        if (m_hitCount > m_hits.size())
            left += L" (the first " + FormatCount(m_hits.size()) + L" shown)";
        if (!selected.empty()) {
            uint64_t size = 0;
            for (Node const* node : selected)
                size += node->size;
            left += L"    " + FormatCount(selected.size()) +
                    L" selected \u00B7 " + FormatSize(size);
        }
    }
    Find<muxc::TextBlock>(L"SearchStatusLeft").Text(left);

    Node const* root = m_searched.folder;
    std::wstring right = FormatCountOf(root->files, L"file", L"files") +
                         L" \u00B7 " +
                         FormatCountOf(root->folders, L"folder", L"folders");
    if (root->denied) {
        right += L" \u00B7 " +
                 FormatCountOf(root->denied, L"folder", L"folders") +
                 L" couldn't be read";
    }
    right += L" \u00B7 read in " +
             (m_searched.tree->scanDuration < 1000
                  ? L"less than 1 s"
                  : FormatDuration(m_searched.tree->scanDuration));
    Find<muxc::TextBlock>(L"SearchStatusRight").Text(right);
}

void MainWindow::FillHit(
    muxc::ContainerContentChangingEventArgs const& args) {
    int index = args.ItemIndex();
    if (args.InRecycleQueue() || index < 0 || index >= (int)m_hits.size())
        return;
    auto container = args.ItemContainer();
    container.HorizontalContentAlignment(mux::HorizontalAlignment::Stretch);
    Node const* node = m_hits[index];
    FileType const& type = TypeOf(node);
    std::wstring folder = NodePath(node->parent);
    mux::Automation::AutomationProperties::SetName(
        container, std::wstring(node->Name()) + L", " + folder);
    if (m_gridView) {
        args.Handled(true);
        std::wstring details =
            folder + L"\n" + type.name + L", " + FormatSize(node->size);
        if (node->modified)
            details += L"\nModified " + FormatFileTime(node->modified);
        FillTile(container, node, node->size, details, -1);
        return;
    }
    container.Padding({16, 0, 20, 0});
    auto grid = container.ContentTemplateRoot().try_as<muxc::Grid>();
    if (!grid)
        return;
    args.Handled(true);
    SizeRow(container, grid, 34);
    ShowSearchColumns(grid);

    auto cells = grid.Children();
    auto icon = cells.GetAt(0).as<muxc::Image>();
    icon.Source(type.icon);
    icon.Opacity((node->flags & kNodeHidden) ? 0.5 : 1);
    auto setText = [&](uint32_t cell, std::wstring_view text) {
        cells.GetAt(cell).as<muxc::TextBlock>().Text(winrt::hstring{text});
    };
    setText(1, node->Name());
    setText(2, folder);
    setText(3, FormatSize(node->size));
    setText(4, type.name);
    setText(5, FormatFileTime(node->modified));
}

std::vector<Node*> MainWindow::SelectedHits() {
    return SelectedIn(m_searchList, m_hits);
}

void MainWindow::CopyPaths(std::vector<Node*> const& nodes) {
    std::wstring text;
    for (Node const* node : nodes) {
        if (!text.empty())
            text += L"\r\n";
        text += NodePath(node);
    }
    CopyToClipboard(m_hwnd, text);
}

void MainWindow::ShowHitMenu(muxi::ContextRequestedEventArgs const& args) {
    auto item = FindAncestor<muxc::ListViewItem>(args.OriginalSource());
    int index = item ? m_searchList.IndexFromContainer(item) : -1;
    if (index < 0 || index >= (int)m_hits.size())
        return;
    args.Handled(true);
    if (!item.IsSelected())
        m_searchList.SelectedIndex(index);
    auto hits = SelectedHits();
    if (hits.empty())
        return;
    bool single = hits.size() == 1;

    // The results can change while the menu is open, so the actions look at the
    // selection again.
    muxc::MenuFlyout menu;
    auto add = [this, &menu](PCWSTR text, PCWSTR glyph, bool enabled,
                             std::function<void(std::vector<Node*>)> action) {
        muxc::MenuFlyoutItem entry;
        entry.Text(text);
        entry.Icon(MakeGlyph(glyph, 16));
        entry.IsEnabled(enabled);
        entry.Click([this, action = std::move(action)](auto&&, auto&&) {
            auto hits = SelectedHits();
            if (!hits.empty())
                action(std::move(hits));
        });
        menu.Items().Append(entry);
    };
    add(L"Open", L"\uE8E5", single,
        [this](std::vector<Node*> hits) { OpenHit(hits[0]); });
    add(L"Show in File Explorer", L"\uE838", single,
        [](std::vector<Node*> hits) {
            ShowInFileExplorer(NodePath(hits[0]));
        });
    add(single ? L"Copy path" : L"Copy paths", L"\uE8C8", true,
        [this](std::vector<Node*> hits) { CopyPaths(hits); });
    if (single && hits[0]->IsFolder() && !(hits[0]->flags & kNodeLink)) {
        add(L"Analyze storage", L"\uEDA2", !m_deleteJob,
            [this](std::vector<Node*> hits) {
                OpenInStorage(NodePath(hits[0]), true);
            });
    }
    add(L"Properties", L"\uE946", single, [this](std::vector<Node*> hits) {
        SHObjectProperties(m_hwnd, SHOP_FILEPATH, NodePath(hits[0]).c_str(),
                           nullptr);
    });
    menu.Items().Append(muxc::MenuFlyoutSeparator());
    bool drives = hits[0]->parent->flags & kNodeAllDrives;
    add(L"Delete", L"\uE74D", !drives && !m_deleteJob,
        [this](std::vector<Node*>) { AskToDeleteHits(false); });

    wf::Point position{};
    muxc::Primitives::FlyoutShowOptions options;
    if (args.TryGetPosition(m_searchList, position)) {
        options.Position(position);
        menu.ShowAt(m_searchList, options);
    } else {
        // The menu key.
        menu.ShowAt(item, options);
    }
}

void MainWindow::AskToDeleteHits(bool permanently) {
    if (m_dialog || m_deleteJob)
        return;
    auto hits = SelectedHits();
    if (hits.empty())
        return;
    if (m_scan) {
        ShowInfo(muxc::InfoBarSeverity::Informational,
                 L"Storage is being analyzed",
                 L"You can delete files and folders when it's done.");
        return;
    }
    // Unlike the contents of a folder, the results can have both a folder and
    // things inside of it, which are deleted together with it.
    std::unordered_set<Node const*> selected(hits.begin(), hits.end());
    std::vector<DeleteJob::Item> targets;
    for (Node const* node : hits) {
        // Deleted already, but the list isn't updated yet.
        bool skip = node->flags & kNodeRemoved;
        for (Node const* parent = node->parent; parent && !skip;
             parent = parent->parent)
            skip = (parent->flags & kNodeRemoved) || selected.contains(parent);
        if (skip)
            continue;
        DeleteJob::Item target;
        target.path = NodePath(node);
        target.name = node->Name();
        target.size = node->allocated;
        target.items = node->Items();
        targets.push_back(std::move(target));
    }
    AskToDelete(std::move(targets), permanently);
}

////////////////////////////////////////////////////////////////////////////////
// The table and the grid view.

// Calls the function with the chosen column. The active one has an arrow.
template <typename T>
void ShowSortMenu(muxc::Button const& button,
                  std::initializer_list<std::pair<PCWSTR, T>> columns,
                  T active,
                  bool descending,
                  std::function<void(T)> choose) {
    muxc::MenuFlyout menu;
    for (auto const& [title, column] : columns) {
        muxc::MenuFlyoutItem entry;
        entry.Text(title);
        if (column == active)
            entry.Icon(MakeGlyph(descending ? L"\uE74B" : L"\uE74A", 16));
        entry.Click(
            [choose, column](auto&&, auto&&) { choose(column); });
        menu.Items().Append(entry);
    }
    menu.ShowAt(button);
}

void MainWindow::BuildViewButtons() {
    m_gridView = Wh_GetIntValue(L"gridView", 0) != 0;
    for (PCWSTR name : {L"SearchTable", L"StorageTable"})
        Find<muxc::RadioButton>(name).Checked(
            [this](auto&&, auto&&) { SetGridView(false); });
    for (PCWSTR name : {L"SearchGrid", L"StorageGrid"})
        Find<muxc::RadioButton>(name).Checked(
            [this](auto&&, auto&&) { SetGridView(true); });

    // The grid has no column headers to click.
    Find<muxc::Button>(L"SearchSort")
        .Click([this](wf::IInspectable const& sender, auto&&) {
            ShowSortMenu<SearchSort>(sender.as<muxc::Button>(),
                                     {{L"Name", SearchSort::Name},
                                      {L"Folder", SearchSort::Folder},
                                      {L"Size", SearchSort::Size},
                                      {L"Type", SearchSort::Type},
                                      {L"Modified", SearchSort::Modified}},
                                     m_searchSort, m_searchDescending,
                                     [this](SearchSort sort) {
                                         SortHitsBy(sort);
                                     });
        });
    Find<muxc::Button>(L"StorageSort")
        .Click([this](wf::IInspectable const& sender, auto&&) {
            ShowSortMenu<SortColumn>(sender.as<muxc::Button>(),
                                     {{L"Name", SortColumn::Name},
                                      {L"On disk", SortColumn::Allocated},
                                      {L"Size", SortColumn::Size},
                                      {L"Items", SortColumn::Items},
                                      {L"Type", SortColumn::Type},
                                      {L"Modified", SortColumn::Modified}},
                                     ShownSortColumn(), m_sortDescending,
                                     [this](SortColumn column) {
                                         SortBy(column);
                                     });
        });
    ApplyView();
}

void MainWindow::SetGridView(bool grid) {
    if (grid == m_gridView)
        return;
    m_gridView = grid;
    Wh_SetIntValue(L"gridView", grid);
    ResetView();
}

void MainWindow::SetCompact(bool compact) {
    if (compact == m_settings.compact)
        return;
    m_settings.compact = compact;
    Wh_SetIntValue(L"compact", compact);
    ResetView();
    RefreshFolderRows();
}

// Creates the items of the lists again, and keeps what's selected.
void MainWindow::ResetView() {
    auto selected = SelectedNodes();
    auto selectedHits = SelectedHits();
    m_rectangle.End();
    m_searchRectangle.End();
    m_list.ItemsSource(nullptr);
    m_searchList.ItemsSource(nullptr);
    ApplyView();
    RebuildRows(selected.empty() ? nullptr : selected[0]);
    ShowHits();
    auto hit = selectedHits.empty()
                   ? m_hits.end()
                   : std::find(m_hits.begin(), m_hits.end(), selectedHits[0]);
    if (hit != m_hits.end()) {
        m_searchList.SelectedIndex((int)(hit - m_hits.begin()));
        m_searchList.ScrollIntoView(m_searchList.SelectedItem());
    }
    UpdateSearchStatus();
}

// While the lists are empty.
void MainWindow::ApplyView() {
    // If one wasn't checked, this calls SetGridView, which then does nothing.
    for (PCWSTR name : {m_gridView ? L"SearchGrid" : L"SearchTable",
                        m_gridView ? L"StorageGrid" : L"StorageTable"})
        Find<muxc::RadioButton>(name).IsChecked(true);

    auto resource = [this](PCWSTR key) {
        return m_root.Resources().Lookup(BoxString(key));
    };
    auto panel = resource(!m_gridView          ? L"ListPanel"
                          : m_settings.compact ? L"CompactTilePanel"
                                               : L"TilePanel")
                     .as<muxc::ItemsPanelTemplate>();
    m_list.ItemsPanel(panel);
    m_searchList.ItemsPanel(panel);
    m_list.ItemTemplate(
        resource(m_gridView ? L"Tile" : L"Row").as<mux::DataTemplate>());
    m_searchList.ItemTemplate(
        resource(m_gridView ? L"Tile" : L"SearchRow").as<mux::DataTemplate>());
    auto visible = [](bool shown) {
        return shown ? mux::Visibility::Visible : mux::Visibility::Collapsed;
    };
    double padding = m_settings.compact ? 0 : 4;
    for (PCWSTR name : {L"HeaderBar", L"SearchHeaderBar"}) {
        auto header = Find<muxc::Border>(name);
        header.Visibility(visible(!m_gridView));
        header.Padding({16, padding, 20, padding});
    }
    for (PCWSTR name : {L"SearchSort", L"StorageSort"})
        Find<muxc::Button>(name).Visibility(visible(m_gridView));
}

// Hides the less important columns when there's no room for all of them.
void MainWindow::UpdateNarrow() {
    bool narrow = Find<muxc::Grid>(L"Main").ActualWidth() < kNarrowWidth;
    if (narrow == m_narrow)
        return;
    m_narrow = narrow;
    ShowColumns(Find<muxc::Grid>(L"Header"));
    ShowSearchColumns(Find<muxc::Grid>(L"SearchHeader"));
    if (m_gridView)
        return;
    auto update = [](muxc::ListView const& list, auto const& showColumns) {
        auto panel = list.ItemsPanelRoot();
        if (!panel)
            return;
        for (auto const& child : panel.Children()) {
            auto row = child.try_as<muxc::ListViewItem>();
            auto root = row ? row.ContentTemplateRoot() : nullptr;
            if (auto grid = root ? root.try_as<muxc::Grid>() : nullptr)
                showColumns(grid);
        }
    };
    update(m_list, [this](muxc::Grid const& grid) { ShowColumns(grid); });
    update(m_searchList,
           [this](muxc::Grid const& grid) { ShowSearchColumns(grid); });
}

////////////////////////////////////////////////////////////////////////////////
// The folder tree in the sidebar.

void MainWindow::BuildFolderTree() {
    m_folderList = Find<muxc::ListView>(L"FolderTree");
    m_folderSource =
        winrt::single_threaded_observable_vector<wf::IInspectable>();
    m_folderList.ItemsSource(m_folderSource);
    m_folderList.ContainerContentChanging(
        [this](auto&&, muxc::ContainerContentChangingEventArgs const& args) {
            int index = args.ItemIndex();
            SetUpFolderRow(args, index >= 0 && index < (int)m_folderRows.size()
                                     ? m_folderRows[index]
                                     : nullptr);
        });
    // Later, when the list has scrolled to the folder.
    m_folderList.SelectionChanged([this](auto&&, auto&&) {
        PostMessageW(m_hwnd, kMsgFolderSelected, 0, 0);
    });
    m_folderList.Loaded([this](auto&&, auto&&) {
        if (m_folderScroller)
            return;
        m_folderScroller = FindScroller(m_folderList);
        if (m_folderScroller)
            m_folderScroller.ViewChanged(
                [this](auto&&, auto&&) { UpdatePinnedFolder(); });
    });

    m_pinnedList = Find<muxc::ListView>(L"PinnedFolder");
    m_pinnedList.ContainerContentChanging(
        [this](auto&&, muxc::ContainerContentChangingEventArgs const& args) {
            SetUpFolderRow(args, FolderById(m_pinnedId));
        });
    m_pinnedList.ItemClick([this](auto&&, auto&&) {
        auto* item = FolderById(m_pinnedId);
        if (!item)
            return;
        OpenFolder(item->path);
        auto found = std::find(m_folderRowIds.begin(), m_folderRowIds.end(),
                               m_pinnedId);
        if (found != m_folderRowIds.end())
            m_folderList.ScrollIntoView(
                m_folderSource.GetAt(
                    (uint32_t)(found - m_folderRowIds.begin())),
                muxc::ScrollIntoViewAlignment::Leading);
    });
    // Not for the selection, which also follows the folder that's shown.
    m_folderList.ItemClick(
        [this](auto&&, muxc::ItemClickEventArgs const& args) {
            if (auto* item = FolderById(
                    winrt::unbox_value<int32_t>(args.ClickedItem())))
                OpenFolder(item->path);
        });
    for (auto const& list : {m_folderList, m_pinnedList}) {
        list.DoubleTapped(
            [this](auto&&, muxi::DoubleTappedRoutedEventArgs const& args) {
                if (FindAncestor<muxc::Button>(args.OriginalSource()))
                    return;
                if (auto* item = FolderAt(args.OriginalSource())) {
                    args.Handled(true);
                    SetFolderExpanded(*item, !item->expanded);
                }
            });
        list.ContextRequested(
            [this](auto&&, muxi::ContextRequestedEventArgs const& args) {
                ShowFolderMenu(args);
            });
    }
    m_folderList.PreviewKeyDown(
        [this](auto&&, muxi::KeyRoutedEventArgs const& args) {
            OnFolderKey(args);
        });
}

void MainWindow::SetUpFolderRow(
    muxc::ContainerContentChangingEventArgs const& args,
    TreeFolder const* item) {
    if (args.InRecycleQueue() || !item)
        return;
    args.Handled(true);
    FillFolderRow(args.ItemContainer(), *item);
}

std::unique_ptr<TreeFolder> MainWindow::NewTreeFolder(
    TreeFolder* parent,
    std::wstring const& path,
    std::wstring const& name) {
    auto item = std::make_unique<TreeFolder>();
    item->id = ++m_lastFolderId;
    item->path = path;
    item->name = name;
    item->parent = parent;
    item->depth = parent ? parent->depth + 1 : 0;
    return item;
}

// The drives. The ones which are there already stay expanded.
void MainWindow::RebuildFolderRoots() {
    DWORD mask = GetLogicalDrives();
    std::erase_if(m_folderRoots, [&](std::unique_ptr<TreeFolder> const& root) {
        return !(mask & (1u << (root->path[0] - L'A')));
    });
    for (auto const& drive : m_drives) {
        auto found = std::find_if(m_folderRoots.begin(), m_folderRoots.end(),
                                  [&](std::unique_ptr<TreeFolder> const& root) {
                                      return root->path == drive.root;
                                  });
        if (found == m_folderRoots.end()) {
            m_folderRoots.push_back(
                NewTreeFolder(nullptr, drive.root, drive.name));
            found = m_folderRoots.end() - 1;
        }
        TreeFolder& root = **found;
        root.name = drive.name;
        root.driveType = drive.type;
        root.driveTotal = drive.total;
        root.sized = true;
        root.allocated = drive.total - drive.free;
        root.share = drive.total ? (double)root.allocated / drive.total : 0;
    }
    std::sort(m_folderRoots.begin(), m_folderRoots.end(),
              [](auto const& a, auto const& b) { return a->path < b->path; });
    SyncFolderRows();
    ContinueReveal();
}

// Null if the folder is gone by now.
TreeFolder* MainWindow::FolderById(int id) {
    auto find = [id](auto&& self, auto const& items) -> TreeFolder* {
        for (auto const& item : items) {
            if (item->id == id)
                return item.get();
            if (auto* found = self(self, item->children))
                return found;
        }
        return nullptr;
    };
    return find(find, m_folderRoots);
}

// Null if the folder wasn't listed yet.
TreeFolder* MainWindow::FolderByPath(std::wstring_view path) {
    auto const* items = &m_folderRoots;
    while (true) {
        auto found = std::find_if(items->begin(), items->end(),
                                  [&](std::unique_ptr<TreeFolder> const& item) {
                                      return IsSameOrInside(path, item->path);
                                  });
        if (found == items->end())
            return nullptr;
        if (IsSameOrInside((*found)->path, path))
            return found->get();
        items = &(*found)->children;
    }
}

// The folder of an element in the list.
TreeFolder* MainWindow::FolderAt(wf::IInspectable const& element) {
    auto container = FindAncestor<muxc::ListViewItem>(element);
    if (container && m_pinnedList.IndexFromContainer(container) >= 0)
        return FolderById(m_pinnedId);
    int index = container ? m_folderList.IndexFromContainer(container) : -1;
    return index >= 0 && index < (int)m_folderRows.size() ? m_folderRows[index]
                                                          : nullptr;
}

TreeFolder* MainWindow::SelectedFolder() {
    int index = m_folderList.SelectedIndex();
    return index >= 0 && index < (int)m_folderRows.size() ? m_folderRows[index]
                                                          : nullptr;
}

// Reads the names of the subfolders. Doesn't wait for slow drives.
void MainWindow::ListFolder(TreeFolder& item) {
    if (item.listing)
        return;
    item.listing = RunOnWorkerThread(
        [listings = m_folderListings, hwnd = m_hwnd, id = item.id,
         path = item.path]() {
            FolderListing listing{id, ListSubfolders(path)};
            std::sort(listing.folders.begin(), listing.folders.end(),
                      [](FolderListing::Folder const& a,
                         FolderListing::Folder const& b) {
                          return CompareNames(a.name, b.name) < 0;
                      });
            {
                std::lock_guard<std::mutex> lock(listings->mutex);
                listings->done.push_back(std::move(listing));
            }
            PostMessageW(hwnd, kMsgFoldersListed, 0, 0);
        },
        true);
}

// The expanded folders from a folder on, when their contents have changed.
void MainWindow::ListFoldersAgain(std::wstring const& path) {
    auto list = [this](auto&& self, TreeFolder& item) -> void {
        if (item.expanded)
            ListFolder(item);
        else
            item.leaf = false;
        for (auto const& child : item.children)
            self(self, *child);
    };
    if (path.empty()) {
        for (auto const& root : m_folderRoots)
            list(list, *root);
    } else if (auto* item = FolderByPath(path)) {
        list(list, *item);
    }
}

void MainWindow::OnFoldersListed() {
    std::vector<FolderListing> done;
    {
        std::lock_guard<std::mutex> lock(m_folderListings->mutex);
        done.swap(m_folderListings->done);
    }
    for (auto const& listing : done) {
        auto* item = FolderById(listing.id);
        if (!item)
            continue;
        item->listing = false;
        // The subfolders which are still there stay expanded.
        std::unordered_map<std::wstring, std::unique_ptr<TreeFolder>> known;
        for (auto& child : item->children)
            known.emplace(child->name, std::move(child));
        item->children.clear();
        for (auto const& folder : listing.folders) {
            auto found = known.find(folder.name);
            item->children.push_back(
                found != known.end() && found->second
                    ? std::move(found->second)
                    : NewTreeFolder(item, JoinPath(item->path, folder.name),
                                    folder.name));
            item->children.back()->hidden = folder.hidden;
        }
        item->leaf = item->children.empty();
        if (item->leaf)
            item->expanded = false;
        // Before the subfolders which are gone are freed with the map.
        SyncFolderRows();
    }
    UpdateFolderSizes();
    ContinueReveal();
}

// By the user: the sizes of the subfolders are counted if they aren't known and
// that's turned on.
void MainWindow::SetFolderExpanded(TreeFolder& item, bool expanded) {
    if (item.leaf || item.expanded == expanded)
        return;
    item.expanded = expanded;
    if (expanded) {
        ListFolder(item);
        if (m_settings.countExpanded)
            CountExpandedFolder(item);
    }
    SyncFolderRows();
    UpdateFolderSizes();
}

void MainWindow::RemoveTreeFolder(std::wstring const& path) {
    auto* item = FolderByPath(path);
    if (!item || !item->parent)
        return;
    TreeFolder* parent = item->parent;
    auto& siblings = parent->children;
    auto found = std::find_if(siblings.begin(), siblings.end(),
                              [item](std::unique_ptr<TreeFolder> const& other) {
                                  return other.get() == item;
                              });
    // Freed when the list no longer has it.
    auto removed = std::move(*found);
    siblings.erase(found);
    if (siblings.empty()) {
        parent->leaf = true;
        parent->expanded = false;
    }
    SyncFolderRows();
}

// Makes the list show the folders as they are expanded now. Only what changed
// is replaced, so the list keeps its position and its selection.
void MainWindow::SyncFolderRows() {
    std::vector<TreeFolder*> rows;
    // The folder which is open has a row in any case.
    std::wstring shown = ShownFolder();
    auto add = [&](auto&& self, auto const& items) -> void {
        for (auto const& item : items) {
            if (item->hidden && !m_settings.showHidden &&
                !IsSameOrInside(shown, item->path))
                continue;
            rows.push_back(item.get());
            if (item->expanded)
                self(self, item->children);
        }
    };
    add(add, m_folderRoots);

    auto const& before = m_folderRowIds;
    size_t common = std::min(before.size(), rows.size());
    size_t start = 0, end = 0;
    while (start < common && before[start] == rows[start]->id)
        start++;
    while (end < common - start &&
           before[before.size() - 1 - end] == rows[rows.size() - 1 - end]->id)
        end++;
    size_t removed = before.size() - start - end;
    size_t added = rows.size() - start - end;

    auto* selected = SelectedFolder();
    int selectedId =
        selected ? m_folderRowIds[m_folderList.SelectedIndex()] : 0;
    m_folderRows = std::move(rows);
    m_folderRowIds.clear();
    for (TreeFolder const* item : m_folderRows)
        m_folderRowIds.push_back(item->id);

    constexpr size_t kMaxSingleChanges = 200;
    if (removed + added > kMaxSingleChanges) {
        std::vector<wf::IInspectable> ids;
        ids.reserve(m_folderRowIds.size());
        for (int id : m_folderRowIds)
            ids.push_back(winrt::box_value((int32_t)id));
        m_folderSource.ReplaceAll(ids);
        auto found = std::find(m_folderRowIds.begin(), m_folderRowIds.end(),
                               selectedId);
        if (found != m_folderRowIds.end())
            m_folderList.SelectedIndex((int)(found - m_folderRowIds.begin()));
    } else {
        for (size_t i = 0; i < removed; i++)
            m_folderSource.RemoveAt((uint32_t)start);
        for (size_t i = start; i < start + added; i++)
            m_folderSource.InsertAt(
                (uint32_t)i, winrt::box_value((int32_t)m_folderRowIds[i]));
    }
    RefreshFolderRows();
}

// The rows on screen. Others are filled when they are scrolled into view.
void MainWindow::RefreshFolderRows() {
    auto panel = m_folderList.ItemsPanelRoot();
    if (!panel)
        return;
    for (auto const& child : panel.Children()) {
        auto container = child.try_as<muxc::ListViewItem>();
        if (!container)
            continue;
        if (auto* item = FolderAt(container))
            FillFolderRow(container, *item);
    }
    UpdatePinnedFolder();
}

// Keeps the drive visible whose folders the list is scrolled to.
void MainWindow::UpdatePinnedFolder() {
    auto panel = m_folderList.ItemsPanelRoot();
    auto rows = panel ? panel.try_as<muxc::ItemsStackPanel>() : nullptr;
    int first = rows ? rows.FirstVisibleIndex() : -1;
    TreeFolder* drive = nullptr;
    if (m_folderScroller && m_folderScroller.VerticalOffset() > 0 &&
        first >= 0 && first < (int)m_folderRows.size()) {
        drive = m_folderRows[first];
        while (drive->parent)
            drive = drive->parent;
    }
    Find<muxc::Border>(L"PinnedBar")
        .Visibility(drive ? mux::Visibility::Visible
                          : mux::Visibility::Collapsed);
    if (!drive)
        return;
    if (drive->id != m_pinnedId || !m_pinnedList.Items().Size()) {
        m_pinnedId = drive->id;
        m_pinnedList.Items().Clear();
        m_pinnedList.Items().Append(winrt::box_value((int32_t)drive->id));
    } else if (auto container = m_pinnedList.ContainerFromIndex(0)) {
        FillFolderRow(container.as<muxc::ListViewItem>(), *drive);
    }
    m_pinnedList.SelectedIndex(SelectedFolder() == drive ? 0 : -1);
}

// Scrolls a bit further if the selected folder is below the pinned drive.
void MainWindow::UncoverSelectedFolder() {
    auto* item = SelectedFolder();
    if (!item || item->IsDrive() || !m_folderScroller)
        return;
    m_folderList.UpdateLayout();
    auto container =
        m_folderList.ContainerFromIndex(m_folderList.SelectedIndex());
    auto row = container ? container.try_as<mux::FrameworkElement>() : nullptr;
    if (!row)
        return;
    double top = row.TransformToVisual(m_folderList).TransformPoint({0, 0}).Y;
    double height = row.ActualHeight();
    if (top > -height && top < height)
        m_folderScroller.ChangeView(
            nullptr, m_folderScroller.VerticalOffset() - (height - top),
            nullptr, true);
}

void MainWindow::FillFolderRow(
    muxc::Primitives::SelectorItem const& container,
    TreeFolder const& item) {
    auto root = container.ContentTemplateRoot();
    auto grid = root ? root.try_as<muxc::Grid>() : nullptr;
    if (!grid)
        return;
    container.HorizontalContentAlignment(mux::HorizontalAlignment::Stretch);
    SizeRow(container, grid, 36);
    container.Padding({4, 0, 12, 0});
    grid.Margin({item.depth * kFolderIndent, 0, 0, 0});

    auto cells = grid.Children();
    auto chevron = cells.GetAt(0).as<muxc::Button>();
    // Rows are reused for other folders, so the handler looks for the folder.
    if (!chevron.Tag()) {
        chevron.Tag(winrt::box_value(true));
        chevron.Click([this](wf::IInspectable const& sender, auto&&) {
            if (auto* item = FolderAt(sender))
                SetFolderExpanded(*item, !item->expanded);
        });
    }
    chevron.Content().as<muxc::FontIcon>().Glyph(item.expanded ? L"\uE70D"
                                                               : L"\uE76C");
    chevron.Visibility(item.leaf ? mux::Visibility::Collapsed
                                 : mux::Visibility::Visible);
    mux::Automation::AutomationProperties::SetName(
        chevron, item.expanded ? L"Collapse" : L"Expand");

    auto icon = cells.GetAt(1).as<muxc::Image>();
    icon.Source(
        TypeFor(item.IsDrive() ? item.path : L"\\", true, item.IsDrive()).icon);
    icon.Opacity(item.hidden ? 0.5 : 1);
    cells.GetAt(2).as<muxc::TextBlock>().Text(item.name);

    std::wstring size;
    if (item.sized)
        size = item.counting && !item.allocated ? L"\u2026"
                                                : FormatSize(item.allocated);
    auto sizeText = cells.GetAt(3).as<muxc::TextBlock>();
    sizeText.Text(size);
    sizeText.Opacity(item.counting ? 0.6 : 1);
    auto usage = cells.GetAt(4).as<muxc::Grid>();
    usage.Visibility(item.sized && item.share >= 0
                         ? mux::Visibility::Visible
                         : mux::Visibility::Collapsed);
    double share = std::clamp(item.share, 0.0, 1.0);
    auto columns = usage.ColumnDefinitions();
    columns.GetAt(0).Width({share, mux::GridUnitType::Star});
    columns.GetAt(1).Width({1 - share, mux::GridUnitType::Star});

    std::wstring details = item.path;
    if (item.IsDrive()) {
        details += L"\n" + FormatSize(item.allocated) + L" used of " +
                   FormatSize(item.driveTotal);
    } else if (item.sized) {
        details += L"\n" + FormatSize(item.allocated) + L" on disk";
        if (item.share >= 0)
            details +=
                L", " + FormatPercent(share) + L" of " + item.parent->name;
        details += L"\n" + FormatCountOf(item.items, L"item", L"items");
        if (item.counting)
            details += L", still counting";
    }
    muxc::ToolTipService::SetToolTip(container, BoxString(details));
    mux::Automation::AutomationProperties::SetName(
        container, size.empty() ? item.name : item.name + L", " + size);
}

void MainWindow::SelectFolder(TreeFolder const* item) {
    auto found = std::find(m_folderRows.begin(), m_folderRows.end(), item);
    if (!item || found == m_folderRows.end()) {
        m_folderList.SelectedIndex(-1);
        return;
    }
    int index = (int)(found - m_folderRows.begin());
    if (m_folderList.SelectedIndex() == index)
        return;
    m_folderList.SelectedIndex(index);
    m_folderList.ScrollIntoView(m_folderSource.GetAt(index));
}

// The path, "*" for all drives, or empty without a folder.
std::wstring MainWindow::ShownFolder() {
    if (m_section == Section::Search)
        return m_searched.key;
    return m_current ? FolderKey(m_current) : std::wstring();
}

// Selects the folder which is shown, and expands its parents. This only lists
// them, without counting sizes. If the section has no folder, the tree stays as
// it is in the other section.
void MainWindow::SyncFolderTree() {
    std::wstring key = ShownFolder();
    if (key.empty())
        return;
    if (key == L"*") {
        m_revealPath.clear();
        SelectFolder(nullptr);
    } else {
        m_revealPath = key;
        ContinueReveal();
    }
}

// Goes on when the drives or the next parent folder have been listed.
void MainWindow::ContinueReveal() {
    if (m_revealPath.empty())
        return;
    auto const* items = &m_folderRoots;
    TreeFolder* item = nullptr;
    bool changed = false;
    while (true) {
        auto found = std::find_if(items->begin(), items->end(),
                                  [&](std::unique_ptr<TreeFolder> const& next) {
                                      return IsSameOrInside(m_revealPath,
                                                            next->path);
                                  });
        // Not one of the drives, or a folder which isn't in the list.
        if (found == items->end())
            break;
        item = found->get();
        if (IsSameOrInside(item->path, m_revealPath))
            break;
        if (item->leaf)
            break;
        if (!item->expanded) {
            item->expanded = true;
            changed = true;
        }
        if (item->children.empty()) {
            ListFolder(*item);
            if (!item->listing)
                break;
            if (changed)
                SyncFolderRows();
            return;
        }
        items = &item->children;
    }
    if (changed || !m_settings.showHidden)
        SyncFolderRows();
    // The drives may still be missing.
    if (!item)
        return;
    m_revealPath.clear();
    SelectFolder(item);
    if (changed)
        UpdateFolderSizes();
}

// Takes the sizes from what was scanned for the results, for the search or for
// the folder tree itself, also while that's still running.
void MainWindow::UpdateFolderSizes() {
    auto find = [this](std::wstring const& path) -> std::pair<Node*, bool> {
        if (m_tree && !m_tree->listed) {
            if (Node* node = FindFolderNode(*m_tree, path))
                return {node, m_scan != nullptr};
        }
        for (size_t i = m_trees.size(); i-- > 0;) {
            if (Node* node = FindFolderNode(*m_trees[i], path))
                return {node, false};
        }
        for (size_t i = m_searchTrees.size(); i-- > 0;) {
            if (Node* node = FindFolderNode(*m_searchTrees[i], path))
                return {node, false};
        }
        for (auto const& scan : {m_counting, m_reading}) {
            if (!scan)
                continue;
            if (Node* node = FindFolderNode(*scan->tree, path))
                return {node, true};
        }
        return {nullptr, false};
    };
    auto read = [](auto const& value) {
        return __atomic_load_n(&value, __ATOMIC_RELAXED);
    };

    auto update = [&](auto&& self, TreeFolder& item) -> void {
        if (!item.expanded || item.children.empty())
            return;
        auto [folder, counting] = find(item.path);
        std::unordered_map<std::wstring_view, Node const*> nodes;
        uint64_t total = 0;
        if (folder) {
            total = read(folder->allocated);
            uint32_t count =
                __atomic_load_n(&folder->childCount, __ATOMIC_ACQUIRE);
            for (uint32_t i = 0; i < count; i++) {
                Node const* node = &folder->children[i];
                if (node->IsFolder() &&
                    !(node->flags & (kNodeRemoved | kNodeLink)))
                    nodes.emplace(node->Name(), node);
            }
        }
        for (auto const& child : item.children) {
            auto found = nodes.find(child->name);
            if (found != nodes.end()) {
                Node const* node = found->second;
                child->sized = true;
                child->counting = counting;
                child->allocated = read(node->allocated);
                child->items =
                    (uint64_t)read(node->files) + read(node->folders);
                child->share =
                    total ? (double)child->allocated / total : 0;
                if (!counting && child->children.empty())
                    child->leaf = !node->folders &&
                                  !(node->flags & (kNodeCloud | kNodeDenied));
            } else if (child->counting) {
                // That was canceled.
                child->counting = child->sized = false;
            }
            self(self, *child);
        }
    };
    for (auto const& root : m_folderRoots)
        update(update, *root);

    // The scanned folders themselves, whose parent folders aren't known.
    auto updateRoot = [&](std::shared_ptr<Tree> const& tree) {
        if (!tree || (tree->root->flags & kNodeAllDrives))
            return;
        auto* item = FolderByPath(tree->root->Name());
        if (!item || item->IsDrive() || find(item->parent->path).first)
            return;
        auto [folder, counting] = find(item->path);
        if (!folder)
            return;
        item->sized = true;
        item->counting = counting;
        item->allocated = read(folder->allocated);
        item->items = (uint64_t)read(folder->files) + read(folder->folders);
        item->share = -1;
    };
    for (auto const& tree : m_trees)
        updateRoot(tree);
    for (auto const& tree : m_searchTrees)
        updateRoot(tree);
    updateRoot(m_reading ? m_reading->tree : nullptr);
    updateRoot(m_counting ? m_counting->tree : nullptr);
    if (m_tree && !m_tree->listed)
        updateRoot(m_tree);
    RefreshFolderRows();
}

void MainWindow::CountExpandedFolder(TreeFolder const& item) {
    TreeFolder const* drive = &item;
    while (drive->parent)
        drive = drive->parent;
    // That could take very long on a network drive.
    if (drive->driveType != DRIVE_REMOTE)
        CountSizes(item.path);
}

// Counts the sizes in a folder in the background, unless that was done already
// or is being done.
void MainWindow::CountSizes(std::wstring const& path) {
    m_countingQueue.push_back(path);
    StartCounting();
}

void MainWindow::StartCounting() {
    while (!m_counting && !m_countingQueue.empty()) {
        std::wstring path = std::move(m_countingQueue.front());
        m_countingQueue.erase(m_countingQueue.begin());
        auto covers = [&](std::shared_ptr<Tree> const& tree) {
            return tree && TreeCovers(*tree, path);
        };
        bool known =
            (m_tree && !m_tree->listed && covers(m_tree)) ||
            (m_reading && covers(m_reading->tree)) ||
            std::any_of(m_trees.begin(), m_trees.end(), covers) ||
            std::any_of(m_searchTrees.begin(), m_searchTrees.end(), covers);
        if (known)
            continue;
        auto tree = std::make_shared<Tree>();
        tree->root = NewFolderNode(tree->NewArena(), path, nullptr);
        m_counting = std::make_shared<Scan>();
        m_counting->id = ++m_lastScanId;
        m_counting->notifyWnd = m_hwnd;
        m_counting->tree = tree;
        SetTimer(m_hwnd, kTimerFolderSizes, 400, nullptr);
        Scan::Start(m_counting, {tree->root});
    }
}

void MainWindow::OnCountingDone() {
    auto tree = m_counting->tree;
    tree->scanDuration = GetTickCount64() - m_counting->startTime;
    Wh_Log(L"Counted %llu files and %llu folders in %llu ms",
           m_counting->files.load(), m_counting->folders.load(),
           tree->scanDuration);
    m_counting = nullptr;
    bool gone = false;
    for (auto const& path : m_deletedPaths) {
        Node* node = FindNode(*tree, path);
        if (IsSameOrInside(tree->root->Name(), path))
            gone = true;
        else if (node)
            RemoveNode(node);
    }
    m_deletedPaths.clear();
    if (!gone)
        KeepTree(tree);
    UpdateFolderSizes();
    StartCounting();
}

// In the section which is shown, or in the storage section.
void MainWindow::OpenFolder(std::wstring path) {
    if (m_section == Section::Search)
        OpenLocation(path);
    else
        OpenInStorage(std::move(path));
}

// Without a scan if the folder was scanned before, also as a part of another
// one. F5 scans it again. Drives aren't scanned either unless they should be
// analyzed, since that takes long.
void MainWindow::OpenInStorage(std::wstring path, bool analyze) {
    if (!InStorage())
        SetSection(Section::Storage);
    // The charts need the sizes.
    if (m_section == Section::Charts)
        analyze = true;
    if (m_dialog || m_deleteJob || (m_scan && m_rescan)) {
        SyncFolderTree();
        return;
    }
    if (m_scan) {
        if (_wcsicmp(NodePath(m_tree->root).c_str(), path.c_str()) == 0)
            return;
        StopScan();
    }
    Find<muxc::InfoBar>(L"Info").IsOpen(false);
    Place place = FindPlace(path);
    bool scanned = place.folder && !place.tree->listed;
    if (scanned && place.folder == m_current)
        return;
    if (m_settings.analyzeDrives && PathIsRootW(path.c_str()))
        analyze = true;
    if (!scanned && !analyze) {
        if (m_current &&
            _wcsicmp(NodePath(m_current).c_str(), path.c_str()) == 0) {
            StopListing();
            return;
        }
        if (PathIsRootW(path.c_str())) {
            Browse(path);
            return;
        }
    }
    RememberFolder();
    if (scanned)
        ShowPlace(place);
    else
        ScanPath(path);
}

void MainWindow::AskToDeleteFolder(TreeFolder const& item, bool permanently) {
    DeleteJob::Item target;
    target.path = item.path;
    target.name = item.name;
    if (item.sized && !item.counting) {
        target.size = item.allocated;
        target.items = item.items;
    }
    AskToDelete({std::move(target)}, permanently);
}

void MainWindow::ShowFolderMenu(muxi::ContextRequestedEventArgs const& args) {
    auto* item = FolderAt(args.OriginalSource());
    if (!item)
        return;
    args.Handled(true);

    // The folder may be gone when an entry is clicked.
    muxc::MenuFlyout menu;
    auto add = [this, &menu, id = item->id](
                   PCWSTR text, PCWSTR glyph, bool enabled,
                   std::function<void(TreeFolder&)> action) {
        muxc::MenuFlyoutItem entry;
        entry.Text(text);
        entry.Icon(MakeGlyph(glyph, 16));
        entry.IsEnabled(enabled);
        entry.Click([this, id, action = std::move(action)](auto&&, auto&&) {
            if (auto* item = FolderById(id))
                action(*item);
        });
        menu.Items().Append(entry);
    };
    add(L"Analyze storage", L"\uEDA2", !m_deleteJob,
        [this](TreeFolder& item) { OpenInStorage(item.path, true); });
    add(L"Search in this folder", L"\uE721", true, [this](TreeFolder& item) {
        // Before the section is shown, which would read another folder.
        OpenLocation(item.path);
        SetSection(Section::Search);
    });
    add(item->expanded ? L"Collapse" : L"Expand",
        item->expanded ? L"\uE70E" : L"\uE70D", !item->leaf,
        [this](TreeFolder& item) { SetFolderExpanded(item, !item.expanded); });
    menu.Items().Append(muxc::MenuFlyoutSeparator());
    add(L"Open in File Explorer", L"\uE838", true,
        [](TreeFolder& item) { OpenFile(item.path); });
    add(L"Copy path", L"\uE8C8", true,
        [this](TreeFolder& item) { CopyToClipboard(m_hwnd, item.path); });
    add(L"Properties", L"\uE946", true, [this](TreeFolder& item) {
        SHObjectProperties(m_hwnd, SHOP_FILEPATH, item.path.c_str(), nullptr);
    });
    menu.Items().Append(muxc::MenuFlyoutSeparator());
    add(L"Delete", L"\uE74D", !item->IsDrive() && !m_deleteJob && !m_scan,
        [this](TreeFolder& item) { AskToDeleteFolder(item, false); });

    wf::Point position{};
    muxc::Primitives::FlyoutShowOptions options;
    if (args.TryGetPosition(m_folderList, position)) {
        options.Position(position);
        menu.ShowAt(m_folderList, options);
    } else {
        // The menu key.
        menu.ShowAt(FindAncestor<muxc::ListViewItem>(args.OriginalSource()),
                    options);
    }
}

// Like in other trees: Right expands or goes to the first subfolder, Left
// collapses or goes to the parent.
void MainWindow::OnFolderKey(muxi::KeyRoutedEventArgs const& args) {
    auto* item = FolderAt(args.OriginalSource());
    if (!item || GetKeyState(VK_MENU) < 0 || GetKeyState(VK_CONTROL) < 0)
        return;
    auto focus = [this](TreeFolder const* target) {
        SelectFolder(target);
        m_folderList.UpdateLayout();
        auto container =
            m_folderList.ContainerFromIndex(m_folderList.SelectedIndex());
        if (container)
            container.as<muxc::ListViewItem>().Focus(
                mux::FocusState::Keyboard);
    };
    switch (args.Key()) {
        case VirtualKey::Right:
            args.Handled(true);
            if (!item->expanded)
                SetFolderExpanded(*item, true);
            else if (!item->children.empty())
                focus(item->children[0].get());
            break;
        case VirtualKey::Left:
            args.Handled(true);
            if (item->expanded)
                SetFolderExpanded(*item, false);
            else if (item->parent)
                focus(item->parent);
            break;
        case VirtualKey::Delete:
            args.Handled(true);
            if (!item->IsDrive())
                AskToDeleteFolder(*item, GetKeyState(VK_SHIFT) < 0);
            break;
        default:
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Opening and closing the window.

LRESULT CALLBACK MainWndProc(HWND hwnd,
                                 UINT msg,
                                 WPARAM wParam,
                                 LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* window =
            (MainWindow*)((CREATESTRUCTW*)lParam)->lpCreateParams;
        window->m_hwnd = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)window);
    }
    auto* window = (MainWindow*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (!window)
        return DefWindowProcW(hwnd, msg, wParam, lParam);

    LRESULT result;
    try {
        result = window->HandleMessage(hwnd, msg, wParam, lParam);
    } catch (...) {
        Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult().value);
        result = DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    // The object lives as long as its window.
    if (msg == WM_NCDESTROY) {
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        delete window;
        // Last, as unloading waits for it.
        std::lock_guard<std::mutex> lock(g_windowMutex);
        if (g_windowHwnd == hwnd)
            g_windowHwnd = nullptr;
    }
    return result;
}

std::atomic<bool> g_opening;

// Opens the window on the thread of the File Explorer window, which already
// has WinUI set up: it can't be initialized on a thread of the mod's own.
void OpenWindow(HWND explorerWnd, Section section) {
    HWND existingWnd;
    {
        std::lock_guard<std::mutex> lock(g_windowMutex);
        existingWnd = g_windowHwnd;
    }
    if (existingWnd) {
        auto folder =
            std::make_unique<std::wstring>(GetExplorerFolder(explorerWnd));
        if (PostMessageW(existingWnd, kMsgShowSection, (WPARAM)section,
                         (LPARAM)folder.get()))
            folder.release();
        if (IsIconic(existingWnd))
            ShowWindowAsync(existingWnd, SW_RESTORE);
        SetForegroundWindow(existingWnd);
        return;
    }
    if (g_opening.exchange(true))
        return;

    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    GetMonitorInfoW(MonitorFromWindow(explorerWnd, MONITOR_DEFAULTTOPRIMARY),
                    &monitor);
    RECT const& work = monitor.rcWork;
    int workWidth = work.right - work.left;
    int workHeight = work.bottom - work.top;
    UINT dpi = explorerWnd ? GetDpiForWindow(explorerWnd) : GetDpiForSystem();
    int width = std::min(MulDiv(1146, dpi, 96), workWidth);
    int height = std::min(MulDiv(784, dpi, 96), workHeight);

    if (Wh_GetIntValue(L"openLastTab", 0))
        section = (Section)std::clamp(Wh_GetIntValue(L"lastTab", (int)section),
                                      (int)Section::Search,
                                      (int)Section::Charts);
    auto* window = new MainWindow;
    window->m_explorerWnd = explorerWnd;
    window->m_section = section;
    g_window = window;
    HWND hwnd = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP, kWindowClassName, kWindowTitle,
        WS_OVERLAPPEDWINDOW, work.left + (workWidth - width) / 2,
        work.top + (workHeight - height) / 2, width, height, nullptr, nullptr,
        GetCurrentModuleHandle(), window);
    if (hwnd) {
        {
            std::lock_guard<std::mutex> lock(g_windowMutex);
            g_windowHwnd = hwnd;
        }
        // The content is built after the keyboard hook has returned.
        PostMessageW(hwnd, kMsgInitialize, 0, 0);
    } else {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        // Otherwise it was deleted together with the window.
        if (g_window == window) {
            g_window = nullptr;
            delete window;
        }
    }
    g_opening = false;
}

// The message is posted, not sent: a sent one could destroy the window while a
// function of it waits for a COM call.
void CloseWindowAndWait() {
    while (true) {
        HWND hwnd;
        {
            std::lock_guard<std::mutex> lock(g_windowMutex);
            hwnd = g_windowHwnd;
        }
        if (!hwnd)
            break;
        PostMessageW(hwnd, kMsgForceClose, 0, 0);
        Sleep(50);
    }
    while (g_explorerWindowsClosing)
        Sleep(10);
}

////////////////////////////////////////////////////////////////////////////////
// The keyboard shortcut.

// The virtual key in the low word and the modifiers (MOD_*) in the high word,
// or 0 for no shortcut.
std::atomic<DWORD> g_searchShortcut;
std::atomic<DWORD> g_storageShortcut;

// Parses text like "Ctrl+Shift+P". Returns 0 if it isn't a valid shortcut.
DWORD ParseShortcut(std::wstring_view text) {
    UINT modifiers = 0, key = 0;
    while (!text.empty()) {
        size_t plus = text.find(L'+');
        std::wstring token;
        for (WCHAR c : text.substr(0, plus)) {
            if (!iswspace(c))
                token += (WCHAR)towupper(c);
        }
        text = plus == std::wstring_view::npos ? std::wstring_view()
                                               : text.substr(plus + 1);
        if (token == L"CTRL" || token == L"CONTROL") {
            modifiers |= MOD_CONTROL;
        } else if (token == L"ALT") {
            modifiers |= MOD_ALT;
        } else if (token == L"SHIFT") {
            modifiers |= MOD_SHIFT;
        } else if (token == L"WIN" || token == L"WINDOWS") {
            modifiers |= MOD_WIN;
        } else if (key) {
            return 0;
        } else if (token.size() == 1 &&
                   ((token[0] >= L'A' && token[0] <= L'Z') ||
                    (token[0] >= L'0' && token[0] <= L'9'))) {
            key = token[0];
        } else if ((token.size() == 2 || token.size() == 3) &&
                   token[0] == L'F' &&
                   token.find_first_not_of(L"0123456789", 1) == token.npos) {
            int number = _wtoi(token.c_str() + 1);
            if (number < 1 || number > 24)
                return 0;
            key = VK_F1 + number - 1;
        } else {
            return 0;
        }
    }
    // A letter alone, or with Shift, is typed text.
    bool functionKey = key >= VK_F1 && key <= VK_F24;
    if (!key || (!functionKey && !(modifiers & ~MOD_SHIFT)))
        return 0;
    return MAKELONG(key, modifiers);
}

void LoadSettings() {
    auto load = [](PCWSTR name) {
        auto text = WindhawkUtils::StringSetting::make(name);
        DWORD shortcut = ParseShortcut(text.get());
        if (!shortcut && *text.get())
            Wh_Log(L"Invalid keyboard shortcut: %s", text.get());
        return shortcut;
    };
    g_searchShortcut = load(L"searchShortcut");
    g_storageShortcut = load(L"storageShortcut");
}

UINT HeldModifiers() {
    auto held = [](int key) { return GetKeyState(key) < 0; };
    return (held(VK_CONTROL) ? MOD_CONTROL : 0) |
           (held(VK_MENU) ? MOD_ALT : 0) | (held(VK_SHIFT) ? MOD_SHIFT : 0) |
           (held(VK_LWIN) || held(VK_RWIN) ? MOD_WIN : 0);
}

bool IsFileExplorerWindow(HWND hwnd) {
    WCHAR name[32];
    return hwnd && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           _wcsicmp(name, L"CabinetWClass") == 0;
}

// Each File Explorer window has a thread of its own, with its own hook.
std::mutex g_hooksMutex;
std::unordered_map<DWORD, HHOOK> g_hooks;
thread_local HHOOK t_hook;
// The key of the last handled shortcut: its repeats and its release don't
// reach File Explorer either.
thread_local UINT t_swallowedKey;

LRESULT CALLBACK KeyboardHookProc(int code, WPARAM wParam, LPARAM lParam) {
    UINT key = (UINT)wParam;
    if (code == HC_ACTION && !g_unloading) {
        bool released = lParam & 0x80000000;
        bool repeated = lParam & 0x40000000;
        if (key == t_swallowedKey && (released || repeated)) {
            if (released)
                t_swallowedKey = 0;
            return 1;
        }
        auto pressed = [key](DWORD shortcut) {
            return shortcut && key == LOWORD(shortcut) &&
                   HeldModifiers() == HIWORD(shortcut);
        };
        bool search = !released && !repeated && pressed(g_searchShortcut);
        if (search ||
            (!released && !repeated && pressed(g_storageShortcut))) {
            HWND focus = GetFocus();
            HWND window =
                GetAncestor(focus ? focus : GetActiveWindow(), GA_ROOT);
            if (IsFileExplorerWindow(window)) {
                t_swallowedKey = key;
                OpenWindow(window,
                           search ? Section::Search : Section::Storage);
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void InstallKeyboardHook() {
    if (t_hook || g_unloading)
        return;
    DWORD threadId = GetCurrentThreadId();
    t_hook =
        SetWindowsHookExW(WH_KEYBOARD, KeyboardHookProc, nullptr, threadId);
    if (!t_hook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        return;
    }
    std::lock_guard<std::mutex> lock(g_hooksMutex);
    g_hooks[threadId] = t_hook;
}

void RemoveKeyboardHook() {
    if (!t_hook)
        return;
    {
        std::lock_guard<std::mutex> lock(g_hooksMutex);
        g_hooks.erase(GetCurrentThreadId());
    }
    UnhookWindowsHookEx(t_hook);
    t_hook = nullptr;
}

using ThreadProc_t = void (*)();

bool RunFromWindowThread(HWND hwnd, ThreadProc_t proc) {
    static const UINT message =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    DWORD threadId = GetWindowThreadProcessId(hwnd, nullptr);
    if (!threadId)
        return false;
    if (threadId == GetCurrentThreadId()) {
        proc();
        return true;
    }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto* call = (CWPSTRUCT const*)lParam;
                if (call->message == message)
                    ((ThreadProc_t)call->lParam)();
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook)
        return false;
    SendMessageW(hwnd, message, 0, (LPARAM)proc);
    UnhookWindowsHookEx(hook);
    return true;
}

std::vector<HWND> GetFileExplorerWindows() {
    std::vector<HWND> windows;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            DWORD processId = 0;
            GetWindowThreadProcessId(hwnd, &processId);
            if (processId == GetCurrentProcessId() &&
                IsFileExplorerWindow(hwnd))
                ((std::vector<HWND>*)lParam)->push_back(hwnd);
            return TRUE;
        },
        (LPARAM)&windows);
    return windows;
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle,
                                 LPCWSTR className,
                                 LPCWSTR windowName,
                                 DWORD style,
                                 int x,
                                 int y,
                                 int width,
                                 int height,
                                 HWND parent,
                                 HMENU menu,
                                 HINSTANCE instance,
                                 LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style,
                                         x, y, width, height, parent, menu,
                                         instance, param);
    if (hwnd && !(style & WS_CHILD) && !t_hook) {
        DWORD error = GetLastError();
        if (IsFileExplorerWindow(hwnd))
            InstallKeyboardHook();
        SetLastError(error);
    }
    return hwnd;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LoadSettings();

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = MainWndProc;
    windowClass.hInstance = GetCurrentModuleHandle();
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.lpszClassName = kWindowClassName;
    if (!RegisterClassExW(&windowClass)) {
        Wh_Log(L"RegisterClassEx failed: %u", GetLastError());
        return FALSE;
    }

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    for (HWND hwnd : GetFileExplorerWindows())
        RunFromWindowThread(hwnd, InstallKeyboardHook);
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    CloseWindowAndWait();
    // On the threads of the hooks, so that none of them is in a hook. The window
    // was on one of these threads: once it answers, it has also returned from
    // the window's procedure.
    for (HWND hwnd : GetFileExplorerWindows())
        RunFromWindowThread(hwnd, RemoveKeyboardHook);
    {
        std::lock_guard<std::mutex> lock(g_hooksMutex);
        for (auto const& [threadId, hook] : g_hooks)
            UnhookWindowsHookEx(hook);
        g_hooks.clear();
    }
    WaitForWorkerThreads();
    if (!UnregisterClassW(kWindowClassName, GetCurrentModuleHandle()))
        Wh_Log(L"UnregisterClass failed: %u", GetLastError());
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
}

// ==WindhawkMod==
// @id              folder-unfolder
// @name            Folder / Unfolder
// @description     Two commands for the Windows 11 right-click menu in File Explorer: put the selection in a new folder, or unpack a folder into its parent. Names and shortcuts are yours to change.
// @version         1.0.0
// @author          Reda Lazri
// @github          https://github.com/0rAX0
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Folder / Unfolder

![Folder / Unfolder banner](https://raw.githubusercontent.com/0rAX0/folder-unfolder/main/screenshots/banner.png)

Two commands for the Windows 11 right-click menu in File Explorer and on the
desktop. You don't need to click "Show more options".

![Creating a folder from a selection and unpacking it](https://raw.githubusercontent.com/0rAX0/folder-unfolder/main/screenshots/demo.gif)

## Create folder with selection
Select files or folders, right-click, and choose the command. They move into
a new folder next to them, and the folder is ready to rename.

The folder is named after what your items have in common:
- `IMG_0412.jpg` and `IMG_0413.jpg` give **IMG**
- `Trip 2024 - 01` and `Trip 2024 - 02` give **Trip 2024**
- `report.docx` and `report.pdf` give **report**
- A single file gives a folder with its name
- Nothing in common? You get the default name from the settings

## Unpack folder
Select one or more folders, right-click, and choose the command. Everything
inside moves up to the parent folder, the empty folder is removed, and the
unpacked items are selected.

## Shortcuts
**Ctrl+G** creates the folder and **Ctrl+Shift+G** unpacks, whenever the file
list has the focus. You can change both in the settings, or leave one blank to
turn it off. Write them like `Ctrl+Alt+K` or `Shift+F2`: any mix of Ctrl,
Shift and Alt, then a letter, a number or an F key.

## How it differs from Files 2 Folders
Files 2 Folders moves a selection into a new folder from the classic "Show
more options" menu. This mod puts the commands in the Windows 11 menu itself,
names the folder after what the items have in common, works from shortcuts
while the file list has the focus, and adds **Unpack folder**, the reverse
action, which no other mod offers.

## Good to know
- Both commands use Explorer's own file operation, so you get the usual
  progress and conflict prompts. **Ctrl+Z** undoes the move, and pressing it
  again removes the new folder.
- They show up in the new menu only, not in "Show more options".
- They appear when everything selected is in one regular folder. Search
  results, Home and Recent don't count.
- With tabs, they act on the tab you right-clicked in.

## Safety
- Unpack leaves shortcuts, junctions and symbolic links alone.
- Unpack refuses system folders (Windows, Program Files, ProgramData), your
  user profile and its standard folders (Desktop, Documents, Downloads...).
- Unpack asks before moving more than 300 items.
- A folder is removed only if it is empty afterwards. Anything that can't be
  moved (in use, no access) stays, and so does its folder. The folder
  settings files desktop.ini and Thumbs.db are deleted, not moved.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- createLabel: Create folder with selection
  $name: Create folder menu text
  $description: The text of the first command in the right-click menu.
- unpackLabel: Unpack folder
  $name: Unpack folder menu text
  $description: The text of the second command in the right-click menu.
- menuPosition: aboveProperties
  $name: Position in the menu
  $description: Where the two commands sit in the right-click menu.
  $options:
  - aboveProperties: Above Properties
  - belowProperties: Below Properties
  - top: At the top of the list
- createShortcut: Ctrl+G
  $name: Create folder shortcut
  $description: 'Example: Ctrl+Shift+K. Leave blank for no shortcut.'
- unpackShortcut: Ctrl+Shift+G
  $name: Unpack folder shortcut
  $description: 'Example: Ctrl+Alt+U. Leave blank for no shortcut.'
- folderName: New folder
  $name: Default folder name
  $description: Used when the items have nothing in common. A number is added if the name is taken.
- smartName: true
  $name: Name the folder from the items
  $description: Use what their names share, like IMG for IMG_0412 and IMG_0413.
- renameAfterGroup: true
  $name: Rename the new folder right away
  $description: Select the new folder and start renaming it.
- selectAfterUnpack: true
  $name: Select the unpacked items
  $description: Select what came out of the folder.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <exdisp.h>
#include <servprov.h>

#undef GetCurrentTime

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>

#ifndef FOFX_ADDUNDORECORD
#define FOFX_ADDUNDORECORD 0x20000000
#endif
#ifndef FOFX_NOMINIMIZEBOX
#define FOFX_NOMINIMIZEBOX 0x01000000
#endif

namespace mux = winrt::Microsoft::UI::Xaml;
namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace mud = winrt::Microsoft::UI::Dispatching;
using Inspectable = winrt::Windows::Foundation::IInspectable;

namespace {

std::atomic<bool> g_unloading{false};
std::atomic<bool> g_smartName{true};
std::atomic<bool> g_renameAfterGroup{true};
std::atomic<bool> g_selectAfterUnpack{true};
enum class MenuPosition { AboveProperties, BelowProperties, Top };
std::atomic<MenuPosition> g_menuPosition{MenuPosition::AboveProperties};
std::mutex g_settingsMutex;
std::wstring g_folderName = L"New folder";
std::wstring g_createLabel = L"Create folder with selection";
std::wstring g_unpackLabel = L"Unpack folder";

struct Shortcut {
    bool enabled = false;
    UINT key = 0;
    bool ctrl = false, shift = false, alt = false;
};
Shortcut g_createShortcut;
Shortcut g_unpackShortcut;

constexpr wchar_t kTagPrefix[] = L"wh-fg-";
constexpr wchar_t kTagGroup[] = L"wh-fg-group";
constexpr wchar_t kTagUngroup[] = L"wh-fg-ungroup";

// ---------------------------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------------------------

bool IsHighSurrogate(wchar_t c) {
    return c >= 0xD800 && c <= 0xDBFF;
}
bool IsLowSurrogate(wchar_t c) {
    return c >= 0xDC00 && c <= 0xDFFF;
}

std::wstring SanitizeName(std::wstring name) {
    for (auto& c : name) {
        if (wcschr(L"\\/:*?\"<>|", c) || c < 32) {
            c = L' ';
        }
    }
    if (name.size() > 100) {
        name.resize(100);  // Leaves room in the path limit for what goes inside.
        if (IsHighSurrogate(name.back())) {
            name.pop_back();  // Not in the middle of an emoji.
        }
    }
    while (!name.empty() && (name.back() == L' ' || name.back() == L'.')) {
        name.pop_back();
    }
    size_t first = name.find_first_not_of(L' ');
    name = first == std::wstring::npos ? L"" : name.substr(first);
    if (name.empty()) {
        name = L"New folder";
    }
    // Windows keeps CON, NUL, COM1... for devices: a folder with that name cannot be made.
    static const wchar_t* reserved[] = {L"CON", L"PRN", L"AUX", L"NUL", L"COM1", L"COM2", L"COM3", L"COM4", L"COM5",
                                        L"COM6", L"COM7", L"COM8", L"COM9", L"LPT1", L"LPT2", L"LPT3", L"LPT4",
                                        L"LPT5", L"LPT6", L"LPT7", L"LPT8", L"LPT9"};
    std::wstring stem = name.substr(0, name.find(L'.'));
    for (auto r : reserved) {
        if (_wcsicmp(stem.c_str(), r) == 0) {
            name += L"_";
            break;
        }
    }
    return name;
}

std::wstring ReadText(wchar_t const* name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

std::wstring TrimSpaces(std::wstring s) {
    size_t a = s.find_first_not_of(L" \t");
    size_t b = s.find_last_not_of(L" \t");
    return a == std::wstring::npos ? L"" : s.substr(a, b - a + 1);
}

// "Ctrl+Shift+G", "alt+F2"... A blank or invalid text gives a disabled shortcut.
Shortcut ParseShortcut(std::wstring const& text, wchar_t const* what) {
    Shortcut result;
    std::wstring rest = text;
    std::vector<std::wstring> parts;
    for (;;) {
        size_t plus = rest.find(L'+');
        parts.push_back(TrimSpaces(rest.substr(0, plus)));
        if (plus == std::wstring::npos) {
            break;
        }
        rest = rest.substr(plus + 1);
    }
    if (parts.size() == 1 && parts[0].empty()) {
        return result;  // Blank: off.
    }
    std::wstring key = parts.back();
    for (size_t i = 0; i + 1 < parts.size(); i++) {
        if (_wcsicmp(parts[i].c_str(), L"ctrl") == 0 || _wcsicmp(parts[i].c_str(), L"control") == 0) {
            result.ctrl = true;
        } else if (_wcsicmp(parts[i].c_str(), L"shift") == 0) {
            result.shift = true;
        } else if (_wcsicmp(parts[i].c_str(), L"alt") == 0) {
            result.alt = true;
        } else {
            Wh_Log(L"%s shortcut: unknown modifier '%s'", what, parts[i].c_str());
            return Shortcut();
        }
    }
    bool functionKey = false;
    if (key.size() == 1 && iswalnum(key[0]) && key[0] < 128) {
        result.key = (UINT)towupper(key[0]);
    } else if ((key[0] == L'F' || key[0] == L'f') && key.size() >= 2 && key.size() <= 3 && iswdigit(key[1])) {
        int n = _wtoi(key.c_str() + 1);
        if (n < 1 || n > 24) {
            Wh_Log(L"%s shortcut: no such key '%s'", what, key.c_str());
            return Shortcut();
        }
        result.key = VK_F1 + n - 1;
        functionKey = true;
    } else {
        Wh_Log(L"%s shortcut: unknown key '%s'", what, key.c_str());
        return Shortcut();
    }
    if (!functionKey && !result.ctrl && !result.alt) {
        Wh_Log(L"%s shortcut: '%s' needs Ctrl or Alt, or it would steal typing", what, text.c_str());
        return Shortcut();
    }
    // Keys Explorer needs for itself.
    if (result.ctrl && !result.shift && !result.alt && wcschr(L"ACVXZY", (wchar_t)result.key)) {
        Wh_Log(L"%s shortcut: Ctrl+%c is Select all, Copy, Paste, Cut, Undo or Redo. Pick another.", what, (wchar_t)result.key);
        return Shortcut();
    }
    result.enabled = true;
    return result;
}

void LoadSettings() {
    std::wstring name = ReadText(L"folderName");
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_folderName = SanitizeName(name);
    }
    {
        std::wstring create = TrimSpaces(ReadText(L"createLabel"));
        std::wstring unpack = TrimSpaces(ReadText(L"unpackLabel"));
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_createLabel = create.empty() ? L"Create folder with selection" : create;
        g_unpackLabel = unpack.empty() ? L"Unpack folder" : unpack;
        g_createShortcut = ParseShortcut(ReadText(L"createShortcut"), L"Create folder");
        g_unpackShortcut = ParseShortcut(ReadText(L"unpackShortcut"), L"Unpack folder");
    }
    g_smartName = Wh_GetIntSetting(L"smartName") != 0;
    g_renameAfterGroup = Wh_GetIntSetting(L"renameAfterGroup") != 0;
    g_selectAfterUnpack = Wh_GetIntSetting(L"selectAfterUnpack") != 0;
    std::wstring position = ReadText(L"menuPosition");
    g_menuPosition = position == L"top"               ? MenuPosition::Top
                     : position == L"belowProperties" ? MenuPosition::BelowProperties
                                                      : MenuPosition::AboveProperties;
}

std::wstring CreateLabel() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_createLabel;
}

std::wstring UnpackLabel() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_unpackLabel;
}

std::wstring FolderNameSetting() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_folderName;
}

// ---------------------------------------------------------------------------------------------
// Paths
// ---------------------------------------------------------------------------------------------

bool EqualNoCase(std::wstring const& a, std::wstring const& b) {
    return CompareStringOrdinal(a.c_str(), (int)a.size(), b.c_str(), (int)b.size(), TRUE) == CSTR_EQUAL;
}

std::wstring TrimSlash(std::wstring p) {
    while (p.size() > 3 && (p.back() == L'\\' || p.back() == L'/')) {
        p.pop_back();
    }
    return p;
}

std::wstring ParentOf(std::wstring const& path) {
    std::wstring p = TrimSlash(path);
    size_t pos = p.find_last_of(L'\\');
    if (pos == std::wstring::npos) {
        return L"";
    }
    if (pos <= 2 && p.size() > 2 && p[1] == L':') {
        return p.substr(0, pos + 1);  // C:\name -> C:\.
    }
    return p.substr(0, pos);
}

std::wstring NameOf(std::wstring const& path) {
    std::wstring p = TrimSlash(path);
    size_t pos = p.find_last_of(L'\\');
    return pos == std::wstring::npos ? p : p.substr(pos + 1);
}

std::wstring Join(std::wstring const& dir, std::wstring const& name) {
    if (!dir.empty() && dir.back() == L'\\') {
        return dir + name;
    }
    return dir + L"\\" + name;
}

bool Exists(std::wstring const& path) {
    return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
}

bool IsRealDirectory(std::wstring const& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) && !(a & FILE_ATTRIBUTE_REPARSE_POINT);
}

// desktop.ini and Thumbs.db that Windows hid: folder settings, not the user's files.
bool IsJunk(WIN32_FIND_DATAW const& data) {
    return (data.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) &&
           !(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
           (_wcsicmp(data.cFileName, L"desktop.ini") == 0 || _wcsicmp(data.cFileName, L"Thumbs.db") == 0);
}

// Names of the entries of a folder, junk files left out when asked.
std::vector<std::wstring> ListChildren(std::wstring const& dir, bool skipJunk) {
    std::vector<std::wstring> names;
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileExW(Join(dir, L"*").c_str(), FindExInfoBasic, &data, FindExSearchNameMatch, nullptr, 0);
    if (find == INVALID_HANDLE_VALUE) {
        return names;
    }
    do {
        if (wcscmp(data.cFileName, L".") == 0 || wcscmp(data.cFileName, L"..") == 0) {
            continue;
        }
        if (skipJunk && IsJunk(data)) {
            continue;
        }
        names.push_back(data.cFileName);
    } while (FindNextFileW(find, &data));
    FindClose(find);
    return names;
}

bool KnownFolderIs(REFKNOWNFOLDERID id, std::wstring const& path, bool orInside) {
    PWSTR known = nullptr;
    if (FAILED(SHGetKnownFolderPath(id, KF_FLAG_DEFAULT, nullptr, &known)) || !known) {
        return false;
    }
    std::wstring base = TrimSlash(known);
    CoTaskMemFree(known);
    std::wstring p = TrimSlash(path);
    if (EqualNoCase(base, p)) {
        return true;
    }
    return orInside && p.size() > base.size() && p[base.size()] == L'\\' && EqualNoCase(p.substr(0, base.size()), base);
}

// Folders that must never be unpacked: moving their contents out would break Windows or the profile.
bool IsProtectedFolder(std::wstring const& path) {
    static const KNOWNFOLDERID* inside[] = {&FOLDERID_Windows, &FOLDERID_ProgramFiles, &FOLDERID_ProgramFilesX86,
                                            &FOLDERID_ProgramData};
    static const KNOWNFOLDERID* exact[] = {&FOLDERID_UserProfiles, &FOLDERID_Profile,   &FOLDERID_Desktop,
                                           &FOLDERID_Documents,    &FOLDERID_Downloads, &FOLDERID_Pictures,
                                           &FOLDERID_Music,        &FOLDERID_Videos,    &FOLDERID_PublicDocuments};
    for (auto id : inside) {
        if (KnownFolderIs(*id, path, true)) {
            return true;
        }
    }
    for (auto id : exact) {
        if (KnownFolderIs(*id, path, false)) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------------------------
// The shell view of this thread's window (a File Explorer tab, or the desktop)
// ---------------------------------------------------------------------------------------------

HWND FindThreadWindow(wchar_t const* className) {
    struct Find {
        wchar_t const* cls;
        HWND found;
    } find = {className, nullptr};
    EnumThreadWindows(GetCurrentThreadId(), [](HWND w, LPARAM param) -> BOOL {
        auto* f = (Find*)param;
        wchar_t name[64];
        if (GetClassNameW(w, name, 64) && wcscmp(name, f->cls) == 0) {
            f->found = w;
            return FALSE;
        }
        return TRUE;
    }, (LPARAM)&find);
    return find.found;
}

HWND FindVisibleTab(HWND topLevel) {
    struct Find {
        HWND found;
    } find = {nullptr};
    EnumChildWindows(topLevel, [](HWND w, LPARAM param) -> BOOL {
        wchar_t name[64];
        if (IsWindowVisible(w) && GetClassNameW(w, name, 64) && wcscmp(name, L"ShellTabWindowClass") == 0) {
            ((Find*)param)->found = w;
            return FALSE;
        }
        return TRUE;
    }, (LPARAM)&find);
    return find.found;
}

const GUID kSidTopLevelBrowser = {0x4C96BE40, 0x915C, 0x11CF, {0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37}};

// The browser of the window this thread shows: the active tab of a File Explorer window, or the desktop.
// `owner` gets the window to use as parent of dialogs (null for the desktop).
winrt::com_ptr<IShellBrowser> ThreadBrowser(HWND* owner) {
    winrt::com_ptr<IShellBrowser> browser;
    if (owner) {
        *owner = nullptr;
    }
    HWND cabinet = FindThreadWindow(L"CabinetWClass");
    if (cabinet) {
        HWND tab = FindVisibleTab(cabinet);
        if (!tab || GetWindowThreadProcessId(tab, nullptr) != GetCurrentThreadId()) {
            return browser;
        }
        DWORD_PTR result = 0;
        // WM_USER + 7 is the long-standing "get IShellBrowser" message of a shell tab window.
        if (!SendMessageTimeoutW(tab, WM_USER + 7, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &result) || !result) {
            return browser;
        }
        browser.copy_from((IShellBrowser*)result);
        if (owner) {
            *owner = cabinet;
        }
        return browser;
    }
    if (FindThreadWindow(L"Progman") || FindThreadWindow(L"WorkerW")) {
        winrt::com_ptr<IShellWindows> windows;
        if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(windows.put())))) {
            return browser;
        }
        VARIANT location;
        VariantInit(&location);
        location.vt = VT_I4;
        location.lVal = CSIDL_DESKTOP;
        VARIANT empty;
        VariantInit(&empty);
        long hwnd = 0;
        winrt::com_ptr<IDispatch> dispatch;
        if (windows->FindWindowSW(&location, &empty, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, dispatch.put()) != S_OK ||
            !dispatch) {
            return browser;
        }
        if (auto provider = dispatch.try_as<IServiceProvider>()) {
            provider->QueryService(kSidTopLevelBrowser, IID_PPV_ARGS(browser.put()));
        }
    }
    return browser;
}

winrt::com_ptr<IShellView> ThreadView(HWND* owner) {
    winrt::com_ptr<IShellView> view;
    auto browser = ThreadBrowser(owner);
    if (browser) {
        browser->QueryActiveShellView(view.put());
    }
    return view;
}

// What is selected, taken when the menu opens. Cheap on purpose (a menu on 20,000 selected files must not
// stall): the paths are only read when the command runs.
struct Selection {
    winrt::com_ptr<IShellItemArray> array;
    std::vector<std::wstring> paths;
    std::wstring parent;
    HWND owner = nullptr;
    bool anyDirectory = false;
    bool resolved = false;

    // Reads the paths. False when an item is not a real file, or the items are not all in the same folder.
    bool Resolve() {
        if (resolved) {
            return true;
        }
        DWORD count = 0;
        if (!array || FAILED(array->GetCount(&count)) || count == 0) {
            return false;
        }
        std::vector<std::wstring> found;
        found.reserve(count);
        for (DWORD i = 0; i < count; i++) {
            winrt::com_ptr<IShellItem> item;
            PWSTR name = nullptr;
            if (FAILED(array->GetItemAt(i, item.put())) || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &name)) || !name) {
                return false;
            }
            found.push_back(name);
            CoTaskMemFree(name);
            std::wstring parent = ParentOf(found.back());
            if (parent.empty() || !EqualNoCase(parent, ParentOf(found.front()))) {
                return false;
            }
        }
        parent = ParentOf(found.front());
        paths = std::move(found);
        resolved = true;
        return true;
    }
};

// The items selected in this thread's window, when the window shows a real folder. Null otherwise.
std::shared_ptr<Selection> GatherSelection() {
    HWND owner = nullptr;
    auto view = ThreadView(&owner);
    if (!view) {
        return nullptr;
    }
    auto folderView = view.try_as<IFolderView>();
    if (!folderView) {
        return nullptr;
    }
    // A search, Home, a library or This PC has no folder on disk: no commands there.
    winrt::com_ptr<IPersistFolder2> persist;
    PIDLIST_ABSOLUTE shown = nullptr;
    if (FAILED(folderView->GetFolder(IID_PPV_ARGS(persist.put()))) || FAILED(persist->GetCurFolder(&shown)) || !shown) {
        return nullptr;
    }
    PWSTR folderPath = nullptr;
    HRESULT hr = SHGetNameFromIDList(shown, SIGDN_FILESYSPATH, &folderPath);
    ILFree(shown);
    if (FAILED(hr) || !folderPath) {
        return nullptr;
    }
    CoTaskMemFree(folderPath);

    auto sel = std::make_shared<Selection>();
    sel->owner = owner;
    if (FAILED(folderView->Items(SVGIO_SELECTION, IID_PPV_ARGS(sel->array.put()))) || !sel->array) {
        return nullptr;
    }
    DWORD count = 0;
    if (FAILED(sel->array->GetCount(&count)) || count == 0) {
        return nullptr;
    }
    // A real folder among the first items (a zip file is a folder to the shell, but cannot be unpacked here).
    for (DWORD i = 0; i < count && i < 200 && !sel->anyDirectory; i++) {
        winrt::com_ptr<IShellItem> item;
        SFGAOF attrs = 0;
        if (SUCCEEDED(sel->array->GetItemAt(i, item.put())) && SUCCEEDED(item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM | SFGAO_FILESYSTEM, &attrs)) &&
            (attrs & SFGAO_FOLDER) && (attrs & SFGAO_FILESYSTEM) && !(attrs & SFGAO_STREAM)) {
            sel->anyDirectory = true;
        }
    }
    return sel;
}

// One command at a time per window: a key held down, or a click while a progress dialog pumps messages,
// must not start a second one on the same selection.
std::atomic<int> g_runningCommands{0};
struct RunningCommand {
    RunningCommand() { ++g_runningCommands; }
    ~RunningCommand() { --g_runningCommands; }
};

thread_local bool t_busy = false;
struct BusyScope {
    bool owned;
    BusyScope() : owned(!t_busy) {
        t_busy = true;
    }
    ~BusyScope() {
        if (owned) {
            t_busy = false;
        }
    }
};

void PumpMessages(DWORD ms) {
    ULONGLONG end = GetTickCount64() + ms;
    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        ULONGLONG now = GetTickCount64();
        if (now >= end) {
            return;
        }
        MsgWaitForMultipleObjects(0, nullptr, FALSE, (DWORD)std::min<ULONGLONG>(end - now, 20), QS_ALLINPUT);
    }
}

// Selects the items in the window's view (the first one in rename mode when asked). The view learns of a new
// item a moment after the file operation, so the first one is tried again for a short while.
void SelectPaths(std::vector<std::wstring> const& paths, bool rename) {
    bool first = true;
    size_t done = 0;
    ULONGLONG giveUp = GetTickCount64() + 5000;  // Items the view won't show (hidden files) must not keep this loop going.
    for (auto const& path : paths) {
        if (++done > 500 || g_unloading || GetTickCount64() >= giveUp) {
            break;
        }
        PIDLIST_ABSOLUTE full = nullptr;
        if (FAILED(SHParseDisplayName(path.c_str(), nullptr, &full, 0, nullptr)) || !full) {
            continue;
        }
        ULONGLONG deadline = GetTickCount64() + (first ? 1500 : 200);
        for (;;) {
            auto view = ThreadView(nullptr);
            if (!view) {
                break;
            }
            UINT flags = SVSI_SELECT;
            if (first) {
                flags = SVSI_SELECT | SVSI_DESELECTOTHERS | SVSI_ENSUREVISIBLE | SVSI_FOCUSED | (rename ? SVSI_EDIT : 0);
            }
            if (SUCCEEDED(view->SelectItem(ILFindLastID(full), flags)) || GetTickCount64() >= deadline) {
                break;
            }
            PumpMessages(60);
        }
        ILFree(full);
        first = false;
    }
}

// ---------------------------------------------------------------------------------------------
// File operations
// ---------------------------------------------------------------------------------------------

// Moves the items into `destDir` with the shell's own file operation (progress, conflicts, undo).
bool MoveInto(std::vector<std::wstring> const& sources, std::wstring const& destDir, HWND owner) {
    winrt::com_ptr<IFileOperation> op;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(op.put())))) {
        return false;
    }
    op->SetOperationFlags(FOF_NOCONFIRMMKDIR | FOFX_ADDUNDORECORD | FOFX_NOMINIMIZEBOX);
    if (owner) {
        op->SetOwnerWindow(owner);
    }
    winrt::com_ptr<IShellItem> dest;
    if (FAILED(SHCreateItemFromParsingName(destDir.c_str(), nullptr, IID_PPV_ARGS(dest.put())))) {
        return false;
    }
    size_t queued = 0;
    for (auto const& source : sources) {
        winrt::com_ptr<IShellItem> item;
        if (SUCCEEDED(SHCreateItemFromParsingName(source.c_str(), nullptr, IID_PPV_ARGS(item.put()))) &&
            SUCCEEDED(op->MoveItem(item.get(), dest.get(), nullptr, nullptr))) {
            queued++;
        }
    }
    if (!queued) {
        return false;
    }
    return SUCCEEDED(op->PerformOperations());
}

// Removes the folder when nothing but folder settings is left in it. Returns true when it is gone.
// A folder that still holds something keeps its desktop.ini, so its custom icon stays.
bool RemoveEmptyFolder(std::wstring const& dir) {
    if (!ListChildren(dir, true).empty()) {
        return false;
    }
    for (auto const& name : ListChildren(dir, false)) {
        std::wstring file = Join(dir, name);
        SetFileAttributesW(file.c_str(), FILE_ATTRIBUTE_NORMAL);
        DeleteFileW(file.c_str());
    }
    SetFileAttributesW(dir.c_str(), FILE_ATTRIBUTE_DIRECTORY);  // A customised folder is read-only.
    if (RemoveDirectoryW(dir.c_str())) {
        SHChangeNotify(SHCNE_RMDIR, SHCNF_PATHW, dir.c_str(), nullptr);
        return true;
    }
    return false;
}

// ---- Smart folder name: what the selected names have in common ----

// What a character is for the purpose of finding word boundaries. Works for any script.
enum class CharClass { Separator, Digit, Letter, Mark, NoWords };

CharClass ClassOf(wchar_t c) {
    // Chinese, Japanese and Korean are written without spaces: there is no "middle of a word" to protect.
    // Emoji and other characters outside the basic plane (surrogate halves) are treated the same way.
    if ((c >= 0x3040 && c <= 0x30FF) || (c >= 0x3400 && c <= 0x9FFF) || (c >= 0xAC00 && c <= 0xD7AF) ||
        (c >= 0xF900 && c <= 0xFAFF) || IsHighSurrogate(c) || IsLowSurrogate(c)) {
        return CharClass::NoWords;
    }
    WORD type1 = 0, type3 = 0;
    GetStringTypeW(CT_CTYPE1, &c, 1, &type1);
    GetStringTypeW(CT_CTYPE3, &c, 1, &type3);
    if (type1 & (C1_SPACE | C1_BLANK | C1_PUNCT)) {
        return CharClass::Separator;
    }
    if (type1 & C1_DIGIT) {
        return CharClass::Digit;
    }
    if (type3 & (C3_NONSPACING | C3_DIACRITIC)) {
        return CharClass::Mark;  // Accents, Arabic vowel marks: part of the letter before.
    }
    if (type1 & C1_ALPHA) {
        return CharClass::Letter;
    }
    return CharClass::Separator;  // Symbols and anything else do not make a name.
}

bool IsSeparator(wchar_t c) {
    return ClassOf(c) == CharClass::Separator;
}

std::wstring TrimSeparators(std::wstring s) {
    while (!s.empty() && IsSeparator(s.back())) {
        s.pop_back();
    }
    size_t first = 0;
    while (first < s.size() && IsSeparator(s[first])) {
        first++;
    }
    return s.substr(first);
}

// Name without its extension (folders keep their whole name).
std::wstring BaseName(std::wstring const& path) {
    std::wstring name = NameOf(path);
    if (!IsRealDirectory(path) && !(GetFileAttributesW(path.c_str()) & FILE_ATTRIBUTE_DIRECTORY)) {
        size_t dot = name.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0 && name.size() - dot <= 6) {
            name.resize(dot);
        }
    }
    return name;
}

// A shared start (or end) of `names`, cut back so it does not end in the middle of a word or a number.
std::wstring CommonEdge(std::vector<std::wstring> const& names, bool prefix) {
    std::vector<std::wstring> v = names;
    if (!prefix) {
        for (auto& s : v) {
            std::reverse(s.begin(), s.end());
        }
    }
    size_t n = v[0].size();
    for (auto const& s : v) {
        n = std::min(n, s.size());
    }
    size_t len = 0;
    while (len < n) {
        wchar_t a = v[0][len];
        bool same = true;
        for (auto const& s : v) {
            if (CompareStringOrdinal(&a, 1, &s[len], 1, TRUE) != CSTR_EQUAL) {
                same = false;
                break;
            }
        }
        if (!same) {
            break;
        }
        len++;
    }
    // Do not stop in the middle of a word or a number ("Holiday" + "Holidays" is not "Holiday"; "IMG_041" is "IMG").
    if (len > 0) {
        auto isWord = [](CharClass c) { return c == CharClass::Letter || c == CharClass::Mark; };
        CharClass last = ClassOf(v[0][len - 1]);
        bool continues = false;  // Does some name go on with the same kind of character?
        for (auto const& s : v) {
            if (s.size() > len) {
                CharClass next = ClassOf(s[len]);
                if ((isWord(last) && isWord(next)) || (last == CharClass::Digit && next == CharClass::Digit) ||
                    (last == CharClass::NoWords && (next == CharClass::Mark))) {
                    continues = true;
                }
            }
        }
        if (!continues && last == CharClass::NoWords) {
            // Written without spaces, so a cut can only be guessed. A lone character after a separator
            // ("報告書 第" + "報告書 第二") is the start of a number or a title, not a name: it is dropped.
            size_t at = len;
            while (at > 0 && !IsSeparator(v[0][at - 1])) {
                at--;
            }
            bool anyLonger = false;
            for (auto const& s : v) {
                anyLonger = anyLonger || s.size() > len;
            }
            if (anyLonger && at > 0 && len - at == 1) {
                len = at;
            }
        }
        if (continues) {
            while (len > 0 && (last == CharClass::Digit ? ClassOf(v[0][len - 1]) == CharClass::Digit
                                                         : isWord(ClassOf(v[0][len - 1])))) {
                len--;
            }
        }
        // Never between the two halves of a character outside the basic plane.
        if (len > 0 && (prefix ? IsHighSurrogate(v[0][len - 1]) : IsLowSurrogate(v[0][len - 1]))) {
            len--;
        }
    }
    std::wstring result = v[0].substr(0, len);
    if (!prefix) {
        std::reverse(result.begin(), result.end());
    }
    return TrimSeparators(result);
}

// The folder name for the items, or empty when they have nothing worth naming a folder after.
// Long enough to be a name: three letters, or two characters of a script written without spaces (写真).
bool LongEnough(std::wstring const& s, size_t letters) {
    if (s.size() >= letters) {
        return true;
    }
    return s.size() >= 2 && std::any_of(s.begin(), s.end(), [](wchar_t c) { return ClassOf(c) == CharClass::NoWords; });
}

std::wstring SmartFolderName(std::vector<std::wstring> const& paths) {
    std::vector<std::wstring> names;
    for (auto const& p : paths) {
        names.push_back(BaseName(p));
    }
    if (names.size() == 1) {
        // A file gives a folder named after it; a folder inside a folder of its own name would be silly.
        return IsRealDirectory(paths[0]) ? L"" : SanitizeName(names[0]);
    }
    std::wstring best = CommonEdge(names, true);
    if (!LongEnough(best, 3)) {
        std::wstring tail = CommonEdge(names, false);
        best = LongEnough(tail, 4) ? tail : L"";
    }
    // Digits alone are not a name.
    if (!best.empty() && std::all_of(best.begin(), best.end(), [](wchar_t c) { return ClassOf(c) == CharClass::Digit || IsSeparator(c); })) {
        return L"";
    }
    return LongEnough(best, 3) ? SanitizeName(best) : L"";
}

// Creates the folder through the shell's file operation, so Ctrl+Z can remove it again (as a step of its own,
// after the one that moves the items back). Returns false if the shell could not do it.
bool CreateFolderWithUndo(std::wstring const& parent, std::wstring const& name, HWND owner) {
    winrt::com_ptr<IFileOperation> op;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(op.put())))) {
        return false;
    }
    op->SetOperationFlags(FOF_NOCONFIRMMKDIR | FOF_SILENT | FOFX_ADDUNDORECORD | FOFX_NOMINIMIZEBOX);
    if (owner) {
        op->SetOwnerWindow(owner);
    }
    winrt::com_ptr<IShellItem> dest;
    if (FAILED(SHCreateItemFromParsingName(parent.c_str(), nullptr, IID_PPV_ARGS(dest.put()))) ||
        FAILED(op->NewItem(dest.get(), FILE_ATTRIBUTE_DIRECTORY, name.c_str(), nullptr, nullptr)) ||
        FAILED(op->PerformOperations())) {
        return false;
    }
    return IsRealDirectory(Join(parent, name));
}

// Creates the folder, with a number added to the name until the name is free.
bool CreateUniqueFolder(std::wstring const& parent, std::wstring const& base, std::wstring& created, HWND owner) {
    for (int n = 1; n < 1000; n++) {
        std::wstring name = n == 1 ? base : base + L" (" + std::to_wstring(n) + L")";
        std::wstring path = Join(parent, name);
        if (Exists(path)) {
            continue;
        }
        if (CreateFolderWithUndo(parent, name, owner)) {
            created = path;
            return true;
        }
        // The shell could not (or the name was taken in the meantime): plain creation, without an undo step.
        if (CreateDirectoryW(path.c_str(), nullptr)) {
            created = path;
            return true;
        }
        if (GetLastError() != ERROR_ALREADY_EXISTS && GetLastError() != ERROR_FILE_EXISTS) {
            return false;
        }
    }
    return false;
}

void DoGroup(Selection& sel) {
    BusyScope busy;
    if (!busy.owned) {
        return;
    }
    if (!sel.Resolve()) {
        MessageBoxW(sel.owner, L"These items are not all in the same folder, so they can't go into one new folder.",
                    CreateLabel().c_str(), MB_OK | MB_ICONINFORMATION);
        return;
    }
    std::wstring base = g_smartName ? SmartFolderName(sel.paths) : L"";
    if (base.empty()) {
        base = FolderNameSetting();
    }
    std::wstring folder;
    if (!CreateUniqueFolder(sel.parent, base, folder, sel.owner)) {
        Wh_Log(L"group: could not create a folder in %s (%lu)", sel.parent.c_str(), GetLastError());
        MessageBoxW(sel.owner, L"The folder could not be created here. You may not have permission, or the path is too long.",
                    CreateLabel().c_str(), MB_OK | MB_ICONWARNING);
        return;
    }
    SHChangeNotify(SHCNE_MKDIR, SHCNF_PATHW | SHCNF_FLUSH, folder.c_str(), nullptr);
    MoveInto(sel.paths, folder, sel.owner);
    if (ListChildren(folder, false).empty()) {
        // Nothing was moved (cancelled, or no access): the new folder is not left behind.
        RemoveDirectoryW(folder.c_str());
        SHChangeNotify(SHCNE_RMDIR, SHCNF_PATHW, folder.c_str(), nullptr);
        return;
    }
    SelectPaths({folder}, g_renameAfterGroup);
}

void DoUngroup(Selection& sel) {
    BusyScope busy;
    if (!busy.owned) {
        return;
    }
    if (!sel.Resolve()) {
        MessageBoxW(sel.owner, L"These items are not all in the same folder.", UnpackLabel().c_str(),
                    MB_OK | MB_ICONINFORMATION);
        return;
    }
    std::vector<std::wstring> dirs;
    bool refusedSystem = false, refusedLink = false;
    for (auto const& path : sel.paths) {
        DWORD attrs = GetFileAttributesW(path.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES || !(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
            continue;  // A file, or gone since the menu opened.
        }
        if (attrs & FILE_ATTRIBUTE_REPARSE_POINT) {
            refusedLink = true;
            continue;
        }
        if ((attrs & FILE_ATTRIBUTE_SYSTEM) || IsProtectedFolder(path)) {
            refusedSystem = true;
            continue;
        }
        dirs.push_back(path);
    }
    if (refusedSystem || refusedLink) {
        MessageBoxW(sel.owner,
                    refusedSystem ? L"System and profile folders can't be unpacked."
                                  : L"Junctions and symbolic links can't be unpacked.",
                    UnpackLabel().c_str(), MB_OK | MB_ICONINFORMATION);
    }
    if (dirs.empty()) {
        return;
    }
    size_t total = 0;
    for (auto const& dir : dirs) {
        total += ListChildren(dir, true).size();
    }
    if (total > 300) {
        std::wstring text = L"Move " + std::to_wstring(total) + L" items out of " +
                            (dirs.size() == 1 ? L"\"" + NameOf(dirs[0]) + L"\"" : std::to_wstring(dirs.size()) + L" folders") +
                            L"?\n\nYou can undo this with Ctrl+Z.";
        if (MessageBoxW(sel.owner, text.c_str(), UnpackLabel().c_str(), MB_YESNO | MB_ICONQUESTION) != IDYES) {
            return;
        }
    }

    struct Job {
        std::wstring original;  // Where the folder was.
        std::wstring current;   // Where it is now (renamed aside when a child has its name).
    };
    std::vector<Job> jobs;
    std::vector<std::wstring> moves;
    std::vector<std::wstring> released;
    for (auto const& dir : dirs) {
        Job job{dir, dir};
        auto kids = ListChildren(dir, true);
        std::wstring own = NameOf(dir);
        bool clash = std::any_of(kids.begin(), kids.end(), [&](std::wstring const& k) { return EqualNoCase(k, own); });
        if (clash) {
            // A child has the folder's own name: the folder steps aside so the child can take that name.
            std::wstring temp;
            for (int n = 1; n < 100 && temp.empty(); n++) {
                std::wstring candidate = Join(sel.parent, own + L" (unpacking" + (n > 1 ? L" " + std::to_wstring(n) : L"") + L")");
                if (!Exists(candidate)) {
                    temp = candidate;
                }
            }
            if (temp.empty() || !MoveFileW(dir.c_str(), temp.c_str())) {
                Wh_Log(L"unpack: could not rename %s (%lu)", dir.c_str(), GetLastError());
                MessageBoxW(sel.owner, (L"\"" + own + L"\" could not be unpacked: another program may be using it.").c_str(),
                            UnpackLabel().c_str(), MB_OK | MB_ICONINFORMATION);
                continue;
            }
            SHChangeNotify(SHCNE_RENAMEFOLDER, SHCNF_PATHW, dir.c_str(), temp.c_str());
            job.current = temp;
        }
        for (auto const& kid : kids) {
            moves.push_back(Join(job.current, kid));
            released.push_back(Join(sel.parent, kid));
        }
        jobs.push_back(std::move(job));
    }
    if (!moves.empty()) {
        MoveInto(moves, sel.parent, sel.owner);
    }
    for (auto const& job : jobs) {
        if (!RemoveEmptyFolder(job.current) && job.current != job.original && !Exists(job.original)) {
            // Something stayed in the folder: it gets its own name back.
            if (MoveFileW(job.current.c_str(), job.original.c_str())) {
                SHChangeNotify(SHCNE_RENAMEFOLDER, SHCNF_PATHW, job.current.c_str(), job.original.c_str());
            }
        }
    }
    if (g_selectAfterUnpack && !released.empty()) {
        std::vector<std::wstring> present;
        for (auto const& p : released) {
            if (Exists(p)) {
                present.push_back(p);
            }
        }
        SelectPaths(present, false);
    }
}

// ---------------------------------------------------------------------------------------------
// The menu
// ---------------------------------------------------------------------------------------------

struct HookedFlyout {
    void* key = nullptr;
    winrt::weak_ref<muxc::CommandBarFlyout> flyout;
    std::shared_ptr<void> opening;
    std::vector<std::shared_ptr<void>> clicks;
};
[[clang::no_destroy]] thread_local std::vector<HookedFlyout> t_hooked;

struct ThreadEntry {
    HANDLE thread = nullptr;  // Opened on the thread itself, so the id can't have been reused when we wait on it.
    mud::DispatcherQueue queue{nullptr};
};
std::mutex g_threadsMutex;
[[clang::no_destroy]] std::vector<ThreadEntry> g_threads;
thread_local bool t_registered = false;

void RegisterThisThread() {
    if (t_registered) {
        return;
    }
    t_registered = true;
    try {
        auto queue = mud::DispatcherQueue::GetForCurrentThread();
        if (queue) {
            HANDLE thread = OpenThread(SYNCHRONIZE, FALSE, GetCurrentThreadId());
            std::lock_guard<std::mutex> lock(g_threadsMutex);
            // Windows that have been closed are forgotten.
            for (auto it = g_threads.begin(); it != g_threads.end();) {
                if (!it->thread || WaitForSingleObject(it->thread, 0) == WAIT_OBJECT_0) {
                    if (it->thread) {
                        CloseHandle(it->thread);
                    }
                    it = g_threads.erase(it);
                } else {
                    ++it;
                }
            }
            ThreadEntry entry;
            entry.thread = thread;
            entry.queue = queue;
            g_threads.push_back(std::move(entry));
        }
    } catch (...) {
    }
}

bool IsOurs(muxc::ICommandBarElement const& element) {
    auto button = element.try_as<muxc::AppBarButton>();
    if (!button) {
        return false;
    }
    std::wstring tag{winrt::unbox_value_or<winrt::hstring>(button.Tag(), L"")};
    return tag.rfind(kTagPrefix, 0) == 0;
}

void RemoveOurs(muxc::CommandBarFlyout const& bar) {
    auto secondary = bar.SecondaryCommands();
    for (uint32_t i = secondary.Size(); i-- > 0;) {
        if (IsOurs(secondary.GetAt(i))) {
            secondary.RemoveAt(i);
        }
    }
}

bool InNavigationTree(HWND window) {
    for (HWND at = window; at; at = GetParent(at)) {
        wchar_t name[64];
        if (GetClassNameW(at, name, 64) && (wcscmp(name, L"NamespaceTreeControl") == 0 || wcscmp(name, L"SysTreeView32") == 0)) {
            return true;
        }
    }
    return false;
}

// A menu asked on a folder of the navigation pane is for that folder, not for the file list's selection.
bool MenuIsForNavigationPane() {
    if (InNavigationTree(GetFocus())) {
        return true;
    }
    POINT where = {};
    return GetCursorPos(&where) && InNavigationTree(WindowFromPoint(where));
}

// Explorer's own two-tone menu icons (outline plus accent) are SVG files in its package, one set per theme.
// Null in high contrast or when the file is not there; the caller then uses a plain glyph.
muxc::IconElement ExplorerIcon(wchar_t const* name) {
    HIGHCONTRASTW contrast = {sizeof(contrast)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) && (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        return nullptr;
    }
    wchar_t windows[MAX_PATH];
    UINT length = GetSystemWindowsDirectoryW(windows, MAX_PATH);
    if (!length || length >= MAX_PATH) {
        return nullptr;
    }
    try {
        // Light text means a dark theme.
        winrt::Windows::UI::ViewManagement::UISettings settings;
        bool dark = settings.GetColorValue(winrt::Windows::UI::ViewManagement::UIColorType::Foreground).G > 128;
        std::wstring path = std::wstring(windows) +
                            L"\\SystemApps\\MicrosoftWindows.Client.FileExp_cw5n1h2txyewy\\FileExplorerExtensions"
                            L"\\Assets\\images\\contrast-standard\\" +
                            (dark ? L"theme-dark\\" : L"theme-light\\") + name + L".svg";
        if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
            return nullptr;
        }
        std::replace(path.begin(), path.end(), L'\\', L'/');
        mux::Media::Imaging::SvgImageSource source{winrt::Windows::Foundation::Uri(winrt::hstring(L"file:///" + path))};
        source.RasterizePixelWidth(48);  // Three times the icon size, for high DPI.
        source.RasterizePixelHeight(48);
        muxc::ImageIcon icon;
        icon.Source(source);
        return icon;
    } catch (...) {
        return nullptr;
    }
}

muxc::AppBarButton MakeButton(wchar_t const* label, wchar_t const* image, wchar_t const* glyph, wchar_t const* tag) {
    muxc::AppBarButton button;
    button.Label(label);
    button.Tag(winrt::box_value(winrt::hstring{tag}));
    if (auto icon = ExplorerIcon(image)) {
        button.Icon(icon);
    } else {
        muxc::FontIcon fallback;
        fallback.FontFamily(mux::Media::FontFamily(L"Segoe Fluent Icons"));
        fallback.Glyph(glyph);
        button.Icon(fallback);
    }
    return button;
}

// Where our entries go. The menu's text is localized, so Explorer's own entries are told apart by their
// shortcuts: Alt+Enter is Properties and Shift+F10 is "Show more options".
uint32_t MenuInsertIndex(winrt::Windows::Foundation::Collections::IObservableVector<muxc::ICommandBarElement> const& commands) {
    using winrt::Windows::System::VirtualKey;
    MenuPosition position = g_menuPosition;
    if (position == MenuPosition::Top) {
        return 0;
    }
    uint32_t end = commands.Size();
    for (uint32_t i = 0; i < commands.Size(); i++) {
        auto button = commands.GetAt(i).try_as<muxc::AppBarButton>();
        if (!button) {
            continue;
        }
        bool properties = false;
        for (auto accelerator : button.KeyboardAccelerators()) {
            if (accelerator.Key() == VirtualKey::F10) {
                end = i;
            }
            properties = properties || accelerator.Key() == VirtualKey::Enter;
        }
        std::wstring hint{button.KeyboardAcceleratorTextOverride()};
        properties = properties || (hint.find(L"Alt") != std::wstring::npos && hint.find(L"Enter") != std::wstring::npos);
        if (properties && position == MenuPosition::AboveProperties) {
            return i;
        }
    }
    // Below Properties (also when Properties was not found): before the separator above "Show more options".
    if (end > 0 && end <= commands.Size() && commands.GetAt(end - 1).try_as<muxc::AppBarSeparator>()) {
        end--;
    }
    return end;
}

void OnMenuOpening(void* key, Inspectable const& sender) {
    if (g_unloading) {
        return;
    }
    auto bar = sender.try_as<muxc::CommandBarFlyout>();
    if (!bar) {
        return;
    }
    HookedFlyout* hooked = nullptr;
    for (auto& h : t_hooked) {
        if (h.key == key) {
            hooked = &h;
        }
    }
    if (!hooked) {
        return;
    }
    // The flyout is reused: what the last opening put in comes out first.
    hooked->clicks.clear();
    RemoveOurs(bar);

    if (MenuIsForNavigationPane()) {
        return;
    }
    auto sel = GatherSelection();
    if (!sel) {
        return;
    }

    auto weakBar = winrt::make_weak(bar);
    auto run = [weakBar, sel](bool group) {
        return [weakBar, sel, group](Inspectable const&, mux::RoutedEventArgs const&) {
            try {
                if (auto b = weakBar.get()) {
                    b.Hide();
                }
                if (g_unloading) {
                    return;
                }
                // After the menu has closed.
                auto queue = mud::DispatcherQueue::GetForCurrentThread();
                queue.TryEnqueue([sel, group]() {
                    RunningCommand running;
                    if (g_unloading) {
                        return;
                    }
                    try {
                        if (group) {
                            DoGroup(*sel);
                        } else {
                            DoUngroup(*sel);
                        }
                    } catch (...) {
                        Wh_Log(L"group/ungroup failed with an exception");
                    }
                });
            } catch (...) {
            }
        };
    };

    std::vector<muxc::AppBarButton> buttons;
    {
        auto button = MakeButton(CreateLabel().c_str(), L"newfolder", L"\uE8F4", kTagGroup);
        auto revoker = button.Click(winrt::auto_revoke, run(true));
        hooked->clicks.push_back(std::make_shared<decltype(revoker)>(std::move(revoker)));
        buttons.push_back(button);
    }
    if (sel->anyDirectory) {
        auto button = MakeButton(UnpackLabel().c_str(), L"windows.compressedfile.extract", L"\uED25", kTagUngroup);
        auto revoker = button.Click(winrt::auto_revoke, run(false));
        hooked->clicks.push_back(std::make_shared<decltype(revoker)>(std::move(revoker)));
        buttons.push_back(button);
    }

    auto secondary = bar.SecondaryCommands();
    uint32_t at = MenuInsertIndex(secondary);
    for (auto const& button : buttons) {
        secondary.InsertAt(at++, button);
    }
}

using AppendMenuItem_t = void(WINAPI*)(void* self, void* flyout, void* menuItem);
AppendMenuItem_t AppendMenuItem_Original;

// Explorer calls this for every command it puts in a menu. The first call for a flyout puts our handler on it.
void WINAPI AppendMenuItem_Hook(void* self, void* flyout, void* menuItem) {
    AppendMenuItem_Original(self, flyout, menuItem);
    if (g_unloading || !flyout) {
        return;
    }
    try {
        auto& bar = *(muxc::CommandBarFlyout*)flyout;
        void* key = *(void**)flyout;
        auto& all = t_hooked;
        all.erase(std::remove_if(all.begin(), all.end(), [](HookedFlyout const& h) { return !h.flyout.get(); }), all.end());
        for (auto const& h : all) {
            if (h.key == key) {
                return;
            }
        }
        RegisterThisThread();
        auto revoker = bar.Opening(winrt::auto_revoke, [key](Inspectable const& sender, Inspectable const&) {
            try {
                OnMenuOpening(key, sender);
            } catch (...) {
                Wh_Log(L"menu opening handler failed");
            }
        });
        HookedFlyout hooked;
        hooked.key = key;
        hooked.flyout = winrt::make_weak(bar);
        hooked.opening = std::make_shared<decltype(revoker)>(std::move(revoker));
        all.push_back(std::move(hooked));
    } catch (...) {
    }
}

// On a UI thread, at unload: our entries leave the reused menus and every handler is taken off.
void CleanupThisThread() {
    for (auto& h : t_hooked) {
        h.opening.reset();
        h.clicks.clear();
        try {
            if (auto bar = h.flyout.get()) {
                RemoveOurs(bar);
            }
        } catch (...) {
        }
    }
    std::vector<HookedFlyout>().swap(t_hooked);
}

// ---------------------------------------------------------------------------------------------
// Shortcuts: Ctrl+G creates the folder, Ctrl+Shift+G unpacks
// ---------------------------------------------------------------------------------------------

// True when the keyboard focus is in the file list (not in a rename box, the address bar, search...).
bool FocusIsInFileList() {
    HWND focus = GetFocus();
    if (!focus) {
        return false;
    }
    wchar_t name[64];
    return GetClassNameW(focus, name, 64) && (wcscmp(name, L"DirectUIHWND") == 0 || wcscmp(name, L"SysListView32") == 0);
}

bool ShortcutMatches(Shortcut const& sc, WPARAM key) {
    return sc.enabled && sc.key == key && sc.ctrl == (GetKeyState(VK_CONTROL) < 0) &&
           sc.shift == (GetKeyState(VK_SHIFT) < 0) && sc.alt == (GetKeyState(VK_MENU) < 0);
}

bool HandleShortcut(LPMSG msg) {
    if (g_unloading || !msg || (msg->message != WM_KEYDOWN && msg->message != WM_SYSKEYDOWN)) {
        return false;
    }
    Shortcut create, unpack;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        create = g_createShortcut;
        unpack = g_unpackShortcut;
    }
    bool ungroup = ShortcutMatches(unpack, msg->wParam);
    if (!ungroup && !ShortcutMatches(create, msg->wParam)) {
        return false;
    }
    if (!FocusIsInFileList()) {
        return false;
    }
    if (msg->lParam & (1 << 30)) {
        return true;  // Key held down: the repeats are swallowed, only the first press does something.
    }
    auto sel = GatherSelection();
    if (!sel) {
        return false;
    }
    if (ungroup && !sel->anyDirectory) {
        return false;
    }
    auto action = [sel, ungroup]() {
        RunningCommand running;
        if (g_unloading) {
            return;
        }
        try {
            if (ungroup) {
                DoUngroup(*sel);
            } else {
                DoGroup(*sel);
            }
        } catch (...) {
            Wh_Log(L"shortcut action failed with an exception");
        }
    };
    // After the key has been handled, not inside the message loop's key translation.
    bool queued = false;
    try {
        auto queue = mud::DispatcherQueue::GetForCurrentThread();
        queued = queue && queue.TryEnqueue(action);
    } catch (...) {
    }
    if (!queued) {
        action();
    }
    return true;
}

using TranslateAcceleratorW_t = int(WINAPI*)(HWND, HACCEL, LPMSG);
TranslateAcceleratorW_t TranslateAcceleratorW_Original;
int WINAPI TranslateAcceleratorW_Hook(HWND hwnd, HACCEL accel, LPMSG msg) {
    if (HandleShortcut(msg)) {
        return 1;
    }
    return TranslateAcceleratorW_Original(hwnd, accel, msg);
}

// ---------------------------------------------------------------------------------------------
// Installing the hook
// ---------------------------------------------------------------------------------------------

std::atomic<bool> g_extensionsHooked{false};

void HookExtensions(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK fileExplorerExtensionsDllHooks[] = {
        {{LR"(private: void __cdecl winrt::FileExplorerExtensions::implementation::MenuFlyoutControl::AppendMenuItem(struct winrt::Microsoft::UI::Xaml::Controls::CommandBarFlyout &,struct winrt::WindowsUdk::UI::MenuItem const &))"},
         &AppendMenuItem_Original,
         AppendMenuItem_Hook,
         false},
    };
    bool hooked = WindhawkUtils::HookSymbols(module, fileExplorerExtensionsDllHooks, ARRAYSIZE(fileExplorerExtensionsDllHooks));
    Wh_Log(L"HookSymbols returned %d, AppendMenuItem=%p", hooked ? 1 : 0, (void*)AppendMenuItem_Original);
}

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    const DWORD dataOnly = LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE;
    if (module && !(flags & dataOnly) && !g_extensionsHooked && !g_unloading) {
        HMODULE extensions = GetModuleHandleW(L"FileExplorerExtensions.dll");
        if (extensions && !g_extensionsHooked.exchange(true)) {
            Wh_Log(L"FileExplorerExtensions.dll has loaded, hooking it now");
            HookExtensions(extensions);
            Wh_ApplyHookOperations();
        }
    }
    return module;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"folder-unfolder start");
    LoadSettings();
    if (!WindhawkUtils::SetFunctionHook(TranslateAcceleratorW, TranslateAcceleratorW_Hook, &TranslateAcceleratorW_Original)) {
        Wh_Log(L"could not hook TranslateAcceleratorW, the shortcuts will not work");
    }
    HMODULE module = GetModuleHandleW(L"FileExplorerExtensions.dll");
    if (!module) {
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto loadLibrary = kernelBase ? (decltype(&LoadLibraryExW))GetProcAddress(kernelBase, "LoadLibraryExW") : nullptr;
        BOOL waiting = loadLibrary && WindhawkUtils::SetFunctionHook(loadLibrary, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
        Wh_Log(L"waiting for FileExplorerExtensions.dll: %d", waiting ? 1 : 0);
        return TRUE;
    }
    g_extensionsHooked = true;
    HookExtensions(module);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    std::vector<ThreadEntry> threads;
    {
        std::lock_guard<std::mutex> lock(g_threadsMutex);
        threads.swap(g_threads);
    }
    for (auto& entry : threads) {
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        bool queued = false;
        try {
            queued = done && entry.queue.TryEnqueue([done]() {
                CleanupThisThread();
                SetEvent(done);
            });
        } catch (...) {
        }
        if (queued) {
            // No timeout: the cleanup must have run before the code is unloaded. A thread that has exited can't run it.
            HANDLE handles[] = {done, entry.thread};
            WaitForMultipleObjects(entry.thread ? 2 : 1, handles, FALSE, INFINITE);
        }
        if (done) {
            CloseHandle(done);
        }
        if (entry.thread) {
            CloseHandle(entry.thread);
        }
    }
    std::lock_guard<std::mutex> lock(g_threadsMutex);
    std::vector<ThreadEntry>().swap(g_threads);
}

void Wh_ModUninit() {
    // A command that is still on a window's stack (a prompt or a progress dialog is open) has to finish first.
    while (g_runningCommands > 0) {
        Sleep(50);
    }
    Wh_Log(L"folder-unfolder end");
}

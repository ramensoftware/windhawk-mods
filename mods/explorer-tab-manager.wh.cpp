// ==WindhawkMod==
// @id              explorer-tab-manager
// @name            Explorer Tab Manager
// @description     Find, pin and reopen File Explorer tabs. Keep each project in its own workspace.
// @version         1.1.1
// @author          Maxxwell Quinn
// @github          https://github.com/MXXQN
// @license         MIT
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -fms-extensions -lcomdlg32 -lole32 -loleaut32 -lshell32 -luuid -ladvapi32 -lcrypt32 -ldwmapi -lgdi32 -luxtheme -lcomctl32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Tab Manager

Close File Explorer with a dozen tabs open. Next time, you’re back in the folder you were using, with the rest of your tabs in the same window.

Keep a separate workspace for each project, pin the folders you use every day and switch tabs with the mouse wheel.

![Explorer Tab Manager restoring tabs, reopening closed folders and switching workspaces](https://raw.githubusercontent.com/MXXQN/explorer-tab-manager/39388ea0e8ede4f2f11dbb9f5b28d745bdb16566/screenshots/explorer-tab-manager.gif)

Press **Ctrl+Shift+A** to open Tab Manager. Search by folder name, path or workspace to jump to a tab in any open workspace.

## Working across windows

Right-click an unpinned tab and choose **Move to workspace** to send it to another workspace. Keep at least one tab in the original window.

- Right-click a tab in Explorer or Tab Manager to open it side by side. Drag the shared edge to resize both windows. Pinned tabs and the last tab open as copies. Separate windows have their own temporary tabs and pins. Create a workspace with the current tabs to keep them.
- In Settings, choose **Default workspace for links** to send folder links to this window while it is open. **Ctrl+Shift+click** a folder in the file list or a folder shortcut in Start to open it separately. Turn off **Ctrl+Shift+click in Explorer** to keep range selection in the file list.
- Turn on **Double-click to go up** to open the parent folder by double-clicking empty space in the file list.

## Faster startup

Explorer opens your active folder first and loads the other tabs in the background.

**Have a lot of tabs or slow network drives?** Turn on **Load tabs on demand** in **Tab Manager → Settings**. Only your active tab and pins open right away. Open the rest from **On demand**, one at a time or all at once.

## Features

- **Folder links.** Open folders in the same window. If a folder is already open, Explorer switches to its tab without moving it. You can exclude specific folders.
- **Workspaces.** Press **Ctrl+Shift+Space** to create a workspace from your current tabs or start with Home and your pins. Keep projects open side by side. The last workspace you close comes back next time. Removing an open workspace keeps its tabs in a separate window. Keep at least one saved workspace.
- **Pinned tabs.** Right-click a tab or press **Ctrl+Shift+P** to keep it on the left and protect it from accidental closure.
- **Recently closed.** Press **Ctrl+Shift+T** to reopen a tab or window. Browse up to 200 entries across restarts. Clear today, the last 7 or 30 days, or the entire list.
- **Recovery.** Preview up to five saved sessions and restore only the missing folders.
- **Navigation.** Go back within a tab and remember your selection and scroll position. Press **Ctrl+Alt+N** to open a separate window.
- **Tab actions.** Right-click a search result to pin or close a tab, open it in a separate window or create a desktop shortcut. The shortcut stays on your desktop and opens the folder even if you remove the mod.

## Make it yours

**Workspace themes.** Right-click the Workspaces button and choose **Edit workspace**. Pick a color, choose from over 3,000 icons and decide whether to show the name. The tab bar updates as you go. Exporting a workspace saves its tabs and appearance together.

**Mouse and keyboard.** Turn on wheel scrolling to switch tabs, double-click to close a tab or use **Ctrl+Tab** to alternate between your two most recent tabs. Change or clear shortcuts in **Tab Manager → Keyboard shortcuts**.

Your settings apply to your Windows account. Use **Reset** to return to the Windhawk defaults.

## Compatibility

- Requires Windows 11 with native File Explorer tabs and Windhawk. No extra app needed. Disable other mods that restore tabs or redirect folder links.
- Tab bar buttons and pin icons require a compatible x64 build (26300 or later) and matching Explorer symbols. On earlier builds, use keyboard shortcuts.
- Some links briefly open another window. Shortcuts that only focus Explorer may omit the folder path. Windows may report a different tab order after you drag tabs.

Sessions stay local to your Windows account. Exported workspaces (`.etmw`), settings (`.etms`) and desktop shortcuts can contain readable paths. Only import workspaces you trust.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- openFoldersInTabs: true
  $name: Open folders in the current window
  $description: Reuse open tabs and open new folders on the right. Ctrl+Alt+N opens a separate window by default. Tab manager can override this default for your account.
- excludedFolders: ""
  $name: Open these folders in separate windows
  $description: Enter full folder paths separated by |. Includes subfolders. Applies to external links, not normal navigation within a tab. Tab manager can override this default for your account.
- autoSave: true
  $name: Save changes while Explorer is open
  $description: Keep a stable session on disk in case Explorer restarts unexpectedly. Tab manager can override this default for your account.
- keepHistory: true
  $name: Keep five recovery points and an emergency copy
  $description: In Tab manager, click Recovery to preview saved folders before restoring. Tab manager can override this default for your account.
- tabShortcuts: true
  $name: Enable Tab manager and Explorer tab shortcuts
  $description: Press Ctrl+Shift+A by default. Choose Keyboard shortcuts in Tab manager to change the keys.
- showTabManagerButton: true
  $name: Show Tab manager button next to +
  $description: Requires a compatible x64 tab strip on build 26300 or later. Ctrl+Shift+A also opens Tab manager. Tab manager can override this default for your account.
- showWorkspacesButton: true
  $name: Show the Workspaces button on the left
  $description: Requires a compatible x64 tab strip on build 26300 or later. Ctrl+Shift+Space opens Workspaces. Tab manager can override this default for your account.
- showPinIcon: true
  $name: Show pin icon on pinned tabs
  $description: Turn this off to keep the original folder icons. Pinned tabs stay on the left and keep their close protection. Tab manager can override this default for your account.
- recentSwitch: false
  $name: Enable the last active tab shortcut (Ctrl+Tab by default)
  $description: Switch back and forth between the two most recently used tabs. Tab manager can override this default for your account.
- useWorkspaces: true
  $name: Enable workspaces
  $description: Keep several workspaces open in separate windows. Ctrl+Shift+Space opens the list by default. Tab manager can override this default for your account.
- onDemand: false
  $name: Load other tabs on demand
  $description: Requires Tab manager. Open the active folder and pins first. Load other folders from On demand. Tab manager can override this default for your account.
- rememberView: true
  $name: Remember selection and scroll position
  $description: Keep one selected file and scroll position per folder in memory while the mod runs. Tab manager can override this default for your account.
- wheelSwitch: false
  $name: Switch tabs with the mouse wheel
  $description: Roll over an Explorer tab to select the previous or next tab. Tab manager can override this default for your account.
- doubleClickClose: false
  $name: Double-click a tab to close it
  $description: Only applies to the selected tab when at least one other tab is open. Tab manager can override this default for your account.
- doubleClickUp: false
  $name: Double-click to go up
  $description: Double-click empty space in the file list to open the parent folder. Tab manager can override this default for your account.
- separateFileClick: true
  $name: Ctrl+Shift+click in Explorer
  $description: Open a folder separately when folder links open in tabs. Turn off for range selection. Tab manager can override this default for your account.
- tabsAccountSid: ""
  $name: Limit single-window mode to one Windows account
  $description: Limits window grouping, Back history and the native tab strip buttons to this account. Leave empty for all enabled accounts.
- accountSid: ""
  $name: Windows account SID
  $description: Leave empty for all accounts. To limit the mod to one account, enter the SID shown by whoami /user.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <uiautomation.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <commdlg.h>
#include <uxtheme.h>
#include <sddl.h>
#include <wincrypt.h>
#include <wil/resource.h>
#include <shlobj.h>
#include <shldisp.h>
#include <exdisp.h>
#include <tlogstg.h>
#include <wrl/client.h>
#include <algorithm>
#include <cmath>
#include <atomic>
#include <array>
#include <mutex>
#include <memory>
#include <string>
#include <vector>
#include <functional>

using Microsoft::WRL::ComPtr;
using Locations = std::vector<std::wstring>;
// Older Explorer builds can close the folder window when the native
// tab strip is attached. Keep the standalone panel independent of XAML.
static constexpr bool supportsNativeStrip(DWORD build) {
    return build >= 26300;
}

#if defined(_M_X64)
static bool nativeStripAvailable() {
    static const bool supported = [] {
        wchar_t value[16]{};
        DWORD bytes = sizeof(value);
        if (RegGetValueW(HKEY_LOCAL_MACHINE,
                         L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                         L"CurrentBuildNumber", RRF_RT_REG_SZ, nullptr,
                         value, &bytes) != ERROR_SUCCESS) return false;
        DWORD build = 0;
        for (auto c : value) {
            if (!c) return supportsNativeStrip(build);
            if (c < L'0' || c > L'9' || build > 999999) return false;
            build = build * 10 + (c - L'0');
        }
        return false;
    }();
    return supported;
}
#endif

static constexpr UINT newTabCommand = 0xA21B;
static constexpr UINT selectTabByIndexCommand = 0xA221;
static HANDLE stopEvent, worker;
static std::atomic<bool> openFoldersInTabs, autoSave, keepHistory, tabShortcuts, recentSwitch;

static std::atomic<bool> showPinIcon{true}, showTabManagerButton{true}, showWorkspacesButton{true};
static std::atomic<bool> useWorkspaces, onDemand, rememberView, wheelSwitch, doubleClickClose;
static std::atomic<bool> doubleClickUp, separateFileClick{true};

// Remember failed writes so a later checkpoint can retry.
static thread_local bool sessionWriteFailed{};
static thread_local size_t recoveryRevision=1;

static bool hasClass(HWND window, PCWSTR name) {
    wchar_t value[64]{};
    return GetClassNameW(window, value, ARRAYSIZE(value)) && !wcscmp(value, name);
}

struct Tab {
    ComPtr<IUnknown> identity;
    ComPtr<IShellBrowser> browser;
    std::wstring path;
    HWND handle{};
};

static wil::unique_cotaskmem_ptr<ITEMIDLIST> folderId(IShellBrowser* browser) {
    ComPtr<IShellView> view;
    ComPtr<IFolderView> folderView;
    ComPtr<IPersistFolder2> folder;
    if (FAILED(browser->QueryActiveShellView(&view)) || FAILED(view.As(&folderView)) ||
        FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder)))) return {};
    wil::unique_cotaskmem_ptr<ITEMIDLIST> id;
    if (FAILED(folder->GetCurFolder(wil::out_param(id)))) return {};
    return id;
}

// Keep a small, short-lived cache of PIDLs observed in real Explorer views.
// Never keep a browser interface alive across scans. Invalidate on shell
// restart, and always bypass cached IDs when retrying a failed restore.
using FolderId = wil::unique_cotaskmem_ptr<ITEMIDLIST>;
struct RecentFolder {
    std::wstring path;
    FolderId id;
    ULONGLONG seen;
};
static thread_local std::vector<RecentFolder>* recentFolders;

static std::wstring parsingName(PCIDLIST_ABSOLUTE id) {
    PWSTR name = nullptr;
    SHGetNameFromIDList(id, SIGDN_DESKTOPABSOLUTEPARSING, &name);
    std::wstring result = name ? name : L"";
    CoTaskMemFree(name);
    return result;
}

static std::wstring location(IShellBrowser* browser) {
    auto id = folderId(browser);
    if (!id) return {};
    auto path = parsingName(id.get());
    if (recentFolders && path.size() >= 3 && path[1] == L':' && path[2] == L'\\') {
        auto& entries = *recentFolders;
        auto it = std::find_if(entries.begin(), entries.end(), [&](const auto& e) {
            return e.path == path;
        });
        if (it == entries.end()) {
            if (entries.size() == 64) entries.erase(entries.begin());
            entries.push_back({path, std::move(id), GetTickCount64()});
        } else {
            it->id = std::move(id);
            it->seen = GetTickCount64();
        }
    }
    return path;
}

static FolderId resolveFolder(const std::wstring& path, bool useCache) {
    if (useCache && recentFolders) {
        const auto now = GetTickCount64();
        for (const auto& entry : *recentFolders) {
            if (entry.path != path || now - entry.seen > 60000) continue;
            FolderId copy(ILCloneFull(entry.id.get()));
            if (copy && parsingName(copy.get()) == path) {
                DWORD attr = GetFileAttributesW(path.c_str());
                if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY))
                    return copy;
            }
            break;
        }
    }
    FolderId id;
    const HRESULT hr = SHParseDisplayName(path.c_str(), nullptr, wil::out_param(id), 0, nullptr);
    if (FAILED(hr)) return {};
    return id;
}

static HWND activeTab(HWND frame) {
    return FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr);
}

// Explorer can register a shell view that never acquired a tab on the strip.
// In a minimized window real tabs can be zero-sized too, but they retain
// their offset below the toolbar. Never discard the active tab.
static bool hasTabSlot(HWND frame, HWND child) {
    if (!child || GetParent(child) != frame || !hasClass(child, L"ShellTabWindowClass")) return false;
    if (child == activeTab(frame)) return true;
    RECT r{};
    if (!GetWindowRect(child, &r) || r.right != r.left || r.bottom != r.top) return true;
    POINT p{r.left, r.top};
    return !ScreenToClient(frame, &p) || p.x != 0 || p.y != 0;
}

static size_t tabCount(HWND frame) {
    size_t count = 0;
    HWND child = nullptr;
    while ((child = FindWindowExW(frame, child, L"ShellTabWindowClass", nullptr)))
        if (hasTabSlot(frame, child)) ++count;
    return count;
}

static ComPtr<IDispatch> shellEntry(IShellWindows* windows, long i) {
    VARIANT index{};
    index.vt = VT_I4;
    index.lVal = i;
    ComPtr<IDispatch> entry;
    if (windows->Item(index, &entry) != S_OK) return {};
    return entry;
}

static bool resolveTab(IDispatch* entry, HWND frame, HWND wanted, Tab& result) {
    ComPtr<IServiceProvider> services;
    ComPtr<IWebBrowser2> web;
    SHANDLE_PTR owner = 0;
    if (!entry || FAILED(entry->QueryInterface(IID_PPV_ARGS(&web))) || FAILED(web->get_HWND(&owner)) ||
        reinterpret_cast<HWND>(owner) != frame ||
        FAILED(entry->QueryInterface(IID_PPV_ARGS(&services))) ||
        FAILED(services->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&result.browser))) ||
        FAILED(result.browser->GetWindow(&result.handle)) ||
        (wanted && wanted != result.handle) || !hasTabSlot(frame, result.handle) ||
        FAILED(entry->QueryInterface(IID_PPV_ARGS(&result.identity)))) return false;
    result.path = location(result.browser.Get());
    return !result.path.empty();
}

// Numeric window properties form a one-way description of the managed
// strip. No path or process-local pointer crosses the Explorer boundary.
static constexpr PCWSTR pinSlot = L"ExplorerTabManager.Slot.2";
static constexpr PCWSTR pinRank = L"ExplorerTabManager.Rank.2";
static constexpr PCWSTR pinMarked = L"ExplorerTabManager.Mark.2";
static constexpr PCWSTR pinWanted = L"ExplorerTabManager.Pins.2";
static constexpr unsigned pinMenuEnabled = 8;
static constexpr PCWSTR pinReady = L"ExplorerTabManager.Ready.2";
[[maybe_unused]] static constexpr PCWSTR pinStatus = L"ExplorerTabManager.PinStatus.2";
static UINT pinSync() {
    static UINT message = RegisterWindowMessageW(L"ExplorerTabManager.SyncPins.2");
    return message;
}
static size_t number(HWND h, PCWSTR key) {return reinterpret_cast<size_t>(GetPropW(h,key));}
static void mark(HWND h, PCWSTR key, size_t value) {
    if (number(h,key) == value) return;
    if (value) SetPropW(h,key,reinterpret_cast<HANDLE>(value));
    else RemovePropW(h,key);
}

// Hints only. The shell can reorder registrations between calls, so
// findView still verifies both the frame and the tab HWND via COM.
static thread_local std::vector<HWND> shellSlots;

// Only accept a complete snapshot. COM registration and the tab HWNDs can
// appear or disappear in different orders while Explorer is building its UI.
static std::vector<Tab> readTabs(IShellWindows* windows, HWND frame) {
    std::vector<Tab> result;
    long count = 0;
    if (FAILED(windows->get_Count(&count)) || count<0) return {};
    if (shellSlots.size()!=static_cast<size_t>(count)) shellSlots.assign(count,nullptr);
    for (long i = 0; i < count; ++i) {
        Tab tab;
        if (!resolveTab(shellEntry(windows, i).Get(), frame, nullptr, tab)) continue;
        shellSlots[i]=tab.handle;
        // Registration can shift during enumeration. A repeated HWND and
        // a missing tab can otherwise look like a complete window.
        if (std::any_of(result.begin(), result.end(), [&](const Tab& known) {
                return known.handle == tab.handle;
            })) return {};
        result.push_back(std::move(tab));
    }
    if (tabCount(frame) != result.size()) return {};
    // A hot reload can leave a live Explorer with a different registration
    // order. Reuse only a complete, one-to-one set of verified positions.
    if (number(frame,pinWanted)) {
        std::vector<size_t> slots(result.size(), result.size());
        for (size_t i=0;i<result.size();++i) {
            auto slot=number(result[i].handle,pinSlot);
            if (!slot || slot>slots.size() || slots[slot-1]!=result.size()) return result;
            slots[slot-1]=i;
        }
        auto registration=std::move(result);
        result.clear();
        for (auto index:slots) result.push_back(std::move(registration[index]));
    }
    return result;
}

static bool equalPath(const std::wstring& a, const std::wstring& b) {
    return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_EQUAL;
}

constexpr size_t maxSessionBytes = 4 * 1024 * 1024;
constexpr size_t maxEncryptedBytes = maxSessionBytes + 64 * 1024;
constexpr size_t maxTabs = 4096;
constexpr size_t maxParsingName = 32767;

static std::wstring sessionFilePath() {
    alignas(TOKEN_USER) BYTE user[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE]{};
    DWORD length = 0;
    if (!GetTokenInformation(GetCurrentProcessToken(), TokenUser, user, sizeof(user), &length)) return {};
    wil::unique_hlocal_string sid;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(user)->User.Sid, &sid)) return {};
    std::vector<wchar_t> directory(32768);
    if (!Wh_GetModStoragePath(directory.data(), directory.size())) return {};
    return std::wstring(directory.data()) + L"\\session-" + sid.get() + L".bin";
}

// The session payload ends with a MULTI_SZ.
// Bound every scan by the size of the input, including its final empty string.
static Locations parseFolders(PCWSTR text, size_t chars) {
    Locations paths;
    while (chars > 1) {
        const auto end = std::find(text, text + chars, L'\0');
        size_t length = static_cast<size_t>(end - text);
        if (!length || length == chars || length > maxParsingName || paths.size() == maxTabs) return {};
        paths.emplace_back(text, length);
        chars -= length + 1;
        text = end + 1;
    }
    if (chars != 1 || *text != L'\0') return {};
    return paths;
}

static Locations readSnapshot(HANDLE file, DWORD& activeIndex) {
    LARGE_INTEGER size;
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 ||
        size.QuadPart > static_cast<LONGLONG>(maxEncryptedBytes)) return {};
    std::vector<BYTE> encrypted(static_cast<size_t>(size.QuadPart));
    DWORD read = 0;
    if (!ReadFile(file, encrypted.data(), static_cast<DWORD>(encrypted.size()), &read, nullptr) ||
        read != encrypted.size()) return {};
    DATA_BLOB input{read, encrypted.data()}, plain{};
    if (!CryptUnprotectData(&input, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &plain)) return {};
    wil::unique_hlocal_ptr<BYTE> cleanup(plain.pbData);
    // Version 1: four UTF-16 characters, a 16-bit tab index, and the folders.
    if (plain.cbData < 8 * sizeof(wchar_t) || plain.cbData > maxSessionBytes ||
        plain.cbData % sizeof(wchar_t)) return {};
    PCWSTR text = reinterpret_cast<PCWSTR>(plain.pbData);
    if (wmemcmp(text, L"ETM1", 4)) return {};
    auto paths = parseFolders(text + 5, plain.cbData / sizeof(wchar_t) - 5);
    if (text[4] >= paths.size()) return {};
    activeIndex = text[4];
    return paths;
}

static Locations loadSession(PCWSTR path, DWORD& activeIndex) {
    wil::unique_hfile file(CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    return file ? readSnapshot(file.get(), activeIndex) : Locations{};
}

static bool atomicWrite(PCWSTR path, const BYTE* data, DWORD length) {
    GUID guid;
    wchar_t suffix[40];
    if (FAILED(CoCreateGuid(&guid)) || !StringFromGUID2(guid, suffix, ARRAYSIZE(suffix))) return false;
    auto temporary = std::wstring(path) + suffix;
    wil::unique_hfile file(CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!file) return false;
    DWORD written = 0;
    bool complete = WriteFile(file.get(), data, length, &written, nullptr) &&
                    written == length && FlushFileBuffers(file.get());
    file.reset();
    if (complete && MoveFileExW(temporary.c_str(), path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
    DeleteFileW(temporary.c_str());
    return false;
}

static bool saveSession(PCWSTR path, const Locations& paths, DWORD activeIndex) {
    if (!*path || paths.empty() || paths.size() > maxTabs || activeIndex >= paths.size()) return false;
    std::vector<wchar_t> data{L'E', L'T', L'M', L'1', static_cast<wchar_t>(activeIndex)};
    for (const auto& folder : paths) {
        if (folder.empty() || folder.size() > maxParsingName || folder.find(L'\0') != folder.npos ||
            data.size() + folder.size() + 2 > maxSessionBytes / sizeof(wchar_t)) return false;
        data.insert(data.end(), folder.c_str(), folder.c_str() + folder.size() + 1);
    }
    data.push_back(0);
    DATA_BLOB plain{static_cast<DWORD>(data.size() * sizeof(wchar_t)), reinterpret_cast<BYTE*>(data.data())};
    DATA_BLOB encrypted{};
    // Windhawk can share its mod directory between Windows accounts.
    if (!CryptProtectData(&plain, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &encrypted)) return false;
    wil::unique_hlocal_ptr<BYTE> cleanup(encrypted.pbData);
    if (encrypted.cbData > maxEncryptedBytes) return false;

    return atomicWrite(path, encrypted.pbData, encrypted.cbData);
}

// Keep the last complete session on disk even while Explorer is open.
// Rotate the backup only when the folder list changes. Repeated launches
// and tab selection changes must not erase a distinct recovery point.
// A change in the set of paths creates a recovery point. Changing selection
// only updates the active index, leaving the five distinct backups intact.

static std::wstring historyFile(const std::wstring& path, unsigned slot) {
    return path + (slot == 1 ? L".previous" : L".previous" + std::to_wstring(slot));
}

// A sudden collapse of a whole strip can also be Explorer shutting down.
// Keep an independent rescue copy outside the normal rotation.
static constexpr bool largeDrop(size_t oldCount, size_t newCount) {
    return oldCount >= 3 && newCount <= oldCount / 2;
}

static bool archiveSession(const std::wstring& path, const Locations& paths, DWORD index,
                           bool rescue) {
    // Invalidate previews even if rotation stops halfway through.
    ++recoveryRevision;
    auto latest = historyFile(path, 1);
    DWORD saved = 0;
    if (rescue && keepHistory) {
        auto safe = path + L".rescue";
        if (!saveSession(safe.c_str(), paths, index) ||
            loadSession(safe.c_str(), saved) != paths || saved != index) return false;
    }
    if (loadSession(latest.c_str(), saved) == paths && saved == index) return true;
    // Do not move any recovery file until the new encrypted copy is durable.
    auto staged = path + L".rotate";
    if (!saveSession(staged.c_str(), paths, index) ||
        loadSession(staged.c_str(), saved) != paths || saved != index) return false;
    if (keepHistory) {
        for (unsigned i = 5; i > 1; --i) {
            auto src = historyFile(path, i - 1);
            auto dest = historyFile(path, i);
            if (!MoveFileExW(src.c_str(), dest.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) &&
                GetLastError() != ERROR_FILE_NOT_FOUND) return false;
        }
    }
    return MoveFileExW(staged.c_str(), latest.c_str(),
                       MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
}

static bool persistSession(const std::wstring& path, const Locations& paths, DWORD index) {
    sessionWriteFailed = true;
    if (path.empty() || paths.empty() || index >= paths.size()) return false;
    DWORD previousIndex = 0;
    auto previous = loadSession(path.c_str(), previousIndex);
    if (previous == paths && index == previousIndex) {
        sessionWriteFailed = false;
        return true;
    }
    if (!previous.empty() && previous != paths &&
        !archiveSession(path, previous, previousIndex, largeDrop(previous.size(), paths.size()))) return false;
    if (!saveSession(path.c_str(), paths, index)) return false;
    sessionWriteFailed = loadSession(path.c_str(), previousIndex) != paths || previousIndex != index;
    return !sessionWriteFailed;
}

static bool isLandingPage(const std::wstring& path) {
    return equalPath(path, L"::{679f85cb-0220-4080-b29b-5540cc05aab6}") ||
           equalPath(path, L"::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}") ||
           equalPath(path, L"::{20d04fe0-3aea-1069-a2d8-08002b30309d}");
}

static bool stopped(DWORD timeout) {
    return WaitForSingleObject(stopEvent, timeout) != WAIT_TIMEOUT;
}

static bool isFolderPath(const std::wstring& path) {
    return (path.size() >= 3 && path[1] == L':' && path[2] == L'\\') ||
           (path.starts_with(L"\\\\") && !path.starts_with(L"\\\\.\\"));
}

// Exclusions affect incoming folder requests. A folder visited inside a
// managed tab stays in that tab and keeps its normal Back history.
static bool matchesExclusion(const std::wstring& path, const std::wstring& rules) {
    if (!isFolderPath(path)) return false;
    for (size_t start = 0; start < rules.size();) {
        auto end = rules.find(L'|', start);
        auto rule = rules.substr(start, end - start);
        auto first = rule.find_first_not_of(L" \t\"");
        if (first != rule.npos) {
            rule = rule.substr(first, rule.find_last_not_of(L" \t\"") - first + 1);
            for (auto& c : rule) if (c == L'/') c = L'\\';
            while (rule.size() > 3 && rule.back() == L'\\') rule.pop_back();
            if (isFolderPath(rule) && rule.size() <= path.size() &&
                (path.size() == rule.size() || rule.back() == L'\\' || path[rule.size()] == L'\\') &&
                equalPath(rule, path.substr(0, rule.size()))) return true;
        }
        if (end == rules.npos) break;
        start = end + 1;
    }
    return false;
}

static std::wstring folderRules();
static bool excludedFolder(const std::wstring& path) {
    auto rules=folderRules();
    return !rules.empty() && matchesExclusion(path,rules);
}

static constexpr PCWSTR independentFrame = L"ExplorerTabManager.Separate.1";
static constexpr PCWSTR excludedFrame = L"ExplorerTabManager.Excluded.1";
static constexpr unsigned separateSpace=100000001; // Outside the saved workspace ID range.
static bool independent(HWND frame) {
    return frame && GetPropW(frame, independentFrame) == frame;
}

struct SeparateRequest {
    std::wstring path;
    ULONGLONG until = 0;
    bool accept(const std::wstring& incoming) {
        if (until && GetTickCount64() >= until) { path.clear(); until = 0; }
        if (!until || !equalPath(incoming, path)) return false;
        path.clear();
        until = 0;
        return true;
    }
};
static thread_local SeparateRequest separateRequest;

static bool keepSeparate(HWND frame, const std::wstring& path) {
    if (!separateRequest.accept(path)) {
        if(!excludedFolder(path)) return false;
        return SetPropW(frame,excludedFrame,frame)!=FALSE;
    }
    return SetPropW(frame, independentFrame, frame) != FALSE;
}

static bool canSeparate(const std::wstring& folder) {
    return isFolderPath(folder) || isLandingPage(folder) ||
           equalPath(folder, L"::{645FF040-5081-101B-9F08-00AA002F954E}");
}

static bool openSeparate(HWND host, const Tab& tab) {
    if (!openFoldersInTabs || !canSeparate(tab.path) || activeTab(host) != tab.handle ||
        GetForegroundWindow() != host) return false;
    auto id = folderId(tab.browser.Get());
    if (!id || !equalPath(location(tab.browser.Get()), tab.path)) return false;
    separateRequest = {tab.path, GetTickCount64() + 7000};
    if (SUCCEEDED(tab.browser->BrowseObject(id.get(), SBSP_ABSOLUTE | SBSP_NEWBROWSER))) return true;
    separateRequest = {};
    return false;
}

static ComPtr<ITravelLogStg> travelLog(const Tab& tab) {
    ComPtr<IServiceProvider> services;
    ComPtr<ITravelLogStg> log;
    if (FAILED(tab.identity.As(&services)) ||
        FAILED(services->QueryService(__uuidof(ITravelLogStg), IID_PPV_ARGS(&log)))) return {};
    return log;
}

static ComPtr<ITravelLogEntry> relativeEntry(ITravelLogStg* log, int offset) {
    ComPtr<ITravelLogEntry> entry;
    if (FAILED(log->GetRelativeEntry(offset, &entry))) return {};
    return entry;
}

static std::wstring entryPath(ITravelLogEntry* entry) {
    if (!entry) return {};
    wil::unique_cotaskmem_string path;
    const HRESULT hr = entry->GetURL(wil::out_param(path));
    if (FAILED(hr) || !path) return {};
    return path.get();
}

// Keep a small per-tab Back list in memory for a close/reopen. No extra
// browsing history is written to the encrypted session file.
struct TabHistory {
    HWND handle{};
    std::wstring folder;
    Locations back;
};

static std::vector<TabHistory> captureHistory(const std::vector<Tab>& tabs,
                                              const std::vector<TabHistory>& previous) {
    std::vector<TabHistory> result;
    result.reserve(tabs.size());
    for (const auto& tab : tabs) {
        auto cached = std::find_if(previous.begin(), previous.end(), [&](const auto& item) {
            return tab.handle && tab.handle == item.handle && tab.path == item.folder;
        });
        if (cached != previous.end()) {
            result.push_back(*cached);
            continue;
        }
        TabHistory item{tab.handle, tab.path, {}};
        auto log = travelLog(tab);
        if (log && equalPath(entryPath(relativeEntry(log.Get(), 0).Get()), tab.path)) {
            for (int offset = -1; offset >= -8; --offset) {
                auto path = entryPath(relativeEntry(log.Get(), offset).Get());
                if (!isFolderPath(path) || path.size() > maxParsingName) break;
                item.back.push_back(std::move(path));
            }
        } else if (log) {
            // A just-registered tab may publish its folder before the log.
            item.handle = nullptr;
        }
        result.push_back(std::move(item));
    }
    return result;
}

// Only remove the first entry we replaced in a newly opened view: Home,
// or the requested folder after moving it to its saved position. Do not
// change a tab if the user has already built up a navigation history.
static void setInitialHistory(const Tab& tab, const std::wstring& landing, const Locations& back) {
    if (!openFoldersInTabs || equalPath(landing, tab.path) ||
        (landing.empty() && back.empty())) return;
    auto log = travelLog(tab);
    if (!log) return;
    auto current = relativeEntry(log.Get(), 0);
    auto previous = relativeEntry(log.Get(), -1);
    if (!current || !equalPath(entryPath(current.Get()), tab.path) ||
        relativeEntry(log.Get(), 1) || !equalPath(location(tab.browser.Get()), tab.path)) return;
    if (landing.empty()) {
        // A native background tab starts directly at the requested folder.
        if (previous) return;
    } else if (!previous || !equalPath(entryPath(previous.Get()), landing) ||
               relativeEntry(log.Get(), -2) || FAILED(log->RemoveEntry(previous.Get()))) return;
    for (const auto& path : back) {
        if (!isFolderPath(path) || stopped(0)) break;
        auto separator = path.find_last_of(L'\\');
        PCWSTR title = separator + 1 < path.size() ? path.c_str() + separator + 1 : path.c_str();
        ComPtr<ITravelLogEntry> inserted;
        if (FAILED(log->CreateEntry(path.c_str(), title, current.Get(), TRUE, &inserted)) ||
            !inserted) break;
        current = std::move(inserted);
    }
}

struct FolderLoad {
    size_t slot;
    std::wstring from, to;
    Locations back;
    ULONGLONG started;
};

static bool finishLoad(std::vector<Tab>& tabs, const FolderLoad& load, bool setHistory = true) {
    auto& tab = tabs[load.slot];
    DWORD delay = 8;
    do {
        if (!IsWindow(tab.handle)) return false;
        auto current = location(tab.browser.Get());
        if (equalPath(current, load.to)) {
            tab.path = load.to;
            if (setHistory) setInitialHistory(tab, load.from, load.back);
            return true;
        }
        if (!current.empty() && !equalPath(current, load.from)) return false;
        if (GetTickCount64() - load.started >= 3500) break;
        if (stopped(delay)) break;
        delay = std::min<DWORD>(delay * 2, 50);
    } while (true);
    return false;
}

static bool startLoad(std::vector<Tab>& tabs, size_t slot, const std::wstring& path,
                      PCIDLIST_ABSOLUTE id, const Locations& back, std::vector<FolderLoad>& loads) {
    auto& tab = tabs[slot];
    if (equalPath(tab.path, path)) return true;
    if (stopped(0) || !IsWindow(tab.handle) ||
        FAILED(tab.browser->BrowseObject(id, SBSP_SAMEBROWSER | SBSP_ABSOLUTE))) return false;
    loads.push_back({slot, tab.path, path, back, GetTickCount64()});
    return true;
}

// Wait for the tab strip itself, not the much later ShellWindows registration.
// Posting multiple commands before activation can leave an unplaced shell view.
static HWND waitForSlot(HWND frame, HWND origin, const HWND* known, size_t count) {
    const auto deadline = GetTickCount64() + 4000;
    while (GetTickCount64() < deadline && !stopped(9)) {
        if (!IsWindow(frame)) break;
        HWND created = activeTab(frame);
        if (!created || created == origin) continue;
        if (std::find(known, known + count, created) != known + count) break;
        RECT r{};
        if (!GetWindowRect(created, &r)) continue;
        POINT top{r.left, r.top};
        if (IsRectEmpty(&r) && ScreenToClient(frame, &top) && !top.x && !top.y) continue;
        if (tabCount(frame) != count + 1 || !hasTabSlot(frame, origin)) continue;
        if (activeTab(frame) == created) return created;
    }
    return nullptr;
}

// Windows 11 uses this additional, undocumented BrowseObject bit for
// "Open in new tab". Do not rely on HRESULT alone. Check the extra shell
// view, the original selection and the destination before accepting it.
// https://github.com/DarkionAvey/windhawk-gpu-accelerated-explorer-view/blob/main/docs/additional-gestures-0.9.310.md
static constexpr UINT backgroundTab = 0x400;

static HWND openBackgroundTab(HWND frame, const Tab& origin, PCIDLIST_ABSOLUTE folder,
                              const std::vector<HWND>& known, bool* rejected = nullptr) {
    if (stopped(0) || activeTab(frame) != origin.handle || tabCount(frame) != known.size()) return nullptr;
    if (FAILED(origin.browser->BrowseObject(folder, SBSP_ABSOLUTE | SBSP_SAMEBROWSER |
                                                    SBSP_OPENMODE | backgroundTab))) {
        if (rejected) *rejected = true;
        return nullptr;
    }
    const auto deadline = GetTickCount64() + 1700;
    do {
        if (activeTab(frame) != origin.handle) break;
        HWND found = nullptr;
        HWND child = nullptr;
        while ((child = FindWindowExW(frame, child, L"ShellTabWindowClass", nullptr))) {
            if (std::find(known.begin(), known.end(), child) != known.end() ||
                !hasTabSlot(frame, child)) continue;
            if (found) return nullptr;
            found = child;
        }
        if (found && tabCount(frame) == known.size() + 1) return found;
    } while (GetTickCount64() < deadline && !stopped(6));
    return nullptr;
}

static BOOL CALLBACK findShellPane(HWND child, LPARAM result) {
    if (!hasClass(child, L"SHELLDLL_DefView")) return TRUE;
    *reinterpret_cast<HWND*>(result) = child;
    return FALSE;
}

// Explorer adds the HWND before the shell view can service COM requests.
// Let it finish creating the list and process any close already in its queue.
// A nonstandard view falls back to registration through IShellWindows.
static HWND waitForBackgroundView(HWND frame, HWND child, size_t count, ULONGLONG created) {
    const auto limit = created + 320;
    do {
        if (!IsWindowEnabled(frame) || !hasTabSlot(frame, child) ||
            tabCount(frame) != count) return nullptr;
        HWND pane = nullptr;
        EnumChildWindows(child, findShellPane, reinterpret_cast<LPARAM>(&pane));
        if (pane) {
            // The next native tab can cover the settling time of this one.
            auto elapsed=GetTickCount64()-created;
            if (elapsed<8 && stopped(static_cast<DWORD>(8-elapsed))) return nullptr;
            if (IsChild(child,pane) && hasTabSlot(frame,child) &&
                IsWindowEnabled(frame) && tabCount(frame)==count) return pane;
        }
    } while (GetTickCount64() < limit && !stopped(6));
    return nullptr;
}

// Registration may complete out of order. Use the expected COM index as
// a hint only and never navigate a shell view other than the new HWND.
static bool registerTab(IShellWindows* windows, HWND frame, HWND created,
                        std::vector<Tab>& tabs) {
    const auto deadline = GetTickCount64() + 4000;
    DWORD delay = 5;
    do {
        if (!hasTabSlot(frame, created)) return false;
        long count = 0;
        const long next = static_cast<long>(tabs.size());
        if (SUCCEEDED(windows->get_Count(&count)) && count > next) {
            for (long j = 0; j < count; ++j) {
                // ShellWindows covers all workspaces. A new registration is
                // normally at the global tail, not the local tab count.
                const long index = count-j-1;
                Tab tab;
                if (!resolveTab(shellEntry(windows, index).Get(), frame, created, tab)) continue;
                if (std::any_of(tabs.begin(), tabs.end(), [&](const Tab& old) {
                        return !hasTabSlot(frame, old.handle) || old.identity.Get() == tab.identity.Get();
                    })) return false;
                tabs.push_back(std::move(tab));
                return true;
            }
        }
        if (stopped(delay)) break;
        delay = std::min<DWORD>(delay + 4, 25);
    } while (GetTickCount64() < deadline);
    return false;
}

static bool addBlankTab(IShellWindows* windows, HWND frame, std::vector<Tab>& tabs) {
    HWND origin = activeTab(frame);
    if (!origin || tabCount(frame) != tabs.size() ||
        !PostMessageW(origin, WM_COMMAND, newTabCommand, 0)) return false;
    std::vector<HWND> known;
    for (const auto& tab : tabs) known.push_back(tab.handle);
    HWND created = waitForSlot(frame, origin, known.data(), known.size());
    return created && registerTab(windows, frame, created, tabs) &&
           activeTab(frame) == created && tabCount(frame) == tabs.size();
}

static bool appendForegroundTab(IShellWindows* windows, HWND frame, std::vector<Tab>& tabs,
                      const std::wstring& path, PCIDLIST_ABSOLUTE id, HWND* created,
                      const Locations& back) {
    // Start with Explorer's ordinary New Tab command for an incoming link.
    // Let Explorer build the Back entry itself using normal navigation. Do
    // not insert a synthetic travel entry into a newly created shell view.
    wil::unique_cotaskmem_ptr<ITEMIDLIST> previous;
    if (!back.empty()) {
        const auto active = activeTab(frame);
        for (const auto& tab : tabs) {
            if (tab.handle == active && equalPath(tab.path, back.front())) {
                previous = folderId(tab.browser.Get());
                break;
            }
        }
    }
    if (!addBlankTab(windows, frame, tabs)) return false;
    const auto slot = tabs.size() - 1;
    auto visit = [&](const std::wstring& target, PCIDLIST_ABSOLUTE pidl, bool removeHome) {
        if (activeTab(frame) != tabs.back().handle || stopped(0)) return false;
        std::vector<FolderLoad> loads;
        return startLoad(tabs, slot, target, pidl, {}, loads) &&
               (loads.empty() || finishLoad(tabs, loads.front(), removeHome));
    };
    if (previous && !visit(back.front(), previous.get(), true)) return false;
    if (!visit(path, id, !previous)) return false;
    *created = tabs.back().handle;
    return true;
}

static void selectTabByIndex(HWND frame, size_t index) {
    HWND previous = FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr);
    if (!previous || index >= tabCount(frame)) return;
    if (!SendMessageTimeoutW(frame, WM_COMMAND, selectTabByIndexCommand, index + 1,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 300, nullptr)) return;
    // The shell can acknowledge the command before it updates the active
    // tab HWND. Let the subsequent snapshot observe the change.
    const auto deadline = GetTickCount64() + 200;
    while (FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) == previous &&
           GetTickCount64() < deadline && !stopped(10)) {}
}

static constexpr PCWSTR pendingSurface = L"ExplorerTabManager.PendingSurface.1";

static bool usableFrame(HWND frame, bool incoming = false) {
    if (!IsWindowVisible(frame) || !IsWindowEnabled(frame) || GetWindow(frame, GW_OWNER) ||
        !hasClass(frame, L"CabinetWClass")) return false;
    DWORD cloaked = 0;
    if (FAILED(DwmGetWindowAttribute(frame, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) return false;
    return !cloaked || (incoming && cloaked == DWM_CLOAKED_APP && GetPropW(frame, pendingSurface));
}

// Explorer enumerates tabs in registration order. A drag can change their
// visual order, so verify the actual HWND after selecting by position.
static bool activateTab(HWND frame, HWND desired, size_t guess, size_t count) {
    if (!desired || GetParent(desired) != frame || guess >= count) return false;
    HWND previous = activeTab(frame);
    if (previous == desired) return true;
    // Explorer may still be busy opening another window. Wait for the
    // requested tab, never sweep unrelated tabs after a slow response.
    for (int attempt = 0; attempt < 2 && !stopped(0); ++attempt) {
        if (activeTab(frame) != previous || tabCount(frame) != count ||
            !hasTabSlot(frame, desired) || !IsWindowEnabled(frame)) break;
        if (!PostMessageW(frame, WM_COMMAND, selectTabByIndexCommand, guess + 1)) break;
        const auto limit = GetTickCount64() + (attempt ? 650 : 430);
        do {
            auto active = activeTab(frame);
            if (active == desired) return true;
            if (active != previous || !hasTabSlot(frame, desired)) return false;
        } while (GetTickCount64() < limit && !stopped(4));
    }
    return activeTab(frame) == desired;
}

// Prepare the new view off the active tab. Opening the previous directory
// first gives Explorer a real Back entry without showing Home or navigating
// the original tab. Only the verified destination may become active.
static bool appendTab(IShellWindows* windows, HWND frame, std::vector<Tab>& tabs,
                      const std::wstring& path, PCIDLIST_ABSOLUTE id, HWND* created,
                      const Locations& back) {
    const HWND current = activeTab(frame);
    auto origin = std::find_if(tabs.begin(), tabs.end(),
        [current](const Tab& tab) { return current && tab.handle == current; });
    if (origin == tabs.end() || !origin->browser || !usableFrame(frame) ||
        IsIconic(frame) || tabCount(frame) != tabs.size()) return false;
    FolderId previous;
    if (!back.empty() && equalPath(origin->path, back.front()))
        previous = folderId(origin->browser.Get());
    std::vector<HWND> known;
    for (auto& tab : tabs) known.push_back(tab.handle);
    const size_t slot = tabs.size();
    bool rejected = false;
    auto child = openBackgroundTab(frame, *origin, previous ? previous.get() : id, known, &rejected);
    if (!child) {
        // A timeout can mean the shell accepted a request but the tab is
        // still registering. Never issue a second request in that case.
        if (!rejected || stopped(0) || activeTab(frame) != current ||
            tabCount(frame) != slot || !equalPath(location(origin->browser.Get()), origin->path))
            return false;
        return appendForegroundTab(windows, frame, tabs, path, id, created, back);
    }
    auto intact = [&] {
        return !stopped(0) && usableFrame(frame) && activeTab(frame) == current &&
               hasTabSlot(frame, child) && tabCount(frame) == slot + 1;
    };
    if (!intact() || !registerTab(windows, frame, child, tabs) || !intact()) return false;
    auto& added = tabs.back();
    const auto& first = previous ? back.front() : path;
    if (!equalPath(added.path, first) &&
        (!isLandingPage(added.path) ||
         !finishLoad(tabs, {slot, added.path, first, {}, GetTickCount64()}, false))) return false;
    if (previous) {
        std::vector<FolderLoad> loads;
        if (!intact() || !equalPath(location(added.browser.Get()), first) ||
            !startLoad(tabs, slot, path, id, {}, loads) ||
            (!loads.empty() && !finishLoad(tabs, loads.front(), false))) return false;
    }
    if (!intact() || !equalPath(location(added.browser.Get()), path) ||
        !activateTab(frame, child, slot, slot + 1)) return false;
    *created = child;
    return true;
}

static ComPtr<IShellFolderViewDual> folderView(const Tab& tab) {
    ComPtr<IWebBrowser2> web;
    ComPtr<IDispatch> document;
    ComPtr<IShellFolderViewDual> view;
    if (FAILED(tab.identity.As(&web)) || FAILED(web->get_Document(&document)) ||
        !document || FAILED(document.As(&view))) return {};
    return view;
}

// The automation interface works across the 32-bit tool / 64-bit Explorer
// boundary. Preserve "Show in folder" without clearing an existing selection
// when a link merely opens a directory.
static bool copySelection(const Tab& source, const Tab& destination) {
    auto view = folderView(source);
    ComPtr<FolderItems> selection;
    long count = 0;
    if (!view || FAILED(view->SelectedItems(&selection)) || !selection ||
        FAILED(selection->get_Count(&count))) return false;
    if (!count) return true;
    auto target = folderView(destination);
    if (!target) return false;
    for (long i = 0; i < count; ++i) {
        VARIANT index{};
        index.vt = VT_I4;
        index.lVal = i;
        ComPtr<FolderItem> item;
        if (stopped(0) || FAILED(selection->Item(index, &item)) || !item) return false;
        VARIANT selected{};
        selected.vt = VT_DISPATCH;
        selected.pdispVal = item.Get();
        auto flags = i == 0 ? SVSI_SELECT | SVSI_DESELECTOTHERS | SVSI_FOCUSED | SVSI_ENSUREVISIBLE
                            : SVSI_SELECT;
        if (FAILED(target->SelectItem(&selected, flags))) return false;
    }
    return true;
}

// Build the strip in saved order. An explicit folder changes the selection,
// never the position of a saved tab. A new destination goes at the end.
struct RestorePlan {
    Locations folders;
    size_t select = 0;
};

static RestorePlan planRestore(const Locations& saved, size_t selected, const std::wstring& opened,
                               bool appendOnly = false) {
    RestorePlan plan{saved, selected < saved.size() ? selected : 0};
    // A retry only fills gaps in the saved list. The first live tab can
    // be a new link, so its index may lie beyond the end of that list.
    if (appendOnly || isLandingPage(opened)) return plan;
    if (!saved.empty() && equalPath(saved[plan.select], opened)) return plan;
    auto match = std::find_if(saved.begin(), saved.end(), [&](const auto& path) {
        return equalPath(path, opened);
    });
    plan.select = static_cast<size_t>(match - saved.begin());
    if (match == saved.end()) plan.folders.push_back(opened);
    return plan;
}

// The first slot temporarily shows the requested folder. A retry may
// continue this operation only if its HWND, target and every already
// opened slot match the exact prefix of the original plan.
static bool pendingHandoff(const Locations& expected, size_t selected,
                           const Locations& actual, HWND first, HWND original) {
    if (!original || first != original || !selected || selected >= expected.size() ||
        actual.empty() || actual.size() > selected + 1 ||
        equalPath(expected.front(), expected[selected]) ||
        !equalPath(actual.front(), expected[selected])) return false;
    for (size_t i = 1; i < actual.size(); ++i)
        if (!equalPath(actual[i], expected[i])) return false;
    return true;
}

// Closing and restoring a minimized Explorer window normally triggers a
// second desktop animation. Limit this override to the restore operation.
static void disableTransitions(HWND frame, BOOL disabled) {
    DwmSetWindowAttribute(frame, DWMWA_TRANSITIONS_FORCEDISABLED, &disabled, sizeof(disabled));
}

static bool showHost(HWND frame) {
    if (!IsIconic(frame)) return true;
    disableTransitions(frame, TRUE);
    ShowWindowAsync(frame, SW_RESTORE);
    const auto limit = GetTickCount64() + 650;
    while (IsIconic(frame) && GetTickCount64() < limit && !stopped(8)) {}
    if (hasClass(frame, L"CabinetWClass")) disableTransitions(frame, FALSE);
    return !IsIconic(frame) && usableFrame(frame);
}

// The shell can have a path, an item count and even accessible rows while
// the view itself has not been laid out. Invalidate only the visible pane.
static bool presentFolder(HWND frame, const Tab& tab, bool refresh = false) {
    const auto until = GetTickCount64() + (refresh ? 450 : 180);
    do {
        if (activeTab(frame) != tab.handle || IsIconic(frame) || !usableFrame(frame)) return false;
        ComPtr<IShellView> view;
        HWND pane = nullptr;
        RECT rect{};
        if (SUCCEEDED(tab.browser->QueryActiveShellView(&view)) && view &&
            SUCCEEDED(view->GetWindow(&pane)) && pane && IsChild(tab.handle, pane) &&
            IsWindowVisible(pane) && GetClientRect(pane, &rect) && !IsRectEmpty(&rect)) {
            // A repaint alone cannot repopulate a stale list. Request a real
            // shell refresh once after activation, never on an idle scan.
            if (refresh && isFolderPath(tab.path) && tab.path[1] == L':' &&
                activeTab(frame) == tab.handle && equalPath(location(tab.browser.Get()), tab.path)) {
                auto automation = folderView(tab);
                ComPtr<FolderItems> selection;
                long count = 0;
                if (automation && SUCCEEDED(automation->SelectedItems(&selection)) && selection &&
                    SUCCEEDED(selection->get_Count(&count)) && !count &&
                    activeTab(frame) == tab.handle && IsWindowEnabled(frame))
                    view->Refresh();
            }
            if (activeTab(frame) != tab.handle || !IsChild(tab.handle, pane)) return false;
            RedrawWindow(pane, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_FRAME);
            return true;
        }
    } while (GetTickCount64() < until && !stopped(12));
    return false;
}

static bool restore(IShellWindows* windows, HWND frame, const Locations& saved, DWORD savedIndex,
                    std::vector<Tab> tabs, const std::vector<TabHistory>& histories,
                    bool appendOnly, std::vector<HWND>& restoredOrder, bool resume, HWND& presented) {
    presented=nullptr;
    if (tabs.empty() || saved.empty()) return false;
    const bool ordered = resume || (tabs.size() == 1 && !appendOnly);
    auto opened = tabs.front().path;
    RestorePlan plan = planRestore(saved, savedIndex, opened, appendOnly || !ordered);
    Locations existing;
    if (!ordered) {
        // Leave a window with multiple pre-existing tabs untouched.
        for (const auto& tab : tabs) existing.push_back(tab.path);
    }
    const bool prioritize = ordered && plan.select != 0;
    const auto& requested = plan.folders[plan.select];
    const bool relocate = prioritize && !equalPath(requested, plan.folders.front());
    const Locations empty;
    Locations linkHistory;
    if (ordered && plan.select == saved.size() && savedIndex < saved.size() &&
        isFolderPath(saved[savedIndex])) linkHistory.push_back(saved[savedIndex]);
    auto historyFor = [&](size_t i) -> const Locations& {
        if (i == saved.size()) return linkHistory;
        return i < histories.size() && histories[i].folder == plan.folders[i] ?
               histories[i].back : empty;
    };
    std::vector<FolderLoad> loads;
    std::vector<FolderLoad> finished;
    auto drain = [&](size_t keep) {
        bool ok = true;
        while (loads.size() > keep) {
            if (finishLoad(tabs, loads.front(), false)) finished.push_back(std::move(loads.front()));
            else ok = false;
            loads.erase(loads.begin());
        }
        return ok;
    };
    FolderId firstId;
    HWND expected = activeTab(frame);
    bool complete = true;
    // Display the requested folder immediately, before parsing any other
    // paths. The native command appends at the end, so keep this first
    // view usable until the saved position is ready for the handoff.
    if (prioritize && !equalPath(opened, requested)) {
        if (!isLandingPage(opened) || activeTab(frame) != tabs.front().handle) return false;
        auto id = resolveFolder(requested, true);
        if (!id || activeTab(frame) != expected ||
            !equalPath(location(tabs.front().browser.Get()), opened) ||
            !startLoad(tabs, 0, requested, id.get(), empty, loads) || !drain(0)) return false;
        presentFolder(frame, tabs.front());
        if (relocate) {
            setInitialHistory(tabs.front(), opened, empty);
            finished.clear();
        } else if (!finished.empty()) {
            finished.front().back = historyFor(0);
        }
        opened = requested;
    }
    // Resolve each destination only when Explorer is ready for it. A slow
    // drive later in the strip cannot delay the first folder's navigation.
    auto handoff = [&]() {
        auto& tab = tabs[plan.select];
        if (!tab.browser || !hasTabSlot(frame, tab.handle) ||
            !equalPath(location(tab.browser.Get()), requested)) return false;
        // Don't navigate a view the user has already changed. Select
        // the identical destination before reusing the first slot.
        if (!equalPath(location(tabs.front().browser.Get()), requested)) return false;
        if (activeTab(frame) == tabs.front().handle) {
            if (!isLandingPage(requested) && !copySelection(tabs.front(), tab)) return false;
            if (activeTab(frame) == tabs.front().handle) selectTabByIndex(frame, plan.select);
        }
        if (relocate) {
            firstId = resolveFolder(plan.folders.front(), true);
            if (!firstId || activeTab(frame) == tabs.front().handle ||
                !equalPath(location(tabs.front().browser.Get()), requested) ||
                !startLoad(tabs, 0, plan.folders.front(), firstId.get(), historyFor(0), loads) ||
                !drain(0)) return false;
        }
        return true;
    };

    std::vector<HWND> known;
    for (const auto& tab : tabs) known.push_back(tab.handle);
    // Allow one background view to build while Explorer opens the next.
    // Keep the HWND in known immediately, but never use it for navigation
    // until its pane or its registered shell view is confirmed.
    struct PendingPane { HWND child{}; size_t slot{}; ULONGLONG created{}; } waiting;
    auto registerTarget = [&](HWND child,size_t slot) {
        if (!registerTab(windows,frame,child,tabs)) return false;
        auto& tab=tabs.back();
        const auto& target=plan.folders[slot];
        return equalPath(tab.path,target) || (isLandingPage(tab.path) &&
            finishLoad(tabs,{tabs.size()-1,tab.path,target,{},GetTickCount64()},false));
    };
    auto finishPane = [&]() {
        if (!waiting.child) return true;
        auto p=waiting;
        waiting={};
        if (!waitForBackgroundView(frame,p.child,known.size(),p.created)) {
            if (stopped(0) || !usableFrame(frame) || tabCount(frame)!=known.size() ||
                !hasTabSlot(frame,p.child)) return false;
            return registerTarget(p.child,p.slot);
        }
        tabs.push_back({{}, {}, {}, p.child});
        return true;
    };
    const size_t start = resume ? tabs.size() : 0;
    if (resume && start > plan.select && !handoff()) return false;
    for (size_t i = start; i < plan.folders.size(); ++i) {
        const auto& target = plan.folders[i];
        if (stopped(0) || !IsWindow(frame)) return false;
        if (!ordered) {
            auto match = std::find_if(existing.begin(), existing.end(),
                [&](const auto& p) { return equalPath(p, target); });
            if (match != existing.end()) {
                existing.erase(match);
                continue;
            }
        }
        if (ordered && i == 0 && equalPath(opened, target)) continue;
        if (ordered && !i && relocate) continue;
        auto id = resolveFolder(target, ordered);
        if (!id) {
            complete = false;
            if (ordered && (!i || i <= plan.select)) return false;
            continue;
        }
        if (ordered && !i) {
            if (activeTab(frame) != expected ||
                !equalPath(location(tabs.front().browser.Get()), opened) ||
                !startLoad(tabs, 0, target, id.get(), historyFor(0), loads) || !drain(0)) return false;
            presentFolder(frame, tabs.front());
            continue;
        }
        if (ordered) {
            if (!usableFrame(frame) || !IsWindow(tabs.back().handle)) return false;
            const HWND current = activeTab(frame);
            auto origin = std::find_if(tabs.begin(), tabs.end(),
                [current](const Tab& tab) { return tab.handle == current; });
            if (origin == tabs.end() || !origin->browser) return false;
            HWND created = openBackgroundTab(frame, *origin, id.get(), known);
            if (!created) return false;
            known.push_back(created);
            const auto openedAt=GetTickCount64();
            if (!finishPane() || stopped(0) || !usableFrame(frame) || !hasTabSlot(frame,created) ||
                tabCount(frame)!=known.size() || activeTab(frame)!=current) return false;
            if (i!=plan.select && historyFor(i).empty()) {
                waiting={created,i,openedAt};
                continue;
            }
            // Handoff and history need COM anyway. Waiting for a DefView
            // before registration only penalizes virtual shell folders.
            if (!registerTarget(created,i)) return false;
            if (!historyFor(i).empty())
                finished.push_back({tabs.size() - 1, {}, target, historyFor(i), 0});
            if (prioritize && i == plan.select && tabs.size() == plan.select + 1) {
                if (!handoff()) return false;
            }
        } else {
            if (activeTab(frame) != expected || !addBlankTab(windows, frame, tabs)) return false;
            expected = tabs.back().handle;
            if (!startLoad(tabs, tabs.size() - 1, target, id.get(),
                           historyFor(i), loads) || !drain(0)) return false;
        }
    }
    if (!finishPane() || !drain(0) || !complete) return false;
    if ((ordered && tabs.size() != plan.folders.size()) || tabCount(frame) != tabs.size()) return false;
    if (ordered) {
        restoredOrder.clear();
        for (const auto& tab : tabs) restoredOrder.push_back(tab.handle);
    }
    if (ordered && activeTab(frame)==tabs[plan.select].handle &&
        presentFolder(frame,tabs[plan.select])) presented=tabs[plan.select].handle;
    // History maintenance can require many COM calls. Restore the requested
    // tab first so the user can already work while history is being filled.
    for (const auto& load : finished) {
        if (stopped(0) || !IsWindow(frame)) return false;
        setInitialHistory(tabs[load.slot], load.from, load.back);
    }
    return true;
}

static bool sameSingleTab(HWND frame, const Tab& tab) {
    return usableFrame(frame, true) && !IsIconic(frame) && tabCount(frame) == 1 &&
           activeTab(frame) == tab.handle && equalPath(location(tab.browser.Get()), tab.path);
}

// Check one registered shell view without resolving every open folder.
// The cached slot is only a hint. Always verify the real frame and tab.
static Tab findView(IShellWindows* windows, HWND frame, HWND child, long hint,
                    size_t registeredHostTabs = 0) {
    long count = 0;
    if (!child || FAILED(windows->get_Count(&count)) || count < 1) return {};
    // A new Explorer process often exposes its HWND well before registering
    // a ShellWindows entry. Avoid walking the entire existing strip each tick.
    if (registeredHostTabs && static_cast<size_t>(count) <= registeredHostTabs) return {};
    if (shellSlots.size()==static_cast<size_t>(count)) {
        auto slot=std::find(shellSlots.begin(),shellSlots.end(),child);
        if (slot!=shellSlots.end()) hint=static_cast<long>(slot-shellSlots.begin());
    }
    if (hint < 0 || hint >= count) hint = count - 1;
    for (long attempt = 0; attempt < count; ++attempt) {
        const long slot = (hint + count - attempt) % count;
        Tab tab;
        if (resolveTab(shellEntry(windows, slot).Get(), frame, child, tab)) {
            if (shellSlots.size()==static_cast<size_t>(count)) shellSlots[slot]=child;
            return tab;
        }
    }
    return {};
}

// Prefer an existing match anywhere on this desktop. Otherwise use the first
// eligible window in Z order. Never repurpose an existing tab, even on Home.
static bool routeFolder(IShellWindows* windows, HWND source, const Tab& incoming,
                         const std::vector<HWND>& hosts, HWND cachedFrame,
                         const std::vector<HWND>& strip, const Locations& snapshot) {
    HWND target = nullptr;
    std::vector<Tab> tabs;
    HWND desired = nullptr;
    size_t index = 0;
    for (HWND host : hosts) {
        if (!usableFrame(host) || host == source || !tabCount(host)) continue;
        // A repeated link normally needs one lookup, even with many tabs.
        // Never keep COM objects alive between scans or trust a stale path.
        if (host == cachedFrame && strip.size() == snapshot.size() && strip.size() == tabCount(host)) {
            auto active = std::find(strip.begin(), strip.end(), activeTab(host));
            auto found = active == strip.end() ? snapshot.end() : snapshot.begin() + (active-strip.begin());
            if (found == snapshot.end() || !equalPath(*found, incoming.path))
                found = std::find_if(snapshot.begin(), snapshot.end(), [&](const auto& path) {
                    return equalPath(path, incoming.path);
                });
            if (found != snapshot.end()) {
                size_t slot = static_cast<size_t>(found - snapshot.begin());
                auto tab = findView(windows, host, strip[slot], static_cast<long>(slot));
                if (tab.handle && equalPath(tab.path, incoming.path)) {
                    desired = tab.handle;
                    index = slot;
                    target = host;
                    tabs.clear();
                    tabs.push_back(std::move(tab));
                    break;
                }
            }
        }
        auto current = readTabs(windows, host);
        if (current.empty()) continue;
        auto match = std::find_if(current.begin(), current.end(), [&](const Tab& tab) {
            return equalPath(incoming.path, tab.path);
        });
        if (match != current.end()) {
            if (!match->handle) return false;
            desired = match->handle;
            index = static_cast<size_t>(match - current.begin());
            target = host;
            tabs = std::move(current);
            break;
        }
        if (!target) {
            target = host;
            tabs = std::move(current);
        }
    }
    if (!target || !sameSingleTab(source, incoming) || stopped(0)) return false;
    if (!desired) {
        if (!showHost(target)) return false;
        // Use the source Explorer's PIDL directly, including on a 32-bit tool host.
        auto id = folderId(incoming.browser.Get());
        if (!id || !sameSingleTab(source, incoming)) return false;
        index = tabs.size();
        Locations back;
        HWND origin = activeTab(target);
        for (const auto& tab : tabs) {
            if (tab.handle == origin && isFolderPath(tab.path)) {
                back.push_back(tab.path);
                break;
            }
        }
        if (!appendTab(windows, target, tabs, incoming.path, id.get(), &desired, back)) return false;
    }
    // Select an existing tab before restoring a minimized window so the
    // old folder doesn't flash first. Some builds require a visible frame.
    const bool minimized = IsIconic(target);
    if (minimized) activateTab(target, desired, index, tabCount(target));
    if (!showHost(target) || !activateTab(target, desired, index, tabCount(target))) return false;
    auto destination = std::find_if(tabs.begin(), tabs.end(), [desired](const Tab& tab) {
        return tab.handle == desired;
    });
    if (destination == tabs.end() || !sameSingleTab(source, incoming) ||
        !equalPath(location(destination->browser.Get()), incoming.path) ||
        (!isLandingPage(incoming.path) && !copySelection(incoming, *destination))) return false;

    // Only dismiss the newly observed one-tab window, after verifying both
    // ends again. If either view changed or a command failed, leave it open.
    if (stopped(0) || !usableFrame(target) || activeTab(target) != desired ||
        !equalPath(location(destination->browser.Get()), incoming.path) ||
        !sameSingleTab(source, incoming)) return false;
    if (GetForegroundWindow() == source) SetForegroundWindow(target);
    if (tabCount(source) != 1 || activeTab(source) != incoming.handle ||
        !IsWindowEnabled(source) || activeTab(target) != desired ||
        !PostMessageW(source, WM_CLOSE, 0, 0)) return false;
    // A minimized pane was zero-sized. Invalidate only that pane, and
    // leave the one-time post-restore Refresh to Session.
    if (minimized) presentFolder(target, *destination);
    return true;
}

static constexpr DWORD routeTimeoutMs = 5000;
static constexpr DWORD closeTimeoutMs = 1500;

// Clip only the temporary frame, leaving the host window's redraw state
// and the WinUI composition style intact.
// If Explorer stalls in COM, a separate timer releases the clip.
class TransferWindow {
    HWND frame;
    HWND behind{};
    DWORD pid = 0, tid = 0;
    PTP_TIMER timer{};
    std::atomic<bool> clipped{false};
    bool transitions = false;

    bool valid() const {
        DWORD process = 0;
        return tid && GetWindowThreadProcessId(frame, &process) == tid &&
               process == pid && hasClass(frame, L"CabinetWClass");
    }
    static constexpr UINT placement = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                      SWP_ASYNCWINDOWPOS | SWP_NOOWNERZORDER;
    void reveal() {
        if (!clipped || !valid()) return;
        RECT box{};
        // Respect a new region set by the application itself.
        if (GetWindowRgnBox(frame, &box) != NULLREGION ||
            SetWindowRgn(frame, nullptr, TRUE)) clipped = false;
    }
    static void CALLBACK timeout(PTP_CALLBACK_INSTANCE, void* context, PTP_TIMER) {
        static_cast<TransferWindow*>(context)->reveal();
    }
public:
    bool matches(HWND window) const { return window == frame && valid(); }

    explicit TransferWindow(HWND window) : frame(window) {
        LONG_PTR style = GetWindowLongPtrW(frame, GWL_EXSTYLE);
        if (style & (WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE) ||
            GetWindow(frame, GW_OWNER) || IsIconic(frame) || tabCount(frame) > 1) return;
        tid = GetWindowThreadProcessId(frame, &pid);
        if (!tid || GetPropW(frame, pendingSurface)) return;
        disableTransitions(frame, TRUE);
        transitions = true;
        RECT box{};
        DWORD cloak = 0;
        if (GetWindowRgnBox(frame, &box) == ERROR &&
            (!IsWindowVisible(frame) ||
             (SUCCEEDED(DwmGetWindowAttribute(frame, DWMWA_CLOAKED, &cloak, sizeof(cloak))) && !cloak)) &&
            (timer = CreateThreadpoolTimer(timeout, this, nullptr))) {
            auto region = CreateRectRgn(0, 0, 0, 0);
            if (region) {
                if (SetWindowRgn(frame, region, IsWindowVisible(frame))) {
                    // USER owns the region after a successful SetWindowRgn.
                    clipped = true;
                    LARGE_INTEGER relative{};
                    // Cover the close acknowledgement too, so a slow new
                    // tab cannot reveal the source just before WM_CLOSE.
                    relative.QuadPart = -10000LL * (routeTimeoutMs + closeTimeoutMs);
                    FILETIME due{relative.LowPart, static_cast<DWORD>(relative.HighPart)};
                    SetThreadpoolTimer(timer, &due, 0, 0);
                    return;
                }
                DeleteObject(region);
            }
        }
    }

    void placeBehind(HWND host) {
        if (clipped || behind || GetPropW(frame, pendingSurface) || !valid() || !usableFrame(host) || IsIconic(host) ||
            !activeTab(host) || !IsWindowVisible(frame) || GetForegroundWindow() != frame ||
            IsIconic(frame) || tabCount(frame) > 1) return;
        // With no visible source, defer raising the host until its tab is ready.
        if (SetWindowPos(frame, host, 0, 0, 0, 0, placement)) {
            behind = host;
            if (GetForegroundWindow() == frame) SetForegroundWindow(host);
        }
    }

    ~TransferWindow() {
        if (timer) {
            SetThreadpoolTimer(timer, nullptr, 0, 0);
            WaitForThreadpoolTimerCallbacks(timer, TRUE);
            CloseThreadpoolTimer(timer);
        }
        if (!valid()) return;
        reveal();
        RemovePropW(frame, pendingSurface);
        if (transitions) disableTransitions(frame, FALSE);
        if (behind && GetForegroundWindow() == behind && IsWindowVisible(frame))
            SetWindowPos(frame, HWND_TOP, 0, 0, 0, 0, placement);
    }

    TransferWindow(const TransferWindow&) = delete;
    TransferWindow& operator=(const TransferWindow&) = delete;
};

static constexpr PCWSTR spaceTag=L"ExplorerTabManager.Workspace.1";

// Remember only windows observed during this launch. A host can exist for
// several scans before Explorer creates its first native tab.
struct LaunchBatch {
    HWND host{};
    ULONGLONG since{};
    bool current(HWND h, ULONGLONG now) const {
        return h && h==host && now-since<12000;
    }
    void observe(const std::vector<HWND>& frames, ULONGLONG now) {
        if(!current(host,now) || std::find(frames.begin(),frames.end(),host)==frames.end())
            host=nullptr;
    }
    static bool home(const std::wstring& path) {
        // This PC is also a landing page, but never a duplicate Home launch.
        return isLandingPage(path) && !equalPath(path,L"::{20d04fe0-3aea-1069-a2d8-08002b30309d}");
    }
};
struct WindowRouter {
    LaunchBatch launch;
    bool starting(HWND frame) const { return frame && launch.host==frame; }
    struct Pending {
        HWND frame;
        ULONGLONG opened;
        std::wstring path;
        ULONGLONG stableSince = 0;
        ULONGLONG closingSince = 0;
        bool buttonRemoved = false;
        std::unique_ptr<TransferWindow> visual;
        HWND startupHost{};
        ULONGLONG processingSince{};
    };
    std::vector<Pending> pending;
    ComPtr<ITaskbarList> taskbar;

    void restoreButton(Pending& item) {
        item.visual.reset();
        RemovePropW(item.frame, pendingSurface);
        if (item.buttonRemoved && taskbar && hasClass(item.frame, L"CabinetWClass") &&
            IsWindowVisible(item.frame)) taskbar->AddTab(item.frame);
        item.buttonRemoved = false;
    }

    void reset() {
        for (auto& item : pending) restoreButton(item);
        pending.clear();
        launch={};
        taskbar.Reset();
    }

    ~WindowRouter() { reset(); }

    std::vector<HWND> update(IShellWindows* windows, const std::vector<HWND>& previous,
                             const std::vector<HWND>& frames, HWND cachedFrame,
                             const std::vector<HWND>& strip, const Locations& snapshot,
                             std::unique_ptr<TransferWindow> preview) {
        const auto now = GetTickCount64();
        launch.observe(frames,now);
        std::erase_if(pending, [&](const Pending& item) {
            return std::find(frames.begin(), frames.end(), item.frame) == frames.end();
        });
        std::vector<HWND> hosts;
        for (HWND frame : frames) {
            // An empty frame left behind during teardown cannot host a link.
            if (!activeTab(frame) ||
                std::find(previous.begin(), previous.end(), frame) == previous.end()) continue;
            if (std::none_of(pending.begin(), pending.end(),
                             [frame](const Pending& item) { return frame == item.frame; }))
                hosts.push_back(frame);
        }
        // A loading host is not a closed host. Promoting the next queued
        // frame on each tick turns one slow launch into many unrelated hosts.
        if(hosts.empty() && launch.host) hosts.push_back(launch.host);
        // In a burst of launches keep the oldest surviving window as the host.
        if (hosts.empty() && !pending.empty()) {
            restoreButton(pending.front());
            hosts.push_back(pending.front().frame);
            if(pending.front().startupHost) launch={hosts.front(),now};
            pending.erase(pending.begin());
        }
        for (auto it = frames.rbegin(); it != frames.rend(); ++it) {
            if (std::find(previous.begin(), previous.end(), *it) != previous.end()) continue;
            if (hosts.empty()) {
                hosts.push_back(*it);
                if(!independent(*it) && !number(*it,spaceTag)) launch={*it,now};
            }
            else {
                auto& incoming = pending.emplace_back(Pending{*it, now, {}});
                if(hosts.size()==1 && launch.current(hosts.front(),now) &&
                   (cachedFrame!=hosts.front() || snapshot.empty() || now-launch.since<1500))
                    incoming.startupHost=hosts.front();
                if (std::any_of(hosts.begin(), hosts.end(), [](HWND host) {
                        return usableFrame(host) && tabCount(host) != 0;
                    }))
                    incoming.visual = preview && preview->matches(*it) ? std::move(preview) :
                                      std::make_unique<TransferWindow>(*it);
            }
        }
        // Ask the shell to drop the transient taskbar button as early as
        // possible. Keep the actual window accessible until transfer succeeds.
        if (!pending.empty() && std::any_of(hosts.begin(), hosts.end(), [](HWND w) { return usableFrame(w); })) {
            if (!taskbar && SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr,
                    CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&taskbar))) && FAILED(taskbar->HrInit()))
                taskbar.Reset();
            for (auto& item : pending) {
                if (item.visual && hosts.size() == 1) item.visual->placeBehind(hosts.front());
                if (taskbar && !item.buttonRemoved && usableFrame(item.frame, true) &&
                    !IsIconic(item.frame) && tabCount(item.frame) <= 1 &&
                    !(GetWindowLongPtrW(item.frame, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)) {
                    item.buttonRemoved = taskbar->DeleteTab(item.frame) == S_OK;
                }
            }
        }
        // Process in launch order. A slow registration must not cause a
        // later window to become the destination of an earlier one.
        while (!pending.empty() && !stopped(0)) {
            auto& item = pending.front();
            HWND frame = item.frame;
            if (item.closingSince && now - item.closingSince < closeTimeoutMs) break;
            // Time spent behind another slow window is not a failed transfer.
            if(!item.processingSince) item.processingSince=now;
            const bool startup=item.startupHost && hosts.size()==1 && hosts.front()==item.startupHost;
            if (item.closingSince || now-item.processingSince >= (startup ? 12000 : routeTimeoutMs) ||
                tabCount(frame)>1 || independent(frame) || number(frame,spaceTag)) {
                restoreButton(item);
                hosts.push_back(frame);
                pending.erase(pending.begin());
                continue;
            }
            if (!usableFrame(frame, true) || IsIconic(frame)) break;
            if (tabCount(frame) != 1) break;
            const size_t expected = hosts.size() == 1 && hosts.front() == cachedFrame &&
                                    now - item.opened < 1000 && tabCount(cachedFrame) == strip.size()
                                    ? strip.size() : 0;
            auto incoming = findView(windows, frame, activeTab(frame), -1, expected);
            if (!incoming.handle) break;
            const auto& path = incoming.path;
            if (item.path != path) {
                item.path = path;
                item.stableSince = now;
            }
            // A shortcut can initially report Home. A concrete folder is
            // rechecked by sameSingleTab before switching and before closing.
            if (isLandingPage(path) && now - item.stableSince < 240) break;
            if (keepSeparate(frame, path)) {
                restoreButton(item);
                pending.erase(pending.begin());
                continue;
            }
            if(startup && LaunchBatch::home(path) && now-item.opened<12000) {
                // Only coalesce a verified single Home into the live launch
                // window. Never discard folders, This PC or separate windows.
                auto host=item.startupHost;
                if(host==frame || IsIconic(host) || !usableFrame(host) || !activeTab(host) ||
                   !number(host,spaceTag) || independent(host)) break;
                if(!sameSingleTab(frame,incoming) || independent(frame) || number(frame,spaceTag) ||
                   GetWindow(frame,GW_OWNER) || !IsWindowEnabled(frame) || stopped(0)) break;
                if(GetForegroundWindow()==frame) SetForegroundWindow(host);
                if(sameSingleTab(frame,incoming) && !independent(frame) && !number(frame,spaceTag) &&
                   PostMessageW(frame,WM_CLOSE,0,0)) item.closingSince=GetTickCount64();
                break;
            }
            if(startup && (!activeTab(item.startupHost) || !number(item.startupHost,spaceTag))) break;
            if ((isFolderPath(path) || isLandingPage(path)) &&
                routeFolder(windows, frame, incoming, hosts, cachedFrame, strip, snapshot)) {
                item.closingSince = GetTickCount64();
                break;
            }
            restoreButton(item);
            hosts.push_back(frame);
            pending.erase(pending.begin());
        }
        return hosts;
    }
};

// Slot numbers, not user-visible titles, identify the encrypted snapshots.
// Version 0.5 used one fixed label as its active-workspace marker. Import
// only slots that existed, keeping their original numbers and files.
static std::wstring workspaceFile(const std::wstring& path, unsigned index) {
    return path + L".space" + std::to_wstring(index);
}

static constexpr PCWSTR catalogStamp=L"ExplorerTabManager.CatalogRevision.1";
static thread_local size_t catalogRevision=1;
static bool verifiedWrite(const std::wstring& file, const Locations& paths, DWORD index,
                          bool menuChanged=true) {
    DWORD check = 0;
    bool ok=saveSession(file.c_str(),paths,index) &&
            loadSession(file.c_str(),check)==paths && check==index;
    if (ok && menuChanged && (file.ends_with(L".workspace") || file.find(L".bin.space")!=file.npos)) ++catalogRevision;
    return ok;
}

// Windhawk supplies the defaults. Keep only the user's changes in this
// account's encrypted storage. Ignore a change if its Windhawk base changed.
enum TabAction : UINT { Reopen = 1, FindTab, LastUsed, TogglePin, Spaces, Separate, WheelBack, WheelNext, DoubleClose,
                       BlankWorkspace, CopyWorkspace, EditWorkspace, ParentFolder, PickWorkspace = 0x10000 };

enum KeyScope { ExplorerKeys, ManagerKeys, WorkspaceKeys };
enum KeySlot : unsigned { KManager, KReopen, KPin, KSpaces, KSeparate, KRecent,
                         KSearch, KContext, KCreate, KRename, KRemove, KImport, KExport, KeyCount };
struct KeyCommand {
    PCWSTR id, title, glyph;
    KeyScope scope;
    UINT action, initial;
};
static constexpr UINT chord(UINT mods, UINT vk) { return (mods<<8)|vk; }
static constexpr KeyCommand commands[]={
    {L"manager",L"Open Tab manager",L"\uE8FD",ExplorerKeys,FindTab,chord(MOD_CONTROL|MOD_SHIFT,'A')},
    {L"reopen",L"Reopen last closed tab or window",L"\uE81C",ExplorerKeys,Reopen,chord(MOD_CONTROL|MOD_SHIFT,'T')},
    {L"pin",L"Pin or unpin current tab",L"\uE718",ExplorerKeys,TogglePin,chord(MOD_CONTROL|MOD_SHIFT,'P')},
    {L"spaces",L"Manage workspaces",L"\uE8B7",ExplorerKeys,Spaces,chord(MOD_CONTROL|MOD_SHIFT,VK_SPACE)},
    {L"separate",L"Open folder in a new window",L"\uE8A7",ExplorerKeys,Separate,chord(MOD_CONTROL|MOD_ALT,'N')},
    {L"recent",L"Switch to last active tab",L"\uE8AB",ExplorerKeys,LastUsed,chord(MOD_CONTROL,VK_TAB)},
    {L"search",L"Focus search",L"\uE721",ManagerKeys,0,chord(MOD_CONTROL,'F')},
    {L"context",L"Open tab menu",L"\uE712",ManagerKeys,0,chord(MOD_SHIFT,VK_F10)},
    {L"create",L"Create workspace",L"\uE710",WorkspaceKeys,0,chord(MOD_CONTROL,'N')},
    {L"rename",L"Rename workspace",L"\uE8AC",WorkspaceKeys,0,VK_F2},
    {L"remove",L"Remove workspace",L"\uE74D",WorkspaceKeys,0,VK_DELETE},
    {L"import",L"Import workspace",L"\uE8B5",WorkspaceKeys,0,chord(MOD_CONTROL,'I')},
    {L"export",L"Export workspace",L"\uEDE1",WorkspaceKeys,0,chord(MOD_CONTROL,'E')},
};
static_assert(ARRAYSIZE(commands)==KeyCount);
using Bindings=std::array<UINT,KeyCount>;
static constexpr Bindings defaultKeys() {
    Bindings out{};
    for (unsigned i=0;i<KeyCount;++i) out[i]=commands[i].initial;
    return out;
}
static std::mutex bindingLock;
static Bindings activeBindings=defaultKeys();
static std::wstring activeExclusions;
static Bindings bindings() {
    std::lock_guard lock(bindingLock);
    return activeBindings;
}
static UINT pressedChord(WPARAM key) {
    UINT mods=0;
    if (GetKeyState(VK_CONTROL)<0) mods|=MOD_CONTROL;
    if (GetKeyState(VK_SHIFT)<0) mods|=MOD_SHIFT;
    if (GetKeyState(VK_MENU)<0) mods|=MOD_ALT;
    if (GetKeyState(VK_LWIN)<0 || GetKeyState(VK_RWIN)<0) mods|=MOD_WIN;
    return chord(mods,static_cast<UINT>(key));
}
static std::wstring keyName(UINT code) {
    if (!code) return L"Unassigned";
    UINT vk=code&255, mods=code>>8;
    std::wstring name;
    if (mods&MOD_CONTROL) name+=L"Ctrl+";
    if (mods&MOD_ALT) name+=L"Alt+";
    if (mods&MOD_SHIFT) name+=L"Shift+";
    if ((vk>='A' && vk<='Z') || (vk>='0' && vk<='9')) return name+static_cast<wchar_t>(vk);
    if (vk>=VK_F1 && vk<=VK_F24) return name+L"F"+std::to_wstring(vk-VK_F1+1);
    if (vk>=VK_NUMPAD0 && vk<=VK_NUMPAD9) return name+L"Num "+std::to_wstring(vk-VK_NUMPAD0);
    switch (vk) {
    case VK_SPACE:return name+L"Space";
    case VK_TAB:return name+L"Tab";
    case VK_DELETE:return name+L"Delete";
    case VK_INSERT:return name+L"Insert";
    case VK_HOME:return name+L"Home";
    case VK_END:return name+L"End";
    case VK_PRIOR:return name+L"PgUp";
    case VK_NEXT:return name+L"PgDn";
    case VK_LEFT:return name+L"Left";
    case VK_RIGHT:return name+L"Right";
    case VK_UP:return name+L"Up";
    case VK_DOWN:return name+L"Down";
    }
    if ((vk>=VK_OEM_1 && vk<=VK_OEM_3) || (vk>=VK_OEM_4 && vk<=VK_OEM_8) ||
        (vk>=VK_MULTIPLY && vk<=VK_DIVIDE) || vk==VK_OEM_102) {
        wchar_t text[32]{};
        if (GetKeyNameTextW(MapVirtualKeyW(vk,MAPVK_VK_TO_VSC)<<16,text,ARRAYSIZE(text))) return name+text;
    }
    return {};
}
static bool allowedKey(unsigned i,UINT code) {
    if (!code) return true;
    UINT vk=code&255,mods=code>>8;
    if ((mods&~(MOD_CONTROL|MOD_SHIFT|MOD_ALT)) || keyName(code).empty()) return false;
    if (vk==VK_F12 || ((mods&MOD_ALT) && (vk==VK_TAB || vk==VK_F4 || vk==VK_SPACE ||
        vk==VK_DELETE || vk==VK_ESCAPE))) return false;
    if (commands[i].scope==ExplorerKeys && (code==chord(MOD_CONTROL,'W') ||
        code==chord(MOD_CONTROL,VK_F4))) return false;
    if (vk>=VK_F1 && vk<=VK_F24) return true;
    if (code==VK_DELETE) return i==KRemove;
    if (!(mods&(MOD_ALT|MOD_CONTROL))) return false;
    if (commands[i].scope!=ExplorerKeys && code==chord(MOD_CONTROL,'A')) return false;
    return true;
}
static int keyConflict(const Bindings& map,unsigned index,UINT code) {
    if (code) for (unsigned i=0;i<KeyCount;++i)
        if (i!=index && commands[i].scope==commands[index].scope && map[i]==code)
            return static_cast<int>(i);
    return -1;
}
static bool validKeys(const Bindings& map) {
    for (unsigned i=0;i<KeyCount;++i)
        if (!allowedKey(i,map[i]) || keyConflict(map,i,map[i])>=0) return false;
    return true;
}
static std::wstring keyPrefix(unsigned i) { return std::wstring(L"key.")+commands[i].id+L"="; }
static bool parseKey(const std::wstring& text,UINT& out) {
    if (text.empty() || text.size()>4) return false;
    UINT value=0;
    for (auto c:text) {
        if (c<L'0' || c>L'9') return false;
        value=value*10+c-L'0';
    }
    out=value;
    return true;
}

struct Preference {PCWSTR key,title,hint;};
static constexpr Preference options[]={
    {L"showWorkspacesButton",L"Workspaces button",L"Show the button to the left of your tabs."},
    {L"showTabManagerButton",L"Tab manager button",L"Show the button next to New tab."},
    {L"showPinIcon",L"Pin icons",L"Show a pin instead of the folder icon."},
    {L"wheelSwitch",L"Switch tabs with the wheel",L"Scroll over a tab to switch."},
    {L"doubleClickClose",L"Double-click to close",L"Close the selected tab unless it is pinned."},
    {L"recentSwitch",L"Switch to last active tab",L"Enable switching between the two most recent tabs."},
    {L"useWorkspaces",L"Workspaces",L"Open each workspace in its own window."},
    {L"openFoldersInTabs",L"Open folder links in tabs",L"Reuse a tab in your last active workspace."},
    {L"onDemand",L"Load tabs on demand",L"Start with just your active tab and pins."},
    {L"autoSave",L"Autosave",L"Save changes while Explorer is open."},
    {L"keepHistory",L"Extended recovery",L"Keep five recovery points and an emergency copy."},
    {L"rememberView",L"Remember folder views",L"Remember selection and scroll position."},
    {L"tabShortcuts",L"Tab action shortcuts",L"Enable pin, reopen and new window shortcuts."},
    {L"doubleClickUp",L"Double-click to go up",L"Double-click empty space in the file list."},
    {L"separateFileClick",L"Ctrl+Shift+click in Explorer",L"Open folders separately. Turn off for range selection."},
};
static constexpr size_t optionCount=ARRAYSIZE(options);
struct Preferences {
    Bindings keys=defaultKeys();
    bool value[optionCount]{},base[optionCount]{};
    std::wstring rules,defaultRules;
    static std::wstring path() {
        auto file=sessionFilePath();
        return file.empty() ? file : file+L".settings";
    }
    bool get(PCWSTR key) const {
        for (size_t i=0;i<optionCount;++i) if (!wcscmp(key,options[i].key)) return value[i];
        return false;
    }
    void read(bool defaults=false) {
        auto text=Wh_GetStringSetting(L"excludedFolders");
        defaultRules=rules=text ? text : L"";
        if (text) Wh_FreeStringSetting(text);
        DWORD slot{};
        auto data=defaults ? Locations{} : loadSession(path().c_str(),slot);
        for (size_t i=0;i<optionCount;++i) {
            value[i]=base[i]=Wh_GetIntSetting(options[i].key)!=0;
            auto marker=std::wstring(options[i].key)+(base[i] ? L"=0" : L"=1");
            if (std::find(data.begin(),data.end(),marker)!=data.end()) value[i]=!base[i];
        }
        keys=defaultKeys();
        for (unsigned i=0;i<KeyCount;++i) {
            auto prefix=keyPrefix(i);
            for (const auto& item:data)
                if (item.starts_with(prefix)) parseKey(item.substr(prefix.size()),keys[i]);
        }
        if (!validKeys(keys)) keys=defaultKeys();
        if (data.size()>=2 && data[0]==L"base="+defaultRules && data[1].starts_with(L"rules="))
            rules=data[1].substr(6);
    }
    bool save() const {
        auto file=path();
        if (file.empty()) return false;
        Locations data;
        if (rules!=defaultRules) data={L"base="+defaultRules,L"rules="+rules};
        for (size_t i=0;i<optionCount;++i)
            if (value[i]!=base[i])
                data.push_back(std::wstring(options[i].key)+(value[i] ? L"=1" : L"=0"));
        if (!validKeys(keys)) return false;
        for (unsigned i=0;i<KeyCount;++i)
            if (keys[i]!=commands[i].initial) data.push_back(keyPrefix(i)+std::to_wstring(keys[i]));
        if (data.empty()) return DeleteFileW(file.c_str()) || GetLastError()==ERROR_FILE_NOT_FOUND;
        return verifiedWrite(file,data,0);
    }
    std::wstring encode() const {
        std::wstring data=L"Explorer Tab Manager Settings 2\r\n";
        for (size_t i=0;i<optionCount;++i) data+=std::wstring(options[i].key)+(value[i]?L"=1\r\n":L"=0\r\n");
        for (unsigned i=0;i<KeyCount;++i) data+=keyPrefix(i)+std::to_wstring(keys[i])+L"\r\n";
        return data+L"excludedFolders="+rules;
    }
    bool decode(const std::wstring& data) {
        if (data.size()>65536 || data.find(L'\0')!=data.npos) return false;
        auto candidate=*this;
        constexpr wchar_t header[]=L"Explorer Tab Manager Settings 2\r\n";
        if (!data.starts_with(header)) return false;
        size_t p=ARRAYSIZE(header)-1;
        for (size_t i=0;i<optionCount;++i) {
            auto key=std::wstring(options[i].key)+L"=";
            if (i+2>=optionCount && data.compare(p,key.size(),key)) {
                candidate.value[i]=i+1==optionCount; // Defaults for older exports.
                continue;
            }
            if (data.compare(p,key.size(),key)) return false;
            p+=key.size();
            if (data.compare(p,3,L"1\r\n") && data.compare(p,3,L"0\r\n")) return false;
            candidate.value[i]=data[p]==L'1';
            p+=3;
        }
        for (unsigned i=0;i<KeyCount;++i) {
            auto prefix=keyPrefix(i);
            if (data.compare(p,prefix.size(),prefix)) return false;
            p+=prefix.size();
            auto end=data.find(L"\r\n",p);
            if (end==data.npos || !parseKey(data.substr(p,end-p),candidate.keys[i])) return false;
            p=end+2;
        }
        if (!validKeys(candidate.keys)) return false;
        std::wstring key=L"excludedFolders=";
        if (data.compare(p,key.size(),key)) return false;
        candidate.rules=data.substr(p+key.size());
        if (candidate.rules.size()>maxParsingName-6 || candidate.rules.find_first_of(L"\r\n")!=std::wstring::npos) return false;
        *this=std::move(candidate);
        return true;
    }
};
static std::wstring folderRules() {
    std::lock_guard lock(bindingLock);
    return activeExclusions;
}
static std::atomic<bool> tabKeys{true};
static bool accountAllowed(PCWSTR);
static void loadTabSetting();

// The property is owned by the Explorer HWND. It survives a tool reload,
 // and is automatically discarded by Windows when that window is destroyed.
static thread_local unsigned linkWorkspace=UINT_MAX;
static unsigned loadLinkWorkspace(const std::wstring& file) {
    DWORD unused{};
    auto records=loadSession((file+L".link-target").c_str(),unused);
    if(records.size()!=1 || records.front().empty() || records.front().size()>8) return UINT_MAX;
    unsigned id=0;
    for(auto c:records.front()) {
        if(c<L'0' || c>L'9') return UINT_MAX;
        id=id*10+c-L'0';
    }
    return id;
}
static bool setLinkWorkspace(const std::wstring& file,unsigned id) {
    if(file.empty() || !verifiedWrite(file+L".link-target",{id==UINT_MAX?L"-":std::to_wstring(id)},0)) return false;
    linkWorkspace=id;
    return true;
}
static HWND spaceWindow(unsigned id) {
    for (HWND h=nullptr;(h=FindWindowExW(nullptr,h,L"CabinetWClass",nullptr));)
        if (number(h,spaceTag)==id+1 && activeTab(h) && !independent(h)) return h;
    return nullptr;
}
static constexpr size_t maxTitle = 64;
// Low 24 bits are COLORREF, bit 24 enables tint, bits 25..27 select
// an icon, bit 28 hides the name. Zero uses the system color.
struct Space {
    unsigned id;
    std::wstring title;
    size_t count = 0;
    ULONGLONG theme = 0;
};
using SpaceList = std::vector<Space>;

static std::wstring trimTitle(const std::wstring& text) {
    constexpr PCWSTR spaces = L" \t\r\n\u00A0\u2007\u202F\u3000";
    auto start = text.find_first_not_of(spaces);
    return start == text.npos ? L"" : text.substr(start, text.find_last_not_of(spaces) - start + 1);
}

static PCWSTR titleError(const SpaceList& items, const std::wstring& name, unsigned except) {
    if (name.empty()) return L"Enter a workspace name.";
    if (name.size() > maxTitle) return L"Use 64 characters or fewer.";
    for (wchar_t ch : name)
        if (ch < 32 || ch == 127 || (ch >= 0x2028 && ch <= 0x202e) || (ch >= 0x2066 && ch <= 0x2069))
            return L"Use a single line without control characters.";
    for (const auto& entry : items)
        if (entry.id != except && equalPath(entry.title, name))
            return L"That name is already in use.";
    return nullptr;
}

static constexpr bool parseWorkspaceTheme(const std::wstring& text, ULONGLONG& value) {
    if (text.empty() || text.size() > 15) return false;
    ULONGLONG theme = 0;
    for (auto ch : text) {
        if (ch < L'0' || ch > L'9') return false;
        theme = theme * 10 + (ch - L'0');
    }
    const auto code = theme >> 32;
    const auto preset = (theme >> 25) & 7;
    if ((theme & 0xe0000000u) || preset > 5) return false;
    if (code && (preset || !((code >= 0x9000 && code < 0x9000 + 1531) ||
                              (code >= 0xe000 && code <= 0xf8ff)))) return false;
    value = theme;
    return true;
}

static SpaceList decodeSpaces(const Locations& records) {
    SpaceList items;
    for (const auto& record : records) {
        auto pos = record.find(L'\t');
        if (pos == 0 || pos == record.npos || pos > 8) return {};
        unsigned id = 0;
        for (size_t i = 0; i < pos; ++i) {
            if (record[i] < L'0' || record[i] > L'9') return {};
            id = id * 10 + (record[i] - L'0');
        }
        ULONGLONG theme=0;
        auto end=record.find(L'\t',pos+1);
        if (end != record.npos && !parseWorkspaceTheme(record.substr(end+1), theme)) return {};
        auto title = record.substr(pos + 1,end-pos-1);
        if (trimTitle(title) != title || titleError(items, title, UINT_MAX) ||
            std::any_of(items.begin(), items.end(), [id](const auto& it) { return it.id == id; }))
            return {};
        items.push_back({id, std::move(title),0,theme});
    }
    return items;
}

static bool missingFile(const std::wstring& path) {
    if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) return false;
    return GetLastError() == ERROR_FILE_NOT_FOUND;
}

static SpaceList readSpaces(const std::wstring& file, unsigned& active, bool* named=nullptr) {
    const auto meta = file + L".workspace";
    DWORD slot = 0;
    auto records = loadSession(meta.c_str(), slot);
    if (records.empty()) {
        if (!missingFile(meta)) return {};
        active = 0;
        return {{0, L"Main"}};
    }
    auto items = decodeSpaces(records);
    if (slot >= items.size()) return {};
    // Missing or damaged appearance data must never hide workspaces.
    DWORD unused = 0;
    auto styles = decodeSpaces(loadSession((file + L".themes").c_str(), unused));
    for (auto& entry : items) {
        auto style = std::find_if(styles.begin(), styles.end(), [&](const Space& other) {
            return entry.id == other.id && entry.title == other.title;
        });
        if (style != styles.end()) entry.theme = style->theme;
    }
    active = items[slot].id;
    if (named) *named=true;
    return items;
}

static unsigned readWorkspace(const std::wstring& file,bool& named) {
    unsigned active = 0;
    readSpaces(file,active,&named);
    return active;
}

static bool writeSpaces(const std::wstring& file, const SpaceList& items, unsigned active) {
    // Keep the catalog readable by 1.0.1 after a downgrade.
    Locations records, styles;
    DWORD slot = MAXDWORD;
    for (const auto& entry : items) {
        if (entry.id == active) slot = static_cast<DWORD>(records.size());
        records.push_back(std::to_wstring(entry.id) + L"\t" + entry.title);
        if (entry.theme) styles.push_back(records.back() + L"\t" + std::to_wstring(entry.theme));
    }
    if (slot == MAXDWORD) return false;
    const auto appearance = file + L".themes";
    DWORD unused = 0;
    auto previous = loadSession(appearance.c_str(), unused);
    // Session storage requires at least one record.
    if (styles.empty() && !previous.empty()) styles.push_back(L"-");
    const bool changed = previous != styles;
    if (changed && !verifiedWrite(appearance, styles, 0)) return false;
    if (verifiedWrite(file + L".workspace", records, slot)) return true;
    if (changed) {
        if (previous.empty()) previous.push_back(L"-");
        verifiedWrite(appearance, previous, 0);
    }
    return false;
}

static unsigned nextSpace(const std::wstring& file, const SpaceList& items) {
    // Never reuse a slot whose previous file could not be removed.
    unsigned id = 0;
    for (const auto& entry : items) id = (std::max)(id, entry.id + 1);
    while (id < 100000000 && !missingFile(workspaceFile(file, id))) {
        if (GetFileAttributesW(workspaceFile(file, id).c_str()) == INVALID_FILE_ATTRIBUTES)
            return UINT_MAX;
        ++id;
    }
    return id < 100000000 ? id : UINT_MAX;
}

// Recheck the same tab after giving a shortcut time to move away from Home.
static bool confirmLanding(HWND frame, const Tab& tab) {
    return !stopped(45) && usableFrame(frame) && activeTab(frame) == tab.handle &&
           tabCount(frame) == 1 && equalPath(location(tab.browser.Get()), tab.path);
}

// Check file system paths outside the shell STA. Only one probe
// may be outstanding, even across quick closes. The timeout covers the
// whole strip. A timed-out probe owns its input until the thread exits.
struct RestoreProbe {
    wil::unique_handle thread;
    Locations paths;
    std::vector<BYTE> available;
    std::atomic<size_t> done{};
    std::atomic<bool> cancel{};
    ULONGLONG started{};
    bool prepared=false;

    static bool shareRoot(const std::wstring& path) {
        if (!path.starts_with(L"\\\\") || path.starts_with(L"\\\\?\\") ||
            path.starts_with(L"\\\\.\\")) return false;
        auto server=path.find(L'\\',2);
        if (server==path.npos || server==2 || server+1>=path.size() || path[server+1]==L'\\') return false;
        auto end=path.find(L'\\',server+1);
        return end==path.npos || end+1==path.size();
    }
    static bool accessible(const std::wstring& path) {
        auto attr=GetFileAttributesW(path.c_str());
        if (attr!=INVALID_FILE_ATTRIBUTES) return (attr & FILE_ATTRIBUTE_DIRECTORY)!=0;
        // GetFileAttributes can reject a reachable UNC share root.
        if (!shareRoot(path)) return false;
        auto root=path;
        if (root.back()!=L'\\') root+=L'\\';
        ULARGE_INTEGER available{};
        return GetDiskFreeSpaceExW(root.c_str(),&available,nullptr,nullptr)!=FALSE;
    }
    static DWORD WINAPI check(void* arg) {
        auto& probe = *static_cast<RestoreProbe*>(arg);
        SetThreadErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX, nullptr);
        for (size_t i = 0; i < probe.paths.size() && !probe.cancel.load(); ++i) {
            probe.available[i] = accessible(probe.paths[i]);
            probe.done.store(i + 1);
        }
        return 0;
    }
    void abort() {
        cancel.store(true);
        if (thread) CancelSynchronousIo(thread.get());
    }
    ~RestoreProbe() {
        if (thread) {
            abort();
            WaitForSingleObject(thread.get(), INFINITE);
        }
    }
    Locations unavailable(const Locations& saved, const Locations& live, bool prepare=false) {
        Locations missing, slow;
        const DWORD drives = GetLogicalDrives();
        Locations local;
        for (const auto& path : saved) {
            if (std::any_of(live.begin(), live.end(),
                    [&](const auto& current) { return equalPath(current, path); })) continue;
            if (!isFolderPath(path)) {
                // A search view may return just its localized title. Don't
                // retry it as a folder, or probe a real shell URI here.
                if (!prepare && path.find_first_of(L":\\/")==path.npos &&
                    !resolveFolder(path,false)) missing.push_back(path);
                continue;
            }
            if (path[1] == L':') {
                unsigned letter = (path[0] | 32) - L'a';
                if (letter >= 26) continue;
                auto mask = 1UL << letter;
                if (drives && !(drives & mask)) {
                    missing.push_back(path);
                    continue;
                }
                // Prioritize drive paths so a slow UNC path cannot block them.
                if (std::find(local.begin(),local.end(),path)==local.end()) local.push_back(path);
                continue;
            }
            if (std::find(slow.begin(),slow.end(),path)==slow.end()) slow.push_back(path);
        }
        local.insert(local.end(), slow.begin(), slow.end());
        // Probe during Home confirmation. Consume only a matching, recent
        // batch and share the original 750 ms budget with the foreground.
        bool reuse=prepared && thread && paths==local && GetTickCount64()-started<1500;
        prepared=false;
        if (local.empty()) return missing;
        size_t completed = 0;
        if (reuse || !thread || WaitForSingleObject(thread.get(), 0) == WAIT_OBJECT_0) {
            if (!reuse) {
                paths=local;
                available.assign(paths.size(),0);
                cancel.store(false);
                done.store(0);
                started=GetTickCount64();
                thread.reset(CreateThread(nullptr,0,check,this,0,nullptr));
            }
            if (thread) {
                if (prepare) { prepared=true; return {}; }
                auto spent=GetTickCount64()-started;
                HANDLE wait[] = {stopEvent, thread.get()};
                if (WaitForMultipleObjects(2,wait,FALSE,spent>=750 ? 0 : static_cast<DWORD>(750-spent))
                    !=WAIT_OBJECT_0+1) abort();
                completed=done.load();
            }
        }
        for (size_t i = 0; i < local.size(); ++i) {
            // A previous network probe may still be draining. Do not
            // defer fixed disks solely because a different drive is slow.
            if (i >= completed && local[i][1] == L':') {
                wchar_t root[]{local[i][0], L':', L'\\', 0};
                if (GetDriveTypeW(root) == DRIVE_FIXED) continue;
            }
            if (i >= completed || !available[i]) missing.push_back(local[i]);
        }
        return missing;
    }
};
static thread_local RestoreProbe* restoreProbe;
static Locations unavailableFolders(const Locations& saved, const Locations& live) {
    return restoreProbe ? restoreProbe->unavailable(saved, live) : Locations{};
}

static void prepareFolders(const Locations& saved,const Locations& live) {
    if (restoreProbe) restoreProbe->unavailable(saved,live,true);
}

// Show a confirmed local selection while the probe is still checking
// slower drives. Leave normal history reconstruction to the full restore.
static void presentWhileChecking(HWND frame,std::vector<Tab>& tabs,const std::wstring& target) {
    auto probe=restoreProbe;
    if (!probe || !probe->prepared || !probe->thread || tabs.size()!=1 ||
        WaitForSingleObject(probe->thread.get(),0)!=WAIT_TIMEOUT ||
        !isLandingPage(tabs.front().path) || equalPath(tabs.front().path,target) ||
        !isFolderPath(target) || target[1]!=L':') return;
    auto found=std::find(probe->paths.begin(),probe->paths.end(),target);
    size_t slot=found-probe->paths.begin();
    if (slot>=probe->done.load() || !probe->available[slot]) return;
    auto& tab=tabs.front();
    auto id=resolveFolder(target,true);
    if (!id || !usableFrame(frame) || activeTab(frame)!=tab.handle || tabCount(frame)!=1 ||
        !equalPath(location(tab.browser.Get()),tab.path)) return;
    std::vector<FolderLoad> loads;
    if (startLoad(tabs,0,target,id.get(),{},loads) && !loads.empty() &&
        finishLoad(tabs,loads.front())) presentFolder(frame,tab);
}

// A new workspace normally has one view at the end of ShellWindows.
// Resolve just that view, with a full scan as the fallback for any race.
static std::vector<Tab> readInitial(IShellWindows* windows,HWND frame) {
    if (tabCount(frame)==1) {
        auto child=activeTab(frame);
        auto tab=findView(windows,frame,child,-1);
        if (tab.handle && activeTab(frame)==child && tabCount(frame)==1) {
            std::vector<Tab> tabs;
            tabs.push_back(std::move(tab));
            return tabs;
        }
        if (!tab.handle && tabCount(frame)==1) return {};
    }
    return readTabs(windows,frame);
}

// Match each saved tab at most once, including duplicate folders.
static Locations missingFolders(const Locations& wanted, const Locations& actual) {
    // The common case is a fully restored strip in its original order.
    if (wanted==actual) return {};
    auto remaining = wanted;
    for (const auto& path : actual) {
        auto match = std::find_if(remaining.begin(), remaining.end(), [&](const auto& candidate) {
            return equalPath(candidate, path);
        });
        if (match != remaining.end()) remaining.erase(match);
    }
    return remaining;
}

struct DeferredTabs {
    Locations sleeping;
    std::vector<HWND> last;
    Locations paths;
    bool initialized = false;

    void begin(const Locations& saved, const Locations& awake) {
        sleeping = missingFolders(saved, awake);
        initialized = false;
        last.clear();
        paths.clear();
    }
    void update(const std::vector<HWND>& handles, const Locations& folders) {
        if (handles.size() != folders.size() || sleeping.empty()) return;
        if (initialized) {
            for (size_t i = 0; i < handles.size(); ++i) {
                auto pos = std::find(last.begin(), last.end(), handles[i]);
                if (pos != last.end() && paths[pos-last.begin()] == folders[i]) continue;
                auto item = std::find_if(sleeping.begin(), sleeping.end(),
                    [&](const auto& p) { return equalPath(p, folders[i]); });
                if (item != sleeping.end()) sleeping.erase(item);
            }
        }
        initialized = true;
        last = handles;
        paths = folders;
    }
    Locations complete(const Locations& active) const {
        Locations full = active;
        full.insert(full.end(), sleeping.begin(), sleeping.end());
        return full;
    }
};

struct Session {
    DeferredTabs deferred;
    unsigned workspace = 0;
    std::wstring filePath;
    HWND lastFrame = nullptr;
    ULONGLONG readyAt = 0, retryAt = 0, shrinkAt = 0;
    Locations smaller;
    bool multiple = false;
    unsigned attempts = 0;
    Locations snapshot, pending, expected, firstRead, pins;
    std::vector<HWND> pinnedHandles;
    std::wstring requested;
    HWND initialTab{}, presented{};
    DWORD requestedSlot = 0;
    std::vector<TabHistory> history, savedHistory;
    std::vector<HWND> firstActivation;
    // Reusing a folder can change ShellWindows enumeration order. Preserve
    // surviving tab identities first, then append tabs added since the scan.
    std::vector<HWND> strip;

    void keepOrder(std::vector<Tab>& tabs) {
        auto next = tabs.begin();
        for (HWND handle : strip) {
            auto found = std::find_if(next, tabs.end(), [&](const auto& t) { return t.handle == handle; });
            if (found == tabs.end()) continue;
            if (found != next) std::rotate(next, found, found + 1);
            ++next;
        }
        strip.clear();
        for (const auto& tab : tabs) strip.push_back(tab.handle);
    }
    DWORD activeIndex = 0, savedIndex = 0;
    bool restoreOnOpen;
    bool partialRestore = false;
    Session(std::wstring storage, bool startEmpty)
        : filePath(std::move(storage)), restoreOnOpen(startEmpty) {
        bool named=false;
        if (!filePath.empty()) workspace=readWorkspace(filePath,named);
        DWORD unused = 0;
        if (tabShortcuts && !filePath.empty())
            pins = loadSession((filePath + L".pins").c_str(), unused);
        // The global mirror may still belong to a previously closed or
        // removed workspace if the process stopped between two writes.
        if (named) pending=loadSession(workspaceFile(filePath,workspace).c_str(),savedIndex);
        if (pending.empty()) pending=loadSession(filePath.c_str(), savedIndex);
        if (!filePath.empty()) {
            for (unsigned i = 1; pending.empty() && i <= (keepHistory ? 5U : 1U); ++i)
                pending = loadSession(historyFile(filePath, i).c_str(), savedIndex);
        }
        if (pending.empty() && !filePath.empty() && keepHistory)
            pending = loadSession((filePath + L".rescue").c_str(), savedIndex);
    }

    bool saveCurrent(const Locations& all,DWORD selected,bool final=false) const {
        // A separate window has live tabs and a journal, but no workspace
        // file. Closing it must not replace the startup workspace.
        if(workspace==separateSpace) return true;
        if (filePath.empty() || all.empty() || selected>=all.size()) return false;
        unsigned startup=0;
        bool named=false;
        auto list=readSpaces(filePath,startup,&named);
        if (list.empty() || std::none_of(list.begin(),list.end(),[&](const Space& item){
            return item.id==workspace;
        })) return false;
        if (named || useWorkspaces || list.size()>1) {
            auto dest=workspaceFile(filePath,workspace);
            DWORD slot{};
            auto before=loadSession(dest.c_str(),slot);
            // The menu only displays names and counts, not the active tab.
            if ((before!=all || slot!=selected) &&
                !verifiedWrite(dest,all,selected,before.size()!=all.size())) return false;
        }
        if (startup!=workspace && !final) return true;
        if (!persistSession(filePath,all,selected)) return false;
        return startup==workspace || writeSpaces(filePath,list,workspace);
    }

    void deferUnavailable(const Locations& observed) {
        if (!tabShortcuts || pending.empty()) return;
        auto offline = unavailableFolders(pending, observed);
        if (offline.empty()) return;
        Locations ready;
        DWORD selected = 0;
        for (size_t i = 0; i < pending.size(); ++i) {
            if (std::find(offline.begin(), offline.end(), pending[i]) != offline.end()) {
                deferred.sleeping.push_back(pending[i]);
                continue;
            }
            if (i == savedIndex) selected = static_cast<DWORD>(ready.size());
            ready.push_back(pending[i]);
        }
        // Even if every drive is offline the user can work in the launch
        // folder and find each unavailable tab through the picker.
        pending = ready.empty() ? observed : std::move(ready);
        savedIndex = selected;
        savedHistory.clear();
    }

    void clearWindow() {
        partialRestore = false;
        pinnedHandles.clear();
        lastFrame = nullptr;
        snapshot.clear();
        history.clear();
        strip.clear();
        firstRead.clear();
        expected.clear();
        requested.clear();
        initialTab = presented = nullptr;
        requestedSlot = 0;
        smaller.clear();
        firstActivation.clear();
        readyAt = retryAt = shrinkAt = attempts = 0;
    }

    // After an incomplete restore the window is usable again. Until something
    // actually changes, keep the original order and selection on disk, even
    // if the only live tab is a temporary Home page.
    bool saveLive(const Locations& paths, DWORD selected) const {
        if (partialRestore && paths==snapshot && selected==activeIndex)
            return saveCurrent(pending,savedIndex);
        return saveCurrent(deferred.complete(paths),selected);
    }

    void collectWindow() {
        if (partialRestore) {
            deferred = {};
            return;
        }
        if (snapshot.empty() && !deferred.sleeping.empty()) {
            // A close before the first complete observation must not strand
            // the sleeping list, even if the next launch uses another mode.
            pending = deferred.complete(pending);
            deferred = {};
        }
        if (!snapshot.empty()) {
            Locations next = snapshot;
            if (restoreOnOpen && !pending.empty()) {
                // A quick close during a failed restore must not replace the
                // complete session with just the explicit folder or Home.
                auto missing = missingFolders(expected.empty() ? pending : expected, next);
                if (!missing.empty()) {
                    next = pending;
                    auto extra = missingFolders(snapshot, pending);
                    for (const auto& path : extra) {
                        // The active folder can temporarily occupy two slots
                        // while the first tab is being put back in place.
                        if (!isLandingPage(path) && std::none_of(pending.begin(), pending.end(),
                                [&](const auto& saved) { return equalPath(saved, path); }))
                            next.push_back(path);
                    }
                    if (next.size()+deferred.sleeping.size()>maxTabs) next=pending;
                    activeIndex = savedIndex;
                    history.clear();
                }
            }
            pending = deferred.complete(next);
            savedIndex = activeIndex < pending.size() ? activeIndex : 0;
            savedHistory = std::move(history);
            deferred = {};
        }
    }

    void closeWindow(bool final=false) {
        collectWindow();
        // Commit once, including the last-closed workspace marker. A final
        // close with no snapshot can still have a complete pending session.
        if ((final || !snapshot.empty()) && !pending.empty() &&
            !saveCurrent(pending,savedIndex,final)) sessionWriteFailed=true;
    }

    void tick(IShellWindows* windows, const std::vector<HWND>& frames) {
        if (!openFoldersInTabs) {
            history.clear();
            savedHistory.clear();
        }
        if (lastFrame && std::find(frames.begin(), frames.end(), lastFrame) == frames.end()) {
            // A replacement window can already exist when we see the close.
            // Don't merge with a window that was already open alongside it.
            if (!multiple || frames.empty()) closeWindow();
            clearWindow();
            restoreOnOpen = !multiple || frames.empty();
        }
        // A failed burst can leave several Home frames, then just one.
        // Keep the saved session armed until there is a unique host.
        if(multiple && frames.size()==1 && !lastFrame && !pending.empty()) restoreOnOpen=true;
        multiple = frames.size() > 1;
        if (frames.size() != 1) return;
        HWND frame = frames.front();
        lastFrame = frame;
        if (!IsWindowVisible(frame) || !IsWindowEnabled(frame)) return;
        if (restoreOnOpen && !firstRead.empty() && GetTickCount64()<readyAt) return;
        auto tabs = restoreOnOpen && !attempts && !pending.empty() ?
                    readInitial(windows,frame) : readTabs(windows,frame);
        if (tabs.empty() || !IsWindowVisible(frame) || !IsWindowEnabled(frame)) return;
        if (openFoldersInTabs && restoreOnOpen && !attempts && snapshot.empty() &&
            tabs.size() == 1 && isFolderPath(tabs.front().path) && keepSeparate(frame, tabs.front().path)) {
            clearWindow();
            return;
        }
        keepOrder(tabs);
        Locations observed;
        const HWND active = activeTab(frame);
        DWORD selected = static_cast<DWORD>(tabs.size());
        for (const auto& tab : tabs) {
            if (active == tab.handle) selected = static_cast<DWORD>(observed.size());
            observed.push_back(tab.path);
        }

        if (selected >= tabs.size()) return;
        auto now = GetTickCount64();
        if (!restoreOnOpen && snapshot.empty() && !pending.empty()) {
            // Windhawk can restart while only the awake tabs are visible.
            // Reattach the deferred paths before autosave sees a shorter list.
            if (tabShortcuts && pending.size() > observed.size() &&
                missingFolders(observed, pending).empty()) {
                if (onDemand) deferred.begin(pending, observed);
                else deferred.sleeping=unavailableFolders(pending,observed);
            }
            if (deferred.sleeping.empty() && (pending.size()>1 || !isLandingPage(pending.front())) &&
                observed.size() == 1 && isLandingPage(observed[0])) {
                // Leave an already open Home window alone. Closing it does
                // not replace the last complete session with a blank launch.
                return;
            }
            pending.clear();
        }
        if (restoreOnOpen && expected.empty() && tabShortcuts && !pins.empty()) {
            for (const auto& pin : missingFolders(pins, pending))
                if (pending.size() < maxTabs) pending.push_back(pin);
        }
        if (restoreOnOpen && !pending.empty()) {
            if (firstRead != observed) {
                firstRead = observed;
                if (!attempts && !onDemand && tabShortcuts && tabs.size()==1 &&
                    isLandingPage(observed[0])) prepareFolders(pending,observed);
                if (attempts || tabs.size() != 1 || !isLandingPage(observed[0]) ||
                    !confirmLanding(frame, tabs.front())) {
                    readyAt = now + (attempts ? 50 : 65);
                    return;
                }
                readyAt = now;
            }
            if (now < readyAt || !usableFrame(frame)) return;
            if (expected.empty()) {
                if (pending.size() > 1 && onDemand &&
                    tabShortcuts && deferred.sleeping.empty() && tabs.size() == 1) {
                    auto launch = planRestore(pending, savedIndex, observed[selected]);
                    Locations awake{launch.folders[launch.select]};
                    for (const auto& p : missingFolders(pins, awake)) awake.push_back(p);
                    deferred.begin(launch.folders, awake);
                    if (!deferred.sleeping.empty()) {
                        pending = std::move(awake);
                        savedIndex = 0;
                        savedHistory.clear();
                    }
                }
                if (!attempts && !onDemand && tabShortcuts && savedHistory.empty() &&
                    tabs.size()==1 && isLandingPage(observed[0]) && savedIndex<pending.size())
                    presentWhileChecking(frame,tabs,pending[savedIndex]);
                deferUnavailable(observed);
                if (!usableFrame(frame) || activeTab(frame) != active || tabCount(frame) != tabs.size())
                    return;
                auto plan = planRestore(pending, savedIndex, observed[selected]);
                expected = std::move(plan.folders);
                requested = expected[plan.select];
                requestedSlot = static_cast<DWORD>(plan.select);
                initialTab = tabs.size() == 1 ? tabs.front().handle : nullptr;
            }
            if (!missingFolders(expected, observed).empty()) {
                if (attempts < 3 && now >= retryAt) {
                    // A normal retry only fills missing folders. If we can
                    // prove the temporary first view is still ours, resume
                    // at the next slot instead of appending slot zero last.
                    bool appendOnly = attempts++ != 0;
                    bool resume = appendOnly && pendingHandoff(expected, requestedSlot, observed,
                                                               tabs.front().handle, initialTab);
                    bool complete=restore(windows,frame,resume ? expected : pending,
                                          resume ? requestedSlot : savedIndex,std::move(tabs),
                                          savedHistory,appendOnly,strip,resume,presented);
                    auto finished=GetTickCount64();
                    retryAt=finished+(attempts==1 ? 450 : 1200);
                    // Successful creation already confirmed the strip. Require
                    // one full read of every path after settling. A mismatch
                    // or interrupted restore still takes the slower retry path.
                    if (complete && presented && strip.size()==expected.size()) {
                        firstRead=expected;
                        readyAt=finished+40;
                    } else firstRead.clear();
                    return;
                }
                if (attempts < 3) return;
                // Keep a newly opened folder even on close during the final
                // settle interval. Do not checkpoint an incomplete strip.
                snapshot = observed;
                activeIndex = selected;
                if (now < retryAt) return;
                // Explorer can save a display label (e.g. Search Results)
                // that it cannot navigate back to. Stop blocking commands,
                // pins and autosave. Keep missing tabs for late arrivals.
                collectWindow();
                activeIndex = selected;
                deferred.begin(pending,observed);
                deferred.update(strip,observed);
                savedHistory.clear();
                expected.clear();
                firstRead.clear();
                restoreOnOpen = false;
                partialRestore = true;
                return;
            }
            // Only commit a complete, stable snapshot. Preserve the launch
            // selection if recovery had to append the remaining tabs.
            if (attempts > 1 && !equalPath(observed[selected], requested)) {
                auto it = std::find_if(tabs.begin(), tabs.end(), [&](const auto& t) {
                    return equalPath(t.path, requested);
                });
                if (it != tabs.end() && activateTab(frame, it->handle,
                        static_cast<size_t>(it - tabs.begin()), tabs.size()))
                    selected = static_cast<DWORD>(it - tabs.begin());
            }
            if (attempts) {
                firstActivation = strip;
                // A successfully painted foreground view needs no second load.
                // Keep the first-activation repair for other, hidden views.
                if (presented==active && equalPath(observed[selected],requested))
                    std::erase(firstActivation,presented);
                // Do not force a refresh immediately after restoring history.
                for (size_t i = 0; i < savedHistory.size() && i < strip.size(); ++i)
                    if (!savedHistory[i].back.empty()) std::erase(firstActivation, strip[i]);
            }
            pending.clear();
            savedHistory.clear();
            expected.clear();
            firstRead.clear();
        }
        // Explorer tears down the tab strip piecemeal when closing a window.
        // Confirm a decrease while that same window is still usable. A close
        // before confirmation keeps the last complete snapshot.
        if (!restoreOnOpen && observed.size() < snapshot.size()) {
            if (smaller != observed) {
                smaller = observed;
                shrinkAt = now + (largeDrop(snapshot.size(), observed.size()) ? 1100 : 350);
                return;
            }
            if (now < shrinkAt) return;
        }
        smaller.clear();
        shrinkAt = 0;
        if (partialRestore && (snapshot!=observed || activeIndex!=selected)) {
            pending.clear();
            partialRestore = false;
        }
        restoreOnOpen = false;
        deferred.update(strip, observed);
        snapshot = std::move(observed);
        activeIndex = selected;
        if (!IsIconic(frame) && !firstActivation.empty()) {
            auto pos = std::find(firstActivation.begin(), firstActivation.end(), tabs[selected].handle);
            if (pos != firstActivation.end() && presentFolder(frame, tabs[selected], true))
                firstActivation.erase(pos);
        }
        if (openFoldersInTabs) history = captureHistory(tabs, history);
    }
};

// Store local calendar days, not elapsed 24-hour intervals. Day boundaries
// therefore remain at midnight even when daylight saving time changes.
static DWORD localDay() {
    SYSTEMTIME now{};
    GetLocalTime(&now);
    FILETIME ft{};
    if (!SystemTimeToFileTime(&now,&ft)) return 0;
    return static_cast<DWORD>(((ULONGLONG(ft.dwHighDateTime)<<32)|ft.dwLowDateTime)/864000000000ULL);
}
struct RecentLog {
    struct Entry {DWORD day,slot; bool group; Locations paths;};
    std::wstring file;
    std::vector<Entry> items;
    bool dirty=false;
    void open(const std::wstring& base) {
        items.clear();
        dirty=false;
        file=base.empty() ? L"" : base+L".closed";
        if (file.empty()) return;
        DWORD unused{};
        auto records=loadSession(file.c_str(),unused);
        for (size_t i=0;i<records.size() && items.size()<200;) {
            DWORD day{},slot{},count{},group{};
            if (swscanf(records[i++].c_str(),L"ETC1 %lu %lu %lu %lu",&day,&slot,&count,&group)!=4 ||
                slot>=count || group>1 || (!group && count!=1) || count>records.size()-i) break;
            items.push_back({day,slot,group!=0,Locations(records.begin()+i,records.begin()+i+count)});
            i+=count;
        }
    }
    void push(Locations paths,DWORD slot,bool group) {
        if (slot>=paths.size() || paths.size()>=maxTabs) return;
        size_t total=paths.size()+1, chars=64;
        for (const auto& p:paths) chars+=p.size()+1;
        if (chars>maxSessionBytes/2) return;
        size_t retain=0;
        for (auto it=items.rbegin();it!=items.rend() && retain<199;++it) {
            total+=1+it->paths.size();
            chars+=64;
            for (const auto& p:it->paths) chars+=p.size()+1;
            if (total>maxTabs || chars>maxSessionBytes/2) break;
            ++retain;
        }
        items.erase(items.begin(),items.end()-retain);
        items.push_back({localDay(),slot,group,std::move(paths)});
        dirty=true;
    }
    void window(const Locations& paths,DWORD slot) {push(paths,slot,true);}
    void remove(size_t i) {
        if (i>=items.size()) return;
        items.erase(items.begin()+i);
        dirty=true;
    }
    bool flush() {
        if (!dirty || file.empty()) return !dirty;
        if (items.empty()) {
            if (!DeleteFileW(file.c_str()) && GetLastError()!=ERROR_FILE_NOT_FOUND) return false;
        } else {
            Locations records;
            for (auto& item:items) {
                records.push_back(L"ETC1 "+std::to_wstring(item.day)+L" "+std::to_wstring(item.slot)+
                    L" "+std::to_wstring(item.paths.size())+(item.group ? L" 1" : L" 0"));
                records.insert(records.end(),item.paths.begin(),item.paths.end());
            }
            if (!verifiedWrite(file,records,0)) return false;
        }
        dirty=false;
        return true;
    }
    bool clear(DWORD days,DWORD today) {
        auto old=items;
        std::erase_if(items,[&](const Entry& e){return !days || (today>=e.day && today-e.day<days);});
        dirty=true;
        if (flush()) return true;
        items=std::move(old);
        return false;
    }
};
static thread_local RecentLog recentLog;
static void recordClosed(const std::wstring& path) {recentLog.push({path},0,false);}

// A committed strip is separate from the transient ShellWindows order.
// Only a removed HWND within the same live frame counts as a closed tab.
struct TabJournal {
    HWND frame{};
    std::vector<HWND> handles, recent;
    Locations paths;
    DWORD selected = 0;
    ULONGLONG saveAt = 0;

    void reset() {
        frame = {};
        paths.clear();
        recent.clear();
        handles.clear();
        saveAt = 0;
    }

    void observe(HWND host, const std::vector<HWND>& order, const Locations& folders,
                 DWORD index, ULONGLONG now) {
        if (frame != host) reset();
        if (!host || order.empty() || order.size() != folders.size() || index >= order.size()) return;
        for (size_t i = 0; i < handles.size(); ++i) {
            if (std::find(order.begin(), order.end(), handles[i]) != order.end()) continue;
            recordClosed(paths[i]);
            std::erase(recent, handles[i]);
        }
        if (paths != folders || selected != index) {
            // Tab changes get an early checkpoint. Do not delay a pending
            // folder save just because the active tab keeps changing.
            const auto deadline = now + (paths != folders ? 450 : 700);
            if (!saveAt || paths != folders || saveAt > deadline) saveAt = deadline;
            paths = folders;
            selected = index;
        }
        frame = host;
        handles = order;
        auto active = handles[index];
        if (recent.empty() || recent.back() != active) {
            std::erase(recent, active);
            recent.push_back(active);
        }
    }

    void checkpoint(const Session& session, ULONGLONG now) {
        if (frame != session.lastFrame || session.multiple || session.restoreOnOpen) reset();
        if (session.restoreOnOpen || session.multiple || session.snapshot.empty() ||
            session.shrinkAt || !session.lastFrame || !usableFrame(session.lastFrame) ||
            tabCount(session.lastFrame) != session.snapshot.size()) return;
        observe(session.lastFrame, session.strip, session.snapshot, session.activeIndex, now);
        if (saveAt && now >= saveAt) {
            if (autoSave && (paths != session.snapshot || activeTab(frame) != handles[selected] ||
                !session.saveLive(paths, selected))) {
                saveAt = now + 1500;
                return;
            }
            saveAt = 0;
        }
    }
};

static constexpr UINT tabMessage = WM_APP + 77;
// Keep the original frame and the clicked tab together across processes.
static constexpr UINT pinTabMessage = tabMessage + 2, unpinTabMessage = tabMessage + 3;
static constexpr UINT transferMessage=tabMessage+4;

static bool keyEnabled(unsigned i) {
    switch(i) {
    case KManager: return tabShortcuts;
    case KReopen: case KPin: return tabShortcuts && tabKeys;
    case KSeparate: return tabShortcuts && tabKeys && openFoldersInTabs;
    case KSpaces: return useWorkspaces;
    case KRecent: return recentSwitch;
    default: return true;
    }
}
static std::wstring shortcutHint(unsigned i) {
    auto key=bindings()[i];
    return key && keyEnabled(i) ? keyName(key) : L"";
}

// Keep registrations off the COM worker, which may be waiting for a slow
// folder. Release the keys when focus leaves Explorer, including when a
// browser is activated during a restore. No keyboard hook is needed.
static constexpr UINT folderClickMessage=tabMessage+5;
static std::atomic<ULONGLONG> separateUntil{};
static bool separateKeys() {
    return (GetAsyncKeyState(VK_CONTROL)&GetAsyncKeyState(VK_SHIFT)&0x8000) &&
           !(GetAsyncKeyState(VK_MENU)&0x8000);
}
static bool separateGesture() {
    return GetTickCount64()<separateUntil.load();
}
// Shell launches can arrive after the keys have been released. Observe button
// presses asynchronously, without intercepting other applications' input.
struct ShellClicks {
    HWND sink{};
    static bool shellRoot(HWND root) {
        if(hasClass(root,L"Progman") || hasClass(root,L"WorkerW") ||
           hasClass(root,L"Shell_TrayWnd") || hasClass(root,L"Shell_SecondaryTrayWnd")) return true;
        DWORD pid{};
        GetWindowThreadProcessId(root,&pid);
        wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid));
        wchar_t path[MAX_PATH];
        DWORD n=ARRAYSIZE(path);
        if(!process || !QueryFullProcessImageNameW(process.get(),0,path,&n)) return false;
        auto base=wcsrchr(path,L'\\');
        return base && !_wcsicmp(base+1,L"StartMenuExperienceHost.exe");
    }
    void enable(bool on) {
        if(on==!!sink) return;
        RAWINPUTDEVICE dev{1,2,RIDEV_REMOVE,nullptr};
        if(!on) {
            RegisterRawInputDevices(&dev,1,sizeof(dev));
            DestroyWindow(sink);
            sink=nullptr;
            separateUntil=0;
            return;
        }
        // Never replace an existing mouse registration in the host.
        UINT n=0;
        if(GetRegisteredRawInputDevices(nullptr,&n,sizeof(dev))==UINT(-1)) return;
        std::vector<RAWINPUTDEVICE> devices(n);
        if(n && GetRegisteredRawInputDevices(devices.data(),&n,sizeof(dev))==UINT(-1)) return;
        for(auto& d:devices) if(d.usUsagePage==1 && (d.usUsage==2 || !d.usUsage)) return;
        auto w=CreateWindowExW(0,L"STATIC",nullptr,0,0,0,0,0,HWND_MESSAGE,nullptr,nullptr,nullptr);
        if(!w) return;
        dev={1,2,RIDEV_INPUTSINK,w};
        if(RegisterRawInputDevices(&dev,1,sizeof(dev))) sink=w;
        else DestroyWindow(w);
    }
    void read(const MSG& m) {
        RAWINPUT raw{};
        UINT n=sizeof(raw);
        if(GetRawInputData(reinterpret_cast<HRAWINPUT>(m.lParam),RID_INPUT,&raw,&n,sizeof(RAWINPUTHEADER))==UINT(-1) ||
           raw.header.dwType!=RIM_TYPEMOUSE || !(raw.data.mouse.usButtonFlags&RI_MOUSE_LEFT_BUTTON_DOWN)) return;
        separateUntil=0;
        if(openFoldersInTabs && separateKeys() && GetTickCount()-m.time<500 &&
           shellRoot(GetAncestor(WindowFromPoint(m.pt),GA_ROOT))) separateUntil=GetTickCount64()+2500;
    }
    ~ShellClicks(){enable(false);}
};
struct ShortcutThread {
    DWORD owner;
    HWND frame{};
    HHOOK mouse = nullptr;
    DWORD lastClick = 0, lastWheel = 0;
    POINT previousPoint{};
    static LRESULT CALLBACK mouseProc(int code, WPARAM msg, LPARAM data) {
        if(code==HC_ACTION && self && self->frame && openFoldersInTabs && separateFileClick && msg==WM_LBUTTONDOWN) {
            auto* click=reinterpret_cast<const MSLLHOOKSTRUCT*>(data);
            if(separateKeys()) {
                auto root=GetAncestor(WindowFromPoint(click->pt),GA_ROOT);
                if(root==self->frame && root==GetForegroundWindow() && !GetPropW(root,excludedFrame)) {
                    if(!self->lastClick || click->time-self->lastClick>GetDoubleClickTime() ||
                       abs(click->pt.x-self->previousPoint.x)>=GetSystemMetrics(SM_CXDOUBLECLK) ||
                       abs(click->pt.y-self->previousPoint.y)>=GetSystemMetrics(SM_CYDOUBLECLK))
                        PostThreadMessageW(self->owner,folderClickMessage,reinterpret_cast<WPARAM>(root),
                                           MAKELPARAM(click->pt.x,click->pt.y));
                    self->lastClick=click->time;
                    self->previousPoint=click->pt;
                }
                return CallNextHookEx(nullptr,code,msg,data);
            }
            separateUntil=0;
        }
        if (code == HC_ACTION && self && self->frame &&
            ((msg == WM_MOUSEWHEEL && wheelSwitch) || (msg == WM_LBUTTONDOWN && (doubleClickClose || doubleClickUp)))) {
            auto* input = reinterpret_cast<const MSLLHOOKSTRUCT*>(data);
            if (!(input->flags & LLMHF_INJECTED) && self->frame == GetForegroundWindow()) {
                auto pt = input->pt;
                UINT action = 0;
                if (msg == WM_MOUSEWHEEL) {
                    if (input->time - self->lastWheel >= 110 &&
                        !(GetAsyncKeyState(VK_CONTROL) & 0x8000)) {
                        self->lastWheel = input->time;
                        action = static_cast<SHORT>(HIWORD(input->mouseData)) > 0 ? WheelBack : WheelNext;
                    }
                } else {
                    if (self->lastClick && input->time - self->lastClick <= GetDoubleClickTime() &&
                        abs(pt.x - self->previousPoint.x) < GetSystemMetrics(SM_CXDOUBLECLK) &&
                        abs(pt.y - self->previousPoint.y) < GetSystemMetrics(SM_CYDOUBLECLK))
                        action = DoubleClose;
                    self->lastClick = action ? 0 : input->time;
                    self->previousPoint = pt;
                }
                RECT r{};
                if (action && GetWindowRect(self->frame, &r) && pt.y >= r.top &&
                    pt.y < r.bottom && pt.x >= r.left && pt.x < r.right) {
                    if (pt.y >= r.top + MulDiv(62, GetDpiForWindow(self->frame),96)) {
                        if (action!=DoubleClose || !doubleClickUp ||
                            ((GetAsyncKeyState(VK_CONTROL)|GetAsyncKeyState(VK_SHIFT)|GetAsyncKeyState(VK_MENU))&0x8000))
                            return CallNextHookEx(nullptr,code,msg,data);
                        action=ParentFolder;
                    }
                    PostThreadMessageW(self->owner, tabMessage + 1, action, MAKELPARAM(pt.x, pt.y));
                }
            }
        }
        return CallNextHookEx(nullptr, code, msg, data);
    }
    UINT mask = 0;
    wil::unique_handle thread;
    static inline thread_local ShortcutThread* self = nullptr;

    Bindings registered{};
    ShortcutThread() : owner(GetCurrentThreadId()) {
        thread.reset(CreateThread(nullptr, 0, run, this, 0, nullptr));
    }
    ~ShortcutThread() {
        if (thread) WaitForSingleObject(thread.get(), INFINITE);
    }
    void release() {
        if (mouse) UnhookWindowsHookEx(mouse);
        mouse = nullptr;
        lastClick = 0;
        for (UINT i = Reopen; i <= Separate; ++i)
            if (mask & (1U << i)) UnregisterHotKey(nullptr, i);
        mask = 0;
        frame = nullptr;
    }
    void update() {
        HWND next = GetForegroundWindow();
        if (!hasClass(next, L"CabinetWClass") || GetPropW(next,excludedFrame) || !IsWindowEnabled(next) ||
            !activeTab(next) || (!tabShortcuts && !recentSwitch && !useWorkspaces && !wheelSwitch && !doubleClickClose && !doubleClickUp && !(openFoldersInTabs && separateFileClick))) next = nullptr;
        const UINT wanted = (tabShortcuts ? 1U : 0U) | (recentSwitch ? 2U : 0U) |
                            (useWorkspaces ? 4U : 0U) | (wheelSwitch ? 8U : 0U) | (doubleClickClose ? 16U : 0U) | (openFoldersInTabs && separateFileClick ? 32U : 0U) | (doubleClickUp ? 64U : 0U);
        auto keys=bindings();
        auto flags=wanted | (tabKeys ? 128U : 0U);
        if (frame == next && options == flags && registered==keys) return;
        release();
        options = flags;
        registered=keys;
        frame = next;
        if (frame && ((openFoldersInTabs && separateFileClick) || wheelSwitch || doubleClickClose || doubleClickUp))
            mouse = SetWindowsHookExW(WH_MOUSE_LL, mouseProc, GetModuleHandleW(nullptr), 0);
        if (!frame) return;
        for (unsigned i=0;i<KeyCount;++i) {
            if (!keys[i] || commands[i].scope!=ExplorerKeys || !keyEnabled(i)) continue;
            auto id=commands[i].action;
            if (RegisterHotKey(nullptr,id,(keys[i]>>8)|MOD_NOREPEAT,keys[i]&255)) mask|=1U<<id;
        }
    }
    UINT options = 0;
    static void CALLBACK changed(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
        if (self) self->update();
    }
    static DWORD WINAPI run(void* context) {
        self = static_cast<ShortcutThread*>(context);
        auto hook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                                    nullptr, changed, 0, 0, WINEVENT_OUTOFCONTEXT);
        if (!hook) return 0;
        ShellClicks clicks;
        while (!stopped(0)) {
            clicks.enable(openFoldersInTabs);
            self->update();
            MSG message;
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if(message.message==WM_INPUT && message.hwnd==clicks.sink) clicks.read(message);
                if (message.message == WM_HOTKEY) {
                    if (self->frame && self->frame == GetForegroundWindow())
                        PostThreadMessageW(self->owner, tabMessage, message.wParam,
                                           reinterpret_cast<LPARAM>(self->frame));
                } else DispatchMessageW(&message);
            }
            if (MsgWaitForMultipleObjectsEx(1, &stopEvent, 1200, QS_ALLINPUT,
                                            MWMO_INPUTAVAILABLE) == WAIT_FAILED) break;
        }
        UnhookWinEvent(hook);
        self->release();
        self = nullptr;
        return 0;
    }
};

static std::wstring displayFolder(const std::wstring& path) {
    if (isLandingPage(path))
        return equalPath(path, L"::{20d04fe0-3aea-1069-a2d8-08002b30309d}") ? L"This PC" : L"Home";
    if (equalPath(path, L"::{645FF040-5081-101B-9F08-00AA002F954E}")) return L"Recycle Bin";
    return path;
}

// Direct shortcuts use the installed Windhawk executable as their target.
// Keep folder arguments out of the registry. Only accept a drive folder
// from another instance of this executable on the same desktop.
static bool localPath(const std::wstring& path) {
    return path.size() >= 3 && path.size() <= maxParsingName &&
           ((path[0] >= L'A' && path[0] <= L'Z') || (path[0] >= L'a' && path[0] <= L'z')) &&
           path[1] == L':' && path[2] == L'\\' &&
           path.find_first_of(L":\"?*|<>/\r\n", 2) == std::wstring::npos;
}

static bool localFolder(const std::wstring& path) {
    if (!localPath(path)) return false;
    const wchar_t root[]{path[0], L':', L'\\', 0};
    if (GetDriveTypeW(root) != DRIVE_FIXED) return false;
    auto attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

// Only plain, absolute directory requests and a single /select item are
// eligible. Leave shell startup, /factory, virtual paths and other verbs to
// Explorer. Reject ambiguous paths rather than changing the meaning of a link.
struct FolderCommand {
    std::wstring path;
    bool select = false;
};

static FolderCommand folderCommand(int argc, PCWSTR const* argv) {
    if (argc < 2 || argc > 3) return {};
    std::wstring path = argv[1];
    bool select = false;
    if (path.size() >= 8 && path[0] == L'/' && path[7] == L',') {
        std::wstring verb = path.substr(1, 6);
        for (auto& c : verb) if (c >= L'A' && c <= L'Z') c += L'a' - L'A';
        if (verb != L"select") return {};
        select = true;
        path.erase(0, 8);
    }
    if (argc == 3) {
        if (!select || !path.empty()) return {};
        path = argv[2];
    }
    if (!localPath(path) || path.find(L"\\\\", 2) != path.npos ||
        path.find(L"\\.\\") != path.npos || path.find(L"\\..\\") != path.npos ||
        path.ends_with(L"\\.") || path.ends_with(L"\\..")) return {};
    if (path.size() > 3 && path.back() == L'\\') path.pop_back();
    if (select && path.size() <= 3) return {};
    return {std::move(path), select};
}

// A shared desktop can own folder frames too. At sign-in the bare shell
// command can arrive before Windows has published its desktop window.
enum class FolderHost { None, Desktop, Separate };
static constexpr FolderHost folderHost(DWORD shellPid, DWORD pid, bool factory, int argc) {
    if (shellPid && shellPid == pid) return FolderHost::Desktop;
    if (factory) return FolderHost::Separate;
    if (!shellPid && argc == 1) return FolderHost::Desktop;
    return FolderHost::None;
}

static std::wstring explorerFile() {
    wchar_t dir[MAX_PATH];
    UINT n = GetWindowsDirectoryW(dir, ARRAYSIZE(dir));
    if (!n || n >= ARRAYSIZE(dir)) return {};
    return std::wstring(dir) + L"\\explorer.exe";
}

static bool linkPeer(HWND window, const std::wstring& expected) {
    DWORD pid = 0;
    if (expected.empty() || !GetWindowThreadProcessId(window, &pid) || !pid) return false;
    wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    wchar_t other[MAX_PATH];
    DWORD size = ARRAYSIZE(other);
    return process && QueryFullProcessImageNameW(process.get(), 0, other, &size) &&
           equalPath(expected, other);
}

// Both versions host the tool in the current desktop session. Avoid
// assumptions about the location or version of the Windhawk engine.
static bool toolPeer(HWND window) {
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(window, &pid) || !pid) return false;
    wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    wchar_t image[1024];
    DWORD length = ARRAYSIZE(image);
    if (!process || !QueryFullProcessImageNameW(process.get(), 0, image, &length)) return false;
    auto leaf = wcsrchr(image, L'\\');
    return leaf && (!_wcsicmp(leaf + 1, L"windhawk.exe") || !_wcsicmp(leaf + 1, L"windhawk-mod.exe"));
}

struct DirectLinks {
    static constexpr wchar_t name[] = L"ExplorerTabManager.FolderLink.1";
    static inline thread_local DirectLinks* self = nullptr;
    static constexpr ULONG_PTR openPath = 0x45544D32, selectItem = 0x45544D33,
                               openDetached = 0x45544D34;
    static constexpr UINT completed = WM_APP + 314;
    struct Request { std::wstring path; ULONGLONG at; HWND reply{}; bool select{}, detached{}; };
    std::vector<Request> queue;
    HWND window{};
    ATOM atom{};

    static LRESULT CALLBACK receive(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
        if (msg != WM_COPYDATA) return DefWindowProcW(wnd, msg, wp, lp);
        auto packet = reinterpret_cast<const COPYDATASTRUCT*>(lp);
        if (!self || !openFoldersInTabs || self->queue.size() >= 24 ||
            !packet || !packet->lpData || !packet->cbData ||
            packet->cbData > maxParsingName * sizeof(wchar_t) || packet->cbData % sizeof(wchar_t))
            return FALSE;
        HWND sender = reinterpret_cast<HWND>(wp);
        if ((packet->dwData != openPath && packet->dwData != selectItem && packet->dwData != openDetached) ||
            !linkPeer(sender, explorerFile())) return FALSE;
        std::wstring path(static_cast<PCWSTR>(packet->lpData), packet->cbData / sizeof(wchar_t));
        if (!localPath(path) || path.find(L'\0') != path.npos) return FALSE;
        if(packet->dwData==openDetached || separateGesture()) {
            separateUntil=0;
            if(packet->dwData!=selectItem) {
                self->queue.push_back({std::move(path),GetTickCount64(),sender,false,true});
                PostMessageW(wnd,WM_NULL,0,0);
                return TRUE;
            }
            if(packet->dwData==selectItem) {
                auto slash=path.find_last_of(L'\\');
                if(slash==path.npos) return FALSE;
                path.resize(slash==2?3:slash);
            }
            // Let Explorer perform the launch. Remember its destination even
            // if the modifiers are released before the first window event.
            separateRequest={std::move(path),GetTickCount64()+3500};
            return FALSE;
        }
        self->queue.push_back({std::move(path), GetTickCount64(), sender,
                               packet->dwData == selectItem});
        PostMessageW(wnd, WM_NULL, 0, 0);
        return TRUE;
    }

    DirectLinks() {
        WNDCLASSW wc{};
        wc.lpfnWndProc = receive;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = name;
        atom = RegisterClassW(&wc);
        if (!atom) return;
        self = this;
        window = CreateWindowExW(0, name, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    }
    ~DirectLinks() {
        self = nullptr;
        if (window) DestroyWindow(window);
        if (atom) UnregisterClassW(name, GetModuleHandleW(nullptr));
    }

    // The small Explorer launcher waits for confirmation. The tool processes
    // the request outside WM_COPYDATA so nested COM calls stay off that stack.
    static bool forward(const FolderCommand& command) {
        HWND dest = FindWindowExW(HWND_MESSAGE, nullptr, name, nullptr);
        if (!dest || !toolPeer(dest)) return false;
        const auto& path = command.path;
        const wchar_t root[]{path[0], L':', L'\\', 0};
        if (GetDriveTypeW(root) != DRIVE_FIXED) return false;
        DWORD attr = GetFileAttributesW(path.c_str());
        if (attr == INVALID_FILE_ATTRIBUTES || (!command.select && !(attr & FILE_ATTRIBUTE_DIRECTORY)))
            return false;
        HWND reply = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                     nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!reply) return false;
        DWORD pid = 0;
        if (GetWindowThreadProcessId(dest, &pid) && pid) AllowSetForegroundWindow(pid);
        COPYDATASTRUCT packet{command.select ? selectItem : openPath,
                              static_cast<DWORD>(path.size() * sizeof(wchar_t)),
                              const_cast<PWSTR>(path.c_str())};
        DWORD_PTR result = 0;
        bool done = false;
        if (SendMessageTimeoutW(dest, WM_COPYDATA, reinterpret_cast<WPARAM>(reply),
                reinterpret_cast<LPARAM>(&packet), SMTO_BLOCK | SMTO_ABORTIFHUNG, 800, &result) && result) {
            const auto end = GetTickCount64() + 6500;
            MSG msg{};
            while (GetTickCount64() < end && IsWindow(dest)) {
                if (PeekMessageW(&msg, reply, completed, completed, PM_REMOVE)) {
                    done = msg.wParam == 1;
                    break;
                }
                if (MsgWaitForMultipleObjects(0, nullptr, FALSE, 80, QS_POSTMESSAGE) == WAIT_FAILED)
                    break;
            }
        }
        DestroyWindow(reply);
        return done;
    }

    static bool handle(IShellWindows* windows, HWND frame, Session& session, const Request& req) {
        if(req.detached) {
            separateRequest={req.path,GetTickCount64()+5000};
            if(!frame || !localFolder(req.path)) return false;
            auto origin=findView(windows,frame,activeTab(frame),-1);
            auto id=resolveFolder(req.path,false);
            return origin.browser && id &&
                SUCCEEDED(origin.browser->BrowseObject(id.get(),SBSP_ABSOLUTE|SBSP_NEWBROWSER));
        }
        if (!req.select) return open(windows, frame, session, req.path);
        const auto pos = req.path.find_last_of(L'\\');
        if (pos == req.path.npos || pos < 2 || pos + 1 >= req.path.size()) return false;
        auto parent = req.path.substr(0, pos == 2 ? 3 : pos);
        Tab tab;
        if (!frame || !open(windows, frame, session, parent, &tab)) return false;
        const HWND child = activeTab(frame);
        if (tab.handle != child) return false;
        if (!tab.handle || !equalPath(tab.path, parent)) return false;
        auto view = folderView(tab);
        ComPtr<Folder> folder;
        ComPtr<FolderItem> item;
        wil::unique_bstr name(SysAllocString(req.path.c_str() + pos + 1));
        if (!view || !name || FAILED(view->get_Folder(&folder)) || !folder ||
            FAILED(folder->ParseName(name.get(), &item)) || !item || activeTab(frame) != child ||
            !equalPath(location(tab.browser.Get()), parent)) return false;
        VARIANT selected{};
        selected.vt = VT_DISPATCH;
        selected.pdispVal = item.Get();
        return SUCCEEDED(view->SelectItem(&selected, SVSI_SELECT | SVSI_DESELECTOTHERS |
                                                    SVSI_FOCUSED | SVSI_ENSUREVISIBLE));
    }

    static bool open(IShellWindows* windows, HWND host, Session& session,
                     const std::wstring& path, Tab* view = nullptr) {
        if (!openFoldersInTabs || !localFolder(path)) return false;
        if (host && !usableFrame(host)) return false;
        if (host && excludedFolder(path)) {
            if (view) return false;
            host = nullptr;
        }
        if (host && session.lastFrame == host && session.snapshot.size() == session.strip.size() &&
            session.strip.size() == tabCount(host)) {
            const auto current = activeTab(host);
            // Prefer the current instance of a repeated folder. Return the
            // verified browser for /select, avoiding another full COM scan.
            auto at = std::find(session.strip.begin(), session.strip.end(), current);
            size_t first = static_cast<size_t>(at - session.strip.begin());
            if (first >= session.snapshot.size() || !equalPath(session.snapshot[first], path)) first = 0;
            for (size_t offset = 0; offset < session.snapshot.size(); ++offset) {
                size_t i = (first + offset) % session.snapshot.size();
                if (!equalPath(session.snapshot[i], path)) continue;
                auto tab = findView(windows, host, session.strip[i], static_cast<long>(i));
                if (!tab.handle || !equalPath(tab.path, path)) break;
                const bool minimized = IsIconic(host);
                if (minimized) activateTab(host, tab.handle, i, session.strip.size());
                if (!showHost(host) || !activateTab(host, tab.handle, i, session.strip.size())) return false;
                SetForegroundWindow(host);
                if (minimized) presentFolder(host, tab);
                if (view) *view = std::move(tab);
                return true;
            }
        }
        auto id = resolveFolder(path, true);
        if (!id) return false;
        if (!host) {
            // Open the directory itself. A select-items request with zero
            // children opens its parent with the directory selected.
            SHELLEXECUTEINFOW open{sizeof(open)};
            open.fMask = SEE_MASK_IDLIST | SEE_MASK_FLAG_NO_UI;
            open.lpVerb = L"open";
            open.lpIDList = id.get();
            open.nShow = SW_SHOWNORMAL;
            return ShellExecuteExW(&open) != FALSE;
        }
        if (!showHost(host)) return false;
        auto tabs = readTabs(windows, host);
        if (tabs.empty()) return false;
        SetForegroundWindow(host);
        Locations back;
        for (size_t i = 0; i < tabs.size(); ++i) {
            if (equalPath(tabs[i].path, path)) {
                if (!activateTab(host, tabs[i].handle, i, tabs.size())) return false;
                if (view) *view = std::move(tabs[i]);
                return true;
            }
            if (tabs[i].handle == activeTab(host) && isFolderPath(tabs[i].path))
                back.push_back(tabs[i].path);
        }
        HWND child = nullptr;
        if (!appendTab(windows, host, tabs, path, id.get(), &child, back)) return false;
        if (view) *view = std::move(tabs.back());
        return true;
    }
};

static bool makeShortcut(const std::wstring& folder) {
    if (!localFolder(folder)) return false;
    ComPtr<IShellLinkW> link;
    ComPtr<IPersistFile> output;
    wil::unique_cotaskmem_string desktop;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_Desktop, 0, nullptr, &desktop)) || !desktop ||
        FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link))) || FAILED(link.As(&output))) return false;
    if (FAILED(link->SetPath(folder.c_str()))) return false;
    auto label = folder.size() == 3 ? folder.substr(0, 1) : folder.substr(folder.find_last_of(L'\\') + 1);
    if (label.empty() || label.size() > 210) return false;
    auto base = std::wstring(desktop.get()) + L"\\";
    GUID guid{};
    wchar_t suffix[40]{};
    if (FAILED(CoCreateGuid(&guid)) || !StringFromGUID2(guid, suffix, ARRAYSIZE(suffix))) return false;
    auto temp = base + suffix + L".lnk";
    if (FAILED(output->Save(temp.c_str(), TRUE))) return false;
    for (int i = 1; i <= 100; ++i) {
        auto dest = base + label + L" - Explorer Tab Manager";
        if (i > 1) dest += L" (" + std::to_wstring(i) + L")";
        if (MoveFileW(temp.c_str(), (dest + L".lnk").c_str())) return true;
        DWORD error = GetLastError();
        if (error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS) break;
    }
    DeleteFileW(temp.c_str());
    return false;
}

// Portable workspace files contain plain UTF-8 paths. Import is inert:
// validate the complete document and let the user name a new, inactive
// workspace. Never parse a shell command or resolve a remote path here.
struct PortableSpace {
    std::wstring title;
    Locations paths;
    DWORD slot = 0;
    ULONGLONG theme = 0;
};

static bool portablePath(const std::wstring& path) {
    if (isLandingPage(path) || equalPath(path, L"::{645FF040-5081-101B-9F08-00AA002F954E}")) return true;
    if (path.size() < 3 || path.size() > maxParsingName) return false;
    for (auto c : path) if (c < 32 || c == 127) return false;
    if (path.starts_with(L"\\\\")) {
        auto slash = path.find(L'\\', 2);
        if (slash == path.npos || slash <= 2 || slash + 1 >= path.size() ||
            path[slash+1] == L'\\' || path.starts_with(L"\\\\.\\") ||
            path.find_first_of(L":\"?*|<>/") != path.npos) return false;
    } else if (!localPath(path)) return false;
    return path.find(L"\\..\\") == path.npos && path.find(L"\\.\\") == path.npos &&
           !path.ends_with(L"\\..") && !path.ends_with(L"\\.");
}

static PortableSpace parsePortable(const std::wstring& text) {
    if (text.empty() || text.size() > maxSessionBytes / sizeof(wchar_t) ||
        text.find(L'\0') != text.npos) return {};
    size_t pos = text[0] == 0xfeff ? 1 : 0;
    auto line = [&] {
        auto end = text.find(L'\n', pos);
        auto part = text.substr(pos, end-pos);
        pos = end == text.npos ? text.size() : end+1;
        if (!part.empty() && part.back() == L'\r') part.pop_back();
        return part;
    };
    auto format = line();
    const bool themed = format == L"Explorer Tab Manager 2";
    if (!themed && format != L"Explorer Tab Manager 1") return {};
    PortableSpace item;
    item.title = line();
    if (item.title != trimTitle(item.title) || titleError({}, item.title, UINT_MAX)) return {};
    if (themed && !parseWorkspaceTheme(line(), item.theme)) return {};
    auto active = line();
    if (active.empty() || active.size() > 5) return {};
    for (auto c : active) {
        if (c < L'0' || c > L'9') return {};
        item.slot = item.slot*10 + (c-L'0');
    }
    while (pos < text.size()) {
        auto path = line();
        if (!portablePath(path) || item.paths.size() >= maxTabs) return {};
        item.paths.push_back(std::move(path));
    }
    if (!item.slot || item.slot > item.paths.size()) return {};
    --item.slot;
    return item;
}

static bool writeUtf8(const std::wstring& file, const std::wstring& text);
static bool savePortable(const std::wstring& file, const PortableSpace& item) {
    if (item.paths.empty() || item.slot >= item.paths.size() || item.paths.size() > maxTabs ||
        titleError({}, item.title, UINT_MAX)) return false;
    std::wstring text = item.theme ? L"Explorer Tab Manager 2\r\n" : L"Explorer Tab Manager 1\r\n";
    text += item.title + L"\r\n";
    if (item.theme) text += std::to_wstring(item.theme) + L"\r\n";
    text += std::to_wstring(item.slot + 1) + L"\r\n";
    for (const auto& path : item.paths) {
        if (!portablePath(path) || text.size()+path.size()+2 > maxSessionBytes/sizeof(wchar_t)) return false;
        text += path + L"\r\n";
    }
    return writeUtf8(file,text);
}

static bool writeUtf8(const std::wstring& file,const std::wstring& text) {
    const int length = static_cast<int>(text.size());
    int count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), length,
                                    nullptr, 0, nullptr, nullptr);
    if (count <= 0) return false;
    std::vector<BYTE> bytes(count);
    return WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), length,
              reinterpret_cast<char*>(bytes.data()), count, nullptr, nullptr) == count &&
           atomicWrite(file.c_str(), bytes.data(), static_cast<DWORD>(bytes.size()));
}

static std::wstring readUtf8(const std::wstring& file) {
    wil::unique_hfile input(CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    LARGE_INTEGER size{};
    if (!input || GetFileType(input.get()) != FILE_TYPE_DISK || !GetFileSizeEx(input.get(), &size) ||
        size.QuadPart <= 0 || size.QuadPart > static_cast<LONGLONG>(3*maxSessionBytes/sizeof(wchar_t))) return {};
    std::string bytes(static_cast<size_t>(size.QuadPart), '\0');
    DWORD got = 0;
    if (!ReadFile(input.get(), bytes.data(), static_cast<DWORD>(bytes.size()), &got, nullptr) ||
        got != bytes.size()) return {};
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(), got, nullptr, 0);
    if (!count || count > static_cast<int>(maxSessionBytes / sizeof(wchar_t))) return {};
    std::wstring text(count, L'\0');
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(), got, text.data(), count) != count)
        return {};
    return text;
}
static PortableSpace loadPortable(const std::wstring& file) {
    return parsePortable(readUtf8(file));
}

// Run the native file picker in its own STA. An open dialog must never
// block autosave, Explorer link transfers, or the tool's message pump.
struct WorkspaceDialog {
    bool picking=false;
    COLORREF color{},custom[16]{};
    HWND dialogParent{};
    wil::unique_handle thread;
    DWORD tid = 0;
    HWND owner{};
    bool writing = false, cancelled = false, settings=false;
    Preferences prefs;
    PortableSpace item;
    std::wstring error;
    static BOOL CALLBACK cancelWindow(HWND w, LPARAM) {
        if (hasClass(w, L"#32770")) PostMessageW(w, WM_CLOSE, 0, 0);
        return TRUE;
    }
    ~WorkspaceDialog() {
        if (thread)
            while (WaitForSingleObject(thread.get(), 80) == WAIT_TIMEOUT)
                EnumThreadWindows(tid, cancelWindow, 0);
    }
    void choose() {
        ComPtr<IFileDialog> dialog;
        if (FAILED(CoCreateInstance(writing ? CLSID_FileSaveDialog : CLSID_FileOpenDialog,
                      nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog)))) return;
        COMDLG_FILTERSPEC type{L"Explorer Tab Manager workspace", L"*.etmw"};
        if (settings) type={L"Explorer Tab Manager settings",L"*.etms"};
        DWORD flags = FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR | FOS_DONTADDTORECENT |
                      FOS_PATHMUSTEXIST | (writing ? FOS_OVERWRITEPROMPT : FOS_FILEMUSTEXIST);
        if (FAILED(dialog->SetOptions(flags)) || FAILED(dialog->SetFileTypes(1, &type)) ||
            FAILED(dialog->SetDefaultExtension(settings ? L"etms" : L"etmw"))) return;
        dialog->SetTitle(settings ? (writing ? L"Export settings including folder exclusions" : L"Import settings") :
            (writing ? L"Export workspace (contains folder paths)" : L"Import workspace"));
        if (writing) {
            std::wstring name = L"Workspace - " + item.title;
            for (auto& c : name)
                if (wcschr(L"\\/:*?\"<>|", c)) c = L'_';
            dialog->SetFileName(settings ? L"Explorer Tab Manager.etms" : (name + L".etmw").c_str());
        }
        HRESULT hr = dialog->Show(dialogParent);
        if (hr == HRESULT_FROM_WIN32(ERROR_CANCELLED)) { cancelled = true; return; }
        ComPtr<IShellItem> picked;
        wil::unique_cotaskmem_string name;
        if (FAILED(hr) || FAILED(dialog->GetResult(&picked)) || !picked) return;
        hr = picked->GetDisplayName(SIGDN_FILESYSPATH, wil::out_param(name));
        if (FAILED(hr) || !name) return;
        std::wstring file(name.get());
        if (settings) {
            if (file.size()<6 || !equalPath(file.substr(file.size()-5),L".etms")) error=L"Choose a .etms file.";
            else if (writing ? writeUtf8(file,prefs.encode()) : prefs.decode(readUtf8(file))) error.clear();
            else error=writing ? L"Could not export settings." : L"Invalid settings file. No changes made.";
            return;
        }
        if (file.size() < 6 || !equalPath(file.substr(file.size()-5), L".etmw")) {
            error = L"Choose a file with the .etmw extension.";
        } else if (writing) {
            if (savePortable(file, item)) error.clear();
            else error = L"Export failed. Check the location and folder types.";
        } else {
            item = loadPortable(file);
            if (!item.paths.empty()) error.clear();
            else error = L"Invalid or unreadable workspace. Nothing was imported.";
        }
    }
    static DWORD WINAPI run(void* context) {
        auto& task = *static_cast<WorkspaceDialog*>(context);
        if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {
            if(task.picking) {
                CHOOSECOLORW c{sizeof(c)};
                c.rgbResult=task.color;
                c.lpCustColors=task.custom;
                c.Flags=CC_FULLOPEN|CC_RGBINIT;
                task.cancelled=!ChooseColorW(&c);
                if(!task.cancelled) task.color=c.rgbResult;
            } else task.choose();
            CoUninitialize();
        }
        return 0;
    }
    bool pick(HWND host,COLORREF initial) {
        if(thread) return false;
        owner=host;
        picking=cancelled=true;
        color=initial;
        thread.reset(CreateThread(nullptr,0,run,this,0,&tid));
        if(!thread) picking=false;
        return !!thread;
    }
    bool start(HWND host, bool save, PortableSpace data, HWND parent=nullptr) {
        if (thread) return false;
        dialogParent=parent;
        owner = host;
        writing = save;
        cancelled = false;
        item = std::move(data);
        error = L"Could not open the file dialog.";
        thread.reset(CreateThread(nullptr, 0, run, this, 0, &tid));
        return !!thread;
    }
};

struct RecoveryCopy {
    Locations folders;
    DWORD slot;
};

// Match individual occurrences, including multiple Home tabs.
static std::vector<bool> recoveryGaps(const Locations& saved, Locations live) {
    std::vector<bool> result;
    for (const auto& path : saved) {
        auto it = std::find_if(live.begin(), live.end(),
            [&](const auto& current) { return equalPath(current, path); });
        result.push_back(it == live.end());
        if (it != live.end()) live.erase(it);
    }
    return result;
}

struct Choice {
    enum Kind { Current, Closed, Pinned, Recover, Workspace, Sleeping, WakeAll,
                Shortcut, NewWindow, PreviewTab, PinCurrent, OpenSpaces, KeyPage, Settings, Option, KeyRow, Remote } kind;
    std::wstring caption;
    std::wstring folder;
    HWND tab{};
    unsigned index = 0;
    bool pinned = false;
    size_t count = 0;
    std::shared_ptr<RecoveryCopy> snapshot;
    bool missing = false, wasActive = false;
};

// Both pickers use the same window chrome, theme, focus treatment and DPI metrics.
struct PickerPanel {
    bool floating=false, positioned=false;
    HWND container{}; // A page hosted inside Tab manager has no top-level frame.
    HWND dismissButton{};
    bool dismissHover=false;
    static LRESULT CALLBACK closeProc(HWND h,UINT msg,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data) {
        auto& self=*reinterpret_cast<PickerPanel*>(data);
        if (msg==WM_MOUSEMOVE && !self.dismissHover) {
            self.dismissHover=true;
            TRACKMOUSEEVENT tracker{sizeof(tracker),TME_LEAVE,h,0};
            TrackMouseEvent(&tracker);
            InvalidateRect(h,nullptr,FALSE);
        }
        if (msg==WM_MOUSELEAVE) {
            self.dismissHover=false;
            InvalidateRect(h,nullptr,FALSE);
        }
        if (msg==WM_NCDESTROY) RemoveWindowSubclass(h,closeProc,id);
        return DefSubclassProc(h,msg,w,l);
    }
    void drawDismiss(const DRAWITEMSTRUCT& d) {
        auto r=d.rcItem;
        FillRect(d.hDC,&r,bgBrush);
        bool active=dismissHover || (d.itemState&ODS_SELECTED);
        if (active) box(d.hDC,r,selected,selected,5);
        label(d.hDC,r,L"\uE711",symbols,active && contrast?onAccent:ink,DT_CENTER);
        if ((d.itemState&ODS_FOCUS) && !(d.itemState&ODS_NOFOCUSRECT)) DrawFocusRect(d.hDC,&r);
    }
    static constexpr int headerHeight=46;
    struct MenuLine { UINT id; PCWSTR title, glyph; bool enabled; bool danger; };
    void drawMenuLine(const DRAWITEMSTRUCT& d) {
        auto lineData=reinterpret_cast<const MenuLine*>(d.itemData);
        if (!lineData) return;
        auto r=d.rcItem;
        auto dc=d.hDC;
        bool hot=(d.itemState&ODS_SELECTED) && lineData->enabled;
        COLORREF text=hot && contrast ? onAccent : !lineData->enabled ? muted :
                      lineData->danger ? danger : ink;
        SetDCBrushColor(dc,panel);
        FillRect(dc,&r,static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        InflateRect(&r,-px(4),-px(1));
        if (hot) box(dc,r,selected,selected,5);
        HFONT symbols=CreateFontW(-px(15),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
                                  0,0,CLEARTYPE_QUALITY,0,L"Segoe Fluent Icons");
        label(dc,{r.left+px(5),r.top,r.left+px(34),r.bottom},lineData->glyph,symbols,
              lineData->enabled && !lineData->danger && !contrast ? accent : text,DT_CENTER);
        DeleteObject(symbols);
        label(dc,{r.left+px(40),r.top,r.right-px(10),r.bottom},lineData->title,body,text);
    }
    HWND window{}, owner{}, edit{}, list{}, cancel{}, accept{};
    ATOM atom{};
    int dpi = 96, width = 506, height{}, listY{}, inputY{}, rowHeight = 62;
    bool changing = false, contrast = false;
    PCWSTR hintText = nullptr;
    HFONT body{}, strong{}, small{}, heading{}, symbols{};
    HBRUSH bgBrush{}, fieldBrush{};
    COLORREF bg{}, panel{}, field{}, ink{}, muted{}, accent{}, onAccent{}, selected{}, line{}, danger{};
    int px(int n) const { return MulDiv(n, dpi, 96); }
    void destroy(PCWSTR className) {
        if (window) DestroyWindow(window);
        if (atom) UnregisterClassW(className, GetModuleHandleW(nullptr));
        clearStyle();
    }
    void clearStyle() {
        for (auto f : {body, strong, small, heading, symbols}) if (f) DeleteObject(f);
        if (bgBrush) DeleteObject(bgBrush);
        if (fieldBrush) DeleteObject(fieldBrush);
    }
    void style(int scale) {
        dpi = scale ? scale : 96;
        HIGHCONTRASTW hc{sizeof(hc)};
        contrast = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
                   (hc.dwFlags & HCF_HIGHCONTRASTON);
        DWORD light = 1, bytes = sizeof(light);
        RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &bytes);
        BOOL dark = !contrast && !light;
        if (!container) DwmSetWindowAttribute(window, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
        auto color = [&](COLORREF day, COLORREF night, int system) {
            return contrast ? GetSysColor(system) : dark ? night : day;
        };
        bg = color(RGB(248,249,251), RGB(30,31,34), COLOR_WINDOW);
        panel = color(RGB(255,255,255), RGB(41,43,47), COLOR_BTNFACE);
        field = color(RGB(255,255,255), RGB(44,46,51), COLOR_WINDOW);
        ink = color(RGB(24,31,43), RGB(245,246,248), COLOR_WINDOWTEXT);
        muted = color(RGB(83,96,116), RGB(186,193,205), COLOR_WINDOWTEXT);
        accent = color(RGB(0,94,172), RGB(130,203,255), COLOR_HIGHLIGHT);
        onAccent = color(RGB(255,255,255), RGB(10,33,50), COLOR_HIGHLIGHTTEXT);
        selected = color(RGB(226,240,255), RGB(41,59,77), COLOR_HIGHLIGHT);
        line = color(RGB(207,213,222), RGB(70,73,81), COLOR_WINDOWTEXT);
        danger = color(RGB(172,39,43), RGB(255,151,149), COLOR_WINDOWTEXT);
        SetWindowTheme(list, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
        if (floating && !contrast) {
            // The persistent picker uses the same neutral menu palette as Explorer.
            bg=dark ? RGB(43,43,45) : RGB(250,250,250);
            panel=bg;
            ink=dark ? RGB(250,250,250) : RGB(26,26,26);
            muted=dark ? RGB(200,200,202) : RGB(91,91,94);
            field=dark ? RGB(56,56,59) : RGB(255,255,255);
            selected=dark ? RGB(62,62,66) : RGB(231,231,233);
            line=dark ? RGB(66,66,70) : RGB(224,224,226);
        }
        if (floating && !container) {
            const int corners=2; // DWMWCP_ROUND
            DwmSetWindowAttribute(window,33,&corners,sizeof(corners));
            auto border=contrast ? ink : dark ? RGB(72,72,74) : RGB(213,213,215);
            DwmSetWindowAttribute(window,34,&border,sizeof(border));
        }
        clearStyle();
        bgBrush = CreateSolidBrush(bg);
        fieldBrush = CreateSolidBrush(field);
        auto font = [&](int size, int weight) {
            return CreateFontW(-px(size), 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               0, 0, CLEARTYPE_QUALITY, 0, floating ? L"Segoe UI Variable Text" : L"Segoe UI");
        };
        symbols=CreateFontW(-px(17),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
                            0,0,CLEARTYPE_QUALITY,0,L"Segoe Fluent Icons");
        body = font(floating?14:15, FW_NORMAL);
        strong = font(floating?14:15, FW_SEMIBOLD);
        small = font(floating?12:13, FW_NORMAL);
        heading = font(floating?16:24, FW_SEMIBOLD);
        SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(body), FALSE);
        SendMessageW(list, WM_SETFONT, reinterpret_cast<WPARAM>(body), FALSE);
        SendMessageW(list, LB_SETITEMHEIGHT, 0, px(rowHeight));
    }

    void box(HDC dc, RECT r, COLORREF fill, COLORREF border, int radius = 7) {
        HBRUSH brush = CreateSolidBrush(fill);
        HPEN pen = CreatePen(PS_SOLID, 1, border);
        auto prevBrush = SelectObject(dc, brush);
        auto prevPen = SelectObject(dc, pen);
        RoundRect(dc, r.left, r.top, r.right, r.bottom, px(radius*2), px(radius*2));
        SelectObject(dc, prevPen);
        SelectObject(dc, prevBrush);
        DeleteObject(pen);
        DeleteObject(brush);
    }
    RECT area(int x, int y, int w, int h) const { return {px(x),px(y),px(x+w),px(y+h)}; }
    void label(HDC dc, RECT r, const std::wstring& text, HFONT font, COLORREF color,
               UINT align = DT_LEFT) {
        auto prev = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, color);
        DrawTextW(dc, text.c_str(), -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX |
                  DT_END_ELLIPSIS | align);
        SelectObject(dc, prev);
    }
    void cards(HDC dc, LONG y, COLORREF surface, COLORREF symbol) {
        box(dc, {px(19),y-px(10),px(38),y+px(5)}, surface, symbol, 3);
        box(dc, {px(23),y-px(6),px(43),y+px(10)}, surface, symbol, 3);
        box(dc, {px(26),y-px(3),px(40),y-px(1)}, symbol, symbol, 1);
    }
    void drawButton(const DRAWITEMSTRUCT& d, bool primary, bool warnText = false,
                    bool destructive = false) {
        HDC dc = d.hDC;
        RECT r = d.rcItem;
        wchar_t text[96]{};
        GetWindowTextW(d.hwndItem, text, ARRAYSIZE(text));
        const bool enabled = !(d.itemState & ODS_DISABLED);
        primary = primary && enabled;
        auto fill = primary ? (destructive && !contrast ? danger : accent) : panel;
        auto color = primary ? onAccent : !enabled ? muted : warnText ? danger : ink;
        if (d.itemState & ODS_SELECTED) {
            fill = selected;
            color = contrast ? onAccent : ink;
        }
        FillRect(dc, &r, bgBrush);
        box(dc, r, fill, primary ? fill : line, 6);
        label(dc, r, text, strong, color, DT_CENTER);
        if (d.itemState & ODS_FOCUS) {
            InflateRect(&r, -px(4), -px(4));
            DrawFocusRect(dc, &r);
        }
    }
    // Draw the cue using the panel's secondary text color. The system
    // cue remains too dark on a custom dark edit background.
    static LRESULT CALLBACK editProc(HWND h, UINT msg, WPARAM w, LPARAM l, UINT_PTR id,
                                     DWORD_PTR context) {
        if (msg == WM_NCDESTROY) RemoveWindowSubclass(h, editProc, id);
        auto result = DefSubclassProc(h, msg, w, l);
        if (msg != WM_PAINT && msg != WM_PRINTCLIENT) return result;
        auto p = reinterpret_cast<PickerPanel*>(context);
        if (!p->hintText || !p->body || GetWindowTextLengthW(h)) return result;
        HDC dc = msg == WM_PAINT ? GetDC(h) : reinterpret_cast<HDC>(w);
        if (dc) {
            RECT r{};
            GetClientRect(h, &r);
            r.left += p->px(5);
            p->label(dc, r, p->hintText, p->body, p->muted);
            if (msg == WM_PAINT) ReleaseDC(h, dc);
        }
        return result;
    }
    void drawField(HDC dc, bool magnifier, int offset = 0) {
        if (IsWindowVisible(edit)) {
            auto r = area(offset+22,inputY,width-offset-44,37);
            box(dc, r, field, GetFocus() == edit ? accent : line);
            if (magnifier) {
                auto pen = CreatePen(PS_SOLID, px(2), muted);
                auto oldPen = SelectObject(dc, pen);
                auto oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
                auto glass = area(offset+34, inputY+11, 12, 12);
                Ellipse(dc, glass.left, glass.top, glass.right, glass.bottom);
                MoveToEx(dc, px(offset+44), px(inputY+21), nullptr);
                LineTo(dc, px(offset+49), px(inputY+26));
                SelectObject(dc, oldBrush);
                SelectObject(dc, oldPen);
                DeleteObject(pen);
            }
        }
    }
    void drawRule(HDC dc,int offset) {
        auto rule = area(0,height-offset,width,1);
        HBRUSH pen = CreateSolidBrush(line);
        FillRect(dc, &rule, pen);
        DeleteObject(pen);
    }
    void position(RECT work, RECT host, int spareHeight = 0) {
        RECT bounds = area(0,0,width,height);
        if (!floating) AdjustWindowRectExForDpi(&bounds, static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE)),
                                 FALSE, static_cast<DWORD>(GetWindowLongPtrW(window, GWL_EXSTYLE)), dpi);
        LONG w = bounds.right - bounds.left, h = bounds.bottom - bounds.top;
        LONG x = (std::max)(work.left,(std::min)((host.left+host.right-w)/2,work.right-w));
        // Use the expanded height as the anchor while filtering.
        LONG expanded = h + px(spareHeight);
        LONG y = (std::max)(work.top,(std::min)(host.top+(host.bottom-host.top-expanded)/3,work.bottom-expanded));
        if (floating && !positioned) {
            POINT cursor{};
            GetCursorPos(&cursor);
            bool onBar=PtInRect(&host,cursor) && cursor.y<=host.top+px(64);
            LONG right=onBar ? cursor.x+px(19) : host.right-px(12);
            x=(std::max)(work.left+px(5),(std::min)(right-w,work.right-w-px(6)));
            y=(std::max)(work.top+px(5),(std::min)(host.top+px(48),work.bottom-h-px(6)));
        }
        if (floating && positioned) {
            RECT current{};
            MONITORINFO mi{sizeof(mi)};
            if (GetWindowRect(window,&current) &&
                GetMonitorInfoW(MonitorFromRect(&current,MONITOR_DEFAULTTONEAREST),&mi)) {
                x=(std::max)(mi.rcWork.left,(std::min)(current.left,mi.rcWork.right-w));
                y=(std::max)(mi.rcWork.top,(std::min)(current.top,mi.rcWork.bottom-h));
            }
        }
        SetWindowPos(window, HWND_TOP, x, y, w, h, SWP_NOACTIVATE);
        if (floating) positioned=true;
    }
    void place(HWND ctl, bool show, int left, int top, int cx, int cy) {
        SetWindowPos(ctl, nullptr, px(left), px(top), px(cx), px(cy),
            SWP_NOZORDER | SWP_NOACTIVATE | (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    }
    void dismiss() {
        ShowWindow(window, SW_HIDE);
        if (usableFrame(owner)) SetForegroundWindow(owner);
    }
    template<typename Panel>
    static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM w, LPARAM l) {
        auto p = reinterpret_cast<Panel*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        if (msg == WM_NCCREATE) {
            p = static_cast<Panel*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
            SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(p));
        }
        if (!p) return DefWindowProcW(h,msg,w,l);
        if (p->floating) {
            // Keep a native DWM border, shadow and rounded corners while the
            // header belongs to the panel. Dragging uses the system move loop.
            if (msg==WM_NCCALCSIZE) return 0;
            if (msg==WM_NCACTIVATE) return DefWindowProcW(h,msg,w,-1);
            if (msg==WM_NCHITTEST) {
                POINT pt{static_cast<SHORT>(LOWORD(l)),static_cast<SHORT>(HIWORD(l))};
                ScreenToClient(h,&pt);
                if (pt.y<p->px(headerHeight) && pt.x<p->px(p->width-48)) {
                    auto child=ChildWindowFromPointEx(h,pt,CWP_SKIPINVISIBLE|CWP_SKIPDISABLED);
                    if (!child || child==h || (GetWindowLongPtrW(child,GWL_EXSTYLE)&WS_EX_CONTROLPARENT))
                        return p->container ? HTTRANSPARENT : HTCAPTION;
                }
                return HTCLIENT;
            }
            if (msg==WM_NCLBUTTONDBLCLK) return 0;
        }
        switch (msg) {
        case WM_CLOSE:
            p->dismiss();
            return 0;
        case WM_ACTIVATE:
            if (!p->floating && LOWORD(w) == WA_INACTIVE && IsWindowVisible(h)) ShowWindow(h, SW_HIDE);
            break;
        case WM_DPICHANGED:
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
            if (!p->changing && IsWindowVisible(h)) {
                p->changing = true;
                p->style(msg == WM_DPICHANGED ? HIWORD(w) : GetDpiForWindow(h));
                p->layout();
                RedrawWindow(h, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
                p->changing = false;
            }
            return 0;
        case WM_ERASEBKGND:
            return TRUE;
        case WM_PAINT:
            if (!p->bgBrush) break;
            p->paint();
            return 0;
        case WM_MEASUREITEM:
            if (auto item=reinterpret_cast<MEASUREITEMSTRUCT*>(l); item->CtlType==ODT_MENU) {
                item->itemHeight=p->px(35);
                item->itemWidth=p->px(222);
                return TRUE;
            }
            reinterpret_cast<MEASUREITEMSTRUCT*>(l)->itemHeight = p->px(p->rowHeight);
            return TRUE;
        case WM_DRAWITEM:
            if (!p->bgBrush) break;
            if (auto item=reinterpret_cast<DRAWITEMSTRUCT*>(l); item->CtlType==ODT_MENU)
                p->drawMenuLine(*item);
            else p->drawItem(*item);
            return TRUE;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX: {
            HDC dc = reinterpret_cast<HDC>(w);
            SetTextColor(dc, p->ink);
            SetBkColor(dc, msg == WM_CTLCOLOREDIT ? p->field : p->bg);
            return reinterpret_cast<LRESULT>(msg == WM_CTLCOLOREDIT ? p->fieldBrush : p->bgBrush);
        }
        case WM_COMMAND: {
            if (p->changing || !l) break;
            HWND child = reinterpret_cast<HWND>(l);
            auto change = HIWORD(w);
            p->command(child, change);
            return 0;
        }
        }
        return DefWindowProcW(h,msg,w,l);
    }
    HWND make(PCWSTR type, PCWSTR title, DWORD flags, INT_PTR id) {
        return CreateWindowExW(0, type, title, WS_CHILD | WS_TABSTOP | flags, 0, 0, 1, 1,
            window, reinterpret_cast<HMENU>(id), GetModuleHandleW(nullptr), nullptr);
    }
    template<typename Panel>
    bool createControls(PCWSTR className, WPARAM limit) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = &proc<Panel>;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = className;
        if (!atom) atom = RegisterClassW(&wc);
        if (!atom) return false;
        DWORD ex=container ? WS_EX_CONTROLPARENT : floating ? WS_EX_TOOLWINDOW : WS_EX_DLGMODALFRAME;
        DWORD flags=container ? WS_CHILD : WS_POPUP | (floating ? WS_THICKFRAME : WS_CAPTION | WS_SYSMENU);
        window=CreateWindowExW(ex,className,Panel::windowTitle,flags|WS_CLIPCHILDREN,0,0,100,100,
                               container,nullptr,wc.hInstance,static_cast<Panel*>(this));
        if (!window) return false;
        dismissButton=make(L"BUTTON",L"Close",BS_OWNERDRAW,136);
        if (dismissButton) SetWindowSubclass(dismissButton,closeProc,1,reinterpret_cast<DWORD_PTR>(this));
        edit = make(L"EDIT", L"", ES_AUTOHSCROLL, 101);
        SendMessageW(edit, EM_SETLIMITTEXT, limit, 0);
        SetWindowSubclass(edit, editProc, 1, reinterpret_cast<DWORD_PTR>(this));
        list = make(L"LISTBOX", L"", WS_VSCROLL | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS |
                    LBS_NOINTEGRALHEIGHT | LBS_NOTIFY, 102);
        return edit && list;
    }
};

static constexpr unsigned tintBit=1u<<24, compactBit=1u<<28;
static constexpr PCWSTR spaceIcons[]={L"\uE8B7",L"\uE821",L"\uE80F",L"\uE7FC",L"\uE790",L"\uE734"};
static constexpr unsigned iconIndex(ULONGLONG t) {return (t>>25)&7;}
static wchar_t workspaceGlyph(ULONGLONG t) {
    return t>>32 ? static_cast<wchar_t>(t>>32) : iconIndex(t) ? spaceIcons[iconIndex(t)][0] : 0;
}
// Code points and search labels for the installed Windows typeface.
// https://learn.microsoft.com/windows/apps/design/iconography/segoe-fluent-icons-font
struct NamedGlyph {wchar_t code;PCWSTR name;const char* outline=nullptr;};
// IDs are persisted. Keep the order fixed and append new entries.
/* Lucide 0.446.0, https://lucide.dev, converted to compact outlines.
   The outlines store drawing coordinates for offline rendering.
   The Cannabis silhouette is a custom replacement at the same gallery ID.
ISC License

Copyright (c) for portions of Lucide are held by Cole Bemis 2013-2022 as part of Feather (MIT). All other copyright (c) for Lucide are held by Lucide Contributors 2022.

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

Feather icons included in Lucide:
MIT License

Copyright (c) 2013-present Cole Bemis

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
static constexpr NamedGlyph lucide[]={
    {0x9000,L"Folder","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!kh2h/g.d.5.321A1C3G9L<k<m=o@odnf"},
    {0x9001,L"Folder Open","nDn>m;j8g6M5K4G-B+1*,,(/'5'd(i,m1nenjmmkohuPuLtIrF!;XBKDJkJmKnMoOifeh2h.f.d.5.3/2A1B3G9L<f<h?hDDD?E<I6T6X8Y"},
    {0x9002,L"Folders","kdocrat^u[uBt>r<m9\\9Z7U1P.>.;/8265585Y6]9a<c@d!@]=\\<Y<9<7>5O5Q6U<Y?\\@l@nAoYn[m\\!'h(k*n,q0rdrfqgofldk2k/j.g.@-=*<(='@"},
    {0x9003,L"Files","Bgggjembn_n7^'C'>(:,919]:b>f!`9]6\\/g9!V5W:[>_?h@g^f`d`B`@_@\\@0C.V.!+n-s/t2uWvYuZrYpWo4o2n1l1>0<.;+<*>"},
    {0x9004,L"File Text","=A=E?FGGJEJBH@@@!Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!g<[<Y:Y/!=Q=T@U]U_T`R_O]N@N!=_=c@d]d_c``_^]]@]"},
    {0x9005,L"Notebook Pen",";;<9;69555516.9.U-V+V(S'5'2)/,.0.5)6'7':)<.<.D)D'G)J.J.R)R'U)X.Y.`)a'd)g.g.m1r5u9vdvhuksnonknPmNkMiNhPhkgmfn9o6m5l5g:g<d:a5`5Y:X<U:R5R5J:J<G:D5D5<9<!t8u4u1t-s*o(l'h'e)O>KKLONQPR^M!UBh.l.n/o1n4\\GRJ"},
    {0x9006,L"Book Open","CgHiJlKpNrQqSkVhpgtdv`v1u.s,o*Z+S-N2I-C+-+(-'1'c*f-g!.`.1@1E3I7K:KcD`!R:T5Y2]1o1o`Y`Rc"},
    {0x9007,L"Library","/m3n5k514/1.//.1.k!LmOnRkR9Q6N5L6K9Kk!inmnnj`8^6\\5Z7Y:hl!=mAnCkC@B=@<==<@<k"},
    {0x9008,L"Bookmark","kok5j2h.e,`*<*9+6-30252o3q5r7rNdfrgrjq!diO]M]8i85:2<1`1c3d5"},
    {0x9009,L"Star","K)A>*A'C(G9W5o7r:rNgcrergphndWuGuCsA\\>P(N'!N2WCkG]U`iN`<i?U1GEC"},
    {0x900A,L"Briefcase Business","`0^+Y'E'A(>,=0<5/5,7*9(<'@'d(h*l-n1nknonskuhvdv@u<s9n6`5!C2D/F.V.Y0Y5C5!l<n=o?oPbVZXJY;V.P.?0<!odmgkh1h.f.d.X9]A_J`S`\\_d\\oX!QQRNQLNKLLKNLQNR"},
    {0x900B,L"Laptop","n<n8l5i3e2923307.;.\\)f)i*k,m0nlnpmsksgn\\!5<6998f9g:h<hY5Y!i`lh0g3`"},
    {0x900C,L"Monitor","1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!k1n3o5oYn[m\\2]/\\.[.5.3/2"},
    {0x900D,L"Code Xml","'M(Q6_9`;_<];Z/N;B<@;=9<6=!BmFnHlZ2Z0X.V.T0Bj!vNuLf=d<a=`@aBmNaZ`]a_d`f_uQ"},
    {0x900E,L"Terminal","JLIH4312/3.5/7BK/^.`/c1d4c!ljninfkdNdLeKgLjNk"},
    {0x900F,L"Database","r4o/h+_(T'H'=(4+..,1*5*g,k.n4r=tHuTu_thrnnqkrg!4?BBNC_Bk>kOfRYUIU:S4Q1O1>!1542:0C.N.Y.b0h2k5h8b:Y<N<C<::4826!khfkYnIo:l4j1h1W=[N\\_[kW"},
    {0x9010,L"Server",";;<9;69566596;9<!1'-(**(,'0'B)F-J1JkJqIuDv@u/s+o(k'!l.n/o2o@lC2D/C.A.10.!;f<d;a9`6a5d6f9g!1R-S*U(X'['m)r-u1vkvqtuovkuZsVoSkR!lYnZo]ollo2o/n.l.\\0Y"},
    {0x9011,L"Cloud","bkijnfsat^vWuSsNoHiE^DZ=T7P5H2B2:356.;)C'L'Q)Z/b6g>j!bd@d<c6_1Z0W.P.I1C6=<:?9F9M;S?ZJdKhLlOnSoWn\\l_hb"},
    {0x9012,L"Globe","vNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uU!F/A7>@=K.K0C59>2!=R>\\AdFn>j5c0Z.R!Vn[e^\\`RoRmZgc_j!`K^A[8V/_2g9mCoK!N0U:XBYKCKEBG:K3!YRXZUbNmGbEZCR"},
    {0x9013,L"Mail","1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!PNLN.:.625k5n6o:!ITMURToBodnflg2h/g.f.B"},
    {0x9014,L"House","*g+k-n0q3rgrlqpmrirGqBn?T)O'I(.?,B*G!1G3DL/N.P.kFkihk\\k\\R\\OZMVKGKCL@P@k3k2i1g!GkGRVRVk"},
    {0x9015,L"Building 2","X;X7U5G5E6D9E;G<U<!XHXEUDGDEEDGEIGJUJ!g1f-d*b(^'@'<(8*6-515K0K,L(P'S'm(p*s-u1vkvousruovkuHtEqBm@g@!gGlGoJoknmlogo!5o0o.l.U.S1R5R!<0>.@.\\._.`/`o<o!XWXSURGRESDUEXGYUY!XeXaU`G`EaDdEfGgUg"},
    {0x9016,L"Shopping Cart","8X;]A`f`j_n\\oYv=u;s9894(2')''*(-*./.!n@iVgYBYAY?X:@!9p<t?uAuFrGpGmDiAh>h:k9n!@o@n@o!apdtfuiumrnpnmkihhfhbkan!gognho"},
    {0x9017,L"Wallet","r_u[vRtNrLr>o:k9k0h,d*5*0,,/*5*h,l/p5rmrpprm!k@kKbK^L[PYV[[__b`k`kk5k2j1g1?5@!5938162341d1d9!oRoYcY`W`TbR"},
    {0x9018,L"Credit Card","12-2*4(7';'`(e+h.j1kkkpisgudv`v<t7r4n2k2!.D.;18k8m9o<oD!oJoald2d/d.b.J"},
    {0x9019,L"Banknote",";Q<N;L9K6L5N6Q9R!15-6*8(;'>'^(b,f1gkgpftbv]v@t;q7k5!l<n=o@o\\n_m`2`/`._.@.>/<!DPETIWMYPYTWWTYPYLWITEPDLDIEEIDM!KMMKPKRMRPPRMRKP!fQgNfLdKaL`NaQdR"},
    {0x901A,L"Chart No Axes Combined","NORQUOu0v.u+r*p+RIF>D=A>(W'Z)\\-[CE!jrlrnonGmEkDiEhGho!?rArCoCUBS@R=S<U<o!Zq^r`o`U_S]RZSYUYo!MrOrRoR]QZNYLZK]Ko!0r3r5o4c1`/a.d.o"},
    {0x901B,L"Presentation","s1u/u-r***(+'/)1*1*U,Z.^3`F`:l9o:q<r?qNa^q`rcqdoclV`j`m^p[rUr1!k1kUkWiY5Y3Y2W11"},
    {0x901C,L"Calendar Days","C)A'?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!?<A<C:C5Y5Z:]<`:`5h5j6k8kD1D1835<5=:!kljngo3n2m1k1JkJ!CUBS@R=S<U=X@YBX!QWQTPRMRKTKWMXPX!`W`T^R[RZTZW[X^X!CeCcAa?a=c=e?gAg!RdQaN`LaKdLfNgQf!`d_a]`ZaYdZf]g_f"},
    {0x901D,L"Clock","KOMQ[X^Y`W`T^RRLR9Q6N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x901E,L"Camera","Y.D.;9/9,:)='@'C'd(i+l.n1nknpmsjugvdvCu?r<n9b9!^>`@l@oBodmgkh2h.f.d.D/@2@>?G5V5!@TBYE]K`P`U^Y[\\U\\P[KWGQDLDGECI@O!GPHNJKPJRKUNVSUVRXMYJXHV"},
    {0x901F,L"Video","napbsau`u^v?u<s;p:n;`C`>^:[7W505,7(;'@'^(b,f1gXg\\e_b`^`X!oBoZ`P`K!U<X=Y@Y\\X`U`2`._.\\.@/=2<"},
    {0x9020,L"Clapperboard","FGm<o:o8k-i*f(b'_'.6*8(<'A*K*h+k-n1q5rhrkqnoqkrhrKqHoG!U1c.e/h6\\:!F@?8N3U<!0G.@.>0<8:?B!kgjjgk4k2i1g1NkN"},
    {0x9021,L"Film","2+-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*5*!1;2332919;!9K1K1A9A!9[1[1R9R!9k4k2j1h1b9b!kAkKdKdA!k[d[dRkR!kbkiikdkdb!@k@R]R]k!@K@1]1]K!d1i2k4k;d;"},
    {0x9022,L"Music","k2kQdN]PWVV]Xd[h_jfkijmgqbr]r.q+n*C2A3@5@X;V6V2W.Z+_*d+h.m4q;rAoFiGdG8!]Z^XaVfViXkZk_iafdad_b]_!2a3_6];]>_@a@f=i;k6k4i2f"},
    {0x9023,L"Headphones","+H+i-n0q3r;r?pBlCiCY@V=S1R2I3D5@;8D3N1X3a8g@kIkNkR`S]T[WY]YhZk\\n_qbrgrkqnpqkrNqHpBm<i7`/Z-N*G+</73/<-B!kYkihkbk`i`g`[cY!1Y9Y<[<g<i;k4k2i"},
    {0x9024,L"Mic","N'J(E*A0@5@NASEYJ\\N\\S\\WY\\S\\N\\5[0X*S(!P.S/V4VNTSQUNVITGPG5G2I/M.!dRaY\\_VcNdGc@_;Y9R8G7E5D2F2S5\\9a@gEiKjKrMuOuQsRjXi]gdag\\jTkNkGiDfDdF"},
    {0x9025,L"Image","9E:H=LANENHMLJNFNBM>J;F9B9>:;=9A!@CA@D@GAGDEGCG@E!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k4kQcI^HZIWL7k3j1g152351!khjjgkAk\\P^OaPkZ"},
    {0x9026,L"Palette","O<Q?U?X=Y9V6R5O8!=?\?BCCFAG=D:@9=;!]J_McNfLgHeEaD^F!G(@):,50,:)@(G'N'U)\\,b0g5l;pAsGuPuTsWoWjTeUbbaf`j^pYtRuNuDs>p8l3b,[)U'N'!_2g8m@oJmRiWdZ^[U[P]O`NcNgQlPnHn>j9g2_.T.N.H2>95>2H.T.!5R8U<U?R?N=K9K6N"},
    {0x9027,L"Paintbrush","U7P3L2H2D4>:==?@=C6H*K'O(SBsFuJuNrWi^_a_c^iXjUjOiKeGs8u5u1t,q)n'i'd)!YZV`3V/Q6O<LDE!E<I9L9S>V?Y=h.j.l.o1n4^E^IcOdQcU`X!ReGo:_"},
    {0x9028,L"Pen Tool","b8`5^3/','*((*','/4_8bLfMiNlTrXt[t^rr^tZtWrTkMfL!4/\\:`QQ`:[/4AF@JANBQFTKUPTTOUITEPAK@FA!GIIGLGNINLLNINGL!YmSggSmY"},
    {0x9029,L"Gamepad 2","fIgGfEdDaE`GaIdJ!IMJKIHGGCGCB@@=B<G7H5K7N<N=S@UCSCNGN!;26305-9*>'](b,g2j8j=hDaF`W`aifkmjrfu_uWs?q<n7j4d2!2=6:;8a8g:j=lBoZn`kcgddc]\\YZFY@[7d5d1c/`.]0B!\\O\\MZKXKVMVOXQZQ"},
    {0x902A,L"Trophy","5.-0)4'8(>*B-E1F6G7L;S>WDZD`?d<g9o1o/p.r/u1vkvmunqlocobi_fY`YZ^WaSeLgGnFqDtAv:u6s3n/g.g)d'9'6)!J\\R\\ScUfZj\\o@oBjGfJc!1@.<.806555@!k5n8n<l?g@g5!`G_J\\OWSUTNVKUES@O>M<G<.`."},
    {0x902B,L"Dice 5","BBC@B=@<==<@=B@C!`A`?^=[=Z?ZA[C^C!2+-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*5*!i1k3k5kgjjgk5k3j1g152351!QQRNQLNKLLKNLQNR!C^C[AZ?Z=[=^?`A`!`^`[^Z[ZZ[Z^[`^`"},
    {0x902C,L"Puzzle","0]*a'g'k(n-t2u7u<r@lGsJuPuUs]l_h]cW_V^UZWWYU]V_Wc]h^l]sVuSvNuIsFl@r<u7u1s,n(g'a*]0V*R'L'G)@1>5@:E=G?GBFECG@G=E9@7>4>0@*F(I'N(S!XgRnOoLnDg@f;g8m6n3o0n.k.g0e5a7\\5X.Q.L5E:K?NENKJNEN>K9E5L.N.Q.Y6]7a5f/h.k.m/n1o5m8g<f@gDnLoPgXcR]OWORSOXO_Rd"},
    {0x902D,L"Sword",":+.*++*.*9+;RbOfOjSj]afkdmeqgrjqqjrfodkfa]jSjOfObR!71]WW]1711"},
    {0x902E,L"Ghost","EJGHGFEDBD@F@HBJ![I\\G[EYDWEVGWIYJ!I'C):.370<.G.s0u3u<lCsFsNlUsWtZs`liulunrnGnAl<g2^+T'!W/_4d:f>hGhjce`d^eWlQeNdLeEl?e<d:e5j5G5B8:>4E/N."},
    {0x902F,L"Rocket","dPmFr<u.u)s'g(\\,S2I<@;:<7=4?2C.N/P1RBRKZKkKlMnRmYk_fb_bY`S!R[ZW[]ZbXdRg!EBAK6K8E:C@A!GMP>W7[4d0o.l9hB`K[OOU!/^,d)l)q*s.s8q>nAjCfCaA^>[;Z6Y2[!0l3d6a9`<b<e:h"},
    {0x9030,L"Flame","BT>S<P<M;L8K6L4P2T2Y3c6h<oDtNvXt]qdlickYjShNcG[?W:S3Q-P+M+I.E3C8B?GJGNFR!9W>ZDZHYLTNPNKI@I<J9M4P;SA^KaOdUd]ad\\jYlRnJnCl=g:a9]"},
    {0x9031,L"Zap","1YKYDpFtJuMtpOrLrIpFlDRDY,W(S'P(,N*R+U.X!1RP2KCKFMIQJkKLkRZQWOTKR"},
    {0x9032,L"Heart","N0I-C+:+6,/0*6'='B)J-RLqNrQqoRtJvBu=r6m0g,b+Z+T-!eSNj1L.D/<35;1@1D2N8P7U4Y2^1d2i5m9oBnFmJ"},
    {0x9033,L"Coffee","6495<3<*:'7'6)51!E4H4J3J*H'F'D)D1!S4W4X3Y*W'T'R)R1!d`j_o\\sWuRvNtHqCm?g=d<1<.>+@*C+c-i1n3p9r<rRrXq[o`kbg!]C]b[fYiTk<k8k4g2d1`1C!dCiEmIoLoPmTkWhYdY"},
    {0x9034,L"Pizza","[M\\K[HYGWHVKWMYN!'^)`qutuvs`)]'T*K.D28=-L*T'\\!@VGLPCV@^<mm<^!\\5M>BG:R5\\.Z3O8HB<O3Z.!NZNXLVIVHXHZI\\L\\!`^`[^Z[ZZ[Z^[`^`"},
    {0x9035,L"Plane","fh`Ll@p:s3r/q+n*j*c,\\1Q<4616.8,>-C?O:V1V/W+[+^,_6f>qArFmGkGbM^Xn[p_qcofl!3=RCTBb4g1l1k5h:ZHYJ`j]jQWOVLVA^@`@i;b3\\<\\>\\FPGNEK2?"},
    {0x9036,L"Car","odsbu^uPtLoH^DW<S:N929.=(I'N'](`+c2d4g8j<k@jDgFdVdXg[i^kbkghjd!.\\.L3A5@P@RA[JlNoQo]j]gXdV`V[WXZV]F]CX@V<V7W4Z2]!9_;]>]@_@b>d;d9b!]__]b]d_dbbd_d]b"},
    {0x9037,L"Bike","R7U;X<[<_9`6`3]/Z.W.S1R4!Y5Y5Y5!QSHKQEVLXNaNdKaH[GU>R=P=AH@JAMKWKcNeQdRbRU!'e)j-n4r9r?pClFeG_EZAV:R4R/T*X'_!._0\\4Y7Y:Y=[?_@b?e=i:k7k4k1i.e.b!VeXj]pcrirnpsjueu_sZnThRbR]TXZV_!]__\\bYfYiYm\\n_obnemhikfkbk`i]e\\b"},
    {0x9038,L"Map Pin","@IBNERKUPUUSYP\\J\\E[@W<Q9L9G;C>@D!GFHCJAP@RAUCVHUKRMMNJMHK!nGl<g2_+Z)N'C)>+9/370<.G/M1T7`@jGrKuNvRtYne`lTnM!gLcW\\aNoAa:W7R5L5G6>;7A1E/N.W/[1b7f>hG"},
    {0x9039,L"Tree Pine","6W-a-d.g0i4kKkKsNvQsRkjkniodn`fWhSgO_EaA`<Q,N*L,<<;A>E5O4S!_R]T]Wid4d?W?S;RGEFAB@N3Z@WAVEaR"},
    {0x903A,L"Mountain","=-'n(q*rrrtqunc6`5^6OEC,@*!@7KLMNQM_?nk/k"},
    {0x903B,L"Sun","M4Q4R1Q)N'L(K*K3!;==;<7622215279=!_;c=e<k6j2h1e2_9!4O4L1K)K'N(Q*R3Q!=T@YE^N`T_Y\\^W`N_H\\CW?N<H=C@?E<N!EIIELCPCTEXIYLYPXTTXPYLYIXETCPCL!uOuMrKjKhNiQkRsQ!2i3k7j=d<`:_7`2f!jjkhjed_``_c`efk!NvQuRrQjNhLiKkKs"},
    {0x903C,L"Moon","O*H+B-</73/<-A+G*N+T-Z/`3e<mApGqNrTqZp`meim`p[qUrNpKnKgPcQ]QVPQLMFK@K9M6Q/Q,!G2E8DAGILQSV\\XeWjUg]adXiSkIk@g;d5]2S2I5@;8@5"},
    {0x903D,L"A Arrow Down","H_K`M_N[=;<9997;'['^*`,_2UCU!:D@N5N!c`f_uQvNuLqKgUg<f:d9a:`<`UWKTKRNSQ"},
    {0x903E,L"A Arrow Up","qNuMuIf:d9a:SHRKSMWN`D`]a_d`f_g]gD!H_K`M_N[=;<9997;'['^*`,_2UCU!:D@N5N"},
    {0x903F,L"A Large Small","L_N`Q_Q[A;?9=9;;+[+^.`0_5UGU!9N>DCN!l^o`r^rPqKnGjEfDaE\\HZLYPZ^[`__`]`YkY!`NdKhKjMkR`R"},
    {0x9040,L"Accessibility","V3Y7\\8^8b5c2c0`,^+[+W.V0!]2]1]1!JHCG=H9J9N<PANFNMRQXR]QcTeWdX`Y[WTcRahbjfjghkOiKgKSNPKVBW@V>@2=32?3B6C@9OA!.\\/c2h5l:p?qErJqNnNlLjBk=j:g6a5\\6W4T2T0U"},
    {0x9041,L"Activity","C4UsWuZu]sfSiRsQuOuMrKiKeLbN_RYhG*F(C'A(?*6I4K)K'M(Q*R4Q8P;N=J"},
    {0x9042,L"Air Vent","0K.H.5.301l1n3o4oHlKcK`NcQnQsNuIu2r-m+1*.+*.'3'G(K+O/Q9R<O<M:K!fBg?d<9<6=5@6B9CdC!7[5^5b7e9h<j@kCjFhIeJaJNILFKDMDaBc?d<b<`>[=Y9X!dgclan\\nYkYiYNXLTKRNRiSoVrZt_ucthqjnkjicgae_c`bb"},
    {0x9043,L"Airplay","1].[.Y.5/221k1m2o4oZl]f]d`ecgdmcqbt^vYv5t/p,k*1*,,(/'3'[(_,b1d5d7c8`7^5]!:l9p<r`rbqdoclQWNVLW!YkCkN^"},
    {0x9044,L"Alarm Clock","'9)<-;708.7+5*3+(6!f+d-e0p;r<u;v9u6j+!S[U\\X[XXRPQBO@M@KCKS!/W0]5f.m.p0r4q:kCpIqTqZpbkjrlrnpmlgfl]nWnRlGjBg=_6Z4T2I2C4:93A0G.R!6I;AA<E:N8W:[<bAfIhRf[d__eWjNkEjAh;b6[5R"},
    {0x9045,L"Alarm Clock Check","'9)<-;708.7+5*3+(6!f+d-e0p;r<u;v9u6j+!/X0]5f.m.p0r4q:kCpIqTqZpbkjrlrnpmlgfl]nWnRlGjBg=_6Z4T2I2C4:93A0G.R!8E;AA<J9S9[<bAdEgMgVd__e[hSkJkAh;b8_5V5M!K\\M[[M\\K[HYGWHKTEOAO@RATH["},
    {0x9046,L"Alarm Clock Minus","'9)<-;708.7+5*3+(6!f+d-e0p;r<u;v9u6j+!/X0]5f.m.p0r4q:kCpIqTqZpbkjrlrnpmlgfl]nWnRlGjBg=_6Z4T2I2C4:93A0G.R!8E;AA<J9S9[<bAdEgMgVd__e[hSkJkAh;b8_5V5M![T\\QYNCNAO@RATCUYU"},
    {0x9047,L"Alarm Clock Off","g*d-e0p;r<u;v9u6j+!':)<+<167<2B.M.U/Y1a5f.m/q3r:k?oGqKrSr^ndipurvuuvrup-(*'')'+-1'7!_dZhUkKkBi;c6[5Q6H<A!nPmIkCg=b9]5S2L2I2G3F6H8J9R9W:^>bBeFgKhPgWiYlZnX"},
    {0x9048,L"Alarm Clock Plus","'9)<-;708.7+5*3+(6!f+d-e0p;r<u;v9u6j+!/X0]5f.m.p0r4q:kCpIqTqZpbkjrlrnpmlgfl]nWnRlGjBg=_6Z4T2I2C4:93A0G.R!8E;AA<J9S9[<bAdEgMgVd__e[hSkJkAh;b8_5V5M!M`O`Q^RUZU\\RZORNQFNDKFKNBO@RBUKUK]"},
    {0x9049,L"Alarm Smoke",".**,'/'<)?,B/C2C6N8P;QcQePgMjCnCrAt>u;u/s,p+!aJ`K<K;J9CcC!o1o9n;l<2</<.9.1!=jAeC`C\\@Y=[<`7h5n6q8r;q!OkTcU`U\\RYO[N`IhGnHqJrMq!akfcg`g\\dYa[``[hYnZq\\r_q"},
    {0x904A,L"Album","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!HLINLNUE_NcMdKd1h1j2k5kgjjgk5k3j1g153251G1!]CX=U<S=NCN1]1"},
    {0x904B,L"Align Center","-6*9+;.<o<q;r9q6o5!:L9O<R`RcQdNcL`K<K!3a2e5gggjfkdjag`5`"},
    {0x904C,L"Align Center Horizontal","J0H+C'8'3(0,./.A1C4A526/8.@.B.D1DAFCHCJ@!Y;\\8e9g;h@iBkCnAn<n8k4g2[2V4T7R:R@SBUCXBY@!uQuMrK*K(L'N(Q*RrR!gbdd[dYbY]XZTZR[R`SdVhYjekjhmfnbn]mZkYiZ!CmBn@o8o6n5k4[3Z/Z.]/n2s5u9vCuFsIqJkJ]IZFZD["},
    {0x904D,L"Align Center Vertical","0C.@.9.625A4C3B/@../)2'5'9'C)F,I1J@JBICFAD!mJrHuCv8t3q0m.[.Y1[4k5m6o8o@nBlD[DZFZH]J!LuOuRrR*Q(N'L(K*Kr!:g8d9[;Y@YBXCTAR<R8S4V2Y2e4j7m:n@nBmCkBi!bYd\\debg]hZiYk[n`ndnhkjgk[hVfTbR]RZSYUZX"},
    {0x904E,L"Align End Horizontal","7'4(1*.0.^0c5f8gAgGdIbJ^J0H+D(@'!@.C/D2D]C_@`8`6_5\\517.!Z@VCSFRHS`UdYg]gggldn_nGkCgA!dGfHhJg^d`[`Y]YI\\G!(p's*vrvuuvrupro*o"},
    {0x904F,L"Align End Vertical","1.-/*1(4'7'C*G-J1J^JcHfDg@g5d2a/].!\\5`6`9`A]D2D/C.@.8.615!u(q'o*orpurvuuvrv*!HRFSCV@Z@fAiDlIn]nandkgfg]fYdU^R!]Y`Z`]`d_gKhIgGfG\\IY"},
    {0x9050,L"Align Horizontal Distribute Center","?(<':(9*925224/8.<.b0f2h5j9k9s<v?s@kCjGhJdJ`J:I7F4C2@2@*!A9C:D<DaCc@d8d6c5`5<6988!a'_'])]9Y9V<S?RCS\\T`Wb]d]r^u`vcudrddgckan]nYnAm>j;g9d9d*!d@f@hCgZd][]Y[YYYB\\@"},
    {0x9051,L"Align Horizontal Distribute End","624315.;.b1g5j@kDjDsFuHuJrJ)H'E(D*D2@2!@8C:D<DaCc@d8d6c5`5<6988!Z9V<S>RARYS\\VaYcddhchsjulunrn*m(k'h)h:d9!d@f@hCgZd][]Y[YYYB\\@"},
    {0x9052,L"Align Horizontal Distribute Start","/u3u4s5j@kDjIfJ`J<J8G4C292524)1'/(.*.r!5<6998@8C;D`CbAd8d5b!SuWuXsYcddhcm_nYnCm>j;f9]9Y:Y*X(U'S(R*Rr!YCZ@]@d@gAhYg[f\\\\]Y["},
    {0x9053,L"Align Horizontal Justify Center",":2.2+4(7':'b)g-j1k:k@hBeCbC;B7>3!88;9<<<a;c9d1d.c.`.<09!LuOuRrR*Q(N'L(K*Kr!b9]<[>YAYYZ\\]a`cddncs`u[vCu@s<n9!l@nAoCoZl]b]`[`Y`Bc@"},
    {0x9054,L"Align Horizontal Justify End",":2.2+4(7':'b)g-j1k:k@hBeCbC;B7>3!88;9<<<a;c9d1d.c.`.<09!S9N<L>KAKYK\\NaRcUd`cd`g[gCg@d<`9!]@_@`C`Z]]T]R[RYRBU@!pusuvrv*u(r'p(o*or"},
    {0x9055,L"Align Horizontal Justify Start","'s)u+u.r.*-(*'(('*!>2;3855;5b8g<j@kIkLiOgQbQ:O6K2G2!H8J:K<KaJcHd?d=c<`<<=9?8!b9]<[>YAYYZ\\]a`cddncs`u[vCu@s<n9!l@nAoCoZl]b]`[`Y`Bc@"},
    {0x9056,L"Align Horizontal Space Around","4)1'/(.*.r/u1v4u5r!H9D<A>@A@YA\\DaGcKdUcZ`\\[\\C\\@Z<U9!R@UAVCUZR]I]G[GYGBJ@!m(j'h*hriukvmunrn*"},
    {0x9057,L"Align Horizontal Space Between","+u/u1s1j<k@jEfG`G<F8C4@252121).'+(***r!1<3958=8@;@`@b>d4d1b!^9Y<W>VAVYV\\Ya]cgdkclsmupurrr*q(o'l)k:g9!h@j@kCkZh]_]][\\Y]B`@"},
    {0x9058,L"Align Justify","p<r:r7o5.5+6*9+;.<!qQrMoK.K+L*N+Q.RoR!qfrco`.`+a*d+f.gog"},
    {0x9059,L"Align Left","-6*9+;.<o<q;r9q6o5!+L+O.RYR[Q\\N[LYK.K!+a+e.g`gcfddca``.`"},
    {0x905A,L"Align Right","-6*9+;.<o<q;r9q6o5!AL@OCRoRqQrNqLoKCK!:a9e<gogqfrdqao`<`"},
    {0x905B,L"Align Start Horizontal",")''*(-*.r.u-v*u(r'!Z5V8S;R>SUUYY\\d\\g\\lYnTn<k8g6!d<f=h?gSdV[UYRY>\\<!654719.>.m0r5u8vAuGsIpJmJ>H9D6@5!@<C=D@DlBn@o8o6m5k5?6=8<"},
    {0x905C,L"Align Start Vertical",">.;/8265586D8G<J@JmJrHuDv@u5s2o/k.!k5n6o9oAlD@D=C<@<8=6?5!(u+u.r.*-(*'(('*'r!>R9U7X5Z5f7i9l>nRnVnZk\\f\\]\\YYUSR!RYUZV]VdTg@h>g<f<\\>Y"},
    {0x905D,L"Align Vertical Distribute Center","(:'<)?9@9C<G?JCJ\\J`HbEd@r@u?v<u:r9d9c5a2]/Y.A.>0;29599*9!Z5\\7]9]@ZCDDAC@A@8B5!(^'`(c*d2d2g4k8n<nbnfmhjjgkdscv`s]k]jYhVdS`R:R7T4V2Y2]*]!bYd[d]ddbg<h:g9e8\\;Y"},
    {0x905E,L"Align Vertical Distribute End","A.<1959@:D)D'F(I*JrJuHuFsDcDd@c6a2^/Y.!Z5\\6]9]@[CDDAC@B@8A5!:R5U2Y2d2h*h(i'k)nrnulujshjhkdjYhVdS`R!aYcZd]ddbg<h:g9e8\\;Y"},
    {0x905F,L"Align Vertical Distribute Start","u4u0r.*.(/'1(4*5:59@:D>ICJYJ]JaGcCd9c5r5!Z5\\6]9]@[CDDAC@B@8A5!uXuTrR*R(S'U)X2Y2d2h7m<n`ndnhkjgk]jYrY!aYcZd]ddbg<h:g9e8\\;Y"},
    {0x9060,L"Align Vertical Justify Center","B'<*:,9/9;:>=A@CCCYC^Ba?c:d1b,`)\\'Y'!Y.[.]1]9[<D<A<@;@1A.!uQuMrK*K(L'N(Q*RrR!:Y7[4]2`2d2o5s8u<vbugsjokkj`h]dZ`Y!a`cadddlbo<o:n9l8c;`"},
    {0x9061,L"Align Vertical Justify End","B'<*:,9/9;:>=A@CCCYC^Ba?c:d1b,`)\\'Y'!Y.[.]1]9[<D<A<@;@1A.!:K7L4O2R2U2a4d8f<gbggejak]jRhNdL`K!aRcSdVd]b`<`:`9^8U;R!uuuqro*o(p'r(u*vrv"},
    {0x9062,L"Align Vertical Justify Start","s-u+u)r'*'(('*(-*.!A5>7<99>9I:M=O@QCRYR^PaNcId@b;`8\\6Y5!Z<\\=]@]H[JDKAJ@I@?A<!:Y7[4]2`2d2o5s8u<vbugsjokkj`h]dZ`Y!a`cadddlbo<o:n9l8c;`"},
    {0x9063,L"Align Vertical Space Around",").'1(4*5r5u4v1u/r.!A@>A<D9I9T:W=Z@\\C\\Y\\^[aXcSdJbF`B\\AY@!ZG\\H]K]R[UDVAU@T@JAG!(i'l*nrnumvkuirh*h"},
    {0x9064,L"Align Vertical Space Between","u0u-r***(+'.(0*1:19<:@>ECGYG]FaCc@d5c1r1!Z1\\3]5]=[@D@A@@>@4A2!:V5X2]2g2k*k(l'o)rrrupumsljkkgj]hYdV`V!a\\c^d`dhbk<k:k9i8`;]"},
    {0x9065,L"Ambulance","6E5G6I9J<J=O@RCOCJHJJGHDCDC?@<=?<D9D!Y6W4U1P.1.-/*1(5'9'`)e,g2g6l9n<nBmDjFgVgXj[m^nbngljgpgseucv`vTuQrNjKd@b>_=Y<!.`.9.625N5Q6R9R`F`C\\@Z<Y7[4]2`!YC^CePoTo`j`g\\bY]ZY\\!9b<`>`@c@f=h:g8d!]b``b`dcdfah^g\\d"},
    {0x9066,L"Ampersand","<I6N3S2Z3b6g9j?mFnPlYgfnhnjmji^bcZeRiQjOjLgK]KZLYNZQ^R]WY_OXELPGTBU=U9S5P1L/G.B/<3:79<9A!BF@<A7D5G5L7M8N<N?LB!?OK\\ScNfEhAg=e9_8[9V;R"},
    {0x9067,L"Ampersands",",J(P'V)\\,`0c5d<bA`FcJbJ^F[IVJRJNJLGKELDNCS@W;R6L<G?C@@?<<8753507-9+<*@!3F1@2>4<7<9>8A!0P6W;\\4]/Z.W.S!XJSPRVT\\W`\\c`dgbl`rcubu^q[tVuRvNuLrKpLoNnSlWfRaLgGjCk@j<g8b5_5[7X9V<V@!^F\\@]>`<b<d>dA![PaWf\\_]ZZYWYS"},
    {0x9068,L"Amphora","[-\\)Z'B'@*A-D.D2<294775<6@8C;F8J6O5U6[9dAo9o6p5r7udvgsgqeo\\oddg[gUfOdJaFfBg<f7c4_2Y2Y.!R.RATCZH^M`S`Z^aWjQoLoEj?a<Z<S=O?KBHHDJAJ.!@@>@<><<<:?8D8D?!_9`<`?\\@Y?Y8"},
    {0x9069,L"Anchor","@7A:D>GAKCKoCm>j5c2_0Z.R5R7Q8M6K*K(L'M(V)\\,b0h:p@sGuNvUu\\sbplhpbs\\uVvNuLrKgKeLdOfQoRmZj_gc_jZmRoRCW@[<\\5\\0Y,U)P'K'G)B.@2!G4H1J/P.R/U1V6U9R;M<J;H9"},
    {0x906A,L"Angry","HFJCH@><;?<BAE@GBJEJGHGG!b@`=]=SARETFVGWIZJ\\G[EaB!(V)\\,b5l:pAsGuNvVu\\sbphlpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,:)A'G'N!2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N.H!^YZVUSQRKRETAW=[<]>_@`HZNYTZ[`^``]"},
    {0x906B,L"Annoyed","IFJBH@@@=B=E?FGG!_F`B^@U@RBRETF]G!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!_[`X]V@V=W<Y=[@\\]\\"},
    {0x906C,L"Antenna","?)<'9)'M'O)Q+Q-P5@@@9N:P<R?PG@R@KNLPNRQPY@d@]N_QaQcPv*t'p(g9]9d*b'_'])U9K9R*Q(M'K)C999?,!MuOuRrR]QZNYLZK]Kr"},
    {0x906D,L"Anvil",".2*3'6';)A+D0H5J9J;O=Q@R@]=]8_5b3f2k3p6q9rdrhpkljfhbd__]\\]\\QcPgNoGt?u:u4t0q/o.@.</:2!VRV]G]GR!5C1A/>.8989D!@5n5o5n9l@gFaIYK@K!9g<e>d\\daedhdk9k"},
    {0x906E,L"Aperture","S'G'A);,5005,;)A'G'N(V*^0g5l;pAsJuUu\\sbpgllgpbs\\uUvNuGr?l5g0b,\\)!>H59>2C0L.!@Y0Y.N.H1?!ANHCUC[NUYHY!mCoNnTk]\\C!L<T._2c5i<!cgZmPo_Ugc!Cm9g3`Q`Hn"},
    {0x906F,L"App Window","1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!<5D5D<<<!5<.<.8.61555!J5l5o7o<J<!odnfkh/g.f.d.CoC"},
    {0x9070,L"App Window Mac",";B<@;=9<6=5@6B9C!IBJ@I=G<E=D@EBGC!XBY@X=U<S=R@SBUC!1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!l5n6o9odmgkh2h.f.d.9/625"},
    {0x9071,L"Apple","G.I2J6B28253/6*<'C'L(S,`3l7q;tBuNr[uatfqjlp`rYuLvFt?r;n6j4d2Z2Q6N-L)H'E'D*D,!M?P?Z:`8g:k=nAoFnKlWgcdh_n\\oSlNkJlAo>n8h3^/Q.F/A1=79>9D:"},
    {0x9072,L"Archive","-+*,'/'<'?)A.C.h/k1n5q9rdrhqkonknhnCsBu=u0t-q+o*!hChgfjdk9k6j5g5C!n1o<.<.1!XQXMUKGKELDNEQGRUR"},
    {0x9073,L"Archive Restore",",+),'/'<'?)A.C.h/k1n5q9rArCoAl8k5i5ChCgidk[lYoZq]rfrkonknhnCsBu=u0t-q+o*!o1o<.<.1!X\\[[\\XQLNKLL@X@ZC\\F[KVKoMrOrRoRV"},
    {0x9074,L"Archive X",",+),'/'<'?)A.C.h/k1n5q9rdrhqkonknhnCsBu=u0t-q+o*!hggjdk9k6j5g5ChC!o1o<.<.1![NZLVKNRFKCLBOIWB_CcFcN\\VcZcZ_SWZQ"},
    {0x9075,L"Armchair","k7i4g1b.<.8/5134262A-D+G*K+_-d2g2k3m5n7m8k8gdgdkemgnjmkkkgpcq`r]rHoDkA!88:6<5a5c6d8dAaB^F]I]N@N?I>F<B8A!1J4G6G7H9J9R;T=U_UaTcRdJdHgGiGkJk^i`g`4`1]"},
    {0x9076,L"Arrow Big Down","Y5B6@9@K5K2M3QMjQjjOjMiK\\K\\9[6!V<VOXQ_RNc=REQFOG<"},
    {0x9077,L"Arrow Big Down Dash","B2@4@6C8Y8[7\\5[3Y2!C@@B@K4K2M2OLjOjjQjMgK\\K\\CZ@!VNXQ_RNc=RCRFQGNGGVG"},
    {0x9078,L"Arrow Big Left","gYgBd@R@R5O2L32M3QMjOjQiR\\d\\f[!`VMVKXK_:NK=KEMF`G"},
    {0x9079,L"Arrow Big Left Dash","\\CZ@R@Q4O2M23L2OLjOjRgR\\Y\\\\Z!NVKXK_:NK=KCLFNGVGVV!jBg@eAdCdYe[g\\j[kY"},
    {0x907A,L"Arrow Big Right","5C6Z9\\K\\KgMjQjjOjLO2M2K4K@9@6A!<GOFQER=cNR_QXOV<V"},
    {0x907B,L"Arrow Big Right Dash","2Z4\\6\\8Y8C7A5@3A2C!@YB\\K\\KiMjOjjQjMQ3M2K5K@C@@B!NGQER=cNR_RYQWNVGVGG"},
    {0x907C,L"Arrow Big Up","CgZg\\d\\RgRjOjLO2L32M2O4Q@R@dAf!G`FMEK=KN:_KXKVMV`"},
    {0x907D,L"Arrow Big Up Dash","Y\\\\Z\\RiQjOjMQ3M23L2O5R@R@YB\\!GNEK=KN:_KYKWLVNVVGV!Zj\\g[eYdCdAe@gAjCk"},
    {0x907E,L"Arrow Down","NkQjjQkNiKeLR_R5Q3N2L3K5K_7L4K2N3QLj"},
    {0x907F,L"Arrow Down 0 1","^.Z0V5V8VAWEZH^JbJgHjDk@k7i3f0b.!b5d8d@bC`D^C\\@\\8^5!?/;.919c/Z+Z*]+_:m<n?mM_N]MZIZ@c@1!cS`RYRVTVWXX]Y]hYhWiVkXngnjljjihdhdU"},
    {0x9080,L"Arrow Down 1 0","c/`.Y.V0V3X4]5]DYDWEVHXJgJjHjFiDdDd1!?/;.919c/Z+Z*]+_:m<n?mM_N]MZIZ@c@1!]SYUVYVfWi[m_nbngljhkdkZhVeS`R!bYd\\ddbg`h]f\\d\\\\_Y"},
    {0x9081,L"Arrow Down A Z","hHkJnHn:m6j1g/b.]/Y2V6V:VHXJ[I\\G\\ChC!]8`5d5g8h<\\<!?/;.919c/Z+Z*]+_:m<n?mM_N]MZIZ@c@1!VkWmYnknmmnjlh`hnXnUmSkRYRWSVWXXdYVi"},
    {0x9082,L"Arrow Down From Line","4+2-2/51g1j0k.j+g*!Q:M9K<Kg:V6W5Y6[LqNrQqf[gYfWcVRgR<"},
    {0x9083,L"Arrow Down Left","9a<d`dccc_`]D]c?d<c:`9^:@X@<=9::9<"},
    {0x9084,L"Arrow Down Narrow Wide","[4\\0Y.K.H/G1H4K5Y5!fBg?d<K<H=G@HBKCdC!?/;.919c/Z+Z*]+_:m<n?mM_N]MZIZ@c@1!rOrMoKKKHLGNHQKRoR"},
    {0x9085,L"Arrow Down Right","acd`d<c:_9]<]X?:<9::9<:?X]<]9_:c<d"},
    {0x9086,L"Arrow Down To Dot","N`Q_jFkCi@eARUR*Q(N'L(K*KU7A4@2C3FL_!GpJtMuPuTrUpUmRiOhMhHkGn!NoNnNo"},
    {0x9087,L"Arrow Down To Line","Q-N*L+K.KX:H6H5K6MLcNdQcfMgKfHcHRX!3l2p5rgrjqkojlgk5k"},
    {0x9088,L"Arrow Down Up","`.^/O=N@OBSC]9]k^m`ncmdkd9mCqBr@q=c/!?/;.919c/Z+Z*]+_:m<n?mM_N]MZIZ@c@1"},
    {0x9089,L"Arrow Down Wide Narrow","q4r0o.K.H/G1H4K5o5!fBg?d<K<H=G@HBKCdC!?/;.919c/Z+Z*]+_:m<n?mM_N]MZIZ@c@1!\\O[LYKKKHLGNHQKRYR"},
    {0x908A,L"Arrow Down Z A","VFWIYJkJmInFlD`Dn4n1m/k.Y.W/V1X4d5!@1?/<.:/919c/Z+Z*]+_:m<n?mM_N]MZIZ@c!hlknnln^mZjUgSbR]SYVVZV^VlXn[m\\k\\ghg!]\\`YdYg\\h`\\`"},
    {0x908B,L"Arrow Left","Q7R5Q3N2L33L2N3QLjNkQiQe=RgRjQkNjLgK=K"},
    {0x908C,L"Arrow Left From Line","+M*N+QAfCgFfFc6R`RcQdNcL`K6KF:F6C5A6!q3m2k5kgljokqjrgr5"},
    {0x908D,L"Arrow Left Right",".</?=M@NBMCI9@k@m?n<m:k999C/B+@*=+/:!/^.a1dcdZmZp]r_qmcn`m^_O]NZQZSc]1]"},
    {0x908E,L"Arrow Left To Line","14.2+3*5*g+j.k0j1g!9N:QOfRgTfUcDRoRqQrNqLoKDKU:T6R5O6:L"},
    {0x908F,L"Arrow Right","jOjLQ3N2K4L7_K5K3L2N3Q5R_RLeKiNkQj"},
    {0x9090,L"Arrow Right From Line","+i-j/j1g1503.2+3*5!:L9O<RgRVcVeYg[fqQrNqL[6Y5V7V:gK<K"},
    {0x9091,L"Arrow Right Left","/:.=1@c@ZIZL]N_Mm?n<m:_+]*Z-Z/c919!CSBO?O/^.`/c?rBqCm9dkdnan_k]9]"},
    {0x9092,L"Arrow Right To Line","-K*N+Q.RXRHcHeKgMfcQdNcLM6K5H7H:XK!ljpjrgr5q3o2l3k5kg"},
    {0x9093,L"Arrow Up","eQgRjQkNjLQ3N2L33L2N4Q7QK=KgLjNkQjRgR="},
    {0x9094,L"Arrow Up 0 1","ICMBN?\?/<.:/+?+B/C999k;n=n@k@9!^.Z0V5V8VAWEZH^JbJgHjDk@k7i3f0b.!b5d8d@bC`D^C\\@\\8^5!aRYRVTVWXX]Y]hYhWiVkXngnjljjihdhdU"},
    {0x9095,L"Arrow Up 1 0","ICMBN?\?/<.:/+?+B/C999k;n=n@k@9!c/`.Y.V0V3X4]5]DYDWEVHXJgJjHjFiDdDd1!]SYUVYVfWi[m_nbngljhkdkZhVeS`R!bYd\\ddbg`h]f\\d\\\\_Y"},
    {0x9096,L"Arrow Up A Z","ICMBN?\?/<.:/+?+B/C999k;n=n@k@9!hGiIkJnHn:m6j1g/b.]/Y2V6V:VHXJ[I\\G\\ChC!]8`5d5g8h<\\<!VkWmYnknmmnjlh`hnXnUmSkRYRWSVWXXdYVi"},
    {0x9097,L"Arrow Up Down","ICMBN?\?/<.:/+?+B/C999k;n=n@k@9!c/_.]1]cSZQZN]O_^m`ncmq_r]qZmZdcd1"},
    {0x9098,L"Arrow Up From Dot","eFgGjFkCjAQ(N'L(3A2C4F7FK2K]L_N`Q_R]R2!GpJtMuPuTrUpUmRiOhMhHkGn!NoNnNo"},
    {0x9099,L"Arrow Up From Line","O+L+6A5C6F:FK6K`LcNdQcR`R6cFfFgCfA!jqjmgk5k3l2o3q5rgr"},
    {0x909A,L"Arrow Up Left","`@c?d<c:`9<9::9<9`:c=c@`@D^c`dccd`c^D@"},
    {0x909B,L"Arrow Up Narrow Wide","ICMBN?\?/<.:/+?+B/C999k;n=n@k@9![Q\\MYKKKHLGNHQKRYR!g^g[dYKYHZG]H_K`d`!rlrjohKhHiGkHmKnon"},
    {0x909C,L"Arrow Up Right","]`^c`dccd`d<c:`9<9::9=<@X@:^9`:c<d?c]D"},
    {0x909D,L"Arrow Up To Line","i1j/j-g*5*3+2.3051!N9L:6O5R6T:UKDKoLqNrQqRoRDcUfTgRfOQ:"},
    {0x909E,L"Arrow Up Wide Narrow","ICMBN?\?/<.:/+?+B/C999k;n=n@k@9!qQrMoKKKHLGNHQKRoR!g^g[dYKYHZG]H_K`d`!\\l[iYhKhHiGkHmKnYn"},
    {0x909F,L"Arrow Up Z A","ICMBN?\?/<.:/+?+B/C999k;n=n@k@9!VFWIYJkJmInFlD`Dn4n1m/k.Y.W/V1X4d5!imlnnln^mZjUgSbR]SYVVZV^VlXn[m\\k\\ghghk!]\\`YdYg\\h`\\`"},
    {0x90A0,L"Arrows Up From Line","F<I;J7?+<*:+.7/;1<4;969`;c=c@`@6!j<m;n7c+`*^+R7R:U<X;]6]`_cacd`d6!npnmkk1k/l.o/q1rkr"},
    {0x90A1,L"Asterisk","`\\d[dWUNdEdCcA_ARHR9Q6N5L6K9KH=A;@9B8D:FHN9W8Y9\\=\\KTKdLfNgQfRdRT"},
    {0x90A2,L"At Sign","=Q>U@YE]H_N`R`W]\\Z_]b_j`o^tYvRuHtBo8k3b,W(Q'F(@*6/23+<)B'M'T*_1h5m?rEtPvVuaqgmgich^kTnKoBl9g6d0\\.S.I1@4;:4C0L.V._2f8l@mDnIoRnTlWiYfYdXaV`R`@_=]<Z=Y@T=N<K=E?@C>H=K!CLEIIELCPCTEXIYLYPXTTXPYLYIXETCP"},
    {0x90A3,L"Atom","GOJTMUOUTRUPUMRIPGMGIJGM!NNNNNN!pkrfr`oVjNoGr;r7q3n.j,f+`+V.N2A,7+2,./,3+6+<.G2N,[+e,k/o3q6r<rGoNj[perkpon!fH^>T6]2a1e1i3k8k;j?!6T?^Hf?j;k8k3i1e1a2]!ek]jTf^^fTj]keii!NbCY:NCCN:YCbNYY!2?182552;1?2H6?>6H"},
    {0x90A4,L"Audio Lines","(T+U.R-F*D(E'G'R!7c:c<`<9;69566595`!T\\X[YYY@X=U<S=R@RY!afeggdg5f3d2a3`5`d!qUuTvRuFrDpEoGoR!FrHrJoJ.I+G*E+D.Do"},
    {0x90A5,L"Audio Waveform",",U0T3P5K5;79;9<:<<=m>qAtEuIuNsPpQmR2S.U.W.Y1Y`[e]hbkekiilgnboPpNuMvJtHrGmIjKhPgbddac```/^,[(X'T'N*L,K0KkJmFoDmClC;B7>3925224/7.<.L,N)O'Q(T"},
    {0x90A6,L"Award","6D9L>S9p:t=u@uNk\\u_ubtcrdp^SaPeIg@e7a0[*S'N'E)>-936<!DWNYSXXW\\mReNdKe@m!<=>7@4E0K.Q.W0\\4^7`=`C^IZNWPQRKREPBN>I<C"},
    {0x90A7,L"Axe","USV^X`^_c]jXnUsMuHuCuAr@i@T+R*O+A:@=FC)a'e'j)o-q0r4r9o!QN4k0l.j-g.dKH!\\QH<R3eFgGnGkNfS`W\\Y"},
    {0x90A8,L"Axis 3D",".l1nknmmnkmikh9hMTNRLOHO5c514/1.//.1"},
    {0x90A9,L"Baby",",F'K'Q)T,W/_2d6h>nIqNrYpckjdm`qWtSuOtJqFl;i7e7d;hAkJnMnPkSiXe`_fWjSkJkAh:c5\\1S.P.M1J3D7<>6E3N1R2V4W7V;T<R<P:N9L:K=MAPCUCYA\\>^9^4\\0V,Q+H+?.:128/=!FQGNFLCKAL@NAQCR![Q\\N[LYKWLVNWQYR!G`LbRaW`Y\\VYN[FYD[D^"},
    {0x90AA,L"Backpack","\\1[,V(R'G'D)A,@0@5<6784:1>/A.G.k/p3t9vdvitmqnknDl>j;c6\\5!G0J.S.U0V5G5!5C9?><\\<`=d?gChGhkgmdo`o`[_X\\UWRGRDS@T=Y<o8o6n5k5G!CgYgYoCo!C\\EZFYVYY[Y`C`!_I`F]D@D=E<G=I@J]J"},
    {0x90AB,L"Badge","-A*E(I'N'R)W-\\.a/e2j6m;oAoEsIuPuVt\\oaoemjjmgobo\\sXuTuLtFoAo;m7j2g0b.\\-W)R'N'I(E*A-9.32.9!4D5;86<4D4G0L.O.S/Z4_4c6g:h>hCmHoMnShZh_gcbg_hZhTmOoInCh>h9g5b4_4Z/T.O/I"},
    {0x90AC,L"Badge Alert","KOMQOQRNR@Q=N<L=K@!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G!Q_R]QZNYLZK]L_N`"},
    {0x90AD,L"Badge Cent","]EX?R=Q:N9L:K=G>BA>G<N>VC\\G^K`KaMcQcR`X]]W]TZRTWRYRDVFYJ[J^H!KYETCNEHGFKD!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90AE,L"Badge Check","IXMX[I\\G[EYDWEKQEKAL@O!-A(H'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5;86<4D4G0L.O.S/Z4_4c6g:h>hCmHoMnShZh_gcbg_hZhTmOoInCh>h9g5b4_4Z/T.O/I"},
    {0x90AF,L"Badge Dollar Sign","G<B>?@=E=I>MAPEQKRKY?Z<]?`K`KeNgQeR`W`[^^[`W_R\\NXKRKRC^C`@^=R<Q7N5K7K<!RRWRYSYUYWVYRY!KKEJDICGDEFCKC!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90B0,L"Badge Euro","OQRNOKDKFFLCRDXH[G\\E[BV>Q=J=D@?E=K:L9N:Q=R?WB[H_L`Q`V^Z\\\\Y\\VYTRYMYJYFVDR!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90B1,L"Badge Help","HBL@O@RAUEUHTKKPKSLUOUVQZM[K\\G[AX=S:L9F;B@AEBFEG!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G!QcR`Q^N]L^K`LcNd"},
    {0x90B2,L"Badge Indian Rupee","_B`?]<@<==<@=B@CECIELGNK?K=M=Q@RNRLUIXEY>Z=Z<]=^?`QcTcUaU^R]N\\SWUR^Q`N^KUKQC]C!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90B3,L"Badge Info","PCQAQ?P=M=K?KAMC!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G!QLMKKNK]L_N`Q_R]RN"},
    {0x90B4,L"Badge Japanese Yen","\\@[=X=NFE=B=@?ABJKBK@M@OCRKRKYBZ@[@^C`K`KeMgOgQeR`Y`\\^\\[ZZRYRRYR\\O\\MZKSK[B!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90B5,L"Badge Minus","^Q`O`M]K@K=L<N=Q@R!-A(H'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5;86<4D4G0L.O.S/Z4_4c6g:h>hCmHoMnShZh_gcbg_hZhTmOoInCh>h9g5b4_4Z/T.O/I"},
    {0x90B6,L"Badge Percent","FFGCFAC@AA@CAFCG!@YB\\F[[F\\C[AY@WAAW!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G![[\\Y[WYVWWVYW[Y\\"},
    {0x90B7,L"Badge Plus","K^N`Q^RR^Q`N^KRKQ?N<K?KK?K<N?QKR!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90B8,L"Badge Pound Sterling","KCM@Q@TBWH[H\\F\\C[?V:P9L:H<DADK?K=M=O?QDRDY?Z=[=^@`Z`\\]ZZJYJROQRNOKJK!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90B9,L"Badge Russian Ruble","-A(H'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5;86<4D4G0L.O.S/Z4_4c6g:h>hCmHoMnShZh_gcbg_hZhTmOoInCh>h9g5b4_4Z/T.O/I!BK@M@OBQGRGYBZ@[@^B`G`HaIcLcNaN`W`Y]WZNYNRWQ\\O_J`E]@Y=I=G@GK!NCWDYEYGXIVKNK"},
    {0x90BA,L"Badge Swiss Franc","XQXMWKNKNCZC\\A[=Y<I=G@GYBZ@[@^B`G`HcKdMcN`S`U^U[SZNYNRUR!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90BB,L"Badge X","@XA[E\\NSX\\[[\\XSN\\E[AX@NIE@AA@EIN!-A(I'P)V-\\.b0g3j7m;oAoEsJuNvTuXs\\ocnikmeoao\\sWuRvNuIsEoAn9k4e/a.\\-W)R'N'I(E*A-;.5022/7.;!4D5:86<4D4G0L.R.U0Y4`4d6h;iDmHoNmThZh`fdahYiTmNoHmCh<h8f5a4Y/T.O.K0G"},
    {0x90BC,L"Baggage Claim","c0b,^(['S'P(L,K0K5B5>8<<<R=T?WCYkYnXpVrRr:p8m6d5!DRC<K<KR!]<]RRRR<!R1T.Z.]0]5R5!k<kRdRd<!7`5_5\\492603,2)2'3'6)8-9.</`0c3f:g9k9n;r>tDvGuJsLqNmMgZgYm\\r_tbuguksnonkngsgvduar`!@iCgEhGjGmDoAn@l!`icgfhhjgmdobn`l"},
    {0x90BD,L"Ban","ikpbs\\uVvNuGsAp;l5b,\\)V(N'G'@):,22,:)@(G'N'U)\\,b0h:p@sGuNvUu\\sbp!:5C0N.Z0c5j>nHoNnTmZgc!cgZmNoCm9g2_.T.N.H0C5:"},
    {0x90BE,L"Banana",":^-b)d(g'k(o*r,s1u>vFuNrToZj^dc[i^lbnepmrnumvkufr^mXeUgGf?a2Z*V(Q'M(K+J2M?MDKKDJ>J5M/P.S2U;Q?QCPHRDW?[!.i>dD`I\\NUT\\\\ZYaUfPiKlEn;o3n/m.l!QOTDS>Q1Q/R.T.Y2_=`G_TWU"},
    {0x90BF,L"Bandage","IIJGIEGDEEDGEIGJ!YHYFWDTDRFRHTJWJ!15-6*8(;'>'^(b,f1gkgpftbv]v@t;q7k5!g<l<o?o]n_l`g`!``<`<<`<!1`._.].?0<5<5`!JWJTHRFRDTDWFYHY!YWYTWRTRRTRWTYWY"},
    {0x90C0,L"Barcode","+j/j1g1503.2+3*5*g!=jAjCgC5B3@2=3<5<g!LjOjRgR5Q3N2L3K5Kg!_jajdgd5c3`2^3]5]g!mjpjrgr5q3o2l3k5kg"},
    {0x90C1,L"Baseline","a^c`e`g^g[Q0O.M.K06[5^8`;_BR[R!WKEKN9!mmnjkh1h/i.k/m1nkn"},
    {0x90C2,L"Bath","<<=?A?I7J4G2C4<-9+6+2,//.2.K)K'N)Q.R.b0g5j9k9p;r=r?p@k]k]o^q`rcqdodkiimen`nRrRuQvNuLrK5K536182?9!h`gcdd7d5a5RhR"},
    {0x90C3,L"Battery","19-:*<(>'B'[(^+a.c1d]dbbe`g\\gYgCf>c;`9]9!\\@`A`D`Y`[_\\2]/\\.[.D.A/@!oSrUuSvKsHqHoI"},
    {0x90C4,L"Battery Charging","09*<(>'A'[(_,b0c5d8a7^5]0].Z.C0@:?<<:9!=O=P@RHR@`BcDcFbROQLPKFKM>N;L9J9H:=L!^@`A`D`Z]]U]S^R`Tc]dacd`g\\gCf?d<`9Y9W:V<W?Y@!pTrUuSvKsHqHoIoR"},
    {0x90C5,L"Battery Full","6T9U<S<K:H7H6I5R!19-:*<(>'B'[(^+a.c1d]dbbe`g\\gYgCf>c;`9]9!]@`A`D`Y`[_\\2]/\\.[.D.A/@!ETHUJSJKHHFHDIDR!TUXTYRXIUGSHRKRS!qUuTvRuIrGpHoKoS"},
    {0x90C6,L"Battery Low","6S9U<S<K:H7H6I!19-:*<(>'B'[(^+a.c1d]dbbe`g\\gYgCf>c;`9]9!]@`A`D`Y`[_\\2]/\\.[.D.A/@!pTrUuSvKsHqHoIoR"},
    {0x90C7,L"Battery Medium","6T9U<S<K:H7H6I5R!19-:*<(>'B'[(^+a.c1d]dbbe`g\\gYgCf>c;`9]9!]@`A`D`Y`[_\\2]/\\.[.D.A/@!ETHUJSJKHHFHDIDR!pTrUuSvKsHqHoIoR"},
    {0x90C8,L"Battery Warning","ETHUJRJ<I:G9E:D<DR!09*<(>'A'[)`-c1d:c<`;^9]1].Z.D.A0@:?<=<;99!^@`A`D`Z]]U]S^R`Tc]dacd`g\\gCf>b:^9U9R;R=T?!qUuTvRuIrGpHoKoS!JaJ_H]F]D_DaFcHc"},
    {0x90C9,L"Beaker","j1l/l-i*3*1+0.10515h7l9p<q@r]rbqengkggg1!`1`R<R<1!`h_j\\k>k<h<Y`Y"},
    {0x90CA,L"Bean","F5B@>C5F/J*P'X'_(c+k.n4s<uIuRr[nbiibn[rRuIv@t7s4n.g)_'['T(M-!5N<SCUITOQTKUCS<Q8N5Q2V/_.d/k5n:o@nHlPhXd^^dXhPlHn=o7m3i.b.\\0S4O!K;N@NEMHKLGNCN?M;KAIEGHB"},
    {0x90CB,L"Bean Off","J;OAS@T<Q8N5R1W/\\.a.h2m8o@nJiViYl[nZtOuFv@s5q2m-g)c(['T(K.G3F7!4F/J*P(T'['`)g+k1q7t;u@vIuWp^lchpurvuuvrup-()''*(->C!5N;SBUHUMR_cWiLm@o7m3i/d.\\0S!HMAN>M;KCH"},
    {0x90CC,L"Bed","(m+n-l.dodolqnsnvkvGtBq>k<.<-0+.).'1'k!.C5C5].]!<CmDnEoGo]<]"},
    {0x90CD,L"Bed Double","n9n5l2i/e.9.5/2003.6.D)H'M'k(m*n-m.k.gogokpmrnumvkuMsHnD!5785K5KD5D!R5f5h8hDRD!.M/K2JlKoNo`.`"},
    {0x90CE,L"Bed Single","k9j5h2e/b.<.9/6033262D-H+M*k+m.n0m1k1gkgkklmonqmrkrMpHkD!88:6<5a5c6d8dD8D!1M3K5JiKkNk`1`"},
    {0x90CF,L"Beef","DDEHHKMNRNVLZI\\D\\@[<X8S6N5J7F:D?!JAM=Q<U?VCSFOGKD!L'E)?-<0862G0J*Q'V'Z(^0n4s9uAuLsVp_kkbo]qVrOqHf2a-[)T'!4gEeNbX]cTgOjIkPjXe_\\eSjJm<o:n7l!V.[1_4c;dDcI`N\\RTWG]:`4`0_.\\.W7L>9A4E1J.P."},
    {0x90D0,L"Beer","dBi=k7j3h/b+]+U,O(J'F(@,8+5+1,./+3+9-?2B2k2o5s8u<vYv]uarcmddhcm`q[rVqQnLiHdG!WB]C\\m[nYo:n9m8k8C@AJC!T;L<@;6<2:16235271>3A3H.K.M.T3W3_1b2d5d9`<^<!fNjRkWi[d]dN!AfEgGdGNFLCKAL@N@d!QgSgUdUNTLRKOLNNNd"},
    {0x90D1,L"Beer Off","E1I.L.T3W3^1c3d6d8a<^<W;S;O=O?RBVA]C]L^O`PcNeNhPkTk[n]p\\rUqRpNnKjIdGdBh?k9j3h/d,`+]+U,O(J'D)@,?.@1B2!,1*7+;.?2B2k2o5s8u<v[u_tbqcmdhpurvuuvrup-(*'(('*(-!9C=BNSNdOfSgUeUZ]b]l[nYo<o9m8k!8<5<2:16!BgEgGdFVCTAU@X@d"},
    {0x90D2,L"Bell","6<4M1V*`+b,codqbrar_mYjRhGg<e7a0[*W)R'J'E)>-9377!5]9U:O<==9@4E0H/N.U/Z2^7_9bOcUg]!FqKuPuVrWpXnVlTkPnNoLnJlHkEn"},
    {0x90D3,L"Bell Dot","VBWG[KaNfNkLoIrCr>p9m5g2b2]3Y7V=!\\>]<`9e8h9j<kAjDhFbG`F]D!7Y:O<=>7B2H/N.U/X-X+W)Q'I'B*>-936;5G3R/Y+_+a+b.dodqbr`lWjUgVfXfZg]5]!FrLuQuVrXnVlTkPnNoLnJlHkEn"},
    {0x90D4,L"Bell Electric","f8hEjGlFnCm8j0f.d/c2!'I+R.V3[0]/`.k/n0r5u9vRuUsWqYk`iffkgofsdu`u[sVoSiReTbX`\\aaYdW_T[YV^N`D_>\\5Y1R+M)D'>'5+1.+5):'C!183581?.G.N1Q3V8Y?YGVNQTNVGY?Y8V3Q1N.G.?!g[jYlYo[o^l`j`g^!P`RbRdRlPo9o7n5l5c7`!GEGBE@B@@B@EBFEF"},
    {0x90D5,L"Bell Minus","pCrAr?o<Y<W=V@WBYC!7Y;O<==9@4E0H/N.U/]4`4b1_.W)N'F(>-93776<5G3R/Y+_+a+b.dodqbr`r_lWhLfKcLbOdWg]5]!FrLuQuVrXnVlTkPnNoLnJlHkEn"},
    {0x90D6,L"Bell Off","J.Q.U/Y1]6`;aJcSeUhUiQhHg=e7c2_-Z*Q'K'F(@,?.@0C1!6;4M1V.[+_*`+b.d_dpurvuuvrup-(*'(('*(-!7Y;O<AX]5]!FrLuQuVrXnVlTkPnNoLnJlHkEn"},
    {0x90D7,L"Bell Plus","qBr?p=g<g4d2a4`<X=V@XC`CaLdNgLgCoC!7Y;O<==9@4E0K.Q.X0[.[,Z*R'J'E)>-936;5G3R/Y+_+a+b.dodpcraq_iUgUeWfZg]5]!FrLuQuVrXnVlTkPnNoLnJlHkEn"},
    {0x90D8,L"Bell Ring","u:s2o*m'i'h+m4oAqCtCuA!,-)5'='A*C-A/65+4(2'0'!4M1V.[+_+a,codqbrar_mYjRhGg;d3^-W(N'I'B*;0936;!7Y;O<==9@4E0H/N.U/Z2^7_9bOcUg]5]!FrLuQuVrXnVlTkPnNoLnJlHkEn"},
    {0x90D9,L"Between Horizontal End","0+,-+0+D,G.I1JYJ\\J_G`D`1_.],Y*!Y1YD1C11!uEuAq@eLdNeQp[r\\uZuXlN!0R,U*Y+l,o.q1rYr\\q_o`k`Y_V]SYR!YYYk1k1Y"},
    {0x90DA,L"Between Horizontal Start","B+>-=0=D>G@ICJkJnJqGrDr1q.o,k*!k1kDCCC1!'X([+\\7Q8N7L-A*@(A'E0N!BR>U<Y=l>o@qCrkrnqqorkrYqVoSkR!kYkkCkCY"},
    {0x90DB,L"Between Vertical End","0+,-+0+\\-^0`F_I]JYJ/H,D+!C1DY1Y11!W+T-R0S\\U^X`n_q]rYq/o,l+!k1kYYYY1!Xu[u\\qQeNdLeAp@rBuEuNl"},
    {0x90DC,L"Between Vertical Start","F(B'@)@+L7N8Q7[-\\*[(X'N0!0=,?+B+n-p0rFqIoJkJAH>D=!CCDk1k1C!W=T?RBSnUpXrnqqorkqAo>l=!kCkkYkYC"},
    {0x90DD,L"Biceps Flexed","FPFDH?M?Q=T:U5T0R,L(G'>(7,13-:*C(U'e(j.n:sHuXu^tiophscvYtRpJhEaD[DSINN!A?\?R>U;[;_?`EXLURVXY[X\\V\\TUPZL_JcKgLkOmSoWn]m`hgal\\mRoDn;l4j.f.e.]/M3=77;2@/G.K/N2N7L9J9G8D5A6@8B<"},
    {0x90DE,L"Binary",">.9065585A7E9H>JAJFHJDJ@J7I3E0A.!A5D8D@BC?D=B<@<8>5!TDRGTJdJgHgFeD`D`1^.U.R0R3T4Y5YD!9h6i5k7nGnJlJjHhChCUAR9R6T6W7X<Y<h!YSVUSYRfTiWm[n_nclfhgdgZeVbS]R!_Y`\\`d_g\\hZfYdY\\[Y"},
    {0x90DF,L"Binoculars","G0D,A+7+4,2.212:/<.?.J'W'h(m,p0rCqGoJkJ`R`SkTnXq\\rkrqptmujvYtUoJn?m<k:k0j.g+d*\\+X,V0V:R>RDJDJ>G:!82@1@989!\\2d1d9\\9!RJRYJYJJ!0k.h.`D`DhBk!.Y4K5@D@DY![kYhY`o`ohmk!Y@h@hKoYYY"},
    {0x90E0,L"Biohazard","T3L3G4F6F8H:V9W7V5!_:[AUFRDNCKDGFCC?==8>.;,8-72787<:B3C-F(J'M(O*P3J8I?IDLDOESHVKXJ]IbFfBi=j:l:n<p>qEoJkNfRkXo^qbpbmak[iUdR]RXUVWSYOYL]IbIgIlKpOrPtOvMuJoFiCcBe<f5e.b,_-^/_5!QLROPQNRKPJMLKOJ!c`gZiUhSeRcS]^^``a!4V8^;a=a?_?]8R6R4T"},
    {0x90E1,L"Bird","_?`<_:]9Z:Y<Z?]@!u@u<s;n:k3h/e,]*X+T-N2'i'm)n,n1gDgDpGrJpJgRgRpTrWrYoYe_cg[lRnLnBsA!V4Z1^1c3f6h<gLdT_ZW_M`RZUPTFN=!6`JCMHNMMTKYH\\A`"},
    {0x90E2,L"Bitcoin","Y,W,U-S2L1L,K*H)F+E0@/>1>3?5D6<a7a5c6g;h;m<o?pAnBiIjIpJrMrOqPkTkYi]f_a`\\`W\\QbLdGeBd=b9]5Z4[.!FPQRUTXVYYZ\\XaUcRdCc!K7U9Z;\\=^@^C\\HZJWLGJ"},
    {0x90E3,L"Blend","'D)M-V5\\=_@gClJqOtYvcthqoltcvYtOqJkCg@_=\\5Y1R+N)C':)5+.1+5'>!H`R\\YV^N`DgHlNmQoYmajgdlamYoUnNlHgD`!.?1853</C.K/Q3V8X=O>K@CF>O=X5T1N.G!YCXKVNQTKXCYEQFNKHQE"},
    {0x90E4,L"Blinds","q0r-o*.*+++/-1.1.]*`'e'j*n.q4r6q9n<j<f;b8_5]51o1!.e1d3d5g5i2k/k.h!=;=?@@k@m?n<m:k9@9!=I=M@NkNmMnKmHkG@G!nZnXkV@V=W<Y=[@\\k\\!ninfkdGdEeDgEjGkkk"},
    {0x90E5,L"Blocks","X+T-R0RDTHVJYJkJoIqGrCr1p-l+!k1kDYDY1!*k,p0r_rboclcWaT^RJRJ?I<G:C9/9,<+?!1@D@DR1R!Dk1k1YDY!JY]Y]kJk"},
    {0x90E6,L"Bluetooth","IN:^9`;c=cKVKrLuNvQuccd`c^SNc?c;Q(N'L(K*KF=9::9<:?!RFR2[<!RV[`Rj"},
    {0x90E7,L"Bluetooth Connected",":Q<N:K.K+M+O-Q!9_:c=cKVKrLuNvQucac^SNc?c;O'L(K*KF=9;99;:?IN![<RFR2!RjRV[`!qQrMoKcK`NaQdRoR"},
    {0x90E8,L"Bluetooth Off","c=c:Q(N'L(K*K:L=O=Q<R2[<TDUHWIZH!rvusup-(*'(('*(-IN:^9`:c<d?cKVKrLuNvQu`epu!RjRV[`"},
    {0x90E9,L"Bluetooth Searching",":^9`:c=cKVKrLuNvQucac^SNc?c;O'L(K*KF=9;99;:?IN!R2[<RF![`RjRV!fQgNfLdKaL`NaQdR!rXuQuJsEpBmAkDnJoOnSkYl[n\\p["},
    {0x90EA,L"Bold","555h7l:n<n\\ndjghjck\\jVfQaMeIfFg@g<c5a2\\/U.<.8062!<K<5W5]7`<`@`D^GYJUK!<RYR]RaUcYd]c``e[g<h"},
    {0x90EB,L"Bolt","r]r@p:m7S(N'J(07+;*@*],b0fJuNvRumfpb!k]i`PnNoLn3`2^2>3<L.N.P.i<k>!=Q?WC\\K`Q`W^\\Y`R`K^EY@R=K=E?@C=K!CLEIIELCPCTEXIYLYPXTTXPYLYIXETCP"},
    {0x90EC,L"Bomb","u-u)s'q'm+i(b'])V0K.D/9337,@)E'K'R'X)^,d/i8q>sDuJvQuWs\\qbmidl^nRlGs@u<u5r0!b.d.g.n6n;j@f;a6\\3!/H4?<9@7K5U7Y9a?fHhRf\\d`]hUmKo@m<k4e/\\.R"},
    {0x90ED,L"Bone","2k4q9u@uFsIpJlJbcIlJpIsFuBv>u:s6o3k2h+c(\\'W*T-R1S::S3R/S+U(X'^(d-i!^ED_CcDjAn>o;n9l7f5d0c.a.]0Z2Y9Z=YX?Z:Y4Y1\\.^.b/d1e7m:o>nAkCiDcC"},
    {0x90EE,L"Book",".i/n1q4t8ugvjumsnon.n+l)g':'6(1+//.3!5^53517/;.h.h]:]!hdgo9o7n5j6f9d"},
    {0x90EF,L"Book A","ZS\\U^U`S`PQ7P6N5K7AI=P=S>UAUCSFNWN!SGJGN?!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x90F0,L"Book Audio","=MANCKC?@<==<@<K!LTOURRR9Q6N5L6K9KR!ZM^N`K`?]<Z=Y@YK!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x90F1,L"Book Check","IOMO[@\\>[<Y;W<KHEBAC@F!.i/n1q4t8ugvjumsnon.n+l)g':'6(1+//.3!53609.h.h]:]5^!hn9o6l5h6f9dhd"},
    {0x90F2,L"Book Copy",".1/.2.Y.[-\\*[(Y'1',((,'1'_(b,f0g5g8e7a5`0`.]/Z1Y6X8U6R1R.S!@mApDsIupvttvpv:t7p5K5G6C9A<@@!G?H=K<o<o`K`Ga!KoHnGlGiJgogoo"},
    {0x90F3,L"Book Dashed","609.A-C+C)A':'6(3*0-.1.5/71847!3@/A.C.L1N4M5K4B!XaX^U]M]K`LcNdWc!1V/W.Y.i0o3s6uAuCrBp@o8n6l5i6f8d@dBcC_@]8]5^4X!XsXpUoMoKrLuNvWu!Y*X(U'M'K*L-N.W-!h.h1i4k5m4n1n.m)h'd'a(`*a-d.!jNmMnKn?k<i=h@hK!a_aacclcn`nXlVjVhXh]c]!jumsnpnlkkilgoco`rcu"},
    {0x90F4,L"Book Down","Q;N9K;KJEDBD@GAILTNUQT[I\\G[EXDRJ!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x90F5,L"Book Headphones","DCF@J=N<T=XAYGVHSJRNSQVTYU]T_Q`N`G_A\\<W8Q5K6E8?>=D=O?SCUFUHSJQJNJLIJFHCG!CNCNDN!YNYNYN!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x90F6,L"Book Heart","N7H5B7>;<A=D?HLTNUPT]H_E`A_;Z7U5!YAXDNMDDCAD>G<J<L?O?R=U<X>!.i/n1q4t8ugvjumsnon.n+l)g':'6(1+//.3!53609.h.h]:]5^!hn9o6l5h6f9dhd"},
    {0x90F7,L"Book Image","=A>E@HEJIJLIOFQBQ>P;N8I5E5B7?9=>!C?E<H<J>K@ICFDDB!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.hLeIaH^GZHWJE]:]5^!N]]NaOhVh]!ho9o6l5h6f9dhd"},
    {0x90F8,L"Book Key","k5m4n1l.n+n)k'i(Z6T5N8L;K>KALEOHRJVJZI^F_C`@_;g3!R>T<W<Y>YAWCTCRA!608.;.U.X-Y*X(U':'4)0-.3.i/m1q4t:vgvltnrnon@m=j=h@h]:]5^53!ho9o6l5h6f9dhd"},
    {0x90F9,L"Book Lock","g0e+`'Z'X(U*R/R5N7K;KHMLRNgNjMmLnHn;l7g5!Y1[._.`1`5Y5!R<h<hGRG!517/9.H-J+J)G'8'2*//.3.i/m1q4t:vgvltnrnonYlVjVhXh]:]5^!ho9o6l5h6f9dhd"},
    {0x90FA,L"Book Marked",".i/n1q4t8ugvjumsnon.n+l)g':'6(1+//.3!DHFJHJRA[J_I`G`.h.h]:]5^53608.D.!Y?T:R9O:J?J.Y.!hn9o6l5h6f9dhd"},
    {0x90FB,L"Book Minus","ZJ\\H\\FYDCDAE@GAICJ!.i/n1q4t8ugvjumsnon.n+l)g':'6(1+//.3!53609.h.h]:]5^!hn9o6l5h6f9dhd"},
    {0x90FC,L"Book Open Check","N2I-C+-+(-'1'`(d,gFhJkLqNrQqSkVhpgtdv`uZrXoZo`Y`RcR<S7W3[1o1o:r<u:v1t-q+o*Y+S-!KcD`.`.1B1E3I7K<!dYfXuIvGuErDpEdQ^KZLYNZQaX"},
    {0x90FD,L"Book Open Text","BBC@A=9<6?6A7C@C!gAg?d<[=Y@ZB]CeC!COBL@K7K5N6Q9RAQ!EgIjKpNrQqSkVhpgtdv`v1u.s,o*Z+S-N2I-C+-+(-'1'`(c*f-g!.`.1@1E3I7K:KcD`!R8U4[1o1o`Y`RcR<!gOgMdK[KYNZQ]ReQ"},
    {0x90FE,L"Book Plus","KSMUQTRRRJZJ\\GZDRDQ;N9K;KDBD@GBJKJ!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x90FF,L"Book Text","W?X=X;U9@9=:<<=?@@!_M`I]G@G=H<K=M@N]N!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x9100,L"Book Type","_6]5@5=6<9<@?CACCAC<K<KNGNEODRETGUUUXTYRXOUNRNR<Y<ZA[C^C`@`9!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x9101,L"Book Up","WIYJ[I\\FQ:N9L:AE@GAIEJKDKRLTNUQTRRRD!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x9102,L"Book Up 2","X8[7\\4Q(N'L(A3@5B8E8N/!XJ[I\\FQ:N9L:AE@GAIEJKDKRLTNUQTRRRD!608.=,>*=(8'4)0-.1.i/m1q4t:vgvltnrnon.m*j'd'a(`*c-h.h]:]5^53!ho9o6l5h6f9dhd"},
    {0x9103,L"Book User","DAFFCIAM@SBUFTIMLKNJQKTMWTYU\\T\\R[MYIVFYBY>W:U8R6N5I7E;D>!J?L<O<R>R@PCNDKB!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x9104,L"Book X","BMCQFQNJVQZQZMSEZ=Z:V9N@F9C:B=IE!.k0o2r8ugvjumsnon.n+l)g':'6(1+//.3!52609.h.h]:]5^!ho9o6l5h6f9dhd"},
    {0x9105,L"Bookmark Check","IQMQ[B\\@[=Y<W=KIEDAE@H!k5j1h.e,b+<*8+4.21252o3q5r7rNdfrgrjqko!P]M]8i8593:2`1b2d3di"},
    {0x9106,L"Bookmark Minus","BD@F@HCJYJ[I\\G[EYD!k5j1h.e,b+<*8+4.21252o3q5r7rNdfrgrjqko!P]M]8i8593:2`1b2d3di"},
    {0x9107,L"Bookmark Plus","KSMUQTRRRJZJ\\GZDRDQ;N9K;KDBD@GBJKJ!k5j1h.e,b+<*8+4.21252o3q5r7rNdfrgrjqko!O]M]8i8593;1`1b2d4di"},
    {0x9108,L"Bookmark X","BOCRFSNLVSZRZOSGZ?Z<V;NBF;C<B?IG!k5j1h.e,b+<*8+4.21252o3q5r7rNdfrgrjqko!O]M]8i8593;1`1b2d4di"},
    {0x9109,L"Boom Box","n5n1l.i,e+9*5+2-0/.3.A)D'I'h'k)n,q1rkrnqrptluivJuGsDnA!547291d1f2h4h@`@_=]<Z=Y@R@Q=N<L=K@C@B=@<==<@5@!lGnIoKognimk2k/k.i.K.I/G2G!6\\8`;b@dCcFaI^JYJVHREP@N<O9Q7T5Y!<W?UBVDXC[@]>\\<Z!S\\T`Xb\\d`ccaf^gYgVeRbP]NYOVQSTRY!YW\\U_V`X`[]][\\YZ"},
    {0x910A,L"Bot","Q/N.@.=/<1?4K5K<8<3>0A.E.R)R'T'W)X.Y/g1k5n9ndngnklngnYsXuWuTsRnRnEmAj?e=R<R1!dCgEhGhdfgdh9h6f5d5G6D9C!B\\F[GYFQCNAO@R@Z!X\\[[\\Y\\QYNWOVRVZ"},
    {0x910B,L"Bot Message Square","Q(N'@'=(=+?-K.K585370:.>.K)K'M'O)Q.R.r0u4uAgdgiflcn_nRsQuOuMsKnKn>m:j8e5R5R*!5j5@6=9<d<g=h@h\\f`d`?a!BUFTGRFICGAH@K@S!WTZU\\S\\KZHXHVIVR"},
    {0x910C,L"Bot Off","K;N=Q;Q0N.E.C0C3E4K5!fDhFhWiYkZnYrYuXvUuSrRnRnEmAj?g=d<T<Q?QASC!)''*(-8=2?/C.G.R)R'U)X.Y.e1k5n9ndnimquuuvrup-(!ch9h6g5d5G6E8C>C!B\\F[GYFQCNAO@R@Z"},
    {0x910D,L"Box","r?p:m7R(N'J(07,;*@*]+a0fJuNvSumfpbr]!kAk\\k_RnRP!NJ5<N.P.h<!KPKn2_1\\1A"},
    {0x910E,L"Box Select","J/I+G*B+@.A0C1H1!0,-.+3+6.81732718/8,6+!.J0I1G1B.@+A*C+H!-\\0[1Y1T.R+S*U+Z!2j0e.d+e+j-n2q5r7q8o8l!JoIlGkBl@oAqCrHr!\\/[+Y*T+R.S0U1Z1!j3l8o8q7r3o.k+h*e+d.e0!oJqIrGrBo@lAkClH!m\\q[rYrToRlSkUlZ!jjeldoeqjrnoqkrhqeodle!\\o[lYkTlRoSqUrZr"},
    {0x910F,L"Boxes",":4989G+O)R'U'e(h*k7s;tAsNk\\s`tesrkuhuduTqOdGc8b4`1S)M(J)>0!RZ]`]lRf!UT`MlT`Z!HT<Z1T<M!Kf@l@`KZ!C5N/P/Z5N<!]GRNRB];!KN@G@;KB!/g.d.Y9`9l!odmfdld`oY"},
    {0x9110,L"Braces","6N8I94;1@1B0C-A+9+6-3/251H0J+L*N+P0R1T2h3m6p9qArCoBl@k;k9i8T!`rfpilkhkTmRqPrNqLmJkHk5i/d+]*Z-Z0]1b1d4dIgNdTdibk[lYo[r"},
    {0x9111,L"Brackets","81A1C/C-@*5*2-2o4r@rCpBl@k8k!dk[lZmZp]rgrjpk.i+]*Z-Z0]1d1"},
    {0x9112,L"Brain","NnVt]vesknmjnds^uWuPqIrEr@o9k5g3d,_(\\'W'R)N,L)G'@'<)9+7/5306-;+B,I)M'Q'Y)^.d/h1n4q7s<uBuHs!c>f:i<k@kEhGhJnQoToXm\\j^g`baacbfdgggekanZoTkReRQUTYU[T\\R[OUKRGR5R2V.Y.\\._0`4`6_:`=!6:9>===:<7<4>0@.C.F.H0J2KCJGHKAO@RATCUGTKQKeHkBo<n7k5g9g;f<c:a5`2^0\\.X.T/Q5J5G1E2@4<"},
    {0x9113,L"Brain Circuit","*L'S([*`.d/h1n4q7s@vHtNnQgeghjfngrltnspqpmnkngldibd`R`RUYU[W^WaUbRaO^M[MYNRNRCgCiEkEnDpBp>m;i;g<`<`3a2d3f3i/i,f)d)a)[/Y3Y<R<Q1O-M*I(E'@'<)7-5306-;+B,I!6:9>===:<7<4>0@.C.F.J2K5JGHKAO@RATCUGTKQKeHkBo<n7k5g9g;f<c:a5`2^0\\.X.T/Q5J5G1E2@4<"},
    {0x9114,L"Brain Cog","G>E@FCCF@F>G>J@L@Q>S>U@WCWFZF]G_J_L\\Q\\S_U_W]WYZV]W_U_R\\P\\L_J_G]EYFVCW@U>R>P@L@J>!IILGNGSIULVNTSQUNVITGQGN!,I'Q'U(]+a.d/j2o8t>uAvFtKrNnTsYu_udthqlmnhnds^uYuQtMqIrBp;l6g3f/c+_(\\'W'T(N,J)E'?(;*7.5306-;+B!6:9>===:<6<3>0A.E.H/J2K6N8P7R2U/Z.^0`4_:`=c>f:j?kEhGhJmPoTnYl]h`baacbfdgggdl`n\\oYnTkQeNdKeHkDn@o=n8l5g9g;f<c:a5`1^.Z.V.S/P5J5G1E1B3="},
    {0x9115,L"Brick Wall","2+-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*5*!Y1Y@C@C1!1@152341<1<@!g1j2k4k@`@`1!khik`k`\\k\\!CkC\\Y\\Yk!5k3j1h1\\<\\<k!1GKGKV1V!RGkGkVRV"},
    {0x9116,L"Briefcase","`1^,Y(U'E'A(>,=0<5/5,7*9(<'@'d(h*l-n1nknonskuhvdv@u<s9n6`5!<h1h.e.@.>0<<<!C<Y<YhCh!C2D/F.V.Y0Y5C5!`<l<o>odnflg`h"},
    {0x9117,L"Briefcase Conveyor Belt","`5_.^+[(X'E'@*=.<5754709/<.V/Y1\\5_9`d`h_k]mZnWn>m:i7e5!C0F.V.Y0Y5C5!CYC<Y<YY!d<f=h?hVeY`Y`<!9Y6X5V5?7<<<<Y!+j+l-n5n6s9v<s<nDnDsGvJsJnRnRsUvXsYn`nasdvgsgnpnrkqioh.h"},
    {0x9118,L"Briefcase Medical","`0^+Y'E'A(>,=0<5/5,7*9(<'@'d(h*l-n1nknonskuhvdv@u<s9n6`5!C2D/F.V.Y0Y5C5!<<`<`h<h!5h0g.d.@.=1<5<!l<n>o@odlgghg<!M\\O\\QZRUWUYRWORNQINGKIKNFODRFUKUKZ"},
    {0x9119,L"Bring To Front","0C.B.@.2./2.@.C/E4G5J4J1J-G*A'1'-(**'0'B(E+H.J2J4I5F3D!E=B>?@=E<V>[A^E`V`[^^[`W`G^A[>X=!VCXDYFYUXXUYGYEXCUCGDEGC!SnVs[umurstpvku[sVpSkRiShUhXmYo\\okmnko\\oYmXhUhRj"},
    {0x911A,L"Brush","d3h1l2o6n;PZO^Q`U_s?u<v8u3r/o,j+e+a,AMAOBQFP!<U7V3Y/^.d)g'i'l+p0s5u<uBsHmJgJaG[BV!0k4g5a9]>\\@]C`DdChAk>m;o7o3m"},
    {0x911B,L"Bug","\\:\\4Z1_-`*_(]'Z(V,O*J+G,A'=(=+B1@6@:<=9@6>3<02.2+3+8->0B6F5N)O'Q'S*U5U7^1a-f+l+q.r0q2k4h6e:d>hBkInNnSn[k^hcdfeihkklqorqqrlpflaf^gUrUuSuQsOgNfFlBp>r8r4p2l2i<f>c@a=!J3M1Q2U5V9G9G5!Bc>_<Y<I?CC@G@W@]B_E`I`U_\\\\aWeRgRKQHNGLHKKKgHf"},
    {0x911C,L"Bug Off","`)^'['V-N*J+G-B(@'=(<*=-E4H4K2N1Q2S3U6V9O9N;N=O?Y@^C`I`RaTdUsUvRsOgNfFlBp>r8r4p2l2i<f>c@a=\\:\\5Z1`+!suusup-(*'(('*(-:?6E5N*N'Q'S)U5U7^1a-f+l+q.r0q2k4h6e:d>iDlHnNnRnYl\\jafpu!KgGfBc?_=[<U<I?CKP!\\aXeRgRV"},
    {0x911D,L"Bug Play","\\:\\6Z1_-`*_(]'Z(V,O*J+G,A'=(=+B1@6@:<=9@6>3<02.2+3+8->0B6F5N)O'Q'S*U5U7^1a-f+l+q.r0q3i5f8d:d?iAiCgCd>^<W<I=E@BC@G@U@Y@^C`GaLdNgLfFlBp=r8r4p2l2i<f>c@a=!I3M1Q2U5V9G9G5!ifkck`k]i[RMOLLNKQKoMsOtRt!RTd`Rl"},
    {0x911E,L"Building","C:C7A6?6=7=:?<A<!Q:Q7P6M6K7K:M<P<!CHCFAD?D=F=H?JAJ!5(0,.1.k0q4t8vdvitmpnkn1m,i(d'9'!f.g/h2hkgmdo\\o\\dZaC`@c@o8o6n5k526/9.!GoGgVgVo!CUBS@R=S<U=X@YBX!`9_6]5Z6Y9Z;]<_;!RGQENDLEKGLINJQI!`H`F^D[DZFZH[J^J!RUQSNRLSKULXNYQX!`U_S]RZSYUZX]Y_X"},
    {0x911F,L"Bus","tMo<l8h6d515.6)9'>'e*g2g6l;n>nBmDjFgSgTjXm\\n`ndkggogqfuW!<K.K.@.=1<<<!.RnRoVl`g`c\\`Z]YW[T]S`F`C\\@Z<Y7[4]2`.`!\\K\\<e<g=i@lK!VKCKC<V<!9b<`>`@c@f=h:g8d!Yb\\`_``c`f]h[gYd"},
    {0x9120,L"Bus Front","X:X6U5G5E6D9E;G<U<!'<)?.>.b0g5j5o6q9r;q<o<k`k`oaqdrfqgogjlgnbn>s?v<u:n7n1j-g+d*6+4,1./2.7(:!e1h4hG5G5471!h`fcdd7d5a5NhN!CZCXAV?V=X=Z?\\A\\!`Z`X^V[VZXZZ[\\^\\"},
    {0x9121,L"Cable","?-=+;+9-92121-/+-++-*3(5'8'>)C-F2G2e5l<qBrIpOjQgRbR9S6U3X2[1^2a3c6d9dV_W[[Y_Zf]j]p_rarcpdkkkkolqorqqrorjthueu]sZqWkVk:j5e.]+X+S-N0L5K:KbJgFjBk>k;h9e8b8G<F@DB@C<C6@3!<8<>:@1@.>.8!`d`_b]l\\o_od"},
    {0x9122,L"Cable Car","Y+Y)W'T'R)R+T-W-!J/J-H+F+D-D/F1H1!v2t/q.(A'D(F+GK?KK9K3N0R.Y.h/m2q7u<v`veujrmnnjnYmTjNeL`KRKR=s5!GRVRV]G]!5]5X7T:R@R@]!\\RdSgUhXh]\\]!gjembo;o8n6k5i5dhd"},
    {0x9123,L"Cake","?3?0>.;.9093;4>4!Q3Q0P.M.K0K3M4P4!c3c0b._.]0]3_4b4!@@==:=9@9G4I/M.R.k*k(l'o(q*rrruqvoulrknknNlKiIdGd@c=`<]?]GRGQ?N<K?KG@G!5^9]BbGdLbT]V]achchk5k!h[c]ZWUVPWI\\F]<V5V5Q6O9NdNfOhQ"},
    {0x9124,L"Cake Slice","9>+I*k+n-p1rkrnqpprkrGn@e4\\.W+U+I3C2@2=4:8!<D@FCGGFJDLBN>M8V2\\6f@kIkk1k1d]d`a`_]]1]1U]U`S`Q]N1N1L!@;B9E9G;G>E@B@@>"},
    {0x9125,L"Calculator","`:`7]5@5=6<9=;@<]<!CHCFAD?D=F=H?JAJ!QHQFPDMDKFKHMJPJ!`G_E]DZEYGZI]J_I!5(0,.1.k0q4t8vdvitmpnkn1m,i(d'9'!f.g/h2hkgmdo9o6n5k526/9.!CWCTAR?R=T=W?XAX!QWQTPRMRKTKWMXPX![g^g`d`U_S]RZSYUYd!CdBa@`=a<d=f@gBf!RdQaN`LaKdLfNgQf"},
    {0x9126,L"Calendar","C*B(?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!kkjngo3n2m1k1JkJ"},
    {0x9127,L"Calendar Arrow Down","C*B(?'=)<.1/-2+6+m-r0t3uOvRuSrRpOo5o2m1k1JkJlMmOpOrMr7q4n0i.`.`)]'Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!euufvdsaqagjgUfSdRaS`U`jWaTaRdSfau"},
    {0x9128,L"Calendar Arrow Up","C*B(?'=)<.1/-2+5*9+m,p.s3uWuYrWo5o2m1k1JkJlNpOrLr6p2k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!rgueuafSdRaSSaRdTgWg`]`raudvfugrg]pf"},
    {0x9129,L"Calendar Check","C*B(?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!kkjngo3n2m1k1JkJ!Lg[X\\U[SYRWSK_EZAZ@]A_Hf"},
    {0x912A,L"Calendar Check 2","C*B(?'=)<.1/-2+6+m-r0t3uRvTuUrTpRo5o2m1k1JkJlWoYrWr8q5n1j.`.`)]'Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!euufvduar`padm^hZiYkZmau"},
    {0x912B,L"Calendar Clock","=;@<B;C9C5Y5Z:]<`:`5g5i5k7k>l@pAr>r6o2l/j.`.`)]'Z)Y.C.C)@'=)<.3..1+5*8*k+o-r0t3uBvDuErCo4o3n1l1J@JBICGBE@D1D1745<5<9!_S[RZTY^[``ebeedebd_`\\`U!EeJmPrTt\\vetmoritfv]tToLiGfE]DTELJGPETD\\!MSOQSMYK`KfMkQlSoYo`lfhkfl`oYoSlQkMfK`KY"},
    {0x912C,L"Calendar Cog","C)A'?'=)<.1/-2+6+m-r0t3uKvMuNrMpKo5o2m1k1JlJoLrJr7q4n0i.`.`)]'Z)Y.C.!?<A<C:C5Y5Z:]<`:`5h5j6k8kD1D1835<5=:!]S[U\\XX\\U[S]S`VbVfShSkUlXl\\o[r]t`tbrfrhtktlrloolrltkthrfrbt`t]r[o\\lXlUkShSfVbV`S!^_a]d\\i^kakdiifkdk_i]f\\d"},
    {0x912D,L"Calendar Fold","C*B(?'=)<.1/-2+5*9*k+n.s3u^urar9q5o2k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!kY^Y[[X]VbVo5o3n1l1JkJ!\\c]a``j`\\n"},
    {0x912E,L"Calendar Heart","C*B(?'=)<.1/-2+6+m-r0t3uNvQuRrQpNo5o2m1k1JoJrHr6p3m0i.`.`)]'Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!bUZRTTPYO_PdSh`ubvdusfubv^tXnSiReS!n\\o_nbbmXcU_V[ZY]Yb]gYiYlY"},
    {0x912F,L"Calendar Minus","C*B(?'=)<.1/-2+5*9+m,p.s3uUuWrUo5o2m1k1JkJlZm\\p\\rYr6p2k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!uiufrd]dZeYgZj]krk"},
    {0x9130,L"Calendar Minus 2","C*B(?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!kkjngo3n2m1k1JkJ!X^XZUYGYEZD]E_G`U`"},
    {0x9131,L"Calendar Off","Z;]<_;`9`5h5k7kD[DXEWGXI[JkJl\\m^p^r[r9q5n1j.`.`)]'Z)Y.E.B0B3D4Y5Y9!up-(*'(('+-2+5*8*k+o-r1u5vhvkunsquuuvr!1D1927?D!FJingo5o3n1k1J"},
    {0x9132,L"Calendar Plus","C*B(?'=)<.1/-2+6+m-r0t3uRvTuUrTpRo5o2m1k1JkJkRlToUrSr7q4n1j.`.`)]'Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!uiufsdkdj[gYd[dd[dYg[jdkdsgvjskkrk"},
    {0x9133,L"Calendar Plus 2","C*B(?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!kJkkkmin5o3n2m1J!X^X[WZRYQTNRKTKYFZD]F`K`KeNgQeR`W`"},
    {0x9134,L"Calendar Range","C)A'?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!?<A<C:C5Y5Z:]<`:`5h5j6k8kD1D1835<5=:!kljngo3n2m1k1JkJ!?W?T>R;R9T9W;X>X!HTHWKY`YcXdUcS`RKR!9c:f<gRgTfUdTaR`<`!ceccba_a]c]e_gbg"},
    {0x9135,L"Calendar Search","C*B(?'=)<.1/-2+6+m-r0t3uOvQuRrQpOo5o2m1k1JkJlOmPpPrOr7q4n0i.`.`)]'Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!VhZn_qfrkpqusuusuqpkrdq_mYhVaV]WYZVa!]``]b\\h]j`kbjhhjek`j]h\\e"},
    {0x9136,L"Calendar X","C*B(?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!kJkkkmin5o3n2m1J!DeFgHgNaTgXfXcS]XWXSTRNXHRESDWI]Dc"},
    {0x9137,L"Calendar X 2","C*B(?'=)<.1/-2+6+m-r0t3uRvTuUrTpRo5o2m1k1JkJkRlToUrSr7q4n1j.`.`)]'Z)Y.C.!=;@<B;C9C5Y5Z:]<`:`5h5j6k8kD1D183645<5<9!u_s]q]ida]^^]adi]q^uauinquuuuqniuc"},
    {0x9138,L"Camera Off","_?l@nAo^qasav^vCu?s<p:m9b9Y.E.B0B3D4V5!rvusup-(*'(('*(-49/9,:(>'A'd(h*k-n1njnpu!DHAM@RAWD\\I_N`S_X\\ch2h/g.d.A1@;@!SXNYIXGUGRHM"},
    {0x9139,L"Candy","s?u>v<r4r.q+o*h*a'^(]*Z7U6P5I7E::E7I6N5R7Z*](^'a*h*o+q.r4r<v>u?sBeGgMgSeXcbXeSgOgJeB!c/k1l5m:a<`;!Y>\\@_D`J`O^RYX!R^O`J`J>M=R<!:m5l1k1g/c;`<a!D_?Z=W<Q>JDD"},
    {0x913A,L"Candy Cane","H2'g'k'o*s-u1v5u:r[=^<`>`@_E_JaMdQiRnPqMtHv@t7p0i*`'X'P*L-![5V8R=N5Q2W.!f;_.c/h2k4n:o@oClIjKgJeHg@!NCGOCFJ;!<`8X?MCV!3n/n-k4_8g"},
    {0x913B,L"Candy Off","t?v<r4r.q+o*h*a'^(]*Z7T6O6L6J9L<R<RBTDXCYAY>\\@^C`G`OcRfQgMgHeB!c/k1l5m:a<`;!suusup-(*'(('*(-=B9F6M6S7Z*]'_'b*h*o+q.r4r;u=u?sBeIgPfVc[`pu!DHD^A\\>X<Q>L@GBF!RWR^N`J`JO!<a:m5l1k1g/c;`"},
    // Custom solid silhouette. Preserve the ID for existing workspace selections.
    {0x913C,L"Cannabis","VJVAT9N&J2H;FCFJ>B086J9Q<V1T%U,[2_7b=d5k=lClHkLgLvMwOxPwQvQgUkYl`lhk`debj_q[xUkTaVdQgJl8^B"},
    {0x913D,L"Captions","FMFIEH<G9I9L;NCN!cMcI`GRGOHNKOMRN`N!32/3-6+9*<*`+d.h1j5kgkkjogqdr`r<q8n4k2g2!h8j:k<k`jcgd5d2c1`1<3958!NZMWKV<V:W9Y:[<\\K\\!cZcX`VXVVYW[Y\\a\\"},
    {0x913E,L"Captions Off","i9k:k<k[l]o^q]r[r<q8o5k2g2I2F3E5F7I8!up-(*'(('+/4,7*<*`+d-g1j5kfkpurvuuvr!<G9I:M<NIN_d5d3c1`1<2:3949CG![I[L]NaNcLcIaH]H!HZHWEV;V9Y:[<\\E\\"},
    {0x913F,L"Car Front","e8b4]2@2<3964A/=+=+A/F,I+M+^-c2g2k3m5n7m8k8gdgdkemgnjmkkkgpcr^rMpInFqBr@q=o<l=iA!>:A8\\9_:bD:D!iKkLkNk]i`5`3`1^1N4K!?W?T>R;R9T9W;X>X!cXdUcS`R^S]U^X`Y"},
    {0x9140,L"Car Taxi Front","X-X)U'G'E(D*E-G.U.!e7b4]2@2<3964A/=+=+A/F,I+M+^-c2g2k3m5n7m8k8gdgdkemgnjmkkkgpcr^rMpInFqBr@q=o<l=iA!:D?9A8\\9_:bD!iKkLkNk]i`5`3`1^1N4K!?W?T>R;R9T9W;X>X!cWcTbR_R]T]W_XbX"},
    {0x9141,L"Caravan","gCf=c8_4[3U2925204-6):'A'`(e*h-j6k9p<q@rEpHnJkokrjthueu_s]p^o`odgd!5U9T;Q<G;C8A5@.@0<3:98W9[:_>`D`dYdYFWCT@I@FBDDDGD^@]<]8`6d0d.a.U!5G5N.N.G!JGRGRdJd!<f>dAdCfCiAk>k<i"},
    {0x9142,L"Carrot","X'S+P1N6O;H<B?<E8K1Y(p(r*t,t<nQdW`][`TaMfNlMpJuEuDuAp<i9c9c3a.\\(!UDXHZLZPYSSMPMNPOSUYGb1k;TAXCXEWDS?MDFHCLBQB!Y/\\3]7[;Y?V:U5W2!^Dd@g@kAnCiGdG"},
    {0x9143,L"Case Lower","S[W\\YZ^\\e[iYlVnNmIjDeA`@]@YBX;U9S:R<RY!YL[I^GcGeIgLgQeTcU^U[SYQ!.P1W7[>\\DZF\\H\\JYJBG@EADBAA<@5B0G.L!5L7I:G?GAICLCQAT?U:U7S5Q"},
    {0x9144,L"Case Sensitive","H\\L\\NZNX?;=9;99;+X+Z,\\/\\1Z3UEU!<DBN7N!VQYW_[f\\kZm\\p\\rYrBo@lAkBhAd@]BYEWIVN!]L^IaGfGiIkLkQiTfUaU_T]Q"},
    {0x9145,L"Case Upper","HZJ\\L\\NZNX?;=9;99;+X+Z,\\/\\1Z3UEU!BN7N<D!VZY\\i\\n[qXtTtPrMpJrFrAp>n;k9h9Y9W:V<!\\@i@kBkEiG\\G!jNlOmQmSkU\\V\\N"},
    {0x9146,L"Cassette Tape","5I7L9O>Q]RaQdNgJgGfBc?_=[=W>SBRGSKJKJEIAE>@<;>8@5E!<F>CACCFCHAK>K<H!YF[C^C`F`H^K[KYH!1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!l5n6o9odmglhfhc]`Z\\Y>Z;[9^6h1h.f.d.9/625!>a@`]`^a`h=h"},
    {0x9147,L"Cast",".7/525k5m6o9nfmgkhUhSiRkSmUnknpmsjugvdv9t4r0n/k./.*1'5'@)C+C-A!6V=[?_CgDmFnInJlIeE\\BW:P5N+K'L'O(Q.R!/b3f6m8n;n<k;h7`0[+Y(Z'\\'^!-m.k-i*h(i'k(m*n"},
    {0x9148,L"Castle",":'6(5*5G.G-B+@)@'B'k'n)r,t1vkvnurstpvkvCuAq@oBoGgGg*f(d'a(`*`.Y.X)U'R)R.J.J)G'D)D.<.<)!<5`5`G<G!nmko\\o\\b[]UWNVGXB]@b@o/n.m.k.NoNok!GaI^M\\P\\S^VbVoGo"},
    {0x9149,L"Cat",".G+P+Y-_0d3h=nHqTr[pekihmcp^qYrSqMoGr6q/m+e*\\-T2N2H2A-:+4*/+,-*2+:!1181>3F9N8V9\\5a2f1k1k9hGkPkXi\\ec]hYjNkDj?h8c3\\1S2O5G15!=ZAZCXCTAR?R=T<W!ZZ][`X`T^R[RZTYW!McOcS`T]S[QZKZI[H_"},
    {0x914A,L"Cctv","?F@C?A<@:A9C:F<G!@/9.20-5(B'I+P.R?Z;b8d.d.`-^*](^'`'o)r+r-p.k9k>iAfE]SdXc[^afeghgkdsTsOpLmKeKfEcA!aRmRea^X!_GT]2L/J.F.C486695=6"},
    {0x914B,L"Chart Area","*h+k-n0q3rorqqroqlok5k3j1g1.0+.*++*.!9];a?cddhbj`k]kAj>g<c<TKH@E?C@9J!EFPQTSWQdDd]@]@L"},
    {0x914C,L"Chart Bar","I;J7G5;699:;<<G<!jMjIgG<G:H9K:M<NgN!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.![_\\[YY<Y:Z9]:_<`Y`"},
    {0x914D,L"Chart Bar Big","?2;4989B;D=FdGhFjBk7i4f2!d8d@@@@8!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!>O:Q9U9^:a=c@dYd]b_``]`T_R\\OYN!YUY]@]@U"},
    {0x914E,L"Chart Bar Decreasing","j;j7g5<5:699:;<<g<![M\\IYG<G:H9K:M<NYN!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!I_J[GY;Z9]:_<`G`"},
    {0x914F,L"Chart Bar Increasing","I;J7G5;699:;<<G<![M\\IYG<G:H9K:M<NYN!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!j_j[gY<Y:Z9]:_<`g`"},
    {0x9150,L"Chart Bar Stacked",">2:4989B;D=FdGhFjBk7i4f2d2!V@@@@9V8!d8d@\\@\\8!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!>O:Q9U9^:a=c@dYd]b_``]`T_R\\OYN!YUY]N]NU!@]@UGUG]"},
    {0x9151,L"Chart Candlestick","c-`*^+].]2X3V6V8VPXT]U]^``c^dUhSjQkNk7h3d2!d8dN]N\\9!G5E2A3@5@@;B9D9G9X<[@\\@aCdFaG\\L[MXNVNEKBG@!GGGV@V@G!+j,m.p2q5rorqqroqlok5k3j1g1.0+.*++*."},
    {0x9152,L"Chart Column","T3Q2N5N`OcRdTcU`U5!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!fAc@`C``acddfcg`gC!BS?R<U=a@dBcC`CU"},
    {0x9153,L"Chart Column Big","\\2W4V8V^WaZceciak^k7i4f2!d8d]]]\\9!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!>=;?9B9^;a>cIcLaN^NBL?I=!GCG]@]@C"},
    {0x9154,L"Chart Column Decreasing","B3?2<5<`=c@dBcC`C5!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!TAQ@NCN`OcRdTcU`UC!fScR`Uaaddfcg`gU"},
    {0x9155,L"Chart Column Increasing","f3c2`5``acddfcg`g5!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!TAQ@NCN`OcRdTcU`UC!BS?R<U=a@dBcC`CU"},
    {0x9156,L"Chart Column Stacked","[2W4V8V^WaZceciak^k7i4f2!d\\\\]\\GdG!\\9d8d@\\@!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!>=:?9B9_;a>cIcLaN^NAL?I=!GCGN@N@C!G]@]@UGU"},
    {0x9157,L"Chart Gantt","f;g7d5G5E6D9E;G<d<![M\\IYG@G=H<K=M@NYN!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!f_g[dYNYLZK]L_N`d`"},
    {0x9158,L"Chart Line","IEGDEE:O9R:T=UGLSXWXjFkCjAf@UQ!*h+k-n0q3rorqqroqlok5k3j1g1.0+.*++*."},
    {0x9159,L"Chart Network","m4n1k.W3T0P.K/G1E4D7D:E>G@JBNCQCTHSKROKRGODN@O<Q:U9Y9\\<`@cFcIbL`M\\NXUUYX\\Y`XdVfSgPgMfIdFaD]DZDW?Y9!K7N5P5R8R;O<L<J9!YL\\J_K`N`P]R[RYO!@WCUEVGXG[D]A\\@Z!+j,m.p2q5rorqqroqlok5k3j1g1.0+.*++*."},
    {0x915A,L"Chart No Axes Column","Q0N.L/K1KkLmNnQmRk!fEcD`G`kamdnfmgkgG!;S7R5U5k6m9n;m<k<U"},
    {0x915B,L"Chart No Axes Column Decreasing","<09.6/515k6m9n;m<k!QEMDKGKkLmNnQmRkRG!fZcZ`]`kamdnfmgkg]"},
    {0x915C,L"Chart No Axes Column Increasing","g0d.a/`1`kamdnfmgk!QEMDKGKkLmNnQmRkRG!;Z7Z5]5k6m9n;m<k<]"},
    {0x915D,L"Chart No Axes Gantt","e<g:g7d5@5=6<9=;@<![Q\\MYK9K6L5N6Q9RYR!ffgcd`K`HaGdHfKgdg"},
    {0x915E,L"Chart Pie","QRqQtOuMuJr?l5c-^*R'M)K+K.KKLOOQ!V/`3g9lAoKRKR.!gcdf\\lTnOoEnAl9g3`/W.S.I/E3<95B/C,A*>*5014+=(C'N'S+_0h5l>rDtOvUu`rikpbs\\rZpYmZ"},
    {0x915F,L"Chart Scatter","a8c;g<j:k6h3d2a4!9@<C@CC@C<@9<99<!GNJQNQQOQKOHKGHJ!+i,l.o1q5rorqqroqlok5k3j1g1.0+.*++*.!]Y`\\d\\gZgVdS`R]U!9`<c@cCaC]@Z<Y9\\"},
    {0x9160,L"Chart Spline","?_EMFJIGLGSOVQ]QaNfHk@n6n3k2h3cA_G[JWJQBM@GACC?J<R9\\:_=`!*h+k-n0q3rorqqroqlok5k3j1g1.0+.*++*."},
    {0x9161,L"Check","C[4L1K/L.N/QAcEcm;n9m6k5i6"},
    {0x9162,L"Check Check","-L*K(L'N(Q:c=cf;g7d5a6<[!TZQZO[O^UdXeuIuFrDpEW]"},
    {0x9163,L"Chef Hat","`rdpgmgXmTqMrGp@k9f6a5]0W,N*F,?0<56619-=+B*H-O0T5X6n8p;r!<k<d`d`k!<X:S5O3L1G2D3A5>8=@;D5I2N1T2X5];f=jBkFkKhOaTaW`]<]"},
    {0x9164,L"Cherry","u?p7l3b,V(N'L'K)EB@K=O<Q6O0Q,S(X'`(g*k.p1r9u@uDtJqNlRpUr\\udukrqnthv`u\\rUmQiOcP^AgErGtFuD!6V=YAWDVIYK^KcIhDm?o:o5m0h.c.^1X!EOKDP3WC\\PWOTQNULR!_YhVmYo^ocmhhmco^oYmThRcR^UXZV!_2h8n@j?b<[6U."},
    {0x9165,L"Chevron Down","L[N\\Q[fFgCfAd@aANT;A9@6A5C6F"},
    {0x9166,L"Chevron First","9e;g=g@d@9?6<5:699!c;d9c6`5^6HLGNHQ^f`gcecaON"},
    {0x9167,L"Chevron Last","UOTL?6<5:699:;MN:a9d:f<g?f!]e_gagddd9c6`5^6]9"},
    {0x9168,L"Chevron Left","HN[;\\9[6Y5W6AL@NAQWfYg[f\\d[a"},
    {0x9169,L"Chevron Right","[Q\\N[LF6C5A6@9A;TNAa@dAfCgFf"},
    {0x916A,L"Chevron Up","QAN@LA6W5Y6[9\\;[NHa[d\\f[gYfW"},
    {0x916B,L"Chevrons Down","MNQMc;d9c6`5^6NF?6<5:699:;!MgQfcTdRcO`N^ON_?O<N:O9R:T"},
    {0x916C,L"Chevrons Down Up","MFQFc4d1c/`.^/N?\?/<.:/91:4!^manclcjQWNVLW:i9k;n=nN^"},
    {0x916D,L"Chevrons Left","M?N<M:I96L5N6QHcKdMcN_=N!f?g;e9c9OLNNOQacddgag_WN"},
    {0x916E,L"Chevrons Left Right",".M/QAcCdFcG`F^6NF?G<F:C9A:!W^VaXcZcmQnNmL[:Y9V;V=fN"},
    {0x916F,L"Chevrons Left Right Ellipsis","'N(Q6_9`;_<];Z/N;B<@;=9<6=(L!BQCNBL@K=L<N=Q@R!QQRNQLNKLLKNLQNR!`O`M^K[KZMZO[Q^Q!`]c`f_uQvNuLf=d<a?aAmNaZ"},
    {0x9170,L"Chevrons Right","NOML;:996:5<6?FN6^5`6c9d;c!gOfLT:R9O:N<O?_NO^N`OcRdTc"},
    {0x9171,L"Chevrons Right Left","FOFL4:19/:.</?\?N/^.`/c1d4c!m?n;l9j9WLVNWQickdnan_^N"},
    {0x9172,L"Chevrons Up","O6L6:H9K:M<N?MN=^M`NcMdKcH!OOLO:a9d:f<g?fNW^f`gcfddca"},
    {0x9173,L"Chevrons Up Down","^F`GcFcBQ/N.L/:A9C:F=FN6!MnQmc[dYcW`V^WNf?W<V:W9Y:["},
    {0x9174,L"Chrome","r?l5h0b,\\)V(N'G'@):,05,:)@(G'N'U)\\,b0h:p@sGuNvUu\\sbplhpbs\\uUvNuG!mCoNnTj_gc_jZmPo_T`K_H\\C!N<H=E?@C>H59>2C0N.T._2c5i<!1?AZE^K`Q`Hn>j9g2_.T.N.H!DJFGJDNCRDUFYJYNYRWURYNYJYGWDRCN"},
    {0x9175,L"Church","XFYCXAU@R@Q;N9K;K@F@DCFFKGKONRQORGUG!g:f4d1S)O(J)82655:*@'D'k(o*r-u1vkvoursuovkuEuBs@!2o/n.l.F5B5o!<7N.`7`oYoYdW_S[NYI[D`DdDo<o!oEollogogB!JcKaN`P`RbRoJo"},
    {0x9176,L"Cigarette","f:a1`,^+[+Y.Z4`<aAcCeCgA!t:o1n,l+i+h.i4n<oAqCtCuA!q`t^u[uQsLpKnKkNlPoRoYlZk]n`!aQcOcM`K-K*L'O'Z)^-```c^c[aZ@Y@R!.Y.R9R9Y"},
    {0x9177,L"Cigarette Off","f:a1`,^+[+Y.Z4`<aAcCeCgA!t9o1n,l+i+h.i4n<oAqCtCuA!suusup-(*'(('*(-FK.K*L(O'R'Z)^+_.`[`pu!UY@Y@RMR!.Y.R9R9Y!oRoYnZm]o_q_t^u[uQsLpKnKlMkOmQ"},
    {0x9178,L"Circle","'N'U)\\,b0h:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp;l5b,\\)V(N'G'A);,50,:)@(G!.N0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm>j5c0Z"},
    {0x9179,L"Circle Alert","KOMQOQRNR@Q=N<L=K@!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!Q_R]QZNYLZK]L_N`"},
    {0x917A,L"Circle Arrow Down","M`Q__Q`N_L[KRUR@Q=N<L=K@KUAK=L<N=Q!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x917B,L"Circle Arrow Left","L_O`Q^Q[HR]R_Q`N_L]KHKQAQ=N<L==L<N=Q!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x917C,L"Circle Arrow Out Down Left","0C59>2H.N.T._2g9j>nHoNnTj_gc_jTnMoKrMuVu\\sbphllgpbs\\uUvNuGs@p:l5b,\\)U'N'G'@);,5005,;)@(G'N)Q+Q-P!RNOKLL.j-[+Z(Z']'r(u*v@vBuCrAo2oQQ"},
    {0x917D,L"Circle Arrow Out Down Right","Cm9g2_.T.N.H2>59>2H.N.T._2c5j>nHoPrRuOuGs@p:l5g0b,\\)V(N'G'@):,05,:)@'G'N'U)\\,b0g5l;p@sGuNvQtQqPo!NKKMLQjo[oYrZu]vrvuuvrv]uZrYo[ojQL"},
    {0x917E,L"Circle Arrow Out Up Left","@.C+C)A'*'(('*'A*C-A.2LQOQQOQL2.!_2c5j>nHoNnTj_cgZmNoHn>j9g2_.T-M*K(L'N(V)\\,b0g5l;pAsGuNvVu\\sbpgllgpbs\\uVvNuGsAp:l5g0b,\\)V(N'K)K+M-T."},
    {0x917F,L"Circle Arrow Out Up Right","o@pBrCuAv*u(r'['Y*[-j.LLKOMQQQo2!j_gc_jTnNoHn>j5c0Z.N.H2>59>2H.P-R*P(N'G(A);,5005,;)A'G'N(V)\\,b0g5l;pAsGuNvUu\\sbphllgpbs\\uVvNtKqKoMnT"},
    {0x9180,L"Circle Arrow Right","_Q`N_LQ=N<K?KAUK@K=L<N=Q@RURK[K^N`Q_!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x9181,L"Circle Arrow Up","=L<N=QAQKHK]L_N`Q_R]RH[Q_Q`N_LQ=N<L=!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x9182,L"Circle Check","IXMX[I\\G[EYDWEKQEKAL@O!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9183,L"Circle Check Big","MXQXu4v1u/r.p/NQEHAH@KAM!oRl[gc`jWnMoCm;h4a/X.T.J1A68>2G.P.U.`2c0c.b,\\)Q'K'@*5014+>'I'U)Z.e2j;qAsLuXt^rhllgr]uSuGrDpDnF"},
    {0x9184,L"Circle Chevron Down","BE@D=E=HLXNYQX_I`G_E[DNQ!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9185,L"Circle Chevron Left","XBY@X=T=ELDNEQS_U`X_X[LN!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9186,L"Circle Chevron Right","EZD^F`H`XQYNXLI=G<D?DAQN!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9187,L"Circle Chevron Up","ZX]Y_X`TQENDLE=S<U=XAXNL!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9188,L"Circle Dashed","N.V.X-X*V(M'G(D*E-G.!78=2=0<-8.23.8.<0=2=!e7j=m=o<o8k3d.a._0`2!.O.G-E*D(G'M(V*X-X.V!oNnVpXrXuVvOuGrDpEnG!8f2_0_-`.d2i8o<o=m=j!fe_j_m`odoikodoam_j`!OoGnEpDrGuMvVuXrXpVn"},
    {0x9189,L"Circle Divide","Q=N<L=K@LBNCQBR@!_Q`M]K@K=L<N=Q@R]R!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!QZNYLZK]L_N`Q_R]"},
    {0x918A,L"Circle Dollar Sign","G<B>?@=E=I>MAPEQKRKY?Z<]?`K`KeNgQeR`W`[^^[`W_R\\NXKRKRC^C`@^=R<Q7N5K7K<!RRWRYSYUYWVYRY!KKEJDICGDEFCKC!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x918B,L"Circle Dot","GOJTMUOUTRUPUMRIPGMGIJGM!NNNNNN!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x918C,L"Circle Dot Dashed","N.V.X-X*V(M'G(D*E-G.!78=2=0<.8.23.8.<0=2=!e7j=m=o<o8i2d.a._0`2!HPKTNUPUTQUNULQHNGLHHKGN!NNNNNN!oNnVpXrXuVvMuGrDpEnG!.O.G-E*D(G'O(V*X-X.V!8f2_0_.a.d2i8o<o=m=j!ef_j_maodoikodoam_j`!NoGnEpDrGuMvVuXrXpVn"},
    {0x918D,L"Circle Ellipsis","?Q@N?L<K:L9N:Q<R!QQRNQLNKLLKNLQNR!cQdNcL`K^L]N^Q`R!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x918E,L"Circle Equal","aJcHcF`D<D:E9G:I<J!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!cXcT`R<R:S9U:X<Y`Y"},
    {0x918F,L"Circle Fading Arrow Up","59:3917/32140639!=L<N=QAQKHK]L_N`Q_R]RH[Q_Q`N_LQ=N<L=!^2e7j=lAnIoQmYk]ffgiijkiqauWvMuHr>p:j2a,Y(T'M'K)K+M-W/!)B'O)Q+Q-O/D/A-@*@!,a4k6l8k9g.Y,Z*[*^!HuRuYt`qam^kQoInBm@n?p@s"},
    {0x9190,L"Circle Fading Plus","59:3917/32140639!^2e7j=lAnIoQmYk]ffgiijkiqauWvMuHr>p:j2a,Y(T'M'K)K+M-W/!)B'O)Q+Q-O/D/A-@*@!M`O`Q^RR^Q`N^KRKQ?N<K?KK?K<N?QKRK]!,a4k6l8k9g.Y,Z*[*^!HuRuYt`qam^kQoInBm@n?p@s"},
    {0x9191,L"Circle Gauge","j6j3f2SEMDGFDJDNDRFUJXNYRXUVWSYPYMXJ!QLRNQQNRKQJNLKNJ!Q'E(:,50-9*>'J'U)[.e2j<qBtMvYtcohlpbtXuQuFs@q>o>lAoLoQl[gc`jWnRoHn?k7e1].T.J0A6895B0K.U.[0^/^,]*W("},
    {0x9192,L"Circle Help","HBL@O@RAUEUHTKKPKSLUOUVQZM[K\\G[AX=S:L9F;B@AEBFEG!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!QcR`Q^N]L^K`LcNd"},
    {0x9193,L"Circle Minus","^Q`O`M]K@K=L<N=Q@R!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9194,L"Circle Off","K.S.[0b4h:lBnJoRlZm]p_r]uSuIr?m6j2b,]*T'O'E(?*>,>/A0!rvusup-(*'(('+05+>(D'K'R(X+_.e2j8n>rDtKuRuXt_rglpu!aiVnKoAl7e0\\.Q/F0A5:cg"},
    {0x9195,L"Circle Parking","@`BcEcFaGURUVT[R^N`I`D^@Y;R9C9A:@<!G@R@VAXCYFXKVMSNGN!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9196,L"Circle Parking Off","'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!XT^N`G_B[<W:R9C9A:@;:5C0N.Z0c5j>nHoNnTmZgc!5:cgZmNoCm9g2_0Z.N.H0C!R@WAYFXKVMSNGBG@!FUBU@V@`BcEcFaGX"},
    {0x9197,L"Circle Pause","JBH@F@DCDYE[G\\I[JY!XAT@RCRYS[U\\X[YYYC!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x9198,L"Circle Percent","FFGCFAC@AA@CAFCG!@YB\\F[[F\\C[AY@WAAW!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N![[\\Y[WYVWWVYW[Y\\"},
    {0x9199,L"Circle Play","D]E_F`I_^Q`O^KH<E=D@!WNJVJF!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x919A,L"Circle Plus","^Q`N^KRKQ?N<K?KK?K<N?QKRK^N`Q^RR!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x919B,L"Circle Power","KLMNONRKR<Q:N9L:K<!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!:G9O;X@^FbPcWb\\^_\\bUdNcH_B]@[AYC]L\\SXYR\\M]H\\DYAU@N@JCDBA>A"},
    {0x919C,L"Circle Slash","\\E[AY@WAAW@YA[C\\F[!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x919D,L"Circle Slash 2","'q(u+u5l;pAsGuNvVu\\sbphllgpbs\\uVvNuGsAp;l5u+u(q'h0b,\\)U'N'G(@):,5005,;)A(G'N(V)\\,b0h!g:mCoNmZgc_jTnNoHnCm:g!5c0Z.N0C59>2H.N.T.Z0c5"},
    {0x919E,L"Circle Stop","F@BB@F@VBZD\\G\\V\\Z[\\Y\\V\\G[CV@!UGVVGVGG!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x919F,L"Circle User","@IBNERKUPUUSYP\\J\\E[@W<Q9L9G;C>@D!GFHCJAP@RAUCVHUKRMMNJMHK!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZj_dgaa\\]C]?^<`:b9g2_.T.N!TnNoCm@k@fAdDdYd[d]g]k"},
    {0x91A0,L"Circle User Round","'U)\\,b0h7n@sGuNvUu\\senlhpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!=J?PCU>X;[9_6d2_.T.N.H2>95C0N.T._2c5j>nHoNnTj_fdd_a[^XYU]P`J`G_A\\<Y9R6K6E8C:?>=A!CEEAI=L<P<T=XAYEYIXMTQPRLRIQEMCI!ZmNoHn>j<i<h>bB]E[KYQYUZZ]^b_e`i"},
    {0x91A1,L"Circle X","@XA[E\\NSX\\[[\\XSN\\E[AX@NIE@AA@EIN!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x91A2,L"Circuit Board","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*![G`Dc@d<d1h1j2k5kgjjgk@k@`B]O\\RaWc\\ca`c[cU_PYNSPQROVBV>W:[9^9k4k2j1g153251]1]=Z@M@L=I:C9?:<<:>9B9F;J>MBNFNILLJMG!@BB@E@GBGEEGBG@E!VWXU[V]X\\[Z]W\\UZ"},
    {0x91A3,L"Citrus","ta;(8'5'1*-0*7(>'F'M)U+[0b5h;mAqHtPuWv^uesmoskuhvf!\\_Y`YOe[!O_G[ROR`!BV?Q=JMJ!=@A8MD=D!;57?6J9T?]HcSf^fcdi`ofijclWoJmDk>h9c5^2X/R.F09337.=3"},
    {0x91A4,L"Clipboard","B'>*<.6.2003.6.k/p3t8vdvitmqnkn9m4k1h/`._*['!<5=8?:C<Z<^9`5d5g6h9hkfndo9o6m5k5875!Y.Y5C5C."},
    {0x91A5,L"Clipboard Check","B'>*<.6.2003.6.k/p3t8vdvitmqnkn9m4k1h/`._*['!<5=8?:C<Z<^9`5d5g6h9hkfndo9o6m5k5875!Y.Y5C5C.!K`M_[Q\\N[LYKWLKXERAS@UAXH_"},
    {0x91A6,L"Clipboard Copy","B'>*<.6.2003.6.k/p3t8vdvitmqnmnck`hcgldo9o7n5m595775<5>9B<Y<\\;^:`5e5h8hHkJmInGn7m4j0f.`.^*['!Y.Y5C5C.!HXWfYg[f\\cSYoYqXrUqSoRSR\\H[EYDWEHSGU"},
    {0x91A7,L"Clipboard List","B'>*<.6.2003.6.k/p3t8vdvitmqnkn9m4k1h/`._*['!<5=8?:C<Z<^9`5d5g6h9hkfndo9o6m5k5875!Y.Y5C5C.!CLCIAH?H=I=L?NAN!`L`I]GNGLHKKLMNN]N!C^C[AZ?Z=[=^?`A`!`^`[]YNYLZK]L_N`]`"},
    {0x91A8,L"Clipboard Minus","B'>*<.6.2003.6.k/p3t8vdvitmqnkn9m4k1h/`._*['!<5=8?:C<Z<^9`5d5g6h9hkfndo9o6m5k5875!Y.Y5C5C.![X\\TYRCRAS@UAXCYYY"},
    {0x91A9,L"Clipboard Paste","Y'A'>)<.6.2003.6.k/p3t8vdvitlrnmnjkhihgmdo9o7n5m596685<5>9B<Y<\\;^:`5d5g7h@iBkCnAn7m3h/`._+](!C5C.Y.Y5!rUqScE`D]F]HgRKRHSGUHXKYgY]c]e`gcfqX"},
    {0x91AA,L"Clipboard Pen","B'>*<.7.4/12/5.9.U1W4U595775<5>:A;C<[<^9`5f5g7h9gldoOoMrNuPvdvitmqnkn9m4k1h/`._*['!Y.Y5C5C.!W\\XYYUXRVNPKMKILFN3b.o/s1u4vAq!8fKRORQSRUQX?k5n"},
    {0x91AB,L"Clipboard Pen Line","B'>*<.6.2003.6.k/p3t8vdvitmqnmnhkfiggmdo9o7n5m596685<5>:A;C<Z<^9`5e5i8l8m6l2i/e.`._*['!Y.Y5C5C.!tQuNuJtFsCm@i@fAcCSSOaOdQfTgac!XXhHlGnIoKnM_\\V`!FeFaC`?a<d=f@gEg"},
    {0x91AC,L"Clipboard Plus","B'>*<.6.2003.6.k/p3t8vdvitmqnkn9m4k1h/`._*['!<5=8?:C<Z<^9`5d5g6h9hkfndo9o6m5k5875!Y.Y5C5C.![X\\TZRRRQINGKIKRBR@UBXKYKaNdQaRYYY"},
    {0x91AD,L"Clipboard Type","B'>*<.6.2003.6.k/p3t8vdvitmqnkn9m4k1h/`._*['!<5=8?:C<Z<^9`5d5g6h9hkfndo9o6m5k5875!Y.Y5C5C.!VNXQ[Q\\N\\K[HYGCG@I@OBQFQGNKNK]H^G`IcRdUaT^R]RN"},
    {0x91AE,L"Clipboard X","B'>*<.6.2003.6.k/p3t8vdvitmqnkn9m4k1h/`._*['!<5=8?:C<Z<^9`5d5g6h9hkfndo9o6m5k5875!Y.Y5C5C.!@`BcEcNZXc[c\\_SU\\L[HXHNQEHAH@LIUA^"},
    {0x91AF,L"Clock 1","KOMQPQ[@Y=V=T>RCQ7N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B0,L"Clock 10","AD>D<G=IMQNRPQRNR9Q6M6K7KI!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B1,L"Clock 11","H>F=C=B?BBKPMQPQRNR9Q6M6K7KC!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B2,L"Clock 12","KOMQOQRNR9Q6N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B3,L"Clock 2","KPMQPQ^J`G_D\\DRIR9Q6N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B4,L"Clock 3","KONR^RaQbN`KRKR9Q6N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B5,L"Clock 4","KOMQ[X^Y`W`T^RRLR9Q6N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B6,L"Clock 5","KPT^V`Y_Z]Z[RMR9Q6N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B7,L"Clock 6","K`MaOaR^R9Q6N5L6K9!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B8,L"Clock 7","B[B_E`G_QPR9O6M6K7KM!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91B9,L"Clock 8",">R<V>X@YPQQOR9O6M6K7KL!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91BA,L"Clock 9",">K;M;O=QNRQQRNR9Q6M6K7KK!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91BB,L"Clock Alert","LP[X^Y`W`T^RRLR9Q6N5L6K9KN!KoEn;i3a0\\/V.K/E3<;4@1F/Q.\\0a3i;mApAr?q=n7j2e.^*R'K'D(=+7.23.8(C'J'Q(X*^.e2j8n=rCtJuPuWu^r`o_m]lVn!idlenbnLmJkIiJhLhb!msnpmnkminhpiskt"},
    {0x91BC,L"Clock Arrow Down","LPUUXTYRXPRLR9Q6N5L6K9KN!Bm;h4b0[.R.N/E2=86@1H.P.Y/a4g:lAnIoRoUsVuTvNuHtCp:i1`+[)V(L'F(=+31-9*>'H'S*]/f6n@sJuQuRtSqQoFn!dvfuufvdsaqagjgUfSdRaS`U`jWaTaRdSfau"},
    {0x91BD,L"Clock Arrow Up","LPTTVTWQVORLR9Q6N5L6K9KN!En=j6d1].U.L/D1@68=2E/N.V/_2f7k>nFoPpRtRuQuJtEs@n7f/]*X(R'H'C):-14+<)B'L(V+`1i9pCtNvTuVsVpToIn!qgufucfSdRaSSaRdTgWg`]`raudvfugrg]"},
    {0x91BE,L"Cloud Cog",".M.G.A2975<3E1K2R7V;XAZCfDkHnLoRmWh\\h^i`laq\\tXuRuMtHnAg=^<Y5T0M,E+=+30-5)<'G(O+U-Y1\\3]5[5X1R!UPSPQQPRLRJPGPERFUCX?X>Z>]@^@c>e>g@iCiFlFoHqKqLnQnSqUqWoWkZh]h_f_d\\b\\^_\\_Y]WYXVUWS!KZNYQYU\\VbUdRgMhJgHdG`G^I["},
    {0x91BF,L"Cloud Download","1S/N.H/?2:65<3A1G2P5T9XAZCfDlHnLoRmWh\\h^iam`q]uVvPtHqCm@e=^<Y4T0P-H+A+9,20-6)='H(P+V.Z2]4]6[6Y!A]=^=aLqNrQq_c``^][]RgRRQONNLOKRKg"},
    {0x91C0,L"Cloud Drizzle","/O.I.C1;57:3?2E1K2R7V;XAZCfDlHnLoRmWh\\h^i`m`q\\uVvPtHoAg=^<Y5T0M,E+>+6.02+8'B'F(M*U-X0\\2\\4Z5X!?\\B[CYCT@R=S<U=Z![\\_[`Y`T]RZSYUZZ!McOcR`Q[NYLZK]Ka!?nAnCkCf@d=e<g=l![n^n`k`f]dZeYgZl!MuOuRrQmNkLlKoKs"},
    {0x91C1,L"Cloud Fog","0R.L.F0>3975<2B1H2P5T9XAZCfDlHnLoRmWh\\h^i`m`q\\uVvPtGqCm@e=^<Y5T0P.I+B+:,30.5);'F(N*U-X0\\2\\4Z5X!:^9a<d]d_c``_^]]<]!Al@pCr`rcqdocl`kCk"},
    {0x91C2,L"Cloud Hail","/O.I.C1;57:3?2E1K2R7V;XAZCfDlHnLoRmWh\\h^i`m`q\\uVvPtHoAg=^<Y5T0M,E+>+6.02+8'B'F(M*U-X0\\2\\4Z5X!?`A`C]CT@R=S<U=^![`^``]`T]RZSYUZ^!MgOgRdQ[NYLZK]Ke!ClCjAh?h=j=l?nAn!`l`j^h[hZjZl[n^n!QsQqPoMoKqKsMuPu"},
    {0x91C3,L"Cloud Lightning","5W1R.L.C0=4894?2F1O4V;YB\\CfDjFmIoOnViZa^aabcdcjbn`r\\uUvOuLsFnAh=^<Y4R.K+G+>+6./3*9'A'J)R+V0\\3_8a;`<^;\\!D`DbFcOdGrIuKuMtYaX^W]M]UPUMTKQKOL"},
    {0x91C4,L"Cloud Moon","M=P9V6U;UAXGZJ_McNiOnNkSeXdZf\\h]k[rUuMvGuEqDlGfHaF]A\\;]7`2_/\\.V/R1L4G:F=DBEDHEJD!PYMSGNAK=K5L2M-Q)W'^'a(h*l/q2s8uRvWu[r^n`j`e^`[\\VZ!S`VaXdYiWmRo<o7n3l0h.a.\\2V8R=RBSFUIYK^L`"},
    {0x91C5,L"Cloud Moon Rain","O;R8V6U;UAXGZJ_McNiOnNkSeXdZf\\i]pWtOuJuFtDqDlGfHbG_E]A\\=]7`2_/\\.V/R1L4G:F=DBEDHEJD!.d.\\1W5S=RARFUHXK_L`T`XcYfYiVoXsZs]p_m`h_b[\\VZPYNTJPCL=K8K2M.P*U(Z'c)j+m-n0n1l!:q=r?p@g=d;d9f9o!HuLuNsNkLhIhHjGr"},
    {0x91C6,L"Cloud Off","t^vXuQsMnHgD^D\\?X:O4H2D3D7Q=UAXHZJeKkNoToYm^narb!rvusup-(*'(('*(-27-=*A(H'M(U)Y+]0c7h?jfjpu!Dd=c7`1Y.S.M/G2A7<_d"},
    {0x91C7,L"Cloud Rain","/O.I.C1;57:3?2E1K2R7V;XAZCfDlHnLoRmWh\\h^i`m`q\\uVvPtHoAg=^<Y5T0M,E+>+6.02+8'B'F(M*U-X0\\2\\4Z5X!=mAnCkCUBS@R=S<U<k!Zm^n`k`U_S]RZSYUYk!LuOuRrR]QZNYLZK]Kr"},
    {0x91C8,L"Cloud Rain Wind","/O.I.C1;57:3?2E1K2R7V;XAZCfDlHnLoRmWh\\h^i`m`q\\uVvPtHoAg=^<Y5T0M,E+>+6.02+8'B'F(M*U-X0\\2\\4Z5X!5l9n<lFSGQEOBO@P6j!RlUnXlcScQbO_O]PRj!RXOVLXAqAsCuEuGtRZ"},
    {0x91C9,L"Cloud Snow","/O.I.C1;57:3?2E1K2R7V;XAZCfDlHnLoRmWh\\h^i`m`q\\uVvPtHoAg=^<Y5T0M,E+>+6.02+8'B'F(M*U-X0\\2\\4Z5X!CZCXAV?V=X=Z?\\A\\!`Z`X^V[VZXZZ[\\^\\!QaQ_P]M]K_KaMcPc!CiCfAd?d=f=i?jAj!`i`f^d[dZfZi[j^j!QpQmPlMlKmKpMrPr"},
    {0x91CA,L"Cloud Sun","L4O4Q3R*O'M'K)K1!;==;<7622215279=!_;c=e<k6j2h1e2_9!`M_I]DY@U>P=L=F?DADCFEOCVFYKYR[S]T_R!uOuMrKjKhNiQkRsQ!Vu]p`j_b[\\VZPYNUJPDL@K:K5L0O+T(['b(f*l/q5t9uRv!7n3l0h.a.\\0X3T8R=RDTIYK_N`S`VaXdYfXkVnSo<o"},
    {0x91CB,L"Cloud Sun Rain","M4Q4R1Q)N'L(K*K3!;==;<7622215279=!_;c=e<k6j2h1e2_9!`L^F\\CY@U>P=L=F?DADCFEOCVFYKYR[S]T_R!uOuMrKjKhNiQkRsQ!.b/Z2U9R?RBSGVIZK_L`T`XcYhYkVnWrYs[r_n`j_c\\]WZPYNTJPEM@K8K2M,S)W']'e+m.n1m1j/f!;r=r@o?f<d:e9g9p!IuLuNrNjKhHiGkHs"},
    {0x91CC,L"Cloud Upload","0R.L.F0>3975<2B1H2P5T9XAZCfDlHnLoRmWh\\h^i`m`q\\uVvPtGqCm@e=^<Y5T0P.I+B+:,30.5);'F(N*U-X0\\2\\4Z5X![c_c`_QONNLO=^<`?cAcKZKoLqNrQqRoRZ"},
    {0x91CD,L"Cloudy","vGs@p<j9b9^2V,O+E,A-<2876<1@+F(N'S(],e/i6n:pCrbriqloqktev_u[tWqRnOiLeK^K[EXAP<G9>9C4G2L1Q2U4Y7]?^?i@lAnDoIqJuI!Dk<j6g1b.[.T/M1J6E<AC@F@MBSFUIYQ\\RfRlVnZo^ncjhfjbk"},
    {0x91CE,L"Clover","-N+V,[0`5c(p'r(u*v-u9h=nBqHrNoTrYr]pamchccgckbn`q\\rUoNrIrDp?m<h:c9c6b1`.\\,U*N-I+D+?,<0:4992:0<-?+F+J!SNb@f@iAkCkHhNkSkWjZg\\d]`[!B=@:@6B3E1I2N5S2W1Z3]6]9[<NI!IN<[9]5\\3Z2W2T5N1H2C4A6@;@![`]b]fZjWkSkNhIkEkBj@f@cA`NS"},
    {0x91CF,L"Club","7A1D,I)N'U'\\*b.g3k9n@nFmKjKsNvQsRjYn`ncnljsbu\\vXuRtNnFeAe;b2^-Y*S'M'G(A+</957;!^D_FeHiKlOnSoXn]jcffbg[gVfQ`N_L`FeBg=h6f1a.].X/Q1M5I>E>:A4E1I/M.T/X1[4^:_>"},
    {0x91D0,L"Code","'M(Q=f@gBfCdBa/NB;C9B6@5=6!uOuL_6]5Z6Y9Z;mNZaYdZf]g_f"},
    {0x91D1,L"Codepen","O'L'(?'B'[(]LuNvt^v[vBu@!R0lB`JR@!K@<J0BK0!6N.T.H!K]Kl0[<R!`Rl[RlR]!oHoTfN!NWBNNFZN"},
    {0x91D2,L"Codesandbox","n7R(O'K'/7,:+=*],b0fItMvSumfpcr_r@q<!O?^6h<NJ5<>6M>!E2N.W2N8!kAkL\\U[X[hRnRP!k\\j`bdbYkT!AhAV@U1L1AKPKn!3`1]1T;Y;d"},
    {0x91D3,L"Cog","<,:-9/;44;/9-:,<,>1A.K)K'N)Q.R1[,^,b/d4a;h9m;p>pAkKnKsMuOuQsRn[k^pbpdmahhamdpbp^k[nRsQuOuMsKnKkAp>p;m9h;a4d/c-a,^,[1R.Q)N'K)K.A1>,!FHDKDNDRFU?b;_6W5N5J8A?:!E7N5S5[8_;dAfEgKXKVHSEPDLD!gRd[b_[dSgNhEfLYPYSWVUXR!LQJNKLNJQKRNQQNR"},
    {0x91D4,L"Coins","'E*M-P3U<XEXMUPSUMXDX;U3P-M*D';'3*-0*3'<!/924709/@.F/L2P7Q9R@QFPILNFQ@R9Q7P2L/F.@!=H?JAJCGC9B6@5;699:;<<!T`TcVeZddZeXdU`R]S\\U]X!jPnWo_mdhjdm_oVnPjKaGaEcEeGiKnNqTt\\u`uftmorjucv\\tUqNlIfEbFaHbK"},
    {0x91D5,L"Columns 2","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!K1Kk4k2i1g1441!g1j3k5kihkRkR1"},
    {0x91D6,L"Columns 3","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!G1V1VkGk!@k4k3j1h152341@1!h1j3k5khjjhk\\k\\1"},
    {0x91D7,L"Columns 4","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!K1KkAkA1![1[kRkR1!g1j3k5khikbkb1!5k3j1g1441;1;k"},
    {0x91D8,L"Combine","B'.'+)'.'@(E,I0J@JEIIEJAJ1I,E(!@.C/D1D@CB@D2D/C.@.2./2.!X.Y2Y@WCSERGSJVJYJ\\H_D`@`1_,\\*Y(V'S(R*S,!m.o2o@mChEhGiJkJoJsGuDv@v1t,r*o(k'i(h*h,!2`/^.\\.U-S*R(S'U'\\)`,d2g?g9m9p;r?qIfJdIa?W<V:W9Z?`!YSTVR[RmTrXt\\vmurstpvku[sVpSmR!lYn[o]oknmko]oZnYkY]ZZ]Y"},
    {0x91D9,L"Command","@G@V8V3W/Y+_*d+g-k0o4q8r=qAoFhG\\V\\VdWiZn_qdrgrkpomqhrdq_o[hV\\V\\GdGiFnBq>r9r6p1m.h+d*],Y0V4V@G@F6E2B.>+;+6+2,.0+4*9,?0D4F!@@7@4>2;19346291=3@7!GGVGVVGV!@\\@e>i;k9k4i2f1d3_7\\!\\9^4a2d1i3k6k9k;i>d@\\@!\\\\e\\i_kdkfiidkak^i\\e"},
    {0x91DA,L"Compass","IBEEBI<\\<_>a@aSZWXZTa?`=\\<!TQRTDXIJXD!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91DB,L"Component","?6?9LFNGQF]9^7]4Q(N'L(!N?F7N/V7!'M(Q4]7^9]FQGNFL9?7>4?!7V/N7F?N!VMWQc]f^h]uQvNuLh?f>c?!fV^NfFmN!?d?hLuNvQu]h^f]cQWNVLW!NmFfN^Vf"},
    {0x91DC,L"Computer",":'7(4*202B3E7I<J`JeIiEk@k0i,f(`'!a.c/d2d@bC<D:C9B829/:.!BfCdAa9`6c6e7g@g!1R-S*U(X'['m)r-u1vkvqtuovkuZsVoSkR!lYnZo]ollo2o/n.l.\\0Y!ffgcd`N`LaKdLfNgdg"},
    {0x91DD,L"Concierge Bell","X4X0W.G.E/D1E4G5K5K=C>>A9D3L0R.Z*\\'`'h*m.nonrntlvhu`r\\nZlQgH^AY>R=R5U5!6T;LAGJDSD[GbLfTgY5Y!.h.b/`2`k`naodnh"},
    {0x91DE,L"Cone","T+R(N'J(H++d*g+j-m1p9sBuTu_thrnnqjrgqd!7]N.f]ZZNYBZ!1g4e:bCaN`YabbhekghjblYnNoCn:l4j2i"},
    {0x91DF,L"Construction","?-<*:+9.95,5*7(9'<'R(U*W,Y9Y9o:q<r?q@o@Y]Y]o_rardodYpYsWuTv<u9s7p5d5d.a+_+]-]5@5!]<o<oM!?R.R.A!2<><URHR!T<jR^RH<"},
    {0x91E0,L"Contact","C*B(?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!i5k7k9kkjmhodocibf`c\\aC`>b;d9i9o4o3n1k192655!@j@iCgZg]j]o@o!@MBRGWLYQXVWZR\\M\\HZCV?P=K=G?BC@H!GHIFLDQDTFUHUMSPQRLRIPGM"},
    {0x91E1,L"Contact Round","C*B(?'=)<.1/-2+5*9*k,p/t5vgvltpqrkr9q4n0k/`.`)^'['Z)Y.C.!=R?WC\\>_;b7i5o4o2m1k192655i5k7k9kmiogoeiab^_Y\\\\Y_U`N^E\\CW?T=N<K=E?@C>H<N!DJFGJDNCRDUFYJYNYRWURYNYJYGWDRCN!>iBdHaN`Q`TaZd^i`o<o"},
    {0x91E2,L"Container","u;q6Z(U'Q(+>)A'F'^(b+fBtGuKtq^t[vVv?!RSRhJmJW!`K``YeYO!oBoVmXg\\gG!/`.^.JDWDm!T.W.m<GQ0C"},
    {0x91E3,L"Contrast","KeMgRg[da^d[gRgIeEa>[9R6M5L6K9!U=Z@^E`K`N_U\\ZW^R`R<!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91E4,L"Cookie","?DBEDDEBD?B>?\?>B!@):,50,:)@'G'N(V)\\,b0h:p@sGuNvUu\\sbpgllhpbs\\uVuMsKlKfHcDc@c<b9Z9T6Q2Q.R*P'N'G'!J1M7Q<V?\\@^HbMgQnRmZgc_jTnNoHn>j5c2_.T.N.H0C59>2C0J.!MQOQQPQMOKMKKMKP!:X<Y?X@U?S<R:S9U![^^^`\\`Z^X[XZZZ\\!IcLcNbN_L]I]H_Hb"},
    {0x91E5,L"Cooking Pot","Y/W*R'N'D)A,>0>4?91=/>.A0C2Cl5n2n/k.Z2!D3G0P.R/T4E7!uQuMrK*K(L'N)Q.R.k/o3t9vdvitmqnmnRrR!hkfndo7n5m5k5RhR"},
    {0x91E6,L"Copy","0Y.W.U.2./2.V.Y/Z4]5_4`1_-\\*Y(V'1'-(**(-'1'W(Z+^._2`4^5\\3Z!E=B>?@=E<k=n?rBtGvkvnurstpvkvGuDs@p>k<!kCnEoGoknmkoGoEnCkCGDEGC"},
    {0x91E7,L"Copy Check","0Y.W.U.2./2.V.Y/Z4]5_4`1_-\\*Y(V'1'-(**(-'1'W(Z+^._2`4^5\\3Z!UdXcfTgRfOdNaOU[OVLWKYL[Sc!E=B>?@=E<k=n?rBtGvkvnurstpvkvGuDs@p>k<!lCnEoGoknmkoGoEnCkCGDEGC"},
    {0x91E8,L"Copy Minus","0Y.W.U.2./2.V.Y/Z4]5_4`1_-\\*Y(V'1'-(**(-'1'W(Z+^._2`4^5\\3Z!f[gXdVNVLWKYL[N\\d\\!E=B>?@=E<k=n?rBtGvkvnurstpvkvGuDs@p>k<!lCnEoGoknmkoGoEnCkCGDEGC"},
    {0x91E9,L"Copy Plus","/Y.W.U.2./2.V.Y/Z4]5_4`1_-\\*Y(V'1'-(**(-'1'W(Z+^._2`4^5\\3Z!WfZg\\e\\\\e\\gYeV\\V\\MYKVMVVMVKYM\\V\\Vd!E=B>?@=E<k=n?rBtGvkvnurstpvkvGuDs@p>k<!lCnEoGoknmkoGoEnCkCGDEGC"},
    {0x91EA,L"Copy Slash","0Y.W.U.2./2.V.Y/Z4]5_4`1_-\\*Y(V'1'-(**(-'1'W(Z+^._2`4^5\\3Z!gNeKaLLaKdLfNgQffQ!E=B>?@=E<k=n?rBtGvkvnurstpvkvGuDs@p>k<!lCnEoGoknmkoGoEnCkCGDEGC"},
    {0x91EB,L"Copy X","/Y.W.U.2./2.V.Y/Z4]5_4`1_-\\*Y(V'1'-(**(-'1'W(Z+^._2`4^5\\3Z!dggegc^YgOfLcKYTOKLLKOTYKcLfOgY^af!E=B>?@=E<k=n?rBtGvkvnurstpvkvGuDs@p>k<!lCnEoGoknmkoGoEnCkCGDEGC"},
    {0x91EC,L"Copyleft","D]J_R_Y]]X_R_J]DX?R=L=G>ABAFDGKDOCSDWHYMYQWTSXOYKYEUBUAYB[!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91ED,L"Copyright","SXOYKYFVDQCMDJHEMCSDWGZG\\E[BX?R=L=G>BA>G=O>U@YD]G^L`R_V^[[\\Y[VYU!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x91EE,L"Corner Down Left","gMeRbT_U9VFHFEBD/W.ZAmCnFmFj9\\]\\c[hXlSnKn1m/k.i/h1"},
    {0x91EF,L"Corner Down Right",".K/Q2V7Z:[@\\c\\VjVlXn[mnZmW[EYDVFVHcV@V<U9S6P5M514/1.//.1"},
    {0x91F0,L"Corner Left Down","R.L/G2C7A:@@@c3V0V.X/[BnFmX[YYXWTVGcG@G<I9L6P5k5m4n1m/k."},
    {0x91F1,L"Corner Left Up","E.A//A.C/F3F@9@]AcCfIlNnlnnklhPgLfHbG\\G9TFXFYCXA"},
    {0x91F2,L"Corner Right Down","M5P6S9U>VcHVEWDZWmZnm[nYmWjV\\c\\@[:X5S0K.1.//.1/415"},
    {0x91F3,L"Corner Right Up","iFkGmFnCmA[/Y.W/EADCEFHFV9V\\TbPfMg0h.k/m1nKnQmTlZf\\_\\9"},
    {0x91F4,L"Corner Up Left","F4G1F/C.A//A.C/FAXCYFXFT9G\\GbHfLgPhljnmmnknRmLlIfC_@9@"},
    {0x91F5,L"Corner Up Right","nEmA[/Y.V0V3c@@@:A7C1I.N.l1n4l5P6L:H@GcGVTVWYY[X"},
    {0x91F6,L"Cpu","F)E'B'@)@.5/2003.7.@)@'C)F.G.V)V'X'Z)\\.\\.f1k4m6n@n@sBuEuFsGnVnVsXuZu\\s\\nfnklminfn\\s\\uZuXsVnVnGsFuEuBs@n@n6m4k1f.\\.\\)Z'X'V)V.G.!f5g7h9hdgfdh9h6g5d596695!E@BC@F@VBZD\\G\\V\\Z[\\Y\\V\\G[CV@!UGVVGVGG"},
    {0x91F7,L"Creative Commons","'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N!E@@A;C7F5L6Q8V<Z@\\E\\H[JXHUBV@U=R<P<L?HBGGHJFIB!^@YATCQFOLOQQVUZZ\\^\\a[dXbU\\VYUVRUPVLXH\\G`HcFbB"},
    {0x91F8,L"Croissant","C6B-?);'5'2)/,-1,7)9'<'B(I+O.T-Y.`3f7j=nCpIoOsXu]uatdsfpnorltivdu`s]oZfYcUZQZNWHRDKCG:!2O.E.@/=2<A<EE!436.:.<0<535!XW`[`]`k_n]oWnRmMj!KINJQLSQGgFiCi?h;e7a5]3Y4W6U!g`naodnfmhgi"},
    {0x91F9,L"Crop","5<6`8c:f>g`gasdvgsggsgvdsag`g@f<d8a6]5<5<)9'6)55)6'9)<!@`=`<]<<\\<_=`@``"},
    {0x91FA,L"Cross","K'E(A-@1@@0@,A)D'I'S)X.\\@\\@mBrEtHuSuXs\\n\\\\m\\rZtWuTuIsDnA\\@\\1[,X)U'!K.R.U/VCWFYGlGnHoJoRmUYVWWVYVlTnRoJoGmGYFWCV1V/U.R.J/GCGFFGCG1H."},
    {0x91FB,L"Crosshair","N'G(@):,05,;)A'G'N'U)\\,b0h:p@sGuNvUu\\sbphlpbs\\uVvNuGs@p:h0b,\\)U'!K9M<O<Q:R.Z0_2g9mCnHoKcK`NcQoRmZj_gc_jTnRoQcN`KcKoCm>j9g2_.T.R9R<O<M:K.K0C2>95C0K."},
    {0x91FC,L"Crown","?A.4*3'6':1^4b8dfcibk_u:u7s4q3n4]AR-P+M+J-!:G?HDFN3XE[H^HaGn=d]8]/=!irjpjmgk5k3l2o3q5r"},
    {0x91FD,L"Cuboid","t;q7Z(U'Q(,>)B'G'](a+eBtGvLuq^t[vUv@!GQ1CU.W.l<!oBoUnWJnJW!/_.].IDWDm"},
    {0x91FE,L"Cup Soda","Z-\\*Z'Q'N*K<5<2?3B6C<n>rCuFvXu]s`ngCjBk@j=g<R<U.!`C]WVWIT?U<C!@[J[T^\\^ZmVoFoDnBk"},
    {0x91FF,L"Currency","0+-+*.+05:0C.N0Y5b+l*o+q.r0q:gClNnYlbglqorqqroqlgblYnNlCg:q0r.q+o*l+b5Y0N.C0:5!6E;>A8E6N5W6[8b>fEhNfWd[_bWfNhEfAd;_6W5N"},
    {0x9200,L"Cylinder","r4o/h+_(T'H'=(4+..,1*5*g,k.n4r=tHuTu_thrnnqkrg!4?BBNC_Bk>khhjblYnNo>m7k2i1g1>!1542:0C.N.Y.b0h2k5h8b:Y<N<C<::4826"},
    {0x9201,L"Dam","*5'7(;*<5<5D)D'F'H*J5J5R)R'T'W*Y5Y5`)a'd)g5g6n8p:rKrMqPpQmQjVk[jgdldqgufvctap^k]c^YdUdPbOSTUZU^TgNlNsRuPvNtLqIiGcIYNTNQLMIJ0G,D*:+8,6/55!C1Kk<k<1"},
    {0x9202,L"Database Backup","4?BBNC_Bk>lFoHqGrDr4o/h+_(T'H'9)0-,1*5+j/n4r<tFuHrGo7k1h1W8Z?[B[CYBU7R2O1>!2471>/N.Y.b0h2k5h8b:Y<N<C<::2615!M`]`__`[^ZVYZV^TbSfTlXn\\obmhilen_oYmShQhOjOmTq[uavgtoptiv`u\\sWqSlOeM^MWPRUQMNKLLKNK]"},
    {0x9203,L"Database Zap","4?BBNC_Bk>lBpCr@r5q1l-d*Z(N'C(8*0--/+2*5*g,l.n3q>tKv[u\\qZnLoBn7l1h1W=[J\\X\\Z[[XYUDU<T4Q1N1>!2471>/N.Y.b0h2k5h8b:Y<N<C<::2615!abddlddrfuhujtvau^t]j]qPrMpKnKlLa^``"},
    {0x9204,L"Delete","G2C2@4)I'N(S@hDjkknjrhtev`v<u9s6p3k2!k8n:o<o`nbldFd.NF9!d\\gZgX^NgEfAc@YIO@LAKETNKXL[O\\YSa["},
    {0x9205,L"Dessert","W,R'L'I(E,</72.;)E'K'R(V,[/c2h:o>qHuTu^rcojgmcq[tWuTuLtFn;f2a/!D3F8I;M<P<U:W6Y3b8i?kCnMoRnTkVhTgRgKcF^DYDVFSKR^P`M`J]JNJJEE@D;E7I5L5R4T1V/U.R.M/H4?;8!J1L.O.R/R2P5N5K3!3\\8Z;W=L?JAKDND]EbHeKgNgRfVdXaY]YNZK]J_K`MaSbWe[i\\ec_iWmNoEm>i7c5`"},
    {0x9206,L"Diameter","+7,;(C'I'U+`.e7nAsMvYtbperjrmppnqkrhpbtYuSuHq<j3f/[)O'I'C(;,5*0,-.+1!2?5@:>^c]g]kWnRoIn?k7e1].T.J/E!>:@5?1E/J.T.Y/a4i;k?nIoRnWk]g]c^!1441619496694916!degdidkgkihkekdh"},
    {0x9207,L"Diamond","*F(I'M'Q)UFsLuQuVssVuPuKsFV*P'K'G*!/JK/O.R/mJoOmRRmNoJm/R.N"},
    {0x9208,L"Diamond Minus","^Q`O`M]K@K=L<N=Q@R!*F(I'M'Q)UFsLuQuVssVuPuKsFV*P'K'G*!J/N.R/mJoNmRRmOoJm/R.O/K"},
    {0x9209,L"Diamond Percent","GFHDGBDABBADBFDG!BWDZHZZH[EZCWBUCCU!*F(J'N'Q)UFsIuMvRuWrsVtSuOuJrFV*S(O'K'G*!K/N.R/mJoNmRRmOoJm/R.O/K!Z[[XZVXUVVUXV[X\\"},
    {0x920A,L"Diamond Plus","K^N`Q^RR^Q`N^KRKQ?N<K?KK?K<N?QKR!*F(J'N'Q)UFsIuMvRuWrsVtSuOuJrFV*S(O'K'G*!K/N.R/mJoNmRRmOoJm/R.O/K"},
    {0x920B,L"Dice 1","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!PQQOQMPKMKKMKOMQ"},
    {0x920C,L"Dice 2","ZF\\E\\BZ@X@VBVEXF!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!F[GYFWCVAW@YA[C\\"},
    {0x920D,L"Dice 3","_B`@_=]<Z=Y@ZB]C!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!QQRNQLNKLLKNLQNR!B_C]BZ@Y=Z<]=_@`"},
    {0x920E,L"Dice 4","BBC@B=@<==<@=B@C!_B`@_=]<Z=Y@ZB]C!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!C^C[AZ?Z=[=^?`A`!`^`[^Z[ZZ[Z^[`^`"},
    {0x920F,L"Dice 6","BBC@B=@<==<@=B@C!`A`?^=[=Z?ZA[C^C!COCMAK?K=M=O?QAQ!2+-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*5*!i1k3k5kgjjgk5k3j1g152351!`O`M^K[KZMZO[Q^Q!C^C[AZ?Z=[=^?`A`!`^`[^Z[ZZ[Z^[`^`"},
    {0x9210,L"Dices","[;\\9[6Y5W6V9W;Y<!tIvCt=`*](X'S)D7E;H<V/X.Z.\\/n@oCnF`T`WbXfX!gEgBe@c@aBaEcFeF!IXJUISGRESDUEXGY!0D*F(I'M'k'n)r,t1vNvRuUsWpYkYNXKVHSEPD!PKRLRNRkQmNo2o/n.k.N.L2J!<e<c:a7a6c6e7g:g"},
    {0x9211,L"Diff","KaNdQaRJgJjIkGjEgDRDR.Q+N*L+K.KD5D3E2G3I5JKJ!jqjmgk5k3l2o3q5rgr"},
    {0x9212,L"Disc","DPESHVLYPYSWVUYPYMWIUFPDMDIEFHDL!JNLKOJRLROPRNRKP!'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'N'G(@):,05,;)A'G!.H2>59>2H.N.T._2c5j>nHoNnTj_gc_jTnNoHn>j9g2_.T.N"},
    {0x9213,L"Disc 2","=Q?WC\\K`Q`W^\\Y`R`K^EY@R=K=E?@C=K!CLEIIELCPCTEXIYLYPXTTXPYLYIXETCP!QQRNQLNKLLKNLQNR!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x9214,L"Disc 3",";Q>EB@B>@<==8C5L6P8R!DPETIWMYPYTWWTYPYLWITEPDLDIEEIDM!KMMKPKRMRPPRMRKP!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!bL^WZ\\Z_\\```eYgQfLdK"},
    {0x9215,L"Disc Album","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!QQRNQLNKLLKNLQNR!9R<YA_FbJcRcYa_\\bVcRcKaD\\>V:R9K9D<>A:F9J!@IECI@N@S@XC\\I]N\\SXYS\\N]I\\CX@S@N"},
    {0x9216,L"Divide","G:J>M?O?T=U:U8R3P2M2I4G7!N9N8N9!jQjMgK5K3L2N3Q5RgR!GeJjMkPkThUeUbR^O]M]H`Gc!NdNdNd"},
    {0x9217,L"Dna","=W@VATARZQcOkLqIuEuCs@nBk@hBhEiFcHaF^E[H[JBK9M1P,S'W'Z*\\.Z1\\4Z4V:T!FZD[D^IcFi=a;a9d:fBn@rAuDvFtLmOeQ]P[NYLZJ[HZ!a<c:c7Z.\\+\\)Z'W'R-N5L?LBNCQCRAUCXBX?T9V4^;"},
    {0x9218,L"Dna Off","`<c:c7Z.\\+\\)Z'W'S,P2M9M<TCXBX?T9V4^;!k@hBhEiFfGcI`F\\F[I\\KaOcPmLuEuBt@q@nB!uuvrup-(*'(('*(-FK9M1P(V'Y([+\\.Z0\\3\\5Y4V7U9T<V>WAUARMRpurv!JoNiPbO`IZGYEZD]E_IcFi=a;a9d:fBn@qAuEu"},
    {0x9219,L"Dock","1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!.<.7/525k5n6o9o<!oCodnfmg2h/g.f.C!f_g[dY9Y6Z5]6_9`d`"},
    {0x921A,L"Dog","nNrLtIuEs>p6l/g,c*^*Y,U/S2J2F-@+:*6,2/-6*>)E*J,L/N.V/\\0a2f6i:m?oHrTrYqbmgilbn]nW!/F2=5692;1>1B3D4E8G9N8V9X8Y5[3a1d2i6l=nFjHeGbE_?\\>Z?YC]JaMgOhVg[db_gWjNkEj=g8b5[5V6O<MAJECD?@?<E6H3H0G!=ZAZCXCTAR?R=T<W!ZZ][`X`T^R[RZTYW!NdQcT_T\\RZKZH\\I`Lc"},
    {0x921B,L"Dollar Sign","E2=4986>5D8J=OCQKRKd9d6e5g6j9kKkKsNvQsRkZk_idef`g[gXcP\\LRKR8`8c7d5c3`2R2Q)N'K)K2!WR\\S_V`[`^]bZcRdRR!EKAJ=F<B=>?;B9K8KK"},
    {0x921C,L"Donut","lDjChAg:`8]5\\1^,]*V(P'E(:,50.8+='H'S(Y-c0h:pDtJuUu[s`qijnfs\\uQtErC!V/V6Z;\\=a?bDfHjJnJnUmZhbai]kTnOoFn=j9g3`0\\.S.I/E3<68>2F.K.U.!@PBUEYK\\P\\U[YW\\Q\\L[GWCQ@L@GBCE@K!GMHJJHPGRHUJVPURRUMVJUHR"},
    {0x921D,L"Door Closed","g8f5d2b/^.@.</9074585h)h'k(m*nrnumujshgh!<9=6@5\\5`6`9`h<h!SQURXQYNXLUKSLRN"},
    {0x921E,L"Door Open","g9f3b/^.T.P+L)H):-5/33272h)h'k(m*n5nNuSsUnrnumujshgh!^5`7`9`hUhU5!Nn8h96;3J0M0N3!EQGRIQJNILGKELDN"},
    {0x921F,L"Dot","HLHQJTLUOUQUTSUQUNULSIQHNHLHIJ!OOONOO"},
    {0x9220,L"Download","Q-N*L+K.KQ=D:E9G:IL[N\\Q[cIdGcE_DRQ!kiikgk4k3j1h1X.V+X+k.o3rgrkqpnrirYpVmVlX"},
    {0x9221,L"Drafting Compass","D7F<;P6K3K1M2Q8U+m+p,r/r1p>YD[K\\U\\\\ZbWhSkPjLhKfL\\STUKUASL?P?WJZK\\I\\FV<X8Y5W0U-R+N*I,D1!K4M1P1R4R6P9M9K6!f]d`dblpnrprrprmj_"},
    {0x9222,L"Drama","Y:Y7W6T6R7R:T<W<!g:g7e6c6a7a:c<e<!t/o+e']'T'J+G-D1D:7?/D*I'O'R(W.`4g?qDsJuNuUtXq[n]i^cdbg_k[oVtHu@v5!FHDIDLFNGNKVGWCYA]A`CbEaI]M]O\\R_WbUjSmPnKnGm>h3].S.O1K7G>CDA!kMfWa\\^][]VZQSLGJ5L1Q/].h/m1o5n?!]EWCUDTGUIXK]LbJeGdDbC!>S>Q<O9O7Q7S9U<U"},
    {0x9223,L"Dribbble","'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!\\;R@G.N.T.Z0c5!@1LB<E/G2>95!.NEKOHROEV?Z6d2_0Z.N!UV[lZmNoHnCm;hC_OX!ai[TbSnTj_gc!YNUF_Ah:mCoMbL"},
    {0x9224,L"Drill","YCcCeAg<s<u:u7r5g5g2d0a.Y.W*S'1'-(**(,'0'B(E*H-J1J+a(c'f(l*q.t3uGvLtNpMeLbIa@`BYLYOWQSRJWIXF!?J:`2`8J!KJKRDRFJ!`5`<Y<Y5!R.RD2D/C.B.2.//.2.!GgGo2n/k.g"},
    {0x9225,L"Droplet","NvXtaoghickYiQgLcG[?W:S3Q,O+K,H5D=9G6L3Q2Y3c9l@qDt!NoGmCl=g:a8Y9S;O>KIAN8TA^KaOcSdYca_gYlVm"},
    {0x9226,L"Droplets","=aC`J[MUNOMJKGB<?4<3947:5>-G+K*O,V1]6`!:Z7Y4V2S1N3I<?EIGOGSCX>Z!R=U8[AgMjSkYk_hdcj^mXoSoKlEhAiAlGrNuVv]uasjmpdrYqQnLjGb?^:Z3X,V+S,M:N=P>"},
    {0x9227,L"Drum","+'(('+05*;'@'C'`(e-l1o;sAtNv[taskoplueuavCu@s<l5u+u(r'p(f2[/N.A/72!1R9U9k1g.b.O!@WKYKo@m!RY]W]mRo!dUoOo`mdkgdk!GJIIJF<7B6N5Z6`7RFRHUJXIg:k=nAnFmHhL_PZQNRBQ=P4L/H.F.A1=5:EI"},
    {0x9228,L"Drumstick","^\\\\W]T`McJhGkGqHrHtFv>u6r0o-i)b']'V)N,G2B9>@=H=P7V0V+Y'^'e*j/n3s7u<uAtDpGkFfM_T`[_!@VF\\?d@i?m=n9o6m3h/e.c.`/^2]9]!SYKXGUDQCIF?L6U0^.f/k2m6o;n@k@fAaC\\GYKWPVUVY"},
    {0x9229,L"Dumbbell",",)**),*.,1(7'<)B-E+I*L+P-S3V9V<TFJRWI`GcFjIoLqPrSrWo[t`vfukpossssopkufv`t[oWrSrPqLoIjFcG`IWRJFT<V9V3S-P+L*I+E-B)='7(1,.*!7O4P2O1K9C9?6=2?0?-<.9:-=.?0?2=6?9C9J1N2P4O7!bo_o^m]j_f]cZdRkNjMfeNfMhMkNkRdZc]f_j]m^o_obnd"},
    {0x922A,L"Ear","JBL>P<T>VCXE\\D\\A[;X8U6N5H8D>DEFHJJKLIOEQDSDUFWJVNUPRQOQKPG!=;A5F0L.P.W/]2a7d>cGbL_OR\\OaNiKmGoBn?m=j;c8b5e6k;rBuHuMsRpTkVbW`dTgOjHkBj=g4a-Y(P'F)B+<0946=5C7E:E<C"},
    {0x922B,L"Ear Off","K.R.W/[1a6c=dBcH`PcReRiKkBj;f2b-]*S'M'F)A+?/A1C2!T=WDYE\\D\\?Y9T6P5N6M8M;!6;5B6D:E<C<AINDPDRETIUNSTYP_MjKmHnEoAn=j;c8b6c5f6k;r?tEvHuMsSmUiVbY^purvuuvrup-(*'(('*(-"},
    {0x922C,L"Earth","r>l5h0b,\\)V(N'G'@):,05,:)@(G'N'U)\\,b0h:p@sGuNvUu\\sbplhpbs\\uUvNuG!96;<>@BBIDMNPPSQXQ\\O_L`FbDmCoNnV_VYXW[V_VnNoNdM_H[BY@X@V?N<J7G.G2>!j_cg\\k\\`^]`\\k\\!Cm9g2_.T.N6N7O9Q9Y;\\>_E`GbGn!i<`=]?ZCXIVKTKRIQCN?J=D<A:@6@1H.N.Z0c5"},
    {0x922D,L"Earth Lock","n0l+g'b'_(\\*Y/Y5U7R;RHTLYNoNqMtLuHu;s7n5!`1b.f.h1h5`5!o<oGYGY<!96;<@AECIBJ@J>C;A9@6@1I.P-Q+Q)O'H'B)<+23+=(C'J'Q(W*^1h:p@sFuMvTuZteoiknetZtXrV`V[WW[V^VnNoNbL]H[BY@X@V?N<J7G.G1@3<!hbai\\l\\`^]`\\l\\!>j9g2_.V.N6N7O9Q9Y;\\>_E`GbGn"},
    {0x922E,L"Eclipse","N'G(@):,05,;)A'G'N(V)\\,b5l;pAsGuNvVu\\sbplhpbs\\uUvNuGs@p:h0b,\\)U'!G.D9DCHLLQTV]YgXnUj_cgZmTnNoHn>j9g2_.T.N.H2>59>2!oMfR^RWPQLLEJ>K7L3P.Z0_2g9mCnH"},
    {0x922F,L"Egg","NvUu\\saofkiek`mTlHh=d7].Y*T(O'I(D*?.875=1H0T1`4e7k;o@sGu!NoHnCl?j<f8^6T7J9D>;D3H0N.U0X3_;dDeJfTe^`f]jYlTn"},
    {0x9230,L"Egg Fried","+A,N(X'^'d,k2q6s?uHuNsWm_lhjoet]uWuMrEnAb:W-P)K'@';(4,00,7+;!1A2954:0=/E.J.P0[<jFmIoNoRoVl]k`ed^fUfPiKmGo<n5k1g/e.^.Y3O3I!=S>XB\\I`O`T^YZ\\S\\MZHVDP@J@EB@F=M!CNDKHHKGNGQHTKUNURTUQXNYKYHXDUCR"},
    {0x9231,L"Egg Off","lVmNjBd7]-T(N'H(A,@0C2J.N.Q.X3_;dDfOfVhXjX!rvusup-(*'(('*(-6;3B1I0T0Y4e7k:o@rFuRu]rbnfjpu!af^iZlRoHnCl?j:b7Y7L;@"},
    {0x9232,L"Ellipsis",".O1T3U6U:R<P<M9I7G4G0J.M!5N5N5N!GPJTMUPUTRUOUMRHOGMGHJGM!NNNNNN!aPdTfUiUmRnOnMkHhGfGbJaM!gNgNhN"},
    {0x9233,L"Ellipsis Vertical","G6J:M<O<T9U7U4R0P.M.I1G3!N5N5N5!GPJTMUPUTRUOUMRHOGMGHJGM!NNNNNN!GiJmMnPnTkUhUfRbOaMaHdGf!NhNgNg"},
    {0x9234,L"Equal","iFjEjBg@5@3A2C3F5G!i\\jZjXgV5V3W2Y3[5\\"},
    {0x9235,L"Equal Not","iFjEjAg@a@j6j4g2e3X@4@2C4FQGBV5V3W2Z4\\;\\3e2i4j6jE\\i\\kYiVKVZG"},
    {0x9236,L"Eraser","rSuOvKuGsD]-Y+T*P,M.*Q'U'Z(^*a;rrrupumslZk!.\\-Y.W5OQk>k!R3U1X2mGoJnNUf:K"},
    {0x9237,L"Ethernet Port","6F9G<E<?:=7=6?5C!EFHFJEJ?H=F=D?DC!SFWFXEX?W=T=R?RC!cFfFgCg?d<a=`@aE!edmcpbs`u[v8t4r0n/k.1.,/)2'5'8'Y(^+a/c7dAmCnZn!:]1].Z.9/625k5n6o9oYm\\l]c]XhEh"},
    {0x9238,L"Euro","^J`G^D>DB>E;L6P5W5]6f<i<k:j6a1W.O/E2@6:>7D1D/E.G/I1J6J6R0R.T.W0X7Y9^=cEjIlTn]mckifkdjbfa_fYgPgLfEbB_>YSXUWTSRR<R<N<J"},
    {0x9239,L"Expand","B/B-?*.*++*.*?+A/B1@16AFCGFFGCFA61?1!FXEVAW1g1\\/Z+[*]*o+q.r?rAqBo@l6kF[!Z-Z/\\1g1WAVCWFYG[Fk6l@oBqAr?r.q+o*]*!XVVXW[gk\\lZo[q]rorqqror]q[oZl\\kg[W"},
    {0x923A,L"External Link","kClFoGrEr.q+o*X+V.X1g1ESDWFXIXk6!`i_k\\k5k3j1g2>3<5<K<M;N9M6K55516-9+<*@*g+k.o1q5r]rbpflghgRfOdNaO`R"},
    {0x923B,L"Eye","'Q-[1_9eCiNkYi_ghbpZuQvNsGpBh:_5Y3N2H2>54:-B*F'M!0J5C9@A;I9S9\\;d@jFoNjVgZ`_WcSdIdAa<_5Z0R.N!@PBUEYK\\P\\U[YW\\Q\\L[GWCQ@L@GBCE@K!GMHJJHPGRHUJVPURRUMVJUHR"},
    {0x923C,L"Eye Off","Y:b?fBmJoNjViYl\\n[tSuMrFk=a6V2I2F4G7H8O8!rvusup-(*'(('*(-5:/?,D'M'P)U0^:eAiIjUj\\hafpu!BG@K@PATDXH[M\\Q\\VZ\\aWcPdFc=_5Y1T.N1H4D:?!QULUISGPGL"},
    {0x923D,L"Facebook","g*f(d'U'N*H/E4D9DD<D9F9W<YDYDrFuUvXsYY`YcXgGeDYDY<d<f;g9!`.`5W6T7R:RGSIUJ`J^RURRTRoJoJTGR@R@JGJJHK:L5P1V."},
    {0x923E,L"Factory","'m(p*s0ukvqttpvku?t=p=\\K\\?[=X=CKC1B,>(:'0',((,'1!.1/.2.9.<0<R>UBUVFVSWUZUoFoknmko2o/n.k!BfCdAa;a9c9e;g@g!TfUdSaMaKcKeMgRg!ffgcea_a]c]e_gdg"},
    {0x923F,L"Fan",",B)B(C'G'N*V.\\6a<cEcBqBsDuKvQuWr\\n`jbdd^cWq[sZuXvRuLrFn@j=d:^9W9[,Z)X(R'L(F*@.=3:99?9E!>M@MBK?\?@;B6E3I0M.S.O>O@SBX@]?b@fBjEmInMoS_O\\O[S]X]]\\bZfWjSmOnIoM_M\\J[D]?];\\6Z3W0S.O.I!KPMQOQQPQMOKMKKM"},
    {0x9240,L"Fast Forward","'i*k,jMQNOML,2*2(3'5!.<EN.a!OiRkTjtQuOtLT2R2O3N5!U<mNUa"},
    {0x9241,L"Feather","QkTjXhnQqNuFu=s6q2k+c(Z'R)O+4E2K2f(p'r)u+u7j!=dE\\Z\\Rd!8L:IP3R1X.^.a.g1l5n;oAmGiMaVKV_B`?^=Z=8_"},
    {0x9242,L"Fence","<<<43+/+'4'k'n)p.r8q;n<gDgDlEoGqJrSrVqXmYg`gancperprtpvkv5u3m+j+a3`5`<Y<X4Q+N*L+D4D<!<CDCD`<`!.613565k.k!`C``Y`YC!JkJ6N3R6Rk!gkg6k3o6ok"},
    {0x9243,L"Ferris Wheel","M<O<Q:R1Z3c:f=^A^EaGiCjHkOiZaV^W^[e_aeahcieikcmdpcq_o]qUrOqFo?q=p;n9k:h5a0X,R+Q(N'L(K+D,<0551:.9,;,=.?+F*O+U.],_-c/d1c7i:i<h<e7_>[>W;V4Z2S1K4C;G>F?D>A7=?5F2K1K:!DRFUJXAo?o=q=u@v]v_u`q^o[oSXVUYPYLVHTEPDMDIEFGDJDN!KLNJPKRNRPORLRJO!ToHoN_"},
    {0x9244,L"Figma","294?8C4H2M2S3V5Z8]5_3d2i3n5s:wAyGxLuPoRiR]X`^`e\\iXkSjMhHeCgAj<k7j2e+^'?':)5-24!KGKY@Y<W9S8P9M;J=H@G![._/c2d7c;_?\\@R@R.!94;1>.K.K@@@=?;=9:87!RMTJXG[G^GaIcMdPcSbV^Y[YXYTVRSRP!KkJnFqCr@r=q:n9k9h;c>aK`"},
    {0x9245,L"File","Z'7'3(/,.1.k0q4t9vdvitmpnkn;!R9T>YB\\ChCgmfndo7n5m5k5/7.9.R.!g<[<Y:Y/"},
    {0x9246,L"File Archive","R:T?YB\\ChCgldoZoXqXs[veuitmqnkn<m:Z'9'5(2*/,.0.l/o0q4r6n5k5/7.9.R.!g<[<Y:Y/!H6F6D9D=G@I?J<J7!HHFHDKDOGRIQJNJI!HZEZD]Da?d=h<k=n?rCuGvJuNsQoRkPeNcJaJ[!DiFgIhKjJmHoEnCl"},
    {0x9247,L"File Audio","R9T>YB\\ChChlfn`p_raugulrnmn<m:[(Y'7'2)/..<0?3?4=516.8.R.!g<[<Y:Y/!.^/V2Q7M9L@JCKIMLOPSRYR^L]I^FaDfDoItNvStWpYkY]WTSMLGDD;D7E0I*P'X'm(q,t0u4u8s;p<m<e:a6^2]!RlQnOoKmJlJhLdNdQeRg!.f1d4e5g5k4n1o.m.k"},
    {0x9248,L"File Audio 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..90<3<4:507.9.R.!\\<Z<Y9Y/g<!.R0N5K9J>LANCRDY@Z>\\<`=c@fCgGfIdJ`JRHLBF;D5D/F)L'S'a)e.g0g2e4c5`4^3\\0Z.Y!.`.`.`!C`D`D`"},
    {0x9249,L"File Axis 3D","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!=f@g]g_f`d_a]`H`QXQTORMRC\\CGBE@D=E<G<d"},
    {0x924A,L"File Badge","R:T?YB\\ChChlfndoMoKqKsNvgulrnmn<m:[(Y'7'2)/..<0?3?4=516.8.R.!\\<Z<Y9Y/g<!@_CXCSAO>J:H5G0H,K)O'S(Z*_'r(t)u+u5r?uAuBtCr!7c:c;m5k/m0c!2\\0[.X.S0P2N8N;Q<S<X:[8\\"},
    {0x924B,L"File Badge 2","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R9L9G;D>AB@IALDP@eBgCgNdXg[g\\e\\cYP\\J\\ChCgmfndo7n5m5k5/7.9.R.!JTSTU_N]H_!g<[<Y:Y/!GDIBL@Q@SAUDUJSMQNLNIMGJ"},
    {0x924C,L"File Box","R:T?YB\\ChCgldoVoTqTsWvgulrnmn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!+P(S'V'd(i+m8t<vBtMmPjReQWPSMPAH<G7I!:O>NIU<\\0U!9m.f.[9b!KdIg@m@bK["},
    {0x924D,L"File Chart Column","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!QLMKKNKdLfNgQfRdRN!^VZWYYZe]g_f`d`Y!A]?]<`=e@gBfCdC_"},
    {0x924E,L"File Chart Column Increasing","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!_L[KYNYdZf]g_f`d`N!ORMRKUKdLfNgQfRdRU!AZ=Z<]=e@gBfCdC["},
    {0x924F,L"File Chart Line","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R9T>YB\\ChCgmfndo7n5m5k5/7.9.R.!g<[<Y:Y/!JTFU=^<`=cAcI\\OaQa_T`R_O[OPZ"},
    {0x9250,L"File Chart Pie","R:T?YB\\ChCgldo[oYr[ugulrnmn<m:[(Y'7'2)/..>0A3A4?516.8.R.!\\<Z<Y9Y/g<!R`W^XZXUUOPJJFDD?E=G<J<Y>]@_B`!HLNQPURYCYCK!+N(W'`*h/o7t@vFuKsRmSjPhHmBo;n7m4j1g/c.]/V1R5N5K3I0I"},
    {0x9251,L"File Check","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R9T>YB\\ChCgmfndo7n5m5k5/7.9.R.!g<[<Y:Y/!KdMc[T\\R[OYNWOK[EVAW@YA[Hc"},
    {0x9252,L"File Check 2","R9T>YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A517.R.!g<[<Y:Y/!5d7cFTGRFOCNAO5[/V+W*Y+[3c"},
    {0x9253,L"File Clock","R:T?YB\\ChCgldo[oYr[ugulrnmn<m:[(Y'7'2)/..<0?3?4=516.8.R.!\\<Z<Y9Y/g<!CTAR=S<U<]>`CeFeHdIbG_C\\!'a*i-m3r<uEuMrPoUiXaXXUPPJMGDD;D3G-L*P'X!/V2Q7M9L@JFLLOPSQVR]QcPfLkFn@o9n7l2h/c.]"},
    {0x9254,L"File Code","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!=ZDdGeIeJaDYJQIMGMDN=W!RaSeWe`Z_WXNVMSMRQXY"},
    {0x9255,L"File Code 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!'Y([3f5g7f8c/Y8O7L5K3L(W!RYQWFLCKAL@OIY@cAfCgFfQ["},
    {0x9256,L"File Cog","3E1F0H0J-M*M(O(Q+S+W(Z(\\*^-^0a0d2f4f7c;c=f?fAdAaD^G^I\\IZGWGSIQIOGMDMAJAG?E=E;G7G6F!3Q6N9N=P@S@U>Z;\\9]4[2X1U!S<V@YChCgmfndo9o3m1n1q2s4t8vdvitmpnkn<m:[(Y'7'2)/-.1.:0=3=4<507.9.R.![<Y9Y/g<"},
    {0x9257,L"File Diff","[I\\FZDRDQ;N9K;KDBD@GBJKJKSNUQSRJYJ!Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!hkfndo9o6m5k526.9.X.h>![c\\_Y]C]A^@`AcCdYd"},
    {0x9258,L"File Digit","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!1K,L(P'T'](a*d.g2g7f;b<^<U;Q8N5K!3R5U5]3`1`._.].U/R!FaDdFgUgXeXcWaR`RNOKGKDMDOFQKRK`"},
    {0x9259,L"File Down","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!QLMKKMK\\EVBV@YA[LfNgQf[[\\Y[WXVR\\RN"},
    {0x925A,L"File Heart","R9T>YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..90<3<4:507.9.R.!g<[<Y:Y/!:F3D,E(J'Q(U+Y8f:g=fKXMTNOLIGEBD=D!GNGPFT:_0U.P.M2J5K:N@KCJEK"},
    {0x925B,L"File Image","=P>TAWEYIYMWPTQPQLPIMEIDEDAE>I=M!CMFKHKKMKPHRFRCP!Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChChXbV[WXYBo7n5m5k5/7.9.R.!g<[<Y:Y/!hlfndoKo\\^`\\c]hb"},
    {0x925C,L"File Input","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!RYQWFLCK@M@OFV*V(W'Y([*\\F\\@c@eCgFfQ["},
    {0x925D,L"File Json","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!Xg[d\\a\\]_[`Y_W\\U\\P[NYLVKSLRNSPVRVVWYV\\V`SbRdTg!FYGRJPJNILGKDLBN@P@U=W<Y=[@]@bBdDfGgIfJdJbG`G\\"},
    {0x925E,L"File Json 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!BgFdGaG]I[JYIWGUGPENCL@K>L<N=P@R@VAY@\\@`=b<d?g!0Y1R4P5N4L1K.L,N+P*U(W'Y([*]+b,d.f1g4f5d4b1`1\\"},
    {0x925F,L"File Key","]R_Q`N^K`H`F]DZELSER@U>X=[=^>b@eDgGgLfOcQ`R\\PXYO!C[FYHYK[K^H`F`C^!Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!hkfndo9o6m5k526.9.X.h>"},
    {0x9260,L"File Key 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn;Z'8'5'2)/,.0.H1J4H517.R.!g<[<Y:Y/!GRIQJNHKJHJFGDEE6S0R*U(X'['^(b+e.g2g6f:c;`<\\;XCO!.[1Y3Y5\\5_2`/`.]"},
    {0x9261,L"File Lock","YGWAR=L=I>F@DEDK?L=P=a?eCgYg\\g^e```Q]LYK!JFMCPDRFRKJK!YRY`C`CR!Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!hkfndo9o6m5k526.9.X.h>"},
    {0x9262,L"File Lock 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..61846507.R.!g<[<Y:Y/!CIAD<A6@4A1D.H.N*P'T'a)e.gCgFgIeJaJTHPCN!5N5I7G9G;G<J<N!CUD`.`.U"},
    {0x9263,L"File Minus","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R9T>YB\\ChCgmfndo7n5m5k5/7.9.R.!g<[<Y:Y/![[\\XYVCVAW@YA[C\\Y\\"},
    {0x9264,L"File Minus 2","R9T>YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A517.R.!g<[<Y:Y/!F[FXCV.V+W*Y+[.\\C\\"},
    {0x9265,L"File Music","507.9.V.h?gmfndoIoFpErFuIvdvgujsmpnkn>m<X'9'5(0+.0.P0S4R5P!YSURQSNULYK\\LaNdQfVgYf]d_a`]`B]@\\@>E<H<Z6Y4[1].b.e/i3m8n>mBiCdCKYG!R[TYWYY[Y^W`T`R^!5b7`:`<b<e:g7g5e"},
    {0x9266,L"File Output","./.<0?3?4=517.R.R;S>V@[ChChkfndo8o6n4l1k.n/p0r4u8vdvhuksnonkn<m:[(Y'6'2*/,!g<[<Y:Y/!'W3c5d7c8_2YNYQXRUQSNR2R8L7H5G3H(S"},
    {0x9267,L"File Pen","R9T>YB\\ChChkgmdoOoMqMsPvgulrnmn<m:Z'8'5(1*/-.1.U1W4U526.9.R.!g<[<Y:Y/!W\\XYYUXRVNPKMKILFN3b.o/s1u4vAq!8fKRORQSRUQX?k5n"},
    {0x9268,L"File Pen Line","]*Z(W'8'3(/,.1.k0q4t9vdvitmpnjkhhifndo9o6n5l5/7.9.W.X.a7e8g6g4!sRuNvJuGsCm@i@fAcCSSOaOdQfTgac!XXhHlGnIoKnM_\\V`!FfGdEa?a=c=e?gCg"},
    {0x9269,L"File Plus","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<![[\\XZVRVQMNKKMKVBV@YB\\K\\KeNgQeR\\Y\\"},
    {0x926A,L"File Plus 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!F[FXEV<V<M9K6M5V-V*Y-\\5\\6e9g<e<\\C\\"},
    {0x926B,L"File Question","HCL@O@SBUFUHTKKPKSLUOUVQZM[K\\G[AX=S:L9F;B@AEBFEG!Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!hkfndo9o6m5k526.9.X.h>!QcR`Q^N]L^K`LcNd"},
    {0x926C,L"File Scan","R:T>XB\\ChChGiIkJnHn;Z'7'3(/,.1.k0q4t8vGvIuJrHo8o5l525/7.9.R.!\\<Z<Y9Y/g<!YSUVSYR^T`X_ZZ^X`V`T^R!mYn[p_r`u_uZsVoSjRhThViX!ZnXhUhSiRkSnVsZu_u`r_p!oursuoujthphnmiohqhtju"},
    {0x926D,L"File Search","R:T?YB\\ChCgmfndo9o6n4l2k0m/o1r4t9vdvitmpnkn<m:[(Y'7'2)/..<0?3?4=516.8.R.!\\<Z<Y9Y/g<!'X*^0c5d<aBgEgFeFcA]CVBP>K:H3G,J(P!.S0P2N8N:P<S<X:[8\\2\\/Z.X"},
    {0x926E,L"File Search 2","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!@YC_HcMdRbWfYg\\e\\cW]YWXSVOQLJKENAS!GUJRNRRURYN\\J\\GY"},
    {0x926F,L"File Sliders","FUITJR^Q`O`M]KJKIHFHDIDK?K<N?QDRDS!Y'7'2)/-.1.k0q5u9veujsnonkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!`a_^]]Y]XZUYSZR]@]=^<`=c@dRdSfUgXfYd^c"},
    {0x9270,L"File Spreadsheet","Y'7'2)/-.1.k0q5u9veujsnonkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!JSIOGN?O<R=T@UHU!_T`Q^OUNRQRSTU]U!JaI^G]?]<`=c@dHc!`a`_]]T]R`ScUd^c"},
    {0x9271,L"File Stack","a'N'K)H,G0GQIUMXPYjYoWqSrPr7!b9`6`/j9!Y5[;_>b?k@kPjRPRNQN/P.Y.!9`;e@gYg[f\\d[aY`A`@`@@?=<<:=9@!*n-s2vKvMuNrMpKo2o1n1N0L.K+L*N"},
    {0x9272,L"File Symlink","R9T>YB\\ChCgmfndo9o6m5k5`5^7]J\\DcDeGgIfUZTWILGKDMDOJV6V2X/\\.`.m0r4t9vdvitmpnkn;Z'8'5'2)/,.0.L1N4L525/7.R.!g<[<Y:Y/"},
    {0x9273,L"File Terminal","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!JUISBL@K=L=OBU=[=_@`B_IX!_f`c]`N`LaKdLfNg]g"},
    {0x9274,L"File Type","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!K`IaHcHeIgRgTfUcSaR`RRVRWTZU\\R\\N[LYKCKAL@N@RBUFTGRKR"},
    {0x9275,L"File Type 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!2`0a.c.e0g9g;f<c:a8`8R<R=TAUCRCNBL@K*K(L'N'R)U-T.R2R"},
    {0x9276,L"File Up","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!NKLLAW@YA[E\\KVKdLfNgQfRdRVX\\[[\\Y[WQL"},
    {0x9277,L"File User","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!DTFXC[A_@eBgFfI_L]N\\Q]T_WfYg\\f\\d[_Y[VXYTYPWLUJRHNGIIDN!KPMNPNRPRSPUMUKS"},
    {0x9278,L"File Video","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R9T>YB\\ChCgmfndo7n5m5k5/7.9.R.!g<[<Y:Y/!DbFcIc[X\\V\\SIHFGEHDK!JZJQRU"},
    {0x9279,L"File Video 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!,K(N'R'a(d*f.gDgIeJaUgXfXeYNXLVKTKJQIMEK!CRD`.`.R!R^JYRT"},
    {0x927A,L"File Volume","R:T?YB\\ChCgmfndo9o4n2q4t9vdvitmpnkn<m:[(Y'7'2)/..;0>3>4=516/8.R.!\\<Z<Y9Y/g<!KRKXG`HbJcMcO`RWQQOKMHJGHIGK!@H=E:D7E0K+K(L'P'[(^+`0`9g<g>f@b!.R4P9L9_3Z.Y"},
    {0x927B,L"File Volume 2","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!B[CYBW@V=W<Y=[@\\!KYI_KaMbP_RXPSMPKQIS!YXX^VcVfXg[g]c`Z_T]O[KXKVLVOXT"},
    {0x927C,L"File Warning","KSMUOURRRCQAN@LAKC!Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!hkfndo9o6m5k526.9.X.h>!QcR`Q^N]L^K`LcNd"},
    {0x927D,L"File X","Y'7'3(/,.1.k0q4t9vdvitmpnkn;[(!R:T?YB\\ChCgmfndo7n5m5k5/7.9.R.!\\<Z<Y9Y/g<!BbDeFeN^VeZdZaSYZQZNVMNTFMCNBQIYC`"},
    {0x927E,L"File X 2","R:T?YB\\ChCgmfndo1o/p.r0udvitmpnkn<m:[(Y'7'2)/..@0C3C4A516.8.R.!\\<Z<Y9Y/g<!*b-e/e7^?eBdCa<YCQBN?M7T/M+N+Q2Y+`"},
    {0x927F,L"Filter","u0u,r***(+'.(0DQDgEjUrXqYoYQ!k1RORiJeJO11"},
    {0x9280,L"Filter X","]?^BaCi<qCuBu?n7u/u+q+i2a+^+]/d7!(+'.(0DQDgEjTrUrXqYoYQ\\M\\KZIWIRORiJeJPJN11R1U/T+R***"},
    {0x9281,L"Fingerprint","2=86@1D/M.V.^2b4j<m;n9n6f/\\)R'M'B)<+41-:(C'H'O)Q+Q-P/E!M<U=\\B`JaWdYfXgUgIeCa>[8U6P5J6E7A9@<A>D?!JDFHDMC^F`H_I]KLMKPJQHQEOD!uWuGtDqDoEnGn\\p`s`t^!9f=G<D:D7E6I5X2h2k4l7l8j!-^-[,Z)Z'['^)`,`!RQPkNrPuRvUsXhYRWOTO!eofceaba`c^n^qarcq!FqGjFhDhAj?q?tAuDu"},
    {0x9282,L"Fire Extinguisher","e1g.e+[*Y(V'N'J(H+B,>.743;2C2k3m6n8l8U@U@mApDsIuYv^tarcndkdGa>\\9\\1!8D:==8A4G1G9C>@D@N8N!N.V.V6N6!G`GEI@L=P<T<W=[A]E]`!]lZoJoGlGg]g"},
    {0x9283,L"Fish","_3\\.X+?+=,=/B6E<>A<<7714.4+4)8'>'G*N'U'[(b+h.i1h7e<`>[GbFgBnCqErVrZq]n_k`ffdm_rWuOuMrEm>f9`6!9I7N9S7Z3_/b.Y/T1N/I.D/;3=6@8D!MeYgXiWjUkKk!U1X3Y5P7K8G1!YPYG[C^=c>hBlHoNlThZc^^`[Y!SFRQSWW`M^FZAT>NAHFCM?W<!cSeSgQgMeKcKaMaQ"},
    {0x9284,L"Fish Off","V2X3Y5M7K9K<N>W<TCVFZE^=c>hBlHoNjZk\\o\\sVuOtIpAm>f9`6_1\\-V+B*?+>.?0B1!uuvrupD@-(*'(('+/4,4*5'>'G*N'U'_)e+h.i1h7e<`>[GbFgBnBpDrUrXq]n_k`fafpurv!9S7Z5^/b.Y/T1N/I.D/;3=7B9I7N!SXW`M^FZCWAT>NBG!MeYgWjUkKk!fLdKaMaQcSeSgQgN"},
    {0x9285,L"Fish Symbol","+`6SB[M_Z`g[tQuNtLgBZ=M=BA6J->*='>'B1N)Y'](_!;NEGODYCdGmNdUYYOYEU"},
    {0x9286,L"Flag","5[=YCYU_\\`f_m\\nYn.m+k*b.Z.H(@'6(/+...r/u1v4u5r!5/=.C.X4`5h3hWbY]YWXDR<R5T"},
    {0x9287,L"Flag Off","I/Y4`5h3hUjXmXnUn.m+k*d-].W-D'?'=)=+>-!rvusup-(*'(('+.3.r/u3u4s5[:Y@YFZU_[`pu!RWDR<R5T59"},
    {0x9288,L"Flag Triangle Left","]P]r^u`vcudrd*c)a'_';99;9=;?!]ID<]0"},
    {0x9289,L"Flag Triangle Right","@Pb?c=c;b9>';':(9*9r:u<v?u@r!@0Y<@I"},
    {0x928A,L"Flame Kindling","O'I)E-B3B8D;G@GDEECFAE>A;A9C9G:O<R@WG[N\\V[YY^UbNdGb@_;U0Q(!@LDLHKKIMFNBN?I6I2L/Q6X=[A]G\\LYPVTNVIUERBN!jekch`Nh5`2c3fBk4o2q2s3u6uNnhvksipZkhg"},
    {0x928B,L"Flashlight","g)d'9'6)6;8@<E<G=m>qBtGvWu[t_p`k`Ff>g;!<5<.`.`5!_<\\@ZDYmWnUoEnDmCkCDA@=<!QLNKLLKNLQNRQQRN"},
    {0x928C,L"Flashlight Off","I6G9I<_<[AYGZL[N^N`LaEe@g<g)d'<':(9+<.`.`5!rvusup-(*'(('*(-5:7><F<k=o?rBtEuUvYu]r_o`epu!YkXmVoFoDmCHY^"},
    {0x928D,L"Flask Conical","\\-^+^)['B'?)?-D.DF1l1q4u7veviukrlollYFY.!R.RG[YBYJGJ.!^`eo7o>`"},
    {0x928E,L"Flask Conical Off","]-^)['B'?(>*@-D.D4G6J4J.R.RASCUDXCYAY.!rvusup-(*'(('*(-CH1l0p2s4u7vevitlqpu!BYHMUY!afeo7o>`[`"},
    {0x928F,L"Flask Round","]-^)['B'?)?-D.DB;H7N4V4]5c9k?qFtNuRu[r^pdkhciZiVfOaHYBY.!R.RFTHZK^OaTbY:Y;T>OBKHHJFJ.!^gZkUnKoEm@i<d;`a`"},
    {0x9290,L"Flip Horizontal","L4O4Q3R*O'M'K)K1!MJQIRGQ?N<L=K@KH!3+0,-.+3+j-n1q5r@rCpBl@k4k2j1h152341A1C.B+@*!i1k3k5khjjhk]kZlZp]rhrkqpnrjr5q1n-j+]*Z-Z/[1!M`O`R]QTNRLSKUK^!MuOuRrQjNhLiKkKs"},
    {0x9291,L"Flip Horizontal 2","L4O4Q3R*O'M'K)K1!MJQIRGQ?N<L=K@KH!+c.d0cBQCNBL0:.9+:*<*`!1D;N1X!q:o9l:ZLYNZQlcodqcr`r<!aNkDkX!M`O`R]QTNRLSKUK^!MuOuRrQjNhLiKkKs"},
    {0x9292,L"Flip Vertical","r3q0n-i+3+.-+1*5*@-C0B1@142341g1i2k4lAoCrA!'M(Q*R3Q5N4L1K)K!=M=Q@RHQJNILGK?K!SLROTQ]R`O`M^KUK!hMhOkRsQvNuLrKjK!kiikgk4k3j1h1[.Y+[+k.o3rgrkqpnrjr]pZmZl["},
    {0x9293,L"Flip Vertical 2",";+9-:0LBNCQBc0d.c+`*!D1X1N;!'M(Q*R3Q5N4L1K)K!=M=Q@RHQJNILGK?K!SLROTQ]R`O`M^KUK!hMhOkRsQvNuLrKjK!cpclQZNYLZ:l9o:q<r`r!XkDkNa"},
    {0x9294,L"Flower","/R,W+[+b,e/k4o;rBrHoNiRnXq_reqknnkqerbr^qWnRiNnJqEr>q7n2k/e,b+^*W,R/N3J/E,>*7,2//2,7+:*>,E/J3N!B=?=<@=BBG@K<K8I3D1@1<3883<1@1F4J:K@GB!`?]<Z=VBR@R<S8X3\\1a1g4j:k>jBgHcJ\\KZG`A!aReSiXk\\kaieeiak\\kXiSeRaR\\VZ[`__`[ZV\\R!KaIeDi@k<k8i3e1a1\\3X8S<R@RBV=[=_A`GZK\\!HJJHMGRHUJVMURRUPVJUHRGP"},
    {0x9295,L"Flower 2","N,J)F'?(8,60556::@7C6H5K6P:U?XFYKWKcD_:]4]2_2a4i9o@sIuNvTu\\sdoiikaj^i]b]Y_RcRWWY^XbUfPgKgHeCb@f:g5f0d,^(V'R)!RJUHXCZC]D_G`L_N]QXRSORM!KJIOFRCRAR>O<K<H?EDCDCFG!D<?;<8<5<2?/C.F.I0K5F9!R5S0V.Y.\\._0`5`8^;Y<X<V9!DgHjJoFn?l;h9d>d!K=N<Q=R@QBNDLCJ@!Xg_dddbh]lWnRoTj"},
    {0x9296,L"Focus","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i1k4l=m?p?r=r5q1o.k+h*`*]-]/_1!@QBVGZL\\Q\\VZZV\\P\\KZGVBP@K@GBBG@L!GLIILGQGSIULUQSTQULUISGQ!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x9297,L"Fold Horizontal","M4Q4R1Q)N'L(K*K3!MJQIRGQ?N<L=K@KH!CM7A5@3A2E8K*K(L'N(Q*R8R2X3[5\\7[BQ!ZOe[g\\jZjXeRrRuQvNuLrKeKjEjBg@eAZL!M`O`R]QTNRLSKUK^!MuOuRrQjNhLiKkKs"},
    {0x9298,L"Fold Vertical","O'M'K)K8E2B2@5A7LBNCQB[7\\5[3X2R8R*!'M(Q*R3Q5N4L1K)K!=M=Q@RHQJNILGK?K!RMROUR^Q`N_L]KTK!hMhOkRsQvNuLrKjK!MZAe@gBjEjKeKrLuNvQuRrReXjZj\\g[eQZ"},
    {0x9299,L"Folder Archive","[EXDVFVLXNZN\\L\\G!pmtivdv@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1nDnGlGjEh1h/g.d.411?1B2H:L<k<n=o@odnflhkkmn![WYVWWVYV]QaOfOjQnTqWr[r`pblcicebb`_\\]\\Y!UfXdZd]f]iZkXkUi"},
    {0x929A,L"Folder Check","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!I\\M[[M\\K[HYGWHKTEOAO@S"},
    {0x929B,L"Folder Clock","1h.f.d.5.3/2A1B3G9L<l<n=oAqCtCuAu>t:q7m5M5K4G-B+1*,,(0'5'd'g*l/n<n?l?j=h!Z__caccac_`[`T^R[RZTY]!DaGiJmPrXuauirmoriuauXrPoLiGaDXDPGJLGPDX!LVOQSMVL]JcLfMkQnVo]nclfhkcn]oVnSlOhLcJ]"},
    {0x929C,L"Folder Closed","'2'e)j-n1nknqmuhvdu>s9o6k5N5L4G-C+@*/+*-!.D.4/221A1C3G9L<l<n=o@oD!oJodnflg2h/g.e.J"},
    {0x929D,L"Folder Code","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!=SD]G^I]JZDRJJIFGEDG=P!RZS]W^`S_PXGVESFRJXR"},
    {0x929E,L"Folder Cog","/g.f.d.5.3/2A1B3G9L<l<o?oMrOuNvLu>t:q7m5M5K4G-B+1*,,(0'5'd(i,m1nHnJmKkJiHh!kTiSfTfVaV_S]S[U[YX\\U\\S^S`VbVfShSkUmYl\\o\\s^t`tbrfrhtktmrloolsltjtgrfrat_t]r[o[lXlV!a]d\\f]j`kejhhjbk`j]h\\d]a^_"},
    {0x929F,L"Folder Dot","1nknnnrltivdv@u<s9p7m5M5F-A+0++-(0'5'e(i*l-n!1h.f.d.5.3/2A1B3G9L<k<m<n>odnfmg!GSJWMYOYTVUSUQRLPKMKINGP!NRNRNR"},
    {0x92A0,L"Folder Down","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!O`[T\\R[OXORURGQENDLEKGKUEOBO@RATL_"},
    {0x92A1,L"Folder Git","mnpmskuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!1h.f.d.5.3/2A1C3G9L<k<m<n>odnfmg!<N9Q:T<UDUHZK\\N\\T[VXXUaUdRaOXNUJRHNGIIFKDN!KPMNPNRPRSPUMUKS"},
    {0x92A2,L"Folder Git 2","0g.f.d.5.3/2A1B3G9L<m<o?oSrUuTvRv@t:q7m5M5K4G-B+1*,,(0'5'd(h+l0nCnFmGkFiCh!GPJUNXNrQuSuUsUeYhakdoiroqtmuiuesap^k]g^c`ad\\bY_UXXV[T\\N[IWERDLEHJ!NMPKSKUMUPSRPRNP!gfjdldofoilkjkgi"},
    {0x92A3,L"Folder Heart","1h.f.d.5.3/2A1B3G9L<l<o?oFrIuHvEu>t:q7m5M5K4G-B+1*,,(0'5'd(i,m1nKnMmNkMiKh!`qbrdqqdt`u\\uVrRnPhObQ^OXOSQOVO\\PaSd!V^U\\UYWWZU]VbYgVjUmWoYo\\m^bj"},
    {0x92A4,L"Folder Input",".4.311@1B3G9L<k<m=o@odnfkh1h.e-_*]'_'d(i+l.n1nknpmsjugvdv@t;r8n6k5N5K4G-C+?*/+,,*.'3'C)F+F-E!RRQOFECD@F@HFN*N(O'R(T*UFU@[@^C`F_QT"},
    {0x92A5,L"Folder Kanban","LQOQQORGODMDKFKN!knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!0g.f.d.5.3/2A1B3G9L<k<m<n>odnfmgkh!=XAXCUCGBE@D=E<G<U!Z_^``]`G_E]DZEYGY]"},
    {0x92A6,L"Folder Key","0g.f.d.5.3/2A1B3G9L<l<o?oHrJuIvGu>t:q7m5M5K4G-B+1*,,(0'5'd(i,m1nGnImJkIiGh!r`u_v]sYuWuTrRpSab[aVcSfRiRmSpVsYu]vbtergngkffo^!Yj[g^g`j`l^o[oYl"},
    {0x92A7,L"Folder Lock","1h.f.d.5.3/2A1B3G9L<l<o?oJrLuKvIu>t:q7m5M5K4G-B+1*,,(0'5'd(i,m1nGnImJkIiGh!nWlRgObO_P\\RYWY]U^RbRpTtYvovqutsupubs^n]!`XbUfVhXh]`]!YdodooYo"},
    {0x92A8,L"Folder Minus","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!ZU\\S\\QYNCNAO@RATCU"},
    {0x92A9,L"Folder Open Dot","n@m:i7d5M5L4G-C+1*,,(0'5'd(i,m1nenkmohvOuKtHrFnD!ALDJkJmKnMoOifeh2h.f.d.5.3/2A1B3G9L<f<h?hDDD?E;H6T6X8Y;X!OZQ^T`V`[]\\[\\XZTWRTRPUOW!UYUYVY"},
    {0x92AA,L"Folder Output",".4.311@1B3G9L<k<m=o@odnfkh1h/g-c*b(c'e(i*l.n1nknpmsjugvdv@t;r8n6k5N5K4G-C+@*0++-'2'>)A+A-?!'Q(T3_5`7_8[2UNUQTRRQONN2N8H7E5D3E"},
    {0x92AB,L"Folder Pen",".4.311@1B3G9L<k<m=o@odnfkhIhFiEkFmInknpmsjugvdv@t;r8n6k5N5L4G-C+1*.+).'3'L(O*P-O.L!OVQSROQLOHMEIDEDBE?G,Z'h(l*n,n:j!0_DKHJJLKNJQ8d.g"},
    {0x92AC,L"Folder Plus","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!L_O`Q^RUZU\\RZORNQFNDKFKNBO@RBUKUK]"},
    {0x92AD,L"Folder Root","1nknnnrltivdv@u<s9p7m5M5F-A+0++-(0'5'e(i*l-n!1h.f.d.5.3/2A1B3G9L<k<m<n>odnfmgRhR\\UZWWYTYPWMUJRHNGJHGJEMDPDTEWHZK\\Kh!KPMNPNRPRSPUMUKS"},
    {0x92AE,L"Folder Search","1h.f.d.5.3/2A1B3G9L<m<o?oPrRuQvOv@t:q7m5M5K4G-B+1*,,(0'5'd(i,m1nJnLmMkLiJh!RbUi[m`nhlmrprrprmlhn`m[jVeS^RWUS[!Y^[[^YcYe[g^gcefcg^g[eYc"},
    {0x92AF,L"Folder Search 2","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!@RCXH[M\\R[W_Y`\\^\\[WVYPXKUGQEJDEFAK!GNJKNKRNRRNUJUGR"},
    {0x92B0,L"Folder Symlink",".4.311@1B3G9L<k<m=o@odnfkh/g.f.d.X/VCU=[=_@`B_NSMOBE@D=E=HCN/O+Q(T'Y'e(i+l.n1nknpmsjugvdv@t;r8n6k5N5K4G-C+?*/+,,*.'3'C)F+F-E"},
    {0x92B1,L"Folder Sync","0g.f.d.5.3/2A1B3G9L<l<o>pDrEuDvBu>t:q7m5M5K4G-B+1*,,(0'5'd(h+l0nCnFmGkFiCh!KWNY^X`W_S]RVRZO`NdOiQpXrXtUqPnLiIdH[HUJRMQFNDLEKG!gjak\\kWhQaNaMcMfQkXp\\rcrjpolorpurvuuvrvduar`caacafdgjg"},
    {0x92B2,L"Folder Tree","2?@@B?C<A95938161-/+-+*.*]+`.d2gAgCdAa4`1^!lJpHrDr8p3l2b2^,Z+Q+M-K1KCKFMIRJ!RDR1Y1]6`8k9kD!lrpprlr_p[lYaY^TZRQRMTKYKkKnMpRr!RkRYYY[^_`k`kk"},
    {0x92B3,L"Folder Up","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!XU[T\\QQENDLEAO@RATEUKOK]L_N`Q_R]RO"},
    {0x92B4,L"Folder X","knonrltiuev@u<r8o6k5N5L4F-A+0+,,*.(1'5'd(h*l-n1n!2h/g.d.5.3/2A1C3G9L<k<m<n>odnfmg!W^Z]ZZSRZJZFVFNMFFCFBJIRBZC]F^NWU]"},
    {0x92B5,L"Footprints","._0b2e5g8g>fAcC`CSI?J7I0G,E)A':'6)0.,5+<+C.R!=U<_9`7`5]5U!4N1B1=37529/>.@.C2C:=N!ncqTrNqGn@j:f7_5Y6W8T<RESMYaYm\\r_tbufujsmqnm!gldoam`l`dhd!_]ZLYEY@[>\\<^<c=g@jEkNkSh]"},
    {0x92B6,L"Forklift","\\krkujvguerd`d`*_(]'Z(Y*Y?L2?2;3865:5K2K.N+Q*U+j-n1q5r9q=n?kHkJnLpPrSrXp!<;?8I8YHY`U]P]K_Hd?d=a:^5]1^1U4RNRQOQMOK<K!1f4d6d9f9i6k4k1i!NeQdTdVgUiRkPkNh"},
    {0x92B7,L"Forward","nOmL[:X9V;V=cK@K7M2Q/W.\\.e0g4f5d5Y7U<R@RcRV_VaYd[c"},
    {0x92B8,L"Frame","(6'9)<5<5`)a'c'e*g5g5r7u:u<s<g`gasdvgsggrgueucsag`g<s<v9s6g5g*e'c'a)`5<5<)9'6)55*5!<<`<``<`"},
    {0x92B9,L"Framer","g`j^jZVGgGjEk*j(g'5'3(2*3-F@5@2B2]3_LxNyQxRvR`!MG_Y8Y8G!=.d.d@P@!Kn=`K`"},
    {0x92BA,L"Frown","FFGCFAC@AA@CAFCG![F\\C[AY@WAVCWFYG!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!^YZVUSQRKRETAW=[<]>_@`HZNYTZ[`^``]"},
    {0x92BB,L"Fuel","^U`Xaddhikmkpisgudv`uDs?f3c2a4a6nDoFoancldidgbgWdR`OYNY0W,U*P'9'5(1*/-.1.o-o+q+u.vZu\\r[pYoYU!5@517.N.P.R/R@!RGRo5o5G"},
    {0x92BC,L"Fullscreen","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i1k4l=m?p?r=r5q1o.k+h*`*]-]/_1!>=;?9B9Y9\\;^@`]`__b^dYdCcAa>]<!]C]Y@Y@C!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x92BD,L"Gallery Horizontal","'p)r+r.o..-+**(+'.!>+;,8.535g7l:p>r]rbqfmghg5f0b,^+!]1`3`5`i_k\\k>k<i<g<3>2@1!pqsrvov.u+r*p+o.oo"},
    {0x92BE,L"Gallery Horizontal End","'a)c+c.`.<-:*9(:'<!6j:j<g<5;39263555g!L+I,F.D3DgElIpMrkrpqtmvhv5t0q,m+!l1n3o5nimkkkLkKiJgK3L2N1"},
    {0x92BF,L"Gallery Thumbnails","3+/,-.+2*5*Y+].a1c5dgdkco`q]rYr5q1n-k+g*!h1j3k5kYj\\g]5]2[1Y153251!7q8o6l0l.m.p0r5r!IqJoHlBl@m@pBrGr!\\p[lYkTlRoSqUrZr!npnmkkfldoeqgrlr"},
    {0x92C0,L"Gallery Vertical","p-r+r)o'.'+(**+-..!3507-9+>+^,b.e2g5ggglfpcq`r]r@q;n8k6g5!h<j=k@k\\k_i`5`3`2_1@2>3<!qurqoo.o+p*r+u.vov"},
    {0x92C1,L"Gallery Vertical End","a-c+c)`'<':(9*:-<.!j;j7g55536293;5<g<!3D0E-G+M+m,p.s2u5vgvltprqnrkrNqInFkDgD!hJjLkNkkkmin5o3n2m1N2L3K"},
    {0x92C2,L"Gamepad","fMgKfHdGaH`KaMdN!IQJNILGKCKCF@D=F<K7K5N7Q<R=W@YCWCRGR!05,7*9(<'@'^(b,f1gkgpftbv]v@t;q7k5!l<n>o@o\\n_m`2`/`._.@.>/<2<!\\S\\QZOXOVQVSXUZU"},
    {0x92C3,L"Gauge",".\\.R0I2D9<=9G6Q5Z7c<jDlIoRn\\jgljnkpiu^uWtLo@h7c4W/K.F/?1570<*F'R(],i/k2j2g!`H_E]DZELSKULXNYQX"},
    {0x92C4,L"Gavel","Y*W'S(=?=A?CACCAHE-`+c*f*j,n/q4r8r;qWU[YZ[Z^[`^`uHuFsDqDoFW.!R3jK`TH<!8j5l3k1h1eLJRP"},
    {0x92C5,L"Gem","uEuBg,d*8+6,'B'C(ELtNvQt!_@W1b1l@!E@M1P1W@!0@:1E1>@!=GFa1G!XGNgDG!kGWa_G"},
    {0x92C6,L"Gift","i<k7i1f-a+[+V-Q1N6I/D,<+6.3124293<0=->+@*C*K+N.Q2R2i4n8q<r`rdqgoilkikRpPqMrKrCq@n=!KRKk:k9i8g8R!dRdgcj`kRkRR!;<9986:2>1A2D4H8J<><!U8X4]1a2d6c:_<S<!kCkKRKRC!KK1K1CKC"},
    {0x92C7,L"Git Branch","V;YB\\E`F_N\\RVZN_F`E\\BY<V<.:+6+5.5V1X.Z+_+b+i0o6r>qCmFgPeVb[_bUePgFmDp?r;r6p1k-f+a+\\-X1V6!]6_3a2f2i4k6k;i=f@a@_>];!2a3_6];]>_@a@f=i;k6k4i2f"},
    {0x92C8,L"Git Branch Plus","fGiFmCp?r;r8q3o0k-d*],Y0V6M7G:B><D<.;+7+5.5V/Y+_*d-k2p9r?pEkGfF_BY<V<T@JFCJ@O>V<YA\\EaF!a@_>];]6_3a2f2i4k6k;i=f@!5j2h1e2`5]7\\<]?`@b?h<j:k!aqergpggpgrdpag`gXdVaX``XaVdXg`g`o"},
    {0x92C9,L"Git Commit Horizontal",".K+M+O-Q@RBVEYJ\\N\\S\\WYZV\\RoRqQrNqLoK\\KZGWCSAN@JAECBG@K!GLIILGQGSIULUQSTQULUISGQ"},
    {0x92CA,L"Git Commit Vertical","R.Q+N*K-K@GBCEAJ@NASCWGZK\\KoLqNrQqRoR\\VZYW\\S\\N\\JYEVBR@!GLIILGQGSIULUQSTQULUISGQ"},
    {0x92CB,L"Git Compare","+;.B1E5F5]6`8c;f>gKgMfNdLa?`=_<]<F@ECBF>G;F6D0@-;+8*3+/.,2+6!263462;2>4@6@;=>;@6@3=2;!^<`?`V[YX\\VaVfWk[oarfrkpnmqirdq_o[kXgVg@f<c8_5R5O7O:Q<!]a^_a]f]i^kakfiifkak_i]f"},
    {0x92CC,L"Git Compare Arrows","';(>*B.E2F2]3b6e9gFgAl@oBrErQfRdQaEVBV@YA[F`<`9^8F>CB>C8A2>.:+5*0+,.)1'6!.6/42282;4<6<;:>8@2@/=.;!\\.Z+W+L6K:WFYG[F\\BV<a<d>dV_Y[\\ZaYf[k`perjropskufuarZoXkVk@j<h9f7b5V5[0!a`d]f\\k]n`obnhkjikdjah`e"},
    {0x92CD,L"Git Fork","+;.B1E5F6M8P<RKRKVEYB]@b@fBkEoJqNrSqXn[k\\f\\b[]WYRVRR`RdPgMgFkEoAq=r8q4o0h+a+],Y/V6V;YB\\E`F`K<K<F@EDAF=G9F6E1A.=+6+/.+4!263462;2>4@6@;=>;@6@3=2;!]6_3a2f2i4k6k;i=f@a@_>];!H`J]M\\R]U`VbUhRjPkJjHhGe"},
    {0x92CE,L"Git Graph","';(>*B.E2F2V,Y)]'d(h*m.p5r:q@mCfCaA\\>Y8V8F>DA?C9B4@0<,7+2+.-)1'6!.6/42282;4<6<;:>8@2@/=.;!/`1]4\\9];`<b;h9j6k1j/h.e!Z=^CdFaPZZZ^]__^eViMkFpDt?v9u4r0n,h*c+_.[2Y8!a5d2f1k2n5o7n<k?i@d?a<`:!LqOrRoR.Q+N*L+K.Ko"},
    {0x92CF,L"Git Merge","+6+>.B1E5F5o6q:r<p<XB_GbMeVgYm_qdrgrkpomrgrao[kWdV_WYZV`O_J\\CV>N<F@ECBF;F4A.=+9*2,,2!172552:1<2?5@:?<<?7@5?2<!]a^_a]f]i^kakfiifkak_i]f"},
    {0x92D0,L"Git Pull Request","+;.B1E5F5o7r:r<o<FADE?G9F4D0?,9*4+0.,2+6!263462;2>4@6@;=>;@6@3=2;!^<`?`V[YX\\VaVfWk[oarfrkpnmqirdq_o[kXgVg@f<c8_5R5O7O:Q<!]a^_a]f]i^kakfiifkak_i]f"},
    {0x92D1,L"Git Pull Request Arrow","';(>*B.E2F2o4r6r8o8F>DA?C9B4@0<,7+2+.-)1'6!.6/42282;4<6<;:>8@2@/=.;!\\/[+X+L6K:WFYG[F\\BV<a<d>dV_Y[\\ZaYf[k`perjropskufuarZoXkVk@j<h9f7b5V5!a`d]f\\k]n`obnhkjikdjah`e"},
    {0x92D2,L"Git Pull Request Closed","+;.B1E5F5o7r:r<o<FADE?G9F4D0?,9*4+0.,2+6!263462;2>4@6@;=>;@6@3=2;!VEXFZFd=mFqFrBi9r/q+m+d4Z+W+V/_9WA!gKdIaJ`L`V\\XYZW_VbVgYm]pbrgrmopkrfrap\\mYgV!]``]b\\h]j`kbjhhjek`j]h\\e"},
    {0x92D3,L"Git Pull Request Create","+;.B1E5F5o7r:r<o<FADE?G9F4D0?,9*4+0.,2+6!263462;2>4@6@;=>;@6@3=2;!^<`?aLcNeNgKg@f<d9a6]5R5O7O:Q<!crergpggpgrdpag`gXdVaX``XaVdXg`g`o"},
    {0x92D4,L"Git Pull Request Create Arrow","';(>*B.E2F2o4r6r8o8F>DA?C9B4@0<,7+2+.-)1'6!.6/42282;4<6<;:>8@2@/=.;!\\.Z+W+L6K:WFYG[F\\BV<b<d?dLfNiNkKk@j<h9f7b5V5[0!frirjpkgsgvdsak`jXgVdXd`[aYd[gdgdo"},
    {0x92D5,L"Git Pull Request Draft","f3d2a4a:c<e<g:g5!+;.B1E5F5o7r:r<o<FADE?G9F4D0?,9*4+0.,2+6!263462;2>4@6@;=>;@6@3=2;!fEdDaFaLcNeNgLgG!VhYm]pdrhqmopkrdq_o[kWdV_V[YW]Vd!]``]b\\h]j`kbjhhjek`j]h\\e"},
    {0x92D6,L"Github","16/;.@.H0L2P7V;XBZ@a;b8b0\\+Y'['](_,a2f6h;i@h@sCvFsG`JWITAS;P7L6J5A6<878.>2@3M2]3e/d7f<hAfJeLaP\\STTRVV`VsXuZu\\r\\a[ZaXhSkPnHn@m;k6k.j(h'e'\\,P+A,:(4'2(1+11"},
    {0x92D7,L"Gitlab","h,d+a-YCCC<-9+5+3.'R'U(WLqOrPqsXuVuRi.!.S85>H>IAJ]J_He5oSNj"},
    {0x92D8,L"Glass Water","[u^tardnk-i+g*4+2-2.8l9p<tAu!<PBNFNUUZU`T^k]nZoCo@n?k!aL\\NVNKIEG?H;I91d1"},
    {0x92D9,L"Glasses","9;<9B7C5B3@2:375472;(S'Y(_+d/h5j9k?jBhFeHbJ\\KWNURWS_Vd[h^jdkjjogsbu\\uSj;g6d4`2[2Z4Y6[8`9b;d>iHdG]HXLTPRONNHPDL?H9G4H!/S3O7N;N>OBSCWC[B_>c;d7d3c/_.[.W!ZS^ObNfNiOmSoWo[m_icfdbd^cZ_Y[YW"},
    {0x92DA,L"Globe Lock","n0l+g'b'_(\\*Y/Y5U7R;RHTLYNoNqMtLuHu;s7n5!`1b.f.h1h5`5!Y<o<oGYG!KQLNKLIKCKCJEBG:K3Q+P(N'B);,13+=(D'Q(W-c5m@sGuSuZtennetZsWoVmXhbef\\lVn\\d_Z]VZVXXTdNmKiGbEZCRCRIR!.K1@68?1F/A8>A=K!=R>\\AdFn>j6d0[.R"},
    {0x92DB,L"Goal","l<n9l6P'N'L(K*KRLTOUQSRI!d9RBR0!kXg`dd]kTnJoAl9f4]1T1O4F9>C7C4B2>2591>,I+T+Z-`0e4j9n>rIuUu[semjip^rSrMpGnDkEjGkN!:J9Q;Z@aEeNgWe]abZcTcNbL_K]M\\U[YX]T_P`L`H_C[@U@OCHCE@D>D"},
    {0x92DC,L"Grab","W:R6N5I7E:@9;:8=6@5L2K.K+M(P'V)a/j7qBuUv[uasjnqeu[vVuItErBnAk@gAd<a:\\9!DCDHFJIIJGK>L<N<P<R>RHTLWLXJYB\\@_@`B`LcOfOgIiHkGmHoKnZm^ifbk^mUoBn>m7i1b/^.Z.T0R3R5S6X9Y:X<U<D=A@@B@"},
    {0x92DD,L"Graduation Cap","vHuDrAS3O2J3*A(C'G'J*M5R6_9d<gBiNkZiceg_gRoOo^q`u_v]!J[N\\Q\\`U`\\_`XcNdDc>`<\\<U!PUMU.GN8oG"},
    {0x92DE,L"Grape","s'p(c5a1^-Z+U*R*N,J/H2C0>09164382=3B5F0J-P-U/[*_'e(l,r2u8u>rBmGpMpSmWh\\jajfiiflam]lXjTnRpOrJrGrCo>l;h:o2o6q8s8u6v*!O4Q2T1Y2\\4\\7\\<Y>V?Q>O<N9!::<7?6D7G:H<GADDBE<D:A9?!^DaAc@hAkDlFkKhNfOaN^K]I!IILGNFSGVIWLVQSSQTLSIQHN!4O7L9K>LAOBQAV>Y<Z7Y4V3T!XX[V]UcVeXf[e`cc`d[cX`W^!D]G[JZO\\Q_QbPgLiJiEgCdBb!/c2`5`:b<e<g;l8n5o0m.j.g"},
    {0x92DF,L"Grid 2X2","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!K1KK1K153251!g1j2k4kKRKR1!kgjjhkRkRRkR!5k3j1h1RKRKk"},
    {0x92E0,L"Grid 2X2 Check","*g+k-n/p3rKrOpQnRkRRlQoPqNrKr5q2p.l,g*5*2+.-,0*5!152341K1KK1K!g1j2k4kKRKR1!Kk5k3j1g1RKR!crfqucv`u^r]p^dj^dZeZi"},
    {0x92E1,L"Grid 2X2 Plus","*g+k-n/p3rKrOpQnRkRRlQoPqNrKr5q2p.l,g*5*2+.-,0*5!152341K1KK1K!g1j2k4kKRKR1!Kk5k3j1g1RKR!ujufsdkdj[gYd[dd[dYg[jdkdsgvjskkrk"},
    {0x92E2,L"Grid 2X2 X","*g+k-n/p3rKrOpQnRkRRlQoPqNrKr5q2p.l,g*5*2+.-,0*5!152341K1KK1K!g1j2k4kKRKR1!Kk5k3j1g1RKR!orrprmjfr^qZmZfa^ZZZZ^afZmZq^rfjlq"},
    {0x92E3,L"Grid 3X3","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!\\@\\1h1j3k5k@!G@G1V1V@!@@1@143251@1!@G@V1V1G!@k5k3j1h1\\@\\!G\\V\\VkGk!GGVGVVGV!kGkV\\V\\G!khjjhk\\k\\\\k\\"},
    {0x92E4,L"Grip",".72;5<7<;8<5<38/5.3./2.5!555555!H7K;N<P<T8U5U3Q/N.L.H2G5!N5N5N5!a7d;g<j<n8n5n3k/h.e.a2`5!g5h5h5!.P2T5U7U;Q<N<L8H5G3H/K.N!5N5N5N!HPKTNUPUTQUNULQHNGLHHKGN!NNNNNN!aPdTgUjUnQnNnLkHhGeHaK`N!gNhNhN!.j2n5n7n;k<h<e8a5`3a/d.g!5h5g5h!HjLnNnQnUjUgUeQaN`LaHeGg!NhNgNh!ajenhnjnnjngnejag`eaae`g!ghhghh"},
    {0x92E5,L"Grip Horizontal",".E1I4J7J;G<D<B9>6=3=/@.B!5D5C5C!HFKJNJPJTGUDUAQ=N<L=H@GC!NDNCND!aFdJgJjJnGnDnAk=h<e=a@`C!gDhChD!.[1_4`7`;]<Z<W9S6R3R/U.X!5Y5Y5Y!H[K_N`P`T\\UYUWQSNRLRHVGY!NYNYNY!a[d_g`j`n\\nYnWkShReRaV`Y!gYhYhY"},
    {0x92E6,L"Grip Vertical","=7@;B<E<I9J6J3G/D.B.>1=4!C5C5D5!R7V;Y<[<_8`5`3\\/Y.W.S2R5!Y5Y5Y5!=P@TCUFUJQJNJLGHDGAH=K<N!CNDNDN!RPUTXU[U_R`O`M]HZGWGSJRM!YNYNYN!=j@nCnFnJkJhJeGaD`Aa=d<g!ChDgDh!RjVnYn[n_k`h`e\\aY`WaSdRg!YhYgYh"},
    {0x92E7,L"Group","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i2k4l=m?p?r=r5q1o.k+h*`*]-]/_1!>9;;9>9L:O=QDRD^EaHcKd]dabc^cPbN`LYKY?W;T9R9!JR]R]]J]!R@RK@K@@!3k1h1_/]-]*`*h+k.o1q5r=r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x92E8,L"Guitar","m(j'f'_-]2\\;WAR>N=I=E>@B;J2L+Q)T'Y'a*i0o7t@vFtMoPjRb\\\\_V`N\\Eb@j?m>u6u3t0!MKJLGNGRJTMUOTQRRPWJYOYSWWP[M^KaJhHkDn@o9n4k0f.`.[0U5R;Q?PAMEFHDMCRE!d4d2i.o4j8h9d9!AgCdBa:Z6Z5]6_=f"},
    {0x92E9,L"Ham","S:M9H9<<0C+H(K'O'R(Z*^/f2j:p>sFuKvQtUqYl]fb[cTbIgElFrCv>w9v5s1o.m*j(f&c&^'Y+W0W6!;DDAM@UBXDZG]O\\YXbTWMOEI!^8]3^0`-d-g/j3n6p8p:o=m>j?e>_CY=!NnGoAm:h4b0[.U.P0L3K5J;KEQKWP^RgQk!>W<X;\\?aCaE`E]@X"},
    {0x92EA,L"Hammer","qHkAk<j:`0].X,R+B+@,@/F4I9K>KB-`+f+j,m/p3r8r;pZRaW`Ya[e\\uLuHrG!L1U2Y4d>eElLfR`M\\KWKRFQ:O6!RP8j4k2i1g3dLJ"},
    {0x92EB,L"Hand","X/V*S(P'M'G*D/>.9074575N0M,O)R'U'[)_:p?rDtKuUv[uasfqnjqet`vUv@t;r8n6k5g6d2a/\\.!J2K/N.P.R0RGTJWJXHY8[5^5`7`KcNeNgLg@h=l<o>oUm^ifbk^mUoKoDm=i-Y.V1T4U;\\?[?X<T<7>5@5C7DJFLHLJI"},
    {0x92EC,L"Hand Coins","+8-<1A6C;C@AE<G7F2E.@);'6'1)-.+3!22306.;.>0@2@8=;;<6<4;28!P>OGFGBH.\\*Y'[(_?uBuCrAoFkWk_hrVuQuLtHoDjCh<e9a6Z6T9!XZiKlJnKoNnQ\\bYcDdAf<j3`FNRNUOVRTUIVHXHZI\\R\\U\\!VAW?Z=_=b?cAcFaI_JZJXIVF"},
    {0x92ED,L"Hand Heart","\\-V*R*M-I1H4G:I?MDFDBE.X*V'X([?rBqCoAkFgWg_erRuOvJuGsCo@q=r8q3o/k+g*a*!DLGJRJTKVNTQRRIRGUIXRYUXXVjGmGoJnM[_V`DaAb<f3]!]IO;N8O4Q2V1[4]5a1e0h1k4k9j<"},
    {0x92EE,L"Hand Helping","\\CX?T=D=A?.Q+O(O'S=jAjCgAdE`X``]sJuFvCu?s<o:k9e;!IQUQXOi@l@nAoDnF\\WYYDZA[<_3UFCRCUEVHTJIKHMHO"},
    {0x92EF,L"Hand Metal","J3H.C+>+;,8.61555N0N*P'U'\\)_6l?sGuNv[u`teqjnqft`vUu9s6q3m2i2f3c6a9`=\\<W>U;R9N9J:!<5=3?1B2C4DKEMGNIMJKKBL@O@RBRLSNUOXNYLYE[C^C`FaQdSfRgPg;j8n:o<nZkbfi^mZnNoFnBl=i.[-Y.V/U1T4U;\\=\\?Z?X<T"},
    {0x92F0,L"Hand Platter","Q(M'K)K/A1:75>2D0D.F/I1JkJmInFlDjDh>e:b7\\2Q/R*!?;D7G6N5R5U6[9`>cD9D!_Y[TWR)R'T(X*Y2Y2k)l'm'p*r6r8p8k@rFuYv`tdqsduav\\uYsVnShSeT!WYY[X_V`MaKdLfNgYfjYnZo]n``l]nZoKoGnDm8b8Y"},
    {0x92F1,L"Handshake","1.0,.*,+*-'WAqDrJrOoQkWm\\l`hbdgdlan]oYrYuXvUr-q+m+k-k/g/`,Y+R+J.!C5;=9@9F<K@NFNJLQGUFYHgVhYg\\e]c]XSTRRTRW[`[b[dYfUfM^I]G`KfKhJjGlDj.T15!oRlR]CW@S?N@FGDH@F?D?BJ6Q2X1]2e6l5"},
    {0x92F2,L"Hard Drive","'N'f*k.n1nmnrlugvduMh3f0b.=.8/44!odnfkh0g.d.RoR!0K;5=5a5c7mK!;_<];Z9Y6Z5]6_9`!I_J]IZGYEZD]E_G`"},
    {0x92F3,L"Hard Drive Download","MJQI_;`9_6[6R?R*Q(N'L(K*K?A6=6<9=;!;f<d;a9`6a5d6f9g!JeJcHaFaDcDeFgHg!0R,S*V(Y'\\'m)r-u1vkvqtuovkuZsVoSkR!lYn[o]ollo2o/n.l.\\0Y"},
    {0x92F4,L"Hard Drive Upload","=7=;A<K2KGLINJQIRGR2[<_;`9_6Q(N'L(!;f<d;a9`6a5d6f9g!JeJcHaFaDcDeFgHg!0R,S*V(Y'\\'m)r-u1vkvqtuovkuZsVoSkR!lYn[o]ollo2o/n.l.\\0Y"},
    {0x92F5,L"Hard Hat","nNmEi>e;^7Y6X1T/H.E1D6?7:94>2A.J.V*W'Z'f*i.kqjthufv\\uZsWnV!J5R5RGTJWJXHY<_>cBfHgKhV5V5N6H9B>>D<DHGJJH!.]o\\od.d"},
    {0x92F6,L"Hash","mFnBl@^@`._,]*[+Y-W@H@J-I+F+D-B@1@/A.C/F1GAG?V0V.X.Z1\\>\\<n=q?rBqCoE\\T\\RpTrVrYo[\\k\\m[nYmWkV\\V]GkG!HGVGUVFV"},
    {0x92F7,L"Haze","O)M)K,K6N8Q7R5R,!j8g6d7_=_AbBdAj;!<A>@=<7637293<9A!_K\\FWBQ@K@EC@G=L=S>UBTDNFKJGNGRGUIYNZS]U`S!4S4O1N)O'R(T*U3U!uSuQrNjOhRiTkUsU!'_(c*drducv`u^r]*]!'m(q*rrruqvoulrk*k"},
    {0x92F8,L"Hdmi Port","vCt?q=o<,=)?'B'S*W,Y0Y7`e`lYqXuUvR!oRjRbY:Y3R.R.CoC!`QaOaM^K>K<L;N<Q>R"},
    {0x92F9,L"Heading","<09.6/515k6m:n<l<R`Ralcnfmgkg1f/d.a0`K<K"},
    {0x92FA,L"Heading 1","4606.9.e1g4e5RKRKeMgOgRdQ7N5K7KK5K59!hejglgndnGnFlDiD^K]N^QaQhM"},
    {0x92FB,L"Heading 2","4606.9.e1g4e5RKRKeMgOgRdQ7N5K7KK5K59!f]oVqSrOrLpImFiEdEaF^H]J]L_NgKjLkNjRbX_Z]_]e_g`gogqfrcpad`"},
    {0x92FC,L"Heading 3","4606.9.e1g4e5RKRKeMgOgRdQ7N5K7KK5K59!iKkMkPiReSdVeXjZk]k_i`ga__]a^eehjgmfpbr_rZoUqRrNqKoHkEfDaF_H_JaL"},
    {0x92FD,L"Heading 4","4606.9.e1g4e5RKRKeMgOgRdQ7N5K7KK5K59!_XkYlemgqfrdrGqEoDlFkRdRcF`D^E]G]U"},
    {0x92FE,L"Heading 5","pJrGpD`D]F]R^T`UhVjXk[j^g`d``_^`]c_fcgifmdparZpTkPdNdJ!4606.9.e1g4e5RKRKeMgOgRdQ7N5K7KK5K59"},
    {0x92FF,L"Heading 6","4606.9.e1g4e5RKRKeMgOgRdQ7N5K7KK5K59!dJaN^S]Y]^^baeegigndqbr^qYoVkSfRnHnFlDjD!d[gYiYk\\k_h`e`d]"},
    {0x9300,L"Headphone Off","N1W2]5b9f=jEkNkRgSgWhXkYl\\m]q]rZqGo@k9c1]-V+N*G+B-A/A2C3!rvusup-(*'(('*(-37-B+K*h+k-n0q3r;r@oBlCjC[AV>T;R1R2G4B7<Y^Yj[l]obrhrlqpu!gkaj`h`e!9Y<Z<\\<i9k4k1h1Y"},
    {0x9301,L"Headset","5<;4@2I.S.X/a4g<i@kGbG^I\\KYPY_\\c_fdgkgkhgldn`oMoKqKsNvcuisnoqjrdqDp>m9e/`,Z)T'N'G'<,7/34->+D+^,b0f3g:g?eBaC]CPBL>I:G1G3@!9N<O<Q<^9`4`1]1N!k]j_h`c``_`R`PbNkN"},
    {0x9302,L"Heart Crack","N0G,@+:+3-/0*6'='B)J-RLqNrQqoRtJvAt:r6m0g,b+Z+T-!TIUFL<T5Y2a1g3k7n<oBnFmJgQNj1L.D/<3582>1D2I5D;D=MGHMHQMUOURRON"},
    {0x9303,L"Heart Handshake","N0G,@+:+3-/0*6'='B)J-RLqNrQqoRtJvAt:r6m0g,b+Z+T-!A>>B>HAMEOIPNOYF\\E`FjNdT^OZOZS_YY_SZOZO^TdNj4P0J.F.?093582>1A1F3I5!eA`?Y?U@LHIJFHEFFBR6W3[1^1d2i5m9oBmH"},
    {0x9304,L"Heart Off","@0N8W3[1a1g3m9oBmIeSfVgWjWrOuGvBu=r6p2j.c+\\+U,N0F,C+A+?-!rvusup-(*'(('+-2*6(;'?'E*M1VMrQq^cpu!Nj6Q0J.F.@/;27Z^"},
    {0x9305,L"Heart Pulse","N0G,@+:+3-/0*6'='B)J-RLqNrQqoRtJvAt:r6m0g,b+Z+T-!FQK\\M^N^P^Q\\VLXPZQgRNj6R!]KX@X?U>S?RANQJIGGEHCK0K.D/<35;1@1D2N8P7U4Y2^1d2i5m9o?nFlK"},
    {0x9306,L"Heater","P9L0N)L'J'H)F,E0F4I:G@HBJCMBO>!`9\\0^)\\'Z'X)V,U0V4Y:W@XB[C]B_>!<H<F:D7D6F6H7J:J!n=o@odnfmg1h.f.d.>1<=<@9?6<505,7(;'@'d(i,m2n2s5v8s8ndndsfuiujsknnnrltiueu>t:q7m5i6h8h;!<U;S9R6S5U6X9Y;X!HKFKDND]E_G`I_J]JN!WKTKRNR]S_U`X_Y]YN!eKaL`N`]a_d`f_g]gN"},
    {0x9307,L"Hexagon","r]r@p:m7S(N'J(07+;*@*],b0fJuNvRumfpb!k@k^i`PoLn3`2^2>3<L.N.P.k>"},
    {0x9308,L"Highlighter","_]\\]Z\\FHFFGDX3X/T.AA@E@J+^*`+l.nOnZd`ddauQvNuLrKpL!T`Mh1h1bCO"},
    {0x9309,L"History","+B.CACC@A=6<:8A4F2N1S2]5d;g@kIkNiXg]adXiSkIkDi;d5]3X1M/K+L*N+U-[/`7j<mBpHqNrUq[p`miem`pZqTrNqGpAm<e3`/Z-N*D,>.91181-/+-+*.*@!LP[X^Y`W`T^RRLR<Q:N9L:K<KN"},
    {0x930A,L"Hop","1)/','*++/05+=)C'O(V)\\,b0g3i7i@oGsJsLqZu]u_sousturuos_u]uZqLsJsGo@i7i4h0b,\\)V(O'C)=+501,!;c>QCRGaHl!LRQPRJZM]]MZJR!bNkOoZcY!c_l`oo`l_c!c;lHaGTDRCQ>!LFKKDK:I8J7L6V4b0Y.T.J1@77@1J.T.Y0b4J8I:!NbYcZoOk"},
    {0x930B,L"Hop Off","Q.Y/b4M7L9L<O>Y=c;lH^G\\H\\L`NkOoZn]p`s_u]uZqLsJsGo@i7i3g0_+W(R'I'D(?*>,?/A0J.!+='I(U)\\,a1h4i7i?oGsJsLqZu]u_smurvuuvrup-(*'')'+05!;c>QCRGaHl!JRMRX\\MZ!in`l`d!GL:I7K6Y4b0Y.O/E1@5:!NbYcZoOk"},
    {0x930C,L"Hospital","LINJQIRGRCWCY@W=R<Q7N5K7K<F=D@FCKCKG!g/f,d*^'@'<(8*505@0@,B(E'H'k(o*s-u1vkvousruovkuTtPqLmKgK!5o0o.l.K.H1G5G!<o<1>.\\.`/`2`o!gRlRoUolnmlogo!ESDWGYUYXXYUXSURGR!DcDeGgUgXfYdXaU`G`"},
    {0x930D,L"Hotel","C=C;A9?9=;==?\?A?!Q=Q;P9M9K;K=M?P?!`=`;^9[9Z;Z=[?^?!CKBH@G=H<K=M@NBM!RKQHNGLHKKLMNNQM!`L`I^H[HZIZL[N^N!5'0+/..1.k0q4t8vdvitmpnkn1m,i(d'9'!e.g/h2hkgmdoYoY`\\^\\[UWMVDXBZ@\\A^D`Do9o6n5k526/9.!J]R]RoJo"},
    {0x930E,L"Hourglass","j-j)g'5'3(2*3-5.9.9::?IN:^9b9o5o3p2r3u5vgvjukrjpgododbb^SNb>d:d.g.!]9\\<NI@;@.].!@cA`NS\\a]o@o"},
    {0x930F,L"House Plug","IAG@EADCDK@L=P=[?`DcKdKiLlOpRqhrkqnpqlrhrGqCn?U)R(O'J(H).?,B*G*g+k-n0q5rBrEpEmCl4k1i1G3DL/N.Q/kEkgkiikgkVkRjRhRdYc\\a_^`Y`P]LYKYCXAT@RBRKJKJC!YRYZW]F]CZCR"},
    {0x9310,L"House Plus","q;r7p6g5g-d*a-`5X6V9X<`<aEdGgEg<o<!R(M'H).?+C*G+i-n1q5rirnpqkrgrMqKoJlKkMkgkiik\\k\\PZLUKFKCLAN@R@k4k1i2EL.N.R/T.V+T)!GRVRVkGk"},
    {0x9311,L"Ice Cream Bowl","^7Z0T,N*H,B0?7:95=3A2G0H.J.O0S5[>`CbKcKk?l<o?r]r`p`m^lRkQcZb_`g[lTnKmHkGjCg=d:!8G9C;@=?A>E>H@JCKG!RGRCT@X>[>_?a@cCdG!E8H3K2P1T3W8R:N=K:!fQcV\\ZT]N]D\\=X8T5NgN"},
    {0x9312,L"Ice Cream Cone","c9`1\\,Y*R'K'D*>.:4995<2?2C2G5K:NHqLuPuTrcNgKjGkCj?g<!=?\?=B5E1L.Q.V0Y3\\7]>_?c@dDcF`G<G9E8C:@![NNnAN"},
    {0x9313,L"Id Card","fIgFeD]DZFZH[JdJ!9M;Q8T6X6Z8\\<[?WBUGVL\\O\\QZPVLQNLMGLDHAC@@A=B9G!@IBGEGGIGLENBN@L!12-2*4(7';'`(e+h.j1kkkpisgudv`v<t7r4n2k2!l8n:o<o`nbmd2d/d.b.<.:/9!gWgTdR[RYUZX]YeX"},
    {0x9314,L"Image Down","9F:I>LBNFNILLINENAL>I:E9A9>::>9B!@BB@E@GBGEEGBG@E!IrKoJlHkAk\\P_OaPm\\p\\rZr3p/l,g*5*/,,0*5*g+k.p3r!4k2i1g152351g1j2k5kQfKbI^HZJWL7k!`vcumjngldjddjc]`[]]]jWdTdRgSj^u"},
    {0x9315,L"Image Minus","u7u4r2]2Z3Y5Z7]8r8!9F:I>LBNFNILLINENAL>I:E9A9>::>9B!@BB@E@GBGEEGBG@E!4k2j1g233251N1Q0R.Q+N*5*/,,0*5*g+k-n2q5rgrkqnpqlrhrCqAo@lBkQcI^HZJWL7k!kiikgkAk\\P^OaPkZ"},
    {0x9316,L"Image Off","r3q0n-i+C*A+@.A0C1g1j3k5kQeKaL`NaQl[o\\q[rY!purvuuvrup-(*'(('+,0*5*g+k-n1q5rgrlq!9@9F<K?MBNHMOT7k4k2j1g16:?!gkAkTX!BG@F@D"},
    {0x9317,L"Image Play","9F:I>LBNFNILLINENAL>I:E9A9>::>9B!@BB@E@GBGEEGBG@E!4k2i1g152351i2k3k5kLlOoPqOrLr5q1n-k+h*5*1+-.+1*5*g,m/p3rLrNoLlAkM_N]MZIZ7k!shuevbu_s]]NZNWPVSVqWuZv]u!\\Vob\\n"},
    {0x9318,L"Image Plus","u7u4s2k2j)g'd)d2[2Y5[8d8dAgCjAk8r8!9F:I>LBNFNILLINENAL>I:E9A9>::>9B!@BB@E@GBGEEGBG@E!4k2i1g143251Q1S.Q+3+/,,0*5*g,l/p3rgrmpqkrgrKoIlJkLkQdJ_H[IXJ7k!kiikgkAk\\P^OaPkZ"},
    {0x9319,L"Image Up","9F:I>LBNFNILLINENAL>I:E9A9>::>9B!@BB@E@GBGEEGBG@E!IrKoJlHkAk\\P_OaPm\\p\\rZr3p/l,g*5*/,,0*5*g+k.p3r!4k2i1g152351g1j2k5kQfKbI^HZJWL7k!jlmlnhc\\`[^\\SgRiTlWl]f]s`vcsdf"},
    {0x931A,L"Images","DBEEIIMJPJTIWEYAY>W:T7P5L5I7E:D>!K>M<P<R>RAPCMCKA!>';(8*505]6a8d<f@gkgofrduav]v1u-s*o(k'!l.n/o1oJiGcH_KI`@`=`<\\<2=/@.!o\\n_l`S`dPgNjOoS!0o.m.k.9-6*5(6'9'k(o*s-u1vdvfugrfpdo"},
    {0x931B,L"Import","L[N\\Q[_M`K_H[HRQR.Q+N*L+K.KQAH=H<K=M!02*4(7';'`(e+h.j1kkkpisgudv`u;t7r4o2k2]2Z3Y5[8l8o;o`mckd2d/c.`.;18A8C5B3@2"},
    {0x931C,L"Inbox","44'N'e(i*l-n1nknonskuhvduMi4f1c/`.<.70!:6=5a5c7mK\\KZLTVIVCLAK0K!odnfkh0g.d.R>RD[G\\V\\X[^RoR"},
    {0x931D,L"Indent Decrease","H6H:K<o<q;r9q6o5K5!*N+Q:_<`?_@]?Z3N?B@@?=<<:=+L!HLHOKRoRqQrNqLoKKK!HaHeKgogqfrdqao`K`"},
    {0x931E,L"Indent Increase","H6H:K<o<q;r9q6o5K5!+[+_/`?Q@N?L0=.<+=+A7N!HLHOKRoRqQrNqLoKKK!HaHeKgogqfrdqao`K`"},
    {0x931F,L"Indian Rupee","f0g-d*9*6-6/71C1I2N5P9R<9<6=6A7CRCPGNKIMCN7O6Q5R6TVrYrZpYlAUKTRPVJXCdCfBg?e=X<W6S1d1"},
    {0x9320,L"Infinity","NIFA?=8<2>-A(H'N(U+Y-\\5`;`A^G[NTSYY]^_d`g`m]rYuTvNsEo@j=d<^=VA!JN@W<Y9Y5Y1W.R.N.J1F5D9C>DCGIM!RN\\F`DdChDkFnJoNnRkWhYdY^XZUSO"},
    {0x9321,L"Info","PCQAQ?P=M=K?KAMC!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!QLMKKNK]L_N`Q_R]RN"},
    {0x9322,L"Inspection Panel","?\?@<?:<9::9<:?<@!c?d<c:`9^:]<^?`@!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!?a?_>];]9_9a;c>c!cac_b]_]]_]a_cbc"},
    {0x9323,L"Instagram","c=e<e9c7a7_9_<a=!_I\\CV>Q<I=C@>F=M>TBZF^M`T_Z[_U`N!YPXTUWPYLYHWFUDQCLDIGEKCPCTEXHYK!9'4(.,*2'8'`(g*k,n1r9u`vgtkrnprkudv<t5r1p.k*d'!c.h0k3o:o`nekjen`o<o7n3k.e.`.<.71350:."},
    {0x9324,L"Italic","F.D1F4T5Ah4h2k4nUnXmYkWhHh[5i4k1j/g."},
    {0x9325,L"Iteration Ccw","nAj7c/_+Y)T'H'>+9/370</B/M0R5[>cIgcgZqZs]v_umfndma_S]RZTZWc`J`A];W6P5G6>;7A1J.N.W/[1b7f>hIjJmJnH"},
    {0x9326,L"Iteration Cw","6>;7A1J.N.W/_4d:gBhGfPbW[]S`9`CWBS@R=S/a.d/f?uBuCq9gOgZe_cg\\jWlRnGl<j7c/^+Y)O'I'C):.370<.G0J2J4I"},
    {0x9327,L"Japanese Yen","9*6,60KG7H6I6L9NKNKV7V6X6Z9\\K\\KpMrOrRoR\\d\\gZgXeVRVRNdNgLgIeHRGf0g,e+a,N@;,"},
    {0x9328,L"Joystick","@;DBGEKFKV<V<R;O9N6O5R5V/W-Z+]+i-n1q5rhrkqnoqkrgr^q[nXiVRVRFVEYB\\;\\6Y/U,P+L+G,D/A3@8!G6I4L2Q2T4U6U;S>Q@L@I>G;!khjjgk4k3j1h1`3]5\\h\\j]k`"},
    {0x9329,L"Kanban","KLMNONRKR5Q3N2L3K5!6_:`<]<5;39263555]!ajejggg5f3d2a3`5`g"},
    {0x932A,L"Key","[CaIfKjIrAt>t:l1r+q(o'l(LHFE>D6E/I*O(R'[(c,i3o:rBrFpMmRfU_UVTRQM!g6m<fD`>!/U1P8K>JDKINMUN[MaKeDj>k8j1e/a.["},
    {0x932B,L"Key Round","Y?[B_CcAd=a:^9Z;!*_(b'f'p)s+u.v9v<t?q@kFjIhJeJ`P_T[^\\eZlVoStLvDu<s5n/k,c(\\'X'Q)M+G0B7@?AH!GLHIG?I9N2S/Y.a/i3m8o>nGlLhQcT]URUMYHZE\\D_Dd>d;f9i9o.o.f.e"},
    {0x932C,L"Key Square","_JaJcHcEX:U9S:R<S?!@8=<=A>E@I*_'c'p)s,u9v<t?q@kEkHiJfJ`P_S\\W_[`_`c^rOuJuDr>^*Y'S'O)!OWHZE\\D_Dd>d;f9i9o.o.f.eEN!T.W.Z/mCoEoHmK`X^Y[YXXEDCBC?E<"},
    {0x932D,L"Keyboard","<A<?:=7=6?6A7C:C!JAJ?H=F=D?DAFCHC!YAY?W=T=R?RATCWC!gAg?e=c=a?aAcCeC!COCMAK?K=M=O?QAQ!0.,/*2(5'8'd(h*l-n1nknonskuhvdv9u5r1o/k.!l5n7o9odmgkh2h.f.d.9/625!QOQMPKMKKMKOMQPQ!`N_L]KZLYNZQ]R_Q!d]cZ`Y<Y:Z9]:_<```c_"},
    {0x932E,L"Keyboard Music","JAI=G<9<6=5@6B9CGC!YAY?W=T=R?RATCWC!gAg?e=c=a?aAcCeC!0.,/*2(5'8'd(h*l-n1nknonskuhvdv9u5r1o/k.!l5o8oK.K.805!odnfkh0g.d.R5R6^9`<^<RDRD^G`J^JRRRR^U`X^YR`Ra^d`g^gRoR"},
    {0x932F,L"Keyboard Off","E.C0C3F5k5n6o9o^qau`v^v9u5s2o/k.!Y@X=U<S=R@SBUCXB!g@f=d<a=`@aBdCfB!COCMAK?K=M=O?QAQ!suusup-(*'(('++0(4'9'd(h*k-n1njnpu!9C<AUY;Z9[:_<`[`ch2h/g.d.9.6058=6?6B"},
    {0x9330,L"Lamp",".M.P1RKRK`EaBb?d=h=s@v]v_u`r`k^eYaR`RRkRmQnN`)]'@'=(!Z.fK6KB.!CjEhFgVgYjYoCo"},
    {0x9331,L"Lamp Ceiling","R*O'M'K)K9996:'](_*`@`AeDjHmMnSmXj[e\\`r`u_v]f:d9R9!V`UdSfNhIeGcG`!mY/Y;@b@"},
    {0x9332,L"Lamp Desk","L'H(=3=6@:.M.P7`0b,f+i*r-uKvNsNiLeJcGa>`5OE?HBOZO[R\\T[r=r;p9W2!E5K/Q5K;!SSNAV9h>!1j3h4gDgGjGo1o"},
    {0x9333,L"Lamp Floor","6B5E7FKGKoBo@rAuCvYv[u\\rZoRoRGdGfFgC[(Y'C'A(!W._@>@F."},
    {0x9334,L"Lamp Wall Down",".E1G=FBBC<O<R>RNKNHP=j=l?nknnlnjcO`NYNY>W:T7P5C5B0>,9*0+..!51:1<4<=:@5@!^UfhEhMU"},
    {0x9335,L"Lamp Wall Up","=I=L?NRNR^O`C`B[>W9V0V.Y.o0r9r>qBlCgPgTfWbY_YNkNmMnKc0`.K.H/!^5fGEGM5!9\\;]<`<i:k5k5\\"},
    {0x9336,L"Land Plot","f7g4e2P'N'L(K*KNLQOQQORB!\\5R:R0!NYAQBPCNBL?K*W'Z'](`*cItNvStrcu`v]uZsW]K[LYNZP[Q!N`[hNoLnAh!bUo]bdU]!:d.\\:UG]"},
    {0x9337,L"Landmark","/:.>1@k@m?n=m9O'L'!=9N._9!:H6H5K5d6f9g;f<d<K!HHFHDKDdEfGgIfJdJK!XHTHRKRdSfUgXfYdYK!eHaH`K`dafdgffgdgK!rsrqoo.o+p*r+u.vov"},
    {0x9338,L"Languages","B-C)A';'9)9+;-@.!X6X3U2*2(3'6*8H8D>>D6=3=2A9I/S.U/X1Y4X>NHXKYMXNUMSCIJBP8W8!`K]MKqKsNvPuWgigotqutuusuqcM![``Vf`"},
    {0x9339,L"Laptop Minimal","3.0/-2+7+W,Z.^2_5`g`l_p\\qYrVr9q4n0k/g.!g5j6k9kUkWiY5Y3Y2W192735!snulujrh*h(i'k(m*n"},
    {0x933A,L"Lasso","=dHgUgbcl\\pWsRuMvGuAs;p6l2b+\\)U'N'G';+5.02*;'A'G'M)R,W+[+_-d2g3l6p:u=v?t@r:k9f!1S.M.G0>5794C/N.T._1g7m>nCnKkTcZZ_T`L`A^?^?Y<T7R!4`1^1[4Y6Y9[9^6`"},
    {0x933B,L"Lasso Select","/P.H.C2:94=1H.N.Z/_1g7m>nCoHnOpQsQtOvHuAs;l2g.[)N'G';+12,7)<'A'K)Q,W*\\,b.e2g4m7r:u=v?t@r:k9f=dHfJeJcI`?^?Y<T7R1S!4`1^1[4Y6Y9[9^6`!WvZtcgrguevct_YIWHSJRMRqSt!k``a^bYjYR"},
    {0x933C,L"Laugh","FFGCFAC@AA@CAFCG![F\\C[AY@WAVCWFYG!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!7O6P5S8Z:]=`CdJgRgVf]bb]dZgSgPdN!_U[[W_N`H`C]?Y=U"},
    {0x933D,L"Layers","R(O'K'*6':(?+CJQNRSQqCt@v;s7!o<NK.<N.!O]M\\,M)M'O'R)TJcNdRctTuRuOsMqM!OoMn,_)_'a'd)fJuNvRutfuduas_q_"},
    {0x933E,L"Layers 2","rFuCv@u=s:S(O'K'*:(<'@)D9N)W'['_*cItMvQurctav\\tXcN!]Ro]OoLn.]@RJXNYSX!PRLR.@N.P.o@"},
    {0x933F,L"Layers 3","R(O'K'+6(8'<'?)A1E*I'L'P)S1W*Z(\\'`(d+gJuNvRurfudv`u^s[lWsTuPuMtJlErBt@v<u9r6!JQNRRQdIoNN].N9I!o<NK.<N.!JcNdQcd[o`No.`9["},
    {0x9340,L"Layout Dashboard","W+T-R0R=TAYCkCnCpAr=r1q/p,k*!k1k<Y<Y1!0+,-+0*K,N.Q1RDRGPJNJKJ1I.G,D+!C1DK1K11!WKTMRQRkSoVqYrkroqqnrkrRqNoLlK!kRkkYkYR!0Y,\\+_+l-p1rCrFqIpJlJ`J^H[DY!C`Dk1k1`"},
    {0x9341,L"Layout Grid","0+,-+0*D,H.J1JDJHIJGJCJ1I-D+!C1DD1D11!W+T-R0RDTHVJYJkJoIqGrCr1p-l+!k1kDYDY1!0R,T+X*k,o.q1rDrHpJnJkJYIUDR!CYDk1k1Y!WRTTRXRkToVqYrkropqnrkrYpUlR!kYkkYkYY"},
    {0x9342,L"Layout List","q4r0o.U.S/R1S4U5o5!/+,-+0*D,H.J1JDJHIJGJCJ1I-D+!C1DD1D11!rErBo@U@SARCSFUGoG!q[rXoVUVSWRYS[U\\o\\!/R,U+X*k,o.q1rDrHpJnJkJYIUDR!CYDk1k1Y!rlrjohUhSiRkSmUnon"},
    {0x9343,L"Layout Panel Left","X+T-R0RDTHVJYJkJoIqGrCr1p-l+!k1kDYDY1!0+,-*1+m-p0rFrIoJkJ/H,D+!C1Dk1k11!WRTTRXRkToVqYrkropqnrkrYpUlR!kYkkYkYY"},
    {0x9344,L"Layout Panel Top","0+,-*1+D,H/J1JkJoIqFr0p-n+k*!k1kD1C11!0R,T+X*k,o.q1rDrHpJnJkJYIUDR!CYDk1k1Y!WRTTRXRkToVqYrkropqnrkrYpUlR!kYkkYkYY"},
    {0x9345,L"Layout Template","0+,-*1+D,H/J1JkJoIqFr0p-n+k*!k1kD1C11!0R,T+X+l-p1rKrMqPpRkRYQVOTKR!KYKk1k1Y!_R[TYXYkZn\\q_rkrnqqorlrYqVoTmR!kYkk`k`Y"},
    {0x9346,L"Leaf","QnXl^idel[oTqNrGq>n1j)h'f'^.Y1A7<99<3B/J.T0[+`(g'n(q+r-p.i3b9hAmJn!Gg@e;a8^DZLVTQUMSKQKKODS6X5P5L8F=A@?C=[7b4g0j<kGkMgWc\\[cPg"},
    {0x9347,L"Leafy Green","-h'r't)u+u4o:n?oIuQuUtYr\\o_kdjigkdn_n[nWsRuKuEs@u;u5t0q,l)g'b']*W'R'K)F/>.72372>+C'J'O(S-^/c!6b3[.R.M/I1F8B9;;7@5I6N0S.W.]1e.i.l0n3o8k@nFoJmOfTh\\g_db`dZdVlSnPoJnBi:gc?c;`9^:"},
    {0x9348,L"Lectern","g.f*c'U'R)S-U.`.`5-5*6(9'>+J-N2Q<R=p>r@uCvZu]t_r`o`RiQnOqJv=u9r6o5g5!4K2I.<o<kIhK`K^F[DCDAD>F<K!YJYoCoCJ"},
    {0x9349,L"Letter Text","q;r7o5Y5W6V9W;Y<o<!HTLUNSNPA4>2:285+P+S,U/U1S3NEN!<;BG6G!rOrMoKYKWLVNWQYRoR!rerco`.`+a*d+f.gog"},
    {0x934A,L"Library Big","\\/Y,V+M-K,H+1*.+,-*1*k+n-p1rGrJqLoNkNG]o`qcrloolpipf!N4U2iibk!9k1k1191!G1Gk@k@1"},
    {0x934B,L"Life Buoy","22,:)@(G'N'U)\\,b2j:p@sGuNvUu\\sbpjjpbs\\uVvNuGs@p:j2b,\\)V(N'G'@):,!@D=H<N=T@X5c0Z.T.N0C5:!D]K`N`T_X]cgZmTnNoCm:g!]X`R`N_H]Dg:mCnHoNmZgc!X@T=N<H=D@:5C0H.N.Z0c5!EIIELCPCTEXIYLYPXTTXPYLYIXETCPCL"},
    {0x934C,L"Ligature","IQJNILGKCKC>F9J5N5T7Z<];^9^7Z2S/K.F0A4>9<?<K7K5N7Q<R<h9h6i5k7nGnJlJjHhChCRGR!UhSiRkTndnglgjeh`h`N^KUKRMROTQYRYh"},
    {0x934D,L"Lightbulb","]TdJgBg<f7a0[*R'I'E)>-;0776<5A8I>RAWCYEXGUEO=E<A<=>7B2H/K.Q.W0\\4_9`@`E^HXOVVWXZY\\W![f\\cY`C`Aa@dAfCgYg!XuXqUoGoEpDrEuGvUv"},
    {0x934E,L"Lightbulb Off","dKgEg=d4_-W)O'F(@,?/A1J.N.U/Z2^7`>`C\\J]M`ObM!6;5C7H>RBXEXGUDN>G<Apurvuuvrup-()'')'+!\\e[aY`C`Aa@dAfCgYg!XsXpUoGoEpDrEuGvUv"},
    {0x934F,L"Link","FVIXN[V\\^[eVrIuBu>u7s3o.i)b'[(X)Q-J4J7L9P8V2Z/_.d.h0l4n9n@jG\\TWVRUNTGNEODQ!WGTDOAG@?B8F+T(['_(e)i-o3s;uAuEtKoRhRePdMdGjBm>o9n4l0h.d.\\2V@IEGKGOIUNXMYK"},
    {0x9350,L"Link 2",":]5[0V.N.I3C7@<@C@F?F;E9992<,A(G'N'R*Y.^4b9cCdFaF_E]!_Q`M]K@K=L<N=Q@R]R!e@kEnIoNnSjYe\\`]Y]W^V`Xc`dhbn^rYtVvNuJsDn>h:d9Y9V;V=X?"},
    {0x9351,L"Link 2 Off","d@jCmHoKoPkZn\\p\\tVvOtGp@l=e9Y9V;V=X?!up-(*'(('*(-5:1<,@*D'J'R*Y,\\2a8cCdFaF_E]:]5[1X.S.N0G5B;@FK?K=M=Q@RMRpurvuuvr"},
    {0x9352,L"Linkedin","'3(6+:/<3<6;:8<4<0;,8)4'0',()+'/!.1/.2.5/523515.3!X=T>MBIFELDUDpGrUrXqYoYUZR]R_R`U`oaqdrsrvovUuQrImCf>a=!cDfFkJnOoVokgkgReObL\\KYKVMSRRkJkJVKRMLQGVD]C!'p*r9r<p<C:@*@'B!5k.k.G5G"},
    {0x9353,L"List","0;1906.5+6*9+;.<!r:r7o5@5=6<9=;@<o<!1O1M/K-K+M+O-Q/Q!qQrMoK@K=L<N=Q@RoR!1e1c/a-a+c+e-g/g!rerco`@`=a<d=f@gog"},
    {0x9354,L"List Check","+6+:.<]<_;`9_6]5.5!+L+O.R]R_Q`N_L]K.K!+a+e.gKgMfNdMaK`.`!`ncmq_r]qZoYlZ`fZaWaVdWf^m"},
    {0x9355,L"List Checks","q;r7o5R5O6N9O;R<o<!5G7FF7G5F3C2A35?/9+:*<+?3F!qQrMoKRKOLNNOQRRoR!6jF[GYFWCVAW5c/]+^*`+c3j!rerco`R`OaNdOfRgog"},
    {0x9356,L"List Collapse","q;r7o5G5E6D9E;G<o<!:>9<03.2+3+62>+F+I.J0I9@!qQrMoKGKELDNEQGRoR!:]0S.R+S+W2^+f+j.k0j9a!rerco`G`EaDdEfGgog"},
    {0x9357,L"List End","+6+:.<]<_;`9_6]5.5!+L+O.R]R_Q`N_L]K.K!k^h`]``^`[^Z[ZSaReZm]n_m`k]gjgmfpbr]r9q6o5l6k9!+c+f.gGgIfJdIaG`.`"},
    {0x9358,L"List Filter","p<r:r7o5.5+6*9+;.<!cQcM`K<K:L9N:Q<R`R!XfXcU`G`EaDdEfGgUg"},
    {0x9359,L"List Minus","+6+:.<]<_;`9_6]5.5!+L+O.RKRMQNNMLKK.K!WLVOYRoRqQrNqLoKYK!+a+e.g]g_f`d_a]`.`"},
    {0x935A,L"List Music","+6+:.<]<_;`9_6]5.5!q6o5l7kPfNaO\\SZWY[[a^dbffglfocq_r[r9!c``\\aXeUhVkZj^g`!+L+O.RNRQQRNQLNK.K!+c+f.gNgQfRdQaN`.`"},
    {0x935B,L"List Ordered","q;r7o5G5E6D9E;G<o<!0D.G0J9J<H;E8D896606.7/;2<2D!qQrMoKGKELDNEQGRoR!8`<Z<W:T8R5Q2R/S.U/X1Y4X5Y/a.d/f1g9g;f<c:a!rerco`G`EaDdEfGgog"},
    {0x935C,L"List Plus","+6+:.<]<_;`9_6]5.5!+L+O.RKRMQNNMLKK.K!a[d\\gZgRpQrNpKgKgBd@aB`KXKVNXQ`R`Y!+c+f.g]g_f`d_a]`.`"},
    {0x935D,L"List Restart","+6+:.<o<q;r9q6o5.5!+L+O.R<R?Q@N?L<K.K!HXKYZX\\W[SYRSRWN\\LcMhQjUk[iaeeag[hUfPaMaKbLfPjUm[ncmkipbrYrUoOkJhHbF[FTHNMNFKDHEGGGU!+c+f.g<g?f@d?a<`.`"},
    {0x935E,L"List Start","+6+:.<G<I;J9I6G5.5!`3_/[.S6R:ZB]C_B`@]<h<k>kdmgpgrdq<o9k6]5!+L+O.R]R_Q`N_L]K.K!+c+f.g]g_f`d_a]`.`"},
    {0x935F,L"List Todo","q;r7o5R5O6N9O;R<o<!02,4+8*G,K.M1N@NDLFJGGG8E4A2!@8@G1G18!qQrMoKRKOLNNOQRRoR!6jF[GYFWCVAW5c/]+^*`+c3j!rerco`R`OaNdOfRgog"},
    {0x9360,L"List Tree","=6=:@<o<q;r9q6o5@5!2Q@RBQCNAK4K2I1G17.5+6*9*]+a.e3g@gBfCdAa4`2_1\\!OLOORRoRqQrNqLoKRK!OcOeRgogqfrdqao`R`"},
    {0x9361,L"List Video","+6+:.<]<_;`9_6]5.5!+L+O.RNRQQRNQLNK.K!Ze\\g^gp\\rZqW^K\\KZLYN!`^`ThY!+a+e.gNgQfRdQaN`.`"},
    {0x9362,L"List X","+6+:.<]<_;`9_6]5.5!+L+O.RKRMQNNMLKK.K!VUWXZX`SfXjXjTeNjHjEfD`IZDWEVH[NWS!+c+f.g]g_f`d_a]`.`"},
    {0x9363,L"Loader","M<Q;R9R*Q(N'L(K*K9!@BB?A=7251221527=A!k3h1e2[=Z?[A]B`Aj7!<O;L9K*K(L'N(Q*R9R!uOuMrKdKaL`NaQdRrR!ikkije`[]Z[[Z][`ej!B\\@Z=[2e1h2j5k7jA`!MuOuRrRdQaN`LaKdKr"},
    {0x9364,L"Loader Circle","kRiZdabd[hSkKkGj@g9b5\\2T1L3D7=<7@5G2O1W3Z2[0[.Y,U+O*F+A-8219-B+G+P+V._1c5g<mAoJrPrYp^nfilao]rSrNqLoKlLkN"},
    {0x9365,L"Loader Pinwheel",">*5005,:)@(G'N'U)\\,b0h8n@sGuNvUu\\sbplhpbs\\uVvNuGs@p:h0b,\\)U'N'G(!E0L2R7T>SCPHL@G<D:<94:95>2A1!.L1E5B:@?@DBGEJIBI:K5P3S0[.T!GPCVB]BaEhKoCm>j:g7`7Y:T@PEO!cgZlUlPjLgJbI]JXLTP\\Va\\c`dhb!oQmVjYc]^]Y[UXSS[TaQdOjIlBnH!UMYEZ?Z;X4S.Z0a4d8f<eDbH\\L"},
    {0x9366,L"Locate","R*O'L(K*K2D4<85@3E2K)K'N)Q2R4X8`@gEiKjKsNvQsRjXi\\gd`iXjRsQvNsKjKiEg@a9X4R2!:G=@C;G:N8V:\\=aCcGdNcVaY\\_VcNdGcCa=\\:V8N"},
    {0x9367,L"Locate Fixed","Q)O'L(K*K2E3@59<4D2K)K'N)Q2R4X8`@gEiKjKsNvQsRjXi\\gd`iXjRsQvNsKjKiEg@`8X4R2!;C=@C;J9R9Y;_@aCdJdRaY_\\YaRdJdCa=\\;Y9R9J!@QBVGZL\\Q\\VZZV\\P\\KZGVBP@K@GBBG@L!GLIILGQGSIULUQSTQULUISGQ"},
    {0x9368,L"Locate Off","Q)O'L(K*K2E3D6E8G9M8R9V:\\=aCcGdNcVeXiWkRrRuQuMsKjKiEg@a9X4R2!*K'M(Q*R2R4X9a@gEiKjKrMuOuQsRkXi`dpusuusup-(*'')'+8=4D2K![`RdJdCa=\\:V8N:G=B"},
    {0x9369,L"Lock","d<b5`1\\,V(N'J'D*>.<2989G3G/I,L+P+m,p.s1u5vgvkuorqorkrPpLmIiGdG!@:B5G0N.S.X1\\7]<]G@G!4NiNkPkRkmingo3n2m1k1P"},
    {0x936A,L"Lock Keyhole","d<b5`1\\,V(N'J'D*>.<2989D3D/E,I+L*k+o.s1u5vgvkuorqorkrLpImEiDdD!@:B5G0N.S.X1\\7]<]D@D!hJjLkNkkkmin5o3n2m1N2L3K!G^JbMcPcT`U^U[RWOVMVHYG\\!N]N\\N]"},
    {0x936B,L"Lock Keyhole Open","@:A6C2F0J.O.U/]6`6a3_/[+R'L'F)>.:69D3D/E,I+L*k+n-r0t5vgvkunsqprkrNqKpHlEhD@D!hJjLkNkkkmin5o3n2m1N2L3K!G^JbMcPcT`U^U[RWOVMVHYG\\!N]N\\N]"},
    {0x936C,L"Lock Open","@:A5D2H/M.R.X1[5]:^<b;c9b4_/\\,V(O'I(E)?-;2989G3G/I,L+P*k+n-r0t5vgvkunsqprkrRqNpKlIhG@G!4NiNkPkRkmingo3n2m1k1P"},
    {0x936D,L"Log In","-K*N+Q.RQRD_DaGdIc[Q\\N[LI:G9D;D=QK!i1k3k5khjjhkXlVoXrkqonrjr5q1n-i+Y*V-V/X1"},
    {0x936E,L"Log Out","4k2j1g143241E1G.E+2+-.+3*g+k.p3rCrFpFmEl!AL@OCRgRZ_Za]d_cqQrNqL_:]9Z;Z=gKCK"},
    {0x936F,L"Logs","4:4615-6*9+;.<3<!F:F6C5?6<9=;@<E<!r:r7o5R5O6N9O;R<o<!4O4L1K-K*N+Q.R3Q!FOFLCK?K<N=Q@REQ!rOrMoKRKOLNNOQRRoR!4e4a1`-a*d+f.g3g!GdFaC`?a<d=f@gEg!rdqao`R`OaNdOfRgogqf"},
    {0x9370,L"Lollipop","*K,V/[6c;fEjKkVi_dmrprrpqld_iVjPkJi@c6[/Q+J*@,:/26/;+E!2F5>7:>5F2O2W5^:bBdFdNbT`V[ZU]R]K\\FYBTAQ@KAEEAI@M@RBTEUIVKTNRNONNILGHHGKHOKRNURUWT[P\\K[DX?V=N9G9?=;A9G9O;T?ZB^IbPcFd>a7[5W2O"},
    {0x9371,L"Luggage","gnljnen@m;k8h6`5`0_,\\*Y(U'G'B(?*=-<5754709/<.d/i2l6n9s<u@vEtHrJnSnTrXt[u_uds!`<e<h?hdfgdc`a!6g5d5?7<<<<a9c!C<Y<YaVcShJhGcCa!C0F.V.Y0Y5C5!<j>gAgCjClAo>o<l!Yi\\g_h`j`m]o[nYl"},
    {0x9372,L"Magnet","RDUDWEYHXJAa@dAfOuRvTul\\rSuIs?o5k1c+])S(J*@0(H'K(M6[9\\;[!:@E5L0T.\\/c3i9m@nDmMjThX]cSY]O_L_F\\AW>T=P>M@CI!?N9T/K5E!HdN^XgRm"},
    {0x9373,L"Mail Check","ITMURToBoSrUuTvRv9u5s2p/k.1.-/*1(5'9'd(h*k-n1nNnQmRkQiNh2h.f.d.B!PNLN.:.625k5n6o:!drfqucv`u^r]p^dj^dZeYgZjaq"},
    {0x9374,L"Mail Minus","ITMURToBoZr\\u[vYv9u5s2p/k.1.-/*1(5'9'd(h*k-n1nNnQmRkQiNh2h.f.d.B!PNLN.:.625k5n6o:!ujufrd]dZeYgZj]krk"},
    {0x9375,L"Mail Open","q?S(M'H)+?(C'G'k(q,t1vkvqttpvkvFtB!Q.nENYLY.EL.N.!okmnko0o.m.k.MI^N`T^oM"},
    {0x9376,L"Mail Plus","ITMURToBoSrUuTvRv9u5s2p/k.1.-/*1(5'9'd(h*k-n1nNnQmRkQiNh2h.f.d.B!ONLN.:.625k5n6o:!euiujskksjvgsdkdj[gYd[dd[dYg[jdkdr"},
    {0x9377,L"Mail Question","ITMURToBoJrLuKvIv8u5s2p/k.1.-/*1(5'9'd(h*k-n1n^namaj^h2h/g.d.B!ONLN.:.625k5n6o:!f]iYlYnZo\\n^hbhejglgpescu`v\\uXrUoSjRfSbV`Za\\c]!iukvmunrmpkoiphr"},
    {0x9378,L"Mail Search","ITMURToBoQrSuRvPv9u5s2p/k.1.-/*1(5'9'd(h*k-n1nLnOmPkOiLh2h.f.d.B!ONLN.:.625k5n6o:!drkpqusuusuqpkrdq_nZiWdV_WYZW_VdWiZn_q!bk`j]h\\b]``]e\\h]j`kejhhj"},
    {0x9379,L"Mail Warning","ITMURToBoJrLuKvIv8u5s2p/k.1.-/*1(5'9'd(h*k-n1n^namaj^h2h/g.d.B!ONLN.:.625k5n6o:!iflgndnUmSkRiShUhd!iukvmunrmpkoiphr"},
    {0x937A,L"Mail X","ITMURToBoSrUuTvRv9u5s2p/k.1.-/*1(5'9'd(h*k-n1nRnTmUkTiRh2h.f.d.B!ONLN.:.625k5n6o:!orrprmlgraq^m]gca]^^]acg]m^qargllq"},
    {0x937B,L"Mailbox","?I?F=D7D6F6H7J<J!aLdNgLgCfAd@Y@WAVEXF`G!vCu=r8m4g2:233.6+9(>'A'`(d,i1kkkojsgub!A:E?GCGbDd0d.b.`.E.A2;69:8!MdNBM>I8d8h9k;n@oDo`nckd"},
    {0x937C,L"Mails",">.;/82575Y6]9a<c@dkdocs`u]vYv9u5r1o/k.!WGTG<:<7>5@5k5n6o:!QMUNYMoBoZm\\k]@]=[<Y<B!'i(l*o-q1rdrfqgofldk2k/j.g.@-=*<(='@"},
    {0x937D,L"Map","C+?,.5+8*i,m/o3pDhUpZq^pogqerbr3q/m-j-Y4G,!G3V;ViGb!@b1i1;@3!]:k4kb\\i"},
    {0x937E,L"Map Pin Check","@IBNERKUPUUSYP\\J\\E[@W<Q9L9G;C>@D!GFHCJAP@RAUCVHUKRMMNJMHK!mPnHnBj7c.Y)N'C)>+62270<.G/M4Z8`@jGrLuOuRtVpVnSlNoAa:W5L5G6>;7A1J.S.[1b7f>hGfShUjU!dnfmu_v]uZrYpZdf^aZaYdZfam"},
    {0x937F,L"Map Pin Check Inside","IQMQ[B\\@[=Y<W=KIEDAE@H!nGl<g2_+Z)N'C)>+9/370<.G/M1T7`@jGrKuNvRtYne`lTnM!gLcW\\aNoAa:W7R5L5G6>;7A1E/N.W/[1b7f>hG"},
    {0x9380,L"Map Pin House","9I;N>RDUIUNSRPUJUES@P<J9E9@;<>9D!@DBAD@J@LANDNJLMJNDNBM@J!Ai6\\0R.L.G/>1:74>/B.G.P/W4]:_>`GbJeJgHgBe<`3W+L'A'7+2/+7)<'B'G(N*T0`9jCtFvIuJrIpGo!ovstupu^s[gSdRaRU[S]R`SqUtXu!YoY`dYo`oogogfddaf`o"},
    {0x9381,L"Map Pin Minus","@IBNERKUPUUSYP\\J\\E[@W<Q9L9G;C>@D!GFHCJAP@RAUCVHUKRMMNJMHK!jWnMnGnAl<j7c/Z)T'N'C)9/370</B.G/N1T4[<eDnLuOvRtVpVnSkNoAa:W5L5G6>;7A1J.S.[1_4d:gBgJdTdWfXhY!ufucr`]`ZaYdZf]grg"},
    {0x9382,L"Map Pin Minus Inside","ZJ\\H\\FYDCDAE@GAICJ!nGl<g2_+Z)N'C)>+9/370<.G/M1T7`@jGrKuNvRtYne`lTnM!gLcW\\aNoAa:W7R5L5G6>;7A1E/N.W/[1b7f>hG"},
    {0x9383,L"Map Pin Off","K.T.Y0^3b7f?gDgKeReUhWjVnMnDl<g3_,Y)R'K'D)?+>-?0B0!RAWGZG\\F[BY=T:O:N;N>!suusup-(*'(('*(-27/>.E/M1T8`DnKuMvPuWpaepu!@EAMDQJTPU\\aNoAa:W7R5L5G5B7<"},
    {0x9384,L"Map Pin Plus","@JBNGSLUQUVSZN\\I\\DZ@V;P9K9G;B@@E!GDIBL@Q@SAUDUJSMQNLNIMGJ!nMnBl<g3^+T'H'>+9/370</B.G/N4[@jJtMvPuStVpVnSkQlNoHi=\\7R5L5B6>;7A1J.N.W/_4d:gBhMlN!ufucsak`jXgVdXd`[aYd[gdgdpgrjpkgrg"},
    {0x9385,L"Map Pin Plus Inside","KSMUQTRRRJZJ\\GZDRDQ;N9K;KDBD@GBJKJ!nGl<j7g2_+Y)T'H'>+62370</B.G/M4Z<eJtMuOuSt]jh[mN!cW\\aNoAa:W7R5L5B6>;7A1E/N.W/_4d:gBgL"},
    {0x9386,L"Map Pin X","@JBNGSLUQUVSZN\\I\\DZ@V;P9K9G;B@@E!GDIBL@Q@SAUDUJSMQNLNIMGJ!NoAa:W7R5L5B6>;7A1J.N.W/_4d:gBhHgNhQkQmPnGnAl<j7c/^+Y)N'C)9/370<.G/M1T4[<eDnKuPuTsTpRnPn![m]p`pgiopsosllds\\sXoXg_`X\\X[\\cd\\j"},
    {0x9387,L"Map Pin X Inside","BOCRFSNLVSZRZOSGZ?Z<V;NBF;C<B?IG!nGl<j7g2_+Y)T'H'>+62370</B.G/M4Z<eJtMuOuSt]jh[mN!cW\\aNoAa:W7R5L5B6>;7A1E/N.W/_4d:gBgL"},
    {0x9388,L"Map Pinned","DAEEHHLJPJSIVFYBY>W;U8P5M5I7F9D>!J?L<O<R>R@PCNDKB!g<e7a0[*W(N'I'B*>-93775@7I<R3R1T/V'm'q)s+u.vovstuqumnVlTiRaReJgE!AYJbNdSb\\YgYoo.o5Y!]KUVN]DR>G<C<==9@4E0H/N.U/Z2^7`=`C"},
    {0x9389,L"Martini","5*2,20KLKo?o=q=s@v^u`r^oRoRLj0j,g*!NF<1`1"},
    {0x938A,L"Maximize","3+.-+2*@-C/C1A143251@1C/C-A+!r3p.k+]*Z-Z/[1h1j3k5k@mCpCrA!+i-n2q@rCpCmAl4k2j1g1]/Z-Z+[!irnpqkr]pZmZl[khjjgk]kZmZp[r"},
    {0x938B,L"Maximize 2","lEoGrEr.q+o*Y*W+V/X1g1SERGSIUJXIk6!JUHRES1g1X/V+W*Y*o+q.rCrFqGoEl6kIX"},
    {0x938C,L"Medal","4(1**4)7(:*>:Z9`:h>nCrFtNvVt\\p`kbhd`cZs=t9s5k*f'9'!;.a.[9B9!FMAP=S/:/750!F@W@PKMK!h0m7m:_S\\PWM!BYGTLRQRVT[Y]^]c[hVmQoLoGmBh@c@^!LfOgQeR]OZKZI[I^K`Kd"},
    {0x938D,L"Megaphone","*U,X4Z5`6d:h?jDkJhNeP`ngpgrdr7p6n5-G+I*K!I_HbEc@d<a;\\!k=k`1S1M"},
    {0x938E,L"Megaphone Off","q6n5S=Q@RBUCk=kZl]o^q]rZr9!rvusup-(*'(('*(->C-G+I*K+W-Y4Z5a8f<iCkKhNeP`_dpu!V[1S1MCH!I_Ec@d<a;\\"},
    {0x938F,L"Meh","FFGCFAC@AA@CAFCG![F\\C[AY@WAVCWFYG!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!_[`X]V@V=W<Y=[@\\]\\"},
    {0x9390,L"Memory Stick","A@=A<C=L@NBMCKCB!O@M@KCKLNNQMRKQB!^@ZAYCZL]N_M`K`B!(B+D,G+I(K'N'b)g-j1kkkqiudv`vNuLqIpGqEuAu;s6o2k2/2+4(8'@!.:/928l9o;o>kBjHkMoPoV.V.P1L3G1A.>!o\\nbmdgdg\\!YdY\\a\\`d!JdJ\\R\\Rd!<d<\\D\\Dd!5d/d.b.\\5\\"},
    {0x9391,L"Menu","l<n:n7k515/6.9/;1<!mQnMkK1K/L.N/Q1RkR!mfnck`1`/a.d/f1gkg"},
    {0x9392,L"Merge","Z;]<_;`7Q(N'L(=6<9=;A<K2JRHW/p.r/u1v4uL\\OXRQR2!Y]V_Wciukvmunrmp[^"},
    {0x9393,L"Message Circle","?oHqNrYpckghn^pYrNpCk:h5^.Y,O*C,9155.>,C*N+T.]'q't)u+u!>h0m5]2S2J4A7==7A4J1N1W3_7f=hAkJkSjWf__f[hSkJkAh"},
    {0x9394,L"Message Circle Code","=M=PDYG[IZJVDNJFICGBDC!RVSZWZ`O_LXCVBSCRFXN!?oIrTr_nghkcpYrSrIn>h5c1Y,S+I+>.9119,C*N+T.]'q't*v!5^4\\2S2J4A7==7E3J1S1[4_7f=jEkJkSh[f__f[hSkJk@h0m"},
    {0x9395,L"Message Circle Dashed","U+G+F-F0I2U1W0W-!k9b1_1^3_7f>h?k>l<!911;1=3?7>>7?4>2<1!rSqGoFmFkIkTlVoWqU!+G+U-W0W2T1H0F-F!cklbk_i^f__f^h^k`l!(u+u;p=n>l;i/m3b1_._,a'q!JrUqWoWmTkHkFlFoGq"},
    {0x9396,L"Message Circle Heart","NAG>A@<D;K;N=RL`NaQ`_RaNbJ`C[?U>Q?!ZG[KZNNYCNAKBHFEIFMIPHRFUEXE!CpOrYp_nghkcpYrSrIn>g5c1Y,N*D,>.551:,C*N+T.]'q't*v?o!0m5]2S2J4A::A4E3N1W3[4c:hAjEkNjWh[cc[hSkJk@h"},
    {0x9397,L"Message Circle More","BQCNBL@K=L<N=Q@R!QQRNQLNKLLKNLQNR!_Q`N_L]KZLYNZQ]R!?oIrTr_nghkcpYrSrIn>h5c1Y,S+I+>.9119,C*N+T.]'q't*v!5^4\\2S2J4A7==7E3J1S1[4_7f=jEkJkSh[f__f[hSkJk@h0m"},
    {0x9398,L"Message Circle Off","qUrLo@j9d2].T+G+C,A.A0C3L1S2Z4`7e=jFkMjXjZl\\n\\pZ!rvusup-(*'(('*(-37/=+F+P+U.]'q(u+u@oGqLrVq_meipu!`eXiQkIk@h/m5\\2S1K3D7<"},
    {0x9399,L"Message Circle Plus","^Q`N^KRKQ?N<K?KK?K<N?QKRK^N`Q^RR!?oIrTr_nghkcpYrSrIn>h5c1Y,S+I+>.9119,C*N+T.]'q't*v!5^4\\2S2J4A7==7E3J1S1[4_7f=jEkJkSh[f__f[hSkJk@h0m"},
    {0x939A,L"Message Circle Question","HBL@O@RAUEUHTKKPKSLUOUVQZM[K\\G[AX=S:L9F;B@AEBFEG!?oIrTr_nghkcpYrSrIn>h5c1Y,S+I+>.9119,C*N+T.]'q't*v!5^4\\2S2J4A7==7E3J1S1[4_7f=jEkJkSh[f__f[hSkJk@h0m!QcR`Q^N]L^K`LcNd"},
    {0x939B,L"Message Circle Reply","IFJCIAF@:L9OF\\I[JYIWDRWRYTYYZ[]\\_[`Y`T]NZLWKDK!?oIrTr_nghkcpYrSrIn>h5c1Y,S+I+>.9119,C*N+T.]'q't*v!5^4\\2S2J4A7==7E3J1S1[4_7f=jEkJkSh[f__f[hSkJk@h0m"},
    {0x939C,L"Message Circle Warning","KOMQOQRNR@Q=N<L=K@!?oIrTr_nghkcpYrSrIn>h5c1Y,S+I+>.9119,C*N+T.]'q't*v!5^4\\2S2J4A7==7E3J1S1[4_7f=jEkJkSh[f__f[hSkJk@h0m!Q_R]QZNYLZK]L_N`"},
    {0x939D,L"Message Circle X","@XA[E\\NSX\\[[\\XSN\\E[AX@NIE@AA@EIN!?oIrTr_nghkcpYrSrIn>h5c1Y,S+I+>.9119,C*N+T.]'q't*v!5^4\\2S2J4A7==7E3J1S1[4_7f=jEkJkSh[f__f[hSkJk@h0m"},
    {0x939E,L"Message Square","rYr3p/m,g*5*0,,/*5*o-r0q>djcmbp`q\\!kYj\\g];]1g233251i2k3k5"},
    {0x939F,L"Message Square Code","=F=IDRGSISJODGJ?I;G;D<!ROSSWS`H_EX<V;R<R?XG!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5"},
    {0x93A0,L"Message Square Dashed","J/I+G*B+@.A0C1H1!\\/[+Y*T+R.S0U1Z1!j2l8o8q7r3o.k+h*e+d.e0!1+.-+1+6,80823718/8,6+!-J0I1G1B.@+A*C+H!mJqIrGrBo@lAkClH!k[i\\e^d`echdkcp`r[rUqSoRlS!\\`[^Y]T]R`ScUdZc!1U0S.R+S*U*o+q.r0q>dHcJ`H];]1g"},
    {0x93A1,L"Message Square Diff","[I\\FZDRDQ;N9K;KDBD@GBJKJKSNUQSRJYJ!143251i2k3k5kZi\\e^d`ecicmbp_rYr5q1n-k+g*3+0,-.+3*o+q.r0q7j8g7e5d1g![c\\_Y]C]A^@`AcCdYd"},
    {0x93A2,L"Message Square Dot","V;W?[DaFfGkEoAr;r6p2m.g+b+],Y0V6!\\7]5`2e1h2j5k:j<h?b@`?]<!5*1+.-,0+3*o+q.r0q>dhdkco`r[rOqMoLlNkZi]<]:^1g233251M1O0P.O+M*"},
    {0x93A3,L"Message Square Heart","N:I9D:@>?C?GAJLTNUQT[I]F^B\\=X:S9!VAWCVENMFEFDFAH@J@NBPBS@U@!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZj\\g];]1g233251i2k3k5"},
    {0x93A4,L"Message Square Lock",";]1g153251i1k4lCoEqDrBr3o.k+g*5*1+.-+1*5*o+q.r0q>dEcFaF_E]!kPhKdH^G[IXKVPVVQWO[OhQmUnknnnplrhr[oWkV!\\Q_NbNdQdV\\V!U\\k]khUh"},
    {0x93A5,L"Message Square More","BICGBE@D=E<G=I@J!QIRGQENDLEKGLINJ!_I`G_E]DZEYGZI]J!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5"},
    {0x93A6,L"Message Square Off","r5q1o.l,i+C*A+@.A0C1g1j3k5kYl[o\\q[rY!rvusup-(*'(('+,0*5*o+q.r0q>d_dpu!<]:^1g16X]"},
    {0x93A7,L"Message Square Plus","KSMUQTRRRJZJ\\GZDRDQ;N9K;KDBD@GBJKJ!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5"},
    {0x93A8,L"Message Square Quote","BQGOJJJ@H=@<=?=A?CDCCIAK>K=M>Q!YQ]N`I`@^=U<R?RATCYCYIWJSLRPTQ!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5"},
    {0x93A9,L"Message Square Reply","9F:IFUITJRIODJZK]M]R^T`UcScKaH^EYDDDJ=J;H9E:!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5"},
    {0x93AA,L"Message Square Share","k@lBoCrAr.q+o*]*Z+Z/[1g1Z=Y@ZB]C_Bk6!kZi\\g];]1g233251N1Q0R.Q+N*5*0,,/*5*o+q.r0q>dgdlbp_r[rNpKmKlM"},
    {0x93AB,L"Message Square Text",";=9?9A<CRCTBU@T=R<!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5!:L9O<R`RcQdNcL`K<K"},
    {0x93AC,L"Message Square Warning","KENGQER<O9M9K;!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5!QTRRQONNLOKRLTNU"},
    {0x93AD,L"Message Square X","BOCRFSNLVSZRZOSGZ?Z<V;NBF;C<B?IG!r5q1o.l,i+5*1+.-+1*5*o+q.r0q>dhdkcnaq]rY!kZi\\g];]1g233251i2k3k5"},
    {0x93AE,L"Messages Square","Y1X-V*S(P'1'-(**(-'1'Y([*\\-[:NPNUKWHYE!RDQFOG7H.Q.//.2.P.R/R2!lGnHoKojeaL`J]JXGVEWDYD_FcIfMgbgpurvuuvrvKuGrBm@d@aBaEcF"},
    {0x93AF,L"Mic Off","\\3[/X+T(P'K'G)D+A0B2D4G3J/M.P.T0V4VFYH[G\\E!jRjFiDfDdGdSeUhVjT!@PBUGZJ\\N\\VZ[`WcPdIdCa?^:W9Q8F6D3E2G2R3V5\\:b@gGjKkKrLuOuQsRkYi`epurvuuvrup-()''*(-@E!PULUISGPGK"},
    {0x93B0,L"Mic Vocal","G<2[1_2b1h2n6s<vBuNoRnWo^s`rbpam\\jWhRhNh>o;n9l8g;h>g[QdPkLoGr@r<p4m.g*`'X'R*L/H5!IFOLSO;a8^!N:P5U0Z._.d0i5k:k?iDdI_KZKUIPDN?"},
    {0x93B1,L"Microchip","0..0.304555<0=.@0C5C5K0K.N0Q5R5Y0Z.]0`5`5h1h/i.k/m1n6n9s<u@v^ucsgnknmmnkmikhghg`l`n]lZgYgRlQnNlKgKgClCn@l=g<g5k5m4n1m/k.g.c)`']'U'S)Q-N.L-I)G'>'9)6.!D.I3N5Q4T3V1X.^.`0`k`m^o@o>n<l<1=/?."},
    {0x93B2,L"Microscope","Q-O)L'B'>*=-<5:6999G:K<O@QLQPPTMUIUCYD`FfKhNkUk]hdcj]mUo.o+p*r-uovrsrqpohonhq^rYpOkGdA[=U<U7S6R5!C.K.K5C5!AJ@H@<N<NGNIJK!NWMSKRBR@UAXCYLX!XeXaU`9`6a5d6f9gUg"},
    {0x93B3,L"Microwave",";=7?5B5V7Z:\\<\\R\\V[XXYUYCW?T=R<!RCRV<V<C!1.-/*1(4'7'`(d*h/k5k6p9r<p<k`kapdrgpgknjsgudv`v9u5r1o/k.!l5n6o9o`mckd2d.c.`.9/625!a[e\\gYg@f=d<a=`@`Y"},
    {0x93B4,L"Milestone","R.O+L+K.K505,8*<+O-T1UKUKoLqNrQqRoRUaUdTsKuHvEuBs@d6a5R5!`<oEaN1N1<"},
    {0x93B5,L"Milk","^-`+`)]'@'=)=-@.@5?9:A9E9k:q?uCv[u`scodkdFbA]6\\.!V.V9]F]WVWIT@T@FF9G.!]l[nZoAn@l@[F[T^]^"},
    {0x93B6,L"Milk Off","_-`)]'@'=(<*=-@.A1C2F1G.V.V6W:\\D]M`OcMdGbA]6\\.!rvusup-(*'(('*(-;@9G9k:o<r>tBu[u_tbqcmdhpu!RWIT@T@E!]k\\mZoAn@l@[H[R^Y^]b"},
    {0x93B7,L"Minimize","<:9<-=+?+A.C9C=B@@B=C9C.A+?+=-!b<`9`-^+[+Y.Y9Z=\\@`BdCoCrAr?p=!:`<c=p?rArCoCdB`@\\=Z9Y.Y+[+^-`!`bc`p`r^r[oYdY`Z\\]Z`YdYo[r^r`p"},
    {0x93B8,L"Minimize 2","r.p+l+Y?X0U.S/R1RGSIUJkJmInFlD]Dq0!DlGnJlJUISGR1R/S.U0X?Y+l*o+q.r0qD]"},
    {0x93B9,L"Minus","gRjQkNjLgK5K3L2N3Q5R"},
    {0x93BA,L"Monitor Check","KRMQ[B\\@[=Y<W=KIEDAE@GAIHQ!1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!l1n3o5oYn[m\\2]/\\.[.5.3/2"},
    {0x93BB,L"Monitor Cog","^(\\)[+\\-X0U0S2S4V7V;S=S?UAXA\\D[G]I`IbGfGhIkIlGlDoArAt?t=r;r7t4t2r0o0l-l*k(h(f+b+a)!^4a2d1i3k6k9i=f@d@_>];\\9!n[m\\k]/\\.[.Y.3/221K1M0N.M+K*1*,,(/'5'Y(_,b0cKdKk?l<o?r^r`o^lRkRdkdqbt_u[vRsOqOoQ"},
    {0x93BC,L"Monitor Dot","Z;[@`EeGjFoEs@u;u6s1o-j+e+`-[1Y6!`6c3e2j2l3n6n;m=j@e@c>`;!oZm\\k]/\\.[.Y.5.321R1T0U.T+R*1*,,(/'5'Y(_,b0cKdKk?l<o?r]r_q`m^lRkRdkdncrat^vYvNsKqKoM"},
    {0x93BD,L"Monitor Down","Q:M9K;KJEDBD@GAILTNUQT[I\\G[EXDRJR<!1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!l1n3o5oYn[m\\2]/\\.[.5.3/2"},
    {0x93BE,L"Monitor Off","u3s.p,m+C*A+@.A0C1k1m2o5oYp[r\\u[vY!).'5'Y(]*a-c1dKdKk?l<o?r^r`o^lRkRd_dpurvuuvrup+')'')'+!0].[.Y.3X]"},
    {0x93BF,L"Monitor Pause","I:F9D<DRETGUITJRJ<!1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!l1n3o5oYn[m\\2]/\\.[.5.3/2!X:T9R<RRSTUUXTYRY<"},
    {0x93C0,L"Monitor Play","1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!l1n3o5oYn[m\\2]/\\.[.5.3/2!DODRGTIULU[K]H\\EZBL9J9G9E;D>!JNJ@VG"},
    {0x93C1,L"Monitor Smartphone","g7f4d1^.1.,/(3'7'R(W+Z/\\D\\Dd<d:e9g;jOjQiQfOdJdJ\\N\\Q[RYQWNV2V/U.T.7/525]5`7aAdCgA!bK]N[PYSYkZn]s`udvnusrumvUuRsNnK!lRnSoUollobo`m`k`TcR"},
    {0x93C2,L"Monitor Speaker","cFdCcA`@^A]C^F`G!05*8(;'>'U(Y+^/`A`C]AZ1Y.W.@.=1<A<C:C7@5!S.P/N2K7KdLhOlTnknonsjuev9u5r0m.!l5n6o9oemgkhTgRfRdR7U5!Z[]_``b`f\\gYgWcS`R^RZVYY!`Y`Y`Y!ClBi@h6h3k4m7n@n"},
    {0x93C3,L"Monitor Stop","1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!l1n3o5oYn[m\\2]/\\.[.5.3/2!E9B;@?@NBRDTGUVUZT\\Q\\N\\@[<V9!U@VNGNG@"},
    {0x93C4,L"Monitor Up","XJ[I\\FQ:N9L:AE@GAIEJKDKRLTNUQTRRRD!1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!l1n3o5oYn[m\\2]/\\.[.5.3/2"},
    {0x93C5,L"Monitor X","E;B=B?IGBOCRFSNLVSZRZOSGZ?Z<V;NBH<!1*.++-(/'3'[*`,b/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u\\vYv5t0r-n+k*!l1n3o5oYn[m\\2]/\\.[.5.3/2"},
    {0x93C6,L"Moon Star","h=j?l?n=n8s8v5s2n2n-k*h-h2c2`5c8h8!Q/Q,N*B-</37/<-B+H*N+U-[/`3e<mBpHqNrUq[p`meim`pZqTrMoKlLgP`QYQVPQLMFKCK<M6!G2D;EDIMLQSV\\XeWjUg]da]gXiNkDi;d5]3X1N2I5@8;@5"},
    {0x93C7,L"Mountain Snow","'n'p*rrrtqunc6`5^6OEC,@*=,!KLMNQM_?hZa\\\\]V[MVES>R7S@7!nk/k4\\9Z?YGZP`Wc_dbcj`"},
    {0x93C8,L"Mouse","KHMJOJRGR9Q6N5L6K9!N'E)@+91552?2Y4c6h<oEtNvXt]qdlggj^kCi9g5a.X)!R.V/\\3a8c<dDd]ad\\jYlRnJnGm@j;d:a8Y9?;8=5C1J."},
    {0x93C9,L"Mouse Off","L<O=Q;Q7O6M6K7K:!k@i:f4`-Z)S'J'C)@*?,?/A1C0K.P.W/]4b:c>dSeUgVjUkS!*'')'+492B2]4e9l?qDsHuPvTu\\r`pejpurvuuvrup-(!`eYlPoFm>h;b9\\8C9>"},
    {0x93CA,L"Mouse Pointer","1+/+,,+.+1CmGnJnKlQVejgkjjkgjeVQlLnJnHmDkB!dGRLNNKRGd22"},
    {0x93CB,L"Mouse Pointer 2",".5FoIrMrOoUXVVoOpNrLrIoF5.2./0.2!66hJUOQROVJh"},
    {0x93CC,L"Mouse Pointer Ban","'-5P7Q9R<Q=NAAO=Q;Q8P5N4.'+'()!H8?;==;?8H//!DaGiJmPrXuauirmoriuauXrPoLiGaDXDPGJLGPDX!LVNRglcn]oVnQkMfK`J]!VL]J`KfMkQnVo]nclgRN"},
    {0x93CD,L"Mouse Pointer Click",">8B8C4@)<(:):,=6!K9M<Q;X3X/U.S/L6!):(=*@6C9A8>6=,:!/W2Y4X<O;L9K6L/S!QoRqUrYqZn^^oZrWrTqRoQG@D@AC@G!]XZYX[UhHHhU"},
    {0x93CE,L"Move","X8[7\\4Q(M'A3@5B8E8K2KK2K8E7A5@3A(L'N(Q3[5\\7[8X2RKRKjEdBd@gAjLuNvQu[j\\gZdXdRjRRjRdXdZg\\j[uQvNuLjAg@dBdEjKRKR2"},
    {0x93CF,L"Move 3D","?<B;C77+5*3+'7(;*<-;262g3j5kgkap`rcufuqjrgqeeZaZ`]a_gd=dNSMOKNHO8_86"},
    {0x93D0,L"Move Diagonal","dKeMgNjLk5j3g2Q2N5Q8_88_8Q6O3O2R2i5kLjNgLd=dd="},
    {0x93D1,L"Move Diagonal 2","K8N6N4L25233252L5N8L8=_dQdNgOjRkijkgjQgNdQd_=8"},
    {0x93D2,L"Move Down","MuQu_f`d^a[aRjR*Q(N'L(K*KjAa?a<d=f"},
    {0x93D3,L"Move Down Left","2i5kKkMjNgLd=dj7k5j3g2e38_8Q6O3O2R"},
    {0x93D4,L"Move Down Right","ijkgkRjOgNdQd_7352332537_dQdNgOjRk"},
    {0x93D5,L"Move Horizontal","'M(Q6_9`;_<[2RjRa[a^d`f_uQvNuLf=d<a?aAjK2K<A;=9<6="},
    {0x93D6,L"Move Left","'M(Q6_9`;_<[2RrRuQvNuLrK2K<A;=9<6="},
    {0x93D7,L"Move Right","uQvNuLf=d<a?aAjK*K(L'N(Q*RjRa[a^d`f_"},
    {0x93D8,L"Move Up","Z;]<_;`7Q(N'L(=7=;A<K2KrMuOuRrR2"},
    {0x93D9,L"Move Up Left","K8N6N4L25233252L5N8L8=ejijjije=8"},
    {0x93DA,L"Move Up Right","dKeMgNjLk5j3g2Q2N5Q8_83e2i4j7jd="},
    {0x93DB,L"Move Vertical","Z;]<_;`7Q(N'L(=7=;A<K2KjAa?a<d=fMuQu`e_a[aRjR2"},
    {0x93DC,L"Music 2","f<h<j:k8i6P'O'L(K*KVCR=R7T2Y/^.d/j4q7s<uCuKrNoPjRdR0!5b6^:Z>YBYEZI^KbKfIiEmBo>o:m6i5f"},
    {0x93DD,L"Music 3","`)]'Z(Y*YVUSQRHSCV?[=^<d?mCrHuNvWs\\o_j`d!CbE^IZLYPYTZX^YbYfXiTmPoLoImEiCf"},
    {0x93DE,L"Music 4","kQfOaO\\QXUVZV_Xd\\ibkhjnfqar]r.q+n*B2@5@X;V8V4V0Y-\\+a*d+i0o6r>qDmFhGdGFk@!G8k2k9G?!]Z^XaVfViXkZk_iafdad_b]_!2a3_6];]>_@a@f=i;k6k4i2f"},
    {0x93DF,L"Navigation",",MHUOoPrSrUpu,u)s'q',H+J*K!8Jk1SeNQMO"},
    {0x93E0,L"Navigation 2","K)2m2p4r7rNdfrhrjpkmQ)P'N'M'!N4agO]M];g"},
    {0x93E1,L"Navigation 2 Off","Q(N'L(G4G7I9K9M7N4TDVFXFZDZB!rvusup-(*'(('*(-AE2m2o3q4r7rNdfrhrkopu!agP]N];gFK`e"},
    {0x93E2,L"Navigation Off","v*u(s'q'N8L:L<N>Q>k1_L_OcPeO!rvusup-(*'(('*(-<@+H*K,MHUOoPrSrUp\\apu!8JAEIN!SeNSW\\"},
    {0x93E3,L"Network","E'B)@,@=A@DBKCKK8K3M2Q2Y+Z)\\'^'o(r*t-u<v@tBrCoC^A\\?Z8Y8RdRdY^Z[\\Z^Zq\\t_uovrutrupu_t\\rZkYkQiNeKRKRCXC[A\\>\\.\\+Y(V'!U.V<G<G.!<`<o.o.`!o`oo`o``"},
    {0x93E4,L"Newspaper","DHGJeJgGg7d5F6D9!`DJDJ<`<!1vkvousruovkv1u-r*o(k'@'<(8*505@/@+B(F'J'm(q+s.u!5k4m2o/n.l.K.H1G5G!;o<2=/@.k.m.o2oknmko!ESDWGYdYfXgUfSdRGR!DcDeGgYg[f\\d[aY`G`"},
    {0x93E5,L"Nfc","cBdRcZab[r[t^vatelj[kRjAh9a)^'[([*a;!GHGUBcCeEfGfJ`MVNQMGLAH8E6C7B:!8J8R5[6^8_;^=Z?P?I=C;>8>6?5A!UEVQUWT]NjOmQnTmXf[Y\\Q\\DZ=T0Q.O0N2S?"},
    {0x93E6,L"Notebook",")6'7':)<.<.D)D'G)J.J.R)R'U)X.Y.`)a'd)g.g/n2s5u8vdvhulrnonkn1n-k*h(d'6'3(0,.0.5!;;<9;69555507.Y.Yo9o7n5m5g:g<d:a5`5Y:X<U:R5R5J:J<G:D5D5<9<!d.g/h2hkgmfn`o`."},
    {0x93E7,L"Notebook Tabs",")6'7':)<.<.D)D'G)J.J.R)R'U)X.Y.`)a'd)g.g/n2s5u8vdvhulrnonkn1n-k*h(d'6'3(0,.0.5!<:<7:655517.V.Vo9o7n5m5g:g<d:a5`5Y:X<U:R5R5J:J<G:D5D5<:<!\\.f.g0h9\\9!h@hK\\K\\@!h]\\]\\RhR!hdgmeo\\o\\d"},
    {0x93E8,L"Notebook Text",")6'7':)<.<.D)D'G)J.J.R)R'U)X.Y.`)a'd)g.g/n2s5u8vdvhulrnonkn1n-k*h(d'6'3(0,.0.5!<:<7:655507.d.g/h2hkfndo9o6m5l5g:g<d:a5`5Y:X<U:R5R5J:J<G:D5D5<:<!ZAZ=W<E<C=B@CBECWC!`O`M]KEKCLBNCQER]R!X^XZUYEYCZB]C_E`U`"},
    {0x93E9,L"Notepad Text","C*B(?'=)<.7.4/02/5.9.k/p3t8vdvitmqnkn9m4k1h/`.`)^'['Z)Y.R.Q)N'K)K.C.!=;@<B;C9C5K5K:N<Q:R5Y5Z:]<`:`5d5g6h9hkfndo9o6m5k5785<5<9!XHXEUD@D=E<G=I@JUJ!`W`T]R@R=S<U=X@Y]Y!UeTaR`@`=a<d=f@gRg"},
    {0x93EA,L"Notepad Text Dashed","?<B;C9C*B(@'=)<.5/03.7.A0C4B5@5875<5=:!N<Q;R9R*Q(N'L(K*K9L;!XHXEUD@D=E<G=I@JUJ!1K/L.N.W1Y4X5U4M!UdTaR`@`=a<d=f@gRgTf!7n5l4c3a0a.c.k/n0r3t6u<v?u@r?p!]<`:`5e5h8h@iBkCnAn7m3h/`.`)]'Z(Y*Y9Z;!kYmXnUnMkKiLhNhW!`U_S]R@R=S<U=X@Y]Y_X!gmdo`o^p]r^u`vfuitlrnnnknclajahchl!GrHuKvSuUrTpRoIo"},
    {0x93EB,L"Nut","Q)O'M'K)K.@0560;-B(H'K'L)N2M2V3^5b9i?nIrLuNvQuTr]ncihbj^kVkMrNuMvJpCm;h6e4]0R.!8P;Q>QELJPNRSPWL_QbQdPc\\`b\\fNmKkCh<b9Y!3D7=;:F6N5W6a:f=iDgDeEcI`K]HYDWDNKJHGDED@H<J7D5D"},
    {0x93EC,L"Nut Off","Q(N'L(K*K.E/C1D4F5N5W6^8d;g?iDgDeEcH_K^NaQdPdSeUiVjTkMoNtNuLuIpDm;h6e4]0R.R*!38/<,C(H'K(M)N2M2Y3^6e<kCpIrLuNvQuTr^mdhpurvuuvrup-()'')'+!3D5?8<BF<J7D5D!8P;Q>QELLQ_dZhQkNmKkCh>d:_9Y"},
    {0x93ED,L"Octagon","*b;s?uZv_trbu^vZvBt>b*^(Z'B'>(*;'?'[(^!/].Z.AA.[.nAo[\\nAo"},
    {0x93EE,L"Octagon Alert","KOMQOQRNR@Q=N<L=K@!B'?(;)(>'B'^*b;s>uBv^ubrsau^vZu?r;_(Z'![.]/nAo[\\nAo.\\.AA.!Q_R]QZNYLZK]L_N`"},
    {0x93EF,L"Octagon Minus",";r>uAv^ubrt_vZvBu?r;_(Z'B'?(;*(>'B'^*a!.].Z.AA.[.nAo[\\nAo!^Q`O`M]K@K=L<N=Q@R"},
    {0x93F0,L"Octagon Pause","JBH@F@DCDYE[G\\I[JY!;s>uAv^ubrt_vZvBu?r;_(Z'B'?(;*(>'B'^*a!.\\.Z.AA.[.nAo[\\nAo!XAT@RCRYS[U\\X[YYYC"},
    {0x93F1,L"Octagon X","@XA[E\\NSX\\[[\\XSN\\E[AX@NIE@AA@EIN!;s>uAv^ubrt_vZvBu?r;_(Z'B'?(;*(>'B'^*a!.\\.Z.AA.[.nAo[\\nAo"},
    {0x93F2,L"Omega",";h-h+j+l.n>nAmCkBf;_6V5K7D;>D7J5R5Y7a>eDgKgReYa_ZfYhZl\\m^nonqmrjphbhgck\\mWnOnJlAi=c6\\1W/N.J.@196691A/F.J.S0X3`"},
    {0x93F3,L"Option","p1r/r-o*U*S+R.S0U1!A1WqYrorqqroqlok[kF,C*-+*.-1"},
    {0x93F4,L"Orbit","]7^;b>f?k?l@mDoLnTmXj`gcai]kVnQoGoErGuRu\\saqillhoct[uUvKtBp;r5p/n-k+g*c+`-^0]3!d4f1i1k4k6i9f9d6!J'@)8.41-9)B'G'Q)[,b+e+j-n2q7r<p?k@g>b<_7]1]1]/Y.Q.H/D3=5986?1G.U.W,W*U(!2e4d7d9g8i6k3k1h!@QBVGZL\\Q\\VZZV\\P\\KZGVBP@K@GBBG@L!GLIILGQGSIULUQSTQULUISGQ"},
    {0x93F5,L"Origami","m7o4o0n-k+R*O+L-K0KF945314/7.9.Q0U8]0],_*c+h6q9rfrjqpjqhqe^C!h1[=T1!R;idRM!fkPk6R5O5:!:k1d?dFk"},
    {0x93F6,L"Package","r?p:m7R(N'J(07,;*@*]+a0fJuNvSumfpbr]!XENJ5<>6!KPKn2_1\\1A!kAk\\k_RnRP!^AE2M.O.h<"},
    {0x93F7,L"Package 2","rCh/c+_*=*8,40*C*g,m0q5rgrmppmri!:3=1K1K@3@!_1c3i@R@R1!kGkgkiik5k3k2i1G"},
    {0x93F8,L"Package Check","kAlHmJpJrGr?q;o8S(N'J(07,;*@*]+a0fJuNvSu[p\\m[jYjRnRP!XENJ5<>6!KPKn2_1\\1A!^AE2M.O.h<!eguXvUuSrRpSd_^ZZZY]Z_af"},
    {0x93F9,L"Package Minus","kAlHmJpJrGr?q;o8S(N'J(07,;*@*]+a0fJuNvSu[p\\m[jYjRnRP!XENJ5<>6!KPKn2_1\\1A!^AE2M.O.h<!u^u[rY]YZZY]Z_]`r`"},
    {0x93FA,L"Package Open","nTtOuKuFrBt?u<u6q1`']'Z'N.C'='+1(6'<)?+B(F'K)P.T.a/e4iKuNvRukhmena!5X>\\B\\KXKn6b5`!RX[\\^\\hXgaecRn![.^.m7o9n;k>U1!AU?U/M.J.H1EGR!^U\\UURkEnGoJnL!N5dBNN8B!/<.:/7?.A.G11>"},
    {0x93FB,L"Package Plus","kAlHmJpJrGr?q;o8S(N'J(07,;*@*]+a0fJuNvSu[p\\m[jYjRnRP!3`1]1AKPKn!L.P.h<^AE2!NJ5<>6XE!u_u[sZkYjQgNdQdY[ZY][`d`digkjik`r`"},
    {0x93FC,L"Package Search","kAlHmJpJrGr?q;o8S(N'J(07,;*@*]+a0fJuNvSu[p\\m[jYjRnRP!3`1]1AKPKn!L.P.h<^AE2!NJ5<>6XE!Z]\\caffglfpjrkuiufpar[qVnRjOdO^QZW!`YdVhVkYk]h`d``]"},
    {0x93FD,L"Package X","kAlHmJpJrGr?q;o8S(N'J(07,;*@*]+a0fJuNvSu[p\\m[jYjRnRP!3`1]1AKPKn!L.P.h<^AE2!NJ5<>6XE!rgueucn[uSuOqOiVaO^O]Sd[]c^fagi`pf"},
    {0x93FE,L"Paint Bucket","6'3(2+=7(L'O'T)Y<l@oFoKljMjIL+H+B2!G@I?J<I:F7K3cK_N/NB<E?!FgDhAh/UXU!uhn[jYh[g^bf`kancrftkvnurstpum!kdniolmnjohmgj"},
    {0x93FF,L"Paint Roller","1'-(**(,'0'9(=*@.C1C^CbBe?g<g8l9o;oHmJNKJLGNEPDTDY@Z=]<`<o>rBuMuPsQpR`Q^O[JYKSNRkRqPtMuIu9s6p3m2g2g.e+b(_'!\\.`/`2`:]<2</<.9.1./1.!J`KoCoC`"},
    {0x9400,L"Paintbrush Vertical","<'8(5,5L2P2X4\\7_;`D`DlEpJtPuUsXoYkY`d_h\\jYkPiNgLg,e)a'!E4G5I4J1J.R.R:T<W<Y9Y.`.`K<K<.D.D1!dRdVbYWYT\\R_RkQnOnLnKlJ_I\\EY;Y8V9R"},
    {0x9401,L"Panel Bottom","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j2k4kV1V152332!kgjjgk4k3j1h1\\k\\"},
    {0x9402,L"Panel Bottom Close","F=B=@?@ALMNNQM[B\\@[=X=NF!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kV1V152332!khjjgk4k3j1h1\\k\\"},
    {0x9403,L"Panel Bottom Dashed","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kVfVdYf\\k\\kgjjgk5k3j1h1\\6\\8Y6V1V152351!I[JXHVBV@X@ZB\\G\\!\\Z[WYVTVRYS[U\\Z\\"},
    {0x9404,L"Panel Bottom Open","WIYJ[I\\FQ:N9L:AE@GAIEJNA!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kV1V152332!khjjgk4k3j1h1\\k\\"},
    {0x9405,L"Panel Left","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!G1g1i2k3kgkiikGk!@k4k3j1h152341@1"},
    {0x9406,L"Panel Left Close","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!G1g1i2k3kgkiikGk!@k4k3j1h152341@1!`E_A[@OLNNOQZ[]\\`Z`XWN"},
    {0x9407,L"Panel Left Dashed","AIEJFHFBE@B@@B@G!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!A7C8F7G5G1g1j3k5kgjjgkGkFfCd@f@k4k2j1g1441@1@5!B\\F[GYFTCRAS@U@Z"},
    {0x9408,L"Panel Left Open","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!G1g1i2k3kgkiikGk!@k4k3j1h152341@1!RXS[W\\cQdNcLXAU@RBRE[N"},
    {0x9409,L"Panel Right","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!V1Vk3k2i1g233251!g1j3k5khjjhk\\k\\1"},
    {0x940A,L"Panel Right Close","=W<Y=[A\\MQNNMLBA@@=A=EFN!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!Vk5k3k2i152332V1!h1j3k5khjjhk\\k\\1"},
    {0x940B,L"Panel Right Dashed","WIZJ\\H\\BZ@X@VBVG!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!W7Y8[7\\5\\1h1k4kgkihk\\k\\fYdVfVk3k2i1g233251V1V5!X\\[[\\Y\\TYRWSVUVZ"},
    {0x940C,L"Panel Right Open","IFJCIAF@:L9N:QE[G\\I[JXAN!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!Vk5k3k2i152332V1!h1j3k5khjjhk\\k\\1"},
    {0x940D,L"Panel Top","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!1@143241g1j2k4k@!kGkgkiik5k3k2i1G"},
    {0x940E,L"Panel Top Close","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!1@143241g1j2k4k@!kGkgkiik5k3k2i1G!X`[_\\[QONNLOAZ@]B`E`NW"},
    {0x940F,L"Panel Top Dashed","IFJBH@B@@B@EBFGG![F\\BZ@T@RBRETFYG!2+-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*5*!7F8C7A5@1@1441g1i2k4k@f@dCfFkGkiikgk3k2i1g1G5G"},
    {0x9410,L"Panel Top Open","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!1@143241g1j2k4k@!kGkgkiik5k3k2i1G!ERAS@WLcNdQc[X\\U[SXRN["},
    {0x9411,L"Panels Left Bottom","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!G\\k\\kiikgkGk!G1g1j3k5kVGV!@1@k5k3j1g152341"},
    {0x9412,L"Panels Right Bottom","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!V1VV1V153251!g1j3k5khjjhk\\k\\1!5k3j1h1\\V\\Vk"},
    {0x9413,L"Panels Top Left","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!k@1@152351g1i2k4!@G@k4k2i1g1G!kGkgjjgkGkGG"},
    {0x9414,L"Paperclip","nHJlDn>o8m3i/d.^.X1R3PR1W.[.^/c2e8d;c?C_@`>`<^=Z\\:\\7Y6W77V5\\6`7b:e=gBgFefEhBk=k7k4h/f,^(['U'R)M,.K+O(V'[(c)g.n2q9u>uFuJsQnsMtKsHpG"},
    {0x9415,L"Parentheses","Z/`6d>gHhNgUd_`fZmYp\\r_qcmjbnVnNlAh6c/^+[+Y-!Cm<f8_5U5N5H8><6C/C-@*>+9/2;/G.N0\\5f:m?rArCp"},
    {0x9416,L"Parking Meter","H@L<P<T?WF[F\\D\\?Y;V7Q6K6E9A?@CAFCGFF!k@i9e2`-Y)R'K'A*;.81482>2E3M=j@kKkKsNvQsRk]k_jjK!Bd9H8B::?3G/O-W/\\2`6b;dAcIZd!QMNKKMKVHWGYI\\R\\UZTWRV"},
    {0x9417,L"Party Popper","\\+\\)Z'X'V)V+X-Z-!5/5-3+0+.-./0131!I/H1C3A6@<B?F?G8L6O2O-N)L'I'H)!g+d-a1_:X<T?RFTJVJXIZC[BaAe>f;g4h2k0s-v*u(r'!uAu?t=q=o?oAqCtC!nMkMhOfQdU^W]Y^[`\\e\\iZmTrUuTvRuO!HKBH=F9G6I'q(u+uRhUfVaTZOR!7W@aEe0m!M[O^OaLaI_BZ=T;P;M>MDPHT!vkuirhpiokpmrnum"},
    {0x9418,L"Pause",";.70545h7l:nDnHmJhJ4I1F/!C5Dg<h<5!X.T0R4RhTlVnanemghg4f1c/!`5`gYhY5"},
    {0x9419,L"Paw Print","@4B7E:I<M<P:T7U3U/T,P(L'H'E(B,@0!G0I.L.N0N3L5I5G3!YB[E^IbJfJiImEnAn>m:i7e5b5^7[:Y>!`>b<e<g>gAeCbC`A!7D/F+I)L'T)[-`6e9h<oAtIvPtVoYhXUVNQHKEDD!IKMNPRRYReQjMnIoFnBl<b9_0Z.W.T/N4KCJ!a_bbefigmgqftbu^uZtWqTmRiReTbWa[!g[jYlYo[o^l`j`g^"},
    {0x941A,L"Pc Case","[;\\7Y5C5A6@9A;C<Y<![I\\FYDCDAE@GAICJYJ!:'7(4*202k3p7t<v`vetiqkkk1i,f(b'!a.c/d2dmbn`o:n9m8k9/:.<.![X\\U[SYRWSVUWXYY"},
    {0x941B,L"Pen","r>t:v5t/r+n(i'd'`)-\\'o(s*u-u@o!.n3`c0g.k.m0o4n8=i"},
    {0x941C,L"Pen Line","0Y.]+h+j,m.n0n>jl<n6n2l/i,e+`+]-!4_`3c1f2h6f9;d2g!pnrlrjohNhLiKkLmNn"},
    {0x941D,L"Pen Off","d/i.l/n2o5m9\\J\\L`ObNr>t:u3t.r+o)k'g'b(_+O:N=P@R@!rvusup-(*'(('*(-BG-]'o'r(t*u-u?pUZpu!=i.n3`GLQU"},
    {0x941E,L"Pencil","@os<u7u3s-p)l'g'b(_+.\\,_'o(s*u-u!^5d/g.k.m0o4n8g?!cC=i.n3`Y:"},
    {0x941F,L"Pencil Line","0Y.]+h+j,m.n0n>jl<n6n2l/i,e+`+]-!^5a2d1f2h6g8d;!_@;d2g5^Y:!qmrjohNhLiKkLmNnon"},
    {0x9420,L"Pencil Off","\\J]NaNr>t:u6u1r+n(g'a)N<N>Q@T?Y:cC!e.i.l/n0o4n8g?^5!rvusup-(*'(('*(-BG-]'o'r(t*u-u?pUZpu!=i.n3`GLQU"},
    {0x9421,L"Pencil Ruler","R7A(>'9'4**4(7'>)C7R.[,_'p(s*u-u?pKeZt]ucuirrhueu_tZeKr>t:u3s,p)l'd'_+!/@.=.98/<.?.B1=7=;A<G6M<<M!^5d/g.k.m0o4n8g?!cC=i.n3`Y:!fUa[a_e`kZn^obmdcn_o\\mO``O"},
    {0x9422,L"Pentagon","H)+>(B'F'I2k6p;r`rdqhojkuIvFuBq>S(N'!L.N.Q.mCoEoGdiak<k:k9i.G.E/C"},
    {0x9423,L"Percent",".<0@3D8F<G@EDBF=G8E4B1=.8.4013.8!5986;5?8@;=?9@6=!2g4j7jj7k5j3g2e33e!VeWh\\m`nenhmmhndn_m\\hWdV_V\\WW\\V`!]``]d]g`gddg`g]d"},
    {0x9424,L"Person Standing","G7J;M<P<T9U6U3R/O.M.H1G4!N5N5N5!eCg@f>d<NC:=6>5@8CKIKU@jAmCnFnN]WnYn\\m\\jRURI"},
    {0x9425,L"Philippine Peso","09.</?1@9@9G0H.K0N9N9o;r=r?p@\\N\\W[^VaSeNlNnLnIlHgGg@k@m?n<m:k9e9a4^1W,N*>+;,9/99!`@`G@G@@!@9@1Q1W4]9!]NWSQU@V@N"},
    {0x9426,L"Phone","v`tZqWnVbS^RZTUXKODGIBJ<G.E+C)>'1',)),'0(6+B/L3S9\\AcGhPn[rfumuqsuovl!n^olmnkodmZjPfH`<U5I2C/9.1//1.<.@/C>C?>D=GCQN[T_W_]Z`Ym\\"},
    {0x9427,L"Phone Call","^0e4k;nCpIrJtJvGuAp7m3e,`*V'S(R+T-!Z>^BaIcJfJgGfDb<[7V5T6R8S:!u^sYnVbS^RZTUXKODGIBJ<G.E+C)>'1',)),'1):,E/L5V9\\AcIjTo[rfunurrunvk!oknnko]lPfC\\:R3F/9.1//1.<.@/C>C?>D=GAOHVN[U`X_]Z_Ym\\o_"},
    {0x9428,L"Phone Forwarded","U5R7R:T<j<aFaHdJfIu;v9u6f(d'a)a+j5!u^sYnVbS^RZTUXKODGIBJ<G.E+C)>'1',)),'1):,E/L5V9\\AcIjTo[rfunurrunvk!oknnko]lPfC\\:R3F/9.1//1.<.@/C>C?>D=GAOHVN[U`X_]Z_Ym\\o_"},
    {0x9429,L"Phone Incoming","ZA]CrCuBu?s=e<u-v*u(r'p(`8`)]'Z(Y*!u^sYnVbS^RZTUXKODGIBJ<G.E+C)>'1',)),'1):,E/L5V9\\AcIjTo[rfunurrunvk!oknnko]lPfC\\:R3F/9.1//1.<.@/C>C?>D=GAOHVN[U`X_]Z_Ym\\o_"},
    {0x942A,L"Phone Missed","Z?ZB^Cg:qCuBu?l5u+u(q'g0^'Z(Z+c5!u^sYnVbS^RZTUXKODGIBJ<G.E+C)>'1',)),'1):,E/L5V9\\AcIjTo[rfunurrunvk!oknnko]lPfC\\:R3F/9.1//1.<.@/C>C?>D=GAOHVN[U`X_]Z_Ym\\o_"},
    {0x942B,L"Phone Off","9Q1?.5.00.=.@0C>C?=E>I@JBIHDJ@J<G.D*@'/'**(.(6,E3S6T8S!'r)u-u?bMl[rkuotrrtoulv`t[rXnV_RZTUXNSu-v*u(r'p((p!JXQ]U`X_]Z_Ym\\o_nmkndmZjPfD]"},
    {0x942C,L"Phone Outgoing","u)r']'Z(Z+[-j.Z=Y@ZB]C_Bo2oArCuBv@!u^sYnVbS^RZTUXKODGIBJ<G.E+C)>'1',)),'1):,E/L5V9\\AcIjTo[rfunurrunvk!oknnko]lPfC\\:R3F/9.1//1.<.@/C>C?>D=GAOHVN[U`X_]Z_Ym\\o_"},
    {0x942D,L"Pi","4?67:5@5@kAmCnFmGkG5V5V`VeYi]mbnfngkfi_f\\b\\5l4n3m/k.9.5005.:/>1@"},
    {0x942E,L"Piano","k=a;^9Y0V,R)J&E%=&8'0,-/)6'?'k(o*r-u1vkvoursuovkuIsDp@!iDmGnIoR.R-@/93351;->,E,H,O/T4X<\\@aC!olmnko0o.l.Y5Y6e9g<e<YDYDeGgJeJYRYReUgXeYY`YaedggegYoY"},
    {0x942F,L"Pickaxe","[.Q*C(6*3-2246@;IAID._,b+f+j-m/p5r8r;pXT[Sa\\giijlkojqhsbtYrLnBp>p:n7c-_,!RP8j4k2i1g3dLJ!iFlNmUm]ldgYaO!?/K0V3N<C681!j<YMOC`3"},
    {0x9430,L"Picture In Picture","BHCEC3B1@0=2<=--*,(-'0(28B-B+D+H.I@I!r9o3m1i0N0L1K3L6N7i7k:lFoIrF!+]-b3e@eCcCaA_5_3^1[1R/Q-Q+R!RQMTKYKhLkOnRpUpkpposlugv[tVrSnQkP!lWnYo[ofmiViSiRhR[RYSW"},
    {0x9431,L"Picture In Picture 2","r8q5o2l/i.1.,/(3'8'](b,f1g@gBfCdAa1`.^.9.7/525i5k8lEoGrE!TONQLTKWKeLiNlTnknonskuevYuUrQoOkN!kUmVoXodmgVhSgRfRYRWSV"},
    {0x9432,L"Piggy Bank","'G(K*O.Q2R3Y9`9l<nLnNlNgRgRlTnengkg_k\\mYsXvUuFsDnDk>k5j4h2e2a3[8S7M7F8@:;=6A3G2K0K.I-B+@)@'B!dAgEiIkJoJoRjRfWaZ`]`hYhXcU`IaHcGh@h?]:W9T9I;F>CH>R=^?d9!_M`K_H]GZHYKZM]N"},
    {0x9433,L"Pilcrow","g.A.<183473;2A3I6N;R>TEUNUNkQnSnUkU5]5]k_nandkd5i4j3j0!EN?M:H8B9==8A6E5N5NN"},
    {0x9434,L"Pilcrow Left","l1n/n-k*H+C-?1=6=;@ADEHGRGRWTXWXYUY1`1`UaXeXgUg1!H@F>D;C9D5G2I1R1R@!<U:R6S(a'd(f7u;u<q2grgueucr`2`;X"},
    {0x9435,L"Pilcrow Right","Z1\\/\\-Y*9+5-01.6.;1A5E:GDGDWFXHXJUJ1R1RUSXWXYUY1!:@7>5;596582;1D1D@!(a'e*gjgaqasdvfuufvduafSdRaTaWj`*`"},
    {0x9436,L"Pill","KooKtEu@u<t4p.l+h(c'^'W)S+-Q)W'_(f+m0r7u>uEs!ElBm=o7n4l0i.b.]0YBFV[!V2\\.a.d.g/k2n7o:n?mD[VFB"},
    {0x9437,L"Pill Bottle","4'1(.,.9/;0>5@5k7q;t@v]vbtfqgmg@k>n;n.m*k(h'!`@`GSHPJNNN`OcQfTg`g`l`m\\o@o=n<k<@!g.g9595.!V`UN`N``"},
    {0x9438,L"Pin","@J?M7Q3T2X2_4b7cKdKsMuOuRrRdechbj_kXiTfQ^M\\J\\<`;c:f7g4g/d*a(]'@'<(9*6.54779:<;@<!GJF:D7B6>5<3<1>.\\.`/`1`4Y6V:VKWOYRcXd]8]8Y9WBRFN"},
    {0x9439,L"Pin Off","\\<`;c:g5g2g.e+b(]'?'<)<+?._.`1`3^5X7V;VEXHZH\\F!rvusup-(*'(('*(-@E?L5R2V2]3a8cKdKrMuOuQsRd_dpu!X]9]8Y:WDQGK"},
    {0x943A,L"Pipette","Y4U2Q2L3I6H9G=JC+a*d*m(p'r(u+u/r:rYS]UaUfSiQjMkJhCt7v2t-s*o(l'h'd)!TN7k1k1eNH!Z<j.l.o0o3aBaEcHdKbN_N]MO@N>N;P9S8X<"},
    {0x943B,L"Plane Landing","(F1Nbffgmfpdrar[mSYHU1R,L)J)H+>=<<;7933020/1'C!.C38596>9A>EBDL1O3RGSLVOhXk]l^j`c`4H!suusuqro*o(p'r(u*v"},
    {0x943C,L"Plane Takeoff",":e@doLsIuDv@t<p9k8g8d8T@RA?49346282:;M8N3L/L)O'R/c!4]/S2R7T:TAQCOCM::=:MFQGVGh>j>o@mEkG=^:^!suusuqro*o(p'r(u*v"},
    {0x943D,L"Play","5.5o6q9rmQnNmK:+9*6+!<4eN<h"},
    {0x943E,L"Plug","F(C'@)@<9<6?5U8[>aDcKdKrLuNvQuRrRdYc^ac]fXgRg@e=\\<\\*[(Y'W(V*V<G<G*!`T^YY\\U]G]C\\@Z=V<R<C`C"},
    {0x943F,L"Plug 2","G*E'B'@)@<4=2@3B5C6O7T;ZB`KcKrLuNvQuRrRc[`aZeTgOgCjBk@i=\\<\\*[(Y'W(V*V<G<!`J_Q^TZYU\\Q]K]EZ@V>T<N<C`C"},
    {0x9440,L"Plug Zap","R<S?U@c@ZIZL]N_Mm?n<m:k9]9g/g-d*a+S:!JKIHFH>O:K7K-U+Z+_-c0g'q(u+u5l9p<q@rDqHoQfQcN^UWTSQRIZCTIM!9SIdCjAk?k<j3`1^2Z"},
    {0x9441,L"Plus","iQkNiKRKR5Q3N2L3K5KK5K3L2N3Q5RKRKgLjNkQjRgRR"},
    {0x9442,L"Pocket","1*-+*.(1'5(R)X,^0d:l@oGqNrUq\\pbmhildp^sXuRvKv5u1s.o+k*!k1m2o4nPj[cdZiNkCi>g5`0V.P.5/221!MXQX_I`G_E]DZENQBE@D=E<G=I"},
    {0x9443,L"Pocket Knife","f;g9f6d5a6`9a;d<!+0-215-8+:+=+?1C,G+I+K-O1R*Z(_'c(k,q1t7u=u@tEp`Uatcugumsqotjvdv9t1p,k)f'`'Z*6M2K7G8D8B6?2<788683601-1)/'-'+)!odnhlkgngNoG!?m;n8o4n1l/h.e.a0^^0a.e.j0m2n6n;m?!<e<c:a7a6c6e7g:g"},
    {0x9444,L"Podcast","@M@FD@K<O<T=X@\\F]MYV[X]Y_WbQcMcGa@\\;Y8T6L5F7@;=>:D9K:Q=W@YCWCU!ibl^pUrKqAo<l7f0a,Y(N'I'?*;-3307,@*K,U.Z3b7e<i>i@g@d8^6Z2S1K1G4>88>2F/N.W/^2d8i>kGkKjSgZd^]d\\g^i`i!GLJPMQPQTNULUIREODMDHGGJ!NKNJNK!U_S[OYKZH^GaIrJsLuPuSr!N`N`Nb"},
    {0x9445,L"Pointer","J0H*E(B'<'8+6.515N0N*P'U'\\)_6l?sGuNv[u`teqjnqfsavVuGsDnAi@fBc?`=[=W>U;R9N9J:!3U;\\=\\?Z?X<T<2=/?.B.D1DGFJIIKAN@RARHTJXJZE]C`EaLcNeNfMhIjGmGoJnZkbfibkZnIn@k;g.[-X.U1T"},
    {0x9446,L"Pointer Off","J1I,E(@'<(;,>.A.C/D1D4F6I6J3!W>T:P9N:M=N?QASDVFXF\\C_D`FaLbNfMhIiGlGnHoKoUn^pas`t^vVuIsDqBm@i@fBc>_=[=!5N0M+P'T'Z)_6l=rCtHuXuatjnqusuusup-()'')'+5:!<Aej`lZnLoCm;h.[-X/U2T;\\=\\?Z?X<T"},
    {0x9447,L"Popcorn","6.21/5.9/=,?+C5o6r9u<v`vdthpqDp?m=n8m3j0g.c)`']'Y(U*P'K'G*C'>'9*!8<5:5775;4=/@.B.D3G5I4K/M.O.Q.R3U5X3Z.\\.^.`/a4f6h9f<d<!Co<o;n2C@C!GCUCRoJo!an`oYo\\CkC"},
    {0x9448,L"Popsicle","c^jVkSkOjLH+A(>'7(0+*0'7';'B)F-LJiOkTkXi^cpusuusup!dTSdQeOd0E.@-;/6226/=.B/G2dP"},
    {0x9449,L"Pound Sterling","c0^-X+S+M,H0E6D<DN7O5R7UDUDk7l5o6q9rdrfqgmelJkJU]U_T`R_O]NJNJ<K8M5P2T1W1[2^5`8a>d?g>g<f6"},
    {0x944A,L"Power","KOMQOQRNR*Q(N'L(K*!iFkOjYfbcf_jVnQoGn>j:f7b2Y1T2J6A:<98681>.C,I+U.`1f5k:o@rFtQuWt]rcolfo`rUqIoCh9d8b9b<"},
    {0x944B,L"Power Off","L;O<R9R*Q(N'L(K*K9!hEkOkZl\\o\\q[rVrNpFj;g8d8b9b<!rvusup-(*'(('*(-491=-E+I*Q+V,^.c3j:pAsFuNvSu[scoglpu!bgYmNoDm;h4_1U1N3G9>9>"},
    {0x944C,L"Printer","g.e)c'`'<'9(6*5.5@0@,A)D'G'](b+e/g5g5p8t<vbuetgqggoftbv]uHtEqBm@g@!<.`.`@<@!0`.].K.I0GkGmGoIo]l`g`gYfVdS`R:R8T6W5`!`Y`o<o<Y"},
    {0x944D,L"Printer Check","g.e)c'`'<'9(6*5.5@0@,A)D'G'](b+e/g5g5p8t<vTvVuWrVpTo<o<Y`Ya\\d^g\\gWeTaR;R8T6V5`1`._.].I/G2GlGoIoSqUsUvRuItEoAg@!<.`.`@<@!drfqucv`u^r]p^dj^dZeYgZjaq"},
    {0x944E,L"Projector","F+B+@.@:C<F;G9G.!-2*5+74?7?8<7:03!\\4Z2W3O;O?R@T?[7!NIIEAD<F7K/K*N(Q'U'e*k-n1nknonskuevUuQrNmKPK!6U7Y;]?_D`I_N[QVRRlRoUoemgkh0g.d.T0R5R!<O?LAKFKIMJOJTHWFYAY?W<T!g^g[dY[ZY]Z_]`e`"},
    {0x944F,L"Proportions","1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!k5n6o9odnflhdhcIbE_BY@.@.715!RhRGZG[H]J]h!2h/g.d.GKGKh"},
    {0x9450,L"Pyramid","NvStrcu`v]tYT*R(N'K(H*(Y'](`*cIt!R2o]Rn!Kn.]K2"},
    {0x9451,L"Qr Code","/+,-+0*<,@.B1C=C@BB?C<C0B-=+!<1<<1<11!JIHK;K9M9O<RGRKQNOQKRGR<O9M9K;KG!1N0L.K+L*N+Q.R0Q!M`O`Q^Q[OZMZK[K^!/Z,\\+_*k,o.q1r=r@pBnCkC_B\\=Y!<`<k1k1`!NhLiKkKpNrQqRoQj!Q/Q-P+M+K-K/M1P1!^+[-Y0Y<[@]B`ClCoBq?r<r0p-l+!k1k<`<`1!dNcL`K[KYNZQ]RaQ!mQpQrPrMpKmKlMlP!`Z\\]YbZp]r`p`caad`p`r]qZoY!orqqroqlokllkolq"},
    {0x9452,L"Quote","5*1+.-+1*5+N.S2U5U5Z4[-^+c+n.q1r:pBlGfIbJYJ5J1G-C+!@1C3D5C\\Ab=g8j1k1d6b:`<[<U;S:P7O3N1L142341!\\*Y+U.S1R5SNVSYU]U]Z\\[U^RcSnUqYrapilnfpbrYr5q1n-k+!g1j3k5k\\ibeg_jYkYd^ba`c[dUcSaP_O[NYLY4Z3\\1"},
    {0x9453,L"Rabbit","n0m,k*h(d'`(\\+Y/Y5R-O+I+E,A1@4A8C<KDDG?K;H5G1H,J)N'T'Y)]/b6d8i:l>oAqGrergpfldk_kade`m`q^t[uWuNtIrEn@!`9`/b.d.g/h2h<!Ck?g<b<\\?UARGMNKTJVGUEG7G3K1M2[?cAfBkFnKoOoVlYcZ]^WZQYO[O^P`UaXcYgXkGk!:P7W6]3\\0Z.V.R0P3N7N!fQgNfLdKaL`NaQdR"},
    {0x9454,L"Radar","a+V(K'@):-9/;2>2G.P.Y/c5]:X7S6J6B9;>6G5P6U9[>aBbD_>W<Q<K?EE?K<R<X?SENDIEEIDMDPESIWNYRXUVWTYPYMXJk6j2!KLNJPKRNRPORLRJO!5:573606.7.:0<3<!_U\\ZY^Y`Zb^bb^eYfTgOgLeJbJaL!'P)Z+`1h5l:pCtIuSuYtcplhods[uUuKtEr?p>n>lAoKoPmYk]fdcg[lSoJoAl=j6d3`/X.P/E-C+B(D'J!QeQcPaMaKcKeMgPg"},
    {0x9455,L"Radiation","@0=-8-23-9*?'J'N*P-R@RCPDIJDJB!/E3<;4CA?F=K.K!pQtOuLtCq<m6h0c-_.\\0S@SCWHZP[Q!ZAb4h:k?nEoK`K^F!QQRNQLNKLLKNLQNR!;i:n=qEtLuTu^rapbmaiXYUWOYGWEX!AlH_M`T_[lVnMoDm"},
    {0x9456,L"Radical","9RBoEqIqKpLnX5o5r3r0o.X.U/S1Q3Gf@P>M:K.K+M+O-Q"},
    {0x9457,L"Radio","nFoQnViaefeigkjjodr_tXvQtDr=n7j2g1e3e6i<!=S=I?DB@B=@<<=8C6H6P6U:\\>`@aB_B\\?X!DPETIWMYPYTWWTYPYLWITEPDLDIEEIDM!KMMKPKRMRPPRMRKP!.Q/F0A86836122.8*=(D'K(X*_.e2j6k8i8g0\\!`M`S_VZ]Z_\\a``eYfTgLfHc@_<\\<Z>Z@_G"},
    {0x9458,L"Radio Receiver","1<,>(C'G'V(Y*]._2`2e4g6g8e8`d`defgigjek`q^uYvUuEs@o=k<!lCnEoGoVlY2Y/Y.W.F0C!fQgNfLdKaL`NaQdR"},
    {0x9459,L"Radio Tower","886?6F7M9P<R?Q@O=H=@>;B5B2@1>1!`@`H]O^Q`ScQfJgFg?f;b5_1\\1Z3Z5^;!l5n>oFlQe[e_h`j_m\\rTuJvCt9p0j(g'e(e+!DGFJJM=q=t?uBtGgUgZt^u`t`qSMVJXGYCW>U;R9N9J:G<D?DC!KAN@P@RCREOGLGJD!NTS`J`!.F/;068+8(6'2(.-*3(:'F(N*T.Z2_6`8_8\\0Q"},
    {0x945A,L"Radius","tXuRuKs?p:l5g0b,\\)U(I'C)=+32.7+=(C'I(U)\\,b0g5l:pEtLuRuXtbpgrmppnqkrfpb!]kQoLoBl9g5c0Y.O/E1@77@1E/O.Y0c5g9lBnGoQnVk]g]c^XSYNXKVHSENDKDGFDJDPESGVMYSX^c]g!KMMKPKRMRPPRMRKP!dffdidkfkiikfkdi"},
    {0x945B,L"Rail Symbol","iFjEjAg@Z@I/F.D0D3Q@5@2B2E5GQGBV4V2X2Z5\\B\\SmWnXlXjK\\g\\jZjXgVKVZG"},
    {0x945C,L"Rainbow","uYsRpLlGb>\\;V:N9G9A;;>5B0G,L)R(Y'`)c,c.`.Z0U5K>DH@N@T@ZBcGjPnZobqctcua!>WBRHONNQNWP\\T_Z``bcddgafXaP[KSHIHBK>M9S7X5`7c:c<b<]!K^N\\P]R_RbTcWcYaX]VZTWPVLVGXD\\DaEcHcJb"},
    {0x945D,L"Rat","_F`C_A]@ZAYCZF]G!X`ZY^VbUmWqVtTuQuMpCt?u8s1m,g*`,[(S'N)I.G3H9A;<=8@2G0L.U/[2`-a)d'i'n+s0uSuUrSo1o.m.j/h2g^g`e`c^a!c2g1i1m3n6o8n<l>i@hCnNnPlQcO^OYPUSPOJOHPGSIUNVQYR\\Q`>`:_7\\5Y5U5Q8J<E@CG@M@P?Q;O8N5N2Q/U.Y/\\1]7_8c7"},
    {0x945E,L"Ratio",">':(7,505505,7*9(<'@'](a*d,f0g5g5m7p9s<u]vaudsfpgmggmgpfscu`v@u<s9p7m5g5g0f,d*a(]'!5`0`.].?/=1<5<!g<l<o?o]n_l`g`!?._.`/`5<5<0!``<`<<`<!`k`m]o?o<l<g`g"},
    {0x945F,L"Receipt","2'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*!71:1@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50!E=A>>A=E=I>MAPEQKRKY?Z=[=^@`K`LdOeQcR`X`\\]_Y`V_Q\\MXKRKRC^C`A`?]<R<Q9N7K9K<!VRYTYWVYRYRR!FKCHDEFCKCKK"},
    {0x9460,L"Receipt Cent","ZAV>R=Q8M7K9K=F>BA?E=I<P?WD]K`KcMeQdR`X]\\Y\\VYTRYRDXHZH\\E!KYEUCQCNCKEGKD!0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50"},
    {0x9461,L"Receipt Euro","SQUNSKGKKFQDWE[H_H`E_CZ?U=N=G@CE@K=L<N=Q@RBXF\\K_P`U`Y_]\\`Y`W]UUYQZNYJWGR!0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50"},
    {0x9462,L"Receipt Indian Rupee","_?`;]9@9=:<<=?@@E@IALCNG?H=I=M@NNNLRITEU@V>W<Y=[LePeRcQ`J[QVSSUN^N`K^HUGQ@]@!0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50"},
    {0x9463,L"Receipt Japanese Yen","\\<[:X9NBE9B9@;A?JGBH@I@LCNKNKVBV@X@ZC\\K\\KcMeOeQcR\\Y\\\\Z\\XZVRVRNYN\\L\\IZHSG[?!0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50"},
    {0x9464,L"Receipt Pound Sterling","0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50!KCM@Q@TBWH[H\\F\\C[?V:R9N9H<E?DCDN?O<R?UDUD]?]=_=a@dZc\\`Z]J]JUSUURSOJN"},
    {0x9465,L"Receipt Russian Ruble","@G=I=L?NDNDV?V=X=Z?\\D\\DaFcHcJaJ\\S\\UYSVJVJNSNXL\\G\\D\\@Y<U9F9D<DG!J@T@VCUERGJG!0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50"},
    {0x9466,L"Receipt Swiss Franc","XMXIWHJGJ@Z?\\=[:Y9F9D<DV?V=X=Z?\\D\\DaFcHcJaJ\\S\\UYSVJVJNUN!0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50"},
    {0x9467,L"Receipt Text","===A@CUCXBY@X=U<@<!0'/(.*.r/u2v9r@vGrNvUr]vdrkvmunrn*m(k'd*]'U*N'G*@'9*3'!91@.G1N.U1].d1h0hmdk]nUkNnGk@n9k5m50!=L=O@R]R_Q`N_L]K@K!=Z=^@`R`T_U]TZRY@Y"},
    {0x9468,L"Rectangle Ellipsis","?Q@N?L<K:L9N:Q<R!15-6*8(;'>'^(b,f1gkgpftbv]v@t;q7k5!l<n=o@o\\n_m`2`/`._.@.>/<!QQRNQLNKLLKNLQNR!cQdNcL`K^L]N^Q`R"},
    {0x9469,L"Rectangle Horizontal","k515,7(;'@'](b,f1gkgqftbu^u>t;r8o6!2<m<n>o@n_m`k`/`._.\\.@.="},
    {0x946A,L"Rectangle Vertical","@'<(9*7,505k6o9s>u]vaufqgkg1f-c)^'!@.\\._.`0`k`m^o@o>n<l<2=."},
    {0x946B,L"Recycle","L2N1Q2[DTBQCPFQHaMeLi<h8e8c9aAV.R+N*J+F.B6B:D;G;!>B<B-F+I,K.L6K,\\+`+c,f.i1j<k?i?f=d4d2c1a<N>VBWDVDS@D!ikmjohqeraq\\lTjShSfWk`kbjdSdX^XZUYSZHeGgHjSuUvXuXqSk"},
    {0x946C,L"Redo","YNVQVSXUoUqTrRr<q:o9l;kJdD_AT=H=B?<A3I/N+Y+a.d0c1`3V5R;JDENCUD^HfN"},
    {0x946D,L"Redo 2","nEmA[/X.V0V3c@E@=A9C3I/O.W0`4f9k=mEnSnUkShBg=e9b6]5W7O=IBGcGVTVWYY[X"},
    {0x946E,L"Redo Dot","YNVQVSXUoUqTrRr<q:o9l;kJdD_AT=H=B?<A3I/N+Y+a.d0c1`3V5R;JDENCUD^HfN!GbJfMgPgTdUaU_RZOYMYH\\G_!N`N`N`"},
    {0x946F,L"Refresh Ccw","-CACC@A=6<<7D3K1S2]5d;iDkNlQpQrOqHpBm<j7e3`/Z-T+K+A-91181-/+-+*.*@!-Z/`7i<mBpNrXq^ndkkelporrpr]pZ[ZY][`g`bd[hVjNkDi;d5]3X1M.K+L*N"},
    {0x9470,L"Refresh Ccw Dot","+A+B.CECG@E=7<>6D3L1S2Z4c:iClPoRrOqEm=k9e3a0].T+K+B-:1181)/'-'**!GPJTMUPUTRUOUMRHOGMGHJGM!NNNNNN!,X/`4g;m@oDpMrVq^nblkdlsovrsr]qZpZXZV]X`f`[hTkMkBi9b3Y1M/K,K+M"},
    {0x9471,L"Refresh Cw","[=Y@[CoCqBr@r.q+o*l-k8a/[-U+N*H+B-</37/<+G+O.R0Q1N3D5@;8D3N1V2`7g<!g]ad]gSkKkFj?g6`A`C]AZ-Z*]+p.r1p1e;mApHqNrTqZp`meim`pZqTrMpKnKlMkS"},
    {0x9472,L"Refresh Cw Off","[=Y@[CoCqBr@r.q+o*l-k8a/X,Q+J+C,A.A1D3N1Y3`7g<!3D7<`e[hSkNkFj<f6`A`C]AZ-Z*]*o+q/r1p1e;mEqNrUq]oejpurvuuvrup-()'')'+37.?,E*N,Q/Q1P!kNjXjZl\\n\\pZqUrNqLoKlL"},
    {0x9473,L"Refrigerator","2k2o4r7t;u`vethrjnkkk8h0d+_(\\'C';)6-3328!\\D\\;Y9V;VD8D95<0A.Y.].a1c5dD!VJVSYU\\S\\JdJdkcm`o<o:n8k8J"},
    {0x9474,L"Regex","^T`UcSdFoLrKsIqFg@r9s5o3d:c-`*]-]:Q3O4M6O:Z@NGNJQL]F]R!G_DZ@V5V0W-Z+^*h,l.p3r<rAqDnFk!@h?j=k5k3j1g1`2^5\\=\\?]@`"},
    {0x9475,L"Remove Formatting","=h4h2j2l5nKnMmNkLhDhT5h5h=j?l?n<n1m/k.1.//.1.</?1@4=55M5!knnlnjgbnZmWjVb]ZVWWVZ]bVjWmZnbgim"},
    {0x9476,L"Repeat","]F^IaJq;r9q6c(`'])]+g5<56619->+D*K-N0M1K1E3A7=:<g<!kYg^b`6`?W?S<R:S+a*d+f:u<v?u?q6g`ggflcq\\rXrRpOmOlQ"},
    {0x9477,L"Repeat 1","]F^IaJq;r9q6c(`'])]+g5<56619->+D*K-N0M1K1E3A7=:<g<!KWMXOXRURGQENDIDGGHIKJ!j[f_b`6`?W?S<R:S+a*d+f:u<v?u?q6g`ggflcq\\rXrRpOmOlQkW"},
    {0x9478,L"Repeat 2","?FBFCB765536'B(F*G-F2A2]3b7f;gSgUdSa<`:`9_8A!b<d>d@d\\^VZWYYZ[efggjfu[vYuWqVk\\k@i:e7`5K5H6G9H;K<"},
    {0x9479,L"Replace","m.n/p4r5u4u/s*o(j'h)h+i-!Z/_,`*_(\\'Y'U*R/S4U5X4!=1A.G.I-J*I(G'A'=)9,625?/9-9+;+?7J;IF=F:C9A:<?<5!ZCX=U<S>RBUGYJ\\J_J`G_E!nBhEhGiJkJnJsGuBu>r<p=!0R*U(X'Z'k(q,t0u@vEtIqJmJ\\IWETBR!AYC[D]DkCm@o2o/n.k.].Z2Y"},
    {0x947A,L"Replace All","m.p4r5u4u/s*n'k'i(h*h,!Z/_,`*_(\\'Y'U*R/S4U5X4!=1A.G.I-J*I(G'A'=)9,625?/9-9+;+?7J;IF=F:C9A:<?<5!ZCX=U<S>RBUGYJ\\J_J`G_E!nBhEhGiJkJnJsGuBu>r<p=!0R*U(X'Z'k(q,t0u@vEtIqJmJ\\IWETBR!AYC[D]DkCm@o2o/n.k.].Z2Y!XZY]YlXnToRqRtTuYu\\s_p`m`\\_X\\UYSVRSSRUSX!nZo]olmniohqhtjunurstpumv\\tXrUoSkRiShUhX"},
    {0x947B,L"Reply","F?G<F:C9A:/L.N/QAcCdFcF_9R\\R`ReUgYhejgmfndn]mWjQeM]K9K"},
    {0x947C,L"Reply All","?\?@<?:;9(L'N(Q:c<d?c?_/N!Q=Q:N9L::L9N:QLcNdQcQ_DRdRhRkTnYoeqgufvdv]uWrQmMdKDK"},
    {0x947D,L"Rewind","N5L2I2(L'N(QIjKkMjNg!0NG<Ga!v5t2p2PLONPQpjrkujvg!WNo<oa"},
    {0x947E,L"Ribbon","5f4j5n>tAuDuFtNiVsYu^ugnhjhg\\WbNeHg<e4a.^,W(S'J'E(?,91695<6D:N@W!=DD?EEJKER@K!;jWEY?_D[MBo!`<W7N5E7<<>5B1H/N.U/Z1_7!NFKAK>M<P<R>RA!bjZoRdX]"},
    {0x947F,L"Rocking Chair","9S@S5g/a-`*b*e.i5nAsNu[shnoisescp`magf^SdSfRgOeM=M3)1'/'-),+7Q!GSWSajZmNnCm;j"},
    {0x9480,L"Roller Coaster","aFdGgEg9l<m>oCmIiMbN\\LXII9A49233/4):'A'i*k-i.A0<595g7j:j<i<9D=DgEjHjJgJDRMRgSjWjXiYR`U`gajdkfjgggUkToQogqjsjvgvCt=p7j3d2]3W7V;Y=`9`C"},
    {0x9481,L"Rotate 3D","_[N]B\\A[AZ@NAAN@Y@bCiFqNsNuKtIsFpCi>a;_5[/W*R'O'J'F*@1;;6=-B*F'J'O'R*W1];a=gBoFsJuOvSuUsUpSnNoJmEhCcRcaa]i_lbldjj]kZiX[QYQWSWUXW!:Y1U/R.N/J1H:C9N!Y:N9C:H1J/N.Q.T1"},
    {0x9482,L"Rotate Ccw","+B.CACC@A=6<:8A4F2N1S2]5d;g@kIkNiXg]adXiSkIkDi;d5]3X1M/K+L*N+U-[/`7j<mBpHqNrUq[p`miem`pZqTrNqGpAm<e3`/Z-N*D,>.91181-/+-+*.*@"},
    {0x9483,L"Rotate Ccw Square","K4L7XC[B\\@[=V8d8f9g;hCiFkGnEn:m7j4e2V2\\+\\)Z'W(!gefgdh9h6g5d5<79A8C5A2925215/8.<.d/h2l5n9ndnimmindnRmOkNiOhR"},
    {0x9484,L"Rotate Cw","]<Z?ZA[CoCqBr@r.q+o*l-k8d1^.X,N*G+A-7337-A+G*N+T-Z/`3e7jApGqNrTqZp`mejjep[qUrMoKlMiXda]gSkIk@g8a3X1N3D8;@5I2T2^5g<"},
    {0x9485,L"Rotate Cw Square","Q6Q3F(B'@)@+F27224/7.;.H1J4H5<79F8@?@ACCFB!.e1k4m7ndngnjlmindn<n9l6i3d2[2Y5[8e9h<hdfgdh7g5d4T1R/S.U"},
    {0x9486,L"Route","V8Y>]AdChBm@p<r5q0o,k)g'd'_([*X.V2:25305,:*A+G0N7QbReRhTkXk[j_gcddFdD_?[9Y4Z._+e+m.p1s8v>uCqFkejjhpcr]rXnQjMbK9K4I2E1B2>3<79;8!\\4]1`/e.h/j1k6j9h;b<`;]9!2e3c6`;`>c@e@j=m;n6n3l2j"},
    {0x9487,L"Route Off","G3F5H8V8X<[@_BdChBm@q:r5q0n,i(d'_([*X.V2J2!]1`/b.h/j1k4j9h;e<`;]9\\6!05,;+B,G/M4P8QMR_dFdD_?[9Y4Z.^+e+l/r4u;u>uBrEoFkfjpurvuuvrup-()'')'+!;K5I2E2?3<5:FK!2d5a7`<a?d@f?k<n:o5n2k1i!qUmOhLcK`M`PhTkWl\\n]p]r["},
    {0x9488,L"Router","g*\\'Q(G-B1A4C6F6N0S.[.d0l6o6q4p1l-!c8\\5U6P8M:L>O@U=Z<^=c@f?g=e:!\\GZDXDVFVR1R.S+T(X'\\'m)r,t1vkvnurstpumv\\tXrTmR\\R!lYn[o]ollo2o/n.l.\\0Y!6a5d6f9g;f<d;a9`!DcDeFgHgJeJcHaFa"},
    {0x9489,L"Rows 2","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j2k4kK1K152332!kgjjgk4k1h1RkR"},
    {0x948A,L"Rows 3","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!kGkV1V1G!1@143241g1j2k4k@!khjjgk4k3j1h1\\k\\"},
    {0x948B,L"Rows 4","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!kK1K1AkA!k[1[1RkR!kgjjgk4k1i1bkb!153251h1k4k;1;"},
    {0x948C,L"Rss","D8M<TB[H`PdXgahmjnmnnkm`jUfL`DY=P6F2</2..0.204;6!@RDUJ\\NfOmQnSnUlUdPYMTDL>I2G.I.L0N7N!.i1m4n7n;k<h<f9b6a3a/d.f!5h5g5g"},
    {0x948D,L"Ruler","sXE*A(;'6)*4(7';'?*DXr\\uavftriuev`u[!?8>:@=C=I8O>IDIFKHNHTCZITOURXS^NdT_Z`]c^iXn]o`nccn`o]n/@.>.98/;.?.D3"},
    {0x948E,L"Russian Ruble","9G6I6L9N@N@V7V6X6Z9\\@\\@pBrErGoG\\U\\X[YYXWUVGVGNXN\\MaJeEg@g<f6a/[+U*B+@.@G!G1W1]4`8`<`@^C[FWGGG"},
    {0x948F,L"Sailboat","pYrUqSI(F'D)*U+X.YDYD`)a'c'g)m-q0s5ugumssmugucubr`J`JY!JRJ3gR!4RD7DR!ngklhndo7o1l.g"},
    {0x9490,L"Salad","pKsGtCs=t6r1o.k,g,c-_,[,X-U/Q/M1J3H7C5>597592</@.E.K,K+M+T-Z/`3e:l9o;r`rcpcmbljep[qUrNrM!D=AA@DAK5K5H5D8?<=?<!KKGHGDIAM?N9P7S6V6[3]2c4i2l5m8k>mAmClFhIgKZKcAc?`<^=PK!@g;d5]3X1RkRiXg]da]gSkNkIk"},
    {0x9491,L"Sandwich","rJqHT1O0J1+I*U+Y+\\*d+f-i0kMkQnVo[n_knjphrer\\qYrV!;\\Ed1d1\\!b\\YgVhTgF\\!k\\kddd!kU1V1NkN!L7P7eG8G"},
    {0x9492,L"Satellite","k5j3f2];W6T6R7F+C*A+3:2<3?\?K=M=QL_O`R^^j`kcjq[rYqWeKgHgFa@j7!U=_GNXEN!:<C3M<CF!jY`cWY`O!EfA^:Y2V-V+W+Z,\\4^7_<c?h@pBrErGpFj"},
    {0x9493,L"Satellite Dish","pDm>i9d4_0X-Q+J+H,G/I1V3[6d=iFlSoUqTrRqK!bI^BW<O9J9H;G=I?QATBYF\\K]S_UbUcS!RNQLMKCT4E1D/E+M*V,^0f7l:oBqKrSpWnYkXiHYQQ!PjGk@j8e4_2Y1R2M"},
    {0x9494,L"Save","5*1+.-,0+3*g+k-n0q5rgrkqnpqlrgrBq?p<a-]+!9<:@>CZC\\@Z=@<@1Z1\\2kBkgjjhkdkcTbR`P]N@N<P9T9k4k3j1g15233291!@V]U]k@k"},
    {0x9495,L"Save All","kgofretbu^v;s5h)c'@'<'9)7,515]6`8c;f@g!D6E:I<^<`9^6J5J.a.d/n9o;o]n_l`g`gMfJdH`GKGFIDLD`?`=`<\\<2=.?.D.!J`JN`N``!0o.m.k.9-6*5(6'9'k(o*s-u1vdvfugrfpdo"},
    {0x9496,L"Save Off","[B\\@Z=T=R?RATCYC![1kAkYl[p\\rYr@o<a.^,[+C*A+@.A0C1!suusup-(*'(('+,0*5*g+k-n1q5rgrlqqu!JN?O:Q9U9k4k3j1g16!]b]k@k@UPU!gkdkdh!zNz^zazbz`z]zXzJzIzK"},
    {0x9497,L"Scale","8?K:Kk;l9o;r`rcpcmalRkR:[>d?Y[Z^[_acicpbu^u[k@o@q?r<q:o9`8R3Q-N*K-J3<8-9+;+?.@2@'['^+a2c8c>bC^C[!<[5].[5I!n[g]a[gI"},
    {0x9498,L"Scale 3D","+7-<2?2g3j5k]kapdqgrkqpnriqdn`j]f]b^_a]d=dMTNQLOHO8_8?<=>:@5?2=.:,5*2+.-,0+3!1441619496694916!dffdidkfkiikfkdi"},
    {0x9499,L"Scaling","lAoCrAr.q+o*[+Y.[1g1GQFFEDAE@G@ZC\\W\\YYWVKVk6!3+.-,0+3*g+k-n1q5rhrkqnoqkrgrNqLoKlLkNkgkiik5k2j1g233251N1Q0R.Q+N*"},
    {0x949A,L"Scan","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i1k4l=m?p?r=r5q1o.k+h*`*]-]/_1!4k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x949B,L"Scan Barcode","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i2k4l=m?p?r=r5q1o.k+h*`*]-]/_1!?cAcC`C<B:@9=:<<<`!McOcR`R<Q:N9L:K<K`!_cacd`d<c:`9^:]<]`!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x949C,L"Scan Eye","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i2k4l=m?p?r=r5q1o.k+h*`*]-]/_1!HPKTNUPUTQUNULQHNGLHHKGN!NNNNNN!jPkMiHfEa?Z;N9F:<?6E2N2P4T9Z<]FbNdVba]fW!;I@DEAK@Q@WA]DaIdNaTZZQ]K]BZ;T8N!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x949D,L"Scan Face","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i2k4l=m?p?r=r5q1o.k+h*`*]-]/_1!GEGBE@B@@B@EBFEF!\\E\\BZ@X@VBVEXFZF!>YC\\G_K`Q`W^\\[_W`U_S\\RTXNYHXAR?R<U!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x949E,L"Scan Line","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i1k4l=m?p?r=r5q1o.k+h*`*]-]/_1!cQcM`K<K:L9N:Q<R`R!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x949F,L"Scan Qr Code","2341=1?/?-<*5*1+-.+1*5+=-?/?1=!i2k4l=m?p?r=r5q1o.k+h*`*]-]/_1!a9^:]<]A`CcBd@c;!>9:<9?9K:O=Q@RLQOPQNRKQ?P<L9!K@KK@K@@!]]M]K_KaNd^cabc_d]dNaK_K]M!?a?_>];]9_9a;c>c!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x94A0,L"Scan Search","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i2k4l=m?p?r=r5q1o.k+h*`*]-]/_1!ASDXJ\\P\\VZ[`^``^`[ZV\\N[IXDSAK@GBDE@K!HJJHMGRHUJVMURRUPVJUHRGP!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x94A1,L"Scan Text","1441=1?/?-<*5*1+-.+1*5+=-?/?1=!i2k4l=m?p?r=r5q1o.k+h*`*]-]/_1!\\A[=Y<<<:=9@:B<CYC!cOcM`K<K:L9N:Q<R`R!U^TZRY<Y:Z9]:_<`R`!3k1h1_/]-]+_*g+k-n1q5r<r?p?m=l!kihk_l]m]p_rgrkqnoqkrhr`p]m]l_"},
    {0x94A2,L"School","k<m;n9l6N'/6.9/;2<5:5E)K'M'k'n)r,t1vkvnurstpumvNtKgEg:!5o/n.m.k.P5L!<7N.`7`oYoYdW_S[NYI[D`DdDo<o!oPollogogL!JcKaN`P`RbRoJo!DGFJIMNNRMULWHYDX@V=S:N9K9H;E>DC!KAN@P@RCREOGLGJD"},
    {0x94A3,L"Scissors","+;-@1E8G;F@EIN@X;V4V/Y+_+f.m3q;rAoFiGdE\\m4n1l.i/NIE@G;F4C/>+6+0.+4!263462;2>4@6@;=>;@6@3=2;!2`5]7\\<]?`@b?h<j:k5j2h1e!lnnlmi[VXUVVUXV[im"},
    {0x94A4,L"Scissors Line Dashed","'B(E,I1J6I;N6S1R,S)V'Y'_*d.g4g8e;b<];XX;X7W6S6@I;D<@;;8856/5*8'<!.>0<3<5>5A3C0C.A!.[1Y3Y5\\5_2`/`.]!RMROUR^Q`N_L]KTK!hMhOkRsQvNuLrKjK!WgYdXaLVJUHVGXH[Sf"},
    {0x94A5,L"Screen Share","u+r*`*^+]/_1j1^=]@^B`CcBo6oArCuBv@v.!0+,,*.'3'[(^*a/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u[vNuLrKoMoZm\\l]2]/\\.Y.5.321R1T0U.T+R*"},
    {0x94A6,L"Screen Share Off","]@^BaCi<qCuBu?n7u/u+q+i2a+^+]/d7^=!0+,,*.'3'[(^*a/cKdKk?l<o=q@r^r`o^lRkRdmcpbs`u[vNuLrKoMoZm\\l]2]/\\.Y.5.321R1T0U.T+R*"},
    {0x94A7,L"Scroll","k5j1h.e,b+1*-+*.'3'<(?*B,C5C5h6k9o<q@rkroqsnuiuaq]k]!`1c2d4d]H]F_DaDhCj@k>k<i<g<5;1!.<.40131545<!JkKdodoilk"},
    {0x94A8,L"Scroll Text","E=DAGCYC[B\\@[=Y<G<!k3i0g-d+`*1*,,).'2'5'<(?*B,C5C5h7l9p<q@rkrpqsnuivduaq]k]!`1c2d4d]H]F_DaDhCj@k>k<i<g<5;1!.<.31132545<!JkKdodoilk!ELDOGRYR[Q\\N[LYKGK"},
    {0x94A9,L"Search","*K,V/[6c;fEjKkVi_dmrprrpqld_iVjPkJi@c6[/Q+J*@,:/26/;+E!2F5>7:>5F2O2W5^:a>dFdOaW[^WaOdFd>a7[5W2O"},
    {0x94AA,L"Search Check","FUITXFYCXAU@SAGMAH=H=L!+P-V2_6c?iEjPjVi_dmrprrpqld_iVjPjEi?c6[/V-P+E+?-62/:,@*J!3B7:>5B3K1S3[7a>bBdKbS^[WaSbKdBb:^5W3S1K"},
    {0x94AB,L"Search Code","9KAVCWEVGS@KGCE?C>A@:I!+P-V2_6c?iEjPjVi_dmrprrpqld_iVjPjEi?c6[/V-P+E+?-62/:,@*J!3B7:>5B3K1S3[7a>bBdKbS^[WaSbKdBb:^5W3S1K!\\JT@R>P?OCUKOSPVRWTV\\M"},
    {0x94AC,L"Search Slash","?R?VBWDVVDWBV?T>Q?!+P-V2_6c?iEjPjVi_dmrprrpqld_iVjPjEi?c6[/V-P+E+?-62/:,@*J!3B7:>5B3K1S3[7a>bBdKbS^[WaSbKdBb:^5W3S1K"},
    {0x94AD,L"Search X",">T?VCWKORWVVWROKWCV?R?KFC?\??\?CFK?Q!+P-V2_6c?iEjPjVi_dmrprrpqld_iVjPjEi?c6[/V-P+E+?-62/:,@*J!3B7:>5B3K1S3[7a>bBdKbS^[WaSbKdBb:^5W3S1K"},
    {0x94AE,L"Section","`2].Y*T(N'I(C*?->0<5>:A>FBAE>I<N>SAXE[WcYeYhXkVmPoLoHnElDjBe>d<h>mAqFtNvTuYr]o`j`h_b\\^W[[X]U`Q`N^H[DF:D8C5D3G0J.N.R.W1Y3Z7]8`6!XKYNXRTTPVLVGTDQCNEJHHLGRGVI"},
    {0x94AF,L"Send","TsVuYv\\u^ru-u*r'o'*?'A'E)HHU!k6YlOR!JN0Dg1"},
    {0x94B0,L"Send Horizontal","2+/*-++-*/5N+l+o-q/r2qsSuQuMsJ!fK;K23!2j;RfR"},
    {0x94B1,L"Send To Back","B'.'+)'.'@(E,I0J@JEIIEJAJ1I,E(!@.C/D1D@CB@D2D/C.@.2./2.!Z@]B]G^I`JcIdGcBa<^:[9U9S:R<S?U@!9[;`?cGdJaJ_H]C]@[@Z?T=R;R9T!ZRVUSXRZRkTqWt[ukvqttqumv\\tWqTmR!lYnZo\\oknmko]oZnYkY]ZZ]Y"},
    {0x94B2,L"Separator Horizontal","ZB]C_B`?Q/N.L/==<@=BACN6!qQrMoK.K+L*N+Q.RoR!AZ=Z=^LmNnQm__`]_Z[ZNf"},
    {0x94B3,L"Separator Vertical",".M/Q=_@`B_C]BZ6NBBC@B=@<==!LqOrRoR.Q+N*L+K.Ko!nNmL_=]<Z=Y@ZBfNZZY]Z_]`__mQ"},
    {0x94B4,L"Server Cog","<:<7:676676:7<:<!G>E@FCCF?F>H>K@L@Q>S>U@WCWFZF]H_K_L\\Q\\S_U_W]WYZV]V_T_R\\P\\L_J_G]EYFVCV?T>R>P@L@J>!LGPGRHULVPURQUMVJUGQGMHJ!<e<c:a7a6c6e7g:g!/C.@.2./0.l.n/o1o@mCgEfGhJnJsGuBu.r)m'1'.'**'/'B)F,I1J6I7G6E!.S)V'Y']'m)r-u1vkvqtuovkuYrTnSkRhRfUgXlYo[oknmmnko0o.l.\\/Y6X7U4R"},
    {0x94B5,L"Server Crash",";;<9;69566596;9<!0C.@.2./0.l.n/o1oAlDcD`GcJnJsGuBu.r)m'1'.'**'/'@(D+H/J9J<H<F:D!@OBQCRSRGcIgLg\\O\\LYKJKU:U8T6Q5O7AL!<e<c:a7a6c6e7g:g!/R,T)V'Y'\\'m)r-u1vkvqtuovkuYrTnSkRcR`UcXlYn[oknmmnko0o.l.[1Y:X<U:R"},
    {0x94B6,L"Server Off","l.o1nBlDXDVFVHYJmJpIsFuAv1u-s*o(k'<':(9*:-<.!+')''*'@'C)F,I0JFJMR1R-S*U(Y']'m*r-u1vmvptrvuuvrup!jo0o.l.[/Y2YTY!1D/C.@.2?D!u[sVoSgRdTdWfXlYnZo\\oaqcscua!<e<c:a7a6c6e7g:g"},
    {0x94B7,L"Settings","O'J'F*D-B4?6=755/7,;*@,F1K2M1Q-U+Z+^-c/f4h8h=f?fBiCnFrIuMvRuVsYoZi]f`fghmfqar\\pVkRjPkKpGrCr>p:m7i5e5`7]6Z4Y.W*S(!L+L*L*!L)L)L)!M(M(L(!N'N'M'!N-N-N-!M-M,M-!L+L+L,!P.R/T7X;_=g;j=k@kBeHdOeUjYk\\j_hafab___XaTfRmPoNoJmHeC`=_6a4a2_1]1[8T9M7H2C1A2=4<6;;=>=D;H7J/M.!@PBUEYK\\P\\U[YW\\Q\\L[GWCQ@L@GBCE@K!GMHJJHPGRHUJVPURRUMVJUHR"},
    {0x94B8,L"Settings 2",".>0C3G8J<JAJEGHDJ?k@m?n<m:k9J9H5E1A/<.5013.9!5:77:5?5B7C:C?AB?C:C7A5?!3^2a5dRdThWk\\n`nenjkmen`n\\kWeS`R\\SWUTYR]5]!Y^[[^YcYe[g^gcefcg^g[eYc"},
    {0x94B9,L"Shapes","\\J_JaHaEaBS+O)L*I,<B;D;G=I@J!N1ZDBD!0R,T+X*k,o.q1rDrHpJnJkJYIUDR!CYDk1k1Y!ReTjZp_rerjppjrer_pZjTeR_RZTTZR_!Y_[\\_YbYeYh[k_kbkeihekbk_k\\iYeYb"},
    {0x94BA,L"Share","=6<9=;A<K2KYL[O\\RYR2[<_;`7Q(N'L(!.m/p2s7udvitmqnmnMkKhMhkgmfn9o6n5l4M3K0K.N"},
    {0x94BB,L"Share 2","V3V9CD?B;@6@1B.E+J*N+S/Y6\\=\\CXVcVhVl[rbuhunqqlreo_k[dY_ZZ^FRGNFJZ?]AbCgCkAo>q:r5q0o,k)d'_([*W.!]2^0a.f.i0k2k8i:f<a<_;]8!2L3I6G;G=I@L@Q=T;U6U4T2Q!^ca`d`ibkekgilfndo_m]j\\g"},
    {0x94BC,L"Sheet","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!153251h1j3k4k@1@!kV\\V\\GkG!kgjjhk\\k\\\\k\\!GkG\\V\\Vk!5k3j1h1\\@\\@k!1G@G@V1V!VGVVGVGG"},
    {0x94BD,L"Shell","C1?,9*3,.1*:'D'J'Q)Y,_5i:l@oGqNrUq\\oblhildp^sXuQvJs?q:j2e/`,V*P+J-!=57?6E5K7T;ZA`IcNdSc[`aZeTgOgJfDc?a=Y9R9M;J=EDDJEPITMURUURXOYJVGSHRMPNMNKLKILENBR@U@[A_E`K_Q^TZYU\\Q]K]H\\BY>T=Q<K<F?>B:I5Q2Z2^3f7k>mBoKmVg`_gZiNkCi9d2[0V.P.H0=277191<2"},
    {0x94BE,L"Shield","nXn8m4j2^0W,R(N'K(E,>022/6.R/X0^2c9k=nGsMuPu[qckggl^!h8gWd_bc[iNoEk>f;c6[5R58;8A6F3N.V3\\6b8"},
    {0x94BF,L"Shield Alert","KOMQOQRNR@Q=N<L=K@!n8m5k2^0W,R(O'K(E,>03213/5.8/X0^5g=nGsNvQuZqckjbnX!f[d__fWkNoAi;c8_5W58;8A6F3N.V3\\6b8h8hR!Q_R]QZNYLZK]L_N`"},
    {0x94C0,L"Shield Ban","iel]nRn8n6l3j2^0W,R(N'K(E,>03204.9/X2b9kBqLuOvVs_nck!:8C4N.V3\\6b8h8hRgWe]!bc[iNoEk>f8_5W5<"},
    {0x94C1,L"Shield Check","IXMX[I\\G[EYDWEKQEKAL@O!n9m5k2^0W,R(O'K(E,>03213/5.8/X0^5g=nGsNvQuZqckjbnX!gWf[bc[iSmNoAi;c8_5W58;8A6F3N.V3\\6b8h8"},
    {0x94C2,L"Shield Ellipsis","BQCNBL@K=L<N=Q@R!QQRNQLNKLLKNLQNR!_Q`N_L]KZLYNZQ]R!n8m5k2^0W,R(O'K(E,>03213/5.8/X0^5g=nGsNvQuZqckjbnX!f[d__fWkNoAi;c8_5W58;8A6F3N.V3\\6b8h8hR"},
    {0x94C3,L"Shield Half","N'K(E,>03204.8.R0]2b6g9kBqNvVs_nggjbnXn9m5k2^0W,R(!KnAi;c6[5R58@6K0!R0\\6h9hRf[d__fWkRn"},
    {0x94C4,L"Shield Minus","ZQ\\O\\MYKCKAL@NAQCR!n9m5k2^0W,R(O'K(E,>03213/5.8/X0^5g=nGsNvQuZqckjbnX!gWf[bc[iSmNoAi;c8_5W58;8A6F3N.V3\\6b8h8"},
    {0x94C5,L"Shield Off","E3N.V3\\6b8h8gWjZmYnWnSn9m4j2^0W,R(O'K(B.A1B3!rvusup-(*'(('+04.9/X0^6g9kBqNvSt\\peipu!`eXjNoAi;c6[5W59"},
    {0x94C6,L"Shield Plus","ZQ\\O[LYKRKQBN@KBKKBK@NBQKRKZN\\QZRR!n8m5k2^0W,R(O'K(E,>03213/5.8/X0^5g=nGsNvQuZqckjbnX!f[d__fWkNoAi;c8_5W58;8A6F3N.V3\\6b8h8hR"},
    {0x94C7,L"Shield Question","HCL@O@SBUFUHTKKPKSLUOUVQZM[K\\G[AX=S:L9F;B@AEBFEG!n8m5k2^0W,R(O'K(E,>03213/5.8/X0^5g=nGsNvQuZqckjbnX!f[d__fWkNoAi;c8_5W58;8A6F3N.V3\\6b8h8hR!QcR`Q^N]L^K`LcNd"},
    {0x94C8,L"Shield X","BVCZFZNSVZZZZVSNZFZCVBNIFBCCBFIN!n8m5k2^0W,R(O'K(E,>03213/5.8/X0^5g=nGsNvQuZqckjbnX!f[d__fWkNoAi;c8_5W58;8A6F3N.V3\\6b8h8hR"},
    {0x94C9,L"Ship","Q)O'L(K*K2:264372<2P+S*V+]-c2o/n+k)l'n'p,t1u7u;sBoEnJoQtXv^tgolosruptlnhq`rUqSkPk<i7g4b2R2!8<9:<8b9d<dMND8M!LXOXQWRLkXjaghci[nTnLiEh?i9m3a1XKLKU"},
    {0x94CA,L"Ship Wheel","Q)O'M'K)K.C0:56233265:0C.K)K'N)Q.R0Z5b2f3j6j:gClKnKsNvQsRnZlbgfjjjjfgblZnRsQvNsKnKlCg:j6j3f2b5Z0R.!R5W6^:TCRB!b?fEgKZKYH!gRfWb^YTZR!^bWfRgRZTY!KgEf?bHYKZ!:^6W5RBRCT!5K6E:?CHBK!?:E6K5KBHC!IKMIQITMSQOTKSIO"},
    {0x94CB,L"Shirt","q.^'['Z)X0U3P5L5I4F1D.C)@'/,*0(3(7+F.J5J5m7p9s<u?v]vbtergngkgJmJqGrEt8t4s1!=/?3C8H;K<R<W9\\5_/k3n5n7lDdDaF`k`m_n@o>n<m<F9D1D.6/413"},
    {0x94CC,L"Shopping Bag","r7e'9'6(+7*9*k+o-r1u5vhvkunsqork!45:.b.h5!k<kkjngo5o2m1k1<!XMUORQLRIQFNDKBD>D=F=M@REVKXRXWVZT]P_M`G_E]DZD"},
    {0x94CD,L"Shopping Basket","G1D.@03G*G'I(M-N3i7m;n`nemhkjgpNuMuIrGiG\\0Y.V1V3bG;GF3!@NAW6W4N!UNTWHWGN!iNgW[W\\N!S^RhJhI^!e^cfagYhZ^!Ch:g9e7^B^"},
    {0x94CE,L"Shovel","_BfElDrAu?v<u:c(`'^([+X1X8Z>ER?L;K(^'`'r(u*v<v?uQaQ^JW!\\<[=[=!\\<\\;\\<!];^;];!^;_;^;!`;`;_;!a=b=a<!`;_8^5_2`/m<k>g>c=!b>b>b=!`A`A`A!a@a@a@!b?b?a?!b>b>b>!<SI`;o.o.b"},
    {0x94CF,L"Shower Head","1.//.1/46;4?2F3M6S3W2Y3[5\\7[[7\\5[3Y2W3S6M3F2?4;64/!9K9F:A?;F9K9O;;O!]J_I`G_E]DZEYGZI!kNmMnKmHkGiHhKiM!QUSUUSUQSOQOOQOS!_YaYcWcTaR_R]T]W!F`H`J^J[HZFZD[D^!UdXcY`X^U]S^R`Sc!KnMmNkMiKhHiGkHm"},
    {0x94D0,L"Shrink","-+*.+0;@1@/B0F2GCGFFGCG2F0C/@1@;0+!/X/Z1\\;\\+l*o+q.r0q@a@lBmFmGjGYFWCV2V!r-o*l+\\;\\1Y/W0V2VCWFYGjGmFmBl@a@q0!mZmXjVYVWWVYVjWmZm\\l\\alqorqqroqla\\j\\"},
    {0x94D1,L"Shrub","dAb9`5\\/V,R+K+F,A/<59>2E.O.S/Z0^3d9i?mCnKnKsNvQsRn\\meijcl`nYnUmNlJhE!]C^EdKgRgZe_acZgRhR^XXXTWRTRPVIOGNEODRETKZKhBf=d9`5Y5S6M:F?A@;E5I2N1V3Y6\\;"},
    {0x94D2,L"Shuffle","aFaIeJu;v9u6f(d'a)a+j5[5V7R9O;8]3`)a'c'e)g/g5f8e>`V>\\<j<!4<7>=D@CAAA?>;7635*5'7':)<!Y`U]QXOWMXL[N_QbUe[gjgaqasdvfuufvduafSdRaTaWj`"},
    {0x94D3,L"Sigma","=5`5`<a?e?g<g2d0b.:.705266FLGNFQ6f5i6l8n:n`ndmgig`f^d]a_`h=hLTNOMI"},
    {0x94D4,L"Signal","pmsnvkv1u/r.p/o1ok!c=_=]@]k^m`ncmdkd@!QLMKKNKkLmNnQmRkRN!=Z:Z9]9k:m<n?m@k@]!-l-j,h)h'j'l)n,n"},
    {0x94D5,L"Signal High","c=_=]@]k^m`ncmdkd@!QLMKKNKkLmNnQmRkRN!?Z;Z9]9k:m<n?m@k@]!-m.k-i*h(i'k(m*n"},
    {0x94D6,L"Signal Low","?[=Z;Z9]9k:m<n?m@k!,n-l-j,h)h'j'l)n"},
    {0x94D7,L"Signal Medium","QMOKMKKNKkLmNnQmRk!?Z;Z9]9k:m<n?m@k@]!-m.k-i*h(i'k(m*n"},
    {0x94D8,L"Signal Zero","*n-m.k-i*h(i'k(m"},
    {0x94D9,L"Signature","BL5K1L.O+S*W+\\/`5c8c<bB]FTOWR[S`Wcbceag^ncpcraq^iWgVdVbWaY`]Y]XXSROPHMM4P/S.U.W/Y2X6T:U>X?Z>];_8`3_.]+X(U'P'M)I,G3!@R<Y:\\6]5\\2Y2U5R!prrprmok.k+l*o+q.r"},
    {0x94DA,L"Signpost","R.O+L+K.K58547)A'E(J4T8UKUKoLqNrQqRoRUdUhTtJvFtAh6e5R5!d<g=oEgMdN8N6N.E6=8<"},
    {0x94DB,L"Signpost Big","12/3(:'<(?0FDGDo@o=p<r=u@v]v_u`r_p]oYoYGlFu=u:l2Y2X.V+S(P'K'G*D-D2!38D8D@3@/<!j@Y@Y8j8m<!K0L.N.Q.R1RoJo"},
    {0x94DC,L"Siren","M1Q0R.Q)N'L(K*K/!a6c8e8i4i2g0d0a4!9::9:5622215276:!1O0L.K)K'N(Q*R/Q!uOuMrKmKkNlQoRsQ!dNbG`C\\>V:R9K9F:A><C9J9a5c2h2o3s5u9vdvhtkpkihdda!BGGBL@Q@XC[G]L]`R`RNQLNKLLKNK`@`@N!9j:h<gagdjdo9o"},
    {0x94DD,L"Skip Back","845233252g3j5k7j8g!k1i.e/AL@NAQenhnjmkk!INd8dd"},
    {0x94DE,L"Skip Forward","2k4n7n[Q\\O[L7/5.3/21!TN8d88!difjijkgk5j3g2e3d5"},
    {0x94DF,L"Skull","=P@TBUEUIRJOJMGHDGBG>J=M!CNCNDN!RPUTXU[U_R`O`M]HZGWGSJRM!YNYNYN!6`5e6i9l<n>rAuYv^t_q`ndlfhgdf`lWnOnGl?j:e4b1[-V,N*J+B->/84470>/C.K/T2[!CoBi>g<e<c=^8X6Q5K6D:;A5K1U2^6d>gHgQdX_^`c`e^gZiYo!RbS`PZNYLZI`JbLdPd"},
    {0x94E0,L"Slack","H8J5J.H*F(C'@'<):+9.91;5@8!A1@0@/A.C.D/D2!U'Q*O.NBOEQHTJWJ]H_D`/_+])Y'!X.Y0YAYCWDUBU0V.!dHgJnJrHtFuCu@t<q:n9k9g;d@!kAl@n@oAoCmDkD!.=)?'D(I,M0NCNGLJIJEJBG?E=B<!.D0CACCDDEBG0G.F!ZOTQRVS[W_[`n`r^u[vWuTsQpOmN!YV[UmUnVoWmY[YYX!8T5R.R*T(W'Z'])`+b.c1c5b8]!1\\0]/].[.Z/Y2Y!CR?T=Y<m=p?sBuEvKtMpN[MWKTGR!FYG[GmGnEoCmC[DY!RfRoUtYu\\u_tbrcoclbi`f\\dUd!\\k]l]n[oZoYmYk"},
    {0x94E1,L"Slash","(p'r(u*v-uu-v*u(r'p("},
    {0x94E2,L"Slice","c.(i'k(m*nKnMmNkNbr=u9u5u1q,m+i+f,!GbGh2h@Z!h2k1n2o5n8K[EU"},
    {0x94E3,L"Sliders Horizontal","+0+4.5G5I4J1I/G...!T<W<X:Y5o5r3r0o.Y.X)W'T'R*R9!+M+O-Q<R<U=XAXCWCGAD?D=F<K.K!KMKONRoRqQrNqLoKNK!+j+m.nNnQmRkQiNh.h!]v`s`npnrlrjoh`h`c^a[aYdYrZu"},
    {0x94E4,L"Sliders Vertical","O+M+K-K<G<E=DAFCUCXAX?W=R<R.!3+/+...G/I1J4I5G5.!l+i+h.hNiQkRmQnNn.!<W;S9R*R'T'W)X.Y.o0r3r5o5Y:X!u^u[rYdYa[a^c`h`hojrlrnpn`s`!OKMKKNKoLqNrQqRoRN"},
    {0x94E5,L"Smartphone",";'7(4*202k3p7t<v`vetiqkkk1i,f(b'!`.c/d2dmbn`o:n9m8k9/:.<.!PgQeQcPaMaKcKeMg"},
    {0x94E6,L"Smartphone Charging",";'7(4*202k3p7t<v`vetiqkkk1i,f(b'!`.c/d2dmbn`o:n9m8k9/:.<.!DNDOFQORI\\J_N_YOYMWKMKT@R=P=N>"},
    {0x94E7,L"Smartphone Nfc","`H`U[c\\e^f`fd`fVgQfGeAa8^6\\7[:!,5)8';'c*f-gBgFdG`F:D7A5!@<@`.`.<!RJRRN[O^R_T^VZYPXIVCT>R>O?NA!nEoQnWm]gjhmjnmmqfuYvQuDs=n0j.h0g2m?"},
    {0x94E8,L"Smile","FFGCFAC@AA@CAFCG![F\\C[AY@WAVCWFYG!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N!>YC\\G_K`Q`W^\\[_W`U_S\\RTXNYHXAR?R<U"},
    {0x94E9,L"Smile Plus","u7u4s2k2j)g'd)d2[2Y5[8d8dAgCjAk8r8!GEGBE@B@@B@EBFEF![F\\C[AY@WAVCWFYG!l[hbbhZmQoMoDm=j6d1].T.L/C3;95@0I.R.T-U)S'H'=*5013+<(F'L(V)[.d1h5l=rHuRu\\sfnmfr]uTvNuIsHqHoIoS!>YC\\G_K`Q`W^\\[_W`U_S\\RTXNYHXAR?R<U"},
    {0x94EA,L"Snail","u/u,q+o,l2j2f+b+`.d5a9`>\\9W6R4L2G2<47629+A)F'L'R'X+b/g3k)l'o(q*r[qapjjqbuXv<u8r5!\\jcbgXg<i9l8n:o<nVm[ibbh!/I1E7>>:G8P:T<ZA_I`R_[ZbThLkBkHiMgSbU_WZYRXNVITFPCMAG@AA<D9G6L5S8X<\\@\\D\\HYJUJQGNEOCTBU?V<T<R=N?KAHGGKGOKRPQXN^IbFc@d=d7b2^0[.U.R"},
    {0x94EB,L"Snowflake","A.=/=3KAKKAK4=1</=.A8K*K(L'N(Q*R8R.[/_1`4_ARKRK[=i<k?nAnKeKrLuNvQuRrRe[n^n`k_iR[RR[Ri_k`n^n[eRrRuQvNuLrKeKnAn?k<i=[KRKRA_4`0^.[.R8Q)O'M'K*K8"},
    {0x94EC,L"Sofa","n7m4k1e.8.5/21/4.6.A)D'G'K'_*d.g.k/m1n4m5k5ghghkimknmmnkngscu`v]uHsDnA!596685K5KN<N<I;F8B5A!R5d5f5g7hAdBbFaI`NRN!.J0G2G4H5J6R7T9UbUeTgRgJhHjGlGoJo^m`k`0`.]"},
    {0x94ED,L"Soup","8193685<8A;C>A>><:?5?1>-:*7+6.70!\\1]3Y8Y<\\A_CbAb?`:c5c1b-^*[+Z.[0!J1K3H8G<JAMCPAP?N:Q5Q1P-L*I+H.I0!u7s6p6gK.K+L*N+T-[3e:l9o:q<r`rcqdobljem`pZrNqLnKu:!@g;d5]3X1RkRiXg]da]gSkNkIk"},
    {0x94EE,L"Space",".d.`-^*](^'`'f*i-kokrjthuev`u^r]o_nd"},
    {0x94EF,L"Spade","3A*L(Q'W'\\*c,f3k:n>nEnKkKsNvQsRkZncngmmiscu\\vWuQrLlCO'L(!N/gHkMoUn]idag]hXgN`LaGeCg>h8g1b/].W/Q4I"},
    {0x94F0,L"Sparkle","D\\JsLuOuRtSrZZ\\YrStQuOuLsJ\\DZBS*Q(O'L'J*DABC*I(K'M'Q*SAY!2NCJHGJCN2SCUHZJjNZRUUSYNjJZHUCS"},
    {0x94F1,L"Sparkles","i?k@m?n<n8s8v5s2n2n-k*h-h2c2`5c8h8h<!IrKtNvPuRsY\\ZZrSuQvNuLrI\\DZBS*Q(N'L(I*DABC*I(K'N(Q*SAYCZ!CJGHIEN2SCUHZJjNZRUUSYNjJZHUCS2N!0j4j5g7f8d7a5`4^1]/^.`+a*d+f.g.i"},
    {0x94F2,L"Speaker","Q;R9Q6N5L6K9L;N<!6'4(1*.0.k0q4t8vdvitmpnkn1m,i(d'!d.g/h2hkgmdo9o6n5k526/9.!=Y?_EeKgRgWe]_`X`R]LWFQDKDEF?L=S!DRFNJKNJRKUMYRYUYYU^R`N`J`G^DYCU!QXRUQSNRLSKULXNY"},
    {0x94F3,L"Speech","F`M`P^S[TXUAS9O2J-F+>*6+2--2*5'<'G+R+W'l)n-m1Z2S.D/;3482>1C2H4M;NANVMXKYBY@[?kAnDnFl!s]uStHp?l:i:g;g>mFnJoRmZgbgeiflfpa!dYgSgLeHcE_D]G`MaQ`T]X]Z`\\c["},
    {0x94F4,L"Spell Check","a^c`e`g^g[Q0O.M.K06[5^8`;_BR[R!WKEKN9!dvfuufvduar`padm^hZiYkZmau"},
    {0x94F5,L"Spell Check 2","a^c`e`g^g[Q0O.M.K06[5^8`;_BR[R!WKEKN9!5q:n?qCrJnOqSrVq[n`qerjomnoklhhhck^hZhWiSkMhJhFiBk=h8h0l.n/q2r"},
    {0x94F6,L"Spline","^9`=c?h@k?n=q9r5q1o.l,i+e+`-]2X2P5H8B=<B8I4P2X2].`+c+j,l.o2q7r;p>l?i?e=`9]9Y;R>LBGGBL>R;Y9!d4e2h1k3k6i8g9d7!1f4d6d9f9i6k4k1i"},
    {0x94F7,L"Split","++*.*@+B/C1A16HLJPKTKrMuOuRrRTPNLH61A1C/C-@*.*!lAoCrAr.q+o*]*Z+Z/[1g1WAVCWFYG[Fk6"},
    {0x94F8,L"Spray Can","1/1-/+-++-+/-1/1!?6?4>2;29496;8>8!1=1;/9-9+;+=-?/?!N<M:K9H:G<H?K@M?!k5j3g2Y2V4VBOHNKOpPsSuluotqqrKqHkB!fGkLUQULZG!\\8d8d@\\@!UcUXkRk^!kdkoUoUj!?E?B>@;@9B9E;F>F!1L1I/H-H+I+L-N/N"},
    {0x94F9,L"Sprout","R8P>NFMIICA?7>1?/@.C1K4O9SAVGVMVN]McJeFh;h9k;n`nclcjahQhSeTaT\\SPSLTJ^HeCi;k4k0j/g.^/X3!UCX<Z9^6d5b;_?ZB!6E?FCHFJIPBP;M8I"},
    {0x94FA,L"Square","5*1+.-,0+3*g+k-n0q5rgrkqnpqlrgr5q2p.l,h*!51g1j3k5kgjjgk5k2j1g1532"},
    {0x94FB,L"Square Activity","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!XKVMSTN<M:J9G;AK;K9N;QEQGOJHOaPcRdUa[RaQcOcMaK"},
    {0x94FC,L"Square Arrow Down","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!N`Q__Q`N_L[KRUR@Q=N<L=K@KUAK=L<N=QL_"},
    {0x94FD,L"Square Arrow Down Left","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!=_@`]`__`[^ZHY_B`@_=]<Z=CUC?A===<@<]"},
    {0x94FE,L"Square Arrow Down Right","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!__`]`@_=[=Z?YUB=@<==<@=BUY?Z=[=_@`]`"},
    {0x94FF,L"Square Arrow Left","L_O`Q^Q[HR]R_Q`N_L]KHKQAQ=N<L==L<N=Q!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351"},
    {0x9500,L"Square Arrow Out Down Left","hrkqnoqlrir5q2p.l,g*5*2+.-,0*5*K+M.N1L1441g1j3k5kihkQlNoOqRr!RNOKLL1g1X/V+W*Y*o+q.rCrFqGoEl6kQQ"},
    {0x9501,L"Square Arrow Out Down Right","r5q1o.l,i+5*2+.-,0*5*g+k-n0q5rKrMqNoLl4k1i153251i1k4lLoNqMrK!NKKMLQgkXlVoWqYrorqqrorYqWoVlXkgQL"},
    {0x9502,L"Square Arrow Out Up Left","C1F/F-E+.*++*.+E.G1E16LQOQQOQL61!i1k3k5kgjjgk4k1h1Q.N+O*R*g+k.o1q5rgrkqonqkrgr5q0m,h*R*O+N.O0R1"},
    {0x9503,L"Square Arrow Out Up Right","kClFoGrEr.q+o*X+V.X1g1LLKOMQQQk6!kiikgk5k3j1g1441L1N.M+K*5*1+-.+1*5*g+k.o1q5rgrlqpmrhrRqOoNlOkR"},
    {0x9504,L"Square Arrow Right","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!`O_LQ=N<K?KAUK@K=L<N=Q@RURK[K^N`Q_"},
    {0x9505,L"Square Arrow Up","=L<N=QAQKHK]L_N`Q_R]RH[Q_Q`N_LQ=N<L=!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351"},
    {0x9506,L"Square Arrow Up Left","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!^C`A`?]<@<==<@<]=_A`C^CHZ_]`__`]_ZHC"},
    {0x9507,L"Square Arrow Up Right","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!Z^[`^``]`@_=]<@<===A?CUC=Z<]=_@`B_YH"},
    {0x9508,L"Square Asterisk","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!L_O`Q^RTZY]X^V\\RUN]I^EZDRHQ?N<K?KHBD@D>G@JGN?S?WBYKTK]"},
    {0x9509,L"Square Bottom Dashed Scissors","6C8F;I@JDIINDS@R;S8V6Y5_8d<gBgFeIbJ]IXf;g7d5a6NIIDJ@I:E7B5<6895>!<>?<B<D?CB@D>C<@!<[?YBYD\\C_@`>`<]!/n.k.2./2.k.n/o2oknmiohriukvousruovkv1u-r*o(k'1'-(**(-'1'm(q,t0u4u5r4p!eggefa[VXUVVUXV[af!=q=u@vHuJrIpGo?o!RqRsUv^u`r_p]oTo"},
    {0x950A,L"Square Chart Gantt","_B`?]<C<A=@@ABCC]C!XQXMUK@K=L<N=Q@RUR!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!__`[]YKYHZG]H_K`]`"},
    {0x950B,L"Square Check","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!IXMX[I\\G[EYDWEKQEKAL@O"},
    {0x950C,L"Square Check Big","MXQXu4v1u/r.p/NQEHAH@KAM!khjjgk5k3j1g152351b1d0e.d+b*5*1+-.+1*5*g+k.o1q5rgrmpqlrgrIqFoElFkI"},
    {0x950D,L"Square Chevron Down","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!BE@D=E=HLXNYQX_I`G_E[DNQ"},
    {0x950E,L"Square Chevron Left","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!XBY@X=T=ELDNEQS_U`X_X[LN"},
    {0x950F,L"Square Chevron Right","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!EZD^F`H`XQYNXLI=G<D?DAQN"},
    {0x9510,L"Square Chevron Up","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!ZX]Y_X`TQENDLE=S<U=XAXNL"},
    {0x9511,L"Square Code","=M=PDYG[IZJVDNJFICGBDC!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!RVSZWZ`O_LXCVBSCRFXN"},
    {0x9512,L"Square Dashed Bottom","4k2i1g152351g1j3k5kgjjfldoeqhrkqonqkrhr5q1n-k+h*5*1+-.+1*5+i,l.p2q6r8p8n7l!IqJoHlBl@m@pBrGr![q\\oZlTlRmRpTrYr"},
    {0x9513,L"Square Dashed Bottom Code","3k2i1g152351g1j3k5kgjjfldoeqhrkqonqkrhr5q1n-k+h*5*1+-.+1*5+i,l.p2q6r8p8n7l!=ODYG[IZJVDNJFICGBDC=L!RVSZWZ`O_LXCVBSCRFXN!JpIlGkBl@oAqCrHr!\\p[lYkTlRoSqUrZr"},
    {0x9514,L"Square Dashed Kanban","J/I+G*B+@.A0C1H1!0,-.+3+6.81732718/8,6+!NNQMRKR<Q:N9L:K<KKLM!.J0I1G1B.@+A*C+H!@YBXCUC<B:@9=:<<<U=X!.\\0[1Y1T.R+S*U+Z!2j0e.d+e+j-n2q5r7q8o8l!JoIlGkBl@oAqCrHr!\\.[+Y*T+R.S0U1Z1!j3l8o8q7r3o.k+h*e+d.e0!oJqIrGrBo@lAkClH!]`__`]`<_:]9Z:Y<Y]Z_!o\\q[rYrToRlSkUlZ!jjeldoeqjrnoqkrhqeodle!\\o[lYkTlRoSqUrZr"},
    {0x9515,L"Square Dashed Mouse Pointer","J/I+G*B+@.A0C1H1!\\/[+Y*T+R.S0U1Z1!j2l8o8q7r3o.k+h*e+d.e0!0,-.+3+6.81732718/8,6+!.J0I1G1B.@+A*C+H!mNqMrKrBo@lAkClL!-\\0[1Y1T.R+S*U+Z!Xs\\u`tareesau_u\\tYrXRKOKLMKQ!c__b\\lSSl\\!2j0e.d+e+j-n2q5r7q8o8l!NoMlKkBl@oAqCrLr"},
    {0x9516,L"Square Divide","Q=N<L=K@LBNCQBR@!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!_Q`M]K@K=L<N=Q@R]R!QZNYLZK]L_N`Q_R]"},
    {0x9517,L"Square Dot","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!GOJTMUOUTRUPUMRIPGMGIJGM!NNNNNN"},
    {0x9518,L"Square Equal","aJcHcF`D<D:E9G:I<J!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!cXcT`R<R:S9U:X<Y`Y"},
    {0x9519,L"Square Function","YN[MZIXHQHQESA[?\\;Y9S9O;M=KBJHBH@J@MBNJOIZH\\A^@`AcDdFcJbM`P[QO!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351"},
    {0x951A,L"Square Kanban","LMONRKR<Q:N9L:K<KK!=XAXCUC<B:@9=:<<<U!Z_^``]`<_:]9Z:Y<Y]!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351"},
    {0x951B,L"Square Library",":c=c@`@<?:<9::9<9`!HcLcN`N<M:K9H:G<G`!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!^cbcc`\\<[9X9V:V=]a"},
    {0x951C,L"Square M","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!LQOQYHZ^[`__`]`@_=]<Z=NIB=@<==<@<]=_A`C^CH"},
    {0x951D,L"Square Menu","cBc?`<<<:=9@:B<C`C!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!cQcM`K<K:L9N:Q<R`R!c_c[`Y<Y:Z9]:_<```"},
    {0x951E,L"Square Minus","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!^Q`O`M]K@K=L<N=Q@R"},
    {0x951F,L"Square Mouse Pointer","r5q1o.l,i+5*2+.-,0*5*g+k-n0q5rKrMqNoLl4k1i153251i1k4lLoNqMrK!KQYt[u^u`tareesau_u\\tYrXRKOKLM!l\\c_aa_c\\lSS"},
    {0x9520,L"Square Parking","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!@`BcEcFaGURUVT[R^N`I`D^@Y;R9C9A:@<!G@R@VAXCYFXKVMSNGN"},
    {0x9521,L"Square Parking Off","qlrgr5q1n-k+g*5*0,+'(('*(-pusuusuq!YS^N`I_B[<W:R9C9A:@;61g1j2k5kg!G@R@VAXCYFXKVMSNGB!+j,l.o3rZr\\q]o\\lZk5k3j1g1B0@.?+@*B!EUBU@X@aCdFcG`GX"},
    {0x9522,L"Square Pen","BK@N=Z=\\>^@`B`P\\s8v3u/t,q)m'h'e)!FQg/j.n/o2m5MUDY!5*1+.-,0+3*g+k-n0q5rgrkqnpqlrgrNqLoKlLkNkgkiik5k2j1g233251N1Q0R.Q+N*"},
    {0x9523,L"Square Percent","FFGCFAC@AA@CAFCG!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!@YB\\F[[F\\C[AY@WAAW![[\\Y[WYVWWVYW[Y\\"},
    {0x9524,L"Square Pi","c?c;`9<9::9<;?D@D`EcHcJ`J@R@S\\T`Xb\\d_c``_^[\\YZY@`@!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351"},
    {0x9525,L"Square Pilcrow","Y@Y`Zc]d_c```@a?c=c:`9C9=<:A9H:K=NCQKRK`McOcR`R@!CJ@G@BD@K@KK!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351"},
    {0x9526,L"Square Play","@]A_B`E_[Q\\O[KD<A=@@!SNGVGF!3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351"},
    {0x9527,L"Square Plus","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!_Q`M^KRKQ?N<K?KK?K<N?QKRK^N`Q^RR]R"},
    {0x9528,L"Square Power","KLMNONRKR<Q:N9L:K<!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351!:G9O;X@^FbPcWb\\^_\\bUdNcH_B]@[AYC]L\\SXYR\\M]H\\DYAU@N@JCDBA>A"},
    {0x9529,L"Square Radical","GaIcLcNaU@a?d<a9R9O:JTGMEK<K9M9O;QAR!3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351"},
    {0x952A,L"Square Scissors","5B7E:I@JDIINDS@R;S8V6Y5_8d<gBgFeIbJ]IXf;g7d5a6NIIDJ@I;F8C6>5986<!<>><A<C>CAAC>C<A!<[?YBYD\\C_@`>`<]!1'-(**(,'0'k(o*r-u1vkvoursuovkv1u-s*o(k'!l.n/o2oknmko2o/n.k.2./2.!eggefa[VXUVVUXV[af"},
    {0x952B,L"Square Sigma","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!`;]9@9>:<<=>JN=^<`>c@d]d_c```Y^VZWYYY]G]QOQLG@Y@ZD]F`D"},
    {0x952C,L"Square Slash","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!\\E[AY@WAAW@YA[C\\F["},
    {0x952D,L"Square Split Horizontal","4d2b1`1<3948A8C5A25222-5+:*`+d/h3k@kCiCfAd!LmOnRkR1Q/N.L/K1Kk!h9k;k<kajbhd[dYg[jgkkjogrbr<q8n4i2]2Z4Z6[8"},
    {0x952E,L"Square Split Vertical","84:2<1a1c3d4dAgCjAk5j2g-b+<*8+4/232@4C6C8A!mQnMkK1K/L.N/Q1RkR!dhbk`k<k:j8h8[5Y2[2g2k5o:r`rdqhnkik]iZfZd["},
    {0x952F,L"Square Square","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!B=>?=B<Y>]@_C`Y`]^_\\`Y`C^?Z=!YCYYCYCC"},
    {0x9530,L"Square Stack","0C.B.@.2./2.@.C/E4G5J4J1J-G*A'1'-(**'0'B(E+H.J2J4I5F3D!EYDWCUCGDEGCVCYEZJ]J_I`G_C\\?W=G<C=?@=E=X>[@^D_H`J^J\\IZ!ZRVUSXRZRkTqWt[ukvqttqumv\\tWqTmR!lYnZo\\oknmko]oZnYkY]ZZ]Y"},
    {0x9531,L"Square Terminal","FEFA?:<9::9=?C9I:M=N!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351![T\\QYNKNHOGRHTKUYU"},
    {0x9532,L"Square User","@IBNERKUPUUSYP\\J\\E[@W<Q9L9G;C>@D!GFHCJAP@RAUCVHUKRMMNJMHK!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjhkdkcfbb`_\\]C]>^;a9e9k4k3j1g152351!@h@eCdZd]f]k@k"},
    {0x9533,L"Square User Round","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!=M?SCX>[;_7f6k4k2i1g152351i2k3k5kiikgkefa_^[YX\\V_Q`J^B\\?W;T:N9K9E;@?>D=H!CIEEIAL@P@TAXEYIYMXPTTPULUITEPCM!=h@cE_K]N\\U^Za^e`k<k"},
    {0x9534,L"Square X","3+0,-.+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!g1j3k5kgjjgk5k3j1g152351!@YA[E\\NSX\\[[\\XSN\\E[AX@NIE@AA@EINAW"},
    {0x9535,L"Squircle","N*?,9-4004-9+F+V,^.d0i4m9oFrVr^qdoilmhocrVrFq?o9m4h0c-^,!N1\\2a4d5g8i<kGkVj\\gddgaiVkGk@j8g5d4a1V1G2@5885<4@2"},
    {0x9536,L"Squirrel","agedmcqbt_u[uOsIoDg@g1f/d.a/`1`6[8V;T>RDLEMAN7K0G+A(:'3(.,*0(3';(?+D/F3G.N+Y+d-k0n5s<ueugsfpdo_o!@o;n6k3h1c2Z3U7M=C?<?8=7:88=5@1@.=.8/44/8.=.C1F6G:FD;U9`;c=c?bAYERJMNLXIZA]?`=`=`CaFhGkImLoPoZl]c^]bY_U]Q]O_ObVeXgYkXo!fTgRfOdNaO`RaTdU"},
    {0x9537,L"Stamp","YA\\:\\5\\0Y,U)P'J'E*A/@5A:DADN8O4P1S/V.[.a0e2g5ggglencn`nYmUjQfOYN!JBJ=G8G2J.N.Q.U1V5U8R@RNJN!gXhZg`5`5Y7V9UcUeV!jujqgo5o3p2r3u5vgv"},
    {0x9538,L"Star Half","<i?U1GDDFCQ,Q)P'M'K)A>*A'C(G9W5n6q9rPfQdQbO`M`"},
    {0x9539,L"Star Off","uFuCsA\\>P(N'K)F3F7I8K7N2WCkGbPcSeThS!rvusup-(*'(('*(-:?*A(B'E(G9W5n6q:rNgdrgpglpu!`hN`<h?U1G@E_d"},
    {0x953A,L"Step Back","Y1W.S//L.N/QSnVnXmYk!7NR8Rd!g0d.a/`1`kamdnfmgk"},
    {0x953B,L"Step Forward","6l7n:n<k<1;/9.6/51!DkFnInmQnOmLI/G.E/D1!fNJdJ8"},
    {0x953C,L"Stethoscope","3455838*6'4'2)2*.++-(/'3'H)L-T3Y=\\>bBiFlLpQrZr^pflkfmanYnQrOuJuEs@o=k<f>c@aEaIcNhQhYf_ce_iYkRkLiGeD_C\\I[PWSSWLYCY5W0S,N*N)L'I'H)G1H4L4N3N1P2R4RGQJNOISCU@V9T4Q0M.G.4/21121!hEjCmDoFnIlKiJgH"},
    {0x953D,L"Sticker","[*3+/,,/*5*h,l/p5rhrlqpmrgr@]+!R>TCYFkGkiikgk3k2i1g233251R1!\\@Z?Y=Y1h@!BTCRBO@N=O<R=T@U!`S`Q^O[OZQZS[U^U!E_KcPcVaX_Y\\VYTZQ\\N]L\\IZFYD\\"},
    {0x953E,L"Sticky Note","^+3+/,,/*5*h,l/p5rhrlqpmrgr?!V<WB\\F`GkGkgjjgk5k3j1g152351V1!j@^@]>\\2"},
    {0x953F,L"Store","u;e*`'>'9)(:'<'J*O.Q.k/n0r4t9vdvgujsmpnmnQsNuI!o@oHlKdH\\KUHNKGH@K8H1K/J.H.@!=.?.^.j929!9O@RDQGOJQORRQUOYQ]RaQdOhQgmdo\\o\\bZ]W[TYKYE[A_@d@o7n5m5k5Q!GcHaJ`R`TaVcVoGo"},
    {0x9540,L"Stretch Horizontal","1.-/*1(4'7'@(D*H.J1JmJrHuCv@u5s2n/k.!k5n6o9oAlD2D/C.@.8.615!1R-S*U(X'['d(h*l.n1nmnrlugvduYsVnSkR!kYnZo]oelh2h/g.d.\\/Z1Y"},
    {0x9541,L"Stretch Vertical","7'4(1*.0.m0r5u8vAuGsIpJmJ0H+D(@'!@.C/D2DlBn@o8o6m5k517.!['V*S,R0RmTrYu\\veuksmpnmn0l+h(d'!d.g/h2hlfndo\\oZmYkY1[."},
    {0x9542,L"Strikethrough","C.<075685=6A8C:C<A<:>7@5C5]5_4`1_/].!mQnMkK1K/L.N/Q1RWR]T`Y`]``^d[fUh7h5k6m9nVn^lchg`gYcRkR"},
    {0x9543,L"Subscript","MUQTQQECQ7R5Q3N2L3@?4312/3.5/7;C/O.R/T1U4T@H!`dk]mZnWnTmPiMfKbK^L\\NZQZT[V^VaRcRfShUfX^][_ZcYiZj]kkkninfld"},
    {0x9544,L"Sun Dim","Q3Q0P.M.K0K3M4P4!=;=9;797797;9=;=!f;f9d7a7_9_;a=d=!5O5M3K0K.M.O0Q3Q!=T@YE^N`T_Y\\^W`N_H\\CW?N<H=C@?E<N!EIIELCPCTEXIYLYPXTTXPYLYIXETCPCL!nOnMlKjKhMhOjQlQ!=d=a;_9_7a7d9f;f!fce`c_``_c`ecfee!RkQiNhLiKkLmNnQm"},
    {0x9545,L"Sun Medium","M4Q4R1Q-N*L+K.K3!;==;<79455475:9=!_;a=e<h9g5e4c5_9!4O4L1K-K*N+Q.R3Q!=T@YE^N`T_Y\\^W`N_H\\CW?N<H=C@?E<N!EIIELCPCTEXIYLYPXTTXPYLYIXETCPCL!rOrMoKjKhNiQkRpQ!4f6h:g=d<`:_7`4d!gghegcd_``_c`edh!NrQqRoQjNhLiKkKp"},
    {0x9546,L"Sun Moon","M4Q4R1Q)N'L(K*K3!;==;<7622215278=!`;c=e<k6j2h1e2`8!4O4L1K)K'N(Q*R3Q!H=C@?E<N=T@YE^N`T_Y\\]W`R`M]KVNRLPKOGODQAQ>N<!HHJMNRRTWTUWRYNYJYFUCPCLEIHE!uOuMrKjKhNiQkRsQ!2i3k7j=d<`:_7`2f!jjkhjed```_c`efk!NvQuRrQjNhLiKkKs"},
    {0x9547,L"Sun Snow","H+F+D.D3G5I4J1J-!/4-7.:1=5<6:5714!1O0L.K)K'N(Q*R/Q!@B<E:I9N:S<W@ZD\\H\\J[JWBT@Q@N@LBIJFJBG@!5`3_0`-d.g0h2g6d!HhFhDkDpGrIqJoJj!c0a._.Y4Y.X+U*R-RoTrWrXpYh_nandkciY_YRbRl[o\\rZrXlRsQuOuMsKlKrErBo@lAbKYKY>c4"},
    {0x9548,L"Sunrise","]<`:_6Q(N'L(=6<9=;A<K2KGLINJQIRGR2Z;!;S=Q<M6G2H1J2M9S!_QcSeRkLjHhGeH_N!_]\\XWTQRKREU@Y=^=e@gBfD`F]JYNYRYU[Y`Ze]g`e!4e4a1`)a'd(f*g3g!ueucr`jahdifkgsg!'q(u*vrvuuvrupro*o"},
    {0x9549,L"Sunset","O'M'K*K?A6=6<9=;LINJQI_;`9_6[6R?R*!;S=Q<M6G2H1J2M9S!_QcSeRkLjHhGeH_N!_]\\XWTQRKREU@Y=^=e@gBfD`F]JYNYRYU[Y`Ze]g`e!4e4a1`)a'd(f*g3g!ueucr`jahdifkgsg!'q(u*vrvuuvrupro*o"},
    {0x954A,L"Superscript","aJkDmAn>n:m7i3f2b2^3\\5Z8Z;[=^=a9c8f9h<f?^D[FZJYO[Q]RkRnOnMlK!RKQHMH@T4H1G/H.K/M;Y/e.g/j1k4j@^LjNkQjRgQeEYQM"},
    {0x954B,L"Swatch Book","N8M1K.H,E+3+/,,/*5*`+d-i/l3o9rgrlqpnrjrYqUnQkOgNjKlHlCk?a5]2Y2U2R4!`UhUkWkgjjgkJk!U:Y8\\9dAeEdHN^NA!GdEgBj<k7j4g2d1`152341D1G4G`!?c@`?^<]:^9`:c<d"},
    {0x954C,L"Swiss Franc","aHdEaBJBJ1e1g/f+d*G*E+D.DY7Z5]7`D`DoEqHrJpJ`Y`[_\\][ZYYJYJI"},
    {0x954D,L"Switch Camera","6?6B:CF7G5F3;(9'6(6+;212-2)6':'`(e,i0kLjNgLd2d/d.b.`.:18;8!@QBVGZL\\Q\\VZZV\\P\\KZGVBP@K@GBBG@L!GLIILGQGSIULUQSTQULUISGQ!m9n:o<nbldadf_g]fZcZWeVgWjaudvgsgqaknjsgudv`u9r4m2R2O3N5O7R8"},
    {0x954E,L"Swords","`C_FaHcHq;r9r.q+o*c+U8T<V=X=e1k1k7!:+.*++*.*9+;RbOfOjSj]afkdmeqgrjqqjrfodkfa]jSjOfObR!]WW]171171!EgGdFa7S5R3S2W9^1f/d+e*g+j3q5r7q8o6k>cBg"},
    {0x954F,L"Syringe","r<u:u7e'a(`*a-f1`7W.S/R3T5/[.a0g'q(u+u5l;n?nClgHjJmInFe<k6p;!cCRTHKY:!>g<h9g5b5_COMY"},
    {0x9550,L"Table","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!R@R1g1i2k3k@!K@1@233251K1!KGKV1V1G!Kk3k1h1\\K\\!R\\k\\kiikgkRk!RGkGkVRV"},
    {0x9551,L"Table 2","3+.-,0+3*g+k-n1q5rhrkqnoqkrgr5q1o.k+h*!@G@k4k2i1g1G!kGkgjjgkGkGG!142341@1@@1@!g1j2k4k@G@G1"},
    {0x9552,L"Table Cells Merge","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!K@1@233251K1!1GkGkV1V!R@R1g1i2k3k@!khjjhkRkR\\k\\!4k3j1h1\\K\\Kk"},
    {0x9553,L"Table Cells Split","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!k@1@143251g1i2k4!KGKV1V1G!RGkGkVRV!khjjgk4k3j1h1\\k\\"},
    {0x9554,L"Table Columns Split","*@'B(F*G2G2V)V'Y)\\2\\2k)l'm'p*r@rEqImJhJ5I0E,A+)+'.(0*1212@!81@1C3D5D@8@!D\\DgCj@k8k8\\!DGDV8V8G!U`X_Y]XTURSSRUR^!TuWuYrXjUhSiRkRs!U5X4Y1X)U'S(R*R3!UJXIYGX?U<S=R@RH!uFuBs@g@g5h3j1s1u/u-r*i+f,b/a3`gakcnhqrrupumsljkhiggg\\s\\vYsVgVgGrG"},
    {0x9555,L"Table Of Contents","+6+:.<]<_;`9_6]5.5!r:r7p6m6l7l:m<p<!+M+Q.R]R_Q`N_L]K.K!qQrNqLoKlLkNlQoR!+c+f.g]g_f`d_a]`.`!rercpamalclemgpg"},
    {0x9556,L"Table Properties","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!kV\\V\\GkG!kgjjhk\\k\\\\k\\!5k3j1h1\\V\\Vk!1GVGVV1V!152341V1V@1@!g1j2k4k@\\@\\1"},
    {0x9557,L"Table Rows Split","F(C'@)@55535131)/'-'**+3,6/:3<g<k;n:q5r*p'm'l)k3i5g5\\5\\)Y'V)V5G5G*!4H4E1D)D'G(I*J3J!JGIEGD?D<G=I@JHJ!@rBuFuGrGkVkVsYv\\s\\kkklsmupurrr\\qXmThR5R0S,W+[+s-u0u1r1k@k!@d1d2[4Y@Y!GYVYVdGd!\\YgYjZk\\kd\\d!`G_E]DTDRGSIUJ^J!uHuFrDjDhGiIkJsJ"},
    {0x9558,L"Tablet","7'4(1*.0.k0q4t8vdvitmpnkn1m,i(e'!d.g/h2gmfndo7n5m5k5/7.9.!PgQeQcPaMaKcKeMg"},
    {0x9559,L"Tablet Smartphone","90:.<.g.j/k2kljnho]o[r\\u_viunsqprkr1q.p+l(h';'7(4+2.22346583!3=0>-@+E*k,p/t3uKvPtTqUkUGTBP>L=!KCNENGNmMnJo3n2m1k2E3D5C!BfCdBa@`=a<d=f@g"},
    {0x955A,L"Tablets","K-D(<'4(1*,.(5'<(D-K4P<RDPGNLJPCR<P4!0D.?.:05317.<.A.D0!I5K:K?IDFGAJ<K7J5I!KdNkSqXt\\uduksqnthudu]sVnPhLdK]KVNPSLXK\\!TYWU[RcRjUmYn]R]!mhjken^oWkThRdnd"},
    {0x955B,L"Tag","9?;B?CBAC=A:=9:;!S*P(L'0',(**(-'1'L(QJrMuQuWuZrrZuWuSuMrJ!mNoQmVVmSoPn.M.2.//.2.M."},
    {0x955C,L"Tags","5F7I;J?H@E=A:@6B!G4A2-2)4'9'L(Q?gBjFkLjPg^Y`S_N^K!XOYRXVJcGdEd.M.8B9!nOoRnU]f]i_jcjsZuUuPsJ[3Y2W3V5W7"},
    {0x955D,L"Tally 1",".k/m1n4m5k514/1.//.1"},
    {0x955E,L"Tally 2",".l0n3n5k514/1.//.1!@lBnEnGkG1F/C.A/@1"},
    {0x955F,L"Tally 3",".l0n3n5k514/1.//.1!AmEnGkG1F/C.A/@1@k!SmWnYkY1X/U.S/R1Rk"},
    {0x9560,L"Tally 4","/m3n5k514/1.//.1.k!AmEnGkG1F/C.A/@1@k!SmWnYkY1X/U.S/R1Rk!eminkkk1j/g.e/d1dk"},
    {0x9561,L"Tally 5","/m3n4l5a@[@lBnFmGkGWRPRkTnXmYkYLdEdkfnjmkkkAu;u7r5k9j0i.f.d1d=YDX0W.T.R1RHGOG1F/B.@1@S5Z513.//.1.^(b'd)g.e.k"},
    {0x9562,L"Tangent","V4W66W3V/V,W)Z'^'b(e+h.j2k5j8h;e<b<_;\\CTD_IoLuPuRrLcJWIRJNKKNJRIWJcLqQuQuMrK_DTC\\;_<b<f:h8j5k1j-g*b'_'[(X*V-!]0_.b.d0d3b5_5]3!._0]3]5_5b3d0d.b"},
    {0x9563,L"Target","6R9[>aEeIgRg[da^eWgSgJdB^;W7S6J6B9;>7E6I!<K>E@BE>K<Q<W>\\B^E`K`Q^WZ\\W^Q`K`E^@Z>W<Q!DPETIWMYPYTWWTYPYLWITEPDLDIEEIDM!KMMKPKRMRPPRMRKP!'U)\\,b5l:p@sGuNvUu\\sbphlpbs\\uVvNuGsAp:h0b,\\)V(N'G'A):,05,:)@(G'N!0C59>2C0N.Z0c5j>mCoNmZgc_jZmNoCm9g2_0Z.N"},
    {0x9564,L"Telescope","cNfPlPrNuJuFo0m-j+g+a-^/[3,C)E(I*T.X1XDTGY<n=q@rCpM\\P\\Zq]r_q`mVYXUYP!@N=D[:_HUJPGLGHJEM!b6c3i2nHiIfH!.J7F9P0Q!KPNNPNRQRTOVLUJR"},
    {0x9565,L"Tent","Y-V*S+N3I+G*D,D/J:.k)l'm(q*rrruqumslokR:X/!NAgk]kQWOVLVKW@k5k!UkGkN`"},
    {0x9566,L"Tent Tree","j8l8n6m3c(`'^(S3R5T8W8]2];SERGSIWJ]D]R<R:S'p's(t*vrvutvrupdTdDjJmInGmEd;d2!OoCoC[!0o<[<o!loWoIY^Y!'5)8,;1<5;8:;6<2;.:+6(2'.'+)(,'1!./1.3.515325/5.2"},
    {0x9567,L"Test Tube","\\-^+^)['B'?)?-B.BkEqHtLuPuUtYpZl[.!T.TYIYI.!SkRnOoLnJmIjI`T`"},
    {0x9568,L"Test Tube Diagonal","qCsCuAu=_(['Y*[.)`'g'l)o,s1u7u<soA!j<MY9Y`3!7n5o2n0m.j.e3`F`"},
    {0x9569,L"Test Tubes","I-J)G'.'+)+-...k1q4t8u<uAtEpFlG.!@Y5Y5.@.!@i?l=n:o7n5j5`@`!r+r)o'U'R)S-V.VkYq\\t_uduhtmpnln.p-!h.hY\\Y\\.!gkfnco`n^m\\j\\`h`"},
    {0x956A,L"Text","-6*9+;.<`<c;d9c7`6!+L+P.RoRqQrOqLoK.K!+a+e.gYg\\f]d\\aY`.`"},
    {0x956B,L"Text Cursor","B.E/H1K7KfIiGlBo;o9q9s<vCuIsNnQrVt\\vaucscp`o[oWmSiRfR9R5U0[.a-c+c)`'Y'S)N.I)C'<'9)9+;-"},
    {0x956C,L"Text Cursor Input",";5>7@;@b?d<g3i2l4n;n?mCiJnNnSnUkTiJgHdGbG<G:I7M5S4U3U0S.L.G0C3?0;.4.202344!0Y.V.F0C5C7B8?5<0=,>(A'E'V([,^/`5`7_8]7Z5Y!mDnEoGoUmXkYQZO[O_R`m`q^s\\uYvUuEtAq>k<R<O=OAQC"},
    {0x956D,L"Text Quote","+6+:.<`<c;d9c6`5.5!=L=O@RoRqQrNqLoK@K!+f/g1d1N0L.K+L*N*d!=a=e@gogqfrdqao`@`"},
    {0x956E,L"Text Search","+6+:.<o<q;r9q6o5.5!+L+O.RGRIQJNILGK.K!R[Ub[f`ghemjpjrirfl`nYmTjNeL^KWNST!YV[T^RcReSgVg\\e_c`^`[^Y\\!+c+f.gGgIfJdIaG`.`"},
    {0x956F,L"Text Select","J/I+G*B+@.A0C1H1!0,-.+3+6.81732718/8,6+!\\@[=Y<<<:=9@:B<CYC[B!.J0I1G1B.@+A*C+H!.\\0[1Y1T.R+S*U+Z!U]TZRY<Y:Z9]:_<`R`T_!2j0e.d+e+j-n2q5r7q8o8l!JoIlGkBl@oAqCrHr!\\.[+Y*T+R.S0U1Z1!j3l8o8q7r3o.k+h*e+d.e0!oJqIrGrBo@lAkClH!dNcL`K<K:L9N:Q<R`RcQ!o\\q[rYrToRlSkUlZ!jjeldoeqjrnoqkrhqeodle!\\o[lYkTlRoSqUrZr"},
    {0x9570,L"Theater",">;7@2B5;808)6'4'2)10/8'G,Q.Z0\\3\\5Y4Q0J;F?CF;H5J0J)I'F'D)B3!T6Y?^CgHlJiQhYj\\m\\nYpQvGm8k0j)g'e(d*f6kBe@_;Z3X)U'S(R+!`Z`X]V@V=W<Y=[@\\]\\!.l2k@kCmDrEuHuJsJmIjFfBd1d,f(i'l'r(u*v-u!Zl]klkomorpusuusumtjrfmd\\dWfTiRlRrSuUvXu"},
    {0x9571,L"Thermometer","YVX.V+S(N'K'F*D/DV>\\<c>k@oDrKuQuXs]m_h``]Z!R2RWRYX_YeXjTmPoMoJnFkDgCcE^JYJWK0L.O.Q/"},
    {0x9572,L"Thermometer Snowflake",":6666:@E@K:K0A.@+A+E1K)K'N)Q1R+X+[.\\0[:R@R@X6a5d7g:g@a@lCnFlGaJaL^K\\GXGROQRNOKGKGEQ;R9Q6M6G;F0C.@0@;!n0m,k*h(d'`'])[,Y/YVT\\RaRfSkVo\\taugumssmuhvcu^rYnV!iZl\\n`oenhklgndo_nZjYc[^`Y`W`2a/c.f.h1hW"},
    {0x9573,L"Thermometer Sun","L7O8Q6R.O+M+K-K5!35182;9A<@==<;65!n0m,k*h(d'`'])[,Y/YVT\\RaRfSkVo\\taugumssmuhvcu^rYnV!iZl\\n`oenhklgndo_nZjYc[^`Y`W`2a/c.f.h1hW!IAEC@F>K<P=U>ZA^FbJ`J^EXDUCQDMHIPFRCO@!'Q(T*U3U5R4O1N)O!3l6n8m>g=c;b8c3i"},
    {0x9574,L"Thumbs Down","@e@kDqItOuQt^ZaYmYqWsUuRvNv1t,r)n'k':'6(2+0.(K(P*U/XCY!]SXWLoJmHkFgJVISGR2R/Q.O.M7/;.].!d.l.o1oOnQlRdR"},
    {0x9575,L"Thumbs Up","\\9\\2Z,T(M'K)>C<D/D,E*G(J'N'k(o*s-u1vbvgtjrlnuQuLrGmDZD!Q.T1V5RFSJUJkJmKnMflco@o@IDE!2o/n.l.N0K9J9o"},
    {0x9576,L"Ticket","(F/I2M2P0S-U)V'Y(d*h-j1kkkqiudv`uXtVmTkPkMmIpGtFvCu8s5o2k2/2+4(8'C!O?R@T?U<U8k8n:o<o@kBgEeJdNeSgWkZo\\oanckdUdU_R]O_Nd2d/c.a.\\2Z5W8S8N8J5E2B.@.<.:28N8N<!OTSUUSUKSHQHOINR"},
    {0x9577,L"Ticket Check","'E)F/I2M2P0S-U)V'Y(d*h-j1kkkqiudv`uXtVmTkPkMmIpGtFvCu8s5o2k2/2+4(8'<!.</928m9o<o@kBgEeJdNeSgWkZo\\nbmdkd/d.a.\\2Z5W8S8N8J5E2B.@!IXMX[I\\G[EYDWEKQEKAL@O"},
    {0x9578,L"Ticket Minus","'E)F/I2M2P0S-U)V'Y(d*h-j1kkkqiudv`uXtVmTkPkMmIpGtFvCu8s5o2k2/2+4(8'<!.</928m9o<o@kBgEeJdNeSgWkZo\\nbmdkd/d.a.\\2Z5W8S8N8J5E2B.@!ZQ\\O\\MYKCKAL@NAQCR"},
    {0x9579,L"Ticket Percent","FFGCFAC@AA@CAFCG!(F/I2M2P0S-U)V'Y(d*h-j1kkkqiudv`uXtVmTkPkMmIpGtFvCu8s5o2k2/2+4(8'C!.</928m9o<o@kBgEeJdNeSgWkZo\\nbmdkd/d.a.\\2Z5W8S8N8J5E2B.@!@YB\\F[[F\\C[AY@WAAW![[\\Y[WYVWWVYW[Y\\"},
    {0x957A,L"Ticket Plus","'E)F/I2M2P0S-U)V'Y(d*h-j1kkkqiudv`uXtVmTkPkMmIpGtFvCu8s5o2k2/2+4(8'<!.</928m9o<o@kBgEeJdNeSgWkZo\\nbmdkd/d.a.\\2Z5W8S8N8J5E2B.@![Q\\MZKRKQBN@KBKKBK@NBQKRKZN\\QZRRYR"},
    {0x957B,L"Ticket Slash","'E)F/I2M2P0S-U)V'Y(d*h-j1kkkqiudv`uXtVmTkPkMmIpGtFvCu8s5o2k2/2+4(8'<!.</928m9o<o@kBgEeJdNeSgWkZo\\nbmdkd/d.a.\\2Z5W8S8N8J5E2B.@!ZFZCWBUCCUBWCZE[HZ"},
    {0x957C,L"Ticket X","'E)F/I2M2P0S-U)V'Y(d*h-j1kkkqiudv`uXtVmTkPkMmIpGtFvCu8s5o2k2/2+4(8'<!.</928m9o<o@kBgEeJdNeSgWkZo\\nbmdkd/d.a.\\2Z5W8S8N8J5E2B.@![EZCVBNIFBCCBFINBVCZFZNSVZZZZVSNZH"},
    {0x957D,L"Tickets","a.^*Y*2<-=)@'D'G'g(l+p.q1rkrpqsnukvguDs@p>m=h<![1`<B<!5G6I9J<H<CmDnEoGnimkkk<k<f9d6f5k/k.i.g.F0C5C!6[9\\<Z<T:R7R6T5Y"},
    {0x957E,L"Tickets Plane","a.^*Y*2<-=)@'D'G'g(l+p.q1rkrpqsnukvguDs@p>m=h<![1`<B<!5G6I9J<H<CmDnEoGnimkkk<k<f9d6f5k/k.i.g.F0C5C!OPKRLVNWTXO]I]F^E`HcOcSbfQgNfLdKbL[R!7\\;[<Y<T9R6S5U6Z"},
    {0x957F,L"Timer","W-X+X)U'G'E(D*E-G.!\\KZHWHLSKULXNYQX[M!/[0`3f9n>qHuTuYt_qcnjfn[nPlJjEg@_:T6I6C7>:6@3E/O!6M;EA?E>N<W>[?bEfMhUf^db_iWmNoEm>i8b6^5U"},
    {0x9580,L"Timer Off","X-X)U'G'E(D*E-G.U.!(-purvuuvrupjem_nZnQkGe?]9S6J5E7>9-(*'(('*!QEMDKFC>K<R<Z?`DeJgQgYeaRMRG!.R.Z0b5i;oBsJuVuZs\\r\\oZmXmQoKoAl<h8b6\\5R7J6H3G1H"},
    {0x9581,L"Timer Reset","X-X)U'G'E(D*E-G.U.!QEMDKGKULXNYQXRURG!9G?AF=N<R<Y>aEeKgRgYdc_iYmRoJoDm=h8dEcG`E]0].`.r/u3u4s5j<pAsIuNvWt_qcnigkcnZnQmLiDf@`;X7N5I6?97?1G.Q0U2U4T6N"},
    {0x9582,L"Toggle Left","5P7S9V>YAYEWHUJPJMIIFFBD>D;E8H5L!<N>K@JCLDOBR?R<P!@57739->)E'N'S*[0a7e<g]gfeido^tWvNtErAm;f7a6!.K/H2B7>9=@<\\<c=h@lEnHoNoQlWh\\c_\\`@`9_7^2Z/U.Q"},
    {0x9583,L"Toggle Right","@57739->)E'N'S*[0a7e<g]gfeido^tWvNtErAm;f7a6!.K/H2B7>9=@<\\<c=h@lEnHoNoQlWh\\c_\\`@`9_7^2Z/U.Q!RPSSVVZY^YbWeUgPgMfIcF_D[DXETHRL!YN[K]J`L`O_R\\RYP"},
    {0x9584,L"Tornado","+/+3.5o5q4r1q/o...!6=6A9CdCfBg@f=d<9<!AL@OCRgRjQkNjLgKCK!D[D^G`]`__`]_Z]YGY!@j@lCnLnNkMiKhBh"},
    {0x9585,L"Torus","@LBPFSLUPUUTYR[N\\J[FWBSAL@GACE@H!GJJHNGTHVKTMNNIMGK!'P(W*\\-b5j;nApGqNrUq\\pbmlfpas\\uVvPuIsDp>h6b2\\0U/N.G/@0:30:,?)D'J!.K2B9;>9H5T5_9c;kBnKnUk^ce_gTkHk>g9e2^.U"},
    {0x9586,L"Touchpad","1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!k5m6o8oR.R.9.7/5!odnflhRhRYoY!2h/g.d.YKYKh"},
    {0x9587,L"Touchpad Off","u7s2p/m.G.E/D1E4G5k5n6o9oRjRhUjXoYo^r`u_v]!suusup-(*'(('++0(4'9'd(h*k-n1njnpu!1h/g.d.YKYKh!.R.705MR!chRhRYTY"},
    {0x9588,L"Tower Control","H(H+I-K.K515/6.85Q8T<U=s@vCsCUYUYr[u^u`r`UdTgQn8m6k5R5R.S-U+T(R'K'!G<U<RNJN!CN;N6<@<!aNYN\\<g<"},
    {0x9589,L"Toy Brick","J5I0D.7.4022252<->+B*g,k.n1nknomqkrhrCqAp>k<k4j1h/e.V/T0R3R<J<!D5D<8<85!d5d<Y<Y5!1CkCkh1h"},
    {0x958A,L"Tractor","R4P0L...+0+4.5.I*N(R'Y']*d,g1k8n@nGlLgZg\\j^mbnenklngrduRtNrLpKdJd9f7g3e2b2`3]6]IUH!C5K5NHHGCE!55<5<D5E!nQl]hZbY]\\Z`P`RYQUOO!0R5L:K?KDLIRKVK\\I`Df?g:g5f0`.\\.V!aad`fahdgfdhag`d!?Z?X>V;V9X9Z;\\>\\"},
    {0x958B,L"Traffic Cone","X-U)P'K'G)D-;M*V(Y'['_*cGtKuPuUtrct`u^uZsWaL!9V:[>_DbJcUc\\ab[dVo]RnLo.]!F>O@V>YHSJNKIJDH!]U\\WX[T\\N]I\\D[AY@UAOHQNRUQ[O!T8M9H8K/M-P-R0"},
    {0x958C,L"Train Front","[kbudugtgpbigfjcm]nZnGl<j7g2_+Z)N'C)>+6227/A.U/]3c;i6p5s8u:uBk!=?\?EEKKNTMYJ^E`?`5d:gBgXd_^cYdAd:a7]5X5G6>8:<5!Y>WCRGNGIFEBC>C0J.N.S.Y0!?R=T=XB\\F[GYFWAR!`U_S[RWWVZX\\Z\\_X"},
    {0x958D,L"Train Front Tunnel","B8>;9A6J5Y6_:e?i9p9t<u>uEkWk^ubucr^icdf_g\\gJdB^;W7N5I6!UCSFQGLGHDG>N<U=V>!@BBHEKJMNNSMWK[G\\B_H`N`[__]aWdGdCc?`<[<N=H!2>59>2H.N.T.Z0c5j>nHorquuuvrvNuGsAp;l5h0b,\\)V(N'G(A);,5005,;)A(G'N'r(u+u.r.N.H!JZJXHVFVDXDZF\\H\\!YZYXWVTVRXRZT\\W\\"},
    {0x958E,L"Train Track","rJuIvGuErBu=u:q9m=`0c+c)a'_'[+W'T'R)R+V0P6L2H3H6K:E@A====A@E:K6H3H2L6P0V+R(S'W+['_'a)c+c0`=m9q9s;u=uBrFuHuJsJqFmLgQjTjUfQbW\\[`__`[\\WbQfUjTjQgLmFpI!:UHbBh4[!EJRWL]?P!P?]LWRJE!U:[4hBbH"},
    {0x958F,L"Tram Front","5+0..3.`/d2h5j:k5r6t8u:uBk[kbufugrckgjjhmenbn5m/i,d*9*!d1f2h4hGRGR1!5G556391K1KG!gbfddd7d5a5NhN!CZCXAV?V=X=Z?\\A\\!`Z`X^V[VZXZZ[\\^\\"},
    {0x9590,L"Trash","`1^,\\)Y'U'E'B)>,=0<5.5+7+:-<2<2k3p7t<vavftipkkk<p<r9q6o5`5!C1E/F.V.Y0Y5C5!dkbn`o<o9m8k8<d<"},
    {0x9591,L"Trash 2","`5_.]+Y'U'E'B)>,=0<5.5+7+:-<2<2k3p7t<vavftipkkk<p<r9q6o5!8<d<dkbn`o<o9m8k!C0F.V.Y0Y5C5!EcHcJ`JKIHGGEHDKD`!TcWcY`YKXHUGSHRKR`"},
    {0x9592,L"Tree Deciduous","3L/R.Y/^1c6h;j@kKkKrMuOuQsRk_kdijen^nYnUlPiLkEi=f:c7\\5Y/S+N*G,C0@5;66:4=2A2G!>d;c8`5[6U;N8F9B==F;H5J2N1Q2U5W;^=cAdGaNgUhYg\\da^d"},
    {0x9593,L"Tree Palm","`NdLgNrNuMuLuFr?m:g7]5S8O2J-B+>*6,//*5(9'?(B)C1C5A7C1J0N/U0]5d7d9cQKU^UdSoLoNfN]NZMXIXGZHaGhDrFuUvXtZl[e[WYN!093582A1F3K6M;N>H<:<7:593:0<.<!U?\\<d=kAnGiGfEdDaE_GWG!GCNE7\\6X6R9K?E"},
    {0x9594,L"Trees","bEe@c;T,R*O,J1J5M7O5R3^@ZAYEeRaSaWldMdKfKiMjNkNrQuSuUsUkmkpisfscr`jWlSkO!.F*J(N'R(W*Z.^3`9`9s;u=u@r@`G_M\\PXQUQNNHJFIBG>C;?9993<0@!DIIMKQJUFXCY4Y1X/U.R/O1L4J6C8A<@AACD"},
    {0x9595,L"Trello","RNSQUR`RcQdNd<c:`9U9S:R<!]@]KYKY@!9^<`G`J^J<H9<99;!DY@Y@@D@!3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!h1j3k5kgjjgk5k3j1g152351"},
    {0x9596,L"Trending Down","U?Q?BO-:)9'<(?@WDVTFj][]Y`Zc]drducv`vKuHrGoIoX"},
    {0x9597,L"Trending Up","oRpTrUuSv<u:r9[9Y<[?j@TVDF@F(^'a)c-cBNQ]T^V]oD"},
    {0x9598,L"Trending Up Down","q+o*[+Y.[1g1NIB=?=(S'W)X-X@ELQOQk6lAmCpCr@r.!qqror]qZoYl[kg[VXUVVUXV[gk[lYoZq]ror"},
    {0x9599,L"Triangle","W0T,N*J,F/(c'g'k)n+p1rkrpqtnvhuc!P2neognimkkk2k/k.h.fK3L2N1"},
    {0x959A,L"Triangle Alert","KSMUOURRRCQAN@LAKC!W0T,N*J+F/(c'g'k)n+p1rkrpqtnvhuc!ofnjkk1k/j-h.eK3L2N1P2R3!QcR`Q^N]L^K`LcNd"},
    {0x959B,L"Triangle Right","vdu4t0p.j0*d(f'i)m,nknonskuh!0hn5o5odmgkh"},
    {0x959C,L"Truck","Y7W4U1P.1.-/*1(5'9'`)e,g2g6l9n<nBmDjFgVgXj[m^nbngljgpgseucv`vSuPf>c<Y<!.`.9.625N5Q6R9R`F`C\\@Z<Y7[4]2`!YCbCoSo`j`g\\bY]ZY\\!9b;`>`@b@e>g;g9e!]b``b`dcdfah^g\\d"},
    {0x959D,L"Turtle","2=+E'P'b)e,g6g:e<a<YRYRaTeXgbgeegbgYmYpWsUuRvNuKrFmDbD\\=R7G5B6<7!:?B<G<L<T?MDAD!;H7R.R/M1I5D!YD]I_M`RWRSH!lKoNnQlRgReJ!BJLJPR>R!5`.`.Y5Y!``Y`YY`Y"},
    {0x959E,L"Tv","?(;'9)9+F9/9*<'@'C'k(q,t1vkvqttpvkvCt>q:m9V9c+c)a'^(N7!2@k@nAoDnmmnko/n.m.k.A/@"},
    {0x959F,L"Tv Minimal","1*-+*-(0'3'Y(^+a.c1dkdpbs`u\\vYv5t0r-n+k*!k1n3o5oYn[m\\2]/\\.[.5.3/2!arcpcm`k<k:l9o:q<r"},
    {0x95A0,L"Tv Minimal Play","1*-+*-(0'3'Y(^+a.c1dkdpbs`u\\vYv5t0r-n+k*!k1n3o5oYn[m\\2]/\\.[.5.3/2!DODRGTIULU[K]H\\EZBL9J9G9E;D>!JNJ@VG!cqcm`k<k:l9o:q<r`r"},
    {0x95A1,L"Twitch","N;L9I9G<GKHMKNMMNK!_:[9Y<YKZM]N_M`K`<!q(o'.'+(***d+f.g<g=s@vBuPg`gcfrWr*!_`MaCjCcAa1`1.k.kT"},
    {0x95A2,L"Twitter","9a1d)d'f'i)j3p@rJqUm_gg_lUoJn?r:u3v1t/r.h2e0`.[.V/R2N5L:K@?=68/2+3(9'@'F(M+S/Y3]!/;5@=DFFNGQFQEQ?T9Y5_5g9k8h<hIfSa[ZbRgIj@k6i@dCbC_A]<[7X1P.F.A"},
    {0x95A3,L"Type","K5KhBh@j@lCnZn\\k[iYhRhR5h5h=k@n=n0k.0..1.=0?4?5<55"},
    {0x95A4,L"Type Outline","<@D@D]>^:b9h9k;n>qCrYr\\q`pckcfbb`_\\]Y]Y@`@bEgJkJqItEuAu3s.p,k*1*-+*-(1'5'A*G,I/J5J:E!R^SaTcZd\\e]g[jYkDk@j@g@eBdHcJ`J<I:F9996<4B2D0C.B.@.4/221k1n3o5o@lCjDhBg<d9W9S;R>"},
    {0x95A5,L"Umbrella","R+Q(M'K)K+A-63.<+A(H'O(P*RKRKnMrPtVvYu]r_n`j^h\\hZiYlWnUoRmRRrRuPuNtGrAk7a/[-!.K3@:8D3N1Y3b8i@lDnK"},
    {0x95A6,L"Umbrella Off","N1X2`6e;kBnKaK_M`QbRrRuPvNuJq?j6d1Z,R+Q(N'L(K+C,@/A1C3!rvusup-(*'(('*(-26,>)D'N(P*RKRKmLpNsRuWu\\s^o]m[kYlUoSoRmRVpu!.K2B6;FK"},
    {0x95A7,L"Underline","516L9S;WA\\F^N`W^[\\aWfOgGg0d.a0`G_M^PZUUXNYHXBU>P<J<G<1;/9.6/!lnnlnjkh1h/i.k/m1n"},
    {0x95A8,L"Undo","+R+T.UEUGREO7N?HEELCSD]GdMiVk`lcodraqZpTmNjI`A[?U=K=C>;B1J1;/9-9*<"},
    {0x95A9,L"Undo 2","F4G1F/C.A//A.EAXCYFXFT9GZGbKgQhWg]db]gWhIhGkHmKn[nckifm_nWnSkLfE`B\\@9@"},
    {0x95AA,L"Undo Dot","+R+T.UEUGREO7N?HEELCSD]GdMiVk`lcodraqZpTmNjI`A[?U=K=C>;B1J1;/9-9*<!GbJfMgPgTdUaU_RZOYMYH\\G_!N`N`N`"},
    {0x95AB,L"Unfold Horizontal","M4Q4R1Q)N'L(K*K3!MJQIRGQ?N<L=K@KH!'N(Q3[5\\7[8X2R@RBQCNBL@K2K8E7A5@3A(L!uMjAg@dBdEjK]KZLYNZQ]RjRdXdZg\\j[uQ!M`O`R]QTNRLSKUK^!MuOuRrQjNhLiKkKs"},
    {0x95AC,L"Unfold Vertical","@4@6C8F7K2K@LBNCQBR@R2X8[7\\5[3Q(N'L(!'M(Q*R3Q5N4L1K)K!=M=Q@RHQJNILGK?K!RMROUR^Q`N_L]KTK!hMhOkRsQvNuLrKjK!OZMZK[KjEdBd@gAjLuNvQu[j\\gZdXdRjR]"},
    {0x95AD,L"Ungroup","8.30242D4I8JNJQJSHUDU5U2S0N.!N5ND8D85!MRITGXGhJmNndnfnilkhkYjVhTdR!dYdhNhNY"},
    {0x95AE,L"University","GIJMMNPNTKUHUERAO@M@HCGF!NGNGNG!7U:U<S<Q:O7O6Q6S!cUeUgSgQeOcOaQaS!u?r<e<O.L/8<)='@'k(q,t1vkvqttpvk!nmmnkoYoY`X\\TWNVIWD\\D`Do/n.m.k.C:CN5bCoC!JoK^M]P]R^Ro!7c:c<b<_:]7]6_6b!ccecgbg_e]c]a_ab"},
    {0x95AF,L"Unlink","=7A8C5C)@'=(<*<5!cOdQhRrIuAu;u7q0l+e(b'[(W)Q-K3J7L9O9X0_.f/j2n8n@lEdM!8A7=5<)='@(B*C5C!u_u[rYfZd]e_g`r`!*T)X'^(f+m.p3s;uAuEtKpRhQdOcMdGjBm>o6m0h.d._0X8P9L7J4J![u^u`r`f]dZeYgYr"},
    {0x95B0,L"Unlink 2",":]5[0V.N.I3C7@<@C@F?F;E9992<,A(G'N'R*Y.^4b9cCdFaF_E]!c@hBmGoNnSjYe\\`]Y]W^V`Xcdckaq\\tUvNuJsDn>h:d9Y9V;V=X?"},
    {0x95B1,L"Unplug","v*u(q'g0d-a+\\*X+U-L6K:aQeQoHqErAr=p9l5u-!Z2]1`2k>k@kBdIS9!JIHHFH>O:K7K-U+Z+_-c0g'q(u+u5l9p<q@rDqHoQfQcN^UWTSQRIZCTIM!9SIdCjAk?k<j3`1^2Z"},
    {0x95B2,L"Upload","O+L+:=9@:B=CK6KYL[N\\Q[RYR6_CcBd@c=!kiikgk4k3j1h1X.V+X+k.o3rgrkqpnrirYpVmVlX"},
    {0x95B3,L"Usb","r,p+n+b/a0a3c5=Z9OECICLAN=M9J6F5B7@:@>2M2O8_3d/d,g*k,p/q1r6p8m8iHYY`[_fUgUjTmQnNmLjHgGeHaL`NaPXYMTg:j<l<m;r/!G<G<G<!1k2k1k"},
    {0x95B4,L"User","<<>CCJHMNNUM\\H_B`<_6Z/T+N*H,A1=6!C:E7I3L1P1T3X7Y:Y>XBTFPGLGIFEBC>!kgjah^dZ_WYVAV:X4^2e2o4r7q8o9e:b>^A]Y\\_^a`cddofrirjp"},
    {0x95B5,L"User Check","2<3C8J=MDNJMQHTBU<T6O/I+C*=,6136!9::7>3A1E1I3M7N:N>MBIFEGAG>F:B9>!dUfTuFvCuAr@pAdM^HZHYKZMaT!`e_a\\\\WXTWNV6V/X)^'e'o)r-q.o.e/b3^7]N\\T^W`YdZp]r`p"},
    {0x95B6,L"User Cog","2@4E:KANGNMKSEU?U9S3M-F+@+:-4329!:7>3A1E1I3M7N:N>MBIFEGAG>F:B9>9:!^H[J[NXQUQSSSUVWV[S]S`UbYb\\e\\h^i`ibgfghikimhldoasat_t]r[rWtUtRrPoPlMlJjIgIfKaK`I!aRdRfRjUkZj]h_b``_]]\\Y]V^T!3W-Z)^(a'g'o)r+r-p.e/b1_7]H\\JYIWGV8V"},
    {0x95B7,L"User Minus","2<3C8J=MDNJMQHTBU<T6O/I+C*=,6136!9::7>3A1E1I3M7N:N>MBIFEGAG>F:B9>!ZHZL]NrNuMvKuHrG]G!`e_a\\\\WXTWNV6V/X)^'e'o)r-q.o.e/b3^7]N\\T^W`YdZp]r`p"},
    {0x95B8,L"User Pen","5<6C;JAMGNMMTHXBY<X6S/M+G*A,:166!<:=7A3E1I1M3Q7R:R>QBMFIGEGAF=B<>!s`u]vYuUsRmOiOfPcRSbOoOsQuTvar!XfhVlUnWoYn\\_kVn!9V6W1Z.\\,a+e*o-r/r1p2d4`7^<\\L\\O[PYOWLV"},
    {0x95B9,L"User Plus","2?4E8J@NFNLLQGU@U9S3O.G+A+;-6129!98;5@2C1G2L5N8N<N@LCGGCG@G;C9@8<!eXgYjWkNsNvKsHkGj?g<d?dG[HYK[NdNdU!`e_a\\\\WXTWNV6V/X)^'e'o)r-q.o.e/b3^7]N\\T^W`YdZp]r`p"},
    {0x95BA,L"User Round","9<9D<JBQ9V3^/i.n/q2r4p6f8b>[EWNUWW_[dbffhpkrnqnnnij^cV[QaJcDd@b8`5\\0V,R+K+F,A/<5!@=B8G3L1Q1V3[8]=]B[GVLQNLNGLBG@B"},
    {0x95BB,L"User Round Check","2<2D4J:Q3V-[+_(f'k'p)r+r-p.h3_7[=WCVIURXY\\][]Y\\VSQZJ\\D\\@\\<Z5W2R.N,G*C+<-7245!9=:8@3D1J1N3T8U=UBTGNLJNDN@L:G9B!drfqucv`u^r]p^dj^dZeYgZjaq"},
    {0x95BC,L"User Round Cog","2D5K:Q1W-\\*a(h'n(q*r-p.i1b4^8Z=WBVJUPVRUSRXM[H\\@\\<Y5W2R.K+C+<.72552<!:8@3D1J1N3T8U=UBTGNLJNDN@L:G9B9=!^S\\T[W\\XX\\U[S]S`VbVfShSkUlXl\\o[r]t`tbrfrhtktlrloolrltkthrfrbt`t]r[o\\lXlUkShSfVbVaT!]``]b\\h]j`kbjhhjek`j]h\\e"},
    {0x95BD,L"User Round Minus","2<2D4J:Q3V-[+_(f'k'p)r+r-p.h3_7[=WCVIURXY\\][]Y\\VSQZJ\\D\\@\\<Z5W2R.N,G*C+<-7245!9=:8@3D1J1N3T8U=UBTGNLJNDN@L:G9B!ZeZi]krkujvguerd]d"},
    {0x95BE,L"User Round Pen","2@2D4J:Q5T0Y*a(h'n(q*r-p.i1b4]9Z=WCVKUQWTVTSSQWNZJ\\D\\@[8Y5U0N,G*?,<.7239!9=:8@3D1J1N3T8U=UBTGNLJNDN@L:G9B!s`u]vYuUsRmOiOfPcRSbOoOsQuTvar!XfhVlUnWoYn\\_kVn"},
    {0x95BF,L"User Round Plus","2C5K:Q3V-[+_(f'k'p)r+r-p.h3_7[=WCVIURXY\\][]Y\\VSQXM[H\\@\\<[8X2R-K+G*@,<.62382<!9;<6B2G1L2R6U;V@UEPKLNGNBN<I9E8@!euiujskksjvgsdkdj[gYd[dd[dYg[jdkdr"},
    {0x95C0,L"User Round Search","2C5K:Q1W-\\*a(h'n(q*r-p.i1b4^8Z=WBVJUPVRUSRXM[H\\C\\<Z5U/O,K+C+<-62382<!9;<6B2G1L2R6U;V@UEPKLNGNBN<I9E8@!VgYm_qdrkpqusuusuqpkrdq_nZiWbV[YV_!]a^_a]f]i^kakfiifkak_i]f"},
    {0x95C1,L"User Round X","2C5K:Q1W*`(g'n(q*r-p.i2a5\\:Y?VEUNVUYWXXTVRTQXM[H\\C\\<Z5U/O,K+C+<-62382<!9;<6B2G1L2R6U;V@UEPKLNGNBN<I9E8@!rvusuqniuau^q]ida]^^]adi]q^uauinpu"},
    {0x95C2,L"User Search","5?8E<JDNJNPLUGX@Y9V3R.J+D+>-9169!=8?5C2G1K2O5Q8R<Q@OCKGGGCG@E=@<<!RbUi[m`nhlmrprrprmlhn`m[jVeS^RWUS[!Y^[[^YcYe[g^gcefcg^g[eYc!9V6W1Z.\\,a+e*o-r/r1p1e3b5_:]I\\KZKXIV"},
    {0x95C3,L"User X","2?4E8J@NFNLLQGU@U9S3O.G+A+;-6129!98;5@2C1G2L5N8N<N@LCGGCG@G;C9@8<!rUuSuQnIuAu=q=iDa=^=]AdI]Q^TaUiNpT!`e_a\\\\WXTWNV6V/X)^'e'o)r-q.o.e/b3^7]N\\T^W`YdZp]r`p"},
    {0x95C4,L"Users","2?4E8J@NFNLLQGU@U9S3O.G+A+;-6129!98;5@2C1G2L5N8N<N@LCGGCG@G;C9@8<!`4d9d>aDZIYK\\NbKfHiDk?j7f1`,^+[+Y-Z0!`e_a\\\\WXTWNV6V/X)^'e'o)r-q.o.e/b3^7]N\\T^W`YdZp]r`p!uet`oZhVeWdZe\\k_ncofopqrsrup"},
    {0x95C5,L"Users Round","2<2D4J;Q2V+^'i'n(q+r-p/f1b7[>WGUPWW[]b_fapdrfqgngic^\\VSQZJ\\D\\@[8Y5U0O,K+C+?,9/55!9=:8@3D1J1N3T8U=UBTGNLJNDN@L:G9B!iNmHnDn:l6i2d.b-_._1f9g=hAfGaMaPhWl]ndolqntnvks^pW"},
    {0x95C6,L"Utensils","+E,I/L3N9N9r;u=u@r@NENILLINFN*M(K'H)GDFFCG@G@*?(;'9*9G4G1E1)/'+(**!r*q(n'g(a,^/[4Y<ZU\\Y`\\k\\krluovqurr!dVaU`R`:c3g0k.kV"},
    {0x95C7,L"Utensils Crossed","Q2N6N<O@SENI1-.,*0(5':)B,G?Y(o'q)u-tC^HbMdTcY^pusuusupSNXJ[L_NdNhMlKuBu?s=q=gGdH`H\\Ej7k5j3g2e3X@U<U8W5_-`)^'['!Q\\N]K\\1A/?.;.8/4TY"},
    {0x95C8,L"Utility Pole","1./+++*.*2(3'6*848KPKrMuOuRrRPi8s8u6u4s2r2r-o*l-k2d2c-`*]-]2R2Q)N'K)K2@2?-<*9-9212!KF=8K8!RFR8_8"},
    {0x95C9,L"Variable","@YA[E\\NSX\\[[\\XSN\\E[AX@NIE@AA@EINAW!^4d>gHhNgUd_`fZmYp\\r_qcmjbnVnNnGj;c/_+\\*Z,Y.!?i8_5U5N5H8><6C/C-@*>+9/2;/G.N/V2b9m>q@rBqCn"},
    {0x95CA,L"Vault","9@:B>CEJDNES>Y;Z9\\9`;c>dAcC`C^JXNYSXY^Za\\c`ccad^c[`Z^YXSYNXJ^CaBc@c=a:^9[:Z<Y>SENDJEC>B:?9<9::9=!LLNJQLRNQQNRKQJN!1+,/*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+g*5*!i2k3k5kgjjgk5k3j1g152351"},
    {0x95CB,L"Vegan","q;s7u/u)s'i(a,W(K'?*50,()'')',15,;'G'T+`.e3j8nCtIuOv[saqgmlhpctXuQuKtE!_CfBk@lAoLoQl[gdchYmRoU^YP!]1Z7Y?RMN\\IMEE:5A0L.V/!`<b5e1k.o.m5i9d<!?HFXIaKoEm;i4a/X.S.H2>59"},
    {0x95CC,L"Venetian Mask","5M7R;TCUFTGSGPEMCJ?H7G5I!fHdG`HZJVOVQWTYU^UaTdSfQgNgK!'R*Y.^1`8cDeLjOkYehbn_q\\tVuRu;r9^9V;N?H<A9)9'<!<@EBMGPFWB\\@o@oNnSkXh[c]W_NcD^7\\3Y.S.N.@"},
    {0x95CD,L"Vibrate","(L'O-U'[(_*`-_4X5U4S/N4H4F-=*<(='A-G!B2>4=8=f?iBk\\j_h`d_6]3Z2!Y8YdCdC8!hGiImNhThWp_s`u^u[pUuQvNuLpGuAu=r<p=iE"},
    {0x95CE,L"Vibrate Off","`8^3Z2I2G3F5G7I8Y8YHZK]L_K`H!'M'O-U'[(_*`-_4X5U4S/N4H4F+=)='@(B-G!rvusup-(*'(('*(-<A<d>hAjCkZk^h`epu!YdCdCHY^!hHmNhThWp_s`u^u[pUuQvNuLpGuAu=r<p=iE"},
    {0x95CF,L"Video Off","V<Y>YIZJ\\L^LoBo]q`u_v]v?t<r:o:`C`>_;\\8Y6V5I5F7F:H<!15,7*9'>'](a*d-f1gUgZf^cpurvuuvrup-()'')'+!Y^W`U`2`/`.\\.@.=1<7<"},
    {0x95D0,L"Videotape","1.-/*1(4'7'd(h*l-n1nknonskuhvdv9u5r1o/k.!.9/625k5m5n7o<.<!odnfkh/g.f.d.CoC!@K<L9N7P5T5X7[9^<_B`E_H\\JWJRSRRVSZV^Z`^`b_e\\gYgUfPcM`K!<S?RBRDUCW@Y>Y<V!YS\\R_R`U`W]Y[YYV"},
    {0x95D1,L"View","r3q0n-i+3+/,,0+3*<-?0?1<1441g1i2k3l=o@r=!GPJTMUPUTRUOUMRHOGMGHJGM!NNNNNN!jPkMiHfEa?Z;N9F:<?6E2N2P4T9Z<]FbNdVba]fW!;I@DEAK@Q@WA]DaIdNaTZZQ]K]BZ;T8N!kiikgk4k1i1`0^-]*`+i,l/p3rgrkqonrjr`p]m]l_"},
    {0x95D2,L"Voicemail","'Q(U+Z0^5`d`j_qZuTvNsEo@g=`=[?XAUESHRQSUVYFYITJNJKHEFCA?<=8<0?+C'K!.L/I3E7C;C>EBICLCPBT>X;Y7Y3X/T.P!YJ[G`DdChDlGnJoNnRkWhYdY`Y[UYRYN"},
    {0x95D3,L"Volume","N4M1K/I.F.7<+=(?'B'Y(],`7`DmHnLmNi!G6Gg;Z7Y.Y.C7C;B"},
    {0x95D4,L"Volume 1","\\I]M]QYZ[\\]\\_[aXdObG_B]@[AYCZE!N4M1K/I.F.7<+=(?'B'Y(],`7`DmHnLmNi!Gg;Z7Y.Y.C7C;BG6"},
    {0x95D5,L"Volume 2","\\I]M]QYZ[\\]\\_[aXdObG_B]@[AYCZE!r]tXuRtEr?o:j4h4f6f8lBnGoQlZfdghihkg!N3M1K/I.F.7<+=(?'B'Y(],`7`DmHnLmNi!<\\8Y.Y.C7C;BG6Gg"},
    {0x95D6,L"Volume Off","H8I9L9N6M1I.E/C2D4G5!YC^NaOcNcKbF_A]@[A!mCoNl[m^p^s\\uSvNtEsAn9j4h4f6f8!suusup-(*'(('*(-7<,=)>'A'Y)^-`7`EmGnJnLlNiNSpu!<\\8Y.Y.C8C<AGLGg"},
    {0x95D7,L"Volume X","ZXZ[^\\gSq\\u[uXlNuEuAq@gI^@ZAZEcN!N3M1K/I.F.7<+=(?'B'Y(],`7`DmHnLmNi!<\\8Y.Y.C7C;BG6Gg"},
    {0x95D8,L"Vote","IXMX[I\\G[EYDWEKQEKAL@O!*d(e'g(j*krkujufsdkdk<j9h6e3`2<29264372<2d!9;:9<8`8c9d<dd8d"},
    {0x95D9,L"Wallet Cards","3+/,-.+2*5*h+k-n1q5rhrkqnoqkrgr5q1o.k+h*!1B3@5@h@kBkGcG_HSQMRHPAJ>H:G1G!k9g9591:153251g1i2k4!khjjgk4k2i1g1N;NGWMYSXVWbNkN"},
    {0x95DA,L"Wallet Minimal","h@jAkDkgjjgk4k2i1g152351g1j0k.j+g*5*2+.-,0*5*g+k-n0q5rgrkqnpqlrgrCq?n<k:h9<9::9<:?<@!bXcWcTbR_R]T]W_X"},
    {0x95DB,L"Wallpaper","5F7I:L>NBNELIIJEJAI>E:A9>9::7>5B!<B>@A@CBCEAG>G<E!kdocrat^u[v5t0r-n+k*1*,,).'2'5'Y(_,b0cKdKk?l<o=q@r^r`o^lRkRd!1].[.Y.5.3/2k1m2n3oQdGaE\\EWHB]!\\L_LaMoZn[k]K]"},
    {0x95DC,L"Wand","Z'X'V*V3Y5[4\\1\\)!I2H4H7N<Q<R9Q7L2!j4g2e3`8a<c=e<j6!JEIAG@?@<C=F@GHF!\\E\\BZ@X@VBVEXFZF!uEuBr@j@hCiFkGsF!iUjSjOdJaK`MaPfU!YRWSVUV^Y`[_\\]\\T!QLNKLL+l*o+q.r0qQQRN"},
    {0x95DD,L"Wand Sparkles","F4I4J1M0N.M+J*I(G'E(D*A+@.A0D1D3!4J6J8H8C=C@@==8<8755272<-=*@-C2C2H!e((f'i)n0u4v8tt8v4t/l(i'!i.j.o4`BZ<!4o2n.j.iUA[G!fgigjek`p`r]pZkYjTgRdTdY_Z]]_`d`de"},
    {0x95DE,L"Warehouse","u?s;p8O+J,,8(<'A'k(q,t1vkvqttqum!ollogogGfEdD9D6E5G5o/n.m.k.A.?N2m>oA!<o<g`g`o!<R<J`J`R!`Y``<`<Y"},
    {0x95DF,L"Washing Machine","c;d9c6`5^6]9^;`<!3'/(-++.*1*k+n-r0t5vgvkunsqprkr1q.p+l(h'!;;<9:615113.g.j/k2kkjngo5o2m1k1<9<!9V<]>`CdKgRgYd\\b`]cUcN`G\\BY@R=J=C@>D<G9N!@RBJDOFRJTPVSWT[R_O`L`G^C[@W!QCXG\\M]TZZYUVRROKNIKIHKDMC"},
    {0x95E0,L"Watch","].Z*U'H'C)?-<=9A7F5N7W9[<_@pBsFuUuXt[r]n`_fWgNgIdB`=!E1G/I.T.W0X7S6N5I6D7!DeNgSgYeWmUnSoJoGnFl!=H@BE>H=N<U=W>\\B_H`N_U^WZ\\U_N`H_E^@Z=U<N!LQQUSUUSUQRMQFODMDKFKN"},
    {0x95E1,L"Waves",")<.?6?;=B9E8I9Q>X@^>g9l9s<u;v8t6r4k2c3[8W9T8K3E2?35919+5)6'9!*R0U6U;SBOENIOQTXU^TgNlNsRuPvNtLrJkGcH[NWNTNKHEG?I5N1N+K)K'O!*h0j6j;hBdEdIdQjXk^igdldsgufvctar_k]c^[cWdTcK^E]?^5d1d+a)a'd"},
    {0x95E2,L"Waypoints","B5C99C5B1B-C*F'L'Q)U+X/Z3[7Z;X>U?R]R^TT^N]J^EaCeBlEqJuQuVsZn[iYccYi[mZqXuRuLtHqEmCiBeCaE_H]K?K>HH>L?P?V<Z7Z1Y-V*Q'L'H(E+B1!I1L.P.S1S5P8L8I5!.K2I6I9M8Q4T0S.O!dKhIlIoMnQjTfSdO!IfMdQdThSlOoKnIj"},
    {0x95E3,L"Webcam","/L2W9_CeKgKo;o9r:u<v`vcucqaoRoRgZec`jWlRnGnAj7c.Y)N'H'>+620</B!6>;7A1E/N.W/[1b7f>hGfPdT_ZW_N`E_>Z8T6P5G!@JBNGSLUQUVSZN\\I\\DZ@V;P9K9G;B@@E!GDIBL@Q@SAUDUJSMQNLNIMGJ"},
    {0x95E4,L"Webhook","GMHIHFC:D4F1J.N.T/Z5]4^2^0[,T(N'H(C+?0=6=:=>AEAH6_5a7c:c<b!WPZS]TfUiWlYn\\o`mfijalapcrgrjqonsiucu]sWoSmQgOaN]MQ7O5M6K8K:!M]I^F`@h>j9k6k2i/e.`/X.V+V)W(['c*j-n4q9r>qCoGkJfMddcfbg`f^d]"},
    {0x95E5,L"Webhook Off","I/M.R.U0Z5]4^2]/Y*U(P'L'G)B,@/A2C3!Q@S>S:P6L6K8K:N?!suusup-(*'(('*(-AFAJ6_6b:c<bGLX]N]J^F`Ag>i;k7k3j/f.`/X.V+V(Z'a(f+l3q6r<q?pDnJfMd_dfkal`oaqerlpqu!kXmZpasau`u[qTkPgOdOcQcT"},
    {0x95E6,L"Weight","@7B<7=3?1C'f'j*n-q1rkroqroukuflCi?e=Z<\\8\\5[0Y,U)Q'N'I(E*B.@3!G4H1J/P.R/U1V6U9R;M<J;H9!bCdDfFognimkkk2k.j.f7F8D;C"},
    {0x95E7,L"Wheat","e(_+[2S+O+H3F:C9A::A7H4H+P)U)]+b0g'q(u+u5l:q?sEtJrNoTjUgTe[cc[dYcWiTqMrIjBq=t8v2u)r'k'!ZH^EcEeFjKdPaP^P[OWK!o3m7i;f<`<a5c1e/i.o.!V7W:W?VARFM@L=L:N7R3!HEIHIMHPCT>N>K>H?ECA!>cAbFbIcMgGlDmAm>l:g!KVOSTSWU[YV^S_O_M]HY!9T;W;[9^5c0]/Z/W1T5O"},
    {0x95E8,L"Wheat Off","e(_+[2T+Q+I2G5I9K9R3V7X;W?UCVFYG]EaEfFjKcQdTgUkSrLqHjBq=t8u4v*u(r'k'!o3m7i;f<`<a5c1e/i.o.!8D7H5G3H+P)U)Z*_+b0g'q(u+u5l:q?sDtJsNoTjUgTeYd]apurvuuvrup-()''*(-;@!HYOTX]S_N^!INCT@Q>N>K>H@E!9T;W;[9^5c0]/Z/W1T5O!AbDbGbMgGlCm@l:g>c"},
    {0x95E9,L"Whole Word","S[W\\YZ^\\e[iYlVnNmIjDeA`@]@YBX;U9S:R<RY!ZJ\\H_GdHgJhMgRdUbV\\UZRYP!.P1W7[>\\DZF\\H\\JYJBG@EADBAA<@5B0G.L!5L7I:G?GAICLCQAT?U:U7S5Q!-_+](^'`'d)h-koksivdu_r]o_nd.d"},
    {0x95EA,L"Wifi","B:J9R9Z:b<i@qFtFuDt@m;e6\\3R2I2A3860:(@'D)F+F3@:<!FKKJVKaPfTiTkRjPdJ_GXEQDEE>G8K3O2R3T6T<P!K]R][a]`^^]\\WXSVMVIVBY?]>_@aCa!QmRkQiNhLiKkLmNn"},
    {0x95EB,L"Wifi High","AMFKQJ\\MfTiTkRjPdJ_GXEQDEE>G8K3O2R3T6T!K]R][a]`^^]\\WXSVMVIVBY?]>_@aCa!QmRkQiNhLiKkLmNn"},
    {0x95EC,L"Wifi Low","H^M\\R][a]`^^]\\ZYTVPVIVEX?\\>^?`AaDa!PnQlQjPhMhKjKlMn"},
    {0x95ED,L"Wifi Off","l:c5T2H2F5H8S9`<i@qFtFuDuA!+F9=AF9J3O2R4T6T>OGKQVIVBY?]>_@aCaK]O\\T^Za\\apurvuuvrup-()'')'+48(@'D)F!hMaH^I]K^OeTgUjTkQ!QlQjPhMhKjKlMnPn"},
    {0x95EE,L"Wifi Zero","NnQmRkQiNhLiKkLm"},
    {0x95EF,L"Wind","I5L5N7N:L<*<(='A*CKCOBS?U<U8T4P0L.G/C2B5D7G7!g@l@nCnGkK*K(L'O*RiRmQqNtJuFuAp;j9d:a<_>`AbB!PmUnXn\\l^j`e`a^^[[VY*Y'[(_*`U`XaYdWgUhPeNgMj"},
    {0x95F0,L"Wine","R\\V[\\X_UbOcKcD`6\\)Z'B'@);99B9K<R@WF[K\\Ko?o<r=u@v]v_u`q^oRo!IUCP@J\\JYPVTNV!@DF.W.[;]D"},
    {0x95F1,L"Wine Off","F.W.[;]DYEXHZJ\\J\\L^NaNcLcIc?`5[(Y'B'@)?-?/B1E0!up-(*'(('*(-:>9J:N<SCYK\\Ko?o<r=u@v]v_u`q^oRoR\\V[purvuuvr!FJQUJUDRAN@J"},
    {0x95F2,L"Workflow","3+.-+2+E,I/L3N9N9[<`>bAcNdOiPlRpVqhrkqnoqlrirWpRkOgNVORQPTOWN]C]@[@Y@NENHMLJMGN3K.G+!C1F2G4GCFFCG5G3F1C152351!hUjVkXkgjjgkYkWjUgUYVWYU"},
    {0x95F3,L"Worm","<C?D@F=R<Y=]BgHmNpYr]rdokkrnumuinen`l[gWkNiKeL`VYYWYVXUVXJX@T6N0E+=*3,-0*2(6';(@+D/F4G8F!;=3@0?.=.:0653;1@1E3J5P<RDRIOUOXP[S_W`[_a]d]g_gagfaiYkPjKgFaCYCSGGFBC>?="},
    {0x95F4,L"Wrap Text","q;r7o5.5+6*9+;.<o<!fRiTkXk\\i_e`]``]_Z]YZZRcSfZm]n_m`k]gdgifmdq^rYqToPkMdK.K+L*N+Q.R!IfJcG`.`+a*d+f.gGg"},
    {0x95F5,L"Wrench","Z<h.i,h*`'W(P*I1F6D=DCEH._+c+f+i.o1q4r:q=oUW\\YbXiUnQrLuCu<s5p4n5`B!V7T;T?\\G_IbIdGo=nDkKhNaR\\RRP8j5k3j1h2eLJJ>L9N5R1V/[._."},
    {0x95F6,L"X","6c6f:gNSafdgffgdfaSNf;g9f6d5a6NI;69566596;IN"},
    {0x95F7,L"Youtube","DZF\\I\\[Q\\O\\LIAF@EADC!JIRNJS!)b+e/h>jXkejogqesbuUuDs9p6l4X2>214.5+7):'D'T!/`.T.H/=1;>9Q8k:m<nEoPm_kbXd>d1b"},
    {0x95F8,L"Zap Off","M<N?Q?T=Y,X)V'S'P(F3G7I8K7P2!kJeReUfVjVqNrJpFnDkD[DXFXHZJ!rvusup-(*'(('*(-:?,N*R,V.X1YKYDoDrEtHvLu^bpu!NSKR1R?D!LkQZPUY^"},
    {0x95F9,L"Zoom In","+P-V2_6c?iEjPjVi_dmrprrpqld_iVjPjEi?c6[/V-P+E+?-62/:,@*J!3B7:>5B3K1S3[7a>bBdKbS^[WaSbKdBb:^5W3S1K!HXLXNWNNWNYKWHNGN?K<H?GG?H<K?NGNGU"},
    {0x95FA,L"Zoom Out","*K,V/[6c;fEjKkVi_dmrprrpqld_iVjPkJi@c6[/Q+J*@,:/26/;+E!2F5>7:>5F2O2W5^:a>dFdOaW[^WaOdFd>a7[5W2O!XMXIUG@G=H<K=M@NUN"},
};

static_assert(std::size(lucide)==1531);
static const char* vectorIcon(wchar_t code) {
    return code>=0x9000 && code<0x9000+std::size(lucide) ? lucide[code-0x9000].outline : nullptr;
}
// Coordinates are ASCII pairs on an 86.4 unit square. ! separates closed contours.
template<class F> static void contours(const char* path,F emit) {
    while(*path) {
        auto start=path;
        while(*path && *path!='!') ++path;
        if(path-start>=6) emit(start,path);
        if(*path) ++path;
    }
}

static constexpr NamedGlyph gallery[]={
    {0xE8B7,L"Folder"},{0xE8A5,L"Document"},{0xE768,L"Play"},{0xE7F4,L"TVMonitor"},
    {0xE91B,L"Photo"},{0xE722,L"Camera"},{0xE8B9,L"Picture"},{0xE7C3,L"Page"},
    {0xE786,L"Slideshow"},{0xE7EE,L"Other User"},{0xE8F1,L"Library"},{0xE7B8,L"Package"},
    {0xE7B5,L"Setlock Screen"},{0xE8D4,L"Contact2"},{0xE77B,L"Contact"},{0xE805,L"Walk"},
    {0xE8A7,L"Open In New Window"},{0xEB9F,L"Photo2"},{0xE7C1,L"Flag"},{0xE72E,L"Lock"},
    {0xE7C5,L"Browse Photos"},{0xE8F9,L"Switch Apps"},{0xE715,L"Mail"},{0xE719,L"Shop"},
    {0xE774,L"Globe"},{0xE8F4,L"New Folder"},{0xE706,L"Brightness"},{0xE7BF,L"Shopping Cart"},
    {0xE753,L"Cloud"},{0xE7C8,L"Record"},{0xE8B1,L"Shuffle"},{0xE8A1,L"Preview Link"},
    {0xE716,L"People"},{0xE8A0,L"Open Pane"},{0xE943,L"Code"},{0xE923,L"Chrome Restore"},
    {0xE7F8,L"Device Laptop No Pic"},{0xE7F1,L"SDCard"},{0xE787,L"Calendar"},{0xE707,L"Map Pin"},
    {0xE713,L"Settings"},{0xE734,L"Favorite Star"},{0xE8D7,L"Permissions"},{0xECA5,L"Tiles"},
    {0xE9D9,L"Diagnostic"},{0xE8D2,L"Font"},{0xE8F3,L"Post Update"},{0xE930,L"Completed"},
    {0xE8B5,L"Import"},{0xE8C8,L"Copy"},{0xE8EF,L"Calculator"},{0xE82D,L"Dictionary"},
    {0xE8C3,L"Read"},{0xE789,L"Megaphone"},{0xE7C4,L"Task View"},{0xE8F2,L"Chat Bubbles"},
    {0xE9CA,L"Frigid"},{0xE80F,L"Home"},{0xE8FB,L"Accept"},{0xF78C,L"Accept Medium"},
    {0xE81F,L"Accident"},{0xEA8E,L"Accident Solid"},{0xE910,L"Accounts"},{0xE91C,L"Action Center"},
    {0xEA21,L"Action Center Asterisk"},{0xED0D,L"Action Center Mirrored"},{0xE7E7,L"Action Center Notification"},{0xED0C,L"Action Center Notification Mirrored"},
    {0xEE79,L"Action Center Quiet"},{0xEE7A,L"Action Center Quiet Notification"},{0xF277,L"Action Framework"},{0xE710,L"Add"},
    {0xF8AA,L"Add Bold"},{0xE8FA,L"Add Friend"},{0xF7B7,L"Add New Line"},{0xF7B8,L"Add New Line Fill"},
    {0xE836,L"Add Remote Device"},{0xECC4,L"Add Surface Hub"},{0xECC8,L"Add To"},{0xEBD2,L"Adjust Hologram"},
    {0xE7EF,L"Admin"},{0xF03E,L"Advanced Paste"},{0xF54C,L"Agents"},{0xE709,L"Airplane"},
    {0xEB4C,L"Airplane Solid"},{0xF6C5,L"Alert Urgent"},{0xE8E3,L"Align Center"},{0xE8E4,L"Align Left"},
    {0xE8E2,L"Align Right"},{0xE71D,L"All Apps"},{0xEA40,L"All Apps Mirrored"},{0xE924,L"Annotation"},
    {0xECAA,L"App Icon Default"},{0xF0EF,L"Application Guard"},{0xED35,L"Apps"},{0xE9D2,L"Area Chart"},
    {0xF0AE,L"Arrow Down8"},{0xE9E3,L"Arrow Expand"},{0xF0B0,L"Arrow Left8"},{0xF0AF,L"Arrow Right8"},
    {0xF0AD,L"Arrow Up8"},{0xE799,L"Aspect Ratio"},{0xEA38,L"Asterisk"},{0xEDAD,L"Asterisk Badge12"},
    {0xE723,L"Attach"},{0xE8A2,L"Attach Camera"},{0xE8D6,L"Audio"},{0xE72B,L"Back"},
    {0xF0D2,L"Back Mirrored"},{0xF8AC,L"Back Solid Bold"},{0xE750,L"Back Space QWERTY"},{0xEB96,L"Back Space QWERTYLg"},
    {0xE926,L"Back Space QWERTYMd"},{0xE925,L"Back Space QWERTYSm"},{0xE73F,L"Back To Window"},{0xEF1F,L"Background Toggle"},
    {0xEC1B,L"Badge"},{0xECB9,L"Band Battery0"},{0xECBA,L"Band Battery1"},{0xECBB,L"Band Battery2"},
    {0xECBC,L"Band Battery3"},{0xECBD,L"Band Battery4"},{0xECBE,L"Band Battery5"},{0xECBF,L"Band Battery6"},
    {0xE825,L"Bank"},{0xEC5A,L"Barcode Scanner"},{0xE85A,L"Battery Charging0"},{0xE85B,L"Battery Charging1"},
    {0xEA93,L"Battery Charging10"},{0xE85C,L"Battery Charging2"},{0xE85D,L"Battery Charging3"},{0xE85E,L"Battery Charging4"},
    {0xE85F,L"Battery Charging5"},{0xE860,L"Battery Charging6"},{0xE861,L"Battery Charging7"},{0xE862,L"Battery Charging8"},
    {0xE83E,L"Battery Charging9"},{0xF432,L"Battery Saver"},{0xE863,L"Battery Saver0"},{0xE864,L"Battery Saver1"},
    {0xEA95,L"Battery Saver10"},{0xE865,L"Battery Saver2"},{0xE866,L"Battery Saver3"},{0xE867,L"Battery Saver4"},
    {0xE868,L"Battery Saver5"},{0xE869,L"Battery Saver6"},{0xE86A,L"Battery Saver7"},{0xE86B,L"Battery Saver8"},
    {0xEA94,L"Battery Saver9"},{0xE996,L"Battery Unknown"},{0xEB1A,L"Battery Unknown Charging"},{0xE850,L"Battery0"},
    {0xE851,L"Battery1"},{0xE83F,L"Battery10"},{0xE852,L"Battery2"},{0xE853,L"Battery3"},
    {0xE854,L"Battery4"},{0xE855,L"Battery5"},{0xE856,L"Battery6"},{0xE857,L"Battery7"},
    {0xE858,L"Battery8"},{0xE859,L"Battery9"},{0xF196,L"Beaker"},{0xEA24,L"Beta"},
    {0xE9AA,L"Bidi Ltr"},{0xE9AB,L"Bidi Rtl"},{0xE8F8,L"Block Contact"},{0xE733,L"Blocked"},
    {0xECE4,L"Blocked2"},{0xF08C,L"Blue Light"},{0xE702,L"Bluetooth"},{0xEC80,L"Body Cam"},
    {0xE8DD,L"Bold"},{0xE8A4,L"Bookmarks"},{0xEA41,L"Bookmarks Mirrored"},{0xEA99,L"Broom"},
    {0xEDA8,L"Brush Size"},{0xEBE8,L"Bug"},{0xEC0B,L"Building Energy"},{0xE8FD,L"Bulleted List"},
    {0xEA42,L"Bulleted List Mirrored"},{0xF2C7,L"Bulleted List2"},{0xF2C8,L"Bulleted List2Mirrored"},{0xF272,L"Bullseye"},
    {0xF10C,L"Bumper Left"},{0xF10D,L"Bumper Right"},{0xE806,L"Bus"},{0xEB47,L"Bus Solid"},
    {0xF093,L"Button A"},{0xF094,L"Button B"},{0xEDE3,L"Button Menu"},{0xEECA,L"Button View2"},
    {0xF096,L"Button X"},{0xF095,L"Button Y"},{0xEC32,L"Cafe"},{0xE948,L"Calculator Addition"},
    {0xE94F,L"Calculator Backspace"},{0xE94A,L"Calculator Divide"},{0xE94E,L"Calculator Equal To"},{0xE947,L"Calculator Multiply"},
    {0xE94D,L"Calculator Negate"},{0xE94C,L"Calculator Percentage"},{0xE94B,L"Calculator Squareroot"},{0xE949,L"Calculator Subtract"},
    {0xE8BF,L"Calendar Day"},{0xED28,L"Calendar Mirrored"},{0xE8F5,L"Calendar Reply"},{0xEA89,L"Calendar Solid"},
    {0xE8C0,L"Calendar Week"},{0xE80B,L"Call Control"},{0xE87A,L"Call Forward International"},{0xEA43,L"Call Forward International Mirrored"},
    {0xE87B,L"Call Forward Roaming"},{0xEA44,L"Call Forward Roaming Mirrored"},{0xE7F2,L"Call Forwarding"},{0xEA97,L"Call Forwarding Mirrored"},
    {0xF0C7,L"Calligraphy Fill"},{0xEDFB,L"Calligraphy Pen"},{0xECAD,L"Calories"},{0xF2C1,L"Camera Arrow Up"},
    {0xE711,L"Cancel"},{0xF78A,L"Cancel Medium"},{0xE8BA,L"Caption"},{0xEE51,L"Capture Record"},
    {0xE804,L"Car"},{0xF169,L"Caret Bottom Right Solid Center8"},{0xEDDC,L"Caret Down Solid8"},{0xEDD8,L"Caret Down8"},
    {0xEDD9,L"Caret Left Solid8"},{0xEDD5,L"Caret Left8"},{0xEDDA,L"Caret Right Solid8"},{0xEDD6,L"Caret Right8"},
    {0xF08E,L"Caret Solid Down"},{0xF08D,L"Caret Solid Left"},{0xF08F,L"Caret Solid Right"},{0xF090,L"Caret Solid Up"},
    {0xEDDB,L"Caret Up Solid8"},{0xEDD7,L"Caret Up8"},{0xEC59,L"Cash Drawer"},{0xE7F0,L"CC"},
    {0xEABB,L"Cell Flow Vertical"},{0xE8EA,L"Cell Phone"},{0xEB95,L"Certificate"},{0xF17F,L"Character Appearance"},
    {0xE8C1,L"Characters"},{0xF429,L"Chat Add"},{0xEAB7,L"Chat Sparkle"},{0xE9D5,L"Check List"},
    {0xE73E,L"Check Mark"},{0xE739,L"Checkbox"},{0xE73A,L"Checkbox Composite"},{0xE73D,L"Checkbox Composite Reversed"},
    {0xF16C,L"Checkbox Composite14"},{0xE73B,L"Checkbox Fill"},{0xE73C,L"Checkbox Indeterminate"},{0xF16E,L"Checkbox Indeterminate Combo"},
    {0xF16D,L"Checkbox Indeterminate Combo14"},{0xF16B,L"Checkbox14"},{0xF0B5,L"Checklist Mirrored"},{0xF5B5,L"Chess"},
    {0xE70D,L"Chevron Down"},{0xE972,L"Chevron Down Med"},{0xE96E,L"Chevron Down Small"},{0xE76B,L"Chevron Left"},
    {0xE973,L"Chevron Left Med"},{0xE96F,L"Chevron Left Small"},{0xF743,L"Chevron Left20"},{0xF744,L"Chevron Left32"},
    {0xE76C,L"Chevron Right"},{0xE974,L"Chevron Right Med"},{0xE970,L"Chevron Right Small"},{0xF745,L"Chevron Right20"},
    {0xF746,L"Chevron Right32"},{0xE70E,L"Chevron Up"},{0xE971,L"Chevron Up Med"},{0xE96D,L"Chevron Up Small"},
    {0xE989,L"Chinese Bo Po Mo Fo"},{0xE981,L"Chinese Changjie"},{0xE98A,L"Chinese Pinyin"},{0xF111,L"Chinese Punctuation"},
    {0xE984,L"Chinese Quick"},{0xEF40,L"Chip Card Credit Card Reader"},{0xE931,L"Chrome Annotate"},{0xF0F9,L"Chrome Annotate Contrast"},
    {0xE830,L"Chrome Back"},{0xF0D5,L"Chrome Back Contrast"},{0xF0D6,L"Chrome Back Contrast Mirrored"},{0xEA47,L"Chrome Back Mirrored"},
    {0xE92C,L"Chrome Back To Window"},{0xF0D7,L"Chrome Back To Window Contrast"},{0xE8BB,L"Chrome Close"},{0xEF2C,L"Chrome Close Contrast"},
    {0xE92D,L"Chrome Full Screen"},{0xF0D8,L"Chrome Full Screen Contrast"},{0xE922,L"Chrome Maximize"},{0xEF2E,L"Chrome Maximize Contrast"},
    {0xE921,L"Chrome Minimize"},{0xEF2D,L"Chrome Minimize Contrast"},{0xEF2F,L"Chrome Restore Contrast"},{0xF1CB,L"Chrome Switch"},
    {0xF1CC,L"Chrome Switch Contast"},{0xF69E,L"CHTLanguage Bar"},{0xEA07,L"Cinematic Framing"},{0xEA3B,L"Circle Fill"},
    {0xEDB0,L"Circle Fill Badge12"},{0xF2D9,L"Circle Pause"},{0xEA3A,L"Circle Ring"},{0xEDAF,L"Circle Ring Badge12"},
    {0xF63C,L"Circle Shape Solid"},{0xEC06,L"City Next"},{0xEC07,L"City Next2"},{0xE894,L"Clear"},
    {0xED62,L"Clear All Ink"},{0xEF19,L"Clear All Ink Mirrored"},{0xECF6,L"Clear Clipboard"},{0xE8E6,L"Clear Selection"},
    {0xEA48,L"Clear Selection Mirrored"},{0xE8B0,L"Click"},{0xF8AF,L"Click Solid"},{0xF8B3,L"Clicked Out Loud Solid Bold"},
    {0xEB1D,L"Clickto Do"},{0xEB19,L"Clickto Do Off"},{0xF0E3,L"Clipboard List"},{0xF0E4,L"Clipboard List Mirrored"},
    {0xF406,L"Clipping Tool"},{0xE917,L"Clock"},{0xED6A,L"Close Foreground"},{0xE89F,L"Close Pane"},
    {0xEA49,L"Close Pane Mirrored"},{0xF15F,L"Closed Captions International"},{0xEBD3,L"Cloud Download"},{0xEC9C,L"Cloud Not Synced"},
    {0xEDA6,L"Cloud Printer"},{0xEDE4,L"Cloud Search"},{0xF165,L"Collapse Content"},{0xF166,L"Collapse Content Single"},
    {0xF57B,L"Collate Landscape"},{0xF5AC,L"Collate Landscape Separated"},{0xF57C,L"Collate Portrait"},{0xF57D,L"Collate Portrait Separated"},
    {0xE790,L"Color"},{0xF570,L"Color Off"},{0xF354,L"Color Solid"},{0xE9AD,L"Comma Key"},
    {0xE756,L"Command Prompt"},{0xE90A,L"Comment"},{0xE95A,L"Communications"},{0xEC64,L"Companion App"},
    {0xED5D,L"Companion Device Framework"},{0xEC61,L"Completed Solid"},{0xE950,L"Component"},{0xF6A9,L"Compose Mode"},
    {0xE703,L"Connect"},{0xED5C,L"Connect App"},{0xF0B9,L"Connected"},{0xE822,L"Construction"},
    {0xE98F,L"Construction Cone"},{0xEA8D,L"Construction Solid"},{0xE779,L"Contact Info"},{0xEA4A,L"Contact Info Mirrored"},
    {0xE8CF,L"Contact Presence"},{0xEA8C,L"Contact Solid"},{0xE7A1,L"Contrast"},{0xF8B4,L"Copilot Voice"},
    {0xF413,L"Copy To"},{0xEC08,L"Courthouse"},{0xEEA1,L"CPU"},{0xEFFF,L"CRMSchedule Reports"},
    {0xE7A8,L"Crop"},{0xF3E7,L"Ctrl Spatial Left"},{0xF11B,L"Ctrl Spatial Right"},{0xF2AE,L"Cube With Dashed Outline"},
    {0xE8C6,L"Cut"},{0xE9AE,L"Dash Key"},{0xE791,L"Data Sense"},{0xE7A5,L"Data Sense Bar"},
    {0xEC92,L"Date Time"},{0xEE93,L"Date Time Mirrored"},{0xF405,L"Decline Call"},{0xF080,L"Default APN"},
    {0xF08A,L"Defender App"},{0xE83D,L"Defender App"},{0xF0FB,L"Defender Badge12"},{0xE74D,L"Delete"},
    {0xF7AF,L"Delete Lines"},{0xF7B0,L"Delete Lines Fill"},{0xF7AD,L"Delete Word"},{0xF7AE,L"Delete Word Fill"},
    {0xF785,L"Delivery Optimization"},{0xEB3C,L"Design"},{0xEAC7,L"Desktop Leaf Two"},{0xF103,L"Detachable PC"},
    {0xECC5,L"Dev Update"},{0xEC7A,L"Developer Tools"},{0xEBDE,L"Device Discovery"},{0xE7F7,L"Device Laptop Pic"},
    {0xE7FA,L"Device Monitor Left Pic"},{0xE7FB,L"Device Monitor No Pic"},{0xE7F9,L"Device Monitor Right Pic"},{0xE772,L"Devices"},
    {0xE975,L"Devices2"},{0xEA6C,L"Devices3"},{0xEB66,L"Devices4"},{0xF156,L"Dial Shape1"},
    {0xF157,L"Dial Shape2"},{0xF158,L"Dial Shape3"},{0xF159,L"Dial Shape4"},{0xE83C,L"Dial Up"},
    {0xF146,L"Dial1"},{0xF14F,L"Dial10"},{0xF150,L"Dial11"},{0xF151,L"Dial12"},
    {0xF152,L"Dial13"},{0xF153,L"Dial14"},{0xF154,L"Dial15"},{0xF155,L"Dial16"},
    {0xF147,L"Dial2"},{0xF148,L"Dial3"},{0xF149,L"Dial4"},{0xF14A,L"Dial5"},
    {0xF14B,L"Dial6"},{0xF14C,L"Dial7"},{0xF14D,L"Dial8"},{0xF14E,L"Dial9"},
    {0xE75F,L"Dialpad"},{0xE82E,L"Dictionary Add"},{0xEBC3,L"Dictionary Cloud"},{0xE83B,L"Direct Access"},
    {0xE8F0,L"Directions"},{0xE8D8,L"Disable Updates"},{0xEA14,L"Disconnect Display"},{0xE8CD,L"Disconnect Drive"},
    {0xE8E0,L"Dislike"},{0xF3C0,L"Dislike Solid"},{0xE951,L"DMC"},{0xE952,L"Dock"},
    {0xE90E,L"Dock Bottom"},{0xE90C,L"Dock Left"},{0xEA4C,L"Dock Left Mirrored"},{0xE90D,L"Dock Right"},
    {0xEA4B,L"Dock Right Mirrored"},{0xF28B,L"Document Approval"},{0xEFDA,L"Document Management"},{0xF085,L"Double Pinyin"},
    {0xE74B,L"Down"},{0xE84A,L"Down Shift Key"},{0xE896,L"Download"},{0xE826,L"Download Map"},
    {0xF10E,L"Dpad"},{0xEC87,L"Draw"},{0xEC88,L"Draw Solid"},{0xE7EC,L"Driving Mode"},
    {0xEB42,L"Drop"},{0xEE4D,L"Dual Screen2"},{0xE911,L"Dull Sound"},{0xE9AF,L"Dull Sound Key"},
    {0xF57E,L"Duplex Landscape One Sided"},{0xF57F,L"Duplex Landscape One Sided Mirrored"},{0xF580,L"Duplex Landscape Two Sided Long Edge"},{0xF581,L"Duplex Landscape Two Sided Long Edge Mirrored"},
    {0xF582,L"Duplex Landscape Two Sided Short Edge"},{0xF583,L"Duplex Landscape Two Sided Short Edge Mirrored"},{0xF584,L"Duplex Portrait One Sided"},{0xF585,L"Duplex Portrait One Sided Mirrored"},
    {0xF586,L"Duplex Portrait Two Sided Long Edge"},{0xF587,L"Duplex Portrait Two Sided Long Edge Mirrored"},{0xF588,L"Duplex Portrait Two Sided Short Edge"},{0xF589,L"Duplex Portrait Two Sided Short Edge Mirrored"},
    {0xF439,L"Dynamic Lock"},{0xF61B,L"e SIM"},{0xF61E,L"e SIMBusy"},{0xF61D,L"e SIMLocked"},
    {0xF61C,L"e SIMNo Profile"},{0xF270,L"Ear"},{0xF4C0,L"Earbud"},{0xF27C,L"Earbudsingle"},
    {0xE776,L"Ease Of Access"},{0xE70F,L"Edit"},{0xEB7E,L"Edit Mirrored"},{0xE7BE,L"Education"},
    {0xF7BB,L"Education Icon"},{0xE794,L"Effects"},{0xF847,L"Eject"},{0xE731,L"EMI"},
    {0xE899,L"Emoji"},{0xEAD5,L"Emoji Brush"},{0xEAAA,L"Emoji Edit"},{0xED5B,L"Emoji Swatch"},
    {0xED55,L"Emoji Tab Celebration Objects"},{0xED5A,L"Emoji Tab Favorites"},{0xED56,L"Emoji Tab Food Plants"},{0xF6BA,L"Emoji Tab More Symbols"},
    {0xED53,L"Emoji Tab People"},{0xED54,L"Emoji Tab Smiles Animals"},{0xED58,L"Emoji Tab Symbols"},{0xED59,L"Emoji Tab Text Smiles"},
    {0xED57,L"Emoji Tab Transit Places"},{0xE76E,L"Emoji2"},{0xF160,L"Emoji3"},{0xF353,L"Emoji4"},
    {0xEAD4,L"Emojiplay"},{0xE81B,L"End Point"},{0xEB4B,L"End Point Solid"},{0xF110,L"English Punctuation"},
    {0xE9E9,L"Equalizer"},{0xE75C,L"Erase Tool"},{0xE82B,L"Erase Tool Fill"},{0xE82C,L"Erase Tool Fill2"},
    {0xE783,L"Error"},{0xEA39,L"Error Badge"},{0xEDAE,L"Error Badge12"},{0xE839,L"Ethernet"},
    {0xEAA4,L"Ethernet Ani1"},{0xEB55,L"Ethernet Error"},{0xF8CC,L"Ethernet VPN"},{0xEB56,L"Ethernet Warning"},
    {0xF763,L"Event12"},{0xE976,L"Expand Tile"},{0xEA4E,L"Expand Tile Mirrored"},{0xF8A6,L"Exploit Protection"},
    {0xF259,L"Exploit Protection Settings"},{0xECCD,L"Explore Content"},{0xF164,L"Explore Content Single"},{0xEDE1,L"Export"},
    {0xEDE2,L"Export Mirrored"},{0xF6B8,L"Expressive Input Entry"},{0xF19D,L"Eye Gaze"},{0xEAD6,L"Eye Tracking"},
    {0xEAD7,L"Eye Tracking Text"},{0xEF3C,L"Eyedropper"},{0xEBDA,L"Family"},{0xEB9D,L"Fast Forward"},
    {0xE737,L"Favicon"},{0xEC6C,L"Favicon2"},{0xE728,L"Favorite List"},{0xE735,L"Favorite Star Fill"},
    {0xED15,L"Feedback"},{0xE939,L"Feedback App"},{0xE7E3,L"Ferry"},{0xEB48,L"Ferry Solid"},
    {0xEE7E,L"FIDOPasskey"},{0xEC50,L"File Explorer"},{0xEC51,L"File Explorer App"},{0xE71C,L"Filter"},
    {0xF40B,L"Find My Phone"},{0xED5F,L"Finger Inking"},{0xE928,L"Fingerprint"},{0xE9A6,L"Fit Page"},
    {0xE754,L"Flashlight"},{0xE935,L"Flick Down"},{0xE937,L"Flick Left"},{0xE938,L"Flick Right"},
    {0xE936,L"Flick Up"},{0xEF90,L"Flow"},{0xE8D5,L"Folder Fill"},{0xF12B,L"Folder Horizontal"},
    {0xF2CE,L"Folder List"},{0xE838,L"Folder Open"},{0xEE1A,L"Folder Search"},{0xF89A,L"Folder Select"},
    {0xE8D3,L"Font Color"},{0xE8E7,L"Font Decrease"},{0xE8E8,L"Font Increase"},{0xE8E9,L"Font Size"},
    {0xEC34,L"Format Text"},{0xE72A,L"Forward"},{0xEAC2,L"Forward Call"},{0xF0D3,L"Forward Mirrored"},
    {0xE9AC,L"Forward Sm"},{0xF8AD,L"Forward Solid Bold"},{0xE908,L"Four Bars"},{0xF408,L"Free Form Clipping"},
    {0xE97F,L"Full Alpha"},{0xEE45,L"Full Alpha Private Mode"},{0xE91F,L"Full Circle Mask"},{0xE986,L"Full Hiragana"},
    {0xEE41,L"Full Hiragana Private Mode"},{0xE987,L"Full Katakana"},{0xEE42,L"Full Katakana Private Mode"},{0xE740,L"Full Screen"},
    {0xF1A2,L"Full View"},{0xF741,L"Full20"},{0xF5EF,L"Fuzzy Reading"},{0xE7FC,L"Game"},
    {0xE967,L"Game Console"},{0xEB77,L"Gateway Router"},{0xEB3B,L"Generic App"},{0xEE6F,L"Generic Scan"},
    {0xEA6B,L"Get Help App"},{0xF4A9,L"GIF"},{0xF133,L"Giftbox Open"},{0xEB25,L"Glasses2"},
    {0xE700,L"Global Nav Button"},{0xF49A,L"Globe2"},{0xE8AD,L"Go"},{0xEA4F,L"Go Mirrored"},
    {0xF716,L"Go To Message"},{0xE8FC,L"Go To Start"},{0xE8D1,L"Goto Today"},{0xF53F,L"Grammar Options"},
    {0xF0E2,L"Grid View"},{0xF232,L"Grid View Small"},{0xF207,L"Gridview Group"},{0xE76F,L"Gripper Bar Horizontal"},
    {0xE784,L"Gripper Bar Vertical"},{0xE788,L"Gripper Resize"},{0xEA50,L"Gripper Resize Mirrored"},{0xE75E,L"Gripper Tool"},
    {0xEC09,L"Groceries"},{0xE902,L"Group"},{0xF168,L"Group List"},{0xEE57,L"Guest User"},
    {0xE97E,L"Half Alpha"},{0xEE43,L"Half Alpha Private Mode"},{0xE9B0,L"Half Dull Sound"},{0xE988,L"Half Katakana"},
    {0xEE44,L"Half Katakana Private Mode"},{0xE7C6,L"Half Star Left"},{0xE7C7,L"Half Star Right"},{0xE929,L"Handwriting"},
    {0xF742,L"Handwriting20"},{0xE778,L"Hang Up"},{0xEDA2,L"Hard Drive"},{0xF191,L"Headless Device"},
    {0xE7F6,L"Headphone"},{0xED30,L"Headphone0"},{0xED31,L"Headphone1"},{0xED32,L"Headphone2"},
    {0xED33,L"Headphone3"},{0xE95B,L"Headset"},{0xE95E,L"Health"},{0xF27F,L"Hearing Aid"},
    {0xEB51,L"Heart"},{0xEA92,L"Heart Broken"},{0xEB52,L"Heart Fill"},{0xE897,L"Help"},
    {0xEA51,L"Help Mirrored"},{0xED1A,L"Hide"},{0xE8C5,L"Hide Bcc"},{0xE7E6,L"Highlight"},
    {0xE891,L"Highlight Fill"},{0xE82A,L"Highlight Fill2"},{0xE81C,L"History"},{0xF119,L"HMD"},
    {0xF597,L"Hole Punch Landscape Bottom"},{0xF594,L"Hole Punch Landscape Left"},{0xF595,L"Hole Punch Landscape Right"},{0xF596,L"Hole Punch Landscape Top"},
    {0xF58F,L"Hole Punch Off"},{0xF593,L"Hole Punch Portrait Bottom"},{0xF590,L"Hole Punch Portrait Left"},{0xF591,L"Hole Punch Portrait Right"},
    {0xF592,L"Hole Punch Portrait Top"},{0xEC94,L"Holo Lens"},{0xF4BF,L"Holo Lens Selected"},{0xEC26,L"Home Group"},
    {0xEA8A,L"Home Solid"},{0xE7FD,L"Horizontal Tab Key"},{0xF461,L"HWPInsert"},{0xF460,L"HWPJoin"},
    {0xF465,L"HWPNew Line"},{0xF466,L"HWPOverwrite"},{0xF463,L"HWPScratch Out"},{0xF464,L"HWPSplit"},
    {0xF462,L"HWPStrike Through"},{0xE933,L"IBeam"},{0xE934,L"IBeam Outline"},{0xF427,L"IDBadge"},
    {0xEE71,L"Image Export"},{0xE8B6,L"Import All"},{0xEA53,L"Import All Mirrored"},{0xEA52,L"Import Mirrored"},
    {0xE8C9,L"Important"},{0xEDB1,L"Important Badge12"},{0xE727,L"In Private"},{0xE814,L"Incident Triangle"},
    {0xE77E,L"Incoming Call"},{0xE946,L"Info"},{0xF167,L"Info Solid"},{0xEA1F,L"Info2"},
    {0xED65,L"Inking Caret"},{0xED67,L"Inking Color Fill"},{0xED66,L"Inking Color Outline"},{0xE76D,L"Inking Tool"},
    {0xE88F,L"Inking Tool Fill"},{0xE829,L"Inking Tool Fill2"},{0xE961,L"Input"},{0xEC24,L"Insider Hub App"},
    {0xF7B1,L"Instert Words"},{0xF7B2,L"Instert Words Fill"},{0xF404,L"Interactive Dashboard"},{0xE704,L"Internet Sharing"},
    {0xF22C,L"IOT"},{0xE8DB,L"Italic"},{0xE985,L"Japanese"},{0xF7B3,L"Join Words"},
    {0xF7B4,L"Join Words Fill"},{0xE87C,L"Jpn Romanji"},{0xE87D,L"Jpn Romanji Lock"},{0xE87E,L"Jpn Romanji Shift"},
    {0xE87F,L"Jpn Romanji Shift Lock"},{0xE980,L"Key12On"},{0xED39,L"Keyboard Brightness High"},{0xED3A,L"Keyboard Brightness Low"},
    {0xE765,L"Keyboard Classic"},{0xE92F,L"Keyboard Dismiss"},{0xF26B,L"Keyboard Dock"},{0xEC31,L"Keyboard Full"},
    {0xF20C,L"Keyboard Left Aligned"},{0xF26D,L"Keyboard Left Dock"},{0xE763,L"Keyboard Left Handed"},{0xF260,L"Keyboard Narrow"},
    {0xED4C,L"Keyboard One Handed"},{0xF20D,L"Keyboard Right Aligned"},{0xF26E,L"Keyboard Right Dock"},{0xE764,L"Keyboard Right Handed"},
    {0xF210,L"Keyboard Settings"},{0xEDA7,L"Keyboard Shortcut"},{0xE766,L"Keyboard Split"},{0xE92E,L"Keyboard Standard"},
    {0xF26C,L"Keyboard Undock"},{0xF261,L"Keyboard12Key"},{0xF73D,L"Keyboardsettings20"},{0xF712,L"Kiosk"},
    {0xF000,L"Knowledge Article"},{0xE97D,L"Korean"},{0xE932,L"Label"},{0xEF6B,L"Landscape Orientation"},
    {0xF56F,L"Landscape Orientation Mirrored"},{0xE7DE,L"Lang JPN"},{0xE88D,L"Language Chs"},{0xE88C,L"Language Cht"},
    {0xEC45,L"Language Jpn"},{0xE88B,L"Language Kor"},{0xF552,L"Laptop Secure"},{0xEC76,L"Laptop Selected"},
    {0xF12A,L"Large Erase"},{0xF1BE,L"Lasso"},{0xF1B9,L"Lasso Sparkle"},{0xE8BE,L"Leaf"},
    {0xF1E8,L"Leaf Two"},{0xF7DB,L"Learning Tools"},{0xE89B,L"Leave Chat"},{0xEA54,L"Leave Chat Mirrored"},
    {0xE781,L"LEDLight"},{0xEC52,L"Left Arrow Key Time0"},{0xE9B2,L"Left Double Quote"},{0xE848,L"Left Quote"},
    {0xF108,L"Left Stick"},{0xF180,L"Lexicon"},{0xE793,L"Light"},{0xEA80,L"Lightbulb"},
    {0xE945,L"Lightning Bolt"},{0xE8E1,L"Like"},{0xE8DF,L"Like Dislike"},{0xF3BF,L"Like Solid"},
    {0xEF3D,L"Line Display"},{0xE71B,L"Link"},{0xEA37,L"List"},{0xEA55,L"List Mirrored"},
    {0xEAD8,L"Live Captions Sparkle"},{0xF2B7,L"Locale Language"},{0xE81D,L"Location"},{0xEBDB,L"Lock Feedback"},
    {0xEE65,L"Lock Screen Glance"},{0xEE3F,L"Lockscreen Desktop"},{0xEC8A,L"Lower Brightness"},{0xEC5C,L"Mag Stripe Reader"},
    {0xEDB3,L"Mail Badge12"},{0xE8A8,L"Mail Fill"},{0xE89C,L"Mail Forward"},{0xEA56,L"Mail Forward Mirrored"},
    {0xE8CA,L"Mail Reply"},{0xE8C2,L"Mail Reply All"},{0xEA58,L"Mail Reply All Mirrored"},{0xEA57,L"Mail Reply Mirrored"},
    {0xE912,L"Manage"},{0xE813,L"Map Compass Bottom"},{0xE812,L"Map Compass Top"},{0xE816,L"Map Directions"},
    {0xE8CE,L"Map Drive"},{0xE81E,L"Map Layers"},{0xE7B7,L"Map Pin2"},{0xED64,L"Marker"},
    {0xEAFC,L"Market"},{0xEF42,L"Market Down"},{0xEF20,L"Marquee"},{0xED6B,L"Maximize Foreground"},
    {0xEA69,L"Media"},{0xE965,L"Media Storage Tower"},{0xE77C,L"Memo"},{0xEA3C,L"Merge Call"},
    {0xE8BD,L"Message"},{0xEC72,L"Mic Clipping"},{0xEC56,L"Mic Error"},{0xF47F,L"Mic Location Combo"},
    {0xEC54,L"Mic Off"},{0xF781,L"Mic Off2"},{0xEC71,L"Mic On"},{0xEC55,L"Mic Sleep"},
    {0xE720,L"Microphone"},{0xF12E,L"Microphone Listening"},{0xF8B1,L"Microphone Solid Bold"},{0xEE49,L"Mini Contract2Mirrored"},
    {0xE93A,L"Mini Expand"},{0xEE47,L"Mini Expand2Mirrored"},{0xED6C,L"Minimize Foreground"},{0xEC16,L"Miracast Logo Large"},
    {0xEC15,L"Miracast Logo Small"},{0xF4C3,L"Mix Volumes"},{0xEA0D,L"Mixed Media Badge"},{0xEC42,L"Mob Action Center"},
    {0xEC40,L"Mob Airplane"},{0xEBAB,L"Mob Battery Charging0"},{0xEBAC,L"Mob Battery Charging1"},{0xEBB5,L"Mob Battery Charging10"},
    {0xEBAD,L"Mob Battery Charging2"},{0xEBAE,L"Mob Battery Charging3"},{0xEBAF,L"Mob Battery Charging4"},{0xEBB0,L"Mob Battery Charging5"},
    {0xEBB1,L"Mob Battery Charging6"},{0xEBB2,L"Mob Battery Charging7"},{0xEBB3,L"Mob Battery Charging8"},{0xEBB4,L"Mob Battery Charging9"},
    {0xEBB6,L"Mob Battery Saver0"},{0xEBB7,L"Mob Battery Saver1"},{0xEBC0,L"Mob Battery Saver10"},{0xEBB8,L"Mob Battery Saver2"},
    {0xEBB9,L"Mob Battery Saver3"},{0xEBBA,L"Mob Battery Saver4"},{0xEBBB,L"Mob Battery Saver5"},{0xEBBC,L"Mob Battery Saver6"},
    {0xEBBD,L"Mob Battery Saver7"},{0xEBBE,L"Mob Battery Saver8"},{0xEBBF,L"Mob Battery Saver9"},{0xEC02,L"Mob Battery Unknown"},
    {0xEB17,L"Mob Battery Unknown Charging"},{0xEBA0,L"Mob Battery0"},{0xEBA1,L"Mob Battery1"},{0xEBAA,L"Mob Battery10"},
    {0xEBA2,L"Mob Battery2"},{0xEBA3,L"Mob Battery3"},{0xEBA4,L"Mob Battery4"},{0xEBA5,L"Mob Battery5"},
    {0xEBA6,L"Mob Battery6"},{0xEBA7,L"Mob Battery7"},{0xEBA8,L"Mob Battery8"},{0xEBA9,L"Mob Battery9"},
    {0xEC41,L"Mob Bluetooth"},{0xEC7E,L"Mob Call Forwarding"},{0xEC7F,L"Mob Call Forwarding Mirrored"},{0xEC47,L"Mob Driving Mode"},
    {0xEC43,L"Mob Location"},{0xF2A3,L"Mob Notification Bell"},{0xF2A5,L"Mob Notification Bell Filled"},{0xEC46,L"Mob Quiet Hours"},
    {0xF1DB,L"Mob Quiet Hours Solid"},{0xEC37,L"Mob Signal1"},{0xEC38,L"Mob Signal2"},{0xEC39,L"Mob Signal3"},
    {0xEC3A,L"Mob Signal4"},{0xEC3B,L"Mob Signal5"},{0xF5AB,L"Mob SIMError"},{0xE875,L"Mob SIMLock"},
    {0xE876,L"Mob SIMMissing"},{0xF285,L"Mob Snooze"},{0xF2A8,L"Mob Snooze Filled"},{0xEBD4,L"Mob Wifi Call Bars"},
    {0xEBD5,L"Mob Wifi Call0"},{0xEBD6,L"Mob Wifi Call1"},{0xEBD7,L"Mob Wifi Call2"},{0xEBD8,L"Mob Wifi Call3"},
    {0xEBD9,L"Mob Wifi Call4"},{0xEC44,L"Mob Wifi Hotspot"},{0xF473,L"Mob Wifi Warning1"},{0xF474,L"Mob Wifi Warning2"},
    {0xF475,L"Mob Wifi Warning3"},{0xF476,L"Mob Wifi Warning4"},{0xEC3C,L"Mob Wifi1"},{0xEC3D,L"Mob Wifi2"},
    {0xEC3E,L"Mob Wifi3"},{0xEC3F,L"Mob Wifi4"},{0xED2A,L"Mobe SIM"},{0xED2D,L"Mobe SIMBusy"},
    {0xED2C,L"Mobe SIMLocked"},{0xED2B,L"Mobe SIMNo Profile"},{0xEC20,L"Mobile Locked"},{0xEC75,L"Mobile Selected"},
    {0xE8CC,L"Mobile Tablet"},{0xE712,L"More"},{0xE962,L"Mouse"},{0xE7C2,L"Move"},
    {0xE8DE,L"Move To Folder"},{0xE8B2,L"Movies"},{0xE762,L"Multi Select"},{0xEA98,L"Multi Select Mirrored"},
    {0xED47,L"Multimedia DMP"},{0xE953,L"Multimedia DMS"},{0xE954,L"Multimedia DVR"},{0xE955,L"Multimedia PMP"},
    {0xE93C,L"Music Album"},{0xE90B,L"Music Info"},{0xEC4F,L"Music Note"},{0xF623,L"Music Sharing"},
    {0xF624,L"Music Sharing Off"},{0xE74F,L"Mute"},{0xEC27,L"My Network"},{0xED4D,L"Narrator"},
    {0xF83B,L"Narrator App"},{0xEDA9,L"Narrator Forward"},{0xEDAA,L"Narrator Forward Mirrored"},{0xE800,L"Nav2DMap View"},
    {0xF3E2,L"Nearby Sharing"},{0xE968,L"Network"},{0xEDA3,L"Network Adapter"},{0xF385,L"Network Connected"},
    {0xF386,L"Network Connected Checkmark"},{0xF384,L"Network Offline"},{0xF211,L"Network Physical"},{0xEDA5,L"Network Printer"},
    {0xF193,L"Network Sharing"},{0xEC05,L"Network Tower"},{0xE78B,L"New Window"},{0xE893,L"Next"},
    {0xF39B,L"NFCBadge"},{0xF61F,L"Noise Cancelation"},{0xF620,L"Noise Cancelation Off"},{0xEB68,L"NUIFace"},
    {0xEB85,L"NUIFPContinue Slide Action"},{0xEB84,L"NUIFPContinue Slide Hand"},{0xEB8B,L"NUIFPPress Action"},{0xEB8A,L"NUIFPPress Hand"},
    {0xEB8D,L"NUIFPPress Repeat Action"},{0xEB8C,L"NUIFPPress Repeat Hand"},{0xEB89,L"NUIFPRoll Left Action"},{0xEB88,L"NUIFPRoll Left Hand"},
    {0xEB86,L"NUIFPRoll Right Hand"},{0xEB87,L"NUIFPRoll Right Hand Action"},{0xEB83,L"NUIFPStart Slide Action"},{0xEB82,L"NUIFPStart Slide Hand"},
    {0xEB67,L"NUIIris"},{0xE74C,L"OEM"},{0xE905,L"One Bar"},{0xF73F,L"One Handed Left20"},
    {0xF73E,L"One Handed Right20"},{0xE8E5,L"Open File"},{0xED25,L"Open Folder Horizontal"},{0xE8DA,L"Open Local"},
    {0xEA5B,L"Open Pane Mirrored"},{0xE7AC,L"Open With"},{0xEA5C,L"Open With Mirrored"},{0xE8B4,L"Orientation"},
    {0xF0E7,L"Outline Half Star Left"},{0xF0E8,L"Outline Half Star Right"},{0xF0E5,L"Outline Quarter Star Left"},{0xF0E6,L"Outline Quarter Star Right"},
    {0xF0F7,L"Outline Star Left Half"},{0xF0F8,L"Outline Star Right Half"},{0xF0E9,L"Outline Three Quarter Star Left"},{0xF0EA,L"Outline Three Quarter Star Right"},
    {0xF7B5,L"Overwrite Words"},{0xF7B6,L"Overwrite Words Fill"},{0xF7BA,L"Overwrite Words Fill Korean"},{0xF7B9,L"Overwrite Words Korean"},
    {0xEA1A,L"Page Add"},{0xE760,L"Page Left"},{0xF106,L"Page List"},{0xF579,L"Page Margin Landscape Moderate"},
    {0xF577,L"Page Margin Landscape Narrow"},{0xF578,L"Page Margin Landscape Normal"},{0xF57A,L"Page Margin Landscape Wide"},{0xF575,L"Page Margin Portrait Moderate"},
    {0xF573,L"Page Margin Portrait Narrow"},{0xF574,L"Page Margin Portrait Normal"},{0xF576,L"Page Margin Portrait Wide"},{0xF56E,L"Page Mirrored"},
    {0xE761,L"Page Right"},{0xE729,L"Page Solid"},{0xF126,L"Pagination Dot Outline10"},{0xF127,L"Pagination Dot Solid10"},
    {0xECE9,L"Pan Mode"},{0xE811,L"Parking Location"},{0xEA5E,L"Parking Location Mirrored"},{0xEA8B,L"Parking Location Solid"},
    {0xECA7,L"Party Leader"},{0xF32A,L"Passive Authentication"},{0xE9A9,L"Password Key Hide"},{0xE9A8,L"Password Key Show"},
    {0xE77F,L"Paste"},{0xF03D,L"Paste Sparkle"},{0xE769,L"Pause"},{0xEDB4,L"Pause Badge12"},
    {0xF8AE,L"Pause Bold"},{0xEF91,L"Pause Duration Voice"},{0xE8C7,L"Payment Card"},{0xE977,L"PC1"},
    {0xEA90,L"PDF"},{0xF67B,L"Pen"},{0xEE56,L"Pen Palette"},{0xEF16,L"Pen Palette Mirrored"},
    {0xF6C7,L"Pen Sparkle"},{0xF45E,L"Pen Tips"},{0xF45F,L"Pen Tips Mirrored"},{0xEDC6,L"Pen Workspace"},
    {0xEF15,L"Pen Workspace Mirrored"},{0xED63,L"Pencil"},{0xF0C6,L"Pencil Fill"},{0xE843,L"Period Key"},
    {0xEC25,L"Personal Folder"},{0xE771,L"Personalize"},{0xE717,L"Phone"},{0xE780,L"Phone Book"},
    {0xF6C6,L"Phone Desktop"},{0xF470,L"Phone Resume Alert"},{0xF6C4,L"Phone Screen"},{0xF240,L"Phone Sound Off"},
    {0xE7AA,L"Photo Collection"},{0xEB05,L"Pie Single"},{0xE718,L"Pin"},{0xE841,L"Pin Fill"},
    {0xE840,L"Pinned"},{0xE842,L"Pinned Fill"},{0xEF3E,L"PINPad"},{0xEDE5,L"Pinyin IMELogo"},
    {0xF698,L"Pinyin IMELogo2"},{0xEC19,L"PLAP"},{0xEDB5,L"Play Badge12"},{0xF5B0,L"Play Solid"},
    {0xEE4A,L"Play36"},{0xEC58,L"Playback Rate Other"},{0xEC57,L"Playback Rate1x"},{0xEF58,L"Player Settings"},
    {0xECAF,L"POI"},{0xF5CA,L"POILocation Found"},{0xED61,L"Point Erase"},{0xEF18,L"Point Erase Mirrored"},
    {0xF271,L"Pointer Hand"},{0xEC81,L"Police Car"},{0xEABE,L"Portrait Blur"},{0xF06C,L"Portrait Light"},
    {0xE7E8,L"Power Button"},{0xF83D,L"Power Button Update"},{0xF1B1,L"Power Button Update2"},{0xF58D,L"PPSFour Landscape"},
    {0xF58E,L"PPSFour Portrait"},{0xF58A,L"PPSOne Landscape"},{0xF5AD,L"PPSOne Portrait"},{0xF58B,L"PPSTwo Landscape"},
    {0xF58C,L"PPSTwo Portrait"},{0xE978,L"Presence Chicklet"},{0xE979,L"Presence Chicklet Video"},{0xE8FF,L"Preview"},
    {0xE892,L"Previous"},{0xE749,L"Print"},{0xF571,L"Print All Pages"},{0xF572,L"Print Custom Range"},
    {0xF56D,L"Print Default"},{0xE914,L"Printer3D"},{0xE956,L"Printfax Printer File"},{0xE8D0,L"Priority"},
    {0xEA3D,L"Private Call"},{0xE9F3,L"Process"},{0xE9F5,L"Processing"},{0xF71E,L"Productivity Mode"},
    {0xF16A,L"Progress Ring Dots"},{0xEBC6,L"Project"},{0xF117,L"Project To Device"},{0xF0F6,L"Project To Device Settings"},
    {0xE95D,L"Projector"},{0xE8A6,L"Protected Document"},{0xF0B4,L"Protractor"},{0xE835,L"Provisioning Package"},
    {0xE844,L"Punc Key"},{0xE84D,L"Punc Key Left Bottom"},{0xE9B3,L"Punc Key Right Bottom"},{0xE84C,L"Punc Key0"},
    {0xE9B4,L"Punc Key1"},{0xE9B5,L"Punc Key2"},{0xE9B6,L"Punc Key3"},{0xE9B7,L"Punc Key4"},
    {0xE9B8,L"Punc Key5"},{0xE9B9,L"Punc Key6"},{0xE9BB,L"Punc Key7"},{0xE9BC,L"Punc Key8"},
    {0xE9BA,L"Punc Key9"},{0xEA86,L"Puzzle"},{0xED14,L"QRCode"},{0xF0B2,L"Quarentined Items"},
    {0xF0B3,L"Quarentined Items Mirrored"},{0xF0CA,L"Quarter Star Left"},{0xF0CB,L"Quarter Star Right"},{0xE70B,L"Quick Note"},
    {0xE708,L"Quiet Hours"},{0xF0CE,L"Quiet Hours Badge12"},{0xE983,L"QWERTYOff"},{0xE982,L"QWERTYOn"},
    {0xEB44,L"Radar"},{0xECCA,L"Radio Btn Off"},{0xECCB,L"Radio Btn On"},{0xE915,L"Radio Bullet"},
    {0xECCC,L"Radio Bullet2"},{0xEEA0,L"RAM"},{0xF112,L"Read Out Loud"},{0xE7BC,L"Reading List"},
    {0xE736,L"Reading Mode"},{0xEC5B,L"Receipt Printer"},{0xE823,L"Recent"},{0xEE1B,L"Record Stop"},
    {0xEA3F,L"Record2"},{0xF407,L"Rectangular Clipping"},{0xE7B3,L"Red Eye"},{0xE7A6,L"Redo"},
    {0xF1D5,L"Refine Sparkle"},{0xF1D6,L"Reformat Sparkle"},{0xE72C,L"Refresh"},{0xF003,L"Relationship"},
    {0xE70C,L"Remembered Device"},{0xEB50,L"Reminder"},{0xEB4F,L"Reminder Fill"},{0xE8AF,L"Remote"},
    {0xE738,L"Remove"},{0xECC9,L"Remove From"},{0xE8AC,L"Rename"},{0xE90F,L"Repair"},
    {0xE8EE,L"Repeat All"},{0xF5E7,L"Repeat Off"},{0xE8ED,L"Repeat One"},{0xEF3B,L"Replay"},
    {0xE97A,L"Reply"},{0xEE35,L"Reply Mirrored"},{0xE9F9,L"Report Document"},{0xE730,L"Report Hacked"},
    {0xED10,L"Reset Device"},{0xEBC4,L"Reset Drive"},{0xE8EB,L"Reshare"},{0xE747,L"Resize Mouse Large"},
    {0xE744,L"Resize Mouse Medium"},{0xEA5F,L"Resize Mouse Medium Mirrored"},{0xE743,L"Resize Mouse Small"},{0xEA60,L"Resize Mouse Small Mirrored"},
    {0xE746,L"Resize Mouse Tall"},{0xEA61,L"Resize Mouse Tall Mirrored"},{0xE745,L"Resize Mouse Wide"},{0xE741,L"Resize Touch Larger"},
    {0xE7EA,L"Resize Touch Narrower"},{0xEA62,L"Resize Touch Narrower Mirrored"},{0xE7EB,L"Resize Touch Shorter"},{0xE742,L"Resize Touch Smaller"},
    {0xF83E,L"Restart Update"},{0xED21,L"Restart Update2"},{0xF305,L"Restart3"},{0xE751,L"Return Key"},
    {0xEB97,L"Return Key Lg"},{0xE966,L"Return Key Sm"},{0xF71A,L"Return To Call"},{0xE944,L"Return To Window"},
    {0xE845,L"Rev Toggle Key"},{0xF78D,L"Reveal Password Medium"},{0xEB9E,L"Rewind"},{0xEBE7,L"Right Arrow Key Time0"},
    {0xE846,L"Right Arrow Key Time1"},{0xE847,L"Right Arrow Key Time2"},{0xE84E,L"Right Arrow Key Time3"},{0xE84F,L"Right Arrow Key Time4"},
    {0xE9B1,L"Right Double Quote"},{0xE849,L"Right Quote"},{0xF109,L"Right Stick"},{0xEA8F,L"Ringer"},
    {0xEDAC,L"Ringer Badge12"},{0xE7ED,L"Ringer Silent"},{0xE879,L"Roaming Domestic"},{0xE878,L"Roaming International"},
    {0xE99A,L"Robot"},{0xE7AD,L"Rotate"},{0xE89E,L"Rotate Camera"},{0xE80D,L"Rotate Map Left"},
    {0xE80C,L"Rotate Map Right"},{0xE755,L"Rotation Lock"},{0xF714,L"RTTLogo"},{0xED5E,L"Ruler"},
    {0xF540,L"Safe"},{0xE74E,L"Save"},{0xE792,L"Save As"},{0xEA35,L"Save Copy"},
    {0xE78C,L"Save Local"},{0xE8FE,L"Scan"},{0xF182,L"Screen Time"},{0xECE7,L"Scroll Mode"},
    {0xEC8F,L"Scroll Up Down"},{0xE721,L"Search"},{0xE773,L"Search And Apps"},{0xF78B,L"Search Medium"},
    {0xED37,L"Search Sparkle"},{0xE8B3,L"Select All"},{0xE833,L"Semantic Zoom"},{0xE724,L"Send"},
    {0xE725,L"Send Fill"},{0xEA64,L"Send Fill Mirrored"},{0xEA63,L"Send Mirrored"},{0xE957,L"Sensor"},
    {0xF5ED,L"Set"},{0xF738,L"Set History Status"},{0xF739,L"Set History Status2"},{0xF5EE,L"Set Solid"},
    {0xE97B,L"Set Tile"},{0xEE63,L"Settings Battery"},{0xE7F3,L"Settings Display Sound"},{0xF8B0,L"Settings Solid"},
    {0xE72D,L"Share"},{0xE83A,L"Share Broadband"},{0xEA18,L"Shield"},{0xF5B4,L"Shield Lock"},
    {0xF760,L"Shield Task"},{0xE8C4,L"Show Bcc"},{0xE8BC,L"Show Results"},{0xEA65,L"Show Results Mirrored"},
    {0xE99C,L"Side Panel Open"},{0xF3B1,L"Sign Out"},{0xEAA1,L"Signal Bars Ani1"},{0xEAA2,L"Signal Bars Ani2"},
    {0xEAA3,L"Signal Bars Ani3"},{0xF8C5,L"Signal Bars VPN2"},{0xF8C6,L"Signal Bars VPN3"},{0xF8C7,L"Signal Bars VPN4"},
    {0xF8C8,L"Signal Bars VPN5"},{0xF8C9,L"Signal Bars VPNRoaming3"},{0xF8CA,L"Signal Bars VPNRoaming4"},{0xF8CB,L"Signal Bars VPNRoaming5"},
    {0xE86C,L"Signal Bars1"},{0xE86D,L"Signal Bars2"},{0xE86E,L"Signal Bars3"},{0xE86F,L"Signal Bars4"},
    {0xE870,L"Signal Bars5"},{0xED2E,L"Signal Error"},{0xE871,L"Signal Not Connected"},{0xEC1E,L"Signal Roaming"},
    {0xEF3F,L"Signature Capture"},{0xF618,L"SIMError"},{0xF61A,L"SIMLock"},{0xF619,L"SIMMissing"},
    {0xE759,L"SIPMove"},{0xE75B,L"SIPRedock"},{0xE75A,L"SIPUndock"},{0xED3C,L"Skip Back10"},
    {0xED3D,L"Skip Forward30"},{0xEC13,L"Slider Thumb"},{0xEA79,L"Slow Motion On"},{0xF129,L"Small Erase"},
    {0xF8A5,L"Smart Screen"},{0xE963,L"Smartcard"},{0xE964,L"Smartcard Virtual"},{0xEE4E,L"Snap3Left"},
    {0xEE4F,L"Snap4"},{0xED6D,L"Snapbottom"},{0xED74,L"Snapbottomleft"},{0xED73,L"Snapbottomright"},
    {0xED71,L"Snapleft"},{0xED72,L"Snapright"},{0xED6E,L"Snaptop"},{0xED70,L"Snaptopleft"},
    {0xED6F,L"Snaptopright"},{0xF4BD,L"Snooze"},{0xE8CB,L"Sort"},{0xF0EB,L"Spatial Volume0"},
    {0xF0EC,L"Spatial Volume1"},{0xF0ED,L"Spatial Volume2"},{0xF0EE,L"Spatial Volume3"},{0xF539,L"Speaker Share"},
    {0xE7F5,L"Speakers"},{0xF4A5,L"Special Effect Size"},{0xEFA9,L"Speech"},{0xF8B2,L"Speech Solid Bold"},
    {0xEC4A,L"Speed High"},{0xF42F,L"Speed High2"},{0xEC49,L"Speed Medium"},{0xEC48,L"Speed Off"},
    {0xF87B,L"Spelling"},{0xF87E,L"Spelling Chinese"},{0xF87C,L"Spelling Korean"},{0xF87D,L"Spelling Serbian"},
    {0xF740,L"Split20"},{0xF1BA,L"Square Sparkle"},{0xF5A9,L"Stapling Landscape Book Binding"},{0xF5A3,L"Stapling Landscape Bottom Left"},
    {0xF5A4,L"Stapling Landscape Bottom Right"},{0xF5A1,L"Stapling Landscape Top Left"},{0xF5A2,L"Stapling Landscape Top Right"},{0xF5A8,L"Stapling Landscape Two Bottom"},
    {0xF5A5,L"Stapling Landscape Two Left"},{0xF5A6,L"Stapling Landscape Two Right"},{0xF5A7,L"Stapling Landscape Two Top"},{0xF598,L"Stapling Off"},
    {0xF5A0,L"Stapling Portrait Book Binding"},{0xF5AE,L"Stapling Portrait Bottom Left"},{0xF59B,L"Stapling Portrait Bottom Right"},{0xF599,L"Stapling Portrait Top Left"},
    {0xF59A,L"Stapling Portrait Top Right"},{0xF59F,L"Stapling Portrait Two Bottom"},{0xF59C,L"Stapling Portrait Two Left"},{0xF59D,L"Stapling Portrait Two Right"},
    {0xF59E,L"Stapling Portrait Two Top"},{0xE819,L"Start Point"},{0xEB49,L"Start Point Solid"},{0xF71C,L"Start Presenting"},
    {0xF1D8,L"Status Checkmark"},{0xF1D9,L"Status Checkmark Left"},{0xF0B7,L"Status Checkmark7"},{0xEA81,L"Status Circle"},
    {0xF140,L"Status Circle Block"},{0xF141,L"Status Circle Block2"},{0xF13E,L"Status Circle Checkmark"},{0xF13D,L"Status Circle Error X"},
    {0xF13C,L"Status Circle Exclamation"},{0xF13F,L"Status Circle Info"},{0xF137,L"Status Circle Inner"},{0xEBFD,L"Status Circle Left"},
    {0xF136,L"Status Circle Outer"},{0xF142,L"Status Circle Question Mark"},{0xF138,L"Status Circle Ring"},{0xF143,L"Status Circle Sync"},
    {0xF0B6,L"Status Circle7"},{0xEB57,L"Status Connecting1"},{0xEB58,L"Status Connecting2"},{0xE880,L"Status Data Transfer"},
    {0xF5AA,L"Status Data Transfer Roaming"},{0xE881,L"Status Data Transfer VPN"},{0xF179,L"Status Diamond Inner"},{0xF178,L"Status Diamond Outer"},
    {0xE884,L"Status Dual SIM1"},{0xE885,L"Status Dual SIM1VPN"},{0xE882,L"Status Dual SIM2"},{0xE883,L"Status Dual SIM2VPN"},
    {0xEA83,L"Status Error"},{0xF0B8,L"Status Error Circle7"},{0xEB90,L"Status Error Full"},{0xEBFF,L"Status Error Left"},
    {0xF12F,L"Status Exclamation Circle7"},{0xF3CC,L"Status Info"},{0xF3CD,L"Status Info Left"},{0xF175,L"Status Pause7"},
    {0xF809,L"Status Secured"},{0xE886,L"Status SGLTE"},{0xE887,L"Status SGLTECell"},{0xE888,L"Status SGLTEData VPN"},
    {0xEB33,L"Status Square Outer"},{0xEB34,L"Status Square Pause"},{0xEA82,L"Status Triangle"},{0xF13B,L"Status Triangle Exclamation"},
    {0xF13A,L"Status Triangle Inner"},{0xEBFE,L"Status Triangle Left"},{0xF139,L"Status Triangle Outer"},{0xEB59,L"Status Unsecure"},
    {0xE889,L"Status VPN"},{0xEA84,L"Status Warning"},{0xEC00,L"Status Warning Left"},{0xF4AA,L"Sticker2"},
    {0xEB0F,L"Stock Down"},{0xEB11,L"Stock Up"},{0xE71A,L"Stop"},{0xE81A,L"Stop Point"},
    {0xEB4A,L"Stop Point Solid"},{0xF71D,L"Stop Presenting"},{0xEE95,L"Stop Solid"},{0xE916,L"Stopwatch"},
    {0xE969,L"Storage Network Wireless"},{0xE958,L"Storage Optical"},{0xE96A,L"Storage Tape"},{0xE93E,L"Streaming"},
    {0xED2F,L"Streaming Enterprise"},{0xE913,L"Street"},{0xE803,L"Streetside Split Expand"},{0xE802,L"Streetside Split Minimize"},
    {0xEDE0,L"Strikethrough"},{0xED60,L"Stroke Erase"},{0xEF17,L"Stroke Erase Mirrored"},{0xF128,L"Stroke Erase2"},
    {0xED0E,L"Subscription Add"},{0xED11,L"Subscription Add Mirrored"},{0xED1E,L"Subtitles"},{0xED1F,L"Subtitles Audio"},
    {0xF8AB,L"Subtract Bold"},{0xEB78,L"Summarize Sparkle"},{0xE8AE,L"Surface Hub"},{0xF4BE,L"Surface Hub Selected"},
    {0xEAAE,L"Surface Typecover"},{0xEC0A,L"Sustainable"},{0xE927,L"Swipe"},{0xEC6D,L"Swipe Reveal Art"},
    {0xE8AB,L"Switch"},{0xE748,L"Switch User"},{0xE895,L"Sync"},{0xEDAB,L"Sync Badge12"},
    {0xEA6A,L"Sync Error"},{0xE8F7,L"Sync Folder"},{0xE770,L"System"},{0xEBC8,L"System In Private"},
    {0xEBC9,L"System In Private Filled"},{0xE70A,L"Tablet"},{0xEBFC,L"Tablet Mode"},{0xEC74,L"Tablet Selected"},
    {0xE8EC,L"Tag"},{0xE9A1,L"Tap And Send"},{0xF7EC,L"Task"},{0xF120,L"Task Manager App"},
    {0xEB91,L"Task View Expanded"},{0xEE40,L"Task View Settings"},{0xEE64,L"Taskbar Phone"},{0xEE50,L"Taskview2"},
    {0xE9A4,L"Text Bullet List Square"},{0xE9A3,L"Text Bullet List Square Sparkle"},{0xF1BB,L"Text Cursor2"},{0xEF60,L"Text Edit"},
    {0xF684,L"Text Navigate"},{0xF683,L"Text Select"},{0xEC4E,L"This PC"},{0xEA91,L"Thought Bubble"},
    {0xE907,L"Three Bars"},{0xF0CC,L"Three Quarter Star Left"},{0xF0CD,L"Three Quarter Star Right"},{0xE80A,L"Tilt Down"},
    {0xE809,L"Tilt Up"},{0xE775,L"Time Language"},{0xEC12,L"Toggle Border"},{0xEC11,L"Toggle Filled"},
    {0xF19E,L"Toggle Left"},{0xF19F,L"Toggle Right"},{0xEC14,L"Toggle Thumb"},{0xF161,L"Toll Solid"},
    {0xE82F,L"Tool Tip"},{0xE815,L"Touch"},{0xE7C9,L"Touch Pointer"},{0xEFA5,L"Touchpad"},
    {0xEDA4,L"Touchscreen"},{0xEADF,L"Trackers"},{0xEE92,L"Trackers Mirrored"},{0xF163,L"Traffic Congestion Solid"},
    {0xEF31,L"Traffic Light"},{0xE7C0,L"Train"},{0xEB4D,L"Train Solid"},{0xF1D4,L"Translate Sparkle"},
    {0xED41,L"Tree Folder Folder"},{0xED42,L"Tree Folder Folder Fill"},{0xED43,L"Tree Folder Folder Open"},{0xED44,L"Tree Folder Folder Open Fill"},
    {0xF10A,L"Trigger Left"},{0xF10B,L"Trigger Right"},{0xE78A,L"Trim"},{0xEC77,L"TVMonitor Selected"},
    {0xE906,L"Two Bars"},{0xE89A,L"Two Page"},{0xE97C,L"Type"},{0xE8DC,L"Underline"},
    {0xE75D,L"Underscore Space"},{0xE7A7,L"Undo"},{0xE8D9,L"Unfavorite Star Solid"},{0xEC91,L"Uninstall"},
    {0xECC6,L"Unit"},{0xE9CE,L"Unknown"},{0xF22E,L"Unknown Mirrored"},{0xE785,L"Unlock"},
    {0xE77A,L"Unpin"},{0xE8F6,L"Unsync Folder"},{0xE74A,L"Up"},{0xE752,L"Up Arrow Shift Key"},
    {0xE84B,L"Up Shift Key"},{0xE777,L"Update Restore"},{0xF83F,L"Update Status Dot"},{0xEC83,L"Update Status Dot2"},
    {0xE898,L"Upload"},{0xE88E,L"USB"},{0xECF3,L"USBSafe Connect"},{0xF081,L"User APN"},
    {0xF69B,L"User Remove"},{0xF5FD,L"Vertical Battery Charging0"},{0xF5FE,L"Vertical Battery Charging1"},{0xF607,L"Vertical Battery Charging10"},
    {0xF5FF,L"Vertical Battery Charging2"},{0xF600,L"Vertical Battery Charging3"},{0xF601,L"Vertical Battery Charging4"},{0xF602,L"Vertical Battery Charging5"},
    {0xF603,L"Vertical Battery Charging6"},{0xF604,L"Vertical Battery Charging7"},{0xF605,L"Vertical Battery Charging8"},{0xF606,L"Vertical Battery Charging9"},
    {0xF608,L"Vertical Battery Unknown"},{0xF5F2,L"Vertical Battery0"},{0xF5F3,L"Vertical Battery1"},{0xF5FC,L"Vertical Battery10"},
    {0xF5F4,L"Vertical Battery2"},{0xF5F5,L"Vertical Battery3"},{0xF5F6,L"Vertical Battery4"},{0xF5F7,L"Vertical Battery5"},
    {0xF5F8,L"Vertical Battery6"},{0xF5F9,L"Vertical Battery7"},{0xF5FA,L"Vertical Battery8"},{0xF5FB,L"Vertical Battery9"},
    {0xE877,L"Vibrate"},{0xE714,L"Video"},{0xF7EE,L"Video Capture"},{0xE8AA,L"Video Chat"},
    {0xEA0C,L"Video Solid"},{0xF131,L"Video360"},{0xE890,L"View"},{0xE8A9,L"View All"},
    {0xF246,L"View Dashboard"},{0xEEA3,L"Virtual Machine Group"},{0xF715,L"Voice Call"},{0xE767,L"Volume"},
    {0xEBC5,L"Volume Bars"},{0xEA85,L"Volume Disabled"},{0xE992,L"Volume0"},{0xE993,L"Volume1"},
    {0xE994,L"Volume2"},{0xE995,L"Volume3"},{0xE705,L"VPN"},{0xF8C0,L"VPNOverlay"},
    {0xF8C1,L"VPNRoaming Overly"},{0xE726,L"Walk Solid"},{0xE7BA,L"Warning"},{0xF736,L"Warning Solid"},
    {0xF6FA,L"Web Search"},{0xE8B8,L"Webcam"},{0xE960,L"Webcam2"},{0xEB41,L"Website"},
    {0xEE94,L"Wheel"},{0xF034,L"Widget"},{0xF036,L"Widget Add"},{0xF035,L"Widget Gear"},
    {0xE701,L"Wifi"},{0xEAA5,L"Wifi Ani1"},{0xEAA8,L"Wifi Ani2"},{0xE998,L"Wifi Attention Overlay"},
    {0xF657,L"Wifi Call Bars"},{0xF658,L"Wifi Call0"},{0xF659,L"Wifi Call1"},{0xF65A,L"Wifi Call2"},
    {0xF65B,L"Wifi Call3"},{0xF65C,L"Wifi Call4"},{0xEB5A,L"Wifi Error0"},{0xEB5B,L"Wifi Error1"},
    {0xEB5C,L"Wifi Error2"},{0xEB5D,L"Wifi Error3"},{0xEB5E,L"Wifi Error4"},{0xEE77,L"Wifi Ethernet"},
    {0xE88A,L"Wifi Hotspot"},{0xF8C2,L"Wifi VPN3"},{0xF8C3,L"Wifi VPN4"},{0xF8C4,L"Wifi VPN5"},
    {0xEB5F,L"Wifi Warning0"},{0xEB60,L"Wifi Warning1"},{0xEB61,L"Wifi Warning2"},{0xEB62,L"Wifi Warning3"},
    {0xEB63,L"Wifi Warning4"},{0xE872,L"Wifi1"},{0xE873,L"Wifi2"},{0xE874,L"Wifi3"},
    {0xEBE6,L"Wind Direction"},{0xF7ED,L"Window Snipping"},{0xF1AD,L"Windows Insider"},{0xEABC,L"Windows Studio Effects"},
    {0xF0C5,L"Windows Update"},{0xE95F,L"Wire"},{0xECF0,L"Wired USB"},{0xECF1,L"Wireless USB"},
    {0xE821,L"Work"},{0xEB4E,L"Work Solid"},{0xE909,L"World"},{0xE990,L"Xbox One Console"},
    {0xE904,L"Zero Bars"},{0xF012,L"Zip Folder"},{0xE71E,L"Zoom"},{0xE8A3,L"Zoom In"},
    {0xECE8,L"Zoom Mode"},{0xE71F,L"Zoom Out"},
};
// Split the theme into two nonzero properties so even a 32-bit editor
// can preview a gallery icon. Never write a preview to the session file.
static constexpr PCWSTR previewGlyph=L"ExplorerTabManager.PreviewGlyph.1";
static constexpr int previewTitleId=234;
static constexpr PCWSTR previewEditor=L"ExplorerTabManager.PreviewEditor.1";
static constexpr PCWSTR previewColor=L"ExplorerTabManager.PreviewColor.1";
static constexpr PCWSTR previewSpace=L"ExplorerTabManager.PreviewSpace.1";
static constexpr ULONGLONG colorMask=0x1ffffffULL;
static ULONGLONG displayedTheme(HWND frame,ULONGLONG saved,std::wstring* title=nullptr) {
    auto editor=reinterpret_cast<HWND>(number(frame,previewEditor));
    if(!editor || !IsWindowVisible(editor) || number(editor,previewSpace)!=number(frame,spaceTag)) return saved;
    auto value=number(editor,previewColor);
    auto glyph=number(editor,previewGlyph);
    if(!value || value>0x20000000 || !glyph || glyph>0x10000 || iconIndex(value-1)>5) return saved;
    if(title) {
        // A hidden static exposes only the draft title, never the gallery query.
        wchar_t text[257]{};
        if(auto label=GetDlgItem(editor,previewTitleId);label && GetWindowTextW(label,text,257)>0)
            *title=text;
    }
    return (value-1)|(ULONGLONG(glyph-1)<<32);
}
struct SpacePanel : PickerPanel {
    HWND previewFrame{};
    void stopPreview(bool notify=true) {
        if(!previewFrame) return;
        auto frame=previewFrame;
        previewFrame=nullptr;
        if(number(frame,previewEditor)==reinterpret_cast<size_t>(window)) {
            RemovePropW(frame,previewEditor);
            if(notify && pinSync()) PostMessageW(frame,pinSync(),0,0);
        }
        RemovePropW(window,previewGlyph);
        RemovePropW(window,previewColor);
        RemovePropW(window,previewSpace);
    }
    void preview() {
        HWND frame=mode==Rename && editing!=active ? spaceWindow(editing) : owner;
        if(!frame) frame=owner;
        if(frame!=previewFrame) stopPreview();
        if(!frame || !IsWindow(frame)) return;
        previewFrame=frame;
        mark(window,previewSpace,number(frame,spaceTag));
        if(auto label=GetDlgItem(window,previewTitleId))
            SetWindowTextW(label,(choosing?savedName:input()).c_str());
        mark(window,previewGlyph,(draft>>32)+1);
        mark(window,previewColor,(draft&0x1fffffff)+1);
        mark(frame,previewEditor,reinterpret_cast<size_t>(window));
        if(pinSync()) PostMessageW(frame,pinSync(),0,0);
    }
    ULONGLONG draft=0;
    HWND swatch[16]{},icons[ARRAYSIZE(spaceIcons)+1]{},compact{};
    static constexpr wchar_t leafIcon=0x913C;
    static constexpr COLORREF colors[]={0,RGB(68,137,255),RGB(53,95,207),RGB(82,115,144),
        RGB(71,145,161),RGB(15,172,155),RGB(69,158,72),RGB(126,149,93),RGB(217,174,49),
        RGB(245,133,46),RGB(168,104,66),RGB(217,65,86),RGB(215,93,160),RGB(169,74,201),RGB(114,94,224)};
    static constexpr PCWSTR names[]={L"System",L"Sky",L"Blue",L"Slate",L"Ocean",L"Teal",L"Green",
        L"Sage",L"Gold",L"Orange",L"Mocha",L"Red",L"Rose",L"Plum",L"Violet",L"Custom color"};
    static constexpr PCWSTR symbolsText[]={L"Workspaces",L"Work",L"Home",L"Games",L"Design",L"Favorite",L"Cannabis"};
    HWND more{},prevIcons{},nextIcons{},cells[60]{};
    bool choosing=false;
    std::wstring savedName;
    std::vector<const NamedGlyph*> matches;
    size_t offset=0;
    int wheelDelta=0,hoverIcon=-1;
    static LRESULT CALLBACK galleryProc(HWND h,UINT msg,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data) {
        auto& self=*reinterpret_cast<SpacePanel*>(data);
        if(!id && (msg==WM_NCDESTROY || (msg==WM_SHOWWINDOW && !w))) self.stopPreview();
        if(msg==WM_NCDESTROY) RemoveWindowSubclass(h,galleryProc,id);
        if(self.choosing && msg==WM_MOUSEWHEEL){
            self.wheelDelta+=GET_WHEEL_DELTA_WPARAM(w);
            if(std::abs(self.wheelDelta)>=WHEEL_DELTA) {
                self.click(self.wheelDelta>0 ? self.prevIcons : self.nextIcons);
                self.wheelDelta%=WHEEL_DELTA;
            }
            return 0;
        }
        if(self.choosing && id && (msg==WM_MOUSEMOVE || msg==WM_MOUSELEAVE)){
            int n=msg==WM_MOUSEMOVE?int(id)-1:-1;
            if(n!=self.hoverIcon && (n>=0 || self.hoverIcon==int(id)-1)){
                if(self.hoverIcon>=0) InvalidateRect(self.cells[self.hoverIcon],nullptr,FALSE);
                self.hoverIcon=n;
                if(n>=0){
                    TRACKMOUSEEVENT track{sizeof(track),TME_LEAVE,h,0};
                    TrackMouseEvent(&track);
                }
                InvalidateRect(h,nullptr,FALSE);
                InvalidateRect(self.window,nullptr,FALSE);
            }
        }
        return DefSubclassProc(h,msg,w,l);
    }
    void updateGrid() {
        for(size_t i=0;i<ARRAYSIZE(cells);++i) {
            bool visible=choosing && offset+i<matches.size();
            if(visible) SetWindowTextW(cells[i],matches[offset+i]->name);
            place(cells[i],visible,15+int(i%10)*(width-30)/10,98+int(i/10)*36,(width-30)/10-2,34);
            if(visible) InvalidateRect(cells[i],nullptr,FALSE);
        }
        EnableWindow(prevIcons,offset!=0);
        EnableWindow(nextIcons,offset+ARRAYSIZE(cells)<matches.size());
        InvalidateRect(window,nullptr,FALSE);
    }
    void findIcons() {
        auto query=input();
        matches.clear();offset=0;
        std::replace(query.begin(),query.end(),L'-',L' ');
        bool leaf=!_wcsicmp(query.c_str(),L"Leaf") || !_wcsicmp(query.c_str(),L"Plant") ||
                  !_wcsicmp(query.c_str(),L"Nature");
        for(auto& g:lucide)
            if((leaf && g.code==leafIcon) || query.empty() || FindStringOrdinal(FIND_FROMSTART,g.name,-1,query.c_str(),-1,TRUE)>=0)
                matches.push_back(&g);
        for(auto& g:gallery)
            if(query.empty() || FindStringOrdinal(FIND_FROMSTART,g.name,-1,query.c_str(),-1,TRUE)>=0)
                matches.push_back(&g);
        updateGrid();
    }
    void galleryPage(bool enter) {
        changing=true;
        if(enter) savedName=input();
        choosing=enter;
        hintText=enter?L"Search icons":L"Enter a name";
        SetWindowTextW(edit,enter?L"":savedName.c_str());
        hoverIcon=-1;wheelDelta=0;
        if(enter) findIcons();
        layout();
        changing=false;
        SetFocus(enter?edit:more);
        RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN|RDW_UPDATENOW);
    }
    void drawGlyph(HDC dc,RECT r,wchar_t code,COLORREF fg,COLORREF surface) {
        auto path=vectorIcon(code);
        if(!path) {label(dc,r,std::wstring(1,code),symbols,fg,DT_CENTER);return;}
        int n=px(19);
        if(n<2) return;
        std::vector<DWORD> buf(n*n);
        std::vector<float> hits,coverage(n);
        float scale=n/86.4f;
        for(int y=0;y<n;++y) {
            std::fill(coverage.begin(),coverage.end(),0.f);
            for(int sub=0;sub<4;++sub) {
                float scan=(y+(sub+.5f)/4)/scale;
                hits.clear();
                contours(path,[&](auto p,auto end) {
                    auto q=end-2;
                    for(;p<end;q=p,p+=2) {
                        int a=p[1]-35,b=q[1]-35;
                        if((a>scan)!=(b>scan)) hits.push_back(scale*(p[0]-35+(scan-a)*(q[0]-p[0])/(b-a)));
                    }
                });
                std::sort(hits.begin(),hits.end());
                for(size_t i=1;i<hits.size();i+=2)
                    for(int x=int(hits[i-1]);x<n && x<hits[i];++x)
                        coverage[x]+=.25f*((std::min)(float(x+1),hits[i])-(std::max)(float(x),hits[i-1]));
            }
            for(int x=0;x<n;++x){
                auto mix=[&](int a,int b){return int(a+(b-a)*coverage[x]+.5f);};
                buf[y*n+x]=RGB(mix(GetBValue(surface),GetBValue(fg)),mix(GetGValue(surface),GetGValue(fg)),mix(GetRValue(surface),GetRValue(fg)));
            }
        }
        BITMAPINFO info{};
        info.bmiHeader={sizeof(BITMAPINFOHEADER),n,-n,1,32,BI_RGB};
        SetDIBitsToDevice(dc,(r.left+r.right-n)/2,(r.top+r.bottom-n)/2,n,n,0,0,0,n,buf.data(),&info,DIB_RGB_COLORS);
    }
    // The same three overlapping panels used by the XAML strip button.
    void drawStack(HDC dc,RECT r,COLORREF fg,COLORREF surface) {
        int n=px(18);
        if(n<2) return;
        std::vector<DWORD> buf(n*n);
        auto stroke=[](double x,double y,double ax,double ay,double bx,double by){
            double u=bx-ax,v=by-ay;
            double t=std::clamp(((x-ax)*u+(y-ay)*v)/(u*u+v*v),0.,1.);
            return std::hypot(x-ax-u*t,y-ay-v*t);
        };
        for(int y=0;y<n;y++) for(int x=0;x<n;x++) {
            double u=(x+.5)*14/n,v=(y+.5)*14/n,dist=30.;
            for(int i=0;i<3;i++) {
                double a=u-1-2.5*i,b=v-2.5-1.3*i;
                dist=(std::min)({dist,stroke(a,b,0,.6,0,6.5),stroke(a,b,0,.6,.7,0),
                      stroke(a,b,.7,0,6.4,-1.5),stroke(a,b,6.4,-1.5,7,-.8)});
                if(i==2) dist=(std::min)({dist,stroke(a,b,7,-.8,7,5.7),stroke(a,b,7,5.7,.6,7.4),stroke(a,b,.6,7.4,0,6.5)});
            }
            double alpha=std::clamp((.53-dist)*n/14+.5,0.,1.);
            auto mix=[&](int a,int b){return int(a+(b-a)*alpha+.5);};
            buf[y*n+x]=RGB(mix(GetBValue(surface),GetBValue(fg)),mix(GetGValue(surface),GetGValue(fg)),mix(GetRValue(surface),GetRValue(fg)));
        }
        BITMAPINFO info{};
        info.bmiHeader={sizeof(BITMAPINFOHEADER),n,-n,1,32,BI_RGB};
        SetDIBitsToDevice(dc,(r.left+r.right-n)/2,(r.top+r.bottom-n)/2,n,n,0,0,0,n,buf.data(),&info,DIB_RGB_COLORS);
    }
    void drawTheme(const DRAWITEMSTRUCT& d,int i,bool glyph) {
        const auto dc=d.hDC;
        RECT r=d.rcItem;
        FillRect(dc,&r,bgBrush);
        bool enabled=(draft&tintBit)!=0;
        auto rgb=draft&0xffffff;
        bool custom=!glyph && i==15;
        bool leaf=glyph && unsigned(i)==ARRAYSIZE(spaceIcons);
        bool chosen=leaf ? workspaceGlyph(draft)==leafIcon : glyph ? (!(draft>>32) && iconIndex(draft)==unsigned(i)) : !enabled ? i==0 :
            custom ? std::find(colors+1,colors+15,rgb)==colors+15 : i && colors[i]==rgb;
        auto fill=glyph ? (chosen ? selected : bg) : i==0 ? field : custom ? (chosen?rgb:field) : colors[i];
        bool focused=(d.itemState&ODS_FOCUS) && !(d.itemState&ODS_NOFOCUSRECT);
        InflateRect(&r,-px(1),-px(2));
        // Rasterize the rounded tile in one pass, including fractional DPI.
        int width=r.right-r.left,height=r.bottom-r.top;
        if(width<2 || height<2) return;
        double radius=px(6);
        std::vector<DWORD> pixels(width*height);
        for(int y=0;y<height;y++) for(int x=0;x<width;x++){
            double dx=(std::max)(0.,radius-0.5-(std::min)(x,width-1-x));
            double dy=(std::max)(0.,radius-0.5-(std::min)(y,height-1-y));
            double a=std::clamp(radius+0.5-std::sqrt(dx*dx+dy*dy),0.,1.);
            auto blend=[a](BYTE from,BYTE to){return BYTE(from+(to-from)*a+0.5);};
            pixels[y*width+x]=RGB(blend(GetBValue(bg),GetBValue(fill)),
                blend(GetGValue(bg),GetGValue(fill)),blend(GetRValue(bg),GetRValue(fill)));
        }
        BITMAPINFO info{};
        info.bmiHeader={sizeof(BITMAPINFOHEADER),width,-height,1,32,BI_RGB};
        SetDIBitsToDevice(dc,r.left,r.top,width,height,0,0,0,height,pixels.data(),&info,DIB_RGB_COLORS);
        auto text=leaf ? L"" : glyph ? spaceIcons[i] : !i ? L"\uE7F4" : chosen ? L"\uE73E" : custom ? L"\uEF3C" : L"";
        auto fg=chosen&&(glyph || !i)?accent:ink;
        if (!glyph && i && chosen) fg=GetRValue(fill)*3+GetGValue(fill)*6+GetBValue(fill)>1450 ? RGB(10,12,18) : RGB(255,255,255);
        if(leaf) drawGlyph(dc,r,leafIcon,fg,fill);
        else if(glyph && !i) drawStack(dc,r,fg,fill);
        else label(dc,r,text,symbols,fg,DT_CENTER);
        if (focused) box(dc,{r.left+px(6),r.bottom,r.right-px(6),r.bottom+px(2)},accent,accent,1);
    }
    void refreshTheme() {
        for (auto h:swatch) if(h) InvalidateRect(h,nullptr,FALSE);
        for (auto h:icons) if(h) InvalidateRect(h,nullptr,FALSE);
        if(more) InvalidateRect(more,nullptr,FALSE);
        SendMessageW(compact,BM_SETCHECK,draft&compactBit ? BST_UNCHECKED : BST_CHECKED,0);
        InvalidateRect(window,nullptr,FALSE);
    }
    static constexpr PCWSTR windowTitle=L"Workspaces";
    static constexpr PCWSTR className = L"ExplorerTabManager.Workspaces";
    static constexpr PCWSTR pageClass = L"ExplorerTabManager.WorkspacePage";
    int inset=0;
    void dismiss() {
        if (!container) return PickerPanel::dismiss();
        if (!submitted) SendMessageW(container,WM_CLOSE,0,0);
    }
    enum Mode { Browse, Create, Rename, Remove, Import } mode = Browse;
    bool fresh=false;
    HWND add{}, copy{}, rename{}, remove{}, importButton{}, exportButton{};
    WorkspaceDialog dialog;
    unsigned pageSerial=0,colorPage=0;
    std::function<Session*(unsigned)> findSession;
    PortableSpace liveCopy;
    unsigned lastId = UINT_MAX;
    SpaceList items;
    std::wstring file, error;
    unsigned active = 0, editing = UINT_MAX;
    bool search = false, submitted = false, opened = false;
    Choice result{};
    ~SpacePanel() { stopPreview(); destroy(container ? pageClass : className); }
    int hoverRow=-1;
    static LRESULT CALLBACK trackList(HWND h,UINT msg,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data) {
        auto self=reinterpret_cast<SpacePanel*>(data);
        if (msg==WM_MOUSEMOVE || msg==WM_MOUSELEAVE || msg==WM_MOUSEWHEEL || msg==WM_VSCROLL) {
            auto hit=SendMessageW(h,LB_ITEMFROMPOINT,0,l);
            int row=msg==WM_MOUSEMOVE && !HIWORD(hit) ? LOWORD(hit) : -1;
            if (row!=self->hoverRow) {
                self->hoverRow=row;
                TRACKMOUSEEVENT track{sizeof(track),TME_LEAVE,h,0};
                if (row>=0) TrackMouseEvent(&track);
                InvalidateRect(h,nullptr,FALSE);
            }
        }
        if (msg==WM_NCDESTROY) RemoveWindowSubclass(h,trackList,id);
        return DefSubclassProc(h,msg,w,l);
    }

    const Space* get(unsigned id) const {
        for (const auto& item : items) if (item.id == id) return &item;
        return nullptr;
    }
    unsigned selectedId() const {
        auto pos = SendMessageW(list, LB_GETCURSEL, 0, 0);
        return pos == LB_ERR ? UINT_MAX : static_cast<unsigned>(SendMessageW(list, LB_GETITEMDATA, pos, 0));
    }
    static std::wstring countLabel(size_t n) {
        return n ? std::to_wstring(n) + (n == 1 ? L" tab" : L" tabs") : L"Saved tabs unavailable";
    }
    void drawItem(const DRAWITEMSTRUCT& d) {
        auto dc = d.hDC;
        if (d.hwndItem==dismissButton) return drawDismiss(d);
        if(d.hwndItem==more && (draft>>32)){
            box(dc,d.rcItem,selected,selected,5);
            drawGlyph(dc,area(0,0,32,32),workspaceGlyph(draft),accent,selected);
            label(dc,area(32,0,94,32),L"More icons",body,ink);
            return;
        }
        if(choosing && d.CtlID>=300 && d.CtlID<360){
            size_t i=offset+d.CtlID-300;
            FillRect(dc,&d.rcItem,bgBrush);
            if(i>=matches.size()) return;
            bool active=matches[i]->code==workspaceGlyph(draft);
            bool hot=active || int(d.CtlID)-300==hoverIcon || (d.itemState&(ODS_SELECTED|ODS_FOCUS));
            if(hot) box(dc,d.rcItem,selected,selected,5);
            drawGlyph(dc,d.rcItem,matches[i]->code,active?accent:ink,hot?selected:bg);
            return;
        }
        for(int i=0;i<16;i++) if (swatch[i]==d.hwndItem) return drawTheme(d,i,false);
        for(int i=0;i<int(ARRAYSIZE(icons));i++) if (icons[i]==d.hwndItem) return drawTheme(d,i,true);
        if (d.hwndItem == list) {
            RECT r = d.rcItem;
            FillRect(dc, &r, bgBrush);
            const auto* item = get(static_cast<unsigned>(d.itemData));
            if (!item || d.itemID == UINT_MAX) return;
            const bool marked = (d.itemState & ODS_SELECTED) != 0;
            bool current = item->id == active;
            bool live = current || spaceWindow(item->id);
            r.bottom-=px(2);
            bool hot=marked || static_cast<int>(d.itemID)==hoverRow;
            auto surface=hot ? selected : bg;
            auto fg=hot && contrast ? onAccent : ink;
            auto second=hot && contrast ? onAccent : muted;
            auto highlight=hot && contrast ? onAccent : accent;
            bool focus=(d.itemState&ODS_FOCUS) && !(d.itemState&ODS_NOFOCUSRECT);
            if (hot || focus) box(dc,r,surface,focus ? highlight : surface,5);
            const LONG y=(r.top+r.bottom)/2;
            if (marked) box(dc,{0,y-px(8),px(3),y+px(8)},highlight,highlight,2);
            RECT bounds{px(4),r.top,px(39),r.bottom};
            auto color=!contrast && (item->theme&tintBit) ? item->theme&0xffffff : current ? highlight : fg;
            if(auto glyph=workspaceGlyph(item->theme)) drawGlyph(dc,bounds,glyph,color,surface);
            else drawStack(dc,bounds,color,surface);
            label(dc,{px(41),y-px(19),r.right-px(live?82:12),y+px(1)},item->title,current?strong:body,fg);
            label(dc,{px(41),y,r.right-px(12),y+px(18)},countLabel(item->count),small,second);
            if (live) label(dc,{r.right-px(84),r.top,r.right-px(12),r.bottom},
                            current ? L"Current" : L"Open",small,second,DT_RIGHT);
            return;
        }
        drawButton(d, d.hwndItem == add || (d.hwndItem == accept &&
                   (mode != Browse || selectedId() != active)), d.hwndItem == remove,
                   d.hwndItem == accept && mode == Remove);
    }
    void paint() {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(window, &ps);
        FillRect(dc, &ps.rcPaint, bgBrush);
        if(choosing) {
            label(dc,area(18,0,width-72,headerHeight),L"Choose an icon",heading,ink);
            drawField(dc,true,-6);
            auto status=matches.empty()?std::wstring(L"No matching icons"):
                std::to_wstring(offset+1)+L" – "+std::to_wstring((std::min)(offset+ARRAYSIZE(cells),matches.size()))+
                L" of "+std::to_wstring(matches.size());
            if(hoverIcon>=0 && offset+hoverIcon<matches.size()) status=matches[offset+hoverIcon]->name;
            label(dc,area(16,height-44,width-222,32),status,body,muted);
            drawRule(dc,56);
            EndPaint(window,&ps);
            return;
        }
        if (mode == Browse) {
            label(dc,area(18,0,width-232,headerHeight),L"Workspaces  ("+std::to_wstring(items.size())+L")",heading,ink);
            if (!SendMessageW(list, LB_GETCOUNT, 0, 0))
                label(dc, area(22,listY,width-44,56), L"No matching workspaces", body, muted, DT_CENTER);
        } else {
            const auto item = get(editing);
            const auto origin = get(active);
            label(dc, area(18,0,width-68,headerHeight), mode == Create ? L"New workspace" :
                  mode == Rename ? L"Edit workspace" : mode == Import ? L"Import workspace" :
                  L"Remove workspace?", heading, ink);
            if (mode == Remove && item) {
                label(dc, area(18,52,width-36,23), item->title, strong, ink);
                label(dc, area(18,82,width-36,23), editing==active || spaceWindow(editing) ?
                      L"The window and its tabs will stay open. Your files are safe." :
                      L"Only the saved tab set will be removed. Your files are safe.", body, muted);
            } else {
                std::wstring hint = L"Choose a name, color and icon for this workspace.";
                if (mode == Import) hint = countLabel(dialog.item.paths.size()) +
                    L"  ·  Import a copy without opening its tabs.";
                if (mode == Create && fresh) hint=L"Open Home in a new window with your pins.";
                else if (mode == Create && origin) hint = origin->count == 1 ?
                    L"Start with a copy of your current tab." :
                    L"Start with a copy of your " + countLabel(origin->count) + L".";
                label(dc, area(18,46,width-36,24), hint, body, muted);
                label(dc, area(18,78,width-36,20), L"Workspace name", strong, ink);
                label(dc,area(18,146,85,22),L"Theme",strong,ink);
                int choice=(draft&tintBit)?15:0;
                for(int i=1;i<15;i++) if((draft&tintBit) && colors[i]==(draft&0xffffff)) choice=i;
                label(dc,area(102,146,width-122,22),names[choice],body,muted,DT_RIGHT);
                label(dc,area(18,238,100,20),L"Icon",strong,ink);
            }
        }
        drawField(dc, mode == Browse,-6);
        if (!error.empty())
            label(dc, area(16,height-(mode==Browse ? 122 : 90),width-32,23), error, small, danger);
        drawRule(dc,mode==Browse ? 96 : 56);
        EndPaint(window, &ps);
    }

    void updateButtons() {
        auto row = get(selectedId());
        bool here = row && row->id == active;
        bool live=here || (row && spaceWindow(row->id));
        EnableWindow(exportButton, row && row->count);
        EnableWindow(rename, !!row);
        EnableWindow(remove, row && items.size()>1);
        ShowWindow(remove, row && items.size() > 1 ? SW_SHOWNA : SW_HIDE);
        EnableWindow(accept,row && !here && row->count);
        ShowWindow(accept,row && !here ? SW_SHOWNA : SW_HIDE);
        SetWindowTextW(accept,live ? L"Show" : L"Open");
        InvalidateRect(accept, nullptr, TRUE);
    }
    std::wstring input() const {
        wchar_t value[257]{};
        GetWindowTextW(edit, value, ARRAYSIZE(value));
        return trimTitle(value);
    }
    void filter(unsigned focusId = UINT_MAX) {
        auto query = input();
        SendMessageW(list, WM_SETREDRAW, FALSE, 0);
        SendMessageW(list, LB_RESETCONTENT, 0, 0);
        int mark = 0;
        for (const auto& item : items) {
            if (!query.empty() && FindStringOrdinal(FIND_FROMSTART, item.title.c_str(), -1,
                                                     query.c_str(), -1, TRUE) < 0) continue;
            auto pos = SendMessageW(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(item.title.c_str()));
            if (pos >= 0) {
                SendMessageW(list, LB_SETITEMDATA, pos, item.id);
                if (item.id == focusId) mark = static_cast<int>(pos);
            }
        }
        SendMessageW(list, LB_SETCURSEL, mark, 0);
        SendMessageW(list, WM_SETREDRAW, TRUE, 0);
        ShowWindow(list, SendMessageW(list, LB_GETCOUNT, 0, 0) ? SW_SHOWNA : SW_HIDE);
        updateButtons();
        InvalidateRect(list, nullptr, TRUE);
        InvalidateRect(window, nullptr, FALSE);
    }
    void layout() {
        const bool browsing = mode == Browse;
        const bool naming = !choosing && (mode == Create || mode == Rename || mode == Import);
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(MonitorFromWindow(owner, MONITOR_DEFAULTTONEAREST), &mi);
        RECT work = mi.rcWork, host{};
        GetWindowRect(owner, &host);
        if (!container) width=std::clamp(MulDiv(work.right-work.left,96,dpi)-24,388,484);
        inputY=browsing || choosing ? 50 : 103;
        listY=search ? 94 : 50;
        int visible=std::clamp((MulDiv(work.bottom-work.top,96,dpi)-listY-148)/rowHeight,1,8);
        int count=std::clamp(static_cast<int>(items.size()),1,visible);
        if (container) {
            RECT bounds{};
            GetClientRect(container,&bounds);
            SetWindowPos(window,nullptr,px(inset),0,bounds.right-px(inset),bounds.bottom,
                         SWP_NOZORDER|SWP_NOACTIVATE);
            // Align full rows to the same baseline as the other manager pages.
            int spare=height-listY-104-(error.empty()?0:28);
            count=(std::max)(1,px(spare)/px(rowHeight));
        } else {
            height=browsing ? listY+count*rowHeight+104+(error.empty()?0:28) : naming || choosing ? 386 : 201;
            position(work,host);
        }
        int bottom=height-44;
        place(dismissButton,true,width-42,7,34,32);
        place(importButton,browsing,width-210,8,76,30);
        place(exportButton,browsing,width-128,8,76,30);
        int left=browsing || choosing ? 52 : 26;
        place(edit,choosing || naming || (browsing && search),left,inputY+8,width-left-26,21);
        SetWindowPos(list,nullptr,px(8),px(listY),px(width-16),count*px(rowHeight),
                     SWP_NOZORDER|SWP_NOACTIVATE|
                     (browsing && SendMessageW(list,LB_GETCOUNT,0,0)>0 ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
        for(int i=0;i<16;i++) place(swatch[i],naming,16+(i%8)*42,170+i/8*33,32,32);
        for(int i=0;i<int(ARRAYSIZE(icons));i++) place(icons[i],naming,16+i*36,262,32,32);
        if (naming) {
            SendMessageW(compact,WM_SETFONT,reinterpret_cast<WPARAM>(body),FALSE);
            SetWindowTheme(compact, GetRValue(bg)<128 ? L"DarkMode_Explorer" : L"Explorer",nullptr);
        }
        place(compact,naming,width-126,76,108,24);
        place(more,naming,width-145,262,128,32);
        place(prevIcons,choosing,width-200,bottom,46,32);
        place(nextIcons,choosing,width-148,bottom,46,32);
        updateGrid();
        place(rename,browsing,14,bottom-41,86,31);
        place(remove,browsing && items.size()>1,106,bottom-41,84,31);
        place(add,browsing,14,bottom,138,32);
        place(copy,browsing,159,bottom,width-173,32);
        int actionWidth=mode==Create ? 148 : 90;
        place(cancel,!browsing,choosing?width-96:width-108-actionWidth,bottom,choosing?80:86,32);
        place(accept,!browsing && !choosing,width-14-actionWidth,browsing ? bottom-41 : bottom,actionWidth,32);
        if (browsing) updateButtons();
        InvalidateRect(window, nullptr, TRUE);
    }
    void page(Mode next, unsigned id = UINT_MAX, std::wstring problem = {}) {
        stopPreview();
        changing = true;
        ++pageSerial;
        mode = next;
        choosing=false;
        hoverRow=-1;
        editing = id;
        error = std::move(problem);
        search = items.size() >= 5;
        const Space* item = get(id);
        draft=next==Import ? dialog.item.theme : next==Rename && item ? item->theme : 0;
        refreshTheme();
        SetWindowTextW(edit, next == Import ? dialog.item.title.c_str() :
                       next == Rename && item ? item->title.c_str() : L"");
        hintText = next == Browse ? L"Search workspaces" : L"Enter a name";
        InvalidateRect(edit, nullptr, TRUE);
        layout();
        if (next == Browse) {
            EnableWindow(copy, !items.empty() && items.size() < maxTabs);
            EnableWindow(add, !items.empty() && items.size() < maxTabs);
            EnableWindow(importButton, !items.empty() && items.size() < maxTabs);
            filter(id == UINT_MAX ? active : id);
        } else {
            SetWindowTextW(accept, next == Create ? L"Create and open" :
                           next == Rename ? L"Save" : next == Import ? L"Import" : L"Remove");
            EnableWindow(accept, TRUE);
        }
        changing = false;
        if (container) ShowWindow(window,SW_SHOWNA);
        else {
            if (!IsWindowVisible(window)) ShowWindow(window, SW_SHOW);
            SetForegroundWindow(window);
        }
        if (!container || GetForegroundWindow()==container)
            SetFocus(next == Browse ? (search ? edit : list) : next == Remove ? cancel : edit);
        if (next == Rename || next == Import) SendMessageW(edit, EM_SETSEL, 0, -1);
    }
    void warn(PCWSTR text) {
        error = text;
        InvalidateRect(window, nullptr, FALSE);
        if (mode == Create || mode == Rename || mode == Import) SetFocus(edit);
        MessageBeep(MB_ICONWARNING);
    }
    void apply() {
        if (changing || !useWorkspaces || !usableFrame(owner)) return;
        if (mode == Browse) {
            auto row = get(selectedId());
            if (!row) return;
            if (row->id == active) {
                if (!container) dismiss();
                return;
            }
            if (!row->count) return;
            result = {Choice::Workspace, row->title, {}, {}, row->id};
            submitted = true;
            return dismiss();
        }

        std::wstring name;
        if (mode != Remove) {
            name = input();
            if (auto issue = titleError(items, name, editing)) return warn(issue);
        }

        // Renaming or removing a saved set never navigates Explorer. Refuse
        // to edit metadata changed by another instance since this list opened.
        unsigned old = 0;
        auto disk = readSpaces(file, old);
        if (!std::equal(items.begin(), items.end(), disk.begin(), disk.end(),
                [](const Space& a, const Space& b) { return a.id == b.id && a.title == b.title && a.theme==b.theme; }))
            return warn(L"Workspaces changed. Reopen this window and try again.");
        auto updated = items;
        if (mode == Import || mode == Create) {
            // Commit before handing focus back to Explorer. Opening a window
            // is asynchronous and must never determine whether the draft survives.
            unsigned slot = nextSpace(file, items);
            if (slot == UINT_MAX || items.size() >= maxTabs)
                return warn(L"Could not add a workspace.");
            PortableSpace data = mode==Import ? dialog.item : liveCopy;
            if(mode==Create && fresh) {
                data.paths={L"::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}"};
                data.slot=0;
            }
            if(data.paths.empty() || data.slot>=data.paths.size())
                return warn(L"Tabs are still loading. Try again.");
            auto targetFile=workspaceFile(file,slot);
            if(!missingFile(targetFile) || !verifiedWrite(targetFile,data.paths,data.slot))
                return warn(L"Could not save the workspace tabs.");
            updated.push_back({slot,name,data.paths.size(),draft});
            if(!writeSpaces(file,updated,old)) {
                DeleteFileW(targetFile.c_str());
                return warn(L"Could not save the list of workspaces.");
            }
            if(mode==Create) {
                items=std::move(updated);
                result={Choice::Workspace,name,{},{},slot};
                submitted=true;
                stopPreview();
                return dismiss();
            }
            dialog.item = {};
            items = std::move(updated);
            return page(Browse, slot);
        }
        auto target = std::find_if(updated.begin(), updated.end(),
                                    [&](const auto& item) { return item.id == editing; });
        if (target == updated.end()) return;
        Session* retiring=nullptr;
        HWND live=nullptr;
        if (mode == Remove) {
            if(items.size()<2) return warn(L"Keep at least one workspace.");
            retiring=findSession ? findSession(editing) : nullptr;
            live=spaceWindow(editing);
            if(retiring && !live && retiring->lastFrame==owner && editing==active)
                live=owner;
            if((live && (!retiring || retiring->lastFrame!=live)) ||
               (retiring && (!live || retiring->restoreOnOpen || retiring->multiple)) ||
               (editing==active && !retiring))
                return warn(L"Wait for this workspace to finish opening and try again.");
            updated.erase(target);
        } else {
            target->title = name;
            target->theme=draft;
        }
        const unsigned startup=mode==Remove && editing==old ?
            (active!=editing && get(active) ? active : updated.front().id) : old;
        if(live && !SetPropW(live,independentFrame,live))
            return warn(L"Could not keep the window open. Workspace unchanged.");
        auto rollback=[&] {
            if(live) RemovePropW(live,independentFrame);
        };
        auto detach=[&] {
            if(!retiring) return;
            retiring->workspace=separateSpace;
            mark(live,spaceTag,separateSpace+1);
            if(active==editing) active=separateSpace;
        };
        if (!writeSpaces(file,updated,startup)) {
            rollback();
            return warn(L"Could not save workspaces. Please try again.");
        }
        if (mode == Remove) {
            bool wasDefault=linkWorkspace==editing;
            if(wasDefault && !setLinkWorkspace(file,UINT_MAX)) {
                if(!writeSpaces(file,items,old)) {items=updated;detach();} else rollback();
                return warn(L"Could not clear the default workspace. The saved copy was kept.");
            }
            auto oldFile = workspaceFile(file, editing);
            if (!DeleteFileW(oldFile.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) {
                if (writeSpaces(file, items, old)) {
                    rollback();
                    if(wasDefault && !setLinkWorkspace(file,editing))
                        return warn(L"Workspace kept. Please choose the default workspace again.");
                    return warn(L"Could not remove this workspace. Please try again.");
                }
                detach();
                items = std::move(updated);
                return page(Browse, active, L"Removed from the list. The saved copy is still on disk.");
            }
        }
        detach();
        // The catalog notification will commit the preview on the Explorer thread.
        if(mode==Rename && editing==active) stopPreview(false);
        items = std::move(updated);
        page(Browse, mode == Remove ? active : editing);
    }
    void transfer(bool save) {
        if (mode != Browse || dialog.thread || !useWorkspaces) return;
        PortableSpace data;
        if (save) {
            auto row = get(selectedId());
            if (!row) return;
            if (row->id == active) data = liveCopy;
            else data.paths = loadSession(workspaceFile(file, row->id).c_str(), data.slot);
            data.title = row->title;
            data.theme = row->theme;
            if (data.paths.empty() || data.slot >= data.paths.size())
                return page(Browse, row->id, L"These saved tabs are unavailable.");
        }
        lastId = selectedId();
        if (!dialog.start(owner,save,std::move(data),container))
            return page(Browse, lastId, L"Could not start the file picker.");
        if (!container) ShowWindow(window, SW_HIDE);
    }
    void finishTransfer(const Session& session) {
        if (!dialog.thread || WaitForSingleObject(dialog.thread.get(), 0) != WAIT_OBJECT_0) return;
        dialog.thread.reset();
        if(dialog.picking) {
            dialog.picking=false;
            if(!dialog.cancelled && colorPage==pageSerial && IsWindowVisible(window) &&
               useWorkspaces && usableFrame(dialog.owner) && session.workspace==active) {
                draft=(draft&~colorMask)|tintBit|dialog.color;
                preview();
                refreshTheme();
            }
            return;
        }
        if (container && !IsWindowVisible(window)) return;
        if (!useWorkspaces || !usableFrame(dialog.owner) || session.lastFrame != dialog.owner ||
            session.workspace != active || session.multiple || session.restoreOnOpen) return;
        if (dialog.cancelled) return page(Browse, lastId);
        if (!dialog.error.empty()) return page(Browse, lastId, dialog.error);
        if (dialog.writing) return page(Browse, lastId);
        auto original = dialog.item.title;
        for (unsigned i = 2; titleError(items, dialog.item.title, UINT_MAX); ++i) {
            auto suffix = L" (" + std::to_wstring(i) + L")";
            auto prefix = original.substr(0, maxTitle - suffix.size());
            if (!prefix.empty() && IS_HIGH_SURROGATE(prefix.back())) prefix.pop_back();
            dialog.item.title = prefix + suffix;
        }
        page(Import);
    }
    void click(HWND control) {
        if (changing || dialog.thread || !IsWindowEnabled(control)) return;
        auto id = selectedId();
        if (control==dismissButton) return dismiss();
        if(control==more) return galleryPage(true);
        if(choosing) {
            if(control==cancel) return galleryPage(false);
            if(control==nextIcons && offset+ARRAYSIZE(cells)<matches.size()) offset+=ARRAYSIZE(cells);
            else if(control==prevIcons && offset) offset-=ARRAYSIZE(cells);
            else for(size_t i=0;i<ARRAYSIZE(cells) && offset+i<matches.size();i++)
                if(control==cells[i]){
                    draft=(draft&0xf1ffffffu)|(ULONGLONG(matches[offset+i]->code)<<32);
                    galleryPage(false);
                    preview();
                    return refreshTheme();
                }
            return updateGrid();
        }
        if (control==compact) {
            draft^=compactBit;
            preview();
            return refreshTheme();
        }
        for(unsigned i=0;i<ARRAYSIZE(icons);i++) if(control==icons[i]){
            draft=(draft&0xf1ffffffu)|(i==ARRAYSIZE(spaceIcons) ? ULONGLONG(leafIcon)<<32 : i<<25);
            preview();
            return refreshTheme();
        }
        for(int i=0;i<16;i++) if(control==swatch[i]){
            COLORREF rgb=draft&0xffffff;
            if(i==15){
                colorPage=pageSerial;
                if(!dialog.pick(owner,rgb)) warn(L"Could not open the color picker.");
                return;
            } else rgb=colors[i];
            draft=(draft&~colorMask)|(i?tintBit|rgb:0);
            preview();
            return refreshTheme();
        }
        if (control == importButton) transfer(false);
        else if (control == exportButton) transfer(true);
        else if (control == add || control == copy) {fresh=control==add; page(Create);}
        else if (control == cancel) page(Browse, editing);
        else if (control == rename && get(id)) page(Rename, id);
        else if (control == remove && get(id) && items.size()>1) page(Remove, id);
        else if (control == accept) apply();
    }
    bool key(const MSG& msg) {
        if (!window || (msg.message!=WM_KEYDOWN && msg.message!=WM_SYSKEYDOWN) || !IsWindowVisible(window) ||
            (msg.hwnd != window && !IsChild(window, msg.hwnd))) return false;
        const auto key=pressedChord(msg.wParam);
        const auto keys=bindings();
        if(choosing && msg.message==WM_KEYDOWN) {
            if(msg.wParam==VK_ESCAPE){galleryPage(false);return true;}
            if(msg.wParam==VK_RETURN){click(msg.hwnd==edit ? cells[0] : msg.hwnd);return true;}
            if(msg.wParam==VK_NEXT || msg.wParam==VK_PRIOR){click(msg.wParam==VK_NEXT?nextIcons:prevIcons);return true;}
        }
        if (mode==Browse && key && (key==keys[KCreate] || key==keys[KImport] ||
            key==keys[KExport] || key==keys[KRename] || (key==keys[KRemove] && msg.hwnd==list))) {
            if (!(msg.lParam&(1LL<<30))) click(key==keys[KCreate] ? add : key==keys[KImport] ? importButton :
                key==keys[KExport] ? exportButton : key==keys[KRename] ? rename : remove);
            return true;
        }
        if (msg.message==WM_SYSKEYDOWN) return false;
        if (msg.hwnd == edit && msg.wParam == 'A' && GetKeyState(VK_CONTROL) < 0) {
            SendMessageW(edit, EM_SETSEL, 0, -1);
        } else if (msg.wParam == VK_ESCAPE) {
            if (mode == Browse) dismiss();
            else page(Browse, editing);
        } else if (msg.wParam == VK_TAB) {
            auto ctl=GetNextDlgTabItem(container ? container : window,GetFocus(),GetKeyState(VK_SHIFT)<0);
            if (ctl) SetFocus(ctl);
        } else if (msg.wParam == VK_RETURN) {
            if (msg.hwnd == edit || msg.hwnd == list || msg.hwnd == window) {
                if (mode != Remove) apply();
            } else click(msg.hwnd);
        } else if (mode == Browse && msg.hwnd == edit &&
                   (msg.wParam == VK_UP || msg.wParam == VK_DOWN)) {
            SendMessageW(list, WM_KEYDOWN, msg.wParam, msg.lParam);
        } else return false;
        return true;
    }
    void command(HWND child, WORD change) {
        if (child == edit) {
            if (change==EN_CHANGE && choosing) return findIcons();
            if(change==EN_CHANGE && !changing && (mode==Rename || mode==Create) && !(draft&compactBit)) preview();
            if (change == EN_CHANGE && mode == Browse) filter();
            if (change == EN_CHANGE && !changing) error.clear();
            InvalidateRect(window, nullptr, FALSE);
        } else if (child == list) {
            if (change == LBN_SELCHANGE) updateButtons();
            if (change == LBN_DBLCLK) apply();
            if (change == LBN_SETFOCUS || change == LBN_KILLFOCUS)
                InvalidateRect(list, nullptr, TRUE);
        } else if (change == BN_CLICKED) click(child);
    }
    void open(HWND host, const Session& session, size_t count, std::wstring problem = {},UINT action=Spaces) {
        showPage(host,session.filePath,session.workspace,count,std::move(problem),action);
    }
    void showPage(HWND host,const std::wstring& storage,unsigned workspace,size_t count,
                  std::wstring problem={},UINT action=Spaces) {
        if (dialog.thread) return;
        if (window && !IsWindow(window)) window=nullptr;
        if (!window) {
            floating=true;
            rowHeight=46;
            if (!createControls<SpacePanel>(container ? pageClass : className,256)) return;
            SetWindowSubclass(list,trackList,1,reinterpret_cast<DWORD_PTR>(this));
            importButton = make(L"BUTTON", L"Import", BS_OWNERDRAW, 108);
            exportButton = make(L"BUTTON", L"Export", BS_OWNERDRAW, 109);
            add = make(L"BUTTON", L"New workspace", BS_OWNERDRAW, 103);
            copy = make(L"BUTTON", L"Create with current tabs", BS_OWNERDRAW, 110);
            rename = make(L"BUTTON", L"Edit", BS_OWNERDRAW, 104);
            for(int i=0;i<16;i++) swatch[i]=make(L"BUTTON",names[i],BS_OWNERDRAW,200+i);
            for(int i=0;i<int(ARRAYSIZE(icons));i++) icons[i]=make(L"BUTTON",symbolsText[i],BS_OWNERDRAW,220+i);
            CreateWindowExW(0,L"STATIC",L"",WS_CHILD,0,0,0,0,window,
                            reinterpret_cast<HMENU>(previewTitleId),nullptr,nullptr);
            more=make(L"BUTTON",L"More icons",BS_OWNERDRAW,231);
            prevIcons=make(L"BUTTON",L"‹",BS_OWNERDRAW,232);
            nextIcons=make(L"BUTTON",L"›",BS_OWNERDRAW,233);
            SetWindowSubclass(window,galleryProc,0,reinterpret_cast<DWORD_PTR>(this));
            for(int i=0;i<60;i++){
                cells[i]=make(L"BUTTON",L"",BS_OWNERDRAW,300+i);
                SetWindowSubclass(cells[i],galleryProc,i+1,reinterpret_cast<DWORD_PTR>(this));
            }
            compact=make(L"BUTTON",L"Show name",BS_AUTOCHECKBOX,230);
            remove = make(L"BUTTON", L"Remove", BS_OWNERDRAW, 105);
            cancel = make(L"BUTTON", L"Cancel", BS_OWNERDRAW, 106);
            accept = make(L"BUTTON", L"Switch", BS_OWNERDRAW, 107);
        }
        if (!dismissButton || !edit || !list || !add || !rename || !remove || !cancel || !accept ||
            !importButton || !exportButton) return;
        owner = host;
        submitted = false;
        file=storage;
        items=readSpaces(file,active);
        active=workspace;
        if (items.empty() || (active!=separateSpace && !get(active))) {
            items.clear();
            problem = L"Workspace data is unavailable. Your saved tabs are unchanged.";
        }
        for (auto& entry : items) {
            DWORD slot = 0;
            entry.count = entry.id == active ? count :
                loadSession(workspaceFile(file, entry.id).c_str(), slot).size();
        }
        if (container) style(dpi);
        else style(GetDpiForWindow(positioned?window:host));
        // No cross-process owner. Keep the two input queues independent.
        if (!container)
            SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        if (problem.empty() && (action==BlankWorkspace || action==CopyWorkspace)) {
            fresh=action==BlankWorkspace;
            page(Create);
        } else if(problem.empty() && action==EditWorkspace) page(Rename,active);
        else page(Browse, active, std::move(problem));
    }
};

// Keep the caption intact for native accessibility and path matching. The
// two-line presentation is derived without touching the disk or a UNC host.
static std::wstring folderTitle(const std::wstring& path) {
    auto end = path.find_last_not_of(L"\\/");
    if (end == path.npos || end < 2) return path;
    auto slash = path.find_last_of(L"\\/", end);
    return slash == path.npos ? path : path.substr(slash+1, end-slash);
}

struct TabPicker : PickerPanel {
    std::function<Session*(unsigned)> lookup;
    unsigned destination=UINT_MAX;
    std::wstring destinationName;
    static constexpr PCWSTR windowTitle=L"Tab manager";
    static constexpr PCWSTR className = L"ExplorerTabManager.Selection";
    SpacePanel spaces, workspacePane;
    bool workspacePage=false;
    // Keep immutable snapshots while the manager is open. Re-read on
    // reopen, after history rotation, or when the retention policy changes.
    size_t previewRevision{};
    bool fullHistory{};
    std::wstring previewFile;
    std::vector<Choice> recoveryRows;
    bool recoveryChanged(const std::wstring& file) const {
        return previewRevision!=recoveryRevision || fullHistory!=keepHistory || previewFile!=file;
    }
    void appendRecovery(std::vector<Choice>& out,const std::wstring& file,bool reopen) {
        if (reopen || recoveryChanged(file)) {
            previewRevision=recoveryRevision;
            previewFile=file;
            fullHistory=keepHistory;
            recoveryRows.clear();
            if (file.empty()) return;
            for (unsigned i = 1; i <= (fullHistory ? 6U : 1U); ++i) {
                DWORD slot = 0;
                auto file = i == 6 ? previewFile + L".rescue" : historyFile(previewFile, i);
                auto old = loadSession(file.c_str(), slot);
                if (old.empty()) continue;
                auto label = (i == 6 ? L"Recovery before a large change" : L"Recovery " + std::to_wstring(i)) +
                             L"    " + SpacePanel::countLabel(old.size()) + L"    " + displayFolder(old[slot]);
                Choice row{Choice::Recover, label, old[slot], {}, i == 6 ? 0U : i, false, old.size()};
                row.snapshot = std::make_shared<RecoveryCopy>(RecoveryCopy{std::move(old), slot});
                recoveryRows.push_back(std::move(row));
            }
        }
        out.insert(out.end(),recoveryRows.begin(),recoveryRows.end());
    }
    void prepareWorkspaces(const Session& s,const Locations& paths,DWORD selected) {
        workspacePane.file=s.filePath;
        workspacePane.active=s.workspace;
        workspacePane.liveCopy={L"",s.deferred.complete(paths),selected};
        if (workspacePage && workspacePane.mode==SpacePanel::Browse) {
            for (auto& item:workspacePane.items)
                if (item.id==s.workspace) item.count=workspacePane.liveCopy.paths.size();
            InvalidateRect(workspacePane.list,nullptr,FALSE);
        }
    }
    std::vector<Choice> rows;
    HWND current{};
    int chosen = -1, openCount = 0;
    bool filtered = false;
    enum RowAction : UINT { SwitchTo=1, PinRow, SeparateRow, LinkRow, CloseRow, SplitRow, MoveRow };
    RowAction operation=SwitchTo;
    bool inMenu=false;
    std::vector<MenuLine> rowMenu(int i) const {
        if (previewIndex>=0 || i<0 || static_cast<size_t>(i)>=rows.size() ||
            rows[i].kind!=Choice::Current) return {};
        auto& row=rows[i];
        std::vector<MenuLine> menu{
            {SwitchTo,L"Switch to tab",L"\uE8FD",true,false},
            {PinRow,row.pinned ? L"Unpin tab" : L"Pin tab",row.pinned ? L"\uE77A" : L"\uE718",true,false}
        };
        if (openFoldersInTabs && canSeparate(row.folder))
            menu.push_back({SeparateRow,L"Open in new window",L"\uE8A7",true,false});
        if (openFoldersInTabs && localPath(row.folder))
            menu.push_back({LinkRow,L"Create desktop shortcut",L"\uE71B",true,false});
        if (canSeparate(row.folder)) {
            menu.push_back({SplitRow,L"Open side by side",L"\uE8A9",true,false});
            if(!row.pinned && openCount>1 && useWorkspaces && !workspacePane.file.empty())
                menu.push_back({MoveRow,L"Move to workspace...",L"\uE8A7",true,false});
        }
        menu.push_back({CloseRow,row.pinned ? L"Unpin to close" : openCount<2 ? L"Last tab" : L"Close tab",
                        L"\uE711",!row.pinned && openCount>1,true});
        return menu;
    }
    void queueRow(int index,RowAction what) {
        if (index<0 || static_cast<size_t>(index)>=rows.size()) return;
        if (what==CloseRow && (rows[index].pinned || openCount<2)) return;
        operation=what;
        chosen=index;
        if (usableFrame(owner)) SetForegroundWindow(owner);
    }
    void popup(POINT pt) {
        if (inMenu || previewIndex>=0 || !IsWindowVisible(list)) return;
        bool keyboard=pt.x==-1 && pt.y==-1;
        int pos=static_cast<int>(SendMessageW(list,LB_GETCURSEL,0,0));
        if (!keyboard) {
            POINT p=pt;
            ScreenToClient(list,&p);
            auto hit=SendMessageW(list,LB_ITEMFROMPOINT,0,MAKELPARAM(p.x,p.y));
            if (HIWORD(hit)) return;
            pos=LOWORD(hit);
            RECT bounds{};
            if (SendMessageW(list,LB_GETITEMRECT,pos,reinterpret_cast<LPARAM>(&bounds))==LB_ERR ||
                !PtInRect(&bounds,p)) return;
        }
        if (pos<0) return;
        int index=static_cast<int>(SendMessageW(list,LB_GETITEMDATA,pos,0));
        auto lines=rowMenu(index);
        if (lines.empty()) return;
        SendMessageW(list,LB_SETCURSEL,pos,0);
        updateAction();
        SetFocus(list);
        if (keyboard) {
            RECT r{};
            SendMessageW(list,LB_GETITEMRECT,pos,reinterpret_cast<LPARAM>(&r));
            pt={r.left+px(55),r.top+px(32)};
            ClientToScreen(list,&pt);
        }
        auto menu=CreatePopupMenu();
        if (!menu) return;
        auto brush=CreateSolidBrush(panel);
        MENUINFO info{sizeof(info)};
        info.fMask=MIM_BACKGROUND;
        info.hbrBack=brush;
        SetMenuInfo(menu,&info);
        for (auto& item:lines) {
            MENUITEMINFOW m{sizeof(m)};
            m.fMask=MIIM_ID|MIIM_FTYPE|MIIM_STATE|MIIM_DATA|MIIM_STRING;
            m.fType=MFT_OWNERDRAW;
            m.fState=item.enabled ? MFS_ENABLED : MFS_DISABLED;
            m.wID=item.id;
            m.dwTypeData=const_cast<PWSTR>(item.title);
            m.dwItemData=reinterpret_cast<ULONG_PTR>(&item);
            InsertMenuItemW(menu,GetMenuItemCount(menu),TRUE,&m);
        }
        inMenu=true;
        UINT command=TrackPopupMenuEx(menu,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTBUTTON,
                                      pt.x,pt.y,window,nullptr);
        inMenu=false;
        DestroyMenu(menu);
        DeleteObject(brush);
        if(command==MoveRow) {
            unsigned active{};
            auto catalog=readSpaces(workspacePane.file,active);
            if(catalog.empty()) return;
            auto targets=CreatePopupMenu();
            if(!targets) return;
            for(size_t i=0;i<catalog.size();++i) {
                if(catalog[i].id==workspacePane.active) continue;
                std::wstring label;
                for(auto ch:catalog[i].title) {label+=ch;if(ch==L'&') label+=ch;}
                AppendMenuW(targets,MF_STRING,i+1,label.c_str());
            }
            AppendMenuW(targets,MF_STRING,catalog.size()+1,L"New workspace...");
            inMenu=true;
            auto result=TrackPopupMenuEx(targets,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTBUTTON,pt.x,pt.y,window,nullptr);
            inMenu=false;
            DestroyMenu(targets);
            if(!result || result>catalog.size()+1) return;
            bool create=result==catalog.size()+1;
            destination=create?UINT_MAX:catalog[result-1].id;
            destinationName=create?L"":catalog[result-1].title;
        }
        for (auto& item:lines)
            if (command==item.id && item.enabled) queueRow(index,static_cast<RowAction>(command));
    }
    int pressed=-1;
    int hotSetting=-1;
    void hoverSetting(int id) {
        if (hotSetting==id) return;
        for (int i:{hotSetting,id}) {
            RECT rect{};
            if (i>=0 && SendMessageW(list,LB_GETITEMRECT,i,reinterpret_cast<LPARAM>(&rect))!=LB_ERR)
                InvalidateRect(list,&rect,FALSE);
        }
        hotSetting=id;
    }
    static LRESULT CALLBACK listProc(HWND h,UINT msg,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data) {
        auto panel=reinterpret_cast<TabPicker*>(data);
        if (msg==WM_MOUSEMOVE) {
            auto hit=SendMessageW(h,LB_ITEMFROMPOINT,0,l);
            int item=HIWORD(hit)?-1:LOWORD(hit);
            if (item>=0 && panel->hotSetting<0) {
                TRACKMOUSEEVENT event{sizeof(event),TME_LEAVE,h,0};
                TrackMouseEvent(&event);
            }
            panel->hoverSetting(item);
        } else if (msg==WM_MOUSELEAVE || msg==WM_MOUSEWHEEL || msg==WM_VSCROLL || msg==WM_KEYDOWN)
            panel->hoverSetting(-1);
        if (msg==WM_NCDESTROY) RemoveWindowSubclass(h,listProc,id);
        if (msg==WM_LBUTTONDOWN || msg==WM_LBUTTONDBLCLK) {
            auto hit=SendMessageW(h,LB_ITEMFROMPOINT,0,l);
            panel->pressed=(msg==WM_LBUTTONDOWN && !HIWORD(hit))?LOWORD(hit):-1;
        }
        if (msg==WM_CANCELMODE || msg==WM_CAPTURECHANGED) panel->pressed=-1;
        if (msg==WM_LBUTTONUP) {
            auto start=panel->pressed;
            panel->pressed=-1;
            auto hit=SendMessageW(h,LB_ITEMFROMPOINT,0,l);
            auto result=DefSubclassProc(h,msg,w,l);
            RECT row{};
            if (start<0 || HIWORD(hit) || LOWORD(hit)!=start || start!=SendMessageW(h,LB_GETCURSEL,0,0) ||
                SendMessageW(h,LB_GETITEMRECT,start,reinterpret_cast<LPARAM>(&row))==LB_ERR ||
                !PtInRect(&row,{static_cast<short>(LOWORD(l)),static_cast<short>(HIWORD(l))})) return result;
            int i=panel->selection();
            if (i<0 || panel->editingRules) return result;
            auto kind=panel->rows[i].kind;
            if (panel->settings || (panel->previewIndex<0 && (kind==Choice::Current ||
                kind==Choice::Remote || kind==Choice::Closed || kind==Choice::Pinned || kind==Choice::Sleeping ||
                kind==Choice::Recover || kind==Choice::WakeAll || kind==Choice::Settings ||
                kind==Choice::OpenSpaces || kind==Choice::KeyPage))) panel->apply();
            return result;
        }
        if (msg==WM_CONTEXTMENU) {
            reinterpret_cast<TabPicker*>(data)->popup({static_cast<short>(LOWORD(l)),static_cast<short>(HIWORD(l))});
            return 0;
        }
        return DefSubclassProc(h,msg,w,l);
    }

    std::vector<Choice> previousRows;
    int previewIndex = -1;
    size_t missingCount = 0;
    bool deferredVisible=false;
    // A persistent sidebar keeps actions visible even with a long tab list.
    // Each item is a native button, so Tab, Space and accessibility tools work.
    enum Item { OpenTabs, Pins, ClosedTabs, Deferred, Recovery,
                Groups, Keyboard, SettingsPage, ItemCount };
    struct Entry {
        PCWSTR title, glyph, description, tooltip;
        HWND button{};
        unsigned count{};
        int row = -1;
    };
    Entry nav[ItemCount] = {
        {L"Open tabs", L"\uE8FD", L"Right-click a tab to pin it, open it in a new window or close it.", L"Show all open tabs. Type to search all tabs and actions."},
        {L"Pinned", L"\uE718", L"Right-click a pinned tab to unpin it.", L"Switch to a pinned tab or reopen a saved pin."},
        {L"Recently closed", L"\uE81C", L"Reopen a tab or add the missing tabs from a closed window.", L"Reopen closed tabs or windows. Change the shortcut in Keyboard shortcuts."},
        {L"On demand", L"\uE896", L"Open saved folders now or retry disconnected drives.", L"Tabs saved for later and folders Explorer could not reach. Click one to open it."},
        {L"Recovery", L"\uE777", L"Preview a saved session and restore only missing tabs.", L"Check earlier sessions without closing your current tabs."},
        {L"Workspaces", L"\uE8B7", L"Open a workspace window", L"Create, rename or switch between sets of tabs."},
        {L"Keyboard shortcuts", L"\uE765", L"Change a shortcut", L"Choose keys for File Explorer, Tab manager and Workspaces."},
        {L"Settings", L"\uE713", L"Customize Explorer tabs", L"Adjust tabs, workspaces, shortcuts and recovery. Import or export settings."},
    };
    int section = OpenTabs, hover = -1, rail = 246, actionY = 0, panelRows = 6;
    bool compact = false;
    HWND clearHistory{};
    void clearRecent() {
        auto menu=CreatePopupMenu();
        if (!menu) return;
        static constexpr PCWSTR ranges[]={L"Today",L"Last 7 days",L"Last 30 days",L"All time"};
        static constexpr DWORD days[]={1,7,30,0};
        for (size_t i=0;i<4;++i) AppendMenuW(menu,MF_STRING,i+1,ranges[i]);
        RECT r{};
        GetWindowRect(clearHistory,&r);
        inMenu=true;
        auto id=TrackPopupMenuEx(menu,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTALIGN,r.right,r.bottom,window,nullptr);
        DestroyMenu(menu);
        if (id>0 && id<=4) {
            auto question=std::wstring(L"Clear recently closed tabs and windows?\n\n")+ranges[id-1]+
                L"\n\nSaved workspaces, recovery points and open tabs will stay as they are.";
            if (MessageBoxW(window,question.c_str(),L"Clear history",MB_YESNO|MB_DEFBUTTON2|MB_ICONQUESTION)==IDYES) {
                if (!recentLog.clear(days[id-1],localDay())) MessageBeep(MB_ICONWARNING);
                else {
                    std::erase_if(rows,[](auto& row){return row.kind==Choice::Closed;});
                    appendRecent(rows);
                    indexMenu();
                    filter();
                }
            }
        }
        inMenu=false;
    }
    static void appendRecent(std::vector<Choice>& out) {
        for (size_t i=recentLog.items.size();i>0;--i) {
            auto& e=recentLog.items[i-1];
            const auto& path=e.paths[e.slot];
            Choice row{Choice::Closed,(e.group ? L"Window    " : L"Closed    ")+displayFolder(path),
                       path,{},static_cast<unsigned>(i-1)};
            if (e.group) {
                row.count=e.paths.size();
                row.snapshot=std::make_shared<RecoveryCopy>(RecoveryCopy{e.paths,e.slot});
            }
            out.push_back(std::move(row));
        }
    }
    HWND tips{},github{};
    static constexpr PCWSTR repository=L"https://github.com/MXXQN/explorer-tab-manager";
    static LRESULT CALLBACK linkProc(HWND h,UINT msg,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data) {
        if(msg==WM_SETCURSOR && LOWORD(l)==HTCLIENT) {
            SetCursor(LoadCursorW(nullptr,IDC_HAND));
            return TRUE;
        }
        if(msg==WM_NCDESTROY) RemoveWindowSubclass(h,linkProc,id);
        return DefSubclassProc(h,msg,w,l);
    }
    void drawRepository(const DRAWITEMSTRUCT& d) {
        auto dc=d.hDC;
        auto r=d.rcItem;
        FillRect(dc,&r,bgBrush);
        bool focus=(d.itemState&ODS_FOCUS) && !(d.itemState&ODS_NOFOCUSRECT);
        bool hot=(d.itemState&(ODS_SELECTED|ODS_HOTLIGHT)) || (SendMessageW(github,BM_GETSTATE,0,0)&BST_HOT);
        if(hot || focus) box(dc,r,selected,selected,5);
        auto color=contrast ? (hot || focus ? onAccent : ink) : accent;
        label(dc,area(3,0,48,30),L"GitHub",small,color,DT_CENTER);
        label(dc,area(49,0,19,30),L"\uE8A7",symbols,color,DT_CENTER);
        if(focus) {InflateRect(&r,-2,-2);DrawFocusRect(dc,&r);}
    }
    void style(int scale) {
        PickerPanel::style(scale);
        if (workspacePane.window) workspacePane.style(dpi);
        if (tips) {
            SendMessageW(tips,TTM_SETMAXTIPWIDTH,0,px(290));
            SetWindowTheme(tips, GetRValue(bg)<128 ? L"DarkMode_Explorer" : L"Explorer",nullptr);
        }
    }
    int buttonIndex(HWND ctl) const {
        for (int i=0; i<ItemCount; ++i) if (ctl && nav[i].button==ctl) return i;
        return -1;
    }
    static LRESULT CALLBACK hoverProc(HWND h,UINT msg,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data) {
        auto self=reinterpret_cast<TabPicker*>(data);
        if (msg==WM_MOUSEMOVE && self->hover!=static_cast<int>(id)) {
            if (self->hover>=0) InvalidateRect(self->nav[self->hover].button,nullptr,FALSE);
            self->hover=static_cast<int>(id);
            TRACKMOUSEEVENT tracking{sizeof(tracking),TME_LEAVE,h,0};
            TrackMouseEvent(&tracking);
            InvalidateRect(h,nullptr,FALSE);
        } else if (msg==WM_MOUSELEAVE && self->hover==static_cast<int>(id)) {
            self->hover=-1;
            InvalidateRect(h,nullptr,FALSE);
        } else if (msg==WM_NCDESTROY) {
            RemoveWindowSubclass(h,hoverProc,id);
        }
        return DefSubclassProc(h,msg,w,l);
    }
    void tooltip(Entry& entry,UINT message) {
        if (!tips || !entry.button) return;
        TOOLINFOW tool{static_cast<UINT>(offsetof(TOOLINFOW,lpReserved))};
        tool.uFlags=TTF_IDISHWND|TTF_SUBCLASS;
        tool.hwnd=window;
        tool.uId=reinterpret_cast<UINT_PTR>(entry.button);
        tool.lpszText=const_cast<LPWSTR>(entry.tooltip);
        SendMessageW(tips,message,0,reinterpret_cast<LPARAM>(&tool));
    }
    void createMenu() {
        INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES};
        InitCommonControlsEx(&controls);
        tips=CreateWindowExW(WS_EX_TOPMOST|WS_EX_NOACTIVATE,TOOLTIPS_CLASSW,nullptr,
            WS_POPUP|TTS_ALWAYSTIP|TTS_NOPREFIX,0,0,0,0,window,nullptr,GetModuleHandleW(nullptr),nullptr);
        if (tips) SendMessageW(tips,TTM_SETDELAYTIME,TTDT_INITIAL,450);
        for (int i=0; i<ItemCount; ++i) {
            auto& e=nav[i];
            e.button=make(L"BUTTON",e.title,BS_OWNERDRAW,120+i);
            if (!e.button) continue;
            SetWindowSubclass(e.button,hoverProc,i,reinterpret_cast<DWORD_PTR>(this));
            tooltip(e,TTM_ADDTOOLW);
        }
        github=make(L"BUTTON",L"GitHub",BS_OWNERDRAW,140);
        if(github) SetWindowSubclass(github,linkProc,1,0);
    }
    static bool inSection(int id, const Choice& r) {
        switch (id) {
        case OpenTabs: return r.kind==Choice::Current;
        case Pins: return r.kind==Choice::Pinned || (r.kind==Choice::Current && r.pinned);
        case ClosedTabs: return r.kind==Choice::Closed;
        case Deferred: return r.kind==Choice::Sleeping || r.kind==Choice::WakeAll;
        case Recovery: return r.kind==Choice::Recover;
        default: return false;
        }
    }
    bool syncDeferred() {
        // Count real folders before filtering. An unavailable drive can be
        // waiting for a retry even when on-demand loading is turned off.
        bool visible=onDemand || nav[Deferred].count>0;
        if (visible==deferredVisible) return false;
        deferredVisible=visible;
        if (!visible) {
            if (hover==Deferred) hover=-1;
            if (section==Deferred) {
                section=OpenTabs;
                bool wasChanging=changing;
                changing=true;
                SetWindowTextW(edit,L"");
                changing=wasChanging;
            }
            if (GetFocus()==nav[Deferred].button) SetFocus(previewIndex<0 ? edit : list);
        }
        return true;
    }
    void indexMenu() {
        for (auto& e:nav) { e.row=-1; e.count=0; }
        for (size_t i=0; i<rows.size(); ++i) {
            auto& r=rows[i];
            for (int k=OpenTabs;k<=Recovery;++k)
                if (r.kind!=Choice::WakeAll && inSection(k,r)) ++nav[k].count;
            int id=r.kind==Choice::OpenSpaces ? Groups : r.kind==Choice::KeyPage ? Keyboard :
                   r.kind==Choice::Settings ? SettingsPage : -1;
            if (id>=0) nav[id].row=static_cast<int>(i);
        }
        syncDeferred();
        panelRows=6;
        for (int i=0;i<Groups;++i) panelRows=(std::max)(panelRows,static_cast<int>(nav[i].count));
        for (int i=Groups;i<ItemCount;++i) {
            if (nav[i].button) EnableWindow(nav[i].button,nav[i].row>=0);
        }
    }
    void navigate(int id) {
        if (id<0 || id>=ItemCount) return;
        if (id==Deferred && !deferredVisible) return;
        if (id>=Groups && nav[id].row<0) return;
        if (tips) SendMessageW(tips,TTM_POP,0,0);
        if (workspacePage) {
            if (id==Groups || workspacePane.dialog.thread) return;
            hideWorkspaces();
        }
        if (editingRules) showOptions(previewIndex,optionCount);
        if (previewIndex>=0) back();
        if (id<Groups) {
            section=id;
            changing=true;
            SetWindowTextW(edit,L"");
            changing=false;
            SetWindowTextW(cancel,L"Back");
            filter();
            SetFocus(edit);
        } else if (id==Keyboard) {
            showKeys(nav[id].row);
        } else if (id==SettingsPage) {
            showOptions(nav[id].row);
        } else if (id==Groups) {
            workspacePage=true;
            workspacePane.container=window;
            layout();
            workspacePane.showPage(owner,workspacePane.file,workspacePane.active,workspacePane.liveCopy.paths.size());
            if (!workspacePane.window) {
                hideWorkspaces();
                filter();
            }
        }
    }
    void hideWorkspaces() {
        workspacePage=false;
        if (workspacePane.window) ShowWindow(workspacePane.window,SW_HIDE);
    }

    void drawMenu(const DRAWITEMSTRUCT& d,int id) {
        auto& e=nav[id];
        auto dc=d.hDC;
        RECT r=d.rcItem;
        bool active=id==(workspacePage ? Groups : keyPage ? Keyboard : settings ? SettingsPage : previewIndex>=0 ? Recovery : section);
        bool hot=hover==id || (d.itemState&ODS_SELECTED);
        bool enabled=!(d.itemState&ODS_DISABLED);
        auto fill=active || hot ? selected : panel;
        auto text=(active || hot) && contrast ? onAccent : ink;
        auto second=(active || hot) && contrast ? onAccent : muted;
        auto color=active ? (contrast ? onAccent : accent) : text;
        FillRect(dc,&r,bgBrush);
        r.bottom-=px(2);
        if (hot || active) box(dc,r,fill,fill,5);
        LONG y=r.bottom/2;
        if (active) box(dc,{0,y-px(8),px(3),y+px(8)},color,color,2);
        label(dc,{px(3),0,px(37),r.bottom},e.glyph,symbols,text,DT_CENTER);
        LONG end=r.right-px(10);
        if (id<Groups) {
            label(dc,{end-px(34),0,end,r.bottom},std::to_wstring(e.count),small,second,DT_RIGHT);
            end-=px(e.count>99?30:22);
        }
        label(dc,{px(39),0,end,r.bottom},e.title,body,enabled ? text : second);
        if ((d.itemState&ODS_FOCUS) && !(d.itemState&ODS_NOFOCUSRECT)) {
            InflateRect(&r,-px(3),-px(3));
            DrawFocusRect(dc,&r);
        }
    }
    void paintMenu(HDC dc) {
        auto rule=[&](RECT r) {
            SetDCBrushColor(dc,line);
            FillRect(dc,&r,static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        };
        label(dc,area(19,0,rail-26,headerHeight),L"Tab manager",heading,ink);
        rule(area(rail-1,0,1,height));
        rule(area(12,actionY-8,rail-24,1));
        label(dc,area(19,height-52,49,52),std::wstring(L"v")+WH_MOD_VERSION,small,muted);
        if(github) label(dc,area(64,height-52,10,52),L"\u00b7",small,muted,DT_CENTER);
    }

    ~TabPicker() {
        if (tips) DestroyWindow(tips);
        destroy(className);
    }

    int selection() const {
        auto position = SendMessageW(list, LB_GETCURSEL, 0, 0);
        if (position == LB_ERR) return -1;
        auto i = SendMessageW(list, LB_GETITEMDATA, position, 0);
        return i >= 0 && static_cast<size_t>(i) < rows.size() ? static_cast<int>(i) : -1;
    }
    PCWSTR verb(const Choice& row) const {
        switch (row.kind) {
        case Choice::Current:  return row.tab == current ? L"Go to tab" : L"Switch";
        case Choice::Closed:   return L"Reopen";
        case Choice::Recover:  return L"Preview";
        case Choice::WakeAll:  return L"Load all";
        case Choice::Shortcut: return L"Create";
        case Choice::PinCurrent: return row.pinned ? L"Unpin" : L"Pin";
        case Choice::NewWindow: return L"Open";
        default:               return L"Open";
        }
    }

    void updateAction() {
        auto i = selection();
        bool previewing = previewIndex >= 0;
        EnableWindow(accept,keyPage ? recording>=0 && keyReady : settings || (previewing ? missingCount>0 : i>=0));
        auto action = settings ? std::wstring(L"Save") : previewing ? (missingCount ? L"Restore " + std::to_wstring(missingCount) :
                      std::wstring(L"All open")) : i < 0 ? L"Open" : verb(rows[i]);
        SetWindowTextW(accept, action.c_str());
        InvalidateRect(accept, nullptr, FALSE);
        auto bottom = area(0,height-74,width,74);
        InvalidateRect(window, &bottom, FALSE);
    }
    void filter() {
        pressed=hotSetting=-1;
        wchar_t query[512]{};
        GetWindowTextW(edit, query, ARRAYSIZE(query));
        auto text = trimTitle(query);
        filtered = previewIndex < 0 && !text.empty();
        hintText = section==OpenTabs ? L"Search tabs, workspaces and actions" : L"Filter this list";
        InvalidateRect(edit,nullptr,TRUE);
        SendMessageW(list, WM_SETREDRAW, FALSE, 0);
        SendMessageW(list, LB_RESETCONTENT, 0, 0);
        for (size_t i = 0; i < rows.size(); ++i) {
            if (previewIndex<0 && !(filtered && section==OpenTabs) && !inSection(section,rows[i])) continue;
            const auto& title = rows[i].caption;
            if (filtered && FindStringOrdinal(FIND_FROMSTART, title.c_str(), -1,
                                             text.c_str(), -1, TRUE) < 0) continue;
            auto pos = SendMessageW(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(title.c_str()));
            if (pos >= 0) SendMessageW(list, LB_SETITEMDATA, pos, i);
        }
        LRESULT select=0;
        if (!filtered && previewIndex<0 && (section==OpenTabs || section==Pins)) {
            auto size=SendMessageW(list,LB_GETCOUNT,0,0);
            for (LRESULT j=0;j<size;++j) {
                auto index=SendMessageW(list,LB_GETITEMDATA,j,0);
                if (index>=0 && static_cast<size_t>(index)<rows.size() && rows[index].tab==current) select=j;
            }
        }
        SendMessageW(list,LB_SETCURSEL,select,0);
        SendMessageW(list, WM_SETREDRAW, TRUE, 0);
        layout();
        updateAction();
        InvalidateRect(list, nullptr, TRUE);
        InvalidateRect(window, nullptr, FALSE);
    }

    // Evaluate coverage at physical pixel centers for a pill and a circle.
    // Paint them in one pass so the thumb always has the same inset, even
    // when a fractional Windows scale makes the track height odd.
    void drawSwitch(HDC dc,int right,int center,bool on,bool hot,COLORREF surface,
                    COLORREF foreground,COLORREF track,COLORREF thumb) const {
        int w=px(40),h=px(20);
        if (w<2 || h<2) return;
        const double radius=h/2.0, cx=on?w-radius:radius;
        const double knob=h*(hot?0.35:0.30),stroke=(std::max)(1.0,h/20.0);
        auto mix=[](COLORREF a,COLORREF b,double opacity) {
            opacity=std::clamp(opacity,0.0,1.0);
            auto blend=[&](int x,int y){return static_cast<int>(x+(y-x)*opacity+0.5);};
            return RGB(blend(GetRValue(a),GetRValue(b)),blend(GetGValue(a),GetGValue(b)),
                       blend(GetBValue(a),GetBValue(b)));
        };
        std::vector<DWORD> pixels(w*h);
        for (int y=0;y<h;++y) {
            double dy=y+0.5-radius;
            for (int x=0;x<w;++x) {
                double dx=x+0.5-std::clamp(x+0.5,radius,w-radius);
                double edge=radius+0.5-std::sqrt(dx*dx+dy*dy);
                auto color=mix(surface,on?track:foreground,edge);
                if (!on) color=mix(color,surface,edge-stroke);
                double tx=x+0.5-cx;
                color=mix(color,on?thumb:foreground,knob+0.5-std::sqrt(tx*tx+dy*dy));
                pixels[y*w+x]=RGB(GetBValue(color),GetGValue(color),GetRValue(color));
            }
        }
        BITMAPINFO info{};
        info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth=w;
        info.bmiHeader.biHeight=-h;
        info.bmiHeader.biPlanes=1;
        info.bmiHeader.biBitCount=32;
        info.bmiHeader.biCompression=BI_RGB;
        SetDIBitsToDevice(dc,right-w,center-h/2,w,h,0,0,0,h,pixels.data(),&info,DIB_RGB_COLORS);
    }
    void drawItem(const DRAWITEMSTRUCT& d) {
        if (d.hwndItem != list) {
            int id=buttonIndex(d.hwndItem);
            if (d.hwndItem==github) drawRepository(d);
            else if (d.hwndItem==dismissButton) drawDismiss(d);
            else if (id>=0) drawMenu(d,id);
            else drawButton(d, d.hwndItem == accept);
            return;
        }
        auto dc = d.hDC;
        auto r = d.rcItem;
        FillRect(dc, &r, bgBrush);
        if (d.itemID == UINT_MAX || d.itemData >= rows.size()) return;
        auto& row = rows[d.itemData];
        bool option=row.kind==Choice::Option || row.kind==Choice::KeyRow;
        bool hot=static_cast<int>(d.itemID)==hotSetting;
        bool keyboard=(d.itemState&ODS_FOCUS) && !(d.itemState&ODS_NOFOCUSRECT);
        bool listening=row.kind==Choice::KeyRow && recording==static_cast<int>(row.index);
        const bool marked=listening || ((d.itemState&ODS_SELECTED) && (!option || contrast));
        const bool here = row.kind == Choice::Current && row.tab == current;
        r.bottom -= px(2);
        LONG y = (r.top + r.bottom) / 2;
        auto surface=(hot || marked) ? selected : bg;
        bool inverted=(marked || hot) && contrast;
        auto fg=inverted ? onAccent : ink;
        auto second=inverted ? onAccent : muted;
        auto highlight=inverted ? onAccent : accent;
        if (hot || marked || keyboard) box(dc,r,surface,keyboard ? highlight : surface,5);

        std::wstring full = displayFolder(row.folder);
        std::wstring title = folderTitle(full);
        std::wstring detail = title == full ? L"" : full;
        PCWSTR glyph=L"\uE8B7";
        std::wstring badge;
        switch (row.kind) {
        case Choice::Remote:
            detail=row.caption;
            glyph=L"\uE8A7";
            break;
        case Choice::Current:
            if (here) glyph=L"\uE73E";
            else if (full==L"Home") glyph=L"\uE80F";
            else if (full==L"This PC") glyph=L"\uE7F8";
            else if (full==L"Recycle Bin") glyph=L"\uE74D";
            else if (row.folder.size()==3 && row.folder[1]==L':') glyph=L"\uEDA2";
            break;
        case Choice::Pinned:
            glyph=L"\uE718";
            badge=L"Reopen";
            break;
        case Choice::Closed:
            glyph=row.snapshot?L"\uE8A7":L"\uE81C";
            badge=row.snapshot ? L"Window" : L"Tab";
            if (row.snapshot) {title=SpacePanel::countLabel(row.count);detail=full;}
            break;
        case Choice::Sleeping: glyph=L"\uE896"; badge=L"Open"; break;
        case Choice::PreviewTab:
            glyph=row.missing ? L"\uE8B7" : L"\uE73E";
            badge = row.wasActive ? L"Active · " : L"";
            badge += row.missing ? L"Missing" : L"Open";
            break;
        case Choice::Recover:
            glyph=L"\uE777";
            title = row.index ? L"Recovery " + std::to_wstring(row.index) : L"Before a large change";
            detail = SpacePanel::countLabel(row.count) + L"  ·  " + full;
            badge = L"Saved";
            break;
        case Choice::PinCurrent:
            glyph=row.pinned ? L"\uE77A" : L"\uE718";
            title=row.pinned ? L"Unpin current tab" : L"Pin current tab";
            detail=full;
            badge=shortcutHint(KPin);
            break;
        case Choice::OpenSpaces:
            title=L"Workspaces";
            detail=nav[Groups].description;
            badge=shortcutHint(KSpaces);
            break;
        case Choice::NewWindow:
            glyph=L"\uE8A7";
            title = L"Open in a separate window";
            detail = full;
            badge=shortcutHint(KSeparate);
            break;
        case Choice::Shortcut:
            glyph=L"\uE71B";
            title = L"Create desktop shortcut";
            detail = full;
            break;
        case Choice::WakeAll:
            glyph=L"\uE8F1";
            title = row.caption;
            break;
        case Choice::Settings: glyph=L"\uE713"; title=L"Settings"; detail=L"Customize Explorer tabs"; break;
        case Choice::KeyPage:
            glyph=L"\uE765"; title=L"Keyboard shortcuts"; detail=L"View and change shortcuts"; break;
        case Choice::KeyRow: {
            auto i=row.index;
            const auto& cmd=commands[i];
            glyph=cmd.glyph;
            title=cmd.title;
            detail=cmd.scope==ExplorerKeys ? L"File Explorer" : cmd.scope==ManagerKeys ? L"Tab manager" : L"Workspaces";
            if (!keyEnabled(i)) detail+=L"  ·  Off in Settings";
            badge=keyName(prefs.keys[i]);
            if (listening) {
                detail=!keyError.empty() ? keyError : keyReady ? L"Press Enter or click Save" : L"Press new keys. Esc cancels.";
                badge=keyReady ? keyName(proposal) : L"Press keys";
                if (!keyError.empty() && !contrast) second=danger;
            }
            break;
        }
        case Choice::Option:
            title=row.caption;
            detail=row.folder;
            badge=row.index==linkOption ? (workspacePane.active==linkWorkspace?L"On":L"Off") :
                  row.index==workspaceNameOption ? (workspaceNameVisible?L"On":L"Off") :
                  row.index<optionCount ? (prefs.value[row.index]?L"On":L"Off") : L"Edit";
            break;
        default: break;
        }

        if (row.kind==Choice::Option) {
                static constexpr PCWSTR icons[]={
                    L"\uE8F1",L"\uE8FD",L"\uE718",L"\uE962",L"\uE711",L"\uE8AB",
                    L"\uE8B7",L"\uE71B",L"\uE896",L"\uE74E",L"\uE81C",L"\uE7B3",
                    L"\uE765",L"\uE74A",L"\uE7C9",L"\uE8A7"
                };
                static_assert(ARRAYSIZE(icons)==optionCount+1);
                glyph=row.index==linkOption ? L"\uE71B" : row.index==workspaceNameOption ? L"\uE8D2" : icons[row.index];
        }
        label(dc,{px(3),y-px(14),px(37),y+px(14)},glyph,symbols,here?highlight:fg,DT_CENTER);
        LONG right=r.right-px(12);
        if (row.kind==Choice::Current && row.pinned) {
            label(dc,{right-px(22),y-px(14),right,y+px(14)},L"\uE718",symbols,second,DT_CENTER);
            right-=px(27);
        }
        if (here) badge=L"Current";
        if (row.kind==Choice::KeyRow) {
            SIZE extent{};
            auto old=SelectObject(dc,small);
            GetTextExtentPoint32W(dc,badge.c_str(),static_cast<int>(badge.size()),&extent);
            SelectObject(dc,old);
            auto w=(std::min)(extent.cx+px(18),right-px(125));
            RECT key{right-w,y-px(12),right,y+px(12)};
            box(dc,key,inverted?surface:field,listening?highlight:line,5);
            label(dc,key,badge,small,listening ? highlight : fg,DT_CENTER);
            right-=w+px(10);
        } else if (row.kind==Choice::Option && row.index!=optionCount) {
            bool on=row.index==linkOption ? workspacePane.active==linkWorkspace :
                    row.index==workspaceNameOption ? workspaceNameVisible : prefs.value[row.index];
            drawSwitch(dc,right,y,on,hot,surface,hot?fg:second,highlight,inverted ? selected : onAccent);
            label(dc,{right-px(86),y-px(12),right-px(49),y+px(12)},badge,small,second,DT_RIGHT);
            right-=px(94);
        } else if (!badge.empty()) {
            SIZE extent{};
            auto old=SelectObject(dc,small);
            GetTextExtentPoint32W(dc,badge.c_str(),static_cast<int>(badge.size()),&extent);
            SelectObject(dc,old);
            if (right-extent.cx>px(132)) {
                label(dc,{right-extent.cx-px(2),y-px(12),right,y+px(12)},badge,small,second,DT_RIGHT);
                right-=extent.cx+px(13);
            }
        }
        bool two = !detail.empty();
        label(dc,{px(40),y-px(two?19:12),right,y+px(two?1:12)},title,here?strong:body,fg);
        if (two)
            label(dc,{px(40),y,right,y+px(18)},detail,small,second,option ? DT_LEFT : DT_PATH_ELLIPSIS);
    }
    void paint() {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(window, &ps);
        FillRect(dc,&ps.rcPaint,bgBrush);
        paintMenu(dc);
        if (workspacePage) {
            EndPaint(window,&ps);
            return;
        }
        int x=rail+18, span=width-rail-36;
        int count=static_cast<int>(SendMessageW(list,LB_GETCOUNT,0,0));
        bool page=previewIndex>=0;
        PCWSTR title=keyPage ? L"Keyboard shortcuts" : settings ? (editingRules ? L"Folder exclusions" : L"Settings") :
                     page ? L"Recovery preview" :
                     filtered && section==OpenTabs ? L"Search results" : nav[section].title;
        bool clear=section==ClosedTabs && !page && nav[ClosedTabs].count;
        std::wstring status;
        if (filtered) status=std::to_wstring(count)+(count==1 ? L" result" : L" results");
        if (page && !settings) status=std::to_wstring(missingCount)+L" missing of "+std::to_wstring(count);
        int pad=clear ? 162 : !status.empty() && span>=354 ? 158 : 38;
        label(dc,area(x,0,span-pad,headerHeight),title,heading,ink);
        if (!clear && pad==158) label(dc,area(width-176,0,117,headerHeight),status,small,muted,DT_RIGHT);
        if (!page) {
            auto search=area(rail+12,inputY,width-rail-24,33);
            box(dc,search,field,line,5);
            if (GetFocus()==edit) {
                auto bar=area(rail+15,inputY+31,width-rail-30,2);
                SetDCBrushColor(dc,accent);
                FillRect(dc,&bar,static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
            }
            label(dc,area(rail+15,inputY,32,33),L"\uE721",symbols,muted,DT_CENTER);
        }
        if (editingRules) {
            label(dc,area(x,62,span,25),L"Open these folders and their subfolders in separate windows.",body,muted);
            label(dc,area(x,91,span,25),L"Separate full paths with |. Leave blank to remove all exclusions.",small,muted);
        }
        if (!count && !page) {
            static constexpr PCWSTR empty[] = {L"No open tabs",L"No pinned tabs",L"No recently closed tabs or windows",
                L"No tabs waiting to load",L"No recovery points yet"};
            static constexpr PCWSTR help[] = {L"Open a folder in Explorer.",L"Right-click an open tab and choose Pin tab.",
                L"Tabs and windows you close will appear here.",L"Other tabs appear here when you reopen Explorer.",
                L"Earlier sessions will appear after your tabs change."};
            int middle=(listY+height-52)/2;
            label(dc,area(x,middle-26,span,25),filtered?L"No matches":empty[section],strong,ink,DT_CENTER);
            label(dc,area(x,middle,span,24),filtered?L"Try a different name or path.":help[section],body,muted,DT_CENTER);
        }
        auto rule=area(rail,height-52,width-rail,1);
        SetDCBrushColor(dc,line);
        FillRect(dc,&rule,static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        if (keyPage && recording<0) {
            label(dc,area(x,height-52,span-99,52),L"Click a command to change its shortcut.",small,muted);
        }
        if (!settings) {
            std::wstring hint=L"Click a tab to switch. Right-click for more options.";
            if (page) hint=L"Existing tabs stay open.";
            else if (filtered) hint=L"Enter to select";
            else if (section==ClosedTabs) {
                auto key=shortcutHint(KReopen);
                hint=key.empty() ? L"Click to reopen a tab or window." : key+L"   Reopen latest";
            }
            else if (section==Recovery) hint=L"Click a session to preview its tabs.";
            else if (section==Deferred) hint=L"Click a folder to load it, or retry an unavailable drive.";
            else if (section==Pins) hint=L"Right-click a pinned tab to unpin it.";
            int space=span-(page?202:filtered?105:0);
            if (space>115) label(dc,area(x,height-52,space,52),hint,small,muted);
        }
        EndPaint(window,&ps);
    }

    void layout() {
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(MonitorFromWindow(positioned?window:owner,MONITOR_DEFAULTTONEAREST),&mi);
        RECT work=mi.rcWork,host{};
        GetWindowRect(owner,&host);
        int maxH=MulDiv(work.bottom-work.top,96,dpi)-58;
        width=std::clamp(MulDiv(work.right-work.left,96,dpi)-18,480,716);
        rail=std::clamp(width-364,192,211);
        compact=maxH<460 || rail<196;
        int first=headerHeight;
        int navHeight=std::clamp((maxH-122)/ItemCount,26,36);
        int actionHeight=navHeight;
        int sectionCount=Groups-(deferredVisible ? 0 : 1);
        actionY=first+sectionCount*navHeight+15;
        int menuHeight=actionY+(ItemCount-Groups)*actionHeight+54;
        inputY=headerHeight;
        listY=previewIndex>=0 ? headerHeight : inputY+41;
        int fullTop=inputY+41;
        int capacity=std::clamp((maxH-fullTop-60)/rowHeight,1,10);
        int matches=static_cast<int>(SendMessageW(list,LB_GETCOUNT,0,0));
        int count=std::clamp(panelRows,1,capacity);
        height=(std::max)(menuHeight,fullTop+count*rowHeight+61);
        position(work,host);
        if(github) place(github,true,77,height-41,74,30);
        int top=first;
        for (int i=0;i<ItemCount;++i) {
            if (i==Groups) top=actionY;
            if (!nav[i].button) continue;
            if ((i==Deferred && !deferredVisible) || (i>=Groups && nav[i].row<0)) {
                ShowWindow(nav[i].button,SW_HIDE);
                continue;
            }
            int next=top+(i<Groups ? navHeight : actionHeight);
            SetWindowPos(nav[i].button,nullptr,px(7),px(top),px(rail-15),px(next)-px(top),
                         SWP_NOZORDER|SWP_NOACTIVATE|SWP_SHOWWINDOW);
            InvalidateRect(nav[i].button,nullptr,FALSE);
            top=next;
        }
        if (workspacePage) {
            for (HWND child:{dismissButton,clearHistory,edit,list,rulesEdit,importPrefs,exportPrefs,
                             resetPrefs,resetKeys,clearKey,defaultKey,cancel,accept})
                if (child) ShowWindow(child,SW_HIDE);
            workspacePane.inset=rail;
            workspacePane.width=width-rail;
            workspacePane.height=height;
            workspacePane.dpi=dpi;
            if (workspacePane.window && IsWindowVisible(workspacePane.window)) workspacePane.layout();
            InvalidateRect(window,nullptr,TRUE);
            return;
        }
        place(dismissButton,true,width-42,7,34,32);
        place(clearHistory,section==ClosedTabs && previewIndex<0 && nav[ClosedTabs].count,
              width-166,8,117,30);
        place(edit,previewIndex<0,rail+47,inputY+7,width-rail-70,20);
        int visible=(std::max)(1,(px(height-58)-px(listY))/px(rowHeight));
        SetWindowPos(list,nullptr,px(rail+8),px(listY),px(width-rail-16),visible*px(rowHeight),
                     SWP_NOZORDER|SWP_NOACTIVATE|(matches>0 && !editingRules ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
        place(rulesEdit,editingRules,rail+16,130,width-rail-32,30);
        bool transfer=settings && !editingRules && !keyPage;
        int left=rail+14;
        place(importPrefs,transfer,left,height-42,80,32);
        place(exportPrefs,transfer,left+87,height-42,80,32);
        place(resetPrefs,transfer,width-94,height-42,80,32);
        bool capture=keyPage && recording>=0;
        place(resetKeys,keyPage && !capture,width-106,height-42,92,32);
        int part=(width-rail-49)/4;
        place(clearKey,capture,left,height-42,part,32);
        place(defaultKey,capture,left+part+7,height-42,part,32);
        place(cancel,capture || (previewIndex>=0 && !transfer && !keyPage),
              capture ? left+2*(part+7) : width-204,height-42,capture ? part : 84,32);
        place(accept,capture || (!keyPage && !transfer && (previewIndex>=0 || filtered)),
              capture ? left+3*(part+7) : width-112,height-42,capture ? part : 98,32);
        InvalidateRect(window,nullptr,TRUE);
    }
    bool settings=false,editingRules=false,optionsChanged=false;
    HWND rulesEdit{},importPrefs{},exportPrefs{},resetPrefs{};
    Preferences prefs;
    WorkspaceDialog transferPrefs;
    bool keyPage=false,keyReady=false;
    int recording=-1;
    UINT proposal=0;
    std::wstring keyError;
    HWND resetKeys{},clearKey{},defaultKey{};
    void showKeys(int index) {
        previousRows=std::move(rows);
        previewIndex=index;
        settings=keyPage=true;
        recording=-1;
        prefs.read();
        rows.clear();
        for (unsigned i=0;i<KeyCount;++i) {
            const auto& cmd=commands[i];
            rows.push_back({Choice::KeyRow,std::wstring(cmd.title)+L"  "+keyName(prefs.keys[i]),{},nullptr,i});
        }
        filter();
        SetFocus(list);
    }
    void refreshKey() {
        updateAction();
        InvalidateRect(list,nullptr,FALSE);
    }
    void beginKey(int i) {
        if (i<0 || i>=static_cast<int>(KeyCount)) return;
        if (i==recording) return endKey();
        recording=i;
        keyReady=false;
        proposal=prefs.keys[i];
        keyError.clear();
        SetWindowTextW(cancel,L"Cancel");
        layout();
        refreshKey();
        SetFocus(list);
    }
    void endKey() {
        recording=-1;
        keyReady=false;
        keyError.clear();
        SetWindowTextW(cancel,L"Back");
        layout();
        refreshKey();
        SetFocus(list);
    }
    void proposeKey(UINT code) {
        if (recording<0) return;
        proposal=code;
        keyReady=false;
        keyError.clear();
        if (!allowedKey(recording,code))
            keyError=L"Use Ctrl, Alt or a function key.";
        else if (int other=keyConflict(prefs.keys,recording,code);other>=0)
            keyError=std::wstring(L"Already used by ")+commands[other].title;
        else keyReady=true;
        refreshKey();
        SetFocus(list);
    }
    void storeKeys(const Bindings& keys) {
        // Merge only bindings so a panel left open cannot undo a new preference.
        Preferences updated;
        updated.read();
        updated.keys=keys;
        if (!updated.save()) {
            MessageBoxW(window,L"Could not save keyboard shortcuts.",L"Keyboard shortcuts",MB_ICONWARNING);
            return;
        }
        prefs=std::move(updated);
        loadTabSetting();
        int pos=selection();
        auto top=SendMessageW(list,LB_GETTOPINDEX,0,0);
        for (unsigned i=0;i<KeyCount;++i)
            rows[i].caption=std::wstring(commands[i].title)+L"  "+keyName(prefs.keys[i]);
        endKey();
        filter();
        SendMessageW(list,LB_SETCURSEL,pos,0);
        SendMessageW(list,LB_SETTOPINDEX,top,0);
        refreshKey();
    }
    void commitKey() {
        if (recording<0 || !keyReady) return;
        if (proposal && proposal!=prefs.keys[recording] && commands[recording].scope==ExplorerKeys) {
            // Test only while the editor has focus. Explorer releases its
            // registrations when the panel opens. Never take a global binding.
            constexpr int probe=0x412;
            if (!RegisterHotKey(nullptr,probe,(proposal>>8)|MOD_NOREPEAT,proposal&255)) {
                keyReady=false;
                keyError=L"Shortcut unavailable. Try another.";
                return refreshKey();
            }
            UnregisterHotKey(nullptr,probe);
        }
        auto keys=prefs.keys;
        keys[recording]=proposal;
        storeKeys(keys);
    }
    bool captureKey(const MSG& msg) {
        auto key=msg.wParam;
        auto code=pressedChord(key);
        if (code==chord(MOD_ALT,VK_F4)) return false;
        if (key==VK_CONTROL || key==VK_MENU || key==VK_SHIFT || key==VK_LWIN || key==VK_RWIN ||
            (msg.lParam&(1LL<<30))) return true;
        if (code==VK_ESCAPE) endKey();
        else if (code==VK_RETURN || code==VK_SPACE) {
            if (msg.hwnd!=list && msg.hwnd!=window) SendMessageW(msg.hwnd,BM_CLICK,0,0);
            else if (keyReady) commitKey();
        } else if (code==VK_BACK || (code==VK_DELETE && recording!=KRemove)) proposeKey(0);
        else if (code==VK_TAB || code==chord(MOD_SHIFT,VK_TAB)) {
            auto ctl=GetNextDlgTabItem(window,GetFocus(),code!=VK_TAB);
            if (ctl) SetFocus(ctl);
        } else proposeKey(code);
        return true;
    }
    // This setting belongs to one workspace, not to the account preferences.
    static constexpr unsigned workspaceNameOption=optionCount+1;
    static constexpr unsigned linkOption=optionCount+2;
    bool workspaceNameVisible=false;
    size_t nameRevision=0;
    bool workspaceNameSetting(bool change) {
        if(!useWorkspaces || workspacePane.file.empty()) return false;
        unsigned startup{};
        auto spaces=readSpaces(workspacePane.file,startup);
        for(auto& space:spaces) if(space.id==workspacePane.active) {
            if(change) {
                space.theme^=compactBit;
                if(!writeSpaces(workspacePane.file,spaces,startup)) return false;
            }
            nameRevision=catalogRevision;
            workspaceNameVisible=!(space.theme&compactBit);
            return true;
        }
        return false;
    }
    void showOptions(int index,int select=0) {
        if (!settings) {
            previousRows=std::move(rows);
            previewIndex=index;
            settings=true;
        }
        prefs.read();
        editingRules=false;
        hotSetting=-1;
        SetWindowTextW(cancel,L"Back");
        rows.clear();
        for (unsigned k=0;k<optionCount;++k)
            rows.push_back({Choice::Option,options[k].title,options[k].hint,{},k});
        rows.push_back({Choice::Option,L"Folder exclusions",L"Always open selected folders in separate windows.",{},optionCount});
        if(workspaceNameSetting(false)){
            rows.insert(rows.begin()+1,Choice{Choice::Option,L"Show workspace name",
                L"Display the name beside the icon in this window.",{},workspaceNameOption});
            rows.insert(rows.begin()+2,Choice{Choice::Option,L"Default workspace for links",
                L"Open folder links here while this workspace is open.",{},linkOption});
            if(select>0) select+=2;
        }
        filter();
        SendMessageW(list,LB_SETCURSEL,select,0);
        updateAction();
        SetFocus(list);
    }
    void savePrefs(int select,bool toggle=false) {
        if (!prefs.save()) {
            MessageBoxW(window,L"Could not save your settings.",L"Settings",MB_ICONWARNING);
        } else {
            loadTabSetting();
            optionsChanged=true;
            if (toggle) {
                RECT row{};
                if (SendMessageW(list,LB_GETITEMRECT,select,reinterpret_cast<LPARAM>(&row))!=LB_ERR)
                    InvalidateRect(list,&row,FALSE);
                return;
            }
        }
        showOptions(previewIndex,select>0 && select<int(rows.size()) ? int(rows[select].index) : 0);
    }
    void changeOption(int i) {
        if (transferPrefs.thread) return;
        if (editingRules) {
            std::vector<wchar_t> str(maxParsingName+1);
            GetWindowTextW(rulesEdit,str.data(),static_cast<int>(str.size()));
            prefs.rules=trimTitle(str.data());
            return savePrefs(i);
        }
        if (rows[i].index==linkOption) {
            if(workspacePane.active==separateSpace){
                MessageBoxW(window,L"Open a saved workspace to make it the default for folder links.",L"Settings",MB_OK);
                return;
            }
            if(!setLinkWorkspace(workspacePane.file,workspacePane.active==linkWorkspace ? UINT_MAX : workspacePane.active))
                MessageBoxW(window,L"Could not save the link destination.",L"Settings",MB_ICONWARNING);
            InvalidateRect(list,nullptr,FALSE);
            return;
        }
        if (rows[i].index==workspaceNameOption) {
            if(!workspaceNameSetting(true))
                MessageBoxW(window,L"Could not save this workspace.",L"Settings",MB_ICONWARNING);
            InvalidateRect(list,nullptr,FALSE);
            return;
        }
        if (rows[i].index==optionCount) {
            editingRules=true;
            SetWindowTextW(cancel,L"Cancel");
            SetWindowTextW(rulesEdit,prefs.rules.c_str());
            layout();
            updateAction();
            SetFocus(rulesEdit);
            return;
        }
        auto k=rows[i].index;
        if (k>=optionCount) return;
        if (!wcscmp(options[k].key,L"openFoldersInTabs") && !accountAllowed(L"tabsAccountSid")) {
            MessageBoxW(window,L"Window grouping is restricted in Windhawk.",L"Settings",MB_ICONINFORMATION);
            return;
        }
        prefs.value[k]=!prefs.value[k];
        savePrefs(i,true);
    }
    void finishPreferences() {
        if (!transferPrefs.thread || WaitForSingleObject(transferPrefs.thread.get(),0)!=WAIT_OBJECT_0) return;
        transferPrefs.thread.reset();
        if (transferPrefs.cancelled || !settings || keyPage || !IsWindowVisible(window)) return;
        if (!transferPrefs.error.empty()) {
            MessageBoxW(window,transferPrefs.error.c_str(),L"Settings",MB_ICONWARNING);
        } else if (!transferPrefs.writing && MessageBoxW(window,
                L"Import settings, keyboard shortcuts and folder exclusions? Your tabs and workspaces will stay unchanged.",
                L"Import settings",MB_YESNO|MB_DEFBUTTON2)==IDYES) {
            prefs=transferPrefs.prefs;
            savePrefs(0);
        }
    }
    void preview(int index) {
        auto copy = rows[index].snapshot;
        if (!copy || copy->slot >= copy->folders.size()) return;
        Locations live;
        for (const auto& row : rows)
            if (row.kind == Choice::Current) live.push_back(row.folder);
        auto missing = recoveryGaps(copy->folders, live);
        previousRows = std::move(rows);
        previewIndex = index;
        missingCount = 0;
        rows.clear();
        for (size_t i = 0; i < copy->folders.size(); ++i) {
            Choice row{Choice::PreviewTab, displayFolder(copy->folders[i]), copy->folders[i], {},
                       static_cast<unsigned>(i+1)};
            row.missing = missing[i];
            row.wasActive = i == copy->slot;
            if (row.missing) ++missingCount;
            rows.push_back(std::move(row));
        }
        SetWindowTextW(cancel, L"Back");
        filter();
        SendMessageW(list, LB_SETCURSEL, copy->slot, 0);
        SetFocus(list);
    }

    void back() {
        if (previewIndex < 0) return dismiss();
        if (editingRules) return showOptions(previewIndex,optionCount);
        int old = previewIndex;
        settings=keyPage=false;
        recording=-1;
        previewIndex = -1;
        rows = std::move(previousRows);
        SetWindowTextW(cancel, L"Back");
        filter();
        int count = static_cast<int>(SendMessageW(list, LB_GETCOUNT, 0, 0));
        for (int pos = 0; pos < count; ++pos) {
            if (SendMessageW(list, LB_GETITEMDATA, pos, 0) == old) {
                SendMessageW(list, LB_SETCURSEL, pos, 0);
                break;
            }
        }
        updateAction();
        SetFocus(edit);
    }
    void apply() {
        auto i = selection();
        if (i < 0) return;
        if (keyPage) return beginKey(i);
        if (settings) return changeOption(i);
        if (rows[i].kind==Choice::KeyPage) return showKeys(i);
        if (rows[i].kind==Choice::Settings) return showOptions(i);
        if (previewIndex >= 0) {
            if (!missingCount) return;
            auto selected=previewIndex;
            back();
            return queueRow(selected,SwitchTo);
        }
        if (rows[i].kind == Choice::Recover) return preview(i);
        if (rows[i].kind==Choice::OpenSpaces) return navigate(Groups);
        queueRow(i,SwitchTo);
    }
    void command(HWND child, WORD change) {
        if (child==dismissButton && change==BN_CLICKED) return dismiss();
        if (github && child==github && change==BN_CLICKED) {
            ShellExecuteW(window,L"open",repository,nullptr,nullptr,SW_SHOWNORMAL);
            return;
        }
        if (keyPage && change==BN_CLICKED) {
            if (child==resetKeys && recording<0) {
                if (MessageBoxW(window,L"Restore all keyboard shortcuts to their defaults?",L"Keyboard shortcuts",
                                MB_YESNO|MB_DEFBUTTON2|MB_ICONQUESTION)==IDYES) storeKeys(defaultKeys());
                return;
            }
            if (recording>=0) {
                if (child==cancel) return endKey();
                if (child==accept) return commitKey();
                if (child==clearKey) return proposeKey(0);
                if (child==defaultKey) return proposeKey(commands[recording].initial);
            }
        }
        if (settings && !keyPage && change==BN_CLICKED) {
            if ((child==importPrefs || child==exportPrefs) && !transferPrefs.thread) {
                transferPrefs.prefs=prefs;
                transferPrefs.settings=true;
                if (!transferPrefs.start(window,child==exportPrefs,{})) MessageBeep(MB_ICONWARNING);
                return;
            }
            if (child==resetPrefs && !transferPrefs.thread && MessageBoxW(window,L"Reset settings and keyboard shortcuts for this account?",
                    L"Reset settings",MB_YESNO|MB_DEFBUTTON2)==IDYES) {
                prefs.read(true);
                return savePrefs(0);
            }
        }
        if (child==clearHistory && change==BN_CLICKED) return clearRecent();
        if (change==BN_CLICKED && buttonIndex(child)>=0) {
            if (editingRules) showOptions(previewIndex,optionCount);
            navigate(buttonIndex(child));
            return;
        }
        if (child == edit) {
            if (change == EN_CHANGE) filter();
            else if (change == EN_SETFOCUS || change == EN_KILLFOCUS)
                InvalidateRect(window, nullptr, FALSE);
        } else if (child == list) {
            if (change == LBN_SELCHANGE) updateAction();
            if (change==LBN_DBLCLK && previewIndex<0) {
                int i=selection();
                if (i>=0 && (rows[i].kind==Choice::Shortcut || rows[i].kind==Choice::NewWindow ||
                    rows[i].kind==Choice::PinCurrent)) apply();
            }
            if (change == LBN_SETFOCUS || change == LBN_KILLFOCUS)
                InvalidateRect(list, nullptr, TRUE);
        } else if (change == BN_CLICKED) {
            if (child == accept) apply();
            else if (child == cancel) back();
        }
    }
    bool key(const MSG& msg) {
        if (!window || (msg.message!=WM_KEYDOWN && msg.message!=WM_SYSKEYDOWN) || !IsWindowVisible(window) ||
            (msg.hwnd != window && !IsChild(window, msg.hwnd))) return false;
        if (msg.hwnd==github && msg.wParam==VK_RETURN) {
            if(!(msg.lParam&(1LL<<30))) SendMessageW(github,BM_CLICK,0,0);
            return true;
        }
        if (workspacePage) {
            if (msg.wParam==VK_ESCAPE && workspacePane.mode==SpacePanel::Browse) {
                navigate(OpenTabs);
                return true;
            }
            if (msg.hwnd==workspacePane.window || IsChild(workspacePane.window,msg.hwnd))
                return workspacePane.key(msg);
            if (msg.wParam==VK_ESCAPE && workspacePane.choosing) return workspacePane.key(msg);
            if (msg.wParam==VK_ESCAPE) {
                workspacePane.page(SpacePanel::Browse,workspacePane.editing);
                return true;
            }
            if (msg.wParam!=VK_TAB && msg.wParam!=VK_RETURN) return false;
        }
        if (keyPage && recording>=0) return captureKey(msg);
        auto code=pressedChord(msg.wParam);
        auto keys=bindings();
        if (previewIndex<0 && code && (code==keys[KContext] || msg.wParam==VK_APPS)) {
            popup({-1,-1});
            return true;
        }
        if (previewIndex<0 && code && (code==keys[KSearch] || (msg.hwnd==edit && code==chord(MOD_CONTROL,'A')))) {
            SetFocus(edit);
            SendMessageW(edit,EM_SETSEL,0,-1);
            return true;
        }
        if (msg.message==WM_SYSKEYDOWN) return false;
        // The native list box otherwise synthesizes its own Shift+F10 menu
        // even after that shortcut has been changed or cleared.
        if (msg.hwnd==list && code==chord(MOD_SHIFT,VK_F10)) return true;
        if (msg.wParam==VK_RETURN && (msg.hwnd==dismissButton || msg.hwnd==resetKeys || msg.hwnd==clearHistory || msg.hwnd==resetPrefs ||
            msg.hwnd==importPrefs || msg.hwnd==exportPrefs)) {
            SendMessageW(msg.hwnd,BM_CLICK,0,0);
            return true;
        }
        auto id=buttonIndex(msg.hwnd);
        if (id>=0 && msg.wParam==VK_RETURN) {
            navigate(id);
        } else if (msg.wParam == VK_ESCAPE || (msg.wParam == VK_RETURN && msg.hwnd == cancel)) {
            back();
        } else if (msg.wParam == VK_RETURN || (settings && msg.hwnd==list && msg.wParam==VK_SPACE)) {
            apply();
        } else if (msg.wParam == VK_UP || msg.wParam == VK_DOWN || msg.wParam == VK_PRIOR ||
                   msg.wParam == VK_NEXT) {
            SendMessageW(list, WM_KEYDOWN, msg.wParam, msg.lParam);
        } else if (msg.wParam == VK_TAB) {
            auto ctl = GetNextDlgTabItem(window, GetFocus(), GetKeyState(VK_SHIFT) < 0);
            if (ctl) SetFocus(ctl);
        } else return false;
        return true;
    }
    void open(HWND host, std::vector<Choice> choices, HWND active, size_t count) {
        if (!window) {
            floating=true;
            rowHeight = 46;
            if (!createControls<TabPicker>(className, 511)) return;
            createMenu();
            rulesEdit=make(L"EDIT",L"",ES_AUTOHSCROLL|WS_BORDER,131);
            SendMessageW(rulesEdit,EM_SETLIMITTEXT,maxParsingName-6,0);
            importPrefs=make(L"BUTTON",L"Import",BS_OWNERDRAW,132);
            exportPrefs=make(L"BUTTON",L"Export",BS_OWNERDRAW,133);
            resetPrefs=make(L"BUTTON",L"Reset",BS_OWNERDRAW,134);
            clearHistory=make(L"BUTTON",L"Clear history",BS_OWNERDRAW,130);
            resetKeys=make(L"BUTTON",L"Reset all",BS_OWNERDRAW,137);
            clearKey=make(L"BUTTON",L"Clear",BS_OWNERDRAW,138);
            defaultKey=make(L"BUTTON",L"Default",BS_OWNERDRAW,139);
            SetWindowSubclass(list,listProc,1,reinterpret_cast<DWORD_PTR>(this));
            cancel = make(L"BUTTON", L"Back", BS_OWNERDRAW, 106);
            accept = make(L"BUTTON", L"Open", BS_OWNERDRAW, 107);
        }
        if (!edit || !list || !cancel || !accept) return;
        if (IsWindowVisible(window) && owner==host && settings) {
            // Update the underlying manager without rebuilding the visible
            // settings list or losing its keyboard focus and scroll position.
            bool hadGroups=nav[Groups].row>=0;
            bool hadDeferred=deferredVisible;
            current=active;
            openCount=static_cast<int>(count);
            previousRows=std::move(choices);
            rows.swap(previousRows);
            int size=panelRows;
            indexMenu();
            panelRows=size;
            rows.swap(previousRows);
            previewIndex=nav[keyPage ? Keyboard : SettingsPage].row;
            if (hadGroups!=(nav[Groups].row>=0) || hadDeferred!=deferredVisible) layout();
            return;
        }
        if (IsWindowVisible(window) && owner==host && previewIndex<0) {
            current=active;
            openCount=static_cast<int>(count);
            rows=std::move(choices);
            int originalHeight=panelRows;
            auto top=SendMessageW(list,LB_GETTOPINDEX,0,0);
            indexMenu();
            panelRows=originalHeight;
            if (workspacePage) {
                if (nav[Groups].row>=0) return layout();
                hideWorkspaces();
                section=OpenTabs;
            }
            filter();
            auto selected=SendMessageW(list,LB_GETCURSEL,0,0);
            RECT bounds{};
            GetClientRect(list,&bounds);
            if (top>0 && selected>=top && selected<top+bounds.bottom/px(rowHeight))
                SendMessageW(list,LB_SETTOPINDEX,top,0);
            return;
        }
        hideWorkspaces();
        owner = host;
        chosen = previewIndex = -1;
        settings=editingRules=keyPage=false;
        recording=-1;
        previousRows.clear();
        SetWindowTextW(cancel, L"Back");
        section=OpenTabs;
        hover=-1;
        current = active;
        openCount = static_cast<int>(count);
        rows = std::move(choices);
        changing = true;
        style(GetDpiForWindow(positioned?window:host));
        SetWindowTextW(edit, L"");
        indexMenu();
        InvalidateRect(edit, nullptr, TRUE);
        filter();
        changing = false;
        if (hasClass(host,L"CabinetWClass"))
            SetWindowPos(window,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
        ShowWindow(window, SW_SHOW);
        SetForegroundWindow(window);
        SetFocus(edit);
    }
};

static bool addMissing(IShellWindows* windows, HWND frame, std::vector<Tab>& tabs,
                       const Locations& folders, size_t selected, bool reopenOne=false) {
    if (tabs.empty() || selected >= folders.size() || (reopenOne && folders.size()!=1)) return false;
    Locations existing;
    std::vector<HWND> known;
    const auto original = activeTab(frame);
    for (const auto& tab : tabs) {
        existing.push_back(tab.path);
        known.push_back(tab.handle);
    }
    // A single closed or deferred tab is an occurrence in its own right.
    // Links, pins and recovery groups still reuse existing matches.
    const auto countBefore=tabs.size();
    for (const auto& path : (reopenOne ? folders : missingFolders(folders, existing))) {
        if (stopped(0) || !usableFrame(frame) || activeTab(frame) != original ||
            tabs.size() >= maxTabs) return false;
        auto origin = std::find_if(tabs.begin(), tabs.end(),
            [&](const Tab& t) { return t.handle == original; });
        auto id = resolveFolder(path, true);
        if (!id || origin == tabs.end()) return false;
        HWND child = openBackgroundTab(frame, *origin, id.get(), known);
        if (!child || !registerTab(windows, frame, child, tabs)) return false;
        if (!equalPath(tabs.back().path, path) &&
            (!isLandingPage(tabs.back().path) ||
             !finishLoad(tabs, {tabs.size()-1, tabs.back().path, path, {}, GetTickCount64()}, false)))
            return false;
        known.push_back(child);
    }
    if (activeTab(frame) != original) return false;
    if (reopenOne) return tabs.size()==countBefore+1 &&
        activateTab(frame,tabs.back().handle,countBefore,tabs.size());
    size_t occurrence = 0;
    for (size_t i = 0; i < selected; ++i)
        if (equalPath(folders[i], folders[selected])) ++occurrence;
    auto found = std::find_if(tabs.begin(), tabs.end(), [&](const Tab& t) {
        if (!equalPath(t.path, folders[selected])) return false;
        if (occurrence) { --occurrence; return false; }
        return true;
    });
    return found != tabs.end() && activateTab(frame, found->handle, found - tabs.begin(), tabs.size());
}

// UI Automation is used only for a foreground tab hit test and the folder
// list's scroll percentage. Never inspect other applications' content.
static ComPtr<IUIAutomation> automationClient() {
    ComPtr<IUIAutomation> client;
    CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                     IID_PPV_ARGS(&client));
    return client;
}

// Invoke only the CloseButton belonging to the selected Explorer tab.
// Shell automation Quit() and frame close messages can target the wrong
// tab or dismiss the whole window on different Explorer builds.
static bool closeSelectedTab(HWND frame, HWND tab, size_t count,
                             const std::function<bool()>& splitCheck={}) {
    auto safeFocus=[&] {return splitCheck ? splitCheck() : GetForegroundWindow()==frame;};
    if (number(tab,pinMarked)) return false;
    if (count < 2 || tabCount(frame) != count || activeTab(frame) != tab ||
        !safeFocus()) return false;
    auto client = automationClient();
    ComPtr<IUIAutomationElement> root;
    ComPtr<IUIAutomationCondition> isTab, isClose;
    ComPtr<IUIAutomationElementArray> elements;
    VARIANT value{};
    value.vt = VT_I4;
    value.lVal = UIA_TabItemControlTypeId;
    if (!client || FAILED(client->ElementFromHandle(frame, &root)) || !root ||
        FAILED(client->CreatePropertyCondition(UIA_ControlTypePropertyId, value, &isTab)) ||
        FAILED(root->FindAll(TreeScope_Descendants, isTab.Get(), &elements)) || !elements) return false;
    wil::unique_bstr id(SysAllocString(L"CloseButton"));
    value.vt = VT_BSTR;
    value.bstrVal = id.get();
    if (!id || FAILED(client->CreatePropertyCondition(UIA_AutomationIdPropertyId, value, &isClose)))
        return false;
    int length = 0;
    if (FAILED(elements->get_Length(&length))) return false;
    for (int i = 0; i < length; ++i) {
        ComPtr<IUIAutomationElement> item, button;
        ComPtr<IUIAutomationSelectionItemPattern> selection;
        ComPtr<IUIAutomationInvokePattern> invoke;
        wil::unique_bstr type;
        BOOL selected = FALSE;
        if (FAILED(elements->GetElement(i, &item)) || !item ||
            FAILED(item->get_CurrentClassName(&type)) || !type ||
            wcscmp(type.get(), L"ListViewItem") ||
            FAILED(item->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_PPV_ARGS(&selection))) ||
            !selection || FAILED(selection->get_CurrentIsSelected(&selected)) || !selected ||
            FAILED(item->FindFirst(TreeScope_Descendants, isClose.Get(), &button)) || !button ||
            FAILED(button->GetCurrentPatternAs(UIA_InvokePatternId, IID_PPV_ARGS(&invoke))) || !invoke)
            continue;
        if (stopped(0) || !safeFocus() || number(tab,pinMarked) || !usableFrame(frame) ||
            tabCount(frame) != count || activeTab(frame) != tab ||
            FAILED(selection->get_CurrentIsSelected(&selected)) || !selected) return false;
        return SUCCEEDED(invoke->Invoke());
    }
    return false;
}

static void tabGesture(UINT action, POINT pt, HWND frame, const Session& session,IShellWindows* windows) {
    if (!frame || frame != session.lastFrame || session.restoreOnOpen ||
        !usableFrame(frame) || GetAncestor(WindowFromPoint(pt), GA_ROOT) != frame ||
        tabCount(frame) != session.strip.size() || (action!=ParentFolder && session.strip.size()<2)) return;
    auto client = automationClient();
    ComPtr<IUIAutomationElement> item;
    ComPtr<IUIAutomationTreeWalker> walker;
    if (!client || FAILED(client->ElementFromPoint(pt, &item)) ||
        FAILED(client->get_ControlViewWalker(&walker)) || !walker) return;
    const auto active = activeTab(frame);
    if(action==ParentFolder) {
        if(!doubleClickUp || !active || GetForegroundWindow()!=frame || !item) return;
        // A hit on a file, column, tree, button or scrollbar must never navigate.
        CONTROLTYPEID type{};
        wil::unique_bstr className;
        if(FAILED(item->get_CurrentControlType(&type)) ||
           (type!=UIA_ListControlTypeId && type!=UIA_DataGridControlTypeId) ||
           FAILED(item->get_CurrentClassName(&className)) || !className ||
           (wcscmp(className.get(),L"UIItemsView") && wcscmp(className.get(),L"SysListView32"))) return;
        auto hit=WindowFromPoint(pt);
        if(!IsChild(active,hit) || activeTab(frame)!=active || GetForegroundWindow()!=frame) return;
        if(!windows) return;
        auto view=findView(windows,frame,active,-1);
        if(view.handle==active && isFolderPath(view.path) && active==activeTab(frame) &&
           GetForegroundWindow()==frame)
            view.browser->BrowseObject(nullptr,SBSP_PARENT|SBSP_SAMEBROWSER);
        return;
    }
    for (int depth = 0; item && depth < 5; ++depth) {
        CONTROLTYPEID type{};
        if (FAILED(item->get_CurrentControlType(&type)) || type == UIA_ButtonControlTypeId) return;
        if (type == UIA_TabItemControlTypeId) {
            RECT rect{}, bounds{};
            DWORD process = 0;
            int pid = 0;
            GetWindowThreadProcessId(frame, &process);
            if (FAILED(item->get_CurrentProcessId(&pid)) || static_cast<DWORD>(pid) != process ||
                FAILED(item->get_CurrentBoundingRectangle(&rect)) || !PtInRect(&rect, pt) ||
                !GetWindowRect(frame, &bounds) || rect.top > bounds.top + MulDiv(48, GetDpiForWindow(frame), 96) ||
                GetForegroundWindow() != frame || activeTab(frame) != active) return;
            if (action == DoubleClose && doubleClickClose) {
                ComPtr<IUIAutomationSelectionItemPattern> selection;
                BOOL selected = FALSE;
                if (FAILED(item->GetCurrentPatternAs(UIA_SelectionItemPatternId,
                    IID_PPV_ARGS(&selection))) || !selection ||
                    FAILED(selection->get_CurrentIsSelected(&selected)) || !selected ||
                    pt.x >= rect.right - MulDiv(34, GetDpiForWindow(frame), 96)) return;
                closeSelectedTab(frame, active, session.strip.size());
            } else if (wheelSwitch && (action == WheelNext || action == WheelBack)) {
                auto pos = std::find(session.strip.begin(), session.strip.end(), active);
                if (pos == session.strip.end()) return;
                size_t count = session.strip.size();
                size_t next = (pos-session.strip.begin() + (action == WheelNext ? 1 : count-1)) % count;
                selectTabByIndex(frame, next);
            }
            return;
        }
        ComPtr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(item.Get(), &parent))) break;
        item = std::move(parent);
    }
}

static ComPtr<IUIAutomationScrollPattern> scrollPattern(IUIAutomation* client, const Tab& tab) {
    ComPtr<IShellView> view;
    HWND pane{};
    ComPtr<IUIAutomationElement> element;
    ComPtr<IUIAutomationScrollPattern> scroll;
    if (!client || FAILED(tab.browser->QueryActiveShellView(&view)) || !view ||
        FAILED(view->GetWindow(&pane)) || !IsChild(tab.handle, pane) || !IsWindowVisible(pane) ||
        FAILED(client->ElementFromHandle(pane, &element)) || !element) return {};
    element->GetCurrentPatternAs(UIA_ScrollPatternId, IID_PPV_ARGS(&scroll));
    if (scroll) return scroll;

    // On Windows 11 the shell view can be a DUIListView pane. Its immediate
    // UIItemsView child owns the scroll pattern. Never enumerate file rows.
    ComPtr<IUIAutomationTreeWalker> walker;
    ComPtr<IUIAutomationElement> child;
    if (FAILED(client->get_RawViewWalker(&walker)) || !walker ||
        FAILED(walker->GetFirstChildElement(element.Get(), &child))) return {};
    for (unsigned i = 0; child && i < 4; ++i) {
        CONTROLTYPEID type{};
        if (SUCCEEDED(child->get_CurrentControlType(&type)) && type == UIA_ListControlTypeId &&
            SUCCEEDED(child->GetCurrentPatternAs(UIA_ScrollPatternId, IID_PPV_ARGS(&scroll))) &&
            scroll) break;
        ComPtr<IUIAutomationElement> next;
        if (FAILED(walker->GetNextSiblingElement(child.Get(), &next))) break;
        child = std::move(next);
    }
    return scroll;
}

struct ViewMemory {
    struct Position {
        std::wstring path, selection;
        double scroll = -1;
    };
    std::vector<Position> entries;
    ComPtr<IUIAutomation> client;
    std::vector<HWND> seen;
    HWND frame{}, last{};
    ULONGLONG next = 0;

    void observe(IShellWindows* windows, const Session& session) {
        if (!rememberView) {
            entries.clear(); seen.clear(); client.Reset(); last = nullptr;
            return;
        }
        if (frame != session.lastFrame) {
            frame = session.lastFrame;
            seen.clear(); last = nullptr;
        }
        if (!frame || !windows || session.restoreOnOpen || session.multiple ||
            session.shrinkAt || IsIconic(frame) || !usableFrame(frame) ||
            session.activeIndex >= session.snapshot.size()) return;
        HWND active = activeTab(frame);
        if (last == active && GetForegroundWindow() != frame) return;
        if (!active || session.activeIndex >= session.strip.size() ||
            active != session.strip[session.activeIndex]) return;
        const auto& path = session.snapshot[session.activeIndex];
        if (!isFolderPath(path) || path[1] != L':') return;
        auto now = GetTickCount64();
        if (last == active && now < next) return;
        next = now + 700;
        last = active;
        auto tab = findView(windows, frame, active, session.activeIndex);
        if (!tab.handle || !equalPath(tab.path, path) || activeTab(frame) != active) return;
        auto view = folderView(tab);
        ComPtr<FolderItems> selected;
        long count = 0;
        if (!view || FAILED(view->SelectedItems(&selected)) || !selected ||
            FAILED(selected->get_Count(&count))) return;
        if (!client) client = automationClient();
        auto scroll = scrollPattern(client.Get(), tab);
        double percent = -1;
        if (scroll) scroll->get_CurrentVerticalScrollPercent(&percent);
        auto it = std::find_if(entries.begin(), entries.end(),
            [&](const auto& p) { return equalPath(p.path, path); });
        bool first = std::find(seen.begin(), seen.end(), active) == seen.end();
        if (first) seen.push_back(active);
        if (first && it != entries.end() && count == 0 && percent <= 0 &&
            activeTab(frame) == active && equalPath(location(tab.browser.Get()), path)) {
            if (!it->selection.empty()) {
                ComPtr<Folder> folder;
                ComPtr<FolderItem> item;
                wil::unique_bstr name(SysAllocString(it->selection.c_str()));
                if (SUCCEEDED(view->get_Folder(&folder)) && folder && name &&
                    SUCCEEDED(folder->ParseName(name.get(), &item)) && item &&
                    activeTab(frame) == active) {
                    VARIANT entry{};
                    entry.vt = VT_DISPATCH;
                    entry.pdispVal = item.Get();
                    view->SelectItem(&entry, SVSI_SELECT | SVSI_FOCUSED | SVSI_ENSUREVISIBLE);
                }
            }
            if (scroll && it->scroll > 0 && it->scroll <= 100 && activeTab(frame) == active)
                scroll->SetScrollPercent(-1, it->scroll);
            return;
        }
        Position p{path, {}, percent};
        if (count == 1) {
            ComPtr<FolderItem> item;
            VARIANT index{};
            index.vt = VT_I4;
            wil::unique_bstr file;
            if (SUCCEEDED(selected->Item(index, &item)) && item &&
                SUCCEEDED(item->get_Path(&file)) && file) {
                std::wstring full = file.get();
                auto pos = full.find_last_of(L'\\');
                if (pos != std::wstring::npos && equalPath(full.substr(0, pos < 3 ? 3 : pos), path))
                    p.selection = full.substr(pos+1);
            }
        }
        if (it != entries.end()) *it = std::move(p);
        else {
            if (entries.size() == 64) entries.erase(entries.begin());
            entries.push_back(std::move(p));
        }
    }
};

static bool sameStrip(HWND host, const std::vector<Tab>& tabs) {
    if (!usableFrame(host) || tabCount(host) != tabs.size()) return false;
    for (const auto& tab : tabs)
        if (!hasTabSlot(host, tab.handle) || !equalPath(location(tab.browser.Get()), tab.path))
            return false;
    return true;
}

// Keep the same selected occurrence even if several tabs have the same path.
static void pinsFirst(Locations& paths, const Locations& pins, DWORD& selected) {
    size_t first=0;
    for (const auto& pin:pins) {
        auto pos=std::find_if(paths.begin()+first,paths.end(),
                             [&](const auto& path){return equalPath(path,pin);});
        if (pos==paths.end()) continue;
        size_t from=pos-paths.begin();
        if (selected==from) selected=static_cast<DWORD>(first);
        else if (selected>=first && selected<from) ++selected;
        std::rotate(paths.begin()+first,pos,pos+1);
        ++first;
    }
}

static bool switchWorkspace(const Choice& choice, Session& session, TabJournal&,
                            IShellWindows* windows, HWND frame, std::vector<Tab>& tabs,
                            const Locations& paths, DWORD selected) {
    const auto& file = session.filePath;
    if (file.empty() || selected>=tabs.size() || !sameStrip(frame,tabs) ||
        GetForegroundWindow()!=frame || session.shrinkAt || session.restoreOnOpen) return false;
    unsigned startup = 0;
    auto catalog = readSpaces(file,startup);
    if (catalog.empty()) return false;
    unsigned next=choice.index;
    if (std::none_of(catalog.begin(),catalog.end(),[&](const auto& item) {
        return item.id==next && item.title==choice.caption;
    })) return false;
    if (auto target=spaceWindow(next)) {
        if (!showHost(target)) return false;
        SetForegroundWindow(target);
        return true;
    }
    if (!session.saveLive(paths,selected)) return false;
    auto targetFile=workspaceFile(file,next);
    DWORD slot{};
    auto wanted=loadSession(targetFile.c_str(),slot);
    if (wanted.empty() || slot>=wanted.size()) return false;
    for (auto& pin:missingFolders(session.pins,wanted)) wanted.push_back(pin);
    if (wanted.size()>maxTabs) return false;
    pinsFirst(wanted,session.pins,slot);
    // An unavailable active folder must not block access to the other
    // tabs. Attach only to the verified launch location, then let the
    // normal session restore defer any unavailable folders.
    std::wstring launch=wanted[slot];
    FolderId id;
    if (unavailableFolders({launch},paths).empty()) id=resolveFolder(launch,true);
    if (!id && tabShortcuts) {
        launch=L"::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}";
        id=resolveFolder(launch,true);
    }
    if (!id) return false;
    // Only attach to a newly created window with the requested first folder.
    // Never close, rearrange or navigate any tab in the originating window.
    std::vector<HWND> before;
    for (HWND h=nullptr;(h=FindWindowExW(nullptr,h,L"CabinetWClass",nullptr));) before.push_back(h);
    if (activeTab(frame)!=tabs[selected].handle || GetForegroundWindow()!=frame ||
        FAILED(tabs[selected].browser->BrowseObject(id.get(),SBSP_ABSOLUTE|SBSP_NEWBROWSER))) return false;
    const auto until=GetTickCount64()+4500;
    while (!stopped(16) && GetTickCount64()<until) {
        for (HWND h=nullptr;(h=FindWindowExW(nullptr,h,L"CabinetWClass",nullptr));) {
            if (std::find(before.begin(),before.end(),h)!=before.end() || independent(h) ||
                number(h,spaceTag) || !activeTab(h) || tabCount(h)!=1 || !usableFrame(h,true)) continue;
            auto t=findView(windows,h,activeTab(h),-1);
            if (!t.handle || !equalPath(t.path,launch) || activeTab(h)!=t.handle) continue;
            mark(h,spaceTag,next+1);
            if (number(h,spaceTag)!=next+1) return false;
            RemovePropW(h,pendingSurface);
            SetForegroundWindow(h);
            return true;
        }
    }
    return false;
}

// Track the actual live tab after a pin. Another tab at the same location
// remains independent. Only paths are persisted across Explorer sessions.
static void matchPins(Session& s, const std::vector<HWND>& order, const Locations& paths) {
    auto& bound = s.pinnedHandles;
    bound.resize(s.pins.size());
    for (auto& h : bound) {
        if (std::find(order.begin(),order.end(),h)==order.end()) h=nullptr;
    }
    for (size_t k=0; k<bound.size(); ++k) {
        if (bound[k]) continue;
        for (size_t i=0; i<order.size(); ++i) {
            if (equalPath(paths[i],s.pins[k]) &&
                std::find(bound.begin(),bound.end(),order[i])==bound.end()) {
                bound[k]=order[i];
                break;
            }
        }
    }
}

enum class PinChange { Toggle, Pin, Unpin };

// Menu actions are explicit. If a shortcut already changed the pin while
// the menu was open, a stale click must not reverse that change.
static bool changePin(Session& s, const std::vector<HWND>& order, const Locations& paths,
                      HWND target, PinChange change) {
    if (!target || s.filePath.empty() || order.size()!=paths.size()) return false;
    auto pos=std::find(order.begin(),order.end(),target);
    if (pos==order.end()) return false;
    matchPins(s,order,paths);
    auto pins=s.pins;
    auto bound=s.pinnedHandles;
    auto it=std::find(bound.begin(),bound.end(),target);
    if (it==bound.end()) {
        if (change==PinChange::Unpin || pins.size()>=maxTabs) return false;
        pins.push_back(paths[pos-order.begin()]);
        bound.push_back(target);
    } else {
        if (change==PinChange::Pin) return false;
        pins.erase(pins.begin()+(it-bound.begin()));
        bound.erase(it);
    }
    auto file=s.filePath+L".pins";
    if (s.workspace==separateSpace ||
        (pins.empty() ? (DeleteFileW(file.c_str()) || GetLastError()==ERROR_FILE_NOT_FOUND)
                      : verifiedWrite(file,pins,0))) {
        s.pins=std::move(pins);
        s.pinnedHandles=std::move(bound);
        return true;
    }
    MessageBeep(MB_ICONWARNING);
    return false;
}

static void syncPins(Session& s) {
    HWND frame=s.lastFrame;
    const auto count=s.strip.size();
    bool button=tabShortcuts && showTabManagerButton;
    bool spaces=useWorkspaces && showWorkspacesButton;
    bool menu=tabShortcuts && !s.filePath.empty();
    if (!frame || !count || s.snapshot.size()!=count || s.multiple || s.shrinkAt ||
        s.restoreOnOpen || (!menu && !spaces && !button && !number(frame,pinWanted) && s.pins.empty()) ||
        !usableFrame(frame) || count!=tabCount(frame)) return;

    matchPins(s,s.strip,s.snapshot);
    auto& bound=s.pinnedHandles;
    auto updated=s.pins;
    for (size_t k=0; k<bound.size(); ++k) {
        auto pos=std::find(s.strip.begin(),s.strip.end(),bound[k]);
        if (pos!=s.strip.end()) updated[k]=s.snapshot[pos-s.strip.begin()];
    }
    if (updated!=s.pins && !s.filePath.empty() &&
        (s.workspace==separateSpace || verifiedWrite(s.filePath+L".pins",updated,0))) s.pins=std::move(updated);

    for (size_t i=0; i<count; ++i) {
        auto h=s.strip[i];
        if (!hasTabSlot(frame,h)) return;
        mark(h,pinSlot,i+1);
        auto pin=std::find(bound.begin(),bound.end(),h);
        mark(h,pinRank,pin==bound.end()?0:pin-bound.begin()+1);
    }
    mark(frame,pinWanted,1|(button?2:0)|(spaces?4:0)|(menu?pinMenuEnabled:0)|(useWorkspaces?16:0));
    if (!number(frame,pinReady) || IsIconic(frame)) return;
    DWORD_PTR success{};
    if (!SendMessageTimeoutW(frame,pinSync(),count,(showPinIcon ? 0 : 1)|(button ? 2 : 0)|(spaces ? 4 : 0),SMTO_ABORTIFHUNG|SMTO_BLOCK,800,&success))
        return;
    // Read back verified positions, including any partial move. Keep history
    // and the selected tab attached to their original ShellTabWindow handles.
    std::vector<HWND> order(count);
    for (auto h:s.strip) {
        auto slot=number(h,pinSlot);
        if (!slot || slot>count || order[slot-1]) return;
        order[slot-1]=h;
    }
    if (order!=s.strip) {
        auto paths=s.snapshot;
        auto history=s.history;
        auto selected=activeTab(frame);
        for (size_t i=0; i<count; ++i) {
            auto at=number(s.strip[i],pinSlot)-1;
            s.snapshot[at]=std::move(paths[i]);
            if (history.size()==count) s.history[at]=std::move(history[i]);
            if (s.strip[i]==selected) s.activeIndex=static_cast<DWORD>(at);
        }
        s.strip=std::move(order);
    }
    if (success && !menu && !button && !spaces && bound.empty()) {
        mark(frame,pinWanted,0);
        for (auto h:s.strip) mark(h,pinSlot,0);
    }
}

static void openManager(HWND frame, Session& session, TabJournal& journal, TabPicker& picker,
                        const std::vector<HWND>& order, const Locations& paths, size_t index) {
    HWND current=order[index];
    std::vector<Choice> rows;
    for (size_t i = 0; i < paths.size(); ++i) {
        bool pinned = std::find(session.pinnedHandles.begin(),session.pinnedHandles.end(),
                                order[i])!=session.pinnedHandles.end();
        auto label = std::to_wstring(i+1) + (pinned ? L"   [Pinned]  " : L"   ") + displayFolder(paths[i]);
        rows.push_back({Choice::Current, label, paths[i], order[i],
                        static_cast<unsigned>(i + 1), pinned});
    }
    if(useWorkspaces && picker.lookup) {
        unsigned startup{};
        for(auto& space:readSpaces(session.filePath,startup)) {
            auto remote=picker.lookup(space.id);
            if(!remote || remote==&session || remote->multiple || !remote->lastFrame ||
               remote->snapshot.size()!=remote->strip.size()) continue;
            for(size_t i=0;i<remote->strip.size();++i) {
                const auto& path=remote->snapshot[i];
                rows.push_back({Choice::Remote,space.title+L"  /  "+displayFolder(path),
                                path,remote->strip[i],space.id});
            }
        }
    }
    if (!session.deferred.sleeping.empty()) {
        rows.push_back({Choice::WakeAll, L"Load all remaining tabs", {}});
        for (const auto& path : session.deferred.sleeping)
            rows.push_back({Choice::Sleeping, L"On demand    " + displayFolder(path), path});
    }
    for (const auto& pin : missingFolders(session.pins, paths))
        rows.push_back({Choice::Pinned, L"Pinned    " + displayFolder(pin), pin});
    TabPicker::appendRecent(rows);
    picker.appendRecovery(rows,session.filePath,!picker.window || !IsWindowVisible(picker.window));
    if (!session.filePath.empty()) {
        bool pinned=rows[index].pinned;
        rows.push_back({Choice::PinCurrent,pinned ? L"Unpin current tab" : L"Pin current tab",
                        paths[index],current,0,pinned});
        if (useWorkspaces) rows.push_back({Choice::OpenSpaces,L"Workspaces",{}});
    }
    if (openFoldersInTabs && canSeparate(paths[index]))
        rows.push_back({Choice::NewWindow, L"Open in a separate window   " +
                        displayFolder(paths[index]), paths[index], current});
    if (openFoldersInTabs && localPath(paths[index])) {
        rows.push_back({Choice::Shortcut, L"Create desktop shortcut for this folder    " +
                        displayFolder(paths[index]), paths[index], current});
    }
    rows.push_back({Choice::KeyPage,L"Keyboard shortcuts",{}});
    rows.push_back({Choice::Settings,L"Settings",{}});
    if (useWorkspaces) picker.prepareWorkspaces(session,paths,static_cast<DWORD>(index));
    picker.open(frame, std::move(rows), current, paths.size());
}

static void refreshManager(Session& s, TabJournal& journal, TabPicker& picker) {
    if (!picker.window || !IsWindowVisible(picker.window)) return;
    if (!IsWindow(picker.owner)) {
        ShowWindow(picker.window,SW_HIDE);
        return;
    }
    if ((picker.previewIndex>=0 && !picker.settings) || picker.inMenu || s.lastFrame!=picker.owner ||
        s.shrinkAt || s.multiple || s.restoreOnOpen || s.strip.empty() ||
        s.strip.size()!=s.snapshot.size() || s.activeIndex>=s.strip.size()) return;
    bool deferredChanged=picker.nav[TabPicker::Deferred].count!=s.deferred.sleeping.size();
    bool recoveryChanged=picker.recoveryChanged(s.filePath);
    if (picker.settings && !picker.keyPage && picker.nameRevision!=catalogRevision &&
        picker.rows.size()>1 && picker.rows[1].index==TabPicker::workspaceNameOption &&
        picker.workspaceNameSetting(false)) InvalidateRect(picker.list,nullptr,FALSE);
    if (picker.settings && !deferredChanged && !recoveryChanged) return;
    bool changed=deferredChanged || recoveryChanged || picker.current!=s.strip[s.activeIndex] ||
                 picker.openCount!=static_cast<int>(s.strip.size()) ||
                 picker.nav[TabPicker::ClosedTabs].count!=recentLog.items.size() ||
                 picker.rows.size()<s.strip.size();
    for (size_t i=0;!changed && i<s.strip.size();++i) {
        const auto& row=picker.rows[i];
        bool pin=std::find(s.pinnedHandles.begin(),s.pinnedHandles.end(),s.strip[i])!=s.pinnedHandles.end();
        changed=row.tab!=s.strip[i] || row.folder!=s.snapshot[i] || row.pinned!=pin;
    }
    if (changed) openManager(s.lastFrame,s,journal,picker,s.strip,s.snapshot,s.activeIndex);
}

// Transfer the folder, never an Explorer-owned HWND. Keep the source until
// the destination has been verified, including its on-demand folders.
static bool deliverFolder(IShellWindows* windows, Session& source, TabPicker& picker,
                          const std::wstring& path) {
    if(!useWorkspaces || source.filePath.empty() || !canSeparate(path)) return false;
    unsigned startup{};
    auto spaces=readSpaces(source.filePath,startup);
    auto id=picker.destination;
    if(spaces.empty() || id==source.workspace) return false;
    if(id==UINT_MAX) {
        if(spaces.size()>=maxTabs) return false;
        auto base=trimTitle(folderTitle(displayFolder(path)));
        if(base.empty() || base.size()>48 || titleError({},base,UINT_MAX)) base=L"Workspace";
        auto name=base;
        for(unsigned n=2;titleError(spaces,name,UINT_MAX);++n) name=base+L" ("+std::to_wstring(n)+L")";
        id=nextSpace(source.filePath,spaces);
        if(id==UINT_MAX) return false;
        auto file=workspaceFile(source.filePath,id);
        if(!missingFile(file) || !verifiedWrite(file,{path},0)) return false;
        spaces.push_back({id,name});
        if(writeSpaces(source.filePath,spaces,startup)) return true;
        DeleteFileW(file.c_str());
        return false;
    }
    if(std::none_of(spaces.begin(),spaces.end(),[&](const auto& entry){
        return entry.id==id && entry.title==picker.destinationName;
    })) return false;
    auto dst=picker.lookup ? picker.lookup(id) : nullptr;
    auto h=spaceWindow(id);
    if(!dst && !h) {
        DWORD slot{};
        auto file=workspaceFile(source.filePath,id);
        auto paths=loadSession(file.c_str(),slot);
        if(paths.empty() || slot>=paths.size() || paths.size()>=maxTabs) return false;
        paths.push_back(path);
        return !spaceWindow(id) && verifiedWrite(file,paths,static_cast<DWORD>(paths.size()-1));
    }
    if(!dst || !h || h!=dst->lastFrame || dst==&source || dst->restoreOnOpen ||
        dst->multiple || dst->shrinkAt || !usableFrame(h)) return false;
    auto tabs=readTabs(windows,h);
    if(tabs.empty() || tabs.size()!=dst->strip.size() || tabs.size()!=dst->snapshot.size() ||
       dst->deferred.complete(dst->snapshot).size()>=maxTabs) return false;
    for(size_t i=0;i<dst->strip.size();++i)
        if(std::none_of(tabs.begin(),tabs.end(),[&](const auto& t){
            return t.handle==dst->strip[i] && equalPath(t.path,dst->snapshot[i]);
        })) return false;
    const auto current=activeTab(h);
    auto parent=std::find_if(tabs.begin(),tabs.end(),[&](const Tab& t){return t.handle==current;});
    if(parent==tabs.end()) return false;
    auto folder=resolveFolder(path,true);
    if(!folder) return false;
    auto child=openBackgroundTab(h,*parent,folder.get(),dst->strip);
    if(!child || !registerTab(windows,h,child,tabs) || !equalPath(tabs.back().path,path) ||
       !sameStrip(h,tabs) || spaceWindow(id)!=h) return false;
    auto paths=dst->snapshot;
    paths.push_back(path);
    return dst->saveCurrent(dst->deferred.complete(paths),static_cast<DWORD>(paths.size()-1)) &&
        hasTabSlot(h,child) && equalPath(location(tabs.back().browser.Get()),path);
}

// GetWindowRect includes invisible resize handles. Keep those overlapping
// while the two visible DWM borders share one physical pixel coordinate.
struct SplitLayout {
    struct PixelScope {
        DPI_AWARENESS_CONTEXT old=SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        ~PixelScope(){if(old) SetThreadDpiAwarenessContext(old);}
    };
    static RECT outer(RECT visible, RECT bounds, RECT target) {
        return {target.left+bounds.left-visible.left,target.top+bounds.top-visible.top,
                target.right+bounds.right-visible.right,target.bottom+bounds.bottom-visible.bottom};
    }
    static bool place(HWND h, RECT target) {
        RECT b{},v{};
        if(!GetWindowRect(h,&b)) return false;
        if(FAILED(DwmGetWindowAttribute(h,DWMWA_EXTENDED_FRAME_BOUNDS,&v,sizeof(v))) ||
           IsRectEmpty(&v) || abs(v.left-b.left)>64 || abs(b.right-v.right)>64 ||
           abs(v.top-b.top)>64 || abs(b.bottom-v.bottom)>64) return false;
        auto to=outer(v,b,target);
        return EqualRect(&b,&to) || SetWindowPos(h,nullptr,to.left,to.top,to.right-to.left,
                            to.bottom-to.top,SWP_NOZORDER|SWP_NOACTIVATE);
    }
    static constexpr PCWSTR peer=L"ExplorerTabManager.SplitPeer.1";
    static HWND partner(HWND h){return static_cast<HWND>(GetPropW(h,peer));}
    static void unlink(HWND h){
        auto other=partner(h);
        if(other && partner(other)==h) RemovePropW(other,peer);
        RemovePropW(h,peer);
    }
    static bool arrange(HWND left,HWND right) {
        PixelScope dpi;
        MONITORINFO m{sizeof(m)};
        return GetMonitorInfoW(MonitorFromWindow(left,MONITOR_DEFAULTTONEAREST),&m) &&
               arrangeIn(left,right,m.rcWork);
    }
    static bool arrangeIn(HWND left,HWND right,RECT a) {
        RECT b=a;
        a.right=b.left=a.left+(a.right-a.left)/2;
        unlink(left); unlink(right);
        for(int i=0;i<3;++i) {
            DwmFlush();
            if(!place(right,b) || !place(left,a)) continue;
            DwmFlush();
            RECT x{},y{};
            if(FAILED(DwmGetWindowAttribute(left,DWMWA_EXTENDED_FRAME_BOUNDS,&x,sizeof(x))) ||
               FAILED(DwmGetWindowAttribute(right,DWMWA_EXTENDED_FRAME_BOUNDS,&y,sizeof(y))) ||
               !EqualRect(&x,&a) || !EqualRect(&y,&b)) continue;
            if(SetPropW(left,peer,right) && SetPropW(right,peer,left)) return true;
            unlink(left);
            return false;
        }
        return false;
    }
    HWND moving{},other{};
    RECT start{},adjacent{};
    bool left{};
    UINT_PTR timer{};
    LONG last{};
    static thread_local SplitLayout drag;
    static bool usable(HWND h) {
        return h && IsWindowVisible(h) && !IsIconic(h) && !IsZoomed(h) && hasClass(h,L"CabinetWClass");
    }
    static bool follow(RECT start,RECT now,RECT& next,bool left) {
        if(now.top!=start.top || now.bottom!=start.bottom ||
           (left ? now.left!=start.left : now.right!=start.right)) return false;
        if(left) next.left+=now.right-start.right;
        else next.right+=now.left-start.left;
        return next.right>next.left;
    }
    void finish(){
        if(timer) KillTimer(nullptr,timer);
        timer=0; moving=nullptr;
    }
    void sync(bool final){
        PixelScope dpi;
        if(!moving || partner(moving)!=other || partner(other)!=moving ||
           !usable(moving) || !usable(other)){finish();return;}
        RECT now{},next=adjacent;
        if(!GetWindowRect(moving,&now) || !follow(start,now,next,left)){
            unlink(moving);finish();return;
        }
        LONG edge=left ? now.right : now.left;
        if(!final && edge==last) return;
        last=edge;
        SetWindowPos(other,nullptr,next.left,next.top,next.right-next.left,next.bottom-next.top,
                     SWP_NOACTIVATE|SWP_NOZORDER|(final ? 0 : SWP_ASYNCWINDOWPOS));
        if(final){
            // Explorer may enforce a minimum width on the opposite pane.
            RECT actual{};
            if(GetWindowRect(other,&actual) && actual.right-actual.left>next.right-next.left){
                LONG extra=(actual.right-actual.left)-(next.right-next.left);
                if(left){now.right-=extra;next.left-=extra;}
                else {now.left+=extra;next.right+=extra;}
                for(auto h:{moving,other}){
                    auto r=h==moving ? now : next;
                    SetWindowPos(h,nullptr,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_NOACTIVATE|SWP_NOZORDER);
                }
            }
        }
    }
    static void CALLBACK tick(HWND,UINT,UINT_PTR id,DWORD){
        if(drag.timer==id) drag.sync(false);
    }
    static void CALLBACK event(HWINEVENTHOOK,DWORD e,HWND h,LONG,LONG,DWORD,DWORD){
        if(e==EVENT_SYSTEM_MOVESIZEEND){
            if(h && h==drag.moving){drag.sync(true);drag.finish();}
            return;
        }
        drag.finish();
        if(!h || !hasClass(h,L"CabinetWClass")) return;
        auto p=partner(h);
        if(!p || partner(p)!=h || !usable(h) || !usable(p)) return;
        PixelScope dpi;
        RECT x{},y{};
        if(FAILED(DwmGetWindowAttribute(h,DWMWA_EXTENDED_FRAME_BOUNDS,&x,sizeof(x))) ||
           FAILED(DwmGetWindowAttribute(p,DWMWA_EXTENDED_FRAME_BOUNDS,&y,sizeof(y))) ||
           x.top!=y.top || x.bottom!=y.bottom ||
           !GetWindowRect(h,&drag.start) || !GetWindowRect(p,&drag.adjacent)){unlink(h);return;}
        // The out-of-context start event can arrive after the first resize.
        // Anchor the original seam to the pane that has not moved.
        drag.left=x.left<y.left;
        auto delta=drag.left ? y.left-x.right : y.right-x.left;
        if(abs(delta)>64){unlink(h);return;}
        if(drag.left) drag.start.right+=delta;
        else drag.start.left+=delta;
        drag.moving=h; drag.other=p;
        drag.last=drag.left ? drag.start.right : drag.start.left;
        drag.timer=SetTimer(nullptr,0,16,tick);
    }
};
thread_local SplitLayout SplitLayout::drag;

static void splitWarning(PCWSTR reason) {
    Wh_Log(L"Side by side: %s",reason);
    MessageBeep(MB_ICONWARNING);
}

static bool splitFolder(IShellWindows* windows, HWND frame, const Tab& tab,
                        const std::wstring& clicked={},std::function<bool()>* verify=nullptr,
                        const Tab* launcher=nullptr) {
    const bool split=clicked.empty();
    const auto& requested=split ? tab.path : clicked;
    auto fail=[&](PCWSTR reason) {
        Wh_Log(L"Separate window: %s",reason);
        if(!stopped(0)) MessageBeep(MB_ICONWARNING);
        return false;
    };
    auto folder=split ? folderId(tab.browser.Get()) : resolveFolder(requested,false);
    if(!folder) return fail(L"Explorer could not resolve this folder. The original tab is still open.");
    std::vector<HWND> before;
    for(HWND h=nullptr;(h=FindWindowExW(nullptr,h,L"CabinetWClass",nullptr));) before.push_back(h);
    const auto& origin=launcher ? *launcher : tab;
    if(GetForegroundWindow()!=frame || activeTab(frame)!=origin.handle)
        return split ? fail(L"The active tab changed. Try again from the tab you want to split.") : false;
    if(FAILED(origin.browser->BrowseObject(folder.get(),SBSP_ABSOLUTE|SBSP_NEWBROWSER)))
        return fail(L"Explorer declined the request to open a new window.");
    auto end=GetTickCount64()+6000;
    while(!stopped(16) && GetTickCount64()<end) {
        for(HWND h=nullptr;(h=FindWindowExW(nullptr,h,L"CabinetWClass",nullptr));) {
            if(std::find(before.begin(),before.end(),h)!=before.end() || !usableFrame(h,true) ||
               number(h,spaceTag) || !activeTab(h) || tabCount(h)!=1) continue;
            auto copy=findView(windows,h,activeTab(h),-1);
            if(!copy.handle || !equalPath(copy.path,requested) || !sameSingleTab(h,copy)) continue;
            if(!SetPropW(h,independentFrame,h)) return fail(L"Windows could not keep the new window separate.");
            // The shell server normally hides new windows until the router decides.
            // Hand it back now, before waiting for visibility or activation.
            RemovePropW(h,pendingSurface);
            auto ready=GetTickCount64()+1400;
            while(!usableFrame(h) && GetTickCount64()<ready && !stopped(12)) {}
            if(!usableFrame(h)) return fail(L"Explorer opened the folder but the new window is still hidden.");
            if(!split) {SetForegroundWindow(h);return true;}
            copySelection(tab,copy);
            end=GetTickCount64()+1500;
            for(auto w:{frame,h}) if(IsZoomed(w)) ShowWindowAsync(w,SW_RESTORE);
            while((IsZoomed(frame)||IsZoomed(h)) && GetTickCount64()<end && !stopped(12)) {}
            if(IsZoomed(frame)||IsZoomed(h)) return fail(L"Windows could not restore a maximized window. Both folders are open.");
            if(!SplitLayout::arrange(frame,h))
                return fail(L"Windows could not position both windows. The original tab was kept.");
            if(GetForegroundWindow()!=h && GetForegroundWindow()!=frame)
                return fail(L"Another window took focus. The original tab was kept.");
            if(!verify) return launcher!=nullptr;
            // Explorer may keep the new window in the foreground. Authorize
            // only this exact pair while both still show the requested path.
            *verify=[frame,h,tab,copy] {
                auto fg=GetForegroundWindow();
                return (fg==frame || fg==h) && independent(h) && sameSingleTab(h,copy) &&
                       activeTab(frame)==tab.handle && equalPath(location(tab.browser.Get()),tab.path);
            };
            if(!(*verify)())
                return fail(L"The windows are side by side. The original tab was kept because focus changed.");
            return true;
        }
    }
    return fail(L"Explorer did not register a separate window for this folder in time. The original tab was kept.");
}

static void clickedFolder(IShellWindows* windows,HWND frame,POINT pt) {
    if(!windows || !openFoldersInTabs || frame!=GetForegroundWindow() ||
       GetAncestor(WindowFromPoint(pt),GA_ROOT)!=frame || GetPropW(frame,excludedFrame)) return;
    auto active=activeTab(frame);
    auto client=automationClient();
    ComPtr<IUIAutomationElement> el;
    ComPtr<IUIAutomationTreeWalker> walker;
    if(!active || !client || FAILED(client->ElementFromPoint(pt,&el)) ||
       FAILED(client->get_ControlViewWalker(&walker)) || !walker) return;
    for(int depth=0;el && depth<5;++depth) {
        CONTROLTYPEID type{};
        if(FAILED(el->get_CurrentControlType(&type))) return;
        if(type==UIA_ListItemControlTypeId || type==UIA_DataItemControlTypeId) {
            wil::unique_bstr label;
            if(FAILED(el->get_CurrentName(&label)) || !label || !*label.get()) return;
            auto origin=findView(windows,frame,active,-1);
            if(!origin.handle) return;
            auto view=folderView(origin);
            if(!view) return;
            // Explorer updates focus after the mouse hook returns. Only open
            // the folder under the pointer, never the rest of a range selection.
            auto end=GetTickCount64()+250;
            do {
                ComPtr<FolderItem> item;
                wil::unique_bstr name,path;
                VARIANT_BOOL directory=VARIANT_FALSE;
                if(frame!=GetForegroundWindow() || activeTab(frame)!=active) return;
                if(SUCCEEDED(view->get_FocusedItem(&item)) && item &&
                   SUCCEEDED(item->get_Name(&name)) && name && !_wcsicmp(label.get(),name.get())) {
                    if(SUCCEEDED(item->get_IsFolder(&directory)) && directory==VARIANT_TRUE &&
                       SUCCEEDED(item->get_Path(&path)) && path && isFolderPath(path.get()))
                        splitFolder(windows,frame,origin,path.get());
                    return;
                }
            } while(!stopped(12) && GetTickCount64()<end);
            return;
        }
        ComPtr<IUIAutomationElement> parent;
        if(FAILED(walker->GetParentElement(el.Get(),&parent))) return;
        el=std::move(parent);
    }
}

static void tabCommand(UINT action, HWND frame, Session& session, TabJournal& journal,
                       TabPicker& picker, IShellWindows* windows,SpacePanel* submission=nullptr,
                       HWND pinTarget=nullptr, PinChange change=PinChange::Toggle) {
    if (!windows || !frame || !usableFrame(frame) || IsIconic(frame) ||
        GetForegroundWindow() != frame || session.lastFrame != frame || session.multiple ||
        (session.restoreOnOpen && session.attempts < 3)) return;

    HWND current = activeTab(frame);
    if (!action && !submission && picker.chosen>=0 && static_cast<size_t>(picker.chosen)<picker.rows.size()) {
        const auto& choice=picker.rows[picker.chosen];
        if(choice.kind==Choice::Remote) {
            auto remote=useWorkspaces && picker.lookup ? picker.lookup(choice.index) : nullptr;
            if(!remote || !remote->lastFrame || remote->multiple) return;
            auto h=remote->lastFrame;
            auto it=std::find(remote->strip.begin(),remote->strip.end(),choice.tab);
            if(it==remote->strip.end() || !hasTabSlot(h,choice.tab)) return;
            auto view=findView(windows,h,choice.tab,static_cast<long>(it-remote->strip.begin()));
            if(view.handle!=choice.tab || !equalPath(view.path,choice.folder) || !showHost(h)) return;
            SetForegroundWindow(h);
            if(!activateTab(h,choice.tab,it-remote->strip.begin(),remote->strip.size()))
                MessageBeep(MB_ICONWARNING);
            return;
        }
        // A plain click needs only the chosen tab. A stale row, an
        // in-flight close or any edit still goes through a full scan.
        if (picker.operation==TabPicker::SwitchTo && choice.kind==Choice::Current &&
            choice.index && !session.shrinkAt && !session.restoreOnOpen &&
            session.strip.size()==session.snapshot.size() &&
            choice.index<=session.strip.size() && session.strip[choice.index-1]==choice.tab &&
            equalPath(session.snapshot[choice.index-1],choice.folder) &&
            tabCount(frame)==session.strip.size()) {
            auto target=findView(windows,frame,choice.tab,static_cast<long>(choice.index-1));
            if (target.handle==choice.tab && equalPath(target.path,choice.folder) &&
                GetForegroundWindow()==frame && activeTab(frame)==current &&
                tabCount(frame)==session.strip.size()) {
                activateTab(frame,choice.tab,choice.index-1,session.strip.size());
                return;
            }
        }
        if (choice.kind==Choice::PinCurrent) {
            if (choice.tab!=current || !tabShortcuts) return;
            action=TogglePin;
        }
    }
    if (action == Separate) {
        auto tab = findView(windows, frame, current, static_cast<long>(session.activeIndex));
        if (!tab.handle || !openSeparate(frame, tab)) MessageBeep(MB_ICONWARNING);
        return;
    }
    if (action == LastUsed) {
        for (auto i = journal.recent.rbegin(); i != journal.recent.rend(); ++i) {
            if (*i == current || !hasTabSlot(frame, *i)) continue;
            auto pos = std::find(session.strip.begin(), session.strip.end(), *i);
            if (pos == session.strip.end() || tabCount(frame) != session.strip.size()) break;
            if (activateTab(frame, *i, pos-session.strip.begin(), session.strip.size())) {
                auto chosen = *i;
                std::erase(journal.recent, chosen);
                journal.recent.push_back(chosen);
            }
            break;
        }
        return;
    }

    auto tabs = readTabs(windows, frame);
    if (tabs.empty() || GetForegroundWindow() != frame || activeTab(frame) != current) return;
    // Use the previous committed order, even during the debounce interval
    // immediately after Ctrl+W. Reopening must also work in that interval.
    auto previous = session.strip;
    session.keepOrder(tabs);
    auto order = session.strip;
    session.strip = std::move(previous);
    Locations paths;
    size_t index = tabs.size();
    for (const auto& tab : tabs) {
        if (tab.handle == current) index = paths.size();
        paths.push_back(tab.path);
    }
    if (index >= tabs.size()) return;
    journal.observe(frame, order, paths, static_cast<DWORD>(index), GetTickCount64());
    if (!action && !submission && picker.operation!=TabPicker::SwitchTo) {
        if (picker.chosen<0 || static_cast<size_t>(picker.chosen)>=picker.rows.size()) return;
        const auto& target=picker.rows[picker.chosen];
        auto pos=std::find(order.begin(),order.end(),target.tab);
        if (target.kind!=Choice::Current || pos==order.end()) return;
        size_t targetIndex=pos-order.begin();
        if (!equalPath(paths[targetIndex],target.folder) || !hasTabSlot(frame,target.tab)) return;
        matchPins(session,order,paths);
        bool pinned=std::find(session.pinnedHandles.begin(),session.pinnedHandles.end(),
                              target.tab)!=session.pinnedHandles.end();
        if (picker.operation==TabPicker::PinRow) {
            if (target.pinned!=pinned || !tabShortcuts) return;
            action=TogglePin;
            index=targetIndex;
            current=target.tab;
        } else if (picker.operation==TabPicker::LinkRow) {
            if (openFoldersInTabs && !makeShortcut(target.folder)) MessageBeep(MB_ICONWARNING);
            return;
        } else {
            bool move=picker.operation==TabPicker::MoveRow, split=picker.operation==TabPicker::SplitRow;
            bool close=picker.operation==TabPicker::CloseRow || move || split;
            bool keep=pinned || number(target.tab,pinMarked) || order.size()<2;
            if (close && keep && !split) return;
            if(split && keep) {
                if(!sameStrip(frame,tabs) || !equalPath(location(tabs[targetIndex].browser.Get()),target.folder)) {
                    splitWarning(L"The tab changed. Please try again.");
                    return;
                }
                // Keep the left side on the current folder for a background pin.
                splitFolder(windows,frame,tabs[targetIndex],{},nullptr,&tabs[index]);
                return;
            }
            if (!activateTab(frame,target.tab,targetIndex,order.size()) ||
                activeTab(frame)!=target.tab || GetForegroundWindow()!=frame ||
                !equalPath(location(tabs[targetIndex].browser.Get()),target.folder)) {
                if(split) splitWarning(L"Explorer could not select the requested tab. Please try again.");
                return;
            }
            if (!close) {
                if (!openSeparate(frame,tabs[targetIndex])) MessageBeep(MB_ICONWARNING);
                return;
            }
            std::function<bool()> splitCheck;
            if(move || split) {
                if(session.shrinkAt || session.restoreOnOpen || !sameStrip(frame,tabs)) {
                    if(split) splitWarning(L"Explorer is still updating its tabs. Please try again.");
                    return;
                }
                bool delivered=move ? deliverFolder(windows,session,picker,target.folder) :
                                      splitFolder(windows,frame,tabs[targetIndex],{},&splitCheck);
                if(!delivered || !sameStrip(frame,tabs) || activeTab(frame)!=target.tab ||
                   (split ? !splitCheck() : GetForegroundWindow()!=frame) || number(target.tab,pinMarked)) {
                    if(split && delivered) splitWarning(L"The tabs changed during the split. Both copies were kept.");
                    else if(!split) MessageBeep(MB_ICONWARNING);
                    return;
                }
            }
            // Invoke only the verified tab's own button. Never issue a
            // window close if the tab changed, vanished or became pinned.
            if (!closeSelectedTab(frame,target.tab,order.size(),splitCheck)) {
                if (current!=target.tab && activeTab(frame)==target.tab)
                    activateTab(frame,current,index,order.size());
                if(split) splitWarning(L"The windows are side by side. Explorer could not close the original tab.");
                else MessageBeep(MB_ICONWARNING);
                return;
            }
            auto deadline=GetTickCount64()+1200;
            while (hasTabSlot(frame,target.tab) && GetTickCount64()<deadline && !stopped(8)) {}
            if (target.tab!=current && hasTabSlot(frame,current) && !hasTabSlot(frame,target.tab) &&
                tabCount(frame)+1==order.size() && GetForegroundWindow()==frame)
                activateTab(frame,current,index-(targetIndex<index),order.size()-1);
            return;
        }
    }
    if (action == TogglePin) {
        if (!tabShortcuts || session.filePath.empty()) return;
        if (change!=PinChange::Toggle) {
            if (!(number(frame,pinWanted)&pinMenuEnabled) || !number(frame,pinReady) ||
                !hasTabSlot(frame,pinTarget) || !number(pinTarget,pinSlot)) return;
            current=pinTarget;
        } else if (picker.chosen>=0 && static_cast<size_t>(picker.chosen)<picker.rows.size()) {
            auto& choice=picker.rows[picker.chosen];
            if (choice.kind==Choice::PinCurrent && !equalPath(choice.folder,paths[index])) return;
        }
        if (changePin(session,order,paths,current,change) &&
            order==session.strip && paths==session.snapshot) {
            syncPins(session);
            journal.checkpoint(session,GetTickCount64());
        }
        return;
    }
    if (action>=PickWorkspace && useWorkspaces && !session.filePath.empty()) {
        unsigned startup{};
        auto catalog=readSpaces(session.filePath,startup);
        auto id=action-PickWorkspace;
        if (id==session.workspace) return;
        for (const auto& item:catalog) if (item.id==id) {
            Choice choice{Choice::Workspace,item.title,{},{},id};
            if (!switchWorkspace(choice,session,journal,windows,frame,tabs,paths,static_cast<DWORD>(index)) &&
                GetForegroundWindow()==frame)
                picker.spaces.open(frame,session,paths.size(),L"Could not open the workspace. Check the saved folders.");
            return;
        }
        return;
    }
    if ((action==Spaces || action==EditWorkspace || action==BlankWorkspace || action==CopyWorkspace) &&
        useWorkspaces && !session.filePath.empty()) {
        picker.spaces.liveCopy = {L"", session.deferred.complete(paths), static_cast<DWORD>(index)};
        picker.spaces.open(frame, session, picker.spaces.liveCopy.paths.size(),{},action);
        return;
    }
    if (action == FindTab) {
        openManager(frame,session,journal,picker,order,paths,index);
        if (picker.window && IsWindowVisible(picker.window)) SetForegroundWindow(picker.window);
        return;
    }

    Choice chosen{};
    if (submission) {
        chosen=submission->result;
    } else if (action == Reopen) {
        if (recentLog.items.empty()) return;
        std::vector<Choice> choices;
        TabPicker::appendRecent(choices);
        chosen=choices.front();
    } else {
        if (picker.chosen < 0 || static_cast<size_t>(picker.chosen) >= picker.rows.size()) return;
        chosen = picker.rows[picker.chosen];
    }
    if (chosen.kind == Choice::NewWindow) {
        if (chosen.tab != current || !equalPath(paths[index], chosen.folder) ||
            !openSeparate(frame, tabs[index])) MessageBeep(MB_ICONWARNING);
    } else if (chosen.kind == Choice::Shortcut) {
        if (openFoldersInTabs && chosen.tab == current && equalPath(paths[index], chosen.folder) &&
            !makeShortcut(chosen.folder)) MessageBeep(MB_ICONWARNING);
    } else if (chosen.kind == Choice::Workspace) {
        bool ok=useWorkspaces && switchWorkspace(chosen,session,journal,windows,frame,
                                                  tabs,paths,static_cast<DWORD>(index));
        if(submission) submission->opened=ok;
        if (!ok) return;
        if (submission && submission->container && picker.workspacePage) {
            picker.prepareWorkspaces(session,paths,static_cast<DWORD>(index));
            submission->open(frame,session,submission->liveCopy.paths.size());
        }
    } else if (chosen.kind == Choice::WakeAll) {
        auto all = session.deferred.complete(paths);
        addMissing(windows, frame, tabs, all, index);
    } else if (chosen.kind == Choice::Current) {
        for (size_t i = 0; i < tabs.size(); ++i) {
            if (tabs[i].handle == chosen.tab && equalPath(paths[i], chosen.folder)) {
                activateTab(frame, chosen.tab, i, tabs.size());
                return;
            }
        }
    } else if (chosen.kind == Choice::Recover) {
        // Restore exactly the previewed copy even if the recovery files
        // rotated while the picker was open. Recheck live duplicates.
        if (chosen.snapshot && !addMissing(windows, frame, tabs,
                chosen.snapshot->folders, chosen.snapshot->slot)) MessageBeep(MB_ICONWARNING);
    } else if (chosen.kind==Choice::Closed) {
        if (chosen.index>=recentLog.items.size()) return;
        const auto& e=recentLog.items[chosen.index];
        if (e.group!=bool(chosen.snapshot) || chosen.folder!=e.paths[e.slot] ||
            (e.group && (chosen.snapshot->folders!=e.paths || chosen.snapshot->slot!=e.slot))) return;
        if (addMissing(windows,frame,tabs,e.paths,e.slot,!e.group)) recentLog.remove(chosen.index);
        else MessageBeep(MB_ICONWARNING);
    } else if (chosen.kind==Choice::Sleeping) {
        if (std::find(session.deferred.sleeping.begin(),session.deferred.sleeping.end(),chosen.folder)
                ==session.deferred.sleeping.end()) return;
        if (!addMissing(windows,frame,tabs,{chosen.folder},0,true)) MessageBeep(MB_ICONWARNING);
    } else addMissing(windows,frame,tabs,{chosen.folder},0);
}

static BOOL CALLBACK collectExplorerFrame(HWND window, LPARAM context) {
    if (hasClass(window, L"CabinetWClass") && !GetPropW(window,excludedFrame))
        reinterpret_cast<std::vector<HWND>*>(context)->push_back(window);
    return TRUE;
}

static std::vector<HWND> explorerFrames() {
    std::vector<HWND> frames;
    EnumWindows(collectExplorerFrame, reinterpret_cast<LPARAM>(&frames));
    return frames;
}

// Out-of-context WinEvents are delivered to the thread that registered them.
// A separate Explorer process can become foreground before its window is
// visible. Clip it at that point, ahead of enumeration and COM registration.
// The worker takes ownership on the next scan or releases a stale preview.
struct ExplorerEvents {
    std::vector<HWND> frames, destroyed;
    std::unique_ptr<TransferWindow> preview;
    bool changed = false;
    bool newWindow = false;
};
static thread_local ExplorerEvents* observedEvents;

static void CALLBACK explorerEvent(HWINEVENTHOOK, DWORD event, HWND window,
                                   LONG object, LONG child, DWORD, DWORD) {
    if (!observedEvents || !window || child != CHILDID_SELF) return;
    if (GetPropW(window,excludedFrame)) return;
    if (event != EVENT_SYSTEM_FOREGROUND && object != OBJID_WINDOW) return;
    const auto& frames = observedEvents->frames;
    if (event==EVENT_OBJECT_DESTROY && std::find(frames.begin(),frames.end(),window)!=frames.end())
        observedEvents->destroyed.push_back(window);
    // A destroyed HWND may already have lost its class name.
    if (std::find(frames.begin(), frames.end(), window) != frames.end()) {
        observedEvents->changed = true;
    } else if (event!=EVENT_OBJECT_DESTROY && hasClass(window, L"CabinetWClass")) {
        if(independent(window)) {observedEvents->changed=true;return;}
        if(openFoldersInTabs && GetTickCount64()>=separateRequest.until &&
           !frames.empty() && !number(window,spaceTag) &&
           separateGesture() && SetPropW(window,independentFrame,window)) {
            separateUntil=0;
            RemovePropW(window,pendingSurface);
            observedEvents->changed=true;
            if(observedEvents->preview && observedEvents->preview->matches(window))
                observedEvents->preview.reset();
            return;
        }
        observedEvents->newWindow = true;
        observedEvents->changed = true;
        if (openFoldersInTabs && !observedEvents->preview && frames.size() == 1 &&
            (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_OBJECT_CREATE) &&
            !IsWindowVisible(window) && number(frames.front(),spaceTag) &&
            activeTab(frames.front()) && usableFrame(frames.front()))
            observedEvents->preview = std::make_unique<TransferWindow>(window);
    } else if (event != EVENT_SYSTEM_FOREGROUND &&
               (hasClass(window, L"ShellTabWindowClass") || hasClass(window, L"SHELLDLL_DefView")) &&
               hasClass(GetAncestor(window, GA_ROOT), L"CabinetWClass")) {
        observedEvents->changed = true;
    }
}

struct ProcessEvents {
    DWORD pid;
    HWINEVENTHOOK structure;
    HWINEVENTHOOK title;
    HANDLE process;
    void close() const {
        if (structure) UnhookWinEvent(structure);
        if (title) UnhookWinEvent(title);
        if (process) CloseHandle(process);
    }
};

// Explorer can host the desktop and folder windows in different processes.
// Keep hooks for a live folder host after its last window closes, so opening
// another window in the background is also detected.
static bool watchExplorerProcesses(std::vector<ProcessEvents>& hooks, DWORD shellPid,
                                   const std::vector<HWND>& frames) {
    std::vector<DWORD> owners;
    if (shellPid) owners.push_back(shellPid);
    for (HWND frame : frames) {
        DWORD pid = 0;
        GetWindowThreadProcessId(frame, &pid);
        if (pid && std::find(owners.begin(), owners.end(), pid) == owners.end()) owners.push_back(pid);
    }
    std::erase_if(hooks, [&](const auto& hook) {
        bool obsolete = hook.process ? WaitForSingleObject(hook.process, 0) == WAIT_OBJECT_0 :
            std::find(owners.begin(), owners.end(), hook.pid) == owners.end();
        if (obsolete) hook.close();
        return obsolete;
    });
    bool ready = true;
    for (auto pid : owners) {
        auto it = std::find_if(hooks.begin(), hooks.end(), [pid](const auto& h) { return h.pid == pid; });
        if (it == hooks.end()) {
            hooks.push_back({pid, nullptr, nullptr, OpenProcess(SYNCHRONIZE, FALSE, pid)});
            it = std::prev(hooks.end());
        }
        if (!it->structure) it->structure = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW,
            nullptr, explorerEvent, pid, 0, WINEVENT_OUTOFCONTEXT);
        if (!it->title) it->title = SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE,
            nullptr, explorerEvent, pid, 0, WINEVENT_OUTOFCONTEXT);
        if (!it->structure || !it->title) ready = false;
    }
    return ready;
}

// Measure one continuous background load. Never change the active tab's
// native progress indicator, or replace determinate progress.
struct IdleRing {
    ULONGLONG since{};
    bool quiet(ULONGLONG now,bool background,bool loading) {
        if (!background || !loading) { since=0; return false; }
        if (!since) since=now;
        return now-since>=1400;
    }
};

// Only the foreground workspace is a destination for external links.
// Other Explorer windows keep independent session state.
struct WorkspaceWindows {
    struct Window {
        Session state;
        TabJournal log;
        ViewMemory views;
    };
    std::vector<Window> others;
    Session& main;
    TabJournal& journal;
    ViewMemory& views;

    void focus(HWND h) {
        if (!h || h==main.lastFrame) return;
        for (auto& w:others) if (w.state.lastFrame==h) {
            std::swap(main,w.state);
            std::swap(journal,w.log);
            std::swap(views,w.views);
            return;
        }
    }
    void filter(std::vector<HWND>& frames) const {
        std::erase_if(frames,[&](HWND h) {
            return std::any_of(others.begin(),others.end(),[&](const auto& w){return w.state.lastFrame==h;});
        });
    }
    void attach(HWND h,bool restore) {
        if(independent(h)) {
            if(!activeTab(h) || main.lastFrame==h || std::any_of(others.begin(),others.end(),
               [h](const auto& w){return w.state.lastFrame==h;})) return;
            Session next({},false);
            next.filePath=main.filePath;
            next.workspace=separateSpace;
            // A split copy can navigate without changing the source pin.
            next.lastFrame=h;
            mark(h,spaceTag,separateSpace+1);
            mark(h,pinWanted,1|(tabShortcuts && showTabManagerButton?2:0)|(useWorkspaces && showWorkspacesButton?4:0));
            if(!main.lastFrame) {
                main=std::move(next);
                journal.reset();
                views={};
            } else others.push_back({std::move(next)});
            return;
        }
        auto id=number(h,spaceTag);
        if (!id || !activeTab(h) || h==main.lastFrame || id>100000001) return;
        if (std::any_of(others.begin(),others.end(),[&](const auto& w) {
            return w.state.lastFrame==h || w.state.workspace==id-1;
        })) return;
        if (main.lastFrame && main.workspace==id-1) return;
        DWORD slot{};
        auto paths=loadSession(workspaceFile(main.filePath,static_cast<unsigned>(id-1)).c_str(),slot);
        if (paths.empty() && main.workspace!=id-1) return;
        Session next(main.filePath,restore);
        next.lastFrame=h;
        next.workspace=static_cast<unsigned>(id-1);
        if (!paths.empty()) {
            next.pending=std::move(paths);
            next.savedIndex=slot;
            pinsFirst(next.pending,next.pins,next.savedIndex);
        }
        if (!main.lastFrame) main=std::move(next);
        else others.push_back({std::move(next)});
    }
    void closeGone(const std::vector<HWND>& frames,std::vector<HWND>& destroyed) {
        auto gone=[&](HWND h) {
            return h && (std::find(frames.begin(),frames.end(),h)==frames.end() ||
                         (!activeTab(h) && (!IsWindowVisible(h) || !IsWindow(h))));
        };
        // If two windows disappeared between scans, use their actual event order.
        for (auto it=destroyed.rbegin();it!=destroyed.rend();++it)
            if (gone(*it)) {focus(*it);break;}
        destroyed.clear();
        if (gone(main.lastFrame)) for (auto& w:others) {
            if (!gone(w.state.lastFrame)) {focus(w.state.lastFrame); break;}
        }
        std::erase_if(others,[&](Window& w) {
            if (!gone(w.state.lastFrame)) return false;
            w.state.closeWindow();
            recentLog.window(w.state.pending,w.state.savedIndex);
            return true;
        });
    }
    void update(IShellWindows* windows,const std::vector<HWND>& frames) {
        auto old=main.lastFrame;
        bool closing=old && !main.multiple && std::find(frames.begin(),frames.end(),old)==frames.end();
        if (closing) {
            main.closeWindow(std::none_of(others.begin(),others.end(),
                [](const auto& w){return w.state.workspace!=separateSpace;}));
            if (!main.pending.empty()) recentLog.window(main.pending,main.savedIndex);
            if(main.workspace==separateSpace) {
                main=Session(main.filePath,true);
                journal.reset();
                views={};
            } else main.clearWindow();
            main.restoreOnOpen=true;
        }
        main.tick(windows,frames);
        if (main.lastFrame && !main.multiple && !main.snapshot.empty() && !main.filePath.empty())
            mark(main.lastFrame,spaceTag,main.workspace+1);
        for (auto& w:others) {
            auto h=w.state.lastFrame;
            if (!h || !activeTab(h)) continue;
            if (main.workspace!=separateSpace && w.state.workspace!=separateSpace &&
                w.state.pins!=main.pins) {w.state.pins=main.pins;w.state.pinnedHandles.clear();}
            w.state.tick(windows,{h});
            syncPins(w.state);
            w.log.checkpoint(w.state,GetTickCount64());
            w.views.observe(windows,w.state);
        }
    }
};

static DWORD WINAPI run(void*) {
    DWORD shellPid = 0;
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 0;
    {
        std::vector<RecentFolder> cachedFolders;
        recentFolders = &cachedFolders;
        RestoreProbe probe;
        restoreProbe = &probe;
        ExplorerEvents events;
        observedEvents = &events;
        std::vector<ProcessEvents> hooks;
        // A new window can run in a separate Explorer process.
        auto foreground = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                          explorerEvent, 0, 0, WINEVENT_OUTOFCONTEXT);
        auto sizing=SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART,EVENT_SYSTEM_MOVESIZEEND,
                                    nullptr,SplitLayout::event,0,0,WINEVENT_OUTOFCONTEXT);
        events.frames = explorerFrames();
        WindowRouter router;
        // Keep observing every new top-level frame for routing. A frame
        // without any native tabs is not an open session, even if Windows
        // keeps its top-level HWND alive during shutdown.
        auto withoutTabs = [](HWND frame) { return !activeTab(frame); };
        Session session(sessionFilePath(),
                        std::all_of(events.frames.begin(), events.frames.end(), withoutTabs));
        ComPtr<IShellWindows> windows;
        MSG initialize{};
        PeekMessageW(&initialize, nullptr, 0, 0, PM_NOREMOVE);
        TabJournal journal;
        ViewMemory views;
        WorkspaceWindows desks{{},session,journal,views};
        recentLog.open(session.filePath);
        for (HWND h:events.frames) desks.attach(h,false);
        DirectLinks links;
        TabPicker picker;
        linkWorkspace=loadLinkWorkspace(session.filePath);
        picker.lookup=[&](unsigned id)->Session* {
            if(session.workspace==id && session.lastFrame) return &session;
            for(auto& w:desks.others) if(w.state.workspace==id && w.state.lastFrame) return &w.state;
            return nullptr;
        };
        picker.spaces.findSession=picker.workspacePane.findSession=picker.lookup;
        auto focusLinkTarget=[&] {
            if(!useWorkspaces || !openFoldersInTabs || linkWorkspace==UINT_MAX) return;
            auto target=picker.lookup(linkWorkspace);
            if(target && !target->multiple && !target->restoreOnOpen &&
                usableFrame(target->lastFrame)) desks.focus(target->lastFrame);
        };
        ShortcutThread shortcuts;
        ULONGLONG due = 0, audit = 0;
        ULONGLONG settleUntil = GetTickCount64() + 1100;
        while (!stopped(0)) {
            if (links.window) mark(links.window,L"ExplorerTabManager.Routing.1",openFoldersInTabs?2:1);
            desks.focus(GetForegroundWindow());
            MSG message;
            for (int i = 0; i < 64 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++i) {
                if (!message.hwnd && message.message == tabMessage) {
                    desks.focus(reinterpret_cast<HWND>(message.lParam));
                    if (router.pending.empty())
                        tabCommand(static_cast<UINT>(message.wParam), reinterpret_cast<HWND>(message.lParam),
                                   session, journal, picker, windows.Get());
                    due = 0;
                    if (message.wParam==TogglePin) settleUntil=GetTickCount64()+2200;
                } else if(!message.hwnd && message.message==folderClickMessage) {
                    POINT pt{static_cast<SHORT>(LOWORD(message.lParam)),static_cast<SHORT>(HIWORD(message.lParam))};
                    if(router.pending.empty()) clickedFolder(windows.Get(),reinterpret_cast<HWND>(message.wParam),pt);
                    due=0;
                } else if(!message.hwnd && message.message==transferMessage) {
                    auto child=reinterpret_cast<HWND>(message.lParam);
                    HWND frame=GetParent(child);
                    if(!frame || frame!=GetForegroundWindow() || !router.pending.empty() ||
                       !(number(frame,pinWanted)&pinMenuEnabled) || !hasTabSlot(frame,child)) continue;
                    desks.focus(frame);
                    auto pos=std::find(session.strip.begin(),session.strip.end(),child);
                    if(session.lastFrame!=frame || pos==session.strip.end() ||
                       session.strip.size()!=session.snapshot.size()) continue;
                    TabPicker command;
                    command.lookup=picker.lookup;
                    command.operation=message.wParam ? TabPicker::MoveRow : TabPicker::SplitRow;
                    if(message.wParam && message.wParam!=UINT_MAX) {
                        unsigned startup{};
                        auto catalog=readSpaces(session.filePath,startup);
                        for(const auto& space:catalog) if(space.id+1==message.wParam) {
                            command.destination=space.id;
                            command.destinationName=space.title;
                        }
                        if(command.destination==UINT_MAX) continue;
                    }
                    command.rows.push_back({Choice::Current,L"",session.snapshot[pos-session.strip.begin()],child});
                    command.chosen=0;
                    tabCommand(0,frame,session,journal,command,windows.Get());
                    due=0;
                    settleUntil=GetTickCount64()+2200;
                } else if (!message.hwnd && (message.message==pinTabMessage || message.message==unpinTabMessage)) {
                    auto frame=reinterpret_cast<HWND>(message.lParam);
                    auto target=reinterpret_cast<HWND>(message.wParam);
                    if (router.pending.empty() && frame && frame==GetForegroundWindow() &&
                        hasTabSlot(frame,target)) {
                        desks.focus(frame);
                        tabCommand(TogglePin,frame,session,journal,picker,windows.Get(),nullptr,target,
                                   message.message==pinTabMessage ? PinChange::Pin : PinChange::Unpin);
                        settleUntil=GetTickCount64()+2200;
                        due=0;
                    }
                } else if (!message.hwnd && message.message == tabMessage + 1) {
                    POINT pt{static_cast<SHORT>(LOWORD(message.lParam)), static_cast<SHORT>(HIWORD(message.lParam))};
                    if (router.pending.empty())
                        tabGesture(static_cast<UINT>(message.wParam), pt, GetForegroundWindow(), session,windows.Get());
                    due = 0;
                } else if (!picker.spaces.key(message) && !picker.key(message)) {
                    TranslateMessage(&message);
                    DispatchMessageW(&message);
                }
            }
            picker.finishPreferences();
            if (picker.optionsChanged) {
                if (links.window) mark(links.window,L"ExplorerTabManager.Routing.1",openFoldersInTabs?2:1);
                picker.optionsChanged=false;
                due=0;
                audit=0;
                settleUntil=GetTickCount64()+1200;
                if (picker.owner==session.lastFrame && !session.snapshot.empty() &&
                    session.snapshot.size()==session.strip.size() && session.activeIndex<session.strip.size()) {
                    openManager(picker.owner,session,journal,picker,session.strip,session.snapshot,session.activeIndex);
                }
            }
            if (picker.window && IsWindowVisible(picker.window) && picker.syncDeferred()) {
                if (picker.previewIndex>=0 || picker.workspacePage) picker.layout();
                else picker.filter();
            }
            for (auto editor:{&picker.spaces,&picker.workspacePane}) {
                if (editor->dialog.thread) {
                    if (WaitForSingleObject(editor->dialog.thread.get(),0)==WAIT_OBJECT_0)
                        desks.focus(editor->owner);
                    editor->finishTransfer(session);
                }
                if (!editor->submitted) continue;
                editor->submitted=false;
                editor->opened=false;
                if (editor->container && (!picker.workspacePage || !IsWindowVisible(editor->window))) continue;
                desks.focus(editor->owner);
                if (router.pending.empty() && usableFrame(editor->owner) && session.lastFrame==editor->owner) {
                    // Foreground transfer to another input queue can finish
                    // after SetForegroundWindow returns. Never force a second activation.
                    if(GetForegroundWindow()!=editor->owner && SetForegroundWindow(editor->owner)) {
                        auto until=GetTickCount64()+180;
                        while(GetForegroundWindow()!=editor->owner &&
                              GetTickCount64()<until && !stopped(8)) {}
                    }
                    tabCommand(0,editor->owner,session,journal,picker,windows.Get(),editor);
                }
                if(!editor->opened && usableFrame(editor->owner)) {
                    editor->page(SpacePanel::Browse,editor->result.index,
                                 L"Workspace saved. Select it to try opening it again.");
                }
                due=0;
                settleUntil=GetTickCount64()+1300;
            }
            if (picker.chosen >= 0) {
                desks.focus(picker.owner);
                if (router.pending.empty())
                    tabCommand(0, picker.owner, session, journal, picker, windows.Get());
                picker.chosen = -1;
                picker.operation=TabPicker::SwitchTo;
                if (IsWindowVisible(picker.window) && GetForegroundWindow()==picker.owner)
                    SetForegroundWindow(picker.window);
                due = 0;
                settleUntil=GetTickCount64()+1300;
            }
            auto now = GetTickCount64();
            if (!links.queue.empty()) {
                focusLinkTarget();
                auto frames = explorerFrames();
                desks.filter(frames);
                bool empty = frames.empty();
                std::erase_if(frames, withoutTabs);
                bool ready = windows && router.pending.empty() &&
                             (empty || (!frames.empty() && (!session.restoreOnOpen || session.attempts>=3) &&
                                        !session.shrinkAt && !session.snapshot.empty()));
                if (ready || now - links.queue.front().at > 1200) {
                    auto request = std::move(links.queue.front());
                    links.queue.erase(links.queue.begin());
                    if (linkPeer(request.reply, explorerFile())) {
                        if(request.detached) separateRequest={request.path,GetTickCount64()+5000};
                        bool ok = ready && frames.size() == 1 && frames.front() == session.lastFrame &&
                                  DirectLinks::handle(windows.Get(), frames.front(), session, request);
                        PostMessageW(request.reply, DirectLinks::completed, ok, 0);
                    }
                    // Let queued links run before a full scan of every open
                    // folder. New frames and other structural events still wake us.
                    now = GetTickCount64();
                    due = now + 100;
                    if (!links.queue.empty() && ready && !events.newWindow) continue;
                }
            }
            if (events.changed) {
                audit = 0;
                events.changed = false;
                settleUntil = now + 1100;
                const bool awaitingView = session.restoreOnOpen && !session.pending.empty();
                due = events.newWindow ? now : (std::min)(due, now + (awaitingView ? 12 : 65));
                events.newWindow = false;
            }
            if (now >= due) {
                DWORD currentShellPid = 0;
                GetWindowThreadProcessId(GetShellWindow(), &currentShellPid);
                if (currentShellPid != shellPid) {
                    // The tool can outlive Explorer and its COM server.
                    windows.Reset();
                    cachedFolders.clear();
                    audit = 0;
                    shellPid = currentShellPid;
                }
                auto previous = std::move(events.frames);
                events.frames = explorerFrames();
                // Enumeration can beat the asynchronous CREATE notification.
                if(openFoldersInTabs && !previous.empty() && GetTickCount64()>=separateRequest.until &&
                   separateGesture()) {
                    for(auto h:events.frames) {
                        if(number(h,spaceTag) || GetWindow(h,GW_OWNER) ||
                           std::find(previous.begin(),previous.end(),h)!=previous.end()) continue;
                        if(!SetPropW(h,independentFrame,h)) continue;
                        separateUntil=0;
                        RemovePropW(h,pendingSurface);
                        if(events.preview && events.preview->matches(h)) events.preview.reset();
                        break;
                    }
                }
                desks.closeGone(events.frames,events.destroyed);
                for (auto h:events.frames) {
                    if(independent(h)) {
                        desks.attach(h,false);
                        if(std::find(previous.begin(),previous.end(),h)==previous.end()) previous.push_back(h);
                        continue;
                    }
                    if (!number(h,spaceTag) || std::find(previous.begin(),previous.end(),h)!=previous.end()) continue;
                    desks.attach(h,true);
                    previous.push_back(h);
                }
                desks.focus(GetForegroundWindow());
                if(!router.pending.empty() || std::any_of(events.frames.begin(),events.frames.end(),
                    [&](HWND h){return !number(h,spaceTag) &&
                        std::find(previous.begin(),previous.end(),h)==previous.end();})) focusLinkTarget();
                auto visible=events.frames;
                desks.filter(visible);
                desks.filter(previous);
                bool hooksReady = watchExplorerProcesses(hooks, shellPid, events.frames);
                if (!windows && shellPid)
                    CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&windows));
                // A stable window needs only an HWND check between full scans.
                // Reconcile on every event, pending write and structural change.
                bool quiet = desks.others.empty() && windows && hooksReady && foreground && router.pending.empty() &&
                    !events.preview && previous == visible && visible.size() == 1 &&
                    session.lastFrame == visible.front() && !session.restoreOnOpen &&
                    !session.shrinkAt && !session.multiple && !journal.saveAt &&
                    now >= settleUntil && now < audit &&
                    session.activeIndex < session.strip.size() &&
                    activeTab(session.lastFrame) == session.strip[session.activeIndex] &&
                    tabCount(session.lastFrame) == session.strip.size();
                if (!quiet) audit = now + 12000;
                if (!quiet && windows && openFoldersInTabs) {
                    auto hosts = router.update(windows.Get(), previous, visible,
                                               session.lastFrame, session.strip, session.snapshot,
                                               std::move(events.preview));
                    // Avoid scanning all existing tabs between observations of
                    // the incoming folder. Snapshot after the transfer instead.
                    if (router.pending.empty() || !session.lastFrame ||
                        !activeTab(session.lastFrame) ||
                        (hosts.size()==1 && router.starting(hosts.front()) &&
                         (session.restoreOnOpen || session.snapshot.empty()))) {
                        std::erase_if(hosts, withoutTabs);
                        desks.update(windows.Get(), hosts);
                    }
                } else if (!quiet) {
                    events.preview.reset();
                    router.reset();
                    if (windows) {
                        auto hosts = visible;
                        std::erase_if(hosts, withoutTabs);
                        desks.update(windows.Get(), hosts);
                    }
                }
                if (((tabShortcuts && showTabManagerButton) || (useWorkspaces && showWorkspacesButton)) && visible.size()==1 &&
                    session.lastFrame==visible.front() && usableFrame(session.lastFrame) &&
                    !number(session.lastFrame,pinWanted))
                    mark(session.lastFrame,pinWanted,1|(tabShortcuts && showTabManagerButton?2:0)|(useWorkspaces && showWorkspacesButton?4:0));
                if (!quiet && router.pending.empty()) {
                    syncPins(session);
                    journal.checkpoint(session, GetTickCount64());
                    refreshManager(session,journal,picker);
                    views.observe(windows.Get(), session);
                }
                DWORD interval = visible.empty() ? 5000 : 3000;
                bool attaching=std::any_of(events.frames.begin(),events.frames.end(),[](HWND h) {
                    return independent(h) && !number(h,spaceTag) && activeTab(h);
                });
                if (!windows || !hooksReady || !foreground) interval = 350;
                if (visible.size() == 1 && now < settleUntil)
                    interval = session.snapshot.empty() ? 140 : 450;
                if (session.restoreOnOpen && !session.pending.empty() && visible.size() == 1 &&
                    (now < settleUntil || session.readyAt > now || session.retryAt > now))
                    interval = session.attempts ? 65 : 24;
                if (!router.pending.empty()) interval = router.pending.front().closingSince ? 24 : 8;
                for (const auto& w:desks.others) {
                    if (w.state.restoreOnOpen && w.state.attempts<3) interval=(std::min)(interval,64UL);
                    else if (w.log.saveAt || w.state.shrinkAt) interval=(std::min)(interval,360UL);
                }
                due = GetTickCount64() + (attaching ? 16 : interval);
                if (journal.saveAt > now && visible.size() == 1)
                    due = (std::min)(due, journal.saveAt);
                if (session.shrinkAt > now && visible.size() == 1)
                    due = (std::min)(due, session.shrinkAt);
                if (session.restoreOnOpen && !session.pending.empty() && visible.size() == 1) {
                    if (session.attempts && session.firstRead.empty()) due = GetTickCount64() + 40;
                    if (session.readyAt > now) due = session.readyAt;
                }
            }
            if (links.window) mark(links.window,catalogStamp,catalogRevision);
            recentLog.flush();
            now = GetTickCount64();
            DWORD timeout = now < due ? static_cast<DWORD>(due - now) : 0;
            if (!links.queue.empty() || picker.spaces.dialog.thread || picker.workspacePane.dialog.thread ||
                picker.transferPrefs.thread) timeout = (std::min)(timeout, 65UL);
            if (MsgWaitForMultipleObjectsEx(1, &stopEvent, timeout, QS_ALLINPUT,
                                            MWMO_INPUTAVAILABLE) == WAIT_FAILED) break;
        }
        SetEvent(stopEvent);
        recentLog.flush();
        recentFolders = nullptr;
        restoreProbe = nullptr;
        observedEvents = nullptr;
        if(sizing) UnhookWinEvent(sizing);
        SplitLayout::drag.finish();
        if (foreground) UnhookWinEvent(foreground);
        for (const auto& hook : hooks) hook.close();
    }
    CoUninitialize();
    return 0;
}

static bool accountAllowed(PCWSTR setting) {
    PCWSTR configuredSid = Wh_GetStringSetting(setting);
    bool allowed = configuredSid && !*configuredSid;
    PSID sid = nullptr;
    if (!allowed && configuredSid && ConvertStringSidToSidW(configuredSid, &sid)) {
        BOOL member = FALSE;
        allowed = CheckTokenMembership(nullptr, sid, &member) && member;
        LocalFree(sid);
    }
    if (configuredSid) Wh_FreeStringSetting(configuredSid);
    return allowed;
}

static DWORD WINAPI waitForAccountChange(void*) {
    WaitForSingleObject(stopEvent, INFINITE);
    return 0;
}

static bool observing;

static void loadTabSetting() {
    Preferences p;
    p.read();
    {
        std::lock_guard lock(bindingLock);
        activeBindings=p.keys;
        activeExclusions=p.rules;
    }
    autoSave=p.get(L"autoSave");
    keepHistory=p.get(L"keepHistory");
    tabShortcuts=Wh_GetIntSetting(L"tabShortcuts")!=0;
    tabKeys=p.get(L"tabShortcuts");
    showPinIcon=p.get(L"showPinIcon");
    showWorkspacesButton=p.get(L"showWorkspacesButton");
    showTabManagerButton=p.get(L"showTabManagerButton");
    useWorkspaces=p.get(L"useWorkspaces");
    onDemand=p.get(L"onDemand") && tabShortcuts;
    rememberView=p.get(L"rememberView");
    wheelSwitch=p.get(L"wheelSwitch");
    doubleClickClose=p.get(L"doubleClickClose");
    doubleClickUp=p.get(L"doubleClickUp");
    separateFileClick=p.get(L"separateFileClick");
    recentSwitch=p.get(L"recentSwitch");
    openFoldersInTabs=p.get(L"openFoldersInTabs") && accountAllowed(L"tabsAccountSid");
}

BOOL WhTool_ModInit() {
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent) return FALSE;
    observing = accountAllowed(L"accountSid");
    loadTabSetting();
    worker = CreateThread(nullptr, 0, observing ? run : waitForAccountChange, nullptr, 0, nullptr);
    if (!worker) CloseHandle(stopEvent);
    return worker != nullptr;
}

void WhTool_ModUninit() {
    SetEvent(stopEvent);
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
    CloseHandle(stopEvent);
}

void WhTool_ModSettingsChanged() {
    Preferences current;
    current.read();
    current.save();
    bool hadShortcuts=tabShortcuts;
    loadTabSetting();
    if (accountAllowed(L"accountSid") == observing && tabShortcuts==hadShortcuts) return;
    WhTool_ModUninit();
    if (!WhTool_ModInit()) ExitProcess(1);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The session manager runs in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

// Some callers ask the shell to open a folder through COM instead of
// launching an explorer.exe command. Only the process owning the temporary
// window can suppress its entire DWM surface (including the title bar).
// Keep surface handling in the separate folder server. A shared desktop
// only needs the tab controls on the folder frames that it actually owns.
#undef GetCurrentTime
// Windhawk 1.6.1 uses WINAPI after a lambda parameter list. Clang with
// -fms-extensions needs the attribute spelling there on 32-bit x86.
#pragma push_macro("WINAPI")
#undef WINAPI
#if defined(__i386__)
#define WINAPI __attribute__((stdcall))
#else
#define WINAPI
#endif
#include <windhawk_utils.h>
#pragma pop_macro("WINAPI")
#if defined(_M_X64)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>

#include <winrt/Microsoft.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Text.h>
#include <mutex>
#endif

namespace PinUI {
#if defined(_M_X64)
namespace xaml = winrt::Microsoft::UI::Xaml;
namespace ctl = xaml::Controls;
using Obj = winrt::Windows::Foundation::IInspectable;
using Tree = xaml::Media::VisualTreeHelper;
using Change = void*(WINAPI*)(void*, void*, void*, void*);
using Getter = HRESULT(WINAPI*)(void*, void**);
using Move = HRESULT(WINAPI*)(void*, void*, UINT);
static Change changed;
static void *controlTable, *itemTable, *modelTable;
static Getter modelOf;
static Move moveItem;
static std::atomic<bool> closing, enabled;
static std::mutex attachLock;
static constexpr PCWSTR ringVisible = L"ExplorerTabManager.Loading.1";
static constexpr LPARAM sampleRingsOnly=8, refreshCaptionOnly=9, checkCaptionOnly=10;
static constexpr PCWSTR ringPending=L"ExplorerTabManager.PendingRings.1";
static UINT syncMessage, clearMessage;
static void* WINAPI rootChanged(void*, void*, void*, void*);

static bool bind(HMODULE module) {
    // Only use ABI methods from a matching interface in this Explorer build.
    WindhawkUtils::SYMBOL_HOOK fileExplorerExtensionsDllHooks[] = {
        {{L"private: struct winrt::fire_and_forget __cdecl winrt::FileExplorerExtensions::implementation::FileExplorerTabItemControlVM::OnDpiChanged(struct winrt::Microsoft::UI::Xaml::XamlRoot,struct winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs)"}, &changed, rootChanged},
        {{L"const winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::FileExplorerTabControl,struct winrt::FileExplorerExtensions::IFileExplorerTabControl>::`vftable'"}, &controlTable},
        {{L"const winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::FileExplorerTabControlVM,struct winrt::FileExplorerExtensions::IFileExplorerTabControlVM>::`vftable'"}, &modelTable},
        {{L"const winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::FileExplorerTabItemControlVM,struct winrt::FileExplorerExtensions::IFileExplorerTabItemControlVM>::`vftable'"}, &itemTable},
        {{L"public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::FileExplorerTabControl,struct winrt::FileExplorerExtensions::IFileExplorerTabControl>::get_ViewModel(void * *)"}, &modelOf},
        {{L"public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::FileExplorerTabControlVM,struct winrt::FileExplorerExtensions::IFileExplorerTabControlVM>::MoveTabToPosition(void *,unsigned int)"}, &moveItem},
    };
    if (!WindhawkUtils::HookSymbols(module, fileExplorerExtensionsDllHooks,
                                    ARRAYSIZE(fileExplorerExtensionsDllHooks)) ||
        !changed || !modelOf || !moveItem || !controlTable || !modelTable || !itemTable)
        return false;
    return Wh_ApplyHookOperations() != FALSE;
}

// Query only interfaces advertised by the object. A mismatched projection
// must leave the tab alone, even if a type has the expected class name.
static Obj projected(const Obj& obj, void* table) {
    if (!obj || !table) return nullptr;
    auto match = [table](void* p) {return p && *static_cast<void**>(p) == table;};
    if (match(winrt::get_abi(obj))) return obj;
    auto raw = reinterpret_cast<::IInspectable*>(winrt::get_abi(obj));
    ULONG count{};
    IID* ids{};
    if (FAILED(raw->GetIids(&count,&ids)) || !ids) return nullptr;
    wil::unique_cotaskmem_ptr<IID> freeIds(ids);
    for (ULONG i = 0; i < count; ++i) {
        Obj candidate{nullptr};
        if (SUCCEEDED(raw->QueryInterface(ids[i],winrt::put_abi(candidate))) &&
            match(winrt::get_abi(candidate))) return candidate;
    }
    return nullptr;
}
static Obj get(const Obj& obj, Getter getter) {
    Obj value{nullptr};
    if (!obj || FAILED(getter(winrt::get_abi(obj),winrt::put_abi(value)))) return nullptr;
    return value;
}

struct Strip {
    ctl::TabView view{nullptr};
    Obj model{nullptr};
    bool find(const xaml::DependencyObject& obj, unsigned depth = 0) {
        if (!obj || depth > 18) return false;
        if (auto v = obj.try_as<ctl::TabView>()) {
            view = v;
            return true;
        }
        auto n = Tree::GetChildrenCount(obj);
        for (int i=0; i<n; ++i) {
            if (find(Tree::GetChild(obj,i),depth+1)) {
                if (!model) {
                    auto element = obj.try_as<xaml::FrameworkElement>();
                    if (element && winrt::get_class_name(element) == L"FileExplorerExtensions.FileExplorerTabControl") {
                        auto control = projected(element,controlTable);
                        model = projected(get(control,modelOf),modelTable);
                    }
                    if (!model && element) model = projected(element.DataContext(),modelTable);
                }
                return true;
            }
        }
        return false;
    }
    Obj at(unsigned i) const {
        auto list = view.TabItems();
        if (list && i < list.Size()) {
            auto item = list.GetAt(i);
            if (auto vm = projected(item,itemTable)) return vm;
            if (auto element = item.try_as<xaml::FrameworkElement>())
                if (auto vm = projected(element.DataContext(),itemTable)) return vm;
        }
        auto source = view.TabItemsSource();
        if (source) {
            auto items = source.try_as<xaml::Interop::IBindableVector>();
            if (items && i < items.Size()) return projected(items.GetAt(i),itemTable);
        }
        return nullptr;
    }
};

struct Decoration {
    winrt::weak_ref<ctl::TabViewItem> item;
    ctl::IconSource original{nullptr};
    ctl::FontIconSource pin{nullptr};
    bool closable{};
    void undo() noexcept {
        try {
            if (auto tab = item.get()) {
                if (pin && tab.IconSource() == pin) tab.IconSource(original);
                tab.IsClosable(closable);
            }
        } catch (...) {}
    }
};
// Reserve one button width in the existing AddButton column. The original
// button stays in its template, with its commands and focus behavior intact.
// Build the catalog on the Explorer helper thread. Opening a menu on the
// XAML thread never touches the file system or calls the session worker.
static std::mutex menuLock;
static std::shared_ptr<const SpaceList> menuSpaces;
static void refreshSpaces(HWND tool) {
    static HWND lastTool{};
    static size_t lastRevision{};
    auto revision=number(tool,catalogStamp);
    if (!tool || (tool==lastTool && revision==lastRevision)) return;
    auto file=sessionFilePath();
    if (file.empty()) return;
    unsigned startup{};
    auto list=readSpaces(file,startup);
    if (list.empty()) return;
    for (auto& entry:list) {
        DWORD slot{};
        auto source=workspaceFile(file,entry.id);
        entry.count=loadSession(source.c_str(),slot).size();
        if (!entry.count && entry.id==startup) entry.count=loadSession(file.c_str(),slot).size();
    }
    auto snapshot=std::make_shared<const SpaceList>(std::move(list));
    {std::lock_guard lock(menuLock);menuSpaces=std::move(snapshot);}
    lastTool=tool;
    lastRevision=revision;
    if(syncMessage) for(auto h:explorerFrames()){
        DWORD pid{};
        GetWindowThreadProcessId(h,&pid);
        if(pid==GetCurrentProcessId() && number(h,pinReady) && (number(h,pinWanted)&4))
            PostMessageW(h,syncMessage,0,0);
    }
}

static void dispatchTabAction(HWND frame,UINT action) noexcept {
    auto tool=FindWindowExW(HWND_MESSAGE,nullptr,DirectLinks::name,nullptr);
    if (!tool || !activeTab(frame)) return;
    DWORD pid{};
    auto tid=GetWindowThreadProcessId(tool,&pid);
    if (!tid) return;
    if (GetForegroundWindow()==frame && toolPeer(tool)) AllowSetForegroundWindow(pid);
    PostThreadMessageW(tid,tabMessage,action,reinterpret_cast<LPARAM>(frame));
}

// Explorer supplies a MenuFlyout in each TabViewItem template. Keep all of
// its entries and handlers. Create our command only when the menu is opened.
struct TabPinMenu {
    ctl::MenuFlyoutItem split{nullptr};
    ctl::MenuFlyoutSubItem move{nullptr};
    std::vector<std::pair<ctl::MenuFlyoutItem,winrt::event_token>> actions;
    void clearActions() noexcept {
        for(auto& [item,token]:actions) try {item.Click(token);} catch(...) {}
        actions.clear();
        try {
            if(auto m=menu.get()) {
                auto items=m.Items();
                uint32_t i{};
                if(split && items.IndexOf(split,i)) items.RemoveAt(i);
                if(move && items.IndexOf(move,i)) items.RemoveAt(i);
            }
        } catch(...) {}
        split=nullptr;
        move=nullptr;
    }
    void transfer(UINT destination) const {
        if(!current() || (destination && (number(child,pinRank) || pinned))) return;
        auto tool=FindWindowExW(HWND_MESSAGE,nullptr,DirectLinks::name,nullptr);
        if(!tool || !toolPeer(tool)) return;
        DWORD pid{};
        auto tid=GetWindowThreadProcessId(tool,&pid);
        if(!tid) return;
        if(GetForegroundWindow()==frame) AllowSetForegroundWindow(pid);
        PostThreadMessageW(tid,transferMessage,destination,reinterpret_cast<LPARAM>(child));
    }
    HWND frame{},child{};
    winrt::weak_ref<ctl::TabView> view;
    winrt::weak_ref<ctl::MenuFlyout> menu;
    ctl::MenuFlyoutItem command{nullptr};
    winrt::event_token opening{},clicked{};
    bool pinned{};

    ~TabPinMenu() {
        clearActions();
        try { if (auto m=menu.get(); m && opening.value) m.Opening(opening); } catch (...) {}
        try { if (command && clicked.value) command.Click(clicked); } catch (...) {}
        try {
            if (auto m=menu.get(); m && command) {
                uint32_t i{};
                auto items=m.Items();
                if (items.IndexOf(command,i)) items.RemoveAt(i);
            }
        } catch (...) {}
    }

    // Recheck at click time too. A tab can be dragged, replaced or closed
    // while the flyout is open. A folder name is not a unique tab identity.
    bool current() const {
        if (closing || !(number(frame,pinWanted)&pinMenuEnabled) || !hasTabSlot(frame,child))
            return false;
        auto index=number(child,pinSlot);
        auto strip=view.get();
        auto m=menu.get();
        if (!index || index>maxTabs || !strip || !m) return false;
        auto container=strip.ContainerFromIndex(static_cast<int>(index-1));
        auto tab=container ? container.try_as<ctl::TabViewItem>() : nullptr;
        if (!tab || tab.ContextFlyout()!=m) return false;
        auto target=m.Target();
        auto owner=target ? target.try_as<ctl::TabViewItem>() : nullptr;
        return !owner || owner==tab;
    }

    void invoke() const {
        if (!current() || pinned!=(number(child,pinRank)!=0)) return;
        auto tool=FindWindowExW(HWND_MESSAGE,nullptr,DirectLinks::name,nullptr);
        if (!tool || !toolPeer(tool)) return;
        auto tid=GetWindowThreadProcessId(tool,nullptr);
        if (tid) PostThreadMessageW(tid,pinned ? unpinTabMessage : pinTabMessage,
                                    reinterpret_cast<WPARAM>(child),reinterpret_cast<LPARAM>(frame));
    }

    void prepare(const std::weak_ptr<TabPinMenu>& weak) {
        clearActions();
        if (!current()) {
            if (command) command.Visibility(xaml::Visibility::Collapsed);
            return;
        }
        auto m=menu.get();
        if (!m) return;
        if (!command) {
            ctl::MenuFlyoutItem item;
            clicked=item.Click([weak](auto&&,auto&&) noexcept {
                try { if (auto self=weak.lock()) self->invoke(); } catch (...) {}
            });
            command=item;
        }
        const bool isPinned=number(child,pinRank)!=0;
        if (pinned!=isPinned || !command.Icon()) {
            ctl::FontIcon icon;
            icon.Glyph(isPinned ? L"\uE77A" : L"\uE718");
            icon.FontSize(16);
            command.Text(isPinned ? L"Unpin tab" : L"Pin tab");
            command.Icon(icon);
            pinned=isPinned;
        }
        uint32_t i{};
        auto items=m.Items();
        if (!items.IndexOf(command,i)) items.Append(command);
        if (command.Visibility()!=xaml::Visibility::Visible)
            command.Visibility(xaml::Visibility::Visible);
        auto action=[&](const std::wstring& title,UINT id) {
            ctl::MenuFlyoutItem item;
            item.Text(title);
            auto token=item.Click([weak,id](auto&&,auto&&) noexcept {
                try {if(auto self=weak.lock()) self->transfer(id);} catch(...) {}
            });
            actions.emplace_back(item,token);
            return item;
        };
        split=action(L"Open side by side",0);
        ctl::FontIcon icon;
        icon.Glyph(L"\uE8A9"); icon.FontSize(16); split.Icon(icon);
        items.Append(split);
        if(isPinned || view.get().TabItems().Size()<2) return;
        if(!(number(frame,pinWanted)&16)) return;
        std::shared_ptr<const SpaceList> entries;
        {std::lock_guard lock(menuLock); entries=menuSpaces;}
        if(!entries) return;
        move=ctl::MenuFlyoutSubItem();
        move.Text(L"Move to workspace");
        for(const auto& space:*entries) if(number(frame,spaceTag)!=space.id+1)
            move.Items().Append(action(space.title,space.id+1));
        if(entries->size()<maxTabs) move.Items().Append(action(L"New workspace",UINT_MAX));
        if(move.Items().Size()) items.Append(move);
    }

    static void sync(std::shared_ptr<TabPinMenu>& binding,HWND frame,HWND child,
                     const ctl::TabView& view,unsigned index) {
        auto container=view.ContainerFromIndex(index);
        auto tab=container ? container.try_as<ctl::TabViewItem>() : nullptr;
        auto flyout=tab ? tab.ContextFlyout() : nullptr;
        auto m=flyout ? flyout.try_as<ctl::MenuFlyout>() : nullptr;
        if (binding && m && binding->child==child && binding->menu.get()==m &&
            binding->view.get()==view) return;
        binding.reset();
        if (!m) return;
        auto entry=std::make_shared<TabPinMenu>();
        entry->frame=frame;
        entry->child=child;
        entry->view=winrt::make_weak(view);
        entry->menu=winrt::make_weak(m);
        entry->opening=m.Opening([weak=std::weak_ptr<TabPinMenu>(entry)](auto&&,auto&&) noexcept {
            try { if (auto self=weak.lock()) self->prepare(weak); } catch (...) {}
        });
        binding=std::move(entry);
    }
};

static auto lucideGeometry(const char* path) {
    namespace media=xaml::Media;
    media::PathGeometry geometry;
    contours(path,[&](auto p,auto end) {
        auto point=[](auto pair) {return winrt::Windows::Foundation::Point{(pair[0]-35)/4.8f,(pair[1]-35)/4.8f};};
        media::PathFigure shape;
        shape.StartPoint(point(p));
        shape.IsClosed(true);
        shape.IsFilled(true);
        media::PolyLineSegment lines;
        for(p+=2;p<end;p+=2) lines.Points().Append(point(p));
        shape.Segments().Append(lines);
        geometry.Figures().Append(shape);
    });
    return geometry;
}

struct WorkspaceFlyout {
    ctl::MenuFlyout menu{nullptr},context{nullptr};
    ctl::MenuFlyoutItem editItem{nullptr};
    winrt::event_token editToken{},opening{};
    struct Handler {ctl::MenuFlyoutItem item; winrt::event_token token;};
    std::vector<Handler> handlers;
    void clear() noexcept {
        for (auto& handler:handlers)
            try {handler.item.Click(handler.token);} catch (...) {}
        handlers.clear();
        try { if (menu) menu.Items().Clear(); } catch (...) {}
    }
    void detach() noexcept {
        try {if(editItem && editToken.value) editItem.Click(editToken);} catch (...) {}
        try {if(context) context.Hide();} catch (...) {}
        editToken={}; editItem=nullptr; context=nullptr;
        if (!menu) return;
        try {if (opening.value) menu.Opening(opening);} catch (...) {}
        opening={};
        try {menu.Hide();} catch (...) {}
        clear();
        menu=nullptr;
    }
    void rebuild(HWND frame) {
        clear();
        std::shared_ptr<const SpaceList> entries;
        {std::lock_guard lock(menuLock);entries=menuSpaces;}
        auto count=entries ? entries->size() : 0;
        handlers.reserve(count+3);
        auto item=[&](std::wstring title,PCWSTR glyph,UINT action,std::wstring hint=L"") {
            ctl::MenuFlyoutItem m;
            m.Text(title);
            if(auto path=vectorIcon(*glyph)) {
                ctl::PathIcon icon;
                icon.Data(lucideGeometry(path));
                m.Icon(icon);
            } else {
                ctl::FontIcon icon;
                icon.Glyph(glyph);
                icon.FontSize(16);
                m.Icon(icon);
            }
            if (!hint.empty()) m.KeyboardAcceleratorTextOverride(hint);
            xaml::Automation::AutomationProperties::SetName(m,hint.empty() ? title : title+L", "+hint);
            auto token=m.Click([frame,action](auto&&,auto&&) noexcept {
                if (action) dispatchTabAction(frame,action);
            });
            handlers.push_back({m,token});
            menu.Items().Append(m);
        };
        if (entries) for (const auto& space:*entries) {
            auto live=spaceWindow(space.id);
            bool current=number(frame,spaceTag)==space.id+1;
            auto n=live ? tabCount(live) : space.count;
            auto info=std::wstring(current?L"Current  ·  ":live?L"Open  ·  ":L"")+SpacePanel::countLabel(n);
            wchar_t glyph[]={workspaceGlyph(space.theme),0};
            item(space.title,current ? L"\uE73E" : glyph[0] ? glyph : live ? L"\uE8A7" : L"\uE8B7",
                 current?0u:PickWorkspace+space.id,info);
        }
        if (count) menu.Items().Append(ctl::MenuFlyoutSeparator{});
        item(L"Manage workspaces",L"\uE713",Spaces,count ? std::to_wstring(count) : L"");
        if (count<maxTabs) {
            item(L"New workspace",L"\uE710",BlankWorkspace);
            item(L"Create workspace with current tabs",L"\uE8C8",CopyWorkspace);
        }
    }
    void attach(HWND frame,const ctl::Button& b) {
        menu=ctl::MenuFlyout();
        menu.Placement(ctl::Primitives::FlyoutPlacementMode::BottomEdgeAlignedLeft);
        opening=menu.Opening([this,frame](auto&&,auto&&) noexcept {
            try {rebuild(frame);} catch (...) {clear();dispatchTabAction(frame,Spaces);}
        });
        b.Flyout(menu);
        context=ctl::MenuFlyout();
        editItem=ctl::MenuFlyoutItem();
        editItem.Text(L"Edit workspace");
        ctl::FontIcon pencil;
        pencil.Glyph(L"\uE70F");
        pencil.FontSize(16);
        editItem.Icon(pencil);
        editToken=editItem.Click([frame](auto&&,auto&&) noexcept {
            dispatchTabAction(frame,EditWorkspace);
        });
        context.Items().Append(editItem);
        b.ContextFlyout(context);
    }
};

struct CaptionTint {
    HWND tintedFrame{};
    COLORREF oldCaption=0xffffffff,appliedCaption{};
    int oldBackdrop=-1;
    // DWM supports setting the caption color even on builds that reject reads.
    static constexpr auto backdropAttribute=static_cast<DWMWINDOWATTRIBUTE>(38); // DWMWA_SYSTEMBACKDROP_TYPE
    static constexpr int solidBackdrop=1; // DWMSBT_NONE
    bool refreshPending=false;
    bool verifyNext=false;
    void refreshTint(bool force) {
        auto h=tintedFrame;
        if(!h || IsIconic(h)) return;
        bool retry=verifyNext;
        verifyNext=force;
        int mode{};
        if(SUCCEEDED(DwmGetWindowAttribute(h,backdropAttribute,&mode,sizeof(mode))) &&
           mode!=solidBackdrop &&
           SUCCEEDED(DwmSetWindowAttribute(h,backdropAttribute,&solidBackdrop,sizeof(solidBackdrop)))) {
            if(oldBackdrop<0) oldBackdrop=mode;
            force=true;
        }
        // Explorer can recreate its non-client surface after the XAML strip
        // is already visible. Set the caption last, after changing backdrop.
        COLORREF actual{};
        auto read=DwmGetWindowAttribute(h,DWMWA_CAPTION_COLOR,&actual,sizeof(actual));
        if(force || (SUCCEEDED(read) ? actual!=appliedCaption : retry))
            DwmSetWindowAttribute(h,DWMWA_CAPTION_COLOR,&appliedCaption,sizeof(appliedCaption));
    }
};

struct ManagerButton : CaptionTint {
    WorkspaceFlyout flyout;
    ULONGLONG appearance=0;
    std::wstring caption;
    ctl::Border backdrop{nullptr};
    static Space appearanceFor(HWND h) {
        auto tag=number(h,spaceTag);
        std::shared_ptr<const SpaceList> snapshot;
        {std::lock_guard lock(menuLock);snapshot=menuSpaces;}
        if(snapshot) for(const auto& space:*snapshot)
            if(space.id+1==tag || (!tag && snapshot->size()==1)) return space;
        return {};
    }
    void restoreTint() noexcept {
        try {
            if(auto grid=parent.get();grid && backdrop) {
                uint32_t index{};
                auto children=grid.Children();
                if(children.IndexOf(backdrop,index)) children.RemoveAt(index);
            }
        } catch (...) {}
        if(tintedFrame && IsWindow(tintedFrame)) {
            COLORREF now{};
            auto read=DwmGetWindowAttribute(tintedFrame,DWMWA_CAPTION_COLOR,&now,sizeof(now));
            if(read==E_INVALIDARG || (SUCCEEDED(read) && now==appliedCaption))
                DwmSetWindowAttribute(tintedFrame,DWMWA_CAPTION_COLOR,&oldCaption,sizeof(oldCaption));
            int mode{};
            if(oldBackdrop>=0 && SUCCEEDED(DwmGetWindowAttribute(tintedFrame,backdropAttribute,&mode,sizeof(mode))) &&
               mode==solidBackdrop)
                DwmSetWindowAttribute(tintedFrame,backdropAttribute,&oldBackdrop,sizeof(oldBackdrop));
        }
        oldBackdrop=-1;
        refreshPending=false;
        tintedFrame=nullptr;
        backdrop=nullptr;
        caption.clear();
        appearance=0;
    }
    static COLORREF stripColor(const ctl::Grid& grid,unsigned theme) {
        bool dark=grid.ActualTheme()==xaml::ElementTheme::Dark;
        auto mix=[dark](int c)->BYTE{return BYTE(dark?8+c*32/100:177+c*30/100);};
        return RGB(mix(GetRValue(theme)),mix(GetGValue(theme)),mix(GetBValue(theme)));
    }
    void tint(HWND frame,const ctl::Grid& grid,const ctl::Button& b,unsigned theme) {
        if(!(theme&tintBit)) return;
        HIGHCONTRASTW hc{sizeof(hc)};
        if(SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0) && (hc.dwFlags&HCF_HIGHCONTRASTON)) return;
        bool dark=grid.ActualTheme()==xaml::ElementTheme::Dark;
        auto rgb=stripColor(grid,theme);
        auto red=GetRValue(rgb),green=GetGValue(rgb),blue=GetBValue(rgb);
        using Brush=xaml::Media::SolidColorBrush;
        // The native caption buttons are composited underneath the tab strip.
        // Leave their hit area and pixels entirely to Explorer.
        backdrop=ctl::Border();
        backdrop.IsHitTestVisible(false);
        backdrop.Background(Brush(winrt::Windows::UI::Color{255,red,green,blue}));
        ctl::Grid::SetColumnSpan(backdrop,grid.ColumnDefinitions().Size());
        ctl::Grid::SetRow(backdrop,ctl::Grid::GetRow(b));
        backdrop.Margin({0,0,142,0});
        grid.Children().InsertAt(0,backdrop);
        b.Background(Brush(winrt::Windows::UI::Color{BYTE(dark?32:22),BYTE(dark?255:0),BYTE(dark?255:0),BYTE(dark?255:0)}));
        appliedCaption=RGB(red,green,blue);
        COLORREF saved{};
        auto read=DwmGetWindowAttribute(frame,DWMWA_CAPTION_COLOR,&saved,sizeof(saved));
        oldCaption=SUCCEEDED(read) ? saved : 0xffffffffu;
        tintedFrame=frame;
        refreshTint(true);
    }
    ctl::Button button{nullptr};
    winrt::weak_ref<ctl::Grid> parent;
    winrt::weak_ref<xaml::FrameworkElement> anchor;
    xaml::Thickness oldMargin{}, reserved{};
    winrt::event_token clicked{};
    static ctl::Button plus(const xaml::DependencyObject& node, int depth=0) {
        if (!node || depth>8) return nullptr;
        if (auto b=node.try_as<ctl::Button>(); b && b.Name()==L"AddButton") return b;
        if (node.try_as<ctl::TabViewItem>()) return nullptr;
        int count=Tree::GetChildrenCount(node);
        for (int i=count-1;i>=0;--i) {
            if (auto found=plus(Tree::GetChild(node,i),depth+1)) return found;
        }
        return nullptr;
    }
    void remove() noexcept {
        restoreTint();
        if (!button) return;
        if (flyout.menu) {
            flyout.detach();
            try { button.ContextFlyout(nullptr); button.Flyout(nullptr); } catch (...) {}
        }
        try { if (clicked.value) button.Click(clicked); } catch (...) {}
        clicked={};
        try {
            if (auto grid=parent.get()) {
                uint32_t slot{};
                auto children=grid.Children();
                if (children.IndexOf(button,slot)) children.RemoveAt(slot);
            }
        } catch (...) {}
        try {
            if (auto host=anchor.get(); host && host.Margin().Left==reserved.Left && host.Margin().Right==reserved.Right)
                host.Margin(oldMargin);
        } catch (...) {}
        button=nullptr;
        parent={};
        anchor={};
    }
    ~ManagerButton() { remove(); }
    // Keep the icon centered in the native 32 x 24 hit target.
    static auto workspaceIcon(const ctl::Button& add) {
        namespace media=xaml::Media;
        xaml::Shapes::Path icon;
        media::PathGeometry geometry;
        // Scale the original outline around its visual center in DIPs.
        auto point=[](float x,float y) {
            return winrt::Windows::Foundation::Point{9+(x-7)*1.32f,9+(y-6.75f)*1.32f};
        };
        auto panel=[&](float x,float y,bool front) {
            media::PathFigure shape;
            shape.StartPoint(point(x,y+6.5f));
            shape.IsClosed(false);
            shape.IsFilled(false);
            auto line=[&](float dx,float dy) {
                media::LineSegment edge;
                edge.Point(point(x+dx,y+dy));
                shape.Segments().Append(edge);
            };
            auto corner=[&](float cx,float cy,float dx,float dy) {
                media::QuadraticBezierSegment curve;
                curve.Point1(point(x+cx,y+cy));
                curve.Point2(point(x+dx,y+dy));
                shape.Segments().Append(curve);
            };
            line(0,1.2f);
            corner(0,0.3f,1,0);
            line(6,-1.5f);
            corner(7,-1.8f,7,-0.7f);
            if (front) {
                line(7,5);
                corner(7,6,6,6.3f);
                line(1,7.8f);
                corner(0,8.1f,0,6.5f);
                shape.IsClosed(true);
            }
            geometry.Figures().Append(shape);
        };
        panel(1.0f,2.3f,false);
        panel(3.5f,3.6f,false);
        panel(6.0f,5.0f,true);
        icon.Data(geometry);
        icon.Width(18);
        icon.Height(18);
        icon.HorizontalAlignment(xaml::HorizontalAlignment::Center);
        icon.VerticalAlignment(xaml::VerticalAlignment::Center);
        icon.Stroke(add.Foreground());
        icon.StrokeThickness(1.41);
        icon.StrokeStartLineCap(media::PenLineCap::Round);
        icon.StrokeEndLineCap(media::PenLineCap::Round);
        icon.IsHitTestVisible(false);
        return icon;
    }
    static double fillWorkspace(const ctl::Button& b,const ctl::Button& add,const Space& style) {
        double buttonWidth=32;
        if (!workspaceGlyph(style.theme) && (style.title.empty() || (style.theme&compactBit))) b.Content(workspaceIcon(add));
        else {
            ctl::StackPanel stack;
            stack.Orientation(ctl::Orientation::Horizontal);
            stack.Spacing(7);
            if(auto path=vectorIcon(workspaceGlyph(style.theme))) {
                xaml::Shapes::Path icon;
                icon.Data(lucideGeometry(path));
                icon.Fill(add.Foreground());
                icon.Width(18);
                icon.Height(18);
                icon.IsHitTestVisible(false);
                stack.Children().Append(icon);
            } else if(auto code=workspaceGlyph(style.theme)) {
                ctl::FontIcon icon;
                icon.Glyph(winrt::hstring(&code,1));
                icon.FontFamily(xaml::Media::FontFamily(L"Segoe Fluent Icons"));
                icon.FontSize(15);
                stack.Children().Append(icon);
            } else stack.Children().Append(workspaceIcon(add));
            if(!(style.theme&compactBit) && !style.title.empty()){
                ctl::TextBlock text;
                text.FontFamily(xaml::Media::FontFamily(L"Segoe UI"));
                text.Text(style.title);
                text.FontSize(12);
                text.MaxWidth(116);
                text.TextTrimming(xaml::TextTrimming::CharacterEllipsis);
                text.VerticalAlignment(xaml::VerticalAlignment::Center);
                stack.Children().Append(text);
                stack.Measure({160,24});
                buttonWidth=std::clamp(double(stack.DesiredSize().Width)+18,56.0,158.0);
            }
            b.Content(stack);
            b.CornerRadius({5,5,5,5});
        }
        return buttonWidth;
    }
    void update(HWND frame,const ctl::TabView& view,bool enabled,bool left=false) {
        if (!enabled) { remove(); return; }
        auto style=left ? appearanceFor(frame) : Space{};
        if(left) style.theme=displayedTheme(frame,style.theme,&style.title);
        bool attached=button && parent.get() && anchor.get() && button.XamlRoot()==view.XamlRoot();
        if(left && attached && !((appearance^style.theme)&colorMask) &&
           (caption!=style.title || appearance!=style.theme)) {
            // Keep the existing button, context menu and DWM tint during preview.
            auto host=anchor.get();
            auto add=plus(view);
            if(host && add && host.Margin().Left==reserved.Left) {
                double width=fillWorkspace(button,add,style);
                if(width!=button.Width()) {
                    button.Width(width);
                    reserved.Left=oldMargin.Left+width+4;
                    host.Margin(reserved);
                }
                appearance=style.theme;
                caption=style.title;
                return;
            }
        }
        if (attached && caption==style.title && !((appearance^style.theme)&~colorMask)) {
            if(appearance==style.theme) return;
            if(left && backdrop && tintedFrame==frame && (style.theme&tintBit)) {
                auto rgb=stripColor(parent.get(),style.theme);
                backdrop.Background(xaml::Media::SolidColorBrush(winrt::Windows::UI::Color{
                    255,GetRValue(rgb),GetGValue(rgb),GetBValue(rgb)}));
                appliedCaption=rgb;
                refreshTint(true);
                appearance=style.theme;
                return;
            }
        }
        remove();
        auto add=plus(view);
        if (!add) return;
        xaml::FrameworkElement host=add;
        auto container=Tree::GetParent(host);
        for (int level=0;container && !container.try_as<ctl::Grid>() && level<4;++level) {
            host=container.try_as<xaml::FrameworkElement>();
            if (!host) return;
            container=Tree::GetParent(host);
        }
        auto grid=container ? container.try_as<ctl::Grid>() : nullptr;
        if (!grid || ctl::Grid::GetColumn(host)!=2 || grid.ColumnDefinitions().Size()<3) return;
        double bottom=host.Margin().Bottom;
        if (auto border=host.try_as<ctl::Border>()) bottom+=border.Padding().Bottom;
        if (left) {
            host=nullptr;
            for (auto child:grid.Children()) {
                auto item=child.try_as<xaml::FrameworkElement>();
                if (item && ctl::Grid::GetColumn(item)==0 && item.Name()==L"LeftContentPresenter") {
                    host=item;
                    break;
                }
            }
            if (!host) return;
        }
        ctl::Button b;
        auto id=left ? L"ExplorerTabManagerSpaces" : L"ExplorerTabManagerManager";
        b.Name(id);
        b.Style(add.Style());
        double buttonWidth=32;
        if (left) {
            b.Padding({0,0,0,0});
            b.HorizontalContentAlignment(xaml::HorizontalAlignment::Center);
            b.VerticalContentAlignment(xaml::VerticalAlignment::Center);
            buttonWidth=fillWorkspace(b,add,style);
        } else b.Content(winrt::box_value(L"\uE8FD"));
        b.Width(buttonWidth);
        b.Height(24);
        b.IsTabStop(true);
        b.HorizontalAlignment(left ? xaml::HorizontalAlignment::Left : xaml::HorizontalAlignment::Right);
        b.VerticalAlignment(xaml::VerticalAlignment::Bottom);
        xaml::Automation::AutomationProperties::SetName(b,left ? L"Workspaces" : L"Tab manager");
        xaml::Automation::AutomationProperties::SetAutomationId(b,id);
        ctl::ToolTipService::SetToolTip(b,winrt::box_value(winrt::hstring(
            left ? L"Workspaces" : L"Tab manager")));
        ctl::Grid::SetColumn(b,ctl::Grid::GetColumn(host));
        ctl::Grid::SetRow(b,ctl::Grid::GetRow(host));
        oldMargin=host.Margin();
        reserved=oldMargin;
        if (left) reserved.Left+=buttonWidth+4;
        else reserved.Right+=34;
        b.Margin({left ? 4.0 : 0.0,0,left ? 0.0 : oldMargin.Right,bottom});
        parent=winrt::make_weak(grid);
        anchor=winrt::make_weak(host);
        button=b;
        appearance=style.theme;
        caption=style.title;
        try {
            if (left) {
                tint(frame,grid,b,appearance);
                try {flyout.attach(frame,b);} catch (...) {flyout.detach();}
            }
            if (!flyout.menu) clicked=b.Click([frame,left](auto&&,auto&&) noexcept {
                dispatchTabAction(frame,left ? Spaces : FindTab);
            });
            host.Margin(reserved);
            grid.Children().Append(b);
        } catch (...) {remove(); throw;}
    }
};

// Only decorate the ProgressRing inside a tab. Leave Explorer's own
// IsActive, content visibility, progress value and folder load untouched.
using Preview=xaml::Hosting::ElementCompositionPreview;
namespace comp=winrt::Microsoft::UI::Composition;

struct BackgroundRing {
    winrt::weak_ref<ctl::ProgressRing> control;
    IdleRing delay;
    comp::Visual marker{nullptr},content{nullptr};
    winrt::weak_ref<ctl::AnimatedVisualPlayer> paused;
    static ctl::AnimatedVisualPlayer player(const xaml::DependencyObject& node,int depth=0) {
        if (!node || depth>6) return nullptr;
        if (auto p=node.try_as<ctl::AnimatedVisualPlayer>()) return p;
        int n=Tree::GetChildrenCount(node);
        for (int i=0;i<n;++i)
            if (auto p=player(Tree::GetChild(node,i),depth+1)) return p;
        return nullptr;
    }
    void undo() noexcept {
        if (!marker) return;
        try {
            if (auto ring=control.get(); ring && Preview::GetElementChildVisual(ring)==marker)
                Preview::SetElementChildVisual(ring,nullptr);
        } catch (...) {}
        try { if (content && content.Opacity()==0) content.Opacity(1); } catch (...) {}
        try {
            auto ring=control.get();
            if (auto p=paused.get(); p && ring && ring.IsActive()) p.Resume();
        } catch (...) {}
        paused={};
        content=nullptr;
        marker=nullptr;
    }
    ~BackgroundRing(){undo();}
    void show(const ctl::ProgressRing& ring) {
        if (marker || Preview::GetElementChildVisual(ring) || !Tree::GetChildrenCount(ring)) return;
        auto root=Tree::GetChild(ring,0).try_as<xaml::UIElement>();
        if (!root) return;
        auto original=Preview::GetElementVisual(root);
        if (!original || original.Opacity()!=1) return;
        auto compositor=original.Compositor();
        float w=static_cast<float>(ring.ActualWidth()),h=static_cast<float>(ring.ActualHeight());
        if (w<5 || h<5 || w>36 || h>36) return;
        auto geometry=compositor.CreateEllipseGeometry();
        geometry.Center({w/2,h/2});
        geometry.Radius({2.5f,2.5f});
        auto shape=compositor.CreateSpriteShape(geometry);
        auto brush=ring.Foreground().try_as<xaml::Media::SolidColorBrush>();
        auto color=brush ? brush.Color() : winrt::Windows::UI::Color{255,80,158,222};
        shape.FillBrush(compositor.CreateColorBrush(color));
        auto dot=compositor.CreateShapeVisual();
        dot.Size({w,h});
        dot.Shapes().Append(shape);
        content=original;
        marker=dot;
        try {
            Preview::SetElementChildVisual(ring,dot);
            original.Opacity(0);
            if (auto p=player(root); p && p.IsPlaying()) {
                paused=winrt::make_weak(p);
                p.Pause();
            }
        } catch (...) { undo(); }
    }
};

struct State {
    ManagerButton manager,spaces;
    std::vector<std::shared_ptr<TabPinMenu>> pinMenus;
    ULONGLONG nextRingCheck=0;
    std::vector<HWND> sampledTabs;
    HWND sampledActive{};
    winrt::weak_ref<ctl::TabView> sampledView;
    std::vector<std::unique_ptr<BackgroundRing>> rings;
    static ctl::ProgressRing loading(const xaml::DependencyObject& node,int depth=0) {
        if (!node || depth>18) return nullptr;
        auto element=node.try_as<xaml::UIElement>();
        if (element && element.Visibility()!=xaml::Visibility::Visible) return nullptr;
        if (auto ring=node.try_as<ctl::ProgressRing>()) {
            if (ring.IsActive() && ring.IsIndeterminate() && ring.ActualWidth()>0 && ring.ActualHeight()>0)
                return ring;
            return nullptr;
        }
        int children=Tree::GetChildrenCount(node);
        for (int i=0;i<children;++i)
            if (auto r=loading(Tree::GetChild(node,i),depth+1)) return r;
        return nullptr;
    }
    bool sampleRings(HWND h,bool followUp) {
        auto view=sampledView.get();
        if (!view || sampledTabs.empty() || tabCount(h)!=sampledTabs.size()) {
            rings.clear();
            mark(h,ringPending,0);
            return false;
        }
        auto selected=static_cast<size_t>(view.SelectedIndex());
        if (selected>=sampledTabs.size() || sampledTabs[selected]!=activeTab(h)) {
            rings.clear();
            mark(h,ringPending,0);
            return false;
        }
        rings.resize(sampledTabs.size());
        auto now=GetTickCount64();
        bool pending=false;
        for (unsigned i=0;i<sampledTabs.size();++i) {
            auto tab=sampledTabs[i];
            auto& item=rings[i];
            if (followUp && !item) continue;
            if (!hasTabSlot(h,tab) || number(tab,pinSlot)!=i+1) {item.reset();continue;}
            try {
                auto ring=loading(view.ContainerFromIndex(i));
                if (!ring || i==selected) item.reset();
                else {
                    if (item && item->control.get()!=ring) item.reset();
                    if (!item) {
                        item=std::make_unique<BackgroundRing>();
                        item->control=winrt::make_weak(ring);
                    }
                    if (item->delay.quiet(now,i!=selected,ring.IsActive())) item->show(ring);
                    pending=true;
                }
            } catch (...) { item.reset(); }
            mark(tab,ringVisible,item ? (item->marker ? 2 : 1) : 0);
        }
        mark(h,ringPending,pending);
        return true;
    }
    winrt::weak_ref<xaml::XamlRoot> root;
    std::vector<Decoration> decorations;
    HHOOK keyFilter{};
    bool updating = false, detach = false;
    // A drag can change the visual order without changing ShellWindows.
    // Remember identities, never the text of a possibly duplicated tab.
    struct Link { HWND child; winrt::weak_ref<Obj> model; };
    std::vector<Link> links;
    ~State() {
        if (keyFilter) UnhookWindowsHookEx(keyFilter);
        for (auto& d : decorations) d.undo();
    }
    // Only suppress Close Tab keystrokes on the Explorer UI thread. Alt+F4
    // and the frame's own Close button must still close the whole window.
    static LRESULT CALLBACK key(int code, WPARAM w, LPARAM l) {
        if (code == HC_ACTION && w == PM_REMOVE && l && !closing) {
            auto msg = reinterpret_cast<MSG*>(l);
            if (msg->message == WM_KEYDOWN && (msg->wParam == 'W' || msg->wParam == VK_F4) &&
                (GetKeyState(VK_CONTROL) & 0x8000) && !(GetKeyState(VK_MENU) & 0x8000) &&
                !(GetKeyState(VK_SHIFT) & 0x8000)) {
                auto h = GetAncestor(msg->hwnd,GA_ROOT);
                if (h && hasClass(h,L"CabinetWClass") && GetForegroundWindow() == h &&
                    number(activeTab(h),pinMarked)) msg->message = WM_NULL;
            }
        }
        return CallNextHookEx(nullptr,code,w,l);
    }

    bool sync(HWND h, unsigned count, bool showIcon, bool showButton, bool showSpaces) {
        if (count == 0 || count > maxTabs || count != tabCount(h)) return false;
        auto x = root.get();
        if (!x) return false;
        Strip strip;
        mark(h,pinStatus,11);
        if (!strip.find(x.Content()) || !strip.view) return false;
        try { manager.update(h,strip.view,showButton); }
        catch (...) { manager.remove(); }
        try { spaces.update(h,strip.view,showSpaces,true); }
        catch (...) { spaces.remove(); }
        mark(h,pinStatus,12);
        if (!strip.model) strip.model = projected(strip.view.DataContext(),modelTable);
        if (!strip.model) return false;
        mark(h,pinStatus,13);
        auto selected = strip.view.SelectedIndex();
        auto active = activeTab(h);
        if (selected < 0 || static_cast<unsigned>(selected) >= count || !active) return false;
        std::vector<HWND> handles(count);
        for (HWND c = nullptr; (c = FindWindowExW(h,c,L"ShellTabWindowClass",nullptr));) {
            if (!hasTabSlot(h,c)) continue;
            auto index = number(c,pinSlot);
            if (!index || index > count || handles[index-1]) return false;
            handles[index-1] = c;
        }
        if (std::find(handles.begin(),handles.end(),nullptr) != handles.end()) return false;
        mark(h,pinStatus,14);
        std::vector<Link> next;
        std::vector<Obj> models;
        for (unsigned i=0; i<count; ++i) {
            auto model=strip.at(i);
            if (!model) return false;
            models.push_back(model);
        }
        if (!links.empty()) {
            std::vector<std::pair<Obj, HWND>> previous;
            for (auto& link:links)
                if (auto vm=link.model.get()) previous.emplace_back(projected(vm,itemTable),link.child);
            auto free = handles;
            std::vector<HWND> visual(count);
            for (unsigned i=0; i<count; ++i) {
                auto match=std::find_if(previous.begin(),previous.end(),
                    [&](auto& p){return winrt::get_abi(p.first)==winrt::get_abi(models[i]);});
                if (match==previous.end()) continue;
                auto old=std::find(free.begin(),free.end(),match->second);
                if (old==free.end()) continue;
                visual[i]=*old;
                free.erase(old);
            }
            auto fresh=free.begin();
            for (auto& child:visual) if (!child) child=*fresh++;
            if (visual[selected]==active) handles=std::move(visual);
        }
        if (handles[selected] != active) return false;
        for (unsigned i=0; i<count; ++i) {
            next.push_back({handles[i],winrt::make_weak(models[i])});
            mark(handles[i],pinSlot,i+1);
        }
        links=std::move(next);
        const auto before = handles;
        std::stable_sort(handles.begin(),handles.end(),[](HWND a,HWND b){
            auto rankA = number(a,pinRank), rankB = number(b,pinRank);
            return rankA && (!rankB || rankA < rankB);
        });
        auto current = before;
        // Reorder the Explorer view model, not just its XAML children.
        // Verify the item after each move. A failure never closes a view.
        for (unsigned i=0; i<count && number(handles[i],pinRank); ++i) {
            auto where = std::find(current.begin(),current.end(),handles[i]);
            auto from = static_cast<unsigned>(where-current.begin());
            mark(h,pinStatus,15);
            auto vm = strip.at(from);
            if (!vm) return false;
            if (from == i) continue;
            mark(h,pinStatus,16);
            if (FAILED(moveItem(winrt::get_abi(strip.model),winrt::get_abi(vm),i))) return false;
            mark(h,pinStatus,17);
            if (strip.at(i) != vm) return false;
            std::rotate(current.begin()+i,where,where+1);
            for (unsigned j=i;j<=from;++j) mark(current[j],pinSlot,j+1);
        }
        mark(h,pinStatus,18);
        if (before!=current) {
            strip.view.UpdateLayout();
            // Explorer can select the last item moved, including a different
            // pin that shifts left when the current tab is unpinned.
            auto index=std::find(current.begin(),current.end(),active)-current.begin();
            if (activeTab(h)!=active && hasTabSlot(h,active) && tabCount(h)==count)
                SendMessageW(h,WM_COMMAND,selectTabByIndexCommand,index+1);
        }
        std::vector<ctl::TabViewItem> items;
        for (unsigned i=0;i<count && number(handles[i],pinRank);++i) {
            auto obj = strip.view.ContainerFromIndex(i);
            auto tab = obj ? obj.try_as<ctl::TabViewItem>() : nullptr;
            if (!tab) return false;
            items.push_back(tab);
        }
        mark(h,pinStatus,19);
        std::erase_if(decorations,[&](Decoration& d){
            auto tab = d.item.get();
            if (tab && std::find(items.begin(),items.end(),tab)!=items.end()) return false;
            d.undo();
            return true;
        });
        for (auto& tab : items) {
            auto it = std::find_if(decorations.begin(),decorations.end(),
                                   [&](auto& d){return d.item.get()==tab;});
            if (it == decorations.end()) {
                ctl::FontIconSource pin;
                pin.Glyph(L"\uE718");
                pin.FontFamily(xaml::Media::FontFamily(L"Segoe Fluent Icons"));
                pin.FontSize(15);
                decorations.push_back({winrt::make_weak(tab),tab.IconSource(),pin,tab.IsClosable()});
                it = std::prev(decorations.end());
            }
            // Keep protection and order independent of the visual preference.
            auto icon=tab.IconSource();
            if (icon!=it->pin) it->original=icon;
            if (showIcon && icon!=it->pin) tab.IconSource(it->pin);
            if (!showIcon && icon==it->pin) tab.IconSource(it->original);
            if (tab.IsClosable()) tab.IsClosable(false);
        }
        if (!items.empty() && !keyFilter)
            keyFilter = SetWindowsHookExW(WH_GETMESSAGE,key,nullptr,GetCurrentThreadId());
        if (items.empty() && keyFilter) {
            UnhookWindowsHookEx(keyFilter);
            keyFilter = nullptr;
        }
        for (unsigned i=0;i<count;++i) mark(handles[i],pinMarked,i<items.size());
        if (number(h,pinWanted)&pinMenuEnabled) {
            pinMenus.resize(count);
            for (unsigned i=0;i<count;++i) {
                try { TabPinMenu::sync(pinMenus[i],h,handles[i],strip.view,i); }
                catch (...) { pinMenus[i].reset(); }
            }
        } else pinMenus.clear();
        bool changed=sampledTabs!=handles;
        if (changed) rings.clear();
        if (changed || sampledActive!=active || GetTickCount64()>=nextRingCheck) {
            sampledActive=active;
            sampledView=winrt::make_weak(strip.view);
            sampledTabs=handles;
            nextRingCheck=GetTickCount64()+(changed ? 450 : 2500);
            sampleRings(h,false);
        }
        mark(h,pinStatus,showIcon ? 20 : 21);
        return true;
    }
};

static LRESULT CALLBACK handler(HWND h, UINT msg, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    auto state = reinterpret_cast<State*>(data);
    if (msg == WM_NCDESTROY || msg == clearMessage) {
        RemoveWindowSubclass(h,handler,id);
        RemovePropW(h,pinReady);
        RemovePropW(h,ringPending);
        RemovePropW(h,pinStatus);
        for (HWND c=nullptr;(c=FindWindowExW(h,c,L"ShellTabWindowClass",nullptr));) {
            RemovePropW(c,pinMarked);
            RemovePropW(c,ringVisible);
        }
        if (state->updating) state->detach=true;
        else delete state;
        if (msg == clearMessage) return 0;
    } else if ((msg==WM_NCACTIVATE || msg==WM_EXITSIZEMOVE || msg==WM_DPICHANGED ||
                msg==WM_THEMECHANGED || msg==WM_DWMCOMPOSITIONCHANGED ||
                (msg==WM_SIZE && w!=SIZE_MINIMIZED)) && !closing &&
               state->spaces.tintedFrame==h && !state->spaces.refreshPending) {
        state->spaces.refreshPending=PostMessageW(h,syncMessage,0,refreshCaptionOnly)!=FALSE;
    } else if (msg==syncMessage && !w && (l==refreshCaptionOnly || l==checkCaptionOnly)) {
        if(l==refreshCaptionOnly) state->spaces.refreshPending=false;
        if(!closing && state->spaces.tintedFrame==h && !state->updating)
            state->spaces.refreshTint(l==refreshCaptionOnly);
        return 0;
    } else if (msg==syncMessage && !w && l==sampleRingsOnly && !closing && !state->updating) {
        state->updating=true;
        bool ok=false;
        try { ok=state->sampleRings(h,true); } catch (...) {}
        state->updating=false;
        if (state->detach) delete state;
        return ok;
    } else if (msg==syncMessage && !w && !closing && !state->updating) {
        // Show the manager without waiting for the next full session scan.
        if (!(number(h,pinWanted)&6)) return 0;
        state->updating=true;
        try {
            auto x=state->root.get();
            Strip strip;
            if (x && strip.find(x.Content()) && strip.view) {
                auto mode=number(h,pinWanted);
                state->manager.update(h,strip.view,mode&2);
                state->spaces.update(h,strip.view,mode&4,true);
            }
        } catch (...) {}
        state->updating=false;
        if (state->detach) delete state;
        return 0;
    } else if (msg == syncMessage && !closing && !state->updating) {
        state->updating = true;
        bool ok = false;
        try {ok = state->sync(h,static_cast<unsigned>(w),!(l&1),(l&2)!=0,(l&4)!=0);}
        catch (...) {mark(h,pinStatus,100+number(h,pinStatus)%100);}
        state->updating = false;
        if (state->detach) delete state;
        return ok;
    }
    return DefSubclassProc(h,msg,w,l);
}

static void* WINAPI rootChanged(void* self,void* result,void* sender,void* args) {
    xaml::XamlRoot root{nullptr};
    if (!closing && sender) try {
        Obj obj{nullptr};
        winrt::copy_from_abi(obj,*static_cast<void**>(sender));
        if (obj) root = obj.try_as<xaml::XamlRoot>();
    } catch (...) {}
    auto ret = changed(self,result,sender,args);
    if (root && !closing) try {
        auto env=root.ContentIslandEnvironment();
        if (!env) return ret;
        auto h=GetAncestor(reinterpret_cast<HWND>(env.AppWindowId().Value),GA_ROOT);
        if (!h || GetWindowThreadProcessId(h,nullptr)!=GetCurrentThreadId() ||
            !hasClass(h,L"CabinetWClass") || !number(h,pinWanted)) return ret;
        std::lock_guard lock(attachLock);
        if (closing) return ret;
        DWORD_PTR data{};
        if (GetWindowSubclass(h,handler,1,&data)) {
            reinterpret_cast<State*>(data)->root=winrt::make_weak(root);
        } else {
            auto state=std::make_unique<State>();
            state->root=winrt::make_weak(root);
            if (!SetWindowSubclass(h,handler,1,reinterpret_cast<DWORD_PTR>(state.get()))) return ret;
            state.release();
            mark(h,pinStatus,10);
            mark(h,pinReady,1);
            if (number(h,pinWanted)&6) PostMessageW(h,syncMessage,0,0);
        }
    } catch (...) {}
    return ret;
}

// Re-evaluate the tab strip after layout. Restoring the original size
// immediately keeps the user's Explorer layout unchanged.
static void discover(HWND frame) {
    if (IsIconic(frame) || !usableFrame(frame)) return;
    for (HWND site=nullptr; (site=FindWindowExW(frame,site,
            L"Microsoft.UI.Content.DesktopChildSiteBridge",nullptr));) {
        RECT bounds{};
        if (!IsWindowVisible(site) || !GetWindowRect(site,&bounds) || IsRectEmpty(&bounds)) continue;
        int width=bounds.right-bounds.left,height=bounds.bottom-bounds.top;
        constexpr UINT flags=SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_ASYNCWINDOWPOS;
        if (SetWindowPos(site,nullptr,0,0,width-1,height,flags)) {
            // Let XAML observe the layout before restoring it. Back-to-back
            // async requests can be coalesced into a no-op by the compositor.
            Sleep(45);
            RECT now{};
            if (GetWindowRect(site,&now) && now.right-now.left==width-1 &&
                now.bottom-now.top==height && GetParent(site)==frame)
                SetWindowPos(site,nullptr,0,0,width,height,flags);
        }
    }
}
static void poll() {
    if (closing || !nativeStripAvailable()) return;
    static bool tried;
    for (auto h:explorerFrames()) {
        DWORD pid{};
        if (!GetWindowThreadProcessId(h,&pid) || pid!=GetCurrentProcessId() ||
            !number(h,pinWanted)) continue;
        if (number(h,pinReady)) {
            if ((number(h,pinWanted)&4) && !IsIconic(h) && IsWindowVisible(h))
                PostMessageW(h,syncMessage,0,checkCaptionOnly);
            // Follow only the confirmed loading controls on this process's
            // XAML thread. No browser queries or extra directory refreshes.
            if (number(h,ringPending) && !IsIconic(h)) PostMessageW(h,syncMessage,0,sampleRingsOnly);
            continue;
        }
        if (!tried) {
            auto dll=GetModuleHandleW(L"FileExplorerExtensions.dll");
            if (!dll) continue;
            syncMessage=pinSync();
            clearMessage=RegisterWindowMessageW(L"ExplorerTabManager.ClearPins.2");
            tried=true;
            mark(h,pinStatus,1);
            enabled=syncMessage && clearMessage && bind(dll);
        }
        if (!enabled) {mark(h,pinStatus,2);continue;}
        auto status=number(h,pinStatus);
        if (status<3 || status>7) status=3;
        if (status<7 && !IsIconic(h)) {
            mark(h,pinStatus,status+1);
            discover(h);
        }
    }
}
static void shutdown() {
    {
        std::lock_guard lock(attachLock);
        closing = true;
    }
    if (!clearMessage) return;
    for (HWND h=nullptr;(h=FindWindowExW(nullptr,h,L"CabinetWClass",nullptr));) {
        DWORD pid{};
        if (GetWindowThreadProcessId(h,&pid) && pid==GetCurrentProcessId() && number(h,pinReady))
            SendMessageW(h,clearMessage,0,0);
    }
}
#else
static void poll() {}
static void shutdown() {}
#endif
} // namespace PinUI


// Attach a single command to Explorer's standard title-bar menu. The tool
// already handles FindTab on its own message thread, including all checks
// for foreground, independent windows, transfers and pending restores.
struct TabMenu {
    static constexpr UINT commandId=0x7E60; // System commands reserve the low four bits.
    static constexpr ULONG_PTR tag=0x45544D41;
    HWND attached{};

    static bool belongs(HMENU menu) {
        MENUITEMINFOW info{sizeof(info)};
        info.fMask=MIIM_DATA;
        return menu && GetMenuItemInfoW(menu,commandId,FALSE,&info) && info.dwItemData==tag;
    }
    static void add(HMENU menu) {
        if (!menu || GetMenuState(menu,commandId,MF_BYCOMMAND)!=UINT_MAX ||
            GetMenuState(menu,SC_CLOSE,MF_BYCOMMAND)==UINT_MAX) return;
        wchar_t label[]=L"Tab manager";
        MENUITEMINFOW item{sizeof(item)};
        item.fMask=MIIM_ID|MIIM_STRING|MIIM_DATA;
        item.wID=commandId;
        item.dwTypeData=label;
        item.dwItemData=tag;
        InsertMenuItemW(menu,SC_CLOSE,FALSE,&item);
    }
    static LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM w,LPARAM l,DWORD_PTR) {
        if (msg==WM_INITMENUPOPUP && HIWORD(l)) {
            auto result=DefSubclassProc(h,msg,w,l);
            auto menu=reinterpret_cast<HMENU>(w);
            if (tabShortcuts && menu==GetSystemMenu(h,FALSE)) add(menu);
            return result;
        }
        if (msg==WM_SYSCOMMAND && (w&0xFFF0)==commandId && belongs(GetSystemMenu(h,FALSE))) {
            auto tool=FindWindowExW(HWND_MESSAGE,nullptr,DirectLinks::name,nullptr);
            if (tool && tabShortcuts && GetForegroundWindow()==h && activeTab(h)) {
                auto tid=GetWindowThreadProcessId(tool,nullptr);
                if (tid) PostThreadMessageW(tid,tabMessage,FindTab,reinterpret_cast<LPARAM>(h));
            }
            return 0;
        }
        return DefSubclassProc(h,msg,w,l);
    }
    static bool local(HWND h) {
        DWORD pid=0;
        return h && GetWindowThreadProcessId(h,&pid) && pid==GetCurrentProcessId() &&
               hasClass(h,L"CabinetWClass");
    }
    void detach() {
        if (local(attached)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(attached,proc);
            auto menu=GetSystemMenu(attached,FALSE);
            if (belongs(menu)) RemoveMenu(menu,commandId,MF_BYCOMMAND);
        }
        attached=nullptr;
    }
    void update() {
        if (!tabShortcuts) {detach(); return;}
        if (local(attached) && !GetPropW(attached,excludedFrame)) return;
        detach();
        auto h=GetForegroundWindow();
        if (!local(h) || GetPropW(h,excludedFrame) || !usableFrame(h) || !activeTab(h)) {
            auto frames=explorerFrames();
            if (frames.size()!=1 || !local(frames.front()) || !usableFrame(frames.front()) ||
                !activeTab(frames.front())) return;
            h=frames.front();
        }
        if (WindhawkUtils::SetWindowSubclassFromAnyThread(h,proc,0)) attached=h;
    }
};

struct FolderServer {
    struct Pending {
        HWND frame, host, tool;
        ULONGLONG until;
    };
    static inline thread_local FolderServer* self{};
    static inline HANDLE stop{}, thread{};
    static inline bool sharedDesktop{};
    std::vector<HWND> known;
    std::vector<Pending> pending;

    static bool ours(HWND frame) {
        DWORD pid = 0;
        return GetWindowThreadProcessId(frame, &pid) && pid == GetCurrentProcessId() &&
               hasClass(frame, L"CabinetWClass");
    }
    static void CALLBACK notify(HWINEVENTHOOK, DWORD event, HWND frame, LONG object,
                                LONG child, DWORD, DWORD) {
        if (!self || !frame || child || object != OBJID_WINDOW) return;
        if (event == EVENT_OBJECT_DESTROY) {
            std::erase(self->known, frame);
            std::erase_if(self->pending, [frame](const Pending& p) { return p.frame == frame; });
            return;
        }
        if (!ours(frame) || std::find(self->known.begin(), self->known.end(), frame) != self->known.end())
            return;
        self->known.push_back(frame);
        if (!openFoldersInTabs || independent(frame) || GetWindow(frame, GW_OWNER) || IsIconic(frame) ||
            (GetWindowLongPtrW(frame, GWL_EXSTYLE) & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) ||
            tabCount(frame) > 1) return;
        auto tool = FindWindowExW(HWND_MESSAGE, nullptr, DirectLinks::name, nullptr);
        if (!tool || !toolPeer(tool)) return;
        HWND host = nullptr;
        for (HWND other = FindWindowExW(nullptr, nullptr, L"CabinetWClass", nullptr); other;
             other = FindWindowExW(nullptr, other, L"CabinetWClass", nullptr)) {
            if (other != frame && number(other,spaceTag) && !independent(other) && activeTab(other) && usableFrame(other)) {
                host = other;
                break;
            }
        }
        DWORD flags{};
        if (!host || FAILED(DwmGetWindowAttribute(frame, DWMWA_CLOAKED, &flags, sizeof(flags))) ||
            flags || !SetPropW(frame, pendingSurface, host)) return;
        disableTransitions(frame, TRUE);
        BOOL cloak = TRUE;
        if (FAILED(DwmSetWindowAttribute(frame, DWMWA_CLOAK, &cloak, sizeof(cloak)))) {
            RemovePropW(frame, pendingSurface);
            disableTransitions(frame, FALSE);
            return;
        }
        self->pending.push_back({frame, host, tool, GetTickCount64() + routeTimeoutMs + closeTimeoutMs});
    }

    void release(bool all) {
        std::erase_if(pending, [all](const Pending& p) {
            if (!ours(p.frame)) return true;
            if (!all && !independent(p.frame) && openFoldersInTabs && GetTickCount64() < p.until && IsWindow(p.tool) &&
                GetPropW(p.frame, pendingSurface) == p.host && activeTab(p.host) &&
                tabCount(p.frame) <= 1) return false;
            BOOL cloak = FALSE;
            if (FAILED(DwmSetWindowAttribute(p.frame, DWMWA_CLOAK, &cloak, sizeof(cloak))) && !all)
                return false;
            RemovePropW(p.frame, pendingSurface);
            disableTransitions(p.frame, FALSE);
            return true;
        });
    }
    static void updateControls(TabMenu& menu, HWND tool) {
#if defined(_M_X64)
        PinUI::refreshSpaces(tool);
#endif
        menu.update();
        PinUI::poll();
    }

    // No launch interception or window hiding in the desktop process.
    // Don't load symbols or enumerate tabs for another process's windows.
    static DWORD WINAPI watchDesktop(void*) {
        TabMenu menu;
        do {
            auto shell=GetShellWindow();
            DWORD owner{};
            if (!shell || !GetWindowThreadProcessId(shell,&owner)) continue;
            if (owner!=GetCurrentProcessId()) break;
            HWND frame=nullptr;
            while ((frame=FindWindowExW(nullptr,frame,L"CabinetWClass",nullptr))) {
                if (ours(frame)) break;
            }
            if (!frame) {
                menu.detach();
                continue;
            }
            auto tool=FindWindowExW(HWND_MESSAGE,nullptr,DirectLinks::name,nullptr);
            if (tool && toolPeer(tool)) updateControls(menu,tool);
            else menu.detach();
        } while (WaitForSingleObject(stop,500)==WAIT_TIMEOUT);
        menu.detach();
        return 0;
    }

    static DWORD WINAPI watch(void*) {
        ULONGLONG nextPinCheck=0;
        FolderServer state;
        TabMenu menu;
        self = &state;
        auto pid = GetCurrentProcessId();
        auto focus = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                    notify, pid, 0, WINEVENT_OUTOFCONTEXT);
        auto creation = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_DESTROY, nullptr,
                                       notify, pid, 0, WINEVENT_OUTOFCONTEXT);
        for (auto frame : explorerFrames())
            if (ours(frame) && IsWindowVisible(frame)) state.known.push_back(frame);
        while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
            state.release(false);
            if (GetTickCount64()>=nextPinCheck) {
                auto tool=FindWindowExW(HWND_MESSAGE,nullptr,DirectLinks::name,nullptr);
                if (auto mode=number(tool,L"ExplorerTabManager.Routing.1"))
                    openFoldersInTabs=mode==2 && accountAllowed(L"tabsAccountSid") && accountAllowed(L"accountSid");
                updateControls(menu,tool);
                nextPinCheck=GetTickCount64()+450;
            }
            DWORD delay = state.pending.empty() ? 600 : 40;
            if (MsgWaitForMultipleObjectsEx(1, &stop, delay, QS_ALLINPUT, MWMO_INPUTAVAILABLE)
                == WAIT_FAILED) break;
        }
        if (creation) UnhookWinEvent(creation);
        if (focus) UnhookWinEvent(focus);
        menu.detach();
        state.release(true);
        self = nullptr;
        return 0;
    }

    static BOOL start(FolderHost host) {
        if (!accountAllowed(L"accountSid") || !accountAllowed(L"tabsAccountSid") ||
            (!Wh_GetIntSetting(L"openFoldersInTabs") && !Wh_GetIntSetting(L"tabShortcuts") && !Wh_GetIntSetting(L"useWorkspaces"))) return FALSE;
        sharedDesktop=host==FolderHost::Desktop;
        Preferences p; p.read();
        openFoldersInTabs = p.get(L"openFoldersInTabs");
        tabShortcuts = Wh_GetIntSetting(L"tabShortcuts") != 0;
        stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!stop) return FALSE;
        return TRUE;
    }
    // A symbol lookup can apply hook operations. Keep the entire worker
    // inside the interval allowed by the Windhawk lifecycle callbacks.
    static void afterInit() {
        if (!stop) return;
        thread = CreateThread(nullptr, 0, sharedDesktop ? watchDesktop : watch, nullptr, 0, nullptr);
        if (!thread) {
            CloseHandle(stop);
            stop = nullptr;
        }
    }
    static void shutdown() {
        if (!stop) return;
        if (!thread) {
            CloseHandle(stop);
            stop = nullptr;
            return;
        }
        SetEvent(stop);
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
        CloseHandle(stop);
        stop = nullptr;
        thread = nullptr;
    }
};

// A command-line Explorer instance can hand a folder to the existing tool
// before creating any UI. Never replace the desktop shell, a running
// window, a COM server or a launch with unrecognized arguments.
static bool explorerLauncher;
static FolderCommand launchFolder;
using Startup = int(WINAPI*)();
static Startup explorerStartup;

static int WINAPI openFolderLink() {
    if (DirectLinks::forward(launchFolder)) return 0;
    return explorerStartup();
}

static BOOL initFolderLauncher() {
    if (!accountAllowed(L"accountSid") || !accountAllowed(L"tabsAccountSid")) return FALSE;
    DWORD shellPid{};
    if (auto shell=GetShellWindow()) GetWindowThreadProcessId(shell,&shellPid);
    int count = 0;
    auto args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) return FALSE;
    bool server = count == 3 && !_wcsnicmp(args[1], L"/factory,{", 10) &&
                  !_wcsicmp(args[2], L"-Embedding");
    auto host=folderHost(shellPid,GetCurrentProcessId(),server,count);
    if (host==FolderHost::None && shellPid) launchFolder = folderCommand(count, args);
    LocalFree(args);
    // Windhawk can reload Explorer before the tool has recreated its
    // message window. The long-lived shell server waits for each request.
    if (host!=FolderHost::None) return FolderServer::start(host);
    if (!shellPid || launchFolder.path.empty()) return FALSE;
    if (!FindWindowExW(HWND_MESSAGE,nullptr,DirectLinks::name,nullptr)) return FALSE;
    Preferences p;
    p.read();
    if (!p.get(L"openFoldersInTabs")) return FALSE;
    auto requestPath = launchFolder.path;
    if (launchFolder.select) {
        auto pos = requestPath.find_last_of(L'\\');
        requestPath.resize(pos == 2 ? 3 : pos);
    }
    if (matchesExclusion(requestPath,p.rules)) return FALSE;
    auto frames = explorerFrames();
    if (frames.size()>1 && std::all_of(frames.begin(),frames.end(),[](HWND h){return number(h,spaceTag)>0;}))
        frames.resize(1);
    if (frames.size() != 1 || !usableFrame(frames.front()) || !activeTab(frames.front())) return FALSE;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(frames.front(), &pid) || pid == GetCurrentProcessId()) return FALSE;
    // Windhawk may also initialize a mod in processes that are already
    // running. Only a new folder launcher can use this startup callback.
    FILETIME created{}, exited{}, kernel{}, user{}, now{};
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user)) return FALSE;
    GetSystemTimeAsFileTime(&now);
    auto ticks = [](FILETIME t) { return (static_cast<ULONGLONG>(t.dwHighDateTime) << 32) | t.dwLowDateTime; };
    if (ticks(now) - ticks(created) > 50000000ULL) return FALSE;
    auto image = reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr));
    auto dos = reinterpret_cast<IMAGE_DOS_HEADER*>(image);
    auto headers = reinterpret_cast<IMAGE_NT_HEADERS*>(image + dos->e_lfanew);
    auto entry = image + headers->OptionalHeader.AddressOfEntryPoint;
    return Wh_SetFunctionHook(entry, reinterpret_cast<void*>(openFolderLink),
                              reinterpret_cast<void**>(&explorerStartup));
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    wchar_t process[MAX_PATH]{};
    auto n = GetModuleFileNameW(nullptr, process, ARRAYSIZE(process));
    if (!n || n >= ARRAYSIZE(process)) return FALSE;
    if (equalPath(process, explorerFile())) {
        explorerLauncher = true;
        return initFolderLauncher();
    }
    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (explorerLauncher) {
        FolderServer::afterInit();
        return;
    }
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (explorerLauncher) {
        tabShortcuts = Wh_GetIntSetting(L"tabShortcuts") && accountAllowed(L"accountSid") &&
                       accountAllowed(L"tabsAccountSid");
        Preferences p; p.read();
        openFoldersInTabs = p.get(L"openFoldersInTabs") && accountAllowed(L"accountSid") &&
                            accountAllowed(L"tabsAccountSid");
        return;
    }
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModBeforeUninit() {
    if (explorerLauncher) {
        FolderServer::shutdown();
        PinUI::shutdown();
    }
}

void Wh_ModUninit() {
    if (explorerLauncher) return;
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    CloseHandle(g_toolModProcessMutex);
    ExitProcess(0);
}

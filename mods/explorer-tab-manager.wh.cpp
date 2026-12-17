// ==WindhawkMod==
// @id              explorer-tab-manager
// @name            Explorer Tab Manager
// @description     Find, pin and reopen File Explorer tabs. Keep each project in its own workspace.
// @version         1.0.1
// @author          Maxxwell Quinn
// @github          https://github.com/MXXQN
// @license         MIT
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -fms-extensions -lole32 -loleaut32 -lshell32 -luuid -ladvapi32 -lcrypt32 -ldwmapi -lgdi32 -luxtheme -lcomctl32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Tab Manager

Open a folder link twice and Explorer takes you back to the same tab.
It stays where you left it. When you reopen Explorer, your active folder
loads first and the other tabs follow in the background.

![Tab manager showing four sample folders](https://raw.githubusercontent.com/MXXQN/explorer-tab-manager/c3df904d48b38d0e9c5fa2c78600734fb1747ed3/screenshots/tab-manager.png)

## Try it

1. Press **Ctrl+Shift+A** to search your open tabs. Click a result to
   switch folders. The panel stays open so you can switch again.
2. Right-click a tab in Explorer and choose **Pin tab** or **Unpin tab**.
   You can also press **Ctrl+Shift+P** for the current tab.
3. Press **Ctrl+Shift+Space** and choose **Create with current tabs**.
   Name your workspace. Keep several projects open in separate windows.
   The last workspace you close comes back next time.

## Features

- **Open tabs**. Search by name or path. Right-click a result to pin,
  unpin, close, open a separate window or create a desktop shortcut.
- **Workspaces**. Create, rename, export and import groups of tabs.
  A new workspace starts with Home and your pins. A copy starts with
  your open tabs.
- **Recently closed**. Press **Ctrl+Shift+T** to reopen a tab or window.
  Up to 200 entries survive restarts. Clear today, the last 7 or 30 days,
  or the entire list.
- **Recovery**. Preview a saved session and add only the missing folders.
  Keep up to five recovery points and a separate emergency copy.
- **On demand**. Optionally open just the active folder and your pins.
  Load other folders when you need them or retry unavailable locations.
- **Navigation**. Go back within a tab, remember a selected item and
  scroll position, or press **Ctrl+Alt+N** to open a separate window.
- **Settings**. Scroll over the tab strip to switch tabs, double-click to
  close the selected tab or use Ctrl+Tab to switch between recent tabs.
  These gestures and shortcuts are optional. You can also exclude folders
  from single-window mode.
- **Keyboard shortcuts**. Change or clear individual shortcuts and reset
  them to their defaults. If another app uses a shortcut, pick a new one.

## Settings and shortcuts

Windhawk sets the defaults for all users. Changes in Tab manager apply
only to your Windows account and take priority over those defaults.
Use Reset in Tab manager to go back to the Windhawk defaults.

Create desktop shortcut saves a normal Windows folder shortcut. It stays
on your desktop and opens the folder even if you remove this mod.

## Compatibility

Requires Windows 11 File Explorer with native tabs and Windhawk.
No companion app is required. Disable other session savers and window
routers before enabling this mod, including
[Explorer Tab Memory Saver](https://windhawk.net/mods/explorer-tab-memory).
The two mods store sessions separately.

On compatible x64 systems, use the Workspaces button on the left and
the Tab manager button next to **+**. You can pin a background tab
without switching to it, even if both buttons and the pin icon are hidden.
Pinned tabs stay on the left and resist accidental closing.
These controls require a compatible Explorer process and matching symbols.
Native tab strip integration is disabled on builds below 26300.
You can still use keyboard shortcuts and save pinned folders.

Some links briefly show a new window. Shortcuts that only bring Explorer
to the front may not report a destination. Windows can report a different
tab order after you drag tabs.

Sessions are stored locally per Windows account. Exported workspaces
(`.etmw`), settings (`.etms`) and desktop shortcuts can contain readable
paths. Only open workspaces you trust.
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

using Microsoft::WRL::ComPtr;
using Locations = std::vector<std::wstring>;
static constexpr wchar_t sessionKey[] = L"Software\\ExplorerTabManager";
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

// Both the old registry format and the new payload end with a MULTI_SZ.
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

static Locations loadLegacySession(PCWSTR key, DWORD& index) {
    DWORD bytes = 0;
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Folders", RRF_RT_REG_MULTI_SZ, nullptr, nullptr, &bytes) ||
        bytes < 3 * sizeof(wchar_t) || bytes > maxSessionBytes || bytes % sizeof(wchar_t)) return {};
    std::vector<wchar_t> data(bytes / sizeof(wchar_t));
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Folders", RRF_RT_REG_MULTI_SZ, nullptr, data.data(), &bytes) ||
        bytes % sizeof(wchar_t)) return {};
    auto paths = parseFolders(data.data(), bytes / sizeof(wchar_t));
    DWORD size = sizeof(index);
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"ActiveTab", RRF_RT_REG_DWORD, nullptr, &index, &size) ||
        index >= paths.size()) index = 0;
    return paths;
}

static void clearMatchingLegacySession(PCWSTR key, const Locations& expected, DWORD activeIndex) {
    DWORD index = 0;
    if (expected.empty() || loadLegacySession(key, index) != expected || activeIndex != index) return;
    if (RegDeleteKeyValueW(HKEY_CURRENT_USER, key, L"Folders") == ERROR_SUCCESS)
        RegDeleteKeyValueW(HKEY_CURRENT_USER, key, L"ActiveTab");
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
    if (!separateRequest.accept(path) && !excludedFolder(path)) return false;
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

struct WindowRouter {
    struct Pending {
        HWND frame;
        ULONGLONG opened;
        std::wstring path;
        ULONGLONG stableSince = 0;
        ULONGLONG closingSince = 0;
        bool buttonRemoved = false;
        std::unique_ptr<TransferWindow> visual;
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
        taskbar.Reset();
    }

    ~WindowRouter() { reset(); }

    std::vector<HWND> update(IShellWindows* windows, const std::vector<HWND>& previous,
                             const std::vector<HWND>& frames, HWND cachedFrame,
                             const std::vector<HWND>& strip, const Locations& snapshot,
                             std::unique_ptr<TransferWindow> preview) {
        const auto now = GetTickCount64();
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
        // In a burst of launches keep the oldest surviving window as the host.
        if (hosts.empty() && !pending.empty()) {
            restoreButton(pending.front());
            hosts.push_back(pending.front().frame);
            pending.erase(pending.begin());
        }
        for (auto it = frames.rbegin(); it != frames.rend(); ++it) {
            if (std::find(previous.begin(), previous.end(), *it) != previous.end()) continue;
            if (hosts.empty()) hosts.push_back(*it);
            else {
                auto& incoming = pending.emplace_back(Pending{*it, now, {}});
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
            if (item.closingSince || now - item.opened >= routeTimeoutMs || tabCount(frame) > 1) {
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
static constexpr PCWSTR legacySpaces[] = {L"Main", L"Video", L"Stock", L"Games", L"Personal"};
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
                       BlankWorkspace, CopyWorkspace, PickWorkspace = 0x10000 };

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
        std::wstring head=L"Explorer Tab Memory Settings 1\r\n";
        bool legacy=data.starts_with(head);
        // Build 162417 exported an extra appearance flag. Accept both
        // values on import, but write the original v2 format again.
        bool hasTile=data.starts_with(L"Explorer Tab Memory Settings 3\r\n");
        bool managerFormat=data.starts_with(L"Explorer Tab Manager Settings 2\r\n");
        if (!managerFormat && !legacy && !hasTile && !data.starts_with(L"Explorer Tab Memory Settings 2\r\n")) return false;
        size_t p=managerFormat ? ARRAYSIZE(L"Explorer Tab Manager Settings 2\r\n")-1 : head.size();
        for (size_t i=0;i<optionCount;++i) {
            auto key=std::wstring(options[i].key)+L"=";
            if (data.compare(p,key.size(),key)) return false;
            p+=key.size();
            if (data.compare(p,3,L"1\r\n") && data.compare(p,3,L"0\r\n")) return false;
            candidate.value[i]=data[p]==L'1';
            p+=3;
            if (hasTile && !wcscmp(options[i].key,L"showWorkspacesButton")) {
                constexpr wchar_t removed[]=L"showWorkspaceBackground=";
                if (data.compare(p,ARRAYSIZE(removed)-1,removed)) return false;
                p+=ARRAYSIZE(removed)-1;
                if (data.compare(p,3,L"1\r\n") && data.compare(p,3,L"0\r\n")) return false;
                p+=3;
            }
        }
        if (!legacy) {
            for (unsigned i=0;i<KeyCount;++i) {
                auto prefix=keyPrefix(i);
                if (data.compare(p,prefix.size(),prefix)) return false;
                p+=prefix.size();
                auto end=data.find(L"\r\n",p);
                if (end==data.npos || !parseKey(data.substr(p,end-p),candidate.keys[i])) return false;
                p=end+2;
            }
            if (!validKeys(candidate.keys)) return false;
        }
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
static constexpr PCWSTR spaceTag=L"ExplorerTabManager.Workspace.1";
static HWND spaceWindow(unsigned id) {
    for (HWND h=nullptr;(h=FindWindowExW(nullptr,h,L"CabinetWClass",nullptr));)
        if (number(h,spaceTag)==id+1 && activeTab(h) && !independent(h)) return h;
    return nullptr;
}
static constexpr size_t maxTitle = 64;
struct Space {
    unsigned id;
    std::wstring title;
    size_t count = 0;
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
        auto title = record.substr(pos + 1);
        if (trimTitle(title) != title || titleError(items, title, UINT_MAX) ||
            std::any_of(items.begin(), items.end(), [id](const auto& it) { return it.id == id; }))
            return {};
        items.push_back({id, std::move(title)});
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
    if (records.empty() && !missingFile(meta)) return {};
    if (!records.empty() && (records.size() != 1 || records[0].find(L'\t') != std::wstring::npos)) {
        auto items = decodeSpaces(records);
        if (slot >= items.size()) return {};
        active = items[slot].id;
        if (named) *named=true;
        return items;
    }

    active = 0;
    if (!records.empty()) {
        auto it = std::find(std::begin(legacySpaces), std::end(legacySpaces), records[0]);
        if (it == std::end(legacySpaces)) return {};
        active = static_cast<unsigned>(it - std::begin(legacySpaces));
    }
    SpaceList items;
    for (unsigned i = 0; i < ARRAYSIZE(legacySpaces); ++i)
        if (!i || i == active || !missingFile(workspaceFile(file, i)))
            items.push_back({i, legacySpaces[i]});
    return items;
}

static unsigned readWorkspace(const std::wstring& file,bool& named) {
    unsigned active = 0;
    readSpaces(file,active,&named);
    return active;
}

static bool writeSpaces(const std::wstring& file, const SpaceList& items, unsigned active) {
    Locations records;
    DWORD slot = MAXDWORD;
    for (const auto& entry : items) {
        if (entry.id == active) slot = static_cast<DWORD>(records.size());
        records.push_back(std::to_wstring(entry.id) + L"\t" + entry.title);
    }
    return slot < records.size() && verifiedWrite(file + L".workspace", records, slot);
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
            if (!isFolderPath(path) || std::any_of(live.begin(), live.end(),
                    [&](const auto& current) { return equalPath(current, path); })) continue;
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
    PCWSTR legacyKey;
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
    Session(std::wstring storage, bool startEmpty, PCWSTR legacy = sessionKey)
        : filePath(std::move(storage)), legacyKey(legacy), restoreOnOpen(startEmpty) {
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
        if (pending.empty()) {
            pending = loadLegacySession(legacyKey, savedIndex);
            if (pending.empty() || !saveSession(filePath.c_str(), pending, savedIndex)) return;
            DWORD index = 0;
            if (loadSession(filePath.c_str(), index) != pending || index != savedIndex) return;
        }
        clearMatchingLegacySession(legacyKey, pending, savedIndex);
    }

    bool saveCurrent(const Locations& all,DWORD selected,bool final=false) const {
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

    void closeWindow(bool final=false) {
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
            if (deferred.sleeping.empty() && pending.size() > 1 &&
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
                // Keep the original snapshot even after retries run out.
                // The user can continue to work or open the missing folders.
                snapshot = observed;
                activeIndex = selected;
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
            clearMatchingLegacySession(legacyKey, pending, savedIndex);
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
                !session.saveCurrent(session.deferred.complete(paths), selected))) {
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
struct ShortcutThread {
    DWORD owner;
    HWND frame{};
    HHOOK mouse = nullptr;
    DWORD lastClick = 0, lastWheel = 0;
    POINT previousPoint{};
    static LRESULT CALLBACK mouseProc(int code, WPARAM msg, LPARAM data) {
        if (code == HC_ACTION && self && self->frame &&
            ((msg == WM_MOUSEWHEEL && wheelSwitch) || (msg == WM_LBUTTONDOWN && doubleClickClose))) {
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
                    pt.y < r.top + MulDiv(62, GetDpiForWindow(self->frame), 96) &&
                    pt.x >= r.left && pt.x < r.right)
                    PostThreadMessageW(self->owner, tabMessage + 1, action, MAKELPARAM(pt.x, pt.y));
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
        if (!hasClass(next, L"CabinetWClass") || independent(next) || !IsWindowEnabled(next) ||
            !activeTab(next) || (!tabShortcuts && !recentSwitch && !useWorkspaces && !wheelSwitch && !doubleClickClose)) next = nullptr;
        const UINT wanted = (tabShortcuts ? 1U : 0U) | (recentSwitch ? 2U : 0U) |
                            (useWorkspaces ? 4U : 0U) | (wheelSwitch ? 8U : 0U) | (doubleClickClose ? 16U : 0U) | (openFoldersInTabs ? 32U : 0U);
        auto keys=bindings();
        auto flags=wanted | (tabKeys ? 64U : 0U);
        if (frame == next && options == flags && registered==keys) return;
        release();
        options = flags;
        registered=keys;
        frame = next;
        if (!frame) return;
        if (wheelSwitch || doubleClickClose)
            mouse = SetWindowsHookExW(WH_MOUSE_LL, mouseProc, GetModuleHandleW(nullptr), 0);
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
        while (!stopped(0)) {
            self->update();
            MSG message;
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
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
    static constexpr ULONG_PTR openPath = 0x45544D32, selectItem = 0x45544D33;
    static constexpr UINT completed = WM_APP + 314;
    struct Request { std::wstring path; ULONGLONG at; HWND reply{}; bool select{}; };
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
        if ((packet->dwData != openPath && packet->dwData != selectItem) ||
            !linkPeer(sender, explorerFile())) return FALSE;
        std::wstring path(static_cast<PCWSTR>(packet->lpData), packet->cbData / sizeof(wchar_t));
        if (!localPath(path) || path.find(L'\0') != path.npos) return FALSE;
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
    if (format != L"Explorer Tab Manager 1" && format != L"Explorer Tab Memory Saver 1") return {};
    PortableSpace item;
    item.title = line();
    if (item.title != trimTitle(item.title) || titleError({}, item.title, UINT_MAX)) return {};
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
    auto text = L"Explorer Tab Manager 1\r\n" + item.title + L"\r\n" +
                std::to_wstring(item.slot + 1) + L"\r\n";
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
            task.choose();
            CoUninitialize();
        }
        return 0;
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
    enum Kind { Current, Closed, Pinned, Recover, Workspace, NewSpace, Sleeping, WakeAll,
                Shortcut, NewWindow, PreviewTab, PinCurrent, OpenSpaces, KeyPage, Settings, Option, KeyRow } kind;
    std::wstring caption;
    std::wstring folder;
    HWND tab{};
    unsigned index = 0;
    bool pinned = false;
    size_t count = 0;
    std::shared_ptr<RecoveryCopy> snapshot;
    bool missing = false, wasActive = false, fresh = false;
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

struct SpacePanel : PickerPanel {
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
    PortableSpace liveCopy;
    unsigned lastId = UINT_MAX;
    SpaceList items;
    std::wstring file, error;
    unsigned active = 0, editing = UINT_MAX;
    bool search = false, submitted = false;
    Choice result{};
    ~SpacePanel() { destroy(container ? pageClass : className); }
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
            label(dc,{px(4),r.top,px(39),r.bottom},current ? L"\uE73E" : L"\uE8B7",
                  symbols,current ? highlight : fg,DT_CENTER);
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
        if (mode == Browse) {
            label(dc,area(18,0,width-232,headerHeight),L"Workspaces  ("+std::to_wstring(items.size())+L")",heading,ink);
            if (!SendMessageW(list, LB_GETCOUNT, 0, 0))
                label(dc, area(22,listY,width-44,56), L"No matching workspaces", body, muted, DT_CENTER);
        } else {
            const auto item = get(editing);
            const auto origin = get(active);
            label(dc, area(18,0,width-68,headerHeight), mode == Create ? L"New workspace" :
                  mode == Rename ? L"Rename workspace" : mode == Import ? L"Import workspace" :
                  L"Remove workspace?", heading, ink);
            if (mode == Remove && item) {
                label(dc, area(18,52,width-36,23), item->title, strong, ink);
                label(dc, area(18,82,width-36,23), L"Only this saved tab set will be removed. Your files are safe.", body, muted);
            } else {
                std::wstring hint = L"Choose a new name for this set of tabs.";
                if (mode == Import) hint = countLabel(dialog.item.paths.size()) +
                    L"  ·  Import a copy without opening its tabs.";
                if (mode == Create && fresh) hint=L"Open Home in a new window with your pins.";
                else if (mode == Create && origin) hint = origin->count == 1 ?
                    L"Start with a copy of your current tab." :
                    L"Start with a copy of your " + countLabel(origin->count) + L".";
                label(dc, area(18,46,width-36,24), hint, body, muted);
                label(dc, area(18,78,width-36,20), L"Workspace name", strong, ink);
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
        EnableWindow(remove, row && !live);
        ShowWindow(remove, row && !live && items.size() > 1 ? SW_SHOWNA : SW_HIDE);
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
        const bool naming = mode == Create || mode == Rename || mode == Import;
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(MonitorFromWindow(owner, MONITOR_DEFAULTTONEAREST), &mi);
        RECT work = mi.rcWork, host{};
        GetWindowRect(owner, &host);
        if (!container) width=std::clamp(MulDiv(work.right-work.left,96,dpi)-24,388,484);
        inputY=browsing ? 50 : 103;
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
            height=browsing ? listY+count*rowHeight+104+(error.empty()?0:28) : naming ? 239 : 201;
            position(work,host);
        }
        int bottom=height-44;
        place(dismissButton,true,width-42,7,34,32);
        place(importButton,browsing,width-210,8,76,30);
        place(exportButton,browsing,width-128,8,76,30);
        int left=browsing ? 52 : 26;
        place(edit,naming || (browsing && search),left,inputY+8,width-left-26,21);
        SetWindowPos(list,nullptr,px(8),px(listY),px(width-16),count*px(rowHeight),
                     SWP_NOZORDER|SWP_NOACTIVATE|
                     (browsing && SendMessageW(list,LB_GETCOUNT,0,0)>0 ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
        place(rename,browsing,14,bottom-41,86,31);
        place(remove,browsing && items.size()>1,106,bottom-41,84,31);
        place(add,browsing,14,bottom,138,32);
        place(copy,browsing,159,bottom,width-173,32);
        int actionWidth=mode==Create ? 148 : 90;
        place(cancel,!browsing,width-108-actionWidth,bottom,86,32);
        place(accept,!browsing,width-14-actionWidth,browsing ? bottom-41 : bottom,actionWidth,32);
        if (browsing) updateButtons();
        InvalidateRect(window, nullptr, TRUE);
    }
    void page(Mode next, unsigned id = UINT_MAX, std::wstring problem = {}) {
        changing = true;
        mode = next;
        hoverRow=-1;
        editing = id;
        error = std::move(problem);
        search = items.size() >= 5;
        const Space* item = get(id);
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
            if (mode == Create) {
                result = {Choice::NewSpace, name, {}, {}, UINT_MAX};
                result.fresh=fresh;
                submitted = true;
                return dismiss();
            }
        }

        // Renaming or removing a saved set never navigates Explorer. Refuse
        // to edit metadata changed by another instance since this list opened.
        unsigned old = 0;
        auto disk = readSpaces(file, old);
        if (!std::equal(items.begin(), items.end(), disk.begin(), disk.end(),
                [](const Space& a, const Space& b) { return a.id == b.id && a.title == b.title; }))
            return warn(L"Workspaces changed. Reopen this window and try again.");
        auto updated = items;
        if (mode == Import) {
            unsigned slot = nextSpace(file, items);
            if (slot == UINT_MAX || items.size() >= maxTabs || dialog.item.paths.empty())
                return warn(L"Could not add a workspace.");
            auto targetFile = workspaceFile(file, slot);
            if (!missingFile(targetFile) ||
                !verifiedWrite(targetFile, dialog.item.paths, dialog.item.slot))
                return warn(L"Could not save the imported tabs.");
            updated.push_back({slot, name, dialog.item.paths.size()});
            if (!writeSpaces(file, updated, editing==old && mode==Remove ? active : old)) {
                DeleteFileW(targetFile.c_str());
                return warn(L"Could not save the list of workspaces.");
            }
            dialog.item = {};
            items = std::move(updated);
            return page(Browse, slot);
        }
        auto target = std::find_if(updated.begin(), updated.end(),
                                    [&](const auto& item) { return item.id == editing; });
        if (target == updated.end()) return;
        if (mode == Remove) {
            if (editing == active || spaceWindow(editing)) return;
            updated.erase(target);
        } else {
            target->title = name;
        }
        if (!writeSpaces(file, updated, editing==old && mode==Remove ? active : old)) return warn(L"Could not save workspaces. Please try again.");
        if (mode == Remove) {
            auto oldFile = workspaceFile(file, editing);
            if (!DeleteFileW(oldFile.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) {
                if (writeSpaces(file, items, old))
                    return warn(L"Could not remove this workspace. Please try again.");
                items = std::move(updated);
                return page(Browse, active, L"Removed from the list. The saved copy is still on disk.");
            }
        }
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
        if (control == importButton) transfer(false);
        else if (control == exportButton) transfer(true);
        else if (control == add || control == copy) {fresh=control==add; page(Create);}
        else if (control == cancel) page(Browse, editing);
        else if (control == rename && get(id)) page(Rename, id);
        else if (control == remove && get(id) && id != active) page(Remove, id);
        else if (control == accept) apply();
    }
    bool key(const MSG& msg) {
        if (!window || (msg.message!=WM_KEYDOWN && msg.message!=WM_SYSKEYDOWN) || !IsWindowVisible(window) ||
            (msg.hwnd != window && !IsChild(window, msg.hwnd))) return false;
        const auto key=pressedChord(msg.wParam);
        const auto keys=bindings();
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
            if (change == EN_CHANGE && mode == Browse) filter();
            if (change == EN_CHANGE) error.clear();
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
            rename = make(L"BUTTON", L"Rename", BS_OWNERDRAW, 104);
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
        if (items.empty() || !get(active)) {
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
        } else page(Browse, active, std::move(problem));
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
    enum RowAction : UINT { SwitchTo=1, PinRow, SeparateRow, LinkRow, CloseRow };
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
                kind==Choice::Closed || kind==Choice::Pinned || kind==Choice::Sleeping ||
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
    HWND tips{};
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
        label(dc,area(19,height-52,rail-36,52),std::wstring(L"v")+WH_MOD_VERSION,small,muted);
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
        hintText = section==OpenTabs ? L"Search tabs, folders and actions" : L"Filter this list";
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
            if (d.hwndItem==dismissButton) drawDismiss(d);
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
            badge=row.index<optionCount ? (prefs.value[row.index]?L"On":L"Off") : L"Edit";
            break;
        default: break;
        }

        if (row.kind==Choice::Option) {
                static constexpr PCWSTR icons[]={
                    L"\uE8F1",L"\uE8FD",L"\uE718",L"\uE962",L"\uE711",L"\uE8AB",
                    L"\uE8B7",L"\uE71B",L"\uE896",L"\uE74E",L"\uE81C",L"\uE7B3",
                    L"\uE765",L"\uE8A7"
                };
                static_assert(ARRAYSIZE(icons)==optionCount+1);
                glyph=icons[row.index];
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
        } else if (row.kind==Choice::Option && row.index<optionCount) {
            bool on=prefs.value[row.index];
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
        showOptions(previewIndex,select);
    }
    void changeOption(int i) {
        if (transferPrefs.thread) return;
        if (editingRules) {
            std::vector<wchar_t> str(maxParsingName+1);
            GetWindowTextW(rulesEdit,str.data(),static_cast<int>(str.size()));
            prefs.rules=trimTitle(str.data());
            return savePrefs(i);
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
        if (workspacePage) {
            if (msg.wParam==VK_ESCAPE && workspacePane.mode==SpacePanel::Browse) {
                navigate(OpenTabs);
                return true;
            }
            if (msg.hwnd==workspacePane.window || IsChild(workspacePane.window,msg.hwnd))
                return workspacePane.key(msg);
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
static bool closeSelectedTab(HWND frame, HWND tab, size_t count) {
    if (number(tab,pinMarked)) return false;
    if (count < 2 || tabCount(frame) != count || activeTab(frame) != tab ||
        GetForegroundWindow() != frame) return false;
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
        if (stopped(0) || GetForegroundWindow() != frame || !usableFrame(frame) ||
            tabCount(frame) != count || activeTab(frame) != tab ||
            FAILED(selection->get_CurrentIsSelected(&selected)) || !selected) return false;
        return SUCCEEDED(invoke->Invoke());
    }
    return false;
}

static void tabGesture(UINT action, POINT pt, HWND frame, const Session& session) {
    if (!frame || frame != session.lastFrame || session.restoreOnOpen ||
        !usableFrame(frame) || GetAncestor(WindowFromPoint(pt), GA_ROOT) != frame ||
        tabCount(frame) != session.strip.size() || session.strip.size() < 2) return;
    auto client = automationClient();
    ComPtr<IUIAutomationElement> item;
    ComPtr<IUIAutomationTreeWalker> walker;
    if (!client || FAILED(client->ElementFromPoint(pt, &item)) ||
        FAILED(client->get_ControlViewWalker(&walker)) || !walker) return;
    const auto active = activeTab(frame);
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
    bool create=choice.kind==Choice::NewSpace;
    unsigned next=choice.index;
    if (create) {
        if (catalog.size()>=maxTabs || titleError(catalog,choice.caption,UINT_MAX)) return false;
        next=nextSpace(file,catalog);
        if (next==UINT_MAX) return false;
    } else {
        if (std::none_of(catalog.begin(),catalog.end(),[&](const auto& item) {
            return item.id==next && item.title==choice.caption;
        })) return false;
        if (auto target=spaceWindow(next)) {
            if (!showHost(target)) return false;
            SetForegroundWindow(target);
            return true;
        }
    }
    auto full=session.deferred.complete(paths);
    if (!session.saveCurrent(full,selected)) return false;
    auto targetFile=workspaceFile(file,next);
    DWORD slot{};
    Locations wanted;
    if (create) {
        if (choice.fresh) wanted={L"::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}"};
        else {wanted=full; slot=selected;}
    } else wanted=loadSession(targetFile.c_str(),slot);
    if (wanted.empty() || slot>=wanted.size()) return false;
    for (auto& pin:missingFolders(session.pins,wanted)) wanted.push_back(pin);
    if (wanted.size()>maxTabs) return false;
    pinsFirst(wanted,session.pins,slot);
    // An unavailable active folder must not block access to the other
    // tabs. Attach only to the verified launch location, then let the
    // normal session restore defer any unavailable folders.
    std::wstring launch=wanted[slot];
    FolderId id;
    if (create || unavailableFolders({launch},paths).empty()) id=resolveFolder(launch,true);
    if (!id && !create && tabShortcuts && isFolderPath(launch)) {
        launch=L"::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}";
        id=resolveFolder(launch,true);
    }
    if (!id) return false;
    if (create) {
        if (!missingFile(targetFile) || !verifiedWrite(targetFile,wanted,slot)) return false;
        catalog.push_back({next,choice.caption});
        if (!writeSpaces(file,catalog,startup)) {DeleteFileW(targetFile.c_str());return false;}
    }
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
    if (pins.empty() ? (DeleteFileW(file.c_str()) || GetLastError()==ERROR_FILE_NOT_FOUND)
                     : verifiedWrite(file,pins,0)) {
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
        verifiedWrite(s.filePath+L".pins",updated,0)) s.pins=std::move(updated);

    for (size_t i=0; i<count; ++i) {
        auto h=s.strip[i];
        if (!hasTabSlot(frame,h)) return;
        mark(h,pinSlot,i+1);
        auto pin=std::find(bound.begin(),bound.end(),h);
        mark(h,pinRank,pin==bound.end()?0:pin-bound.begin()+1);
    }
    mark(frame,pinWanted,1|(button?2:0)|(spaces?4:0)|(menu?pinMenuEnabled:0));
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

static void tabCommand(UINT action, HWND frame, Session& session, TabJournal& journal,
                       TabPicker& picker, IShellWindows* windows,SpacePanel* submission=nullptr,
                       HWND pinTarget=nullptr, PinChange change=PinChange::Toggle) {
    if (!windows || !frame || !usableFrame(frame) || IsIconic(frame) ||
        GetForegroundWindow() != frame || session.lastFrame != frame || session.multiple ||
        (session.restoreOnOpen && session.attempts < 3)) return;

    HWND current = activeTab(frame);
    if (!action && !submission && picker.chosen>=0 && static_cast<size_t>(picker.chosen)<picker.rows.size()) {
        const auto& choice=picker.rows[picker.chosen];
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
    if (!action && picker.operation!=TabPicker::SwitchTo) {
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
            bool close=picker.operation==TabPicker::CloseRow;
            if (close && (pinned || number(target.tab,pinMarked) || order.size()<2)) return;
            if (!activateTab(frame,target.tab,targetIndex,order.size()) ||
                activeTab(frame)!=target.tab || GetForegroundWindow()!=frame ||
                !equalPath(location(tabs[targetIndex].browser.Get()),target.folder)) return;
            if (!close) {
                if (!openSeparate(frame,tabs[targetIndex])) MessageBeep(MB_ICONWARNING);
                return;
            }
            // Invoke only the verified tab's own button. Never issue a
            // window close if the tab changed, vanished or became pinned.
            if (!closeSelectedTab(frame,target.tab,order.size())) {
                if (current!=target.tab && activeTab(frame)==target.tab)
                    activateTab(frame,current,index,order.size());
                MessageBeep(MB_ICONWARNING);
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
    if ((action==Spaces || action==BlankWorkspace || action==CopyWorkspace) &&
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
    } else if (chosen.kind == Choice::Workspace || chosen.kind == Choice::NewSpace) {
        bool ok=useWorkspaces && switchWorkspace(chosen,session,journal,windows,frame,
                                                  tabs,paths,static_cast<DWORD>(index));
        if (!ok) MessageBeep(MB_ICONWARNING);
        if (submission && submission->container && picker.workspacePage) {
            if (ok) {
                picker.prepareWorkspaces(session,paths,static_cast<DWORD>(index));
                submission->open(frame,session,submission->liveCopy.paths.size());
            } else submission->warn(L"Could not open this workspace. Check its name and saved folders.");
        } else if (!ok && frame==GetForegroundWindow()) {
            picker.spaces.open(frame,session,tabCount(frame)+session.deferred.sleeping.size(),
                               L"Could not open the workspace. Check the saved folders.");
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
    if (hasClass(window, L"CabinetWClass") && !independent(window))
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
    if (event == EVENT_SYSTEM_FOREGROUND && independent(window)) return;
    if (event != EVENT_SYSTEM_FOREGROUND && object != OBJID_WINDOW) return;
    const auto& frames = observedEvents->frames;
    if (event==EVENT_OBJECT_DESTROY && std::find(frames.begin(),frames.end(),window)!=frames.end())
        observedEvents->destroyed.push_back(window);
    // A destroyed HWND may already have lost its class name.
    if (std::find(frames.begin(), frames.end(), window) != frames.end()) {
        observedEvents->changed = true;
    } else if (hasClass(window, L"CabinetWClass")) {
        observedEvents->newWindow = true;
        observedEvents->changed = true;
        if (openFoldersInTabs && !observedEvents->preview && frames.size() == 1 &&
            (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_OBJECT_CREATE) &&
            !IsWindowVisible(window) && activeTab(frames.front()) && usableFrame(frames.front()))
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
            main.closeWindow(others.empty());
            if (!main.pending.empty()) recentLog.window(main.pending,main.savedIndex);
            main.clearWindow();
            main.restoreOnOpen=true;
        }
        main.tick(windows,frames);
        if (main.lastFrame && !main.multiple && !main.snapshot.empty() && !main.filePath.empty())
            mark(main.lastFrame,spaceTag,main.workspace+1);
        for (auto& w:others) {
            auto h=w.state.lastFrame;
            if (!h || !activeTab(h)) continue;
            if (w.state.pins!=main.pins) {w.state.pins=main.pins;w.state.pinnedHandles.clear();}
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
                        tabGesture(static_cast<UINT>(message.wParam), pt, GetForegroundWindow(), session);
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
                if (editor->container && (!picker.workspacePage || !IsWindowVisible(editor->window))) continue;
                desks.focus(editor->owner);
                if (router.pending.empty() && usableFrame(editor->owner) && session.lastFrame==editor->owner) {
                    SetForegroundWindow(editor->owner);
                    tabCommand(0,editor->owner,session,journal,picker,windows.Get(),editor);
                } else if (editor->container) editor->warn(L"Wait for Explorer to finish loading and try again.");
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
                desks.closeGone(events.frames,events.destroyed);
                for (auto h:events.frames) {
                    if (!number(h,spaceTag) || std::find(previous.begin(),previous.end(),h)!=previous.end()) continue;
                    desks.attach(h,true);
                    previous.push_back(h);
                }
                desks.focus(GetForegroundWindow());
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
                        !activeTab(session.lastFrame)) {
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
                due = GetTickCount64() + interval;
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
static constexpr LPARAM sampleRingsOnly=8;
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
    HWND frame{},child{};
    winrt::weak_ref<ctl::TabView> view;
    winrt::weak_ref<ctl::MenuFlyout> menu;
    ctl::MenuFlyoutItem command{nullptr};
    winrt::event_token opening{},clicked{};
    bool pinned{};

    ~TabPinMenu() {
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

struct WorkspaceFlyout {
    ctl::MenuFlyout menu{nullptr};
    winrt::event_token opening{};
    struct Handler {ctl::MenuFlyoutItem item; winrt::event_token token;};
    std::vector<Handler> handlers;
    void clear() noexcept {
        for (auto& handler:handlers)
            try {handler.item.Click(handler.token);} catch (...) {}
        handlers.clear();
        try { if (menu) menu.Items().Clear(); } catch (...) {}
    }
    void detach() noexcept {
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
            ctl::FontIcon icon;
            icon.Glyph(glyph);
            icon.FontSize(16);
            m.Icon(icon);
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
            item(space.title,current ? L"\uE73E" : live ? L"\uE8A7" : L"\uE8B7",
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
    }
};

struct ManagerButton {
    WorkspaceFlyout flyout;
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
        if (!button) return;
        if (flyout.menu) {
            flyout.detach();
            try { button.Flyout(nullptr); } catch (...) {}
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
    void update(HWND frame,const ctl::TabView& view,bool enabled,bool left=false) {
        if (!enabled) { remove(); return; }
        if (button && parent.get() && anchor.get() && button.XamlRoot()==view.XamlRoot()) return;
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
        if (left) {
            b.Padding({0,0,0,0});
            b.HorizontalContentAlignment(xaml::HorizontalAlignment::Center);
            b.VerticalContentAlignment(xaml::VerticalAlignment::Center);
            b.Content(workspaceIcon(add));
        } else b.Content(winrt::box_value(L"\uE8FD"));
        b.Width(32);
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
        if (left) reserved.Left+=36;
        else reserved.Right+=34;
        b.Margin({left ? 4.0 : 0.0,0,left ? 0.0 : oldMargin.Right,bottom});
        parent=winrt::make_weak(grid);
        anchor=winrt::make_weak(host);
        button=b;
        try {
            if (left) {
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
        if (local(attached) && !independent(attached)) return;
        detach();
        auto h=GetForegroundWindow();
        if (!local(h) || independent(h) || !usableFrame(h) || !activeTab(h)) {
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
        if (!openFoldersInTabs || GetWindow(frame, GW_OWNER) || IsIconic(frame) ||
            (GetWindowLongPtrW(frame, GWL_EXSTYLE) & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) ||
            tabCount(frame) > 1) return;
        auto tool = FindWindowExW(HWND_MESSAGE, nullptr, DirectLinks::name, nullptr);
        if (!tool || !toolPeer(tool)) return;
        HWND host = nullptr;
        for (HWND other = FindWindowExW(nullptr, nullptr, L"CabinetWClass", nullptr); other;
             other = FindWindowExW(nullptr, other, L"CabinetWClass", nullptr)) {
            if (other != frame && !independent(other) && activeTab(other) && usableFrame(other)) {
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
            if (!all && openFoldersInTabs && GetTickCount64() < p.until && IsWindow(p.tool) &&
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

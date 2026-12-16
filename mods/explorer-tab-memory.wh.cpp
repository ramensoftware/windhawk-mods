// ==WindhawkMod==
// @id              explorer-tab-memory
// @name            Explorer Tab Memory Saver
// @description     Restores your tabs and active folder when you reopen File Explorer.
// @version         1.0.0
// @author          Maxxwell Quinn
// @github          https://github.com/MXXQN
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -fms-extensions -lole32 -lshell32 -luuid -ladvapi32 -lcrypt32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Tab Memory Saver

Close the last File Explorer window with your tabs open. Reopen Explorer
to Home or This PC and the folder you were using appears first. Your
other tabs reopen in the background on supported Windows 11 builds.

Opening a specific folder keeps it selected. If it was already in the
saved session, the mod reuses its position. Duplicate tabs are preserved.
Windows supplies the order, which may differ after dragging tabs.

This mod uses Explorer's own tab commands to restore folders in one
window with Windhawk alone. [Explorer Tabs Session Saver](https://windhawk.net/mods/explorer-tabs-session-saver)
and [Explorer Tabs Session Saver Revamped](https://windhawk.net/mods/explorer-tabs-session-saver-revamped)
need a separate utility to group restored folders in one window.

The mod runs in Windhawk's dedicated tool process. Each Windows account
has its own encrypted session. Requires Windows 11 with native tabs.
Enable only one tab restoration mod at a time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- accountSid: ""
  $name: Windows account SID
  $description: Leave empty for all accounts. To limit the mod to one account, enter the SID shown by whoami /user.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <sddl.h>
#include <wincrypt.h>
#include <wil/resource.h>
#include <shlobj.h>
#include <exdisp.h>
#include <wrl/client.h>
#include <algorithm>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;
using Locations = std::vector<std::wstring>;
static constexpr wchar_t sessionKey[] = L"Software\\ExplorerTabMemory";
static constexpr UINT newTabCommand = 0xA21B;
static constexpr UINT selectTabByIndexCommand = 0xA221;
static HANDLE stopEvent, worker;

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
// Never keep a browser interface alive across scans. Clear the cache on
// shell restart and check that the directory still exists before reuse.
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

static FolderId resolveFolder(const std::wstring& path) {
    if (recentFolders) {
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

// Only accept a complete snapshot. COM registration and the tab HWNDs can
// appear or disappear in different orders while Explorer is building its UI.
static std::vector<Tab> readTabs(IShellWindows* windows, HWND frame) {
    std::vector<Tab> result;
    long count = 0;
    if (FAILED(windows->get_Count(&count)) || count < 0) return {};
    for (long i = 0; i < count; ++i) {
        Tab tab;
        if (!resolveTab(shellEntry(windows, i).Get(), frame, nullptr, tab)) continue;
        // Registration can shift during enumeration. A repeated HWND and
        // a missing tab can otherwise look like a complete window.
        if (std::any_of(result.begin(), result.end(), [&](const Tab& known) {
                return known.handle == tab.handle;
            })) return {};
        result.push_back(std::move(tab));
    }
    if (tabCount(frame) != result.size()) return {};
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
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 || size.QuadPart > maxEncryptedBytes) return {};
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

    GUID guid;
    wchar_t suffix[40];
    if (FAILED(CoCreateGuid(&guid)) || !StringFromGUID2(guid, suffix, ARRAYSIZE(suffix))) return false;
    auto temporary = std::wstring(path) + suffix;
    wil::unique_hfile file(CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!file) return false;
    DWORD written = 0;
    bool complete = WriteFile(file.get(), encrypted.pbData, encrypted.cbData, &written, nullptr) &&
                    written == encrypted.cbData && FlushFileBuffers(file.get());
    file.reset();
    if (complete && MoveFileExW(temporary.c_str(), path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
    DeleteFileW(temporary.c_str());
    return false;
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

// Wait for the specific tab to acknowledge navigation before continuing.
static bool navigate(Tab& tab, const std::wstring& path, PCIDLIST_ABSOLUTE id) {
    if (equalPath(tab.path, path)) return true;
    if (FAILED(tab.browser->BrowseObject(id, SBSP_SAMEBROWSER | SBSP_ABSOLUTE))) return false;
    const auto deadline = GetTickCount64() + 3000;
    DWORD wait = 16;
    do {
        if (equalPath(location(tab.browser.Get()), path)) {
            tab.path = path;
            return true;
        }
        if (stopped(wait)) break;
        wait = std::min<DWORD>(wait * 2, 100);
    } while (GetTickCount64() < deadline);
    return false;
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

// Registrations can complete out of order. Search from the newest entry
// and accept only a view belonging to the newly created tab HWND.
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

// Build the strip in saved order. An explicit folder changes the selection,
// never the position of a saved tab. A new destination goes at the end.
struct RestorePlan {
    Locations folders;
    size_t select = 0;
};

static RestorePlan planRestore(const Locations& saved, size_t selected, const std::wstring& opened) {
    RestorePlan plan{saved, selected < saved.size() ? selected : 0};
    if (isLandingPage(opened)) return plan;
    if (!saved.empty() && equalPath(saved[plan.select], opened)) return plan;
    auto match = std::find_if(saved.begin(), saved.end(), [&](const auto& path) {
        return equalPath(path, opened);
    });
    plan.select = static_cast<size_t>(match - saved.begin());
    if (match == saved.end()) plan.folders.push_back(opened);
    return plan;
}

static void showFolder(const Tab& tab) {
    // Let Explorer finish laying out the active pane. Never freeze window
    // updates, minimize the frame, or refresh a user's selection.
    ComPtr<IShellView> view;
    HWND pane = nullptr;
    if (SUCCEEDED(tab.browser->QueryActiveShellView(&view)) && view &&
        SUCCEEDED(view->GetWindow(&pane)) && pane && IsChild(tab.handle, pane) &&
        IsWindowVisible(pane)) {
        RedrawWindow(pane, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
    }
}

static bool matches(const Locations& paths, const Locations& expected) {
    return paths.size() == expected.size() &&
           std::equal(paths.begin(), paths.end(), expected.begin(), equalPath);
}

// Registration order can differ from the order Explorer created the tabs.
// Keep the HWND order for this frame, including repeated folders.
static bool snapshotOf(const std::vector<Tab>& tabs, HWND active,
                       std::vector<HWND>& order, Locations& paths, DWORD& selected) {
    if (tabs.empty() || !active) return false;
    std::vector<HWND> handles;
    for (const auto& tab : tabs) handles.push_back(tab.handle);
    std::vector<HWND> sorted;
    for (auto h : order) {
        if (std::find(handles.begin(), handles.end(), h) != handles.end()) sorted.push_back(h);
    }
    for (auto h : handles) {
        if (std::find(sorted.begin(), sorted.end(), h) == sorted.end()) sorted.push_back(h);
    }
    if (sorted.size() != tabs.size()) return false;
    Locations result;
    bool found = false;
    for (auto h : sorted) {
        auto i = std::find_if(tabs.begin(), tabs.end(), [h](const Tab& t) { return t.handle == h; });
        if (i == tabs.end() || i->path.empty()) return false;
        if (active == h) {
            selected = static_cast<DWORD>(result.size());
            found = true;
        }
        result.push_back(i->path);
    }
    if (!found) return false;
    order = std::move(sorted);
    paths = std::move(result);
    return true;
}

// Wait for a specific tab to finish its initial navigation. A different
// destination means the user took over. Never redirect it.
static bool waitForFolder(Tab& tab, const std::wstring& target) {
    auto end = GetTickCount64() + 2500;
    do {
        if (equalPath(tab.path, target)) return true;
        if (!tab.path.empty() && !isLandingPage(tab.path)) return false;
        if (!IsWindow(tab.handle) || stopped(10)) return false;
        tab.path = location(tab.browser.Get());
    } while (GetTickCount64() < end);
    return false;
}

static bool restore(IShellWindows* windows, HWND frame, std::vector<Tab> tabs,
                    const RestorePlan& plan, std::vector<HWND>& order) {
    if (tabs.size() != 1 || plan.folders.empty() || plan.select >= plan.folders.size()) return false;
    auto& folders = plan.folders;
    const HWND first = tabs.front().handle;
    order = {first};
    HWND expected = first;
    const auto intact = [&] {
        return !stopped(0) && IsWindowEnabled(frame) && activeTab(frame) == expected &&
               tabCount(frame) == order.size() && hasTabSlot(frame, first);
    };
    // Show the active folder before resolving the rest. If it's unavailable,
    // use the first reachable folder and retain the complete saved session.
    if (!intact()) return false;
    size_t selected = plan.select;
    size_t firstSlot = 0;
    bool complete = true;
    const auto opened = tabs.front().path;
    decltype(resolveFolder(opened)) selectedId;
    if (!equalPath(opened, folders[selected])) {
        selectedId = resolveFolder(folders[selected]);
        if (!selectedId) {
            complete = false;
            for (selected = 0; selected < folders.size(); ++selected) {
                if (!intact()) return false;
                if (equalPath(opened, folders[selected])) break;
                if (selected == plan.select) continue;
                selectedId = resolveFolder(folders[selected]);
                if (selectedId) break;
            }
            if (selected == folders.size()) return false;
            firstSlot = selected;
        }
    }
    const auto& requested = folders[selected];
    if (!intact() || !equalPath(location(tabs.front().browser.Get()), opened)) return false;
    if (selectedId && !navigate(tabs.front(), requested, selectedId.get())) return false;
    showFolder(tabs.front());

    // Find the eventual destination of the first tab before appending any
    // others. A missing first folder must not strand a duplicate preview.
    decltype(resolveFolder(opened)) firstId;
    while (firstSlot < selected && !equalPath(folders[firstSlot], requested)) {
        if (!intact()) return false;
        firstId = resolveFolder(folders[firstSlot]);
        if (firstId) break;
        complete = false;
        ++firstSlot;
    }

    // Keep the requested folder visible until its saved position is ready.
    // Check the new shell view before adding another tab. The HWND alone
    // can exist while Explorer is still creating the view.
    bool serial = false;
    size_t anchor = 0;
    for (size_t i = firstSlot + 1; i < folders.size(); ++i) {
        if (!intact()) return false;
        if (!complete && selected != plan.select && i == plan.select) continue;
        auto id = (i == selected && selectedId) ? std::move(selectedId) : resolveFolder(folders[i]);
        if (!id) {
            complete = false;
            continue;
        }
        if (!intact()) return false;
        const size_t slot = tabs.size();
        HWND child = nullptr;
        if (!serial) {
            bool rejected = false;
            child = openBackgroundTab(frame, tabs[anchor], id.get(), order, &rejected);
            if (!child) {
                if (!intact()) return false;
                const auto actual = location(tabs[anchor].browser.Get());
                if (!rejected) {
                    // Some builds navigate in place. Only undo that exact
                    // navigation, never retry an ambiguous delayed request.
                    if (equalPath(requested, folders[i]) || !equalPath(actual, folders[i])) return false;
                    auto back = resolveFolder(requested);
                    if (!back || !intact() ||
                        !equalPath(location(tabs[anchor].browser.Get()), actual)) return false;
                    tabs[anchor].path = actual;
                    if (!navigate(tabs[anchor], requested, back.get()) || !intact()) return false;
                } else if (!equalPath(actual, requested)) return false;
                serial = true;
            }
        }
        if (serial) {
            if (!addBlankTab(windows, frame, tabs)) return false;
            expected = tabs.back().handle;
            order.push_back(expected);
            if (!intact() || (!isLandingPage(tabs.back().path) &&
                !equalPath(tabs.back().path, folders[i])) ||
                !navigate(tabs.back(), folders[i], id.get())) return false;
        } else {
            order.push_back(child);
            if (!registerTab(windows, frame, child, tabs) ||
                !waitForFolder(tabs.back(), folders[i]) || !intact()) return false;
        }
        if (i == selected) {
            if (!equalPath(location(tabs.front().browser.Get()), requested)) return false;
            if (!serial) {
                selectTabByIndex(frame, slot);
                expected = child;
            }
            anchor = slot;
            if (!intact() || !equalPath(location(tabs.front().browser.Get()), requested)) return false;
            if (firstId && !navigate(tabs.front(), folders[firstSlot], firstId.get())) return false;
            showFolder(tabs[slot]);
        }
    }
    if (!intact()) return false;
    if (serial && expected != order[anchor]) {
        selectTabByIndex(frame, anchor);
        expected = order[anchor];
    }
    return complete && intact() && expected == order[anchor];
}

struct Session {
    std::wstring filePath;
    PCWSTR legacyKey;
    HWND lastFrame = nullptr;
    Locations snapshot, pending, partialRestore;
    DWORD activeIndex = 0, savedIndex = 0;
    bool preservePending = false;
    bool restoreOnOpen;
    Session(std::wstring storage, bool startEmpty, PCWSTR legacy = sessionKey)
        : filePath(std::move(storage)), legacyKey(legacy), restoreOnOpen(startEmpty) {
        pending = loadSession(filePath.c_str(), savedIndex);
        if (pending.empty()) {
            pending = loadLegacySession(legacyKey, savedIndex);
            if (pending.empty() || !saveSession(filePath.c_str(), pending, savedIndex)) return;
            DWORD index = 0;
            if (loadSession(filePath.c_str(), index) != pending || index != savedIndex) return;
        }
        clearMatchingLegacySession(legacyKey, pending, savedIndex);
    }

    std::vector<HWND> order;
    Locations expected, shrinking;
    ULONGLONG settleUntil = 0, smallerSince = 0;

    bool settling() const {
        return (restoreOnOpen && !pending.empty()) ||
               (preservePending && GetTickCount64() < settleUntil) || !shrinking.empty();
    }

    void tick(IShellWindows* windows, const std::vector<HWND>& frames) {
        if (lastFrame && std::find(frames.begin(), frames.end(), lastFrame) == frames.end()) {
            if (!preservePending && !snapshot.empty()) {
                pending = snapshot;
                savedIndex = activeIndex;
                saveSession(filePath.c_str(), pending, savedIndex);
            }
            restoreOnOpen = true;
            lastFrame = nullptr;
        }
        if (frames.size() > 1) {
            lastFrame = nullptr;
            restoreOnOpen = false;
        }
        if (!lastFrame) {
            snapshot.clear();
            order.clear();
            preservePending = false;
            expected.clear();
            partialRestore.clear();
            shrinking.clear();
        }
        if (frames.size() != 1) return;

        const HWND frame = frames.front();
        lastFrame = frame;
        if (!IsWindowVisible(frame) || !IsWindowEnabled(frame)) return;
        auto tabs = readTabs(windows, frame);
        if (tabs.empty()) return;
        if (restoreOnOpen && !pending.empty() && tabs.size() == 1) {
            auto& tab = tabs.front();
            // A shortcut can briefly register as Home. Recheck this exact
            // view before navigating, without delaying explicit folders.
            if (isLandingPage(tab.path) &&
                (stopped(45) || activeTab(frame) != tab.handle || tabCount(frame) != 1 ||
                 !equalPath(location(tab.browser.Get()), tab.path))) return;
            restoreOnOpen = false;
            auto plan = planRestore(pending, savedIndex, tab.path);
            preservePending = true;
            const bool opened = restore(windows, frame, std::move(tabs), plan, order);
            expected = std::move(plan.folders);
            settleUntil = GetTickCount64() + (opened ? 2400 : 850);
            tabs = readTabs(windows, frame);
        }
        restoreOnOpen = false;
        Locations actual;
        DWORD selected = 0;
        if (!snapshotOf(tabs, activeTab(frame), order, actual, selected)) return;
        const auto now = GetTickCount64();
        if (preservePending) {
            // Never let a partly built strip or transient Home page replace
            // the last complete session. A subsequent edit is a new session.
            if (!matches(actual, expected)) {
                if (now < settleUntil) return;
                if (partialRestore.empty()) partialRestore = actual;
                if (matches(partialRestore, actual)) return;
            }
            preservePending = false;
            partialRestore.clear();
            expected.clear();
        }
        if (actual.size() < snapshot.size()) {
            if (!matches(shrinking, actual)) {
                shrinking = actual;
                smallerSince = now;
                return;
            }
            if (now - smallerSince < 120) return;
        }
        shrinking.clear();
        snapshot = std::move(actual);
        activeIndex = selected;
    }
};

static BOOL CALLBACK collectExplorerFrame(HWND window, LPARAM context) {
    if (hasClass(window, L"CabinetWClass"))
        reinterpret_cast<std::vector<HWND>*>(context)->push_back(window);
    return TRUE;
}

static std::vector<HWND> explorerFrames() {
    std::vector<HWND> frames;
    EnumWindows(collectExplorerFrame, reinterpret_cast<LPARAM>(&frames));
    return frames;
}

// Out-of-context WinEvents are delivered to the thread that registered them.
// The callback only requests a scan; COM work stays outside the callback.
struct ExplorerEvents {
    std::vector<HWND> frames;
    bool changed = false;
};
static thread_local ExplorerEvents* observedEvents;

static void CALLBACK explorerEvent(HWINEVENTHOOK, DWORD event, HWND window,
                                   LONG object, LONG child, DWORD, DWORD) {
    if (!observedEvents || !window || child != CHILDID_SELF) return;
    if (event != EVENT_SYSTEM_FOREGROUND && object != OBJID_WINDOW) return;
    const auto& frames = observedEvents->frames;
    // A destroyed HWND may already have lost its class name.
    if (std::find(frames.begin(), frames.end(), window) != frames.end() ||
        hasClass(window, L"CabinetWClass")) {
        observedEvents->changed = true;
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

static DWORD WINAPI run(void*) {
    DWORD shellPid = 0;
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 0;
    {
        ExplorerEvents events;
        observedEvents = &events;
        std::vector<ProcessEvents> hooks;
        // A new window can run in a separate Explorer process.
        auto foreground = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                          explorerEvent, 0, 0, WINEVENT_OUTOFCONTEXT);
        events.frames = explorerFrames();
        std::vector<RecentFolder> recent;
        recentFolders = &recent;
        Session session(sessionFilePath(), events.frames.empty());
        ComPtr<IShellWindows> windows;
        ULONGLONG due = 0;
        ULONGLONG settleUntil = GetTickCount64() + 1100;
        while (!stopped(0)) {
            MSG message;
            for (int i = 0; i < 64 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++i)
                DispatchMessageW(&message);
            auto now = GetTickCount64();
            if (events.changed) {
                events.changed = false;
                settleUntil = now + 1100;
                due = (std::min)(due, now + (session.settling() ? 12 : 65));
            }
            if (now >= due) {
                DWORD currentShellPid = 0;
                GetWindowThreadProcessId(GetShellWindow(), &currentShellPid);
                if (currentShellPid != shellPid) {
                    // The tool can outlive Explorer and its COM server.
                    recent.clear();
                    windows.Reset();
                    shellPid = currentShellPid;
                }
                events.frames = explorerFrames();
                bool hooksReady = watchExplorerProcesses(hooks, shellPid, events.frames);
                if (!windows && shellPid)
                    CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&windows));
                if (windows) session.tick(windows.Get(), events.frames);
                DWORD interval = events.frames.empty() ? 5000 : 3000;
                if (!windows || !hooksReady || !foreground) interval = 350;
                if (events.frames.size() == 1) {
                    if (session.settling() && (now < settleUntil || now < session.settleUntil))
                        interval = 70;
                    else if (now < settleUntil)
                        interval = 140;
                }
                due = GetTickCount64() + interval;
            }
            now = GetTickCount64();
            DWORD timeout = now < due ? static_cast<DWORD>(due - now) : 0;
            if (MsgWaitForMultipleObjectsEx(1, &stopEvent, timeout, QS_ALLINPUT,
                                            MWMO_INPUTAVAILABLE) == WAIT_FAILED) break;
        }
        recentFolders = nullptr;
        observedEvents = nullptr;
        if (foreground) UnhookWinEvent(foreground);
        for (const auto& hook : hooks) hook.close();
    }
    CoUninitialize();
    return 0;
}

static bool accountAllowed() {
    PCWSTR configuredSid = Wh_GetStringSetting(L"accountSid");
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

BOOL WhTool_ModInit() {
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent) return FALSE;
    observing = accountAllowed();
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
    if (accountAllowed() == observing) return;
    WhTool_ModUninit();
    if (!WhTool_ModInit()) ExitProcess(1);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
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

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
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
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

// ==WindhawkMod==
// @id              everything-in-explorer
// @name            Everything in File Explorer
// @description     Replaces File Explorer search with instant Everything results directly in your folder.
// @version         1.0.0
// @author          gilnett
// @github          https://github.com/gilnett
// @donateUrl       https://buymeacoffee.com/gilnett
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid -lpropsys
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Everything in File Explorer

Type in File Explorer's normal search box and get instant results from
[Everything](https://www.voidtools.com/) instead of waiting for Windows Search.

## How to install
1. Download and install **Everything** (version 1.4 or 1.5a) from the official
   [voidtools download page](https://www.voidtools.com/downloads/).
2. Make sure Everything is running in the background (system tray or service).
3. Enable this mod in Windhawk.

## Features
- **Instant search in any folder**: Search inside the current folder, only its direct files, or across all indexed drives.
- **Works just like normal files**: Icons, right-click menu, properties, and drag-and-drop work as expected.
- **Automatic fallback**: Unsupported or virtual folders automatically fall back to normal Windows Search.
- **Multiple tabs**: Simultaneous searches across multiple tabs are not yet supported and are coming soon.

## Compatibility
- Windows 11 (22H2, 23H2, 24H2 and newer)
- Works on 64-bit (x64), 32-bit (x86), and ARM64 systems

## Settings
- **Search scope**: Search the current folder and subfolders, the current folder only, or all indexed drives.
- **Maximum results**: Maximum number of results to show (`-1` for 1,000,000 default limit, `0` for unlimited).
- **Include folders**: Show matching folders alongside files.
- **Include hidden & system files**: Show hidden and system files in results.
- **Enable debug logging**: Record diagnostic details in Windhawk logs for troubleshooting.

## Support
If you find this mod useful, you can support its development and maintenance:
- [Support on Buy Me a Coffee](https://buymeacoffee.com/gilnett)

## Credits
- Built with the official Windhawk API.
- Search engine powered by [Voidtools Everything](https://www.voidtools.com/).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- searchScope: currentFolder
  $name: Search scope
  $description: Restrict search to current folder or search globally across all indexed drives.
  $options:
    - currentFolder: Current folder and subfolders
    - currentFolderDirect: Current folder only (no subfolders)
    - global: Entire system (all drives)
- maxResults: -1
  $name: Maximum results
  $description: Maximum search results to display (-1 for default 1,000,000 safety limit, 0 for unlimited, or custom number).
- includeFolders: true
  $name: Include folders
  $description: Include matching folders in search results alongside files.
- includeSystemFiles: false
  $name: Include hidden & system files
  $description: Show hidden and system files in the search results view.
- enableLogging: false
  $name: Enable debug logging
  $description: Record diagnostic details in Windhawk logs for troubleshooting.
*/
// ==/WindhawkModSettings==

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <exdisp.h>
#include <knownfolders.h>
#include <ocidl.h>
#include <servprov.h>
#include <shellapi.h>
#include <shldisp.h>
#include <shlguid.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <strsafe.h>
#include <windows.h>

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include <windhawk_api.h>
#include <windhawk_utils.h>

#if defined(_MSC_VER) && !defined(_WIN64)
#define THISCALL __thiscall
#elif defined(__GNUC__) && !defined(_WIN64)
#define THISCALL __attribute__((thiscall))
#else
#define THISCALL __cdecl
#endif

namespace {

// ============================================================================
// GUIDs and Constants
// ============================================================================

// {7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}
inline constexpr GUID CLSID_EverythingSearchFolder = {
    0x7b39c2a2, 0x3e1f, 0x4e4c, {0x9e, 0x58, 0x2d, 0x9a, 0x7b, 0x1c, 0x4f, 0x60}};

#ifndef IID_IShellFolderViewCB
inline constexpr GUID IID_IShellFolderViewCB = {
    0x2047E320, 0x2749, 0x11D0, {0xA2, 0x34, 0x00, 0xA0, 0xC9, 0x22, 0x31, 0x96}};
#endif

constexpr GUID kPKEY_FMTID_Storage = {0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}};
constexpr GUID kPKEY_FMTID_ItemPath = {0xE3E0584C, 0xB788, 0x4A5A, {0xBB, 0x20, 0x7F, 0x5A, 0x44, 0xC9, 0xAC, 0xDD}};

constexpr PROPERTYKEY kPKEY_ItemNameDisplay = {kPKEY_FMTID_Storage, 10};
constexpr PROPERTYKEY kPKEY_ItemPathDisplay = {kPKEY_FMTID_ItemPath, 7};

#define PKEY_ItemNameDisplay kPKEY_ItemNameDisplay
#define PKEY_ItemPathDisplay kPKEY_ItemPathDisplay

inline HRESULT MakeCompareResult(int cmp) {
    return MAKE_HRESULT(SEVERITY_SUCCESS, 0, static_cast<WORD>(static_cast<SHORT>(cmp)));
}

// Global COM living object counter
static std::atomic<LONG> g_objectCount{0};
static std::atomic<bool> g_unloading{false};

// ============================================================================
// Multi-Explorer Instance Tracking (Volatile Clean Management)
// ============================================================================// ============================================================================
// Settings Management
// ============================================================================

enum class SearchScope {
    CurrentFolder,
    CurrentFolderDirect,
    Global,
};

struct Settings {
    SearchScope searchScope = SearchScope::CurrentFolder;
    int32_t maxResults = -1;
    bool includeFolders = true;
    bool includeSystemFiles = false;
    bool enableLogging = false;
} g_settings;

inline DWORD GetEffectiveMaxResults(DWORD totAvailable) {
    if (g_settings.maxResults > 0) {
        return static_cast<DWORD>(g_settings.maxResults);
    }
    if (g_settings.maxResults == 0) {
        return totAvailable;
    }
    return (totAvailable < 1000000) ? totAvailable : 1000000;
}

inline bool HasSearchableAlphanumeric(const std::wstring& query) {
    if (query.empty()) {
        return false;
    }
    std::vector<WORD> charTypes(query.size(), 0);
    if (::GetStringTypeW(CT_CTYPE1, query.data(), static_cast<int>(query.size()), charTypes.data())) {
        for (WORD type : charTypes) {
            if (type & (C1_ALPHA | C1_DIGIT)) {
                return true;
            }
        }
    }
    return false;
}

[[maybe_unused]] void Log(const wchar_t* format, ...) {
    if (!g_settings.enableLogging)
        return;
    wchar_t buffer[1024];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(buffer, ARRAYSIZE(buffer), _TRUNCATE, format, args);
    va_end(args);
    Wh_Log(L"[SYMBOLS] %s", buffer);
}

// ============================================================================
// Forward Declarations & Helpers
// ============================================================================

template <typename T>
class ComPtr {
  public:
    ComPtr() = default;
    ComPtr(std::nullptr_t) : m_ptr(nullptr) {}
    ~ComPtr() {
        Reset();
    }
    ComPtr(const ComPtr& o) : m_ptr(o.m_ptr) {
        if (m_ptr)
            m_ptr->AddRef();
    }
    ComPtr& operator=(const ComPtr& o) {
        if (this != std::addressof(o)) {
            Reset();
            m_ptr = o.m_ptr;
            if (m_ptr)
                m_ptr->AddRef();
        }
        return *this;
    }
    ComPtr(ComPtr&& o) noexcept : m_ptr(o.m_ptr) {
        o.m_ptr = nullptr;
    }
    ComPtr& operator=(ComPtr&& o) noexcept {
        if (this != std::addressof(o)) {
            Reset();
            m_ptr = o.m_ptr;
            o.m_ptr = nullptr;
        }
        return *this;
    }
    ComPtr& operator=(T* ptr) {
        if (m_ptr != ptr) {
            Reset();
            m_ptr = ptr;
            if (m_ptr)
                m_ptr->AddRef();
        }
        return *this;
    }
    T* Get() const {
        return m_ptr;
    }
    T** Put() {
        Reset();
        return &m_ptr;
    }
    T** operator&() {
        return Put();
    }
    T* operator->() const {
        return m_ptr;
    }
    operator bool() const {
        return m_ptr != nullptr;
    }

    void Reset() {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = nullptr;
        }
    }

  private:
    T* m_ptr = nullptr;
};

inline std::wstring GetThisPcDisplayName() {
    ComPtr<IShellItem> spItem;
    if (SUCCEEDED(::SHGetKnownFolderItem(FOLDERID_ComputerFolder, KF_FLAG_DEFAULT, nullptr, IID_PPV_ARGS(&spItem))) && spItem) {
        PWSTR psz = nullptr;
        if (SUCCEEDED(spItem->GetDisplayName(SIGDN_NORMALDISPLAY, &psz)) && psz) {
            std::wstring res = psz;
            ::CoTaskMemFree(psz);
            if (!res.empty())
                return res;
        }
    }
    const bool isFrench = (PRIMARYLANGID(::GetUserDefaultUILanguage()) == LANG_FRENCH);
    return isFrench ? L"Ce PC" : L"This PC";
}

inline std::wstring GetFolderDisplayName(const std::wstring& folderPath) {
    if (folderPath.empty()) {
        return GetThisPcDisplayName();
    }

    ComPtr<IShellItem> spItem;
    if (SUCCEEDED(::SHCreateItemFromParsingName(folderPath.c_str(), nullptr, IID_PPV_ARGS(&spItem))) && spItem) {
        PWSTR pszName = nullptr;
        if (SUCCEEDED(spItem->GetDisplayName(SIGDN_NORMALDISPLAY, &pszName)) && pszName) {
            std::wstring name = pszName;
            ::CoTaskMemFree(pszName);
            if (!name.empty())
                return name;
        }
    }

    const wchar_t* pName = ::PathFindFileNameW(folderPath.c_str());
    if (pName && *pName)
        return pName;
    return folderPath;
}

inline std::wstring LoadMuiString(const wchar_t* resourceId, const wchar_t* fallback) {
    wchar_t buffer[512]{};
    if (::SHLoadIndirectString(resourceId, buffer, static_cast<UINT>(ARRAYSIZE(buffer)), nullptr) == S_OK) {
        if (buffer[0] != L'\0') {
            return buffer;
        }
    }
    return fallback;
}

inline std::wstring FormatWithFolder(const std::wstring& pattern, const std::wstring& folder) {
    const size_t pos = pattern.find(L"%s");
    if (pos == std::wstring::npos) {
        return pattern + L" " + folder;
    }
    std::wstring result = pattern;
    result.replace(pos, 2, folder);
    return result;
}

inline std::wstring GetSearchFolderTitle(const std::wstring& folderDisplayNameOrPath) {
    std::wstring folderName;
    if (folderDisplayNameOrPath.empty()) {
        folderName = GetThisPcDisplayName();
    } else if (::PathIsDirectoryW(folderDisplayNameOrPath.c_str()) || folderDisplayNameOrPath.find(L'\\') != std::wstring::npos) {
        folderName = GetFolderDisplayName(folderDisplayNameOrPath);
    } else {
        folderName = folderDisplayNameOrPath;
    }

    const std::wstring pattern = LoadMuiString(L"@shell32.dll,-34132", L"Search results in %s");
    return FormatWithFolder(pattern, folderName);
}

// ============================================================================
// Everything IPC Protocol
// ============================================================================
#define EVERYTHING_IPC_COPYDATAQUERYW 2
#define EVERYTHING_IPC_COPYDATA_QUERY2W 18
#define EVERYTHING_IPC_FOLDER 0x00000001

#define EVERYTHING_IPC_QUERY2_REQUEST_NAME 0x00000001
#define EVERYTHING_IPC_QUERY2_REQUEST_PATH 0x00000002
#define EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME 0x00000004
#define EVERYTHING_IPC_QUERY2_REQUEST_EXTENSION 0x00000008
#define EVERYTHING_IPC_QUERY2_REQUEST_SIZE 0x00000010
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED 0x00000020
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED 0x00000040
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_ACCESSED 0x00000080
#define EVERYTHING_IPC_QUERY2_REQUEST_ATTRIBUTES 0x00000100

#pragma pack(push, 1)

typedef struct {
    DWORD reply_hwnd;
    DWORD reply_copydata_message;
    DWORD search_flags;
    DWORD offset;
    DWORD max_results;
    DWORD request_flags;
    DWORD sort_type;
} EVERYTHING_IPC_QUERY2;

typedef struct {
    DWORD flags;
    DWORD data_offset;
} EVERYTHING_IPC_ITEM2;

typedef struct {
    DWORD totitems;
    DWORD numitems;
    DWORD offset;
    DWORD request_flags;
    DWORD sort_type;
} EVERYTHING_IPC_LIST2;

struct EVERYTHING_IPC_QUERYW {
    DWORD reply_hwnd;
    DWORD reply_copydata_message;
    DWORD search_flags;
    DWORD offset;
    DWORD max_results;
    WCHAR search_string[1];
};

struct EVERYTHING_IPC_ITEMW {
    DWORD flags;
    DWORD filename_offset;
    DWORD path_offset;
};

struct EVERYTHING_IPC_LISTW {
    DWORD totfolders;
    DWORD totfiles;
    DWORD totitems;
    DWORD numfolders;
    DWORD numfiles;
    DWORD numitems;
    DWORD offset;
    EVERYTHING_IPC_ITEMW items[1];
};

#pragma pack(pop)

namespace esx {

enum QueryFlags : uint32_t {
    ScopeToFolder = 1u << 0,
    IncludeFolders = 1u << 1,
    IncludeSubfolders = 1u << 2,
};

struct QueryRequest {
    uint32_t seq = 0;
    int32_t maxResults = -1;
    uint32_t flags = 0;
    std::wstring folder;
    std::wstring folderDisplayName;
    std::wstring query;
};

struct QueryResultItem {
    std::wstring fullPath;
    uint64_t fileSize = 0;
    FILETIME dateModified{0, 0};
    DWORD fileAttributes = 0;
    bool isFolder = false;
};

inline bool IsFileSystemPath(const std::wstring& path) {
    if (path.size() >= 3 && path[1] == L':' && (path[2] == L'\\' || path[2] == L'/')) {
        return true;
    }
    if (path.size() >= 2 && path[0] == L'\\' && path[1] == L'\\') {
        return true;
    }
    return false;
}

} // namespace esx
// ============================================================================
// Multi-Tab / Multi-Search Session Architecture (Strict Tab Isolation)
// ============================================================================

struct SearchSession {
    std::wstring query;
    std::wstring folderScope;
    std::wstring folderDisplayName;
    std::wstring effectiveQuery;
    uint32_t querySeq = 0;
    std::vector<esx::QueryResultItem> items;
    DWORD totAvailable = 0;
    bool loaded = false;
    uint64_t lastAccessTick = 0;
    std::mutex sessionMutex;
    std::condition_variable batchCv;
    bool isFetchingBatch = false;
    std::atomic<bool> isCancelled{false};
};

// ============================================================================
// Window & Hierarchy Helpers
// ============================================================================

HWND AncestorWithClass(HWND hwnd, PCWSTR className) {
    while (hwnd) {
        wchar_t current[64]{};
        if (::GetClassNameW(hwnd, current, ARRAYSIZE(current)) && wcscmp(current, className) == 0) {
            return hwnd;
        }
        HWND parent = ::GetParent(hwnd);
        if (!parent || parent == hwnd) {
            parent = ::GetAncestor(hwnd, GA_PARENT);
        }
        if (parent == hwnd) {
            break;
        }
        hwnd = parent;
    }
    return nullptr;
}

bool IsVerifiedShellTabWindow(HWND hwnd) {
    if (!hwnd || !::IsWindow(hwnd)) {
        return false;
    }

    wchar_t className[64]{};
    return ::GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
           wcscmp(className, L"ShellTabWindowClass") == 0;
}

HWND GetTabHwndFromSite(IUnknown* pUnkSite) {
    if (!pUnkSite) {
        return nullptr;
    }
    ComPtr<IShellBrowser> spBrowser;
    if (SUCCEEDED(IUnknown_QueryService(pUnkSite, SID_SShellBrowser, IID_PPV_ARGS(&spBrowser))) ||
        SUCCEEDED(pUnkSite->QueryInterface(IID_PPV_ARGS(&spBrowser))) ||
        SUCCEEDED(IUnknown_QueryService(pUnkSite, SID_STopLevelBrowser, IID_PPV_ARGS(&spBrowser)))) {
        HWND hBrowserWnd = nullptr;
        if (SUCCEEDED(spBrowser->GetWindow(&hBrowserWnd)) && hBrowserWnd) {
            HWND hTab = AncestorWithClass(hBrowserWnd, L"ShellTabWindowClass");
            if (IsVerifiedShellTabWindow(hTab)) {
                return hTab;
            }
        }
    }
    ComPtr<IOleWindow> spOleWindow;
    if (SUCCEEDED(pUnkSite->QueryInterface(IID_PPV_ARGS(&spOleWindow))) && spOleWindow) {
        HWND hWnd = nullptr;
        if (SUCCEEDED(spOleWindow->GetWindow(&hWnd)) && hWnd) {
            HWND hTab = AncestorWithClass(hWnd, L"ShellTabWindowClass");
            if (IsVerifiedShellTabWindow(hTab)) {
                return hTab;
            }
        }
    }
    return nullptr;
}

ComPtr<IUnknown> GetTabIdentityFromSite(IUnknown* pUnkSite) {
    ComPtr<IUnknown> tabIdentity;
    if (!pUnkSite)
        return tabIdentity;
    IUnknown_QueryService(pUnkSite, SID_SShellBrowser, IID_PPV_ARGS(&tabIdentity));
    return tabIdentity;
}

ComPtr<IUnknown> GetTabIdentityFromDefView(void* pDefView) {
    return GetTabIdentityFromSite(static_cast<IUnknown*>(pDefView));
}

HWND GetTabHwndFromDefView(void* pDefView) {
    if (!pDefView) {
        return nullptr;
    }

    auto* pUnk = static_cast<IUnknown*>(pDefView);
    HWND hViewWnd = nullptr;
    ComPtr<IOleWindow> spOleWindow;
    if (SUCCEEDED(pUnk->QueryInterface(IID_PPV_ARGS(&spOleWindow))) && spOleWindow) {
        if (SUCCEEDED(spOleWindow->GetWindow(&hViewWnd)) && hViewWnd) {
            HWND hTab = AncestorWithClass(hViewWnd, L"ShellTabWindowClass");
            if (IsVerifiedShellTabWindow(hTab)) {
                return hTab;
            }
        }
    }
    ComPtr<IShellBrowser> spBrowser;
    if (SUCCEEDED(IUnknown_QueryService(pUnk, SID_SShellBrowser, IID_PPV_ARGS(&spBrowser))) ||
        SUCCEEDED(IUnknown_QueryService(pUnk, SID_STopLevelBrowser, IID_PPV_ARGS(&spBrowser)))) {
        HWND hBrowserWnd = nullptr;
        if (SUCCEEDED(spBrowser->GetWindow(&hBrowserWnd)) && hBrowserWnd) {
            HWND hTab = AncestorWithClass(hBrowserWnd, L"ShellTabWindowClass");
            if (IsVerifiedShellTabWindow(hTab)) {
                return hTab;
            }
        }
    }
    return nullptr;
}

// ============================================================================
// Per-Tab Context Management (Deterministic Isolation)
// ============================================================================

struct TabContext {
    ComPtr<IUnknown> tabIdentity;
    HWND shellTabHwnd = nullptr;
    mutable std::mutex ctxMutex;
    std::wstring baseFolderPath;
    std::wstring baseFolderDisplayName;
    std::wstring pendingSearchQuery;
    esx::QueryRequest activeRequest;
    std::shared_ptr<SearchSession> session;
    std::atomic<bool> isSearching{false};
    uint64_t lastAccessTick = 0;

    std::shared_ptr<SearchSession> GetSession() const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        return session;
    }

    void SetSession(const std::shared_ptr<SearchSession>& newSession) {
        std::shared_ptr<SearchSession> oldSession;
        {
            std::lock_guard<std::mutex> lock(ctxMutex);
            oldSession = std::move(session);
            session = newSession;
        }
        if (oldSession && oldSession != newSession) {
            oldSession->isCancelled.store(true);
            std::lock_guard<std::mutex> lock(oldSession->sessionMutex);
            oldSession->batchCv.notify_all();
        }
    }

    void ClearSearch() {
        isSearching.store(false);
        {
            std::lock_guard<std::mutex> lock(ctxMutex);
            pendingSearchQuery.clear();
            activeRequest = {};
        }
        SetSession(nullptr);
    }

    std::wstring GetPendingQuery() const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        return pendingSearchQuery;
    }

    void SetPendingQuery(const std::wstring& query) {
        std::lock_guard<std::mutex> lock(ctxMutex);
        pendingSearchQuery = query;
    }

    void SetBaseFolder(const std::wstring& path, const std::wstring& displayName) {
        std::lock_guard<std::mutex> lock(ctxMutex);
        baseFolderPath = path;
        baseFolderDisplayName = displayName;
    }

    void SnapshotSearchContext(std::wstring& outPath, std::wstring& outDisplayName) const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        outPath = baseFolderPath;
        outDisplayName = baseFolderDisplayName;
    }

    void SnapshotDisplayInfo(std::wstring& outDisplayName, std::wstring& outQuery) const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        outDisplayName = baseFolderDisplayName;
        outQuery = activeRequest.query;
    }

    void SetActiveRequest(const esx::QueryRequest& request) {
        std::lock_guard<std::mutex> lock(ctxMutex);
        activeRequest = request;
    }
};

class TabContextManager {
  public:
    static TabContextManager& Instance() {
        static TabContextManager s_instance;
        return s_instance;
    }

    std::shared_ptr<TabContext> GetOrCreate(IUnknown* tabIdentity, HWND shellTabHwnd = nullptr) {
        std::shared_ptr<TabContext> evicted;
        std::shared_ptr<TabContext> ctx;
        if (!IsVerifiedShellTabWindow(shellTabHwnd)) {
            shellTabHwnd = nullptr;
        }
        {
            std::lock_guard<std::mutex> lock(m_mutex);

            if (shellTabHwnd) {
                auto it = m_tabsByHwnd.find(shellTabHwnd);
                if (it != m_tabsByHwnd.end()) {
                    it->second->lastAccessTick = ::GetTickCount64();
                    if (tabIdentity && !m_tabs.contains(tabIdentity)) {
                        std::erase_if(m_tabs, [&](const auto& entry) { return entry.second == it->second; });
                        m_tabs.emplace(tabIdentity, it->second);
                    }
                    return it->second;
                }
            }

            if (tabIdentity) {
                auto it = m_tabs.find(tabIdentity);
                if (it != m_tabs.end()) {
                    const HWND existingTab = it->second->shellTabHwnd;
                    if (!shellTabHwnd || !existingTab || existingTab == shellTabHwnd) {
                        it->second->lastAccessTick = ::GetTickCount64();
                        if (shellTabHwnd && !existingTab) {
                            it->second->shellTabHwnd = shellTabHwnd;
                            m_tabsByHwnd.emplace(shellTabHwnd, it->second);
                        }
                        return it->second;
                    }
                }
            }

            // Sentinel Rule 1 (Bounded Growth LRU) : Cap active tab contexts
            constexpr size_t kMaxTabs = 32;
            if (m_contexts.size() >= kMaxTabs) {
                uint64_t oldestTick = 0xFFFFFFFFFFFFFFFFULL;
                std::shared_ptr<TabContext> oldestContext;
                for (const auto& context : m_contexts) {
                    if (context->lastAccessTick < oldestTick) {
                        oldestTick = context->lastAccessTick;
                        oldestContext = context;
                    }
                }
                if (oldestContext) {
                    evicted = std::move(oldestContext);
                    std::erase_if(m_tabs, [&](const auto& entry) { return entry.second == evicted; });
                    std::erase_if(m_tabsByHwnd, [&](const auto& entry) { return entry.second == evicted; });
                    std::erase_if(m_contexts, [&](const auto& context) { return context == evicted; });
                }
            }

            ctx = std::make_shared<TabContext>();
            ctx->tabIdentity = tabIdentity;
            ctx->shellTabHwnd = shellTabHwnd;
            ctx->lastAccessTick = ::GetTickCount64();
            m_contexts.push_back(ctx);
            if (tabIdentity) {
                if (!m_tabs.contains(tabIdentity)) {
                    m_tabs.emplace(tabIdentity, ctx);
                }
            }
            if (shellTabHwnd) {
                m_tabsByHwnd.emplace(ctx->shellTabHwnd, ctx);
            }
        }
        return ctx;
    }

    std::shared_ptr<TabContext> Find(IUnknown* tabIdentity, HWND shellTabHwnd = nullptr) {
        if (!IsVerifiedShellTabWindow(shellTabHwnd)) {
            shellTabHwnd = nullptr;
        }
        std::lock_guard<std::mutex> lock(m_mutex);
        if (shellTabHwnd) {
            auto it = m_tabsByHwnd.find(shellTabHwnd);
            if (it != m_tabsByHwnd.end()) {
                it->second->lastAccessTick = ::GetTickCount64();
                return it->second;
            }
        }
        if (tabIdentity) {
            auto it = m_tabs.find(tabIdentity);
            if (it != m_tabs.end()) {
                if (!shellTabHwnd || !it->second->shellTabHwnd ||
                    it->second->shellTabHwnd == shellTabHwnd) {
                    it->second->lastAccessTick = ::GetTickCount64();
                    return it->second;
                }
            }
        }
        return nullptr;
    }

    void ClearAll() {
        std::unordered_map<IUnknown*, std::shared_ptr<TabContext>> removed;
        std::unordered_map<HWND, std::shared_ptr<TabContext>> removedByHwnd;
        std::vector<std::shared_ptr<TabContext>> removedContexts;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            removed.swap(m_tabs);
            removedByHwnd.swap(m_tabsByHwnd);
            removedContexts.swap(m_contexts);
        }
    }

  private:
    TabContextManager() = default;
    std::mutex m_mutex;
    std::unordered_map<IUnknown*, std::shared_ptr<TabContext>> m_tabs;
    std::unordered_map<HWND, std::shared_ptr<TabContext>> m_tabsByHwnd;
    std::vector<std::shared_ptr<TabContext>> m_contexts;
};

// ============================================================================
// PIDL Management
// ============================================================================
#pragma pack(push, 1)
struct ItemPidlData {
    USHORT cb = 0;
    USHORT magic = 0;
    BYTE isFolder = 0;
    BYTE reserved = 0;
    uint64_t fileSize = 0;
    FILETIME dateModified{0, 0};
    DWORD fileAttributes = 0;
    WCHAR path[1];
};
#pragma pack(pop)

constexpr USHORT kRootMagic = 0x5345;
constexpr USHORT kItemMagic = 0x4945;
constexpr size_t kItemHeaderSize = sizeof(USHORT) * 2 + sizeof(BYTE) * 2 + sizeof(uint64_t) + sizeof(FILETIME) + sizeof(DWORD);

PIDLIST_RELATIVE CreateItemPidl(const esx::QueryResultItem& item) {
    const size_t pathBytes = (item.fullPath.size() + 1) * sizeof(WCHAR);
    const size_t totalBytes = kItemHeaderSize + pathBytes + sizeof(USHORT);
    auto* raw = static_cast<BYTE*>(::CoTaskMemAlloc(totalBytes));
    if (!raw)
        return nullptr;
    std::memset(raw, 0, totalBytes);

    auto* data = reinterpret_cast<ItemPidlData*>(raw);
    data->cb = static_cast<USHORT>(kItemHeaderSize + pathBytes);
    data->magic = kItemMagic;
    data->isFolder = item.isFolder ? 1 : 0;
    data->reserved = 0;
    data->fileSize = item.fileSize;
    data->dateModified = item.dateModified;
    data->fileAttributes = item.fileAttributes;
    std::memcpy(data->path, item.fullPath.c_str(), pathBytes);

    *reinterpret_cast<USHORT*>(raw + data->cb) = 0;
    return reinterpret_cast<PIDLIST_RELATIVE>(raw);
}

PIDLIST_RELATIVE CreateItemPidl(const std::wstring& path, bool isFolder = false) {
    esx::QueryResultItem item{};
    item.fullPath = path;
    item.isFolder = isFolder;
    return CreateItemPidl(item);
}

PIDLIST_ABSOLUTE CreateRootPidl() {
    const size_t totalBytes = kItemHeaderSize + sizeof(USHORT);
    auto* raw = static_cast<BYTE*>(::CoTaskMemAlloc(totalBytes));
    if (!raw)
        return nullptr;
    std::memset(raw, 0, totalBytes);

    auto* data = reinterpret_cast<ItemPidlData*>(raw);
    data->cb = static_cast<USHORT>(kItemHeaderSize);
    data->magic = kRootMagic;
    data->isFolder = 1;
    data->reserved = 0;
    data->fileSize = 0;
    data->dateModified = {0, 0};
    data->fileAttributes = 0;
    *reinterpret_cast<USHORT*>(raw + data->cb) = 0;
    return reinterpret_cast<PIDLIST_ABSOLUTE>(raw);
}

const ItemPidlData* GetPidlItemData(PCUIDLIST_RELATIVE pidl) {
    if (!pidl || pidl->mkid.cb < kItemHeaderSize)
        return nullptr;
    const auto* data = reinterpret_cast<const ItemPidlData*>(pidl);
    if (data->magic == kRootMagic) {
        pidl = reinterpret_cast<PCUIDLIST_RELATIVE>(reinterpret_cast<const BYTE*>(pidl) + pidl->mkid.cb);
        if (!pidl || pidl->mkid.cb < kItemHeaderSize)
            return nullptr;
        data = reinterpret_cast<const ItemPidlData*>(pidl);
    }
    if (data->magic == kItemMagic && data->cb >= kItemHeaderSize) {
        return data;
    }
    return nullptr;
}

inline const WCHAR* GetPidlPathPtr(PCUIDLIST_RELATIVE pidl, bool* pOutIsFolder = nullptr) {
    const auto* data = GetPidlItemData(pidl);
    if (!data)
        return nullptr;
    if (pOutIsFolder)
        *pOutIsFolder = (data->isFolder != 0);
    return data->path;
}

bool GetPidlPath(PCUIDLIST_ABSOLUTE pidl, std::wstring& path) {
    path.clear();
    const auto* data = GetPidlItemData(pidl);
    if (!data)
        return false;
    const size_t maxChars = (data->cb - kItemHeaderSize) / sizeof(WCHAR);
    if (maxChars > 0) {
        const size_t len = ::wcsnlen(data->path, maxChars);
        path.assign(data->path, len);
        return esx::IsFileSystemPath(path);
    }
    return false;
}

bool GetPidlIsFolder(PCUIDLIST_ABSOLUTE pidl, bool& isFolder) {
    const auto* data = GetPidlItemData(pidl);
    if (!data)
        return false;
    isFolder = (data->isFolder != 0);
    return true;
}
// ============================================================================
// Concurrent Multiplexed Everything IPC
// ============================================================================
constexpr size_t kIpcPoolSize = 4;

struct IpcPoolSlot {
    HWND hWnd = nullptr;
    HANDLE hDoneEvent = nullptr;
    std::mutex slotMutex;
    std::vector<esx::QueryResultItem> results;
    DWORD totAvailable = 0;
    DWORD expectedToken = 0;
    bool inUse = false;
    bool success = false;
};

static IpcPoolSlot g_ipcSlots[kIpcPoolSize];
static std::mutex g_ipcPoolMutex;
static std::mutex g_everythingIpcMutex;
static HANDLE g_hIpcSlotSemaphore = nullptr;
static DWORD g_dwIpcThreadId = 0;
static HANDLE g_hIpcThread = nullptr;
static HANDLE g_hIpcReadyEvent = nullptr;
static std::atomic<uint32_t> g_querySeqCounter{0};
static std::atomic<DWORD> g_replyTokenCounter{0};

static LRESULT CALLBACK EverythingReplyWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CLOSE:
        ::DestroyWindow(hWnd);
        return 0;

    case WM_DESTROY:
        return 0;

    case WM_COPYDATA: {
        auto* pcds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        if (!pcds || !pcds->lpData) {
            return FALSE;
        }

        HWND hEverything = ::FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION", nullptr);
        if (!hEverything) {
            hEverything = ::FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)", nullptr);
        }
        if (hEverything && reinterpret_cast<HWND>(wParam) != hEverything) {
            return FALSE;
        }

        IpcPoolSlot* slot = nullptr;
        for (size_t i = 0; i < kIpcPoolSize; ++i) {
            if (g_ipcSlots[i].hWnd == hWnd) {
                slot = &g_ipcSlots[i];
                break;
            }
        }
        if (!slot) {
            return FALSE;
        }

        std::lock_guard<std::mutex> slotLock(slot->slotMutex);

        if (slot->expectedToken == 0 || pcds->dwData != static_cast<ULONG_PTR>(slot->expectedToken)) {
            Log(L"[IPC] Reply ignored (token mismatch: got=%llu, expected=%lu)",
                static_cast<unsigned long long>(pcds->dwData), slot->expectedToken);
            return FALSE;
        }

        if (pcds->cbData >= sizeof(EVERYTHING_IPC_LIST2)) {
            const auto* plist = reinterpret_cast<const EVERYTHING_IPC_LIST2*>(pcds->lpData);
            const auto* base = reinterpret_cast<const BYTE*>(plist);
            const auto* items = reinterpret_cast<const EVERYTHING_IPC_ITEM2*>(plist + 1);

            slot->totAvailable = plist->totitems;
            slot->results.clear();
            slot->results.reserve(plist->numitems);

            for (DWORD i = 0; i < plist->numitems; ++i) {
                if (items[i].data_offset >= pcds->cbData) {
                    continue;
                }
                const BYTE* pData = base + items[i].data_offset;
                esx::QueryResultItem item{};
                item.isFolder = (items[i].flags & EVERYTHING_IPC_FOLDER) != 0;

                if (plist->request_flags & EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME) {
                    DWORD len = *reinterpret_cast<const DWORD*>(pData);
                    pData += sizeof(DWORD);
                    if (len > 0 && (pData + (len + 1) * sizeof(WCHAR) <= base + pcds->cbData)) {
                        item.fullPath.assign(reinterpret_cast<const WCHAR*>(pData), len);
                    }
                    pData += (len + 1) * sizeof(WCHAR);
                }

                if (plist->request_flags & EVERYTHING_IPC_QUERY2_REQUEST_SIZE) {
                    if (pData + sizeof(LARGE_INTEGER) <= base + pcds->cbData) {
                        LARGE_INTEGER li = *reinterpret_cast<const LARGE_INTEGER*>(pData);
                        item.fileSize = static_cast<uint64_t>(li.QuadPart);
                    }
                    pData += sizeof(LARGE_INTEGER);
                }

                if (plist->request_flags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED) {
                    if (pData + sizeof(FILETIME) <= base + pcds->cbData) {
                        item.dateModified = *reinterpret_cast<const FILETIME*>(pData);
                    }
                    pData += sizeof(FILETIME);
                }

                if (plist->request_flags & EVERYTHING_IPC_QUERY2_REQUEST_ATTRIBUTES) {
                    if (pData + sizeof(DWORD) <= base + pcds->cbData) {
                        item.fileAttributes = *reinterpret_cast<const DWORD*>(pData);
                    }
                    pData += sizeof(DWORD);
                }

                if (!item.fullPath.empty()) {
                    slot->results.push_back(std::move(item));
                }
            }
            slot->success = true;
            slot->expectedToken = 0;
            if (slot->hDoneEvent) {
                ::SetEvent(slot->hDoneEvent);
            }
            Log(L"[IPC] Reply received (token=%llu, items=%zu, tot=%lu)",
                static_cast<unsigned long long>(pcds->dwData), slot->results.size(), slot->totAvailable);
            return TRUE;
        }

        if (pcds->cbData >= (sizeof(EVERYTHING_IPC_LISTW) - sizeof(EVERYTHING_IPC_ITEMW))) {
            const auto* list = reinterpret_cast<const EVERYTHING_IPC_LISTW*>(pcds->lpData);
            const auto* base = reinterpret_cast<const BYTE*>(list);
            const size_t maxPossible = (pcds->cbData - (sizeof(EVERYTHING_IPC_LISTW) - sizeof(EVERYTHING_IPC_ITEMW))) / sizeof(EVERYTHING_IPC_ITEMW);
            const DWORD count = (list->numitems < maxPossible) ? list->numitems : static_cast<DWORD>(maxPossible);

            slot->totAvailable = list->totitems;
            slot->results.clear();
            slot->results.reserve(count);

            for (DWORD i = 0; i < count; ++i) {
                const auto& itm = list->items[i];
                if (itm.filename_offset && itm.filename_offset + sizeof(WCHAR) <= pcds->cbData &&
                    itm.path_offset && itm.path_offset + sizeof(WCHAR) <= pcds->cbData) {
                    const auto* name = reinterpret_cast<const WCHAR*>(base + itm.filename_offset);
                    const auto* path = reinterpret_cast<const WCHAR*>(base + itm.path_offset);
                    const size_t maxNameChars = (pcds->cbData - itm.filename_offset) / sizeof(WCHAR);
                    const size_t maxPathChars = (pcds->cbData - itm.path_offset) / sizeof(WCHAR);
                    const size_t nameLen = ::wcsnlen(name, maxNameChars);
                    const size_t pathLen = ::wcsnlen(path, maxPathChars);
                    if (nameLen >= maxNameChars || pathLen >= maxPathChars)
                        continue;

                    std::wstring full(path, pathLen);
                    if (!full.empty() && full.back() != L'\\')
                        full += L'\\';
                    full.append(name, nameLen);

                    esx::QueryResultItem res{};
                    res.fullPath = std::move(full);
                    res.isFolder = (itm.flags & EVERYTHING_IPC_FOLDER) != 0;
                    slot->results.push_back(std::move(res));
                }
            }
            slot->success = true;
            slot->expectedToken = 0;
            if (slot->hDoneEvent) {
                ::SetEvent(slot->hDoneEvent);
            }
            Log(L"[IPC] Reply received (token=%llu, items=%zu, tot=%lu)",
                static_cast<unsigned long long>(pcds->dwData), slot->results.size(), slot->totAvailable);
            return TRUE;
        }
        break;
    }
    default:
        break;
    }
    return ::DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static DWORD WINAPI IpcThreadProc(LPVOID) {
    g_dwIpcThreadId = ::GetCurrentThreadId();
    ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    constexpr WCHAR kClassName[] = L"WindhawkEverythingPool_symbols";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = EverythingReplyWndProc;
    wc.hInstance = ::GetModuleHandleW(nullptr);
    wc.lpszClassName = kClassName;
    ::RegisterClassExW(&wc);

    for (size_t i = 0; i < kIpcPoolSize; ++i) {
        WCHAR szTitle[32]{};
        ::StringCchPrintfW(szTitle, ARRAYSIZE(szTitle), L"EverythingSlot_%zu", i);
        g_ipcSlots[i].hWnd = ::CreateWindowExW(0, kClassName, szTitle, WS_POPUP,
                                               0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
        if (g_ipcSlots[i].hWnd) {
            ::ChangeWindowMessageFilterEx(g_ipcSlots[i].hWnd, WM_COPYDATA, MSGFLT_ALLOW, nullptr);
        }
        g_ipcSlots[i].hDoneEvent = ::CreateEventW(nullptr, FALSE, FALSE, nullptr);
    }

    if (g_hIpcReadyEvent) {
        ::SetEvent(g_hIpcReadyEvent);
    }

    MSG msg;
    while (::GetMessageW(&msg, nullptr, 0, 0)) {
        ::TranslateMessage(&msg);
        ::DispatchMessageW(&msg);
    }

    for (size_t i = 0; i < kIpcPoolSize; ++i) {
        if (g_ipcSlots[i].hWnd) {
            ::DestroyWindow(g_ipcSlots[i].hWnd);
            g_ipcSlots[i].hWnd = nullptr;
        }
        if (g_ipcSlots[i].hDoneEvent) {
            ::CloseHandle(g_ipcSlots[i].hDoneEvent);
            g_ipcSlots[i].hDoneEvent = nullptr;
        }
    }
    ::UnregisterClassW(kClassName, wc.hInstance);
    ::CoUninitialize();
    return 0;
}

void EnsureIpcThreadInitialized() {
    std::lock_guard<std::mutex> lock(g_ipcPoolMutex);
    if (g_hIpcThread)
        return;

    if (!g_hIpcSlotSemaphore) {
        g_hIpcSlotSemaphore = ::CreateSemaphoreW(nullptr, kIpcPoolSize, kIpcPoolSize, nullptr);
    }
    g_hIpcReadyEvent = ::CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_hIpcThread = CreateThread(nullptr, 0, IpcThreadProc, nullptr, 0, nullptr);
    if (g_hIpcReadyEvent) {
        ::WaitForSingleObject(g_hIpcReadyEvent, 5000);
        ::CloseHandle(g_hIpcReadyEvent);
        g_hIpcReadyEvent = nullptr;
    }
}

bool QueryPageDirect(const std::wstring& query, DWORD offset, DWORD batchSize,
                     std::vector<esx::QueryResultItem>& outBatch, DWORD* pTotAvailable) {
    outBatch.clear();
    if (pTotAvailable)
        *pTotAvailable = 0;

    HWND hEverything = ::FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION", nullptr);
    if (!hEverything) {
        hEverything = ::FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)", nullptr);
    }
    if (!hEverything) {
        return false;
    }

    EnsureIpcThreadInitialized();

    if (!g_hIpcSlotSemaphore || ::WaitForSingleObject(g_hIpcSlotSemaphore, 3000) != WAIT_OBJECT_0) {
        Log(L"[IPC] Semaphore wait timed out or failed for slot acquisition");
        return false;
    }

    struct SemaphoreGuard {
        HANDLE hSem;
        ~SemaphoreGuard() {
            if (hSem) {
                ::ReleaseSemaphore(hSem, 1, nullptr);
            }
        }
    } semGuard{g_hIpcSlotSemaphore};

    size_t slotIdx = static_cast<size_t>(-1);
    {
        std::lock_guard<std::mutex> lock(g_ipcPoolMutex);
        for (size_t i = 0; i < kIpcPoolSize; ++i) {
            if (!g_ipcSlots[i].inUse && g_ipcSlots[i].hWnd) {
                g_ipcSlots[i].inUse = true;
                slotIdx = i;
                break;
            }
        }
    }

    if (slotIdx == static_cast<size_t>(-1)) {
        Log(L"[IPC] No available IPC pool slot despite semaphore acquisition");
        return false;
    }

    IpcPoolSlot& slot = g_ipcSlots[slotIdx];
    DWORD token = ++g_replyTokenCounter;
    if (token == 0) {
        token = ++g_replyTokenCounter;
    }

    {
        std::lock_guard<std::mutex> slotLock(slot.slotMutex);
        ::ResetEvent(slot.hDoneEvent);
        slot.success = false;
        slot.totAvailable = 0;
        slot.expectedToken = token;
        slot.results.clear();
    }

    const DWORD queryLen = static_cast<DWORD>(query.length());
    const DWORD querySize = sizeof(EVERYTHING_IPC_QUERY2) + (queryLen + 1) * sizeof(WCHAR);
    std::vector<BYTE> buf(querySize, 0);

    auto* q2 = reinterpret_cast<EVERYTHING_IPC_QUERY2*>(buf.data());
    q2->reply_hwnd = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(slot.hWnd));
    q2->reply_copydata_message = token;
    q2->search_flags = 0;
    q2->offset = offset;
    q2->max_results = batchSize;
    q2->request_flags = EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME |
                        EVERYTHING_IPC_QUERY2_REQUEST_SIZE |
                        EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED |
                        EVERYTHING_IPC_QUERY2_REQUEST_ATTRIBUTES;
    q2->sort_type = 1;

    auto* target = reinterpret_cast<WCHAR*>(buf.data() + sizeof(EVERYTHING_IPC_QUERY2));
    ::StringCchCopyW(target, queryLen + 1, query.c_str());

    COPYDATASTRUCT cds{};
    cds.dwData = EVERYTHING_IPC_COPYDATA_QUERY2W;
    cds.cbData = querySize;
    cds.lpData = buf.data();

    std::unique_lock<std::mutex> ipcLock(g_everythingIpcMutex);
    const ULONGLONG tStart = ::GetTickCount64();
    DWORD_PTR dwResult = 0;
    const LRESULT lr = ::SendMessageTimeoutW(hEverything, WM_COPYDATA,
                                             reinterpret_cast<WPARAM>(slot.hWnd),
                                             reinterpret_cast<LPARAM>(&cds),
                                             SMTO_ABORTIFHUNG, 3000, &dwResult);
    if (lr == 0) {
        Log(L"[IPC] SendMessageTimeoutW failed (token=%lu, err=0x%08X)", token, ::GetLastError());
    }

    bool ok = false;
    if (lr != 0) {
        const DWORD waitRes = ::WaitForSingleObject(slot.hDoneEvent, 3000);
        const ULONGLONG elapsed = ::GetTickCount64() - tStart;
        if (waitRes == WAIT_OBJECT_0) {
            std::lock_guard<std::mutex> slotLock(slot.slotMutex);
            if (slot.success) {
                outBatch = std::move(slot.results);
                if (pTotAvailable)
                    *pTotAvailable = slot.totAvailable;
                ok = true;
            }
        } else {
            std::lock_guard<std::mutex> slotLock(slot.slotMutex);
            slot.expectedToken = 0;
            Log(L"[IPC] Wait timeout (%llums, wait=0x%08X, token=%lu)", elapsed, waitRes, token);
        }
    } else {
        std::lock_guard<std::mutex> slotLock(slot.slotMutex);
        slot.expectedToken = 0;
    }

    {
        std::lock_guard<std::mutex> lock(g_ipcPoolMutex);
        slot.inUse = false;
    }

    return ok;
}
// ============================================================================
// Background Prefetch Worker Engine
// ============================================================================
static HANDLE g_hPrefetchThread = nullptr;
static HANDLE g_hPrefetchEvent = nullptr;
static std::mutex g_prefetchMutex;
static std::deque<std::shared_ptr<SearchSession>> g_prefetchQueue;
static std::atomic<bool> g_prefetchThreadRunning{false};

static DWORD WINAPI PrefetchThreadProc(LPVOID) {
    while (g_prefetchThreadRunning.load() && !g_unloading.load()) {
        std::shared_ptr<SearchSession> session;
        {
            std::lock_guard<std::mutex> lock(g_prefetchMutex);
            if (!g_prefetchQueue.empty()) {
                session = g_prefetchQueue.front();
                g_prefetchQueue.pop_front();
            }
        }

        if (!session) {
            if (g_hPrefetchEvent) {
                ::WaitForSingleObject(g_hPrefetchEvent, 500);
            }
            continue;
        }

        if (session->isCancelled.load()) {
            continue;
        }

        std::wstring queryToRun;
        DWORD offset = 0;
        DWORD batchSize = 0;
        bool needMore = false;
        {
            std::unique_lock<std::mutex> lock(session->sessionMutex);
            session->batchCv.wait(lock, [&session] {
                return !session->isFetchingBatch || session->isCancelled.load() || g_unloading.load();
            });
            if (session->isCancelled.load() || !session->loaded) {
                continue;
            }
            if (g_unloading.load()) {
                continue;
            }
            const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
            const DWORD effectiveLimit = (session->totAvailable < maxLimit) ? session->totAvailable : maxLimit;
            if (session->items.size() >= effectiveLimit) {
                continue;
            }

            session->isFetchingBatch = true;
            const DWORD remaining = effectiveLimit - static_cast<DWORD>(session->items.size());
            batchSize = (remaining < 2500) ? remaining : 2500;
            offset = static_cast<DWORD>(session->items.size());
            queryToRun = session->effectiveQuery;
        }

        std::vector<esx::QueryResultItem> fetchedBatch;
        DWORD tot = 0;
        const bool ok = QueryPageDirect(queryToRun, offset, batchSize, fetchedBatch, &tot);

        {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            session->isFetchingBatch = false;
            session->batchCv.notify_all();

            if (!session->isCancelled.load()) {
                if (ok && !fetchedBatch.empty()) {
                    session->items.insert(session->items.end(),
                                          std::make_move_iterator(fetchedBatch.begin()),
                                          std::make_move_iterator(fetchedBatch.end()));
                    const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
                    if (fetchedBatch.size() == batchSize && session->items.size() < maxLimit) {
                        needMore = true;
                    }
                } else {
                    session->totAvailable = static_cast<DWORD>(session->items.size());
                }
            }
        }

        if (needMore && !session->isCancelled.load() && !g_unloading.load()) {
            std::lock_guard<std::mutex> lock(g_prefetchMutex);
            g_prefetchQueue.push_back(session);
        }
    }
    return 0;
}

void EnsurePrefetchThreadInitialized() {
    std::lock_guard<std::mutex> lock(g_prefetchMutex);
    if (g_hPrefetchThread)
        return;

    g_hPrefetchEvent = ::CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_prefetchThreadRunning.store(true);
    g_hPrefetchThread = CreateThread(nullptr, 0, PrefetchThreadProc, nullptr, 0, nullptr);
}

void QueueSessionPrefetch(const std::shared_ptr<SearchSession>& session) {
    if (!session)
        return;
    EnsurePrefetchThreadInitialized();
    {
        std::lock_guard<std::mutex> lock(g_prefetchMutex);
        g_prefetchQueue.push_back(session);
    }
    if (g_hPrefetchEvent) {
        ::SetEvent(g_hPrefetchEvent);
    }
}
// ============================================================================
// Navigation Session Transfer (Direct Binding to CFolder)
// ============================================================================
// Pending sessions are keyed by tab so that simultaneous searches in several tabs cannot overwrite each other.
static std::mutex g_navSessionMutex;
struct PendingNavSession {
    ComPtr<IUnknown> tabIdentity;
    HWND tabHwnd = nullptr;
    std::shared_ptr<SearchSession> session;
};
static std::unordered_map<IUnknown*, PendingNavSession> g_navPending;
static std::unordered_map<HWND, PendingNavSession> g_navPendingByTab;

static void PublishNavPending(IUnknown* tabIdentity, HWND hTab, const std::shared_ptr<SearchSession>& session) {
    if (!IsVerifiedShellTabWindow(hTab)) {
        hTab = nullptr;
    }
    if (!tabIdentity || !session) {
        Log(L"[TAB] Navigation session not published: missing identity or session (pid=%lu, tab=%p)",
            ::GetCurrentProcessId(), hTab);
        return;
    }

    PendingNavSession replaced;
    size_t pendingCount = 0;
    {
        std::lock_guard<std::mutex> lock(g_navSessionMutex);
        auto& slot = hTab ? g_navPendingByTab[hTab] : g_navPending[tabIdentity];
        replaced = std::move(slot);
        slot.tabIdentity = tabIdentity;
        slot.tabHwnd = hTab;
        slot.session = session;
        pendingCount = g_navPending.size() + g_navPendingByTab.size();
    }
    if (replaced.session && replaced.session != session) {
        replaced.session->isCancelled.store(true);
        std::lock_guard<std::mutex> lock(replaced.session->sessionMutex);
        replaced.session->batchCv.notify_all();
    }
    uint32_t querySeq = 0;
    {
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        querySeq = session->querySeq;
    }
    Log(L"[TAB] Navigation session published (pid=%lu, tab=%p, identity=%p, seq=%u, pending=%zu)",
        ::GetCurrentProcessId(), hTab, tabIdentity, querySeq, pendingCount);
}

static std::shared_ptr<SearchSession> TakeNavPending(IUnknown* tabIdentity, HWND& hTab) {
    PendingNavSession pending;
    const bool hasVerifiedTab = IsVerifiedShellTabWindow(hTab);
    {
        std::lock_guard<std::mutex> lock(g_navSessionMutex);
        if (hasVerifiedTab) {
            auto it = g_navPendingByTab.find(hTab);
            if (it != g_navPendingByTab.end()) {
                pending = std::move(it->second);
                g_navPendingByTab.erase(it);
            }
        }
        if (tabIdentity) {
            auto it = g_navPending.find(tabIdentity);
            if (!pending.session && it != g_navPending.end() &&
                (!hasVerifiedTab || !it->second.tabHwnd || it->second.tabHwnd == hTab)) {
                pending = std::move(it->second);
                g_navPending.erase(it);
            }
        }
        if (!pending.session && hasVerifiedTab) {
            for (auto it = g_navPending.begin(); it != g_navPending.end(); ++it) {
                if (it->second.tabHwnd == hTab) {
                    pending = std::move(it->second);
                    g_navPending.erase(it);
                    break;
                }
            }
            if (!pending.session) {
                for (auto it = g_navPendingByTab.begin(); it != g_navPendingByTab.end(); ++it) {
                    if (it->second.tabHwnd == hTab) {
                        pending = std::move(it->second);
                        g_navPendingByTab.erase(it);
                        break;
                    }
                }
            }
        }
    }
    if (!pending.session) {
        return nullptr;
    }
    hTab = pending.tabHwnd;
    return std::move(pending.session);
}
// ============================================================================
// Shell Folder Implementation
// ============================================================================

class CFolder;

// {4B6E1C87-194D-4F2A-A2D9-5D8B4F1A3E20}
inline constexpr IID IID_IEverythingFolderInternal = {
    0x4b6e1c87, 0x194d, 0x4f2a, {0xa2, 0xd9, 0x5d, 0x8b, 0x4f, 0x1a, 0x3e, 0x20}};

struct IEverythingFolderInternal : public IUnknown {
    virtual void UpdateSession(const std::shared_ptr<SearchSession>& session, uint32_t seq) = 0;
    virtual HWND GetTabHwnd() const = 0;
    virtual ComPtr<IUnknown> GetTabIdentity() const = 0;
    virtual std::shared_ptr<SearchSession> GetSession() const = 0;
};

class CEnumIDList final : public IEnumIDList {
  public:
    CEnumIDList(CFolder* folder, HWND hwndOwner, DWORD grfFlags);
    ~CEnumIDList();

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;

    HRESULT STDMETHODCALLTYPE Next(ULONG celt, PITEMID_CHILD* rgelt, ULONG* pceltFetched) override;
    HRESULT STDMETHODCALLTYPE Skip(ULONG celt) override;
    HRESULT STDMETHODCALLTYPE Reset() override;
    HRESULT STDMETHODCALLTYPE Clone(IEnumIDList** ppenum) override;

  private:
    LONG m_ref = 1;
    CFolder* m_folder = nullptr;
    DWORD m_flags = 0;
    size_t m_index = 0;
    uint32_t m_querySeq = 0;
};

class CFolder final : public IShellFolder2,
                      public IPersistFolder2,
                      public IPersistIDList,
                      public IObjectWithFolderEnumMode,
                      public IShellFolderViewCB,
                      public IObjectWithSite,
                      public IServiceProvider,
                      public IExplorerPaneVisibility,
                      public IEverythingFolderInternal {
  public:
    static HRESULT Create(REFIID riid, void** ppv);
    CFolder() {
        g_objectCount.fetch_add(1, std::memory_order_relaxed);
    }
    ~CFolder();

    uint32_t GetActiveQuerySeq() const {
        auto session = GetSession();
        if (session) {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            return session->querySeq;
        }
        return 0;
    }
    DWORD GetTotAvailable() const {
        auto session = GetSession();
        if (session) {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            return session->totAvailable;
        }
        return 0;
    }

    HWND GetTabHwnd() const override {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        return m_hTabWnd;
    }

    ComPtr<IUnknown> GetTabIdentity() const override {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        return m_tabIdentity;
    }

    void SetTabHwnd(HWND hTab) {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        m_hTabWnd = hTab;
    }

    void SetTabIdentity(IUnknown* tabIdentity) {
        ComPtr<IUnknown> newIdentity;
        newIdentity = tabIdentity;
        ComPtr<IUnknown> oldIdentity;
        {
            std::lock_guard<std::mutex> lock(m_folderMutex);
            oldIdentity = std::move(m_tabIdentity);
            m_tabIdentity = std::move(newIdentity);
        }
    }

    void UpdateSession(const std::shared_ptr<SearchSession>& session, uint32_t seq) override {
        std::shared_ptr<SearchSession> oldSession;
        {
            std::lock_guard<std::mutex> lock(m_folderMutex);
            oldSession = m_session;
            m_session = session;
        }
        if (oldSession && oldSession != session) {
            uint32_t oldSeq = 0;
            {
                std::lock_guard<std::mutex> lock(oldSession->sessionMutex);
                oldSeq = oldSession->querySeq;
            }
            Log(L"[TAB] UpdateSession cancelled previous session (tab=%p, oldSeq=%u, newSeq=%u)",
                GetTabHwnd(), oldSeq, seq);
            oldSession->isCancelled.store(true);
            std::lock_guard<std::mutex> lock(oldSession->sessionMutex);
            oldSession->batchCv.notify_all();
        }
        if (session) {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            session->querySeq = seq;
        }
    }

    std::shared_ptr<SearchSession> GetSession() const override {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        return m_session;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;

    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* pClassID) override;
    HRESULT STDMETHODCALLTYPE Initialize(PCIDLIST_ABSOLUTE pidl) override;
    HRESULT STDMETHODCALLTYPE GetCurFolder(PIDLIST_ABSOLUTE* ppidl) override;

    // IPersistIDList
    HRESULT STDMETHODCALLTYPE SetIDList(PCIDLIST_ABSOLUTE pidl) override;
    HRESULT STDMETHODCALLTYPE GetIDList(PIDLIST_ABSOLUTE* ppidl) override;

    // IObjectWithFolderEnumMode
    HRESULT STDMETHODCALLTYPE SetMode(FOLDER_ENUM_MODE feMode) override;
    HRESULT STDMETHODCALLTYPE GetMode(FOLDER_ENUM_MODE* pfeMode) override;

    // IObjectWithSite
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override;
    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppv) override;

    HRESULT STDMETHODCALLTYPE ParseDisplayName(HWND hwnd, IBindCtx* pbc, PWSTR pszDisplayName,
                                               ULONG* pchEaten, PIDLIST_RELATIVE* ppidl,
                                               ULONG* pdwAttributes) override;
    HRESULT STDMETHODCALLTYPE EnumObjects(HWND hwnd, DWORD grfFlags, IEnumIDList** ppenumIDList) override;
    HRESULT STDMETHODCALLTYPE BindToObject(PCUIDLIST_RELATIVE pidl, IBindCtx* pbc, REFIID riid,
                                           void** ppv) override;
    HRESULT STDMETHODCALLTYPE BindToStorage(PCUIDLIST_RELATIVE pidl, IBindCtx* pbc, REFIID riid,
                                            void** ppv) override;
    HRESULT STDMETHODCALLTYPE CompareIDs(LPARAM lParam, PCUIDLIST_RELATIVE pidl1,
                                         PCUIDLIST_RELATIVE pidl2) override;
    HRESULT STDMETHODCALLTYPE CreateViewObject(HWND hwndOwner, REFIID riid, void** ppv) override;
    HRESULT STDMETHODCALLTYPE GetAttributesOf(UINT cidl, PCUITEMID_CHILD_ARRAY apidl,
                                              SFGAOF* rgfInOut) override;
    HRESULT STDMETHODCALLTYPE GetUIObjectOf(HWND hwndOwner, UINT cidl,
                                            PCUITEMID_CHILD_ARRAY apidl, REFIID riid,
                                            UINT*, void** ppv) override;
    HRESULT STDMETHODCALLTYPE GetDisplayNameOf(PCUITEMID_CHILD pidl, SHGDNF uFlags,
                                               STRRET* pName) override;
    HRESULT STDMETHODCALLTYPE SetNameOf(HWND hwnd, PCUITEMID_CHILD pidl, PCWSTR pszName,
                                        SHGDNF uFlags, PITEMID_CHILD* ppidlOut) override;

    HRESULT STDMETHODCALLTYPE GetDefaultSearchGUID(GUID* pguid) override;
    HRESULT STDMETHODCALLTYPE EnumSearches(IEnumExtraSearch** ppenum) override;
    HRESULT STDMETHODCALLTYPE GetDefaultColumn(DWORD dwRes, ULONG* pSort, ULONG* pDisplay) override;
    HRESULT STDMETHODCALLTYPE GetDefaultColumnState(UINT iColumn, SHCOLSTATEF* pcsFlags) override;
    HRESULT STDMETHODCALLTYPE GetDetailsEx(PCUITEMID_CHILD pidl, const SHCOLUMNID* pscid,
                                           VARIANT* pv) override;
    HRESULT STDMETHODCALLTYPE GetDetailsOf(PCUITEMID_CHILD pidl, UINT iColumn,
                                           SHELLDETAILS* psd) override;
    HRESULT STDMETHODCALLTYPE MapColumnToSCID(UINT iColumn, SHCOLUMNID* pscid) override;

    STDMETHOD(MessageSFVCB)(UINT uMsg, WPARAM wParam, LPARAM lParam) noexcept override;

    HRESULT STDMETHODCALLTYPE QueryService(REFGUID guidService, REFIID riid, void** ppv) override;
    HRESULT STDMETHODCALLTYPE GetPaneState(REFEXPLORERPANE ep, EXPLORERPANESTATE* peps) override;

    bool GetPathAt(size_t index, std::wstring& path) const;
    bool GetItemAt(size_t index, esx::QueryResultItem& item) const;
    bool GetItemAt(size_t index, std::wstring& path, bool& isFolder) const;
    bool EnsureLoaded(size_t index);
    bool IsIncluded(size_t index, DWORD flags) const;

    friend class CEnumIDList;

  private:
    LONG m_ref = 1;
    mutable std::mutex m_folderMutex;
    HWND m_hTabWnd = nullptr;
    ComPtr<IUnknown> m_tabIdentity;
    ComPtr<IUnknown> m_spSite;
    PIDLIST_ABSOLUTE m_rootPidl = nullptr;
    std::shared_ptr<SearchSession> m_session;

    void EnsureSessionBinding();
};

CFolder::~CFolder() {
    if (m_rootPidl) {
        ::CoTaskMemFree(m_rootPidl);
        m_rootPidl = nullptr;
    }
    g_objectCount.fetch_sub(1, std::memory_order_relaxed);
}

HRESULT CFolder::Create(REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;
    auto* folder = new (std::nothrow) CFolder();
    if (!folder)
        return E_OUTOFMEMORY;

    Log(L"[TAB] CFolder::Create deferred session binding until SetSite (pid=%lu)", ::GetCurrentProcessId());

    const HRESULT hr = folder->QueryInterface(riid, ppv);
    folder->Release();
    return hr;
}

HRESULT STDMETHODCALLTYPE CFolder::QueryInterface(REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;

    if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IShellFolder) ||
        IsEqualIID(riid, IID_IShellFolder2)) {
        *ppv = static_cast<IShellFolder2*>(this);
    } else if (IsEqualIID(riid, IID_IPersist) || IsEqualIID(riid, IID_IPersistFolder) ||
               IsEqualIID(riid, IID_IPersistFolder2)) {
        *ppv = static_cast<IPersistFolder2*>(this);
    } else if (IsEqualIID(riid, IID_IPersistIDList)) {
        *ppv = static_cast<IPersistIDList*>(this);
    } else if (IsEqualIID(riid, IID_IObjectWithFolderEnumMode)) {
        *ppv = static_cast<IObjectWithFolderEnumMode*>(this);
    } else if (IsEqualIID(riid, IID_IShellFolderViewCB)) {
        *ppv = static_cast<IShellFolderViewCB*>(this);
    } else if (IsEqualIID(riid, IID_IObjectWithSite)) {
        *ppv = static_cast<IObjectWithSite*>(this);
    } else if (IsEqualIID(riid, IID_IServiceProvider)) {
        *ppv = static_cast<IServiceProvider*>(this);
    } else if (IsEqualIID(riid, IID_IExplorerPaneVisibility)) {
        *ppv = static_cast<IExplorerPaneVisibility*>(this);
    } else if (IsEqualIID(riid, IID_IEverythingFolderInternal)) {
        *ppv = static_cast<IEverythingFolderInternal*>(this);
    } else {
        return E_NOINTERFACE;
    }

    AddRef();
    return S_OK;
}

ULONG STDMETHODCALLTYPE CFolder::AddRef() {
    return static_cast<ULONG>(::InterlockedIncrement(&m_ref));
}

ULONG STDMETHODCALLTYPE CFolder::Release() {
    const LONG ref = ::InterlockedDecrement(&m_ref);
    if (ref == 0) {
        delete this;
        return 0;
    }
    return static_cast<ULONG>(ref);
}

HRESULT STDMETHODCALLTYPE CFolder::GetClassID(CLSID* pClassID) {
    if (!pClassID)
        return E_POINTER;
    *pClassID = CLSID_EverythingSearchFolder;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::Initialize(PCIDLIST_ABSOLUTE pidl) {
    if (m_rootPidl) {
        ::CoTaskMemFree(m_rootPidl);
        m_rootPidl = nullptr;
    }
    if (pidl) {
        m_rootPidl = ::ILCloneFull(pidl);
    }
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::GetCurFolder(PIDLIST_ABSOLUTE* ppidl) {
    if (!ppidl)
        return E_POINTER;
    *ppidl = m_rootPidl ? ::ILCloneFull(m_rootPidl) : CreateRootPidl();
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::SetIDList(PCIDLIST_ABSOLUTE pidl) {
    return Initialize(pidl);
}

HRESULT STDMETHODCALLTYPE CFolder::GetIDList(PIDLIST_ABSOLUTE* ppidl) {
    return GetCurFolder(ppidl);
}

HRESULT STDMETHODCALLTYPE CFolder::SetMode(FOLDER_ENUM_MODE) {
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::GetMode(FOLDER_ENUM_MODE* pfeMode) {
    if (!pfeMode)
        return E_POINTER;
    *pfeMode = FEM_VIEWRESULT;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::SetSite(IUnknown* pUnkSite) {
    ComPtr<IUnknown> spSite;
    if (pUnkSite) {
        pUnkSite->QueryInterface(IID_PPV_ARGS(&spSite));
    }
    ComPtr<IUnknown> oldSite;
    {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        oldSite = std::move(m_spSite);
        m_spSite = std::move(spSite);
    }
    ComPtr<IUnknown> tabIdentity = GetTabIdentityFromSite(pUnkSite);
    const HWND hTab = pUnkSite ? GetTabHwndFromSite(pUnkSite) : nullptr;
    if (pUnkSite) {
        if (tabIdentity) {
            SetTabIdentity(tabIdentity.Get());
        } else {
            Log(L"[SESSION] SID_SShellBrowser identity unavailable in SetSite (pid=%lu, tab=%p)",
                ::GetCurrentProcessId(), hTab);
        }
    } else {
        SetTabIdentity(nullptr);
    }
    SetTabHwnd(hTab);
    EnsureSessionBinding();

    auto session = GetSession();
    if ((tabIdentity || hTab) && session) {
        auto tabCtx = TabContextManager::Instance().GetOrCreate(tabIdentity.Get(), hTab);
        if (tabCtx) {
            tabCtx->SetSession(session);
        }
    }
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::GetSite(REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    ComPtr<IUnknown> spSite;
    {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        spSite = m_spSite;
    }
    if (!spSite)
        return E_FAIL;
    return spSite->QueryInterface(riid, ppv);
}

void CFolder::EnsureSessionBinding() {
    ComPtr<IUnknown> tabIdentity;
    HWND hTab = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        if (m_session)
            return;
        tabIdentity = m_tabIdentity;
        hTab = m_hTabWnd;
    }

    if (tabIdentity || hTab) {
        auto tabCtx = TabContextManager::Instance().Find(tabIdentity.Get(), hTab);
        auto session = tabCtx ? tabCtx->GetSession() : nullptr;
        if (auto pending = TakeNavPending(tabIdentity.Get(), hTab)) {
            session = std::move(pending);
        }
        if (session) {
            std::wstring query;
            uint32_t querySeq = 0;
            const bool identityMatches = tabIdentity && tabCtx &&
                                         tabCtx->tabIdentity.Get() == tabIdentity.Get();
            {
                std::lock_guard<std::mutex> lock(session->sessionMutex);
                query = session->query;
                querySeq = session->querySeq;
            }
            std::lock_guard<std::mutex> lock(m_folderMutex);
            if (!m_session) {
                m_session = session;
                Log(L"[SESSION] CFolder bound to TabContext (pid=%lu, tab=%p, identity=%p, match=%ls, query='%ls', seq=%u)",
                    ::GetCurrentProcessId(), hTab, tabIdentity.Get(),
                    identityMatches ? L"identity" : L"tab", query.c_str(), querySeq);
            }
            return;
        }
    }

    // Pending session published for this tab identity
    {
        auto pending = TakeNavPending(tabIdentity.Get(), hTab);
        if (pending) {
            std::wstring query;
            uint32_t querySeq = 0;
            {
                std::lock_guard<std::mutex> lock(pending->sessionMutex);
                query = pending->query;
                querySeq = pending->querySeq;
            }
            if (hTab) {
                SetTabHwnd(hTab);
            }
            std::lock_guard<std::mutex> lockFolder(m_folderMutex);
            if (!m_session) {
                m_session = pending;
                Log(L"[TAB] CFolder bound pending session (pid=%lu, tab=%p, identity=%p, query='%ls', seq=%u)",
                    ::GetCurrentProcessId(), hTab, tabIdentity.Get(), query.c_str(), querySeq);
            }
        }
    }
}

HRESULT STDMETHODCALLTYPE CFolder::ParseDisplayName(HWND, IBindCtx*, PWSTR pszDisplayName,
                                                    ULONG* pchEaten, PIDLIST_RELATIVE* ppidl,
                                                    ULONG* pdwAttributes) {
    if (!ppidl)
        return E_POINTER;
    *ppidl = nullptr;
    if (!pszDisplayName)
        return E_INVALIDARG;

    if (pchEaten)
        *pchEaten = static_cast<ULONG>(wcslen(pszDisplayName));

    const std::wstring path = pszDisplayName;
    if (esx::IsFileSystemPath(path)) {
        const bool isDir = ::PathIsDirectoryW(path.c_str()) != FALSE;
        *ppidl = CreateItemPidl(path, isDir);
        if (pdwAttributes)
            *pdwAttributes = SFGAO_FILESYSTEM | (isDir ? SFGAO_FOLDER : 0);
        return S_OK;
    }
    return E_FAIL;
}

HRESULT STDMETHODCALLTYPE CFolder::EnumObjects(HWND, DWORD grfFlags, IEnumIDList** ppenumIDList) {
    if (!ppenumIDList)
        return E_POINTER;
    *ppenumIDList = nullptr;

    EnsureSessionBinding();

    const HWND hTab = GetTabHwnd();
    auto tabIdentity = GetTabIdentity();
    Log(L"[TAB] CFolder::EnumObjects (pid=%lu, tab=%p, identity=%p, seq=%u)", ::GetCurrentProcessId(), hTab,
        tabIdentity.Get(), GetActiveQuerySeq());
    Log(L"[SESSION] CFolder::EnumObjects called (pid=%lu, grfFlags=0x%08X, tab=%p, identity=%p, TID=%lu)",
        ::GetCurrentProcessId(), grfFlags, hTab, tabIdentity.Get(), ::GetCurrentThreadId());

    auto* enumList = new (std::nothrow) CEnumIDList(this, nullptr, grfFlags);
    if (!enumList)
        return E_OUTOFMEMORY;

    const HRESULT hr = enumList->QueryInterface(IID_PPV_ARGS(ppenumIDList));
    enumList->Release();
    return hr;
}

HRESULT STDMETHODCALLTYPE CFolder::BindToObject(PCUIDLIST_RELATIVE, IBindCtx*, REFIID, void** ppv) {
    if (ppv)
        *ppv = nullptr;
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE CFolder::BindToStorage(PCUIDLIST_RELATIVE, IBindCtx*, REFIID, void** ppv) {
    if (ppv)
        *ppv = nullptr;
    return E_NOTIMPL;
}

bool CFolder::EnsureLoaded(size_t index) {
    EnsureSessionBinding();
    auto session = GetSession();
    if (!session)
        return false;

    std::wstring queryToRun;
    std::wstring queryForLog;
    DWORD offset = 0;
    DWORD batchSize = 0;
    uint32_t querySeq = 0;
    bool isInitial = false;

    {
        std::unique_lock<std::mutex> lock(session->sessionMutex);
        session->lastAccessTick = ::GetTickCount64();

        // 1. Wait if another thread is currently fetching the batch containing or approaching this index
        if (session->isFetchingBatch && index >= session->items.size()) {
            session->batchCv.wait(lock, [session, index] {
                return !session->isFetchingBatch || index < session->items.size() ||
                       session->isCancelled.load() || g_unloading.load();
            });
        }

        if (session->isCancelled.load() || g_unloading.load()) {
            return false;
        }

        if (session->loaded && index < session->items.size()) {
            return true;
        }

        if (!session->loaded) {
            if (session->query.empty()) {
                session->items.clear();
                session->loaded = true;
                session->totAvailable = 0;
                return false;
            }
            isInitial = true;
            session->isFetchingBatch = true;
            offset = 0;
            batchSize = 2500;
            queryToRun = session->effectiveQuery;
        } else {
            const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
            const DWORD effectiveLimit = (session->totAvailable < maxLimit) ? session->totAvailable : maxLimit;
            if (index >= session->items.size() && session->items.size() < effectiveLimit) {
                session->isFetchingBatch = true;
                const DWORD remaining = effectiveLimit - static_cast<DWORD>(session->items.size());
                batchSize = (remaining < 2500) ? remaining : 2500;
                offset = static_cast<DWORD>(session->items.size());
                queryToRun = session->effectiveQuery;
                isInitial = false;
            } else {
                return index < session->items.size();
            }
        }

        queryForLog = session->query;
        querySeq = session->querySeq;
    }

    HWND tabId = GetTabHwnd();
    if (isInitial) {
        Log(L"[SESSION] Initial Everything query (seq=%u, tab=%p, query='%ls', batch=%lu)",
            querySeq, tabId, queryForLog.c_str(), batchSize);
    } else {
        Log(L"[SESSION] Paging Everything query (seq=%u, tab=%p, query='%ls', offset=%lu, batch=%lu)",
            querySeq, tabId, queryForLog.c_str(), offset, batchSize);
    }

    std::vector<esx::QueryResultItem> fetchedBatch;
    DWORD tot = 0;
    const bool queryOk = QueryPageDirect(queryToRun, offset, batchSize, fetchedBatch, &tot);

    std::lock_guard<std::mutex> lock(session->sessionMutex);
    session->isFetchingBatch = false;
    session->batchCv.notify_all();

    if (session->isCancelled.load() || g_unloading.load()) {
        return false;
    }

    if (isInitial) {
        if (queryOk) {
            session->items = std::move(fetchedBatch);
            session->totAvailable = tot;
            const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
            if (session->totAvailable > maxLimit) {
                session->totAvailable = maxLimit;
            }
            session->loaded = true;
            Log(L"[SESSION] Initial query succeeded (seq=%u, tab=%p, items=%zu, totAvailable=%lu)",
                session->querySeq, tabId, session->items.size(), session->totAvailable);

            // Trigger background prefetching for the remaining items!
            if (session->items.size() < session->totAvailable) {
                QueueSessionPrefetch(session);
            }
        } else {
            Log(L"[SESSION] Initial query failed (seq=%u, tab=%p, query='%ls'), leaving loaded=false for retry",
                session->querySeq, tabId, session->query.c_str());
            session->loaded = false;
        }
    } else {
        if (queryOk && !fetchedBatch.empty()) {
            session->items.insert(session->items.end(),
                                  std::make_move_iterator(fetchedBatch.begin()),
                                  std::make_move_iterator(fetchedBatch.end()));
            const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
            if (fetchedBatch.size() < batchSize || session->items.size() >= maxLimit) {
                session->totAvailable = static_cast<DWORD>(session->items.size());
            }
            Log(L"[SESSION] Paging query succeeded (seq=%u, tab=%p, itemsLoaded=%zu, totAvailable=%lu)",
                session->querySeq, tabId, session->items.size(), session->totAvailable);
        } else {
            session->totAvailable = static_cast<DWORD>(session->items.size());
        }
    }

    return index < session->items.size();
}

bool CFolder::GetPathAt(size_t index, std::wstring& path) const {
    auto session = GetSession();
    if (!session)
        return false;
    std::lock_guard<std::mutex> lock(session->sessionMutex);
    if (index < session->items.size()) {
        path = session->items[index].fullPath;
        return true;
    }
    return false;
}

bool CFolder::GetItemAt(size_t index, esx::QueryResultItem& item) const {
    auto session = GetSession();
    if (!session)
        return false;
    std::lock_guard<std::mutex> lock(session->sessionMutex);
    if (index < session->items.size()) {
        item = session->items[index];
        return true;
    }
    return false;
}

bool CFolder::GetItemAt(size_t index, std::wstring& path, bool& isFolder) const {
    esx::QueryResultItem item;
    if (GetItemAt(index, item)) {
        path = item.fullPath;
        isFolder = item.isFolder;
        return true;
    }
    return false;
}

bool CFolder::IsIncluded(size_t index, DWORD flags) const {
    auto session = GetSession();
    if (!session)
        return false;
    std::lock_guard<std::mutex> lock(session->sessionMutex);
    if (index >= session->items.size())
        return false;
    const bool isFolder = session->items[index].isFolder;
    if (isFolder && !(flags & SHCONTF_FOLDERS))
        return false;
    if (!isFolder && !(flags & SHCONTF_NONFOLDERS))
        return false;
    if (isFolder && !g_settings.includeFolders)
        return false;
    return true;
}

HRESULT STDMETHODCALLTYPE CFolder::CompareIDs(LPARAM lParam, PCUIDLIST_RELATIVE pidl1, PCUIDLIST_RELATIVE pidl2) {
    const auto* d1 = GetPidlItemData(pidl1);
    const auto* d2 = GetPidlItemData(pidl2);
    if (!d1 || !d2)
        return E_INVALIDARG;

    if (d1->isFolder != d2->isFolder) {
        return MakeCompareResult(d1->isFolder ? -1 : 1);
    }

    const UINT column = static_cast<UINT>(lParam & SHCIDS_COLUMNMASK);
    int cmp = 0;
    switch (column) {
    case 0:
        cmp = ::StrCmpLogicalW(::PathFindFileNameW(d1->path), ::PathFindFileNameW(d2->path));
        break;
    case 1:
        cmp = ::StrCmpLogicalW(d1->path, d2->path);
        break;
    case 2:
        if (d1->fileSize < d2->fileSize) {
            cmp = -1;
        } else if (d1->fileSize > d2->fileSize) {
            cmp = 1;
        }
        break;
    case 3:
        cmp = static_cast<int>(::CompareFileTime(&d1->dateModified, &d2->dateModified));
        break;
    default:
        cmp = ::StrCmpLogicalW(d1->path, d2->path);
        break;
    }

    if (cmp == 0) {
        cmp = ::StrCmpIW(d1->path, d2->path);
    }

    return MakeCompareResult(cmp);
}

HRESULT STDMETHODCALLTYPE CFolder::CreateViewObject(HWND hwndOwner, REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;

    if (!GetTabHwnd() && hwndOwner) {
        HWND tab = AncestorWithClass(hwndOwner, L"ShellTabWindowClass");
        if (IsVerifiedShellTabWindow(tab)) {
            SetTabHwnd(tab);
        }
    }

    EnsureSessionBinding();

    if (IsEqualIID(riid, IID_IShellView)) {
        const HWND hTab = GetTabHwnd();
        Log(L"CFolder::CreateViewObject requested IID_IShellView (pid=%lu, tab=%p)",
            ::GetCurrentProcessId(), hTab);
        SFV_CREATE sfv{};
        sfv.cbSize = sizeof(sfv);
        sfv.pshf = this;
        sfv.psfvcb = static_cast<IShellFolderViewCB*>(this);
        const HRESULT hr = ::SHCreateShellFolderView(&sfv, reinterpret_cast<IShellView**>(ppv));
        Log(L"SHCreateShellFolderView returned hr=0x%08X (pid=%lu, tab=%p)", hr, ::GetCurrentProcessId(), hTab);
        return hr;
    }
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE CFolder::GetAttributesOf(UINT cidl, PCUITEMID_CHILD_ARRAY apidl, SFGAOF* rgfInOut) {
    if (!rgfInOut)
        return E_POINTER;
    if (cidl == 0 || !apidl) {
        *rgfInOut &= (SFGAO_FOLDER | SFGAO_BROWSABLE | SFGAO_HASSUBFOLDER);
        return S_OK;
    }

    bool hasFolder = false;
    bool hasFile = false;
    for (UINT i = 0; i < cidl; ++i) {
        bool isFolder = false;
        if (GetPidlIsFolder(apidl[i], isFolder)) {
            if (isFolder)
                hasFolder = true;
            else
                hasFile = true;
        }
    }

    SFGAOF attrs = SFGAO_FILESYSTEM | SFGAO_CANCOPY | SFGAO_CANMOVE | SFGAO_CANLINK |
                   SFGAO_CANDELETE | SFGAO_CANRENAME | SFGAO_HASPROPSHEET | SFGAO_DROPTARGET;
    if (hasFolder) {
        attrs |= (SFGAO_FOLDER | SFGAO_BROWSABLE | SFGAO_HASSUBFOLDER);
    }
    if (hasFile) {
        attrs |= (SFGAO_STREAM | SFGAO_STORAGE);
    }
    *rgfInOut &= attrs;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::GetUIObjectOf(HWND /*hwndOwner*/, UINT cidl,
                                                 PCUITEMID_CHILD_ARRAY apidl, REFIID riid,
                                                 UINT*, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;
    if (cidl == 0 || !apidl)
        return E_INVALIDARG;

    std::vector<PIDLIST_ABSOLUTE> validPidls;
    validPidls.reserve(cidl);
    for (UINT i = 0; i < cidl; ++i) {
        std::wstring path;
        if (GetPidlPath(apidl[i], path)) {
            PIDLIST_ABSOLUTE pidl = nullptr;
            if (SUCCEEDED(::SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) {
                validPidls.push_back(pidl);
            }
        }
    }

    if (validPidls.empty())
        return E_FAIL;

    ComPtr<IShellItemArray> spItemArray;
    HRESULT hr = ::SHCreateShellItemArrayFromIDLists(
        static_cast<UINT>(validPidls.size()),
        const_cast<LPCITEMIDLIST*>(validPidls.data()),
        &spItemArray);

    for (auto* p : validPidls) {
        if (p)
            ::CoTaskMemFree(p);
    }

    if (FAILED(hr) || !spItemArray)
        return E_FAIL;

    if (IsEqualIID(riid, IID_IContextMenu) || IsEqualIID(riid, IID_IContextMenu2) ||
        IsEqualIID(riid, IID_IContextMenu3)) {
        return spItemArray->BindToHandler(nullptr, BHID_SFUIObject, riid, ppv);
    }
    if (IsEqualIID(riid, IID_IDataObject)) {
        return spItemArray->BindToHandler(nullptr, BHID_DataObject, riid, ppv);
    }
    return spItemArray->BindToHandler(nullptr, BHID_SFUIObject, riid, ppv);
}

HRESULT STDMETHODCALLTYPE CFolder::GetDisplayNameOf(PCUITEMID_CHILD pidl, SHGDNF uFlags, STRRET* pName) {
    if (!pName)
        return E_POINTER;

    if (!pidl || pidl->mkid.cb == 0) {
        if ((uFlags & SHGDN_FORPARSING) && !(uFlags & SHGDN_FORADDRESSBAR)) {
            pName->uType = STRRET_WSTR;
            return ::SHStrDupW(L"shell:::{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}", &pName->pOleStr);
        }
        pName->uType = STRRET_WSTR;
        std::wstring displayName;
        std::wstring query;
        auto session = GetSession();
        if (session) {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            displayName = session->folderDisplayName;
            query = session->query;
        } else {
            auto tabIdentity = GetTabIdentity();
            const HWND hTab = GetTabHwnd();
            if (tabIdentity || hTab) {
                auto tabCtx = TabContextManager::Instance().Find(tabIdentity.Get(), hTab);
                if (tabCtx) {
                    tabCtx->SnapshotDisplayInfo(displayName, query);
                }
            }
        }
        const std::wstring baseTitle = GetSearchFolderTitle(displayName);
        std::wstring title;
        if (!(uFlags & SHGDN_FORADDRESSBAR) && !query.empty()) {
            title = query + L" - " + baseTitle;
        } else {
            title = baseTitle;
        }
        return ::SHStrDupW(title.c_str(), &pName->pOleStr);
    }

    std::wstring path;
    if (!GetPidlPath(pidl, path))
        return E_INVALIDARG;

    const bool forParsing = (uFlags & (SHGDN_FORPARSING | SHGDN_FORADDRESSBAR)) != 0;
    const std::wstring display = forParsing ? path : ::PathFindFileNameW(path.c_str());

    pName->uType = STRRET_WSTR;
    return ::SHStrDupW(display.c_str(), &pName->pOleStr);
}

HRESULT STDMETHODCALLTYPE CFolder::SetNameOf(HWND, PCUITEMID_CHILD, PCWSTR, SHGDNF, PITEMID_CHILD*) {
    return E_NOTIMPL;
}
HRESULT STDMETHODCALLTYPE CFolder::GetDefaultSearchGUID(GUID*) {
    return E_NOTIMPL;
}
HRESULT STDMETHODCALLTYPE CFolder::EnumSearches(IEnumExtraSearch**) {
    return E_NOTIMPL;
}
HRESULT STDMETHODCALLTYPE CFolder::GetDefaultColumn(DWORD, ULONG* pSort, ULONG* pDisplay) {
    if (pSort)
        *pSort = 0;
    if (pDisplay)
        *pDisplay = 0;
    return S_OK;
}
HRESULT STDMETHODCALLTYPE CFolder::GetDefaultColumnState(UINT, SHCOLSTATEF* pcsFlags) {
    if (pcsFlags)
        *pcsFlags = SHCOLSTATE_TYPE_STR | SHCOLSTATE_ONBYDEFAULT;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::GetDetailsEx(PCUITEMID_CHILD pidl, const SHCOLUMNID* pscid, VARIANT* pv) {
    if (!pscid || !pv)
        return E_POINTER;
    ::VariantInit(pv);

    const WCHAR* path = GetPidlPathPtr(pidl);
    if (!path)
        return E_INVALIDARG;

    if (IsEqualPropertyKey(*pscid, PKEY_ItemNameDisplay)) {
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(::PathFindFileNameW(path));
        return S_OK;
    }
    if (IsEqualPropertyKey(*pscid, PKEY_ItemPathDisplay)) {
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(path);
        return S_OK;
    }
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE CFolder::GetDetailsOf(PCUITEMID_CHILD pidl, UINT iColumn, SHELLDETAILS* psd) {
    if (!psd)
        return E_POINTER;

    if (!pidl) {
        std::wstring header;
        switch (iColumn) {
        case 0:
            header = LoadMuiString(L"@shell32.dll,-34579", L"Name");
            break;
        case 1:
            header = LoadMuiString(L"@shell32.dll,-34584", L"Path");
            break;
        case 2:
            header = LoadMuiString(L"@shell32.dll,-34583", L"Size");
            break;
        case 3:
            header = LoadMuiString(L"@shell32.dll,-34581", L"Date modified");
            break;
        default:
            return E_INVALIDARG;
        }
        psd->fmt = (iColumn == 2) ? LVCFMT_RIGHT : LVCFMT_LEFT;
        psd->cxChar = 30;
        psd->str.uType = STRRET_WSTR;
        return ::SHStrDupW(header.c_str(), &psd->str.pOleStr);
    }

    const auto* itemData = GetPidlItemData(pidl);
    if (!itemData)
        return E_INVALIDARG;

    psd->str.uType = STRRET_WSTR;
    switch (iColumn) {
    case 0:
        return ::SHStrDupW(::PathFindFileNameW(itemData->path), &psd->str.pOleStr);
    case 1:
        return ::SHStrDupW(itemData->path, &psd->str.pOleStr);
    case 2: {
        WCHAR szSize[64] = {0};
        if (!itemData->isFolder) {
            ::StrFormatByteSizeW(static_cast<LONGLONG>(itemData->fileSize), szSize, ARRAYSIZE(szSize));
        }
        return ::SHStrDupW(szSize, &psd->str.pOleStr);
    }
    case 3: {
        WCHAR szDate[128] = {0};
        SYSTEMTIME st;
        if (::FileTimeToSystemTime(&itemData->dateModified, &st)) {
            WCHAR szD[64] = {0}, szT[64] = {0};
            ::GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, szD, ARRAYSIZE(szD));
            ::GetTimeFormatW(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &st, nullptr, szT, ARRAYSIZE(szT));
            ::StringCchPrintfW(szDate, ARRAYSIZE(szDate), L"%ls %ls", szD, szT);
        }
        return ::SHStrDupW(szDate, &psd->str.pOleStr);
    }
    default:
        return ::SHStrDupW(L"", &psd->str.pOleStr);
    }
}

HRESULT STDMETHODCALLTYPE CFolder::MapColumnToSCID(UINT iColumn, SHCOLUMNID* pscid) {
    if (!pscid)
        return E_POINTER;
    switch (iColumn) {
    case 0:
        *pscid = PKEY_ItemNameDisplay;
        return S_OK;
    case 1:
        *pscid = PKEY_ItemPathDisplay;
        return S_OK;
    default:
        return E_INVALIDARG;
    }
}

STDMETHODIMP CFolder::MessageSFVCB(UINT uMsg, WPARAM wParam, LPARAM lParam) noexcept {
    switch (uMsg) {
    case SFVM_DEFITEMCOUNT:
        if (lParam) {
            DWORD tot = 0;
            auto session = GetSession();
            if (session) {
                std::lock_guard<std::mutex> lock(session->sessionMutex);
                tot = GetEffectiveMaxResults(session->totAvailable);
            }
            *reinterpret_cast<UINT*>(lParam) = static_cast<UINT>(tot);
            return S_OK;
        }
        break;

    case SFVM_BACKGROUNDENUM:
        return S_OK;

    case SFVM_GETNOTIFY:
        if (wParam && lParam) {
            *reinterpret_cast<LPITEMIDLIST*>(wParam) = nullptr;
            *reinterpret_cast<LONG*>(lParam) = 0;
            return S_OK;
        }
        break;

    default:
        break;
    }
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE CFolder::QueryService(REFGUID guidService, REFIID riid, void** ppv) {
    if (::IsEqualGUID(guidService, SID_ExplorerPaneVisibility)) {
        return QueryInterface(riid, ppv);
    }
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE CFolder::GetPaneState(REFEXPLORERPANE, EXPLORERPANESTATE* peps) {
    if (peps)
        *peps = EPS_DONTCARE;
    return S_OK;
}

CEnumIDList::CEnumIDList(CFolder* folder, HWND, DWORD grfFlags)
    : m_folder(folder), m_flags(grfFlags), m_index(0), m_querySeq(0) {
    g_objectCount.fetch_add(1, std::memory_order_relaxed);
    if (m_folder) {
        m_folder->AddRef();
        m_querySeq = m_folder->GetActiveQuerySeq();
    }
}

CEnumIDList::~CEnumIDList() {
    if (m_folder) {
        m_folder->Release();
        m_folder = nullptr;
    }
    g_objectCount.fetch_sub(1, std::memory_order_relaxed);
}

HRESULT STDMETHODCALLTYPE CEnumIDList::QueryInterface(REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    if (::IsEqualIID(riid, IID_IUnknown) || ::IsEqualIID(riid, IID_IEnumIDList)) {
        *ppv = static_cast<IEnumIDList*>(this);
        AddRef();
        return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
}

ULONG STDMETHODCALLTYPE CEnumIDList::AddRef() {
    return static_cast<ULONG>(::InterlockedIncrement(&m_ref));
}

ULONG STDMETHODCALLTYPE CEnumIDList::Release() {
    const LONG ref = ::InterlockedDecrement(&m_ref);
    if (ref == 0) {
        delete this;
        return 0;
    }
    return static_cast<ULONG>(ref);
}

HRESULT STDMETHODCALLTYPE CEnumIDList::Next(ULONG celt, PITEMID_CHILD* rgelt, ULONG* pceltFetched) {
    if (pceltFetched)
        *pceltFetched = 0;
    if (!rgelt || celt == 0)
        return E_INVALIDARG;

    if (!m_folder || m_folder->GetActiveQuerySeq() != m_querySeq || g_unloading.load()) {
        return S_FALSE;
    }

    ULONG fetched = 0;
    while (fetched < celt) {
        // Fetch-Before-Check invariant (Rule 23.12):
        if (!m_folder->EnsureLoaded(m_index)) {
            break;
        }

        const DWORD maxLimit = GetEffectiveMaxResults(m_folder->GetTotAvailable());
        if (m_index >= maxLimit) {
            break;
        }

        if (m_folder->IsIncluded(m_index, m_flags)) {
            esx::QueryResultItem itm;
            if (m_folder->GetItemAt(m_index, itm)) {
                rgelt[fetched] = CreateItemPidl(itm);
                if (rgelt[fetched]) {
                    fetched++;
                }
            }
        }
        m_index++;
    }

    if (pceltFetched)
        *pceltFetched = fetched;

    // Explorer calls Next one item at a time: log only the end of the enumeration and periodic checkpoints.
    if (fetched < celt || (m_index % 5000) == 0) {
        Log(L"[ENUM] Next (seq=%u, celt=%lu, fetched=%lu, nextIndex=%zu, totAvailable=%lu, hr=0x%08X)",
            m_querySeq, celt, fetched, m_index, m_folder->GetTotAvailable(), (fetched == celt) ? S_OK : S_FALSE);
    }

    return (fetched == celt) ? S_OK : S_FALSE;
}

HRESULT STDMETHODCALLTYPE CEnumIDList::Skip(ULONG celt) {
    if (!m_folder || m_folder->GetActiveQuerySeq() != m_querySeq || g_unloading.load()) {
        return S_FALSE;
    }

    ULONG skipped = 0;
    while (skipped < celt) {
        // Fetch-Before-Check invariant (Rule 23.12):
        if (!m_folder->EnsureLoaded(m_index)) {
            break;
        }

        const DWORD maxLimit = GetEffectiveMaxResults(m_folder->GetTotAvailable());
        if (m_index >= maxLimit) {
            break;
        }

        if (m_folder->IsIncluded(m_index, m_flags)) {
            skipped++;
        }
        m_index++;
    }

    Log(L"[ENUM] Skip (seq=%u, celt=%lu, skipped=%lu, nextIndex=%zu, totAvailable=%lu, hr=0x%08X)",
        m_querySeq, celt, skipped, m_index, m_folder->GetTotAvailable(), (skipped == celt) ? S_OK : S_FALSE);

    return (skipped == celt) ? S_OK : S_FALSE;
}

HRESULT STDMETHODCALLTYPE CEnumIDList::Reset() {
    m_index = 0;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CEnumIDList::Clone(IEnumIDList**) {
    return E_NOTIMPL;
}

class CFolderClassFactory final : public IClassFactory {
  public:
    CFolderClassFactory() {
        g_objectCount.fetch_add(1, std::memory_order_relaxed);
    }
    ~CFolderClassFactory() {
        g_objectCount.fetch_sub(1, std::memory_order_relaxed);
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        if (::IsEqualIID(riid, IID_IUnknown) || ::IsEqualIID(riid, IID_IClassFactory)) {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(::InterlockedIncrement(&m_ref));
    }

    ULONG STDMETHODCALLTYPE Release() override {
        const LONG ref = ::InterlockedDecrement(&m_ref);
        if (ref == 0) {
            delete this;
            return 0;
        }
        return static_cast<ULONG>(ref);
    }

    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppv) override {
        if (pUnkOuter)
            return CLASS_E_NOAGGREGATION;
        return CFolder::Create(riid, ppv);
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) override {
        return S_OK;
    }

  private:
    LONG m_ref = 1;
};

static void EnsureUserClsidRegistered(HMODULE hMod) {
    HKEY hKey = nullptr;
    if (::RegCreateKeyExW(HKEY_CURRENT_USER,
                          L"Software\\Classes\\CLSID\\{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}",
                          0, nullptr, REG_OPTION_VOLATILE, KEY_WRITE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        const std::wstring title = GetSearchFolderTitle(L"");
        ::RegSetValueExW(hKey, nullptr, 0, REG_SZ, reinterpret_cast<const BYTE*>(title.c_str()),
                         static_cast<DWORD>((title.length() + 1) * sizeof(wchar_t)));

        HKEY hShell = nullptr;
        if (::RegCreateKeyExW(hKey, L"ShellFolder", 0, nullptr, REG_OPTION_VOLATILE, KEY_WRITE, nullptr, &hShell, nullptr) == ERROR_SUCCESS) {
            DWORD attr = SFGAO_FOLDER | SFGAO_BROWSABLE | SFGAO_HASSUBFOLDER;
            ::RegSetValueExW(hShell, L"Attributes", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&attr), sizeof(attr));
            ::RegCloseKey(hShell);
        }

        wchar_t selfPath[MAX_PATH]{};
        if (::GetModuleFileNameW(hMod, selfPath, MAX_PATH) > 0) {
            HKEY hInproc = nullptr;
            if (::RegCreateKeyExW(hKey, L"InProcServer32", 0, nullptr, REG_OPTION_VOLATILE, KEY_WRITE, nullptr, &hInproc, nullptr) == ERROR_SUCCESS) {
                ::RegSetValueExW(hInproc, nullptr, 0, REG_SZ, reinterpret_cast<const BYTE*>(selfPath),
                                 static_cast<DWORD>((wcslen(selfPath) + 1) * sizeof(wchar_t)));
                const wchar_t* model = L"Both";
                ::RegSetValueExW(hInproc, L"ThreadingModel", 0, REG_SZ, reinterpret_cast<const BYTE*>(model),
                                 static_cast<DWORD>((wcslen(model) + 1) * sizeof(wchar_t)));
                ::RegCloseKey(hInproc);
            }
        }
        ::RegCloseKey(hKey);
    }
}

static ComPtr<IEverythingFolderInternal> GetEverythingFolderFromFolderView(IFolderView* pFolderView) {
    if (!pFolderView)
        return {};

    ComPtr<IEverythingFolderInternal> spInternal;
    if (SUCCEEDED(pFolderView->GetFolder(IID_IEverythingFolderInternal,
                                         reinterpret_cast<void**>(spInternal.Put()))) &&
        spInternal) {
        return spInternal;
    }

    ComPtr<IShellFolder> spFolder;
    if (SUCCEEDED(pFolderView->GetFolder(IID_PPV_ARGS(&spFolder))) && spFolder) {
        if (SUCCEEDED(spFolder->QueryInterface(IID_IEverythingFolderInternal,
                                               reinterpret_cast<void**>(spInternal.Put()))) &&
            spInternal) {
            return spInternal;
        }
    }

    ComPtr<IPersistFolder2> spPersist;
    if (SUCCEEDED(pFolderView->GetFolder(IID_PPV_ARGS(&spPersist))) && spPersist) {
        if (SUCCEEDED(spPersist->QueryInterface(IID_IEverythingFolderInternal,
                                                reinterpret_cast<void**>(spInternal.Put()))) &&
            spInternal) {
            return spInternal;
        }
    }

    return {};
}

static bool GetFolderFromDefView(void* pThis, std::wstring& outPath, std::wstring& outDisplayName) {
    if (!pThis)
        return false;

    ComPtr<IFolderView> spFolderView;
    if (FAILED(static_cast<IUnknown*>(pThis)->QueryInterface(IID_PPV_ARGS(&spFolderView))) || !spFolderView) {
        IUnknown_QueryService(static_cast<IUnknown*>(pThis), SID_SFolderView, IID_PPV_ARGS(&spFolderView));
    }
    if (!spFolderView)
        return false;

    ComPtr<IPersistFolder2> spPersist;
    if (FAILED(spFolderView->GetFolder(IID_PPV_ARGS(&spPersist))) || !spPersist) {
        ComPtr<IShellFolder> spFolder;
        if (SUCCEEDED(spFolderView->GetFolder(IID_PPV_ARGS(&spFolder))) && spFolder) {
            spFolder->QueryInterface(IID_PPV_ARGS(&spPersist));
        }
    }
    if (!spPersist)
        return false;

    CLSID clsid = GUID_NULL;
    if (SUCCEEDED(spPersist->GetClassID(&clsid)) && ::IsEqualCLSID(clsid, CLSID_EverythingSearchFolder)) {
        return false;
    }

    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(spPersist->GetCurFolder(&pidl)) || !pidl)
        return false;

    PWSTR pszPath = nullptr;
    if (SUCCEEDED(::SHGetNameFromIDList(pidl, SIGDN_FILESYSPATH, &pszPath)) && pszPath) {
        outPath = pszPath;
        ::CoTaskMemFree(pszPath);
    }

    PWSTR pszName = nullptr;
    if (SUCCEEDED(::SHGetNameFromIDList(pidl, SIGDN_NORMALDISPLAY, &pszName)) && pszName) {
        outDisplayName = pszName;
        ::CoTaskMemFree(pszName);
    }

    ::CoTaskMemFree(pidl);
    return !outPath.empty() || !outDisplayName.empty();
}

// ============================================================================
// Symbol Hook Definitions
// ============================================================================

using PFN_SearchOnTextFilter = HRESULT(THISCALL*)(void* pThis);
PFN_SearchOnTextFilter pOriginalSearchOnTextFilter = nullptr;

using PFN_GetSearchText = HRESULT(THISCALL*)(void* pThis, PWSTR pszBuffer, UINT cchBuffer);
PFN_GetSearchText pOriginalGetSearchText = nullptr;

using PFN_SetTextFilter = HRESULT(THISCALL*)(void* pThis, PCWSTR pszFilter, PCWSTR pszRawText, DWORD flags);
PFN_SetTextFilter pOriginalSetTextFilter = nullptr;

static std::shared_ptr<SearchSession> BuildSearchSession(const std::wstring& query, const std::wstring& folder,
                                                         const std::wstring& displayName, esx::QueryRequest& outReq) {
    outReq = {};
    outReq.seq = ++g_querySeqCounter;
    outReq.maxResults = g_settings.maxResults;
    outReq.flags =
        esx::IncludeFolders | (g_settings.searchScope == SearchScope::CurrentFolderDirect ? 0 : esx::IncludeSubfolders);
    if (g_settings.searchScope != SearchScope::Global && !folder.empty()) {
        outReq.flags |= esx::ScopeToFolder;
        outReq.folder = folder;
    }
    outReq.folderDisplayName = displayName;
    outReq.query = query;

    auto session = std::make_shared<SearchSession>();
    std::lock_guard<std::mutex> lock(session->sessionMutex);
    session->query = outReq.query;
    session->folderScope = outReq.folder;
    session->folderDisplayName = outReq.folderDisplayName;
    session->querySeq = outReq.seq;
    session->lastAccessTick = ::GetTickCount64();

    std::wstring effectiveQuery = outReq.query;
    if (!outReq.folder.empty() && (outReq.flags & esx::ScopeToFolder)) {
        if (outReq.flags & esx::IncludeSubfolders) {
            std::wstring folderPrefixed = outReq.folder;
            if (folderPrefixed.back() != L'\\')
                folderPrefixed += L'\\';
            effectiveQuery = L"\"" + folderPrefixed + L"\" " + outReq.query;
        } else {
            std::wstring folderNoSlash = outReq.folder;
            if (folderNoSlash.size() > 3 && folderNoSlash.back() == L'\\')
                folderNoSlash.pop_back();
            effectiveQuery = L"parent:\"" + folderNoSlash + L"\" " + outReq.query;
        }
    }
    if (!g_settings.includeFolders) {
        effectiveQuery = L"file: " + effectiveQuery;
    }
    if (!g_settings.includeSystemFiles) {
        effectiveQuery = L"!attrib:h !attrib:s " + effectiveQuery;
    }
    session->effectiveQuery = std::move(effectiveQuery);
    return session;
}

static ComPtr<IShellBrowser> GetShellBrowserFromDefView(void* pDefView) {
    ComPtr<IShellBrowser> spBrowser;
    if (!pDefView)
        return spBrowser;
    IUnknown_QueryService(static_cast<IUnknown*>(pDefView), SID_SShellBrowser, IID_PPV_ARGS(&spBrowser));
    if (!spBrowser) {
        IUnknown_QueryService(static_cast<IUnknown*>(pDefView), SID_STopLevelBrowser, IID_PPV_ARGS(&spBrowser));
    }
    return spBrowser;
}

static bool IsDefViewActive(IShellBrowser* pBrowser, void* pDefView) {
    if (!pBrowser || !pDefView)
        return false;

    ComPtr<IShellView> spActiveView;
    if (FAILED(pBrowser->QueryActiveShellView(&spActiveView)) || !spActiveView)
        return false;

    ComPtr<IUnknown> spDefViewIdentity;
    ComPtr<IUnknown> spActiveViewIdentity;
    const HRESULT defViewHr =
        static_cast<IUnknown*>(pDefView)->QueryInterface(IID_PPV_ARGS(&spDefViewIdentity));
    const HRESULT activeViewHr = spActiveView->QueryInterface(IID_PPV_ARGS(&spActiveViewIdentity));
    return SUCCEEDED(defViewHr) && SUCCEEDED(activeViewHr) &&
           spDefViewIdentity.Get() == spActiveViewIdentity.Get();
}

static bool HasFocusedTextCaret(void* pDefView) {
    if (!pDefView)
        return false;

    ComPtr<IOleWindow> spOleWindow;
    if (FAILED(static_cast<IUnknown*>(pDefView)->QueryInterface(IID_PPV_ARGS(&spOleWindow))) || !spOleWindow)
        return false;

    HWND hView = nullptr;
    if (FAILED(spOleWindow->GetWindow(&hView)) || !hView)
        return false;

    const DWORD threadId = ::GetWindowThreadProcessId(hView, nullptr);
    GUITHREADINFO threadInfo{};
    threadInfo.cbSize = sizeof(threadInfo);
    if (!threadId || !::GetGUIThreadInfo(threadId, &threadInfo) || !threadInfo.hwndFocus || !threadInfo.hwndCaret)
        return false;

    const HWND focusRoot = ::GetAncestor(threadInfo.hwndFocus, GA_ROOT);
    const HWND viewRoot = ::GetAncestor(hView, GA_ROOT);
    const bool caretBelongsToFocus =
        threadInfo.hwndCaret == threadInfo.hwndFocus ||
        ::IsChild(threadInfo.hwndFocus, threadInfo.hwndCaret) ||
        ::IsChild(threadInfo.hwndCaret, threadInfo.hwndFocus);
    return focusRoot && focusRoot == viewRoot && caretBelongsToFocus;
}

static void GetShellViewAndFolder(void* pDefView, IShellBrowser* pBrowser, ComPtr<IShellView>& outView,
                                  ComPtr<IFolderView>& outFolderView) {
    if (pDefView) {
        if (SUCCEEDED(static_cast<IUnknown*>(pDefView)->QueryInterface(IID_PPV_ARGS(&outView))) && outView) {
            outView->QueryInterface(IID_PPV_ARGS(&outFolderView));
        }
        if (!outFolderView) {
            static_cast<IUnknown*>(pDefView)->QueryInterface(IID_PPV_ARGS(&outFolderView));
        }
    }
    if (!outFolderView && pBrowser) {
        if (SUCCEEDED(pBrowser->QueryActiveShellView(&outView)) && outView) {
            outView->QueryInterface(IID_PPV_ARGS(&outFolderView));
        }
    }
}

static void RestoreBaseFolderView(IShellBrowser* pBrowser, const std::shared_ptr<TabContext>& tabCtx, HWND hTab) {
    if (!tabCtx || !tabCtx->isSearching.load())
        return;
    std::wstring baseFolderPath;
    std::wstring baseFolderDisplayName;
    tabCtx->SnapshotSearchContext(baseFolderPath, baseFolderDisplayName);
    auto session = tabCtx->GetSession();
    uint32_t querySeq = 0;
    if (session) {
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        querySeq = session->querySeq;
    }
    Log(L"[SESSION] Cancelling search after explicit clear (pid=%lu, tab=%p, identity=%p, seq=%u)",
        ::GetCurrentProcessId(), hTab, tabCtx->tabIdentity.Get(), querySeq);
    tabCtx->ClearSearch();
    if (!pBrowser || baseFolderPath.empty()) {
        Log(L"[NAV] Base folder restore unavailable (pid=%lu, tab=%p, browser=%p, pathEmpty=%d)",
            ::GetCurrentProcessId(), hTab, pBrowser, baseFolderPath.empty());
        return;
    }

    PIDLIST_ABSOLUTE pidlBase = nullptr;
    const HRESULT parseHr = ::SHParseDisplayName(baseFolderPath.c_str(), nullptr, &pidlBase, 0, nullptr);
    if (FAILED(parseHr) || !pidlBase) {
        Log(L"[NAV] Failed to parse base folder (pid=%lu, tab=%p, hr=0x%08X)",
            ::GetCurrentProcessId(), hTab, parseHr);
        return;
    }

    const HRESULT hr = pBrowser->BrowseObject(pidlBase, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    ::CoTaskMemFree(pidlBase);
    Log(L"[NAV] Restored base folder '%ls' (%ls, pid=%lu, tab=%p, hr=0x%08X)",
        baseFolderPath.c_str(), baseFolderDisplayName.c_str(), ::GetCurrentProcessId(), hTab, hr);
}

HRESULT THISCALL Hook_SetTextFilter(void* pThis, PCWSTR pszFilter, PCWSTR pszRawText, DWORD flags) {
    HWND hTab = GetTabHwndFromDefView(pThis);
    auto tabIdentity = GetTabIdentityFromDefView(pThis);
    auto tabCtx = tabIdentity
                      ? TabContextManager::Instance().GetOrCreate(tabIdentity.Get(), hTab)
                      : nullptr;

    std::wstring q;
    if (pszRawText && pszRawText[0] != L'\0') {
        q = pszRawText;
    } else if (pszFilter && pszFilter[0] != L'\0') {
        q = pszFilter;
    }

    ComPtr<IShellBrowser> spBrowser = GetShellBrowserFromDefView(pThis);
    ComPtr<IShellView> spView;
    ComPtr<IFolderView> spFolderView;
    GetShellViewAndFolder(pThis, spBrowser.Get(), spView, spFolderView);

    auto spInternal = GetEverythingFolderFromFolderView(spFolderView.Get());
    if (spInternal) {
        if (q.empty()) {
            if (!IsDefViewActive(spBrowser.Get(), pThis) || !HasFocusedTextCaret(pThis)) {
                Log(L"[HOOK] CDefView::_SetTextFilter ignored empty query without active search focus "
                    L"(pid=%lu, tab=%p)",
                    ::GetCurrentProcessId(), hTab);
                return S_OK;
            }
            if (!tabCtx) {
                Log(L"[HOOK] CDefView::_SetTextFilter cannot restore without tab context (pid=%lu, tab=%p)",
                    ::GetCurrentProcessId(), hTab);
                return pOriginalSetTextFilter ? pOriginalSetTextFilter(pThis, pszFilter, pszRawText, flags) : S_OK;
            }
            Log(L"[HOOK] CDefView::_SetTextFilter clearing active search (pid=%lu, tab=%p, flags=0x%08X)",
                ::GetCurrentProcessId(), hTab, flags);
            RestoreBaseFolderView(spBrowser.Get(), tabCtx, hTab);
            return S_OK;
        }

        if (tabCtx) {
            tabCtx->SetPendingQuery(q);
        }

        if (!HasSearchableAlphanumeric(q)) {
            return S_OK;
        }

        auto curSession = spInternal->GetSession();
        if (curSession) {
            std::lock_guard<std::mutex> lock(curSession->sessionMutex);
            if (curSession->query == q) {
                return S_OK;
            }
        }

        std::wstring folder;
        std::wstring displayName;
        if (tabCtx) {
            tabCtx->SnapshotSearchContext(folder, displayName);
        }
        esx::QueryRequest req;
        auto session = BuildSearchSession(q, folder, displayName, req);
        if (tabCtx) {
            tabCtx->SetActiveRequest(req);
            tabCtx->SetSession(session);
            tabCtx->isSearching.store(true);
        }

        Log(L"[NAV] Live re-query in Everything search folder: '%ls' (tab=%p, seq=%u)", q.c_str(), hTab, req.seq);
        spInternal->UpdateSession(session, req.seq);
        if (spView) {
            spView->Refresh();
        }
        return S_OK;
    }

    if (tabCtx) {
        tabCtx->SetPendingQuery(q);
        Log(L"[HOOK] CDefView::_SetTextFilter captured (tab=%p, filter='%ls', raw='%ls')", hTab,
            pszFilter ? pszFilter : L"", pszRawText ? pszRawText : L"");
    }

    if (pOriginalSetTextFilter) {
        return pOriginalSetTextFilter(pThis, pszFilter, pszRawText, flags);
    }
    return S_OK;
}

HRESULT THISCALL Hook_GetSearchText(void* pThis, PWSTR pszBuffer, UINT cchBuffer) {
    if (!pszBuffer || cchBuffer == 0) {
        return E_POINTER;
    }
    pszBuffer[0] = L'\0';

    // 1. Try to get the active folder directly from this view (never query across tabs via browser)
    ComPtr<IFolderView> spFolderView;
    ComPtr<IShellView> spView;
    GetShellViewAndFolder(pThis, nullptr, spView, spFolderView);

    if (spFolderView) {
        auto spInternal = GetEverythingFolderFromFolderView(spFolderView.Get());
        if (spInternal) {
            auto session = spInternal->GetSession();
            HWND hTab = spInternal->GetTabHwnd();
            if (!hTab) {
                hTab = GetTabHwndFromDefView(pThis);
            }
            auto tabIdentity = spInternal->GetTabIdentity();
            if (!tabIdentity) {
                tabIdentity = GetTabIdentityFromDefView(pThis);
            }
            if (tabIdentity || hTab) {
                auto tabCtx = TabContextManager::Instance().Find(tabIdentity.Get(), hTab);
                if (tabCtx) {
                    auto contextSession = tabCtx->GetSession();
                    if (!session && contextSession) {
                        session = contextSession;
                        uint32_t querySeq = 0;
                        {
                            std::lock_guard<std::mutex> lock(session->sessionMutex);
                            querySeq = session->querySeq;
                        }
                        spInternal->UpdateSession(session, querySeq);
                    }
                    const std::wstring pendingQuery = tabCtx->GetPendingQuery();
                    if (tabCtx->isSearching.load() && !pendingQuery.empty()) {
                        const HRESULT hr = ::StringCchCopyW(pszBuffer, cchBuffer, pendingQuery.c_str());
                        Log(L"[HOOK] CDefView::GetSearchText intercepted from pending query: '%ls' (tab=%p, hr=0x%08X)",
                            pendingQuery.c_str(), hTab, hr);
                        return hr;
                    }
                }
            }
            if (session) {
                std::lock_guard<std::mutex> lock(session->sessionMutex);
                if (!session->query.empty()) {
                    const HRESULT hr = ::StringCchCopyW(pszBuffer, cchBuffer, session->query.c_str());
                    Log(L"[HOOK] CDefView::GetSearchText intercepted from folder session: '%ls' (tab=%p, hr=0x%08X)",
                        session->query.c_str(), hTab, hr);
                    return hr;
                }
            }
            return S_OK;
        }
    }

    // 2. Fallback: If this is an active Everything search tab, return pendingSearchQuery
    auto tabIdentity = GetTabIdentityFromDefView(pThis);
    const HWND hTab = GetTabHwndFromDefView(pThis);
    if (tabIdentity || hTab) {
        auto tabCtx = TabContextManager::Instance().Find(tabIdentity.Get(), hTab);
        if (tabCtx && tabCtx->isSearching.load()) {
            const std::wstring pendingQuery = tabCtx->GetPendingQuery();
            if (!pendingQuery.empty()) {
                return ::StringCchCopyW(pszBuffer, cchBuffer, pendingQuery.c_str());
            }
        }
    }

    // 3. Delegate to native shell32 implementation for non-Everything views
    if (pOriginalGetSearchText) {
        return pOriginalGetSearchText(pThis, pszBuffer, cchBuffer);
    }
    return S_OK;
}

HRESULT THISCALL Hook_SearchOnTextFilter(void* pThis) {
    HWND hTab = GetTabHwndFromDefView(pThis);

    auto tabIdentity = GetTabIdentityFromDefView(pThis);
    if (!tabIdentity) {
        Log(L"[HOOK] Missing SID_SShellBrowser identity; delegating search (pid=%lu, tab=%p)",
            ::GetCurrentProcessId(), hTab);
        if (pOriginalSearchOnTextFilter) {
            return pOriginalSearchOnTextFilter(pThis);
        }
        return S_OK;
    }

    auto tabCtx = TabContextManager::Instance().GetOrCreate(tabIdentity.Get(), hTab);
    Log(L"[HOOK] CDefView::_SearchOnTextFilter triggered (tab=%p)", hTab);

    // Query captured solely from CDefView::_SetTextFilter (never call GetSearchText on CDefView*)
    const std::wstring query = tabCtx ? tabCtx->GetPendingQuery() : L"";
    Log(L"[HOOK] Resolved search query (tab=%p): '%ls'", hTab, query.c_str());

    ComPtr<IShellBrowser> spBrowser = GetShellBrowserFromDefView(pThis);

    if (query.empty()) {
        if (!IsDefViewActive(spBrowser.Get(), pThis) || !HasFocusedTextCaret(pThis)) {
            Log(L"[HOOK] Empty search ignored without active search focus (pid=%lu, tab=%p)",
                ::GetCurrentProcessId(), hTab);
            return S_OK;
        }
        Log(L"[HOOK] Query is empty (tab=%p), restoring base folder view", hTab);
        RestoreBaseFolderView(spBrowser.Get(), tabCtx, hTab);
        return S_OK;
    }

    if (!HasSearchableAlphanumeric(query)) {
        Log(L"[HOOK] Query '%ls' contains no alphanumeric characters (tab=%p)", query.c_str(), hTab);
        return S_OK;
    }

    HWND hEverything = ::FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION", nullptr);
    if (!hEverything) {
        hEverything = ::FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)", nullptr);
    }
    if (!hEverything) {
        Log(L"[HOOK] Everything window not found, delegating to native search");
        if (pOriginalSearchOnTextFilter) {
            return pOriginalSearchOnTextFilter(pThis);
        }
        return S_OK;
    }

    std::wstring folderPath;
    std::wstring folderDisplayName;
    const bool gotFolder = GetFolderFromDefView(pThis, folderPath, folderDisplayName);
    if (gotFolder && tabCtx) {
        tabCtx->SetBaseFolder(folderPath, folderDisplayName);
    }

    std::wstring folder;
    std::wstring displayName;
    if (tabCtx) {
        tabCtx->SnapshotSearchContext(folder, displayName);
    }

    if (g_settings.searchScope != SearchScope::Global && !folder.empty() && !esx::IsFileSystemPath(folder)) {
        Log(L"[HOOK] Current folder '%ls' is not a filesystem path (tab=%p), delegating to native search",
            folder.c_str(), hTab);
        if (pOriginalSearchOnTextFilter) {
            return pOriginalSearchOnTextFilter(pThis);
        }
        return S_OK;
    }

    esx::QueryRequest req;
    auto session = BuildSearchSession(query, folder, displayName, req);

    if (tabCtx) {
        tabCtx->SetActiveRequest(req);
        tabCtx->SetSession(session);
        tabCtx->isSearching.store(true);
    }

    ComPtr<IShellView> spView;
    ComPtr<IFolderView> spFolderView;
    GetShellViewAndFolder(pThis, spBrowser.Get(), spView, spFolderView);

    if (spFolderView) {
        auto spInternal = GetEverythingFolderFromFolderView(spFolderView.Get());
        if (spInternal) {
            Log(L"[NAV] Already in Everything search folder, refreshing active view for query: %ls (tab=%p, seq=%u)",
                query.c_str(), hTab, req.seq);
            spInternal->UpdateSession(session, req.seq);
            if (spView) {
                spView->Refresh();
            }
            return S_OK;
        }
    }

    if (spBrowser) {
        PIDLIST_ABSOLUTE pidlResults = nullptr;
        if (SUCCEEDED(::SHParseDisplayName(L"shell:::{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}", nullptr, &pidlResults, 0,
                                           nullptr)) &&
            pidlResults) {
            PublishNavPending(tabIdentity.Get(), hTab, session);
            constexpr UINT kNavFlags = SBSP_SAMEBROWSER | SBSP_ABSOLUTE | SBSP_KEEPWORDWHEELTEXT;
            const HRESULT hrNav = spBrowser->BrowseObject(pidlResults, kNavFlags);
            ::CoTaskMemFree(pidlResults);
            Log(L"[NAV] BrowseObject executed with SBSP_KEEPWORDWHEELTEXT (tab=%p, hr=0x%08X)", hTab, hrNav);
            return S_OK;
        } else {
            Log(L"[NAV] SHParseDisplayName failed on virtual folder CLSID");
        }
    }

    return S_OK;
}

void LoadSettings() {
    PCWSTR scopeStr = Wh_GetStringSetting(L"searchScope");
    if (scopeStr) {
        if (wcscmp(scopeStr, L"currentFolderDirect") == 0) {
            g_settings.searchScope = SearchScope::CurrentFolderDirect;
        } else if (wcscmp(scopeStr, L"global") == 0) {
            g_settings.searchScope = SearchScope::Global;
        } else {
            g_settings.searchScope = SearchScope::CurrentFolder;
        }
        Wh_FreeStringSetting(scopeStr);
    }
    const int maxRes = Wh_GetIntSetting(L"maxResults");
    g_settings.maxResults = std::clamp(maxRes, -1, 5000000);
    g_settings.includeFolders = Wh_GetIntSetting(L"includeFolders") != 0;
    g_settings.includeSystemFiles = Wh_GetIntSetting(L"includeSystemFiles") != 0;
    g_settings.enableLogging = Wh_GetIntSetting(L"enableLogging") != 0;
}

} // namespace

// ============================================================================
// Exported COM Entry Points
// ============================================================================

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdll-attribute-on-redeclaration"
extern "C" __declspec(dllexport) HRESULT STDAPICALLTYPE DllGetClassObject(REFCLSID rclsid, REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;
    if (!::IsEqualCLSID(rclsid, CLSID_EverythingSearchFolder))
        return CLASS_E_CLASSNOTAVAILABLE;

    EnsureIpcThreadInitialized();

    auto* factory = new (std::nothrow) CFolderClassFactory();
    if (!factory)
        return E_OUTOFMEMORY;

    const HRESULT hr = factory->QueryInterface(riid, ppv);
    factory->Release();
    return hr;
}

extern "C" __declspec(dllexport) HRESULT STDAPICALLTYPE DllCanUnloadNow() {
    return (g_objectCount.load(std::memory_order_relaxed) == 0) ? S_OK : S_FALSE;
}
#pragma GCC diagnostic pop

// ============================================================================
// Windhawk Mod Lifecycle
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"[INIT] Initializing Everything in File Explorer");
    LoadSettings();

    HMODULE hSelf = nullptr;
    ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(&Wh_ModInit), &hSelf);

    EnsureUserClsidRegistered(hSelf);
    EnsureIpcThreadInitialized();

    HMODULE hShell32 = ::GetModuleHandleW(L"shell32.dll");
    if (!hShell32) {
        Wh_Log(L"[INIT] Failed to get module handle for shell32.dll");
        return FALSE;
    }

    WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
        {
            {LR"(private: long __cdecl CDefView::_SearchOnTextFilter(void))"},
            reinterpret_cast<void**>(&pOriginalSearchOnTextFilter),
            reinterpret_cast<void*>(Hook_SearchOnTextFilter),
            true,
        },
        {
            {LR"(public: virtual long __cdecl CDefView::GetSearchText(unsigned short *,unsigned int))"},
            reinterpret_cast<void**>(&pOriginalGetSearchText),
            reinterpret_cast<void*>(Hook_GetSearchText),
            true,
        },
        {
            {
                LR"(private: long __cdecl CDefView::_SetTextFilter(unsigned short const *,unsigned short const *,enum SET_TEXT_FILTER_FLAGS))",
                LR"(?_SetTextFilter@CDefView@@AEAAJPEBG0W4SET_TEXT_FILTER_FLAGS@@@Z)",
            },
            reinterpret_cast<void**>(&pOriginalSetTextFilter),
            reinterpret_cast<void*>(Hook_SetTextFilter),
            true,
        },
    };
    const bool hooked = WindhawkUtils::HookSymbols(hShell32, shell32DllHooks, ARRAYSIZE(shell32DllHooks));
    if (!hooked || !pOriginalSearchOnTextFilter) {
        Wh_Log(L"[INIT] Failed to hook CDefView::_SearchOnTextFilter in shell32.dll");
        return FALSE;
    }
    Wh_Log(L"[INIT] HookSymbols registered on shell32.dll (result=1)");

    Wh_Log(L"[INIT] Everything in File Explorer initialized successfully");
    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
    g_prefetchThreadRunning.store(false);
    if (g_hPrefetchEvent) {
        ::SetEvent(g_hPrefetchEvent);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"[UNINIT] Unloading Everything in File Explorer");
    g_unloading.store(true);

    if (g_dwIpcThreadId) {
        ::PostThreadMessageW(g_dwIpcThreadId, WM_QUIT, 0, 0);
    }
    if (g_hIpcThread) {
        ::WaitForSingleObject(g_hIpcThread, 3000);
        ::CloseHandle(g_hIpcThread);
        g_hIpcThread = nullptr;
    }
    if (g_hIpcSlotSemaphore) {
        ::CloseHandle(g_hIpcSlotSemaphore);
        g_hIpcSlotSemaphore = nullptr;
    }

    g_prefetchThreadRunning.store(false);
    if (g_hPrefetchEvent) {
        ::SetEvent(g_hPrefetchEvent);
    }
    if (g_hPrefetchThread) {
        ::WaitForSingleObject(g_hPrefetchThread, 2000);
        ::CloseHandle(g_hPrefetchThread);
        g_hPrefetchThread = nullptr;
    }
    if (g_hPrefetchEvent) {
        ::CloseHandle(g_hPrefetchEvent);
        g_hPrefetchEvent = nullptr;
    }

    ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\Classes\\CLSID\\{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}");
    std::unordered_map<IUnknown*, PendingNavSession> pendingSessions;
    std::unordered_map<HWND, PendingNavSession> pendingTabSessions;
    {
        std::lock_guard<std::mutex> lock(g_navSessionMutex);
        pendingSessions.swap(g_navPending);
        pendingTabSessions.swap(g_navPendingByTab);
    }
    TabContextManager::Instance().ClearAll();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"[SETTINGS] Reloading settings");
    LoadSettings();
    // Sessions preserved on settings change
}
